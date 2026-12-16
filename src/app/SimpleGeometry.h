#pragma once

// Bausteine der berechneten Formen, Rahmen und Schriftzeichen von «Einfach» › Elemente (SimpleShapes.cpp,
// SimpleFrames.cpp): Punkte auf Kreisen, Vielecke, abgerundete Ecken, Vereinigungen, Bänder und Blockpfeile. Gebaut
// wird in einem Feld von etwa 100 Einheiten (y nach unten).

#include "CurveObject.h"
#include "PathOps.h"

#include <QPainterPath>
#include <QPainterPathStroker>
#include <QPolygonF>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <functional>
#include <numbers>

namespace vek::simple::library {

namespace geo {

constexpr double kPi = std::numbers::pi;
inline const QPointF kC(50, 50);

inline double rad(double deg)
{
    return deg * kPi / 180.0;
}

inline double vlen(const QPointF& v)
{
    return std::hypot(v.x(), v.y());
}

inline QPointF unitv(const QPointF& v)
{
    const double l = vlen(v);
    return l > 1e-12 ? v / l : QPointF();
}

// Punkt auf dem Kreis (der Ellipse) um c: 0° oben, im Uhrzeigersinn
inline QPointF at(const QPointF& c, double rx, double ry, double deg)
{
    return c + QPointF(std::sin(rad(deg)) * rx, -std::cos(rad(deg)) * ry);
}

inline QPointF at(const QPointF& c, double r, double deg)
{
    return at(c, r, r, deg);
}

inline QPolygonF regular(int n, double r, double rot = 0.0, const QPointF& c = kC)
{
    QPolygonF p;
    for (int i = 0; i < n; ++i)
        p << at(c, r, rot + 360.0 * i / n);
    return p;
}

inline QPolygonF starPoly(int n, double ro, double ri, double rot = 0.0, const QPointF& c = kC)
{
    QPolygonF p;
    for (int i = 0; i < 2 * n; ++i)
        p << at(c, i % 2 ? ri : ro, rot + 180.0 * i / n);
    return p;
}

inline QPainterPath poly(const QPolygonF& p)
{
    QPainterPath path;
    path.addPolygon(p);
    path.closeSubpath();
    return path;
}

inline QPainterPath poly(std::initializer_list<QPointF> pts)
{
    return poly(QPolygonF(QList<QPointF>(pts)));
}

// Ecken abrunden: an jeder Ecke ein Bogen, der amount (0 … 0.5) der kürzeren anliegenden Kante wegnimmt
inline QPainterPath rounded(const QPolygonF& poly, double amount)
{
    const int n = int(poly.size());
    QPainterPath path;
    for (int i = 0; i < n; ++i) {
        const QPointF prev = poly[(i - 1 + n) % n], p = poly[i], next = poly[(i + 1) % n];
        const double cut = amount * std::min(vlen(prev - p), vlen(next - p));
        const QPointF a = p + unitv(prev - p) * cut, b = p + unitv(next - p) * cut;
        if (i == 0)
            path.moveTo(a);
        else
            path.lineTo(a);
        path.cubicTo(a + (p - a) * 0.55, b + (p - b) * 0.55, b);
    }
    path.closeSubpath();
    return path;
}

inline QPainterPath circle(const QPointF& c, double r)
{
    QPainterPath p;
    p.addEllipse(c, r, r);
    return p;
}

inline QPainterPath ellipse(const QPointF& c, double rx, double ry)
{
    QPainterPath p;
    p.addEllipse(c, rx, ry);
    return p;
}

inline QPainterPath rect(double x, double y, double w, double h)
{
    QPainterPath p;
    p.addRect(x, y, w, h);
    return p;
}

inline QPainterPath rrect(double x, double y, double w, double h, double r)
{
    QPainterPath p;
    p.addRoundedRect(QRectF(x, y, w, h), r, r);
    return p;
}

inline double signedArea(const QPolygonF& poly)
{
    double a = 0;
    for (int i = 0; i < poly.size(); ++i) {
        const QPointF p = poly[i], q = poly[(i + 1) % poly.size()];
        a += p.x() * q.y() - q.x() * p.y();
    }
    return a / 2.0;
}

// Vereinigung: jedes Teil bereinigt und gleich ausgerichtet (Umriss positiv, Löcher negativ), alle in einem Pfad mit
// Winding-Regel, einmal vereinfacht; gross gerechnet, damit Bögen fein genug unterteilt werden. Paarweises
// QPainterPath::united verliert Teile, deren Kanten genau aufeinander liegen; ohne gleiche Ausrichtung blieben, wo
// sich zwei Teile überlappen, Schlitze offen
inline QPainterPath unite(const QList<QPainterPath>& parts)
{
    QRectF bounds;
    for (const QPainterPath& p : parts)
        bounds = bounds.united(p.boundingRect());
    const double k = 10000.0 / std::max(1e-6, std::max(bounds.width(), bounds.height()));
    const QTransform up = QTransform::fromScale(k, k);
    QPainterPath all;
    all.setFillRule(Qt::WindingFill);
    for (const QPainterPath& part : parts) {
        const QList<QPolygonF> polys = up.map(part).simplified().toSubpathPolygons();
        for (int i = 0; i < polys.size(); ++i) {
            if (polys[i].size() < 3)
                continue;
            int depth = 0;
            for (int j = 0; j < polys.size(); ++j)
                if (j != i && polys[j].containsPoint(polys[i].first(), Qt::OddEvenFill))
                    ++depth;
            QPolygonF poly = polys[i];
            if ((signedArea(poly) > 0) == (depth % 2 == 1))
                std::reverse(poly.begin(), poly.end());
            all.addPolygon(poly);
            all.closeSubpath();
        }
    }
    return QTransform::fromScale(1.0 / k, 1.0 / k).map(all.simplified());
}

inline QPainterPath minus(const QPainterPath& a, const QPainterPath& b)
{
    return pathops::subtracted(a, b);
}

inline QPainterPath meet(const QPainterPath& a, const QPainterPath& b)
{
    return pathops::intersected(a, b);
}

inline QPainterPath rotated(const QPainterPath& p, double deg, const QPointF& c = kC)
{
    QTransform t;
    t.translate(c.x(), c.y());
    t.rotate(deg);
    t.translate(-c.x(), -c.y());
    return t.map(p);
}

inline QPainterPath moved(const QPainterPath& p, double dx, double dy)
{
    return QTransform::fromTranslate(dx, dy).map(p);
}

inline QPainterPath scaled(const QPainterPath& p, double sx, double sy, const QPointF& c = kC)
{
    QTransform t;
    t.translate(c.x(), c.y());
    t.scale(sx, sy);
    t.translate(-c.x(), -c.y());
    return t.map(p);
}

// Spiegelbild (waagrecht) um die Mitte des Umrisses
inline QPainterPath mirrored(const QPainterPath& p)
{
    return scaled(p, -1, 1, p.boundingRect().center());
}

// Umriss aus dem Radius je Winkel (0° oben, im Uhrzeigersinn), fein abgetastet
inline QPainterPath polar(const std::function<double(double)>& radius, int samples = 720, const QPointF& c = kC)
{
    QPolygonF p;
    for (int i = 0; i < samples; ++i) {
        const double deg = 360.0 * i / samples;
        p << at(c, radius(deg), deg);
    }
    return poly(p);
}

// Umriss aus einer Kurve x(t), y(t), t = 0 … 1
inline QPainterPath param(const std::function<QPointF(double)>& f, int samples = 480)
{
    QPolygonF p;
    for (int i = 0; i < samples; ++i)
        p << f(double(i) / samples);
    return poly(p);
}

inline QPainterPath stroked(const QPainterPath& spine, double width, Qt::PenCapStyle cap = Qt::FlatCap, Qt::PenJoinStyle join = Qt::RoundJoin)
{
    QPainterPathStroker s;
    s.setWidth(width);
    s.setCapStyle(cap);
    s.setJoinStyle(join);
    s.setMiterLimit(8.0);
    return s.createStroke(spine).simplified();
}

// Rand einer Fläche nach innen (Rahmenformen): Band der Breite t entlang des Umrisses
inline QPainterPath band(const QPainterPath& outer, double t)
{
    QPainterPathStroker s;
    s.setWidth(2.0 * t);
    s.setJoinStyle(Qt::MiterJoin);
    s.setMiterLimit(4.0); // tiefe Einschnitte (Herz oben) abgeschrägt statt langer Spitzen nach innen
    return meet(s.createStroke(outer), outer);
}

// Blockpfeil entlang einer Linie: Schaft der Breite shaft, Spitze headLen lang und headWidth breit
inline QPainterPath arrowAlong(const QPainterPath& spine, double shaft, double headLen, double headWidth)
{
    const double total = spine.length();
    const double stop = std::max(0.0, total - headLen);
    const double pStop = spine.percentAtLength(stop);
    QPainterPath trimmed;
    const int steps = 96;
    for (int i = 0; i <= steps; ++i) {
        const QPointF q = spine.pointAtPercent(pStop * i / steps);
        if (i == 0)
            trimmed.moveTo(q);
        else
            trimmed.lineTo(q);
    }
    const QPointF tip = spine.pointAtPercent(1.0);
    const QPointF base = spine.pointAtPercent(pStop);
    const QPointF dir = unitv(tip - base);
    const QPointF n(-dir.y(), dir.x());
    QPainterPathStroker s;
    s.setWidth(shaft);
    s.setCapStyle(Qt::FlatCap);
    s.setJoinStyle(Qt::RoundJoin);
    const QPainterPath body = s.createStroke(trimmed);
    // Schaft ein wenig unter die Spitze, damit keine Naht bleibt
    const QPainterPath head = poly({base - dir * 0.5 + n * headWidth / 2.0, tip, base - dir * 0.5 - n * headWidth / 2.0});
    return unite({body, head});
}

// Tangentenpunkt von p an den Kreis (c, r); side = ±1
inline QPointF tangentPoint(const QPointF& p, const QPointF& c, double r, int side)
{
    const QPointF d = p - c;
    const double dist = vlen(d);
    const double a = std::acos(std::clamp(r / dist, -1.0, 1.0)) * side;
    const QPointF u = d / dist;
    return c + QPointF(u.x() * std::cos(a) - u.y() * std::sin(a), u.x() * std::sin(a) + u.y() * std::cos(a)) * r;
}

// Zufall mit fester Zahl je Variante
struct Rng {
    quint32 s;
    explicit Rng(quint32 seed) : s(seed * 2654435761u + 0x9e3779b9u) { next(); }
    double next()
    {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return double(s) / 4294967296.0;
    }
    double range(double a, double b) { return a + (b - a) * next(); }
};

// Fläche als glatte Kurven: fein unterteilt (gross gerechnet), lange Strecken mit Zwischenpunkten, dann angepasst;
// Ecken ab 40° bleiben spitz
inline QList<SubPath> fitSmooth(const QPainterPath& region, double tolerance)
{
    QList<SubPath> out;
    const double k = 100.0;
    const double step = std::max(0.5, tolerance * 25.0);
    for (const QPolygonF& poly : QTransform::fromScale(k, k).map(region).toSubpathPolygons()) {
        QList<QPointF> pts;
        for (const QPointF& q : poly)
            if (pts.isEmpty() || vlen(q / k - pts.last()) > tolerance * 0.05)
                pts << q / k;
        while (pts.size() > 1 && vlen(pts.first() - pts.last()) <= tolerance * 0.05)
            pts.removeLast();
        if (pts.size() < 3)
            continue;
        QList<QPointF> clean;
        for (int i = 0; i < pts.size(); ++i) {
            const QPointF a = pts[i], b = pts[(i + 1) % pts.size()];
            clean << a;
            const int n = int(vlen(b - a) / step);
            for (int j = 1; j < n; ++j)
                clean << a + (b - a) * (double(j) / n);
        }
        SubPath sp = pathops::fitPolyline(clean, true, tolerance, 40.0, false);
        if (sp.closed && sp.nodes.size() >= 2)
            out << sp;
    }
    return out;
}

// Krümel entfernen: Teilflächen (auch Löcher) kleiner als minArea fallen weg (Reste von Vereinigungen)
inline QPainterPath withoutCrumbs(const QPainterPath& p, double minArea)
{
    // Fein unterteilt: Bögen werden gross gerechnet in Strecken zerlegt (sonst würden kleine Kreise zu Vielecken)
    const QRectF b = p.boundingRect();
    const double k = 10000.0 / std::max(1e-6, std::max(b.width(), b.height()));
    QPainterPath out;
    for (QPolygonF poly : QTransform::fromScale(k, k).map(p).toSubpathPolygons()) {
        for (QPointF& q : poly)
            q /= k;
        double area = 0;
        for (int i = 0; i < poly.size(); ++i) {
            const QPointF a = poly[i], b = poly[(i + 1) % poly.size()];
            area += a.x() * b.y() - b.x() * a.y();
        }
        if (std::abs(area) / 2.0 >= minArea) {
            out.addPolygon(poly);
            out.closeSubpath();
        }
    }
    return out;
}

inline QPainterPath blobPath(quint32 seed, double wobble)
{
    Rng rng(seed);
    double amp[4], phase[4];
    for (int k = 0; k < 4; ++k) {
        amp[k] = rng.range(0.3, 1.0) * wobble / (k + 1);
        phase[k] = rng.range(0, 360);
    }
    return polar([&](double deg) {
        double r = 40;
        for (int k = 0; k < 4; ++k)
            r += 40 * amp[k] * std::cos(rad((k + 2) * deg + phase[k]));
        return r;
    });
}

inline QPainterPath sineBand(double amplitude, double thickness, double periods, double y0)
{
    QPolygonF p;
    const int n = 160;
    for (int i = 0; i <= n; ++i) {
        const double x = 100.0 * i / n;
        p << QPointF(x, y0 + amplitude * std::sin(2 * kPi * periods * i / n));
    }
    for (int i = n; i >= 0; --i) {
        const double x = 100.0 * i / n;
        p << QPointF(x, y0 + thickness + amplitude * std::sin(2 * kPi * periods * i / n));
    }
    return poly(p);
}

} // namespace geo

} // namespace vek::simple::library
