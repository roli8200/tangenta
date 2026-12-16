#include "EqualSpacing.h"

#include <algorithm>
#include <cmath>
#include <optional>

namespace vek::spacing {

namespace {

// Alles wird waagrecht gerechnet; senkrecht mit vertauschten Achsen
QRectF transposed(const QRectF& r)
{
    return QRectF(r.y(), r.x(), r.height(), r.width());
}

QLineF transposed(const QLineF& l)
{
    return QLineF(l.y1(), l.x1(), l.y2(), l.x2());
}

QList<QRectF> transposed(const QList<QRectF>& rects)
{
    QList<QRectF> out;
    out.reserve(rects.size());
    for (const QRectF& r : rects)
        out << transposed(r);
    return out;
}

// Reihe von m: Ketten der Nachbarn links und rechts, der nächste zuerst
struct Row {
    QList<QRectF> left;  // left[0] = nächster Nachbar links, left[1] links davon …
    QList<QRectF> right; // right[0] = nächster Nachbar rechts …
    // Abstände entlang der Ketten: gl[0] = m bis left[0], gl[1] = left[0] bis left[1] …
    double gapLeft(const QRectF& m, int i) const { return i == 0 ? m.left() - left[0].right() : left[i - 1].left() - left[i].right(); }
    double gapRight(const QRectF& m, int i) const { return i == 0 ? right[0].left() - m.right() : right[i].left() - right[i - 1].right(); }
};

// slack: so weit darf der nächste Nachbar in m hineinragen (Fangweite: m liegt noch nicht eingerastet)
Row rowOf(const QRectF& m, const QList<QRectF>& others, double slack)
{
    QList<QRectF> left, right;
    for (const QRectF& o : others) {
        // In der Reihe: überlappt in der Höhe (eine waagrechte Linie ohne Höhe: liegt in der Höhe des anderen)
        const double overlap = std::min(o.bottom(), m.bottom()) - std::max(o.top(), m.top());
        const bool flat = o.height() < 1e-9 || m.height() < 1e-9;
        if (overlap < 0.0 || (!flat && overlap <= 1e-9))
            continue;
        if (o.right() <= m.left() + slack && o.center().x() < m.center().x())
            left << o;
        else if (o.left() >= m.right() - slack && o.center().x() > m.center().x())
            right << o;
    }
    // Kette: jeweils der Nachbar, der dem vorigen am nächsten liegt, ohne ihn zu überlappen
    auto chain = [slack](QList<QRectF> pool, double start, bool toLeft) {
        QList<QRectF> out;
        double edge = start;
        double allowed = slack;
        while (!pool.isEmpty() && out.size() < 64) {
            int best = -1;
            for (int i = 0; i < pool.size(); ++i) {
                const double e = toLeft ? pool[i].right() : pool[i].left();
                if (toLeft ? e > edge + allowed : e < edge - allowed)
                    continue;
                if (best < 0 || (toLeft ? e > pool[best].right() : e < pool[best].left()))
                    best = i;
            }
            if (best < 0)
                break;
            out << pool[best];
            edge = toLeft ? pool[best].left() : pool[best].right();
            pool.removeAt(best);
            allowed = 1e-9;
        }
        return out;
    };
    Row r;
    r.left = chain(left, m.left(), true);
    r.right = chain(right, m.right(), false);
    return r;
}

// Kleinste Korrektur innerhalb der Fangweite
struct Pick {
    std::optional<double> value;
    double distance = 0.0;
    void consider(double correction, double tolerance)
    {
        if (std::abs(correction) <= tolerance && (!value || std::abs(correction) < distance)) {
            value = correction;
            distance = std::abs(correction);
        }
    }
};

// Waagrechte Korrektur beim Verschieben; center = an der Seitenmitte (pageWidth > 0) statt an gleichen Abständen
std::optional<double> moveAxis(const QRectF& m, const QList<QRectF>& others, double pageWidth, double tolerance, bool* center)
{
    const Row r = rowOf(m, others, tolerance);
    const double w = m.width();
    Pick pick;
    // Zwischen zwei Nachbarn: links und rechts gleich
    if (!r.left.isEmpty() && !r.right.isEmpty()) {
        const double gap = (r.right[0].left() - r.left[0].right() - w) / 2.0;
        if (gap > MinGap)
            pick.consider(r.left[0].right() + gap - m.left(), tolerance);
    }
    // Rechts an eine Reihe anschliessen: gleich wie der Abstand zwischen den beiden Nachbarn links
    if (r.left.size() >= 2) {
        const double gap = r.gapLeft(m, 1);
        if (gap > MinGap)
            pick.consider(r.left[0].right() + gap - m.left(), tolerance);
    }
    if (r.right.size() >= 2) {
        const double gap = r.gapRight(m, 1);
        if (gap > MinGap)
            pick.consider(r.right[0].left() - gap - w - m.left(), tolerance);
    }
    const std::optional<double> spacing = pick.value;
    if (pageWidth > 0.0)
        pick.consider(pageWidth / 2.0 - m.center().x(), tolerance);
    *center = pick.value && pick.value != spacing;
    return pick.value;
}

// Waagrechte Korrektur der bewegten Kante beim Ändern der Grösse
std::optional<double> edgeAxis(const QRectF& m, bool rightEdge, const QList<QRectF>& others, double tolerance)
{
    const Row r = rowOf(m, others, tolerance);
    Pick pick;
    if (rightEdge) {
        if (r.right.isEmpty())
            return {};
        // rechts gleich wie links bzw. wie zwischen den Nachbarn rechts
        if (!r.left.isEmpty() && r.gapLeft(m, 0) > MinGap)
            pick.consider(r.right[0].left() - r.gapLeft(m, 0) - m.right(), tolerance);
        if (r.right.size() >= 2 && r.gapRight(m, 1) > MinGap)
            pick.consider(r.right[0].left() - r.gapRight(m, 1) - m.right(), tolerance);
        if (pick.value && m.width() + *pick.value <= 0.0)
            return {};
    } else {
        if (r.left.isEmpty())
            return {};
        if (!r.right.isEmpty() && r.gapRight(m, 0) > MinGap)
            pick.consider(r.left[0].right() + r.gapRight(m, 0) - m.left(), tolerance);
        if (r.left.size() >= 2 && r.gapLeft(m, 1) > MinGap)
            pick.consider(r.left[0].right() + r.gapLeft(m, 1) - m.left(), tolerance);
        if (pick.value && m.width() - *pick.value <= 0.0)
            return {};
    }
    return pick.value;
}

// Strecke zwischen a (links) und b (rechts), auf halber Höhe ihrer gemeinsamen Höhe
Gap gapBetween(const QRectF& a, const QRectF& b)
{
    const double y = (std::max(a.top(), b.top()) + std::min(a.bottom(), b.bottom())) / 2.0;
    return {QLineF(a.right(), y, b.left(), y), b.left() - a.right()};
}

// Gleiche Abstände waagrecht an der Lage m
QList<Gap> measureAxis(const QRectF& m, const QList<QRectF>& others, double epsilon)
{
    const Row r = rowOf(m, others, epsilon);
    QList<Gap> out;
    auto pairLeft = [&](int i) { return i == 0 ? gapBetween(r.left[0], m) : gapBetween(r.left[i], r.left[i - 1]); };
    auto pairRight = [&](int i) { return i == 0 ? gapBetween(m, r.right[0]) : gapBetween(r.right[i - 1], r.right[i]); };
    // Kette weiter, solange der Abstand gleich bleibt
    auto markLeft = [&](double value) {
        for (int i = 0; i < r.left.size() && std::abs(r.gapLeft(m, i) - value) <= epsilon; ++i)
            out << pairLeft(i);
    };
    auto markRight = [&](double value) {
        for (int i = 0; i < r.right.size() && std::abs(r.gapRight(m, i) - value) <= epsilon; ++i)
            out << pairRight(i);
    };
    const double left = r.left.isEmpty() ? -1.0 : r.gapLeft(m, 0);
    const double right = r.right.isEmpty() ? -1.0 : r.gapRight(m, 0);
    if (left > MinGap && right > MinGap && std::abs(left - right) <= epsilon) {
        markLeft(left);
        markRight(left);
        return out;
    }
    if (left > MinGap && r.left.size() >= 2 && std::abs(left - r.gapLeft(m, 1)) <= epsilon)
        markLeft(left);
    if (right > MinGap && r.right.size() >= 2 && std::abs(right - r.gapRight(m, 1)) <= epsilon)
        markRight(right);
    return out;
}

} // namespace

Result measure(const QRectF& rect, const QList<QRectF>& others, const QSizeF& page, double epsilon)
{
    Result res;
    res.gaps = measureAxis(rect, others, epsilon);
    for (const Gap& g : measureAxis(transposed(rect), transposed(others), epsilon))
        res.gaps << Gap{transposed(g.line), g.length};
    if (!page.isEmpty()) {
        if (std::abs(rect.center().x() - page.width() / 2.0) <= epsilon)
            res.centerLines << QLineF(page.width() / 2.0, 0.0, page.width() / 2.0, page.height());
        if (std::abs(rect.center().y() - page.height() / 2.0) <= epsilon)
            res.centerLines << QLineF(0.0, page.height() / 2.0, page.width(), page.height() / 2.0);
    }
    return res;
}

Result snapMove(const QRectF& moving, const QList<QRectF>& others, const QSizeF& page, double tolerance, bool allowX, bool allowY)
{
    Result res;
    QRectF m = moving;
    const double width = page.isEmpty() ? 0.0 : page.width();
    const double height = page.isEmpty() ? 0.0 : page.height();
    if (allowX) {
        bool center = false;
        if (const std::optional<double> c = moveAxis(m, others, width, tolerance, &center)) {
            res.correction.setX(*c);
            res.snappedX = true;
            res.centerX = center;
            m.translate(*c, 0.0);
        }
    }
    if (allowY) {
        bool center = false;
        if (const std::optional<double> c = moveAxis(transposed(m), transposed(others), height, tolerance, &center)) {
            res.correction.setY(*c);
            res.snappedY = true;
            res.centerY = center;
            m.translate(0.0, *c);
        }
    }
    const Result shown = measure(m, others, page);
    res.gaps = shown.gaps;
    res.centerLines = shown.centerLines;
    return res;
}

Result snapEdges(const QRectF& rect, Qt::Edges edges, const QList<QRectF>& others, double tolerance, bool allowX, bool allowY)
{
    Result res;
    QRectF m = rect;
    // Nur wenn genau eine Kante je Richtung wandert (von der Mitte aus beide: nur anzeigen)
    const bool left = edges.testFlag(Qt::LeftEdge), right = edges.testFlag(Qt::RightEdge);
    const bool top = edges.testFlag(Qt::TopEdge), bottom = edges.testFlag(Qt::BottomEdge);
    if (allowX && left != right) {
        if (const std::optional<double> c = edgeAxis(m, right, others, tolerance)) {
            res.correction.setX(*c);
            res.snappedX = true;
            if (right)
                m.setRight(m.right() + *c);
            else
                m.setLeft(m.left() + *c);
        }
    }
    if (allowY && top != bottom) {
        if (const std::optional<double> c = edgeAxis(transposed(m), bottom, transposed(others), tolerance)) {
            res.correction.setY(*c);
            res.snappedY = true;
            if (bottom)
                m.setBottom(m.bottom() + *c);
            else
                m.setTop(m.top() + *c);
        }
    }
    res.gaps = measure(m, others, QSizeF()).gaps;
    return res;
}

} // namespace vek::spacing
