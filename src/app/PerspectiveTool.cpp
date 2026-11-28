#include "PerspectiveTool.h"

#include "Canvas.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

namespace vek {

namespace {

constexpr double kHandle = 5.0;

} // namespace

void PerspectiveTool::activate()
{
    m_target = 0;
    m_drag = -1;
    Editor& ed = m_canvas.editor();
    const QList<const DrawObject*> objects = ed.selectedObjects();
    if (objects.size() != 1 || ed.isLocked(objects.first()->id()))
        return;
    // Erst beim ersten Ziehen an einer Ecke in Kurven umwandeln (moveCorner): nur das Werkzeug wählen soll
    // aus einem Rechteck keine Kurve machen
    const DrawObject* o = objects.first();
    const QPainterPath path = o->path();
    if (path.isEmpty())
        return;
    m_target = o->id();
    // Knoten in Seitenkoordinaten (die Kurve trägt ihre Transformation)
    m_original = CurveObject::fromPath(path)->subPaths();
    m_box = path.boundingRect();
    m_quad = QPolygonF({m_box.topLeft(), m_box.topRight(), m_box.bottomRight(), m_box.bottomLeft()});
    m_canvas.setCursor(Qt::CrossCursor);
    m_canvas.update();
}

void PerspectiveTool::deactivate()
{
    m_target = 0;
    m_drag = -1;
}

QList<SubPath> PerspectiveTool::mapped(const QPolygonF& quad) const
{
    QTransform t;
    if (!QTransform::quadToQuad(QPolygonF({m_box.topLeft(), m_box.topRight(), m_box.bottomRight(), m_box.bottomLeft()}), quad, t))
        return m_original;
    QList<SubPath> out = m_original;
    for (SubPath& sp : out) {
        for (CurveNode& n : sp.nodes) {
            n.point = t.map(n.point);
            n.c1 = t.map(n.c1);
            n.c2 = t.map(n.c2);
        }
    }
    return out;
}

void PerspectiveTool::moveCorner(int corner, const QPointF& doc)
{
    if (!m_target || corner < 0 || corner > 3)
        return;
    m_quad[corner] = doc;
    const QList<SubPath> paths = mapped(m_quad);
    Editor& ed = m_canvas.editor();
    const std::size_t mark = ed.document().undoMark();
    if (!ed.document().findAs<CurveObject>(m_target)) {
        ed.setSelection({m_target});
        ed.convertSelectionToCurves();
        const QList<const DrawObject*> sel = ed.selectedObjects();
        const auto* curve = sel.size() == 1 ? node_cast<CurveObject>(sel.first()) : nullptr;
        if (!curve) {
            m_target = 0;
            m_canvas.update();
            return;
        }
        m_target = curve->id();
    }
    ed.modifyCurve(m_target, [&paths](CurveObject& c) {
        c.setTransform(QTransform());
        c.setSubPaths(paths);
    }, QObject::tr("Perspektive"));
    // Umwandeln und Verzerren: ein Rückgängig-Schritt
    ed.document().mergeUndo(mark, QObject::tr("Perspektive"));
    m_canvas.update();
}

void PerspectiveTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton || !m_target)
        return;
    const QPointF s = m_canvas.toScreen(doc);
    for (int i = 0; i < 4; ++i) {
        const QPointF h = m_canvas.toScreen(m_quad[i]);
        if (std::abs(h.x() - s.x()) <= kHandle + 2 && std::abs(h.y() - s.y()) <= kHandle + 2) {
            m_drag = i;
            return;
        }
    }
}

void PerspectiveTool::mouseMove(QMouseEvent*, const QPointF& doc)
{
    if (m_drag < 0)
        return;
    m_quad[m_drag] = doc;
    m_canvas.update();
}

void PerspectiveTool::mouseRelease(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton || m_drag < 0)
        return;
    const int corner = m_drag;
    m_drag = -1;
    moveCorner(corner, doc);
}

bool PerspectiveTool::keyPress(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        m_canvas.setTool(ToolId::Pick);
        return true;
    }
    return false;
}

void PerspectiveTool::paintOverlay(QPainter& p)
{
    if (!m_target)
        return;
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    const QTransform view = m_canvas.viewTransform();
    if (m_drag >= 0) {
        p.setPen(QPen(Canvas::previewColor(), 1.0));
        p.setBrush(Qt::NoBrush);
        p.drawPath(view.map(CurveObject::toPainterPath(mapped(m_quad))));
    }
    // Perspektivisches Raster: gestricheltes Viereck mit Teilungen
    QTransform t;
    QTransform::quadToQuad(QPolygonF({m_box.topLeft(), m_box.topRight(), m_box.bottomRight(), m_box.bottomLeft()}), m_quad, t);
    p.setPen(QPen(QColor(0xd0, 0x30, 0x30), 1.0, Qt::DashLine));
    for (int i = 0; i <= 4; ++i) {
        const double f = i / 4.0;
        p.drawLine(view.map(t.map(QPointF(m_box.left() + m_box.width() * f, m_box.top()))),
                   view.map(t.map(QPointF(m_box.left() + m_box.width() * f, m_box.bottom()))));
        p.drawLine(view.map(t.map(QPointF(m_box.left(), m_box.top() + m_box.height() * f))),
                   view.map(t.map(QPointF(m_box.right(), m_box.top() + m_box.height() * f))));
    }
    p.setPen(QPen(Qt::black, 1.0));
    p.setBrush(Qt::white);
    for (const QPointF& c : m_quad) {
        const QPointF s = view.map(c);
        p.drawRect(QRectF(s.x() - kHandle, s.y() - kHandle, 2 * kHandle, 2 * kHandle));
    }
    p.restore();
}

} // namespace vek
