#include "BitmapArt.h"
#include "ResourcePacks.h"
#include "Busy.h"
#include "Matting.h"
#include "SceneSight.h"

#include <QImage>
#include <QMutexLocker>
#include <QMutex>
#include <QHash>
#include <QLinearGradient>
#include <QElapsedTimer>
#include <QPainter>
#include <QThread>
#include <QPainterPath>
#include <QtMath>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <functional>
#include <thread>
#include <vector>

// Künstlerische Striche als echte Zeichnung (ROKA 28.11.: «Das Bild müsste nachher wirklich gezeichnet werden,
// wie es ein Mensch zeichnen würde»). Statt Pixelfilter setzen die Verfahren einzelne Striche mit QPainter:
//  - Skizzenblock (neu 29.11., ROKA: «unbedingt stark verbessern»): nach Lu, Xu, Jia (2012) Linien aus kurzen geraden
//    Strichen entlang der Kanten, Ton wie in Bleistiftzeichnungen, gezeichnete Schraffur entlang der Form (unten)
//  - Kohle (neu 29.11.): dasselbe Gerüst mit breiten, weichen Zügen der Kohleseite, kräftigeren Linien, mehr Tiefe,
//    verrieben, Lichter mit dem Radiergummi herausgehoben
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

template <class F>
void eachRow(int count, F fn);

// Dreifacher Kastenfilter ~ Gauss (Zeilen bzw. Spalten parallel)
void boxBlur(std::vector<float>& v, int w, int h, double sigma)
{
    if (sigma < 0.5 || w == 0 || h == 0)
        return;
    const int r = std::max(1, int(std::lround(std::sqrt(12.0 * sigma * sigma / 3.0 + 1.0) / 2.0)));
    for (int pass = 0; pass < 3; ++pass) {
        for (int dir = 0; dir < 2; ++dir) {
            const int len = dir == 0 ? w : h, lines = dir == 0 ? h : w;
            const std::size_t step = dir == 0 ? 1 : std::size_t(w);
            eachRow(lines, [&](int l) {
                // eigener Puffer je Linie: thread_local mit Destruktor bringt unter MinGW beim Fadenende den Heap durcheinander
                std::vector<float> line(static_cast<std::size_t>(len));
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
            });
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

// --- Zeichnen wie von Hand --------------------------------------------------------------------------
//
// Nach Lu, Xu, Jia (2012), «Combining Sketch and Tone for Pencil Drawing Production»: Linien aus kurzen geraden
// Strichen entlang der vorherrschenden Kantenrichtung (überstehen an Ecken wie beim Skizzieren), Tonwerte an die
// Helligkeitsverteilung echter Bleistiftzeichnungen angepasst (viel Papier, weiche Mitteltöne, wenig Tiefen) und
// mit einer gezeichneten Schraffur dargestellt, deren Richtung der Form folgt und die nach dem Ton dunkler wird.

// Zeilen auf alle Kerne verteilen (jede Zeile unabhängig)
template <class F>
void eachRow(int count, F fn)
{
    const int threads = std::clamp(int(std::thread::hardware_concurrency()), 1, 16);
    if (threads == 1 || count < 64) {
        for (int i = 0; i < count; ++i)
            fn(i);
        return;
    }
    std::atomic<int> next{0};
    std::vector<std::thread> pool;
    for (int t = 0; t < threads; ++t)
        pool.emplace_back([&] {
            for (int i = next.fetch_add(1); i < count; i = next.fetch_add(1))
                fn(i);
        });
    for (auto& t : pool)
        t.join();
}

// Ein Strich mit Druck: an den Enden dünn (Ansetzen, Abheben), dazwischen voll, leicht unruhig quer zur Linie
void drawStroke(QPainter& p, const QPolygonF& pts, double width, double alpha, double taperIn, double taperOut, double wobble,
                quint32 seed)
{
    if (pts.size() < 2 || width <= 0 || alpha <= 0)
        return;
    std::vector<double> at(std::size_t(pts.size()), 0.0);
    for (int i = 1; i < pts.size(); ++i)
        at[std::size_t(i)] = at[std::size_t(i - 1)] + std::hypot(pts[i].x() - pts[i - 1].x(), pts[i].y() - pts[i - 1].y());
    const double L = at.back();
    if (L < 0.5)
        return;
    QPolygonF left, right;
    for (int i = 0; i < pts.size(); ++i) {
        const QPointF a = pts[std::max(0, i - 1)], b = pts[std::min(int(pts.size()) - 1, i + 1)];
        QPointF t = b - a;
        const double n = std::hypot(t.x(), t.y());
        t = n > 1e-9 ? t / n : QPointF(1, 0);
        const QPointF nrm(-t.y(), t.x());
        const double u = at[std::size_t(i)] / L;
        const double in = taperIn > 0 ? std::clamp(u / taperIn, 0.0, 1.0) : 1.0;
        const double out = taperOut > 0 ? std::clamp((1 - u) / taperOut, 0.0, 1.0) : 1.0;
        const double half = width * 0.5 * (0.2 + 0.8 * std::sqrt(in * out));
        const double shift = (noise(float(at[std::size_t(i)] / 23.0), float(seed % 997), seed) - 0.5) * 2.0 * wobble;
        left << pts[i] + nrm * (shift + half);
        right << pts[i] + nrm * (shift - half);
    }
    QPolygonF outline = left;
    for (int i = int(right.size()) - 1; i >= 0; --i)
        outline << right[i];
    QColor c(0, 0, 0);
    c.setAlphaF(std::clamp(alpha, 0.0, 1.0));
    p.setPen(Qt::NoPen);
    p.setBrush(c);
    p.drawPolygon(outline);
}

// Kantenstärke (Sobel) auf dem geglätteten Bild, mit abgezogenem Grundrauschen: was darunter liegt (Laub, Pflaster),
// erzeugt keine Linien
Field gradientOf(const Field& g, double floorPercentile)
{
    const int w = g.w, h = g.h;
    Field m(w, h);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            const float sx = g.at(x + 1, y - 1) + 2 * g.at(x + 1, y) + g.at(x + 1, y + 1) - g.at(x - 1, y - 1) - 2 * g.at(x - 1, y) - g.at(x - 1, y + 1);
            const float sy = g.at(x - 1, y + 1) + 2 * g.at(x, y + 1) + g.at(x + 1, y + 1) - g.at(x - 1, y - 1) - 2 * g.at(x, y - 1) - g.at(x + 1, y - 1);
            m.v[std::size_t(y) * w + x] = std::hypot(sx, sy);
        }
    });
    std::vector<float> sorted = m.v;
    const std::size_t k = std::size_t(double(sorted.size() - 1) * floorPercentile);
    std::nth_element(sorted.begin(), sorted.begin() + std::ptrdiff_t(k), sorted.end());
    const float floor = sorted[k];
    for (float& v : m.v)
        v = std::max(0.f, v - floor);
    return m;
}

// Linienbild 0..1 (1 = Linie): jede Kante wird der von 8 Richtungen zugeordnet, in der sie über die Länge length am
// stärksten ist, und als gerader Strich dieser Länge gezogen
Field sketchLines(const Field& grad, int length)
{
    const int w = grad.w, h = grad.h;
    constexpr int Dirs = 8;
    const int half = std::max(2, length / 2);
    std::array<std::vector<QPoint>, Dirs> taps;
    for (int i = 0; i < Dirs; ++i) {
        const double a = M_PI * i / Dirs;
        for (int k = -half; k <= half; ++k) {
            const QPoint q(int(std::lround(k * std::cos(a))), int(std::lround(k * std::sin(a))));
            if (taps[std::size_t(i)].empty() || taps[std::size_t(i)].back() != q)
                taps[std::size_t(i)].push_back(q);
        }
    }
    auto at = [&](int x, int y) { return grad.v[std::size_t(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)]; };
    // Richtung je Punkt
    std::vector<uchar> best(std::size_t(w) * h, 0);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            if (at(x, y) <= 0) {
                best[std::size_t(y) * w + x] = 255;
                continue;
            }
            float top = -1;
            int bi = 0;
            for (int i = 0; i < Dirs; ++i) {
                float s = 0;
                for (const QPoint& d : taps[std::size_t(i)])
                    s += at(x + d.x(), y + d.y());
                if (s > top) {
                    top = s;
                    bi = i;
                }
            }
            best[std::size_t(y) * w + x] = uchar(bi);
        }
    });
    // Striche: an jedem Punkt die Kanten, die in seiner Richtung durch ihn laufen
    Field lines(w, h);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            float s = 0;
            for (int i = 0; i < Dirs; ++i)
                for (const QPoint& d : taps[std::size_t(i)]) {
                    const int sx = std::clamp(x + d.x(), 0, w - 1), sy = std::clamp(y + d.y(), 0, h - 1);
                    if (best[std::size_t(sy) * w + sx] == i)
                        s += grad.v[std::size_t(sy) * w + sx];
                }
            lines.v[std::size_t(y) * w + x] = s;
        }
    });
    std::vector<float> sorted = lines.v;
    const std::size_t k = std::size_t(double(sorted.size() - 1) * 0.993);
    std::nth_element(sorted.begin(), sorted.begin() + std::ptrdiff_t(k), sorted.end());
    const float top = std::max(1e-6f, sorted[k]);
    for (float& v : lines.v)
        v = std::min(1.f, v / top);
    return lines;
}

// Tonwerte wie in einer Bleistiftzeichnung: Histogramm an eine Mischung aus Papier (hell), gleichmässigen Mitteltönen
// und wenigen Tiefen angepasst (Gewichte bright, mid, dark; Tiefen um darkMean)
Field drawingTone(const Field& gray, double bright, double mid, double dark, double darkMean)
{
    std::array<double, 256> target{};
    double sum = 0;
    for (int v = 0; v < 256; ++v) {
        const double p1 = std::exp(-(255 - v) / 9.0) / 9.0;
        const double p2 = v >= 105 && v <= 225 ? 1.0 / 120 : 0.0;
        const double p3 = std::exp(-(v - darkMean) * (v - darkMean) / (2 * 11.0 * 11.0)) / std::sqrt(2 * M_PI * 121.0);
        target[std::size_t(v)] = bright * p1 + mid * p2 + dark * p3;
        sum += target[std::size_t(v)];
    }
    std::array<double, 256> tcdf{};
    double acc = 0;
    for (int v = 0; v < 256; ++v) {
        acc += target[std::size_t(v)] / sum;
        tcdf[std::size_t(v)] = acc;
    }
    std::array<double, 256> hist{};
    for (float g : gray.v)
        hist[std::size_t(std::clamp(int(g * 255.f), 0, 255))] += 1;
    std::array<float, 256> map{};
    acc = 0;
    for (int v = 0; v < 256; ++v) {
        acc += hist[std::size_t(v)] / double(gray.v.size());
        const auto it = std::lower_bound(tcdf.begin(), tcdf.end(), acc - 1e-9);
        map[std::size_t(v)] = float(std::min<std::ptrdiff_t>(255, it - tcdf.begin())) / 255.f;
    }
    Field out(gray.w, gray.h);
    for (std::size_t i = 0; i < out.v.size(); ++i)
        out.v[i] = map[std::size_t(std::clamp(int(gray.v[i] * 255.f), 0, 255))];
    return out;
}

// Gezeichnete Schraffur (1 = Papier) als nahtlos kachelbares Feld size x size: parallele Striche mit Druck, versetzt
// angesetzt, leicht gebogen und gedreht, wie eine Hand sie zieht
Field hatchTile(int size, double angleDeg, double spacing, double width, double alpha, double minLen, double maxLen, quint32 seed)
{
    QImage img(size, size, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    Rng rng(seed);
    {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        const double a = qDegreesToRadians(angleDeg);
        const QPointF d(std::cos(a), std::sin(a)), n(-d.y(), d.x());
        const QPointF c(size / 2.0, size / 2.0);
        const double reach = size * 0.75;
        for (double off = -reach; off <= reach; off += spacing) {
            double t = -reach - rng.range(0.f, float(maxLen));
            while (t < reach) {
                const double len = rng.range(float(minLen), float(maxLen));
                const double o = off + rng.range(-0.35f, 0.35f) * spacing;
                const double bow = rng.range(-0.8f, 0.8f) * std::max(1.0, spacing * 0.3);
                const double tilt = rng.range(-0.05f, 0.05f);
                const QPointF dd(std::cos(a + tilt), std::sin(a + tilt));
                const QPointF start = c + n * o + d * t;
                QPolygonF stroke;
                for (int i = 0; i <= 6; ++i) {
                    const double u = i / 6.0;
                    stroke << start + dd * (len * u) + n * (bow * 4 * u * (1 - u));
                }
                const double press = rng.range(0.6f, 1.0f);
                // nahtlos: auch um eine Kachelbreite versetzt zeichnen
                for (int ky = -1; ky <= 1; ++ky)
                    for (int kx = -1; kx <= 1; ++kx)
                        drawStroke(p, stroke.translated(kx * size, ky * size), width * rng.range(0.85f, 1.15f), alpha * press, 0.12, 0.35,
                                   width * 0.15, seed + quint32(t * 7) + quint32(off * 13));
                t += len + rng.range(1.5f, float(std::max(3.0, spacing * 2.5)));
            }
        }
    }
    Field f(size, size);
    for (int y = 0; y < size; ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < size; ++x) {
            // Papierkorn: der Graphit bleibt an den Erhebungen hängen
            const float grain = 0.82f + 0.18f * noise(x / 1.3f, y / 1.3f, seed + 3);
            f.v[std::size_t(y) * size + x] = std::clamp(1.f - qAlpha(line[x]) / 255.f * grain, 0.02f, 1.f);
        }
    }
    return f;
}

// Richtung der Form je Punkt (Grad, -90..90): entlang klarer Formen (Wasser waagrecht, Mauern senkrecht), sonst die
// Handrichtung hand
Field formAngle(const Field& g, double sigma, double hand, double formShare = 1.0)
{
    const int w = g.w, h = g.h;
    Field jxx(w, h), jxy(w, h), jyy(w, h);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            const float gx = (g.at(x + 1, y) - g.at(x - 1, y)) * 0.5f, gy = (g.at(x, y + 1) - g.at(x, y - 1)) * 0.5f;
            const std::size_t i = std::size_t(y) * w + x;
            jxx.v[i] = gx * gx;
            jxy.v[i] = gx * gy;
            jyy.v[i] = gy * gy;
        }
    });
    boxBlur(jxx.v, w, h, sigma);
    boxBlur(jxy.v, w, h, sigma);
    boxBlur(jyy.v, w, h, sigma);
    Field out(w, h);
    for (std::size_t i = 0; i < out.v.size(); ++i) {
        const float a = jxx.v[i], b = jxy.v[i], c = jyy.v[i];
        const float coh = a + c > 1e-12f ? std::sqrt((a - c) * (a - c) + 4 * b * b) / (a + c) : 0.f;
        const double tangent = qRadiansToDegrees(0.5 * std::atan2(2 * b, a - c)) + 90.0;
        double diff = std::fmod(tangent - hand + 90.0, 180.0);
        if (diff < 0)
            diff += 180.0;
        diff -= 90.0;
        const double k = std::clamp((coh - 0.25) / 0.45, 0.0, 1.0) * formShare;
        double ang = hand + diff * k;
        ang = std::fmod(ang + 90.0, 180.0);
        if (ang < 0)
            ang += 180.0;
        out.v[i] = float(ang - 90.0);
    }
    return out;
}

// Schraffur mit der Richtung der Form: zwischen den beiden nächsten von sechs gezeichneten Richtungen (-60°..90°)
// überblendet
struct HatchSet {
    std::array<Field, 6> tiles;
    int size = 0;
    float mean = 0.6f;
    float at(int x, int y, float angle) const
    {
        float pos = (angle + 60.f) / 30.f;
        pos = std::fmod(pos, 6.f);
        if (pos < 0)
            pos += 6.f;
        const int i0 = int(pos) % 6, i1 = (i0 + 1) % 6;
        const float f = pos - std::floor(pos);
        const int tx = x % size, ty = y % size;
        const std::size_t i = std::size_t(ty) * size + tx;
        return tiles[std::size_t(i0)].v[i] * (1 - f) + tiles[std::size_t(i1)].v[i] * f;
    }
};

HatchSet hatchSet(int size, double turn, double spacing, double width, double alpha, double minLen, double maxLen, quint32 seed)
{
    HatchSet set;
    set.size = size;
    double sum = 0;
    for (int k = 0; k < 6; ++k) {
        set.tiles[std::size_t(k)] = hatchTile(size, -60.0 + 30.0 * k + turn, spacing, width, alpha, minLen, maxLen, seed + quint32(k) * 101u);
        for (float v : set.tiles[std::size_t(k)].v)
            sum += v;
    }
    set.mean = float(sum / (6.0 * size * size));
    return set;
}

// Linien, Schraffur und Ton zu einem Bild auf Papier; ink = Farbe des Stifts
QImage drawOnPaper(const QImage& src, const Field& value, const QColor& paper, const QColor& ink)
{
    const int w = src.width(), h = src.height();
    QImage out(w, h, QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        const auto* s = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        for (int x = 0; x < w; ++x) {
            const float r = value.v[std::size_t(y) * w + x];
            auto mix = [r](double pc, double ic) { return quint16(std::lround(std::clamp(pc * r + ic * (1 - r), 0.0, 1.0) * 65535)); };
            o[x] = qRgba64(mix(paper.redF(), ink.redF()), mix(paper.greenF(), ink.greenF()), mix(paper.blueF(), ink.blueF()), s[x].alpha());
        }
    }
    return out;
}

// Feld verkleinern (Mittel über factor x factor)
Field shrunk(const Field& f, int factor)
{
    if (factor <= 1)
        return f;
    Field out(std::max(1, f.w / factor), std::max(1, f.h / factor));
    eachRow(out.h, [&](int y) {
        for (int x = 0; x < out.w; ++x) {
            float s = 0;
            for (int dy = 0; dy < factor; ++dy)
                for (int dx = 0; dx < factor; ++dx)
                    s += f.at(x * factor + dx, y * factor + dy);
            out.v[std::size_t(y) * out.w + x] = s / float(factor * factor);
        }
    });
    return out;
}

// Kantenerhaltend glätten (schneller geführter Filter nach He & Sun 2015, mit Gauss statt Kasten): Flächen werden ruhig,
// Kanten bleiben. Wie ein Zeichner, der Laub und Pflaster zu Flächen zusammenfasst. Die Koeffizienten werden verkleinert
// gerechnet und auf die volle Auflösung angewendet; die Statistik der Führung teilen sich alle Kanäle.
void guidedSmooth(const Field& guide, std::array<Field*, 3> channels, double sigma, float eps)
{
    const int w = guide.w, h = guide.h;
    const int factor = std::clamp(int(sigma / 2.5), 1, 8);
    const double s = sigma / factor;
    const Field I = shrunk(guide, factor);
    Field ii(I.w, I.h);
    for (std::size_t i = 0; i < ii.v.size(); ++i)
        ii.v[i] = I.v[i] * I.v[i];
    const Field mI = blurred(I, s), mII = blurred(ii, s);
    for (Field* channel : channels) {
        const Field P = shrunk(*channel, factor);
        Field ip(I.w, I.h);
        for (std::size_t i = 0; i < ip.v.size(); ++i)
            ip.v[i] = I.v[i] * P.v[i];
        const Field mP = blurred(P, s), mIP = blurred(ip, s);
        Field a(I.w, I.h), b(I.w, I.h);
        for (std::size_t i = 0; i < a.v.size(); ++i) {
            const float var = mII.v[i] - mI.v[i] * mI.v[i], cov = mIP.v[i] - mI.v[i] * mP.v[i];
            a.v[i] = cov / (var + eps);
            b.v[i] = mP.v[i] - a.v[i] * mI.v[i];
        }
        const Field ma = blurred(a, s), mb = blurred(b, s);
        eachRow(h, [&](int y) {
            for (int x = 0; x < w; ++x) {
                const double sx = (x + 0.5) / factor, sy = (y + 0.5) / factor;
                const std::size_t i = std::size_t(y) * w + x;
                channel->v[i] = std::clamp(ma.sample(sx, sy) * guide.v[i] + mb.sample(sx, sy), 0.f, 1.f);
            }
        });
    }
}

// Foto vereinfachen (0 = unverändert, 1 = stark): Farbe je Kanal mit der Helligkeit als Führung, mehrmals
QImage simplified(const QImage& src, double amount, double u)
{
    if (amount < 0.02)
        return src;
    const int w = src.width(), h = src.height();
    Field r(w, h), g(w, h), b(w, h), lum(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            const float a = line[x].alpha() / 65535.f;
            r.v[i] = line[x].red() / 65535.f * a + (1 - a);
            g.v[i] = line[x].green() / 65535.f * a + (1 - a);
            b.v[i] = line[x].blue() / 65535.f * a + (1 - a);
            lum.v[i] = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
        }
    }
    const double sigma = std::max(1.0, (2.0 + 7.0 * amount) * u);
    const float eps = float(0.002 + 0.03 * amount * amount);
    const int rounds = 1 + int(std::lround(2 * amount));
    for (int k = 0; k < rounds; ++k) {
        guidedSmooth(lum, {&r, &g, &b}, sigma, eps);
        for (std::size_t i = 0; i < lum.v.size(); ++i)
            lum.v[i] = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
    }
    QImage out(w, h, QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        const auto* s = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            o[x] = qRgba64(quint16(r.v[i] * 65535), quint16(g.v[i] * 65535), quint16(b.v[i] * 65535), s[x].alpha());
        }
    }
    return out;
}

// Linien eines Zeichenmodells als Feld (1 = Papier, 0 = Linie); leer, wenn es nicht rechnen konnte
Field modelLines(const QImage& image, const matting::Model& model, int maxSide)
{
    const QImage lines = matting::lineDrawing(image, model, maxSide);
    if (lines.isNull())
        return {};
    Field f(lines.width(), lines.height());
    for (int y = 0; y < lines.height(); ++y) {
        const uchar* line = lines.constScanLine(y);
        for (int x = 0; x < lines.width(); ++x)
            f.v[std::size_t(y) * f.w + x] = line[x] / 255.f;
    }
    return f;
}

// Kurze, abgesonderte Linienstücke weg (Seile, Netze, Krümel): was in keiner Richtung länger als minLength ist
void dropShortLines(Field& lines, double minLength)
{
    if (minLength < 2)
        return;
    const int w = lines.w, h = lines.h;
    std::vector<int> label(std::size_t(w) * h, -1);
    std::vector<int> queue, members;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            if (label[i] >= 0 || lines.v[i] >= 0.6f)
                continue;
            label[i] = 1;
            queue.assign(1, int(i));
            members.clear();
            int x0 = x, x1 = x, y0 = y, y1 = y;
            for (std::size_t q = 0; q < queue.size(); ++q) {
                const int cx = queue[q] % w, cy = queue[q] / w;
                members.push_back(queue[q]);
                x0 = std::min(x0, cx);
                x1 = std::max(x1, cx);
                y0 = std::min(y0, cy);
                y1 = std::max(y1, cy);
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int nx = cx + dx, ny = cy + dy;
                        if (nx < 0 || ny < 0 || nx >= w || ny >= h)
                            continue;
                        const std::size_t j = std::size_t(ny) * w + nx;
                        if (label[j] < 0 && lines.v[j] < 0.6f) {
                            label[j] = 1;
                            queue.push_back(int(j));
                        }
                    }
            }
            if (std::max(x1 - x0, y1 - y0) < minLength)
                for (int m : members)
                    lines.v[std::size_t(m)] = 1.f;
        }
}

// Offener Rand: zum Bildrand hin unregelmässig ins Papier auslaufen (0 = ganzes Bild, 1 = deutlich)
void openEdges(Field& result, double amount, quint32 seed)
{
    if (amount < 0.01)
        return;
    const int w = result.w, h = result.h;
    const double reach = 0.04 + 0.2 * amount;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const double dx = std::min(x, w - 1 - x) / (reach * w), dy = std::min(y, h - 1 - y) / (reach * h);
            const double wob = (noise(x / 37.f, y / 37.f, seed) - 0.5) * 0.9 + (noise(x / 6.f, y / 6.f, seed + 1) - 0.5) * 0.35;
            double f = std::clamp(std::min(dx, dy) * 1.3 - 0.15 + wob * amount, 0.0, 1.0);
            f = f * f * (3 - 2 * f);
            float& v = result.v[std::size_t(y) * w + x];
            v = 1.f - (1.f - v) * float(f);
        }
}

// Linien wie von Hand (1 = Papier, 0 = Linie). Mit den Zeichenmodellen: «Line-Art» (sauber) und «OpenSketch» (locker)
// gemischt; sonst eigene Rechnung (kurze gerade Striche entlang der Kanten). detail/loose 0..1; strength 0..1 deckt,
// darüber werden die Linien kräftiger. Meldet Fortschritt von progressFrom bis progressTo.
Field handLines(const QImage& plain, const Field& gray, double detail, double strength, double loose, double u, int ownLength,
                double progressFrom, double progressTo)
{
    const int w = gray.w, h = gray.h;
    Field clean, sketchy;
    if (matting::drawingModelsReady()) {
        // weniger Details: das Modell sieht ein kleineres Bild und zeichnet nur die grossen Formen
        const int side = int(std::lround(480 + 900 * detail));
        clean = modelLines(plain, matting::lineArtModel(), side);
        busy::report(progressFrom + (progressTo - progressFrom) * 0.5);
        sketchy = modelLines(plain, matting::sketchModel(), side);
    }
    if (clean.v.empty() || sketchy.v.empty() || clean.w != w || sketchy.w != w || clean.h != h || sketchy.h != h) {
        const Field grad = gradientOf(blurred(gray, std::max(0.6, (1.4 + 1.5 * (1 - detail)) * u)), 0.7 + 0.15 * (1 - detail));
        const Field own = sketchLines(grad, ownLength | 1);
        clean = Field(w, h);
        for (std::size_t i = 0; i < clean.v.size(); ++i)
            clean.v[i] = 1.f - std::pow(std::max(0.f, own.v[i]), 1.4f) * 0.92f;
        sketchy = clean;
    }
    busy::report(progressTo);
    // Kleinkram weg: je weniger Details, desto längere Stücke müssen Linien sein
    dropShortLines(clean, (1.0 - detail) * 38.0 * w / 1536.0);
    dropShortLines(sketchy, (1.0 - detail) * 38.0 * w / 1536.0);
    // sauber gegen locker gewichtet (loose 0.4 = Versuch vom 29.11.: sauber voll, locker 55 %)
    const double cover = std::min(1.0, strength);
    const float cleanW = float(cover * (1.0 - 0.65 * std::max(0.0, loose - 0.4) / 0.6));
    const float sketchW = float(cover * std::min(1.0, 0.15 + loose));
    const float gamma = float(1.3 + 4.3 * std::max(0.0, strength - 1.0));
    Field lines(w, h);
    for (std::size_t i = 0; i < lines.v.size(); ++i) {
        const float c = 1.f - (1.f - std::pow(std::max(0.f, clean.v[i]), gamma)) * cleanW;
        const float k = 1.f - (1.f - std::max(0.f, sketchy.v[i])) * sketchW;
        lines.v[i] = c * k;
    }
    return lines;
}

// Papier der Linien wirklich weiss: die Zeichenmodelle legen einen leichten, fleckigen Grauschleier über das Bild;
// wo er fehlt, erschienen helle Schlieren über Schraffur und Ton (ROKA 01.12., Boote im Hafen). Alles ab dem
// häufigsten Papierwert (oberes Viertel) gilt als Papier.
void whitenPaper(Field& lines)
{
    if (lines.v.empty())
        return;
    std::vector<float> sample;
    sample.reserve(lines.v.size() / 16 + 1);
    for (std::size_t i = 0; i < lines.v.size(); i += 16)
        sample.push_back(lines.v[i]);
    const auto at = sample.begin() + std::ptrdiff_t(sample.size() * 0.3);
    std::nth_element(sample.begin(), at, sample.end());
    const float paper = std::clamp(*at, 0.5f, 1.f);
    for (float& v : lines.v)
        v = std::clamp(v / paper, 0.f, 1.f);
    // was nur leicht grau ist (Rest des Schleiers, breite helle Wischer des Skizzenmodells), ganz weg; dazwischen
    // sanft, damit Linienenden nicht abreissen
    for (float& v : lines.v) {
        const float t = std::clamp((v - 0.62f) / 0.2f, 0.f, 1.f);
        v = std::min(1.f, v / 0.82f) * (1 - t * t * (3 - 2 * t)) + t * t * (3 - 2 * t);
    }
}

// Linien verbreitern (breiterer Stift, Kohle): radius in Pixeln
void widenLines(Field& lines, double radius)
{
    if (radius < 0.3)
        return;
    Field ink(lines.w, lines.h);
    for (std::size_t i = 0; i < ink.v.size(); ++i)
        ink.v[i] = 1.f - lines.v[i];
    ink = blurred(ink, radius);
    for (std::size_t i = 0; i < ink.v.size(); ++i)
        lines.v[i] = std::clamp(1.f - ink.v[i] * 1.5f, 0.f, 1.f);
}

// Strichgruppen wie von Hand (ROKA 01.12.: «deutlich verbessern»): Ein Zeichner schraffiert nicht mit einem Muster,
// sondern Feld für Feld: je Feld eine Richtung, ein Bündel paralleler Striche mit gemeinsamer Handkrümmung, an den
// Enden dünn. Jede Lage zeichnet nur, wo der Ton dunkler als ihre Schwelle ist; dort endet der Strich, also an der
// Form. Ergebnis: Deckung 0..1 (1 = voll Graphit/Kohle). Die Felder überlappen, Ränder bleiben unregelmässig.
struct StrokeLayer {
    float threshold = 0.5f; // Ton (0 schwarz .. 1 Papier), unter dem diese Lage zeichnet
    double turn = 0;        // Grad gegen die Grundrichtung
    double spacing = 1;     // Faktor auf den Strichabstand
    double alpha = 0.6;
    double length = 1;      // Faktor auf die Feldgrösse
};

Field strokeGroups(const Field& tone, const Field& angle, const std::vector<StrokeLayer>& layers, double cell, double spacing,
                   double width, double wobble, quint32 seed, double progressFrom, double progressTo, const Field* scribble = nullptr)
{
    const int w = tone.w, h = tone.h;
    // In Bändern parallel zeichnen (je Band ein eigenes Bild mit Rand, Felder nach ihrer Mitte verteilt)
    const int bands = std::clamp(QThread::idealThreadCount(), 1, 12);
    const int bandH = (h + bands - 1) / bands;
    const int margin = int(std::ceil(cell * 1.6 + width * 4));
    std::vector<QImage> parts(static_cast<std::size_t>(bands));
    std::atomic<int> done{0};
    const int total = bands * int(layers.size());
    auto drawBand = [&](int b) {
        const int y0 = b * bandH, y1 = std::min(h, y0 + bandH);
        if (y0 >= y1)
            return;
        QImage img(w, y1 - y0 + 2 * margin, QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(0, margin - y0);
        for (std::size_t k = 0; k < layers.size(); ++k) {
            const StrokeLayer& L = layers[k];
            const double c = cell * L.length;
            const double stepGrid = c * 0.78;
            // Gitter je Lage versetzt; Zufall je Feld aus seinen Koordinaten (Bänder sehen dasselbe)
            const quint32 ls = seed * 7919u + quint32(k) * 104729u;
            const double ox = (hash2(1, 2, ls) >> 8) * (1.0 / 16777216.0) * stepGrid;
            const double oy = (hash2(3, 4, ls) >> 8) * (1.0 / 16777216.0) * stepGrid;
            const int gy0 = int(std::floor((y0 - margin - oy) / stepGrid)), gy1 = int(std::ceil((y1 + margin - oy) / stepGrid));
            for (int gy = gy0; gy <= gy1; ++gy) {
                for (int gx = -1; gx <= int(w / stepGrid) + 1; ++gx) {
                    Rng rng(hash2(gx, gy, ls));
                    const double px = ox + gx * stepGrid + rng.range(-0.3f, 0.3f) * stepGrid;
                    const double py = oy + gy * stepGrid + rng.range(-0.3f, 0.3f) * stepGrid;
                    // dieses Band zeichnet nur Felder, deren Mitte in ihm liegt
                    if (py < y0 || py >= y1)
                        continue;
                    if (tone.sample(px, py) > L.threshold + 0.12f && tone.sample(px + c * 0.3, py) > L.threshold + 0.12f
                        && tone.sample(px - c * 0.3, py) > L.threshold + 0.12f)
                        continue;
                    const double a = qDegreesToRadians(angle.sample(px, py) + L.turn + rng.range(-7.f, 7.f));
                    const QPointF d(std::cos(a), std::sin(a)), n(-d.y(), d.x());
                    // Laub, Büsche, Gras: Kringel und Schlaufen statt gerader Schraffur (wie ein Zeichner Blätter andeutet)
                    if (scribble && scribble->sample(px, py) > 0.5f + rng.range(-0.15f, 0.15f)) {
                        const float dark = std::clamp((L.threshold - tone.sample(px, py)) / 0.3f, 0.f, 1.f);
                        const int loops = 1 + int(dark * 3.f);
                        for (int k = 0; k < loops; ++k) {
                            const QPointF c0(px + rng.range(-0.45f, 0.45f) * c, py + rng.range(-0.45f, 0.45f) * c);
                            const double len = c * rng.range(0.35f, 0.75f);
                            const double r = std::max(width * 1.5, c * rng.range(0.07f, 0.13f));
                            const double turns = std::max(1.5, len / (2.4 * r)); // Schlaufenkette: jede Schlaufe rückt weiter
                            if (tone.sample(c0.x(), c0.y()) > L.threshold + 0.03f)
                                continue;
                            const double phase = rng.range(0.f, 6.28f);
                            const float thr = L.threshold + rng.range(-0.05f, 0.05f);
                            QPolygonF seg;
                            auto flush = [&] {
                                if (seg.size() >= 4)
                                    drawStroke(p, seg, width * rng.range(0.8f, 1.15f), L.alpha * rng.range(0.7f, 1.0f), 0.1, 0.25, wobble,
                                               hash2(gx * 17 + k, gy, ls));
                                seg.clear();
                            };
                            const int steps = std::max(16, int(turns * 12));
                            for (int i = 0; i <= steps; ++i) {
                                const double t = double(i) / steps;
                                const double phi = phase + t * turns * 6.2832;
                                const double rr = r * (0.75 + 0.5 * noise(float(t * 6), float(k), ls));
                                const QPointF q = c0 + d * ((t - 0.5) * len) + d * (std::cos(phi) * rr) + n * (std::sin(phi) * rr * 0.8);
                                if (q.x() >= -2 && q.y() >= -2 && q.x() <= w + 2 && q.y() <= h + 2 && tone.sample(q.x(), q.y()) < thr + 0.15f)
                                    seg << q;
                                else
                                    flush();
                            }
                            flush();
                        }
                        continue;
                    }
                    const double half = c * rng.range(0.5f, 0.68f);
                    const double sp = spacing * L.spacing * rng.range(0.85f, 1.15f);
                    const int count = std::max(1, int(c * 1.05 / sp));
                    const double bow = rng.range(-0.07f, 0.07f) * half; // gemeinsame Krümmung der Hand
                    const double step = std::max(1.2, width * 1.1);
                    const float press = rng.range(0.75f, 1.0f);
                    for (int sIdx = 0; sIdx < count; ++sIdx) {
                        const double off = (sIdx - (count - 1) * 0.5) * sp + rng.range(-0.22f, 0.22f) * sp;
                        // Bündel: in der Mitte lang, am Rand kürzer (wie aus dem Handgelenk)
                        const double edge = std::abs(off) / std::max(1.0, c * 0.55);
                        const double l0 = -half * rng.range(0.7f, 1.0f) * (1.0 - 0.35 * edge);
                        const double l1 = half * rng.range(0.7f, 1.0f) * (1.0 - 0.35 * edge);
                        if (l1 - l0 < width * 3)
                            continue;
                        const float thr = L.threshold + rng.range(-0.05f, 0.05f);
                        const double strokeW = width * rng.range(0.8f, 1.2f);
                        const double strokeA = L.alpha * press * rng.range(0.7f, 1.0f);
                        QPolygonF seg;
                        auto flush = [&] {
                            if (seg.size() >= 3)
                                drawStroke(p, seg, strokeW, strokeA, 0.18, 0.32, wobble, hash2(gx * 31 + sIdx, gy, ls));
                            seg.clear();
                        };
                        for (double t = l0; t <= l1; t += step) {
                            const double u = (t - l0) / (l1 - l0);
                            const QPointF q = QPointF(px, py) + n * (off + bow * 4 * u * (1 - u)) + d * t;
                            if (q.x() >= -2 && q.y() >= -2 && q.x() <= w + 2 && q.y() <= h + 2 && tone.sample(q.x(), q.y()) < thr)
                                seg << q;
                            else
                                flush();
                        }
                        flush();
                    }
                }
            }
            busy::report(progressFrom + (progressTo - progressFrom) * (++done) / double(total));
        }
        p.end();
        parts[std::size_t(b)] = img;
    };
    std::vector<std::thread> threads;
    for (int b = 0; b < bands; ++b)
        threads.emplace_back(drawBand, b);
    for (std::thread& t : threads)
        t.join();
    busy::report(progressTo); // aus den Bändern kommt keine Meldung an (Fortschritt gehört zum aufrufenden Faden)
    // Bänder zusammensetzen (Deckung addiert sich wie übereinander gezogener Graphit)
    Field cover(w, h);
    for (int b = 0; b < bands; ++b) {
        const QImage& img = parts[std::size_t(b)];
        if (img.isNull())
            continue;
        const int top = b * bandH - margin;
        for (int y = 0; y < img.height(); ++y) {
            const int gyy = top + y;
            if (gyy < 0 || gyy >= h)
                continue;
            const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(y));
            float* row = cover.v.data() + std::size_t(gyy) * w;
            for (int x = 0; x < w; ++x) {
                const float a = qAlpha(line[x]) / 255.f;
                row[x] = 1.f - (1.f - row[x]) * (1.f - a);
            }
        }
    }
    return cover;
}

// Graphit hat scharfe Kanten: die weichen Linien der Zeichenmodelle steiler machen und nachschärfen
void crispLines(Field& lines, double u)
{
    for (float& v : lines.v) {
        const float t = std::clamp((v - 0.38f) / 0.5f, 0.f, 1.f);
        v = t * t * (3 - 2 * t);
    }
    const Field soft = blurred(lines, std::max(0.6, 0.9 * u));
    for (std::size_t i = 0; i < lines.v.size(); ++i)
        lines.v[i] = std::clamp(lines.v[i] + (lines.v[i] - soft.v[i]) * 0.9f, 0.f, 1.f);
}

// Laub, Büsche, Gras: viel feine Struktur ohne klare durchgehende Kanten (0..1)
Field foliageOf(const Field& gray, double u)
{
    const Field smooth = blurred(gray, std::max(1.0, 1.6 * u));
    Field detail(gray.w, gray.h);
    for (std::size_t i = 0; i < detail.v.size(); ++i)
        detail.v[i] = std::abs(gray.v[i] - smooth.v[i]);
    detail = blurred(detail, std::max(3.0, 7.0 * u));
    std::vector<float> sample;
    for (std::size_t i = 0; i < detail.v.size(); i += 7)
        sample.push_back(detail.v[i]);
    const auto at = sample.begin() + std::ptrdiff_t(sample.size() * 0.9);
    std::nth_element(sample.begin(), at, sample.end());
    const float top = std::max(1e-4f, *at);
    for (float& v : detail.v) {
        const float t = std::clamp((v / top - 0.45f) / 0.35f, 0.f, 1.f);
        v = t * t * (3 - 2 * t);
    }
    return blurred(detail, std::max(2.0, 4.0 * u));
}

// Mit dem Finger in eine Richtung verrieben: Mittel entlang der Richtung (Grad je Punkt), length in Pixeln
Field smudgeAlong(const Field& f, const Field& angle, double length)
{
    if (length < 1.0)
        return f;
    Field out(f.w, f.h);
    const int taps = std::clamp(int(length / 1.5), 3, 15);
    eachRow(f.h, [&](int y) {
        for (int x = 0; x < f.w; ++x) {
            const double a = qDegreesToRadians(double(angle.v[std::size_t(y) * f.w + x]));
            const double dx = std::cos(a), dy = std::sin(a);
            float sum = 0, weight = 0;
            for (int k = -taps; k <= taps; ++k) {
                const double t = length * k / taps;
                const float wgt = 1.f - std::abs(float(k)) / float(taps + 1);
                sum += f.sample(x + 0.5 + dx * t, y + 0.5 + dy * t) * wgt;
                weight += wgt;
            }
            out.v[std::size_t(y) * f.w + x] = sum / weight;
        }
    });
    return out;
}

// Was der Maler sieht (SceneSight): Nähe und Wichtigkeit in Bildgrösse, 0..1
struct Seen {
    Field nearness, importance;
};

Field fieldOfGray(const QImage& gray, int w, int h, float fallback)
{
    Field f(w, h, fallback);
    if (gray.isNull())
        return f;
    const QImage g = gray.convertToFormat(QImage::Format_Grayscale8).scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    for (int y = 0; y < h; ++y) {
        const uchar* line = g.constScanLine(y);
        for (int x = 0; x < w; ++x)
            f.v[std::size_t(y) * w + x] = line[x] / 255.f;
    }
    return f;
}

Seen seenOf(const QImage& src)
{
    const sight::View view = sight::look(src);
    Seen seen{fieldOfGray(view.nearness, src.width(), src.height(), 0.5f), fieldOfGray(view.importance, src.width(), src.height(), 0.5f)};
    // auch das Nebensächliche wird gezeichnet, nur einfacher: Wichtigkeit 0.35 (andeuten) .. 1 (ausführen)
    for (float& v : seen.importance.v)
        v = 0.35f + 0.65f * std::sqrt(std::clamp(v, 0.f, 1.f));
    return seen;
}

// Zwei Fassungen eines Bildes mischen: t = 1 nimmt b (z.B. vereinfacht in der Ferne, genau beim Wesentlichen)
QImage mixImages(const QImage& a, const QImage& b, const Field& t)
{
    QImage out = a.convertToFormat(QImage::Format_RGBA64);
    const QImage bb = b.convertToFormat(QImage::Format_RGBA64);
    for (int y = 0; y < out.height(); ++y) {
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        const auto* q = reinterpret_cast<const QRgba64*>(bb.constScanLine(y));
        for (int x = 0; x < out.width(); ++x) {
            const float k = t.v[std::size_t(y) * out.width() + x];
            auto mix = [k](quint16 u, quint16 v) { return quint16(std::lround(u + (float(v) - u) * k)); };
            o[x] = qRgba64(mix(o[x].red(), q[x].red()), mix(o[x].green(), q[x].green()), mix(o[x].blue(), q[x].blue()), o[x].alpha());
        }
    }
    return out;
}

// Tragende Linien (ROKA 01.12., Monets Kräne): lange, gerade Kanten im Bild – Masten, Pfosten, Leuchtturm, Ausleger,
// Dachkanten. Ein Maler setzt jede davon als EINEN Strich. Gesucht entlang der Richtung der Kanten (Strukturtensor):
// von starken, klar gerichteten Stellen aus beidseitig verfolgt, solange die Richtung bleibt; kurze Lücken werden
// überbrückt. Jede Stelle gehört nur zu einer Linie (Belegung), die stärksten zuerst.
struct StructureLine {
    QPointF a, b;
    float strength = 0; // mittlere Kantenstärke 0..1
    float nearness = 0; // aus der Sicht, 0..1
    float importance = 0;
    double length() const { return std::hypot(b.x() - a.x(), b.y() - a.y()); }
};

std::vector<StructureLine> structureLines(const Field& lum, const Seen& seen, double u, double minLength, int maxCount)
{
    const int w = lum.w, h = lum.h;
    const Flow flow = flowOf(blurred(lum, std::max(0.8, 1.0 * u)), std::max(1.5, 2.0 * u));
    struct Seed {
        float s;
        int x, y;
    };
    std::vector<Seed> seeds;
    const int stride = std::max(2, int(std::lround(2.5 * u)));
    for (int y = 2; y < h - 2; y += stride)
        for (int x = 2; x < w - 2; x += stride) {
            const float st = flow.strength.v[std::size_t(y) * w + x];
            if (st > 0.45f)
                seeds.push_back({st, x, y});
        }
    std::sort(seeds.begin(), seeds.end(), [](const Seed& a, const Seed& b) { return a.s > b.s; });
    Field taken(w, h);
    std::vector<StructureLine> out;
    const double step = std::max(1.0, 1.4 * u);
    const double maxTurn = std::cos(qDegreesToRadians(11.0));
    for (const Seed& sd : seeds) {
        if (int(out.size()) >= maxCount * 3)
            break;
        if (taken.v[std::size_t(sd.y) * w + sd.x] > 0)
            continue;
        const QPointF t0(flow.tx.v[std::size_t(sd.y) * w + sd.x], flow.ty.v[std::size_t(sd.y) * w + sd.x]);
        QPointF ends[2];
        double sum = 0;
        int n = 0;
        for (int side = 0; side < 2; ++side) {
            QPointF dir = side == 0 ? t0 : -t0;
            QPointF q(sd.x + 0.5, sd.y + 0.5), last = q;
            int gap = 0;
            for (int k = 0; k < 4000; ++k) {
                const QPointF next = q + dir * step;
                if (next.x() < 1 || next.y() < 1 || next.x() >= w - 1 || next.y() >= h - 1)
                    break;
                QPointF t(flow.tx.sample(next.x(), next.y()), flow.ty.sample(next.x(), next.y()));
                if (QPointF::dotProduct(t, dir) < 0)
                    t = -t;
                const float st = flow.strength.sample(next.x(), next.y());
                const bool straight = std::abs(QPointF::dotProduct(t, t0)) >= maxTurn;
                if (st < 0.28f || !straight) {
                    if (++gap > 4)
                        break;
                } else {
                    gap = 0;
                    last = next;
                    sum += st;
                    ++n;
                }
                q = next;
            }
            ends[side] = last;
        }
        StructureLine line{ends[1], ends[0], n > 0 ? float(sum / n) : 0.f, 0, 0};
        if (line.length() < minLength)
            continue;
        // belegen (ein Streifen um die Linie): parallele Kanten derselben Form zählen nicht doppelt
        const double r = std::max(2.0, 4.0 * u);
        const int samples = int(line.length() / std::max(1.0, r * 0.5)) + 1;
        for (int i = 0; i <= samples; ++i) {
            const QPointF c = line.a + (line.b - line.a) * (double(i) / samples);
            for (int dy = -int(r); dy <= int(r); ++dy)
                for (int dx = -int(r); dx <= int(r); ++dx) {
                    const int x = int(c.x()) + dx, y = int(c.y()) + dy;
                    if (x >= 0 && y >= 0 && x < w && y < h)
                        taken.v[std::size_t(y) * w + x] = 1;
                }
        }
        const QPointF mid = (line.a + line.b) * 0.5;
        line.nearness = seen.nearness.sample(mid.x(), mid.y());
        line.importance = seen.importance.sample(mid.x(), mid.y());
        out.push_back(line);
    }
    // die tragendsten: lang, stark und wichtig
    std::sort(out.begin(), out.end(), [](const StructureLine& a, const StructureLine& b) {
        return a.length() * a.strength * (0.4 + a.importance) > b.length() * b.strength * (0.4 + b.importance);
    });
    if (int(out.size()) > maxCount)
        out.resize(std::size_t(maxCount));
    return out;
}

// Tragende Linien als bewusst gezogene Striche (Bleistift, Kohle): 1 = Papier. Nah und wichtig kräftig, fern zart;
// leicht über die Enden hinaus gezogen wie von Hand
Field drawnLines(const std::vector<StructureLine>& lines, int w, int h, double width, float alpha, quint32 seed)
{
    QImage img(w, h, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    {
        QPainter p(&img);
        p.setRenderHint(QPainter::Antialiasing);
        Rng rng(seed);
        for (const StructureLine& L : lines) {
            const float k = std::clamp((L.importance - 0.35f) / 0.65f * 0.6f + L.nearness * 0.4f, 0.f, 1.f);
            const QPointF d = L.b - L.a;
            const QPointF a = L.a - d * rng.range(0.f, 0.04f), b = L.b + d * rng.range(0.f, 0.04f);
            const QPointF nrm(-d.y() / std::max(1e-6, L.length()), d.x() / std::max(1e-6, L.length()));
            QPolygonF pts;
            const double bow = rng.range(-0.004f, 0.004f) * L.length();
            for (int i = 0; i <= 8; ++i) {
                const double t = i / 8.0;
                pts << a + (b - a) * t + nrm * (bow * 4 * t * (1 - t));
            }
            drawStroke(p, pts, width * (0.7 + 0.6 * k), alpha * (0.25f + 0.75f * k), 0.08, 0.2, width * 0.1, hash2(int(a.x()), int(a.y()), seed));
        }
    }
    Field f(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < w; ++x)
            f.v[std::size_t(y) * w + x] = 1.f - qAlpha(line[x]) / 255.f;
    }
    return f;
}

// Struktur einer echten Zeichnung übernehmen (ROKA 01.12.): Der Stiltransfer zeichnet das fertige Blatt in der Hand-
// schrift einer Vorlage (Schischkins Bleistift, Seurats Kreide) nach. Übernommen wird nur seine feine Struktur – Korn,
// Strichspuren, Papierzahn – und nur dort, wo Graphit bzw. Kohle liegt; das Papier bleibt Papier (der Stiltransfer
// allein machte es grau). value: 1 = Papier; gain = Stärke.
void textureFromDrawing(Field& value, const QString& styleResource, double gain, double u)
{
    resourcepacks::ensure(QStringLiteral("data/styles.rcc")); // Stilvorlagen liegen als Datei neben dem Programm
    if (gain <= 0.01 || !matting::styleTransferReady())
        return;
    const int w = value.w, h = value.h;
    QImage sheet(w, h, QImage::Format_RGB32);
    for (int y = 0; y < h; ++y) {
        auto* line = reinterpret_cast<QRgb*>(sheet.scanLine(y));
        for (int x = 0; x < w; ++x) {
            const int v = std::clamp(int(value.v[std::size_t(y) * w + x] * 255.f), 0, 255);
            line[x] = qRgb(v, v, v);
        }
    }
    static QHash<QString, QImage> styles;
    static QMutex stylesMutex;
    QImage style;
    {
        QMutexLocker lock(&stylesMutex);
        if (!styles.contains(styleResource))
            styles.insert(styleResource, QImage(styleResource));
        style = styles.value(styleResource);
    }
    if (style.isNull())
        return;
    const QImage styled = matting::styleTransfer(sheet, style, 1.0, std::min(1280, std::max(w, h)));
    if (styled.isNull())
        return;
    Field s(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(styled.constScanLine(y));
        for (int x = 0; x < w; ++x)
            s.v[std::size_t(y) * w + x] = qGray(line[x]) / 255.f;
    }
    const Field soft = blurred(s, std::max(1.5, 4.0 * std::max(u, double(std::max(w, h)) / 1024.0)));
    for (std::size_t i = 0; i < value.v.size(); ++i) {
        const float ink = std::clamp((1.f - value.v[i]) * 2.2f, 0.f, 1.f);
        value.v[i] = std::clamp(value.v[i] + (s.v[i] - soft.v[i]) * float(gain) * ink, 0.f, 1.f);
    }
}

// Ruhiges Wasser: in der unteren Bildhälfte, kaum senkrechte Kanten, waagrechte Spiegelungen (0..1)
Field calmWater(const Field& lum, double scale)
{
    const int w = lum.w, h = lum.h;
    const Field lb = blurred(lum, std::max(1.0, scale * 0.3));
    Field calm(w, h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const float gy = std::abs(lb.at(x, y + 2) - lb.at(x, y - 2)), gx = std::abs(lb.at(x + 2, y) - lb.at(x - 2, y));
            calm.v[std::size_t(y) * w + x] = std::clamp(1.f - gx * 22.f, 0.f, 1.f) * std::clamp(0.3f + gy * 4.f, 0.f, 1.f);
        }
    calm = blurred(calm, scale * 1.5);
    for (int y = 0; y < h; ++y) {
        const float low = std::clamp((float(y) / h - 0.5f) / 0.2f, 0.f, 1.f);
        for (int x = 0; x < w; ++x)
            calm.v[std::size_t(y) * w + x] *= low;
    }
    return calm;
}

// Hauptfarben des Bildes (k-Mittel auf einer Stichprobe), hell nach dunkel sortiert
std::vector<std::array<float, 3>> mainColors(const Field& r, const Field& g, const Field& b, int k, quint32 seed)
{
    std::vector<std::array<float, 3>> pts;
    const std::size_t n = r.v.size();
    const std::size_t stride = std::max<std::size_t>(1, n / 6000);
    for (std::size_t i = 0; i < n; i += stride)
        pts.push_back({r.v[i], g.v[i], b.v[i]});
    std::vector<std::array<float, 3>> c;
    Rng rng(seed);
    for (int i = 0; i < k; ++i)
        c.push_back(pts[std::size_t(rng() * float(pts.size() - 1))]);
    std::vector<int> label(pts.size());
    for (int it = 0; it < 10; ++it) {
        for (std::size_t i = 0; i < pts.size(); ++i) {
            float best = 1e9f;
            for (int j = 0; j < k; ++j) {
                const float d = (pts[i][0] - c[j][0]) * (pts[i][0] - c[j][0]) + (pts[i][1] - c[j][1]) * (pts[i][1] - c[j][1])
                                + (pts[i][2] - c[j][2]) * (pts[i][2] - c[j][2]);
                if (d < best) {
                    best = d;
                    label[i] = j;
                }
            }
        }
        std::vector<std::array<double, 4>> acc(std::size_t(k), {0, 0, 0, 0});
        for (std::size_t i = 0; i < pts.size(); ++i) {
            auto& a = acc[std::size_t(label[i])];
            a[0] += pts[i][0];
            a[1] += pts[i][1];
            a[2] += pts[i][2];
            a[3] += 1;
        }
        for (int j = 0; j < k; ++j)
            if (acc[std::size_t(j)][3] > 0)
                c[std::size_t(j)] = {float(acc[std::size_t(j)][0] / acc[std::size_t(j)][3]), float(acc[std::size_t(j)][1] / acc[std::size_t(j)][3]),
                                     float(acc[std::size_t(j)][2] / acc[std::size_t(j)][3])};
    }
    std::sort(c.begin(), c.end(), [](const auto& a, const auto& b2) {
        return 0.299f * a[0] + 0.587f * a[1] + 0.114f * a[2] > 0.299f * b2[0] + 0.587f * b2[1] + 0.114f * b2[2];
    });
    return c;
}

// Papierzahn: feines Korn mit gelegentlich tieferen Stellen, an denen nichts haften bleibt (0 Tal .. 1 Erhebung)
float paperTooth(int x, int y, double scale, quint32 seed)
{
    const float fine = noise(float(x / scale), float(y / scale), seed);
    const float mid = noise(float(x / (scale * 3.1)), float(y / (scale * 2.3)), seed + 1);
    return std::clamp(fine * 0.65f + mid * 0.35f, 0.f, 1.f);
}

} // namespace

// --- Skizzenblock ---------------------------------------------------------------------------------

QImage pencilSketch(const QImage& in, double strokeWidth, quint32 seed)
{
    PencilSettings s;
    s.strokeWidth = strokeWidth;
    return pencilSketch(in, s, seed);
}

QImage pencilSketch(const QImage& in, const PencilSettings& st, quint32 seed)
{
    // Fassung 4 (ROKA 01.12.): Umrisse mit wechselndem Druck (kräftig im Schatten, leicht im Licht und in der Ferne,
    // mit kleinen Lücken), Schraffur als Strichgruppen Feld für Feld (statt eines Musters über alles), darunter
    // leicht verriebener Graphit, der am Papierzahn hängen bleibt; viel weisses Papier im Licht.
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    auto unit = [](double v) { return std::clamp(v / 100.0, 0.0, 1.0); };
    const double sw = std::clamp(st.strokeWidth, 0.5, 40.0);
    const double detail = unit(st.details), linesAmount = unit(st.lines), loose = unit(st.looseness), shading = unit(st.shading);
    const double hard = unit(st.hardness), lights = unit(st.lights);
    const double u = std::hypot(w, h) / 1800.0; // Massstab: Vorschau und volles Bild sehen gleich aus
    QElapsedTimer clock;
    clock.start();
    const bool timing = qEnvironmentVariableIsSet("VEK_ART_TIMING");
    auto lap = [&](const char* what) {
        if (timing)
            qInfo("Skizzenblock %s: %lld ms", what, clock.restart());
    };
    busy::report(0.02);
    // 0. Hinsehen (ROKA 01.12.): was vorne liegt und wesentlich ist, wird ausgeführt, die Ferne nur angedeutet
    const Seen seen = seenOf(src);
    lap("hinsehen");
    // Vereinfachen wie ein Zeichner: beim Wesentlichen nach dem Regler, in der Ferne und bei Nebensachen deutlich mehr
    const QImage plain = mixImages(simplified(src, std::min(0.95, 0.85 * (1.0 - detail) + 0.3), u),
                                   simplified(src, 0.85 * (1.0 - detail), u), seen.importance);
    lap("vereinfachen");
    busy::report(0.12);
    const Field gray = grayOf(plain);
    // Ton wie in einer Bleistiftzeichnung (viel Papier, weiche Mitten, wenig Tiefen)
    Field J = drawingTone(blurred(gray, std::max(0.6, 1.5 * u)), 46 + 20 * lights, 34, 22, 80);
    J = blurred(J, std::max(0.8, 1.2 * u)); // knapp: sonst leuchten helle Masten und Taue als weiche Schlieren
    const Field Jwide = blurred(J, std::max(3.0, 14.0 * u)); // Umgebung: Schattenseite oder Licht
    // 1. Umrisse
    Field lineField(w, h, 1.f);
    if (linesAmount > 0.01) {
        lineField = handLines(plain, gray, detail, linesAmount / 0.7, loose, u, std::max(7, int(w / 45.0)), 0.12, 0.5);
        whitenPaper(lineField);
        crispLines(lineField, u); // Graphit: scharfe Kanten statt weicher Modelllinien
        if (sw > 3.4)
            widenLines(lineField, (sw - 3.0) * 0.25); // breiterer Stift
        const float gapScale = float(std::max(8.0, 34.0 * u));
        eachRow(h, [&](int y) {
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const float ink = 1.f - lineField.v[i];
                if (ink <= 0.f)
                    continue;
                // Druck: im Schatten fester aufgedrückt, im Licht nur angedeutet; Wesentliches kräftig, Fernes zart
                const float pressure = (0.5f + 0.75f * (1.f - Jwide.v[i])) * (0.3f + 0.75f * seen.importance.v[i]);
                // abgesetzte Linie: hier und da hebt der Stift kurz ab (lockerer = öfter)
                const float n = noise(x / gapScale, y / gapScale, seed + 41);
                const float lift = std::clamp((n - 0.16f - 0.1f * float(loose)) / 0.08f, 0.f, 1.f);
                lineField.v[i] = std::clamp(1.f - ink * std::min(1.2f, pressure) * (0.25f + 0.75f * lift), 0.f, 1.f);
            }
        });
    }
    // tragende Linien (Masten, Kanten, Leuchtturm) bewusst nachgezogen – wie bei Monet, aber zurückhaltender
    if (linesAmount > 0.01) {
        const std::vector<StructureLine> carrying = structureLines(grayOf(src), seen, u, std::max(24.0 * u, 0.06 * std::max(w, h)), 60);
        const Field drawn = drawnLines(carrying, w, h, std::max(0.8, sw * 0.5), float(0.55 * std::min(1.0, linesAmount / 0.7)), seed + 13);
        for (std::size_t i = 0; i < lineField.v.size(); ++i)
            lineField.v[i] *= drawn.v[i];
    }
    lap("Linien fertig");
    busy::report(0.5);
    // 2. Richtung je Feld: der Form entlang (Wasser waagrecht, Mauern senkrecht) oder im Handwinkel
    // Fassung 5: ein Zeichner schraffiert meist in seiner Handrichtung; nur klare, grosse Formen ziehen die Striche mit
    Field angle = formAngle(blurred(grayOf(src), std::max(1.0, 3.0 * u)), std::max(6.0, 28.0 * u), st.handAngle,
                            0.45 * (1.0 - unit(st.direction)));
    {
        // im Wasser waagrecht schraffiert (wie Monets Wasser)
        const Field calm = calmWater(gray, std::max(6.0, 16.0 * u));
        for (std::size_t i = 0; i < angle.v.size(); ++i)
            angle.v[i] *= 1.f - calm.v[i];
    }
    // 3. Strichgruppen in Lagen: hell und weit, dann dichter, im Dunkeln quer darüber
    const double spacing = std::max(2.4, sw * 1.6) * (0.6 + 0.8 * unit(st.spacing));
    const double width = std::max(0.7, sw * (0.36 + 0.16 * hard));
    const double cell = std::max(16.0, (34.0 + 34.0 * (1.0 - detail)) * u * (0.8 + 0.4 * loose));
    const float shift = float(0.12 * (lights - 0.5)); // mehr Lichter: Schraffur erst in dunkleren Tönen
    const float cross = float(unit(st.crossHatch));
    const double alpha = 0.45 + 0.3 * hard; // weicher Stift gibt mehr ab
    // Lagen in derselben Handrichtung (versetzt, dichter); gekreuzt erst in den Schatten
    std::vector<StrokeLayer> layers{{0.80f - shift, 0, 1.7, alpha * 0.7, 1.15},
                                    {0.60f - shift, 3, 0.9, alpha, 1.05}};
    if (cross > 0.01f)
        layers.push_back({0.38f - shift, 75, 1.1, alpha * (0.45 + 0.6 * cross), 0.9});
    layers.push_back({0.22f - shift, -6, 0.6, alpha * 1.15, 0.85});
    // Luftperspektive: die Ferne heller und flacher (weniger Lagen), Wesentliches behält seinen Ton
    for (std::size_t i = 0; i < J.v.size(); ++i)
        J.v[i] += (1.f - J.v[i]) * std::pow(1.f - seen.nearness.v[i], 2.f) * (1.f - seen.importance.v[i]) * 0.7f;
    // Lagen nach dem Zeichenton, die wirklich dunklen Stellen des Fotos bekommen alle Lagen (die Tonanpassung hebt sie an)
    Field gate = blurred(gray, std::max(0.8, 1.2 * u));
    for (std::size_t i = 0; i < gate.v.size(); ++i)
        {
            // nur die dunklen Stellen; Himmel und helle Flächen bleiben beim Zeichenton (Papier)
            const float k = std::clamp((0.45f - gate.v[i]) / 0.25f, 0.f, 1.f) * 0.7f;
            gate.v[i] = J.v[i] - k * (J.v[i] - std::min(J.v[i], gate.v[i]));
        }
    const Field foliage = foliageOf(gray, u);
    const Field hatch = shading > 0.01 ? strokeGroups(gate, angle, layers, cell, spacing, width, width * 0.12, seed, 0.5, 0.9, &foliage)
                                       : Field(w, h);
    lap("Strichgruppen");
    // tiefe Schatten nach der wirklichen Helligkeit (die Tonanpassung hebt fast Schwarzes an)
    Field deep = blurred(gray, std::max(1.0, 3.0 * u));
    for (float& v : deep.v)
        v = std::clamp((0.3f - v) / 0.2f, 0.f, 1.f);
    const float shade = float(std::min(1.0, shading * 1.35)); // Vorgabe 60 = 81 %
    const float grainAmount = float(unit(st.paper));
    const float lightFrom = float(0.9 - 0.25 * lights);
    const double tooth = std::max(1.0, 1.4 * u + 0.25 * sw);
    Field result(w, h);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            const float t = paperTooth(x, y, tooth, seed + 5);
            // verriebener Graphit unter der Schraffur: nur in Mitteltönen und Schatten, nie im Licht
            const float dark = std::clamp((lightFrom - J.v[i]) / lightFrom, 0.f, 1.f);
            const float under = (dark * dark * 0.34f + deep.v[i] * 0.22f) * shade; // tiefe Schatten etwas verrieben
            // tiefe Schatten: die Striche fester aufgedrückt (statt glatt verrieben, das gäbe Flecken)
            float cover = 1.f - (1.f - std::min(1.f, hatch.v[i] * shade * (0.85f + 0.9f * deep.v[i]))) * (1.f - under);
            // Graphit haftet an den Erhebungen: in den Tälern bleibt Papier sichtbar (weicher Stift füllt mehr)
            cover *= 1.f - grainAmount * (0.5f - 0.25f * float(hard)) * (1.f - t) * (1.f - 0.6f * deep.v[i]);
            const float line = std::min(1.f, lineField.v[i]); // Modelle geben am Rand der Linien auch «weisser als Papier»
            float v = (1.f - std::clamp(cover, 0.f, 1.f)) * (1.f - (1.f - line) * (0.88f + 0.12f * t));
            result.v[i] = std::clamp(v, 0.f, 1.f);
        }
    });
    lap("Zusammensetzen");
    if (const QString dir = qEnvironmentVariable("VEK_ART_DEBUG"); !dir.isEmpty()) {
        auto dump = [&](const Field& f, const char* name) {
            QImage img(f.w, f.h, QImage::Format_Grayscale8);
            for (int y = 0; y < f.h; ++y)
                for (int x = 0; x < f.w; ++x)
                    img.scanLine(y)[x] = uchar(std::clamp(int(f.v[std::size_t(y) * f.w + x] * 255.f), 0, 255));
            img.save(dir + QStringLiteral("/dbg-%1.png").arg(QLatin1String(name)));
        };
        dump(J, "ton");
        dump(lineField, "linien");
        Field inv(w, h);
        for (std::size_t i = 0; i < inv.v.size(); ++i)
            inv.v[i] = 1.f - hatch.v[i];
        dump(inv, "schraffur");
        dump(gray, "grau");
    }
    openEdges(result, unit(st.openEdge), seed + 9);
    busy::report(0.97);
    // Härte: H hellgrau und fein, 6B fast schwarz und leicht glänzend
    const QColor ink = QColor::fromRgbF(0.30 - 0.2 * hard, 0.31 - 0.2 * hard, 0.335 - 0.19 * hard);
    // echte Graphitstruktur aus Schischkins Bleistiftzeichnung (Stärke mit der Papierstruktur)
    textureFromDrawing(result, QStringLiteral(":/styles/shishkin-waldlichtung-bleistift.jpg"), 0.6 + 2.0 * unit(st.paper), u);
    return drawOnPaper(src, result, QColor(251, 250, 246), ink);
}

// --- Kohle ------------------------------------------------------------------------------------------

QImage charcoalDrawing(const QImage& in, double size, double edge, quint32 seed)
{
    CharcoalSettings s;
    s.size = size;
    s.edge = edge;
    return charcoalDrawing(in, s, seed);
}

QImage charcoalDrawing(const QImage& in, const CharcoalSettings& st, quint32 seed)
{
    // Fassung 4 (ROKA 01.12.): Kohle denkt in Massen. Wenige Tonstufen, mit der Seite der Kohle in breiten Zügen
    // angelegt und mit dem Finger verrieben; das Korn des Papiers bricht jede Fläche (weisse Pünktchen auch im
    // Dunkeln); kräftige, abgesetzte Umrisse mit der Spitze; Lichter mit dem Knetradierer herausgehoben (helle Züge).
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    auto unit = [](double v) { return std::clamp(v / 100.0, 0.0, 1.0); };
    const double s = std::clamp(st.size, 0.5, 40.0);
    const float e = float(unit(st.edge));
    const double detail = unit(st.details), loose = unit(st.looseness), lights = unit(st.lights);
    const double u = std::hypot(w, h) / 1800.0;
    busy::report(0.02);
    // hinsehen: Wesentliches nach dem Regler, Fernes und Nebensachen als grosse Massen
    const Seen seen = seenOf(src);
    const QImage plain = mixImages(simplified(src, std::min(0.97, 0.95 * (1.0 - detail) + 0.25), u), simplified(src, 0.95 * (1.0 - detail), u),
                                   seen.importance);
    busy::report(0.12);
    const Field gray = grayOf(plain);
    // Ton in Massen: wenige weiche Stufen (Papier, hell, mittel, dunkel, tief)
    Field J = drawingTone(blurred(gray, std::max(1.0, 2.0 * u)), 40 + 16 * lights, 32, 28, 55);
    J = blurred(J, std::max(1.0, 1.6 * u + s * 0.2));
    for (float& v : J.v) {
        const float q = v * 4.f, f = q - std::floor(q);
        const float t = std::clamp((f - 0.3f) / 0.4f, 0.f, 1.f);
        const float step = (std::floor(q) + t * t * (3 - 2 * t)) / 4.f; // Massen: klar gestuft
        v = std::clamp(0.72f * v + 0.28f * step, 0.f, 1.f);
    }
    // Luftperspektive: Fernes heller und flacher
    for (std::size_t i = 0; i < J.v.size(); ++i)
        J.v[i] += (1.f - J.v[i]) * std::pow(1.f - seen.nearness.v[i], 2.f) * (1.f - seen.importance.v[i]) * 0.7f;
    const Field Jwide = blurred(J, std::max(3.0, 12.0 * u));
    // Umrisse: weniger, kräftiger, mit der Kante der Kohle
    Field lines = handLines(plain, gray, detail * 0.8, 0.6 + 0.45 * e, loose, u, std::max(9, int(w / 36.0)), 0.12, 0.45);
    whitenPaper(lines);
    crispLines(lines, u);
    widenLines(lines, std::max(0.6, s * 0.28)); // breit wie die Kohlespitze (nicht nochmals geschärft: das gäbe Strichel)
    {
        // tragende Linien mit der Kante der Kohle bewusst gezogen
        const std::vector<StructureLine> carrying = structureLines(grayOf(src), seen, u, std::max(28.0 * u, 0.07 * std::max(w, h)), 45);
        const Field drawn = drawnLines(carrying, w, h, std::max(1.2, s * 0.9), float(0.5 + 0.35 * e), seed + 17);
        for (std::size_t i = 0; i < lines.v.size(); ++i)
            lines.v[i] *= drawn.v[i];
    }
    busy::report(0.5);
    Field angle = formAngle(blurred(grayOf(src), std::max(1.5, 5.0 * u)), std::max(5.0, 26.0 * u), st.handAngle,
                            0.55 * (1.0 - 0.5 * loose));
    {
        const Field calm = calmWater(gray, std::max(6.0, 16.0 * u));
        for (std::size_t i = 0; i < angle.v.size(); ++i)
            angle.v[i] *= 1.f - calm.v[i];
    }
    // Seite der Kohle: breite Züge in Lagen, je dunkler desto mehr
    const double width = std::max(2.5, s * 2.6);
    const double cell = std::max(20.0, (44.0 + 30.0 * loose) * u);
    const float shift = float(0.12 * (lights - 0.5));
    const double a = 0.12 + 0.16 * unit(st.shading);
    std::vector<StrokeLayer> layers{{0.80f - shift, 0, 1.3, a * 0.8, 1.2},
                                    {0.60f - shift, -18, 1.1, a, 1.1},
                                    {0.42f - shift, 25, 1.0, a * 1.2, 1.0},
                                    {0.24f - shift, -5, 0.9, a * 1.4, 0.9}};
    Field cover = strokeGroups(J, angle, layers, cell, width * 0.6, width, width * 0.25, seed, 0.5, 0.85);
    // mit dem Finger verrieben: in Zugrichtung gezogen (nicht rundum weich), die Richtung bleibt sichtbar
    const float smudge = float(unit(st.smudge));
    if (smudge > 0.01f) {
        const Field rubbed = smudgeAlong(cover, angle, (3.0 + 6.0 * smudge) * std::max(1.0, u) + s * 0.6);
        const Field soft = blurred(cover, std::max(1.0, s * 0.6 + 1.5 * u));
        for (std::size_t i = 0; i < cover.v.size(); ++i)
            cover.v[i] = (1.f - 0.7f * smudge) * cover.v[i] + 0.7f * smudge * (0.6f * rubbed.v[i] + 0.4f * soft.v[i]);
    }
    // Grundton der Massen (die Kohle liegt auch zwischen den Zügen)
    const float shade = float(std::min(1.0, unit(st.shading) * 1.5));
    const float grainAmount = float(unit(st.paper));
    const float liftFrom = float(0.9 - 0.25 * lights);
    const double toothScale = std::max(1.1, 1.3 * u + 0.2 * s);
    busy::report(0.88);
    Field result(w, h);
    eachRow(h, [&](int y) {
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            const float mass = std::clamp((0.92f - J.v[i]) / 0.92f, 0.f, 1.f);
            float c = 1.f - (1.f - cover.v[i] * 0.8f) * (1.f - mass * (0.25f + 0.3f * mass) * shade); // Grundton trägt die Mitten
            c = std::min(1.f, c * (0.7f + 0.4f * shade));
            // Korn: Kohle sitzt nur auf den Erhebungen; in den Tiefen bleibt Papier (auch im Dunkeln ein paar Pünktchen)
            const float t = paperTooth(x, y, toothScale, seed + 21);
            const float bite = std::clamp((t - 0.28f) / 0.3f, 0.f, 1.f);
            c *= 1.f - grainAmount * 0.9f * (1.f - bite) * (1.f - 0.35f * c);
            // Umrisse: kräftig, im Schatten satter; auch sie brechen am Korn
            const float lineInk = (1.f - std::min(1.f, lines.v[i])) * (0.65f + 0.5f * (1.f - Jwide.v[i])) * (0.75f + 0.25f * bite)
                                  * (0.3f + 0.75f * seen.importance.v[i]); // Wesentliches umrissen, Fernes zarter
            c = 1.f - (1.f - c) * (1.f - std::min(1.f, lineInk));
            // tiefste Stellen fast schwarz
            const float deep = std::clamp((0.2f - J.v[i]) / 0.2f, 0.f, 1.f);
            c = c + (1.f - c) * deep * 0.8f;
            // Kohle ist satt: Mitten kräftiger, Papier bleibt Papier
            result.v[i] = std::pow(std::clamp(1.f - c, 0.f, 1.f), 1.12f);
        }
    });
    // Knetradierer: Lichter als helle, gerichtete Züge herausgehoben
    if (lights > 0.01) {
        Field lightTone(w, h);
        for (std::size_t i = 0; i < lightTone.v.size(); ++i)
            lightTone.v[i] = 1.f - J.v[i]; // hell = «dunkel» für die Lagen
        const std::vector<StrokeLayer> erase{{1.f - liftFrom, 10, 0.9, 0.85, 0.8}};
        const Field lifted = strokeGroups(lightTone, angle, erase, cell * 0.8, std::max(2.0, s * 1.4), std::max(2.0, s * 1.8),
                                          s * 0.3, seed + 77, 0.88, 0.94);
        for (std::size_t i = 0; i < result.v.size(); ++i)
            result.v[i] = std::clamp(result.v[i] + (1.f - result.v[i]) * lifted.v[i] * float(0.4 + 0.5 * lights), 0.f, 1.f);
    }
    openEdges(result, unit(st.openEdge), seed + 9);
    busy::report(0.97);
    // echte Kreide-/Kohlestruktur aus Seurats Conté-Zeichnung (Stärke mit dem Papierkorn)
    textureFromDrawing(result, QStringLiteral(":/styles/seurat-zwei-maenner-feld-conte.jpg"), 0.7 + 2.2 * unit(st.paper), u);
    return drawOnPaper(src, result, QColor(240, 235, 224), QColor(22, 20, 19));
}

// --- Impressionismus --------------------------------------------------------------------------------

// looseness 0..100 (ROKA 28.11.): 0 = detailliert wie Renoirs «La Grenouillère» (Formen lesbar, feine Striche wo
// Einzelheiten sind), 100 = locker wie Monets «Impression, soleil levant» (Einzelheiten lösen sich auf, lange
// gleichgerichtete Züge, gemeinsamer Farbklang, Dunst)
namespace {

// Handschrift eines Malers als innere Grössen; die Regler verstellen relativ dazu
struct PainterStyle {
    double length = 1.0;      // Strichlänge (Faktor)
    double width = 1.0;       // Strichbreite (Faktor)
    double follow = 1.0;      // 1 = folgt der Form, 0 = immer in Handrichtung
    bool randomHand = true;   // Handrichtung flach und zufällig (wie bisher)
    double hand = 0.0;        // sonst: Handwinkel in Grad
    bool crossed = false;     // Handrichtung je Strich ±50° (gekreuzte Striche)
    double alpha = 0.88;      // Deckkraft
    double bristle = 1.0;     // Borstenspuren
    double hueJitter = 1.0;   // gebrochene Farbe
    double saturation = 1.0;
    double warmth = 0.0;      // + warm, - kühl
    double shadowBlue = 0.0;  // Schatten Richtung Blau-Violett
    double haze = 0.0;        // Dunst, gemeinsamer Farbklang
    double outline = 0.0;     // dunkle Konturen
    QColor outlineColor = QColor(38, 46, 92);
    double ground = 0.0;      // helle Leinwand scheint durch
    bool dots = false;        // Punkte statt Striche
    double curl = 0.0;        // Schwung je Schritt
};

PainterStyle painterStyle(int style)
{
    PainterStyle s;
    switch (style) {
    case 1: // Monet: kurze, flache Tupfer, gebrochene Farbe, farbige Schatten, Dunst
        s.length = 0.8; s.follow = 0.5; s.randomHand = false; s.hand = 0; s.alpha = 0.85; s.hueJitter = 1.6; s.saturation = 1.1;
        s.shadowBlue = 0.6; s.haze = 0.35;
        break;
    case 2: // Renoir: weich, federnd, warm, ineinander vertrieben
        s.length = 0.9; s.width = 1.15; s.follow = 0.9; s.alpha = 0.6; s.bristle = 0.5; s.saturation = 1.05; s.warmth = 0.5;
        s.shadowBlue = 0.3; s.haze = 0.15;
        break;
    case 3: // Pissarro: dichte, gekreuzte kleine Striche, erdig
        s.length = 0.55; s.width = 0.8; s.follow = 0.3; s.crossed = true; s.alpha = 0.9; s.bristle = 1.2; s.hueJitter = 1.3;
        s.saturation = 0.85; s.warmth = 0.15; s.shadowBlue = 0.3;
        break;
    case 4: // Sisley: licht, kühl, silbrig, längere Züge
        s.length = 1.1; s.follow = 0.7; s.randomHand = false; s.hand = 0; s.alpha = 0.85; s.hueJitter = 0.9; s.saturation = 0.95;
        s.warmth = -0.35; s.shadowBlue = 0.4; s.haze = 0.2;
        break;
    case 5: // Van Gogh: lange, geschwungene Züge entlang der Form, kräftige Farbe, Konturen
        s.length = 2.2; s.width = 0.75; s.follow = 1.0; s.curl = 0.6; s.alpha = 0.95; s.bristle = 1.6; s.hueJitter = 1.2;
        s.saturation = 1.45; s.warmth = 0.2; s.shadowBlue = 0.5; s.outline = 0.55;
        break;
    case 6: // Seurat: Punkte reiner Farbe, die Leinwand scheint durch
        s.dots = true; s.width = 0.45; s.length = 0; s.alpha = 0.95; s.bristle = 0; s.hueJitter = 2.5; s.saturation = 1.25;
        s.ground = 0.55;
        break;
    case 7: // Cézanne: parallele, schräge Pinselflächen, blaue Konturen
        s.length = 0.6; s.width = 1.1; s.follow = 0.0; s.randomHand = false; s.hand = 45; s.alpha = 0.8; s.bristle = 0.6;
        s.warmth = 0.1; s.shadowBlue = 0.35; s.outline = 0.25; s.outlineColor = QColor(40, 60, 120);
        break;
    default: // ohne Vorbild (wie bisher)
        break;
    }
    return s;
}

} // namespace

QImage impressionismStrokes(const QImage& in, double strokeSize, double coloration, double brightness, double looseness, quint32 seed)
{
    ImpressionismSettings s;
    s.strokeSize = strokeSize;
    s.coloration = coloration;
    s.brightness = brightness;
    s.looseness = looseness;
    return impressionismStrokes(in, s, seed);
}

namespace {

// Monet nach «Impression, soleil levant» (1872), ROKA 01.12.: nur die Malweise, die Farben kommen aus dem Bild.
//  - Dunst: Einzelheiten lösen sich auf, Kontrast nach der Umgebung zurückgenommen, gemeinsamer Farbklang des Bildes
//  - dünne, lasierende Züge (Farbe scheint durch Farbe), die Leinwand und ihr Gewebe bleiben sichtbar
//  - lange, flache Züge in der Handrichtung; klare senkrechte Formen (Masten, Kamine) als senkrechte Züge
//  - im Wasser (untere Bildhälfte, ruhige Flächen) kurze waagrechte Striche, hell und dunkel gebrochen
//  - wenige satte Akzente: die dunkelsten Formen kompakt und deckend, die hellsten, farbigsten Stellen leuchtend
QImage monetImpression(const QImage& src, const ImpressionismSettings& st, quint32 seed)
{
    // Fassung 3 (ROKA 01.12., nach genauem Hinsehen auf «Impression, soleil levant»):
    //  1. Ton zusammendrücken: fast alles liegt im mittleren Nebelton; Kontrast nur beim Nahen/Wichtigen und den Akzenten
    //  2. wenige Hauptfarben des Bildes, alle Flächen aus deren Mischungen (Farben aus dem Foto, aber harmonisiert)
    //  3. der Grund: dünn geschrubbte, lange Züge mit Leinwand dazwischen; Himmel schräg, Wasser waagrecht; keine Kanten
    //  4. wenige bewusste Zeichen: jede tragende Linie (Mast, Kran, Pfosten) EIN Strich, dunkle Massen vorne als flache
    //     waagrechte Flecken, das Leuchtende als dicker Tupfer mit gebrochener Spiegelung, Wellen als einzelne Kommas
    //  5. Ferne: nur Silhouette im Ton des Nebels, kaum dunkler
    const int w = src.width(), h = src.height();
    auto unit = [](double v) { return std::clamp(v / 100.0, 0.0, 1.0); };
    const double S = std::clamp(st.strokeSize, 2.0, 120.0);
    const float colo = float(unit(st.coloration));
    const float bright = float(std::clamp(st.brightness, -100.0, 100.0) / 100.0);
    const float haze = float(0.35 + 0.65 * unit(st.looseness)); // Vorgabe 40 = deutlich verschleiert
    const double lengthK = 0.4 + 1.2 * unit(st.strokeLength);    // 50 = wie im Bild
    const double groundK = std::clamp(0.35 + unit(st.canvas), 0.0, 1.0);
    const double u = std::hypot(w, h) / 1800.0;
    busy::report(0.03);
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
    // dunstige, kontrastarme Fotos (Video 60: Seeufer im Morgendunst) zuerst auf einen kräftigen Tonumfang spreizen, damit
    // Nebel, Hauptfarben und Masse mit deutlichen Unterschieden arbeiten; Mitte bleibt
    {
        std::vector<float> ls;
        ls.reserve(r.v.size() / 5 + 1);
        for (std::size_t i = 0; i < r.v.size(); i += 5)
            ls.push_back(0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i]);
        std::sort(ls.begin(), ls.end());
        if (ls.size() > 100) {
            const float lo = ls[ls.size() * 2 / 100], hi = ls[ls.size() * 98 / 100];
            const float spread = hi - lo;
            if (spread < 0.75f) {
                const float k = std::min(1.7f, 0.85f / std::max(0.1f, spread)), mid = 0.5f * (lo + hi);
                const float target = std::clamp(mid, 0.35f, 0.65f); // sehr helles Foto etwas zur Mitte
                for (Field* f : {&r, &g, &b})
                    for (float& v : f->v)
                        v = std::clamp(target + (v - mid) * k, 0.f, 1.f);
            }
        }
    }
    const Seen seen = seenOf(src);
    const Field& N = seen.nearness;
    const Field& I = seen.importance;
    busy::report(0.12);
    Field lum0(w, h);
    for (std::size_t i = 0; i < lum0.v.size(); ++i)
        lum0.v[i] = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
    auto lumOf = [](float cr, float cg, float cb) { return 0.299f * cr + 0.587f * cg + 0.114f * cb; };
    // Nebel: Licht der Ferne
    double fr = 0, fg = 0, fb = 0, fw = 0;
    for (std::size_t i = 0; i < r.v.size(); i += 3) {
        const double wgt = std::pow(1.0 - N.v[i], 3.0) * (0.3 + lum0.v[i]);
        fr += r.v[i] * wgt;
        fg += g.v[i] * wgt;
        fb += b.v[i] * wgt;
        fw += wgt;
    }
    const float fogR = float(fr / std::max(1e-6, fw)), fogG = float(fg / std::max(1e-6, fw)), fogB = float(fb / std::max(1e-6, fw));
    const float fogL = lumOf(fogR, fogG, fogB);
    // Kontrast des Fotos: ein schon dunstiges, kontrastarmes Foto (Video 60: Seeufer im Morgendunst) darf nicht noch
    // weiter zum Nebel hin gedrückt werden, sonst verschwindet das Motiv ganz
    float contrastK = 1.f;
    {
        std::vector<float> sorted;
        sorted.reserve(lum0.v.size() / 7 + 1);
        for (std::size_t i = 0; i < lum0.v.size(); i += 7)
            sorted.push_back(lum0.v[i]);
        std::sort(sorted.begin(), sorted.end());
        const float spread = sorted.empty() ? 0.6f : sorted[sorted.size() * 95 / 100] - sorted[sorted.size() * 5 / 100];
        contrastK = std::clamp(0.62f / std::max(0.05f, spread), 1.f, 1.8f);
    }
    // Wie dunstig ist das Foto selbst? Klare Fernsicht (sonnige Gasse) bekommt weniger Nebel als ein Hafen im Dunst –
    // sonst versinkt jedes Foto im Nebel von «Impression, soleil levant»
    float atmosphere = 1.f;
    {
        const Field soft = blurred(lum0, std::max(2.0, S * 0.8));
        double nearC = 0, nearW = 0, farC = 0, farW = 0;
        for (std::size_t i = 0; i < lum0.v.size(); i += 5) {
            const double c = std::abs(lum0.v[i] - soft.v[i]);
            nearC += c * N.v[i];
            nearW += N.v[i];
            farC += c * (1.0 - N.v[i]);
            farW += 1.0 - N.v[i];
        }
        const double ratio = (farC / std::max(1e-6, farW)) / std::max(1e-4, nearC / std::max(1e-6, nearW));
        // Ferne so detailliert wie die Nähe -> klar (0,45); Ferne verwaschen -> dunstig (1)
        atmosphere = float(std::clamp(1.35 - 0.9 * ratio, 0.45, 1.0));
        static const bool debug = qEnvironmentVariableIsSet("VEK_ART_DEBUG");
        if (debug)
            qInfo("Monet: Dunst des Fotos %.2f (Ferne/Nähe-Struktur %.2f), Kontrast %.2f, Nebelton %.2f", atmosphere, ratio, contrastK, fogL);
    }
    // 2. Hauptfarben (aus dem leicht geglätteten Bild) und weiche Zuordnung jedes Punktes
    const Field rs = blurred(r, S * 0.35), gs = blurred(g, S * 0.35), bs = blurred(b, S * 0.35);
    const auto palette = mainColors(rs, gs, bs, 6, seed + 11);
    std::array<float, 3> deep = palette.back();
    {
        // das Dunkelste: nie Schwarz, sondern ein tiefer, farbiger Ton
        const float l = lumOf(deep[0], deep[1], deep[2]);
        const float lift = std::max(0.f, 0.14f - l);
        for (float& c : deep)
            c = std::clamp(c + lift + 0.03f, 0.f, 1.f);
    }
    Field gr(w, h), gg(w, h), gbf(w, h); // Farbe des Grundes
    for (std::size_t i = 0; i < r.v.size(); ++i) {
        float wsum = 0, cr = 0, cg = 0, cb = 0;
        for (const auto& c : palette) {
            const float d = (rs.v[i] - c[0]) * (rs.v[i] - c[0]) + (gs.v[i] - c[1]) * (gs.v[i] - c[1]) + (bs.v[i] - c[2]) * (bs.v[i] - c[2]);
            const float wk = std::exp(-d / 0.012f);
            wsum += wk;
            cr += c[0] * wk;
            cg += c[1] * wk;
            cb += c[2] * wk;
        }
        // Anteil der Hauptfarben; Nahes und Wichtiges behält mehr von seiner eigenen Farbe (das rot-weisse Boot vorne)
        // nah = Form und Farbe behalten (auch Quai und Häuser, nicht nur das Wichtigste); Wichtiges noch mehr
        const float nearImportant = std::sqrt(N.v[i]) * (0.5f + 0.5f * std::clamp((I.v[i] - 0.35f) / 0.65f, 0.f, 1.f));
        const float m = (0.55f + 0.2f * (1.f - colo)) * (1.f - 0.55f * nearImportant);
        float pr = wsum > 1e-6f ? cr / wsum : rs.v[i], pg = wsum > 1e-6f ? cg / wsum : gs.v[i], pb = wsum > 1e-6f ? cb / wsum : bs.v[i];
        pr = rs.v[i] + (pr - rs.v[i]) * m;
        pg = gs.v[i] + (pg - gs.v[i]) * m;
        pb = bs.v[i] + (pb - bs.v[i]) * m;
        // 5. Nebel nach der Entfernung
        const float far = 1.f - N.v[i];
        const float fog = std::min(0.8f, atmosphere * haze * 0.7f * std::pow(far, 1.8f) * (1.f - 0.5f * (I.v[i] - 0.35f) / 0.65f));
        pr += (fogR - pr) * fog;
        pg += (fogG - pg) * fog;
        pb += (fogB - pb) * fog;
        // 1. Ton zusammendrücken: zum Nebelton hin; nur Nahes und Wichtiges behält Kontrast
        // Silhouetten bleiben lesbar; ein klares Foto wird weniger zum Nebelton gedrückt
        const float keep = 1.f - (1.f - std::min(1.05f, (0.45f + 0.4f * nearImportant) * contrastK)) * atmosphere;
        const float l = lumOf(pr, pg, pb);
        const float target = fogL + (l - fogL) * keep + bright * 0.1f;
        const float d = target - l;
        gr.v[i] = std::clamp(pr + d, 0.f, 1.f);
        gg.v[i] = std::clamp(pg + d, 0.f, 1.f);
        gbf.v[i] = std::clamp(pb + d, 0.f, 1.f);
    }
    const Field calm = calmWater(lum0, S);
    // Himmel: oben, fern, ruhig
    Field sky(w, h);
    {
        const Flow fl = flowOf(blurred(lum0, std::max(1.0, S * 0.4)), S);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const float up = std::clamp(1.f - float(y) / (h * 0.55f), 0.f, 1.f);
                sky.v[i] = up * std::clamp((0.75f - N.v[i]) / 0.4f, 0.f, 1.f) * std::clamp(1.f - fl.strength.v[i] * 2.f, 0.f, 1.f);
            }
        sky = blurred(sky, S * 2.0);
    }
    busy::report(0.22);
    // Leinwand: grobes Gewebe, warmgrau grundiert, darunter ganz dünn der Grundton
    QImage canvas(w, h, QImage::Format_ARGB32_Premultiplied);
    const double weaveScale = std::max(1.0, u * 1.8);
    auto weaveAt = [&](int x, int y) {
        return 0.5f * (std::sin(float(x + y) * 1.9f / float(weaveScale)) + std::sin(float(x - y) * 1.7f / float(weaveScale))) * 0.03f
               + (noise(x / 1.3f, y / 1.3f, seed + 3) - 0.5f) * 0.05f;
    };
    {
        const Field ur = blurred(gr, S * 2.5), ug = blurred(gg, S * 2.5), ub = blurred(gbf, S * 2.5);
        const float k = float(0.25 + 0.4 * groundK);
        for (int y = 0; y < h; ++y) {
            auto* line = reinterpret_cast<QRgb*>(canvas.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const float wv = weaveAt(x, y);
                line[x] = qRgb(int(std::clamp(ur.v[i] * (1 - k) + 0.80f * k + wv, 0.f, 1.f) * 255),
                               int(std::clamp(ug.v[i] * (1 - k) + 0.76f * k + wv, 0.f, 1.f) * 255),
                               int(std::clamp(ub.v[i] * (1 - k) + 0.70f * k + wv, 0.f, 1.f) * 255));
            }
        }
    }
    Rng rng(seed);
    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing);
    auto colorOf = [](float cr, float cg, float cb, float alpha) {
        return QColor::fromRgbF(std::clamp(cr, 0.f, 1.f), std::clamp(cg, 0.f, 1.f), std::clamp(cb, 0.f, 1.f), std::clamp(alpha, 0.f, 1.f));
    };
    // Pinselform: voll angesetzt, zum Ende schmaler; taper 0 = stumpf
    auto brush = [&](const QPolygonF& pts, const QColor& color, double width, double taper) {
        QPolygonF fine;
        const QPainterPath centre = smoothPath(pts);
        const int n = std::max(6, int(centre.length() / std::max(1.0, width * 0.3)));
        for (int i = 0; i <= n; ++i)
            fine << centre.pointAtPercent(double(i) / n);
        QPolygonF left, right;
        const float wob = rng.range(0.f, 100.f);
        for (int i = 0; i < fine.size(); ++i) {
            const QPointF a = fine[std::max(0, i - 1)], c2 = fine[std::min(int(fine.size()) - 1, i + 1)];
            QPointF t = c2 - a;
            t /= std::max(1e-6, std::hypot(t.x(), t.y()));
            const QPointF nrm(-t.y(), t.x());
            const double uu = double(i) / std::max(1, int(fine.size()) - 1);
            const double in = std::min(1.0, uu / 0.12), out = taper > 0 ? std::min(1.0, (1.0 - uu) / taper) : 1.0;
            const double half = width * 0.5 * (0.45 + 0.55 * std::sqrt(in)) * (0.15 + 0.85 * out) * (0.88 + 0.24 * noise(float(uu * 6.0), wob, seed + 61));
            left << fine[i] + nrm * half;
            right << fine[i] - nrm * half;
        }
        QPolygonF outline = left;
        for (int i = int(right.size()) - 1; i >= 0; --i)
            outline << right[i];
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawPolygon(outline);
    };
    // Geschrubbter Zug: trockener Pinsel, viele dünne Borstenspuren mit Lücken, die Leinwand bleibt sichtbar
    auto scrub = [&](const QPointF& c, const QPointF& d, double len, double width, const QColor& color) {
        const QPointF nrm(-d.y(), d.x());
        const int bristles = std::clamp(int(width / 3.2), 4, 10);
        const float sd = rng.range(0.f, 1000.f);
        for (int k = 0; k < bristles; ++k) {
            const double off = ((k + rng.range(0.f, 1.f)) / bristles - 0.5) * width;
            const double l0 = -len * 0.5 * rng.range(0.75f, 1.f), l1 = len * 0.5 * rng.range(0.75f, 1.f);
            QColor bc = color;
            const float lift = rng.range(-0.04f, 0.04f);
            bc = colorOf(float(color.redF()) + lift, float(color.greenF()) + lift, float(color.blueF()) + lift, float(color.alphaF()) * rng.range(0.6f, 1.f));
            p.setPen(QPen(bc, std::max(1.0, width / bristles * rng.range(1.2f, 1.9f)), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            // trocken: abgerissen, wo die Farbe ausgeht
            QPainterPath path;
            bool on = false;
            const int steps = std::max(4, int((l1 - l0) / std::max(2.0, width * 0.4)));
            for (int i = 0; i <= steps; ++i) {
                const double t = l0 + (l1 - l0) * i / steps;
                const QPointF q = c + d * t + nrm * (off + std::sin(t / len * 3.0 + k) * width * 0.04);
                const bool paint = noise(float(t / std::max(4.0, width * 0.8)), float(k) * 3.1f + sd, seed + 71) > 0.22f;
                if (paint && !on) {
                    path.moveTo(q);
                    on = true;
                } else if (paint) {
                    path.lineTo(q);
                } else {
                    on = false;
                }
            }
            p.drawPath(path);
        }
    };
    // Wo das Foto viel feine Struktur hat (Fenster, Fachwerk, Läden), werden die Züge des Grundes kleiner und nehmen mehr
    // Ortsfarbe: Details bleiben angedeutet statt übermalt (ROKA 02.12.: in der Gasse ging zu viel verloren). Ruhiges
    // (Himmel, Wasser, Dunst) bleibt in breiten Zügen.
    Field detail(w, h);
    {
        const Field soft = blurred(lum0, std::max(1.5, S * 0.6));
        for (std::size_t i = 0; i < detail.v.size(); ++i)
            detail.v[i] = std::abs(lum0.v[i] - soft.v[i]);
        detail = blurred(detail, std::max(2.0, S * 1.2));
        std::vector<float> sorted;
        for (std::size_t i = 0; i < detail.v.size(); i += 9)
            sorted.push_back(detail.v[i]);
        std::sort(sorted.begin(), sorted.end());
        const float top = sorted.empty() ? 1.f : std::max(0.02f, sorted[sorted.size() * 95 / 100]);
        for (float& v : detail.v)
            v = std::clamp((v / top - 0.25f) / 0.75f, 0.f, 1.f);
    }
    // 3. Grund: zwei Lagen lange, geschrubbte Züge; Himmel schräg, Wasser waagrecht, sonst flach in der Handrichtung
    const double hand = qDegreesToRadians(-6.0 + 4.0 * rng());
    const double skyAngle = qDegreesToRadians(-24.0 + 6.0 * rng());
    for (int pass = 0; pass < 2; ++pass) {
        busy::report(0.28 + 0.16 * pass);
        const double width = S * (pass == 0 ? 2.2 : 1.4);
        const double gridX = width * 2.6 * lengthK, gridY = width * 0.75;
        std::vector<std::tuple<QPointF, QPointF, double, double, QColor>> todo;
        for (double gy = gridY / 2; gy < h + gridY; gy += gridY)
            for (double gx = (pass * 0.5) * gridX; gx < w + gridX; gx += gridX) {
                const double x = gx + rng.range(-0.45f, 0.45f) * gridX, y = gy + rng.range(-0.4f, 0.4f) * gridY;
                if (x < -width || y < -width || x > w + width || y > h + width)
                    continue;
                const float sk = sky.sample(x, y), cw = calm.sample(x, y);
                double a = hand + rng.range(-0.06f, 0.06f);
                a = a * (1.0 - sk) + (skyAngle + rng.range(-0.1f, 0.1f)) * sk;
                a = a * (1.0 - cw) + rng.range(-0.03f, 0.03f) * cw;
                const QPointF d(std::cos(a), std::sin(a));
                const float dt = detail.sample(x, y) * (1.f - sk) * (1.f - cw);
                const double len = width * (3.0 + 2.5 * rng()) * lengthK * (1.0 + 0.6 * sk + 0.3 * cw) * (1.0 - 0.6 * dt);
                const float own = 0.45f * dt; // mehr Farbe des Ortes, wo Details sind
                const QColor c = colorOf(gr.sample(x, y) * (1 - own) + rs.sample(x, y) * own + rng.range(-0.025f, 0.025f),
                                         gg.sample(x, y) * (1 - own) + gs.sample(x, y) * own + rng.range(-0.025f, 0.025f),
                                         gbf.sample(x, y) * (1 - own) + bs.sample(x, y) * own + rng.range(-0.025f, 0.025f), pass == 0 ? 0.62f : 0.66f);
                todo.emplace_back(QPointF(x, y), d, len, width * rng.range(0.8f, 1.15f) * (1.0 - 0.5 * dt), c);
            }
        for (std::size_t i = todo.size(); i > 1; --i)
            std::swap(todo[i - 1], todo[std::size_t(rng() * float(i)) % i]);
        for (const auto& [c, d, len, wd, col] : todo)
            scrub(c, d, len, wd, col);
    }
    // eine dritte, kürzere Lage nur beim Nahen und Wichtigen (dort etwas mehr Farbe und Form)
    {
        const double width = S * 0.9;
        for (double gy = width / 2; gy < h; gy += width * 1.1)
            for (double gx = width / 2; gx < w; gx += width * 2.6) {
                const double x = gx + rng.range(-0.5f, 0.5f) * width, y = gy + rng.range(-0.4f, 0.4f) * width;
                const float imp = (I.sample(x, y) - 0.35f) / 0.65f;
                if (rng() > 0.35f + imp * 0.9f || calm.sample(x, y) > 0.6f || sky.sample(x, y) > 0.6f)
                    continue;
                const double a = hand + rng.range(-0.35f, 0.35f);
                scrub(QPointF(x, y), QPointF(std::cos(a), std::sin(a)), width * (2.6 + 2.4 * rng()) * lengthK, width,
                      colorOf(gr.sample(x, y), gg.sample(x, y), gbf.sample(x, y), 0.75f));
            }
    }
    // eine vierte, feine Lage: kurze Züge entlang der Kanten des Nahen und Wichtigen, damit das Motiv seine Form behält
    // (Video 60, Seeufer: Turm und Boot verschwanden unter den breiten Zügen des Grundes)
    {
        const Field fine = blurred(lum0, std::max(1.0, S * 0.45)); // Formkanten, nicht Laubstruktur
        const double width = std::max(2.0, S * 0.5);
        for (double gy = width / 2; gy < h; gy += width * 0.9)
            for (double gx = width / 2; gx < w; gx += width * 1.4) {
                const double x = gx + rng.range(-0.4f, 0.4f) * width, y = gy + rng.range(-0.4f, 0.4f) * width;
                const int ix = std::clamp(int(x), 1, w - 2), iy = std::clamp(int(y), 1, h - 2);
                const float dx = fine.sample(ix + 1, iy) - fine.sample(ix - 1, iy), dy = fine.sample(ix, iy + 1) - fine.sample(ix, iy - 1);
                const float edge = std::clamp((std::hypot(dx, dy) * float(width) * 1.2f - 0.14f) / 0.5f, 0.f, 1.f);
                // Nahes bekommt seine Form auch ohne hohe Wichtigkeit (Quai, Häuser, Baum am Ufer); Wichtiges dichter
                const float imp = std::sqrt(N.sample(x, y)) * (0.45f + 0.55f * std::clamp((I.sample(x, y) - 0.35f) / 0.65f, 0.f, 1.f));
                if (rng() > imp * edge || sky.sample(x, y) > 0.6f)
                    continue;
                // entlang der Kante (quer zum Helligkeitsgefälle)
                const double a = edge > 0.15f ? std::atan2(double(dx), -double(dy)) + rng.range(-0.15f, 0.15f) : hand + rng.range(-0.3f, 0.3f);
                const float own = 0.55f; // mehr eigene Farbe als der Grund
                scrub(QPointF(x, y), QPointF(std::cos(a), std::sin(a)), width * (1.4 + 1.4 * rng()) * lengthK, width,
                      colorOf(gr.sample(x, y) * (1 - own) + rs.sample(x, y) * own, gg.sample(x, y) * (1 - own) + gs.sample(x, y) * own,
                              gbf.sample(x, y) * (1 - own) + bs.sample(x, y) * own, 0.8f));
            }
    }
    busy::report(0.66);
    // 4a. tragende Linien: je EIN Strich, fern kaum dunkler als der Nebel, nah satt
    const std::vector<StructureLine> lines = structureLines(lum0, seen, u, std::max(S * 2.5, 0.05 * std::max(w, h)), 90);
    for (const StructureLine& L : lines) {
        const QPointF mid = (L.a + L.b) * 0.5;
        // nur Senkrechtes und Schräges; waagrechte Kanten trägt der Grund
        const QPointF dv = (L.b - L.a) / std::max(1e-6, L.length());
        if (std::abs(dv.y()) < 0.35)
            continue;
        const float near = L.nearness;
        const float dark = 0.25f + 0.55f * near;
        const float cr = gr.sample(mid.x(), mid.y()), cg = gg.sample(mid.x(), mid.y()), cb = gbf.sample(mid.x(), mid.y());
        const QColor c = colorOf(cr + (deep[0] - cr) * dark, cg + (deep[1] - cg) * dark, cb + (deep[2] - cb) * dark, 0.55f + 0.35f * near);
        const QPointF a = L.b.y() > L.a.y() ? L.a : L.b, bpt = L.b.y() > L.a.y() ? L.b : L.a; // von oben nach unten gezogen
        const QPointF over = (bpt - a) * 0.03;
        QPolygonF pts;
        const QPointF nrm(-dv.y(), dv.x());
        for (int k = 0; k <= 4; ++k) {
            const double t = k / 4.0;
            pts << a - over + (bpt - a + over * 2) * t + nrm * (std::sin(t * 3.14) * rng.range(-0.6f, 0.6f) * S * 0.1);
        }
        brush(pts, c, S * (0.16 + 0.22 * near) * rng.range(0.85f, 1.15f), 0.25);
        // Spiegelung im Wasser darunter: gebrochene waagrechte Striche
        if (calm.sample(bpt.x(), std::min(double(h - 1), bpt.y() + S)) > 0.45f) {
            for (int k = 1; k <= 6; ++k) {
                const double y = bpt.y() + k * S * 0.65;
                if (y >= h)
                    break;
                const double x = bpt.x() + rng.range(-0.5f, 0.5f) * S * 0.4 * k;
                const double len = S * rng.range(0.8f, 1.6f) * (1.0 - k * 0.08);
                QPolygonF dash;
                dash << QPointF(x - len / 2, y) << QPointF(x, y + rng.range(-0.1f, 0.1f) * S) << QPointF(x + len / 2, y);
                QColor rc = c;
                rc.setAlphaF(float(c.alphaF() * (0.75 - k * 0.08)));
                brush(dash, rc, S * 0.28 * (1.0 - k * 0.06), 0.5);
            }
        }
    }
    busy::report(0.76);
    // 4b. dunkle Massen vorne (Boote): eine zusammenhängende, deckende Silhouette, darüber wenige flache Züge
    {
        const Field darkL = blurred(lum0, std::max(1.5, S * 0.5));
        std::vector<float> sorted = darkL.v;
        auto it = sorted.begin() + std::ptrdiff_t(0.07 * double(sorted.size() - 1));
        std::nth_element(sorted.begin(), it, sorted.end());
        const float cut = *it;
        Field mass(w, h);
        for (std::size_t i = 0; i < mass.v.size(); ++i)
            mass.v[i] = darkL.v[i] <= std::min(cut, fogL * 0.42f) && N.v[i] > 0.5f && calm.v[i] < 0.6f ? 1.f : 0.f; // nur wirklich Dunkles
        mass = blurred(mass, std::max(1.0, S * 0.25));
        // Silhouette mit weicher, aber klarer Kante; Farbe: das Dunkle des Bildes mit etwas Ortsfarbe
        QImage layer(w, h, QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < h; ++y) {
            auto* line = reinterpret_cast<QRgb*>(layer.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                const float a = std::clamp((mass.v[i] - 0.35f) / 0.3f, 0.f, 1.f) * 0.86f;
                const float cr = deep[0] * 0.6f + r.v[i] * 0.4f, cg = deep[1] * 0.6f + g.v[i] * 0.4f, cb = deep[2] * 0.6f + b.v[i] * 0.4f;
                line[x] = qRgba(int(cr * a * 255), int(cg * a * 255), int(cb * a * 255), int(a * 255));
            }
        }
        p.drawImage(0, 0, layer);
        // flache Pinselzüge quer über die Masse (Monets Boot: wenige waagrechte Züge)
        const double row = std::max(2.0, S * 0.6);
        for (double y = row / 2; y < h; y += row * 1.6) {
            int x = 0;
            while (x < w) {
                if (mass.sample(x, y) < 0.5f) {
                    ++x;
                    continue;
                }
                int e = x;
                while (e < w && mass.sample(e, y) >= 0.5f)
                    ++e;
                if (e - x > S * 1.2 && rng() < 0.7f) {
                    const double yy = y + rng.range(-0.2f, 0.2f) * row;
                    const QColor c = colorOf(deep[0] * 0.5f + r.sample(0.5 * (x + e), yy) * 0.5f + rng.range(-0.03f, 0.05f),
                                             deep[1] * 0.5f + g.sample(0.5 * (x + e), yy) * 0.5f + rng.range(-0.03f, 0.05f),
                                             deep[2] * 0.5f + b.sample(0.5 * (x + e), yy) * 0.5f + rng.range(-0.03f, 0.05f), 0.8f);
                    QPolygonF pts;
                    pts << QPointF(x + S * 0.2, yy) << QPointF(0.5 * (x + e), yy + rng.range(-0.1f, 0.1f) * row) << QPointF(e - S * 0.2, yy);
                    brush(pts, c, row * rng.range(0.7f, 1.0f), 0.25);
                }
                x = e + 1;
            }
        }
    }
    // 4c. das Leuchtende: dicke Tupfer, im Wasser darunter eine Kolonne kurzer Striche, die sich auflöst
    {
        Field glow(w, h);
        for (std::size_t i = 0; i < glow.v.size(); ++i) {
            const float mx = std::max({r.v[i], g.v[i], b.v[i]}), mn = std::min({r.v[i], g.v[i], b.v[i]});
            glow.v[i] = (mx - mn) * mx * mx * (mx > 0.8f ? 1.f : 0.3f);
        }
        glow = blurred(glow, std::max(1.0, S * 0.35));
        std::vector<float> sorted = glow.v;
        auto it = sorted.begin() + std::ptrdiff_t(0.996 * double(sorted.size() - 1));
        std::nth_element(sorted.begin(), it, sorted.end());
        const float cut = std::max(0.3f, *it);
        const double cell = S * 0.6;
        // Zellen über der Schwelle zu Quellen zusammenfassen
        struct Source {
            double sx = 0, sy = 0, weight = 0, x0 = 1e9, x1 = -1e9, y0 = 1e9, y1 = -1e9;
        };
        std::vector<Source> sources;
        for (double y = cell / 2; y < h; y += cell)
            for (double x = cell / 2; x < w; x += cell) {
                const float gl = glow.sample(x, y);
                if (gl < cut)
                    continue;
                Source* near = nullptr;
                for (Source& sc : sources)
                    if (x > sc.x0 - S * 2 && x < sc.x1 + S * 2 && y > sc.y0 - S * 2 && y < sc.y1 + S * 2)
                        near = &sc;
                if (!near) {
                    sources.push_back({});
                    near = &sources.back();
                }
                near->sx += x * gl;
                near->sy += y * gl;
                near->weight += gl;
                near->x0 = std::min(near->x0, x);
                near->x1 = std::max(near->x1, x);
                near->y0 = std::min(near->y0, y);
                near->y1 = std::max(near->y1, y);
            }
        // nur kompakte Lichter (eine Sonne, eine Laterne), keine grossen farbigen Flächen
        const Field around = blurred(lum0, std::max(2.0, S * 3.0));
        std::erase_if(sources, [&](const Source& sc) {
            const double cx = sc.sx / sc.weight, cy = sc.sy / sc.weight;
            // eine Lichtquelle leuchtet heller als der Nebel um sie herum und ist klein; sie steht am Himmel oder in der
            // Ferne und hebt sich von ihrer Umgebung ab (Video 60: ein sonnenbeschienener oranger Balkon vorne wurde zur Sonne)
            const bool skyOrFar = sky.sample(cx, cy) > 0.5f || (N.sample(cx, cy) < 0.3f && sky.sample(cx, cy) > 0.2f);
            return sc.x1 - sc.x0 > S * 4 || sc.y1 - sc.y0 > S * 4 || lum0.sample(cx, cy) < fogL + 0.15f || !skyOrFar
                   || lum0.sample(cx, cy) < around.sample(cx, cy) + 0.1f
                   || sc.weight < cut * 8.0; // ein einzelnes Pünktchen ist keine Lichtquelle
        });
        std::sort(sources.begin(), sources.end(), [](const Source& a, const Source& b2) { return a.weight > b2.weight; });
        if (sources.size() > 3)
            sources.resize(3);
        for (const Source& sc : sources) {
            const double x = sc.sx / sc.weight, y = sc.sy / sc.weight;
            const double size = std::max(cell * 0.9, std::max(sc.x1 - sc.x0, sc.y1 - sc.y0) + cell * 0.6);
            const QColor src0 = colorOf(r.sample(x, y), g.sample(x, y), b.sample(x, y), 0.95f);
            float hh, ss, vv;
            src0.getHsvF(&hh, &ss, &vv);
            const QColor c = QColor::fromHsvF(std::max(0.f, hh), std::min(1.f, ss * 1.15f), std::min(1.f, vv * 1.05f), 0.96f);
            // ein runder Tupfer mit einer Drehung in der dicken Farbe
            QPolygonF dab;
            const double a = rng.range(0.f, 6.28f);
            for (int k = 0; k <= 7; ++k)
                dab << QPointF(x, y) + QPointF(std::cos(a + k * 0.9), std::sin(a + k * 0.9)) * size * 0.22 * (1.0 - k * 0.06);
            brush(dab, c, size * 0.6, 0.3);
            // Spiegelung: Kolonne kurzer Striche im Wasser darunter, löst sich nach unten auf
            double y0 = y + size;
            while (y0 < h && calm.sample(x, y0) < 0.5f)
                y0 += cell;
            if (y0 >= h)
                continue;
            const int count = int((h - y0) / (S * 0.5) * 0.7);
            for (int k = 0; k < count; ++k) {
                const double yy = y0 + k * S * 0.5 + rng.range(-0.2f, 0.2f) * S * 0.25;
                const double spread = size * 0.5 + S * 0.05 * k;
                const double xx = x + rng.range(-1.f, 1.f) * spread;
                const double len = S * rng.range(0.9f, 2.0f) * (1.0 - std::min(0.6, k * 0.025));
                if (rng() < 0.12 + k * 0.025)
                    continue;
                QPolygonF dash;
                dash << QPointF(xx - len / 2, yy) << QPointF(xx, yy + rng.range(-0.08f, 0.08f) * S) << QPointF(xx + len / 2, yy);
                QColor dc = c;
                dc.setAlphaF(float(std::max(0.35, 0.92 - k * 0.02)));
                brush(dash, dc, S * rng.range(0.22f, 0.34f), 0.6);
            }
        }
    }
    busy::report(0.86);
    // 4d. Wellen: einzelne, waagrechte Kommas mit viel Abstand, dunkler und kühler als das Wasser (vorne mehr)
    {
        const std::array<float, 3> cool = palette[std::size_t(palette.size() / 2)];
        for (double gy = S * 0.6; gy < h; gy += S * 0.95)
            for (double gx = S; gx < w; gx += S * 1.9) {
                const double x = gx + rng.range(-0.7f, 0.7f) * S * 1.9, y = gy + rng.range(-0.3f, 0.3f) * S * 0.9;
                const float c = calm.sample(x, y);
                const float near = N.sample(x, y);
                if (rng() > c * (0.35f + 0.45f * near))
                    continue;
                const float cr = gr.sample(x, y), cg = gg.sample(x, y), cb = gbf.sample(x, y);
                const bool lighter = rng() < 0.2f;
                const float k = lighter ? -0.25f : 0.35f + 0.25f * near;
                const QColor col = colorOf(cr + ((lighter ? fogR : (deep[0] + cool[0]) * 0.5f) - cr) * std::abs(k),
                                           cg + ((lighter ? fogG : (deep[1] + cool[1]) * 0.5f) - cg) * std::abs(k),
                                           cb + ((lighter ? fogB : (deep[2] + cool[2]) * 0.5f) - cb) * std::abs(k), 0.85f);
                const double len = S * rng.range(0.9f, 2.1f) * lengthK * (0.7 + 0.6 * near);
                QPolygonF pts;
                pts << QPointF(x - len / 2, y + rng.range(-0.1f, 0.1f) * S) << QPointF(x, y) << QPointF(x + len / 2, y + rng.range(-0.15f, 0.05f) * S);
                brush(pts, col, S * rng.range(0.22f, 0.38f) * (0.7 + 0.5 * near), 0.65);
            }
    }
    p.end();
    busy::report(0.95);
    // Leinwandgewebe über allem leicht sichtbar (die Farbe ist dünn)
    QImage out = canvas.convertToFormat(QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        const auto* sl = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const float wv = 1.f + weaveAt(x, y) * float(0.25 + 0.5 * groundK);
            o[x] = qRgba64(quint16(std::clamp(o[x].red() * wv, 0.f, 65535.f)), quint16(std::clamp(o[x].green() * wv, 0.f, 65535.f)),
                           quint16(std::clamp(o[x].blue() * wv, 0.f, 65535.f)), sl[x].alpha());
        }
    }
    return out;
}

} // namespace

QImage impressionismStrokes(const QImage& in, const ImpressionismSettings& st, quint32 seed)
{
    if (int(st.style) == 1) { // Monet: eigene Malweise nach «Impression, soleil levant»
        const QImage src = in.convertToFormat(QImage::Format_RGBA64);
        QImage painted = monetImpression(src, st, seed);
        // Stiltransfer (ROKA 01.12.): mein Verfahren entscheidet, was ausgeführt und was angedeutet wird; das Netz malt
        // es mit der Malstruktur von Monets Bild (Pinselspuren, Leinwand, Übergänge)
        const float texture = float(std::clamp(st.paintTexture / 100.0, 0.0, 1.0));
        if (texture > 0.01f && matting::styleTransferReady()) {
            static const QImage monet = [] {
                resourcepacks::ensure(QStringLiteral("data/styles.rcc"));
                return QImage(QStringLiteral(":/styles/monet-impression-soleil-levant.jpg"));
            }();
            busy::report(0.96);
            const QImage styled = matting::styleTransfer(painted, monet, 0.75, std::min(1280, std::max(painted.width(), painted.height())));
            if (!styled.isNull()) {
                const Seen seen = seenOf(src);
                const float colors = float(std::clamp(st.styleColors / 100.0, 0.0, 1.0));
                const int w = painted.width(), h = painted.height();
                for (int y = 0; y < h; ++y) {
                    auto* o = reinterpret_cast<QRgba64*>(painted.scanLine(y));
                    const auto* q = reinterpret_cast<const QRgb*>(styled.constScanLine(y));
                    for (int x = 0; x < w; ++x) {
                        const float pr = o[x].red() / 65535.f, pg = o[x].green() / 65535.f, pb = o[x].blue() / 65535.f;
                        const float sr = qRed(q[x]) / 255.f, sg = qGreen(q[x]) / 255.f, sb = qBlue(q[x]) / 255.f;
                        // Farben des Fotos: Helligkeit und Struktur aus dem Stiltransfer, Farbe (Cb, Cr) aus meinem Bild
                        const float sy = 0.299f * sr + 0.587f * sg + 0.114f * sb;
                        const float py = 0.299f * pr + 0.587f * pg + 0.114f * pb;
                        float cr = pr + (sy - py), cg = pg + (sy - py), cb = pb + (sy - py);
                        cr += (sr - cr) * colors;
                        cg += (sg - cg) * colors;
                        cb += (sb - cb) * colors;
                        // Ferne und Nebensachen ganz Malerei, beim Wesentlichen etwas zurückhaltender (bleibt lesbar)
                        const float imp = (seen.importance.v[std::size_t(y) * w + x] - 0.35f) / 0.65f;
                        const float k = std::min(1.f, texture * 1.25f) * (1.f - 0.2f * imp);
                        auto mix = [k](float a, float b) { return quint16(std::lround(std::clamp(a + (b - a) * k, 0.f, 1.f) * 65535.f)); };
                        o[x] = qRgba64(mix(pr, cr), mix(pg, cg), mix(pb, cb), o[x].alpha());
                    }
                }
            }
        }
        return painted;
    }
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    auto unit = [](double v) { return std::clamp(v / 100.0, 0.0, 1.0); };
    const PainterStyle style = painterStyle(int(st.style));
    const double S = std::clamp(st.strokeSize, 2.0, 120.0);
    const float colo = float(unit(st.coloration));
    const float bright = float(std::clamp(st.brightness, -100.0, 100.0) / 100.0);
    const float loose = float(std::clamp(unit(st.looseness) + style.haze * 0.5, 0.0, 1.0));
    const double lengthK = style.length * (0.4 + 1.2 * unit(st.strokeLength)); // Vorgabe 50 = Stil
    const double shadowK = style.shadowBlue * 2.0 * unit(st.coloredShadows);    // Vorgabe 50 = Stil
    const double groundK = std::clamp(style.ground + unit(st.canvas), 0.0, 1.0);
    const double outlineK = std::clamp(style.outline + unit(st.outlines), 0.0, 1.5);
    const double u = std::hypot(w, h) / 1800.0;
    busy::report(0.02);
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
    // Farbklang des Malers: Sättigung und Wärme
    if (style.saturation != 1.0 || style.warmth != 0.0) {
        const float sat = float(style.saturation), warm = float(style.warmth) * 0.06f;
        for (std::size_t i = 0; i < r.v.size(); ++i) {
            const float l = 0.299f * r.v[i] + 0.587f * g.v[i] + 0.114f * b.v[i];
            r.v[i] = std::clamp(l + (r.v[i] - l) * sat + warm, 0.f, 1.f);
            g.v[i] = std::clamp(l + (g.v[i] - l) * sat + warm * 0.3f, 0.f, 1.f);
            b.v[i] = std::clamp(l + (b.v[i] - l) * sat - warm, 0.f, 1.f);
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
        const float pull = 0.2f * loose + 0.15f * float(style.haze);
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
        const float k = float(groundK * 0.85); // helle Grundierung (Leinwand) statt Untermalung
        for (int y = 0; y < h; ++y) {
            auto* line = reinterpret_cast<QRgb*>(canvas.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const std::size_t i = std::size_t(y) * w + x;
                line[x] = qRgb(int((rb.v[i] * (1 - k) + 0.95f * k) * 255), int((gb.v[i] * (1 - k) + 0.93f * k) * 255),
                               int((bb.v[i] * (1 - k) + 0.88f * k) * 255));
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
    const double handAngle = style.randomHand ? qDegreesToRadians(-8.0 + 16.0 * Rng(seed + 99)())
                                              : qDegreesToRadians(style.hand - 4.0 + 8.0 * Rng(seed + 99)());
    QPainter p(&canvas);
    p.setRenderHint(QPainter::Antialiasing);
    for (int layer = 0; layer < layers; ++layer) {
        busy::report(0.06 + 0.8 * layer / double(layers));
        // Punkte (Seurat): einzeln sichtbare Tupfer etwa in Strichgrösse, nicht feiner als ein Drittel davon
        const double R = style.dots ? std::max(S * 0.34, radii[layer] * 0.6) : radii[layer] * style.width;
        const double refBlur = radii[layer] * (0.45 + 0.25 * loose);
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
        // Punkte dichter setzen (die Grundierung scheint trotzdem zwischen den Punkten durch)
        const double grid = std::max(2.0, style.dots ? R * 1.25 : R);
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
                if (layer == 0 && groundK > 0.01 && rng() < float(groundK * 0.5)) // Leinwand sichtbar lassen
                    continue;
                // gebogener Strich entlang der Formen, bis die Farbe nicht mehr passt
                const std::array<float, 3> col = refAt(best.x(), best.y());
                QPolygonF pts;
                pts << best;
                QPointF q = best, dir;
                // locker: kurze Tupfer; Strichlänge nach Stil und Regler; Punkte ohne Zug
                const int maxSteps = style.dots ? 0 : std::max(1, int(std::lround(((layer == 0 ? 4 : 5) - 2 * loose) * lengthK)));
                const double strokeHand = style.crossed ? handAngle + qDegreesToRadians(rng() < 0.5f ? -50.0 : 50.0) : handAngle;
                const QPointF hand(std::cos(strokeHand), std::sin(strokeHand));
                for (int k = 0; k < maxSteps; ++k) {
                    QPointF t(flow.tx.sample(q.x(), q.y()), flow.ty.sample(q.x(), q.y()));
                    // locker: die Hand zieht gleichgerichtete Züge statt jeder Form zu folgen
                    const double sway = std::clamp(0.75 * loose * (1.0 - std::min(1.0, double(flow.strength.sample(q.x(), q.y())) * 1.5)) +
                                                       (1.0 - style.follow), 0.0, 1.0);
                    if (QPointF::dotProduct(t, hand) < 0)
                        t = -t;
                    t = t * (1.0 - sway) + hand * sway;
                    if (k == 0)
                        dir = rng() < 0.5f ? t : -t;
                    if (QPointF::dotProduct(t, dir) < 0)
                        t = -t;
                    dir = dir * 0.4 + t * 0.6;
                    if (style.curl > 0) { // Schwung: der Zug dreht sich ein wenig weiter
                        const double a = style.curl * 0.25 * (k + 1);
                        dir = QPointF(dir.x() * std::cos(a) - dir.y() * std::sin(a), dir.x() * std::sin(a) + dir.y() * std::cos(a));
                    }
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
                    pts << best + (style.dots ? QPointF(R * 0.05, 0) : dir * R * 0.6);
                // gebrochene Farbe: Ton und Helligkeit je Tupfer etwas anders
                QColor c = QColor::fromRgbF(std::clamp(col[0], 0.f, 1.f), std::clamp(col[1], 0.f, 1.f), std::clamp(col[2], 0.f, 1.f));
                float hh, ss, vv;
                c.getHsvF(&hh, &ss, &vv);
                hh = hh < 0 ? 0 : std::fmod(hh + rng.range(-0.035f, 0.035f) * (0.4f + colo) * float(style.hueJitter) + 1.f, 1.f);
                ss = std::clamp(ss * (1.f + 0.35f * colo) + rng.range(-0.05f, 0.05f), 0.f, 1.f);
                if (shadowK > 0.01 && vv < 0.55f) {
                    // farbige Schatten: Richtung Blau-Violett statt Grau
                    const float k = std::min(1.f, float(shadowK) * (0.55f - vv) * 2.5f);
                    float d = 0.69f - hh;
                    if (d > 0.5f)
                        d -= 1.f;
                    if (d < -0.5f)
                        d += 1.f;
                    hh = std::fmod(hh + d * k * 0.5f + 1.f, 1.f);
                    ss = std::clamp(ss + 0.15f * k, 0.f, 1.f);
                }
                vv = std::clamp(vv * (1.f + bright * 0.5f) + rng.range(-0.06f, 0.06f) * (0.5f + colo) + bright * 0.08f, 0.f, 1.f);
                brushes.push_back({pts, QColor::fromHsvF(hh, ss, vv), R * rng.range(0.85f, 1.15f)});
            }
        for (std::size_t i = brushes.size(); i > 1; --i)
            std::swap(brushes[i - 1], brushes[std::size_t(rng() * float(i)) % i]);
        // Strich: Grundzug und Borstenspuren mit leicht anderer Farbe
        for (const Brush& br : brushes) {
            const QPainterPath path = smoothPath(br.pts);
            QColor base = br.color;
            base.setAlphaF(float(style.alpha));
            p.setPen(QPen(base, br.width * 0.85, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawPath(path);
            const int bristles = style.bristle <= 0.01 ? 0 : std::clamp(int(br.width / 3), 2, 6);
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
                                      std::clamp(float(bc.blueF()) + lift, 0.f, 1.f),
                                      std::clamp(rng.range(0.45f, 0.8f) * float(std::min(1.25, style.bristle)), 0.f, 1.f));
                p.setPen(QPen(bc, std::max(0.8, br.width / bristles * 0.9), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                p.drawPath(smoothPath(shifted));
            }
        }
    }
    p.end();
    busy::report(0.88);
    // Konturen (Van Gogh, Cézanne): dunkle Pinsellinien um die Formen
    Field contour;
    if (outlineK > 0.01) {
        const Field gray = grayOf(src);
        contour = handLines(src, gray, 0.25, outlineK, 0.7, u, std::max(9, int(w / 36.0)), 0.88, 0.97);
        widenLines(contour, std::max(0.6, S * 0.06));
    }
    // Transparenz des Originals übernehmen
    QImage out = canvas.convertToFormat(QImage::Format_RGBA64);
    if (!contour.v.empty()) {
        const float cr = style.outlineColor.redF(), cg = style.outlineColor.greenF(), cb = style.outlineColor.blueF();
        for (int y = 0; y < h; ++y) {
            auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
            for (int x = 0; x < w; ++x) {
                const float L = contour.v[std::size_t(y) * w + x];
                auto mix = [L](quint16 v, float c) { return quint16(std::lround((v / 65535.f * L + c * (1 - L)) * 65535)); };
                o[x] = qRgba64(mix(o[x].red(), cr), mix(o[x].green(), cg), mix(o[x].blue(), cb), o[x].alpha());
            }
        }
    }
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
    WatercolorSettings s;
    s.brushSize = brushSize;
    s.granulation = granulation;
    s.water = water;
    s.brightness = brightness;
    s.looseness = looseness;
    s.underdrawing = 0; // wie vor den neuen Reglern
    return watercolorStrokes(in, s, seed);
}

QImage watercolorStrokes(const QImage& in, const WatercolorSettings& st, quint32 seed)
{
    const QImage src = in.convertToFormat(QImage::Format_RGBA64);
    const int w = src.width(), h = src.height();
    if (w < 4 || h < 4)
        return src;
    auto unit = [](double v) { return std::clamp(v / 100.0, 0.0, 1.0); };
    const double S = 4.0 + std::clamp(st.brushSize, 1.0, 50.0) * 2.5;
    const float gran = float(unit(st.granulation));
    const float wet = float(unit(st.water));
    const float bright = float(std::clamp(st.brightness, -100.0, 100.0) / 100.0);
    const float loose = float(unit(st.looseness));
    const double detail = unit(st.details);
    const float vivid = float(0.4 + 1.2 * unit(st.saturation)); // Vorgabe 50 = Farben wie im Foto
    const double u = std::hypot(w, h) / 1800.0;
    busy::report(0.02);
    // Wie ein Aquarellist zusammenfassen: wenig Details = ruhige Farbflächen statt Laub und Kleinkram
    const QImage plain = simplified(src, 0.9 * (1.0 - detail), u);
    busy::report(0.1);
    Field r(w, h), g(w, h), b(w, h);
    for (int y = 0; y < h; ++y) {
        const auto* line = reinterpret_cast<const QRgba64*>(plain.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const float a = line[x].alpha() / 65535.f;
            const std::size_t i = std::size_t(y) * w + x;
            // Aquarell ist heller als das Foto: Lasuren lassen Papier durchscheinen
            auto lift = [&](float v) { return std::clamp((v * a + (1 - a)) * (1.f - 0.12f) + 0.12f + bright * 0.25f, 0.f, 1.f); };
            float cr0 = line[x].red() / 65535.f, cg0 = line[x].green() / 65535.f, cb0 = line[x].blue() / 65535.f;
            const float l0 = 0.299f * cr0 + 0.587f * cg0 + 0.114f * cb0;
            cr0 = l0 + (cr0 - l0) * vivid;
            cg0 = l0 + (cg0 - l0) * vivid;
            cb0 = l0 + (cb0 - l0) * vivid;
            r.v[i] = lift(cr0);
            g.v[i] = lift(cg0);
            b.v[i] = lift(cb0);
        }
    }
    // Lichter aussparen: wo das Bild sehr hell ist, bleibt das Papier weiss (wird nie lasiert)
    Field keep(w, h, 0.f);
    if (const double lights = unit(st.lights); lights > 0.01) {
        const Field bright0 = blurred(grayOf(plain), std::max(1.0, 2.0 * u));
        const float from = float(0.98 - 0.4 * lights);
        for (std::size_t i = 0; i < keep.v.size(); ++i)
            keep.v[i] = std::clamp((bright0.v[i] - from) / 0.07f, 0.f, 1.f);
        for (std::size_t i = 0; i < keep.v.size(); ++i) {
            r.v[i] += (1.f - r.v[i]) * keep.v[i];
            g.v[i] += (1.f - g.v[i]) * keep.v[i];
            b.v[i] += (1.f - b.v[i]) * keep.v[i];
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
        busy::report(0.12 + 0.68 * layer / double(layers));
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
    busy::report(0.82);
    // Vorzeichnung: leichte Bleistiftlinien, die durch die Lasuren scheinen
    Field pencil(w, h, 1.f);
    if (const double under = unit(st.underdrawing); under > 0.01)
        pencil = handLines(plain, grayOf(plain), detail, 0.25 + 0.6 * under, 0.75, u, std::max(7, int(w / 45.0)), 0.82, 0.95);
    // Offener Rand: das Aquarell läuft zum Papierrand hin aus (Vignette)
    Field open(w, h, 0.f);
    openEdges(open, unit(st.openEdge), seed + 9);
    QImage out(w, h, QImage::Format_RGBA64);
    for (int y = 0; y < h; ++y) {
        auto* o = reinterpret_cast<QRgba64*>(out.scanLine(y));
        const auto* sl = reinterpret_cast<const QRgba64*>(src.constScanLine(y));
        for (int x = 0; x < w; ++x) {
            const std::size_t i = std::size_t(y) * w + x;
            // Papier mit leichter Struktur
            const float paper = 1.f - gran * 0.05f * noise(x * 0.3f, y * 0.3f, seed + 41);
            const float fade = std::max(open.v[i], keep.v[i] * 0.9f); // 1 = nur Papier (offener Rand, ausgesparte Lichter)
            const float graphite = 0.4f + 0.6f * pencil.v[i]; // Bleistift dunkelt grau ab
            auto ch = [&](float v) {
                v = v + (1.f - v) * fade;
                return quint16(std::lround(std::clamp(v * paper * graphite, 0.f, 1.f) * 65535));
            };
            o[x] = qRgba64(ch(cr.v[i]), ch(cg.v[i]), ch(cb.v[i]), sl[x].alpha());
        }
    }
    busy::report(0.98);
    return out;
}

} // namespace vek::filters
