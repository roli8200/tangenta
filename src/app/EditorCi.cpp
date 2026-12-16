// CI des Dokuments (ROKA 07.12.2026): übernehmen, Sperren durchsetzen, fremde Farben abweisen, Logos einfügen
#include "Editor.h"

#include "Project.h"
#include "Serialization.h"
#include "Transaction.h"

#include <QDir>
#include <functional>
#include <QFileInfo>
#include <QJsonArray>

namespace vek {

namespace {

// Hängt das Objekt an irgendeinem Stil? (wie in Editor.cpp)
bool usesAnyStyle(const DrawObject& o)
{
    if (!o.objectStyle().isEmpty() || !o.fillColorStyle().isEmpty() || !o.strokeColorStyle().isEmpty())
        return true;
    if (const auto* t = dynamic_cast<const TextObject*>(&o))
        for (const TextParagraph& p : t->paragraphs()) {
            if (!p.style.isEmpty())
                return true;
            for (const TextRun& r : p.runs)
                if (!r.format.style.isEmpty() || !r.format.colorStyle.isEmpty())
                    return true;
        }
    return false;
}

template <typename T>
bool putByName(QList<T>& list, const T& item)
{
    for (T& s : list)
        if (s.name == item.name) {
            if (s == item)
                return false;
            s = item;
            return true;
        }
    list << item;
    return true;
}

std::optional<ci::Kind> styleKind(const QString& kind)
{
    if (kind == QLatin1String("paragraph"))
        return ci::Kind::Paragraph;
    if (kind == QLatin1String("character"))
        return ci::Kind::Character;
    if (kind == QLatin1String("color"))
        return ci::Kind::Color;
    return std::nullopt;
}

const QString kCiLayerPrefix = QStringLiteral("CI: ");

} // namespace

ci::Link Editor::ciLink() const
{
    const QJsonValue raw = m_doc->masterPage().options().value(QLatin1String(ci::DocumentKey));
    if (raw != m_ciRaw) {
        m_ciRaw = raw;
        m_ciCached = ci::Link::fromJson(raw.toObject());
    }
    return m_ciCached;
}

Style Editor::defaultStyle() const
{
    Style s = m_defaultStyle;
    const ci::Link link = ciLink();
    if (link.isEmpty() || link.foreignColors)
        return s;
    // Fremde Farben verboten: neue Objekte beginnen mit CI-Werten statt mit Schwarz
    if (!ciAllowsFill(s.fill))
        s.fill = Fill::none();
    if (s.stroke && !link.allowsColor(*s.stroke))
        s.stroke = link.darkestColor();
    return s;
}

CharFormat Editor::textDefaults(TextObject::Kind kind) const
{
    const ci::Link link = ciLink();
    if (!link.isEmpty()) {
        const StyleSheet sheet = styles(); // styles() liefert eine Kopie: festhalten, solange der Zeiger gilt
        if (const ParagraphStyle* base = sheet.paragraph(link.baseParagraphStyle())) {
            CharFormat f = base->chars;
            f.style.clear();
            return f;
        }
    }
    return kind == TextObject::Kind::Artistic ? m_shapeDefaults.artisticText : m_shapeDefaults.paragraphText;
}

Style Editor::newTextStyle() const
{
    Style s;
    s.fill = Fill::solid(Color(0, 0, 0));
    s.stroke.reset();
    const ci::Link link = ciLink();
    if (!link.isEmpty()) {
        // Farbe des Grundstils, sonst die dunkelste CI-Farbe (wenn Schwarz nicht erlaubt ist)
        if (const std::optional<Color> c = textDefaults(TextObject::Kind::Paragraph).color)
            s.fill = Fill::solid(*c);
        else if (!link.allowsColor(Color(0, 0, 0)))
            if (const std::optional<Color> c = link.textColor())
                s.fill = Fill::solid(*c);
    }
    return s;
}

void Editor::prepareNewText(TextObject& text) const
{
    const ci::Link link = ciLink();
    if (link.isEmpty())
        return;
    const QString base = link.baseParagraphStyle();
    const StyleSheet sheet = styles();
    if (!sheet.paragraph(base))
        return;
    text.applyToParagraphs([&](TextParagraph& p) { sheet.applyParagraph(p, base); });
}

QString Editor::ciLockedText(const QString& ciName)
{
    return tr("Gesperrt durch CI «%1»").arg(ciName);
}

bool Editor::isCiLocked(ci::Kind kind, const QString& name, QString* lockedBy) const
{
    return ciLink().isLocked(kind, name, lockedBy);
}

bool Editor::isStyleCiLocked(const QString& kind, const QString& name, QString* lockedBy) const
{
    const std::optional<ci::Kind> k = styleKind(kind);
    return k && isCiLocked(*k, name, lockedBy);
}

bool Editor::isStyleFromCi(const QString& kind, const QString& name) const
{
    const std::optional<ci::Kind> k = styleKind(kind);
    return k && ciLink().find(*k, name);
}

bool Editor::ciAllowsColor(const Color& color) const
{
    return ciLink().allowsColor(color);
}

bool Editor::ciAllowsFill(const Fill& fill) const
{
    const ci::Link link = ciLink();
    if (link.isEmpty() || link.foreignColors)
        return true;
    if (fill.type == Fill::Type::Solid)
        return link.allowsColor(fill.color);
    for (const GradientStop& s : fill.stops)
        if (!link.allowsColor(s.color))
            return false;
    return true;
}

bool Editor::ciAllowsFont(const QString& family) const
{
    return ciLink().allowsFont(family);
}

bool Editor::refuseCiFill(const Fill& fill)
{
    if (ciAllowsFill(fill))
        return false;
    QString hex;
    if (fill.type == Fill::Type::Solid)
        hex = Color(fill.color.r, fill.color.g, fill.color.b).toHex();
    else
        for (const GradientStop& s : fill.stops)
            if (!ciAllowsColor(s.color)) {
                hex = Color(s.color.r, s.color.g, s.color.b).toHex();
                break;
            }
    emit ciRefused(tr("Die Farbe %1 gehört nicht zum CI «%2». Es erlaubt nur seine eigenen Farben.").arg(hex, ciLink().name));
    return true;
}

bool Editor::refuseCiColor(const std::optional<Color>& color)
{
    return color && refuseCiFill(Fill::solid(*color));
}

bool Editor::refuseCiPage()
{
    const ci::Link link = ciLink();
    const ci::ResolvedElement* page = link.pageSetup();
    if (!page || !page->element.locked)
        return false;
    emit ciRefused(tr("Das Seitenformat ist gesperrt durch CI «%1».").arg(page->origin.name));
    return true;
}

bool Editor::enforceCiLocks(StyleSheet& sheet, QString* message) const
{
    const ci::Link link = ciLink();
    if (link.isEmpty())
        return false;
    QStringList restored;
    QString by;
    for (const ci::ResolvedElement& r : link.elements) {
        if (!r.element.locked)
            continue;
        bool changed = false;
        switch (r.element.kind) {
        case ci::Kind::Paragraph: changed = putByName(sheet.paragraphs, r.element.paragraphStyle()); break;
        case ci::Kind::Character: changed = putByName(sheet.characters, r.element.characterStyle()); break;
        case ci::Kind::Color:
            if (const std::optional<Color> c = r.element.color())
                changed = putByName(sheet.colors, ColorStyle{r.element.name, *c});
            break;
        default: break;
        }
        if (changed) {
            restored << r.element.name;
            by = r.origin.name;
        }
    }
    if (restored.isEmpty())
        return false;
    if (message)
        *message = tr("«%1» ist gesperrt durch CI «%2» und bleibt, wie das CI es vorgibt.").arg(restored.join(QStringLiteral("», «")), by);
    return true;
}

void Editor::applyCi(const ci::Resolved& resolved, const QString& packagePath, const QString& label)
{
    if (resolved.chain.isEmpty())
        return;
    QString stored = packagePath;
    if (!m_filePath.isEmpty() && !packagePath.isEmpty())
        stored = project::relativePath(QFileInfo(m_filePath).absolutePath(), packagePath);
    const ci::Link link = ci::makeLink(resolved, stored);

    // Stile: CI-Werte ersetzen gleichnamige Stile des Dokuments
    StyleSheet sheet = styles();
    for (const ci::ResolvedElement& r : link.elements) {
        switch (r.element.kind) {
        case ci::Kind::Paragraph: putByName(sheet.paragraphs, r.element.paragraphStyle()); break;
        case ci::Kind::Character: putByName(sheet.characters, r.element.characterStyle()); break;
        case ci::Kind::Color:
            if (const std::optional<Color> c = r.element.color())
                putByName(sheet.colors, ColorStyle{r.element.name, *c});
            break;
        default: break;
        }
    }
    // Stile, deren Farbe auf einen Farbstil verweist, bekommen dessen (neuen) Wert
    sheet.syncColors();
    // CI-Farben in die Dokumentpalette (vorne, in der Reihenfolge des CI). Farben, die nur aus dem bisherigen Stand des
    // CI kamen (z. B. Talwind-Rot vor der Änderung), fallen weg; verwendet sie noch ein Objekt, zeigt die Palette sie
    // weiter bei den vorkommenden Farben
    const QList<Color> previousCi = ciLink().colors();
    QList<Color> palette = link.colors();
    for (const Color& c : m_doc->paletteColors())
        if (!palette.contains(c) && !previousCi.contains(c))
            palette << c;
    QJsonArray paletteJson;
    for (const Color& c : std::as_const(palette))
        paletteJson.append(c.toHex());

    const ci::ResolvedElement* pageElement = link.pageSetup();
    const std::optional<ci::PageSetup> setup = pageElement ? std::optional(ci::PageSetup::fromJson(pageElement->element.value)) : std::nullopt;

    Transaction tx(*m_doc, label);
    const QJsonObject sheetJson = sheet.toJson();
    const QJsonObject linkJson = link.toJson();
    tx.modify<Page>(m_doc->masterPage().id(), [&](Page& p) {
        QJsonObject o = p.options();
        o[QStringLiteral("styles")] = sheetJson;
        o[QStringLiteral("palette")] = paletteJson;
        o[QLatin1String(ci::DocumentKey)] = linkJson;
        if (setup) {
            if (setup->baseline > 0) {
                o[QStringLiteral("doc/grid/baseline/step")] = setup->baseline;
                o[QStringLiteral("doc/grid/baseline/top")] = setup->baselineTop > 0 ? setup->baselineTop : setup->top;
                if (setup->bottom > 0)
                    o[QStringLiteral("doc/grid/baseline/bottom")] = setup->bottom;
                o[QStringLiteral("doc/grid/baseline/text")] = true;
                o.remove(QStringLiteral("doc/grid/baseline/spacing"));
            }
            if (setup->grid > 0) {
                o[QStringLiteral("doc/grid/mode")] = 1;
                o[QStringLiteral("doc/grid/h")] = setup->grid;
                o[QStringLiteral("doc/grid/v")] = setup->grid;
            }
            if (setup->columns > 1) {
                o[QStringLiteral("doc/guides/custom/columns")] = setup->columns;
                o[QStringLiteral("doc/guides/custom/gutter")] = setup->gutter;
            }
            // Satzspiegel als Hilfslinien der Voreinstellung (ersetzen die bisherigen)
            const double w = setup->width, h = setup->height;
            QList<Guide> guides;
            for (const Guide& g : p.guides())
                if (!g.preset)
                    guides << g;
            const double left = setup->inner, right = setup->outer;
            if (setup->top > 0)
                guides << Guide::horizontal(setup->top, 0, true);
            if (setup->bottom > 0)
                guides << Guide::horizontal(h - setup->bottom, 0, true);
            if (left > 0)
                guides << Guide::vertical(left, 0, true);
            if (right > 0)
                guides << Guide::vertical(w - right, 0, true);
            if (setup->columns > 1) {
                const double inner = w - left - right;
                const double col = (inner - (setup->columns - 1) * setup->gutter) / setup->columns;
                for (int i = 1; i < setup->columns; ++i) {
                    const double x = left + i * col + (i - 1) * setup->gutter;
                    guides << Guide::vertical(x, 0, true);
                    if (setup->gutter > 0)
                        guides << Guide::vertical(x + setup->gutter, 0, true);
                }
            }
            p.guides() = guides;
            p.setSize(QSizeF(w, h));
        }
        p.setOptions(o);
    });
    if (setup) {
        const QSizeF size(setup->width, setup->height);
        for (int i = 0; i < m_doc->root().childCount(); ++i)
            if (const auto* page = node_cast<Page>(m_doc->root().child(i)); page && !page->master() && page->size() != size)
                tx.modify<Page>(page->id(), [size](Page& p) { p.setSize(size); });
    }
    // Masterseite: Ebenen «CI: <Name>» ersetzen (zuunterst, gesperrt wie das Element)
    const Page& master = m_doc->masterPage();
    for (int i = master.childCount() - 1; i >= 0; --i)
        if (const auto* layer = node_cast<Layer>(master.child(i)); layer && layer->name().startsWith(kCiLayerPrefix))
            tx.remove(layer->id());
    int at = 0;
    for (const ci::ResolvedElement& r : link.elements) {
        if (r.element.kind != ci::Kind::Master)
            continue;
        for (const QJsonValue& lv : r.element.value.value(QStringLiteral("layers")).toArray()) {
            const QJsonObject lo = lv.toObject();
            auto layer = std::make_unique<Layer>();
            const QString sub = lo.value(QStringLiteral("name")).toString();
            layer->setName(kCiLayerPrefix + r.element.name + (sub.isEmpty() ? QString() : QStringLiteral(" – ") + sub));
            layer->setLocked(r.element.locked);
            const NodeId layerId = tx.insert(master.id(), at++, std::move(layer));
            for (const QJsonValue& ov : lo.value(QStringLiteral("objects")).toArray())
                if (std::unique_ptr<Node> node = serial::fromJson(ov.toObject(), serial::Ids::Drop); node && node_cast<DrawObject>(node.get()))
                    tx.insert(layerId, -1, std::move(node));
        }
    }
    // Alles, was an einem Stil hängt, bekommt dessen Werte
    for (const DrawObject* o : m_doc->allObjects()) {
        if (!usesAnyStyle(*o))
            continue;
        std::unique_ptr<Node> probe = serial::fromJson(serial::toJson(*o));
        auto* copy = dynamic_cast<DrawObject*>(probe.get());
        if (copy && sheet.restyle(*copy))
            tx.modify<DrawObject>(o->id(), [&sheet](DrawObject& d) { sheet.restyle(d); });
    }
    tx.commit();
}

void Editor::updateCiPath(const QString& filePath)
{
    if (!m_doc)
        return;
    ci::Link link = ciLink();
    if (link.isEmpty() || link.path.isEmpty())
        return;
    const QString oldBase = m_filePath.isEmpty() ? QString() : QFileInfo(m_filePath).absolutePath();
    const QString absolute = QDir::isAbsolutePath(link.path) || oldBase.isEmpty() ? link.path : QDir::cleanPath(QDir(oldBase).filePath(link.path));
    if (!QDir::isAbsolutePath(absolute))
        return;
    const QString relative = project::relativePath(QFileInfo(filePath).absolutePath(), absolute);
    if (relative == link.path)
        return;
    link.path = relative;
    const QJsonObject json = link.toJson();
    Transaction tx(*m_doc, QString());
    tx.modify<Page>(m_doc->masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        o[QLatin1String(ci::DocumentKey)] = json;
        p.setOptions(o);
    });
    tx.commitWithoutUndo();
}

void Editor::unlinkCi()
{
    if (!hasCi())
        return;
    Transaction tx(*m_doc, tr("CI-Verknüpfung lösen"));
    tx.modify<Page>(m_doc->masterPage().id(), [](Page& p) {
        QJsonObject o = p.options();
        o.remove(QLatin1String(ci::DocumentKey));
        p.setOptions(o);
    });
    // Ebenen der CI-Masterseite bleiben, aber ohne Sperre
    const Page& master = m_doc->masterPage();
    for (int i = 0; i < master.childCount(); ++i)
        if (const auto* layer = node_cast<Layer>(master.child(i)); layer && layer->name().startsWith(kCiLayerPrefix) && layer->locked())
            tx.modify<Layer>(layer->id(), [](Layer& l) { l.setLocked(false); });
    tx.commit();
}

QList<NodeId> Editor::insertObjects(const QJsonArray& objects, std::optional<QPointF> center, const QString& label)
{
    const NodeId layer = activeLayer();
    if (layer == InvalidNodeId || objects.isEmpty())
        return {};
    std::vector<std::unique_ptr<Node>> nodes;
    QRectF bounds;
    for (const QJsonValue& v : objects) {
        std::unique_ptr<Node> node = serial::fromJson(v.toObject(), serial::Ids::Drop);
        auto* o = node_cast<DrawObject>(node.get());
        if (!o)
            continue;
        bounds = bounds.isNull() ? o->boundingRect() : bounds.united(o->boundingRect());
        nodes.push_back(std::move(node));
    }
    if (nodes.empty())
        return {};
    const QPointF target = center ? *center : QRectF(QPointF(0, 0), currentPage().size()).center();
    const QTransform shift = xform::translation(target - bounds.center());
    // Farbverweise (Logo mit CI-Farben) auf die Farbstile dieses Dokuments bringen
    const StyleSheet sheet = styles();
    const std::function<void(Node&)> restyleTree = [&](Node& n) {
        if (auto* d = dynamic_cast<DrawObject*>(&n))
            sheet.restyle(*d);
        for (int i = 0; i < n.childCount(); ++i)
            restyleTree(*n.child(i));
    };
    QList<NodeId> inserted;
    Transaction tx(*m_doc, label);
    for (std::unique_ptr<Node>& node : nodes) {
        restyleTree(*node);
        static_cast<DrawObject*>(node.get())->applyTransform(shift);
        inserted << tx.insert(layer, -1, std::move(node));
    }
    tx.commit();
    setSelection(inserted);
    return inserted;
}

} // namespace vek
