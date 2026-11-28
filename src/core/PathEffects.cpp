#include "PathEffects.h"

#include "CurveObject.h"
#include "PathOps.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QLineF>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <random>

namespace vek {

namespace {

bool isClosed(const QPolygonF& poly)
{
    return poly.size() > 2 && QLineF(poly.first(), poly.last()).length() < 1e-6;
}

void addPolyline(QPainterPath& out, const QPolygonF& poly, bool closed)
{
    if (poly.size() < 2)
        return;
    out.moveTo(poly.first());
    for (int i = 1; i < poly.size(); ++i)
        out.lineTo(poly[i]);
    if (closed)
        out.closeSubpath();
}

// Catmull-Rom durch die Punkte als Bézierkurven (geschlossen: ringsum)
void addSmooth(QPainterPath& out, const QPolygonF& pts, bool closed)
{
    const int n = pts.size();
    if (n < 3) {
        addPolyline(out, pts, closed);
        return;
    }
    auto at = [&](int i) {
        if (closed)
            return pts[((i % n) + n) % n];
        return pts[std::clamp(i, 0, n - 1)];
    };
    out.moveTo(pts.first());
    const int segments = closed ? n : n - 1;
    for (int i = 0; i < segments; ++i) {
        const QPointF p0 = at(i - 1), p1 = at(i), p2 = at(i + 1), p3 = at(i + 2);
        out.cubicTo(p1 + (p2 - p0) / 6.0, p2 - (p3 - p1) / 6.0, p2);
    }
    if (closed)
        out.closeSubpath();
}

// Linienzug mit Längen für Punkte und Richtungen an einer Stelle s
struct Track {
    QPolygonF pts;
    std::vector<double> len; // kumuliert
    bool closed = false;
    double total() const { return len.empty() ? 0.0 : len.back(); }
    explicit Track(const QPolygonF& poly)
        : pts(poly), closed(isClosed(poly))
    {
        len.push_back(0.0);
        for (int i = 1; i < pts.size(); ++i)
            len.push_back(len.back() + QLineF(pts[i - 1], pts[i]).length());
    }
    // Punkt und Einheitsnormale bei s
    std::pair<QPointF, QPointF> at(double s) const
    {
        const double L = total();
        if (closed && L > 0)
            s = std::fmod(std::fmod(s, L) + L, L);
        s = std::clamp(s, 0.0, L);
        auto it = std::upper_bound(len.begin(), len.end(), s);
        int i = std::clamp(int(it - len.begin()), 1, int(pts.size()) - 1);
        // Stücke der Länge 0 überspringen
        while (i < int(pts.size()) - 1 && len[std::size_t(i)] - len[std::size_t(i - 1)] < 1e-9)
            ++i;
        const double seg = len[std::size_t(i)] - len[std::size_t(i - 1)];
        const double t = seg > 1e-9 ? (s - len[std::size_t(i - 1)]) / seg : 0.0;
        const QPointF a = pts[i - 1], b = pts[i];
        const QPointF d = b - a;
        const double l = std::hypot(d.x(), d.y());
        const QPointF n = l > 1e-9 ? QPointF(-d.y() / l, d.x() / l) : QPointF(0, 1);
        return {a + d * t, n};
    }
};

QPainterPath roughenPath(const PathEffect& e, const QPainterPath& path)
{
    const double step = std::max(0.2, e.segment);
    std::mt19937 rng(std::uint32_t(e.seed) * 2654435761u + 17u);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    QPainterPath out;
    out.setFillRule(path.fillRule());
    for (const QPolygonF& poly : pathops::flattenFine(path, step / 4.0)) {
        const Track track(poly);
        const double L = track.total();
        if (L <= 0.0)
            continue;
        const int n = std::max(track.closed ? 3 : 1, int(std::round(L / step)));
        QPolygonF pts;
        const int last = track.closed ? n - 1 : n;
        for (int i = 0; i <= last; ++i) {
            const auto [p, normal] = track.at(L * i / n);
            const bool end = !track.closed && (i == 0 || i == n);
            pts << (end ? p : p + normal * (dist(rng) * e.amplitude));
        }
        if (e.smooth)
            addSmooth(out, pts, track.closed);
        else
            addPolyline(out, track.closed ? QPolygonF(pts) << pts.first() : pts, track.closed);
    }
    return out;
}

QPainterPath roundCorners(const PathEffect& e, const QPainterPath& path)
{
    const std::unique_ptr<CurveObject> curve = CurveObject::fromPath(path);
    if (!curve)
        return path;
    QPainterPath out = CurveObject::toPainterPath(pathops::applyCorners(curve->subPaths(), pathops::CornerOp::Fillet, std::max(0.01, e.radius)));
    out.setFillRule(path.fillRule());
    return out;
}

QPainterPath bendPath(const PathEffect& e, const QPainterPath& path)
{
    const QRectF b = path.boundingRect();
    const double theta = std::clamp(e.bend, -100.0, 100.0) / 100.0 * M_PI;
    if (b.width() <= 0 || std::abs(theta) < 1e-4)
        return path;
    const double R = b.width() / theta;
    const double y0 = b.center().y();
    const QPointF c(b.center().x(), y0 + R);
    auto map = [&](const QPointF& p) {
        const double phi = ((p.x() - b.left()) / b.width() - 0.5) * theta;
        const double r = R - (p.y() - y0);
        return c + QPointF(r * std::sin(phi), -r * std::cos(phi));
    };
    QPainterPath out;
    out.setFillRule(path.fillRule());
    for (const QPolygonF& poly : pathops::flattenFine(path, std::max(b.width(), b.height()) / 300.0)) {
        QPolygonF mapped;
        for (const QPointF& p : poly)
            mapped << map(p);
        addPolyline(out, mapped, isClosed(poly));
    }
    return out;
}

QPainterPath patternAlong(const PathEffect& e, const QPainterPath& path)
{
    const QRectF pb = e.pattern.boundingRect();
    if (e.pattern.isEmpty() || pb.width() <= 1e-6)
        return path;
    const QList<QPolygonF> shape = pathops::flattenFine(e.pattern, std::max(pb.width(), pb.height()) / 200.0);
    const double widthFactor = e.width / 100.0;
    QPainterPath out;
    out.setFillRule(Qt::WindingFill);
    for (const QPolygonF& skeleton : pathops::flattenFine(path, 0.25)) {
        const Track track(skeleton);
        const double L = track.total();
        if (L <= 1e-6)
            continue;
        int copies = 1;
        double k = L / pb.width(); // Streckung längs
        double unit = pb.width();
        if (e.repeat) {
            unit = pb.width() + std::max(0.0, e.spacing);
            copies = std::max(1, int(std::round(L / unit)));
            k = L / (copies * unit);
        }
        for (int c = 0; c < copies; ++c) {
            const double start = c * unit * k;
            for (const QPolygonF& poly : shape) {
                QPolygonF mapped;
                for (const QPointF& p : poly) {
                    const auto [q, normal] = track.at(start + (p.x() - pb.left()) * k);
                    mapped << q + normal * ((p.y() - pb.center().y()) * widthFactor);
                }
                addPolyline(out, mapped, isClosed(poly));
            }
        }
    }
    return out;
}

QTransform mirrorAt(const QPointF& c, double angle)
{
    QTransform t;
    t.translate(c.x(), c.y());
    t.rotate(angle);
    t.scale(1, -1);
    t.rotate(-angle);
    t.translate(-c.x(), -c.y());
    return t;
}

QJsonArray pathToJson(const QPainterPath& p)
{
    QJsonArray out;
    for (int i = 0; i < p.elementCount(); ++i) {
        const QPainterPath::Element el = p.elementAt(i);
        out << QJsonArray{int(el.type), el.x, el.y};
    }
    return out;
}

QPainterPath pathFromJson(const QJsonArray& json)
{
    QPainterPath p;
    for (int i = 0; i < json.size(); ++i) {
        const QJsonArray el = json[i].toArray();
        const int type = el.at(0).toInt();
        const QPointF pt(el.at(1).toDouble(), el.at(2).toDouble());
        if (type == QPainterPath::MoveToElement) {
            p.moveTo(pt);
        } else if (type == QPainterPath::LineToElement) {
            p.lineTo(pt);
        } else if (type == QPainterPath::CurveToElement && i + 2 < json.size()) {
            const QJsonArray c2 = json[i + 1].toArray(), e2 = json[i + 2].toArray();
            p.cubicTo(pt, QPointF(c2.at(1).toDouble(), c2.at(2).toDouble()), QPointF(e2.at(1).toDouble(), e2.at(2).toDouble()));
            i += 2;
        }
    }
    return p;
}

const char* typeId(PathEffect::Type t)
{
    switch (t) {
    case PathEffect::Type::Roughen: return "roughen";
    case PathEffect::Type::RoundCorners: return "roundCorners";
    case PathEffect::Type::Bend: return "bend";
    case PathEffect::Type::PatternAlongPath: return "patternAlongPath";
    case PathEffect::Type::Mirror: return "mirror";
    case PathEffect::Type::RotateCopies: return "rotateCopies";
    case PathEffect::Type::Perspective: return "perspective";
    }
    return "roughen";
}

} // namespace

QTransform PathEffect::homography() const
{
    QTransform h;
    if (quad.size() != 4 || reference.isEmpty())
        return h;
    const QPolygonF from{reference.topLeft(), reference.topRight(), reference.bottomRight(), reference.bottomLeft()};
    if (!QTransform::quadToQuad(from, quad, h))
        return QTransform();
    return h;
}

QPainterPath PathEffect::apply(const QPainterPath& path) const
{
    if (!enabled || path.isEmpty())
        return path;
    switch (type) {
    case Type::Roughen:
        return roughenPath(*this, path);
    case Type::RoundCorners:
        return roundCorners(*this, path);
    case Type::Bend:
        return bendPath(*this, path);
    case Type::PatternAlongPath:
        return patternAlong(*this, path);
    case Type::Mirror: {
        QPainterPath out = keepOriginal ? path : QPainterPath();
        out.addPath(mirrorAt(center, angle).map(path));
        out.setFillRule(Qt::WindingFill);
        return out;
    }
    case Type::Perspective: {
        const QTransform h = homography();
        if (h.isIdentity())
            return path;
        // Fein unterteilt abbilden: Kurven bleiben in der Perspektive rund
        const QRectF b = path.boundingRect();
        QPainterPath out;
        out.setFillRule(path.fillRule());
        for (const QPolygonF& poly : pathops::flattenFine(path, std::max(0.2, std::max(b.width(), b.height()) / 200.0))) {
            QPolygonF mapped;
            for (const QPointF& p : poly)
                mapped << h.map(p);
            addPolyline(out, mapped, isClosed(poly));
        }
        return out;
    }
    case Type::RotateCopies: {
        QPainterPath out = keepOriginal ? path : QPainterPath();
        const int n = std::clamp(count, 1, 360);
        for (int i = 1; i < n; ++i) {
            QTransform t;
            t.translate(center.x(), center.y());
            t.rotate(360.0 * i / n);
            t.translate(-center.x(), -center.y());
            out.addPath(t.map(path));
        }
        out.setFillRule(Qt::WindingFill);
        return out;
    }
    }
    return path;
}

QString PathEffect::name(Type type)
{
    switch (type) {
    case Type::Roughen: return QCoreApplication::translate("vek::PathEffect", "Aufrauen");
    case Type::RoundCorners: return QCoreApplication::translate("vek::PathEffect", "Ecken abrunden");
    case Type::Bend: return QCoreApplication::translate("vek::PathEffect", "Biegen");
    case Type::PatternAlongPath: return QCoreApplication::translate("vek::PathEffect", "Muster entlang Pfad");
    case Type::Mirror: return QCoreApplication::translate("vek::PathEffect", "Spiegelsymmetrie");
    case Type::RotateCopies: return QCoreApplication::translate("vek::PathEffect", "Rotationssymmetrie");
    case Type::Perspective: return QCoreApplication::translate("vek::PathEffect", "Perspektive");
    }
    return {};
}

QJsonObject PathEffect::toJson() const
{
    QJsonObject o{{QStringLiteral("type"), QString::fromLatin1(typeId(type))}};
    if (!enabled)
        o[QStringLiteral("enabled")] = false;
    switch (type) {
    case Type::Roughen:
        o[QStringLiteral("segment")] = segment;
        o[QStringLiteral("amplitude")] = amplitude;
        o[QStringLiteral("seed")] = seed;
        o[QStringLiteral("smooth")] = smooth;
        break;
    case Type::RoundCorners:
        o[QStringLiteral("radius")] = radius;
        break;
    case Type::Bend:
        o[QStringLiteral("bend")] = bend;
        break;
    case Type::PatternAlongPath:
        o[QStringLiteral("pattern")] = pathToJson(pattern);
        o[QStringLiteral("repeat")] = repeat;
        o[QStringLiteral("spacing")] = spacing;
        o[QStringLiteral("width")] = width;
        break;
    case Type::Mirror:
    case Type::RotateCopies:
        o[QStringLiteral("center")] = QJsonArray{center.x(), center.y()};
        o[QStringLiteral("angle")] = angle;
        o[QStringLiteral("count")] = count;
        o[QStringLiteral("keepOriginal")] = keepOriginal;
        break;
    case Type::Perspective: {
        QJsonArray q;
        for (const QPointF& p : quad)
            q << p.x() << p.y();
        o[QStringLiteral("quad")] = q;
        o[QStringLiteral("reference")] = QJsonArray{reference.x(), reference.y(), reference.width(), reference.height()};
        break;
    }
    }
    return o;
}

PathEffect PathEffect::fromJson(const QJsonObject& o)
{
    PathEffect e;
    const QString t = o.value(QStringLiteral("type")).toString();
    for (Type k : {Type::Roughen, Type::RoundCorners, Type::Bend, Type::PatternAlongPath, Type::Mirror, Type::RotateCopies, Type::Perspective})
        if (t == QLatin1String(typeId(k)))
            e.type = k;
    e.enabled = o.value(QStringLiteral("enabled")).toBool(true);
    e.segment = o.value(QStringLiteral("segment")).toDouble(e.segment);
    e.amplitude = o.value(QStringLiteral("amplitude")).toDouble(e.amplitude);
    e.seed = o.value(QStringLiteral("seed")).toInt(e.seed);
    e.smooth = o.value(QStringLiteral("smooth")).toBool(e.smooth);
    e.radius = o.value(QStringLiteral("radius")).toDouble(e.radius);
    e.bend = o.value(QStringLiteral("bend")).toDouble(e.bend);
    e.pattern = pathFromJson(o.value(QStringLiteral("pattern")).toArray());
    e.repeat = o.value(QStringLiteral("repeat")).toBool(e.repeat);
    e.spacing = o.value(QStringLiteral("spacing")).toDouble(e.spacing);
    e.width = o.value(QStringLiteral("width")).toDouble(e.width);
    const QJsonArray c = o.value(QStringLiteral("center")).toArray();
    if (c.size() == 2)
        e.center = QPointF(c[0].toDouble(), c[1].toDouble());
    e.angle = o.value(QStringLiteral("angle")).toDouble(e.angle);
    e.count = o.value(QStringLiteral("count")).toInt(e.count);
    e.keepOriginal = o.value(QStringLiteral("keepOriginal")).toBool(e.keepOriginal);
    const QJsonArray q = o.value(QStringLiteral("quad")).toArray();
    for (int i = 0; i + 1 < q.size(); i += 2)
        e.quad << QPointF(q[i].toDouble(), q[i + 1].toDouble());
    const QJsonArray r = o.value(QStringLiteral("reference")).toArray();
    if (r.size() == 4)
        e.reference = QRectF(r[0].toDouble(), r[1].toDouble(), r[2].toDouble(), r[3].toDouble());
    return e;
}

namespace patheffects {

QPainterPath apply(const QList<PathEffect>& effects, const QPainterPath& path)
{
    QPainterPath out = path;
    for (const PathEffect& e : effects)
        out = e.apply(out);
    return out;
}

QJsonArray toJson(const QList<PathEffect>& effects)
{
    QJsonArray out;
    for (const PathEffect& e : effects)
        out << e.toJson();
    return out;
}

QList<PathEffect> fromJson(const QJsonArray& json)
{
    QList<PathEffect> out;
    for (const QJsonValue& v : json)
        out << PathEffect::fromJson(v.toObject());
    return out;
}

} // namespace patheffects

} // namespace vek
