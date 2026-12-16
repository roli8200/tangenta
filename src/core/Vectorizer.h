#pragma once

#include "CurveObject.h"

#include <QColor>
#include <QHash>
#include <QImage>
#include <QList>
#include <QPainterPath>
#include <QString>

#include <optional>
#include <vector>

namespace vek::trace {

// Bitmap vektorisieren wie SuperTrace (Umrissvektorisierung):
//  1. Farben auf höchstens `colors` reduzieren (k-Means), fast gleiche Farben zusammenlegen
//     und Kantenglättungs-Pixel (Mischfarben ohne eigene Fläche) der Nachbarfarbe zuschlagen,
//  2. Flecken unter einer Mindestgrösse dem Nachbarn zuschlagen (Detail),
//  3. optional den Hintergrund entfernen (häufigste Randfarbe oder vorgegebene Farbe),
//  4. je Farbe die Umrisse entlang der Pixelkanten verfolgen,
//  5. mit Potrace in Geraden, Ecken und Bézierkurven umwandeln.

enum class Preset { LineArt, Logo, DetailedLogo, Clipart, LowQuality, HighQuality };

// Art der Vektorisierung in SuperTrace (ROKA 28.11.): Flächen (Umriss), Striche in der Mitte dunkler Linien
// (Mittellinie) oder nur die Umrisse der Flächen als Linien (Konturlinien)
enum class Kind { Outline, Centerline, Contours };
QList<Preset> presets();
QString presetName(Preset preset);

struct Settings {
    int colors = 8;          // 2..64
    int detail = 50;         // 0..100: höher = kleinere Flecken bleiben
    int smoothing = 25;      // 0..100: Glättung der Umrisse
    int cornerSmoothing = 0; // 0..100: Kantenglättung, höher = rundere Ecken
    bool removeBackground = false;
    std::optional<QColor> background; // leer = automatisch (häufigste Farbe am Rand)
    // "Farbe aus ganzem Bild entfernen": sonst nur die mit dem Bildrand verbundenen Flächen
    bool removeColorEverywhere = false;
    // false: Flächen liegen gestapelt übereinander (keine Haarlinien zwischen Farben);
    // true: jede Fläche genau ihr eigener Bereich ("Überstand des Objekts entfernen")
    bool removeOverlap = false;
    // "Benachbarte gleichfarbige Objekte verbinden": gleichfarbige Flächen in ein Objekt,
    // soweit dazwischen nichts anderes liegt
    bool mergeAdjacent = true;
    bool groupByColor = false; // "Objekte farblich gruppieren"
    // Register "Farben": ermittelte Farbe -> Ausgabefarbe (Bearbeiten, Zusammenführen)
    QHash<QRgb, QRgb> recolor;
    int maxSide = 1000; // grössere Bilder werden vorher verkleinert
    Kind kind = Kind::Outline;
    // "Verläufe erkennen": benachbarte Farbstufen, die zusammen einem gleichmässigen Farbverlauf folgen,
    // werden eine Fläche mit linearer Verlaufsfüllung
    bool gradients = false;
    // Mittellinie: Schwelle (1..254, 0 = automatisch) und eine Strichbreite für alle Linien
    int threshold = 0;
    bool uniformWidth = true;

    friend bool operator==(const Settings&, const Settings&) = default;
};
Settings presetSettings(Preset preset);

// Lineare Verlaufsfüllung einer Fläche, in Pixeln des Eingabebilds
struct LinearGradient {
    QPointF start;
    QPointF end;
    QColor from;
    QColor to;
};

struct Shape {
    QList<SubPath> paths; // in Pixeln des Eingabebilds
    QColor color;
    double area = 0.0;
    double strokeWidth = 0.0; // > 0: Mittellinie, als Kontur dieser Breite (Pixel) statt Füllung
    std::optional<LinearGradient> gradient{}; // gesetzt: Verlauf statt gleichmässiger Farbe
};

// Eine Farbe des Ergebnisses: `source` ist die ermittelte Farbe (Schlüssel für recolor)
struct PaletteEntry {
    QRgb source = 0;
    QColor color;
    int pixels = 0;
};

struct Result {
    QList<Shape> shapes; // in Zeichenreihenfolge (unten zuerst)
    QSize size;          // Pixelgrösse des Eingabebilds
    int nodes = 0;
    int colors = 0;
    QList<PaletteEntry> palette; // nach Pixelanzahl, grösste zuerst
    bool groupByColor = false;
};

Result run(const QImage& image, const Settings& settings);
// Je nach settings.kind: Umriss (run), Mittellinie (centerline) oder Konturlinien
Result traceImage(const QImage& image, const Settings& settings);

// Mittellinien-Vektorisierung (Strichzeichnungen, Pläne, Handschrift): dunkle Linien werden zu
// offenen Kurven in ihrer Mitte, mit der gemessenen Strichbreite als Kontur.
//  1. Graustufen, Schwelle (0 = automatisch nach Otsu),
//  2. Ausdünnen auf ein Pixel (Zhang-Suen),
//  3. Linien zwischen Enden und Kreuzungen verfolgen, kurze Äste entfernen,
//  4. in Bézierkurven umwandeln.
struct CenterlineSettings {
    int threshold = 0;   // 1..254, 0 = automatisch
    int minLength = 8;   // kürzere Linien (Pixel) fallen weg
    int smoothing = 50;  // 0..100
    bool uniformWidth = true; // eine Breite für alle Linien, sonst je Linie
    int maxSide = 2000;
    friend bool operator==(const CenterlineSettings&, const CenterlineSettings&) = default;
};
Result centerline(const QImage& image, const CenterlineSettings& settings);

// Umriss einer Maske (w x h, ungleich 0 = innen) als Pfad in Pixelkoordinaten (Ecke oben links = 0, 0): Pixelkanten
// verfolgen und mit Potrace in Geraden und Bézierkurven umwandeln. Löcher laufen gegenläufig (Füllregel Winding).
// alphamax und tolerance wie bei Potrace (Ecken bzw. Abweichung beim Zusammenfassen in Pixeln).
QPainterPath maskOutline(const std::vector<char>& mask, int w, int h, double alphamax = 1.0, double tolerance = 0.2);

// Hauptfarben einer Reihe von Bildern (ROKA 16.12.2026, «Farben aus Fotos» in «Einfach»): jedes Bild auf höchstens maxSide
// Pixel verkleinert, durchsichtige Pixel ausgenommen, dann dasselbe k-Means wie Schritt 1 oben mit k Farben. Nach
// Pixelanzahl, grösste zuerst; leer, wenn kein deckender Pixel da ist
QList<PaletteEntry> dominantColors(const QList<QImage>& images, int k, int maxSide = 96);

} // namespace vek::trace
