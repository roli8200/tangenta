// «Einfach»: Befehle der Seitenleiste (ROKA 14.12.2026, Etappe B1): Einfügen in der Mitte, Vorlage auf eine Seite oder als
// neue Seiten, Fotorahmen füllen, Ausblenden und Stapelreihenfolge der Ebenen-Liste
#include "Editor.h"

#include "GroupObject.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Languages.h"
#include "Serialization.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "Transaction.h"

#include <QJsonObject>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

// Oberste sichtbare, nicht gesperrte Ebene einer Seite (wie in Editor.cpp)
NodeId topEditable(const Page& page)
{
    for (int i = page.childCount() - 1; i >= 0; --i) {
        auto* layer = node_cast<Layer>(page.child(i));
        if (layer && layer->visible() && !layer->locked())
            return layer->id();
    }
    return InvalidNodeId;
}

// Ebenen, deren Objekte eine Vorlagenseite zeigt: sichtbar und druckbar, ohne Arbeitsfläche und Symbole
bool takesPart(const Layer& layer)
{
    return layer.visible() && layer.printable() && layer.name() != Editor::desktopLayerName()
           && layer.name() != QLatin1String("Symbole");
}

// Kopien (neue Ids) der Objekte einer Vorlagenseite in Zeichenreihenfolge: zuerst die der Masterseite, dann die der Seite
std::vector<std::unique_ptr<DrawObject>> copyPageObjects(const Document& source, int index)
{
    std::vector<std::unique_ptr<DrawObject>> out;
    auto take = [&out](const Page& page) {
        for (int l = 0; l < page.childCount(); ++l) {
            const auto* layer = node_cast<Layer>(page.child(l));
            if (!layer || !takesPart(*layer))
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                if (!node_cast<DrawObject>(layer->child(i)))
                    continue;
                std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*layer->child(i), serial::Ids::Drop), serial::Ids::Drop);
                if (auto* o = dynamic_cast<DrawObject*>(copy.get())) {
                    copy.release();
                    out.emplace_back(o);
                }
            }
        }
    };
    take(source.masterPage());
    if (index >= 0 && index < source.pageCount())
        take(source.page(index));
    return out;
}

// Gleichmässig skalieren: Transformation, dazu was die Transformation nicht mitnimmt (Schrift im Mengentext, Konturbreite
// ohne «Mit Objekt skalieren»)
void scaleDeep(Node& node, double s)
{
    if (auto* text = dynamic_cast<TextObject*>(&node); text && text->kind() == TextObject::Kind::Paragraph)
        Editor::scaleTextContent(*text, s); // der Rahmen nimmt die Skalierung auf, die Schrift nicht
    if (node.childCount() == 0) {
        if (auto* o = dynamic_cast<DrawObject*>(&node); o && !o->style().scaleWithObject && o->style().strokeWidth > 0) {
            Style st = o->style();
            st.strokeWidth *= s;
            o->setStyle(st);
        }
    }
    for (int i = 0; i < node.childCount(); ++i)
        scaleDeep(*node.child(i), s);
}

// Objekte (Seitenkoordinaten von from) gleichmässig in target einpassen und mittig setzen
void fitInto(std::vector<std::unique_ptr<DrawObject>>& objects, const QSizeF& from, const QSizeF& target)
{
    if (from.width() <= 0 || from.height() <= 0 || target.width() <= 0 || target.height() <= 0)
        return;
    const double s = std::min(target.width() / from.width(), target.height() / from.height());
    const QPointF a(from.width() / 2.0, from.height() / 2.0), b(target.width() / 2.0, target.height() / 2.0);
    const QTransform m = QTransform::fromTranslate(-a.x(), -a.y()) * QTransform::fromScale(s, s) * QTransform::fromTranslate(b.x(), b.y());
    for (std::unique_ptr<DrawObject>& o : objects) {
        o->applyTransform(m);
        if (std::abs(s - 1.0) > 1e-6)
            scaleDeep(*o, s);
    }
}

// Fehlende Absatz-, Zeichen-, Objekt- und Farbstile der Vorlage in das Stylesheet; true = etwas dazugekommen
bool mergeStyles(StyleSheet& sheet, const StyleSheet& from)
{
    bool added = false;
    for (const ParagraphStyle& p : from.paragraphs)
        if (!sheet.paragraph(p.name)) {
            sheet.paragraphs << p;
            added = true;
        }
    for (const CharacterStyle& c : from.characters)
        if (!sheet.character(c.name)) {
            sheet.characters << c;
            added = true;
        }
    for (const ObjectStyle& o : from.objects)
        if (!sheet.object(o.name)) {
            sheet.objects << o;
            added = true;
        }
    for (const ColorStyle& c : from.colors)
        if (!sheet.color(c.name)) {
            sheet.colors << c;
            added = true;
        }
    return added;
}

// Stilverweise der Kopien auf die Stile dieses Dokuments bringen (im CI-Dokument folgt «Titel» dem CI)
void restyleDeep(Node& node, const StyleSheet& sheet)
{
    if (auto* d = dynamic_cast<DrawObject*>(&node))
        sheet.restyle(*d);
    for (int i = 0; i < node.childCount(); ++i)
        restyleDeep(*node.child(i), sheet);
}

void storeStyles(Transaction& tx, const Document& doc, const StyleSheet& sheet)
{
    const QJsonObject json = sheet.toJson();
    tx.modify<Page>(doc.masterPage().id(), [&json](Page& p) {
        QJsonObject o = p.options();
        o[QStringLiteral("styles")] = json;
        p.setOptions(o);
    });
}

} // namespace

NodeId Editor::insertCentered(std::unique_ptr<DrawObject> object, std::optional<QPointF> center, const QString& label)
{
    if (!object)
        return InvalidNodeId;
    const QPointF c = center.value_or(QRectF(QPointF(0, 0), currentPage().size()).center());
    const QPointF d = c - object->boundingRect().center();
    object->applyTransform(QTransform::fromTranslate(d.x(), d.y()));
    return addObject(std::move(object), label);
}

bool Editor::applyTemplatePage(const Document& source, int page, const QString& label)
{
    if (page < 0 || page >= source.pageCount())
        return false;
    std::vector<std::unique_ptr<DrawObject>> objects = copyPageObjects(source, page);
    const Page& current = currentPage();
    fitInto(objects, source.page(page).size(), current.size());
    // Ziel: die aktive Ebene, wenn sie auf dieser Seite liegt, sonst die oberste bearbeitbare der Seite
    NodeId layer = activeLayer();
    if (m_doc->pageOf(layer) != &current)
        layer = topEditable(current);
    if (layer == InvalidNodeId)
        return false;
    clearSelection();
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    Transaction tx(*m_doc, label);
    // Bisherige Objekte der Seite (bearbeitbare Ebenen) entfernen
    for (int l = 0; l < current.childCount(); ++l) {
        const auto* lay = node_cast<Layer>(current.child(l));
        if (!lay || lay->locked() || !lay->visible())
            continue;
        QList<NodeId> old;
        for (int i = 0; i < lay->childCount(); ++i)
            old << lay->child(i)->id();
        for (NodeId id : old)
            tx.remove(id);
    }
    StyleSheet sheet = styles();
    if (mergeStyles(sheet, source.styles()))
        storeStyles(tx, *m_doc, sheet);
    QList<NodeId> inserted;
    for (std::unique_ptr<DrawObject>& o : objects) {
        restyleDeep(*o, sheet);
        inserted << tx.insert(layer, -1, std::move(o));
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    setSelection({});
    return true;
}

int Editor::insertTemplatePages(const Document& source, const QString& label)
{
    QList<int> all;
    for (int k = 0; k < source.pageCount(); ++k)
        all << k;
    return insertTemplatePages(source, all, label);
}

bool Editor::replacePagesWithTemplate(const Document& source, const QString& label)
{
    if (source.pageCount() == 0)
        return false;
    const QSizeF size = currentPage().size();
    clearSelection();
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    // Bisherige Seiten samt ihren Fassungen in anderen Sprachen
    QList<NodeId> old;
    for (int i = 0; i < m_doc->pageCount(); ++i) {
        const Page& original = m_doc->originalPage(i);
        for (const Page* v : m_doc->variants(original.id()))
            old << v->id();
        old << original.id();
    }
    Transaction tx(*m_doc, label);
    StyleSheet sheet = styles();
    const bool newStyles = mergeStyles(sheet, source.styles());
    QList<NodeId> added;
    for (int k = 0; k < source.pageCount(); ++k) {
        const NodeId pageId = tx.insert(m_doc->root().id(), -1, createPage(size, tr("Ebene 1")));
        const NodeId layer = m_doc->find(pageId)->child(0)->id();
        std::vector<std::unique_ptr<DrawObject>> objects = copyPageObjects(source, k);
        fitInto(objects, source.page(k).size(), size);
        for (std::unique_ptr<DrawObject>& o : objects) {
            restyleDeep(*o, sheet);
            tx.insert(layer, -1, std::move(o));
        }
        added << pageId;
    }
    for (NodeId id : std::as_const(old))
        tx.remove(id);
    if (newStyles)
        storeStyles(tx, *m_doc, sheet);
    doclang::addVariantsFor(tx, *m_doc, added);
    tx.commit();
    setCurrentPageIndex(0);
    return true;
}

int Editor::insertTemplatePages(const Document& source, const QList<int>& pages, const QString& label)
{
    QList<int> wanted;
    for (int k : pages)
        if (k >= 0 && k < source.pageCount())
            wanted << k;
    if (wanted.isEmpty())
        return -1;
    const QSizeF size = currentPage().size();
    const int first = currentPageIndex() + 1;
    clearSelection();
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    Transaction tx(*m_doc, label);
    StyleSheet sheet = styles();
    const bool newStyles = mergeStyles(sheet, source.styles());
    QList<NodeId> added;
    for (int n = 0; n < wanted.size(); ++n) {
        const int k = wanted[n];
        // +1: Kind 0 der Wurzel ist die Masterseite
        const NodeId pageId = tx.insert(m_doc->root().id(), first + n + 1, createPage(size, tr("Ebene 1")));
        const NodeId layer = m_doc->find(pageId)->child(0)->id();
        std::vector<std::unique_ptr<DrawObject>> objects = copyPageObjects(source, k);
        fitInto(objects, source.page(k).size(), size);
        for (std::unique_ptr<DrawObject>& o : objects) {
            restyleDeep(*o, sheet);
            tx.insert(layer, -1, std::move(o));
        }
        added << pageId;
    }
    if (newStyles)
        storeStyles(tx, *m_doc, sheet);
    doclang::addVariantsFor(tx, *m_doc, added); // mehrsprachig: neue Seiten in jeder Sprache
    tx.commit();
    setCurrentPageIndex(first);
    return first;
}

NodeId Editor::fillPhotoFrame(NodeId clipId, const QByteArray& encoded, const QString& name, const QString& label)
{
    const auto* clip = m_doc->findAs<SuperClipObject>(clipId);
    if (!clip || !clip->frame() || isLocked(clipId))
        return InvalidNodeId;
    const QString key = imagepool::add(encoded);
    if (key.isEmpty())
        return InvalidNodeId;
    const QSize pixels = imagepool::size(key);
    if (pixels.isEmpty())
        return InvalidNodeId;
    // Deckend: die kürzere Seite füllt den Rahmen, mittig
    const QRectF f = clip->frame()->boundingRect();
    const double s = std::max(f.width() / pixels.width(), f.height() / pixels.height());
    const QSizeF size(pixels.width() * s, pixels.height() * s);
    auto image = std::make_unique<ImageObject>(key, size);
    image->setTransform(QTransform::fromTranslate(f.center().x() - size.width() / 2.0, f.center().y() - size.height() / 2.0));
    image->setName(name);
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    Transaction tx(*m_doc, label);
    QList<NodeId> old;
    for (int i = 1; i < clip->childCount(); ++i) // Kind 0 ist der Rahmen
        old << clip->child(i)->id();
    for (NodeId id : old)
        tx.remove(id);
    const NodeId id = tx.insert(clipId, -1, std::move(image));
    tx.commit();
    setSelection({clipId});
    return id;
}

void Editor::setObjectHidden(NodeId id, bool hidden)
{
    const auto* o = m_doc->findAs<DrawObject>(id);
    if (!o || o->hidden() == hidden)
        return;
    Transaction tx(*m_doc, hidden ? tr("Ausblenden") : tr("Einblenden"));
    tx.modify<DrawObject>(id, [hidden](DrawObject& d) { d.setHidden(hidden); });
    tx.commit();
    if (hidden && m_selection.contains(id)) {
        QList<NodeId> rest = m_selection;
        rest.removeAll(id);
        setSelection(rest);
    }
}

const Layer* Editor::pageBackgroundLayer() const
{
    const Page& page = currentPage();
    if (page.childCount() == 0)
        return nullptr;
    const auto* layer = node_cast<Layer>(page.child(0));
    return layer && layer->name() == backgroundLayerName() ? layer : nullptr;
}

const DrawObject* Editor::pageBackground() const
{
    const Layer* layer = pageBackgroundLayer();
    return layer && layer->childCount() > 0 ? node_cast<DrawObject>(layer->child(0)) : nullptr;
}

NodeId Editor::setPageBackground(std::unique_ptr<DrawObject> object, const QString& label)
{
    if (!object)
        return InvalidNodeId;
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    object->setName(object->name().isEmpty() ? tr("Hintergrund") : object->name());
    const bool wasSelected = pageBackgroundSelected(); // «Ändern …»: der neue bleibt gewählt
    Transaction tx(*m_doc, label);
    NodeId id = InvalidNodeId;
    if (const Layer* layer = pageBackgroundLayer()) {
        // Ersetzen: der bisherige Inhalt der Ebene fällt weg
        QList<NodeId> old;
        for (int i = 0; i < layer->childCount(); ++i)
            old << layer->child(i)->id();
        for (NodeId o : old)
            tx.remove(o);
        if (!layer->locked() || !layer->visible())
            tx.modify<Layer>(layer->id(), [](Layer& l) {
                l.setLocked(true);
                l.setVisible(true);
            });
        id = tx.insert(layer->id(), -1, std::move(object));
    } else {
        auto created = std::make_unique<Layer>();
        created->setName(backgroundLayerName());
        created->setLocked(true);
        const NodeId layerId = tx.insert(currentPage().id(), 0, std::move(created));
        id = tx.insert(layerId, -1, std::move(object));
    }
    tx.commit();
    if (wasSelected)
        setSelection({id});
    return id;
}

bool Editor::removePageBackground(const QString& label)
{
    const Layer* layer = pageBackgroundLayer();
    if (!layer)
        return false;
    Transaction tx(*m_doc, label);
    tx.remove(layer->id());
    tx.commit();
    return true;
}

bool Editor::isPageBackground(NodeId id) const
{
    const Node* n = m_doc->find(id);
    if (!node_cast<DrawObject>(n))
        return false;
    while (n && !node_cast<Layer>(n))
        n = n->parent();
    const auto* layer = node_cast<Layer>(n);
    return layer && layer->locked() && layer->name() == backgroundLayerName() && layer->indexInParent() == 0
           && node_cast<Page>(layer->parent());
}

bool Editor::pageBackgroundSelected() const
{
    const DrawObject* bg = pageBackground();
    return bg && m_selection.size() == 1 && m_selection.first() == bg->id();
}

bool Editor::selectPageBackground()
{
    const Layer* layer = pageBackgroundLayer();
    const DrawObject* bg = pageBackground();
    if (!layer || !bg || !layer->visible() || bg->hidden() || m_clipEdit != InvalidNodeId)
        return false;
    setSelection({bg->id()});
    return true;
}

bool Editor::modifyPageBackground(const std::function<void(DrawObject&)>& fn, const QString& label)
{
    const DrawObject* bg = pageBackground();
    if (!bg)
        return false;
    Transaction tx(*m_doc, label);
    tx.modify<DrawObject>(bg->id(), fn);
    if (tx.isEmpty())
        return false; // unverändert: kein Rückgängig-Schritt
    tx.commit();
    return true;
}

bool Editor::setPageBackgroundFill(const Fill& fill, const QString& label, const QString& colorStyle)
{
    if (!pageBackground() || refuseCiFill(fill))
        return false;
    const StyleSheet sheet = styles();
    const QString reference = fill.type == Fill::Type::Solid && sheet.color(colorStyle) ? colorStyle : QString();
    return modifyPageBackground([&fill, &reference](DrawObject& o) {
        Style s = o.style();
        s.fill = fill;
        o.setStyle(s);
        o.setFillColorStyle(reference);
    }, label);
}

NodeId Editor::detachPageBackground(const QString& label)
{
    const Layer* bgLayer = pageBackgroundLayer();
    const DrawObject* bg = pageBackground();
    if (!bgLayer || !bg)
        return InvalidNodeId;
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    // Ziel: die unterste sichtbare, nicht gesperrte Ebene der Seite (ohne Arbeitsfläche und Symbole)
    const Page& page = currentPage();
    NodeId target = InvalidNodeId;
    for (int i = 0; i < page.childCount() && target == InvalidNodeId; ++i) {
        const auto* layer = node_cast<Layer>(page.child(i));
        if (layer && layer != bgLayer && layer->visible() && !layer->locked() && layer->name() != desktopLayerName()
            && layer->name() != QLatin1String("Symbole"))
            target = layer->id();
    }
    const NodeId id = bg->id();
    const NodeId bgLayerId = bgLayer->id();
    Transaction tx(*m_doc, label);
    if (target == InvalidNodeId) {
        auto layer = std::make_unique<Layer>();
        layer->setName(tr("Ebene 1"));
        target = tx.insert(page.id(), 1, std::move(layer));
    }
    tx.move(id, target, 0); // zuunterst: alles andere bleibt davor
    tx.remove(bgLayerId);
    tx.modify<DrawObject>(id, [](DrawObject& o) {
        o.setLocked(false);
        o.setHidden(false);
    });
    tx.commit();
    setSelection({id});
    return id;
}

bool Editor::pageHasEditableObjects() const
{
    const Page& page = currentPage();
    for (int l = 0; l < page.childCount(); ++l) {
        const auto* layer = node_cast<Layer>(page.child(l));
        if (!layer || layer->locked() || !layer->visible())
            continue;
        for (int i = 0; i < layer->childCount(); ++i)
            if (node_cast<DrawObject>(layer->child(i)))
                return true;
    }
    return false;
}

QList<NodeId> Editor::applyPageLayout(std::vector<std::unique_ptr<DrawObject>> objects, bool replace, const QString& label,
                                      const QList<Guide>& guides)
{
    if (objects.empty())
        return {};
    const Page& current = currentPage();
    // Ziel wie bei «Vorlage auf diese Seite»: die aktive Ebene, wenn sie auf dieser Seite liegt und bearbeitbar ist
    NodeId layer = activeLayer();
    const auto* active = m_doc->findAs<Layer>(layer);
    if (m_doc->pageOf(layer) != &current || !active || active->locked() || !active->visible())
        layer = topEditable(current);
    if (layer == InvalidNodeId)
        return {};
    clearSelection();
    if (m_clipEdit != InvalidNodeId)
        endSuperClipEdit();
    Transaction tx(*m_doc, label);
    if (replace) {
        for (int l = 0; l < current.childCount(); ++l) {
            const auto* lay = node_cast<Layer>(current.child(l));
            if (!lay || lay->locked() || !lay->visible())
                continue;
            QList<NodeId> old;
            for (int i = 0; i < lay->childCount(); ++i)
                old << lay->child(i)->id();
            for (NodeId id : old)
                tx.remove(id);
        }
    }
    QList<NodeId> inserted;
    for (std::unique_ptr<DrawObject>& o : objects)
        if (o)
            inserted << tx.insert(layer, -1, std::move(o));
    if (inserted.isEmpty())
        return {};
    // Hilfslinien des Layouts: ersetzt werden die alten Layout-Linien, eigene Linien bleiben; keine doppelt
    const bool oldLayoutGuides = std::any_of(current.guides().cbegin(), current.guides().cend(), [](const Guide& g) { return g.layout; });
    if (!guides.isEmpty() || (replace && oldLayoutGuides))
        tx.modify<Page>(current.id(), [&guides, replace](Page& p) {
            QList<Guide>& list = p.guides();
            if (replace)
                list.removeIf([](const Guide& g) { return g.layout; });
            for (Guide g : guides) {
                g.layout = true;
                const bool known = std::any_of(list.cbegin(), list.cend(), [&g](const Guide& o) {
                    return std::abs(o.angle - g.angle) < 0.01 && std::abs(o.distance(g.anchor)) < 0.05;
                });
                if (!known)
                    list.append(g);
            }
        });
    tx.commit();
    setSelection({});
    return inserted;
}

void Editor::moveObjectRelativeTo(NodeId id, NodeId target, bool inFront)
{
    if (id == target || !m_doc->find(id) || !m_doc->find(target))
        return;
    setSelection({id});
    placeSelectionRelativeTo(target, inFront);
}

} // namespace vek
