#include "Fire3D.h"

#include <QCryptographicHash>
#include <QImage>
#include <QJsonDocument>
#include <QMutex>
#include <QPainter>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <thread>

namespace vek::d3 {

namespace {

struct V3 {
    float x = 0, y = 0, z = 0;
    V3 operator+(const V3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    V3 operator-(const V3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    V3 operator*(float s) const { return {x * s, y * s, z * s}; }
};

V3 v3(const Vec3& v) { return {float(v.x), float(v.y), float(v.z)}; }

// Zufall je Partikel: unabhängig von der Reihenfolge der Fäden, also gleiches Ergebnis bei jedem Rechnen
struct Rng {
    std::uint64_t s;
    explicit Rng(std::uint64_t seed) : s(seed * 0x9E3779B97F4A7C15ull + 0x632BE59BD9B4E019ull) {}
    float next()
    {
        std::uint64_t z = (s += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        z ^= z >> 31;
        return float(z >> 40) / float(1u << 24);
    }
};

float hash3(int x, int y, int z, std::uint32_t seed)
{
    std::uint32_t h = std::uint32_t(x) * 374761393u + std::uint32_t(y) * 668265263u + std::uint32_t(z) * 2147483647u + seed * 144665u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return float(h & 0xFFFFFF) / float(0xFFFFFF);
}

float valueNoise(const V3& p, std::uint32_t seed)
{
    const float fx = std::floor(p.x), fy = std::floor(p.y), fz = std::floor(p.z);
    const int x = int(fx), y = int(fy), z = int(fz);
    auto fade = [](float t) { return t * t * (3.0f - 2.0f * t); };
    const float tx = fade(p.x - fx), ty = fade(p.y - fy), tz = fade(p.z - fz);
    auto lerp = [](float a, float b, float t) { return a + (b - a) * t; };
    const float c00 = lerp(hash3(x, y, z, seed), hash3(x + 1, y, z, seed), tx);
    const float c10 = lerp(hash3(x, y + 1, z, seed), hash3(x + 1, y + 1, z, seed), tx);
    const float c01 = lerp(hash3(x, y, z + 1, seed), hash3(x + 1, y, z + 1, seed), tx);
    const float c11 = lerp(hash3(x, y + 1, z + 1, seed), hash3(x + 1, y + 1, z + 1, seed), tx);
    return lerp(lerp(c00, c10, ty), lerp(c01, c11, ty), tz);
}

// -1 .. 1
float fbm(const V3& p, std::uint32_t seed)
{
    const float n = valueNoise(p, seed) * 0.6f + valueNoise(p * 2.03f, seed + 17u) * 0.3f + valueNoise(p * 4.07f, seed + 31u) * 0.1f;
    return n * 2.0f - 1.0f;
}

float smoothstep(float a, float b, float x)
{
    const float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

struct Grid {
    V3 min;
    float cell = 1.0f;
    int nx = 1, ny = 1, nz = 1;
    size_t count() const { return size_t(nx) * ny * nz; }
};

// Wert w trilinear auf vier Kanäle (Dichte, Wärme, Blau, Rauch) verteilen
void deposit(const Grid& g, std::vector<float>& acc, const V3& p, float dens, float heat, float blue, float smoke)
{
    const float gx = (p.x - g.min.x) / g.cell - 0.5f, gy = (p.y - g.min.y) / g.cell - 0.5f, gz = (p.z - g.min.z) / g.cell - 0.5f;
    const int x0 = int(std::floor(gx)), y0 = int(std::floor(gy)), z0 = int(std::floor(gz));
    const float tx = gx - float(x0), ty = gy - float(y0), tz = gz - float(z0);
    for (int k = 0; k < 8; ++k) {
        const int x = x0 + (k & 1), y = y0 + ((k >> 1) & 1), z = z0 + ((k >> 2) & 1);
        if (x < 0 || y < 0 || z < 0 || x >= g.nx || y >= g.ny || z >= g.nz)
            continue;
        const float w = ((k & 1) ? tx : 1.0f - tx) * (((k >> 1) & 1) ? ty : 1.0f - ty) * (((k >> 2) & 1) ? tz : 1.0f - tz);
        float* a = acc.data() + ((size_t(z) * g.ny + y) * g.nx + x) * 4;
        a[0] += w * dens;
        a[1] += w * heat;
        a[2] += w * blue;
        a[3] += w * smoke;
    }
}

// Weichzeichnen 1-2-1 in allen drei Richtungen (gegen das Korn einzelner Bahnen), alle vier Kanäle
void blur(const Grid& g, std::vector<float>& a)
{
    std::vector<float> tmp(a.size());
    const int dims[3] = {g.nx, g.ny, g.nz};
    const size_t strides[3] = {4, size_t(g.nx) * 4, size_t(g.nx) * g.ny * 4};
    for (int axis = 0; axis < 3; ++axis) {
        const int n = dims[axis];
        const size_t st = strides[axis];
        for (size_t i = 0; i < g.count(); ++i) {
            size_t idx = i;
            const int x = int(idx % g.nx);
            idx /= g.nx;
            const int y = int(idx % g.ny);
            const int z = int(idx / g.ny);
            const int c = axis == 0 ? x : axis == 1 ? y : z;
            const size_t at = i * 4;
            for (int ch = 0; ch < 4; ++ch) {
                float s = 2.0f * a[at + ch];
                float w = 2.0f;
                if (c > 0)
                    s += a[at - st + ch], w += 1.0f;
                if (c + 1 < n)
                    s += a[at + st + ch], w += 1.0f;
                tmp[at + ch] = s / w;
            }
        }
        a.swap(tmp);
    }
}

// Startpunkte an der Quelle (Körperkoordinaten)
struct Emitter {
    bool disc = true;
    double radius = 3.0;
    double halfDepth = 0.0;
    QRectF bounds;
    double res = 1.0;       // Bildpunkte je mm der Maske
    std::vector<QPoint> top; // Oberkanten der Fläche (Bildpunkte)
    double edgeLength = 0.0; // mm
};

Emitter makeEmitter(const Body& body)
{
    Emitter e;
    if (!fireFromProfile(body)) {
        e.radius = std::max(body.geometry.fire.width, 0.05) / 2.0;
        return e;
    }
    e.disc = false;
    e.halfDepth = std::max(body.geometry.depth, 0.01) / 2.0;
    QPainterPath all;
    for (const Part& p : body.parts)
        all.addPath(p.profile);
    all.setFillRule(Qt::WindingFill);
    e.bounds = all.boundingRect();
    e.res = std::min(10.0, 1400.0 / std::max({e.bounds.width(), e.bounds.height(), 1.0}));
    const QSize size(std::max(1, int(std::ceil(e.bounds.width() * e.res)) + 2), std::max(1, int(std::ceil(e.bounds.height() * e.res)) + 2));
    QImage mask(size, QImage::Format_Grayscale8);
    mask.fill(0);
    {
        QPainter p(&mask);
        p.translate(1.0, 1.0);
        p.scale(e.res, e.res);
        p.translate(-e.bounds.topLeft());
        p.fillPath(all, Qt::white);
    }
    // Oberkanten: innen, darüber aussen. Dort setzen die Flammen an (aus dem Inneren sähe man sie nicht)
    for (int y = 1; y < mask.height(); ++y) {
        const uchar* line = mask.constScanLine(y);
        const uchar* above = mask.constScanLine(y - 1);
        for (int x = 0; x < mask.width(); ++x)
            if (line[x] > 127 && above[x] <= 127)
                e.top.push_back(QPoint(x, y));
    }
    e.edgeLength = double(e.top.size()) / e.res;
    return e;
}

Vec3 startPoint(const Emitter& e, Rng& rng)
{
    if (e.disc) {
        const double r = e.radius * std::sqrt(rng.next());
        const double a = rng.next() * 2.0 * M_PI;
        return {r * std::cos(a), 0.0, r * std::sin(a)};
    }
    if (e.top.empty())
        return {e.bounds.center().x(), e.bounds.top(), 0.0};
    const QPoint px = e.top[std::min(e.top.size() - 1, size_t(rng.next() * float(e.top.size())))];
    const double x = e.bounds.left() + (px.x() - 1 + rng.next()) / e.res;
    const double y = e.bounds.top() + (px.y() - 1 + rng.next() * 0.5) / e.res;
    return {x, y, (rng.next() * 2.0 - 1.0) * e.halfDepth * 0.5};
}

std::shared_ptr<FireVolume> simulate(const Body& body, const BodyFrame& frame, int quality, const QByteArray& key)
{
    const FireParams& fp = body.geometry.fire;
    auto out = std::make_shared<FireVolume>();
    out->key = key;
    Vec3 lo, hi;
    fireBounds(body, frame, &lo, &hi);
    out->min = lo;
    out->max = hi;
    const double H = std::max(fp.height, 0.1);
    const Vec3 ext = hi - lo;
    // Auflösung: genug Zellen über die Flammenhöhe, höchstens ~2,5 Mio. Zellen
    const double cells = quality <= 0 ? 56.0 : quality == 1 ? 84.0 : 128.0;
    double cell = std::min(std::max({ext.x, ext.y, ext.z}) / cells, H / (cells * 0.45));
    cell = std::max(cell, 0.02);
    const double total = (ext.x / cell) * (ext.y / cell) * (ext.z / cell);
    if (total > 2.5e6)
        cell *= std::cbrt(total / 2.5e6);
    Grid g;
    g.min = v3(lo);
    g.cell = float(cell);
    g.nx = std::max(2, int(std::ceil(ext.x / cell)));
    g.ny = std::max(2, int(std::ceil(ext.y / cell)));
    g.nz = std::max(2, int(std::ceil(ext.z / cell)));
    out->cell = cell;
    out->nx = g.nx, out->ny = g.ny, out->nz = g.nz;
    out->max = lo + Vec3{g.nx * cell, g.ny * cell, g.nz * cell};

    const Emitter em = makeEmitter(body);
    const double turb = std::clamp(fp.turbulence, 0.0, 100.0) / 100.0;
    const double smoke = std::clamp(fp.smoke, 0.0, 100.0) / 100.0;
    const double T0 = std::clamp(fp.temperature, 800.0, 12000.0);
    const int base = quality <= 0 ? 9000 : quality == 1 ? 24000 : 50000;
    const double sizeFactor = em.disc ? 1.0 : std::clamp(em.edgeLength / 25.0, 1.0, 10.0);
    const int count = int(base * sizeFactor);
    const V3 center = v3(frame.toWorld({0.0, 0.0, 0.0}));
    const float noiseScale = float(1.0 / (H * 0.3));
    const std::uint32_t nseed = std::uint32_t(fp.seed) * 7919u + 13u;
    const float ds = float(std::min(cell * 0.8, H / 30.0));

    const int chunks = 4;
    std::vector<std::vector<float>> acc(chunks, std::vector<float>(g.count() * 4, 0.0f));
    auto run = [&](int c) {
        std::vector<float>& a = acc[c];
        for (int i = c; i < count; i += chunks) {
            Rng rng(std::uint64_t(fp.seed) * 1000003ull + std::uint64_t(i));
            const Vec3 local = startPoint(em, rng);
            V3 p = v3(frame.toWorld(local));
            const V3 p0 = p;
            V3 pullTo = center;
            float hot = 0.9f + 0.2f * rng.next();
            float life = float(H * (0.45 + 0.55 * std::sqrt(rng.next())));
            float rim = 0.0f;
            if (!em.disc) {
                // Kante in Zungen teilen (Abstand ~0,3 × Flammenhöhe, Lage und Höhe je Zunge zufällig): jede Zunge
                // läuft wie eine Kerzenflamme spitz zu, statt dass über jedem Buchstaben ein gerader Block steht
                const double spacing = H * 0.3;
                const int j = int(std::floor(local.x / spacing));
                const double cx = (j + 0.5 + (hash3(j, 7, 3, nseed) - 0.5) * 0.5) * spacing;
                pullTo = v3(frame.toWorld({cx, local.y, 0.0}));
                life *= 0.55f + 0.7f * hash3(j, 11, 5, nseed);
                rim = float(std::min(1.0, std::abs(local.x - cx) / (spacing * 0.6)));
                hot *= 1.0f - 0.15f * rim;
            } else {
                // vom Rand her kürzer und kühler: die Flamme läuft spitz zu, aussen orange, innen gelb-weiss
                rim = float(std::hypot(local.x, local.z) / std::max(em.radius, 1e-6));
                life *= 1.0f - 0.35f * rim * rim;
                hot *= 1.0f - 0.22f * rim;
            }
            const float smokeLife = smoke > 0.0 ? float(H * (0.8 + 1.4 * rng.next()) * (0.4 + smoke)) : 0.0f;
            const V3 jitter{rng.next() * 0.3f, rng.next() * 0.3f, rng.next() * 0.3f};
            for (float s = 0.0f; s < life + smokeLife; s += ds) {
                const float age = s / life;
                const V3 q = p * noiseScale + jitter;
                const V3 n{fbm(q, nseed), fbm(q + V3{31.7f, 5.3f, 11.1f}, nseed + 101u), fbm(q + V3{7.1f, 23.9f, 41.3f}, nseed + 211u)};
                const bool fire = age <= 1.0f;
                float strength = float(turb) * (0.25f + 1.3f * std::min(age, 2.0f));
                if (!fire)
                    strength *= 1.6f;
                V3 v{n.x * strength, -1.0f + 0.35f * n.y * float(turb), n.z * strength};
                if (fire) {
                    // Tropfenform: jedes Teilchen behält seinen Abstand zur Mitte (Docht bzw. Zunge), erst bauchig,
                    // dann zur Spitze zusammen (alle auf eine Linie gezogen ergäbe einen dünnen Strich)
                    const float a1 = std::min(age, 1.0f);
                    const float bulge = em.disc ? 0.8f : 0.3f;
                    const float shape = (1.0f + bulge * std::sin(float(M_PI) * a1 * 0.9f)) * std::pow(1.0f - a1 * 0.92f, 0.7f);
                    const float k = float(6.0 / H);
                    v.x += (pullTo.x + (p0.x - pullTo.x) * shape - p.x) * k;
                    v.z += (pullTo.z + (p0.z - pullTo.z) * shape - p.z) * k;
                }
                p = p + v * ds;
                if (p.x < g.min.x || p.y < g.min.y || p.z < g.min.z || p.x > float(out->max.x) || p.y > float(out->max.y)
                    || p.z > float(out->max.z))
                    break;
                if (fire) {
                    const float w = smoothstep(0.0f, 0.06f, age) * std::sqrt(std::max(0.0f, 1.0f - age * age));
                    const float T = float(T0) * hot * (1.0f - 0.3f * age * age);
                    const float young = age < 0.12f ? 1.0f - age / 0.12f : 0.0f;
                    deposit(g, a, p, w, w * T, young * 0.3f, 0.0f);
                } else {
                    const float rest = 1.0f - (s - life) / std::max(smokeLife, 1e-3f);
                    deposit(g, a, p, 0.0f, 0.0f, 0.0f, smoothstep(1.0f, 1.12f, age) * rest);
                }
            }
        }
    };
    {
        std::vector<std::thread> threads;
        for (int c = 1; c < chunks; ++c)
            threads.emplace_back(run, c);
        run(0);
        for (std::thread& t : threads)
            t.join();
    }
    std::vector<float>& sum = acc[0];
    for (int c = 1; c < chunks; ++c)
        for (size_t i = 0; i < sum.size(); ++i)
            sum[i] += acc[c][i];
    acc.resize(1);
    blur(g, sum);
    if (quality <= 0)
        blur(g, sum);

    // Bezugswerte: hohes Perzentil statt des einzelnen Höchstwerts (eine Häufung an einer Stelle machte sonst
    // den Rest dunkel)
    auto upper = [&](int ch) {
        std::vector<float> vals;
        for (size_t i = 0; i < g.count(); ++i)
            if (sum[i * 4 + ch] > 0.0f)
                vals.push_back(sum[i * 4 + ch]);
        if (vals.empty())
            return 0.0f;
        const size_t k = std::min(vals.size() - 1, size_t(double(vals.size()) * 0.985));
        std::nth_element(vals.begin(), vals.begin() + k, vals.end());
        return vals[k];
    };
    const float maxD = upper(0), maxS = upper(3);
    // Farbe aus der Temperatur (Tabelle), Helligkeit mit T^4 (Stefan-Boltzmann) relativ zur heissesten Stelle
    constexpr int kLut = 256;
    const double tLo = 800.0, tHi = T0 * 1.2;
    std::vector<Vec3> lut(kLut);
    for (int i = 0; i < kLut; ++i) {
        const double T = tLo + (tHi - tLo) * i / (kLut - 1);
        // Farbton wie auf einem Foto (Weissabgleich): eine Kerze mit 1900 K wirkt im Kern gelb-weiss, aussen orange, nicht lachsrot
        lut[i] = kelvinToLinear(std::max(1000.0, T * 1.6)) * std::pow(T / T0, 4.0);
    }
    const double thickness = em.disc ? std::max(fp.width, 0.05) : std::max(body.geometry.depth, H * 0.2);
    const double peak = 5.0 * std::max(0.0, fp.intensity) / 100.0; // Leuchtdichte quer durch den Kern
    const double glow = peak / thickness;
    const double fireExt = 0.12 / thickness;
    const double smokeExt = 2.5 * smoke / (thickness * 2.5);
    out->voxels.assign(g.count() * 4, 0.0f);
    out->cdf.assign(g.count() + 1, 0.0f);
    const double vol = cell * cell * cell;
    double lumSum = 0.0;
    Vec3 inten, cen;
    for (size_t i = 0; i < g.count(); ++i) {
        const float* a = sum.data() + i * 4;
        float* v = out->voxels.data() + i * 4;
        double lum = 0.0;
        if (maxD > 0.0f && a[0] > maxD * 1e-4f) {
            const double d = std::min(1.5, double(a[0]) / maxD);
            const double T = a[1] / a[0];
            const int li = std::clamp(int((T - tLo) / (tHi - tLo) * (kLut - 1) + 0.5), 0, kLut - 1);
            Vec3 e = lut[li] * (std::pow(d, 1.2) * glow);
            // blauer Fuss (heisse, magere Zone gleich über der Quelle)
            const double blue = std::clamp(double(a[2]) / maxD, 0.0, 1.0);
            e = e + Vec3{0.10, 0.22, 1.0} * (blue * glow * 0.05);
            v[0] = float(e.x), v[1] = float(e.y), v[2] = float(e.z);
            v[3] = float(d * fireExt);
            lum = 0.2126 * e.x + 0.7152 * e.y + 0.0722 * e.z;
            inten = inten + e * vol;
            size_t idx = i;
            const int x = int(idx % g.nx);
            idx /= g.nx;
            const int y = int(idx % g.ny);
            const int z = int(idx / g.ny);
            cen = cen + Vec3{lo.x + (x + 0.5) * cell, lo.y + (y + 0.5) * cell, lo.z + (z + 0.5) * cell} * lum;
        }
        if (maxS > 0.0f && smoke > 0.0)
            v[3] += float(std::min(1.5f, a[3] / maxS) * smokeExt);
        lumSum += lum;
        out->cdf[i + 1] = float(lumSum);
    }
    if (lumSum > 0.0) {
        for (float& c : out->cdf)
            c = float(c / lumSum);
        out->cdf.back() = 1.0f;
        out->centroid = cen * (1.0 / lumSum);
    } else {
        out->centroid = (lo + hi) * 0.5;
    }
    out->intensity = inten;
    return out;
}

} // namespace

std::shared_ptr<const FireVolume> fireVolume(const Body& body, const BodyFrame& frame, int quality)
{
    QByteArray raw = QJsonDocument(body.toJson()).toJson(QJsonDocument::Compact);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            raw += QByteArray::number(frame.rot.m[i][j], 'g', 12) + ',';
    raw += QByteArray::number(frame.trans.x, 'g', 12) + ',' + QByteArray::number(frame.trans.y, 'g', 12) + ','
           + QByteArray::number(frame.trans.z, 'g', 12) + '/' + QByteArray::number(quality);
    const QByteArray key = QCryptographicHash::hash(raw, QCryptographicHash::Md5);
    static QMutex mutex;
    static QList<std::shared_ptr<const FireVolume>> cache;
    {
        QMutexLocker l(&mutex);
        for (qsizetype i = 0; i < cache.size(); ++i)
            if (cache[i]->key == key) {
                auto v = cache[i];
                cache.move(i, 0);
                return v;
            }
    }
    std::shared_ptr<const FireVolume> v = simulate(body, frame, quality, key);
    QMutexLocker l(&mutex);
    cache.prepend(v);
    while (cache.size() > 6)
        cache.removeLast();
    return v;
}

} // namespace vek::d3
