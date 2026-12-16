#pragma once

#include <QLineF>
#include <QList>
#include <QPointF>
#include <QRectF>
#include <QSizeF>

namespace vek::spacing {

// Gleiche Abstände beim Ziehen (Perspektiven B3, ROKA 14.12.2026), in beiden Perspektiven: Liegt das gezogene Objekt
// in einer Reihe (bzw. Spalte) mit anderen, rastet es so ein, dass sein Abstand zum Nachbarn gleich ist wie der auf
// der anderen Seite oder wie der Abstand zwischen den nächsten Nachbarn; die gleichen Abstände werden mit ihrem Mass
// angezeigt. Dazu die Seitenmitte. Alles in Seitenkoordinaten (mm, y nach unten); Rechtecke sind Begrenzungsrahmen.
// Reihe = die übrigen Objekte, die das gezogene in der Höhe überlappen (Spalte: in der Breite).

// Ein gleicher Abstand: Strecke von Kante zu Kante (waagrecht oder senkrecht) und ihre Länge in mm
struct Gap {
    QLineF line;
    double length = 0.0;
};

struct Result {
    QPointF correction; // Verschiebung (bzw. der bewegten Kanten), damit die Abstände gleich sind; 0 = nicht eingerastet
    bool snappedX = false;
    bool snappedY = false;
    bool centerX = false; // senkrechte Seitenmitte eingerastet (sonst gleicher Abstand)
    bool centerY = false;
    QList<Gap> gaps;           // gleiche Abstände an der Lage nach der Korrektur
    QList<QLineF> centerLines; // Seitenmitten, auf denen die Mitte des Objekts liegt
    bool empty() const { return gaps.isEmpty() && centerLines.isEmpty(); }
};

// Kleinster Abstand, der als Abstand gilt (berührende Objekte zeigen nichts)
inline constexpr double MinGap = 0.01;

// Verschieben: moving = Begrenzung an der Lage vor dem Einrasten, others = übrige Objekte, page = Seitengrösse (leer =
// ohne Seitenmitte), tolerance = Fangweite in mm. allowX/allowY: Richtungen, die noch einrasten dürfen (die andere hat
// anderes Einrasten schon festgelegt); gezeigt wird in beiden Richtungen, was an der neuen Lage gleich ist.
Result snapMove(const QRectF& moving, const QList<QRectF>& others, const QSizeF& page, double tolerance, bool allowX = true,
                bool allowY = true);

// Grösse ändern: rect = Begrenzung mit den bewegten Kanten an der Lage vor dem Einrasten, edges = bewegte Kanten
// (höchstens eine je Richtung rastet ein); correction.x() gilt für die bewegte linke bzw. rechte Kante, .y() für die
// obere bzw. untere
Result snapEdges(const QRectF& rect, Qt::Edges edges, const QList<QRectF>& others, double tolerance, bool allowX = true,
                 bool allowY = true);

// Nur messen: gleiche Abstände (bis auf epsilon) und Seitenmitte an der Lage rect, ohne Einrasten
Result measure(const QRectF& rect, const QList<QRectF>& others, const QSizeF& page, double epsilon = 1e-3);

} // namespace vek::spacing
