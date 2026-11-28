// Mittellinien-Vektorisierung (trace::centerline)
#include "PathOps.h"
#include "Vectorizer.h"

#include <QPointF>

#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <functional>
#include <vector>

namespace vek::trace {

namespace {

struct Grid {
    int w = 0, h = 0;
    std::vector<std::uint8_t> v;
    std::uint8_t at(int x, int y) const { return x < 0 || y < 0 || x >= w || y >= h ? 0 : v[std::size_t(y) * w + x]; }
    std::uint8_t& ref(int x, int y) { return v[std::size_t(y) * w + x]; }
};

int otsu(const std::vector<int>& hist, int total)
{
    double sum = 0;
    for (int i = 0; i < 256; ++i)
        sum += i * double(hist[std::size_t(i)]);
    double sumB = 0, best = -1;
    int wB = 0, threshold = 128;
    for (int t = 0; t < 256; ++t) {
        wB += hist[std::size_t(t)];
        if (wB == 0)
            continue;
        const int wF = total - wB;
        if (wF == 0)
            break;
        sumB += t * double(hist[std::size_t(t)]);
        const double mB = sumB / wB, mF = (sum - sumB) / wF;
        const double between = double(wB) * wF * (mB - mF) * (mB - mF);
        if (between > best) {
            best = between;
            threshold = t;
        }
    }
    return threshold;
}

// Zhang-Suen: Linien auf ein Pixel Breite ausdünnen
void thin(Grid& g)
{
    // Nachbarn P2..P9 im Uhrzeigersinn ab oben
    static const std::array<QPoint, 8> n{QPoint(0, -1), QPoint(1, -1), QPoint(1, 0), QPoint(1, 1),
                                         QPoint(0, 1), QPoint(-1, 1), QPoint(-1, 0), QPoint(-1, -1)};
    bool changed = true;
    std::vector<std::size_t> remove;
    while (changed) {
        changed = false;
        for (int step = 0; step < 2; ++step) {
            remove.clear();
            for (int y = 0; y < g.h; ++y)
                for (int x = 0; x < g.w; ++x) {
                    if (!g.at(x, y))
                        continue;
                    int p[8];
                    int count = 0;
                    for (int i = 0; i < 8; ++i) {
                        p[i] = g.at(x + n[std::size_t(i)].x(), y + n[std::size_t(i)].y());
                        count += p[i];
                    }
                    if (count < 2 || count > 6)
                        continue;
                    int transitions = 0;
                    for (int i = 0; i < 8; ++i)
                        transitions += !p[i] && p[(i + 1) % 8];
                    if (transitions != 1)
                        continue;
                    if (step == 0 ? (p[0] && p[2] && p[4]) || (p[2] && p[4] && p[6]) : (p[0] && p[2] && p[6]) || (p[0] && p[4] && p[6]))
                        continue;
                    remove.push_back(std::size_t(y) * g.w + x);
                }
            for (std::size_t i : remove)
                g.v[i] = 0;
            changed = changed || !remove.empty();
        }
    }
}

// Abstand jedes Tintenpixels zum nächsten Hintergrundpixel (Chamfer 3-4, Einheit Pixel)
std::vector<float> distanceToPaper(const Grid& ink)
{
    const float inf = 1e9f;
    std::vector<float> d(ink.v.size());
    for (std::size_t i = 0; i < d.size(); ++i)
        d[i] = ink.v[i] ? inf : 0.0f;
    auto D = [&](int x, int y) -> float& { return d[std::size_t(y) * ink.w + x]; };
    for (int y = 0; y < ink.h; ++y)
        for (int x = 0; x < ink.w; ++x) {
            float& v = D(x, y);
            if (v == 0)
                continue;
            if (x > 0) v = std::min(v, D(x - 1, y) + 3);
            if (y > 0) v = std::min(v, D(x, y - 1) + 3);
            if (x > 0 && y > 0) v = std::min(v, D(x - 1, y - 1) + 4);
            if (x + 1 < ink.w && y > 0) v = std::min(v, D(x + 1, y - 1) + 4);
            if (x == 0 || y == 0 || x + 1 == ink.w) v = std::min(v, 3.0f);
        }
    for (int y = ink.h - 1; y >= 0; --y)
        for (int x = ink.w - 1; x >= 0; --x) {
            float& v = D(x, y);
            if (v == 0)
                continue;
            if (x + 1 < ink.w) v = std::min(v, D(x + 1, y) + 3);
            if (y + 1 < ink.h) v = std::min(v, D(x, y + 1) + 3);
            if (x + 1 < ink.w && y + 1 < ink.h) v = std::min(v, D(x + 1, y + 1) + 4);
            if (x > 0 && y + 1 < ink.h) v = std::min(v, D(x - 1, y + 1) + 4);
            if (y + 1 == ink.h) v = std::min(v, 3.0f);
        }
    for (float& v : d)
        v /= 3.0f;
    return d;
}

// Überflüssige Pixel entfernen: Ein Pixel mit mindestens zwei Nachbarn fällt weg, wenn seine Nachbarn
// auch ohne es zusammenhängen (Treppenstufen, 2x2-Blöcke). Danach hat eine Linie überall genau zwei
// Nachbarn, Enden einen, Kreuzungen drei oder mehr.
void removeRedundant(Grid& g)
{
    bool changed = true;
    for (int round = 0; changed && round < 8; ++round) {
        changed = false;
        for (int y = 0; y < g.h; ++y)
            for (int x = 0; x < g.w; ++x) {
                if (!g.at(x, y))
                    continue;
                QPoint nb[8];
                int count = 0;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx)
                        if ((dx || dy) && g.at(x + dx, y + dy))
                            nb[count++] = QPoint(dx, dy);
                if (count < 2)
                    continue;
                // Zusammenhang der Nachbarn untereinander (Abstand höchstens 1 in beiden Richtungen)
                int comp[8];
                for (int i = 0; i < count; ++i)
                    comp[i] = i;
                std::function<int(int)> root = [&](int i) { return comp[i] == i ? i : comp[i] = root(comp[i]); };
                for (int i = 0; i < count; ++i)
                    for (int j = i + 1; j < count; ++j)
                        if (std::abs(nb[i].x() - nb[j].x()) <= 1 && std::abs(nb[i].y() - nb[j].y()) <= 1)
                            comp[root(i)] = root(j);
                bool single = true;
                for (int i = 1; i < count; ++i)
                    single = single && root(i) == root(0);
                // Mehr als drei zusammenhängende Nachbarn: eher ein Fleck als eine Linie, Pixel bleibt
                if (single && count <= 4) {
                    g.ref(x, y) = 0;
                    changed = true;
                }
            }
    }
}

} // namespace

Result centerline(const QImage& source, const CenterlineSettings& s)
{
    Result result;
    if (source.isNull())
        return result;
    result.size = source.size();
    QImage img = source.convertToFormat(QImage::Format_ARGB32);
    double scale = 1.0;
    const int side = std::max(img.width(), img.height());
    if (side > s.maxSide) {
        img = img.scaled(s.maxSide, s.maxSide, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        scale = double(source.width()) / img.width();
    } else if (side * 2 <= s.maxSide && side < 600) {
        // Kleine Bilder doppelt: dünne Linien behalten ihre Mitte
        img = img.scaled(img.width() * 2, img.height() * 2, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scale = 0.5;
    }
    Grid ink{img.width(), img.height(), std::vector<std::uint8_t>(std::size_t(img.width()) * img.height())};
    std::vector<int> gray(ink.v.size());
    std::vector<int> hist(256);
    for (int y = 0; y < img.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            const QRgb c = line[x];
            // Transparenz wie weisses Papier
            const int a = qAlpha(c);
            const int g = (qGray(c) * a + 255 * (255 - a)) / 255;
            gray[std::size_t(y) * ink.w + x] = g;
            ++hist[std::size_t(g)];
        }
    }
    const int threshold = s.threshold > 0 ? s.threshold : otsu(hist, int(gray.size()));
    long long r = 0, g = 0, b = 0, inkPixels = 0;
    for (int y = 0; y < img.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x)
            if (gray[std::size_t(y) * ink.w + x] <= threshold) {
                ink.ref(x, y) = 1;
                r += qRed(line[x]);
                g += qGreen(line[x]);
                b += qBlue(line[x]);
                ++inkPixels;
            }
    }
    if (inkPixels == 0)
        return result;
    const QColor color(int(r / inkPixels), int(g / inkPixels), int(b / inkPixels));
    const std::vector<float> dist = distanceToPaper(ink);
    Grid skel = ink;
    thin(skel);
    removeRedundant(skel);

    // Linien verfolgen: Knoten = Enden (1 Nachbar) und Kreuzungen (3+ Nachbarn)
    auto neighbours = [&](int x, int y) {
        QList<QPoint> out;
        for (int dy = -1; dy <= 1; ++dy)
            for (int dx = -1; dx <= 1; ++dx)
                if ((dx || dy) && skel.at(x + dx, y + dy))
                    out << QPoint(x + dx, y + dy);
        return out;
    };
    std::vector<std::uint8_t> visitedEdge(skel.v.size() * 8, 0);
    auto dirIndex = [](const QPoint& d) { return (d.y() + 1) * 3 + (d.x() + 1) - ((d.y() + 1) * 3 + (d.x() + 1) > 4 ? 1 : 0); };
    auto markEdge = [&](const QPoint& a, const QPoint& b) {
        visitedEdge[(std::size_t(a.y()) * skel.w + a.x()) * 8 + std::size_t(dirIndex(b - a))] = 1;
        visitedEdge[(std::size_t(b.y()) * skel.w + b.x()) * 8 + std::size_t(dirIndex(a - b))] = 1;
    };
    auto edgeVisited = [&](const QPoint& a, const QPoint& b) {
        return visitedEdge[(std::size_t(a.y()) * skel.w + a.x()) * 8 + std::size_t(dirIndex(b - a))] != 0;
    };
    // Ende oder Kreuzung nach der Zahl der Übergänge rund um das Pixel (Crossing Number): Treppenstufen
    // diagonaler Linien haben drei Nachbarn, aber nur zwei Übergänge und sind keine Kreuzung
    auto isNode = [&](const QPoint& p) {
        static const std::array<QPoint, 8> ring{QPoint(0, -1), QPoint(1, -1), QPoint(1, 0), QPoint(1, 1),
                                                QPoint(0, 1), QPoint(-1, 1), QPoint(-1, 0), QPoint(-1, -1)};
        int transitions = 0;
        for (int i = 0; i < 8; ++i) {
            const QPoint a = p + ring[std::size_t(i)], b = p + ring[std::size_t((i + 1) % 8)];
            transitions += !skel.at(a.x(), a.y()) && skel.at(b.x(), b.y());
        }
        const int count = int(neighbours(p.x(), p.y()).size());
        return !(count == 2 || (count == 3 && transitions == 2));
    };
    std::vector<std::uint8_t> visitedPixel(skel.v.size(), 0);
    QList<std::pair<QPolygonF, bool>> lines; // Linienzug, geschlossen
    std::vector<double> widths;
    auto follow = [&](QPoint start, QPoint next) {
        QPolygonF poly;
        poly << QPointF(start) + QPointF(0.5, 0.5);
        double widthSum = dist[std::size_t(start.y()) * skel.w + start.x()];
        QPoint prev = start, cur = next;
        markEdge(prev, cur);
        while (true) {
            poly << QPointF(cur) + QPointF(0.5, 0.5);
            widthSum += dist[std::size_t(cur.y()) * skel.w + cur.x()];
            if (cur == start || isNode(cur))
                break;
            visitedPixel[std::size_t(cur.y()) * skel.w + cur.x()] = 1;
            // Weiter: nicht zurück und nicht auf schon begangene Pixel (ausser Kreuzungen und dem Anfang eines Rings);
            // gerade Nachbarn vor diagonalen, damit Treppenstufen nicht übersprungen werden
            QPoint step(-1, -1);
            for (int pass = 0; pass < 2 && step.x() < 0; ++pass)
                for (const QPoint& n : neighbours(cur.x(), cur.y())) {
                    const bool diagonal = n.x() != cur.x() && n.y() != cur.y();
                    if ((pass == 0) == diagonal || n == prev || edgeVisited(cur, n))
                        continue;
                    if (visitedPixel[std::size_t(n.y()) * skel.w + n.x()] && !isNode(n) && n != start)
                        continue;
                    step = n;
                    break;
                }
            if (step.x() < 0)
                break;
            markEdge(cur, step);
            prev = cur;
            cur = step;
        }
        const bool closed = poly.size() > 3 && cur == start;
        lines << std::pair{poly, closed};
        widths.push_back(2.0 * widthSum / poly.size());
    };
    for (int y = 0; y < skel.h; ++y)
        for (int x = 0; x < skel.w; ++x) {
            if (!skel.at(x, y))
                continue;
            const QPoint p(x, y);
            if (!isNode(p))
                continue;
            for (const QPoint& n : neighbours(x, y))
                if (!edgeVisited(p, n))
                    follow(p, n);
        }
    // Übrig: Ringe ohne Knoten (z. B. ein Kreis)
    for (int y = 0; y < skel.h; ++y)
        for (int x = 0; x < skel.w; ++x) {
            if (!skel.at(x, y))
                continue;
            const QPoint p(x, y);
            for (const QPoint& n : neighbours(x, y))
                if (!edgeVisited(p, n))
                    follow(p, n);
        }

    // Kurz und am Ende frei: Ast der Ausdünnung, weg
    const double minLength = std::max(1, s.minLength) / std::max(scale, 1e-9);
    const double tolerance = 0.4 + s.smoothing / 100.0 * 2.2;
    Shape shape;
    shape.color = color;
    double widthSum = 0;
    double widthWeight = 0;
    for (int i = 0; i < lines.size(); ++i) {
        const auto& [poly, closed] = lines[i];
        double length = 0;
        for (int k = 1; k < poly.size(); ++k)
            length += QLineF(poly[k - 1], poly[k]).length();
        if (length < minLength)
            continue;
        QList<QPointF> pts(poly.begin(), poly.end());
        if (closed && pts.size() > 1)
            pts.removeLast();
        SubPath sp = pathops::fitPolyline(pts, closed, tolerance, 50.0);
        for (CurveNode& n : sp.nodes) {
            n.point *= scale;
            n.c1 *= scale;
            n.c2 *= scale;
        }
        if (s.uniformWidth) {
            shape.paths << sp;
            widthSum += widths[std::size_t(i)] * length;
            widthWeight += length;
        } else {
            Shape own;
            own.color = color;
            own.paths << sp;
            own.strokeWidth = std::max(0.5, widths[std::size_t(i)] * scale);
            own.area = length;
            result.shapes << own;
            result.nodes += int(sp.nodes.size());
        }
    }
    if (s.uniformWidth && !shape.paths.isEmpty()) {
        shape.strokeWidth = std::max(0.5, widthSum / widthWeight * scale);
        for (const SubPath& sp : shape.paths)
            result.nodes += int(sp.nodes.size());
        result.shapes << shape;
    }
    result.colors = result.shapes.isEmpty() ? 0 : 1;
    return result;
}

} // namespace vek::trace
