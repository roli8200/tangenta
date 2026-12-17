// «Einfach» › Elemente › Striche und Akzente (ROKA 15.12.2026): handgezeichnete Striche und Zeichen als eigene,
// berechnete Entwürfe. Jeder Strich entsteht aus einer Mittellinie (Bézier durch Stützpunkte, mit leichtem Zittern) und
// einem Breitenverlauf (spitz auslaufend, Pinsel, Marker, Bleistift, Kreide); die Umrisse werden vereinigt und als glatte
// Kurven angepasst. Ergebnis: ein gefülltes Kurvenobjekt in einer Farbe, das gestochen druckt und beliebig skaliert.
// Zufall mit fester Zahl je Variante: dieselbe Kennung ergibt immer denselben Strich.
#include "SimpleElements.h"

#include "CurveObject.h"
#include "PathOps.h"
#include "SimpleSidebar.h"

#include <QHash>
#include <QPainterPath>
#include <QPolygonF>

#include <algorithm>
#include <cmath>
#include <functional>
#include <numbers>

namespace vek::simple {

namespace {

constexpr double kPi = std::numbers::pi;

// --- Zufall und Rauschen ------------------------------------------------------------------------------------------------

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
    bool chance(double p) { return next() < p; }
};

double hash1(int i, quint32 seed)
{
    quint32 h = quint32(i) * 374761393u + seed * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return double(h ^ (h >> 16)) / 4294967296.0 * 2.0 - 1.0;
}

// Weiches Rauschen −1 … 1
double noise(double x, quint32 seed)
{
    const int i = int(std::floor(x));
    const double f = x - i;
    const double u = f * f * (3 - 2 * f);
    return hash1(i, seed) * (1 - u) + hash1(i + 1, seed) * u;
}

double smoothstep(double x)
{
    x = std::clamp(x, 0.0, 1.0);
    return x * x * (3 - 2 * x);
}

// --- Mittellinien --------------------------------------------------------------------------------------------------------

// Catmull-Rom durch die Punkte, fein abgetastet
QPolygonF spline(const QList<QPointF>& pts, int perSegment = 24, bool closed = false)
{
    QPolygonF out;
    const int n = int(pts.size());
    if (n < 2)
        return QPolygonF(QList<QPointF>(pts.begin(), pts.end()));
    auto at = [&](int i) {
        if (closed)
            return pts[((i % n) + n) % n];
        return pts[std::clamp(i, 0, n - 1)];
    };
    const int segments = closed ? n : n - 1;
    for (int i = 0; i < segments; ++i) {
        const QPointF p0 = at(i - 1), p1 = at(i), p2 = at(i + 1), p3 = at(i + 2);
        for (int k = 0; k < perSegment; ++k) {
            const double t = double(k) / perSegment, t2 = t * t, t3 = t2 * t;
            out << 0.5 * ((2 * p1) + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 + (-p0 + 3 * p1 - 3 * p2 + p3) * t3);
        }
    }
    out << (closed ? pts.first() : pts.last());
    return out;
}

QPolygonF sampled(const std::function<QPointF(double)>& f, int n)
{
    QPolygonF out;
    for (int i = 0; i <= n; ++i)
        out << f(double(i) / n);
    return out;
}

double polyLength(const QPolygonF& p)
{
    double l = 0;
    for (int i = 1; i < p.size(); ++i)
        l += QLineF(p[i - 1], p[i]).length();
    return l;
}

// Gleichmässig in Schritte von step zerlegen
QPolygonF resample(const QPolygonF& p, double step)
{
    QPolygonF out;
    if (p.size() < 2)
        return p;
    out << p.first();
    double carry = 0;
    for (int i = 1; i < p.size(); ++i) {
        const QLineF seg(p[i - 1], p[i]);
        const double len = seg.length();
        double pos = step - carry;
        while (pos <= len) {
            out << seg.pointAt(pos / len);
            pos += step;
        }
        carry = len - (pos - step);
    }
    if (QLineF(out.last(), p.last()).length() > step * 0.25)
        out << p.last();
    return out;
}

// Zittern quer zur Linie (Hand): amp in Einheiten, freq = Wellen je 100 Einheiten Länge
QPolygonF wobble(const QPolygonF& in, double amp, double freq, quint32 seed)
{
    const QPolygonF p = resample(in, 0.5);
    QPolygonF out;
    double l = 0;
    for (int i = 0; i < p.size(); ++i) {
        if (i > 0)
            l += QLineF(p[i - 1], p[i]).length();
        const QPointF a = p[std::max(0, i - 1)], b = p[std::min(int(p.size()) - 1, i + 1)];
        QPointF d = b - a;
        const double dl = std::hypot(d.x(), d.y());
        d = dl > 1e-9 ? d / dl : QPointF(1, 0);
        const QPointF n(-d.y(), d.x());
        out << p[i] + n * (amp * noise(l * freq / 100.0, seed));
    }
    return out;
}

QPolygonF translated(QPolygonF p, double dx, double dy)
{
    p.translate(dx, dy);
    return p;
}

QPolygonF mirroredX(const QPolygonF& p, double axis)
{
    QPolygonF out;
    for (const QPointF& q : p)
        out << QPointF(2 * axis - q.x(), q.y());
    return out;
}

QPolygonF reversed(const QPolygonF& p)
{
    return QPolygonF(QList<QPointF>(p.rbegin(), p.rend()));
}

// --- Breitenverläufe (t = 0 … 1 entlang der Linie) -----------------------------------------------------------------------

using Width = std::function<double(double)>;

// Spitz an beiden Enden (Anstieg a, Auslauf b als Anteil der Länge)
Width tapered(double w, double a = 0.18, double b = 0.3, double tip = 0.08)
{
    return [=](double t) { return w * (tip + (1 - tip) * std::min(smoothstep(t / a), smoothstep((1 - t) / b))); };
}

// Runder Anfang: Viertelellipse statt Spitze (wie ein aufgesetzter Pinsel)
double roundNose(double t, double attack)
{
    const double u = std::clamp(t / attack, 0.0, 1.0);
    return std::sqrt(std::max(0.0, 1.0 - (1.0 - u) * (1.0 - u)));
}

// Pinsel: kräftiger, runder Ansatz, lang auslaufend, mit Unruhe
Width brushWidth(double w, quint32 seed, double attack = 0.06, double tail = 0.55)
{
    return [=](double t) {
        const double body = std::min(roundNose(t, attack), std::pow(std::clamp((1 - t) / tail, 0.0, 1.0), 0.7));
        return w * (0.04 + 0.96 * body) * (1.0 + 0.1 * noise(t * 9, seed));
    };
}

// Marker: gleich breit bis an die Enden (flache Enden wie eine Filzspitze), leicht schwankend
Width markerWidth(double w, quint32 seed)
{
    return [=](double t) { return w * (0.35 + 0.65 * std::min(roundNose(t, 0.018), roundNose(1 - t, 0.018))) * (1.0 + 0.05 * noise(t * 12, seed)); };
}

// Marker und Bleistift: gleichmässig mit leichtem Schwanken, kurze runde Enden
Width even(double w, quint32 seed, double variation = 0.08, double ends = 0.02)
{
    return [=](double t) {
        const double e = std::min(smoothstep(t / ends), smoothstep((1 - t) / ends));
        return w * (0.55 + 0.45 * e) * (1.0 + variation * noise(t * 14, seed));
    };
}

// --- Tinte: alle Flächen eines Zeichens ------------------------------------------------------------------------------------

double signedArea(const QPolygonF& p)
{
    double a = 0;
    for (int i = 0; i < p.size(); ++i) {
        const QPointF& u = p[i];
        const QPointF& v = p[(i + 1) % p.size()];
        a += u.x() * v.y() - v.x() * u.y();
    }
    return a / 2;
}

class Ink {
public:
    // Fläche hinzufügen (immer im selben Umlaufsinn: Überlappungen vereinigen sich)
    void area(QPolygonF p)
    {
        if (p.size() < 3)
            return;
        if (signedArea(p) < 0)
            std::reverse(p.begin(), p.end());
        m_path.addPolygon(p);
        m_path.closeSubpath();
    }
    void disc(const QPointF& c, double r, int n = 28)
    {
        QPolygonF p;
        for (int i = 0; i < n; ++i)
            p << c + QPointF(r * std::cos(2 * kPi * i / n), r * std::sin(2 * kPi * i / n));
        area(p);
    }
    // Strich entlang spine mit Breitenverlauf; caps: runde Enden
    void stroke(const QPolygonF& spineIn, const Width& width, bool caps = false)
    {
        const double total = polyLength(spineIn);
        if (total <= 1e-6)
            return;
        const QPolygonF spine = resample(spineIn, std::clamp(total / 400.0, 0.15, 0.45));
        const int n = int(spine.size());
        if (n < 2)
            return;
        std::vector<double> t(std::size_t(n), 0.0);
        double l = 0;
        for (int i = 1; i < n; ++i) {
            l += QLineF(spine[i - 1], spine[i]).length();
            t[std::size_t(i)] = l / total;
        }
        QPolygonF left, right;
        for (int i = 0; i < n; ++i) {
            const QPointF a = spine[std::max(0, i - 1)], b = spine[std::min(n - 1, i + 1)];
            QPointF d = b - a;
            const double dl = std::hypot(d.x(), d.y());
            d = dl > 1e-12 ? d / dl : QPointF(1, 0);
            const QPointF normal(-d.y(), d.x());
            const double half = std::max(0.0, width(t[std::size_t(i)])) / 2.0;
            left << spine[i] + normal * half;
            right << spine[i] - normal * half;
        }
        // In kurzen Stücken (je für sich ohne Falte), überlappend vereinigt
        constexpr int chunk = 6;
        for (int s = 0; s < n - 1; s += chunk) {
            const int e = std::min(n - 1, s + chunk);
            QPolygonF band;
            for (int i = s; i <= e; ++i)
                band << left[i];
            for (int i = e; i >= s; --i)
                band << right[i];
            area(band);
        }
        if (caps) {
            disc(spine.first(), std::max(0.05, width(0.0) / 2.0), 20);
            disc(spine.last(), std::max(0.05, width(1.0) / 2.0), 20);
        }
    }
    // Wie mit einer breiten Feder: die Breite hängt von der Richtung ab (dünn entlang der Feder, breit quer), Enden spitz
    void nib(const QPolygonF& spineIn, double w, double nibDegrees, double taper = 0.08)
    {
        const QPolygonF spine = resample(spineIn, 0.25);
        const int n = int(spine.size());
        if (n < 3)
            return;
        const double nibAngle = nibDegrees * kPi / 180;
        std::vector<double> widths(static_cast<std::size_t>(n), 0.0);
        double total = polyLength(spine), l = 0;
        for (int i = 0; i < n; ++i) {
            if (i > 0)
                l += QLineF(spine[i - 1], spine[i]).length();
            const QPointF d = spine[std::min(n - 1, i + 1)] - spine[std::max(0, i - 1)];
            const double a = std::atan2(d.y(), d.x());
            const double t = l / total;
            widths[std::size_t(i)] = w * (0.18 + 0.82 * std::abs(std::sin(a - nibAngle))) * std::min(smoothstep(t / taper), smoothstep((1 - t) / taper));
        }
        stroke(spine, [&widths, n](double t) { return widths[std::size_t(std::clamp(int(std::lround(t * (n - 1))), 0, n - 1))]; });
    }
    // Offene Pfeilspitze am Ende einer Linie (zwei Striche); size in Einheiten
    void openHead(const QPolygonF& shaft, double size, double w, double angle = 32, quint32 seed = 1)
    {
        if (shaft.size() < 2)
            return;
        const QPointF tip = shaft.last();
        // Richtung aus den letzten Millimetern
        QPointF back = shaft.first();
        double acc = 0;
        for (int i = int(shaft.size()) - 1; i > 0; --i) {
            acc += QLineF(shaft[i], shaft[i - 1]).length();
            back = shaft[i - 1];
            if (acc > size * 0.8)
                break;
        }
        const QLineF dir(tip, back);
        Rng r(seed);
        for (int side : {-1, 1}) {
            QLineF wing = dir;
            wing.setLength(size * r.range(0.85, 1.1));
            wing.setAngle(dir.angle() + side * (angle + r.range(-4, 4)));
            const QPointF mid = (wing.p1() + wing.p2()) / 2 + QPointF(r.range(-0.3, 0.3), r.range(-0.3, 0.3));
            stroke(spline({wing.p2(), mid, tip}, 10), tapered(w, 0.35, 0.12, 0.35), false);
        }
    }
    // Gefüllte Pfeilspitze (Dreieck mit leicht gewölbten Seiten)
    void filledHead(const QPolygonF& shaft, double size, double angle = 26)
    {
        if (shaft.size() < 2)
            return;
        const QPointF tip = shaft.last();
        QPointF back = shaft.first();
        double acc = 0;
        for (int i = int(shaft.size()) - 1; i > 0; --i) {
            acc += QLineF(shaft[i], shaft[i - 1]).length();
            back = shaft[i - 1];
            if (acc > size)
                break;
        }
        const QLineF dir(tip, back);
        QLineF a = dir, b = dir;
        a.setLength(size);
        b.setLength(size);
        a.setAngle(dir.angle() + angle);
        b.setAngle(dir.angle() - angle);
        QLineF inner = dir;
        inner.setLength(size * 0.72);
        area(spline({tip, a.p2(), inner.p2(), b.p2()}, 8, true));
    }
    const QPainterPath& path() const { return m_path; }

private:
    QPainterPath m_path;
};

// --- Die Zeichen -------------------------------------------------------------------------------------------------------------

enum class Group { Underline, Brush, Divider, Arrow, Mark, Bracket };

struct Spec {
    const char* type;     // Kennung ohne Nummer
    Group group;
    const char* name;     // deutscher Name (tr)
    const char* keywords; // deutsch und englisch
    int variants;
    double scale;  // Breite im Verhältnis zu den Formen (ein Drittel der Seite)
    bool second;   // in der Zweitfarbe (Leuchtmarker)
    std::function<void(Ink&, Rng&, int)> draw;
};

// Linie von links nach rechts über die Breite 100 mit sanftem Bogen
QPolygonF easyLine(Rng& r, double x0 = 0, double x1 = 100, double bend = 2.0, double rise = 2.0)
{
    const double y0 = r.range(-0.6, 0.6);
    return spline({QPointF(x0, y0), QPointF(x0 + (x1 - x0) * 0.3, y0 + r.range(-bend, bend) * 0.5),
                   QPointF(x0 + (x1 - x0) * 0.7, y0 + r.range(-bend, bend) * 0.5 - rise * 0.4), QPointF(x1, y0 - rise * r.range(0.4, 1.0))},
                  40);
}

// Ein Strang einer Kreide- oder Trockenpinselspur, mit Lücken
void bristles(Ink& ink, Rng& r, const QPolygonF& spine, double width, int count, double gaps)
{
    for (int b = 0; b < count; ++b) {
        const double offset = (double(b) / std::max(1, count - 1) - 0.5) * width;
        const QPolygonF base = wobble(spine, 0.25, 6, quint32(r.next() * 1e6));
        // quer versetzt
        QPolygonF shifted;
        const QPolygonF rs = resample(base, 0.5);
        for (int i = 0; i < rs.size(); ++i) {
            const QPointF a = rs[std::max(0, i - 1)], c = rs[std::min(int(rs.size()) - 1, i + 1)];
            QPointF d = c - a;
            const double dl = std::hypot(d.x(), d.y());
            d = dl > 1e-9 ? d / dl : QPointF(1, 0);
            shifted << rs[i] + QPointF(-d.y(), d.x()) * offset;
        }
        // Teilstücke mit Lücken
        double start = r.range(0.0, 0.12);
        const double end = r.range(0.85, 1.0);
        while (start < end) {
            const double len = r.range(0.25, 0.7) * (1.0 - gaps * 0.5);
            const double stop = std::min(end, start + len);
            QPolygonF piece;
            const int n = int(shifted.size());
            for (int i = int(start * (n - 1)); i <= int(stop * (n - 1)); ++i)
                piece << shifted[i];
            if (piece.size() > 3)
                ink.stroke(piece, tapered(r.range(0.45, 0.95), 0.08, 0.25, 0.2));
            start = stop + (r.chance(gaps) ? r.range(0.02, 0.08) : 0.0);
            if (!r.chance(gaps))
                break;
        }
    }
}

// Raute, Kreis, Stern, Herz als Mitte einer Trennlinie
void centreMotif(Ink& ink, const QString& kind, const QPointF& c, double size)
{
    if (kind == QLatin1String("diamond")) {
        ink.area(QPolygonF({c + QPointF(0, -size), c + QPointF(size * 0.75, 0), c + QPointF(0, size), c + QPointF(-size * 0.75, 0)}));
    } else if (kind == QLatin1String("ring")) {
        QPolygonF ring = sampled([&](double t) { return c + QPointF(size * std::cos(2 * kPi * t), size * std::sin(2 * kPi * t)); }, 64);
        ink.stroke(ring, [size](double) { return size * 0.35; }, true);
    } else if (kind == QLatin1String("star")) {
        QPolygonF star;
        for (int i = 0; i < 8; ++i) {
            const double a = kPi / 4 * i - kPi / 2;
            const double rr = i % 2 ? size * 0.32 : size * 1.15;
            star << c + QPointF(rr * std::cos(a), rr * std::sin(a));
        }
        ink.area(spline(QList<QPointF>(star.begin(), star.end()), 4, true));
    } else if (kind == QLatin1String("heart")) {
        QPolygonF heart = sampled(
            [&](double t) {
                const double a = 2 * kPi * t;
                const double x = 16 * std::pow(std::sin(a), 3);
                const double y = 13 * std::cos(a) - 5 * std::cos(2 * a) - 2 * std::cos(3 * a) - std::cos(4 * a);
                return c + QPointF(x, -y) * (size / 16.0);
            },
            64);
        ink.area(heart);
    }
}

// Schnörkel: S-Bogen, der in eine Spirale einläuft (halbe Zierlinie, rechts der Mitte)
QPolygonF flourishHalf(double cx, double length, double curl, Rng& r)
{
    Q_UNUSED(r);
    const QPointF centre(cx + length - curl * 1.1, -curl * 0.15);
    QPolygonF path = spline({QPointF(cx + 2.5, 0), QPointF(cx + length * 0.3, -curl * 0.75), QPointF(cx + length * 0.6, curl * 0.55),
                             centre + QPointF(0, curl * 1.05)},
                            30);
    // Spirale: von unten im Uhrzeigersinn nach innen
    for (int i = 1; i <= 60; ++i) {
        const double u = i / 60.0;
        const double a = kPi / 2 - 2 * kPi * 1.15 * u;
        const double rr = curl * 1.05 * (1.0 - 0.72 * u);
        path << centre + QPointF(rr * std::cos(a), rr * std::sin(a));
    }
    return path;
}

const QList<Spec>& specs()
{
    using G = Group;
    static const QList<Spec> list{
        // --- Unterstreichungen ------------------------------------------------------------------------------------------
        {"u-brush", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pinsel-Unterstrich"), "unterstreichen unterstreichung strich pinsel underline brush stroke line", 5, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             QPolygonF line = wobble(easyLine(r, 0, 100, 3, v % 2 ? 3 : -1), 0.35, 3, quint32(v + 11));
             if (v % 3 == 2)
                 line = reversed(line); // dick rechts
             ink.stroke(line, brushWidth(r.range(3.4, 4.6), quint32(v + 3), 0.05, r.range(0.45, 0.7)));
         }},
        {"u-double", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Doppelte Unterstreichung"), "doppelt unterstreichen double underline two lines", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             ink.stroke(wobble(easyLine(r, 0, 100, 2, 1), 0.3, 3, quint32(v + 21)), tapered(r.range(2.6, 3.2), 0.12, 0.35));
             const double s = r.range(6, 16), e = r.range(82, 95);
             ink.stroke(translated(wobble(easyLine(r, s, e, 2, 1), 0.3, 3, quint32(v + 31)), 0, r.range(5.0, 6.5)), tapered(r.range(2.0, 2.6), 0.15, 0.35));
         }},
        {"u-wavy", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wellige Unterstreichung"), "wellig welle unterstreichen wavy wave underline squiggle", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double waves = 3 + v, amp = r.range(2.2, 3.2);
             QPolygonF line = sampled([&](double t) { return QPointF(t * 100, -amp * std::sin(t * waves * 2 * kPi) * (0.85 + 0.15 * noise(t * 5, quint32(v)))); }, 400);
             ink.stroke(wobble(line, 0.25, 4, quint32(v + 41)), tapered(r.range(2.4, 3.0), 0.08, 0.2));
         }},
        {"u-zigzag", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zickzack-Unterstreichung"), "zickzack unterstreichen zigzag underline", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const int teeth = 9 + 3 * v;
             QList<QPointF> pts;
             for (int i = 0; i <= teeth; ++i)
                 pts << QPointF(100.0 * i / teeth + r.range(-0.6, 0.6), (i % 2 ? -1 : 1) * r.range(2.0, 2.8));
             QPolygonF line;
             for (int i = 1; i < pts.size(); ++i)
                 for (int k = 0; k < 8; ++k)
                     line << pts[i - 1] + (pts[i] - pts[i - 1]) * (k / 8.0);
             line << pts.last();
             ink.stroke(line, tapered(r.range(1.8, 2.3), 0.06, 0.15, 0.3));
         }},
        {"u-scribble", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gekritzelte Unterstreichung"), "gekritzel kritzel kringel unterstreichen scribble underline swirl", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Hin und her wie mit schneller Hand: jede Bahn etwas tiefer und kürzer, runde Wenden, leicht schräg
             const double passes = 3.0 + v;
             const double height = 4.6 * passes, slant = r.range(-2.5, 1.0);
             QPolygonF line = sampled([&](double t) {
                 const double phase = kPi * passes * t;
                 const double shrink = 1.0 - 0.28 * t;
                 const double x = 50 - 49 * shrink * std::cos(phase) + 3 * noise(t * 6, quint32(v + 5));
                 // Tiefer geht es vor allem in den Wenden (runde Bögen), die Bahnen selbst laufen fast waagrecht
                 const double y = height / passes / kPi * (phase + std::sin(phase) * std::cos(phase)) + slant * std::cos(phase) * 0.4
                                  + 0.6 * noise(t * 9, quint32(v + 8));
                 return QPointF(x, y);
             }, 700);
             ink.stroke(line, tapered(r.range(1.9, 2.3), 0.05, 0.12, 0.25));
         }},
        {"u-marker", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Marker-Unterstreichung"), "marker leuchtmarker textmarker unterstreichen hervorheben highlight highlighter underline", 3, 1.0, true,
         [](Ink& ink, Rng& r, int v) {
             const QPolygonF line = wobble(easyLine(r, 1, 99, 1.4, v == 1 ? 2.5 : 0.6), 0.25, 3, quint32(v + 61));
             ink.stroke(line, markerWidth(r.range(6.5, 8.5), quint32(v + 7)));
         }},
        {"u-pencil", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bleistift-Unterstreichung"), "bleistift unterstreichen pencil sketch underline thin", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             for (int pass = 0; pass < 2; ++pass) {
                 const double s = pass ? r.range(4, 14) : 0, e = pass ? r.range(84, 98) : 100;
                 QPolygonF line = wobble(easyLine(r, s, e, 1.5, 1), 0.35, 9, quint32(v * 7 + pass));
                 ink.stroke(translated(line, 0, pass * r.range(0.8, 1.6)), even(r.range(0.9, 1.2), quint32(v + pass + 70), 0.25, 0.03), true);
             }
         }},
        {"u-chalk", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kreide-Strich"), "kreide trockener pinsel unterstreichen chalk dry brush underline rough", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const QPolygonF line = easyLine(r, 0, 100, 2, 1.5);
             ink.stroke(wobble(line, 0.2, 5, quint32(v + 77)), brushWidth(2.6 + 0.4 * v, quint32(v + 13), 0.04, 0.3));
             bristles(ink, r, line, 4.2 + 0.6 * v, 5 + v, 0.3);
         }},
        {"u-loop", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Unterstreichung mit Schlaufe"), "schlaufe schleife unterstreichen loop underline curl", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Linie mit einer runden Schlaufe nach oben (wie ein geschriebenes «l»)
             const double lx = v ? 78 : 18, rr = 4.6;
             QPolygonF line = spline({QPointF(0, 1), QPointF(lx * 0.5, 0.8), QPointF(lx - 2, 0.4)}, 20);
             const QPointF centre(lx, 0.4 - rr);
             for (int i = 1; i <= 40; ++i) {
                 const double a = kPi / 2 - 2 * kPi * i / 40.0;
                 line << centre + QPointF(rr * 0.85 * std::cos(a) + 2.0 * i / 40.0, rr * std::sin(a) * 1.15 + 0.6);
             }
             const QPolygonF rest = spline({line.last(), QPointF(lx + 8, 1.0), QPointF((lx + 100) / 2, 0.3), QPointF(100, -0.8)}, 20);
             for (int i = 1; i < rest.size(); ++i)
                 line << rest[i];
             ink.stroke(wobble(line, 0.2, 3, quint32(v + 81)), tapered(r.range(2.2, 2.7), 0.05, 0.3));
         }},
        {"u-swash", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Schwungvolle Unterstreichung"), "schwung swash unterstreichen underline flourish thick thin", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             QList<QPointF> pts{QPointF(0, 2.5), QPointF(35, 3.6), QPointF(75, 2.2), QPointF(96, -2.5), QPointF(99, -6.5 - v)};
             ink.stroke(spline(pts, 30), [v](double t) { return 4.4 * (0.08 + 0.92 * smoothstep(t / 0.25)) * std::pow(1 - t, 0.9 + 0.2 * v) + 0.2; });
         }},
        // Weitere Linien (ROKA 17.12.2026): Haarlinie, Kringellinie, Aufschwung, gestaffelt
        {"u-hair", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Feine Haarlinie"), "fein haarlinie dünn feder linie unterstreichen fine hairline thin pen line underline", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Dünn mit spitzen Enden, wie mit der Feder in einem Zug; v = 1 mit einer kürzeren zweiten Linie
             ink.stroke(wobble(easyLine(r, 0, 100, 1.2, v == 2 ? 2.6 : 0.8), 0.15, 2, quint32(v + 91)), tapered(r.range(1.1, 1.4), 0.3, 0.4, 0.04));
             if (v == 1)
                 ink.stroke(translated(wobble(easyLine(r, 14, 86, 1.0, 0.6), 0.15, 2, quint32(v + 93)), 0, 3.4), tapered(0.9, 0.3, 0.4, 0.04));
         }},
        {"u-coil", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kringellinie"), "kringel schlaufen kringellinie telefonschnur unterstreichen coil loops curly loop line underline", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Viele kleine Schlaufen in einem Zug (wie eine Telefonschnur), gegen das Ende etwas flacher
             const int loops = 8 + 4 * v;
             const double s = 92.0 / (2 * kPi * loops), rad = s * r.range(1.7, 2.0);
             const QPolygonF line = sampled([&](double t) {
                 const double a = 2 * kPi * loops * t;
                 const double fade = 1.0 - 0.25 * t;
                 return QPointF(4 + s * a + rad * fade * std::sin(a), -rad * 1.25 * fade * (1 - std::cos(a)) + 0.4 * noise(t * 7, quint32(v + 3)));
             }, 60 * loops);
             ink.stroke(line, tapered(r.range(1.3, 1.6), 0.04, 0.1, 0.3));
         }},
        {"u-flick", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strich mit Aufschwung"), "aufschwung haken schwung ende unterstreichen flick hook tick underline", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Fast gerade, am Ende ein kurzer Haken nach oben (v = 1 flacher und länger auslaufend)
             const QList<QPointF> pts = v ? QList<QPointF>{QPointF(0, 0.8), QPointF(45, 0.4), QPointF(85, 0.9), QPointF(95, -1.5), QPointF(99, -4.5)}
                                          : QList<QPointF>{QPointF(0, 0.5), QPointF(40, 1.2), QPointF(80, 1.0), QPointF(93, 0.2), QPointF(97, -3.5), QPointF(98.5, -7)};
             const double w = r.range(2.6, 3.0);
             ink.stroke(wobble(spline(pts, 30), 0.2, 3, quint32(v + 101)),
                        [w](double t) { return w * (0.25 + 0.75 * smoothstep(t / 0.1)) * (1.0 - 0.75 * smoothstep((t - 0.75) / 0.25)) + 0.15; });
         }},
        {"u-stack", G::Underline, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gestaffelte Striche"), "gestaffelt mehrere striche parallel unterstreichen stacked strokes lines underline", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Drei (v = 1: zwei) Striche untereinander, jeder etwas kürzer und versetzt
             const int n = 3 - v;
             for (int i = 0; i < n; ++i) {
                 const double s = i * r.range(6, 10), e = 100 - i * r.range(14, 20);
                 ink.stroke(translated(wobble(easyLine(r, s, e, 1.2, 0.8), 0.25, 3, quint32(v * 5 + i + 111)), 0, i * 4.4),
                            tapered(r.range(2.2, 2.6) - i * 0.4, 0.1, 0.35));
             }
         }},
        // --- Pinselstriche und Swooshes -------------------------------------------------------------------------------
        {"sw-arc", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bogen-Swoosh"), "swoosh schwung bogen pinsel arc brush curve", 4, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double lift = r.range(14, 26);
             QList<QPointF> pts{QPointF(0, lift * 0.55), QPointF(30, lift * 0.95), QPointF(70, lift * 0.55), QPointF(100, 0)};
             QPolygonF line = spline(pts, 30);
             if (v % 2)
                 line = reversed(mirroredX(line, 50));
             ink.stroke(wobble(line, 0.2, 3, quint32(v + 91)), [v](double t) {
                 return 6.2 * (0.05 + 0.95 * smoothstep(t / 0.45)) * std::pow(std::clamp((1 - t) / 0.4, 0.0, 1.0), v % 2 ? 0.8 : 1.3) + 0.1;
             });
         }},
        {"sw-s", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "S-Swoosh"), "swoosh schwung pinsel s-kurve brush s curve", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             QList<QPointF> pts{QPointF(0, 10), QPointF(22, 0), QPointF(50, 6), QPointF(78, 13), QPointF(100, 2)};
             ink.stroke(wobble(spline(pts, 30), 0.25, 3, quint32(v + 101)), brushWidth(r.range(5.0, 6.5), quint32(v + 5), 0.1, 0.4));
         }},
        {"sw-circle", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kreis-Swoosh"), "kreis ring swoosh pinsel circle brush ring enso", 2, 0.7, false,
         [](Ink& ink, Rng& r, int v) {
             const double span = v ? 0.88 : 0.95;
             QPolygonF ring = sampled([&](double t) {
                 const double a = -kPi * 0.6 + 2 * kPi * span * t;
                 const double rr = 46 + 2.5 * noise(t * 4, quint32(v + 3));
                 return QPointF(50 + rr * std::cos(a), 50 + rr * std::sin(a));
             }, 300);
             ink.stroke(ring, brushWidth(r.range(8, 10), quint32(v + 15), 0.04, 0.5));
         }},
        {"sw-double", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Doppel-Swoosh"), "doppel swoosh schwung double swoosh brush", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             for (int k = 0; k < 2; ++k) {
                 const double y = k * 7.5, inset = k * r.range(6, 12);
                 QList<QPointF> pts{QPointF(inset, 10 + y), QPointF(35, 15 + y), QPointF(70, 9 + y), QPointF(100 - inset * 0.5, y)};
                 ink.stroke(wobble(spline(pts, 30), 0.2, 3, quint32(v * 3 + k)), brushWidth(k ? 3.2 : 4.4, quint32(v + k + 9), 0.08, 0.5));
             }
         }},
        {"sw-dry", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Trockener Pinselstrich"), "trocken pinsel struktur dry brush stroke texture rough", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             QList<QPointF> pts{QPointF(0, 2), QPointF(40, r.range(-2, 2)), QPointF(100, v == 1 ? -6 : 0)};
             const QPolygonF line = spline(pts, 40);
             ink.stroke(line, brushWidth(8.0, quint32(v + 19), 0.04, 0.35));
             bristles(ink, r, line, 9.5, 8 + v * 2, 0.3);
         }},
        {"sw-dab", G::Brush, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pinseltupfer"), "tupfer klecks pinsel dab blob brush mark", 2, 0.55, false,
         [](Ink& ink, Rng& r, int v) {
             QList<QPointF> pts{QPointF(0, 6), QPointF(30, 2), QPointF(70, 4), QPointF(100, 0)};
             ink.stroke(spline(pts, 30), [v](double t) { return (18 + 4 * v) * std::pow(std::sin(kPi * std::clamp(t, 0.0, 1.0)), 0.55) * (1 + 0.1 * noise(t * 10, quint32(v))); });
             Q_UNUSED(r);
         }},
        // --- Trennlinien und Zierlinien --------------------------------------------------------------------------------
        {"d-dots", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Punktlinie"), "punkte gepunktet trenner trennlinie dots dotted divider", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const int n = v == 0 ? 24 : v == 1 ? 12 : 15;
             for (int i = 0; i < n; ++i) {
                 const double t = double(i) / (n - 1);
                 double rad = v == 0 ? 0.9 : v == 1 ? 1.6 : 0.5 + 1.5 * std::sin(kPi * t);
                 ink.disc(QPointF(t * 100 + r.range(-0.3, 0.3), r.range(-0.3, 0.3)), rad * r.range(0.85, 1.1), 18);
             }
         }},
        {"d-dashes", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strichellinie"), "gestrichelt striche trenner trennlinie dashed dashes divider", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const int n = v ? 8 : 12;
             for (int i = 0; i < n; ++i) {
                 const double x = 100.0 * i / n, len = 100.0 / n * r.range(0.5, 0.65);
                 ink.stroke(spline({QPointF(x, r.range(-0.4, 0.4)), QPointF(x + len, r.range(-0.4, 0.4))}, 6), tapered(v ? 2.2 : 1.6, 0.2, 0.3, 0.3));
             }
         }},
        {"d-dotdash", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strich-Punkt-Linie"), "strich punkt trenner dash dot divider", 1, 1.0, false,
         [](Ink& ink, Rng& r, int) {
             for (int i = 0; i < 9; ++i) {
                 const double x = 100.0 * i / 9;
                 ink.stroke(spline({QPointF(x, 0), QPointF(x + 6.5, r.range(-0.3, 0.3))}, 6), tapered(1.8, 0.2, 0.3, 0.3));
                 if (i < 8)
                     ink.disc(QPointF(x + 8.9, 0), 0.9);
             }
         }},
        {"d-diamond", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Trenner mit Raute"), "raute mitte trenner zierlinie diamond divider ornament", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             ink.stroke(spline({QPointF(0, 0), QPointF(42, 0)}, 20), tapered(1.6, 0.9, 0.05, 0.05));
             ink.stroke(spline({QPointF(58, 0), QPointF(100, 0)}, 20), tapered(1.6, 0.05, 0.9, 0.05));
             centreMotif(ink, QStringLiteral("diamond"), QPointF(50, 0), 3.4);
             if (v) {
                 ink.disc(QPointF(44.2, 0), 0.9);
                 ink.disc(QPointF(55.8, 0), 0.9);
             }
         }},
        {"d-ring", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Trenner mit Kreis"), "kreis ring mitte trenner circle divider", 1, 1.0, false,
         [](Ink& ink, Rng&, int) {
             ink.stroke(spline({QPointF(0, 0), QPointF(44, 0)}, 20), tapered(1.5, 0.9, 0.05, 0.05));
             ink.stroke(spline({QPointF(56, 0), QPointF(100, 0)}, 20), tapered(1.5, 0.05, 0.9, 0.05));
             centreMotif(ink, QStringLiteral("ring"), QPointF(50, 0), 3.2);
         }},
        {"d-star", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Trenner mit Stern"), "stern funkeln mitte trenner star sparkle divider", 1, 1.0, false,
         [](Ink& ink, Rng&, int) {
             ink.stroke(spline({QPointF(0, 0), QPointF(43, 0)}, 20), tapered(1.5, 0.9, 0.05, 0.05));
             ink.stroke(spline({QPointF(57, 0), QPointF(100, 0)}, 20), tapered(1.5, 0.05, 0.9, 0.05));
             centreMotif(ink, QStringLiteral("star"), QPointF(50, 0), 4.2);
         }},
        {"d-threedots", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Drei Punkte"), "drei punkte trenner three dots divider", 1, 0.6, false,
         [](Ink& ink, Rng&, int) {
             for (int i = 0; i < 3; ++i)
                 ink.disc(QPointF(30 + 20 * i, 0), 4.2);
         }},
        {"d-flourish", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zierlinie mit Schnörkel"), "schnörkel zierlinie ornament trenner flourish ornamental divider scroll", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double curl = 4.0 + v;
             const QPolygonF right = flourishHalf(50, 46 + v * 1.5, curl, r);
             ink.nib(right, 2.4, 35, 0.05);
             ink.nib(mirroredX(right, 50), 2.4, -35, 0.05);
             if (v == 0)
                 centreMotif(ink, QStringLiteral("diamond"), QPointF(50, 0), 2.6);
             else if (v == 1)
                 ink.disc(QPointF(50, 0), 2.2);
             else
                 centreMotif(ink, QStringLiteral("heart"), QPointF(50, -0.5), 3.2);
         }},
        {"d-wave", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wellenlinie"), "welle wellenlinie trenner wave divider", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             const double waves = v ? 6 : 3.5;
             ink.stroke(sampled([&](double t) { return QPointF(t * 100, -1.8 * std::sin(t * waves * 2 * kPi)); }, 300), tapered(1.6, 0.1, 0.1, 0.1));
         }},
        {"d-vine", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Rankenlinie"), "ranke blätter zweig trenner vine leaves branch divider", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const QPolygonF stem = sampled([&](double t) { return QPointF(t * 100, -1.2 * std::sin(t * 2.5 * 2 * kPi)); }, 300);
             ink.stroke(stem, tapered(1.2, 0.1, 0.1, 0.15));
             const int leaves = v ? 12 : 8;
             for (int i = 1; i < leaves; ++i) {
                 const double t = double(i) / leaves;
                 const QPointF base(t * 100, -1.2 * std::sin(t * 2.5 * 2 * kPi));
                 const double side = i % 2 ? -1 : 1;
                 const double len = r.range(4.5, 6.0), ang = side * r.range(35, 55) * kPi / 180;
                 const QPointF tip = base + QPointF(len * std::cos(ang) * 0.7, side * len * std::abs(std::sin(ang)));
                 const QPointF mid = (base + tip) / 2, n = QPointF(-(tip - base).y(), (tip - base).x()) * 0.28;
                 ink.area(spline({base, mid + n, tip, mid - n}, 8, true));
             }
         }},
        {"d-heart", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Trenner mit Herz"), "herz liebe trenner heart love divider", 1, 1.0, false,
         [](Ink& ink, Rng&, int) {
             ink.stroke(spline({QPointF(0, 0), QPointF(43, 0)}, 20), tapered(1.5, 0.9, 0.05, 0.05));
             ink.stroke(spline({QPointF(57, 0), QPointF(100, 0)}, 20), tapered(1.5, 0.05, 0.9, 0.05));
             centreMotif(ink, QStringLiteral("heart"), QPointF(50, -0.4), 4.0);
         }},
        {"d-double", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Doppellinie"), "doppellinie zwei linien trenner double line divider", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             ink.stroke(spline({QPointF(0, -1.6), QPointF(100, -1.6)}, 20), tapered(v ? 1.8 : 1.2, 0.06, 0.06, 0.2));
             ink.stroke(spline({QPointF(v ? 8 : 0, 1.6), QPointF(v ? 92 : 100, 1.6)}, 20), tapered(v ? 0.8 : 1.2, 0.06, 0.06, 0.2));
         }},
        {"d-curl", G::Divider, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Linie mit Kringel"), "kringel schlaufe mitte trenner zierlinie curl loop middle divider", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             // Ein Zug von links nach rechts, in der Mitte eine (v = 1: drei) Schlaufe nach oben
             const int loops = v ? 3 : 1;
             const double rad = v ? 2.9 : 3.4, s = rad * 0.55;
             const double x0 = 50 - kPi * loops * s;
             QPolygonF line = spline({QPointF(0, 0.6), QPointF(x0 * 0.5, -0.4), QPointF(x0, 0)}, 24);
             for (int i = 1; i <= 50 * loops; ++i) {
                 const double a = 2 * kPi * loops * i / (50.0 * loops);
                 line << QPointF(x0 + s * a + rad * std::sin(a), -rad * 1.1 * (1 - std::cos(a)));
             }
             const QPolygonF rest = spline({line.last(), QPointF((line.last().x() + 100) / 2, 0.5), QPointF(100, -0.5)}, 24);
             for (int i = 1; i < rest.size(); ++i)
                 line << rest[i];
             ink.stroke(wobble(line, 0.15, 3, quint32(v + 121)), tapered(v ? 1.4 : r.range(1.6, 1.9), 0.15, 0.2, 0.2));
         }},
        // --- Handgezeichnete Pfeile ------------------------------------------------------------------------------------
        {"a-straight", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gezeichneter Pfeil"), "pfeil gerade hand arrow straight drawn", 3, 0.8, false,
         [](Ink& ink, Rng& r, int v) {
             const double rise = v == 1 ? 18 : v == 2 ? -6 : 2;
             QPolygonF shaft = wobble(spline({QPointF(0, rise), QPointF(45, rise * 0.55 + r.range(-1, 1)), QPointF(100, 0)}, 30), 0.3, 3, quint32(v + 121));
             ink.stroke(shaft, tapered(2.4, 0.15, 0.05, 0.3));
             ink.openHead(shaft, 12, 2.3, 34, quint32(v + 7));
         }},
        {"a-curved", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gebogener Pfeil"), "pfeil gebogen bogen arrow curved arc", 3, 0.8, false,
         [](Ink& ink, Rng& r, int v) {
             const double h = 22 + 8 * v;
             QPolygonF shaft = wobble(spline({QPointF(0, h), QPointF(20, h * 0.25), QPointF(60, -h * 0.15), QPointF(100, h * 0.1)}, 30), 0.25, 3, quint32(v + 131));
             if (v == 2)
                 shaft = reversed(mirroredX(shaft, 50));
             ink.stroke(shaft, tapered(2.4, 0.12, 0.05, 0.3));
             ink.openHead(shaft, 11, 2.3, 32, quint32(v + 17));
             Q_UNUSED(r);
         }},
        {"a-loop", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pfeil mit Schlaufe"), "pfeil schlaufe schleife arrow loop curl", 3, 0.8, false,
         [](Ink& ink, Rng& r, int v) {
             // Gerade hin, eine runde Schlaufe nach oben, weiter zur Spitze
             const double lx = 40 + 6 * v, rr = 8.5 + 1.5 * v;
             QPolygonF shaft = spline({QPointF(0, 10), QPointF(lx * 0.55, 7), QPointF(lx, 2.5)}, 20);
             const QPointF centre(lx + 1, 2.5 - rr);
             for (int i = 1; i <= 50; ++i) {
                 const double a = kPi / 2 - 2 * kPi * i / 50.0; // einmal herum, unten beginnend
                 shaft << centre + QPointF(rr * std::cos(a) * 0.9 + 3.0 * i / 50.0, rr * std::sin(a)); // von unten, vorwärts versetzt
             }
             const QPolygonF rest = spline({shaft.last(), QPointF(lx + rr * 1.6, 3.0), QPointF(100, -8 - v * 5)}, 24);
             for (int i = 1; i < rest.size(); ++i)
                 shaft << rest[i];
             shaft = wobble(shaft, 0.25, 3, quint32(v + 141));
             ink.stroke(shaft, tapered(2.3, 0.1, 0.04, 0.3));
             ink.openHead(shaft, 11, 2.2, 32, quint32(v + 27));
             Q_UNUSED(r);
         }},
        {"a-bent", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abgewinkelter Pfeil"), "pfeil winkel ecke abbiegen arrow bent elbow turn", 2, 0.7, false,
         [](Ink& ink, Rng& r, int v) {
             const QList<QPointF> pts = v ? QList<QPointF>{QPointF(0, 0), QPointF(55, 1), QPointF(62, 6), QPointF(64, 45)}
                                          : QList<QPointF>{QPointF(10, 50), QPointF(10, 12), QPointF(16, 2), QPointF(100, 0)};
             QPolygonF shaft = wobble(spline(pts, 30), 0.3, 3, quint32(v + 151));
             ink.stroke(shaft, tapered(2.4, 0.1, 0.04, 0.35));
             ink.openHead(shaft, 10, 2.3, 34, quint32(v + 37));
             Q_UNUSED(r);
         }},
        {"a-zigzag", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Zickzack-Pfeil"), "pfeil zickzack blitz arrow zigzag", 1, 0.8, false,
         [](Ink& ink, Rng&, int) {
             const QList<QPointF> corners{QPointF(0, 16), QPointF(28, 2), QPointF(44, 16), QPointF(70, 0), QPointF(80, 10), QPointF(100, -4)};
             QPolygonF shaft;
             for (int i = 1; i < corners.size(); ++i)
                 for (int k = 0; k < 10; ++k)
                     shaft << corners[i - 1] + (corners[i] - corners[i - 1]) * (k / 10.0);
             shaft << corners.last();
             ink.stroke(shaft, tapered(2.3, 0.1, 0.04, 0.35));
             ink.openHead(shaft, 10, 2.2, 32, 47);
         }},
        {"a-double", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gezeichneter Doppelpfeil"), "doppelpfeil beide richtungen double arrow both ways", 2, 0.8, false,
         [](Ink& ink, Rng& r, int v) {
             QPolygonF shaft = wobble(spline({QPointF(0, 0), QPointF(50, v ? -9 : r.range(-1, 1)), QPointF(100, 0)}, 30), 0.25, 3, quint32(v + 161));
             ink.stroke(shaft, [](double t) { return 2.2 * (0.4 + 0.6 * std::sin(kPi * t)); });
             ink.openHead(shaft, 10, 2.1, 32, quint32(v + 57));
             ink.openHead(reversed(shaft), 10, 2.1, 32, quint32(v + 67));
         }},
        {"a-scurve", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "S-Pfeil"), "pfeil s-kurve geschwungen arrow s curve wavy", 2, 0.8, false,
         [](Ink& ink, Rng&, int v) {
             QPolygonF shaft = spline({QPointF(0, 20), QPointF(25, 4), QPointF(55, 22), QPointF(80, 14), QPointF(100, v ? -8 : 2)}, 30);
             ink.stroke(shaft, tapered(2.4, 0.1, 0.04, 0.3));
             ink.openHead(shaft, 11, 2.2, 32, quint32(v + 77));
         }},
        {"a-filled", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Pfeil mit voller Spitze"), "pfeil spitze dreieck arrow filled head triangle", 2, 0.8, false,
         [](Ink& ink, Rng& r, int v) {
             QPolygonF shaft = wobble(spline({QPointF(0, v ? 16 : 3), QPointF(50, v ? 2 : -1), QPointF(92, 0)}, 30), 0.25, 3, quint32(v + 171));
             ink.stroke(shaft, brushWidth(3.6, quint32(v + 3), 0.08, 0.2));
             QPolygonF tipLine = shaft;
             tipLine << shaft.last() + (shaft.last() - shaft[shaft.size() - 3]) * 2.5;
             ink.filledHead(tipLine, 13, 27);
             Q_UNUSED(r);
         }},
        {"a-spiral", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Spiralpfeil"), "pfeil spirale wirbel arrow spiral swirl", 1, 0.7, false,
         [](Ink& ink, Rng&, int) {
             QPolygonF shaft = sampled([](double t) {
                 const double a = 3.2 * kPi * t;
                 const double rr = 4 + 20 * t;
                 return QPointF(30 + rr * std::cos(a) + 60 * std::pow(t, 3), 30 + rr * std::sin(a) - 10 * std::pow(t, 3));
             }, 300);
             ink.stroke(shaft, tapered(1.7, 0.15, 0.04, 0.3));
             ink.openHead(shaft, 8, 1.7, 32, 87);
         }},
        {"a-bounce", G::Arrow, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Hüpfender Pfeil"), "pfeil hüpfen sprung bogen arrow bounce hop", 2, 0.9, false,
         [](Ink& ink, Rng&, int v) {
             const int hops = 2 + v;
             QPolygonF shaft = sampled([&](double t) { return QPointF(t * 100, -std::abs(std::sin(t * hops * kPi)) * (18 - 10 * t)); }, 300);
             ink.stroke(shaft, tapered(2.2, 0.08, 0.04, 0.3));
             ink.openHead(shaft, 9, 2.1, 32, quint32(v + 97));
         }},
        // --- Kreise und Markierungen ----------------------------------------------------------------------------------
        {"m-scribble", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gekritzelter Kreis"), "kringel kreis gekritzel einkreisen markierung scribble circle doodle mark", 3, 0.9, false,
         [](Ink& ink, Rng& r, int v) {
             const double turns = 2.0 + 0.4 * v;
             QPolygonF loop = sampled([&](double t) {
                 const double a = 2 * kPi * turns * t - kPi * 0.3;
                 const double rx = 48 * (1 + 0.05 * noise(t * 7, quint32(v + 1))), ry = (v == 2 ? 26 : 34) * (1 + 0.07 * noise(t * 6, quint32(v + 9)));
                 return QPointF(50 + rx * std::cos(a), 35 + ry * std::sin(a) + 3 * t);
             }, 600);
             ink.stroke(loop, tapered(r.range(1.9, 2.4), 0.04, 0.08, 0.3));
         }},
        {"m-ellipse", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ellipse um ein Wort"), "einkreisen ellipse oval markierung wort circle around word highlight mark", 3, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double h = v == 1 ? 18 : 24;
             QPolygonF loop = sampled([&](double t) {
                 const double a = -kPi * 0.85 + 2 * kPi * 1.12 * t;
                 const double grow = 1.0 + 0.05 * t;
                 return QPointF(50 + 49 * grow * std::cos(a), h + h * 0.95 * grow * std::sin(a) - 4 * t + 2 * noise(t * 3, quint32(v)));
             }, 500);
             ink.stroke(wobble(loop, 0.3, 3, quint32(v + 181)), tapered(r.range(2.2, 2.8), 0.06, 0.12, 0.25));
         }},
        {"m-box", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gezeichneter Kasten"), "kasten rechteck rahmen markierung box rectangle frame mark", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double h = 34;
             const QList<QLineF> sides{QLineF(-2, 0, 102, -1), QLineF(100, -3, 101, h + 2), QLineF(103, h, -1, h + 1.5), QLineF(0, h + 3, 1, -3)};
             for (const QLineF& s : sides) {
                 QPolygonF l = wobble(spline({s.p1(), s.pointAt(0.5) + QPointF(r.range(-0.8, 0.8), r.range(-0.8, 0.8)), s.p2()}, 20), 0.3, 4, quint32(r.next() * 1000));
                 ink.stroke(l, tapered(v ? 2.8 : 2.0, 0.08, 0.15, 0.35));
             }
         }},
        {"m-highlight", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Leuchtmarker-Fläche"), "leuchtmarker markieren hervorheben fläche highlight highlighter marker block", 2, 1.0, true,
         [](Ink& ink, Rng& r, int v) {
             const int passes = 3 + v;
             for (int p = 0; p < passes; ++p) {
                 const double y = p * 5.2;
                 QPolygonF line = wobble(spline({QPointF(r.range(0, 3), y), QPointF(50, y + r.range(-0.6, 0.6)), QPointF(100 - r.range(0, 4), y + r.range(-0.8, 0.8))}, 20), 0.25, 3, quint32(p + v * 9));
                 ink.stroke(line, markerWidth(7.2, quint32(p + 3)));
             }
         }},
        {"m-check", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Haken"), "haken häkchen erledigt richtig check mark tick done", 3, 0.3, false,
         [](Ink& ink, Rng& r, int v) {
             QPolygonF line = spline({QPointF(0, 50), QPointF(28, 78 + v * 3), QPointF(40, 92), QPointF(70, 40), QPointF(100, v == 2 ? 10 : 0)}, 16);
             ink.stroke(wobble(line, 0.5, 2, quint32(v + 191)), [v](double t) { return (v == 1 ? 12.0 : 9.0) * (0.25 + 0.75 * smoothstep(t / 0.25)) * (1 - 0.75 * smoothstep((t - 0.6) / 0.4)); });
             Q_UNUSED(r);
         }},
        {"m-cross", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Kreuz"), "kreuz x falsch durchstreichen cross x mark wrong", 2, 0.3, false,
         [](Ink& ink, Rng& r, int v) {
             ink.stroke(wobble(spline({QPointF(4, 4), QPointF(52, 50), QPointF(96, 96)}, 20), 0.6, 2, quint32(v + 201)), tapered(v ? 11 : 8.5, 0.1, 0.25, 0.3));
             ink.stroke(wobble(spline({QPointF(94, 2), QPointF(48, 52), QPointF(2, 98)}, 20), 0.6, 2, quint32(v + 211)), tapered(v ? 10 : 8, 0.1, 0.25, 0.3));
             Q_UNUSED(r);
         }},
        {"m-burst", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Strahlen"), "strahlen sonne explosion akzent burst rays radiate", 2, 0.45, false,
         [](Ink& ink, Rng& r, int v) {
             const int rays = v ? 12 : 8;
             for (int i = 0; i < rays; ++i) {
                 const double a = 2 * kPi * i / rays + r.range(-0.08, 0.08);
                 const double r0 = 26 + r.range(-2, 2), r1 = (i % 2 && v ? 40 : 48) + r.range(-2, 2);
                 ink.stroke(spline({QPointF(50 + r0 * std::cos(a), 50 + r0 * std::sin(a)), QPointF(50 + r1 * std::cos(a), 50 + r1 * std::sin(a))}, 6),
                            tapered(4.2, 0.2, 0.3, 0.35));
             }
         }},
        {"m-sparkle", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Funkeln"), "funkeln glitzer sterne glanz sparkle sparkles glitter shine star", 3, 0.3, false,
         [](Ink& ink, Rng& r, int v) {
             auto spark = [&ink](const QPointF& c, double size) {
                 QList<QPointF> pts;
                 for (int i = 0; i < 4; ++i) {
                     const double a = kPi / 2 * i - kPi / 2;
                     pts << c + QPointF(size * std::cos(a), size * std::sin(a)) << c + QPointF(size * 0.16 * std::cos(a + kPi / 4), size * 0.16 * std::sin(a + kPi / 4));
                 }
                 QPolygonF p;
                 for (int i = 0; i < pts.size(); i += 2) {
                     const QPointF tip = pts[i], waist = pts[i + 1], next = pts[(i + 2) % pts.size()];
                     for (int k = 0; k <= 8; ++k) {
                         const double t = k / 8.0;
                         // nach innen gewölbte Flanken (quadratische Bézier über die Taille)
                         p << (1 - t) * (1 - t) * tip + 2 * (1 - t) * t * waist + t * t * next;
                     }
                 }
                 ink.area(p);
             };
             spark(QPointF(50, 50), 48);
             if (v >= 1)
                 spark(QPointF(v == 1 ? 96 : 92, v == 1 ? 12 : 88), 18);
             if (v == 2)
                 spark(QPointF(10, 14), 13);
             Q_UNUSED(r);
         }},
        {"m-emphasis", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Betonungsstriche"), "betonung akzent striche aufmerksamkeit emphasis accent lines attention", 3, 0.3, false,
         [](Ink& ink, Rng& r, int v) {
             const int n = 3 + (v == 2 ? 2 : 0);
             for (int i = 0; i < n; ++i) {
                 const double spread = v == 1 ? 50 : 70;
                 const double a = (-90 - spread / 2 + spread * i / (n - 1)) * kPi / 180;
                 const double r0 = 30, r1 = (i == n / 2 ? 98 : 84) + r.range(-3, 3);
                 ink.stroke(spline({QPointF(50 + r0 * std::cos(a), 100 + r0 * std::sin(a)), QPointF(50 + r1 * std::cos(a), 100 + r1 * std::sin(a))}, 8),
                            tapered(8.0, 0.25, 0.3, 0.35));
             }
         }},
        {"m-motion", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Bewegungslinien"), "bewegung tempo schnell speed motion lines fast", 2, 0.6, false,
         [](Ink& ink, Rng& r, int v) {
             const int n = 3 + v;
             for (int i = 0; i < n; ++i) {
                 const double y = i * 9, len = r.range(55, 100);
                 ink.stroke(spline({QPointF(100 - len, y), QPointF(100, y + r.range(-0.4, 0.4))}, 10), tapered(3.4, 0.6, 0.05, 0.1));
             }
         }},
        {"m-quotes", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Anführungszeichen"), "anführungszeichen zitat gänsefüsschen quotes quotation marks", 2, 0.25, false,
         [](Ink& ink, Rng&, int v) {
             for (int k = 0; k < 2; ++k) {
                 const double x = 22 + k * 52;
                 const QPointF c(x, v ? 70 : 30);
                 ink.disc(c, 18, 32);
                 // Schwanz (unten bei «“», oben bei «„»)
                 const double dir = v ? -1 : 1;
                 ink.stroke(spline({c + QPointF(14, dir * 4), c + QPointF(8, dir * 30), c + QPointF(-12, dir * 46)}, 14), tapered(14, 0.02, 0.6, 0.15));
             }
         }},
        {"m-asterisk", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Sternchen"), "sternchen stern asterisk star note", 1, 0.25, false,
         [](Ink& ink, Rng& r, int) {
             for (int i = 0; i < 3; ++i) {
                 const double a = kPi / 3 * i + kPi / 2 + r.range(-0.06, 0.06);
                 ink.stroke(spline({QPointF(50 - 46 * std::cos(a), 50 - 46 * std::sin(a)), QPointF(50 + 46 * std::cos(a), 50 + 46 * std::sin(a))}, 8),
                            tapered(12, 0.2, 0.2, 0.45));
             }
         }},
        {"m-heart", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gezeichnetes Herz"), "herz liebe gezeichnet heart love doodle", 1, 0.35, false,
         [](Ink& ink, Rng&, int) {
             QPolygonF heart = sampled([](double t) {
                 const double a = 2 * kPi * (t * 1.06 - 0.03);
                 const double x = 16 * std::pow(std::sin(a), 3);
                 const double y = 13 * std::cos(a) - 5 * std::cos(2 * a) - 2 * std::cos(3 * a) - std::cos(4 * a);
                 return QPointF(50 + x * 2.9, 48 - y * 2.9);
             }, 400);
             ink.stroke(wobble(heart, 0.6, 3, 7), tapered(6.5, 0.08, 0.1, 0.3));
         }},
        {"m-exclaim", G::Mark, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Ausrufezeichen"), "ausrufezeichen achtung wichtig exclamation mark important", 1, 0.25, false,
         [](Ink& ink, Rng&, int) {
             for (int k = 0; k < 2; ++k) {
                 const double x = 30 + k * 42;
                 ink.stroke(spline({QPointF(x, 0), QPointF(x - 1, 40), QPointF(x - 2.5, 70)}, 14), [](double t) { return 16.0 * (1 - 0.7 * t); }, true);
                 ink.disc(QPointF(x - 3, 92), 7.5);
             }
         }},
        // --- Klammern und Rahmen --------------------------------------------------------------------------------------
        {"k-curly", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Geschweifte Klammern"), "klammern geschweift klammer bracket curly braces", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             const double h = v ? 30 : 40;
             const QPolygonF left = spline({QPointF(9, -h), QPointF(4, -h + 4), QPointF(4, -6), QPointF(0, 0), QPointF(4, 6), QPointF(4, h - 4), QPointF(9, h)}, 16);
             ink.stroke(left, [](double t) { return 2.6 * (0.35 + 0.65 * std::abs(std::sin(kPi * 2 * t))); });
             ink.stroke(mirroredX(left, 50), [](double t) { return 2.6 * (0.35 + 0.65 * std::abs(std::sin(kPi * 2 * t))); });
         }},
        {"k-square", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eckige Klammern"), "klammern eckig klammer square brackets", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double h = v ? 28 : 38;
             const QPolygonF left = wobble(QPolygonF({QPointF(10, -h), QPointF(1, -h), QPointF(1, h), QPointF(10, h)}), 0.2, 4, 5);
             ink.stroke(left, even(v ? 3.2 : 2.4, 3, 0.1, 0.02), true);
             ink.stroke(mirroredX(left, 50), even(v ? 3.2 : 2.4, 4, 0.1, 0.02), true);
             Q_UNUSED(r);
         }},
        {"k-round", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Runde Klammern"), "klammern rund klammer parentheses round brackets", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             const double h = v ? 30 : 40;
             const QPolygonF left = spline({QPointF(9, -h), QPointF(1, 0), QPointF(9, h)}, 30);
             ink.stroke(left, tapered(3.2, 0.3, 0.3, 0.35));
             ink.stroke(mirroredX(left, 50), tapered(3.2, 0.3, 0.3, 0.35));
         }},
        {"k-frame", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Gezeichneter Rahmen"), "rahmen skizze gezeichnet frame sketch border", 2, 1.0, false,
         [](Ink& ink, Rng& r, int v) {
             const double h = 62;
             for (int pass = 0; pass < (v ? 2 : 1); ++pass) {
                 const double o = pass * 1.6;
                 const QList<QLineF> sides{QLineF(-3 + o, o, 103, -1 + o), QLineF(100 - o, -3, 101 - o, h + 3), QLineF(103, h - o, -2, h + 1 - o), QLineF(o, h + 3, 1 + o, -3)};
                 for (const QLineF& s : sides)
                     ink.stroke(wobble(spline({s.p1(), s.pointAt(0.5) + QPointF(r.range(-0.6, 0.6), r.range(-0.6, 0.6)), s.p2()}, 20), 0.3, 4, quint32(r.next() * 1000)),
                                tapered(pass ? 1.2 : 2.0, 0.06, 0.1, 0.4));
             }
         }},
        {"k-rounded", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Abgerundeter Rahmen"), "rahmen rund abgerundet frame rounded border", 1, 1.0, false,
         [](Ink& ink, Rng&, int) {
             QPainterPath rr;
             rr.addRoundedRect(QRectF(0, 0, 100, 60), 14, 14);
             QPolygonF outline = rr.toFillPolygon();
             outline.removeLast();
             // nicht ganz geschlossen: der Strich überlappt am Anfang
             QPolygonF open = outline;
             for (int i = 0; i < outline.size() / 12; ++i)
                 open << outline[i];
             ink.stroke(wobble(open, 0.4, 3, 9), tapered(2.2, 0.03, 0.06, 0.3));
         }},
        {"k-corners", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Eckmarken"), "ecken eckmarken rahmen ausschnitt corners corner marks frame", 2, 1.0, false,
         [](Ink& ink, Rng&, int v) {
             const double w = 100, h = 64, l = v ? 14 : 22;
             const QList<QPolygonF> corners{QPolygonF({QPointF(0, l), QPointF(0, 0), QPointF(l, 0)}), QPolygonF({QPointF(w - l, 0), QPointF(w, 0), QPointF(w, l)}),
                                             QPolygonF({QPointF(w, h - l), QPointF(w, h), QPointF(w - l, h)}), QPolygonF({QPointF(l, h), QPointF(0, h), QPointF(0, h - l)})};
             for (const QPolygonF& c : corners)
                 ink.stroke(spline(QList<QPointF>(c.begin(), c.end()), 2), even(v ? 3.0 : 2.2, 5, 0.05, 0.03), true);
         }},
        {"k-cloud", G::Bracket, QT_TRANSLATE_NOOP("vek::SimpleSidebar", "Wolkenrahmen"), "wolke rahmen sprechblase cloud frame bubble", 1, 1.0, false,
         [](Ink& ink, Rng&, int) {
             QPolygonF cloud = sampled([](double t) {
                 const double a = 2 * kPi * t;
                 const double bump = 1 + 0.1 * std::pow(std::abs(std::sin(a * 6)), 0.6);
                 return QPointF(50 + 48 * bump * std::cos(a), 32 + 28 * bump * std::sin(a));
             }, 480);
             ink.stroke(cloud, [](double) { return 2.0; }, true);
         }},
    };
    return list;
}

const Spec* specFor(const QString& id, int* variant)
{
    // Kennung «stroke-<Art>-<Nummer>»
    if (!id.startsWith(QLatin1String("stroke-")))
        return nullptr;
    const qsizetype dash = id.lastIndexOf(QLatin1Char('-'));
    const QString type = id.mid(7, dash - 7);
    const int number = id.mid(dash + 1).toInt();
    for (const Spec& s : specs())
        if (type == QLatin1String(s.type) && number >= 1 && number <= s.variants) {
            if (variant)
                *variant = number - 1;
            return &s;
        }
    return nullptr;
}

QString groupName(Group g)
{
    switch (g) {
    case Group::Underline: return SimpleSidebar::tr("Unterstreichungen");
    case Group::Brush: return SimpleSidebar::tr("Pinselstriche und Swooshes");
    case Group::Divider: return SimpleSidebar::tr("Trennlinien und Zierlinien");
    case Group::Arrow: return SimpleSidebar::tr("Handgezeichnete Pfeile");
    case Group::Mark: return SimpleSidebar::tr("Kreise und Markierungen");
    case Group::Bracket: return SimpleSidebar::tr("Klammern und Rahmen");
    }
    return {};
}

// Fertige Fläche je Kennung (Einheiten: Breite 100), einmal gerechnet
const QPainterPath& shapeFor(const QString& id)
{
    static QHash<QString, QPainterPath> cache;
    if (const auto it = cache.constFind(id); it != cache.constEnd())
        return *it;
    int variant = 0;
    const Spec* s = specFor(id, &variant);
    QPainterPath result;
    if (s) {
        Ink ink;
        // feste Zahl aus der Art (qHash ist je Programmlauf verschieden)
        quint32 seed = 2166136261u;
        for (const char* c = s->type; *c; ++c)
            seed = (seed ^ quint32(static_cast<unsigned char>(*c))) * 16777619u;
        Rng rng(seed % 100000 + 97u * quint32(variant) + 1u);
        s->draw(ink, rng, variant);
        QPainterPath raw = ink.path();
        raw.setFillRule(Qt::WindingFill);
        // Auf die Breite 100 bringen (manche Zeichen sind schmaler gezeichnet)
        const QRectF b = raw.boundingRect();
        if (b.width() > 0) {
            const double k = 100.0 / b.width();
            raw = (QTransform::fromTranslate(-b.left(), -b.top()) * QTransform::fromScale(k, k)).map(raw);
            raw.setFillRule(Qt::WindingFill);
        }
        // Vereinigen (Überschneidungen, Stücke) und als glatte Kurven anpassen
        const QPainterPath merged = raw.simplified();
        for (const SubPath& sp : pathops::fitRegion(merged, 0.035)) {
            QPainterPath part = CurveObject(QList<SubPath>{sp}).localPath();
            result.addPath(part);
        }
    }
    return *cache.insert(id, result);
}

} // namespace

QStringList strokeIds()
{
    QStringList out;
    for (const Spec& s : specs())
        for (int v = 1; v <= s.variants; ++v)
            out << QStringLiteral("stroke-%1-%2").arg(QLatin1String(s.type)).arg(v);
    return out;
}

QString strokeName(const QString& id)
{
    int variant = 0;
    const Spec* s = specFor(id, &variant);
    if (!s)
        return {};
    const QString name = SimpleSidebar::tr(s->name);
    return s->variants > 1 ? QStringLiteral("%1 %2").arg(name).arg(variant + 1) : name;
}

QString strokeGroup(const QString& id)
{
    const Spec* s = specFor(id, nullptr);
    return s ? groupName(s->group) : QString();
}

QStringList strokeGroups()
{
    return {groupName(Group::Underline), groupName(Group::Brush), groupName(Group::Divider), groupName(Group::Arrow), groupName(Group::Mark),
            groupName(Group::Bracket)};
}

QString strokeEnglish(const QString& id)
{
    // Englischer Name für die Suche (der Titel zählt mehr als die Stichwörter)
    static const QHash<QString, const char*> names{
        {QStringLiteral("u-brush"), "brush underline"},       {QStringLiteral("u-double"), "double underline"},
        {QStringLiteral("u-wavy"), "wavy underline"},         {QStringLiteral("u-zigzag"), "zigzag underline"},
        {QStringLiteral("u-scribble"), "scribble underline"}, {QStringLiteral("u-marker"), "marker underline highlighter"},
        {QStringLiteral("u-pencil"), "pencil underline"},     {QStringLiteral("u-chalk"), "chalk underline dry brush"},
        {QStringLiteral("u-loop"), "loop underline"},         {QStringLiteral("u-swash"), "swash underline"},
        {QStringLiteral("sw-arc"), "arc swoosh"},             {QStringLiteral("sw-s"), "s swoosh"},
        {QStringLiteral("sw-circle"), "circle swoosh"},       {QStringLiteral("sw-double"), "double swoosh"},
        {QStringLiteral("sw-dry"), "dry brush stroke"},       {QStringLiteral("sw-dab"), "brush dab"},
        {QStringLiteral("d-dots"), "dotted divider"},         {QStringLiteral("d-dashes"), "dashed divider"},
        {QStringLiteral("d-dotdash"), "dash dot divider"},    {QStringLiteral("d-diamond"), "diamond divider"},
        {QStringLiteral("d-ring"), "circle divider"},         {QStringLiteral("d-star"), "star divider"},
        {QStringLiteral("d-threedots"), "three dots divider"}, {QStringLiteral("d-flourish"), "flourish divider"},
        {QStringLiteral("d-wave"), "wave divider"},           {QStringLiteral("d-vine"), "vine divider"},
        {QStringLiteral("d-heart"), "heart divider"},         {QStringLiteral("d-double"), "double line divider"},
        {QStringLiteral("a-straight"), "hand drawn arrow"},   {QStringLiteral("a-curved"), "curved arrow"},
        {QStringLiteral("a-loop"), "loop arrow"},             {QStringLiteral("a-bent"), "bent arrow"},
        {QStringLiteral("a-zigzag"), "zigzag arrow"},         {QStringLiteral("a-double"), "double arrow"},
        {QStringLiteral("a-scurve"), "s curve arrow"},        {QStringLiteral("a-filled"), "arrow filled head"},
        {QStringLiteral("a-spiral"), "spiral arrow"},         {QStringLiteral("a-bounce"), "bouncing arrow"},
        {QStringLiteral("m-scribble"), "scribble circle"},    {QStringLiteral("m-ellipse"), "circle around word"},
        {QStringLiteral("m-box"), "hand drawn box"},          {QStringLiteral("m-highlight"), "highlight block"},
        {QStringLiteral("m-check"), "check mark"},            {QStringLiteral("m-cross"), "cross mark"},
        {QStringLiteral("m-burst"), "burst rays"},            {QStringLiteral("m-sparkle"), "sparkles"},
        {QStringLiteral("m-emphasis"), "emphasis lines"},     {QStringLiteral("m-motion"), "motion lines"},
        {QStringLiteral("m-quotes"), "quotation marks"},      {QStringLiteral("m-asterisk"), "asterisk"},
        {QStringLiteral("m-heart"), "doodle heart"},          {QStringLiteral("m-exclaim"), "exclamation marks"},
        {QStringLiteral("k-curly"), "curly brackets"},        {QStringLiteral("k-square"), "square brackets"},
        {QStringLiteral("k-round"), "round brackets"},        {QStringLiteral("k-frame"), "sketched frame"},
        {QStringLiteral("k-rounded"), "rounded frame"},       {QStringLiteral("k-corners"), "corner marks"},
        {QStringLiteral("k-cloud"), "cloud frame"},
    };
    const Spec* s = specFor(id, nullptr);
    return s ? QString::fromLatin1(names.value(QString::fromLatin1(s->type), "")) : QString();
}

QStringList lineStrokeIds()
{
    // Unterstreichungen, Swooshes ohne Kreis und Tupfer, Trennlinien (ohne die drei Punkte)
    static const QStringList skip{QStringLiteral("sw-circle"), QStringLiteral("sw-dab"), QStringLiteral("d-threedots")};
    QStringList out;
    for (const Spec& s : specs())
        if ((s.group == Group::Underline || s.group == Group::Brush || s.group == Group::Divider) && !skip.contains(QLatin1String(s.type)))
            for (int v = 1; v <= s.variants; ++v)
                out << QStringLiteral("stroke-%1-%2").arg(QLatin1String(s.type)).arg(v);
    return out;
}

QString strokeKeywords(const QString& id)
{
    const Spec* s = specFor(id, nullptr);
    return s ? QString::fromUtf8(s->keywords) + QStringLiteral(" strich stroke hand gezeichnet drawn akzent accent") : QString();
}

std::unique_ptr<DrawObject> makeStroke(const QString& id, double width, const ElementColors& colors)
{
    const Spec* s = specFor(id, nullptr);
    if (!s)
        return {};
    const QPainterPath& unit = shapeFor(id);
    if (unit.isEmpty())
        return {};
    const double k = width * s->scale / 100.0;
    QPainterPath scaled = QTransform::fromScale(k, k).map(unit);
    auto curve = CurveObject::fromPath(scaled);
    Style st;
    st.fill = Fill::solid(s->second ? colors.second : colors.primary);
    st.stroke.reset();
    curve->setStyle(st);
    curve->setName(strokeName(id));
    return curve;
}

} // namespace vek::simple
