#include "ImageExpand.h"

#include "CurveObject.h"
#include "ImageObject.h"

#include <QLocale>
#include <QObject>
#include <QPainter>
#include <QPolygonF>

#include <algorithm>
#include <cmath>
#include <map>
#include <vector>

namespace vek::expand {

namespace {

QMarginsF positive(double left, double top, double right, double bottom)
{
    auto p = [](double v) { return v > 1e-6 ? v : 0.0; };
    return {p(left), p(top), p(right), p(bottom)};
}

double axisScale(const QTransform& t, bool x)
{
    const double s = x ? std::hypot(t.m11(), t.m12()) : std::hypot(t.m21(), t.m22());
    return s > 1e-9 ? s : 1.0;
}

QString mm(double v)
{
    QString s = QLocale().toString(v, 'f', 1);
    if (s.endsWith(QLatin1String(",0")) || s.endsWith(QLatin1String(".0")))
        s.chop(2);
    return s;
}

} // namespace

QMarginsF toCover(const QSizeF& size, const QTransform& transform, const QRectF& docRect)
{
    bool invertible = false;
    const QTransform inv = transform.inverted(&invertible);
    if (!invertible || docRect.isEmpty())
        return {};
    const QRectF need = inv.map(QPolygonF(docRect)).boundingRect();
    return positive(-need.left(), -need.top(), need.right() - size.width(), need.bottom() - size.height());
}

QMarginsF toFrame(const ImageObject& image)
{
    const QRectF frame = CurveObject::toPainterPath(image.frame()).boundingRect();
    if (frame.isEmpty())
        return {};
    return positive(-frame.left(), -frame.top(), frame.right() - image.size().width(), frame.bottom() - image.size().height());
}

QMarginsF toPageEdge(const QSizeF& size, const QTransform& transform, const QSizeF& page, double bleed, double reach)
{
    const QRectF placed = transform.mapRect(QRectF(QPointF(0, 0), size));
    QRectF target = placed;
    // Nur Seiten, die schon nahe am Seitenrand liegen: dort bis Seitenrand + Anschnitt
    if (placed.left() <= reach)
        target.setLeft(std::min(placed.left(), -bleed));
    if (placed.top() <= reach)
        target.setTop(std::min(placed.top(), -bleed));
    if (placed.right() >= page.width() - reach)
        target.setRight(std::max(placed.right(), page.width() + bleed));
    if (placed.bottom() >= page.height() - reach)
        target.setBottom(std::max(placed.bottom(), page.height() + bleed));
    return toCover(size, transform, target);
}

QMarginsF toAspect(const QSizeF& size, double aspect)
{
    if (size.isEmpty() || aspect <= 0)
        return {};
    const double now = size.width() / size.height();
    if (now < aspect) {
        const double extra = size.height() * aspect - size.width();
        return {extra / 2, 0, extra / 2, 0};
    }
    const double extra = size.width() / aspect - size.height();
    return {0, extra / 2, 0, extra / 2};
}

QMarginsF toDocument(const QMarginsF& m, const QTransform& t)
{
    const double sx = axisScale(t, true), sy = axisScale(t, false);
    return {m.left() * sx, m.top() * sy, m.right() * sx, m.bottom() * sy};
}

QMarginsF fromDocument(const QMarginsF& m, const QTransform& t)
{
    const double sx = axisScale(t, true), sy = axisScale(t, false);
    return {m.left() / sx, m.top() / sy, m.right() / sx, m.bottom() / sy};
}

QMargins pixelMargins(const QSize& pixels, const QSizeF& size, const QMarginsF& m)
{
    if (size.isEmpty())
        return {};
    const double sx = pixels.width() / size.width(), sy = pixels.height() / size.height();
    return {int(std::lround(m.left() * sx)), int(std::lround(m.top() * sy)), int(std::lround(m.right() * sx)), int(std::lround(m.bottom() * sy))};
}

QMarginsF exactMargins(const QSize& pixels, const QSizeF& size, const QMargins& p)
{
    if (pixels.isEmpty())
        return {};
    const double sx = size.width() / pixels.width(), sy = size.height() / pixels.height();
    return {p.left() * sx, p.top() * sy, p.right() * sx, p.bottom() * sy};
}

Request prepare(const QImage& original, const QMargins& m, const QSize& cloud)
{
    Request r;
    const QSize area(original.width() + m.left() + m.right(), original.height() + m.top() + m.bottom());
    if (area.isEmpty() || cloud.isEmpty())
        return r;
    // Erweiterte Fläche so gross wie möglich ins Format des Modells, mittig
    const QSize fit = area.scaled(cloud, Qt::KeepAspectRatio);
    r.content = QRect(QPoint((cloud.width() - fit.width()) / 2, (cloud.height() - fit.height()) / 2), fit);
    const double k = double(fit.width()) / area.width();
    r.original = QRect(r.content.left() + int(std::lround(m.left() * k)), r.content.top() + int(std::lround(m.top() * k)),
                       int(std::lround(original.width() * k)), int(std::lround(original.height() * k)));
    r.image = QImage(cloud, QImage::Format_ARGB32);
    r.image.fill(Qt::transparent);
    {
        QPainter p(&r.image);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.drawImage(r.original, original.convertToFormat(QImage::Format_ARGB32));
    }
    // Maske: deckend, wo das Original liegt (2 Pixel nach innen, damit die Kante mitgemalt wird), sonst durchsichtig
    r.mask = QImage(cloud, QImage::Format_ARGB32);
    r.mask.fill(Qt::transparent);
    {
        QPainter p(&r.mask);
        const QRect keep = r.original.adjusted(m.left() > 0 ? 2 : 0, m.top() > 0 ? 2 : 0, m.right() > 0 ? -2 : 0, m.bottom() > 0 ? -2 : 0);
        p.fillRect(keep, Qt::black);
    }
    return r;
}

QImage withGreyBorder(const Request& request)
{
    QImage out(request.image.size(), QImage::Format_RGB32);
    out.fill(QColor(128, 128, 128));
    QPainter p(&out);
    p.drawImage(0, 0, request.image);
    return out;
}

QString prompt(const QString& wish, bool greyBorder)
{
    QString text = greyBorder
        ? QStringLiteral("Outpainting: the flat grey areas around the photo are empty canvas. Fill them so that the scene continues "
                         "seamlessly beyond the original edges of the photo, then return the whole image with the grey areas replaced. ")
        : QStringLiteral("Outpainting: the transparent areas around the photo are empty canvas. Fill them so that the scene continues "
                         "seamlessly beyond the original edges of the photo. ");
    text += QStringLiteral("Match perspective, horizon, lighting, colours, depth of field, grain and sharpness exactly. Do not change, "
                           "move, crop or rescale the existing photo content. No text, no frames, no borders, no vignette, no "
                           "visible seams.");
    if (!wish.trimmed().isEmpty())
        text += QStringLiteral(" In the new areas: %1").arg(wish.trimmed());
    return text;
}

int autoFeather(const QSize& original)
{
    return std::clamp(int(std::lround(std::min(original.width(), original.height()) * 0.03)), 6, 96);
}

namespace {

// Graustufen als Zahlenfeld (schneller Zugriff)
struct Gray {
    int w = 0, h = 0;
    std::vector<float> v;
    float at(int x, int y) const { return v[size_t(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)]; }
};

Gray grayOf(const QImage& image, int factor)
{
    const QImage small = factor > 1 ? image.scaled(image.width() / factor, image.height() / factor, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                                    : image;
    const QImage rgb = small.convertToFormat(QImage::Format_RGB32);
    Gray g;
    g.w = rgb.width();
    g.h = rgb.height();
    g.v.resize(size_t(g.w) * g.h);
    for (int y = 0; y < g.h; ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(rgb.constScanLine(y));
        for (int x = 0; x < g.w; ++x)
            g.v[size_t(y) * g.w + x] = float(qGray(line[x]));
    }
    return g;
}

// Mittlere Abweichung zwischen gesendetem Bild (im Bereich area) und der um (dx, dy) verschobenen Antwort, ohne den
// Unterschied der mittleren Helligkeit (der gehört zum Farbabgleich; sonst «gleicht» bei einem Verlauf eine falsche
// Verschiebung die Aufhellung aus)
double difference(const Gray& sent, const Gray& answer, const QRect& area, int dx, int dy, int step)
{
    double sumS = 0.0, sumA = 0.0;
    int n = 0;
    for (int y = area.top(); y <= area.bottom(); y += step)
        for (int x = area.left(); x <= area.right(); x += step) {
            sumS += sent.at(x, y);
            sumA += answer.at(x + dx, y + dy);
            ++n;
        }
    if (n == 0)
        return 1e9;
    const float shift = float((sumA - sumS) / n);
    double sum = 0.0;
    for (int y = area.top(); y <= area.bottom(); y += step)
        for (int x = area.left(); x <= area.right(); x += step)
            sum += std::abs(sent.at(x, y) + shift - answer.at(x + dx, y + dy));
    return sum / n;
}

// Örtlicher Farbabgleich an den Nähten: Entlang jeder erweiterten Kante wird je Zeile bzw. Spalte gemessen, wie weit
// die Antwort knapp innerhalb des Originals von ihm abweicht; dieser (geglättete) Unterschied wird im Überblendband voll
// und in den neuen Rand hinein abnehmend ausgeglichen. area und orig: ARGB32, area = erweiterte Fläche in voller Grösse.
void matchSeams(QImage& area, const QImage& orig, const QMargins& m, int feather)
{
    const int w = orig.width(), h = orig.height();
    const int strip = std::max(4, feather);
    for (int side = 0; side < 4; ++side) { // links, oben, rechts, unten
        const int margin = side == 0 ? m.left() : side == 1 ? m.top() : side == 2 ? m.right() : m.bottom();
        if (margin <= 0)
            continue;
        const bool rows = side == 0 || side == 2; // Naht senkrecht: Abgleich je Zeile
        const int length = rows ? area.height() : area.width();
        const int along0 = rows ? m.top() : m.left();
        const int alongN = rows ? h : w;
        const int depth = rows ? w : h;
        // (entlang t, quer a) -> Punkt in area; a >= 0 neuer Rand, a < 0 Original
        auto at = [&](int t, int a) {
            switch (side) {
            case 0: return QPoint(m.left() - 1 - a, t);
            case 1: return QPoint(t, m.top() - 1 - a);
            case 2: return QPoint(m.left() + w + a, t);
            default: return QPoint(t, m.top() + h + a);
            }
        };
        std::vector<float> delta[3];
        for (auto& d : delta)
            d.assign(size_t(length), 0.0f);
        for (int t = 0; t < length; ++t) {
            const int tc = std::clamp(t, along0, along0 + alongN - 1); // ausserhalb: nächste Stelle des Originals
            double sum[3] = {};
            int n = 0;
            for (int a = -1; a >= -std::min(strip, depth); --a) {
                const QPoint p = at(tc, a);
                const QRgb o = orig.pixel(p.x() - m.left(), p.y() - m.top());
                const QRgb v = area.pixel(p);
                sum[0] += qRed(o) - qRed(v);
                sum[1] += qGreen(o) - qGreen(v);
                sum[2] += qBlue(o) - qBlue(v);
                ++n;
            }
            for (int c = 0; c < 3; ++c)
                delta[c][size_t(t)] = n ? float(sum[c] / n) : 0.0f;
        }
        // Weicht die Antwort an dieser Kante im Mittel stark ab, hat das Modell dort etwas anderes gemalt: dann nicht
        // umfärben (sonst würde der ganze neue Rand verfälscht); einzelne Stellen begrenzen
        bool unreliable = false;
        for (auto& d : delta) {
            double mean = 0.0;
            for (float& v : d) {
                mean += std::abs(v);
                v = std::clamp(v, -40.0f, 40.0f);
            }
            unreliable = unreliable || mean / std::max(1, length) > 40.0;
        }
        if (unreliable)
            continue;
        // Ausreisser entfernen: wo eine Kante (z.B. der Horizont) im Modell um ein paar Pixel anders liegt, messen wenige
        // Zeilen einen grossen Unterschied; der gleitende Median nimmt den Unterschied der Umgebung
        const int half = std::max(3, length / 24);
        for (auto& d : delta) {
            std::vector<float> median(d.size()), window;
            for (int t = 0; t < length; ++t) {
                window.assign(d.begin() + std::max(0, t - half), d.begin() + std::min(length, t + half + 1));
                std::nth_element(window.begin(), window.begin() + window.size() / 2, window.end());
                median[size_t(t)] = window[window.size() / 2];
            }
            d.swap(median);
        }
        // entlang der Naht glätten (Rauschen und Kanten nicht als Farbunterschied nehmen)
        const int radius = std::max(2, length / 60);
        for (auto& d : delta) {
            std::vector<float> smooth(d.size());
            double run = 0.0;
            int count = 0;
            for (int t = -radius; t < length + radius; ++t) {
                if (t + radius < length) {
                    run += d[size_t(std::max(0, t + radius))];
                    ++count;
                }
                if (t - radius - 1 >= 0) {
                    run -= d[size_t(t - radius - 1)];
                    --count;
                }
                if (t >= 0 && t < length)
                    smooth[size_t(t)] = count ? float(run / count) : 0.0f;
            }
            d.swap(smooth);
        }
        for (int t = 0; t < length; ++t) {
            for (int a = -std::min(feather, depth); a < margin; ++a) {
                const double weight = a < 0 ? 1.0 : std::max(0.0, 1.0 - (a + 0.5) / margin);
                if (weight <= 0.0)
                    break;
                const QPoint p = at(t, a);
                if (!area.rect().contains(p))
                    continue;
                QRgb* line = reinterpret_cast<QRgb*>(area.scanLine(p.y()));
                const QRgb v = line[p.x()];
                auto fix = [&](int value, int c) { return std::clamp(int(std::lround(value + delta[c][size_t(t)] * weight)), 0, 255); };
                line[p.x()] = qRgba(fix(qRed(v), 0), fix(qGreen(v), 1), fix(qBlue(v), 2), qAlpha(v));
            }
        }
    }
}

} // namespace

namespace {

struct Level {
    int factor;
    int range;
    int step;
};

// Graustufen von gesendetem Bild und Antwort je Verkleinerung, einmal gerechnet
struct Pyramid {
    const QImage& sent;
    const QImage& answer;
    std::map<int, std::pair<Gray, Gray>> levels;
    const std::pair<Gray, Gray>& at(int factor)
    {
        auto it = levels.find(factor);
        if (it == levels.end())
            it = levels.emplace(factor, std::make_pair(grayOf(sent, factor), grayOf(answer, factor))).first;
        return it->second;
    }
};

// Verschiebung (dx, dy) im Bereich inner (Pixel des gesendeten Bildes), bei der die Antwort am besten passt; die Suche
// beginnt bei start (volle Auflösung) und geht die Stufen durch (Faktor, Suchweite in Pixeln der Stufe, Schrittweite)
QPoint searchOffset(Pyramid& pyramid, const QRect& inner, const QPoint& start, const QList<Level>& levels)
{
    QPoint best;
    int previous = 1;
    bool first = true;
    for (const Level& level : levels) {
        best = first ? QPoint(start.x() / level.factor, start.y() / level.factor) : best * (previous / level.factor);
        first = false;
        previous = level.factor;
        const Gray& sent = pyramid.at(level.factor).first;
        const Gray& got = pyramid.at(level.factor).second;
        const QRect area(inner.left() / level.factor, inner.top() / level.factor, inner.width() / level.factor, inner.height() / level.factor);
        const QPoint center = best;
        double bestScore = difference(sent, got, area, center.x(), center.y(), level.step);
        for (int dy = -level.range; dy <= level.range; ++dy)
            for (int dx = -level.range; dx <= level.range; ++dx) {
                if (dx == 0 && dy == 0)
                    continue;
                const double score = difference(sent, got, area, center.x() + dx, center.y() + dy, level.step);
                if (score < bestScore - 1e-9) {
                    bestScore = score;
                    best = center + QPoint(dx, dy);
                }
            }
    }
    return best * previous;
}

} // namespace

namespace {

// Grobe Suche nach Massstab und Verschiebung (Video 58, 01.12. abends: gpt-image-2 malte den Randausschnitt 14 % grösser
// und verschoben – weit ausserhalb der feinen Suche). Antwort-Koordinate u = s * x + t (x im Gesendeten).
struct Similarity {
    double s = 1.0, tx = 0.0, ty = 0.0, score = -2.0;
};

std::vector<float> grayOf(const QImage& image, int f, int& w, int& h)
{
    const QImage g = image.scaled(std::max(1, image.width() / f), std::max(1, image.height() / f), Qt::IgnoreAspectRatio,
                                  Qt::SmoothTransformation)
                         .convertToFormat(QImage::Format_Grayscale8);
    w = g.width();
    h = g.height();
    std::vector<float> out(size_t(w) * h);
    for (int y = 0; y < h; ++y) {
        const uchar* line = g.constScanLine(y);
        for (int x = 0; x < w; ++x)
            out[size_t(y) * w + x] = line[x];
    }
    return out;
}

// Normierte Korrelation des Gesendeten (Bereich r, Raster f) mit der Antwort unter u = s * x + t
double similarityScore(const std::vector<float>& ref, int rw, const QRect& r, const std::vector<float>& ans, int aw, int ah, int f,
                       double s, double tx, double ty, int step)
{
    double sa = 0, sb = 0, saa = 0, sbb = 0, sab = 0;
    int n = 0;
    for (int y = r.top(); y <= r.bottom(); y += step)
        for (int x = r.left(); x <= r.right(); x += step) {
            const double u = s * (x + 0.5) - 0.5 + tx / f, v = s * (y + 0.5) - 0.5 + ty / f;
            const int ux = int(std::floor(u)), vy = int(std::floor(v));
            if (ux < 0 || vy < 0 || ux + 1 >= aw || vy + 1 >= ah)
                continue;
            const double fx = u - ux, fy = v - vy;
            const float* a0 = &ans[size_t(vy) * aw + ux];
            const float* a1 = a0 + aw;
            const double b = (a0[0] * (1 - fx) + a0[1] * fx) * (1 - fy) + (a1[0] * (1 - fx) + a1[1] * fx) * fy;
            const double a = ref[size_t(y) * rw + x];
            sa += a;
            sb += b;
            saa += a * a;
            sbb += b * b;
            sab += a * b;
            ++n;
        }
    if (n < 64)
        return -2.0;
    const double va = saa - sa * sa / n, vb = sbb - sb * sb / n;
    if (va <= 1e-6 || vb <= 1e-6)
        return -2.0;
    return (sab - sa * sb / n) / std::sqrt(va * vb);
}

Similarity searchSimilarity(const QImage& sent, const QImage& answer, const QRect& inner, int f, double s0, double s1, double ds,
                            double tx0, double ty0, double range, double dt, double samples = 1500)
{
    int rw = 0, rh = 0, aw = 0, ah = 0;
    const std::vector<float> ref = grayOf(sent, f, rw, rh);
    const std::vector<float> ans = grayOf(answer, f, aw, ah);
    const QRect r = QRect(inner.left() / f + 1, inner.top() / f + 1, inner.width() / f - 2, inner.height() / f - 2).intersected(QRect(0, 0, rw, rh));
    Similarity best;
    if (r.width() < 8 || r.height() < 8)
        return best;
    const int step = std::max(1, int(std::sqrt(double(r.width()) * r.height() / samples)));
    for (double s = s0; s <= s1 + 1e-9; s += ds)
        for (double ty = ty0 - range; ty <= ty0 + range + 1e-9; ty += dt)
            for (double tx = tx0 - range; tx <= tx0 + range + 1e-9; tx += dt) {
                const double score = similarityScore(ref, rw, r, ans, aw, ah, f, s, tx, ty, step);
                if (score > best.score)
                    best = {s, tx, ty, score};
            }
    return best;
}

} // namespace

QPoint answerOffset(const QImage& answer, const Request& request)
{
    // Bildmodelle malen das ganze Bild neu und verrücken es dabei oft um einige Pixel: Verschiebung suchen, bei der die
    // Antwort im Bereich des Originals am besten zum Gesendeten passt. Pyramide: Achtel (weiter Bereich, rund 2,5 % der
    // Bildgrösse), dann halbe und volle Grösse nur noch nahe am Besten
    const QRect inner = request.original.adjusted(6, 6, -6, -6);
    if (inner.width() < 64 || inner.height() < 64 || answer.size() != request.image.size())
        return {};
    const int wide = std::max(2, int(std::lround(std::max(answer.width(), answer.height()) * 0.025 / 8)));
    Pyramid pyramid{request.image, answer, {}};
    return searchOffset(pyramid, inner, QPoint(), {{8, wide, 1}, {2, 3, 2}, {1, 1, 3}});
}

Placement answerPlacement(const QImage& answer, const Request& request)
{
    // Manche Modelle vergrössern das Bild dazu leicht: Eine einzige Verschiebung passt dann auf einer Seite und liegt auf der
    // anderen daneben (Video 58: Naht nur rechts). Darum je Randstreifen (links, rechts, oben, unten) die Verschiebung
    // messen und daraus Massstab und Verschiebung je Achse bestimmen.
    Placement placement;
    const QRect inner = request.original.adjusted(6, 6, -6, -6);
    if (inner.width() < 64 || inner.height() < 64 || answer.size() != request.image.size())
        return placement;
    {
        // grob (1/16): Massstab 0,6–1,3 und Verschiebung bis 20 % der Bildgrösse (Video 58: rechts 0,78 an der alten Grenze); dann fein (1/4)
        const double big = std::max(answer.width(), answer.height());
        const Similarity same = searchSimilarity(request.image, answer, inner, 16, 1.0, 1.0, 1.0, 0, 0, 0, 1);
        // passt die Antwort schon ungefähr (nur kleine Verschiebung), genügt die feine Suche unten
        const Similarity coarse = same.score > 0.9 ? same
                                                   : searchSimilarity(request.image, answer, inner, 16, 0.60, 1.30, 0.02, 0, 0, big * 0.2, 16, 800);
        if (coarse.score > same.score + 0.08 && std::abs(coarse.s - 1.0) > 0.02) {
            const Similarity fine = searchSimilarity(request.image, answer, inner, 4, coarse.s - 0.02, coarse.s + 0.02, 0.004, coarse.tx,
                                                     coarse.ty, 24, 4, 2500);
            const Similarity& use = fine.score >= coarse.score - 0.02 ? fine : coarse;
            placement.sx = placement.sy = use.s;
            placement.tx = use.tx;
            placement.ty = use.ty;
            static const bool debug = qEnvironmentVariableIsSet("VEK_EXPAND_DUMP");
            if (debug)
                qInfo("Antwort ausgerichtet: Massstab %.3f, Verschiebung %.1f/%.1f (Übereinstimmung %.2f statt %.2f)", use.s, use.tx, use.ty,
                      use.score, same.score);
            return placement;
        }
    }
    Pyramid pyramid{request.image, answer, {}};
    const int wide = std::max(2, int(std::lround(std::max(answer.width(), answer.height()) * 0.025 / 8)));
    const QPoint global = searchOffset(pyramid, inner, QPoint(), {{8, wide, 1}, {2, 3, 2}, {1, 1, 3}});
    placement.tx = global.x();
    placement.ty = global.y();
    if (inner.width() < 128 || inner.height() < 128)
        return placement;
    const int bw = std::max(48, inner.width() / 4), bh = std::max(48, inner.height() / 4);
    const QRect left(inner.left(), inner.top(), bw, inner.height()), right(inner.right() - bw + 1, inner.top(), bw, inner.height());
    const QRect top(inner.left(), inner.top(), inner.width(), bh), bottom(inner.left(), inner.bottom() - bh + 1, inner.width(), bh);
    const QList<Level> refine{{2, 6, 2}, {1, 1, 2}};
    const QPoint oL = searchOffset(pyramid, left, global, refine);
    const QPoint oR = searchOffset(pyramid, right, global, refine);
    const QPoint oT = searchOffset(pyramid, top, global, refine);
    const QPoint oB = searchOffset(pyramid, bottom, global, refine);
    // Antwort-x = x + dx(x), dx linear zwischen den Streifenmitten: = sx * x + tx (ebenso für y)
    const double cL = left.center().x(), cR = right.center().x(), cT = top.center().y(), cB = bottom.center().y();
    const double sx = 1.0 + (oR.x() - oL.x()) / (cR - cL), sy = 1.0 + (oB.y() - oT.y()) / (cB - cT);
    if (std::abs(sx - 1.0) > 0.05 || std::abs(sy - 1.0) > 0.05)
        return placement; // unglaubwürdig (z.B. kaum Struktur): bei der einfachen Verschiebung bleiben
    placement.sx = sx;
    placement.sy = sy;
    placement.tx = oL.x() - (sx - 1.0) * cL;
    placement.ty = oT.y() - (sy - 1.0) * cT;
    return placement;
}

QImage alignAnswer(const QImage& answer, const Request& request)
{
    QImage a = (answer.size() == request.image.size() ? answer
                                                      : answer.scaled(request.image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation))
                   .convertToFormat(QImage::Format_ARGB32);
    // 1. Ausrichten: Pixel (x, y) der ausgerichteten Antwort = Antwort (sx * x + tx, sy * y + ty); Ränder aus dem Unverschobenen
    const Placement place = answerPlacement(a, request);
    if (place.sx != 1.0 || place.sy != 1.0 || place.tx != 0.0 || place.ty != 0.0) {
        QImage shifted = a;
        QPainter p(&shifted);
        p.setCompositionMode(QPainter::CompositionMode_Source);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        // Antwort-Koordinate u wird zu x = (u - tx) / sx
        p.setTransform(QTransform(1.0 / place.sx, 0, 0, 1.0 / place.sy, -place.tx / place.sx, -place.ty / place.sy));
        p.drawImage(0, 0, a);
        p.end();
        a = shifted;
    }
    // 2. Farben angleichen: je Kanal Mittelwert und Streuung im Bereich des Originals wie im Gesendeten
    const QRect inner = request.original.adjusted(6, 6, -6, -6).intersected(a.rect());
    if (inner.width() < 16 || inner.height() < 16)
        return a;
    const QImage sent = request.image.convertToFormat(QImage::Format_ARGB32);
    double sumS[3] = {}, sumA[3] = {}, sqS[3] = {}, sqA[3] = {};
    long long n = 0;
    for (int y = inner.top(); y <= inner.bottom(); y += 2) {
        const auto* ls = reinterpret_cast<const QRgb*>(sent.constScanLine(y));
        const auto* la = reinterpret_cast<const QRgb*>(a.constScanLine(y));
        for (int x = inner.left(); x <= inner.right(); x += 2) {
            const int s[3] = {qRed(ls[x]), qGreen(ls[x]), qBlue(ls[x])}, v[3] = {qRed(la[x]), qGreen(la[x]), qBlue(la[x])};
            for (int c = 0; c < 3; ++c) {
                sumS[c] += s[c];
                sumA[c] += v[c];
                sqS[c] += double(s[c]) * s[c];
                sqA[c] += double(v[c]) * v[c];
            }
            ++n;
        }
    }
    if (n == 0)
        return a;
    // Weicht die Antwort im Bereich des Originals stark ab, taugt sie nicht als Massstab: dann nichts angleichen
    for (int c = 0; c < 3; ++c)
        if (std::abs(sumS[c] / n - sumA[c] / n) > 40.0)
            return a;
    uchar lut[3][256];
    for (int c = 0; c < 3; ++c) {
        const double meanS = sumS[c] / n, meanA = sumA[c] / n;
        const double sdS = std::sqrt(std::max(0.0, sqS[c] / n - meanS * meanS)), sdA = std::sqrt(std::max(0.0, sqA[c] / n - meanA * meanA));
        const double gain = sdA > 1.0 ? std::clamp(sdS / sdA, 0.8, 1.25) : 1.0;
        for (int i = 0; i < 256; ++i)
            lut[c][i] = uchar(std::clamp(int(std::lround((i - meanA) * gain + meanS)), 0, 255));
    }
    for (int y = 0; y < a.height(); ++y) {
        auto* line = reinterpret_cast<QRgb*>(a.scanLine(y));
        for (int x = 0; x < a.width(); ++x)
            line[x] = qRgba(lut[0][qRed(line[x])], lut[1][qGreen(line[x])], lut[2][qBlue(line[x])], qAlpha(line[x]));
    }
    return a;
}

QImage compose(const QImage& original, const QMargins& m, const QImage& result, const Request& request, int feather)
{
    const QSize area(original.width() + m.left() + m.right(), original.height() + m.top() + m.bottom());
    const bool deep = original.depth() > 32;
    const QImage::Format format = deep ? QImage::Format_RGBA64 : QImage::Format_ARGB32;
    // Antwort auf die gesendete Grösse bringen (Modelle liefern teils andere Grössen), am Original ausrichten und
    // farblich angleichen, Fläche ausschneiden, hochrechnen
    const QImage answer = alignAnswer(result, request);
    QImage area32 = answer.copy(request.content).scaled(area, Qt::IgnoreAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_ARGB32);
    const int f = feather > 0 ? feather : autoFeather(original.size());
    matchSeams(area32, original.convertToFormat(QImage::Format_ARGB32), m, f);
    QImage out = area32.convertToFormat(format);
    const QImage source = original.convertToFormat(format);
    const QRect at(QPoint(m.left(), m.top()), original.size());
    // Inneres des Originals unverändert hineinkopieren; das Band an erweiterten Kanten mischen
    const int il = m.left() > 0 ? f : 0, it = m.top() > 0 ? f : 0, ir = m.right() > 0 ? f : 0, ib = m.bottom() > 0 ? f : 0;
    {
        QPainter p(&out);
        p.setCompositionMode(QPainter::CompositionMode_Source);
        const QRect inner(il, it, std::max(0, original.width() - il - ir), std::max(0, original.height() - it - ib));
        if (!inner.isEmpty())
            p.drawImage(inner.translated(at.topLeft()), source, inner);
    }
    if (il + it + ir + ib == 0)
        return out;
    const int w = original.width(), h = original.height();
    auto blend = [&](int x, int y) {
        // Abstand zur nächsten erweiterten Kante (in Pixeln); innen voll Original
        double a = 1.0;
        if (il)
            a = std::min(a, (x + 0.5) / il);
        if (it)
            a = std::min(a, (y + 0.5) / it);
        if (ir)
            a = std::min(a, (w - x - 0.5) / ir);
        if (ib)
            a = std::min(a, (h - y - 0.5) / ib);
        a = std::clamp(a, 0.0, 1.0);
        a = a * a * (3 - 2 * a); // weich
        const QColor o = source.pixelColor(x, y), n = out.pixelColor(at.left() + x, at.top() + y);
        out.setPixelColor(at.left() + x, at.top() + y,
                          QColor::fromRgbF(float(o.redF() * a + n.redF() * (1 - a)), float(o.greenF() * a + n.greenF() * (1 - a)),
                                           float(o.blueF() * a + n.blueF() * (1 - a)), float(o.alphaF() * a + n.alphaF() * (1 - a))));
    };
    // Nur die Bänder: ganze Zeilen oben/unten, links/rechts nur die Bandspalten
    for (int y = 0; y < h; ++y) {
        if (y < it || y >= h - ib) {
            for (int x = 0; x < w; ++x)
                blend(x, y);
            continue;
        }
        for (int x = 0; x < std::min(il, w); ++x)
            blend(x, y);
        for (int x = std::max(il, w - ir); x < w; ++x)
            blend(x, y);
    }
    return out;
}

bool preferStrips(const QSize& original, const QMargins& m)
{
    if (original.isEmpty())
        return false;
    int sides = 0;
    double widest = 0;
    for (const auto& [px, len] : {std::pair{m.left(), original.width()}, std::pair{m.right(), original.width()},
                                  std::pair{m.top(), original.height()}, std::pair{m.bottom(), original.height()}})
        if (px > 0) {
            ++sides;
            widest = std::max(widest, double(px) / std::max(1, len));
        }
    // schmale Ränder (Anschnitt, kleine Anpassungen): einzeln; breite Erweiterungen als Ganzes (dort sieht das Modell genug)
    return sides > 0 && widest <= 0.3;
}

QList<Strip> strips(const QMargins& m)
{
    QList<Strip> out;
    if (m.right() > 0)
        out << Strip{Side::Right, m.right()};
    if (m.left() > 0)
        out << Strip{Side::Left, m.left()};
    if (m.bottom() > 0)
        out << Strip{Side::Bottom, m.bottom()};
    if (m.top() > 0)
        out << Strip{Side::Top, m.top()};
    return out;
}

QRect stripCrop(const QSize& current, const Strip& s)
{
    const bool horizontal = s.side == Side::Left || s.side == Side::Right;
    const int len = horizontal ? current.width() : current.height();
    // genug Kontext, dass die Fortsetzung stimmt, aber klein genug für hohe Auflösung
    const int depth = std::min(len, std::max(s.pixels * 4, int(len * 0.4)));
    switch (s.side) {
    case Side::Right:
        return QRect(current.width() - depth, 0, depth, current.height());
    case Side::Left:
        return QRect(0, 0, depth, current.height());
    case Side::Bottom:
        return QRect(0, current.height() - depth, current.width(), depth);
    case Side::Top:
        return QRect(0, 0, current.width(), depth);
    }
    return {};
}

QMargins stripMargins(const Strip& s)
{
    return QMargins(s.side == Side::Left ? s.pixels : 0, s.side == Side::Top ? s.pixels : 0, s.side == Side::Right ? s.pixels : 0,
                    s.side == Side::Bottom ? s.pixels : 0);
}

QImage applyStrip(const QImage& current, const Strip& s, const QImage& answer, const Request& request)
{
    const QRect crop = stripCrop(current.size(), s);
    const QMargins m = stripMargins(s);
    const QImage context = current.copy(crop);
    // Antwort ausgerichtet und farblich angeglichen einsetzen, mit dem üblichen weichen Band im Kontext. Kein Spiegeln
    // des Originals und kein Verlängern der letzten Spalte (Video 58, 01.12. abends: Kaleidoskop-Ränder und Schlieren)
    const QImage piece = compose(context, m, answer, request, 0);
    if (piece.isNull())
        return {};
    QImage out(current.width() + m.left() + m.right(), current.height() + m.top() + m.bottom(), current.format());
    out.fill(Qt::transparent);
    QPainter p(&out);
    p.setCompositionMode(QPainter::CompositionMode_Source);
    p.drawImage(m.left(), m.top(), current);
    // der Streifen samt Kontext (dort ist das Original mit weicher Kante wieder darüber gelegt)
    const QPoint at = s.side == Side::Right ? QPoint(crop.x(), 0) : s.side == Side::Bottom ? QPoint(0, crop.y()) : QPoint(0, 0);
    p.drawImage(at, piece);
    return out;
}

QString describe(const QSizeF& docSize, const QMarginsF& d, const QSize& pixels, const QMargins& p)
{
    const QSizeF after(docSize.width() + d.left() + d.right(), docSize.height() + d.top() + d.bottom());
    const QSize pxAfter(pixels.width() + p.left() + p.right(), pixels.height() + p.top() + p.bottom());
    const double share = after.isEmpty() ? 0.0 : 100.0 * (1.0 - (docSize.width() * docSize.height()) / (after.width() * after.height()));
    return QObject::tr("Neu %1 x %2 mm · %3 x %4 → %5 x %6 Pixel · neuer Rand %7 % der Fläche")
        .arg(mm(after.width()), mm(after.height()))
        .arg(pixels.width())
        .arg(pixels.height())
        .arg(pxAfter.width())
        .arg(pxAfter.height())
        .arg(std::lround(share));
}

} // namespace vek::expand
