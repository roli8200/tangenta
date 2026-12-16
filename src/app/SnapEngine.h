#pragma once

#include "EqualSpacing.h"
#include "Node.h"
#include "Page.h"

#include <QHash>
#include <QList>
#include <QColor>
#include <QLineF>
#include <QPointF>
#include <QSizeF>
#include <QString>

#include <optional>

namespace vek {

class Canvas;

struct SnapResult {
    QPointF point;
    QString hint; // "Knoten", "Mittelpunkt", "Rand", "Hilfslinie", "Seite"; leer = nicht eingerastet
    // Zu zeichnende Hilfslinien (dynamische bzw. Ausrichtungshilfslinien), Seitenkoordinaten
    QList<QLineF> lines{};
    QColor lineColor{};
    // Gleiche Abstände (violett, mit Mass) und Seitenmitte beim Verschieben und Ändern der Grösse (B3); auch ohne
    // Einrasten gezeichnet, wenn die Abstände gerade gleich sind
    QList<spacing::Gap> gaps{};
    QList<QLineF> centerLines{};
    bool snapped() const { return !hint.isEmpty(); }
};

// Einrasten an Objektknoten, Objektmitten, Objekträndern, Hilfslinien und Seite.
// Fangradius in Bildschirmpixeln, damit er bei jedem Zoom gleich gross wirkt.
class SnapEngine {
public:
    SnapEngine(const Canvas& canvas, const QList<NodeId>& exclude = {});

    // Rastet einen Punkt ein
    SnapResult snap(const QPointF& point) const;
    // Verschiebt mehrere Quellpunkte gemeinsam um delta und korrigiert delta so, dass der
    // am nächsten liegende Quellpunkt einrastet. Liefert das korrigierte delta.
    QPointF snapDelta(const QList<QPointF>& sources, const QPointF& delta, SnapResult* result) const;
    // Textgrundlinien (Quellpunkte auf Grundlinien) am Grundlinienraster: senkrechte Lage von delta so
    // korrigiert, dass die nächste Grundlinie auf einer Rasterlinie liegt; leer = keine im Fangradius
    std::optional<double> snapBaselineY(const QList<QPointF>& baselines, const QPointF& delta, SnapResult* result) const;

    static constexpr double ThresholdPx = 8.0;

    // --- Gleiche Abstände und Seitenmitte (Perspektiven B3, ROKA 14.12.2026), beide Perspektiven; Optionen ›
    // Arbeitsbereich › Ausrichtungshilfslinien «Gleiche Abstände anzeigen» (ws/alignguides/equalSpacing)
    static constexpr double SpacingThresholdPx = 6.0;
    // Begrenzungen der übrigen Objekte sammeln (nur das Auswahlwerkzeug, nicht bei jedem snap() der Zeichenwerkzeuge)
    void prepareSpacing(const Canvas& canvas, const QList<NodeId>& exclude);
    bool spacingEnabled() const { return m_spacing; }
    // Verschieben: delta der Auswahl (Begrenzung bounds vor dem Ziehen) je Richtung auf gleiche Abstände bzw. die
    // Seitenmitte korrigieren, sofern das übrige Einrasten die Richtung nicht schon festgelegt hat (lockX/lockY);
    // Markierungen nach result. Liefert das korrigierte delta.
    QPointF snapSpacing(const QRectF& bounds, const QPointF& delta, bool lockX, bool lockY, SnapResult* result) const;
    // Grösse ändern: rect = neue Begrenzung, edges = bewegte Kanten; Korrektur der bewegten Kanten (x bzw. y)
    QPointF snapSpacingEdges(const QRectF& rect, Qt::Edges edges, bool lockX, bool lockY, SnapResult* result) const;
    // Nur anzeigen: gleiche Abstände (und mit withCenter die Seitenmitte) an der Lage rect
    void markSpacing(const QRectF& rect, bool withCenter, SnapResult* result) const;

    // Hilfslinie beim Ziehen (ROKA 28.11.): je nach «Ausrichten an» an Objekten (Ecken, Mitten, Knoten), an der
    // Seite (Ränder, Mitte) und an parallelen Hilfslinien einrasten. Liefert die Verschiebung entlang der
    // Normalen der Linie, damit sie eingerastet ist (nichts = nichts im Fangradius); ignoreGuide = die gezogene
    static std::optional<double> snapGuide(const Canvas& canvas, const Guide& guide, int ignoreGuide = -1, QString* hint = nullptr);

private:
    struct Target {
        QPointF point;
        QString hint;
    };
    struct Line {
        double value;
        QString hint;
        // Ausrichtungshilfslinie: Ausdehnung des Objekts quer zur Linie (für die Anzeige)
        double from = 0.0;
        double to = 0.0;
        bool alignment = false;
    };
    struct Anchor {
        QPointF point;
    };
    SnapResult snapToDynamicGuides(const QPointF& p) const;

    SnapResult snapToPoints(const QPointF& p) const;
    SnapResult snapToLines(const QPointF& p) const;
    // Rasterverzeichnis für Knoten und Randstücke: beim Ziehen vieler Objekte über viele andere (Liedtexte,
    // Noten) sonst Millionen Abstände je Mausbewegung
    void buildIndex();
    quint64 cellKey(int ix, int iy) const { return (quint64(quint32(ix)) << 32) | quint32(iy); }

    double m_threshold; // mm
    QSizeF m_grid;      // Gitterabstand in mm, leer = nicht am Gitter
    QList<Target> m_points;
    QList<QPolygonF> m_outlines;
    struct Segment {
        QPointF a, b;
    };
    double m_cell = 1.0;                     // Zellweite des Verzeichnisses, mm
    QHash<quint64, QList<int>> m_pointCells; // Zelle -> Index in m_points
    QList<Segment> m_segments;               // alle Randstücke
    QHash<quint64, QList<int>> m_segmentCells;
    QList<int> m_longSegments;               // über sehr viele Zellen: immer prüfen
    QList<Line> m_xLines; // senkrechte Linien x = value
    QList<Line> m_yLines; // waagrechte Linien y = value
    QList<double> m_baselineGrid; // Linien des Grundlinienrasters (auch in m_yLines)
    QList<Guide> m_slanted; // schräge Hilfslinien
    // Dynamische Hilfslinien: Ausgangspunkte und Winkel (Grad gegen den Uhrzeigersinn)
    QList<QPointF> m_anchors;
    QList<double> m_angles;
    double m_markDistance = 0.0; // 0 = nicht an Marken
    bool m_angleTip = true;
    bool m_distanceTip = true;
    QColor m_alignColor;
    double m_pixel = 0.0; // Pixelgitter in mm, 0 = aus
    // Gleiche Abstände (B3)
    bool m_spacing = false;
    QList<QRectF> m_spacingRects;
    QSizeF m_spacingPage;
    double m_spacingTolerance = 0.0;
};

} // namespace vek
