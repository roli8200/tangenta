#pragma once

#include "Node.h"
#include "Tool.h"

#include <QElapsedTimer>
#include <QPolygonF>

#include <optional>

namespace vek {

// LiveSketch: Striche wie mit dem Bleistift; wer kurz danach nahe an der letzten Linie weiterzeichnet,
// verbessert sie: Überzeichnen mittelt die Linie, Weiterzeichnen am Ende verlängert sie. Erst eine Pause
// (Zeitfenster) oder ein Strich weit weg beginnt eine neue Linie.
namespace livesketch {
// Neuer Strich stroke zur Linie previous (beide Seitenkoordinaten, fein abgetastet). tolerance = wie nah
// «nahe» ist. Leer: nicht zusammenführen.
std::optional<QPolygonF> merge(const QPolygonF& previous, const QPolygonF& stroke, double tolerance);
QPolygonF resample(const QPolygonF& poly, double step);
} // namespace livesketch

class LiveSketchTool final : public Tool {
public:
    explicit LiveSketchTool(Canvas& canvas) : Tool(canvas) {}

    void activate() override;
    void deactivate() override;
    void mousePress(QMouseEvent* event, const QPointF& doc) override;
    void mouseMove(QMouseEvent* event, const QPointF& doc) override;
    void mouseRelease(QMouseEvent* event, const QPointF& doc) override;
    void paintOverlay(QPainter& p) override;

    // Zeitfenster in Millisekunden, in dem ein Strich die letzte Linie verbessert
    static constexpr int kWindowMs = 4000;
    // Für Tests: Strich ohne Maus
    void stroke(const QList<QPointF>& points);

private:
    void finish();

    bool m_drawing = false;
    QPolygonF m_stroke;
    NodeId m_last = InvalidNodeId;
    QPolygonF m_lastLine;
    QElapsedTimer m_since;
};

} // namespace vek
