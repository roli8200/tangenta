#include "LiveSketchTool.h"

#include "Canvas.h"
#include "CurveObject.h"
#include "Editor.h"
#include "PathOps.h"

#include <QLineF>
#include <QMouseEvent>
#include <QPainter>

#include <algorithm>
#include <cmath>

namespace vek {

namespace livesketch {

namespace {

// Abstand zur Linie und Lage (Index des nächsten Punkts)
std::pair<double, int> nearest(const QPolygonF& line, const QPointF& p)
{
    double best = 1e18;
    int index = 0;
    for (int i = 0; i < line.size(); ++i) {
        const double d = QLineF(line[i], p).length();
        if (d < best) {
            best = d;
            index = i;
        }
    }
    return {best, index};
}

QPolygonF reversed(const QPolygonF& p)
{
    return QPolygonF(p.rbegin(), p.rend());
}

} // namespace

QPolygonF resample(const QPolygonF& poly, double step)
{
    QPolygonF out;
    if (poly.isEmpty())
        return out;
    out << poly.first();
    double carry = 0.0;
    for (int i = 1; i < poly.size(); ++i) {
        QPointF a = poly[i - 1];
        const QPointF b = poly[i];
        double len = QLineF(a, b).length();
        double t = step - carry;
        while (t <= len) {
            out << a + (b - a) * (t / len);
            t += step;
        }
        carry = len - (t - step);
    }
    if (QLineF(out.last(), poly.last()).length() > step * 0.3)
        out << poly.last();
    return out;
}

std::optional<QPolygonF> merge(const QPolygonF& previousIn, const QPolygonF& strokeIn, double tol)
{
    const double step = tol / 3.0;
    QPolygonF prev = resample(previousIn, step);
    QPolygonF stroke = resample(strokeIn, step);
    if (prev.size() < 2 || stroke.size() < 2)
        return std::nullopt;
    // Welche Punkte des Strichs liegen nahe an der Linie, und wo?
    std::vector<int> at(std::size_t(stroke.size()), -1);
    int nearCount = 0;
    for (int i = 0; i < stroke.size(); ++i) {
        const auto [d, idx] = nearest(prev, stroke[i]);
        if (d <= tol) {
            at[std::size_t(i)] = idx;
            ++nearCount;
        }
    }
    const double nearFraction = double(nearCount) / stroke.size();
    if (nearFraction >= 0.25) {
        // Überzeichnen: Strich in Richtung der Linie drehen
        int firstNear = -1, lastNear = -1;
        for (int i = 0; i < stroke.size(); ++i)
            if (at[std::size_t(i)] >= 0) {
                if (firstNear < 0)
                    firstNear = i;
                lastNear = i;
            }
        if (at[std::size_t(lastNear)] < at[std::size_t(firstNear)]) {
            stroke = reversed(stroke);
            std::reverse(at.begin(), at.end());
            std::swap(firstNear, lastNear);
            firstNear = stroke.size() - 1 - firstNear;
            lastNear = stroke.size() - 1 - lastNear;
        }
        // Linie zum Strich hin mitteln (je Punkt der Linie der nächste nahe Strichpunkt)
        QPolygonF nearStroke;
        for (int i = firstNear; i <= lastNear; ++i)
            nearStroke << stroke[i];
        for (QPointF& p : prev) {
            const auto [d, idx] = nearest(nearStroke, p);
            if (d <= tol)
                p = (p + nearStroke[idx]) / 2.0;
        }
        // Überstehende Teile des Strichs verlängern die Linie
        const int from = at[std::size_t(firstNear)], to = at[std::size_t(lastNear)];
        QPolygonF result;
        if (firstNear > 3 && from < prev.size() / 4) {
            for (int i = 0; i < firstNear; ++i)
                result << stroke[i];
            result << prev.mid(from);
        } else {
            result = prev;
        }
        if (lastNear < stroke.size() - 4 && to > prev.size() * 3 / 4) {
            // bis zum Anschlusspunkt kürzen, dann den Rest des Strichs
            const QPointF join = prev[to];
            const auto [d, idx] = nearest(result, join);
            Q_UNUSED(d);
            result = result.mid(0, idx + 1);
            for (int i = lastNear + 1; i < stroke.size(); ++i)
                result << stroke[i];
        }
        // Leichtes Glätten (drei Durchgänge), Enden bleiben
        for (int pass = 0; pass < 3; ++pass) {
            QPolygonF s = result;
            for (int i = 1; i + 1 < result.size(); ++i)
                s[i] = (result[i - 1] + 2.0 * result[i] + result[i + 1]) / 4.0;
            result = s;
        }
        return result;
    }
    // Weiterzeichnen: ein Ende des Strichs am Ende der Linie
    const double joinTol = 2.0 * tol;
    if (QLineF(prev.last(), stroke.first()).length() <= joinTol)
        return prev + stroke;
    if (QLineF(prev.last(), stroke.last()).length() <= joinTol)
        return prev + reversed(stroke);
    if (QLineF(prev.first(), stroke.last()).length() <= joinTol)
        return stroke + prev;
    if (QLineF(prev.first(), stroke.first()).length() <= joinTol)
        return reversed(stroke) + prev;
    return std::nullopt;
}

} // namespace livesketch

void LiveSketchTool::activate()
{
    m_last = InvalidNodeId;
    m_canvas.setCursor(Qt::CrossCursor);
}

void LiveSketchTool::deactivate()
{
    m_drawing = false;
    m_stroke.clear();
    m_last = InvalidNodeId;
}

void LiveSketchTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton)
        return;
    m_drawing = true;
    m_stroke = QPolygonF{doc};
}

void LiveSketchTool::mouseMove(QMouseEvent*, const QPointF& doc)
{
    if (!m_drawing)
        return;
    if (QLineF(m_stroke.last(), doc).length() >= m_canvas.pixelsToDoc(1.5))
        m_stroke << doc;
    m_canvas.update();
}

void LiveSketchTool::mouseRelease(QMouseEvent* event, const QPointF& doc)
{
    if (!m_drawing || event->button() != Qt::LeftButton)
        return;
    m_stroke << doc;
    m_drawing = false;
    finish();
}

void LiveSketchTool::stroke(const QList<QPointF>& points)
{
    m_stroke = QPolygonF(points.begin(), points.end());
    finish();
}

void LiveSketchTool::finish()
{
    Editor& ed = m_canvas.editor();
    QPolygonF stroke = m_stroke;
    m_stroke.clear();
    m_canvas.update();
    if (stroke.size() < 2)
        return;
    const double tol = m_canvas.pixelsToDoc(14.0);
    const auto fit = [&](const QPolygonF& line) {
        const bool closed = line.size() > 8 && QLineF(line.first(), line.last()).length() <= tol;
        QList<QPointF> pts(line.begin(), line.end());
        if (closed)
            pts.removeLast();
        return pathops::fitPolyline(pts, closed, m_canvas.pixelsToDoc(1.2), 55.0);
    };
    // Letzte Linie noch da und unverändert, Zeitfenster offen: zusammenführen
    const auto* last = ed.document().findAs<CurveObject>(m_last);
    if (last && m_since.isValid() && m_since.elapsed() <= kWindowMs) {
        if (const std::optional<QPolygonF> merged = livesketch::merge(m_lastLine, stroke, tol)) {
            const SubPath path = fit(*merged);
            const QTransform toLocal = last->transform().inverted();
            ed.modifyCurve(m_last, [&](CurveObject& c) {
                SubPath local = path;
                for (CurveNode& n : local.nodes) {
                    n.point = toLocal.map(n.point);
                    n.c1 = toLocal.map(n.c1);
                    n.c2 = toLocal.map(n.c2);
                }
                c.setSubPaths({local});
            }, QObject::tr("LiveSketch"));
            m_lastLine = *merged;
            m_since.restart();
            return;
        }
    }
    auto curve = std::make_unique<CurveObject>(QList<SubPath>{fit(stroke)});
    curve->setStyle(ed.defaultStyle());
    m_last = ed.addObject(std::move(curve), QObject::tr("LiveSketch"));
    m_lastLine = stroke;
    m_since.restart();
}

void LiveSketchTool::paintOverlay(QPainter& p)
{
    if (m_stroke.size() < 2)
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor(90, 160, 234), 1.5));
    QPolygonF screen;
    for (const QPointF& d : m_stroke)
        screen << m_canvas.toScreen(d);
    p.drawPolyline(screen);
    p.restore();
}

} // namespace vek
