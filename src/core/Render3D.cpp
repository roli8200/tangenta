#include "Render3D.h"

#include "Denoise3D.h"
#include "Fire3D.h"
#include "Hdri3D.h"
#include "ImagePool.h"
#include "Mesh3D.h"
#include "rt/RtDevice.h"
#include "rt/RtLayout.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QHash>
#include <QJsonDocument>
#include <QMutex>
#include <QPainter>
#include <QThread>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>

namespace vek::d3 {

namespace {

// --- 2D-Distanzfeld ----------------------------------------------------------------------

struct Grid2 {
    float x0 = 0, y0 = 0, h = 1, margin = 1;
    int w = 2, hgt = 2;
    std::vector<float> d;
    float maxInside = 0;
};

std::shared_ptr<const Grid2> buildGrid(const QPainterPath& path, double h)
{
    auto g = std::make_shared<Grid2>();
    const QRectF b = path.boundingRect();
    const double margin = 6.0 * h + 0.5;
    g->h = float(h);
    g->margin = float(margin * 0.5);
    g->x0 = float(b.left() - margin);
    g->y0 = float(b.top() - margin);
    g->w = std::max(2, int(std::ceil((b.width() + 2 * margin) / h)) + 1);
    g->hgt = std::max(2, int(std::ceil((b.height() + 2 * margin) / h)) + 1);
    const int W = g->w, H = g->hgt;
    const size_t N = size_t(W) * size_t(H);
    // Innen/aussen: Bildpunktmitte = Gitterknoten
    QImage mask(W, H, QImage::Format_Grayscale8);
    mask.fill(0);
    {
        QPainter p(&mask);
        p.setRenderHint(QPainter::Antialiasing, false);
        p.translate(0.5, 0.5);
        p.scale(1.0 / h, 1.0 / h);
        p.translate(-g->x0, -g->y0);
        p.fillPath(path, Qt::white);
    }
    std::vector<float> dist(N, 1e30f), nx(N, 0.0f), ny(N, 0.0f);
    std::vector<unsigned char> seeded(N, 0);
    const double k = 4.0 / h;
    const int band = 3;
    for (const QPolygonF& poly : path.toSubpathPolygons(QTransform::fromScale(k, k))) {
        const qsizetype n = poly.size();
        if (n < 2)
            continue;
        for (qsizetype i = 0; i < n; ++i) {
            const QPointF a = poly[i] / k;
            const QPointF c = poly[(i + 1) % n] / k;
            if (i + 1 == n && a == c)
                continue;
            const int ix0 = std::max(0, int(std::floor((std::min(a.x(), c.x()) - g->x0) / h)) - band);
            const int ix1 = std::min(W - 1, int(std::ceil((std::max(a.x(), c.x()) - g->x0) / h)) + band);
            const int iy0 = std::max(0, int(std::floor((std::min(a.y(), c.y()) - g->y0) / h)) - band);
            const int iy1 = std::min(H - 1, int(std::ceil((std::max(a.y(), c.y()) - g->y0) / h)) + band);
            const double dx = c.x() - a.x(), dy = c.y() - a.y();
            const double l2 = dx * dx + dy * dy;
            for (int y = iy0; y <= iy1; ++y) {
                const double py = g->y0 + y * h;
                for (int x = ix0; x <= ix1; ++x) {
                    const double px = g->x0 + x * h;
                    double t = l2 > 0 ? ((px - a.x()) * dx + (py - a.y()) * dy) / l2 : 0.0;
                    t = std::clamp(t, 0.0, 1.0);
                    const double qx = a.x() + dx * t, qy = a.y() + dy * t;
                    const double dd = std::hypot(px - qx, py - qy);
                    const size_t idx = size_t(y) * W + x;
                    if (dd < dist[idx]) {
                        dist[idx] = float(dd);
                        nx[idx] = float(qx);
                        ny[idx] = float(qy);
                        seeded[idx] = 1;
                    }
                }
            }
        }
    }
    // Nächste Randpunkte weitergeben (zwei Durchgänge, 8er-Nachbarschaft)
    auto relax = [&](int x, int y, int ox, int oy) {
        const int sx = x + ox, sy = y + oy;
        if (sx < 0 || sy < 0 || sx >= W || sy >= H)
            return;
        const size_t s = size_t(sy) * W + sx;
        if (!seeded[s])
            return;
        const size_t idx = size_t(y) * W + x;
        const double px = g->x0 + x * h, py = g->y0 + y * h;
        const double dd = std::hypot(px - nx[s], py - ny[s]);
        if (dd < dist[idx]) {
            dist[idx] = float(dd);
            nx[idx] = nx[s];
            ny[idx] = ny[s];
            seeded[idx] = 1;
        }
    };
    for (int y = 0; y < H; ++y) {
        for (int x = 0; x < W; ++x) {
            relax(x, y, -1, 0);
            relax(x, y, -1, -1);
            relax(x, y, 0, -1);
            relax(x, y, 1, -1);
        }
        for (int x = W - 1; x >= 0; --x)
            relax(x, y, 1, 0);
    }
    for (int y = H - 1; y >= 0; --y) {
        for (int x = W - 1; x >= 0; --x) {
            relax(x, y, 1, 0);
            relax(x, y, 1, 1);
            relax(x, y, 0, 1);
            relax(x, y, -1, 1);
        }
        for (int x = 0; x < W; ++x)
            relax(x, y, -1, 0);
    }
    g->d.resize(N);
    float maxIn = 0.0f;
    for (int y = 0; y < H; ++y) {
        const uchar* line = mask.constScanLine(y);
        for (int x = 0; x < W; ++x) {
            const size_t idx = size_t(y) * W + x;
            float v = std::min(dist[idx], 1e6f);
            if (line[x] > 127) {
                v = -v;
                maxIn = std::max(maxIn, -v);
            }
            g->d[idx] = v;
        }
    }
    g->maxInside = maxIn;
    return g;
}

QByteArray pathKey(const QPainterPath& path)
{
    QByteArray raw;
    raw.reserve(path.elementCount() * 20 + 4);
    raw.append(char(path.fillRule()));
    for (int i = 0; i < path.elementCount(); ++i) {
        const QPainterPath::Element e = path.elementAt(i);
        raw.append(reinterpret_cast<const char*>(&e.type), sizeof(e.type));
        raw.append(reinterpret_cast<const char*>(&e.x), sizeof(e.x));
        raw.append(reinterpret_cast<const char*>(&e.y), sizeof(e.y));
    }
    return QCryptographicHash::hash(raw, QCryptographicHash::Md5);
}

template <typename T>
struct Lru {
    QMutex mutex;
    QList<std::pair<QByteArray, std::shared_ptr<const T>>> items;
    std::shared_ptr<const T> find(const QByteArray& key)
    {
        QMutexLocker l(&mutex);
        for (qsizetype i = 0; i < items.size(); ++i)
            if (items[i].first == key) {
                auto v = items[i].second;
                items.move(i, 0);
                return v;
            }
        return nullptr;
    }
    void put(const QByteArray& key, std::shared_ptr<const T> v, qsizetype limit)
    {
        QMutexLocker l(&mutex);
        items.prepend({key, std::move(v)});
        while (items.size() > limit)
            items.removeLast();
    }
};

std::shared_ptr<const Grid2> gridFor(const QPainterPath& path, double h)
{
    static Lru<Grid2> cache;
    const QByteArray key = pathKey(path) + QByteArray::number(h, 'g', 10);
    if (auto g = cache.find(key))
        return g;
    auto g = buildGrid(path, h);
    cache.put(key, g, 48);
    return g;
}

// --- BVH für Netze --------------------------------------------------------------------------

struct Bvh {
    std::vector<float> tris;           // TRI_SIZE je Dreieck, in BVH-Reihenfolge
    std::vector<float> bounds;         // 6 je Knoten
    std::vector<std::uint32_t> nodes;  // 2 je Knoten: erstes Kind/erstes Dreieck, Anzahl (0 = innen)
};

std::shared_ptr<const Bvh> bvhFor(const QString& meshKey, int group, double scale)
{
    static Lru<Bvh> cache;
    const QByteArray key = meshKey.toLatin1() + '/' + QByteArray::number(group) + '/' + QByteArray::number(scale, 'g', 10);
    if (auto b = cache.find(key))
        return b;
    const std::shared_ptr<const Mesh> mesh = meshpool::mesh(meshKey);
    auto out = std::make_shared<Bvh>();
    if (!mesh || group < 0 || group >= mesh->groups.size())
        return out;
    const QList<quint32>& idx = mesh->groups[group].indices;
    const int nt = int(idx.size() / 3);
    struct Tri {
        float c[3];
        float mn[3], mx[3];
        int src;
    };
    std::vector<Tri> tris(nt);
    for (int t = 0; t < nt; ++t) {
        Tri& tr = tris[t];
        tr.src = t;
        for (int a = 0; a < 3; ++a) {
            tr.mn[a] = 1e30f;
            tr.mx[a] = -1e30f;
        }
        for (int k = 0; k < 3; ++k) {
            const quint32 v = idx[3 * t + k];
            for (int a = 0; a < 3; ++a) {
                const float p = float(mesh->positions[3 * v + a] * scale);
                tr.mn[a] = std::min(tr.mn[a], p);
                tr.mx[a] = std::max(tr.mx[a], p);
            }
        }
        for (int a = 0; a < 3; ++a)
            tr.c[a] = 0.5f * (tr.mn[a] + tr.mx[a]);
    }
    std::vector<int> order(nt);
    for (int i = 0; i < nt; ++i)
        order[i] = i;
    struct Item {
        int node, first, count;
    };
    out->bounds.resize(6);
    out->nodes.resize(2);
    std::vector<Item> work{{0, 0, nt}};
    while (!work.empty()) {
        const Item it = work.back();
        work.pop_back();
        float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
        float cmn[3] = {1e30f, 1e30f, 1e30f}, cmx[3] = {-1e30f, -1e30f, -1e30f};
        for (int i = it.first; i < it.first + it.count; ++i) {
            const Tri& t = tris[order[i]];
            for (int a = 0; a < 3; ++a) {
                mn[a] = std::min(mn[a], t.mn[a]);
                mx[a] = std::max(mx[a], t.mx[a]);
                cmn[a] = std::min(cmn[a], t.c[a]);
                cmx[a] = std::max(cmx[a], t.c[a]);
            }
        }
        for (int a = 0; a < 3; ++a) {
            out->bounds[it.node * 6 + a] = mn[a] - 1e-4f;
            out->bounds[it.node * 6 + 3 + a] = mx[a] + 1e-4f;
        }
        int axis = 0;
        for (int a = 1; a < 3; ++a)
            if (cmx[a] - cmn[a] > cmx[axis] - cmn[axis])
                axis = a;
        if (it.count <= 4 || cmx[axis] - cmn[axis] <= 0.0f) {
            out->nodes[it.node * 2] = std::uint32_t(it.first);
            out->nodes[it.node * 2 + 1] = std::uint32_t(std::max(it.count, 1));
            if (it.count == 0)
                out->nodes[it.node * 2 + 1] = 0, out->nodes[it.node * 2] = 0;
            continue;
        }
        // Teilung nach Flächenheuristik (12 Fächer)
        constexpr int kBins = 12;
        int bestSplit = -1;
        float bestCost = 1e30f;
        {
            int cnt[kBins] = {};
            float bmn[kBins][3], bmx[kBins][3];
            for (int b = 0; b < kBins; ++b)
                for (int a = 0; a < 3; ++a)
                    bmn[b][a] = 1e30f, bmx[b][a] = -1e30f;
            const float scaleBin = kBins / (cmx[axis] - cmn[axis]);
            for (int i = it.first; i < it.first + it.count; ++i) {
                const Tri& t = tris[order[i]];
                const int b = std::min(kBins - 1, int((t.c[axis] - cmn[axis]) * scaleBin));
                ++cnt[b];
                for (int a = 0; a < 3; ++a)
                    bmn[b][a] = std::min(bmn[b][a], t.mn[a]), bmx[b][a] = std::max(bmx[b][a], t.mx[a]);
            }
            auto area = [](const float* a, const float* b) {
                const float dx = b[0] - a[0], dy = b[1] - a[1], dz = b[2] - a[2];
                return dx < 0 ? 0.0f : dx * dy + dy * dz + dz * dx;
            };
            for (int s = 1; s < kBins; ++s) {
                float lmn[3] = {1e30f, 1e30f, 1e30f}, lmx[3] = {-1e30f, -1e30f, -1e30f};
                float rmn[3] = {1e30f, 1e30f, 1e30f}, rmx[3] = {-1e30f, -1e30f, -1e30f};
                int lc = 0, rc = 0;
                for (int b = 0; b < kBins; ++b) {
                    float* tmn = b < s ? lmn : rmn;
                    float* tmx = b < s ? lmx : rmx;
                    (b < s ? lc : rc) += cnt[b];
                    if (!cnt[b])
                        continue;
                    for (int a = 0; a < 3; ++a)
                        tmn[a] = std::min(tmn[a], bmn[b][a]), tmx[a] = std::max(tmx[a], bmx[b][a]);
                }
                if (!lc || !rc)
                    continue;
                const float cost = lc * area(lmn, lmx) + rc * area(rmn, rmx);
                if (cost < bestCost)
                    bestCost = cost, bestSplit = s;
            }
        }
        int mid;
        if (bestSplit > 0) {
            const float split = cmn[axis] + (cmx[axis] - cmn[axis]) * bestSplit / kBins;
            mid = int(std::partition(order.begin() + it.first, order.begin() + it.first + it.count,
                                     [&](int o) { return tris[o].c[axis] < split; })
                      - order.begin());
        } else {
            mid = it.first + it.count / 2;
            std::nth_element(order.begin() + it.first, order.begin() + mid, order.begin() + it.first + it.count,
                             [&](int a, int b) { return tris[a].c[axis] < tris[b].c[axis]; });
        }
        if (mid == it.first || mid == it.first + it.count)
            mid = it.first + it.count / 2;
        const int left = int(out->nodes.size() / 2);
        out->nodes.resize(out->nodes.size() + 4);
        out->bounds.resize(out->bounds.size() + 12);
        out->nodes[it.node * 2] = std::uint32_t(left);
        out->nodes[it.node * 2 + 1] = 0;
        work.push_back({left, it.first, mid - it.first});
        work.push_back({left + 1, mid, it.first + it.count - mid});
    }
    out->tris.resize(size_t(nt) * TRI_SIZE);
    for (int i = 0; i < nt; ++i) {
        const int t = order[i];
        float* o = out->tris.data() + size_t(i) * TRI_SIZE;
        for (int k = 0; k < 3; ++k) {
            const quint32 v = idx[3 * t + k];
            for (int a = 0; a < 3; ++a) {
                o[k * 3 + a] = float(mesh->positions[3 * v + a] * scale);
                o[9 + k * 3 + a] = mesh->normals.size() > qsizetype(3 * v + a) ? mesh->normals[3 * v + a] : 0.0f;
            }
            o[18 + k * 2] = mesh->uvs.size() > qsizetype(2 * v + 1) ? mesh->uvs[2 * v] : 0.0f;
            o[18 + k * 2 + 1] = mesh->uvs.size() > qsizetype(2 * v + 1) ? mesh->uvs[2 * v + 1] : 0.0f;
        }
    }
    cache.put(key, out, 16);
    return out;
}

// --- HDRI für den Kern (verkleinert, gepackt, Einstrahlung) ------------------------------------

struct PackedHdri {
    HdrImage image;
    std::vector<std::uint32_t> rgbe;
    std::vector<float> irradiance;
    // Wahl einer Richtung nach Helligkeit: Zeilen-Verteilung (h + 1), dann je Zeile (w + 1) Werte
    std::vector<float> cdf;
    int cdfW = 0, cdfH = 0;
};

// Verteilungen über w × h Zellen des Panoramas, Gewicht = Helligkeit × Raumwinkel
void buildCdf(PackedHdri& p, int w, int h)
{
    const HdrImage& img = p.image;
    w = std::min(w, img.width);
    h = std::min(h, img.height);
    std::vector<double> cell(size_t(w) * h, 0.0);
    double total = 0.0;
    for (int y = 0; y < h; ++y) {
        const int y0 = y * img.height / h, y1 = std::max(y0 + 1, (y + 1) * img.height / h);
        const double st = std::sin((y + 0.5) / h * M_PI);
        for (int x = 0; x < w; ++x) {
            const int x0 = x * img.width / w, x1 = std::max(x0 + 1, (x + 1) * img.width / w);
            double s = 0.0;
            for (int yy = y0; yy < y1; ++yy)
                for (int xx = x0; xx < x1; ++xx) {
                    const float* c = img.rgb.data() + (size_t(yy) * img.width + xx) * 3;
                    s += 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
                }
            cell[size_t(y) * w + x] = s / double((y1 - y0) * (x1 - x0)) * st;
            total += cell[size_t(y) * w + x];
        }
    }
    // kleiner Sockel: jede Richtung bleibt wählbar
    const double base = std::max(total, 1e-6) / double(w * h) * 0.02;
    p.cdfW = w;
    p.cdfH = h;
    p.cdf.assign(size_t(h + 1) + size_t(h) * (w + 1), 0.0f);
    std::vector<double> rows(size_t(h), 0.0);
    for (int y = 0; y < h; ++y) {
        float* row = p.cdf.data() + (h + 1) + size_t(y) * (w + 1);
        const double add = base * std::sin((y + 0.5) / h * M_PI);
        double s = 0.0;
        for (int x = 0; x < w; ++x)
            s += cell[size_t(y) * w + x] + add;
        rows[size_t(y)] = s;
        double acc = 0.0;
        for (int x = 0; x < w; ++x) {
            acc += cell[size_t(y) * w + x] + add;
            row[x + 1] = s > 0.0 ? float(acc / s) : float(x + 1) / float(w);
        }
        row[w] = 1.0f;
    }
    double all = 0.0;
    for (double r : rows)
        all += r;
    double acc = 0.0;
    for (int y = 0; y < h; ++y) {
        acc += rows[size_t(y)];
        p.cdf[size_t(y) + 1] = all > 0.0 ? float(acc / all) : float(y + 1) / float(h);
    }
    p.cdf[size_t(h)] = 1.0f;
}

std::shared_ptr<PackedHdri> packHdri(HdrImage image)
{
    auto p = std::make_shared<PackedHdri>();
    p->image = std::move(image);
    p->rgbe = p->image.packedRgbe();
    p->irradiance = p->image.irradiance(IRR_W, IRR_H);
    buildCdf(*p, 512, 256);
    return p;
}

std::shared_ptr<const PackedHdri> hdriFor(const QString& key)
{
    static Lru<PackedHdri> cache;
    const QByteArray k = key.toLatin1();
    if (auto p = cache.find(k))
        return p;
    const std::shared_ptr<const HdrImage> src = hdrpool::image(key);
    if (!src)
        return nullptr;
    auto p = packHdri(src->scaled(2048));
    cache.put(k, p, 4);
    return p;
}

float lin(std::uint8_t c)
{
    const float s = c / 255.0f;
    return s <= 0.04045f ? s / 12.92f : std::pow((s + 0.055f) / 1.055f, 2.4f);
}

// Fotostudio als Umgebung, wenn kein HDRI gewählt ist: grosse Softbox hinter der Kamera (glatte
// Flächen spiegeln sie hell), Oberlicht links, schmale Lichtstreifen links und rechts (Kanten), dunkle
// Wände dazwischen (Kontrast im Metall). Richtungen wie envDir im Kern: -y = Seite oben, +z = zur Kamera.
std::shared_ptr<const PackedHdri> studioFor(const Environment& env)
{
    static Lru<PackedHdri> cache;
    const double k = std::clamp(env.ambient / 18.0, 0.0, 12.0);
    const QByteArray key = QByteArray::number(env.sky.r) + ',' + QByteArray::number(env.sky.g) + ',' + QByteArray::number(env.sky.b) + ','
                           + QByteArray::number(env.horizon.r) + ',' + QByteArray::number(env.horizon.g) + ','
                           + QByteArray::number(env.horizon.b) + ',' + QByteArray::number(k, 'g', 6);
    if (auto p = cache.find(key))
        return p;
    struct Box {
        Vec3 c;
        double a, b, radiance;
    };
    const double deg = M_PI / 180.0;
    const Box boxes[] = {
        {Vec3{0.0, -0.25, 1.0}.normalized(), 52 * deg, 30 * deg, 0.65}, // hinter der Kamera (gross)
        {Vec3{-0.6, -0.7, 0.45}.normalized(), 12 * deg, 9 * deg, 2.6}, // Oberlicht links
        {Vec3{0.95, -0.15, 0.3}.normalized(), 4 * deg, 32 * deg, 1.8}, // Streifen rechts
        {Vec3{-0.95, 0.1, 0.35}.normalized(), 3 * deg, 28 * deg, 1.0}, // Streifen links
        {Vec3{0.0, -1.0, 0.15}.normalized(), 35 * deg, 8 * deg, 0.5},  // weit oben
        // kleine, sehr helle Punktleuchten: Funkeln in Edelsteinen, Glanzpunkte im Metall
        {Vec3{-0.35, -0.55, 0.75}.normalized(), 0.8 * deg, 0.8 * deg, 60.0},
        {Vec3{0.45, -0.6, 0.65}.normalized(), 0.7 * deg, 0.7 * deg, 50.0},
        {Vec3{0.75, -0.25, 0.6}.normalized(), 0.6 * deg, 0.6 * deg, 45.0},
        {Vec3{-0.7, -0.2, 0.68}.normalized(), 0.6 * deg, 0.6 * deg, 40.0},
        {Vec3{0.1, -0.85, 0.5}.normalized(), 0.7 * deg, 0.7 * deg, 55.0},
        {Vec3{-0.15, 0.3, 0.94}.normalized(), 0.5 * deg, 0.5 * deg, 35.0},
    };
    const float sky[3] = {lin(env.sky.r), lin(env.sky.g), lin(env.sky.b)};
    const float hor[3] = {lin(env.horizon.r), lin(env.horizon.g), lin(env.horizon.b)};
    HdrImage img;
    img.width = 1024;
    img.height = 512;
    img.rgb.assign(size_t(img.width) * img.height * 3, 0.0f);
    auto smooth = [](double e0, double e1, double x) {
        const double t = std::clamp((x - e0) / (e1 - e0), 0.0, 1.0);
        return t * t * (3.0 - 2.0 * t);
    };
    for (int y = 0; y < img.height; ++y) {
        const double th = (y + 0.5) / img.height * M_PI;
        for (int x = 0; x < img.width; ++x) {
            const double phi = ((x + 0.5) / img.width - 0.5) * 2.0 * M_PI;
            const Vec3 d{std::sin(th) * std::sin(phi), -std::cos(th), std::sin(th) * std::cos(phi)};
            // Wände: zur Seite hin (streifend) heller, zur Kamera dunkel; unten etwas dunkler
            const double front = smooth(0.0, 0.9, std::max(0.0, d.z));
            const double low = 1.0 - 0.4 * smooth(0.0, 0.8, d.y);
            double c[3];
            for (int i = 0; i < 3; ++i)
                c[i] = (hor[i] * 0.22 * (1.0 - front) + sky[i] * 0.04 * front) * low;
            double light = 0.0;
            for (const Box& bx : boxes) {
                const double cd = d.dot(bx.c);
                if (cd <= 0.05)
                    continue;
                Vec3 up = Vec3{0.0, -1.0, 0.0} - bx.c * (-bx.c.y);
                if (up.length() < 1e-3)
                    up = Vec3{0.0, 0.0, 1.0} - bx.c * bx.c.z;
                up = up.normalized();
                const Vec3 right = up.cross(bx.c);
                const double ax = std::atan2(d.dot(right), cd), ay = std::atan2(d.dot(up), cd);
                const double m = smooth(bx.a, bx.a * 0.9, std::abs(ax)) * smooth(bx.b, bx.b * 0.9, std::abs(ay));
                if (m <= 0.0)
                    continue;
                // oben etwas heller, Mitte etwas heisser (wie ein Diffusor)
                const double g = (1.0 + 0.2 * ay / bx.b) * (1.0 + 0.15 * (1.0 - (ax / bx.a) * (ax / bx.a)));
                light += bx.radiance * m * g;
            }
            float* o = img.rgb.data() + (size_t(y) * img.width + x) * 3;
            for (int i = 0; i < 3; ++i)
                o[i] = float((c[i] + light) * k);
        }
    }
    auto p = packHdri(std::move(img));
    cache.put(key, p, 4);
    return p;
}

// Himmel nach Preetham, Shirley und Smits (1999) für Sonnenstand sun (Richtung zur Sonne, Welt) und Dunst;
// Bewölkung mischt den bedeckten Himmel der CIE dazu. Oben = Seite oben (-y). Helligkeit: Einstrahlung des
// Himmels auf eine waagrechte Fläche = Anteil der Sonnen-Bestrahlungsstärke sunE (klar wenig, diesig mehr).
std::shared_ptr<const PackedHdri> skyFor(const Environment& env, Vec3 sun, double sunE)
{
    static Lru<PackedHdri> cache;
    const Vec3 up{0.0, -1.0, 0.0};
    // Sonne nicht unter den Horizont (das Modell gilt bis knapp darüber)
    if (sun.dot(up) < 0.02)
        sun = (sun - up * (sun.dot(up) - 0.02)).normalized();
    const double T = std::clamp(env.turbidity, 1.7, 10.0);
    const double cloud = std::clamp(env.overcast / 100.0, 0.0, 1.0);
    const double k = std::clamp(env.ambient / 18.0, 0.0, 12.0);
    QByteArray key;
    for (double v : {sun.x, sun.y, sun.z, T, cloud, k, sunE})
        key += QByteArray::number(v, 'g', 5) + ',';
    if (auto p = cache.find(key))
        return p;
    const double thetaS = std::acos(std::clamp(sun.dot(up), -1.0, 1.0));
    auto perez = [](double theta, double gamma, const double c[5]) {
        return (1.0 + c[0] * std::exp(c[1] / std::max(std::cos(theta), 0.01))) * (1.0 + c[2] * std::exp(c[3] * gamma) + c[4] * std::cos(gamma) * std::cos(gamma));
    };
    const double cY[5] = {0.1787 * T - 1.4630, -0.3554 * T + 0.4275, -0.0227 * T + 5.3251, 0.1206 * T - 2.5771, -0.0670 * T + 0.3703};
    const double cx[5] = {-0.0193 * T - 0.2592, -0.0665 * T + 0.0008, -0.0004 * T + 0.2125, -0.0641 * T - 0.8989, -0.0033 * T + 0.0452};
    const double cy[5] = {-0.0167 * T - 0.2608, -0.0950 * T + 0.0092, -0.0079 * T + 0.2102, -0.0441 * T - 1.6537, -0.0109 * T + 0.0529};
    const double chi = (4.0 / 9.0 - T / 120.0) * (M_PI - 2.0 * thetaS);
    const double Yz = std::max(0.05, (4.0453 * T - 4.9710) * std::tan(chi) - 0.2155 * T + 2.4192);
    const double t1 = thetaS, t2 = t1 * t1, t3 = t2 * t1;
    const double xz = T * T * (0.00166 * t3 - 0.00375 * t2 + 0.00209 * t1) + T * (-0.02903 * t3 + 0.06377 * t2 - 0.03202 * t1 + 0.00394)
                      + (0.11693 * t3 - 0.21196 * t2 + 0.06052 * t1 + 0.25886);
    const double yz = T * T * (0.00275 * t3 - 0.00610 * t2 + 0.00317 * t1) + T * (-0.04214 * t3 + 0.08970 * t2 - 0.04153 * t1 + 0.00516)
                      + (0.15346 * t3 - 0.26756 * t2 + 0.06670 * t1 + 0.26688);
    const double nY = perez(0.0, thetaS, cY), nx = perez(0.0, thetaS, cx), ny = perez(0.0, thetaS, cy);
    HdrImage img;
    img.width = 1024;
    img.height = 512;
    img.rgb.assign(size_t(img.width) * img.height * 3, 0.0f);
    std::vector<double> rgb(size_t(img.width) * img.height * 3, 0.0);
    double eUp = 0.0;
    Vec3 horizonSum{0.0, 0.0, 0.0};
    double horizonN = 0.0;
    for (int y = 0; y < img.height; ++y) {
        const double th = (y + 0.5) / img.height * M_PI;
        const double dOmega = (2.0 * M_PI / img.width) * (M_PI / img.height) * std::sin(th);
        for (int x = 0; x < img.width; ++x) {
            const double phi = ((x + 0.5) / img.width - 0.5) * 2.0 * M_PI;
            const Vec3 d{std::sin(th) * std::sin(phi), -std::cos(th), std::sin(th) * std::cos(phi)};
            const double ct = d.dot(up);
            if (ct < 0.0)
                continue;
            const double theta = std::acos(std::min(ct, 1.0));
            const double gamma = std::acos(std::clamp(d.dot(sun), -1.0, 1.0));
            const double Y = Yz * perez(theta, gamma, cY) / nY;
            const double xc = xz * perez(theta, gamma, cx) / nx, yc = yz * perez(theta, gamma, cy) / ny;
            const double X = xc / yc * Y, Z = (1.0 - xc - yc) / yc * Y;
            Vec3 c{3.2406 * X - 1.5372 * Y - 0.4986 * Z, -0.9689 * X + 1.8758 * Y + 0.0415 * Z, 0.0557 * X - 0.2040 * Y + 1.0570 * Z};
            c = {std::max(0.0, c.x), std::max(0.0, c.y), std::max(0.0, c.z)};
            // bedeckt (CIE): oben dreimal so hell wie am Horizont, neutral grau
            const double over = Yz * 0.6 * (1.0 + 2.0 * ct) / 3.0;
            c = c * (1.0 - cloud) + Vec3{over, over, over * 1.02} * cloud;
            const size_t o = (size_t(y) * img.width + x) * 3;
            rgb[o] = c.x, rgb[o + 1] = c.y, rgb[o + 2] = c.z;
            eUp += (0.2126 * c.x + 0.7152 * c.y + 0.0722 * c.z) * ct * dOmega;
            if (ct < 0.08)
                horizonSum = horizonSum + c, horizonN += 1.0;
        }
    }
    // Boden (unter dem Horizont): Wiese/Asphalt, beleuchtet vom Himmel, zum Horizont hin dunstig
    const Vec3 hor = horizonN > 0 ? horizonSum * (1.0 / horizonN) : Vec3{1, 1, 1};
    for (int y = 0; y < img.height; ++y) {
        const double th = (y + 0.5) / img.height * M_PI;
        for (int x = 0; x < img.width; ++x) {
            const double phi = ((x + 0.5) / img.width - 0.5) * 2.0 * M_PI;
            const Vec3 d{std::sin(th) * std::sin(phi), -std::cos(th), std::sin(th) * std::cos(phi)};
            const double ct = d.dot(up);
            if (ct >= 0.0)
                continue;
            const double haze = std::exp(ct * 12.0);
            const Vec3 ground = Vec3{0.20, 0.19, 0.16} * (eUp / M_PI);
            const Vec3 c = hor * haze + ground * (1.0 - haze);
            const size_t o = (size_t(y) * img.width + x) * 3;
            rgb[o] = c.x, rgb[o + 1] = c.y, rgb[o + 2] = c.z;
        }
    }
    const double share = 0.12 + 0.03 * (T - 2.0) + 0.6 * cloud;
    const double scale = eUp > 0.0 ? share * std::max(sunE, 0.3) / eUp * k : 0.0;
    for (size_t i = 0; i < rgb.size(); ++i)
        img.rgb[i] = float(rgb[i] * scale);
    auto p = packHdri(std::move(img));
    cache.put(key, p, 4);
    return p;
}


void putVec(std::vector<float>& f, size_t at, const Vec3& v)
{
    f[at] = float(v.x), f[at + 1] = float(v.y), f[at + 2] = float(v.z);
}

void putColor(std::vector<float>& f, size_t at, const Color& c)
{
    f[at] = lin(c.r), f[at + 1] = lin(c.g), f[at + 2] = lin(c.b);
}

// Querschnitt in der Profilebene (u, w): Stücke von vorn nach hinten
struct Piece {
    int type; // 0 Strecke, 1 Viertelellipse
    double a, b, c, d;
};

struct Profile {
    QList<Piece> pieces;
    double u0 = 0.0, uN = 0.0;
};

Profile profileCurve(const Geometry& g, double maxInside, double wf, double wb)
{
    Profile out;
    const double depth = wf - wb;
    BevelShape front = BevelShape::None, back = BevelShape::None;
    double bwF = 0, bdF = 0, bwB = 0, bdB = 0;
    if (g.shape == Shape::Inflate) {
        const double bw = std::max(0.01, maxInside * std::clamp(g.inflate, 1.0, 100.0) / 100.0);
        const double bd = (g.bothSides ? depth / 2.0 : depth) * 0.999;
        front = BevelShape::Round, bwF = bw, bdF = bd;
        if (g.bothSides)
            back = BevelShape::Round, bwB = bw, bdB = bd;
    } else if (g.bevel != BevelShape::None) {
        const double bw = std::clamp(g.bevelWidth, 0.0, std::max(0.0, maxInside * 0.999));
        const double bd = std::clamp(g.bevelDepth, 0.0, depth * (g.bevelBack ? 0.499 : 0.999));
        if (bw > 1e-4 && bd > 1e-4) {
            front = g.bevel, bwF = bw, bdF = bd;
            if (g.bevelBack)
                back = g.bevel, bwB = bw, bdB = bd;
        }
    }
    switch (front) {
    case BevelShape::None: break;
    case BevelShape::Flat: out.pieces << Piece{0, -bwF, wf, 0.0, wf - bdF}; break;
    case BevelShape::Round: out.pieces << Piece{1, -bwF, wf - bdF, bwF, bdF}; break;
    case BevelShape::Cove: out.pieces << Piece{1, 0.0, wf, -bwF, -bdF}; break;
    }
    out.pieces << Piece{0, 0.0, wf - bdF, 0.0, wb + bdB};
    switch (back) {
    case BevelShape::None: break;
    case BevelShape::Flat: out.pieces << Piece{0, 0.0, wb + bdB, -bwB, wb}; break;
    case BevelShape::Round: out.pieces << Piece{1, -bwB, wb + bdB, bwB, -bdB}; break;
    case BevelShape::Cove: out.pieces << Piece{1, 0.0, wb, -bwB, bdB}; break;
    }
    out.u0 = -bwF;
    out.uN = -bwB;
    return out;
}

struct PackInput {
    const Scene* scene;
    QRectF area;
    QSize size;
    QImage backdrop;
    QRectF backdropRect;
    Color page;
    double geometryPixel = 0.0; // > 0: Bildpunktgrösse für Distanzfeld und Trefferschwelle
    bool volumes = true;        // Feuer und Rauch
};

rt::Packed pack(const PackInput& in, int spp)
{
    const Scene& scene = *in.scene;
    const Layout L = layout(scene);
    rt::Packed pk;
    pk.f.assign(H_SIZE, 0.0f);
    pk.u.assign(HU_SIZE, 0u);
    const double pxW = in.area.width() / std::max(1, in.size.width());
    const double pxH = in.area.height() / std::max(1, in.size.height());
    const double pixel = in.geometryPixel > 0.0 ? in.geometryPixel : std::min(pxW, pxH);
    const Vec3 ext = L.worldMax - L.worldMin;
    const double extent = std::max({ext.x, ext.y, ext.z, 1.0});
    const double eps = std::clamp(pixel * 0.15, 0.0005, 0.05);
    putVec(pk.f, H_CAMPOS, L.camPos);
    putVec(pk.f, H_RIGHT, L.right);
    putVec(pk.f, H_DOWN, L.down);
    putVec(pk.f, H_BACK, L.back);
    putVec(pk.f, H_TARGET, L.target);
    pk.f[H_DIST] = float(L.distance);
    pk.f[H_APERTURE] = float(std::max(0.0, scene.camera.aperture));
    pk.f[H_FOCUS] = float(std::max(1.0, L.distance + scene.camera.focus));
    pk.f[H_AREA] = float(in.area.x());
    pk.f[H_AREA + 1] = float(in.area.y());
    pk.f[H_AREA + 2] = float(pxW);
    pk.f[H_AREA + 3] = float(pxH);
    pk.f[H_GROUNDZ] = float(L.groundZ);
    pk.f[H_SHADOWOP] = float(std::clamp(scene.environment.shadowOpacity / 100.0, 0.0, 1.0));
    pk.f[H_AMBIENT] = float(std::clamp(scene.environment.ambient / 100.0, 0.0, 2.0));
    putColor(pk.f, H_SKY, scene.environment.sky);
    putColor(pk.f, H_HORIZON, scene.environment.horizon);
    putColor(pk.f, H_PAGE, in.page);
    pk.f[H_EPS] = float(eps);
    pk.f[H_AOSCALE] = float(std::clamp(extent * 0.015, 0.15, 4.0));
    const Quality q = scene.quality;
    pk.u[HU_GROUND] = scene.environment.groundShadow ? 1u : 0u;
    pk.u[HU_BOUNCES] = q == Quality::Draft ? 3u : (q == Quality::Normal ? 6u : 10u);
    pk.u[HU_MARCH] = q == Quality::Draft ? 128u : (q == Quality::Normal ? 192u : 300u);
    pk.u[HU_SHSTEPS] = q == Quality::Draft ? 40u : (q == Quality::Normal ? 64u : 96u);
    pk.u[HU_FLAGS] = 1u | (scene.environment.occlusion && q != Quality::Draft ? 2u : 0u) | (scene.mutualShadows ? 4u : 0u)
                     | (scene.camera.orthographic ? 8u : 0u);

    // Lichter. Stärke = Bestrahlungsstärke am Szenenmittelpunkt (wie eine Sonne gleicher Stärke), daraus die
    // Leuchtdichte der Kugel, Röhre oder Fläche
    pk.u[HU_FLIGHTS] = std::uint32_t(pk.f.size());
    int nl = 0;
    const Vec3 center = (L.worldMin + L.worldMax) * 0.5;
    for (const Light& l : scene.lights) {
        if (l.intensity <= 0)
            continue;
        const size_t at = pk.f.size();
        pk.f.resize(at + L_SIZE, 0.0f);
        const Vec3 dir = l.direction();
        putVec(pk.f, at + L_DIR, dir);
        const Vec3 temp = l.temperature > 0.0 ? kelvinToLinear(l.temperature) : Vec3{1.0, 1.0, 1.0};
        // Bestrahlungsstärke: eine weisse Fläche senkrecht zum Licht wird so hell wie die Lichtfarbe
        const double k = l.intensity / 100.0 * M_PI;
        Vec3 e{lin(l.color.r) * temp.x * k, lin(l.color.g) * temp.y * k, lin(l.color.b) * temp.z * k};
        pk.f[at + L_SHADOW] = l.shadows ? 1.0f : 0.0f;
        const double soft = std::clamp(l.softness / 100.0, 0.0, 1.0);
        pk.f[at + L_SOFT] = float(2.0 + std::pow(1.0 - soft, 2.0) * 60.0);
        const double D = std::max(l.distance, 1.0);
        // Röhre und Fläche quer zur Lichtrichtung, möglichst parallel zur Seite
        Vec3 across = dir.cross(Vec3{0.0, 0.0, 1.0});
        if (across.length() < 1e-3)
            across = Vec3{1.0, 0.0, 0.0};
        across = across.normalized();
        double factor = 1.0; // Bestrahlungsstärke am Mittelpunkt -> Leuchtdichte
        if (l.isSun()) {
            // Leuchtende Scheibe am Himmel: Weichheit = Grösse (Schattenrand und Glanzpunkt)
            const double cone = 0.004 + soft * 0.35;
            pk.f[at + L_TYPE] = 0.0f;
            pk.f[at + L_CONE] = float(cone);
            pk.f[at + L_COSMAX] = float(std::cos(cone));
            pk.f[at + L_INVOMEGA] = float(1.0 / (2.0 * M_PI * (1.0 - std::cos(cone))));
        } else if (l.kind == LightKind::Point) {
            const double r = std::clamp(l.size / 2.0, 0.1, D * 0.9);
            pk.f[at + L_TYPE] = 1.0f;
            pk.f[at + L_RADIUS] = float(r);
            factor = D * D / (M_PI * r * r);
            if (l.spotAngle > 0.0) {
                const double half = std::clamp(l.spotAngle, 1.0, 179.0) * M_PI / 360.0;
                putVec(pk.f, at + L_SPOT, -dir);
                pk.f[at + L_SPOTOUT] = float(std::cos(half));
                pk.f[at + L_SPOTIN] = float(std::cos(half * (1.0 - std::clamp(l.spotSoftness, 1.0, 100.0) / 100.0)));
            }
        } else if (l.kind == LightKind::Tube) {
            const double hl = std::max(l.size / 2.0, 0.5), r = std::max(l.size2 / 2.0, 0.1);
            pk.f[at + L_TYPE] = 2.0f;
            pk.f[at + L_RADIUS] = float(r);
            putVec(pk.f, at + L_AXIS, across * hl);
            // Streifen der Breite 2r und Länge 2hl im Abstand D
            factor = 1.0 / (2.0 * r * (hl / (D * D + hl * hl) + std::atan(hl / D) / D));
        } else {
            const double w = std::max(l.size / 2.0, 0.5), hh = std::max(l.size2 / 2.0, 0.5);
            pk.f[at + L_TYPE] = 3.0f;
            const Vec3 up = (-dir).cross(across).normalized();
            putVec(pk.f, at + L_AXIS, across * w);
            putVec(pk.f, at + L_AXIS2, up * hh);
            // Fläche wie eine Scheibe gleicher Grösse
            const double R2 = 4.0 * w * hh / M_PI;
            factor = (D * D + R2) / (M_PI * R2);
        }
        if (!l.isSun()) {
            putVec(pk.f, at + L_POS, center + dir * D);
            // Kegel/Scheibe für die Vorschau und den Schattenfänger nicht nötig: COSMAX 1
            pk.f[at + L_COSMAX] = 1.0f;
        }
        e = e * factor;
        putVec(pk.f, at + L_COLOR, e);
        ++nl;
    }
    pk.u[HU_NLIGHTS] = std::uint32_t(nl);

    // Körper
    const double h = sdfCellSize(1.0 / pixel, extent);
    QByteArray bigKey;
    struct PartRec {
        int body;
        int part;
        int slice; // -1 = ungeschnitten
    };
    QList<PartRec> recs;
    // Geschnittene Körper: Grenzen ohne Schnitt und die Scheiben
    QList<std::pair<Vec3, Vec3>> unsliced;
    QList<QList<SliceFrame>> slicesOf;
    for (qsizetype b = 0; b < scene.bodies.size(); ++b) {
        const Body& body = scene.bodies[b];
        if (body.geometry.shape == Shape::Fire) {
            // Feuer ist ein Volumen (unten), kein Körper mit Oberfläche
            unsliced << std::pair<Vec3, Vec3>();
            slicesOf << QList<SliceFrame>();
            continue;
        }
        Body plain = body;
        plain.geometry.slices = 1;
        Vec3 umin, umax;
        bodyExtent(plain, &umin, &umax, nullptr, nullptr);
        unsliced << std::pair<Vec3, Vec3>(umin, umax);
        slicesOf << sliceFrames(body.geometry, umin, umax);
        const int n = slicesOf.last().isEmpty() ? 1 : int(slicesOf.last().size());
        for (int s = 0; s < n; ++s) {
            const int si = slicesOf.last().isEmpty() ? -1 : s;
            if (body.geometry.shape == Shape::Mesh) {
                const auto mesh = meshpool::mesh(body.geometry.mesh);
                const qsizetype groups = mesh ? mesh->groups.size() : 0;
                for (qsizetype p = 0; p < groups; ++p)
                    recs << PartRec{int(b), int(p), si};
            } else if (body.geometry.shape == Shape::Primitive) {
                recs << PartRec{int(b), 0, si};
            } else {
                for (qsizetype p = 0; p < body.parts.size(); ++p)
                    if (!body.parts[p].profile.isEmpty())
                        recs << PartRec{int(b), int(p), si};
            }
        }
    }
    // Verknüpfte Körper: je Teil Kopf der Verknüpfung, Art, Klammern und ob sichtbar. Mehrere Teile eines
    // Körpers kommen in eine eigene Klammer (erst vereinigen, dann verknüpfen). Netze bleiben eigenständig.
    const QList<bool> visible = visibleBodies(scene);
    QList<int> csgHead(recs.size(), 0);
    QList<std::uint32_t> csgCode(recs.size(), 0u);
    {
        int head = -1, depth = 0;
        for (qsizetype r = 0; r < recs.size(); ++r) {
            const Body& body = scene.bodies[recs[r].body];
            const bool firstRec = r == 0 || recs[r - 1].body != recs[r].body;
            const bool lastRec = r + 1 == recs.size() || recs[r + 1].body != recs[r].body;
            if (body.geometry.shape == Shape::Mesh) {
                csgHead[r] = int(r);
                csgCode[r] = 1u << 8;
                head = -1;
                continue;
            }
            if (firstRec && body.combine == Combine::None && depth == 0)
                head = -1;
            if (head < 0) {
                head = int(r);
                depth = 0;
            }
            const bool multi = !(firstRec && lastRec);
            const int op = firstRec ? int(body.combine) : 1;
            const int opens = std::min(7, (firstRec ? body.open : 0) + (multi && firstRec ? 1 : 0));
            const int closes = std::min(7, (lastRec ? body.close : 0) + (multi && lastRec ? 1 : 0));
            depth = std::max(0, depth + opens - closes);
            csgHead[r] = head;
            csgCode[r] = std::uint32_t(op) | std::uint32_t(opens) << 2 | std::uint32_t(closes) << 5
                         | (visible[recs[r].body] ? 1u << 8 : 0u);
        }
        QList<std::uint32_t> count(recs.size(), 0u);
        QList<bool> smooth(recs.size(), false);
        for (qsizetype r = 0; r < recs.size(); ++r) {
            ++count[csgHead[r]];
            const bool firstRec = r == 0 || recs[r - 1].body != recs[r].body;
            if (firstRec && scene.bodies[recs[r].body].blend > 0.0 && csgHead[r] != r)
                smooth[csgHead[r]] = true;
        }
        for (qsizetype r = 0; r < recs.size(); ++r)
            csgCode[r] |= count[r] << 10 | (smooth[r] ? 1u << 9 : 0u);
    }
    pk.u[HU_NBODIES] = std::uint32_t(recs.size());
    pk.u[HU_FBODIES] = std::uint32_t(pk.f.size());
    pk.u[HU_UBODIES] = std::uint32_t(pk.u.size());
    pk.f.resize(pk.f.size() + size_t(recs.size()) * B_SIZE, 0.0f);
    pk.u.resize(pk.u.size() + size_t(recs.size()) * BU_SIZE, 0u);
    Vec3 smin{1e30, 1e30, 1e30}, smax{-1e30, -1e30, -1e30};
    QHash<QString, std::pair<std::uint32_t, QSize>> textures;
    for (qsizetype r = 0; r < recs.size(); ++r) {
        const Body& body = scene.bodies[recs[r].body];
        const Geometry& g = body.geometry;
        const BodyFrame& frame = L.bodies[recs[r].body];
        const Part fallbackPart;
        const Part& part = recs[r].part < body.parts.size() ? body.parts[recs[r].part] : fallbackPart;
        const int slice = recs[r].slice;
        const QList<SliceFrame>& slices = slicesOf[recs[r].body];
        Material sliceMaterial = part.material;
        if (slice >= 0)
            sliceMaterial.color = sliceColor(part.material.color, g.sliceColors, slice, int(slices.size()));
        const Material& m = sliceMaterial;
        const size_t fb = pk.u[HU_FBODIES] + size_t(r) * B_SIZE;
        const size_t ub = pk.u[HU_UBODIES] + size_t(r) * BU_SIZE;
        // Welt -> Körper; geschnitten: weiter in die Lage der Scheibe (ohne Versatz und Drehung), dort
        // schneidet der Kern auf y0..y1 zu
        Mat3 inv = frame.rot.transposed();
        Vec3 tr = -(inv * frame.trans);
        Vec3 lmin = frame.localMin, lmax = frame.localMax;
        Mat3 sliceRot; // Scheibe -> Körper
        Vec3 sliceMove;
        if (slice >= 0) {
            const SliceFrame& sf = slices[slice];
            lmin = unsliced[recs[r].body].first;
            lmax = unsliced[recs[r].body].second;
            const double a = sf.twist * M_PI / 180.0, ca = std::cos(a), sa = std::sin(a);
            sliceRot.m[0][0] = ca, sliceRot.m[0][2] = sa, sliceRot.m[2][0] = -sa, sliceRot.m[2][2] = ca;
            sliceMove = sf.center + Vec3{0.0, sf.shift, 0.0} - sliceRot * sf.center;
            const Mat3 back = sliceRot.transposed();
            inv = back * inv;
            tr = back * (tr - sliceMove);
            pk.f[fb + B_SLAB] = float(sf.y0);
            pk.f[fb + B_SLAB + 1] = float(sf.y1);
        }
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                pk.f[fb + B_INV + i * 3 + j] = float(inv.m[i][j]);
        putVec(pk.f, fb + B_T, tr);
        int kind = 0;
        double absorb = std::max(1.0, g.depth);
        pk.f[fb + B_NEPS] = float(eps * 2.0);
        if (g.shape == Shape::Extrude || g.shape == Shape::Inflate || g.shape == Shape::Revolve) {
            const auto grid = gridFor(part.profile, h);
            const std::uint32_t off = std::uint32_t(pk.g.size());
            pk.g.insert(pk.g.end(), grid->d.begin(), grid->d.end());
            bigKey += pathKey(part.profile) + QByteArray::number(h, 'g', 8);
            pk.u[ub + BU_GRIDOFF] = off;
            pk.u[ub + BU_GRIDW] = std::uint32_t(grid->w);
            pk.u[ub + BU_GRIDH] = std::uint32_t(grid->hgt);
            pk.f[fb + B_GRID] = grid->x0;
            pk.f[fb + B_GRID + 1] = grid->y0;
            pk.f[fb + B_GRID + 2] = grid->h;
            pk.f[fb + B_GRID + 3] = grid->margin;
            // Aufblasen: etwas breiter abtasten, sonst zeichnen sich die Gitterzellen in der Wölbung ab
            pk.f[fb + B_NEPS] = float(std::max(double(grid->h) * (g.shape == Shape::Inflate ? 2.0 : 0.6), eps * 1.5));
            if (g.shape == Shape::Revolve) {
                kind = 1;
                const QRectF pb = part.profile.boundingRect();
                QRectF all;
                for (const Part& p : body.parts)
                    all = all.isNull() ? p.profile.boundingRect() : all.united(p.profile.boundingRect());
                const double ax = all.left() + g.axis * all.width();
                pk.f[fb + B_PRIM] = float(ax);
                absorb = std::max(1.0, pb.width() * 0.5);
            } else {
                const double hd = std::max(g.depth, 0.01) / 2.0;
                pk.f[fb + B_WF] = float(hd);
                pk.f[fb + B_WB] = float(-hd);
                const Profile prof = profileCurve(g, grid->maxInside, hd, -hd);
                pk.u[ub + BU_NPROF] = std::uint32_t(prof.pieces.size());
                for (qsizetype i = 0; i < prof.pieces.size() && i < B_MAXPIECES; ++i) {
                    float* k = pk.f.data() + fb + B_PROF + i * PIECE_SIZE;
                    const Piece& pc = prof.pieces[i];
                    k[0] = float(pc.type), k[1] = float(pc.a), k[2] = float(pc.b), k[3] = float(pc.c), k[4] = float(pc.d);
                }
                pk.f[fb + B_PU0] = float(prof.u0);
                pk.f[fb + B_PUN] = float(prof.uN);
                pk.f[fb + B_PMIN] = float(std::min(prof.u0, prof.uN));
            }
        } else if (g.shape == Shape::Primitive) {
            kind = 2;
            pk.u[ub + BU_PRIM] = std::uint32_t(g.primitive);
            const Vec3 hs = lmax;
            const double round = std::clamp(g.rounding, 0.0, std::min({hs.x, hs.y, hs.z}) * 0.999);
            float* pp = pk.f.data() + fb + B_PRIM;
            switch (g.primitive) {
            case Primitive::Sphere: pp[0] = float(hs.x); break;
            case Primitive::Box: pp[0] = float(hs.x), pp[1] = float(hs.y), pp[2] = float(hs.z), pp[3] = float(round); break;
            case Primitive::Cylinder: pp[0] = float(hs.x), pp[1] = float(hs.y), pp[2] = float(std::min(round, std::min(hs.x, hs.y) * 0.999)); break;
            case Primitive::Cone: pp[0] = float(hs.x), pp[1] = float(hs.y), pp[2] = float(hs.x * std::clamp(g.topRadius, 0.0, 100.0) / 100.0); break;
            case Primitive::Torus: pp[0] = float(hs.x - hs.z), pp[1] = float(hs.z); break;
            case Primitive::Capsule: pp[0] = float(hs.x), pp[1] = float(std::max(0.0, hs.y - hs.x)); break;
            }
            absorb = std::max(1.0, std::min({hs.x, hs.y, hs.z}) * 2.0);
        } else {
            kind = 3;
            const auto bvh = bvhFor(g.mesh, recs[r].part, g.scale);
            pk.u[ub + BU_FNODES] = std::uint32_t(pk.g.size());
            pk.g.insert(pk.g.end(), bvh->bounds.begin(), bvh->bounds.end());
            pk.u[ub + BU_FTRIS] = std::uint32_t(pk.g.size());
            pk.g.insert(pk.g.end(), bvh->tris.begin(), bvh->tris.end());
            pk.u[ub + BU_UNODES] = std::uint32_t(pk.t.size());
            pk.t.insert(pk.t.end(), bvh->nodes.begin(), bvh->nodes.end());
            pk.u[ub + BU_NTRIS] = std::uint32_t(bvh->tris.size() / TRI_SIZE);
            bigKey += g.mesh.toLatin1() + QByteArray::number(recs[r].part) + QByteArray::number(g.scale, 'g', 8);
            const Vec3 e = lmax - lmin;
            absorb = std::max(1.0, std::min({e.x, e.y, e.z}));
        }
        pk.u[ub + BU_KIND] = std::uint32_t(kind);
        // Verknüpfte Teile gelten als ein Körper (Schatten wie der Kopf)
        const Body& headBody = scene.bodies[recs[csgHead[r]].body];
        pk.u[ub + BU_GROUP] = std::uint32_t(recs[csgHead[r]].body);
        pk.u[ub + BU_FLAGS] = (headBody.castShadow ? 1u : 0u) | (headBody.receiveShadow ? 2u : 0u) | (m.side ? 4u : 0u);
        pk.u[ub + BU_CSG] = csgCode[r];
        pk.u[ub + BU_CSGHEAD] = std::uint32_t(csgHead[r]);
        const bool firstRec = r == 0 || recs[r - 1].body != recs[r].body;
        pk.f[fb + B_CSGK] = firstRec ? float(std::max(0.0, body.blend)) : 0.0f;
        pk.f[fb + B_ABSORB] = float(absorb);
        // Grenzen in der Welt
        Vec3 wmn{1e30, 1e30, 1e30}, wmx{-1e30, -1e30, -1e30};
        const double pad = eps * 4.0 + (kind <= 1 ? h : 0.0);
        for (int k = 0; k < 8; ++k) {
            const double y0 = slice >= 0 ? slices[slice].y0 : lmin.y, y1 = slice >= 0 ? slices[slice].y1 : lmax.y;
            const Vec3 w = frame.toWorld(sliceRot * Vec3{(k & 1) ? lmax.x + pad : lmin.x - pad, (k & 2) ? y1 + pad : y0 - pad,
                                          (k & 4) ? lmax.z + pad : lmin.z - pad} + sliceMove);
            wmn = {std::min(wmn.x, w.x), std::min(wmn.y, w.y), std::min(wmn.z, w.z)};
            wmx = {std::max(wmx.x, w.x), std::max(wmx.y, w.y), std::max(wmx.z, w.z)};
        }
        putVec(pk.f, fb + B_MIN, wmn);
        putVec(pk.f, fb + B_MAX, wmx);
        smin = {std::min(smin.x, wmn.x), std::min(smin.y, wmn.y), std::min(smin.z, wmn.z)};
        smax = {std::max(smax.x, wmx.x), std::max(smax.y, wmx.y), std::max(smax.z, wmx.z)};
        // Material
        putColor(pk.f, fb + B_COLOR, m.color);
        putColor(pk.f, fb + B_SIDE, m.side.value_or(m.color));
        pk.f[fb + B_GLOSS] = float(std::clamp(m.gloss / 100.0, 0.0, 1.0));
        pk.f[fb + B_ROUGH] = float(std::clamp(m.roughness / 100.0, 0.0, 1.0));
        pk.f[fb + B_METAL] = float(std::clamp(m.metal / 100.0, 0.0, 1.0));
        pk.f[fb + B_REFL] = float(std::clamp(m.reflection / 100.0, 0.0, 1.0));
        pk.f[fb + B_TRANS] = float(std::clamp(m.transparency / 100.0, 0.0, 1.0));
        pk.f[fb + B_IOR] = float(std::clamp(m.ior, 1.0, 3.0));
        pk.f[fb + B_GLOW] = float(std::clamp(m.glow / 100.0, 0.0, 2.0));
        pk.f[fb + B_ANISO] = float(std::clamp(m.anisotropy / 100.0, 0.0, 1.0));
        pk.f[fb + B_DISP] = float(std::clamp(m.dispersion / 100.0, 0.0, 1.0) * 0.1);
        pk.f[fb + B_TRANSL] = float(std::clamp(m.translucency / 100.0, 0.0, 1.0));
        pk.f[fb + B_SSSDIST] = float(std::clamp(m.scatterDistance, 0.01, 1000.0));
        const Texture& tex = m.texture;
        pk.u[ub + BU_TEXKIND] = std::uint32_t(tex.kind);
        pk.u[ub + BU_TEXMAP] = std::uint32_t(tex.mapping);
        pk.f[fb + B_TEXSCALE] = float(std::max(0.01, tex.scale));
        putColor(pk.f, fb + B_TEXCOLOR2, tex.color2);
        pk.f[fb + B_BUMP] = float(std::clamp(tex.bump / 100.0, 0.0, 1.0));
        QRectF texRect = tex.rect;
        if (texRect.isEmpty())
            texRect = kind <= 1 ? part.profile.boundingRect() : QRectF(lmin.x, lmin.y, lmax.x - lmin.x, lmax.y - lmin.y);
        pk.f[fb + B_TEXRECT] = float(texRect.x());
        pk.f[fb + B_TEXRECT + 1] = float(texRect.y());
        pk.f[fb + B_TEXRECT + 2] = float(texRect.width());
        pk.f[fb + B_TEXRECT + 3] = float(texRect.height());
        putColor(pk.f, fb + B_TEXCOLOR3, tex.color3);
        pk.f[fb + B_NSTR] = float(std::clamp(tex.normalStrength / 100.0, 0.0, 4.0));
        // Bilder (Farbe, Normalen, Rauheit, Metall) als RGBA8 in T; jedes nur einmal
        auto upload = [&](const QString& key, size_t uOff, size_t uW, size_t uH) {
            if (key.isEmpty())
                return;
            auto it = textures.constFind(key);
            if (it == textures.constEnd()) {
                QImage img = imagepool::displayImage(key);
                if (img.isNull()) {
                    img = QImage(2, 2, QImage::Format_RGBA8888);
                    img.fill(QColor(128, 128, 255));
                }
                if (img.width() > 2048 || img.height() > 2048)
                    img = img.scaled(2048, 2048, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                img = img.convertToFormat(QImage::Format_RGBA8888);
                const std::uint32_t off = std::uint32_t(pk.t.size());
                for (int y = 0; y < img.height(); ++y) {
                    const uchar* line = img.constScanLine(y);
                    for (int x = 0; x < img.width(); ++x)
                        pk.t.push_back(std::uint32_t(line[4 * x]) | std::uint32_t(line[4 * x + 1]) << 8 | std::uint32_t(line[4 * x + 2]) << 16
                                       | std::uint32_t(line[4 * x + 3]) << 24);
                }
                it = textures.insert(key, {off, img.size()});
                bigKey += key.toLatin1();
            }
            pk.u[ub + uOff] = it->first;
            pk.u[ub + uW] = std::uint32_t(it->second.width());
            pk.u[ub + uH] = std::uint32_t(it->second.height());
        };
        if (tex.kind == Texture::Kind::Image) {
            if (tex.image.isEmpty())
                pk.u[ub + BU_TEXKIND] = 0u;
            upload(tex.image, BU_TEXOFF, BU_TEXW, BU_TEXH);
            upload(tex.normalMap, BU_NOFF, BU_NW, BU_NH);
            upload(tex.roughnessMap, BU_ROFF, BU_RW, BU_RH);
            upload(tex.metalMap, BU_MOFF, BU_MW, BU_MH);
        }
    }
    // Grenzen je Verknüpfung: sichtbare Teile, um den weichen Übergang erweitert
    {
        QList<Vec3> cmin(recs.size(), Vec3{1e30, 1e30, 1e30}), cmax(recs.size(), Vec3{-1e30, -1e30, -1e30});
        QList<double> blendMax(recs.size(), 0.0);
        for (qsizetype r = 0; r < recs.size(); ++r) {
            const size_t fb = pk.u[HU_FBODIES] + size_t(r) * B_SIZE;
            const int hd = csgHead[r];
            blendMax[hd] = std::max(blendMax[hd], double(pk.f[fb + B_CSGK]));
            if ((csgCode[r] & (1u << 8)) == 0 && r != hd)
                continue;
            const Vec3 a{pk.f[fb + B_MIN], pk.f[fb + B_MIN + 1], pk.f[fb + B_MIN + 2]};
            const Vec3 b{pk.f[fb + B_MAX], pk.f[fb + B_MAX + 1], pk.f[fb + B_MAX + 2]};
            cmin[hd] = {std::min(cmin[hd].x, a.x), std::min(cmin[hd].y, a.y), std::min(cmin[hd].z, a.z)};
            cmax[hd] = {std::max(cmax[hd].x, b.x), std::max(cmax[hd].y, b.y), std::max(cmax[hd].z, b.z)};
        }
        for (qsizetype r = 0; r < recs.size(); ++r) {
            if (csgHead[r] != r)
                continue;
            const size_t fb = pk.u[HU_FBODIES] + size_t(r) * B_SIZE;
            const Vec3 grow{blendMax[r], blendMax[r], blendMax[r]};
            putVec(pk.f, fb + B_CMIN, cmin[r] - grow);
            putVec(pk.f, fb + B_CMAX, cmax[r] + grow);
        }
    }
    if (recs.isEmpty())
        smin = smax = {};
    putVec(pk.f, H_SMIN, smin);
    putVec(pk.f, H_SMAX, smax);
    // Feuer und Rauch: Volumen aus Partikeln (achsparallel in der Welt)
    {
        QList<std::shared_ptr<const FireVolume>> vols;
        for (qsizetype b = 0; b < scene.bodies.size(); ++b)
            if (in.volumes && scene.bodies[b].geometry.shape == Shape::Fire
                && scene.bodies[b].geometry.fire.intensity + scene.bodies[b].geometry.fire.smoke > 0.0)
                vols << fireVolume(scene.bodies[b], L.bodies[b], int(q));
        pk.u[HU_NVOLS] = std::uint32_t(vols.size());
        pk.u[HU_FVOLS] = std::uint32_t(pk.f.size());
        pk.u[HU_UVOLS] = std::uint32_t(pk.u.size());
        pk.f.resize(pk.f.size() + size_t(vols.size()) * V_SIZE, 0.0f);
        pk.u.resize(pk.u.size() + size_t(vols.size()) * VU_SIZE, 0u);
        for (qsizetype i = 0; i < vols.size(); ++i) {
            const FireVolume& v = *vols[i];
            const size_t fv = pk.u[HU_FVOLS] + size_t(i) * V_SIZE;
            const size_t uv = pk.u[HU_UVOLS] + size_t(i) * VU_SIZE;
            putVec(pk.f, fv + V_MIN, v.min);
            putVec(pk.f, fv + V_MAX, v.max);
            pk.f[fv + V_CELL] = float(v.cell);
            pk.f[fv + V_DIM] = float(v.nx), pk.f[fv + V_DIM + 1] = float(v.ny), pk.f[fv + V_DIM + 2] = float(v.nz);
            pk.f[fv + V_ALB] = float(v.albedo);
            putVec(pk.f, fv + V_INT, v.intensity);
            putVec(pk.f, fv + V_CEN, v.centroid);
            pk.f[fv + V_LIGHT] = 2.5f;
            pk.u[uv + VU_VOX] = std::uint32_t(pk.g.size());
            pk.g.insert(pk.g.end(), v.voxels.begin(), v.voxels.end());
            pk.u[uv + VU_CDF] = std::uint32_t(pk.g.size());
            pk.g.insert(pk.g.end(), v.cdf.begin(), v.cdf.end());
            pk.u[uv + VU_N] = std::uint32_t(size_t(v.nx) * v.ny * v.nz);
            bigKey += v.key;
        }
    }
    // Umgebung: HDRI oder Fotostudio als RGBE in T, diffuse Einstrahlung und Verteilung in G
    {
        std::shared_ptr<const PackedHdri> env;
        if (!scene.environment.hdri.isEmpty())
            env = hdriFor(scene.environment.hdri);
        const bool studio = !env;
        QByteArray skyKey;
        if (studio && scene.environment.kind == Environment::Kind::Sky) {
            // Sonnenstand und -stärke von der ersten Sonne
            Vec3 sun = Light().direction();
            double sunE = M_PI;
            for (const Light& l : scene.lights)
                if (l.isSun() && l.intensity > 0) {
                    sun = l.direction();
                    const Vec3 tc = l.temperature > 0.0 ? kelvinToLinear(l.temperature) : Vec3{1.0, 1.0, 1.0};
                    sunE = M_PI * l.intensity / 100.0
                           * (0.2126 * lin(l.color.r) * tc.x + 0.7152 * lin(l.color.g) * tc.y + 0.0722 * lin(l.color.b) * tc.z);
                    break;
                }
            env = skyFor(scene.environment, sun, sunE);
            skyKey = "sky" + QByteArray::number(sun.x) + QByteArray::number(sun.y) + QByteArray::number(sun.z) + QByteArray::number(sunE)
                     + QByteArray::number(scene.environment.turbidity) + QByteArray::number(scene.environment.overcast);
        } else if (studio) {
            env = studioFor(scene.environment);
        }
        pk.u[HU_ENVOFF] = std::uint32_t(pk.t.size());
        pk.u[HU_ENVW] = std::uint32_t(env->image.width);
        pk.u[HU_ENVH] = std::uint32_t(env->image.height);
        pk.t.insert(pk.t.end(), env->rgbe.begin(), env->rgbe.end());
        pk.u[HU_IRROFF] = std::uint32_t(pk.g.size());
        pk.g.insert(pk.g.end(), env->irradiance.begin(), env->irradiance.end());
        pk.u[HU_ENVCDF] = std::uint32_t(pk.g.size());
        pk.u[HU_ENVSW] = std::uint32_t(env->cdfW);
        pk.u[HU_ENVSH] = std::uint32_t(env->cdfH);
        pk.g.insert(pk.g.end(), env->cdf.begin(), env->cdf.end());
        pk.f[H_ENVROT] = studio ? 0.0f : float(scene.environment.hdriRotation * M_PI / 180.0);
        pk.f[H_ENVINT] = studio ? 1.0f : float(std::max(0.0, scene.environment.hdriIntensity) / 100.0);
        bigKey += skyKey + QByteArray::number(scene.environment.ambient);
        if (!studio) {
            bigKey += scene.environment.hdri.toLatin1();
        } else if (skyKey.isEmpty()) {
            const Environment& e = scene.environment;
            for (int v : {e.sky.r, e.sky.g, e.sky.b, e.horizon.r, e.horizon.g, e.horizon.b})
                bigKey += QByteArray::number(v) + ',';
            bigKey += "studio" + QByteArray::number(e.ambient);
        }
    }
    // Hintergrund
    if (!in.backdrop.isNull() && !in.backdropRect.isEmpty()) {
        const QImage bd = in.backdrop.convertToFormat(QImage::Format_RGBA8888);
        pk.u[HU_BDW] = std::uint32_t(bd.width());
        pk.u[HU_BDH] = std::uint32_t(bd.height());
        pk.f[H_BDRECT] = float(in.backdropRect.x());
        pk.f[H_BDRECT + 1] = float(in.backdropRect.y());
        pk.f[H_BDRECT + 2] = float(in.backdropRect.width());
        pk.f[H_BDRECT + 3] = float(in.backdropRect.height());
        pk.bd.reserve(size_t(bd.width()) * bd.height());
        for (int y = 0; y < bd.height(); ++y) {
            const uchar* line = bd.constScanLine(y);
            for (int x = 0; x < bd.width(); ++x)
                pk.bd.push_back(std::uint32_t(line[4 * x]) | std::uint32_t(line[4 * x + 1]) << 8 | std::uint32_t(line[4 * x + 2]) << 16);
        }
    }
    // Leere Puffer vermeiden (GPU)
    for (auto* v : {&pk.g})
        if (v->empty())
            v->push_back(0.0f);
    for (auto* v : {&pk.t, &pk.bd})
        if (v->empty())
            v->push_back(0u);
    pk.bigKey = QCryptographicHash::hash(bigKey, QCryptographicHash::Md5);
    Q_UNUSED(spp);
    return pk;
}

// Summen -> Bild (sRGB, vormultipliziert). Tonwertkurve «PBR Neutral» (Khronos): Farben bis gut 0,76
// unverändert (eine rote Fläche bleibt das Rot der Farbwahl), hellere Lichter weich verdichtet und zum
// Weiss hin entsättigt wie auf Film, statt hart abzuschneiden.
void toneMap(float& r, float& g, float& b)
{
    const float start = 0.8f - 0.04f, desat = 0.15f;
    const float x = std::min({r, g, b});
    const float off = x < 0.08f ? x - 6.25f * x * x : 0.04f;
    r -= off, g -= off, b -= off;
    const float peak = std::max({r, g, b});
    if (peak < start)
        return;
    const float d = 1.0f - start;
    const float newPeak = 1.0f - d * d / (peak + d - start);
    const float s = newPeak / peak;
    r *= s, g *= s, b *= s;
    const float k = 1.0f - 1.0f / (desat * (peak - newPeak) + 1.0f);
    r = r * (1.0f - k) + newPeak * k;
    g = g * (1.0f - k) + newPeak * k;
    b = b * (1.0f - k) + newPeak * k;
}

float srgb(float c)
{
    c = std::clamp(c, 0.0f, 1.0f);
    return c <= 0.0031308f ? 12.92f * c : 1.055f * std::pow(c, 1.0f / 2.4f) - 0.055f;
}

// Nachbearbeitung wie bei einer Kamera, auf den linearen HDR-Werten vor der Tonwertkurve
// Schein und Sternfilter des ganzen Bildes in kleiner Auflösung (linear, je Bildpunkt drei Werte): Kacheln eines
// grossen Bildes nehmen ihn von hier, sonst endete er an den Kachelgrenzen
struct GlowMap {
    int w = 0, h = 0;
    std::vector<float> rgb;
};

struct Post {
    bool denoise = true;
    double bloom = 0.0; // 0..1 Überstrahlen heller Stellen
    double glare = 0.0; // 0..1 Sternfilter auf Glanzpunkten
    const GlowMap* glowMap = nullptr; // gesetzt: Schein von dort statt aus dem Bild
    QPoint origin;                    // Lage des Bildes im ganzen Bild (mit glowMap)
    QSize whole;                      // Grösse des ganzen Bildes (mit glowMap)
};

// Gleitender Mittelwert (Kasten) über eine Zeile oder Spalte, n Werte im Abstand stride, Radius r
void boxLine(float* p, int n, size_t stride, int r, std::vector<float>& tmp)
{
    if (r <= 0 || n <= 1)
        return;
    tmp.resize(size_t(n));
    double sum = 0.0;
    const int w = 2 * r + 1;
    auto at = [&](int i) { return p[size_t(std::clamp(i, 0, n - 1)) * stride]; };
    for (int i = -r; i <= r; ++i)
        sum += at(i);
    for (int i = 0; i < n; ++i) {
        tmp[size_t(i)] = float(sum / w);
        sum += at(i + r + 1) - at(i - r);
    }
    for (int i = 0; i < n; ++i)
        p[size_t(i) * stride] = tmp[size_t(i)];
}

// Annähernd gaussisch weichzeichnen (dreimal Kasten), ein Kanal
void blurChannel(std::vector<float>& c, int w, int h, int r)
{
    std::vector<float> tmp;
    const int rb = std::max(1, int(std::lround(r / 1.73)));
    for (int pass = 0; pass < 3; ++pass) {
        for (int y = 0; y < h; ++y)
            boxLine(c.data() + size_t(y) * w, w, 1, rb, tmp);
        for (int x = 0; x < w; ++x)
            boxLine(c.data() + x, h, size_t(w), rb, tmp);
    }
}

// Streifen in beide Richtungen entlang (dx, dy) mit exponentiellem Abklingen über len Bildpunkte
void streak(const std::vector<float>& src, std::vector<float>& dst, int w, int h, int dx, int dy, double len, float gain)
{
    const float k = float(std::exp(-std::hypot(dx, dy) / std::max(1.0, len)));
    const float norm = gain * (1.0f - k) * 0.5f;
    std::vector<float> fwd;
    // Startpunkte aller Linien: jeder Bildpunkt, dessen Vorgänger ausserhalb liegt
    for (int sy = 0; sy < h; ++sy)
        for (int sx = 0; sx < w; ++sx) {
            const int px = sx - dx, py = sy - dy;
            if (px >= 0 && px < w && py >= 0 && py < h)
                continue;
            fwd.clear();
            for (int x = sx, y = sy; x >= 0 && x < w && y >= 0 && y < h; x += dx, y += dy)
                fwd.push_back(src[size_t(y) * w + x]);
            const int n = int(fwd.size());
            std::vector<float> f(fwd.size()), b(fwd.size());
            float acc = 0.0f;
            for (int i = 0; i < n; ++i)
                f[size_t(i)] = acc = fwd[size_t(i)] + k * acc;
            acc = 0.0f;
            for (int i = n - 1; i >= 0; --i)
                b[size_t(i)] = acc = fwd[size_t(i)] + k * acc;
            int i = 0;
            for (int x = sx, y = sy; x >= 0 && x < w && y >= 0 && y < h; x += dx, y += dy, ++i)
                dst[size_t(y) * w + x] += (f[size_t(i)] + b[size_t(i)] - fwd[size_t(i)]) * norm;
        }
}

// Schein (drei Weichzeichner verschiedener Weite) und Sternfilter aus den hellen Stellen (linear, vor der Tonwertkurve)
std::vector<float> computeGlow(const std::vector<float>& col, int W, int H, const Post& post)
{
    const size_t N = size_t(W) * H;
    std::vector<float> glow;
    const double diag = std::hypot(W, H);
    glow.assign(N * 3, 0.0f);
    for (int c = 0; c < 3; ++c) {
        std::vector<float> bright(N, 0.0f);
        bool any = false;
        for (size_t i = 0; i < N; ++i) {
            const float l = 0.2126f * col[i * 3] + 0.7152f * col[i * 3 + 1] + 0.0722f * col[i * 3 + 2];
            const float k = l > 1.0f ? (l - 1.0f) / l : 0.0f;
            bright[i] = col[i * 3 + c] * k;
            any |= bright[i] > 0.0f;
        }
        if (!any)
            continue;
        if (post.bloom > 0.0) {
            const double radii[3] = {0.004, 0.015, 0.045}, weights[3] = {0.5, 0.3, 0.2};
            for (int r = 0; r < 3; ++r) {
                std::vector<float> b = bright;
                blurChannel(b, W, H, std::max(1, int(radii[r] * diag)));
                for (size_t i = 0; i < N; ++i)
                    glow[i * 3 + c] += b[i] * float(weights[r] * post.bloom);
            }
        }
        if (post.glare > 0.0) {
            // Nur Lichtpunkte (Funkeln), keine hellen Kanten: ein Punkt hat seine Helligkeit fast ganz im
            // 5 × 5-Feld, eine Linie nur gut die Hälfte des 9 × 9-Felds, eine Fläche ein Drittel
            std::vector<float> spot(N, 0.0f), st(N, 0.0f), inner(N), outer(N);
            for (size_t i = 0; i < N; ++i)
                spot[i] = bright[i] > 2.0f ? std::min(bright[i] - 2.0f, 30.0f) : 0.0f;
            inner = spot;
            outer = spot;
            std::vector<float> tmp;
            for (int y = 0; y < H; ++y) {
                boxLine(inner.data() + size_t(y) * W, W, 1, 2, tmp);
                boxLine(outer.data() + size_t(y) * W, W, 1, 4, tmp);
            }
            for (int x = 0; x < W; ++x) {
                boxLine(inner.data() + x, H, size_t(W), 2, tmp);
                boxLine(outer.data() + x, H, size_t(W), 4, tmp);
            }
            bool anySpot = false;
            for (size_t i = 0; i < N; ++i) {
                const float q = outer[i] > 0.0f ? inner[i] * 25.0f / (outer[i] * 81.0f) : 0.0f;
                const float t = std::clamp((q - 0.7f) / 0.2f, 0.0f, 1.0f);
                spot[i] *= t * t * (3.0f - 2.0f * t);
                anySpot |= spot[i] > 0.01f;
            }
            if (anySpot) {
                const double len = 0.02 * diag;
                streak(spot, st, W, H, 1, 0, len, float(post.glare * 0.5));
                streak(spot, st, W, H, 0, 1, len, float(post.glare * 0.5));
                streak(spot, st, W, H, 1, 1, len * 0.5, float(post.glare * 0.2));
                streak(spot, st, W, H, 1, -1, len * 0.5, float(post.glare * 0.2));
            }
            for (size_t i = 0; i < N; ++i)
                glow[i * 3 + c] += st[i];
        }
    }
    return glow;
}

// Schein eines Ausschnitts (W x H an post.origin) aus dem verkleinerten Bild des Ganzen, bilinear
std::vector<float> sampleGlow(const GlowMap& map, const QPoint& origin, const QSize& whole, int W, int H)
{
    std::vector<float> glow;
    if (map.w <= 0 || map.h <= 0 || whole.isEmpty() || map.rgb.empty())
        return glow;
    glow.assign(size_t(W) * H * 3, 0.0f);
    const double sx = double(map.w) / whole.width(), sy = double(map.h) / whole.height();
    for (int y = 0; y < H; ++y) {
        const double v = std::clamp((origin.y() + y + 0.5) * sy - 0.5, 0.0, double(map.h - 1));
        const int y0 = int(v), y1 = std::min(y0 + 1, map.h - 1);
        const float fy = float(v - y0);
        for (int x = 0; x < W; ++x) {
            const double u = std::clamp((origin.x() + x + 0.5) * sx - 0.5, 0.0, double(map.w - 1));
            const int x0 = int(u), x1 = std::min(x0 + 1, map.w - 1);
            const float fx = float(u - x0);
            const float* a = map.rgb.data() + (size_t(y0) * map.w + x0) * 3;
            const float* b = map.rgb.data() + (size_t(y0) * map.w + x1) * 3;
            const float* c = map.rgb.data() + (size_t(y1) * map.w + x0) * 3;
            const float* d = map.rgb.data() + (size_t(y1) * map.w + x1) * 3;
            float* o = glow.data() + (size_t(y) * W + x) * 3;
            for (int k = 0; k < 3; ++k)
                o[k] = (a[k] * (1.0f - fx) + b[k] * fx) * (1.0f - fy) + (c[k] * (1.0f - fx) + d[k] * fx) * fy;
        }
    }
    return glow;
}

// Summen -> Bild (sRGB, vormultipliziert). Ablauf: Mittelwert, Entrauschen (mit Flächenfarbe und Normale;
// auch die Deckung, also die Schatten auf der Seite), Überstrahlen und Sternfilter, Tonwertkurve «PBR Neutral»
// (Khronos): Farben bis gut 0,76 unverändert, hellere weich verdichtet und zum Weiss hin entsättigt.
void resolve(const std::vector<float>& acc, int samples, QImage& image, const Post& post, std::vector<float>* glowOut = nullptr)
{
    const int W = image.width(), H = image.height();
    const size_t N = size_t(W) * H;
    const float inv = 1.0f / float(std::max(1, samples));
    const int S = 4 * RT_ACC_STRIDE;
    std::vector<float> col(N * 3), alb, nrm, alpha(N);
    for (size_t i = 0; i < N; ++i) {
        const float* a = acc.data() + i * S;
        for (int c = 0; c < 3; ++c)
            col[i * 3 + c] = std::max(0.0f, a[c] * inv);
        alpha[i] = std::clamp(a[3] * inv, 0.0f, 1.0f);
    }
    // Entrauschen erst bei gestreuten Abtastwerten (ein einzelner ist die ruhige Vorschau)
    if (post.denoise && samples >= 4 && denoiseAvailable()) {
        alb.resize(N * 3);
        nrm.resize(N * 3);
        for (size_t i = 0; i < N; ++i) {
            const float* a = acc.data() + i * S;
            for (int c = 0; c < 3; ++c) {
                alb[i * 3 + c] = std::clamp(a[4 + c] * inv, 0.0f, 1.0f);
                nrm[i * 3 + c] = std::clamp(a[8 + c] * inv, -1.0f, 1.0f);
            }
        }
        const std::vector<float> raw = col;
        denoise(W, H, col.data(), alb.data(), nrm.data(), true);
        // Glattes Glas (Diamant): Inneres grösstenteils ungeglättet lassen, sonst wird es breiig
        for (size_t i = 0; i < N; ++i) {
            const float spec = std::clamp(acc[i * S + 11] * inv, 0.0f, 1.0f) * 0.75f;
            if (spec > 0.0f)
                for (int c = 0; c < 3; ++c)
                    col[i * 3 + c] += (raw[i * 3 + c] - col[i * 3 + c]) * spec;
        }
        // Deckung (weiche Schatten auf der Seite) als Grauwertbild
        std::vector<float> a3(N * 3);
        bool soft = false;
        for (size_t i = 0; i < N; ++i) {
            a3[i * 3] = a3[i * 3 + 1] = a3[i * 3 + 2] = alpha[i];
            soft |= alpha[i] > 0.002f && alpha[i] < 0.998f;
        }
        if (soft && denoise(W, H, a3.data(), alb.data(), nrm.data(), false)) {
            for (size_t i = 0; i < N; ++i) {
                // Körper (Flächenfarbe vorhanden) behalten ihre Kante, nur die Seite wird geglättet
                const bool body = alb[i * 3] + alb[i * 3 + 1] + alb[i * 3 + 2] > 0.0f || alpha[i] > 0.998f;
                if (!body)
                    alpha[i] = std::clamp(a3[i * 3], 0.0f, 1.0f);
            }
        }
    }
    // Überstrahlen und Sternfilter: nur, was heller als Weiss ist
    std::vector<float> glow;
    if (post.glowMap)
        glow = sampleGlow(*post.glowMap, post.origin, post.whole, W, H);
    else if (post.bloom > 0.0 || post.glare > 0.0)
        glow = computeGlow(col, W, H, post);
    if (glowOut)
        *glowOut = glow;
    for (int y = 0; y < H; ++y) {
        auto* line = reinterpret_cast<QRgb*>(image.scanLine(y));
        for (int x = 0; x < W; ++x) {
            const size_t i = size_t(y) * W + x;
            float cr = col[i * 3], cg = col[i * 3 + 1], cb = col[i * 3 + 2];
            float al = alpha[i];
            // Selbst leuchtend und fast durchsichtig (Flamme): heller als die Deckung erlaubt ein vormultipliziertes
            // Bild nicht. Wie beim Schein deckt es dann so weit, wie es hell ist (über dunklem Grund wie Zugabe)
            if (const float e = std::max({cr, cg, cb}); e > al)
                al = std::min(1.0f, al + (1.0f - al) * std::min(1.0f, e - al));
            if (!glow.empty()) {
                const float gr = glow[i * 3], gg = glow[i * 3 + 1], gb = glow[i * 3 + 2];
                cr += gr, cg += gg, cb += gb;
                // Schein über die Seite hinaus: deckt so weit, wie er hell ist
                al = std::clamp(al + (1.0f - al) * std::min(1.0f, std::max({gr, gg, gb})), 0.0f, 1.0f);
            }
            if (al <= 0.0f) {
                line[x] = 0;
                continue;
            }
            cr /= al, cg /= al, cb /= al;
            toneMap(cr, cg, cb);
            const int r = int(std::lround(srgb(cr) * al * 255.0f));
            const int g = int(std::lround(srgb(cg) * al * 255.0f));
            const int b = int(std::lround(srgb(cb) * al * 255.0f));
            const int A = int(std::lround(al * 255.0f));
            line[x] = qRgba(std::min(r, A), std::min(g, A), std::min(b, A), A);
        }
    }
}

// Geräte je Faden (ein GPU-Zugang lebt im Faden, der ihn geöffnet hat)
struct DeviceSlot {
    std::unique_ptr<rt::Device> device;
    QString error;
    bool tried = false;
};

std::map<int, DeviceSlot>& threadDevices()
{
    thread_local std::map<int, DeviceSlot> devices;
    return devices;
}

DeviceSlot& slotFor(Backend b)
{
    DeviceSlot& s = threadDevices()[int(b)];
    if (!s.tried) {
        s.tried = true;
        QString err;
        switch (b) {
        case Backend::Cpu: s.device = rt::createCpuDevice(); break;
        case Backend::Cuda: s.device = rt::createCudaDevice(&err); break;
        case Backend::Auto: break;
        default: s.device = rt::createRhiDevice(b, &err); break;
        }
        if (!s.device)
            s.error = err.isEmpty() ? QCoreApplication::translate("vek::rt", "nicht verfügbar") : err;
    }
    return s;
}

} // namespace

double sdfCellSize(double pxPerMm, double extent)
{
    double h = 0.7 / std::max(pxPerMm, 1e-6);
    h = std::clamp(h, extent / 2500.0, extent / 120.0);
    h = std::max(h, 0.004);
    return std::pow(2.0, std::round(std::log2(h)));
}

QString backendName(Backend b)
{
    switch (b) {
    case Backend::Auto: return QObject::tr("Automatisch");
    case Backend::Cuda: return QStringLiteral("CUDA");
    case Backend::Vulkan: return QStringLiteral("Vulkan");
    case Backend::D3D12: return QStringLiteral("Direct3D 12");
    case Backend::D3D11: return QStringLiteral("Direct3D 11");
    case Backend::OpenGL: return QStringLiteral("OpenGL");
    case Backend::Metal: return QStringLiteral("Metal");
    case Backend::Cpu: return QObject::tr("CPU");
    }
    return {};
}

QList<Backend> candidateBackends()
{
#if defined(Q_OS_WIN)
    return {Backend::Cuda, Backend::Vulkan, Backend::D3D12, Backend::D3D11, Backend::OpenGL, Backend::Cpu};
#elif defined(Q_OS_MACOS)
    return {Backend::Metal, Backend::Cpu};
#else
    return {Backend::Cuda, Backend::Vulkan, Backend::OpenGL, Backend::Cpu};
#endif
}

bool backendAvailable(Backend b, QString* error)
{
    if (b == Backend::Auto)
        return true;
    DeviceSlot& s = slotFor(b);
    if (error)
        *error = s.error;
    return s.device != nullptr;
}

QString backendDevice(Backend b)
{
    DeviceSlot& s = slotFor(b);
    return s.device ? s.device->deviceName() : QString();
}

void releaseDevices()
{
    threadDevices().clear();
}

int defaultSamples(Quality q)
{
    switch (q) {
    case Quality::Draft: return 1;
    case Quality::Normal: return 16;
    case Quality::High: return 64;
    }
    return 16;
}

namespace {

// Ein Rechenweg mit hochgeladener Szene
struct Session {
    DeviceSlot* slot = nullptr;
    Backend backend = Backend::Cpu;
    QStringList notes;
    int batch = 1;
};

// Gerät wählen und die Szene hochladen; bei Fehler auf den nächsten Weg ausweichen
bool openSession(Backend wanted, const rt::Packed& pk, Session& s)
{
    QList<Backend> order;
    if (wanted == Backend::Auto)
        order = candidateBackends();
    else
        order = {wanted, Backend::Cpu};
    for (Backend b : order) {
        DeviceSlot& d = slotFor(b);
        if (!d.device) {
            if (b == wanted)
                s.notes << backendName(b) + QStringLiteral(": ") + d.error;
            continue;
        }
        // Automatisch: nachgebildete Grafikkarten überspringen, der CPU-Weg ist schneller
        if (wanted == Backend::Auto && d.device->isSoftware())
            continue;
        QString err;
        if (!d.device->upload(pk, &err)) {
            s.notes << backendName(b) + QStringLiteral(": ") + err;
            continue;
        }
        s.slot = &d;
        s.backend = b;
        s.batch = d.device->isGpu() ? 2 : 1 << 20;
        return true;
    }
    return false;
}

// Abtastwerte start .. start + count der Bildpunkte rect (Lage im ganzen Bild) zu acc addieren (rect.width() Bildpunkte
// je Zeile). false = abgebrochen (*cancelled) oder Fehler des Geräts (*error)
bool accumulate(Session& s, const RenderRequest& req, const QRect& rect, int start, int count, int total, std::vector<float>& acc,
                std::vector<float>& tileAcc, bool* cancelled, QString* error)
{
    const bool gpu = s.slot->device->isGpu();
    const int tile = gpu ? 512 : 256;
    tileAcc.resize(size_t(tile) * tile * 4 * RT_ACC_STRIDE);
    const int stride = rect.width();
    for (int ty = rect.top(); ty <= rect.bottom(); ty += tile) {
        for (int tx = rect.left(); tx <= rect.right(); tx += tile) {
            const int tw = std::min(tile, rect.right() + 1 - tx), th = std::min(tile, rect.bottom() + 1 - ty);
            for (int k = 0; k < count;) {
                if (req.cancel && req.cancel->load()) {
                    *cancelled = true;
                    return false;
                }
                const int n = std::min(s.batch, count - k);
                RtParams p{tx, ty, tw, th, start + k, n, 0, total};
                QElapsedTimer bt;
                bt.start();
                if (!s.slot->device->dispatch(p, tileAcc.data(), error))
                    return false;
                for (int y = 0; y < th; ++y) {
                    float* dst = acc.data() + (size_t(ty - rect.top() + y) * stride + (tx - rect.left())) * 4 * RT_ACC_STRIDE;
                    const float* src = tileAcc.data() + size_t(y) * tw * 4 * RT_ACC_STRIDE;
                    for (int i = 0; i < tw * 4 * RT_ACC_STRIDE; ++i)
                        dst[i] += src[i];
                }
                k += n;
                if (gpu) {
                    // je Aufruf etwa 40 ms (Windows bricht GPU-Aufrufe nach 2 s ab)
                    const double batchMs = bt.nsecsElapsed() / 1e6 / n;
                    s.batch = std::clamp(int(40.0 / std::max(batchMs, 0.01)), 1, 64);
                }
            }
        }
    }
    return true;
}

Post postFor(const RenderRequest& req)
{
    Post post;
    post.denoise = req.denoise;
    post.bloom = std::clamp(req.scene.camera.bloom / 100.0, 0.0, 2.0);
    post.glare = std::clamp(req.scene.camera.glare / 100.0, 0.0, 2.0);
    return post;
}

// render() samt dem Schein des fertigen Bildes (glowOut, linear; leer ohne Schein)
RenderResult renderImage(const RenderRequest& req, std::vector<float>* glowOut)
{
    RenderResult res;
    QElapsedTimer timer;
    timer.start();
    if (req.size.isEmpty() || req.area.isEmpty())
        return res;
    const int total = req.samples > 0 ? req.samples : defaultSamples(req.scene.quality);
    PackInput in{&req.scene, req.area, req.size, req.backdrop, req.backdropRect, req.pageColor, req.geometryPixel, req.volumes};
    const rt::Packed pk = pack(in, total);
    Session session;
    if (!openSession(req.backend, pk, session)) {
        res.error = session.notes.join(QStringLiteral("; "));
        return res;
    }
    res.backend = session.backend;
    const int W = req.size.width(), H = req.size.height();
    const Post post = postFor(req);
    std::vector<float> acc(size_t(W) * H * 4 * RT_ACC_STRIDE, 0.0f);
    std::vector<float> tileAcc;
    QImage image(W, H, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    // Durchgänge 1, 3, 12, … Abtastwerte: früh ein grobes Bild, dann feiner
    QList<int> passes;
    if (req.progress && total > 1) {
        int done = 0, step = 1;
        while (done < total) {
            const int n = std::min(step, total - done);
            passes << n;
            done += n;
            step *= 4;
        }
    } else {
        passes << total;
    }
    int done = 0;
    for (int pass : passes) {
        bool cancelled = false;
        QString err;
        if (!accumulate(session, req, QRect(0, 0, W, H), done, pass, total, acc, tileAcc, &cancelled, &err)) {
            if (cancelled) {
                res.cancelled = true;
                return res;
            }
            // Grafikkarte versagt: einmal auf die CPU ausweichen
            if (res.backend != Backend::Cpu) {
                RenderRequest cpu = req;
                cpu.backend = Backend::Cpu;
                RenderResult r = renderImage(cpu, glowOut);
                r.error = backendName(res.backend) + QStringLiteral(": ") + err;
                return r;
            }
            res.error = err;
            return res;
        }
        done += pass;
        if (req.progress && done < total) {
            resolve(acc, done, image, post);
            req.progress(image, done, total);
        }
    }
    resolve(acc, total, image, post, glowOut);
    if (req.aovs) {
        const size_t N = size_t(W) * H;
        const float inv = 1.0f / float(total);
        res.albedo.resize(N * 3);
        res.normal.resize(N * 3);
        for (size_t i = 0; i < N; ++i)
            for (int c = 0; c < 3; ++c) {
                res.albedo[i * 3 + c] = acc[i * 4 * RT_ACC_STRIDE + 4 + c] * inv;
                res.normal[i * 3 + c] = acc[i * 4 * RT_ACC_STRIDE + 8 + c] * inv;
            }
    }
    res.image = image;
    res.samples = total;
    res.milliseconds = timer.nsecsElapsed() / 1e6;
    if (!session.notes.isEmpty())
        res.error = session.notes.join(QStringLiteral("; "));
    return res;
}

} // namespace

RenderResult render(const RenderRequest& req)
{
    return renderImage(req, nullptr);
}

RenderResult renderTiles(const RenderRequest& req, const TileOptions& opt, const TileSink& sink)
{
    RenderResult res;
    QElapsedTimer timer;
    timer.start();
    if (req.size.isEmpty() || req.area.isEmpty())
        return res;
    const int W = req.size.width(), H = req.size.height();
    const QRect whole(0, 0, W, H);
    const QRect region = opt.region.isEmpty() ? whole : opt.region.intersected(whole);
    if (region.isEmpty())
        return res;
    const int total = req.samples > 0 ? req.samples : defaultSamples(req.scene.quality);
    const int T = std::max(16, opt.tile);
    const int margin = std::max(0, opt.margin);
    // Ganzes Bild in einer Kachel: genau wie render(), ohne Rand
    const bool single = region == whole && W <= T && H <= T;
    Post post = postFor(req);
    // Schein und Sternfilter aus einem verkleinerten Bild des Ganzen (höchstens 2 Megapixel, wie eine Vorschau)
    GlowMap glow;
    if (!single && (post.bloom > 0.0 || post.glare > 0.0)) {
        const double k = std::min(1.0, std::sqrt(2e6 / (double(W) * H)));
        RenderRequest proxy = req;
        proxy.size = QSize(std::max(1, int(std::lround(W * k))), std::max(1, int(std::lround(H * k))));
        proxy.samples = std::min(total, 16);
        proxy.progress = nullptr;
        proxy.geometryPixel = 0.0;
        const RenderResult pr = renderImage(proxy, &glow.rgb);
        if (pr.cancelled) {
            res.cancelled = true;
            return res;
        }
        glow.w = proxy.size.width();
        glow.h = proxy.size.height();
        post.glowMap = &glow;
        post.whole = req.size;
    }
    PackInput in{&req.scene, req.area, req.size, req.backdrop, req.backdropRect, req.pageColor, req.geometryPixel, req.volumes};
    const rt::Packed pk = pack(in, total);
    Session session;
    if (!openSession(req.backend, pk, session)) {
        res.error = session.notes.join(QStringLiteral("; "));
        return res;
    }
    res.backend = session.backend;
    std::vector<float> acc, tileAcc;
    const int nx = (region.width() + T - 1) / T, ny = (region.height() + T - 1) / T;
    for (int j = 0; j < ny; ++j) {
        for (int i = 0; i < nx; ++i) {
            const QRect tileRect = QRect(region.x() + i * T, region.y() + j * T, T, T).intersected(region);
            const QRect imageRect = single ? tileRect : tileRect.adjusted(-margin, -margin, margin, margin).intersected(whole);
            acc.assign(size_t(imageRect.width()) * imageRect.height() * 4 * RT_ACC_STRIDE, 0.0f);
            bool cancelled = false;
            QString err;
            if (!accumulate(session, req, imageRect, 0, total, total, acc, tileAcc, &cancelled, &err)) {
                if (cancelled) {
                    res.cancelled = true;
                    return res;
                }
                // Grafikkarte versagt: für den Rest auf die CPU ausweichen, diese Kachel neu
                if (session.backend == Backend::Cpu) {
                    res.error = err;
                    return res;
                }
                const QString note = backendName(session.backend) + QStringLiteral(": ") + err;
                session = Session();
                if (!openSession(Backend::Cpu, pk, session)) {
                    res.error = note;
                    return res;
                }
                session.notes << note;
                res.backend = Backend::Cpu;
                acc.assign(acc.size(), 0.0f);
                if (!accumulate(session, req, imageRect, 0, total, total, acc, tileAcc, &cancelled, &err)) {
                    res.cancelled = cancelled;
                    res.error = cancelled ? QString() : err;
                    return res;
                }
            }
            QImage image(imageRect.size(), QImage::Format_ARGB32_Premultiplied);
            post.origin = imageRect.topLeft();
            resolve(acc, total, image, post);
            if (!sink(image, imageRect, tileRect)) {
                res.cancelled = true;
                return res;
            }
            if (opt.progress)
                opt.progress(double(j * nx + i + 1) / (nx * ny));
        }
    }
    res.samples = total;
    res.milliseconds = timer.nsecsElapsed() / 1e6;
    if (!session.notes.isEmpty())
        res.error = session.notes.join(QStringLiteral("; "));
    return res;
}

} // namespace vek::d3
