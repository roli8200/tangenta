#include "Object3D.h"

#include "GroupObject.h"
#include "ImageObject.h"
#include "Serialization.h"
#include "TextObject.h"

#include <QPainterPathStroker>

#include <algorithm>

namespace vek {

namespace {

const QString kDepth = QStringLiteral("depth");
const QString kRotX = QStringLiteral("rotX");
const QString kRotY = QStringLiteral("rotY");
const QString kRotZ = QStringLiteral("rotZ");
const QString kBevel = QStringLiteral("bevel");
const QString kBevelWidth = QStringLiteral("bevelWidth");
const QString kQuality = QStringLiteral("quality");

d3::Material defaultMaterial(const Color& c)
{
    d3::Material m;
    m.color = c;
    m.gloss = 60.0;
    m.roughness = 20.0;
    return m;
}

// Teile eines Objekts (Seitenkoordinaten): Fläche samt Kontur, Text je Farbe, Bild mit Textur
void collectParts(const DrawObject& o, QList<d3::Part>& parts)
{
    if (const auto* g = node_cast<GroupObject>(&o)) {
        for (int i = 0; i < g->childCount(); ++i)
            if (const auto* c = node_cast<DrawObject>(g->child(i)))
                collectParts(*c, parts);
        return;
    }
    const Style& s = o.style();
    const Color fill = s.fill.representativeColor().value_or(s.stroke.value_or(Color(160, 160, 160)));
    if (const auto* t = node_cast<TextObject>(&o)) {
        QList<std::pair<Color, QPainterPath>> byColor;
        for (const TextPiece& piece : t->shownPieces()) {
            const Color c = piece.color.value_or(fill);
            auto it = std::find_if(byColor.begin(), byColor.end(), [&](const auto& e) { return e.first == c; });
            QPainterPath p = o.transform().map(piece.path);
            if (it == byColor.end()) {
                p.setFillRule(Qt::WindingFill);
                byColor.append({c, p});
            } else {
                it->second.addPath(p);
            }
        }
        for (auto& [c, p] : byColor) {
            p.setFillRule(Qt::WindingFill);
            d3::Part part;
            part.profile = p;
            part.material = defaultMaterial(c);
            parts << part;
        }
        return;
    }
    QPainterPath area;
    if (!s.fill.isNone() || node_cast<ImageObject>(&o))
        area = o.path();
    if (s.stroke && s.strokeWidth > 0) {
        QPainterPathStroker st;
        st.setWidth(s.strokeWidth);
        st.setJoinStyle(s.join == Style::Join::Round ? Qt::RoundJoin : (s.join == Style::Join::Bevel ? Qt::BevelJoin : Qt::MiterJoin));
        st.setCapStyle(s.cap == Style::Cap::Round ? Qt::RoundCap : (s.cap == Style::Cap::Square ? Qt::SquareCap : Qt::FlatCap));
        const QPainterPath outline = st.createStroke(o.path());
        if (area.isEmpty()) {
            area = outline;
            area.setFillRule(Qt::WindingFill);
        } else {
            area = area.united(outline);
        }
    }
    if (area.isEmpty())
        return;
    d3::Part part;
    part.profile = area;
    part.material = defaultMaterial(fill);
    if (const auto* img = node_cast<ImageObject>(&o)) {
        part.material.color = Color(255, 255, 255);
        part.material.gloss = 30.0;
        part.material.texture.kind = d3::Texture::Kind::Image;
        part.material.texture.mapping = d3::Texture::Mapping::Planar;
        part.material.texture.image = img->key();
        part.material.texture.rect = o.transform().mapRect(QRectF(QPointF(0, 0), img->size()));
        part.material.side = Color(235, 235, 235);
    }
    parts << part;
}

} // namespace

void Object3D::update() const
{
    // Ungültig nach jeder Änderung der Szene (setScene, Eigenschaften, Laden)
    if (m_cache.valid)
        return;
    const d3::Layout l = d3::layout(m_scene);
    m_cache.valid = true;
    m_cache.outline = l.outline(m_scene, false);
    m_cache.bounds = boundsOf(m_scene);
}

QRectF Object3D::boundsOf(const d3::Scene& scene)
{
    const d3::Layout l = d3::layout(scene);
    const QRectF b = l.outline(scene, true).boundingRect().united(l.outline(scene, false).boundingRect());
    const double pad = std::max(0.5, std::max(b.width(), b.height()) * 0.01);
    return b.adjusted(-pad, -pad, pad, pad);
}

int Object3D::bodyAt(const QPointF& local) const
{
    return bodyAt(m_scene, local);
}

int Object3D::bodyAt(const d3::Scene& scene, const QPointF& local)
{
    const d3::Layout l = d3::layout(scene);
    int best = -1;
    double bestZ = -1e300;
    for (int i = 0; i < l.bodies.size(); ++i) {
        if (!l.bodyOutline(i).contains(local))
            continue;
        // Vorderster: höchster Mittelpunkt in Richtung Kamera
        double z = 0.0;
        for (const d3::Vec3& w : l.bodies[i].support)
            z += w.dot(l.back);
        if (!l.bodies[i].support.isEmpty())
            z /= l.bodies[i].support.size();
        if (z > bestZ) {
            bestZ = z;
            best = i;
        }
    }
    return best;
}

QPainterPath Object3D::localPath() const
{
    update();
    return m_cache.outline;
}

QRectF Object3D::renderBounds() const
{
    update();
    return m_cache.bounds;
}

bool Object3D::hitTest(const QPointF& point, double tolerance, bool) const
{
    bool ok = false;
    const QTransform inv = transform().inverted(&ok);
    if (!ok)
        return false;
    const QPointF local = inv.map(point);
    const QPainterPath outline = localPath();
    if (outline.contains(local))
        return true;
    QPainterPathStroker st;
    st.setWidth(2.0 * tolerance);
    return st.createStroke(outline).contains(local);
}

void Object3D::setStyle(const Style& s)
{
    const std::optional<Color> before = style().fill.representativeColor();
    Style own = s;
    own.stroke.reset();
    DrawObject::setStyle(own);
    const std::optional<Color> after = own.fill.representativeColor();
    if (after && after != before)
        for (d3::Body& b : m_scene.bodies)
            for (d3::Part& p : b.parts)
                p.material.color = *after;
}

QList<PropertyDescriptor> Object3D::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    QList<PropertyDescriptor> list;
    PropertyDescriptor depth;
    depth.id = kDepth;
    depth.label = QObject::tr("Tiefe");
    depth.icon = QStringLiteral("extrude-depth");
    depth.kind = K::Length;
    depth.minimum = 0.1;
    depth.maximum = 2000.0;
    depth.separatorBefore = true;
    list << depth;
    PropertyDescriptor rx;
    rx.id = kRotX;
    rx.label = QObject::tr("Drehung um x");
    rx.kind = K::Angle;
    rx.minimum = -360.0;
    rx.maximum = 360.0;
    PropertyDescriptor ry = rx;
    ry.id = kRotY;
    ry.label = QObject::tr("Drehung um y");
    PropertyDescriptor rz = rx;
    rz.id = kRotZ;
    rz.label = QObject::tr("Drehung um z");
    list << rx << ry << rz;
    PropertyDescriptor bevel;
    bevel.id = kBevel;
    bevel.label = QObject::tr("Abschrägung");
    bevel.kind = K::List;
    bevel.choiceLabels = {QObject::tr("Keine"), QObject::tr("Flach"), QObject::tr("Rund"), QObject::tr("Hohlkehle")};
    bevel.separatorBefore = true;
    PropertyDescriptor bw;
    bw.id = kBevelWidth;
    bw.label = QObject::tr("Breite der Abschrägung");
    bw.kind = K::Length;
    bw.minimum = 0.0;
    bw.maximum = 500.0;
    list << bevel << bw;
    PropertyDescriptor q;
    q.id = kQuality;
    q.label = QObject::tr("Qualität");
    q.kind = K::List;
    q.choiceLabels = {QObject::tr("Entwurf"), QObject::tr("Normal"), QObject::tr("Hoch")};
    q.separatorBefore = true;
    list << q;
    return list;
}

QVariant Object3D::propertyValue(const QString& id) const
{
    const d3::Body* first = m_scene.bodies.isEmpty() ? nullptr : &m_scene.bodies.first();
    if (id == kDepth)
        return first ? first->geometry.depth : 0.0;
    if (id == kRotX)
        return m_scene.rotation.x;
    if (id == kRotY)
        return m_scene.rotation.y;
    if (id == kRotZ)
        return m_scene.rotation.z;
    if (id == kBevel)
        return first ? int(first->geometry.bevel) : 0;
    if (id == kBevelWidth)
        return first ? first->geometry.bevelWidth : 0.0;
    if (id == kQuality)
        return int(m_scene.quality);
    return {};
}

bool Object3D::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == kDepth) {
        for (d3::Body& b : m_scene.bodies)
            b.geometry.depth = std::max(0.1, value.toDouble());
    } else if (id == kRotX) {
        m_scene.rotation.x = value.toDouble();
    } else if (id == kRotY) {
        m_scene.rotation.y = value.toDouble();
    } else if (id == kRotZ) {
        m_scene.rotation.z = value.toDouble();
    } else if (id == kBevel) {
        for (d3::Body& b : m_scene.bodies) {
            b.geometry.bevel = d3::BevelShape(std::clamp(value.toInt(), 0, 3));
            b.geometry.bevelDepth = b.geometry.bevelWidth;
        }
    } else if (id == kBevelWidth) {
        for (d3::Body& b : m_scene.bodies) {
            b.geometry.bevelWidth = std::max(0.0, value.toDouble());
            b.geometry.bevelDepth = b.geometry.bevelWidth;
        }
    } else if (id == kQuality) {
        m_scene.quality = d3::Quality(std::clamp(value.toInt(), 0, 2));
    } else {
        return false;
    }
    m_cache = {};
    return true;
}

void Object3D::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    out[QStringLiteral("scene")] = m_scene.toJson();
    if (!m_sources.isEmpty())
        out[QStringLiteral("sources")] = m_sources;
}

void Object3D::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_scene = d3::Scene::fromJson(in[QStringLiteral("scene")].toObject());
    m_sources = in[QStringLiteral("sources")].toArray();
    m_cache = {};
}

std::unique_ptr<Object3D> Object3D::fromObjects(const QList<const DrawObject*>& objects, double depth)
{
    d3::Scene scene;
    QJsonArray sources;
    QRectF all;
    for (const DrawObject* o : objects) {
        d3::Body body;
        collectParts(*o, body.parts);
        if (body.parts.isEmpty())
            continue;
        body.name = o->typeName();
        scene.bodies << body;
        sources.append(serial::toJson(*o, serial::Ids::Drop));
        all = all.isNull() ? o->boundingRect() : all.united(o->boundingRect());
    }
    if (scene.bodies.isEmpty())
        return nullptr;
    if (depth <= 0.0)
        depth = std::clamp(std::min(all.width(), all.height()) * 0.2, 1.0, 40.0);
    for (d3::Body& b : scene.bodies)
        b.geometry.depth = depth;
    auto out = std::make_unique<Object3D>(scene);
    out->m_sources = sources;
    Style s;
    s.stroke.reset();
    s.fill = Fill::solid(scene.bodies.first().parts.first().material.color);
    out->DrawObject::setStyle(s);
    return out;
}

std::unique_ptr<Object3D> Object3D::primitive(d3::Primitive type, const QPointF& center, double size)
{
    d3::Scene scene;
    d3::Body body;
    body.geometry.shape = d3::Shape::Primitive;
    body.geometry.primitive = type;
    body.geometry.anchor = center;
    body.geometry.size = {size, size, size};
    if (type == d3::Primitive::Torus)
        body.geometry.size.z = size * 0.3;
    d3::Part part;
    part.material = defaultMaterial(Color(200, 60, 40));
    body.parts << part;
    scene.bodies << body;
    // Leicht von oben und von der Seite: ein Würfel von vorn wäre nur ein Quadrat
    if (type != d3::Primitive::Sphere)
        scene.rotation = {-20.0, 30.0, 0.0};
    auto out = std::make_unique<Object3D>(scene);
    Style s;
    s.stroke.reset();
    s.fill = Fill::solid(part.material.color);
    out->DrawObject::setStyle(s);
    return out;
}

} // namespace vek
