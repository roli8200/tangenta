#include "Scene3D.h"

#include "Mesh3D.h"

#include <QColor>
#include <QJsonArray>
#include <QObject>
#include <QtGlobal>

#include <algorithm>
#include <cmath>

namespace vek::d3 {

namespace {

constexpr double kDeg = M_PI / 180.0;

QJsonValue colorJson(const Color& c) { return c.toHex(); }
Color colorFrom(const QJsonValue& v, const Color& fallback) { return Color::fromHex(v.toString()).value_or(fallback); }

QJsonArray vecJson(const Vec3& v) { return {v.x, v.y, v.z}; }
Vec3 vecFrom(const QJsonValue& v, const Vec3& fallback = {})
{
    const QJsonArray a = v.toArray();
    if (a.size() != 3)
        return fallback;
    return {a[0].toDouble(), a[1].toDouble(), a[2].toDouble()};
}

template <typename E>
E enumFrom(const QJsonValue& v, int count, E fallback)
{
    const int i = v.toInt(int(fallback));
    return i >= 0 && i < count ? E(i) : fallback;
}

// Konvexe Hülle (Andrew)
QPolygonF convexHull(QList<QPointF> pts)
{
    std::sort(pts.begin(), pts.end(), [](const QPointF& a, const QPointF& b) { return a.x() < b.x() || (a.x() == b.x() && a.y() < b.y()); });
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() < 3)
        return QPolygonF(pts);
    auto cross = [](const QPointF& o, const QPointF& a, const QPointF& b) { return (a.x() - o.x()) * (b.y() - o.y()) - (a.y() - o.y()) * (b.x() - o.x()); };
    QList<QPointF> h(2 * pts.size());
    int k = 0;
    for (const QPointF& p : pts) {
        while (k >= 2 && cross(h[k - 2], h[k - 1], p) <= 0)
            --k;
        h[k++] = p;
    }
    for (qsizetype i = pts.size() - 2, t = k + 1; i >= 0; --i) {
        while (k >= t && cross(h[k - 2], h[k - 1], pts[i]) <= 0)
            --k;
        h[k++] = pts[i];
    }
    h.resize(k - 1);
    return QPolygonF(h);
}

// Punkte des Profils, fein genug und höchstens etwa maxPoints
QList<QPointF> profilePoints(const QPainterPath& path, int maxPoints)
{
    QList<QPointF> out;
    const double k = 20.0;
    for (const QPolygonF& poly : path.toSubpathPolygons(QTransform::fromScale(k, k)))
        for (const QPointF& p : poly)
            out << p / k;
    if (out.size() > maxPoints) {
        const qsizetype step = (out.size() + maxPoints - 1) / maxPoints;
        QList<QPointF> thin;
        for (qsizetype i = 0; i < out.size(); i += step)
            thin << out[i];
        // Extrempunkte behalten, damit die Hülle stimmt
        const QRectF r = path.boundingRect();
        for (const QPointF& p : out)
            if (std::abs(p.x() - r.left()) < 1e-6 || std::abs(p.x() - r.right()) < 1e-6 || std::abs(p.y() - r.top()) < 1e-6 || std::abs(p.y() - r.bottom()) < 1e-6)
                thin << p;
        out = thin;
    }
    return out;
}

} // namespace

double Vec3::length() const { return std::sqrt(x * x + y * y + z * z); }

Vec3 Vec3::normalized() const
{
    const double l = length();
    return l > 0 ? Vec3{x / l, y / l, z / l} : *this;
}

Mat3 Mat3::rotation(const Vec3& d)
{
    const double a = d.x * kDeg, b = d.y * kDeg, g = d.z * kDeg;
    Mat3 rx, ry, rz;
    rx.m[1][1] = std::cos(a), rx.m[1][2] = -std::sin(a), rx.m[2][1] = std::sin(a), rx.m[2][2] = std::cos(a);
    ry.m[0][0] = std::cos(b), ry.m[0][2] = std::sin(b), ry.m[2][0] = -std::sin(b), ry.m[2][2] = std::cos(b);
    rz.m[0][0] = std::cos(g), rz.m[0][1] = -std::sin(g), rz.m[1][0] = std::sin(g), rz.m[1][1] = std::cos(g);
    return rz * (ry * rx);
}

Mat3 Mat3::axisAngle(const Vec3& axis, double degrees)
{
    const Vec3 u = axis.normalized();
    const double c = std::cos(degrees * kDeg), s = std::sin(degrees * kDeg), t = 1 - c;
    Mat3 r;
    r.m[0][0] = c + u.x * u.x * t, r.m[0][1] = u.x * u.y * t - u.z * s, r.m[0][2] = u.x * u.z * t + u.y * s;
    r.m[1][0] = u.y * u.x * t + u.z * s, r.m[1][1] = c + u.y * u.y * t, r.m[1][2] = u.y * u.z * t - u.x * s;
    r.m[2][0] = u.z * u.x * t - u.y * s, r.m[2][1] = u.z * u.y * t + u.x * s, r.m[2][2] = c + u.z * u.z * t;
    return r;
}

Vec3 Mat3::operator*(const Vec3& v) const
{
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z, m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
}

Mat3 Mat3::operator*(const Mat3& o) const
{
    Mat3 r;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r.m[i][j] = m[i][0] * o.m[0][j] + m[i][1] * o.m[1][j] + m[i][2] * o.m[2][j];
    return r;
}

Mat3 Mat3::transposed() const
{
    Mat3 r;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r.m[i][j] = m[j][i];
    return r;
}

Vec3 Mat3::eulerDegrees() const
{
    const double sy = std::clamp(-m[2][0], -1.0, 1.0);
    const double y = std::asin(sy);
    double x, z;
    if (std::abs(sy) < 0.99999) {
        x = std::atan2(m[2][1], m[2][2]);
        z = std::atan2(m[1][0], m[0][0]);
    } else {
        x = std::atan2(-m[1][2], m[1][1]);
        z = 0.0;
    }
    return {x / kDeg, y / kDeg, z / kDeg};
}

// --- JSON ------------------------------------------------------------------------------

QJsonValue pathToJson(const QPainterPath& path)
{
    QJsonArray a;
    a.append(path.fillRule() == Qt::WindingFill ? 1 : 0);
    for (int i = 0; i < path.elementCount(); ++i) {
        const QPainterPath::Element e = path.elementAt(i);
        a.append(int(e.type));
        a.append(std::round(e.x * 1e4) / 1e4);
        a.append(std::round(e.y * 1e4) / 1e4);
    }
    return a;
}

QPainterPath pathFromJson(const QJsonValue& json)
{
    const QJsonArray a = json.toArray();
    QPainterPath p;
    if (a.isEmpty())
        return p;
    p.setFillRule(a[0].toInt() == 1 ? Qt::WindingFill : Qt::OddEvenFill);
    qsizetype i = 1;
    while (i + 2 < a.size()) {
        const int type = a[i].toInt();
        const QPointF pt(a[i + 1].toDouble(), a[i + 2].toDouble());
        if (type == QPainterPath::CurveToElement && i + 8 < a.size()) {
            const QPointF c2(a[i + 4].toDouble(), a[i + 5].toDouble());
            const QPointF e(a[i + 7].toDouble(), a[i + 8].toDouble());
            p.cubicTo(pt, c2, e);
            i += 9;
            continue;
        }
        if (type == QPainterPath::MoveToElement)
            p.moveTo(pt);
        else
            p.lineTo(pt);
        i += 3;
    }
    return p;
}

QJsonObject Geometry::toJson() const
{
    QJsonObject o{{"shape", int(shape)}, {"depth", depth}};
    if (bevel != BevelShape::None)
        o.insert("bevel", QJsonObject{{"shape", int(bevel)}, {"width", bevelWidth}, {"depth", bevelDepth}, {"back", bevelBack}});
    if (shape == Shape::Inflate)
        o.insert("inflate", QJsonObject{{"amount", inflate}, {"both", bothSides}});
    if (shape == Shape::Revolve)
        o.insert("axis", axis);
    if (shape == Shape::Primitive)
        o.insert("primitive", QJsonObject{{"type", int(primitive)}, {"size", vecJson(size)}, {"rounding", rounding}, {"top", topRadius}});
    if (shape == Shape::Mesh)
        o.insert("mesh", QJsonObject{{"key", mesh}, {"scale", scale}});
    if (shape == Shape::Primitive || shape == Shape::Mesh || shape == Shape::Fire)
        o.insert("anchor", QJsonArray{anchor.x(), anchor.y()});
    if (shape == Shape::Fire)
        o.insert("fire", fire.toJson());
    if (slices > 1)
        o.insert("slices", QJsonObject{{"count", slices}, {"gap", sliceGap}, {"twist", sliceTwist}, {"colors", sliceColors}});
    return o;
}

Geometry Geometry::fromJson(const QJsonObject& j)
{
    Geometry g;
    g.shape = enumFrom(j["shape"], 6, Shape::Extrude);
    g.fire = FireParams::fromJson(j["fire"].toObject());
    g.depth = j["depth"].toDouble(g.depth);
    const QJsonObject sl = j["slices"].toObject();
    if (!sl.isEmpty()) {
        g.slices = std::clamp(sl["count"].toInt(1), 1, 64);
        g.sliceGap = sl["gap"].toDouble(g.sliceGap);
        g.sliceTwist = sl["twist"].toDouble(0.0);
        g.sliceColors = std::clamp(sl["colors"].toInt(0), 0, 2);
    }
    const QJsonObject bv = j["bevel"].toObject();
    if (!bv.isEmpty()) {
        g.bevel = enumFrom(bv["shape"], 4, BevelShape::None);
        g.bevelWidth = bv["width"].toDouble(g.bevelWidth);
        g.bevelDepth = bv["depth"].toDouble(g.bevelDepth);
        g.bevelBack = bv["back"].toBool();
    }
    const QJsonObject inf = j["inflate"].toObject();
    g.inflate = inf["amount"].toDouble(g.inflate);
    g.bothSides = inf["both"].toBool();
    g.axis = j["axis"].toDouble(0.0);
    const QJsonObject pr = j["primitive"].toObject();
    g.primitive = enumFrom(pr["type"], 6, Primitive::Sphere);
    g.size = vecFrom(pr["size"], g.size);
    g.rounding = pr["rounding"].toDouble(0.0);
    g.topRadius = pr["top"].toDouble(0.0);
    const QJsonObject me = j["mesh"].toObject();
    g.mesh = me["key"].toString();
    g.scale = me["scale"].toDouble(1.0);
    const QJsonArray an = j["anchor"].toArray();
    if (an.size() == 2)
        g.anchor = QPointF(an[0].toDouble(), an[1].toDouble());
    return g;
}

QJsonObject FireParams::toJson() const
{
    return {{"height", height}, {"width", width}, {"turbulence", turbulence}, {"temperature", temperature},
            {"intensity", intensity}, {"smoke", smoke}, {"seed", seed}};
}

FireParams FireParams::fromJson(const QJsonObject& j)
{
    FireParams f;
    f.height = std::max(0.1, j["height"].toDouble(f.height));
    f.width = std::max(0.05, j["width"].toDouble(f.width));
    f.turbulence = std::clamp(j["turbulence"].toDouble(f.turbulence), 0.0, 100.0);
    f.temperature = std::clamp(j["temperature"].toDouble(f.temperature), 800.0, 12000.0);
    f.intensity = std::clamp(j["intensity"].toDouble(f.intensity), 0.0, 1000.0);
    f.smoke = std::clamp(j["smoke"].toDouble(f.smoke), 0.0, 100.0);
    f.seed = j["seed"].toInt(f.seed);
    return f;
}

QString Texture::kindName(Kind k)
{
    static const char* const names[] = {
        QT_TRANSLATE_NOOP("QObject", "Keine"),       QT_TRANSLATE_NOOP("QObject", "Bild"),
        QT_TRANSLATE_NOOP("QObject", "Karo"),        QT_TRANSLATE_NOOP("QObject", "Streifen"),
        QT_TRANSLATE_NOOP("QObject", "Holz"),        QT_TRANSLATE_NOOP("QObject", "Marmor"),
        QT_TRANSLATE_NOOP("QObject", "Rauschen"),    QT_TRANSLATE_NOOP("QObject", "Gebürstet"),
        QT_TRANSLATE_NOOP("QObject", "Granit"),      QT_TRANSLATE_NOOP("QObject", "Beton"),
        QT_TRANSLATE_NOOP("QObject", "Ziegel"),      QT_TRANSLATE_NOOP("QObject", "Fliesen"),
        QT_TRANSLATE_NOOP("QObject", "Sechsecke"),   QT_TRANSLATE_NOOP("QObject", "Terrazzo"),
        QT_TRANSLATE_NOOP("QObject", "Kork"),        QT_TRANSLATE_NOOP("QObject", "Leder"),
        QT_TRANSLATE_NOOP("QObject", "Gewebe"),      QT_TRANSLATE_NOOP("QObject", "Carbon"),
        QT_TRANSLATE_NOOP("QObject", "Hammerschlag"), QT_TRANSLATE_NOOP("QObject", "Rost"),
        QT_TRANSLATE_NOOP("QObject", "Metallic-Flitter"), QT_TRANSLATE_NOOP("QObject", "Dielen"),
        QT_TRANSLATE_NOOP("QObject", "Riffelblech"), QT_TRANSLATE_NOOP("QObject", "Putz"),
        QT_TRANSLATE_NOOP("QObject", "Tarnmuster"),  QT_TRANSLATE_NOOP("QObject", "Punkte"),
        QT_TRANSLATE_NOOP("QObject", "Wellen"),      QT_TRANSLATE_NOOP("QObject", "Wolken"),
        QT_TRANSLATE_NOOP("QObject", "Lava"),        QT_TRANSLATE_NOOP("QObject", "Schuppen"),
        QT_TRANSLATE_NOOP("QObject", "Fischgrät"),   QT_TRANSLATE_NOOP("QObject", "Korbgeflecht"),
        QT_TRANSLATE_NOOP("QObject", "Lochblech"),   QT_TRANSLATE_NOOP("QObject", "Malachit")};
    static_assert(sizeof(names) / sizeof(names[0]) == int(Kind::Count));
    const int i = int(k);
    return i >= 0 && i < int(Kind::Count) ? QObject::tr(names[i]) : QString();
}

QJsonObject Texture::toJson() const
{
    QJsonObject o{{"kind", int(kind)}, {"mapping", int(mapping)}, {"scale", scale}, {"color2", colorJson(color2)},
                  {"color3", colorJson(color3)}, {"bump", bump}};
    if (!image.isEmpty())
        o.insert("image", image);
    if (!normalMap.isEmpty())
        o.insert("normalMap", normalMap), o.insert("normalStrength", normalStrength);
    if (!roughnessMap.isEmpty())
        o.insert("roughnessMap", roughnessMap);
    if (!metalMap.isEmpty())
        o.insert("metalMap", metalMap);
    if (!rect.isEmpty())
        o.insert("rect", QJsonArray{rect.x(), rect.y(), rect.width(), rect.height()});
    return o;
}

Texture Texture::fromJson(const QJsonObject& j)
{
    Texture t;
    t.kind = enumFrom(j["kind"], int(Texture::Kind::Count), Texture::Kind::None);
    t.mapping = enumFrom(j["mapping"], 5, Texture::Mapping::Planar);
    t.image = j["image"].toString();
    t.normalMap = j["normalMap"].toString();
    t.normalStrength = j["normalStrength"].toDouble(100.0);
    t.roughnessMap = j["roughnessMap"].toString();
    t.metalMap = j["metalMap"].toString();
    t.color3 = colorFrom(j["color3"], t.color3);
    const QJsonArray r = j["rect"].toArray();
    if (r.size() == 4)
        t.rect = QRectF(r[0].toDouble(), r[1].toDouble(), r[2].toDouble(), r[3].toDouble());
    t.scale = j["scale"].toDouble(t.scale);
    t.color2 = colorFrom(j["color2"], t.color2);
    t.bump = j["bump"].toDouble(0.0);
    return t;
}

QList<const char*> Material::presetNames()
{
    return {QT_TRANSLATE_NOOP("QObject", "Kunststoff glänzend"), QT_TRANSLATE_NOOP("QObject", "Kunststoff matt"),
            QT_TRANSLATE_NOOP("QObject", "Gummi"),               QT_TRANSLATE_NOOP("QObject", "Keramik"),
            QT_TRANSLATE_NOOP("QObject", "Chrom"),               QT_TRANSLATE_NOOP("QObject", "Gold"),
            QT_TRANSLATE_NOOP("QObject", "Kupfer"),              QT_TRANSLATE_NOOP("QObject", "Aluminium gebürstet"),
            QT_TRANSLATE_NOOP("QObject", "Glas"),                QT_TRANSLATE_NOOP("QObject", "Glas getönt"),
            QT_TRANSLATE_NOOP("QObject", "Milchglas"),           QT_TRANSLATE_NOOP("QObject", "Holz"),
            QT_TRANSLATE_NOOP("QObject", "Marmor"),              QT_TRANSLATE_NOOP("QObject", "Leuchtend"),
            QT_TRANSLATE_NOOP("QObject", "Diamant")};
}

Material Material::preset(int index, const Material& current)
{
    Material m;
    m.color = current.color;
    m.side = current.side;
    m.texture = current.texture;
    if (m.texture.kind != Texture::Kind::Image)
        m.texture = Texture();
    switch (index) {
    case 0: m.gloss = 70, m.roughness = 15; break;
    case 1: m.gloss = 15, m.roughness = 70; break;
    case 2: m.gloss = 5, m.roughness = 90; break;
    case 3: m.gloss = 80, m.roughness = 8, m.reflection = 6; break;
    // Metallfarben = gemessene Reflexion senkrecht zur Fläche (F0, sRGB)
    case 4: m.color = Color(198, 200, 202), m.gloss = 100, m.roughness = 2, m.metal = 100; break;
    case 5: m.color = Color(255, 226, 155), m.gloss = 100, m.roughness = 10, m.metal = 100; break;
    case 6: m.color = Color(250, 209, 194), m.gloss = 100, m.roughness = 18, m.metal = 100; break;
    case 7:
        m.color = Color(232, 234, 236), m.gloss = 80, m.roughness = 35, m.metal = 100, m.anisotropy = 80;
        m.texture.kind = Texture::Kind::Brushed, m.texture.mapping = Texture::Mapping::Box;
        m.texture.color2 = Color(192, 195, 199), m.texture.scale = 40;
        break;
    case 8: m.color = Color(250, 252, 255), m.gloss = 100, m.roughness = 1, m.transparency = 95, m.ior = 1.5; break;
    case 9: m.gloss = 100, m.roughness = 1, m.transparency = 90, m.ior = 1.5; break;
    case 10: m.color = Color(245, 248, 250), m.gloss = 40, m.roughness = 45, m.transparency = 80, m.ior = 1.45; break;
    case 11:
        m.color = Color(176, 112, 62), m.gloss = 30, m.roughness = 45;
        m.texture.kind = Texture::Kind::Wood, m.texture.mapping = Texture::Mapping::Box;
        m.texture.color2 = Color(120, 70, 35), m.texture.scale = 25, m.texture.bump = 20;
        break;
    case 12:
        m.color = Color(240, 238, 232), m.gloss = 85, m.roughness = 6, m.reflection = 8;
        m.texture.kind = Texture::Kind::Marble, m.texture.mapping = Texture::Mapping::Box;
        m.texture.color2 = Color(110, 110, 118), m.texture.scale = 35;
        break;
    case 13: m.gloss = 20, m.roughness = 50, m.glow = 70; break;
    case 14:
        m.color = Color(255, 255, 255), m.gloss = 100, m.roughness = 0, m.transparency = 100, m.ior = 2.42;
        m.dispersion = 44;
        break;
    default: return current;
    }
    return m;
}

QJsonObject Material::toJson() const
{
    QJsonObject o{{"color", colorJson(color)}, {"gloss", gloss}, {"roughness", roughness}, {"metal", metal},
                  {"reflection", reflection}, {"transparency", transparency}, {"ior", ior}, {"glow", glow}};
    if (side)
        o.insert("side", colorJson(*side));
    if (anisotropy != 0.0)
        o.insert("anisotropy", anisotropy);
    if (dispersion != 0.0)
        o.insert("dispersion", dispersion);
    if (translucency != 0.0)
        o.insert("translucency", translucency), o.insert("scatterDistance", scatterDistance);
    if (texture.kind != Texture::Kind::None)
        o.insert("texture", texture.toJson());
    return o;
}

Material Material::fromJson(const QJsonObject& j)
{
    Material m;
    m.color = colorFrom(j["color"], m.color);
    if (j.contains("side"))
        m.side = colorFrom(j["side"], m.color);
    m.gloss = j["gloss"].toDouble(m.gloss);
    m.roughness = j["roughness"].toDouble(m.roughness);
    m.metal = j["metal"].toDouble(0.0);
    m.reflection = j["reflection"].toDouble(0.0);
    m.transparency = j["transparency"].toDouble(0.0);
    m.ior = j["ior"].toDouble(1.5);
    m.glow = j["glow"].toDouble(0.0);
    m.anisotropy = j["anisotropy"].toDouble(0.0);
    m.dispersion = j["dispersion"].toDouble(0.0);
    m.translucency = j["translucency"].toDouble(0.0);
    m.scatterDistance = j["scatterDistance"].toDouble(3.0);
    m.texture = Texture::fromJson(j["texture"].toObject());
    return m;
}

QJsonObject Part::toJson() const
{
    QJsonObject o{{"material", material.toJson()}};
    if (!profile.isEmpty())
        o.insert("profile", pathToJson(profile));
    if (!name.isEmpty())
        o.insert("name", name);
    return o;
}

Part Part::fromJson(const QJsonObject& j)
{
    Part p;
    p.profile = pathFromJson(j["profile"]);
    p.material = Material::fromJson(j["material"].toObject());
    p.name = j["name"].toString();
    return p;
}

bool operator==(const Part& a, const Part& b)
{
    return a.material == b.material && a.name == b.name && a.profile == b.profile && a.profile.fillRule() == b.profile.fillRule();
}

QJsonObject Body::toJson() const
{
    QJsonArray ps;
    for (const Part& p : parts)
        ps.append(p.toJson());
    QJsonObject o{{"parts", ps}, {"geometry", geometry.toJson()}, {"offset", vecJson(offset)}, {"rotation", vecJson(rotation)}};
    if (!castShadow)
        o.insert("castShadow", false);
    if (!receiveShadow)
        o.insert("receiveShadow", false);
    if (!name.isEmpty())
        o.insert("name", name);
    if (combine != Combine::None) {
        QJsonObject k{{"op", int(combine)}};
        if (blend > 0.0)
            k.insert("blend", blend);
        if (open > 0)
            k.insert("open", open);
        if (close > 0)
            k.insert("close", close);
        o.insert("combine", k);
    }
    return o;
}

Body Body::fromJson(const QJsonObject& j)
{
    Body b;
    for (const QJsonValue& v : j["parts"].toArray())
        b.parts << Part::fromJson(v.toObject());
    b.geometry = Geometry::fromJson(j["geometry"].toObject());
    b.offset = vecFrom(j["offset"]);
    b.rotation = vecFrom(j["rotation"]);
    b.castShadow = j["castShadow"].toBool(true);
    b.receiveShadow = j["receiveShadow"].toBool(true);
    b.name = j["name"].toString();
    const QJsonObject k = j["combine"].toObject();
    if (!k.isEmpty()) {
        b.combine = Combine(std::clamp(k["op"].toInt(0), 0, 3));
        b.blend = std::max(0.0, k["blend"].toDouble(0.0));
        b.open = std::clamp(k["open"].toInt(0), 0, 6);
        b.close = std::clamp(k["close"].toInt(0), 0, 6);
    }
    return b;
}

Vec3 Light::direction() const
{
    const double a = azimuth * kDeg, e = elevation * kDeg;
    return Vec3{std::cos(e) * std::cos(a), -std::cos(e) * std::sin(a), std::sin(e)}.normalized();
}

QJsonObject Light::toJson() const
{
    QJsonObject o{{"azimuth", azimuth}, {"elevation", elevation}, {"color", colorJson(color)}, {"intensity", intensity},
                  {"shadows", shadows}, {"softness", softness}};
    if (kind != LightKind::Point)
        o.insert("kind", kind == LightKind::Tube ? "tube" : "panel");
    if (distance > 0.0)
        o.insert("distance", distance);
    if (kind != LightKind::Point || distance > 0.0)
        o.insert("size", size), o.insert("size2", size2);
    if (spotAngle > 0.0)
        o.insert("spotAngle", spotAngle), o.insert("spotSoftness", spotSoftness);
    if (temperature > 0.0)
        o.insert("temperature", temperature);
    return o;
}

namespace {
double planckX(double t)
{
    if (t <= 4000.0)
        return -0.2661239e9 / (t * t * t) - 0.2343589e6 / (t * t) + 0.8776956e3 / t + 0.179910;
    return -3.0258469e9 / (t * t * t) + 2.1070379e6 / (t * t) + 0.2226347e3 / t + 0.240390;
}
} // namespace

Vec3 kelvinToLinear(double kelvin)
{
    // Planck-Kurve nach Kim et al. (CIE xy), dann XYZ -> lineares sRGB, Helligkeit (Y) 1
    const double t = std::clamp(kelvin, 1667.0, 25000.0);
    const double x = planckX(t);
    double y;
    if (t <= 2222.0)
        y = -1.1063814 * x * x * x - 1.34811020 * x * x + 2.18555832 * x - 0.20219683;
    else if (t <= 4000.0)
        y = -0.9549476 * x * x * x - 1.37418593 * x * x + 2.09137015 * x - 0.16748867;
    else
        y = 3.0817580 * x * x * x - 5.87338670 * x * x + 3.75112997 * x - 0.37001483;
    const double X = x / y, Y = 1.0, Z = (1.0 - x - y) / y;
    Vec3 rgb{3.2406 * X - 1.5372 * Y - 0.4986 * Z, -0.9689 * X + 1.8758 * Y + 0.0415 * Z, 0.0557 * X - 0.2040 * Y + 1.0570 * Z};
    rgb = {std::max(0.0, rgb.x), std::max(0.0, rgb.y), std::max(0.0, rgb.z)};
    const double l = 0.2126 * rgb.x + 0.7152 * rgb.y + 0.0722 * rgb.z;
    return l > 0.0 ? rgb * (1.0 / l) : Vec3{1.0, 1.0, 1.0};
}

Color Light::shownColor() const
{
    if (temperature <= 0.0)
        return color;
    const Vec3 k = kelvinToLinear(temperature);
    auto lin = [](int c) {
        const double s = c / 255.0;
        return s <= 0.04045 ? s / 12.92 : std::pow((s + 0.055) / 1.055, 2.4);
    };
    double r = lin(color.r) * k.x, g = lin(color.g) * k.y, b = lin(color.b) * k.z;
    const double m = std::max({r, g, b, 1e-9});
    if (m > 1.0)
        r /= m, g /= m, b /= m;
    auto enc = [](double v) {
        v = std::clamp(v, 0.0, 1.0);
        return int(std::lround((v <= 0.0031308 ? 12.92 * v : 1.055 * std::pow(v, 1.0 / 2.4) - 0.055) * 255.0));
    };
    return Color(enc(r), enc(g), enc(b));
}

QList<const char*> Light::presetNames()
{
    return {QT_TRANSLATE_NOOP("QObject", "Studio-Scheinwerfer"), QT_TRANSLATE_NOOP("QObject", "Softbox"),
            QT_TRANSLATE_NOOP("QObject", "Neonröhre"),           QT_TRANSLATE_NOOP("QObject", "LED-Licht indirekt"),
            QT_TRANSLATE_NOOP("QObject", "Glühbirne"),           QT_TRANSLATE_NOOP("QObject", "Sonnenlicht direkt"),
            QT_TRANSLATE_NOOP("QObject", "Sonnenlicht bewölkt"), QT_TRANSLATE_NOOP("QObject", "Sonne hinter Nebel"),
            QT_TRANSLATE_NOOP("QObject", "Morgenlicht"),         QT_TRANSLATE_NOOP("QObject", "Abendlicht")};
}

void Light::applyPreset(int index, Light& l, Environment& env)
{
    const bool sun = index >= 5;
    l.color = Color(255, 255, 255);
    l.spotAngle = 0.0;
    l.shadows = true;
    switch (index) {
    case 0: // Scheinwerfer mit Fresnel-Linse: kleine Quelle, Lichtkegel
        l.kind = LightKind::Point, l.distance = 700, l.size = 80, l.spotAngle = 35, l.spotSoftness = 35, l.temperature = 5600,
        l.intensity = 110;
        break;
    case 1: l.kind = LightKind::Panel, l.distance = 600, l.size = 500, l.size2 = 500, l.temperature = 5600, l.intensity = 95; break;
    case 2: l.kind = LightKind::Tube, l.distance = 350, l.size = 600, l.size2 = 26, l.temperature = 4300, l.intensity = 80; break;
    case 3: l.kind = LightKind::Panel, l.distance = 450, l.size = 1000, l.size2 = 160, l.temperature = 3200, l.intensity = 70; break;
    case 4: l.kind = LightKind::Point, l.distance = 400, l.size = 60, l.temperature = 2700, l.intensity = 85; break;
    case 5: l.kind = LightKind::Point, l.distance = 0, l.softness = 2, l.temperature = 5500, l.intensity = 120; break;
    case 6: l.kind = LightKind::Point, l.distance = 0, l.softness = 100, l.temperature = 6500, l.intensity = 35; break;
    case 7: l.kind = LightKind::Point, l.distance = 0, l.softness = 40, l.temperature = 5000, l.intensity = 60; break;
    case 8: // tief stehende Sonne von links
        l.kind = LightKind::Point, l.distance = 0, l.softness = 4, l.temperature = 3600, l.intensity = 100, l.azimuth = 165,
        l.elevation = 30;
        break;
    case 9: // tief stehende Sonne von rechts
        l.kind = LightKind::Point, l.distance = 0, l.softness = 5, l.temperature = 2600, l.intensity = 90, l.azimuth = 15,
        l.elevation = 25;
        break;
    default: return;
    }
    if (sun) {
        env.hdri.clear();
        env.kind = Environment::Kind::Sky;
        const double turbidity[] = {2.5, 6.0, 9.0, 3.0, 4.5};
        const double overcast[] = {0.0, 85.0, 45.0, 0.0, 5.0};
        env.turbidity = turbidity[index - 5];
        env.overcast = overcast[index - 5];
    }
}

Light Light::fromJson(const QJsonObject& j)
{
    Light l;
    l.azimuth = j["azimuth"].toDouble(l.azimuth);
    l.elevation = j["elevation"].toDouble(l.elevation);
    l.color = colorFrom(j["color"], l.color);
    l.intensity = j["intensity"].toDouble(l.intensity);
    l.shadows = j["shadows"].toBool(true);
    l.softness = j["softness"].toDouble(l.softness);
    const QString kind = j["kind"].toString();
    l.kind = kind == QLatin1String("tube") ? LightKind::Tube : (kind == QLatin1String("panel") ? LightKind::Panel : LightKind::Point);
    l.distance = j["distance"].toDouble(0.0);
    l.size = j["size"].toDouble(l.size);
    l.size2 = j["size2"].toDouble(l.size2);
    l.spotAngle = j["spotAngle"].toDouble(0.0);
    l.spotSoftness = j["spotSoftness"].toDouble(l.spotSoftness);
    l.temperature = j["temperature"].toDouble(0.0);
    return l;
}

QJsonObject Camera::toJson() const
{
    return {{"distance", distance}, {"yaw", yaw},     {"pitch", pitch}, {"orthographic", orthographic},
            {"aperture", aperture}, {"focus", focus}, {"bloom", bloom}, {"glare", glare}};
}

Camera Camera::fromJson(const QJsonObject& j)
{
    Camera c;
    c.distance = j["distance"].toDouble(c.distance);
    c.yaw = j["yaw"].toDouble(0.0);
    c.pitch = j["pitch"].toDouble(0.0);
    c.orthographic = j["orthographic"].toBool();
    c.aperture = j["aperture"].toDouble(0.0);
    c.focus = j["focus"].toDouble(0.0);
    c.bloom = j["bloom"].toDouble(c.bloom);
    c.glare = j["glare"].toDouble(0.0);
    return c;
}

QJsonObject Environment::toJson() const
{
    QJsonObject o{{"sky", colorJson(sky)}, {"horizon", colorJson(horizon)}, {"ambient", ambient}, {"groundShadow", groundShadow},
            {"shadowOpacity", shadowOpacity}, {"groundGap", groundGap}, {"occlusion", occlusion},
            {"hdri", hdri}, {"hdriRotation", hdriRotation}, {"hdriIntensity", hdriIntensity}};
    if (kind == Kind::Sky)
        o.insert("kind", "sky"), o.insert("turbidity", turbidity), o.insert("overcast", overcast);
    return o;
}

Environment Environment::fromJson(const QJsonObject& j)
{
    Environment e;
    e.sky = colorFrom(j["sky"], e.sky);
    e.horizon = colorFrom(j["horizon"], e.horizon);
    e.ambient = j["ambient"].toDouble(e.ambient);
    e.groundShadow = j["groundShadow"].toBool(true);
    e.shadowOpacity = j["shadowOpacity"].toDouble(e.shadowOpacity);
    e.groundGap = j["groundGap"].toDouble(0.0);
    e.occlusion = j["occlusion"].toBool(true);
    e.hdri = j["hdri"].toString();
    e.hdriRotation = j["hdriRotation"].toDouble(0.0);
    e.hdriIntensity = j["hdriIntensity"].toDouble(100.0);
    e.kind = j["kind"].toString() == QLatin1String("sky") ? Kind::Sky : Kind::Studio;
    e.turbidity = j["turbidity"].toDouble(3.0);
    e.overcast = j["overcast"].toDouble(0.0);
    return e;
}

QList<Light> Scene::defaultLights()
{
    Light key;
    Light fill;
    fill.azimuth = -40.0;
    fill.elevation = 25.0;
    fill.intensity = 35.0;
    fill.shadows = false;
    return {key, fill};
}

QJsonObject Scene::toJson() const
{
    QJsonArray bs, ls;
    for (const Body& b : bodies)
        bs.append(b.toJson());
    for (const Light& l : lights)
        ls.append(l.toJson());
    return {{"bodies", bs},        {"rotation", vecJson(rotation)}, {"position", vecJson(position)}, {"camera", camera.toJson()},
            {"lights", ls},        {"environment", environment.toJson()}, {"quality", int(quality)},
            {"mutualShadows", mutualShadows}, {"output", output.toJson()}};
}

QJsonObject PrintOutput::toJson() const
{
    return {{"mode", int(mode)}, {"dpi", dpi}, {"samples", samples}, {"sharpEdges", sharpEdges}};
}

PrintOutput PrintOutput::fromJson(const QJsonObject& j)
{
    PrintOutput o;
    o.mode = enumFrom(j["mode"], 2, PrintOutput::Mode::Raster);
    o.dpi = std::clamp(j["dpi"].toDouble(o.dpi), 72.0, 2400.0);
    o.samples = std::clamp(j["samples"].toInt(o.samples), 0, 4096);
    o.sharpEdges = j["sharpEdges"].toBool(o.sharpEdges);
    return o;
}

Scene Scene::fromJson(const QJsonObject& j)
{
    Scene s;
    for (const QJsonValue& v : j["bodies"].toArray())
        s.bodies << Body::fromJson(v.toObject());
    s.rotation = vecFrom(j["rotation"]);
    s.position = vecFrom(j["position"]);
    s.camera = Camera::fromJson(j["camera"].toObject());
    if (j.contains("lights")) {
        s.lights.clear();
        for (const QJsonValue& v : j["lights"].toArray())
            s.lights << Light::fromJson(v.toObject());
    }
    s.environment = Environment::fromJson(j["environment"].toObject());
    s.quality = enumFrom(j["quality"], 3, Quality::Normal);
    s.mutualShadows = j["mutualShadows"].toBool(true);
    s.output = PrintOutput::fromJson(j["output"].toObject());
    return s;
}

// --- Lage im Raum ------------------------------------------------------------------------

QList<SliceFrame> sliceFrames(const Geometry& g, const Vec3& mn, const Vec3& mx)
{
    QList<SliceFrame> out;
    const int n = std::clamp(g.slices, 1, 64);
    if (n <= 1 || g.shape == Shape::Mesh || g.shape == Shape::Fire || mx.y <= mn.y)
        return out;
    const double hgt = (mx.y - mn.y) / n;
    const Vec3 center = (mn + mx) * 0.5;
    for (int i = 0; i < n; ++i) {
        SliceFrame f;
        f.y0 = mn.y + i * hgt;
        f.y1 = f.y0 + hgt;
        f.shift = (i - (n - 1) / 2.0) * std::max(0.0, g.sliceGap);
        f.twist = i * g.sliceTwist;
        f.center = center;
        out << f;
    }
    return out;
}

Color sliceColor(const Color& base, int mode, int i, int n)
{
    if (mode == 0 || n <= 1)
        return base;
    QColor c = base.toQColor();
    float h, s, v, a;
    c.getHsvF(&h, &s, &v, &a);
    if (mode == 2) {
        const float k = 1.0f - 0.55f * float(i) / float(n - 1);
        return Color::fromQColor(QColor::fromHsvF(std::max(0.0f, h), s, v * k));
    }
    if (s < 0.25f)
        s = 0.75f, v = std::max(v, 0.85f), h = 0.0f;
    float hue = std::max(0.0f, h) + 0.78f * float(i) / float(n - 1);
    hue -= std::floor(hue);
    return Color::fromQColor(QColor::fromHsvF(hue, s, v));
}

bool fireFromProfile(const Body& body)
{
    if (body.geometry.shape != Shape::Fire)
        return false;
    for (const Part& p : body.parts)
        if (!p.profile.isEmpty())
            return true;
    return false;
}

void fireBounds(const Body& body, const BodyFrame& frame, Vec3* worldMin, Vec3* worldMax)
{
    const FireParams& f = body.geometry.fire;
    Vec3 lo{1e300, 1e300, 1e300}, hi{-1e300, -1e300, -1e300};
    for (int k = 0; k < 8; ++k) {
        const Vec3 w = frame.toWorld({(k & 1) ? frame.localMax.x : frame.localMin.x, (k & 2) ? frame.localMax.y : frame.localMin.y,
                                      (k & 4) ? frame.localMax.z : frame.localMin.z});
        lo = {std::min(lo.x, w.x), std::min(lo.y, w.y), std::min(lo.z, w.z)};
        hi = {std::max(hi.x, w.x), std::max(hi.y, w.y), std::max(hi.z, w.z)};
    }
    // Flammen steigen auf der Seite nach oben (-y), wirbeln seitlich; Rauch steigt weiter und breitet sich aus
    const double H = std::max(f.height, 0.1);
    const double smoke = std::clamp(f.smoke, 0.0, 100.0) / 100.0;
    const double spread = H * (0.12 + 0.3 * std::clamp(f.turbulence, 0.0, 100.0) / 100.0) + H * 0.45 * smoke;
    const double rise = H * 1.25 + H * 2.2 * smoke;
    lo = {lo.x - spread, lo.y - rise, lo.z - spread};
    hi = {hi.x + spread, hi.y + H * 0.08, hi.z + spread};
    if (worldMin)
        *worldMin = lo;
    if (worldMax)
        *worldMax = hi;
}

void bodyExtent(const Body& body, Vec3* localMin, Vec3* localMax, Vec3* restShift, QList<Vec3>* support)
{
    const Geometry& g = body.geometry;
    QRectF bounds;
    QList<QPointF> pts;
    if (g.shape == Shape::Extrude || g.shape == Shape::Inflate || g.shape == Shape::Revolve || fireFromProfile(body)) {
        for (const Part& p : body.parts) {
            bounds = bounds.isNull() ? p.profile.boundingRect() : bounds.united(p.profile.boundingRect());
            if (support)
                pts << profilePoints(p.profile, 400);
        }
    }
    Vec3 mn, mx, shift;
    QList<Vec3> sup;
    switch (g.shape) {
    case Shape::Extrude:
    case Shape::Inflate: {
        const double h = std::max(g.depth, 0.01) / 2.0;
        mn = {bounds.left(), bounds.top(), -h};
        mx = {bounds.right(), bounds.bottom(), h};
        shift = {0.0, 0.0, h};
        for (const QPointF& p : pts)
            sup << Vec3{p.x(), p.y(), -h} << Vec3{p.x(), p.y(), h};
        break;
    }
    case Shape::Revolve: {
        const double ax = bounds.left() + g.axis * bounds.width();
        const double r = std::max(ax - bounds.left(), bounds.right() - ax);
        mn = {ax - r, bounds.top(), -r};
        mx = {ax + r, bounds.bottom(), r};
        shift = {0.0, 0.0, r};
        for (const QPointF& p : pts) {
            const double rr = std::abs(p.x() - ax);
            for (int i = 0; i < 16; ++i) {
                const double a = i * M_PI / 8.0;
                sup << Vec3{ax + rr * std::cos(a), p.y(), rr * std::sin(a)};
            }
        }
        break;
    }
    case Shape::Primitive: {
        Vec3 h = g.size * 0.5;
        if (g.primitive == Primitive::Sphere)
            h = {h.x, h.x, h.x};
        else if (g.primitive == Primitive::Cylinder || g.primitive == Primitive::Cone || g.primitive == Primitive::Capsule)
            h = {h.x, h.y, h.x};
        else if (g.primitive == Primitive::Torus)
            h = {h.x, h.x, std::min(h.z, h.x)};
        mn = -h;
        mx = h;
        shift = {g.anchor.x(), g.anchor.y(), h.z};
        if (support) {
            const int n = 24;
            for (int i = 0; i < n; ++i) {
                const double a = i * 2.0 * M_PI / n;
                const double c = std::cos(a), s = std::sin(a);
                switch (g.primitive) {
                case Primitive::Sphere:
                    for (int k = -2; k <= 2; ++k) {
                        const double phi = k * M_PI / 6.0;
                        sup << Vec3{h.x * c * std::cos(phi), h.x * std::sin(phi), h.x * s * std::cos(phi)};
                    }
                    sup << Vec3{0, -h.x, 0} << Vec3{0, h.x, 0};
                    break;
                case Primitive::Torus:
                    sup << Vec3{h.x * c, h.x * s, 0} << Vec3{(h.x - 2 * h.z) * c, (h.x - 2 * h.z) * s, 0}
                        << Vec3{(h.x - h.z) * c, (h.x - h.z) * s, h.z} << Vec3{(h.x - h.z) * c, (h.x - h.z) * s, -h.z};
                    break;
                case Primitive::Box:
                    break;
                default:
                    sup << Vec3{h.x * c, -h.y, h.x * s} << Vec3{h.x * c, h.y, h.x * s};
                    if (g.primitive == Primitive::Capsule)
                        sup << Vec3{0, -h.y, 0} << Vec3{0, h.y, 0};
                    break;
                }
            }
            if (g.primitive == Primitive::Box)
                for (int i = 0; i < 8; ++i)
                    sup << Vec3{(i & 1) ? h.x : -h.x, (i & 2) ? h.y : -h.y, (i & 4) ? h.z : -h.z};
        }
        break;
    }
    case Shape::Fire: {
        // Quelle: Profilfläche in der Tiefe (wie Extrudieren) oder waagrechte Scheibe um den Anker (wie ein Docht)
        if (fireFromProfile(body)) {
            const double h = std::max(g.depth, 0.01) / 2.0;
            mn = {bounds.left(), bounds.top(), -h};
            mx = {bounds.right(), bounds.bottom(), h};
            shift = {0.0, 0.0, h};
        } else {
            const double r = std::max(g.fire.width, 0.05) / 2.0;
            mn = {-r, -r, -r};
            mx = {r, r, r};
            shift = {g.anchor.x(), g.anchor.y(), r};
        }
        break;
    }
    case Shape::Mesh: {
        const std::shared_ptr<const Mesh> mesh = meshpool::mesh(g.mesh);
        if (mesh && !mesh->positions.isEmpty()) {
            mn = mesh->minimum * g.scale;
            mx = mesh->maximum * g.scale;
            if (support) {
                const qsizetype count = mesh->positions.size() / 3;
                const qsizetype step = std::max<qsizetype>(1, count / 3000);
                for (qsizetype i = 0; i < count; i += step)
                    sup << Vec3{mesh->positions[3 * i], mesh->positions[3 * i + 1], mesh->positions[3 * i + 2]} * g.scale;
            }
        } else {
            mn = {-1, -1, -1};
            mx = {1, 1, 1};
        }
        shift = {g.anchor.x(), g.anchor.y(), mx.z};
        break;
    }
    }
    // Geschnitten: höher um die Fugen, bei Drehung rundum so weit wie die äusserste Ecke
    const QList<SliceFrame> slices = sliceFrames(g, mn, mx);
    if (!slices.isEmpty()) {
        const double grow = slices.last().shift;
        if (support) {
            QList<Vec3> moved;
            for (const Vec3& p : sup)
                for (const SliceFrame& f : slices)
                    if (p.y >= f.y0 - 1e-9 && p.y <= f.y1 + 1e-9) {
                        const double a = f.twist * kDeg, ca = std::cos(a), sa = std::sin(a);
                        const double x = p.x - f.center.x, z = p.z - f.center.z;
                        moved << Vec3{f.center.x + ca * x + sa * z, p.y + f.shift, f.center.z - sa * x + ca * z};
                        break;
                    }
            sup = moved;
        }
        if (g.sliceTwist != 0.0) {
            const Vec3 c0 = (mn + mx) * 0.5;
            const double r = std::hypot(std::max(mx.x - c0.x, c0.x - mn.x), std::max(mx.z - c0.z, c0.z - mn.z));
            mn.x = c0.x - r, mx.x = c0.x + r, mn.z = c0.z - r, mx.z = c0.z + r;
            if (g.shape != Shape::Primitive)
                shift.z = std::max(shift.z, r);
        }
        mn.y -= grow;
        mx.y += grow;
    }
    if (localMin)
        *localMin = mn;
    if (localMax)
        *localMax = mx;
    if (restShift)
        *restShift = shift;
    if (support)
        *support = sup;
}

QList<bool> visibleBodies(const Scene& scene)
{
    QList<bool> out;
    QList<bool> frames; // offene Klammern: zählt ihr Inhalt sichtbar
    for (const Body& b : scene.bodies) {
        if (b.geometry.shape == Shape::Mesh || b.geometry.shape == Shape::Fire) {
            out << true;
            continue;
        }
        if (b.combine == Combine::None)
            frames.clear();
        const bool additive = b.combine == Combine::None || b.combine == Combine::Weld;
        for (int i = 0; i < b.open; ++i)
            frames << ((frames.isEmpty() || frames.last()) && (i > 0 || additive));
        if (b.open > 0)
            out << frames.last();
        else
            out << ((frames.isEmpty() || frames.last()) && additive);
        for (int i = 0; i < b.close && !frames.isEmpty(); ++i)
            frames.removeLast();
    }
    return out;
}

void joinBodies(QList<Body>& bodies)
{
    // Gruppen: ab einem eigenständigen Körper ausserhalb von Klammern
    QList<std::pair<int, int>> groups;
    int depth = 0;
    for (int i = 0; i < bodies.size(); ++i) {
        if (bodies[i].combine == Combine::None && depth == 0)
            groups << std::pair<int, int>(i, i);
        else if (!groups.isEmpty())
            groups.last().second = i;
        depth = std::max(0, depth + bodies[i].open - bodies[i].close);
    }
    for (int g = 1; g < groups.size(); ++g) {
        Body& first = bodies[groups[g].first];
        first.combine = Combine::Weld;
        first.blend = 0.0;
        if (groups[g].second > groups[g].first) {
            ++first.open;
            ++bodies[groups[g].second].close;
        }
    }
}

Layout layout(const Scene& scene)
{
    Layout out;
    struct Rest {
        Vec3 mn, mx, shift;
        QList<Vec3> support;
    };
    QList<Rest> rest;
    Vec3 lo{1e300, 1e300, 1e300}, hi{-1e300, -1e300, -1e300};
    const bool anySolid = std::any_of(scene.bodies.begin(), scene.bodies.end(), [](const Body& b) { return b.geometry.shape != Shape::Fire; });
    for (const Body& b : scene.bodies) {
        Rest r;
        bodyExtent(b, &r.mn, &r.mx, &r.shift, &r.support);
        rest << r;
        // Feuer verschiebt die Drehmitte nicht: eine aufgesetzte Flamme lässt die Kerze, wo sie ist
        if (b.geometry.shape == Shape::Fire && anySolid)
            continue;
        const Vec3 a = r.mn + r.shift, c = r.mx + r.shift;
        lo = {std::min(lo.x, a.x), std::min(lo.y, a.y), std::min(lo.z, a.z)};
        hi = {std::max(hi.x, c.x), std::max(hi.y, c.y), std::max(hi.z, c.z)};
    }
    if (rest.isEmpty())
        lo = hi = {};
    out.pivot = (lo + hi) * 0.5;
    const Mat3 S = Mat3::rotation(scene.rotation);
    const QList<bool> visible = visibleBodies(scene);
    Vec3 wmin{1e300, 1e300, 1e300}, wmax{-1e300, -1e300, -1e300};
    double minZ = 1e300;
    for (qsizetype i = 0; i < scene.bodies.size(); ++i) {
        const Body& b = scene.bodies[i];
        const Rest& r = rest[i];
        const Mat3 Rb = Mat3::rotation(b.rotation);
        const Vec3 cb = r.shift + (r.mn + r.mx) * 0.5;
        BodyFrame f;
        f.rot = S * Rb;
        f.trans = S * (Rb * (r.shift - cb) + cb + b.offset - out.pivot) + out.pivot + scene.position;
        f.localMin = r.mn;
        f.localMax = r.mx;
        f.tool = !visible[i];
        f.volume = b.geometry.shape == Shape::Fire;
        if (f.volume) {
            // Feuer: Umriss = Raum der Flammen in der Welt; zählt nicht für die Lage der Seite
            Vec3 a, c;
            fireBounds(b, f, &a, &c);
            for (int k = 0; k < 8; ++k) {
                const Vec3 w{(k & 1) ? c.x : a.x, (k & 2) ? c.y : a.y, (k & 4) ? c.z : a.z};
                f.support << w;
                wmin = {std::min(wmin.x, w.x), std::min(wmin.y, w.y), std::min(wmin.z, w.z)};
                wmax = {std::max(wmax.x, w.x), std::max(wmax.y, w.y), std::max(wmax.z, w.z)};
            }
            out.bodies << f;
            continue;
        }
        for (const Vec3& q : r.support)
            f.support << f.toWorld(q);
        for (int k = 0; k < 8; ++k) {
            const Vec3 w = f.toWorld({(k & 1) ? r.mx.x : r.mn.x, (k & 2) ? r.mx.y : r.mn.y, (k & 4) ? r.mx.z : r.mn.z});
            if (f.tool)
                continue;
            wmin = {std::min(wmin.x, w.x), std::min(wmin.y, w.y), std::min(wmin.z, w.z)};
            wmax = {std::max(wmax.x, w.x), std::max(wmax.y, w.y), std::max(wmax.z, w.z)};
            if (f.support.isEmpty())
                minZ = std::min(minZ, w.z);
        }
        if (!f.tool)
            for (const Vec3& w : std::as_const(f.support))
                minZ = std::min(minZ, w.z);
        out.bodies << f;
    }
    if (out.bodies.isEmpty() || minZ > 1e299) {
        wmin = wmax = {};
        minZ = 0.0;
    }
    out.worldMin = wmin;
    out.worldMax = wmax;
    out.groundZ = minZ - std::max(0.0, scene.environment.groundGap);
    out.target = {out.pivot.x, out.pivot.y, hi.z};
    const Mat3 cam = Mat3::rotation({scene.camera.pitch, scene.camera.yaw, 0.0});
    out.back = cam * Vec3{0, 0, 1};
    out.right = cam * Vec3{1, 0, 0};
    out.down = cam * Vec3{0, 1, 0};
    out.distance = std::max(1.0, scene.camera.distance);
    out.orthographic = scene.camera.orthographic;
    out.camPos = out.target + out.back * out.distance;
    return out;
}

std::optional<QPointF> Layout::project(const Vec3& p) const
{
    if (orthographic) {
        const Vec3 w = p - target;
        return QPointF(target.x + w.dot(right), target.y + w.dot(down));
    }
    const Vec3 w = p - camPos;
    const double zc = -w.dot(back);
    if (zc <= 1e-6)
        return std::nullopt;
    const double s = distance / zc;
    return QPointF(target.x + w.dot(right) * s, target.y + w.dot(down) * s);
}

QPainterPath Layout::outline(const Scene& scene, bool withShadow) const
{
    QList<QPointF> pts;
    QList<Vec3> shadowFrom;
    for (const BodyFrame& f : bodies)
        for (const Vec3& w : f.support) {
            if (f.tool)
                break;
            if (const auto p = project(w))
                pts << *p;
            shadowFrom << w;
        }
    double pad = 0.0;
    if (withShadow && scene.environment.groundShadow) {
        for (const Light& l : scene.lights) {
            if (!l.shadows || l.intensity <= 0)
                continue;
            const Vec3 L = l.direction();
            if (L.z < 0.08)
                continue;
            for (const Vec3& w : std::as_const(shadowFrom)) {
                const Vec3 g = w - L * ((w.z - groundZ) / L.z);
                if (const auto p = project(g))
                    pts << *p;
                pad = std::max(pad, (w.z - groundZ) * (0.05 + l.softness / 100.0 * 0.4));
            }
        }
    }
    QPainterPath path;
    const QPolygonF hull = convexHull(pts);
    if (hull.size() >= 3) {
        path.addPolygon(hull);
        path.closeSubpath();
    }
    if (pad > 0 && !path.isEmpty()) {
        const QRectF r = path.boundingRect().adjusted(-pad, -pad, pad, pad);
        QPainterPath box;
        box.addRect(r);
        return box;
    }
    return path;
}

QPainterPath Layout::bodyOutline(int index) const
{
    QPainterPath path;
    if (index < 0 || index >= bodies.size())
        return path;
    QList<QPointF> pts;
    for (const Vec3& w : bodies[index].support)
        if (const auto p = project(w))
            pts << *p;
    const QPolygonF hull = convexHull(pts);
    if (hull.size() >= 3) {
        path.addPolygon(hull);
        path.closeSubpath();
    }
    return path;
}

} // namespace vek::d3
