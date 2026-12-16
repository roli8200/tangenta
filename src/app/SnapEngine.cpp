#include "SnapEngine.h"

#include "BaselineGrid.h"

#include "Canvas.h"
#include "Options.h"

#include <cmath>
#include <QtMath>
#include <functional>
#include <limits>

namespace vek {

namespace {

double distance(const QPointF& a, const QPointF& b)
{
    return std::hypot(a.x() - b.x(), a.y() - b.y());
}

QPointF nearestOnSegment(const QPointF& p, const QPointF& a, const QPointF& b)
{
    const QPointF ab = b - a;
    const double len2 = QPointF::dotProduct(ab, ab);
    if (len2 == 0.0)
        return a;
    const double t = std::clamp(QPointF::dotProduct(p - a, ab) / len2, 0.0, 1.0);
    return a + ab * t;
}

// Knoten eines Pfads: Anfangs- und Endpunkte der Segmente, ohne Kontrollpunkte
QList<QPointF> pathNodes(const QPainterPath& path)
{
    QList<QPointF> nodes;
    for (int i = 0; i < path.elementCount(); ++i) {
        const QPainterPath::Element e = path.elementAt(i);
        if (e.isMoveTo() || e.isLineTo()) {
            nodes.append(e);
        } else if (e.isCurveTo() && i + 2 < path.elementCount()) {
            nodes.append(path.elementAt(i + 2));
            i += 2;
        }
    }
    return nodes;
}

} // namespace

SnapEngine::SnapEngine(const Canvas& canvas, const QList<NodeId>& exclude)
    : m_threshold(canvas.pixelsToDoc(Options::instance().number(QStringLiteral("ws/snap/radius"))))
{
    const Editor& ed = canvas.editor();
    const SnapSettings& s = ed.snapSettings();
    const Options& o = Options::instance();
    const QStringList modes = o.text(QStringLiteral("ws/snap/modes")).split(QLatin1Char(','));
    const bool nodes = modes.contains(QLatin1String("node"));
    const bool centers = modes.contains(QLatin1String("center"));
    const bool edges = modes.contains(QLatin1String("edge"));
    // Pixelgitter (96 dpi) ab 800 % Vergrösserung
    if (o.flag(QStringLiteral("doc/grid/pixel/snap")) && canvas.zoomPercent() >= 800.0)
        m_pixel = 25.4 / 96.0;
    // Grundlinienraster: waagrechte Linien, auch die einzeln verschobenen
    if (o.flag(QStringLiteral("doc/grid/baseline/snap"))) {
        for (const double y : BaselineGrid::fromOptions().lines(ed.currentPage().size().height())) {
            m_yLines.append({y, QObject::tr("Grundlinienraster")});
            m_baselineGrid.append(y);
        }
    }
    // Dynamische Hilfslinien: aus Knoten und Mitten der Objekte unter festen Winkeln
    if (o.flag(QStringLiteral("ws/dynguides/enabled"))) {
        for (const QString& a : o.text(QStringLiteral("ws/dynguides/angles")).split(QLatin1Char(','), Qt::SkipEmptyParts))
            m_angles << a.toDouble();
        if (o.flag(QStringLiteral("ws/dynguides/snapToMarks")))
            m_markDistance = o.number(QStringLiteral("ws/dynguides/distance"));
        m_angleTip = o.flag(QStringLiteral("ws/dynguides/angleTip"));
        m_distanceTip = o.flag(QStringLiteral("ws/dynguides/distanceTip"));
        for (const DrawObject* obj : ed.pickableObjects()) {
            if (exclude.contains(obj->id()))
                continue;
            m_anchors << obj->boundingRect().center();
            for (const QPointF& p : pathNodes(obj->snapPath())) {
                if (m_anchors.size() > 400)
                    break;
                m_anchors << p;
            }
        }
    }
    // Ausrichtungshilfslinien: Kanten und Mitten der übrigen Objekte (Gruppe als Ganzes oder einzeln)
    if (o.flag(QStringLiteral("ws/alignguides/enabled"))) {
        m_alignColor = o.color(QStringLiteral("ws/alignguides/color"));
        const bool centers = o.flag(QStringLiteral("ws/alignguides/centerEdges"));
        const bool margins = o.flag(QStringLiteral("ws/alignguides/useMargins"));
        const bool marginsOnly = margins && o.integer(QStringLiteral("ws/alignguides/marginScope")) == 0;
        const double margin = o.number(QStringLiteral("ws/alignguides/margin"));
        const bool single = o.integer(QStringLiteral("ws/alignguides/scope")) == 1;
        QList<const DrawObject*> objects;
        std::function<void(const DrawObject*)> add = [&](const DrawObject* d) {
            if (single && d->childCount() > 0) {
                for (int i = 0; i < d->childCount(); ++i)
                    if (const auto* c = dynamic_cast<const DrawObject*>(d->child(i)))
                        add(c);
            } else {
                objects << d;
            }
        };
        for (const DrawObject* obj : ed.pickableObjects())
            if (!exclude.contains(obj->id()))
                add(obj);
        const QString align = QObject::tr("Ausrichtung");
        for (const DrawObject* obj : objects) {
            const QRectF b = obj->boundingRect();
            QList<double> xs;
            QList<double> ys;
            if (!marginsOnly) {
                xs << b.left() << b.right();
                ys << b.top() << b.bottom();
                if (centers) {
                    xs << b.center().x();
                    ys << b.center().y();
                }
            }
            if (margins) {
                xs << b.left() - margin << b.right() + margin;
                ys << b.top() - margin << b.bottom() + margin;
            }
            for (double x : xs)
                m_xLines.append({x, align, b.top(), b.bottom(), true});
            for (double y : ys)
                m_yLines.append({y, align, b.left(), b.right(), true});
        }
    }
    if (o.flag(QStringLiteral("doc/grid/snap"))) {
        const bool spacing = o.integer(QStringLiteral("doc/grid/mode")) == 1;
        const double h = o.number(QStringLiteral("doc/grid/h"));
        const double v = o.number(QStringLiteral("doc/grid/v"));
        if (h > 0 && v > 0)
            m_grid = spacing ? QSizeF(h, v) : QSizeF(1.0 / h, 1.0 / v);
    }
    const QString node = QObject::tr("Knoten");
    const QString center = QObject::tr("Mittelpunkt");
    const QString guide = QObject::tr("Hilfslinie");
    const QString page = QObject::tr("Seite");

    if (s.objects) {
        for (const DrawObject* o : ed.pickableObjects()) {
            if (exclude.contains(o->id()))
                continue;
            const QPainterPath path = o->snapPath();
            if (nodes) {
                for (const QPointF& p : pathNodes(path))
                    m_points.append({p, node});
            }
            if (centers)
                m_points.append({o->boundingRect().center(), center});
            if (edges)
                m_outlines.append(path.toSubpathPolygons());
        }
    }
    if (s.guides && canvas.guidesVisible()) {
        for (const Guide& g : ed.guides()) {
            if (g.isVertical())
                m_xLines.append({g.anchor.x(), guide});
            else if (g.isHorizontal())
                m_yLines.append({g.anchor.y(), guide});
            else
                m_slanted.append(g);
        }
    }
    if (s.page) {
        const QSizeF size = ed.currentPage().size();
        for (double x : {0.0, size.width() / 2.0, size.width()})
            m_xLines.append({x, page});
        for (double y : {0.0, size.height() / 2.0, size.height()})
            m_yLines.append({y, page});
    }
    buildIndex();
}

std::optional<double> SnapEngine::snapGuide(const Canvas& canvas, const Guide& guide, int ignoreGuide, QString* hint)
{
    const Editor& ed = canvas.editor();
    const SnapSettings& s = ed.snapSettings();
    const Options& o = Options::instance();
    const double threshold = canvas.pixelsToDoc(o.number(QStringLiteral("ws/snap/radius")));
    const QPointF n = guide.normal();
    std::optional<double> best;
    double bestDistance = threshold;
    QString bestHint;
    auto consider = [&](const QPointF& p, const QString& what) {
        const double offset = QPointF::dotProduct(p - guide.anchor, n);
        if (std::abs(offset) < bestDistance) {
            bestDistance = std::abs(offset);
            best = offset;
            bestHint = what;
        }
    };
    if (s.objects) {
        const bool nodes = o.text(QStringLiteral("ws/snap/modes")).split(QLatin1Char(',')).contains(QLatin1String("node"));
        const QString edge = QObject::tr("Rand");
        const QString center = QObject::tr("Mittelpunkt");
        const QString node = QObject::tr("Knoten");
        int nodeCount = 0;
        for (const DrawObject* obj : ed.pickableObjects()) {
            const QRectF b = obj->boundingRect();
            for (const QPointF& c : {b.topLeft(), b.topRight(), b.bottomLeft(), b.bottomRight()})
                consider(c, edge);
            consider(b.center(), center);
            if (nodes)
                for (const QPointF& p : pathNodes(obj->snapPath())) {
                    if (++nodeCount > 5000)
                        break;
                    consider(p, node);
                }
        }
    }
    if (s.page) {
        const QSizeF size = ed.currentPage().size();
        const QString page = QObject::tr("Seite");
        for (double x : {0.0, size.width() / 2.0, size.width()})
            for (double y : {0.0, size.height() / 2.0, size.height()})
                consider(QPointF(x, y), page);
    }
    if (s.guides && canvas.guidesVisible()) {
        const QList<Guide>& guides = ed.guides();
        const QPointF d = guide.direction();
        for (int i = 0; i < guides.size(); ++i) {
            const QPointF e = guides[i].direction();
            if (i != ignoreGuide && std::abs(d.x() * e.y() - d.y() * e.x()) < 1e-6) // nur parallele
                consider(guides[i].anchor, QObject::tr("Hilfslinie"));
        }
    }
    if (hint)
        *hint = bestHint;
    return best;
}

void SnapEngine::buildIndex()
{
    m_cell = std::max(m_threshold, 0.25);
    auto cellOf = [this](double v) { return int(std::floor(v / m_cell)); };
    for (int i = 0; i < m_points.size(); ++i)
        m_pointCells[cellKey(cellOf(m_points[i].point.x()), cellOf(m_points[i].point.y()))].append(i);
    for (const QPolygonF& poly : std::as_const(m_outlines)) {
        for (int i = 0; i + 1 < poly.size(); ++i) {
            const int index = int(m_segments.size());
            m_segments.append({poly[i], poly[i + 1]});
            const int x0 = cellOf(std::min(poly[i].x(), poly[i + 1].x())), x1 = cellOf(std::max(poly[i].x(), poly[i + 1].x()));
            const int y0 = cellOf(std::min(poly[i].y(), poly[i + 1].y())), y1 = cellOf(std::max(poly[i].y(), poly[i + 1].y()));
            if (qint64(x1 - x0 + 1) * (y1 - y0 + 1) > 256) {
                m_longSegments.append(index);
                continue;
            }
            for (int x = x0; x <= x1; ++x)
                for (int y = y0; y <= y1; ++y)
                    m_segmentCells[cellKey(x, y)].append(index);
        }
    }
}

SnapResult SnapEngine::snapToPoints(const QPointF& p) const
{
    SnapResult best;
    double bestDist = m_threshold;
    // nur die Zellen im Fangradius
    const int x0 = int(std::floor((p.x() - m_threshold) / m_cell)), x1 = int(std::floor((p.x() + m_threshold) / m_cell));
    const int y0 = int(std::floor((p.y() - m_threshold) / m_cell)), y1 = int(std::floor((p.y() + m_threshold) / m_cell));
    for (int x = x0; x <= x1; ++x)
        for (int y = y0; y <= y1; ++y) {
            const auto it = m_pointCells.constFind(cellKey(x, y));
            if (it == m_pointCells.constEnd())
                continue;
            for (int i : *it) {
                const Target& t = m_points[i];
                const double d = distance(p, t.point);
                if (d <= bestDist) {
                    bestDist = d;
                    best = {t.point, t.hint};
                }
            }
        }
    if (best.snapped())
        return best;

    auto segment = [&](int i) {
        const QPointF q = nearestOnSegment(p, m_segments[i].a, m_segments[i].b);
        const double d = distance(p, q);
        if (d <= bestDist) {
            bestDist = d;
            best = {q, QObject::tr("Rand")};
        }
    };
    for (int x = x0; x <= x1; ++x)
        for (int y = y0; y <= y1; ++y) {
            const auto it = m_segmentCells.constFind(cellKey(x, y));
            if (it != m_segmentCells.constEnd())
                for (int i : *it)
                    segment(i);
        }
    for (int i : m_longSegments)
        segment(i);
    return best;
}

SnapResult SnapEngine::snapToLines(const QPointF& p) const
{
    SnapResult result{p, QString()};
    auto nearest = [this](const QList<Line>& lines, double v, const Line** hit) {
        double bestDist = m_threshold;
        for (const Line& l : lines) {
            const double d = std::abs(l.value - v);
            if (d <= bestDist) {
                bestDist = d;
                *hit = &l;
            }
        }
    };
    const Line* xHit = nullptr;
    const Line* yHit = nullptr;
    nearest(m_xLines, p.x(), &xHit);
    nearest(m_yLines, p.y(), &yHit);
    if (xHit) {
        result.point.setX(xHit->value);
        result.hint = xHit->hint;
    }
    if (yHit) {
        result.point.setY(yHit->value);
        if (!xHit || yHit->hint == QObject::tr("Hilfslinie"))
            result.hint = yHit->hint;
    }
    // Ausrichtungshilfslinien zeigen die Linie vom Objekt bis zur Maus
    if (xHit && xHit->alignment) {
        result.lines << QLineF(QPointF(xHit->value, std::min(xHit->from, p.y())), QPointF(xHit->value, std::max(xHit->to, p.y())));
        result.lineColor = m_alignColor;
    }
    if (yHit && yHit->alignment) {
        result.lines << QLineF(QPointF(std::min(yHit->from, p.x()), yHit->value), QPointF(std::max(yHit->to, p.x()), yHit->value));
        result.lineColor = m_alignColor;
    }
    // Pixelgitter
    if (m_pixel > 0 && !result.snapped()) {
        result.point = QPointF(std::round(p.x() / m_pixel) * m_pixel, std::round(p.y() / m_pixel) * m_pixel);
        result.hint = QObject::tr("Pixel");
    }
    // Dokumentgitter: nächste Gitterlinie je Richtung
    if (!m_grid.isEmpty()) {
        const QString grid = QObject::tr("Gitter");
        if (!xHit) {
            const double gx = std::round(p.x() / m_grid.width()) * m_grid.width();
            if (std::abs(gx - p.x()) <= m_threshold) {
                result.point.setX(gx);
                result.hint = grid;
            }
        }
        if (!yHit) {
            const double gy = std::round(p.y() / m_grid.height()) * m_grid.height();
            if (std::abs(gy - p.y()) <= m_threshold) {
                result.point.setY(gy);
                if (result.hint.isEmpty())
                    result.hint = grid;
            }
        }
    }
    if (!result.snapped()) {
        double bestDist = m_threshold;
        for (const Guide& g : m_slanted) {
            const double d = std::abs(g.distance(p));
            if (d <= bestDist) {
                bestDist = d;
                result = {g.project(p), QObject::tr("Hilfslinie")};
            }
        }
    }
    return result;
}

SnapResult SnapEngine::snapToDynamicGuides(const QPointF& p) const
{
    SnapResult best;
    double bestDist = m_threshold;
    for (const QPointF& a : m_anchors) {
        for (double angle : m_angles) {
            const double rad = angle * M_PI / 180.0;
            const QPointF dir(std::cos(rad), -std::sin(rad)); // gegen den Uhrzeigersinn, y nach unten
            const QPointF d = p - a;
            double along = QPointF::dotProduct(d, dir);
            const double across = std::abs(d.x() * dir.y() - d.y() * dir.x());
            if (across > bestDist || std::abs(along) < m_threshold)
                continue;
            if (m_markDistance > 0)
                along = std::round(along / m_markDistance) * m_markDistance;
            bestDist = across;
            const QPointF q = a + dir * along;
            QString hint = QObject::tr("Dynamische Hilfslinie");
            if (m_angleTip)
                hint += QStringLiteral(" %1°").arg(std::fmod(angle + (along < 0 ? 180.0 : 0.0), 360.0), 0, 'f', 0);
            if (m_distanceTip)
                hint += QStringLiteral(", %1 mm").arg(std::abs(along), 0, 'f', 2);
            best = {q, hint, {QLineF(a - dir * 1000.0, a + dir * 1000.0)}, QColor(0x2b, 0x9a, 0x3c)};
        }
    }
    return best;
}

std::optional<double> SnapEngine::snapBaselineY(const QList<QPointF>& baselines, const QPointF& delta, SnapResult* result) const
{
    std::optional<double> best;
    double bestDistance = m_threshold;
    for (const QPointF& s : baselines) {
        const QPointF q = s + delta;
        for (const double y : m_baselineGrid) {
            if (std::abs(y - q.y()) <= bestDistance) {
                bestDistance = std::abs(y - q.y());
                best = delta.y() + (y - q.y());
                if (result)
                    *result = SnapResult{QPointF(q.x(), y), QObject::tr("Grundlinienraster")};
            }
        }
    }
    return best;
}

SnapResult SnapEngine::snap(const QPointF& point) const
{
    SnapResult r = snapToPoints(point);
    if (r.snapped())
        return r;
    r = snapToDynamicGuides(point);
    if (r.snapped())
        return r;
    return snapToLines(point);
}

QPointF SnapEngine::snapDelta(const QList<QPointF>& sources, const QPointF& delta, SnapResult* result) const
{
    // Hilfslinien zuerst ausmessen: mit mehreren gewählten Objekten gibt es so viele Quellpunkte, dass fast immer
    // einer an irgendeinem Punkt einrastete und die Hilfslinie nie zum Zug kam (ROKA 27.11.). Eine nähere
    // Hilfslinie gewinnt darum gegen einen Punkt.
    QPointF guideCorrection;
    SnapResult guideHit;
    double guideDist = std::numeric_limits<double>::max();
    {
        const QString guide = QObject::tr("Hilfslinie");
        double gx = std::numeric_limits<double>::max(), gy = std::numeric_limits<double>::max();
        for (const QPointF& s : sources) {
            const QPointF q = s + delta;
            const SnapResult r = snapToLines(q);
            if (!r.snapped() || r.hint != guide)
                continue;
            const QPointF c = r.point - q;
            if (std::abs(c.x()) < gx && c.x() != 0.0) {
                gx = std::abs(c.x());
                guideCorrection.setX(c.x());
                guideHit = r;
            }
            if (std::abs(c.y()) < gy && c.y() != 0.0) {
                gy = std::abs(c.y());
                guideCorrection.setY(c.y());
                guideHit = r;
            }
            if (c.isNull()) {
                guideHit = r;
                guideCorrection = QPointF(); // liegt schon genau auf der Hilfslinie: nichts verschieben
                gx = gy = 0.0;
            }
        }
        if (guideHit.snapped())
            guideDist = std::min(gx, gy);
    }
    // Zuerst Punkt auf Punkt/Rand: der Quellpunkt mit der kleinsten Korrektur gewinnt
    double bestDist = std::numeric_limits<double>::max();
    SnapResult bestPoint;
    QPointF bestCorrection;
    for (const QPointF& s : sources) {
        const QPointF q = s + delta;
        const SnapResult r = snapToPoints(q);
        if (r.snapped() && distance(q, r.point) < bestDist) {
            bestDist = distance(q, r.point);
            bestPoint = r;
            bestCorrection = r.point - q;
        }
    }
    if (bestPoint.snapped() && bestDist <= guideDist) {
        if (result)
            *result = bestPoint;
        return delta + bestCorrection;
    }
    if (guideHit.snapped()) {
        if (result)
            *result = guideHit;
        return delta + guideCorrection;
    }
    // Dann dynamische Hilfslinien
    for (const QPointF& s : sources) {
        const QPointF q = s + delta;
        const SnapResult r = snapToDynamicGuides(q);
        if (r.snapped() && distance(q, r.point) < bestDist) {
            bestDist = distance(q, r.point);
            bestPoint = r;
            bestCorrection = r.point - q;
        }
    }
    if (bestPoint.snapped()) {
        if (result)
            *result = bestPoint;
        return delta + bestCorrection;
    }

    // Sonst Linien, waagrecht und senkrecht getrennt
    double bestDx = std::numeric_limits<double>::max();
    double bestDy = std::numeric_limits<double>::max();
    SnapResult lineHit;
    QPointF correction;
    for (const QPointF& s : sources) {
        const QPointF q = s + delta;
        const SnapResult r = snapToLines(q);
        if (!r.snapped())
            continue;
        const QPointF c = r.point - q;
        if (c.x() != 0.0 && std::abs(c.x()) < bestDx) {
            bestDx = std::abs(c.x());
            correction.setX(c.x());
            lineHit = r;
        }
        if (c.y() != 0.0 && std::abs(c.y()) < bestDy) {
            bestDy = std::abs(c.y());
            correction.setY(c.y());
            lineHit = r;
        }
        if (c.isNull()) { // liegt exakt auf einer Linie
            lineHit = r;
        }
    }
    if (result)
        *result = lineHit;
    return delta + correction;
}

// --- Gleiche Abstände und Seitenmitte (Perspektiven B3)

void SnapEngine::prepareSpacing(const Canvas& canvas, const QList<NodeId>& exclude)
{
    m_spacing = Options::instance().flag(QStringLiteral("ws/alignguides/equalSpacing"));
    m_spacingRects.clear();
    if (!m_spacing)
        return;
    const Editor& ed = canvas.editor();
    m_spacingTolerance = canvas.pixelsToDoc(SpacingThresholdPx);
    m_spacingPage = ed.currentPage().size();
    for (const DrawObject* obj : ed.pickableObjects()) {
        if (exclude.contains(obj->id()))
            continue;
        const QRectF b = obj->boundingRect();
        if (b.width() > 0.0 || b.height() > 0.0) // auch Linien (ohne Höhe bzw. Breite)
            m_spacingRects << b;
        if (m_spacingRects.size() >= 3000) // sehr viele Objekte: die ersten genügen
            break;
    }
}

namespace {
void takeMarks(const spacing::Result& r, SnapResult* result)
{
    if (!result)
        return;
    result->gaps = r.gaps;
    result->centerLines = r.centerLines;
}
} // namespace

QPointF SnapEngine::snapSpacing(const QRectF& bounds, const QPointF& delta, bool lockX, bool lockY, SnapResult* result) const
{
    if (!m_spacing || (bounds.width() <= 0.0 && bounds.height() <= 0.0))
        return delta;
    const spacing::Result r = spacing::snapMove(bounds.translated(delta), m_spacingRects, m_spacingPage, m_spacingTolerance, !lockX, !lockY);
    takeMarks(r, result);
    return delta + r.correction;
}

QPointF SnapEngine::snapSpacingEdges(const QRectF& rect, Qt::Edges edges, bool lockX, bool lockY, SnapResult* result) const
{
    if (!m_spacing || rect.width() <= 0.0 || rect.height() <= 0.0)
        return {};
    const spacing::Result r = spacing::snapEdges(rect, edges, m_spacingRects, m_spacingTolerance, !lockX, !lockY);
    takeMarks(r, result);
    return r.correction;
}

void SnapEngine::markSpacing(const QRectF& rect, bool withCenter, SnapResult* result) const
{
    if (!m_spacing || !result)
        return;
    takeMarks(spacing::measure(rect.normalized(), m_spacingRects, withCenter ? m_spacingPage : QSizeF()), result);
}

} // namespace vek
