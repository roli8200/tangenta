// Formen (Objekt > Formen und Andockfenster "Formen")
#include "Editor.h"

#include "GroupObject.h"
#include "Object3D.h"
#include "Options.h"
#include "PathOps.h"
#include "RectangleObject.h"
#include "Transaction.h"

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

std::unique_ptr<CurveObject> result(const DrawObject& styleFrom, const pathops::Geometry& g)
{
    std::unique_ptr<CurveObject> curve = pathops::rebuild(styleFrom, g, kShapeTolerance);
    if (curve)
        curve->setStyle(shapeStyle(styleFrom));
    return curve;
}

} // namespace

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

    const pathops::Geometry t = pathops::geometryOf(*target);
    QList<QPainterPath> areas;
    QList<QPolygonF> sourceLines;
    for (const DrawObject* s : sources) {
        const pathops::Geometry g = cutterGeometry(*s);
        areas << g.area;
        sourceLines << g.lines;
    }
    const QPainterPath sourceArea = unionOf(areas);
    pathops::Geometry g;
    switch (op) {
    case ShapeOp::Weld:
        g.area = unionOf({t.area, sourceArea});
        g.lines = t.lines + sourceLines;
        break;
    case ShapeOp::Trim:
        g.area = pathops::subtracted(t.area, sourceArea);
        g.lines = pathops::clipLines(t.lines, sourceArea, false);
        break;
    case ShapeOp::Intersect:
        // Offene Linien auf beiden Seiten: es bleiben ihre Stücke innerhalb der Fläche der anderen
        g.area = pathops::intersected(t.area, sourceArea);
        g.lines = pathops::clipLines(t.lines, sourceArea, true);
        if (!t.area.isEmpty())
            g.lines += pathops::clipLines(sourceLines, t.area, true);
        break;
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

} // namespace vek
