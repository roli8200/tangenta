#pragma once

#include "Scene3D.h"

#include <QByteArray>

#include <memory>
#include <vector>

namespace vek::d3 {

// Feuer und Rauch als Volumen für den Raytracer. Die Form entsteht aus Partikeln: sie starten an der Quelle
// (Scheibe wie ein Docht, oder die Oberkanten der Profilfläche, etwa einer Schrift), steigen auf der Seite nach
// oben, wirbeln im Rauschfeld, ziehen sich zur Spitze zusammen und kühlen ab; abgekühlt steigen sie als Rauch
// weiter. Kein Zeitablauf: die Bahnen werden einmal aus dem Zufallswert gerechnet und in ein Gitter gesammelt.
struct FireVolume {
    Vec3 min, max;            // Welt
    double cell = 1.0;        // mm
    int nx = 1, ny = 1, nz = 1;
    // je Zelle 4 Werte: Leuchten (linear, Leuchtdichte je mm) r, g, b und Auslöschung je mm (Flamme + Rauch)
    std::vector<float> voxels;
    // Verteilung der Zellen nach Helligkeit (nx·ny·nz + 1 Werte, 0 .. 1) zum Abtasten als Lichtquelle
    std::vector<float> cdf;
    Vec3 intensity;           // Summe Leuchten × Zellvolumen (Lichtstärke, linear)
    Vec3 centroid;            // Mitte des Leuchtens (Welt)
    double albedo = 0.55;     // Rauch: Anteil gestreut statt verschluckt
    QByteArray key;           // eindeutig für Körper, Lage und Qualität
};

// Volumen eines Feuer-Körpers in seiner Lage (frame aus layout()); quality 0 Entwurf, 1 normal, 2 hoch.
// Zwischengespeichert: gleiche Eingaben liefern dasselbe Objekt.
std::shared_ptr<const FireVolume> fireVolume(const Body& body, const BodyFrame& frame, int quality);

} // namespace vek::d3
