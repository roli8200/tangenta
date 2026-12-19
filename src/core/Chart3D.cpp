#include "Chart3D.h"

#include "Chart.h"

#include <QLineF>

#include <algorithm>
#include <cmath>

namespace vek::chart::d3 {

Vec3 operator+(const Vec3& a, const Vec3& b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 operator-(const Vec3& a, const Vec3& b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

Vec3 operator*(const Vec3& a, double f)
{
    return {a.x * f, a.y * f, a.z * f};
}

double dot(const Vec3& a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3& a, const Vec3& b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

Vec3 normalized(const Vec3& a)
{
    const double n = std::sqrt(dot(a, a));
    return n > 1e-12 ? a * (1.0 / n) : Vec3{};
}

Oblique Oblique::fromTilt(double degrees)
{
    const double a = std::clamp(degrees, 5.0, 85.0) * M_PI / 180.0;
    constexpr double shorten = 0.62; // Tiefe verkürzt wie bei einer Kabinettprojektion
    return Oblique{shorten * std::cos(a), shorten * std::sin(a)};
}

Color shade(const Color& base, const Vec3& normal, const Vec3& ref, double darker)
{
    // Licht von links oben vorne
    static const Vec3 light = normalized({-0.42, -0.8, -0.45});
    const double s = dot(normalized(normal), light) - dot(normalized(ref), light);
    Color c = s > 0.0 ? mix(base, Color(255, 255, 255), std::min(0.5, s * 0.42)) : mix(base, Color(0, 0, 0), std::min(0.55, -s * 0.3));
    if (darker > 0.0)
        c = mix(c, Color(0, 0, 0), darker);
    return c;
}

void arcTo(QPainterPath& path, const QTransform& m, double t0, double t1)
{
    const int n = std::max(1, int(std::ceil(std::abs(t1 - t0) / (M_PI / 2.0) - 1e-9)));
    const double step = (t1 - t0) / n;
    const QPointF start = m.map(QPointF(std::cos(t0), std::sin(t0)));
    if (path.elementCount() == 0)
        path.moveTo(start);
    else if (QLineF(path.currentPosition(), start).length() > 1e-9)
        path.lineTo(start);
    const double k = 4.0 / 3.0 * std::tan(step / 4.0);
    for (int i = 0; i < n; ++i) {
        const double a = t0 + i * step, b = a + step;
        const QPointF p0(std::cos(a), std::sin(a)), p3(std::cos(b), std::sin(b));
        const QPointF p1 = p0 + k * QPointF(-p0.y(), p0.x());
        const QPointF p2 = p3 - k * QPointF(-p3.y(), p3.x());
        path.cubicTo(m.map(p1), m.map(p2), m.map(p3));
    }
}

namespace {

QPainterPath polygonPath(const QList<QPointF>& points)
{
    QPainterPath p;
    if (points.isEmpty())
        return p;
    p.moveTo(points.first());
    for (qsizetype i = 1; i < points.size(); ++i)
        p.lineTo(points[i]);
    p.closeSubpath();
    return p;
}

// Normale eines ebenen Vielecks (Newell; auch bei doppelten Ecken)
Vec3 newell(const QList<Vec3>& pts)
{
    Vec3 n;
    for (qsizetype i = 0; i < pts.size(); ++i) {
        const Vec3& a = pts[i];
        const Vec3& b = pts[(i + 1) % pts.size()];
        n.x += (a.y - b.y) * (a.z + b.z);
        n.y += (a.z - b.z) * (a.x + b.x);
        n.z += (a.x - b.x) * (a.y + b.y);
    }
    return n;
}

// Quader und Pyramide (bzw. Stumpf): Querschnitt ein Rechteck, an Fuss und Ende verschieden gross
QList<Face> polyBody(const BodySpec& s, const Color& color, const Oblique& view, QPainterPath* outline)
{
    const Vec3 across = s.horizontal ? Vec3{0, 1, 0} : Vec3{1, 0, 0};
    const Vec3 deep{0, 0, 1};
    const double zc = (s.z0 + s.z1) / 2.0, hd = (s.z1 - s.z0) / 2.0, hw = s.halfWidth;
    auto axisPoint = [&](double along) { return s.horizontal ? Vec3{along, s.across, zc} : Vec3{s.across, along, zc}; };
    auto ring = [&](double along, double scale) {
        const Vec3 c = axisPoint(along);
        QList<Vec3> r;
        for (const auto& [u, w] : {std::pair{-1, -1}, std::pair{1, -1}, std::pair{1, 1}, std::pair{-1, 1}})
            r << c + across * (u * hw * scale) + deep * (w * hd * scale);
        return r;
    };
    const QList<Vec3> a = ring(s.from, std::max(0.0, s.scaleFrom)), b = ring(s.to, std::max(0.0, s.scaleTo));
    QList<QList<Vec3>> faces{a, b};
    for (int i = 0; i < 4; ++i)
        faces << QList<Vec3>{a[i], a[(i + 1) % 4], b[(i + 1) % 4], b[i]};
    const Vec3 center = (axisPoint(s.from) + axisPoint(s.to)) * 0.5;
    QList<Face> out;
    QPainterPath all;
    all.setFillRule(Qt::WindingFill);
    Color darkest = color;
    double darkestLum = 2.0;
    for (const QList<Vec3>& f : std::as_const(faces)) {
        Vec3 n = newell(f);
        if (dot(n, n) < 1e-14)
            continue; // Spitze bzw. flach
        Vec3 mid;
        for (const Vec3& p : f)
            mid = mid + p * (1.0 / f.size());
        if (dot(n, mid - center) < 0.0)
            n = n * -1.0;
        if (!view.faces(n))
            continue;
        QList<QPointF> pts;
        for (const Vec3& p : f)
            pts << view.map(p);
        Face face{polygonPath(pts), shade(color, n, {0, 0, -1})};
        if (const double l = luminance(face.color); l < darkestLum) {
            darkestLum = l;
            darkest = face.color;
        }
        all.addPath(face.path);
        out << face;
    }
    if (outline)
        *outline = all;
    // Unterlage im dunkelsten Ton: keine hellen Nähte zwischen den Flächen
    if (!out.isEmpty())
        out.prepend(Face{all, darkest});
    return out;
}

// Zylinder und Kegel (bzw. Stumpf): Querschnitt eine Ellipse
QList<Face> roundBody(const BodySpec& s, const Color& color, const Oblique& view, QPainterPath* outline)
{
    const Vec3 across = s.horizontal ? Vec3{0, 1, 0} : Vec3{1, 0, 0};
    const Vec3 deep{0, 0, 1};
    const double zc = (s.z0 + s.z1) / 2.0, hd = (s.z1 - s.z0) / 2.0, hw = s.halfWidth;
    auto axisPoint = [&](double along) { return s.horizontal ? Vec3{along, s.across, zc} : Vec3{s.across, along, zc}; };
    // Einheitskreis → Ellipse des Querschnitts (ohne Lage)
    const QPointF a = s.horizontal ? QPointF(0, hw) : QPointF(hw, 0);
    const QPointF b = view.offset(hd);
    const QTransform unit(a.x(), a.y(), b.x(), b.y(), 0, 0);
    bool invertible = false;
    const QTransform toUnit = unit.inverted(&invertible);
    if (!invertible)
        return {};
    auto ellipse = [&](const QPointF& center, double r) { return QTransform(a.x() * r, a.y() * r, b.x() * r, b.y() * r, center.x(), center.y()); };

    // Sichtbares Ende (Deckel) und verdecktes Ende
    const Vec3 dir = s.horizontal ? Vec3{s.to >= s.from ? 1.0 : -1.0, 0, 0} : Vec3{0, s.to >= s.from ? 1.0 : -1.0, 0};
    const bool tipVisible = view.faces(dir);
    const double alongV = tipVisible ? s.to : s.from, alongH = tipVisible ? s.from : s.to;
    const double rV = std::max(0.0, tipVisible ? s.scaleTo : s.scaleFrom), rH = std::max(0.0, tipVisible ? s.scaleFrom : s.scaleTo);
    const QPointF pV = view.map(axisPoint(alongV)), pH = view.map(axisPoint(alongH));
    const QPointF cV = toUnit.map(pV), cH = toUnit.map(pH);
    const QPointF d = cV - cH;
    const double dist = std::hypot(d.x(), d.y());
    const Vec3 capNormal = tipVisible ? dir : dir * -1.0;
    auto sideNormal = [&](double t) { return across * (std::cos(t) / std::max(1e-9, hw)) + deep * (std::sin(t) / std::max(1e-9, hd)); };

    QList<Face> out;
    QPainterPath hull;
    if (dist <= std::abs(rH - rV) + 1e-9) {
        // Ein Ende liegt ganz im anderen (sehr kurzer Körper): nur die grössere Ellipse
        const bool vBigger = rV >= rH;
        arcTo(hull, ellipse(vBigger ? pV : pH, vBigger ? rV : rH), 0.0, 2.0 * M_PI);
        hull.closeSubpath();
        out << Face{hull, shade(color, vBigger ? capNormal : sideNormal(M_PI / 2.0), {0, 0, -1})};
    } else {
        const double phi = std::atan2(d.y(), d.x());
        const double alpha = std::acos(std::clamp((rH - rV) / dist, -1.0, 1.0));
        const QTransform eH = ellipse(pH, rH), eV = ellipse(pV, rV);
        const double t0 = phi + alpha, t1 = phi - alpha + 2.0 * M_PI;
        arcTo(hull, eH, t0, t1);
        arcTo(hull, eV, phi - alpha, phi + alpha);
        hull.closeSubpath();
        // Mantel in Streifen (Licht je Streifen), darunter der ganze Umriss im mittleren Ton
        const int strips = std::max(4, int(std::ceil((t1 - t0) / (M_PI / 14.0))));
        out << Face{hull, shade(color, sideNormal((t0 + t1) / 2.0), {0, 0, -1})};
        for (int i = 0; i < strips; ++i) {
            const double ta = t0 + (t1 - t0) * i / strips, tb = t0 + (t1 - t0) * (i + 1) / strips;
            QPainterPath strip;
            arcTo(strip, eH, ta, tb);
            arcTo(strip, eV, tb, ta);
            strip.closeSubpath();
            out << Face{strip, shade(color, sideNormal((ta + tb) / 2.0), {0, 0, -1})};
        }
    }
    if (rV > 1e-6) {
        QPainterPath cap;
        arcTo(cap, ellipse(pV, rV), 0.0, 2.0 * M_PI);
        cap.closeSubpath();
        out << Face{cap, shade(color, capNormal, {0, 0, -1})};
        hull.addPath(cap);
    }
    if (outline) {
        hull.setFillRule(Qt::WindingFill);
        *outline = hull;
    }
    return out;
}

} // namespace

QList<Face> body(Body kind, const BodySpec& spec, const Color& color, const Oblique& view, QPainterPath* outline)
{
    BodySpec s = spec;
    if (kind == Body::Box || kind == Body::Cylinder)
        s.scaleFrom = s.scaleTo = 1.0;
    if (s.halfWidth <= 1e-6 || s.z1 - s.z0 <= 1e-6)
        return {};
    return kind == Body::Box || kind == Body::Pyramid ? polyBody(s, color, view, outline) : roundBody(s, color, view, outline);
}

QPolygonF flatten(const QPainterPath& path, double tolerance)
{
    // Qt teilt Kurven auf einen halben Gerätepunkt genau: vorher entsprechend gross rechnen
    const double f = 0.5 / std::max(0.001, tolerance);
    QPolygonF out;
    for (const QPolygonF& sub : path.toSubpathPolygons(QTransform::fromScale(f, f)))
        for (const QPointF& p : sub)
            if (out.isEmpty() || QLineF(out.last(), p / f).length() > 1e-6)
                out << p / f;
    return out;
}

QList<Face> prism(const QPolygonF& frontIn, double z0, double z1, const Color& color, const Oblique& view, QPainterPath* outline)
{
    QPolygonF poly;
    for (const QPointF& p : frontIn)
        if (poly.isEmpty() || QLineF(poly.last(), p).length() > 1e-6)
            poly << p;
    if (poly.size() > 1 && QLineF(poly.first(), poly.last()).length() <= 1e-6)
        poly.removeLast();
    if (poly.size() < 3 || z1 - z0 <= 1e-9)
        return {};
    double area2 = 0.0;
    for (qsizetype i = 0; i < poly.size(); ++i) {
        const QPointF& p = poly[i];
        const QPointF& q = poly[(i + 1) % poly.size()];
        area2 += p.x() * q.y() - q.x() * p.y();
    }
    const qsizetype n = poly.size();
    // Je Kante: sichtbar? Ton aus der Normale, auf 6 Grad gerundet (gleiche Töne werden eine Fläche)
    struct Edge {
        bool visible = false;
        int step = 0;
        Vec3 normal;
    };
    QList<Edge> edges(n);
    for (qsizetype i = 0; i < n; ++i) {
        const QPointF e = poly[(i + 1) % n] - poly[i];
        QPointF nrm = area2 > 0 ? QPointF(e.y(), -e.x()) : QPointF(-e.y(), e.x());
        const double len = std::hypot(nrm.x(), nrm.y());
        if (len < 1e-12)
            continue;
        nrm /= len;
        const int step = int(std::lround(std::atan2(nrm.y(), nrm.x()) / (M_PI / 30.0)));
        const double a = step * (M_PI / 30.0);
        const Vec3 normal{std::cos(a), std::sin(a), 0.0};
        edges[i] = Edge{view.faces({nrm.x(), nrm.y(), 0.0}), step, normal};
    }
    const QPointF fr = view.offset(z0), bk = view.offset(z1);
    // Läufe gleicher Kanten; Anfang dort, wo sich etwas ändert
    qsizetype start = 0;
    for (qsizetype i = 0; i < n; ++i) {
        const Edge& p = edges[(i + n - 1) % n];
        const Edge& c = edges[i];
        if (p.visible != c.visible || p.step != c.step) {
            start = i;
            break;
        }
    }
    struct Strip {
        Face face;
        double key;
    };
    QList<Strip> strips;
    for (qsizetype k = 0; k < n;) {
        const qsizetype i = (start + k) % n;
        qsizetype len = 1;
        while (k + len < n && edges[(start + k + len) % n].visible == edges[i].visible && edges[(start + k + len) % n].step == edges[i].step)
            ++len;
        if (edges[i].visible) {
            QList<QPointF> pts;
            QPointF sum;
            for (qsizetype j = 0; j <= len; ++j) {
                const QPointF p = poly[(i + j) % n];
                pts << p + fr;
                sum += p;
            }
            for (qsizetype j = len; j >= 0; --j)
                pts << poly[(i + j) % n] + bk;
            sum /= double(len + 1);
            // Weiter rechts bzw. oben liegt näher beim Betrachter: zuletzt malen
            strips << Strip{Face{polygonPath(pts), shade(color, edges[i].normal, {0, 0, -1})}, view.kx * sum.x() - view.ky * sum.y()};
        }
        k += len;
    }
    std::stable_sort(strips.begin(), strips.end(), [](const Strip& a, const Strip& b) { return a.key < b.key; });
    QList<QPointF> frontPts;
    for (const QPointF& p : std::as_const(poly))
        frontPts << p + fr;
    const QPainterPath front = polygonPath(frontPts);
    QPainterPath all;
    all.setFillRule(Qt::WindingFill);
    for (const Strip& s : std::as_const(strips))
        all.addPath(s.face.path);
    all.addPath(front);
    QList<Face> out;
    out << Face{all, color};
    for (const Strip& s : std::as_const(strips))
        out << s.face;
    out << Face{front, color};
    if (outline)
        *outline = all;
    return out;
}

} // namespace vek::chart::d3
