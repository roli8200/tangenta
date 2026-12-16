#include "Print3D.h"

#include "Vectorizer.h"

#include <QElapsedTimer>
#include <QHash>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>

namespace vek::d3 {

namespace {

// Rand um eine Kante (Bildpunkte), in dem Körper und Rest aus ihrer Umgebung fortgesetzt werden
constexpr int kReach = 2;

// Summe über ein (2r+1)-Quadrat, getrennt in Zeilen und Spalten (Ränder wiederholt)
std::vector<int> boxSum(const std::vector<std::uint8_t>& in, int w, int h, int r)
{
    std::vector<int> rows(in.size()), out(in.size());
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            int s = 0;
            for (int d = -r; d <= r; ++d)
                s += in[size_t(y) * w + std::clamp(x + d, 0, w - 1)];
            rows[size_t(y) * w + x] = s;
        }
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            int s = 0;
            for (int d = -r; d <= r; ++d)
                s += rows[size_t(std::clamp(y + d, 0, h - 1)) * w + x];
            out[size_t(y) * w + x] = s;
        }
    return out;
}

QRgb opaque(QRgb premultiplied)
{
    const int a = qAlpha(premultiplied);
    if (a == 0)
        return 0;
    if (a == 255)
        return premultiplied | 0xff000000u;
    const QRgb u = qUnpremultiply(premultiplied);
    return qRgb(qRed(u), qGreen(u), qBlue(u));
}

// Kachel in Körper (in der Silhouette, deckend) und Rest (Schatten, Schein …) teilen. cov = Deckung durch die Körper
// je Bildpunkt von image (0 .. full). Wo die Kante durch einen Bildpunkt geht, mischt das Bild Körper und Seite: dort
// setzen beide Ebenen ihre reinen Nachbarn fort, die Vektorkante entscheidet dann in der Ausgabe.
void split(const QImage& image, const QRect& imageRect, const QRect& tileRect, const std::vector<std::uint8_t>& cov, int full, PrintTile& t)
{
    const int iw = imageRect.width(), ih = imageRect.height();
    auto C = [&](int x, int y) { return int(cov[size_t(std::clamp(y, 0, ih - 1)) * iw + std::clamp(x, 0, iw - 1)]); };
    // reine Körper- bzw. Seitenpunkte: samt den vier Nachbarn ganz gedeckt bzw. ganz frei
    std::vector<std::uint8_t> inCore(size_t(iw) * ih), outCore(size_t(iw) * ih), touched(size_t(iw) * ih), partial(size_t(iw) * ih);
    for (int y = 0; y < ih; ++y)
        for (int x = 0; x < iw; ++x) {
            const int c = C(x, y);
            const size_t i = size_t(y) * iw + x;
            inCore[i] = c == full && C(x - 1, y) == full && C(x + 1, y) == full && C(x, y - 1) == full && C(x, y + 1) == full;
            outCore[i] = c == 0 && C(x - 1, y) == 0 && C(x + 1, y) == 0 && C(x, y - 1) == 0 && C(x, y + 1) == 0;
            touched[i] = c > 0;
            partial[i] = c < full;
        }
    const std::vector<int> nearBody = boxSum(touched, iw, ih, kReach);
    const std::vector<int> nearFree = boxSum(partial, iw, ih, kReach);
    // Körper rechts und unten einen Bildpunkt über die Kachel hinaus (aus dem Rand des Bildes)
    const QRect bodyRect = tileRect.adjusted(0, 0, 1, 1).intersected(imageRect);
    const int bw = bodyRect.width(), bh = bodyRect.height();
    const int ox = bodyRect.x() - imageRect.x(), oy = bodyRect.y() - imageRect.y();
    const int rx = tileRect.x() - bodyRect.x(), ry = tileRect.y() - bodyRect.y();
    const int tw = tileRect.width(), th = tileRect.height();
    QImage body(bw, bh, QImage::Format_RGB32);
    QImage rest(tw, th, QImage::Format_ARGB32_Premultiplied);
    std::vector<std::uint8_t> bodySet(size_t(bw) * bh, 0);
    bool anyBody = false, anyRest = false;
    double sum[3] = {0, 0, 0};
    double count = 0;
    for (int by = 0; by < bh; ++by) {
        const int y = oy + by;
        const QRgb* src = reinterpret_cast<const QRgb*>(image.constScanLine(y));
        QRgb* b = reinterpret_cast<QRgb*>(body.scanLine(by));
        const int ty = by - ry;
        QRgb* r = ty >= 0 && ty < th ? reinterpret_cast<QRgb*>(rest.scanLine(ty)) : nullptr;
        for (int bx = 0; bx < bw; ++bx) {
            const int x = ox + bx;
            const size_t i = size_t(y) * iw + x;
            const QRgb R = src[x];
            QRgb bv = 0, rv = 0;
            bool bset = false;
            if (inCore[i] && nearFree[i] == 0) {
                // tief im Körper
                bv = opaque(R);
                bset = qAlpha(R) > 0;
            } else if (outCore[i] && nearBody[i] == 0) {
                // frei auf der Seite
                rv = R;
            } else {
                // an der Kante: reine Nachbarn im Umkreis mitteln (vormultipliziert)
                double in[4] = {0, 0, 0, 0}, out[4] = {0, 0, 0, 0};
                int nOut = 0;
                for (int dy = -kReach; dy <= kReach; ++dy) {
                    const int yy = y + dy;
                    if (yy < 0 || yy >= ih)
                        continue;
                    const QRgb* line = reinterpret_cast<const QRgb*>(image.constScanLine(yy));
                    for (int dx = -kReach; dx <= kReach; ++dx) {
                        const int xx = x + dx;
                        if (xx < 0 || xx >= iw)
                            continue;
                        const size_t j = size_t(yy) * iw + xx;
                        const QRgb q = line[xx];
                        if (inCore[j]) {
                            in[0] += qRed(q), in[1] += qGreen(q), in[2] += qBlue(q), in[3] += qAlpha(q);
                        } else if (outCore[j]) {
                            out[0] += qRed(q), out[1] += qGreen(q), out[2] += qBlue(q), out[3] += qAlpha(q);
                            ++nOut;
                        }
                    }
                }
                if (inCore[i]) {
                    bv = opaque(R);
                    bset = qAlpha(R) > 0;
                } else if (nearBody[i] > 0) {
                    if (in[3] > 0.0) {
                        auto ch = [&](int k) { return std::clamp(int(std::lround(in[k] / in[3] * 255.0)), 0, 255); };
                        bv = qRgb(ch(0), ch(1), ch(2));
                        bset = true;
                    } else if (qAlpha(R) > 0) {
                        // schmale Stelle ohne reinen Körperpunkt in der Nähe
                        bv = opaque(R);
                        bset = true;
                    }
                }
                if (outCore[i])
                    rv = R;
                else if (nOut > 0)
                    rv = qRgba(int(std::lround(out[0] / nOut)), int(std::lround(out[1] / nOut)), int(std::lround(out[2] / nOut)),
                               int(std::lround(out[3] / nOut)));
            }
            if (bset) {
                b[bx] = bv;
                bodySet[size_t(by) * bw + bx] = 1;
                sum[0] += qRed(bv), sum[1] += qGreen(bv), sum[2] += qBlue(bv);
                ++count;
            }
            anyBody |= cov[i] > 0;
            const int tx = bx - rx;
            if (r && tx >= 0 && tx < tw) {
                r[tx] = rv;
                anyRest |= qAlpha(rv) > 0;
            }
        }
    }
    if (anyBody && count > 0) {
        // Ausserhalb der Kante (wird beschnitten): eine ruhige Fläche, die sich gut packen lässt
        const QRgb fill = qRgb(int(sum[0] / count), int(sum[1] / count), int(sum[2] / count));
        for (int by = 0; by < bh; ++by) {
            QRgb* b = reinterpret_cast<QRgb*>(body.scanLine(by));
            for (int bx = 0; bx < bw; ++bx)
                if (!bodySet[size_t(by) * bw + bx])
                    b[bx] = fill;
        }
        t.body = body;
        t.bodyRect = bodyRect;
    }
    if (anyRest)
        t.rest = rest;
}

bool anyAlpha(const QImage& image)
{
    for (int y = 0; y < image.height(); ++y) {
        const QRgb* line = reinterpret_cast<const QRgb*>(image.constScanLine(y));
        for (int x = 0; x < image.width(); ++x)
            if (qAlpha(line[x]) > 0)
                return true;
    }
    return false;
}

} // namespace

bool silhouetteApplies(const Scene& scene)
{
    // Tiefenschärfe macht die Kanten weich (bei Parallelprojektion gibt es keine)
    if (!scene.camera.orthographic && scene.camera.aperture > 0.0)
        return false;
    const QList<bool> visible = visibleBodies(scene);
    for (qsizetype i = 0; i < scene.bodies.size(); ++i)
        if (visible.value(i, true) && scene.bodies[i].geometry.shape != Shape::Fire)
            return true;
    return false;
}

Scene maskScene(const Scene& scene)
{
    // Nur was die Lage der Körper nicht ändert: ohne Schatten auf der Seite, Schein, Tiefenschärfe; Licht, Glas und
    // Umgebungsverdeckung kosten nur Zeit (die Deckung eines Treffers ist immer 1). Feuer: RenderRequest::volumes.
    Scene s = scene;
    s.environment.groundShadow = false;
    s.environment.occlusion = false;
    s.camera.bloom = 0.0;
    s.camera.glare = 0.0;
    s.camera.aperture = 0.0;
    s.lights.clear();
    s.mutualShadows = false;
    for (Body& b : s.bodies)
        for (Part& p : b.parts) {
            p.material.transparency = 0.0;
            p.material.reflection = 0.0;
            p.material.translucency = 0.0;
        }
    return s;
}

PrintResult renderPrint(const RenderRequest& req, const PrintOptions& opt, const std::function<bool(PrintTile&&)>& sink)
{
    PrintResult out;
    const int W = req.size.width(), H = req.size.height();
    if (W <= 0 || H <= 0 || req.area.isEmpty())
        return out;
    const double mmX = req.area.width() / W, mmY = req.area.height() / H;
    bool clip = opt.silhouette && silhouetteApplies(req.scene);
    auto part = [&opt](double base, double span) {
        return std::function<void(double)>([&opt, base, span](double f) {
            if (opt.progress)
                opt.progress(base + span * f);
        });
    };

    // 1. Maske der Körper: ein Abtastwert in der Mitte jedes Maskenpunkts, doppelt so fein wie das Bild (bei sehr
    //    grossen Bildern gleich fein oder gröber), mit derselben Geometrie (Distanzfeld, Trefferschwelle) wie das Bild
    int up = 1, down = 1;
    QRect maskRect;
    std::vector<char> bits;
    if (clip) {
        const double pixels = double(W) * H;
        if (pixels * 4.0 <= opt.maxMaskPixels)
            up = 2;
        else if (pixels > opt.maxMaskPixels)
            down = int(std::ceil(std::sqrt(pixels / opt.maxMaskPixels)));
        const int MW = (W * up + down - 1) / down, MH = (H * up + down - 1) / down;
        RenderRequest m = req;
        m.scene = maskScene(req.scene);
        m.size = QSize(MW, MH);
        m.area = QRectF(req.area.topLeft(), QSizeF(MW * mmX * down / up, MH * mmY * down / up));
        m.samples = 1;
        m.denoise = false;
        m.volumes = false;
        m.backdrop = QImage();
        m.backdropRect = QRectF();
        m.progress = nullptr;
        m.geometryPixel = req.geometryPixel > 0.0 ? req.geometryPixel : std::min(mmX, mmY);
        // nur um die Körper (konvexe Hülle der projizierten Körper)
        QRect region(0, 0, MW, MH);
        const QRectF hull = layout(m.scene).outline(m.scene, false).boundingRect();
        if (!hull.isEmpty()) {
            const double sx = MW / m.area.width(), sy = MH / m.area.height();
            const QRect r(QPoint(int(std::floor((hull.left() - m.area.left()) * sx)) - 4, int(std::floor((hull.top() - m.area.top()) * sy)) - 4),
                          QPoint(int(std::ceil((hull.right() - m.area.left()) * sx)) + 4, int(std::ceil((hull.bottom() - m.area.top()) * sy)) + 4));
            region = r.intersected(region);
        }
        if (region.isEmpty()) {
            clip = false;
        } else {
            maskRect = region;
            bits.assign(size_t(region.width()) * region.height(), 0);
            TileOptions to;
            to.tile = std::max(256, opt.tile);
            to.margin = 0;
            to.region = region;
            to.progress = part(0.0, 0.15);
            const RenderResult mr = renderTiles(m, to, [&](const QImage& image, const QRect& imageRect, const QRect& tileRect) {
                for (int y = tileRect.top(); y <= tileRect.bottom(); ++y) {
                    const QRgb* line = reinterpret_cast<const QRgb*>(image.constScanLine(y - imageRect.top()));
                    char* dst = bits.data() + size_t(y - region.top()) * region.width();
                    for (int x = tileRect.left(); x <= tileRect.right(); ++x)
                        dst[x - region.left()] = qAlpha(line[x - imageRect.left()]) >= 128 ? 1 : 0;
                }
                return true;
            });
            if (mr.cancelled || mr.samples == 0) {
                out.render = mr;
                return out;
            }
            if (std::find(bits.begin(), bits.end(), 1) == bits.end()) {
                clip = false;
            } else {
                // Umriss mit Potrace: Maskenpunkte -> Szenenebene
                const QPainterPath traced = trace::maskOutline(bits, region.width(), region.height());
                const QTransform toScene = QTransform::fromTranslate(region.left(), region.top())
                                           * QTransform::fromScale(m.area.width() / MW, m.area.height() / MH)
                                           * QTransform::fromTranslate(m.area.left(), m.area.top());
                out.silhouette = toScene.map(traced);
                out.silhouette.setFillRule(Qt::WindingFill);
                out.maskScale = double(up) / down;
            }
        }
    }

    // Deckung eines Bildpunkts durch die Körper laut Maske (0 .. full)
    const int full = up * up;
    auto coverage = [&](int px, int py) {
        if (down > 1) {
            const int mx = px / down - maskRect.left(), my = py / down - maskRect.top();
            return mx >= 0 && my >= 0 && mx < maskRect.width() && my < maskRect.height() && bits[size_t(my) * maskRect.width() + mx] ? 1 : 0;
        }
        int c = 0;
        for (int j = 0; j < up; ++j) {
            const int my = py * up + j - maskRect.top();
            if (my < 0 || my >= maskRect.height())
                continue;
            for (int i = 0; i < up; ++i) {
                const int mx = px * up + i - maskRect.left();
                if (mx >= 0 && mx < maskRect.width())
                    c += bits[size_t(my) * maskRect.width() + mx];
            }
        }
        return c;
    };

    // 2. Bild in Kacheln; je Kachel Körper und Rest trennen
    TileOptions to;
    to.tile = opt.tile;
    to.margin = 32;
    to.progress = clip ? part(0.15, 0.85) : part(0.0, 1.0);
    std::vector<std::uint8_t> cov;
    out.render = renderTiles(req, to, [&](const QImage& image, const QRect& imageRect, const QRect& tileRect) {
        PrintTile t;
        t.rect = tileRect;
        if (clip) {
            cov.resize(size_t(imageRect.width()) * imageRect.height());
            for (int y = 0; y < imageRect.height(); ++y)
                for (int x = 0; x < imageRect.width(); ++x)
                    cov[size_t(y) * imageRect.width() + x] = std::uint8_t(coverage(imageRect.x() + x, imageRect.y() + y));
            split(image, imageRect, tileRect, cov, full, t);
        } else {
            t.rest = image.copy(tileRect.translated(-imageRect.topLeft()));
            if (!anyAlpha(t.rest))
                t.rest = QImage();
        }
        ++out.tiles;
        return sink(std::move(t));
    });
    if (!clip) {
        out.silhouette = QPainterPath();
        out.maskScale = 0.0;
    }
    return out;
}

// --- Vektorausgabe (vereinfacht) ---------------------------------------------------------------------------------

namespace {

double toSrgb(double c)
{
    c = std::clamp(c, 0.0, 1.0);
    return c <= 0.0031308 ? 12.92 * c : 1.055 * std::pow(c, 1.0 / 2.4) - 0.055;
}

double toLinear(int c)
{
    const double v = c / 255.0;
    return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
}

// Normale auf eine Facette runden: Breitenkreise alle 8°, je Kreis so viele Felder, dass sie etwa 8° breit sind.
// Liefert die Nummer der Facette (-1 = keine Normale) und ihre Mitte
int facetOf(const float* n, Vec3* center)
{
    const double len = std::sqrt(double(n[0]) * n[0] + double(n[1]) * n[1] + double(n[2]) * n[2]);
    if (len < 1e-4)
        return -1;
    const double step = 8.0 * M_PI / 180.0;
    const double elevation = std::asin(std::clamp(n[2] / len, -1.0, 1.0));
    const int ei = int(std::lround(elevation / step));
    const double ec = ei * step;
    const int ring = std::max(1, int(std::lround(2.0 * M_PI * std::cos(ec) / step)));
    double azimuth = std::atan2(double(n[1]), double(n[0]));
    if (azimuth < 0.0)
        azimuth += 2.0 * M_PI;
    const int ai = int(std::lround(azimuth / (2.0 * M_PI) * ring)) % ring;
    const double ac = ai * 2.0 * M_PI / ring;
    *center = {std::cos(ec) * std::cos(ac), std::cos(ec) * std::sin(ac), std::sin(ec)};
    return (ei + 64) * 1024 + ai;
}

// Zusammenhängende Flecken unter minArea Bildpunkten dem häufigsten Nachbarn zuschlagen (Rauschen der Normale)
void absorbSpeckles(std::vector<int>& label, int w, int h, int minArea)
{
    std::vector<int> comp(label.size(), -1);
    std::vector<int> stack, members;
    for (int pass = 0; pass < 3; ++pass) {
        std::fill(comp.begin(), comp.end(), -1);
        bool changed = false;
        int next = 0;
        for (int start = 0; start < w * h; ++start) {
            if (label[size_t(start)] < 0 || comp[size_t(start)] >= 0)
                continue;
            const int l = label[size_t(start)];
            members.clear();
            stack.assign(1, start);
            comp[size_t(start)] = next;
            while (!stack.empty()) {
                const int i = stack.back();
                stack.pop_back();
                members.push_back(i);
                const int x = i % w, y = i / w;
                const int nb[4] = {x > 0 ? i - 1 : -1, x + 1 < w ? i + 1 : -1, y > 0 ? i - w : -1, y + 1 < h ? i + w : -1};
                for (int j : nb)
                    if (j >= 0 && comp[size_t(j)] < 0 && label[size_t(j)] == l) {
                        comp[size_t(j)] = next;
                        stack.push_back(j);
                    }
            }
            ++next;
            std::map<int, int> around;
            int edge = 0; // Bildpunkte am Rand des Flecks
            for (int i : members) {
                const int x = i % w, y = i / w;
                const int nb[4] = {x > 0 ? i - 1 : -1, x + 1 < w ? i + 1 : -1, y > 0 ? i - w : -1, y + 1 < h ? i + w : -1};
                bool border = false;
                for (int j : nb)
                    if (j >= 0 && label[size_t(j)] >= 0 && label[size_t(j)] != l) {
                        ++around[label[size_t(j)]];
                        border = true;
                    }
                edge += border;
            }
            // Klein oder nur ein Streifen von ein, zwei Bildpunkten (Übergang an einer Kante zwischen zwei Flächen)
            const bool small = int(members.size()) < minArea || edge >= int(members.size()) * 0.85;
            if (!small || around.empty())
                continue;
            const int to = std::max_element(around.begin(), around.end(), [](const auto& a, const auto& b) { return a.second < b.second; })->first;
            for (int i : members)
                label[size_t(i)] = to;
            changed = true;
        }
        if (!changed)
            break;
    }
}

// Umriss der Bildpunkte mit label == l, um einen Bildpunkt erweitert (Nachbarflächen überlappen: keine Fugen)
QPainterPath outlineOf(const std::vector<int>& label, int w, int h, int l, const QRect& box)
{
    const QRect r = box.adjusted(-1, -1, 1, 1).intersected(QRect(0, 0, w, h));
    std::vector<char> m(size_t(r.width()) * r.height(), 0);
    for (int y = r.top(); y <= r.bottom(); ++y)
        for (int x = r.left(); x <= r.right(); ++x) {
            const size_t i = size_t(y) * w + x;
            const bool on = label[i] == l || (x > 0 && label[i - 1] == l) || (x + 1 < w && label[i + 1] == l)
                            || (y > 0 && label[i - size_t(w)] == l) || (y + 1 < h && label[i + size_t(w)] == l);
            m[size_t(y - r.top()) * r.width() + (x - r.left())] = on ? 1 : 0;
        }
    return trace::maskOutline(m, r.width(), r.height()).translated(r.topLeft());
}

} // namespace

bool vectorApplies(const Scene& scene)
{
    if (!scene.camera.orthographic && scene.camera.aperture > 0.0)
        return false;
    const QList<bool> visible = visibleBodies(scene);
    bool solid = false;
    for (qsizetype i = 0; i < scene.bodies.size(); ++i) {
        const Body& b = scene.bodies[i];
        if (b.geometry.shape == Shape::Fire)
            return false;
        if (!visible.value(i, true))
            continue;
        solid = true;
        for (const Part& p : b.parts)
            if (p.material.transparency > 0.0 || p.material.reflection > 0.0)
                return false;
    }
    return solid;
}

VectorResult renderVector(const RenderRequest& req, double maxPixels)
{
    VectorResult out;
    QElapsedTimer timer;
    timer.start();
    if (req.size.isEmpty() || req.area.isEmpty())
        return out;
    const double k = std::min(1.0, std::sqrt(maxPixels / (double(req.size.width()) * req.size.height())));
    const int W = std::max(1, int(std::lround(req.size.width() * k))), H = std::max(1, int(std::lround(req.size.height() * k)));
    const QTransform toScene = QTransform::fromScale(req.area.width() / W, req.area.height() / H)
                               * QTransform::fromTranslate(req.area.left(), req.area.top());

    // 1. Erster Treffer je Bildpunkt (Mitte): Deckung, Flächenfarbe, Normale
    RenderRequest f = req;
    f.scene = maskScene(req.scene);
    f.size = QSize(W, H);
    f.samples = 1;
    f.denoise = false;
    f.volumes = false;
    f.aovs = true;
    f.backdrop = QImage();
    f.backdropRect = QRectF();
    f.progress = nullptr;
    f.geometryPixel = 0.0;
    RenderResult fr = render(f);
    out.render = fr;
    out.render.image = QImage();
    out.render.albedo.clear();
    out.render.normal.clear();
    if (fr.cancelled || fr.image.isNull() || fr.albedo.empty())
        return out;
    const size_t N = size_t(W) * H;
    std::vector<char> inside(N, 0);
    bool any = false;
    for (int y = 0; y < H; ++y) {
        const QRgb* line = reinterpret_cast<const QRgb*>(fr.image.constScanLine(y));
        for (int x = 0; x < W; ++x)
            any |= (inside[size_t(y) * W + x] = qAlpha(line[x]) >= 128 ? 1 : 0) != 0;
    }
    if (!any)
        return out;
    out.silhouette = toScene.map(trace::maskOutline(inside, W, H));
    out.silhouette.setFillRule(Qt::WindingFill);

    // 2. Facetten schattieren: diffus mit den Lichtern der Szene, dazu Umgebungslicht (von oben etwas heller)
    struct Lamp {
        Vec3 dir;
        double rgb[3];
    };
    QList<Lamp> lamps;
    for (const Light& l : req.scene.lights) {
        if (l.intensity <= 0.0)
            continue;
        const Color c = l.shownColor();
        const double s = l.intensity / 100.0;
        lamps << Lamp{l.direction(), {toLinear(c.r) * s, toLinear(c.g) * s, toLinear(c.b) * s}};
    }
    const double ambient = 0.22 + 0.6 * std::clamp(req.scene.environment.ambient / 100.0, 0.0, 2.0);
    std::vector<int> label(N, -1);
    QHash<QRgb, int> index;
    QList<QRgb> colors;
    for (size_t i = 0; i < N; ++i) {
        if (!inside[i])
            continue;
        Vec3 n;
        if (facetOf(fr.normal.data() + i * 3, &n) < 0)
            n = {0.0, 0.0, 1.0};
        const double sky = ambient * (0.75 + 0.25 * n.z);
        double light[3] = {sky, sky, sky};
        for (const Lamp& l : std::as_const(lamps)) {
            const double d = std::max(0.0, n.x * l.dir.x + n.y * l.dir.y + n.z * l.dir.z);
            for (int c = 0; c < 3; ++c)
                light[c] += d * l.rgb[c];
        }
        int rgb[3];
        for (int c = 0; c < 3; ++c) {
            // Flächenfarbe in 32 Stufen: Muster und Bilder zerfallen nicht in unzählige Flächen
            const double a = std::round(std::clamp(double(fr.albedo[i * 3 + c]), 0.0, 1.0) * 31.0) / 31.0;
            rgb[c] = int(std::lround(toSrgb(a * light[c]) * 255.0));
        }
        const QRgb color = qRgb(rgb[0], rgb[1], rgb[2]);
        auto it = index.constFind(color);
        if (it == index.constEnd()) {
            it = index.insert(color, int(colors.size()));
            colors << color;
        }
        label[i] = *it;
    }
    absorbSpeckles(label, W, H, std::max(6, int(N / 40000)));

    // 3. Je Farbe eine Fläche, grosse zuerst (kleine liegen darüber)
    std::vector<int> count(colors.size(), 0);
    std::vector<QRect> boxes(colors.size());
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            const int l = label[size_t(y) * W + x];
            if (l < 0)
                continue;
            ++count[size_t(l)];
            boxes[size_t(l)] = boxes[size_t(l)].united(QRect(x, y, 1, 1));
        }
    QList<int> order;
    for (int l = 0; l < int(colors.size()); ++l)
        if (count[size_t(l)] > 0)
            order << l;
    std::sort(order.begin(), order.end(), [&](int a, int b) { return count[size_t(a)] > count[size_t(b)]; });
    for (int l : std::as_const(order)) {
        if (req.cancel && req.cancel->load()) {
            out.render.cancelled = true;
            return out;
        }
        QPainterPath p = toScene.map(outlineOf(label, W, H, l, boxes[size_t(l)]));
        p.setFillRule(Qt::WindingFill);
        out.faces << VectorFace{p, QColor::fromRgb(colors[l])};
    }

    // 4. Schatten auf der Seite: weiche Deckung in kleinem Raster, drei Stufen als halb durchsichtige Flächen
    if (req.scene.environment.groundShadow && req.scene.environment.shadowOpacity > 0.0) {
        const double ks = std::min(1.0, std::sqrt(0.4e6 / (double(W) * H)));
        RenderRequest sh = req;
        sh.scene.camera.bloom = 0.0;
        sh.scene.camera.glare = 0.0;
        sh.size = QSize(std::max(1, int(std::lround(W * ks))), std::max(1, int(std::lround(H * ks))));
        sh.samples = 16;
        sh.volumes = false;
        sh.aovs = false;
        sh.progress = nullptr;
        sh.geometryPixel = 0.0;
        const RenderResult sr = render(sh);
        if (sr.cancelled) {
            out.render.cancelled = true;
            return out;
        }
        if (!sr.image.isNull()) {
            const int sw = sr.image.width(), shh = sr.image.height();
            std::vector<double> A(size_t(sw) * shh);
            std::vector<char> body(A.size());
            double top = 0.0;
            for (int y = 0; y < shh; ++y)
                for (int x = 0; x < sw; ++x) {
                    const size_t i = size_t(y) * sw + x;
                    const int fx = std::min(W - 1, int((x + 0.5) * W / sw)), fy = std::min(H - 1, int((y + 0.5) * H / shh));
                    body[i] = inside[size_t(fy) * W + fx];
                    A[i] = body[i] ? 1.0 : qAlpha(sr.image.pixel(x, y)) / 255.0;
                    if (!body[i])
                        top = std::max(top, A[i]);
                }
            // Rauschen der weichen Schatten glätten (sonst werden die Stufen zackig): dreimal ein 5er-Kasten, nur über die
            // Seite (die Körper zählen nicht mit, sonst bekämen sie einen grauen Hof)
            for (int pass = 0; pass < 3; ++pass) {
                std::vector<double> tmp(A.size()), wt(A.size());
                for (int y = 0; y < shh; ++y)
                    for (int x = 0; x < sw; ++x) {
                        double sum = 0.0, n = 0.0;
                        for (int d = -2; d <= 2; ++d) {
                            const size_t j = size_t(y) * sw + std::clamp(x + d, 0, sw - 1);
                            if (!body[j]) {
                                sum += A[j];
                                n += 1.0;
                            }
                        }
                        tmp[size_t(y) * sw + x] = sum;
                        wt[size_t(y) * sw + x] = n;
                    }
                for (int y = 0; y < shh; ++y)
                    for (int x = 0; x < sw; ++x) {
                        double sum = 0.0, n = 0.0;
                        for (int d = -2; d <= 2; ++d) {
                            const size_t j = size_t(std::clamp(y + d, 0, shh - 1)) * sw + x;
                            sum += tmp[j];
                            n += wt[j];
                        }
                        const size_t i = size_t(y) * sw + x;
                        A[i] = body[i] ? 1.0 : (n > 0.0 ? sum / n : 0.0);
                    }
            }
            top = 0.0;
            for (size_t i = 0; i < A.size(); ++i)
                if (!body[i])
                    top = std::max(top, A[i]);
            if (top > 0.04) {
                const QTransform shadowToScene = QTransform::fromScale(req.area.width() / sw, req.area.height() / shh)
                                                 * QTransform::fromTranslate(req.area.left(), req.area.top());
                const double levels[3] = {0.15, 0.45, 0.75};
                double below = 0.0; // Deckung, die die Stufen darunter schon geben
                for (int s = 0; s < 3; ++s) {
                    const double t = top * levels[s], t2 = s < 2 ? top * levels[s + 1] : 2.0;
                    std::vector<char> m(A.size(), 0);
                    double sum = 0.0;
                    int n = 0;
                    for (size_t i = 0; i < A.size(); ++i) {
                        m[i] = A[i] >= t ? 1 : 0;
                        if (m[i] && !body[i] && A[i] < t2) {
                            sum += A[i];
                            ++n;
                        }
                    }
                    if (n == 0)
                        continue;
                    const double level = sum / n;
                    const double opacity = std::clamp(1.0 - (1.0 - level) / std::max(1e-6, 1.0 - below), 0.0, 1.0);
                    below = level;
                    QPainterPath p = shadowToScene.map(trace::maskOutline(m, sw, shh));
                    p.setFillRule(Qt::WindingFill);
                    out.shadow << VectorFace{p, QColor(0, 0, 0, int(std::lround(opacity * 255.0)))};
                }
            }
        }
    }
    out.render.milliseconds = timer.nsecsElapsed() / 1e6;
    return out;
}

} // namespace vek::d3
