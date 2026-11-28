#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QPainterPath>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QTransform>
#include <QString>

namespace vek {

// Live-Pfadeffekte (Effekte > Pfadeffekte): nicht-destruktiv, der Reihe nach auf die Form des
// Objekts in Dokumentkoordinaten (mm) angewendet. Die Originalform bleibt bearbeitbar (Formwerkzeug),
// gezeichnet, getroffen und exportiert wird das Ergebnis. "In Kurven konvertieren" übernimmt es.
struct PathEffect {
    enum class Type {
        Roughen,        // Aufrauen: Punkte zufällig quer zur Linie versetzt
        RoundCorners,   // Ecken abrunden (Radius)
        Bend,           // Biegen: entlang eines Kreisbogens krümmen (Stärke in %)
        PatternAlongPath, // Muster entlang Pfad: eine Form entlang der Linie wiederholen oder strecken
        Mirror,         // Spiegelsymmetrie an einer Achse durch center (Winkel)
        RotateCopies,   // Rotationssymmetrie: count Kopien um center
        Perspective,    // Perspektive: reference (flach) auf das Viereck quad abbilden
    };
    Type type = Type::Roughen;
    bool enabled = true;
    // Aufrauen
    double segment = 2.0;   // mm zwischen den Punkten
    double amplitude = 1.0; // mm grösster Versatz
    int seed = 1;
    bool smooth = true;
    // Ecken abrunden
    double radius = 3.0;
    // Biegen: -100..100 (% eines Halbkreises über die Breite)
    double bend = 40.0;
    // Muster entlang Pfad
    QPainterPath pattern;   // Form (beliebige Lage, wird an ihrem Rechteck ausgerichtet)
    bool repeat = true;     // wiederholen, sonst einmal über die ganze Länge strecken
    double spacing = 0.0;   // mm zwischen den Wiederholungen
    double width = 100.0;   // % Breite quer zur Linie
    // Symmetrie
    QPointF center;
    double angle = 90.0;    // Achse (Grad, 90 = senkrecht)
    int count = 6;          // Rotationskopien inklusive Original
    bool keepOriginal = true;
    // Perspektive: Ecken oben links, oben rechts, unten rechts, unten links
    QPolygonF quad;
    QRectF reference;
    // Projektive Abbildung reference -> quad (ungültig: identisch)
    QTransform homography() const;

    QPainterPath apply(const QPainterPath& path) const;
    QJsonObject toJson() const;
    static PathEffect fromJson(const QJsonObject& json);
    static QString name(Type type); // übersetzter Name
    friend bool operator==(const PathEffect&, const PathEffect&) = default;
};

namespace patheffects {
QPainterPath apply(const QList<PathEffect>& effects, const QPainterPath& path);
QJsonArray toJson(const QList<PathEffect>& effects);
QList<PathEffect> fromJson(const QJsonArray& json);
} // namespace patheffects

} // namespace vek
