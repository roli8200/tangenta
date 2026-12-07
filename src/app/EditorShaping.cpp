// Formen (Objekt > Formen und Andockfenster "Formen")
#include "Editor.h"

#include "GroupObject.h"
#include "ImageObject.h"
#include "Object3D.h"
#include "Options.h"
#include "PathOps.h"
#include "RectangleObject.h"
#include "Serialization.h"
#include "SuperClipObject.h"
#include "Transaction.h"
#include <QHash>
#include <QSet>
#include "TextObject.h"
#include "TableOfContents.h"

#include <QPainterPathStroker>

#include <algorithm>

namespace vek {

namespace {

constexpr double kShapeTolerance = 0.02; // mm, Kurvenanpassung der Ergebnisse

QPainterPath unionOf(const QList<QPainterPath>& areas)
{
    QPainterPath u;
    for (const QPainterPath& a : areas) {
        if (a.isEmpty())
            continue;
        u = u.isEmpty() ? a : pathops::united(u, a);
    }
    return u;
}

// Stil des Ergebnisses: der des Ziels; bei einer Gruppe der des ersten Objekts darin
Style shapeStyle(const DrawObject& o)
{
    if (node_cast<GroupObject>(&o)) {
        for (int i = 0; i < o.childCount(); ++i) {
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                return shapeStyle(*child);
        }
    }
    return o.style();
}

// Fläche, mit der ein Objekt schneidet: offene Linien ab 0,5 mm Konturbreite zählen mit ihrer
// sichtbaren Kontur als Fläche ("Dicke offene Linien als Fläche"), dünnere bleiben Linien
pathops::Geometry cutterGeometry(const DrawObject& o)
{
    if (node_cast<GroupObject>(&o)) {
        pathops::Geometry all;
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(o.child(i))) {
                const pathops::Geometry g = cutterGeometry(*c);
                all.area = all.area.isEmpty() ? g.area : (g.area.isEmpty() ? all.area : pathops::united(all.area, g.area));
                all.lines << g.lines;
            }
        return all;
    }
    pathops::Geometry g = pathops::geometryOf(o);
    const Style& s = o.style();
    if (g.lines.isEmpty() || !s.stroke || s.strokeWidth < 0.5 || !Options::instance().flag(QStringLiteral("ws/shaping/thickLines")))
        return g;
    QPainterPathStroker stroker;
    stroker.setWidth(s.strokeWidth);
    stroker.setJoinStyle(s.join == Style::Join::Round ? Qt::RoundJoin : s.join == Style::Join::Bevel ? Qt::BevelJoin : Qt::MiterJoin);
    stroker.setCapStyle(s.cap == Style::Cap::Round ? Qt::RoundCap : s.cap == Style::Cap::Square ? Qt::SquareCap : Qt::FlatCap);
    QPainterPath open;
    for (const QPolygonF& line : g.lines)
        open.addPolygon(line);
    QPainterPath area = stroker.createStroke(open).simplified();
    g.area = g.area.isEmpty() ? area : pathops::united(g.area, area);
    g.lines.clear();
    return g;
}

// Bild darin (auch in Gruppen oder SuperClips): Formen arbeiten dann mit einer Maske statt mit Pfaden
bool hasPixels(const DrawObject& o)
{
    if (node_cast<ImageObject>(&o))
        return true;
    for (int i = 0; i < o.childCount(); ++i)
        if (const auto* c = node_cast<DrawObject>(o.child(i)); c && hasPixels(*c))
            return true;
    return false;
}

std::unique_ptr<DrawObject> copyOf(const DrawObject& o)
{
    std::unique_ptr<Node> n = serial::fromJson(serial::toJson(o, serial::Ids::Drop), serial::Ids::Drop);
    auto* d = node_cast<DrawObject>(n.get());
    if (!d)
        return nullptr;
    n.release();
    return std::unique_ptr<DrawObject>(d);
}

// Zerstörungsfrei: keep in einem SuperClip, dessen unsichtbarer Rahmen die Werkzeuge sind (Kopien; mehrere als
// Gruppe). cutOut: die Form der Werkzeuge ausstanzen (Zuschneiden), sonst nur ihre Form zeigen (Schnittmenge)
std::unique_ptr<SuperClipObject> maskedCopy(const DrawObject& keep, const QList<const DrawObject*>& tools, bool cutOut)
{
    auto clip = std::make_unique<SuperClipObject>();
    clip->setName(keep.name());
    clip->setCutOut(cutOut);
    clip->setFrameHidden(true);
    std::unique_ptr<DrawObject> frame;
    if (tools.size() == 1) {
        frame = copyOf(*tools.first());
    } else {
        auto group = std::make_unique<GroupObject>();
        for (const DrawObject* t : tools)
            if (std::unique_ptr<DrawObject> c = copyOf(*t))
                attachDetachedChild(*group, std::move(c));
        frame = std::move(group);
    }
    std::unique_ptr<DrawObject> content = copyOf(keep);
    if (!frame || !content)
        return nullptr;
    attachDetachedChild(*clip, std::move(frame));
    attachDetachedChild(*clip, std::move(content));
    return clip;
}

// Fläche um d vergrössern (d > 0) oder verkleinern (d < 0), Ecken rund wie beim Hilfsmittel Kontur
QPainterPath offsetArea(const QPainterPath& area, double d)
{
    if (area.isEmpty() || std::abs(d) < 1e-6)
        return area;
    QPainterPathStroker st;
    st.setWidth(2.0 * std::abs(d));
    st.setJoinStyle(Qt::RoundJoin);
    st.setCapStyle(Qt::RoundCap);
    const QPainterPath band = st.createStroke(area);
    return d > 0 ? pathops::united(area, band) : pathops::subtracted(area, band);
}

std::unique_ptr<CurveObject> result(const DrawObject& styleFrom, const pathops::Geometry& g)
{
    std::unique_ptr<CurveObject> curve = pathops::rebuild(styleFrom, g, kShapeTolerance);
    if (curve)
        curve->setStyle(shapeStyle(styleFrom));
    return curve;
}

} // namespace

double Editor::shapeMargin()
{
    const Options& o = Options::instance();
    if (o.integer(QStringLiteral("ws/tools/shaping/marginOn")) == 0)
        return 0.0;
    return std::clamp(o.number(QStringLiteral("ws/tools/shaping/margin")), 0.0, 1000.0);
}

QString Editor::shapeOpName(ShapeOp op)
{
    switch (op) {
    case ShapeOp::Weld: return tr("Verschmelzen");
    case ShapeOp::Trim: return tr("Zuschneiden");
    case ShapeOp::Intersect: return tr("Schnittmenge");
    case ShapeOp::Simplify: return tr("Vereinfachen");
    case ShapeOp::FrontMinusBack: return tr("Vorn minus hinten");
    case ShapeOp::BackMinusFront: return tr("Hinten minus vorn");
    case ShapeOp::Boundary: return tr("Begrenzung");
    }
    return {};
}

bool Editor::shapeWithTarget(ShapeOp op, const QList<NodeId>& sourceIds, NodeId targetId, bool keepSources,
                             bool keepTarget)
{
    if (m_doc->findAs<Object3D>(targetId))
        return shape3D(op, sourceIds, targetId, keepSources, keepTarget);
    const auto* target = m_doc->findAs<DrawObject>(targetId);
    if (!target || isLocked(targetId) || op == ShapeOp::Simplify || op == ShapeOp::FrontMinusBack
        || op == ShapeOp::BackMinusFront || op == ShapeOp::Boundary)
        return false;
    QList<const DrawObject*> sources;
    for (NodeId id : sourceIds) {
        const auto* o = m_doc->findAs<DrawObject>(id);
        // Ziel, Teile des Ziels und Gruppen, die das Ziel enthalten, zählen nicht als Quelle
        if (o && id != targetId && !o->isAncestorOf(target) && !target->isAncestorOf(o) && !isLocked(id))
            sources << o;
    }
    if (sources.isEmpty())
        return false;

    // Mit Bildern (freigestellte Fotos): Maske statt Pfad, das Bild bleibt erhalten und bearbeitbar
    const bool pixels = hasPixels(*target) || std::any_of(sources.begin(), sources.end(), [](const DrawObject* s) { return hasPixels(*s); });
    if (pixels) {
        if (op == ShapeOp::Weld)
            return false; // Bilder lassen sich nicht zu einer Kurve verschmelzen
        std::unique_ptr<SuperClipObject> masked = maskedCopy(*target, sources, op == ShapeOp::Trim);
        if (!masked)
            return false;
        // Abstand: vektorielle Werkzeuge als vergrösserte (Zuschneiden) bzw. verkleinerte (Schnittmenge) Form; ein Bild als
        // Werkzeug bleibt, wie es ist (seine Deckkraft lässt sich nicht als Pfad versetzen)
        if (const double margin = shapeMargin();
            margin > 0.0 && (op == ShapeOp::Trim || op == ShapeOp::Intersect)
            && std::none_of(sources.begin(), sources.end(), [](const DrawObject* s) { return hasPixels(*s); })) {
            QList<QPainterPath> toolAreas;
            for (const DrawObject* s : sources)
                toolAreas << cutterGeometry(*s).area;
            pathops::Geometry fg;
            fg.area = offsetArea(unionOf(toolAreas), op == ShapeOp::Trim ? margin : -margin);
            if (fg.area.isEmpty())
                return false;
            std::unique_ptr<CurveObject> frame = result(*sources.first(), fg);
            if (!frame)
                return false;
            auto clip = std::make_unique<SuperClipObject>();
            clip->setName(masked->name());
            clip->setCutOut(masked->cutOut());
            clip->setFrameHidden(true);
            attachDetachedChild(*clip, std::move(frame));
            if (std::unique_ptr<DrawObject> content = copyOf(*target))
                attachDetachedChild(*clip, std::move(content));
            masked = std::move(clip);
        }
        Transaction tx(*m_doc, shapeOpName(op));
        const NodeId created = tx.insert(target->parent()->id(), target->indexInParent() + 1, std::move(masked));
        if (!keepTarget)
            tx.remove(targetId);
        if (!keepSources)
            for (const DrawObject* s : sources)
                tx.remove(s->id());
        tx.commit();
        setSelection({created});
        return true;
    }

    const pathops::Geometry t = pathops::geometryOf(*target);
    QList<QPainterPath> areas;
    QList<QPolygonF> sourceLines;
    for (const DrawObject* s : sources) {
        const pathops::Geometry g = cutterGeometry(*s);
        areas << g.area;
        sourceLines << g.lines;
    }
    const QPainterPath sourceArea = unionOf(areas);
    const double margin = (op == ShapeOp::Trim || op == ShapeOp::Intersect) ? shapeMargin() : 0.0;
    pathops::Geometry g;
    switch (op) {
    case ShapeOp::Weld:
        g.area = unionOf({t.area, sourceArea});
        g.lines = t.lines + sourceLines;
        break;
    case ShapeOp::Trim: {
        // mit Abstand: das Werkzeug wirkt um den Abstand grösser, ringsum bleibt Luft
        const QPainterPath cutter = offsetArea(sourceArea, margin);
        g.area = pathops::subtracted(t.area, cutter);
        g.lines = pathops::clipLines(t.lines, cutter, false);
        break;
    }
    case ShapeOp::Intersect: {
        // Offene Linien auf beiden Seiten: es bleiben ihre Stücke innerhalb der Fläche der anderen.
        // Mit Abstand: beide Flächen um den Abstand verkleinert = Schnittmenge mit Luft zu beiden Originalen
        const QPainterPath inSource = offsetArea(sourceArea, -margin), inTarget = offsetArea(t.area, -margin);
        g.area = pathops::intersected(inTarget, inSource);
        g.lines = pathops::clipLines(t.lines, inSource, true);
        if (!t.area.isEmpty())
            g.lines += pathops::clipLines(sourceLines, inTarget, true);
        break;
    }
    default:
        return false;
    }
    std::unique_ptr<CurveObject> shaped = result(*target, g);
    if (!shaped && op == ShapeOp::Intersect)
        return false; // keine Überschneidung: nichts tun

    Transaction tx(*m_doc, shapeOpName(op));
    NodeId created = 0;
    // Ergebnis direkt über dem Ziel, erst danach entfernen (sonst verschieben sich die Plätze)
    if (shaped)
        created = tx.insert(target->parent()->id(), target->indexInParent() + 1, std::move(shaped));
    if (!keepTarget)
        tx.remove(targetId);
    if (!keepSources) {
        for (const DrawObject* s : sources)
            tx.remove(s->id());
    }
    tx.commit();
    setSelection(created ? QList<NodeId>{created} : QList<NodeId>());
    return true;
}

bool Editor::canShapeSelection(ShapeOp op) const
{
    const QList<NodeId> ids = topLevelSelection();
    const int count = int(ids.size());
    // 3D-Objekte: nur Verschmelzen, Zuschneiden, Schnittmenge, und nur unter sich
    if (const int k = shapeKind3D(ids); k != 0)
        return k > 0 && count >= 2 && (op == ShapeOp::Weld || op == ShapeOp::Trim || op == ShapeOp::Intersect);
    // Bilder: zuschneiden, Schnittmenge und Vorn/Hinten minus über eine Maske; verschmelzen und vereinfachen nicht
    if (op == ShapeOp::Weld || op == ShapeOp::Simplify)
        for (NodeId id : ids)
            if (const auto* o = m_doc->findAs<DrawObject>(id); o && hasPixels(*o))
                return false;
    return op == ShapeOp::Boundary ? count >= 1 : count >= 2;
}

bool Editor::shapeSelection(ShapeOp op)
{
    if (!canShapeSelection(op))
        return false;
    // Unten nach oben in der Stapelreihenfolge
    const QList<NodeId> ids = topLevelSelection();
    QList<const DrawObject*> stack;
    for (NodeId id : ids)
        stack << m_doc->findAs<DrawObject>(id);

    switch (op) {
    case ShapeOp::Weld:
    case ShapeOp::Trim:
    case ShapeOp::Intersect: {
        // Ziel ist das zuletzt ausgewählte Objekt
        NodeId target = ids.last();
        for (auto it = m_selection.crbegin(); it != m_selection.crend(); ++it) {
            if (ids.contains(*it)) {
                target = *it;
                break;
            }
        }
        QList<NodeId> sources = ids;
        sources.removeAll(target);
        // Verschmelzen ersetzt alles; Zuschneiden behält die Werkzeuge; die Schnittmenge kommt dazu
        return shapeWithTarget(op, sources, target, op != ShapeOp::Weld, op == ShapeOp::Intersect);
    }
    case ShapeOp::Simplify: {
        // Jedes Objekt verliert, was von den Objekten darüber verdeckt wird
        Transaction tx(*m_doc, shapeOpName(op));
        QList<NodeId> kept;
        for (int i = 0; i < stack.size(); ++i) {
            QList<QPainterPath> above;
            for (int j = i + 1; j < stack.size(); ++j)
                above << pathops::geometryOf(*stack[j]).area;
            const QPainterPath cover = unionOf(above);
            if (cover.isEmpty() || !cover.intersects(stack[i]->path())) {
                kept << ids[i];
                continue;
            }
            const pathops::Geometry own = pathops::geometryOf(*stack[i]);
            pathops::Geometry g;
            g.area = pathops::subtracted(own.area, cover);
            g.lines = pathops::clipLines(own.lines, cover, false);
            if (std::unique_ptr<CurveObject> shaped = result(*stack[i], g))
                kept << tx.insert(stack[i]->parent()->id(), stack[i]->indexInParent() + 1, std::move(shaped));
            tx.remove(ids[i]);
        }
        tx.commit();
        setSelection(kept);
        return true;
    }
    case ShapeOp::FrontMinusBack:
    case ShapeOp::BackMinusFront: {
        // Das vorderste bzw. hinterste Objekt minus alle anderen; die anderen verschwinden
        const bool front = op == ShapeOp::FrontMinusBack;
        const DrawObject* keep = front ? stack.last() : stack.first();
        if (std::any_of(stack.begin(), stack.end(), [](const DrawObject* o) { return hasPixels(*o); })) {
            // mit Bildern: das behaltene Objekt bekommt die anderen als ausgestanzte Maske
            QList<const DrawObject*> tools;
            for (const DrawObject* o : stack)
                if (o != keep)
                    tools << o;
            std::unique_ptr<SuperClipObject> masked = maskedCopy(*keep, tools, true);
            if (!masked)
                return false;
            Transaction tx(*m_doc, shapeOpName(op));
            const NodeId created = tx.insert(keep->parent()->id(), keep->indexInParent() + 1, std::move(masked));
            for (NodeId id : ids)
                tx.remove(id);
            tx.commit();
            setSelection({created});
            return true;
        }
        QList<QPainterPath> others;
        for (const DrawObject* o : stack) {
            if (o != keep)
                others << pathops::geometryOf(*o).area;
        }
        const QPainterPath cut = unionOf(others);
        const pathops::Geometry own = pathops::geometryOf(*keep);
        pathops::Geometry g;
        g.area = pathops::subtracted(own.area, cut);
        g.lines = pathops::clipLines(own.lines, cut, false);
        std::unique_ptr<CurveObject> shaped = result(*keep, g);
        Transaction tx(*m_doc, shapeOpName(op));
        NodeId created = 0;
        if (shaped)
            created = tx.insert(keep->parent()->id(), keep->indexInParent() + 1, std::move(shaped));
        for (NodeId id : ids)
            tx.remove(id);
        tx.commit();
        setSelection(created ? QList<NodeId>{created} : QList<NodeId>());
        return true;
    }
    case ShapeOp::Boundary: {
        // Umriss um alles (ohne Löcher, wie für eine Schneidelinie), ohne Füllung, über den
        // Objekten; die Originale bleiben
        QList<QPainterPath> areas;
        for (const DrawObject* o : stack)
            areas << pathops::geometryOf(*o).area;
        pathops::Geometry g;
        g.area = pathops::withoutHoles(unionOf(areas));
        std::unique_ptr<CurveObject> outline = pathops::rebuild(*stack.last(), g, kShapeTolerance);
        if (!outline)
            return false;
        Style s;
        s.fill = Fill::none();
        s.stroke = Color(0, 0, 0);
        s.strokeWidth = 0.2;
        outline->setStyle(s);
        outline->setEffect(Effect::Blur, Ramp());
        outline->setEffect(Effect::Transparency, Ramp());
        outline->setName(QString());
        Transaction tx(*m_doc, shapeOpName(op));
        const NodeId created = tx.insert(stack.last()->parent()->id(), stack.last()->indexInParent() + 1, std::move(outline));
        tx.commit();
        setSelection({created});
        return true;
    }
    }
    return false;
}

// --- Ecken (Andockfenster "Ecken") ------------------------------------------------------------

namespace {

bool cornerCandidate(const DrawObject& o)
{
    if (o.hasEnvelope())
        return false;
    if (const auto* c = node_cast<CurveObject>(&o))
        return !c->media().isActive();
    return node_cast<RectangleObject>(&o) || node_cast<EllipseObject>(&o) || node_cast<PolygonObject>(&o);
}

QList<SubPath> mapped(QList<SubPath> paths, const QTransform& m)
{
    for (SubPath& sp : paths) {
        for (CurveNode& n : sp.nodes) {
            n.point = m.map(n.point);
            n.c1 = m.map(n.c1);
            n.c2 = m.map(n.c2);
        }
    }
    return paths;
}

} // namespace

bool Editor::canApplyCorners() const
{
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (o && cornerCandidate(*o))
            return true;
    }
    return false;
}

bool Editor::applyCorners(pathops::CornerOp op, double radius, const QList<NodeRef>& nodes)
{
    if (!(radius > 0.0))
        return false;
    const QList<NodeId> ids = topLevelSelection();
    Transaction tx(*m_doc, tr("Ecken"));
    QList<NodeId> result;
    for (NodeId id : ids) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        bool invertible = false;
        const QTransform back = o ? o->transform().inverted(&invertible) : QTransform();
        if (!o || !cornerCandidate(*o) || !invertible) {
            result.append(id);
            continue;
        }
        // In Seitenkoordinaten rechnen: der Radius gilt in mm auch bei skalierten Objekten
        const auto* curve = node_cast<CurveObject>(o);
        const QList<SubPath> local = curve ? curve->subPaths() : CurveObject::fromPath(o->localPath())->subPaths();
        const QList<SubPath> page = mapped(local, o->transform());
        const QList<SubPath> done = pathops::applyCorners(page, op, radius, curve && ids.size() == 1 ? nodes : QList<NodeRef>{});
        if (done == page) {
            result.append(id);
            continue;
        }
        if (curve) {
            const QList<SubPath> paths = mapped(done, back);
            tx.modify<CurveObject>(id, [&paths](CurveObject& c) { c.setSubPaths(paths); });
            result.append(id);
            continue;
        }
        // Grundform wird zur Kurve: gleiche Lage, Stil und Effekte
        auto c = std::make_unique<CurveObject>(mapped(done, back));
        c->setTransform(o->transform());
        c->setStyle(o->style());
        c->copyEffects(*o);
        c->setName(o->name());
        const NodeId parent = o->parent()->id();
        const int index = o->indexInParent();
        tx.remove(id);
        result.append(tx.insert(parent, index, std::move(c)));
    }
    if (tx.isEmpty())
        return false;
    tx.commit();
    setSelection(result);
    return true;
}

namespace {

// Anker für einen Absatz ohne Anker: kurz und im Dokument eindeutig
QString newAnchor(const Document& doc)
{
    QSet<QString> used;
    for (const Document::PlacedParagraph& p : doc.placedParagraphs())
        if (!p.anchor.isEmpty())
            used.insert(p.anchor);
    for (int n = int(used.size()) + 1;; ++n) {
        const QString a = QStringLiteral("p%1").arg(n);
        if (!used.contains(a))
            return a;
    }
}

} // namespace

bool Editor::updateTableOfContents(NodeId id, const QJsonObject& settingsIn)
{
    const auto* text = m_doc->findAs<TextObject>(id);
    if (!text)
        return false;
    const QJsonObject spec = settingsIn.isEmpty() ? text->generator() : settingsIn;
    if (spec.value(QStringLiteral("type")).toString() != toc::generatorType() && settingsIn.isEmpty())
        return false;
    const toc::Settings settings = toc::Settings::fromJson(spec);
    const QList<Document::PlacedParagraph> list = toc::entries(*m_doc, settings, id);
    // fehlende Anker setzen (je Text ein Änderungsschritt im selben Rückgängig-Schritt)
    QHash<NodeId, QList<std::pair<int, QString>>> wanted;
    QList<QString> anchors;
    QSet<QString> fresh;
    for (const Document::PlacedParagraph& p : list) {
        QString a = p.anchor;
        if (a.isEmpty()) {
            a = newAnchor(*m_doc);
            while (fresh.contains(a))
                a = a + QStringLiteral("x");
            fresh.insert(a);
            wanted[p.object] << std::pair{p.paragraph, a};
        }
        anchors << a;
    }
    CharFormat base = m_shapeDefaults.paragraphText;
    // Schrift des Dokuments statt der Vorgabe für neuen Text: die des obersten Überschriftenstils (Video 69: Arial statt Poppins)
    if (!settings.levels.isEmpty()) {
        int best = 99;
        const StyleSheet sheet = m_doc->styles(); // Kopie halten: paragraph() zeigt hinein
        for (const toc::Level& l : settings.levels)
            if (const ParagraphStyle* ps = sheet.paragraph(l.style); ps && l.level < best && !ps->chars.family.isEmpty()) {
                base.family = ps->chars.family;
                best = l.level;
            }
    }
    if (!text->paragraphs().isEmpty() && text->paragraphs().size() > (settings.title.isEmpty() ? 0 : 1)) {
        // Schrift des bestehenden Verzeichnisses beibehalten (Eintrag nach dem Titel)
        base = text->paragraphs().value(settings.title.isEmpty() ? 0 : 1).runs.value(0).format;
        base.bold = false;
    }
    const QList<TextParagraph> paragraphs = toc::build(list, anchors, settings, base);
    Transaction tx(*m_doc, tr("Inhaltsverzeichnis aktualisieren"));
    for (auto it = wanted.cbegin(); it != wanted.cend(); ++it) {
        const QList<std::pair<int, QString>> set = it.value();
        tx.modify<TextObject>(it.key(), [set](TextObject& t) {
            QList<TextParagraph> ps = t.paragraphs();
            for (const auto& [index, anchor] : set)
                if (index >= 0 && index < ps.size())
                    ps[index].anchor = anchor;
            t.setParagraphs(ps);
        });
    }
    tx.modify<TextObject>(id, [&](TextObject& t) {
        t.setParagraphs(paragraphs);
        t.setGenerator(settings.toJson());
    });
    tx.commit();
    return true;
}

NodeId Editor::insertTableOfContents(const QJsonObject& settings)
{
    // Rahmen im Satzspiegel der Seite (20 mm Rand), danach anpassbar
    const QSizeF page = currentPage().size();
    auto text = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(std::max(40.0, page.width() - 40.0),
                                                                                 std::max(40.0, page.height() - 40.0)));
    text->setPlainText(QStringLiteral(" "), m_shapeDefaults.paragraphText);
    text->setTransform(QTransform::fromTranslate(20.0, 20.0));
    Style ink;
    ink.fill = Fill::solid(Color(0, 0, 0));
    ink.stroke.reset();
    text->setStyle(ink);
    text->setGenerator(settings);
    const std::size_t mark = m_doc->undoMark();
    const NodeId id = addObject(std::move(text), tr("Inhaltsverzeichnis"));
    if (id == InvalidNodeId)
        return id;
    updateTableOfContents(id, settings);
    m_doc->mergeUndo(mark, tr("Inhaltsverzeichnis"));
    setSelection({id});
    return id;
}

QString Editor::ensureAnchor(NodeId id, int paragraph)
{
    const auto* text = m_doc->findAs<TextObject>(id);
    if (!text || paragraph < 0 || paragraph >= text->paragraphs().size())
        return {};
    if (const QString a = text->paragraphs()[paragraph].anchor; !a.isEmpty())
        return a;
    const QString anchor = newAnchor(*m_doc);
    Transaction tx(*m_doc, tr("Querverweis"));
    tx.modify<TextObject>(id, [paragraph, anchor](TextObject& t) {
        QList<TextParagraph> ps = t.paragraphs();
        ps[paragraph].anchor = anchor;
        t.setParagraphs(ps);
    });
    tx.commit();
    return anchor;
}

int Editor::updateAllTablesOfContents()
{
    QList<NodeId> ids;
    for (const DrawObject* o : m_doc->allObjects())
        if (const auto* t = node_cast<TextObject>(o); t && t->generator().value(QStringLiteral("type")).toString() == toc::generatorType())
            ids << t->id();
    const std::size_t mark = m_doc->undoMark();
    int n = 0;
    for (NodeId id : ids)
        n += updateTableOfContents(id) ? 1 : 0;
    if (n > 0)
        m_doc->mergeUndo(mark, tr("Inhaltsverzeichnisse aktualisieren"));
    return n;
}

} // namespace vek
