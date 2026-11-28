// Echtes 3D: Objekte umwandeln, Grundkörper und Modelle einfügen, Szene ändern
#include "Editor.h"

#include "Mesh3D.h"
#include "Object3D.h"
#include "Serialization.h"
#include "Transaction.h"

#include <QCursor>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonObject>

#include <cmath>

namespace vek {

namespace {

bool combinable(const Object3D& o)
{
    if (o.scene().bodies.isEmpty())
        return false;
    for (const d3::Body& b : o.scene().bodies)
        if (b.geometry.shape == d3::Shape::Mesh || b.geometry.shape == d3::Shape::Fire)
            return false;
    return true;
}

// Körper gleichmässig um den Ursprung der Szenenebene vergrössern
void scaleBody(d3::Body& b, double s)
{
    if (std::abs(s - 1.0) < 1e-9)
        return;
    const QTransform m = QTransform::fromScale(s, s);
    for (d3::Part& p : b.parts) {
        p.profile = m.map(p.profile);
        if (!p.material.texture.rect.isEmpty())
            p.material.texture.rect = m.mapRect(p.material.texture.rect);
        p.material.texture.scale *= s;
    }
    d3::Geometry& g = b.geometry;
    g.depth *= s;
    g.bevelWidth *= s;
    g.bevelDepth *= s;
    g.size = g.size * s;
    g.rounding *= s;
    g.scale *= s;
    g.anchor *= s;
    g.sliceGap *= s;
    g.fire.height *= s;
    g.fire.width *= s;
    b.blend *= s;
}

// Körper so in eine Szene ohne Szenendrehung legen, dass er in der Welt mit rot/trans liegt (wie layout())
void place(d3::Body& b, const d3::Mat3& rot, const d3::Vec3& trans)
{
    d3::Vec3 mn, mx, shift;
    d3::bodyExtent(b, &mn, &mx, &shift, nullptr);
    const d3::Vec3 cb = shift + (mn + mx) * 0.5;
    b.rotation = rot.eulerDegrees();
    const d3::Mat3 r = d3::Mat3::rotation(b.rotation);
    b.offset = trans - r * (shift - cb) - cb;
}

// Körper eines 3D-Objekts mit eingerechneter Szenendrehung, im Raum des Ziels (rel: lokal -> lokal des Ziels;
// Verschieben, Drehen in der Ebene und gleichmässiges Skalieren)
QList<d3::Body> bakedBodies(const Object3D& o, const QTransform& rel)
{
    const d3::Scene& sc = o.scene();
    const d3::Layout l = d3::layout(sc);
    const double s = std::max(1e-6, std::sqrt(std::abs(rel.m11() * rel.m22() - rel.m12() * rel.m21())));
    const d3::Mat3 rz = d3::Mat3::rotation({0.0, 0.0, std::atan2(rel.m12(), rel.m11()) * 180.0 / M_PI});
    QList<d3::Body> out;
    for (qsizetype i = 0; i < sc.bodies.size(); ++i) {
        d3::Body b = sc.bodies[i];
        scaleBody(b, s);
        const d3::BodyFrame& f = l.bodies[i];
        place(b, rz * f.rot, rz * f.trans * s + d3::Vec3{rel.dx(), rel.dy(), 0.0});
        out << b;
    }
    return out;
}

} // namespace

int Editor::shapeKind3D(const QList<NodeId>& ids) const
{
    int found = 0, other = 0;
    bool ok = true;
    for (NodeId id : ids) {
        if (const auto* o = m_doc->findAs<Object3D>(id)) {
            ++found;
            ok = ok && combinable(*o);
        } else {
            ++other;
        }
    }
    if (!found)
        return 0;
    return ok && !other ? 1 : -1;
}

bool Editor::shape3D(ShapeOp op, const QList<NodeId>& sourceIds, NodeId targetId, bool keepSources, bool keepTarget)
{
    const auto* target = m_doc->findAs<Object3D>(targetId);
    if (!target || isLocked(targetId) || !combinable(*target)
        || (op != ShapeOp::Weld && op != ShapeOp::Trim && op != ShapeOp::Intersect))
        return false;
    QList<const Object3D*> sources;
    for (NodeId id : sourceIds) {
        if (id == targetId || isLocked(id))
            continue;
        const auto* o = m_doc->findAs<Object3D>(id);
        if (!o || !combinable(*o))
            return false;
        sources << o;
    }
    bool invertible = false;
    const QTransform toTarget = target->transform().inverted(&invertible);
    if (sources.isEmpty() || !invertible)
        return false;

    // Ziel als Ganzes (Szenendrehung in die Körper), dahinter alle Quellen in einer Klammer als ein Werkzeug
    QList<d3::Body> bodies = bakedBodies(*target, QTransform());
    d3::joinBodies(bodies);
    QList<d3::Body> tools;
    for (const Object3D* src : std::as_const(sources)) {
        QList<d3::Body> b = bakedBodies(*src, src->transform() * toTarget);
        for (d3::Body& body : b)
            if (body.name.isEmpty() || body.name == QLatin1String("curve") || body.name == QLatin1String("group"))
                body.name = src->name();
        tools << b;
    }
    d3::joinBodies(tools);
    const d3::Combine how = op == ShapeOp::Weld ? d3::Combine::Weld : op == ShapeOp::Trim ? d3::Combine::Trim : d3::Combine::Intersect;
    tools.first().combine = how;
    tools.first().blend = 0.0;
    ++tools.first().open;
    ++tools.last().close;
    // Verschmelzen: alles im Material des Ziels (wie bei Vektoren der Stil des Ziels)
    if (how == d3::Combine::Weld && !bodies.first().parts.isEmpty()) {
        const d3::Material look = bodies.first().parts.first().material;
        for (d3::Body& b : tools)
            for (d3::Part& p : b.parts)
                p.material = look;
    }
    d3::Scene scene = target->scene();
    scene.bodies = bodies + tools;
    scene.rotation = {};
    scene.position = {};

    std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*target, serial::Ids::Drop), serial::Ids::Drop);
    auto* result = node_cast<Object3D>(copy.get());
    if (!result)
        return false;
    result->setScene(scene);
    result->setSources({});

    Transaction tx(*m_doc, shapeOpName(op));
    const NodeId created = tx.insert(target->parent()->id(), target->indexInParent() + 1, std::move(copy));
    if (!keepTarget)
        tx.remove(targetId);
    if (!keepSources)
        for (const Object3D* s : std::as_const(sources))
            tx.remove(s->id());
    tx.commit();
    setSelection({created});
    return true;
}

QList<NodeId> Editor::convertSelectionTo3D(bool shared)
{
    QList<const DrawObject*> objects;
    for (NodeId id : topLevelSelection()) {
        const DrawObject* o = m_doc->findAs<DrawObject>(id);
        if (!o || node_cast<Object3D>(o) || isLocked(id))
            continue;
        objects << o;
    }
    if (objects.isEmpty())
        return {};
    QList<QList<const DrawObject*>> batches;
    if (shared)
        batches << objects;
    else
        for (const DrawObject* o : objects)
            batches << QList<const DrawObject*>{o};
    QGuiApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    Transaction tx(*m_doc, tr("In 3D umwandeln"));
    QList<NodeId> result;
    for (const QList<const DrawObject*>& batch : std::as_const(batches)) {
        std::unique_ptr<Object3D> object = Object3D::fromObjects(batch, 0.0);
        if (!object)
            continue;
        // Das neue Objekt kommt an die Stelle des obersten Ausgangsobjekts
        const DrawObject* top = batch.last();
        const NodeId parent = top->parent()->id();
        object->setName(batch.size() == 1 && !top->name().isEmpty() ? top->name() : tr("3D-Objekt"));
        QList<NodeId> ids;
        for (const DrawObject* o : batch)
            ids << o->id();
        // Einfügen hinter dem obersten, dann die Ausgangsobjekte entfernen
        const int index = top->indexInParent() + 1;
        const NodeId added = tx.insert(parent, index, std::move(object));
        for (NodeId id : std::as_const(ids))
            tx.remove(id);
        result << added;
    }
    QGuiApplication::restoreOverrideCursor();
    if (result.isEmpty())
        return {};
    tx.commit();
    setSelection(result);
    return result;
}

QList<NodeId> Editor::revertSelection3D()
{
    Transaction tx(*m_doc, tr("3D aufheben"));
    QList<NodeId> result;
    for (NodeId id : topLevelSelection()) {
        const auto* o = m_doc->findAs<Object3D>(id);
        if (!o || isLocked(id) || o->sources().isEmpty())
            continue;
        const NodeId parent = o->parent()->id();
        int index = o->indexInParent();
        const QTransform moved = o->transform();
        const QJsonArray sources = o->sources();
        tx.remove(id);
        for (const QJsonValue& v : sources) {
            std::unique_ptr<Node> node = serial::fromJson(v.toObject(), serial::Ids::Drop);
            auto* d = node_cast<DrawObject>(node.get());
            if (!d)
                continue;
            // Seither verschoben, gedreht oder skaliert: die Ausgangsobjekte gleich mitnehmen
            if (!moved.isIdentity())
                d->applyTransform(moved);
            result << tx.insert(parent, index++, std::move(node));
        }
    }
    if (result.isEmpty())
        return {};
    tx.commit();
    setSelection(result);
    return result;
}

bool Editor::canRevertSelection3D() const
{
    for (const DrawObject* o : selectedObjects())
        if (const auto* o3 = node_cast<Object3D>(o); o3 && !o3->sources().isEmpty())
            return true;
    return false;
}

QPointF Editor::insertionCenter() const
{
    const QList<const DrawObject*> sel = selectedObjects();
    if (!sel.isEmpty())
        return selectionBounds().center();
    const QSizeF page = currentPage().size();
    return {page.width() / 2.0, page.height() / 2.0};
}

NodeId Editor::insert3DPrimitive(d3::Primitive type, std::optional<QPointF> center, double size)
{
    std::unique_ptr<Object3D> object = Object3D::primitive(type, center.value_or(insertionCenter()), size);
    static const char* names[] = {QT_TR_NOOP("Kugel"), QT_TR_NOOP("Würfel"), QT_TR_NOOP("Zylinder"),
                                  QT_TR_NOOP("Kegel"), QT_TR_NOOP("Torus"), QT_TR_NOOP("Kapsel")};
    object->setName(tr(names[std::clamp(int(type), 0, 5)]));
    const NodeId id = addObject(std::move(object), tr("Grundkörper einfügen"));
    if (id != InvalidNodeId)
        setSelection({id});
    return id;
}

namespace {

d3::Body fireBody(double width)
{
    d3::Body b;
    b.geometry.shape = d3::Shape::Fire;
    b.geometry.fire.width = width;
    b.geometry.fire.height = width * 4.0;
    b.name = QObject::tr("Flamme");
    return b;
}

bool burnable(const d3::Body& b)
{
    return (b.geometry.shape == d3::Shape::Extrude || b.geometry.shape == d3::Shape::Inflate) && !b.parts.isEmpty();
}

} // namespace

NodeId Editor::insert3DFire(std::optional<QPointF> center)
{
    if (const Object3D* o = selected3D(); o && !isLocked(o->id()) && !center) {
        d3::Scene scene = o->scene();
        const d3::Layout l = d3::layout(scene);
        // höchster Punkt der sichtbaren Körper (y zeigt auf der Seite nach unten); dort mittig in x und z
        int best = -1;
        d3::Vec3 bmin, bmax;
        for (qsizetype i = 0; i < l.bodies.size(); ++i) {
            const d3::BodyFrame& f = l.bodies[i];
            if (f.tool || f.volume)
                continue;
            d3::Vec3 mn{1e300, 1e300, 1e300}, mx{-1e300, -1e300, -1e300};
            const QList<d3::Vec3>& pts = f.support;
            for (int k = 0; k < (pts.isEmpty() ? 8 : int(pts.size())); ++k) {
                const d3::Vec3 w = pts.isEmpty() ? f.toWorld({(k & 1) ? f.localMax.x : f.localMin.x, (k & 2) ? f.localMax.y : f.localMin.y,
                                                              (k & 4) ? f.localMax.z : f.localMin.z})
                                                 : pts[k];
                mn = {std::min(mn.x, w.x), std::min(mn.y, w.y), std::min(mn.z, w.z)};
                mx = {std::max(mx.x, w.x), std::max(mx.y, w.y), std::max(mx.z, w.z)};
            }
            if (best < 0 || mn.y < bmin.y)
                best = int(i), bmin = mn, bmax = mx;
        }
        if (best >= 0) {
            // so breit wie ein Docht zur Grösse des Körpers
            const double width = std::clamp(std::min(bmax.x - bmin.x, bmax.z - bmin.z) * 0.3, 1.0, 60.0);
            d3::Body fb = fireBody(width);
            // Mitte der Oberseite des Körpers (in seinen Koordinaten; bei gekippter Szene nicht der höchste Randpunkt)
            const d3::BodyFrame& bf = l.bodies[best];
            const d3::Vec3 base = bf.toWorld({(bf.localMin.x + bf.localMax.x) * 0.5, bf.localMin.y, (bf.localMin.z + bf.localMax.z) * 0.5});
            // Ursprung der Flamme (Scheibe) auf base: Lage wie layout() rechnet, die Flamme verschiebt die Drehmitte nicht
            d3::Vec3 mn, mx, shift;
            d3::bodyExtent(fb, &mn, &mx, &shift, nullptr);
            const d3::Mat3 S = d3::Mat3::rotation(scene.rotation);
            fb.offset = S.transposed() * (base - l.pivot - scene.position) + l.pivot - shift;
            scene.bodies << fb;
            set3DScene(o->id(), scene, tr("Flamme einfügen"));
            return o->id();
        }
    }
    d3::Scene scene;
    d3::Body fb = fireBody(6.0);
    fb.geometry.anchor = center.value_or(insertionCenter());
    scene.bodies << fb;
    auto object = std::make_unique<Object3D>(scene);
    Style s;
    s.stroke.reset();
    s.fill = Fill::solid(Color(255, 170, 60));
    object->DrawObject::setStyle(s);
    object->setName(tr("Flamme"));
    const NodeId id = addObject(std::move(object), tr("Flamme einfügen"));
    if (id != InvalidNodeId)
        setSelection({id});
    return id;
}

bool Editor::canBurnSelection3D() const
{
    const Object3D* o = selected3D();
    if (!o)
        return false;
    for (const d3::Body& b : o->scene().bodies)
        if (burnable(b))
            return true;
    return false;
}

bool Editor::burnSelection3D()
{
    const Object3D* o = selected3D();
    if (!o || isLocked(o->id()))
        return false;
    d3::Scene scene = o->scene();
    const QList<bool> visible = d3::visibleBodies(scene);
    QList<d3::Body> flames;
    for (qsizetype i = 0; i < scene.bodies.size(); ++i) {
        const d3::Body& b = scene.bodies[i];
        if (!burnable(b) || !visible[i])
            continue;
        // gleiche Lage wie der Körper: Flammen setzen an seinen Oberkanten an
        d3::Body f;
        f.parts = b.parts;
        f.offset = b.offset;
        f.rotation = b.rotation;
        f.geometry.shape = d3::Shape::Fire;
        f.geometry.depth = b.geometry.depth;
        QRectF bounds;
        for (const d3::Part& p : b.parts)
            bounds = bounds.isNull() ? p.profile.boundingRect() : bounds.united(p.profile.boundingRect());
        f.geometry.fire.height = std::max(1.0, bounds.height() * 0.7);
        f.geometry.fire.turbulence = 45.0;
        f.geometry.fire.temperature = 1500.0;
        f.name = tr("Flammen");
        flames << f;
    }
    if (flames.isEmpty())
        return false;
    scene.bodies += flames;
    set3DScene(o->id(), scene, tr("Flammen aus dem Körper"));
    return true;
}

NodeId Editor::import3DModel(const QString& path, QString* error, std::optional<QPointF> center, double fitSize)
{
    QGuiApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    const std::optional<d3::ImportedMesh> mesh = d3::importMeshFile(path, fitSize, error);
    QGuiApplication::restoreOverrideCursor();
    if (!mesh)
        return InvalidNodeId;
    d3::Scene scene;
    d3::Body body;
    body.geometry.shape = d3::Shape::Mesh;
    body.geometry.mesh = mesh->key;
    body.geometry.anchor = center.value_or(insertionCenter());
    body.parts = mesh->parts;
    body.name = QFileInfo(path).completeBaseName();
    if (body.parts.isEmpty()) {
        d3::Part part;
        body.parts << part;
    }
    scene.bodies << body;
    auto object = std::make_unique<Object3D>(scene);
    Style s;
    s.stroke.reset();
    s.fill = Fill::solid(body.parts.first().material.color);
    object->DrawObject::setStyle(s);
    object->setName(body.name);
    const NodeId id = addObject(std::move(object), tr("3D-Modell importieren"));
    if (id != InvalidNodeId)
        setSelection({id});
    return id;
}

void Editor::set3DScene(NodeId id, const d3::Scene& scene, const QString& label)
{
    const auto* o = m_doc->findAs<Object3D>(id);
    if (!o || isLocked(id) || o->scene() == scene)
        return;
    Transaction tx(*m_doc, label.isEmpty() ? tr("3D ändern") : label);
    tx.modify<Object3D>(id, [&scene](Object3D& d) { d.setScene(scene); });
    tx.commit();
}

const Object3D* Editor::selected3D() const
{
    for (const DrawObject* o : selectedObjects())
        if (const auto* o3 = node_cast<Object3D>(o))
            return o3;
    return nullptr;
}

} // namespace vek
