#pragma once

#include "Render3D.h"

#include <QColor>
#include <QImage>
#include <QList>
#include <QPainterPath>
#include <QRect>

#include <functional>
#include <vector>

namespace vek::d3 {

// Ausgabe eines 3D-Objekts für Druck und Export (Stufe 5): das Bild in Ausgabeauflösung, in Kacheln gerechnet (der
// Speicher bleibt beschränkt), und die Silhouette der Körper als Vektorpfad. Die Ausgabe beschneidet die Körper mit
// der Silhouette (scharfe Kante gegen die Seite in jeder Vergrösserung); was nicht zu den Körpern gehört (Schatten
// auf der Seite, Schein, Feuer und Rauch) bleibt ein weiches Bild darunter und wird nicht beschnitten.
struct PrintTile {
    QRect rect;     // Lage im ganzen Bild (Bildpunkte), gilt für rest
    QRect bodyRect; // Lage von body: rect und rechts und unten einen Bildpunkt mehr (deckende Kacheln überlappen,
                    // damit Betrachter mit Kantenglättung keine Fugen zeigen)
    QImage body;    // Körper, deckend (RGB32); gilt nur innerhalb der Silhouette. Leer = kein Körper in der Kachel
    QImage rest;  // alles andere, vormultipliziert und unbeschnitten. Leer = nichts
};

struct PrintOptions {
    int tile = 1024;              // Kantenlänge einer Kachel (Bildpunkte)
    bool silhouette = true;       // Körper mit der Silhouette beschneiden (sonst alles in rest)
    double maxMaskPixels = 64e6;  // Maske höchstens so gross (sonst gröber)
    std::function<void(double)> progress; // Anteil 0..1
};

struct PrintResult {
    QPainterPath silhouette; // Szenenebene (mm), Füllregel Winding; leer = kein Beschnitt, alles liegt in rest
    RenderResult render;     // Rechenweg, Abtastwerte, Zeit, Abbruch, Fehler (ohne Bild)
    int tiles = 0;
    double maskScale = 0.0;  // Maskenpunkte je Bildpunkt (0 = keine Maske)
};

// Lässt sich die Kante als Vektor ausgeben? Nicht bei Tiefenschärfe (weiche Kanten) und ohne festen Körper.
bool silhouetteApplies(const Scene& scene);

// Szene für die Maske: nur die Körper (ohne Schatten auf der Seite, Feuer, Rauch, Schein und Tiefenschärfe)
Scene maskScene(const Scene& scene);

// Kacheln und Silhouette rechnen; sink erhält jede Kachel, false = abbrechen. request.size/area = ganzes Bild.
PrintResult renderPrint(const RenderRequest& request, const PrintOptions& options, const std::function<bool(PrintTile&&)>& sink);

// --- Vektorausgabe (vereinfacht) ----------------------------------------------------------------------------------
// Statt eines Bildes flache Flächen: die Körper in Facetten gleicher Ausrichtung zerlegt (Normale des ersten Treffers,
// in Schritten von 8° gerundet), jede Facette mit den Lichtern der Szene schattiert (diffus und Umgebungslicht),
// benachbarte Facetten gleicher Farbe (auch gleich ausgerichtete Ebenen) zu einer Fläche vereinigt und mit Potrace als
// Vektorpfad nachgezogen. Die Sichtbarkeit kommt aus dem Raytracer (erster Treffer je Bildpunkt), Facetten
// überdecken sich darum nicht und brauchen keine Tiefensortierung. Der Schatten auf der Seite wird zu drei
// gestuften, halb durchsichtigen schwarzen Flächen.
struct VectorFace {
    QPainterPath path; // Szenenebene (mm)
    QColor color;      // mit Deckkraft (Schatten)
};
struct VectorResult {
    QPainterPath silhouette;  // Umriss der Körper (Facetten werden darauf beschnitten)
    QList<VectorFace> shadow; // unter den Körpern, unbeschnitten
    QList<VectorFace> faces;  // in Zeichenreihenfolge
    RenderResult render;      // Rechenweg, Zeit, Abbruch, Fehler
};
// Passt die Szene zur Vektorausgabe? Nur deckende, nicht spiegelnde Körper ohne Feuer und Tiefenschärfe.
bool vectorApplies(const Scene& scene);
// maxPixels: Raster, in dem Facetten und Umriss bestimmt werden
VectorResult renderVector(const RenderRequest& request, double maxPixels = 1.5e6);

} // namespace vek::d3
