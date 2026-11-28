#include "BitmapArt.h"

#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

// Künstlerische Striche als echte Zeichnung (ROKA 28.11.: «Das Bild müsste nachher wirklich gezeichnet werden,
// wie es ein Mensch zeichnen würde»). Statt Pixelfilter setzen die Verfahren einzelne Striche mit QPainter:
//  - Skizzenblock: lockere, mehrfach angesetzte Bleistiftumrisse entlang der Kanten, darauf Schraffur in Lagen
//    nach Helligkeit (hell eine Richtung, dunkler Kreuzschraffur, sehr dunkel dicht), Papierstruktur
//  - Kohle: breite Flächenstriche mit der Seite der Kohle entlang der Formen, dunkle Akzente, kräftige
//    Konturen, leicht verwischt; das Korn bleibt in der Papierstruktur hängen
//  - Impressionismus: gebogene Pinselstriche entlang der Formen, grob nach fein in Lagen (nur wo die Leinwand
//    noch abweicht), jeder Strich aus mehreren Borstenspuren mit gebrochener Farbe
// Alles deterministisch über seed; Transparenz des Originals bleibt.

namespace vek::filters {

namespace {

// --- Hilfen --------------------------------------------------------------------------------------

struct Rng {
    quint32 state;
    explicit Rng(quint32 s) : state(s * 2654435761u + 12345u) {}
    float operator()()
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return float(state >> 8) * (1.f / 16777216.f);
    }
    float range(float a, float b) { return a + (b - a) * (*this)(); }
};

quint32 hash2(int x, int y, quint32 s)
{
    quint32 h = quint32(x) * 0x8da6b343u ^ quint32(y) * 0xd8163841u ^ s * 0xcb1ab31fu;
    h ^= h >> 16;
    h *= 0x7feb352du;
    h ^= h >> 15;
    h *= 0x846ca68bu;
    h ^= h >> 16;
    return h;
}

float noise(float x, float y, quint32 s)
{
    const float fx0 = std::floor(x), fy0 = std::floor(y);
    const int ix = int(fx0), iy = int(fy0);
    float fx = x - fx0, fy = y - fy0;
    fx = fx * fx * (3 - 2 * fx);
    fy = fy * fy * (3 - 2 * fy);
    auto r = [s](int a, int b) { return float(hash2(a, b, s) >> 8) * (1.f / 16777216.f); };
    return (r(ix, iy) * (1 - fx) + r(ix + 1, iy) * fx) * (1 - fy) + (r(ix, iy + 1) * (1 - fx) + r(ix + 1, iy + 1) * fx) * fy;
}

// Ein Kanal (Helligkeit, Kantenstärke) als Gleitkommaebene
struct Field {
    int w = 0, h = 0;
    std::vector<float> v;
    Field() = default;
    Field(int width, int height, float fill = 0.f) : w(width), h(height), v(std::size_t(width) * height, fill) {}
    float at(int x, int y) const { return v[std::size_t(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)]; }
    float sample(double x, double y) const
    {
        const double fx = std::clamp(x - 0.5, 0.0, double(w - 1)), fy = std::clamp(y - 0.5, 0.0, double(h - 1));
        const int x0 = int(fx), y0 = int(fy);
        const float tx = float(fx - x0), ty = float(fy - y0);
        return (at(x0, y0) * (1 - tx) + at(x0 + 1, y0) * tx) * (1 - ty) + (at(x0, y0 + 1) * (1 - tx) + at(x0 + 1, y0 + 1) * tx) * ty;
    }
};

// Dreifacher Kastenfilter ~ Gauss
void boxBlur(std::vector<float>& v, int w, int h, double sigma)
{
    if (sigma < 0.5 || w == 0 || h == 0)
        return;
    const int r = std::max(1, int(std::lround(std::sqrt(12.0 * sigma * sigma / 3.0 + 1.0) / 2.0)));
    std::vector<float> line;
    for (int pass = 0; pass < 3; ++pass) {
        for (int dir = 0; dir < 2; ++dir) {
            const int len = dir == 0 ? w : h, lines = dir == 0 ? h : w;
            const std::size_t step = dir == 0 ? 1 : std::size_t(w);
            line.resize(std::size_t(len));
            for (int l = 0; l < lines; ++l) {
                const std::size_t base = dir == 0 ? std::size_t(l) * w : std::size_t(l);
                for (int i = 0; i < len; ++i)
                    line[std::size_t(i)] = v[base + std::size_t(i) * step];
                float sum = 0;
                for (int i = -r; i <= r; ++i)
                    sum += line[std::size_t(std::clamp(i, 0, len - 1))];
                for (int i = 0; i < len; ++i) {
                    v[base + std::size_t(i) * step] = sum / float(2 * r + 1);
                    sum += line[std::size_t(std::clamp(i + r + 1, 0, len - 1))] - line[std::size_t(std::clamp(i - r, 0, len - 1))];
                }
            }
        }
    }
}

Field blurred(const Field& f, double sigma)
{
    Field out = f;
    boxBlur(out.v, out.w, out.h, sigma);
    return out;
}

// Helligkeit 0..1; durchsichtige Stellen zählen als Papier (weiss)
Field grayOf(const QImage& img)
{
    Field g(img.width(), img.height());
    for (int y = 0; y < img.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgba64*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const QRgba64 c = line[x];
            const float a = c.alpha() / 65535.f;
            const float l = (0.299f * c.red() + 0.587f * c.green() + 0.114f * c.blue()) / 65535.f;
            g.v[std::size_t(y) * g.w + x] = l * a + (1 - a);
        }
    }
    return g;
}

// Richtungsfeld entlang der Formen (Strukturtensor): Tangente der Kanten, Kantenstärke 0..1
struct Flow {
    Field tx, ty, strength;
};

Flow flowOf(const Field& g, double sigma)
{
    const int w = g.w, h = g.h;
    Field jxx(w, h), jxy(w, h), jyy(w, h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const float gx = (g.at(x + 1, y - 1) + 2 * g.at(x + 1, y) + g.at(x + 1, y + 1) - g.at(x - 1, y - 1) - 2 * g.at(x - 1, y) - g.at(x - 1, y + 1)) / 8;
            const float gy = (g.at(x - 1, y + 1) + 2 * g.at(x, y + 1) + g.at(x + 1, y + 1) - g.at(x - 1, y - 1) - 2 * g.at(x, y - 1) - g.at(x + 1, y - 1)) / 8;
            const std::size_t i = std::size_t(y) * w + x;
            jxx.v[i] = gx * gx;
            jxy.v[i] = gx * gy;
            jyy.v[i] = gy * gy;
        }
    boxBlur(jxx.v, w, h, sigma);
    boxBlur(jxy.v, w, h, sigma);
    boxBlur(jyy.v, w, h, sigma);
    Flow f{Field(w, h), Field(w, h), Field(w, h)};
    std::vector<float> mags(std::size_t(w) * h);
    for (std::size_t i = 0; i < mags.size(); ++i) {
        const float a = jxx.v[i], b = jxy.v[i], c = jyy.v[i];
        const float d = std::sqrt((a - c) * (a - c) + 4 * b * b);
        const float l1 = 0.5f * (a + c + d); // grösster Eigenwert: Richtung des Anstiegs
        // Tangente = Eigenvektor zum kleineren Eigenwert (quer zum Anstieg)
        float vx = b, vy = l1 - a;
        if (std::abs(vx) + std::abs(vy) < 1e-12f) {
            vx = 1;
            vy = 0;
        }
        const float len = std::hypot(vx, vy);
        // (vx, vy) zeigt entlang des Anstiegs; Tangente senkrecht dazu
        f.tx.v[i] = -vy / len;
        f.ty.v[i] = vx / len;
        mags[i] = std::sqrt(std::max(0.f, l1));
    }
    // auf das 98. Perzentil normieren, damit die Schwellen bei jedem Bild ähnlich greifen
    std::vector<float> sorted = mags;
    const std::size_t k = std::min(sorted.size() - 1, std::size_t(double(sorted.size()) * 0.98));
    std::nth_element(sorted.begin(), sorted.begin() + std::ptrdiff_t(k), sorted.end());
    const float top = std::max(1e-4f, sorted[k]);
    for (std::size_t i = 0; i < mags.size(); ++i)
        f.strength.v[i] = std::min(1.f, mags[i] / top);
    return f;
}

// Linie entlang der Kanten verfolgen (beidseitig vom Startpunkt), bis die Kante schwach wird oder auf eine schon
// gezogene Linie trifft
QList<QPolygonF> edgeLines(const Flow& f, double spacing, float high, float low, double maxLength, Rng& rng)
{
    const int w = f.strength.w, h = f.strength.h;
    const double cell = std::max(1.0, spacing);
    const int cw = int(std::ceil(w / cell)) + 1, ch = int(std::ceil(h / cell)) + 1;
    std::vector<char> taken(std::size_t(cw) * ch, 0);
    auto cellOf = [&](const QPointF& p) { return std::size_t(std::clamp(int(p.y() / cell), 0, ch - 1)) * cw + std::clamp(int(p.x() / cell), 0, cw - 1); };
    // Startpunkte: je Zelle die stärkste Kante, stärkste zuerst
    struct Seed {
        float s;
        int x, y;
    };
    std::vector<Seed> seeds;
    const int step = std::max(1, int(cell / 2));
    for (int y = step / 2; y < h; y += step)
        for (int x = step / 2; x < w; x += step) {
            int bx = x, by = y;
            float best = -1;
            for (int dy = 0; dy < step && y + dy < h; ++dy)
                for (int dx = 0; dx < step && x + dx < w; ++dx)
                    if (const float s = f.strength.at(x + dx, y + dy); s > best) {
                        best = s;
                        bx = x + dx;
                        by = y + dy;
                    }
            if (best >= high)
                seeds.push_back({best, bx, by});
        }
    std::sort(seeds.begin(), seeds.end(), [](const Seed& a, const Seed& b) { return a.s > b.s; });
    QList<QPolygonF> lines;
    for (const Seed& seed : seeds) {
        const QPointF start(seed.x + 0.5, seed.y + 0.5);
        if (taken[cellOf(start)])
            continue;
        QPolygonF halves[2];
        for (int side = 0; side < 2; ++side) {
            QPointF p = start;
            QPointF dir(f.tx.sample(p.x(), p.y()), f.ty.sample(p.x(), p.y()));
            if (side == 1)
                dir = -dir;
            double length = 0;
            const double stepLen = 1.2;
            while (length < maxLength / 2) {
                QPointF t(f.tx.sample(p.x(), p.y()), f.ty.sample(p.x(), p.y()));
                if (QPointF::dotProduct(t, dir) < 0)
                    t = -t;
                // sanft lenken: Richtung nur teilweise nachführen (Hand zittert, ruckt aber nicht)
                dir = dir * 0.55 + t * 0.45;
                const double n = std::hypot(dir.x(), dir.y());
                if (n < 1e-6)
                    break;
                dir /= n;
                p += dir * stepLen;
                length += stepLen;
                if (p.x() < 0 || p.y() < 0 || p.x() >= w || p.y() >= h)
                    break;
                if (f.strength.sample(p.x(), p.y()) < low)
                    break;
                if (length > 2 * cell && taken[cellOf(p)])
                    break;
                halves[side] << p;
            }
        }
        QPolygonF line;
        for (int i = int(halves[1].size()) - 1; i >= 0; --i)
            line << halves[1][i];
        line << start;
        line += halves[0];
        if (line.size() < 4)
            continue;
        for (const QPointF& p : std::as_const(line))
            taken[cellOf(p)] = 1;
        Q_UNUSED(rng);
        lines << line;
    }
    return lines;
}

// Polygon als weiche Kurve (Mittelpunkte als Knoten, Ecken als Kontrollpunkte)
QPainterPath smoothPath(const QPolygonF& pts)
{
    QPainterPath path;
    if (pts.isEmpty())
        return path;
    path.moveTo(pts.first());
    if (pts.size() < 3) {
        for (int i = 1; i < pts.size(); ++i)
            path.lineTo(pts[i]);
        return path;
    }
    for (int i = 1; i + 1 < pts.size(); ++i)
        path.quadTo(pts[i], (pts[i] + pts[i + 1]) / 2);
    path.lineTo(pts.last());
    return path;
}

// Linie verlängern (Überstand wie bei schnell gezogenen Strichen) und leicht versetzen
QPolygonF sketchy(const QPolygonF& line, double overshoot, double jitter, Rng& rng)
{
    QPolygonF out;
    if (line.size() < 2)
        return line;
    const QPointF a = line[0], b = line[1], y = line[line.size() - 2], z = line.last();
    auto unit = [](QPointF v) {
        const double n = std::hypot(v.x(), v.y());
        return n > 1e-9 ? v / n : QPointF(1, 0);
    };
    const QPointF shift(rng.range(-1, 1) * jitter, rng.range(-1, 1) * jitter);
    out << a - unit(b - a) * overshoot * rng() + shift;
    // jeden zweiten Punkt nehmen: die Hand glättet
    for (int i = 0; i < line.size(); i += 2)
        out << line[i] + shift + QPointF(rng.range(-0.3f, 0.3f), rng.range(-0.3f, 0.3f)) * jitter;
    out << z + unit(z - y) * overshoot * rng() + shift;
    return out;
}

// Pigmentschicht (Deckung 0..1 im Alphakanal) auf Papier mit Struktur legen
QImage composeOnPaper(const QImage& pigment, const QImage& source, const QColor& paper, const QColor& ink, double grainScale,
                      double grainStrength, quint32 seed)
{
    const int w = pigment.width(), h = pigment.height();
    QImage out(w, h, QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        const auto* p = reinterpret_cast<const QRgb*>(pigment.constScanLine(y));
        const auto* s = reinterpret_cast<const QRgba64*>(source.constScanLine(y));
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        for (int x = 0; x < w; ++x) {
            // Papierzahn: feines Korn und leichte Fasern; Pigment bleibt an den Erhebungen hängen
            const float grain = 0.65f * noise(x / float(grainScale), y / float(grainScale), seed)
                                + 0.35f * noise(x / float(grainScale * 3.1), y / float(grainScale * 0.9), seed + 7);
            const float tooth = std::clamp(1.f - float(grainStrength) * (1.f - grain) * 1.4f, 0.f, 1.f);
            // kräftig aufgedrückt füllt das Pigment auch die Vertiefungen des Papiers
            const float pressure = qAlpha(p[x]) / 255.f;
            const float cover = std::clamp(pressure * (tooth + (1.f - tooth) * pressure * pressure), 0.f, 1.f);
            const float paperShade = 1.f - 0.05f * float(grainStrength) * (1.f - grain);
            auto mix = [&](float pc, float ic) { return (pc * paperShade) * (1 - cover) + ic * cover; };
            const float a = s[x].alpha() / 65535.f;
            o[x] = qRgba64(quint16(std::lround(std::clamp(mix(paper.redF(), ink.redF()), 0.f, 1.f) * 65535)),
                           quint16(std::lround(std::clamp(mix(paper.greenF(), ink.greenF()), 0.f, 1.f) * 65535)),
                           quint16(std::lround(std::clamp(mix(paper.blueF(), ink.blueF()), 0.f, 1.f) * 65535)),
                           quint16(std::lround(a * 65535)));
        }
    }
    return out;
}

QImage pigmentLayer(int w, int h)
{
    QImage layer(w, h, QImage::Format_ARGB32_Premultiplied);
    layer.fill(Qt::transparent);
    return layer;
}

// Schraffur: parallele Striche unter dem Winkel angle, wo die Dunkelheit die Schwelle übersteigt. Die Hand setzt
// nach einer Strichlänge ab, setzt leicht versetzt neu an, und zieht flache Bögen statt Linealgeraden.
void hatch(QPainter& p, const Field& dark, double angleDeg, double spacing, float threshold, double width, double maxStroke,
           float strength, Rng& rng, quint32 seed)
{
    const int w = dark.w, h = dark.h;
    const double a = qDegreesToRadians(angleDeg);
    const QPointF d(std::cos(a), std::sin(a)), n(-d.y(), d.x());
    const QPointF c(w / 2.0, h / 2.0);
    const double half = std::hypot(w, h) / 2 + spacing;
    for (double off = -half; off <= half; off += spacing) {
        const double o = off + rng.range(-0.25f, 0.25f) * spacing;
        double t = -half;
        while (t < half) {
            // Anfang suchen
            QPointF q = c + n * o + d * t;
            const bool inside = q.x() >= 0 && q.y() >= 0 && q.x() < w && q.y() < h;
            const float wobble = (noise(float(q.x() / 37.0), float(q.y() / 37.0), seed) - 0.5f) * 0.12f;
            if (!inside || dark.sample(q.x(), q.y()) + wobble < threshold) {
                t += 1.5;
                continue;
            }
            const double start = t;
            const double limit = maxStroke * rng.range(0.6f, 1.15f);
            float darkest = 0;
            while (t < half && t - start < limit) {
                q = c + n * o + d * t;
                if (q.x() < 0 || q.y() < 0 || q.x() >= w || q.y() >= h)
                    break;
                const float v = dark.sample(q.x(), q.y());
                if (v + wobble < threshold)
                    break;
                darkest = std::max(darkest, v);
                t += 1.5;
            }
            if (t - start >= 3.0) {
                const QPointF from = c + n * o + d * start, to = c + n * o + d * t;
                const QPointF mid = (from + to) / 2 + n * (rng.range(-0.5f, 0.5f) * spacing * 0.6);
                QPainterPath path(from);
                path.quadTo(mid, to);
                QColor col(0, 0, 0);
                col.setAlphaF(std::clamp(strength * (0.35f + 0.6f * darkest) * rng.range(0.8f, 1.1f), 0.f, 1.f));
                p.setPen(QPen(col, width * rng.range(0.8f, 1.15f), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(path);
            }
            t += rng.range(1.5f, 4.0f); // abgesetzt, kurze Lücke
        }
    }
}

} // namespace

// --- Skizzenblock ---------------------------------------------------------------------------------

QImage pencilSketch(const QImage& in, double strokeWidth, quint32 seed)
{
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    const double sw = std::clamp(strokeWidth, 0.5, 40.0);
    const Field gray = grayOf(src);
    const Field soft = blurred(gray, std::max(1.0, sw * 0.6));
    const Flow flow = flowOf(blurred(gray, std::max(1.0, sw * 0.8)), std::max(2.0, sw * 1.5));
    Field dark(w, h);
    for (std::size_t i = 0; i < dark.v.size(); ++i)
        dark.v[i] = std::pow(std::clamp((1.f - soft.v[i] - 0.1f) / 0.9f, 0.f, 1.f), 1.35f); // Lichter bleiben Papier
    Rng rng(seed);
    QImage pigment = pigmentLayer(w, h);
    {
        QPainter p(&pigment);
        p.setRenderHint(QPainter::Antialiasing);
        // Schraffur in Lagen: hell eine Richtung, dann Kreuzschraffur, sehr dunkel dicht
        const double spacing = std::max(2.5, sw * 1.9);
        const double base = 38 + rng.range(-6, 6);
        hatch(p, dark, base, spacing, 0.12f, sw * 0.5, spacing * 11, 0.7f, rng, seed + 1);
        hatch(p, dark, base + 90 + rng.range(-8, 8), spacing, 0.3f, sw * 0.5, spacing * 10, 0.7f, rng, seed + 2);
        hatch(p, dark, base + 45 + rng.range(-6, 6), spacing * 0.85, 0.47f, sw * 0.55, spacing * 8, 0.75f, rng, seed + 3);
        hatch(p, dark, base - 30, spacing * 0.7, 0.62f, sw * 0.6, spacing * 7, 0.8f, rng, seed + 4);
        hatch(p, dark, base + 12, spacing * 0.55, 0.76f, sw * 0.65, spacing * 6, 0.85f, rng, seed + 6);
        // Umrisse: zwei bis drei lockere Züge je Linie, mit Überstand, in der Mitte mit mehr Druck. Abstand der
        // Linien gross genug, dass eine Kante nicht als Bündel paralleler Linien erscheint
        const QList<QPolygonF> lines = edgeLines(flow, std::max(6.0, sw * 4.5), 0.3f, 0.12f, std::max(40.0, sw * 40), rng);
        for (const QPolygonF& line : lines) {
            const int passes = line.size() > 30 ? 3 : 2;
            for (int k = 0; k < passes; ++k) {
                const QPolygonF stroke = sketchy(line, sw * 3.0, sw * 0.45, rng);
                QColor col(0, 0, 0);
                col.setAlphaF(rng.range(0.35f, 0.6f));
                p.setPen(QPen(col, sw * rng.range(0.55f, 0.85f), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(smoothPath(stroke));
                // mehr Druck im mittleren Teil
                if (stroke.size() > 6) {
                    const int a = int(stroke.size()) / 5, b = int(stroke.size()) - a;
                    col.setAlphaF(0.25f);
                    p.setPen(QPen(col, sw * 0.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                    p.drawPath(smoothPath(stroke.mid(a, b - a)));
                }
            }
        }
    }
    return composeOnPaper(pigment, src, QColor(251, 250, 246), QColor(52, 52, 58), std::max(1.2, sw * 0.6), 0.55, seed + 11);
}

// --- Kohle ------------------------------------------------------------------------------------------

QImage charcoalDrawing(const QImage& in, double size, double edge, quint32 seed)
{
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    const double s = std::clamp(size, 0.5, 40.0);
    const float e = float(std::clamp(edge, 0.0, 100.0) / 100.0);
    const Field gray = grayOf(src);
    const Field soft = blurred(gray, std::max(1.0, s * 0.9));
    const Flow flow = flowOf(blurred(gray, std::max(1.0, s)), std::max(3.0, s * 2.5));
    Field dark(w, h);
    for (std::size_t i = 0; i < dark.v.size(); ++i) {
        dark.v[i] = std::pow(std::clamp((1.f - soft.v[i] - 0.12f) / 0.88f, 0.f, 1.f), 1.25f); // Lichter bleiben Papier
    }
    Rng rng(seed);
    QImage pigment = pigmentLayer(w, h);
    {
        QPainter p(&pigment);
        p.setRenderHint(QPainter::Antialiasing);
        // 1. Flächen mit der Seite der Kohle: breite, kurze Züge entlang der Formen
        struct Stroke {
            QPolygonF pts;
            float tone;
        };
        auto followFlow = [&](QPointF q, double length, double stepLen, double fallbackAngle) {
            QPolygonF pts;
            pts << q;
            QPointF dir(std::cos(fallbackAngle), std::sin(fallbackAngle));
            for (double l = 0; l < length; l += stepLen) {
                const float strength = flow.strength.sample(q.x(), q.y());
                QPointF t(flow.tx.sample(q.x(), q.y()), flow.ty.sample(q.x(), q.y()));
                if (QPointF::dotProduct(t, dir) < 0)
                    t = -t;
                // in ruhigen Flächen die Handrichtung, an Formen deren Lauf
                const double k = std::clamp(double(strength) * 2.0, 0.0, 0.8);
                dir = dir * (1 - k) + t * k;
                dir /= std::max(1e-6, std::hypot(dir.x(), dir.y()));
                q += dir * stepLen;
                if (q.x() < 0 || q.y() < 0 || q.x() >= w || q.y() >= h)
                    break;
                pts << q;
            }
            return pts;
        };
        std::vector<Stroke> strokes;
        const double grid = std::max(3.0, s * 2.6);
        const double hand = qDegreesToRadians(58.0 + rng.range(-8, 8));
        for (double y = grid / 2; y < h; y += grid)
            for (double x = grid / 2; x < w; x += grid) {
                const QPointF q(x + rng.range(-0.5f, 0.5f) * grid, y + rng.range(-0.5f, 0.5f) * grid);
                const float tone = dark.sample(q.x(), q.y());
                if (tone < 0.12f + 0.1f * rng())
                    continue;
                const double angle = hand + (noise(float(q.x() / 90), float(q.y() / 90), seed + 5) - 0.5) * 1.2;
                strokes.push_back({followFlow(q, s * rng.range(6, 13), std::max(1.0, s * 0.8), angle), tone});
            }
        for (std::size_t i = strokes.size(); i > 1; --i)
            std::swap(strokes[i - 1], strokes[std::size_t(rng() * float(i)) % i]);
        for (const Stroke& st : strokes) {
            QColor col(0, 0, 0);
            col.setAlphaF(std::clamp(0.04f + 0.24f * st.tone, 0.f, 1.f));
            p.setPen(QPen(col, s * rng.range(3.0f, 5.0f), Qt::SolidLine, Qt::FlatCap, Qt::RoundJoin));
            p.drawPath(smoothPath(st.pts));
        }
        // 2. dunkle Akzente: kürzer, schmaler, dichter
        for (double y = grid / 3; y < h; y += grid * 0.6)
            for (double x = grid / 3; x < w; x += grid * 0.6) {
                const QPointF q(x + rng.range(-0.5f, 0.5f) * grid, y + rng.range(-0.5f, 0.5f) * grid);
                const float tone = dark.sample(q.x(), q.y());
                if (tone < 0.68f + 0.1f * rng())
                    continue;
                QColor col(0, 0, 0);
                col.setAlphaF(std::clamp(0.15f + 0.35f * tone, 0.f, 1.f));
                p.setPen(QPen(col, s * rng.range(1.4f, 2.4f), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(smoothPath(followFlow(q, s * rng.range(4, 8), std::max(1.0, s * 0.6), hand)));
            }
        // 3. Konturen: kräftig, zwei Züge, Stärke nach «Kante»
        if (e > 0.01f) {
            const QList<QPolygonF> lines = edgeLines(flow, std::max(6.0, s * 4.5), 0.42f - 0.28f * e, 0.14f, std::max(40.0, s * 30), rng);
            for (const QPolygonF& line : lines)
                for (int k = 0; k < 2; ++k) {
                    QColor col(0, 0, 0);
                    col.setAlphaF(std::clamp((0.35f + 0.45f * e) * rng.range(0.75f, 1.0f), 0.f, 1.f));
                    p.setPen(QPen(col, s * rng.range(0.8f, 1.5f), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                    p.drawPath(smoothPath(sketchy(line, s * 2.0, s * 0.5, rng)));
                }
        }
    }
    // Verwischen: ein Teil der Kohle wird mit dem Finger verrieben
    {
        Field cover(w, h);
        for (int y = 0; y < h; ++y) {
            const auto* line = reinterpret_cast<const QRgb*>(pigment.constScanLine(y));
            for (int x = 0; x < w; ++x)
                cover.v[std::size_t(y) * w + x] = qAlpha(line[x]) / 255.f;
        }
        const Field smudge = blurred(cover, std::max(1.0, s * 0.9));
        for (int y = 0; y < h; ++y) {
            auto* line = reinterpret_cast<QRgb*>(pigment.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const int a = std::clamp(int(std::lround((0.6f * cover.v[i] + 0.4f * smudge.v[i]) * 255)), 0, 255);
                line[x] = qPremultiply(qRgba(0, 0, 0, a));
            }
        }
    }
    return composeOnPaper(pigment, src, QColor(240, 235, 224), QColor(26, 24, 22), std::max(1.0, s * 0.45), 0.85, seed + 13);
}

// --- Impressionismus --------------------------------------------------------------------------------

// looseness 0..100 (ROKA 28.11.): 0 = detailliert wie Renoirs «La Grenouillère» (Formen lesbar, feine Striche wo
// Einzelheiten sind), 100 = locker wie Monets «Impression, soleil levant» (Einzelheiten lösen sich auf, lange
// gleichgerichtete Züge, gemeinsamer Farbklang, Dunst)
QImage impressionismStrokes(const QImage& in, double strokeSize, double coloration, double brightness, double looseness, quint32 seed)
{
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    const double S = std::clamp(strokeSize, 2.0, 120.0);
    const float colo = float(std::clamp(coloration, 0.0, 100.0) / 100.0);
    const float bright = float(std::clamp(brightness, -100.0, 100.0) / 100.0);
    const float loose = float(std::clamp(looseness, 0.0, 100.0) / 100.0);
    // Farbebenen (ohne Transparenz: dort Weiss wie die Leinwand)
    Field r(w, h), g(w, h), b(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const float a = line[x].alpha() / 65535.f;
            const std::size_t i = std::size_t(y) * w + x;
            r.v[i] = line[x].red() / 65535.f * a + (1 - a);
            g.v[i] = line[x].green() / 65535.f * a + (1 - a);
            b.v[i] = line[x].blue() / 65535.f * a + (1 - a);
        }
    }
    // Locker: Einzelheiten vorher verwischen, Kontrast zurücknehmen und die Farben zu einem Klang zusammenziehen
    if (loose > 0.01f) {
        double mr = 0, mg = 0, mb = 0;
        for (std::size_t i = 0; i < r.v.size(); ++i) {
            mr += r.v[i];
            mg += g.v[i];
            mb += b.v[i];
        }
        const double n = double(r.v.size());
        const float pull = 0.2f * loose;
        for (std::size_t i = 0; i < r.v.size(); ++i) {
            r.v[i] += (float(mr / n) - r.v[i]) * pull;
            g.v[i] += (float(mg / n) - g.v[i]) * pull;
            b.v[i] += (float(mb / n) - b.v[i]) * pull;
        }
        const double haze = S * 0.35 * loose;
        boxBlur(r.v, w, h, haze);
        boxBlur(g.v, w, h, haze);
        boxBlur(b.v, w, h, haze);
    }
    Field lum(w, h);
    for (std::size_t i = 0; i < lum.v.size(); ++i)
        lum.v[i] = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
    const Flow flow = flowOf(blurred(lum, S * (0.3 + 0.3 * loose)), S * 0.8);
    // Leinwand: stark geglättete Untermalung
    QImage canvas(w, h, QImage::Format_ARGB32_Premultiplied);
    {
        const Field rb = blurred(r, S * 1.6), gb = blurred(g, S * 1.6), bb = blurred(b, S * 1.6);
        for (int y = 0; y < h; ++y) {
            auto* line = reinterpret_cast<QRgb*>(canvas.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                line[x] = qRgb(int(rb.v[i] * 255), int(gb.v[i] * 255), int(bb.v[i] * 255));
            }
        }
    }
    Rng rng(seed);
    // Lagen grob nach fein; detailliert mit einer vierten, feinen Lage, locker nur grobe, grössere Striche
    const double grow = 1.0 + 0.25 * loose;
    const double radii[4] = {S * 1.3 * grow, S * 0.8 * grow, std::max(1.5, S * 0.45 * grow), std::max(1.2, S * 0.26)};
    int layers = 4 - int(std::lround(1.0 * loose));
    if (S < 5)
        layers = std::min(layers, 2);
    // Handrichtung für lockere Züge: flach, wie Monets Wasser und Himmel
    const double handAngle = qDegreesToRadians(-8.0 + 16.0 * Rng(seed + 99)());
    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing);
    for (int layer = 0; layer < layers; ++layer) {
        const double R = radii[layer];
        const double refBlur = R * (0.45 + 0.25 * loose);
        const Field rr = blurred(r, refBlur), gg = blurred(g, refBlur), bbf = blurred(b, refBlur);
        // Abweichung der Leinwand vom Bild, je Rasterfeld
        const QImage now = canvas.copy();
        auto canvasAt = [&](double x, double y) {
            const QRgb c = now.pixel(std::clamp(int(x), 0, w - 1), std::clamp(int(y), 0, h - 1));
            return std::array<float, 3>{qRed(c) / 255.f, qGreen(c) / 255.f, qBlue(c) / 255.f};
        };
        auto refAt = [&](double x, double y) { return std::array<float, 3>{rr.sample(x, y), gg.sample(x, y), bbf.sample(x, y)}; };
        auto diff = [](const std::array<float, 3>& a, const std::array<float, 3>& c) {
            return std::abs(a[0] - c[0]) + std::abs(a[1] - c[1]) + std::abs(a[2] - c[2]);
        };
        struct Brush {
            QPolygonF pts;
            QColor color;
            double width;
        };
        std::vector<Brush> brushes;
        const double grid = std::max(2.0, R);
        const float threshold = layer == 0 ? -1.f : (0.06f + 0.05f * loose) * (1.f + 0.35f * float(layer - 1));
        for (double gy = grid / 2; gy < h; gy += grid)
            for (double gx = grid / 2; gx < w; gx += grid) {
                // Punkt mit der grössten Abweichung im Feld (vier Proben)
                QPointF best(gx, gy);
                float worst = -1;
                for (int k = 0; k < 4; ++k) {
                    const QPointF q(gx + rng.range(-0.5f, 0.5f) * grid, gy + rng.range(-0.5f, 0.5f) * grid);
                    const float d = diff(canvasAt(q.x(), q.y()), refAt(q.x(), q.y()));
                    if (d > worst) {
                        worst = d;
                        best = q;
                    }
                }
                if (worst < threshold)
                    continue;
                // gebogener Strich entlang der Formen, bis die Farbe nicht mehr passt
                const std::array<float, 3> col = refAt(best.x(), best.y());
                QPolygonF pts;
                pts << best;
                QPointF q = best, dir;
                const int maxSteps = (layer == 0 ? 4 : 5) - int(std::lround(2 * loose)); // locker: kurze Tupfer
                const QPointF hand(std::cos(handAngle), std::sin(handAngle));
                for (int k = 0; k < maxSteps; ++k) {
                    QPointF t(flow.tx.sample(q.x(), q.y()), flow.ty.sample(q.x(), q.y()));
                    // locker: die Hand zieht gleichgerichtete Züge statt jeder Form zu folgen
                    const double sway = 0.75 * loose * (1.0 - std::min(1.0, double(flow.strength.sample(q.x(), q.y())) * 1.5));
                    if (QPointF::dotProduct(t, hand) < 0)
                        t = -t;
                    t = t * (1.0 - sway) + hand * sway;
                    if (k == 0)
                        dir = rng() < 0.5f ? t : -t;
                    if (QPointF::dotProduct(t, dir) < 0)
                        t = -t;
                    dir = dir * 0.4 + t * 0.6;
                    dir /= std::max(1e-6, std::hypot(dir.x(), dir.y()));
                    const QPointF next = q + dir * R * 0.9;
                    if (next.x() < 0 || next.y() < 0 || next.x() >= w || next.y() >= h)
                        break;
                    if (k >= 1 && diff(refAt(next.x(), next.y()), col) > diff(canvasAt(next.x(), next.y()), col) + 0.02f + 0.12f * loose)
                        break;
                    pts << next;
                    q = next;
                }
                if (pts.size() < 2)
                    pts << best + dir * R * 0.6;
                // gebrochene Farbe: Ton und Helligkeit je Tupfer etwas anders
                QColor c = QColor::fromRgbF(std::clamp(col[0], 0.f, 1.f), std::clamp(col[1], 0.f, 1.f), std::clamp(col[2], 0.f, 1.f));
                float hh, ss, vv;
                c.getHsvF(&hh, &ss, &vv);
                hh = hh < 0 ? 0 : std::fmod(hh + rng.range(-0.035f, 0.035f) * (0.4f + colo) + 1.f, 1.f);
                ss = std::clamp(ss * (1.f + 0.35f * colo) + rng.range(-0.05f, 0.05f), 0.f, 1.f);
                vv = std::clamp(vv * (1.f + bright * 0.5f) + rng.range(-0.06f, 0.06f) * (0.5f + colo) + bright * 0.08f, 0.f, 1.f);
                brushes.push_back({pts, QColor::fromHsvF(hh, ss, vv), R * rng.range(0.85f, 1.15f)});
            }
        for (std::size_t i = brushes.size(); i > 1; --i)
            std::swap(brushes[i - 1], brushes[std::size_t(rng() * float(i)) % i]);
        // Strich: Grundzug und Borstenspuren mit leicht anderer Farbe
        for (const Brush& br : brushes) {
            const QPainterPath path = smoothPath(br.pts);
            QColor base = br.color;
            base.setAlphaF(0.88f);
            p.setPen(QPen(base, br.width * 0.85, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPath(path);
            const int bristles = std::clamp(int(br.width / 3), 2, 6);
            for (int k = 0; k < bristles; ++k) {
                const double offset = (k + 0.5) / bristles - 0.5;
                QPolygonF shifted;
                for (int i = 0; i < br.pts.size(); ++i) {
                    const QPointF a = br.pts[std::max(0, i - 1)], c2 = br.pts[std::min(int(br.pts.size()) - 1, i + 1)];
                    QPointF t = c2 - a;
                    t /= std::max(1e-6, std::hypot(t.x(), t.y()));
                    shifted << br.pts[i] + QPointF(-t.y(), t.x()) * offset * br.width * 0.8;
                }
                QColor bc = br.color;
                const float lift = rng.range(-0.08f, 0.08f);
                bc = QColor::fromRgbF(std::clamp(float(bc.redF()) + lift, 0.f, 1.f), std::clamp(float(bc.greenF()) + lift, 0.f, 1.f),
                                      std::clamp(float(bc.blueF()) + lift, 0.f, 1.f), rng.range(0.45f, 0.8f));
                p.setPen(QPen(bc, std::max(0.8, br.width / bristles * 0.9), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(smoothPath(shifted));
            }
        }
    }
    p.end();
    // Transparenz des Originals übernehmen
    QImage out = canvas.convertToFormat(QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        const auto* s = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x)
            o[x].setAlpha(s[x].alpha());
    }
    return out;
}

// --- Wasserfarben -------------------------------------------------------------------------------------

// Wie ein Aquarell entsteht (ROKA 28.11.): Lasuren von hell und gross nach dunkel und klein. Jede Lasur dunkelt
// nur ab (multiplikativ), die Lichter bleiben Papierweiss; die Farbe verläuft (Wasser), sammelt sich am Rand der
// Lasur (dunkler Rand) und setzt sich in den Papierporen ab (Körnung). looseness wie beim Impressionismus.
QImage watercolorStrokes(const QImage& in, double brushSize, double granulation, double water, double brightness, double looseness,
                         quint32 seed)
{
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    const double S = 4.0 + std::clamp(brushSize, 1.0, 50.0) * 2.5;
    const float gran = float(std::clamp(granulation, 0.0, 100.0) / 100.0);
    const float wet = float(std::clamp(water, 0.0, 100.0) / 100.0);
    const float bright = float(std::clamp(brightness, -100.0, 100.0) / 100.0);
    const float loose = float(std::clamp(looseness, 0.0, 100.0) / 100.0);
    Field r(w, h), g(w, h), b(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const float a = line[x].alpha() / 65535.f;
            const std::size_t i = std::size_t(y) * w + x;
            // Aquarell ist heller als das Foto: Lasuren lassen Papier durchscheinen
            auto lift = [&](float v) { return std::clamp((v * a + (1 - a)) * (1.f - 0.12f) + 0.12f + bright * 0.25f, 0.f, 1.f); };
            r.v[i] = lift(line[x].red() / 65535.f);
            g.v[i] = lift(line[x].green() / 65535.f);
            b.v[i] = lift(line[x].blue() / 65535.f);
        }
    }
    Field lum(w, h);
    for (std::size_t i = 0; i < lum.v.size(); ++i)
        lum.v[i] = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
    const Flow flow = flowOf(blurred(lum, S * 0.35), S * 0.8);
    // Leinwand = Papier (Anteil durchgelassenes Licht je Kanal)
    Field cr(w, h, 1.f), cg(w, h, 1.f), cb(w, h, 1.f);
    Rng rng(seed);
    const double grow = 1.0 + 0.3 * loose;
    const double radii[4] = {S * 1.6 * grow, S * 0.95 * grow, std::max(2.0, S * 0.5 * grow), std::max(1.5, S * 0.28)};
    const int layers = 4 - int(std::lround(1.0 * loose));
    for (int layer = 0; layer < layers; ++layer) {
        const double R = radii[layer];
        const double refBlur = R * (0.5 + 0.3 * loose);
        const Field tr = blurred(r, refBlur), tg = blurred(g, refBlur), tb = blurred(b, refBlur);
        // Lasurfarbe: was die Leinwand noch abdunkeln muss (Ziel / jetzt)
        auto glaze = [&](const QPointF& q) {
            auto ch = [](float target, float now) { return std::clamp(target / std::max(0.02f, now), 0.f, 1.f); };
            return std::array<float, 3>{ch(tr.sample(q.x(), q.y()), cr.sample(q.x(), q.y())), ch(tg.sample(q.x(), q.y()), cg.sample(q.x(), q.y())),
                                        ch(tb.sample(q.x(), q.y()), cb.sample(q.x(), q.y()))};
        };
        QImage wash(w, h, QImage::Format_ARGB32_Premultiplied);
        wash.fill(Qt::transparent);
        {
            QPainter p(&wash);
            p.setRenderHint(QPainter::Antialiasing);
            const double grid = std::max(2.0, R * 0.8);
            const float threshold = layer == 0 ? 0.02f : (0.05f + 0.05f * loose) * (1.f + 0.3f * float(layer - 1));
            struct Wash {
                QPolygonF pts;
                QColor color;
                double width;
            };
            std::vector<Wash> washes;
            for (double gy = grid / 2; gy < h; gy += grid)
                for (double gx = grid / 2; gx < w; gx += grid) {
                    const QPointF q0(gx + rng.range(-0.5f, 0.5f) * grid, gy + rng.range(-0.5f, 0.5f) * grid);
                    const float need = std::max({cr.sample(q0.x(), q0.y()) - tr.sample(q0.x(), q0.y()),
                                                 cg.sample(q0.x(), q0.y()) - tg.sample(q0.x(), q0.y()),
                                                 cb.sample(q0.x(), q0.y()) - tb.sample(q0.x(), q0.y())});
                    if (need < threshold)
                        continue;
                    const std::array<float, 3> gc = glaze(q0);
                    QPolygonF pts;
                    pts << q0;
                    QPointF q = q0, dir;
                    const int steps = 3 + int(std::lround(2 * loose));
                    for (int k = 0; k < steps; ++k) {
                        QPointF t(flow.tx.sample(q.x(), q.y()), flow.ty.sample(q.x(), q.y()));
                        if (k == 0)
                            dir = rng() < 0.5f ? t : -t;
                        if (QPointF::dotProduct(t, dir) < 0)
                            t = -t;
                        dir = dir * 0.5 + t * 0.5;
                        dir /= std::max(1e-6, std::hypot(dir.x(), dir.y()));
                        const QPointF next = q + dir * R * 0.8;
                        if (next.x() < 0 || next.y() < 0 || next.x() >= w || next.y() >= h)
                            break;
                        const std::array<float, 3> here = glaze(next);
                        if (std::abs(here[0] - gc[0]) + std::abs(here[1] - gc[1]) + std::abs(here[2] - gc[2]) > 0.12f + 0.15f * loose)
                            break;
                        pts << next;
                        q = next;
                    }
                    if (pts.size() < 2)
                        pts << q0 + QPointF(R * 0.3, 0);
                    washes.push_back({pts, QColor::fromRgbF(gc[0], gc[1], gc[2]), R * rng.range(1.1f, 1.5f)});
                }
            for (std::size_t i = washes.size(); i > 1; --i)
                std::swap(washes[i - 1], washes[std::size_t(rng() * float(i)) % i]);
            for (const Wash& wa : washes) {
                p.setPen(QPen(wa.color, wa.width, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(smoothPath(wa.pts));
            }
        }
        // Lasur auftragen: verlaufen lassen, Rand dunkler, Körnung in den Poren
        Field wr(w, h, 1.f), wg(w, h, 1.f), wb(w, h, 1.f), wa(w, h, 0.f);
        for (int y = 0; y < h; ++y) {
            const auto* line = reinterpret_cast<const QRgb*>(wash.constScanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const int a = qAlpha(line[x]);
                if (a == 0)
                    continue;
                const QRgb c = qUnpremultiply(line[x]);
                wr.v[i] = qRed(c) / 255.f;
                wg.v[i] = qGreen(c) / 255.f;
                wb.v[i] = qBlue(c) / 255.f;
                wa.v[i] = a / 255.f;
            }
        }
        const double bleed = 0.6 + R * (0.03 + 0.12 * wet); // verlaufen, aber die Form der Lasur bleibt
        boxBlur(wr.v, w, h, bleed);
        boxBlur(wg.v, w, h, bleed);
        boxBlur(wb.v, w, h, bleed);
        const Field soft = blurred(wa, bleed), wide = blurred(wa, bleed + R * 0.35);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const float cover = soft.v[i];
                if (cover <= 0.001f)
                    continue;
                // Rand: wo die Lasur gegen aussen ausläuft, sammelt sich Pigment
                // kleine Lasuren (Einzelheiten) ohne kräftigen Rand, sonst wirken sie wie dunkle Striche
                const float rim = std::clamp((soft.v[i] - wide.v[i]) * 4.f, 0.f, 1.f) * (0.5f + 0.4f * wet) * float(std::min(1.0, R / (S * 0.9)));
                const float pores = 0.7f * (noise(x * 0.11f, y * 0.11f, seed + 21 + quint32(layer)) - 0.5f) + 0.3f * (noise(x * 0.4f, y * 0.4f, seed + 22) - 0.5f);
                const float clouds = noise(x / float(R * 2.5), y / float(R * 2.5), seed + 31 + quint32(layer)) - 0.5f;
                const float density = std::clamp(cover * (0.9f + rim + gran * 0.45f * pores + 0.2f * wet * clouds), 0.f, 1.f);
                auto apply = [&](float& now, float gl) { now *= std::clamp(1.f - density * (1.f - gl) * (1.f + rim * 0.6f), 0.f, 1.f); };
                apply(cr.v[i], wr.v[i]);
                apply(cg.v[i], wg.v[i]);
                apply(cb.v[i], wb.v[i]);
            }
    }
    QImage out(w, h, QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        const auto* sl = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            // Papier mit leichter Struktur
            const float paper = 1.f - gran * 0.05f * noise(x * 0.3f, y * 0.3f, seed + 41);
            auto ch = [&](float v) { return quint16(std::lround(std::clamp(v * paper, 0.f, 1.f) * 65535)); };
            o[x] = qRgba64(ch(cr.v[i]), ch(cg.v[i]), ch(cb.v[i]), sl[x].alpha());
        }
    }
    return out;
}

} // namespace vek::filters
