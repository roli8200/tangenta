#pragma once

#include "Color.h"

#include <QList>
#include <QPainterPath>
#include <QPointF>
#include <QPolygonF>
#include <QTransform>

namespace vek::chart::d3 {

// 3D-Diagramme (ROKA 19.12.2026): Säulen, Balken, Linien und Flächen in schräger Parallelprojektion, Kreis und Ring als
// geneigte Ellipsen. Alles sind flache Vektorflächen in abgestuften Tönen der Reihenfarbe (Licht von links oben vorne),
// gemalt von hinten nach vorne; keine Pixel, keine Verläufe (darum auch in PDF, SVG, EPS und als Kurven gleich).

// Punkt bzw. Richtung im Raum: x und y wie auf der Vorderseite (mm, y nach unten), z nach hinten (mm)
struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
};
Vec3 operator+(const Vec3& a, const Vec3& b);
Vec3 operator-(const Vec3& a, const Vec3& b);
Vec3 operator*(const Vec3& a, double f);
double dot(const Vec3& a, const Vec3& b);
Vec3 cross(const Vec3& a, const Vec3& b);
Vec3 normalized(const Vec3& a);

// Schräge Parallelprojektion: (x, y, z) → (x + z·kx, y − z·ky); hinten liegt rechts oben
struct Oblique {
    double kx = 0.5;
    double ky = 0.4;
    // Neigung in Grad (10 … 80): je steiler, desto mehr sieht man von oben; Tiefe auf etwa zwei Drittel verkürzt
    static Oblique fromTilt(double degrees);
    QPointF map(const Vec3& p) const { return {p.x + p.z * kx, p.y - p.z * ky}; }
    QPointF offset(double z) const { return {z * kx, -z * ky}; }
    // Blickrichtung (in die Szene hinein): Punkte auf dieser Geraden fallen zusammen
    Vec3 view() const { return {-kx, ky, 1.0}; }
    // Eine Fläche mit dieser Normale (nach aussen) zeigt zum Betrachter
    bool faces(const Vec3& normal) const { return dot(normal, view()) < -1e-9; }
};

// Farbton einer Fläche mit Normale n bei Licht von links oben vorne; die Bezugsnormale ref behält die Grundfarbe (Säulen:
// die Vorderseite, Kreis: die Deckfläche); darker dunkelt zusätzlich ab (Seitenwand des Kreises)
Color shade(const Color& base, const Vec3& normal, const Vec3& ref, double darker = 0.0);

// Eine Fläche der Zeichnung
struct Face {
    QPainterPath path;
    Color color;
};

// Bogen auf dem Einheitskreis (cos t, sin t) von t0 nach t1 (Bogenmass, beliebige Richtung), abgebildet mit m; setzt die
// Linie am Ende des Pfads fort (moveTo, falls er leer ist)
void arcTo(QPainterPath& path, const QTransform& m, double t0, double t1);

// --- Körper für Säulen und Balken -----------------------------------------------------------------------------------

enum class Body { Box, Cylinder, Cone, Pyramid };

struct BodySpec {
    bool horizontal = false; // Balken: Achse waagrecht (x), sonst senkrecht (y)
    double from = 0.0;       // Lage des Fusses auf der Achse (Säulen: y, Balken: x)
    double to = 0.0;         // Lage des Endes
    double across = 0.0;     // Mitte quer zur Achse (Säulen: x, Balken: y)
    double halfWidth = 1.0;  // halbe Breite quer zur Achse
    double z0 = 0.0;         // Tiefe vorne
    double z1 = 1.0;         // Tiefe hinten
    double scaleFrom = 1.0;  // Querschnitt am Fuss (1 = volle Breite)
    double scaleTo = 1.0;    // am Ende (Kegel, Pyramide: 0 an der Spitze)
};
// Sichtbare Flächen eines Körpers (Quader, Zylinder, Kegel, Pyramide bzw. deren Stümpfe) in Malreihenfolge; outline:
// Umriss des ganzen Körpers
QList<Face> body(Body kind, const BodySpec& spec, const Color& color, const Oblique& view, QPainterPath* outline = nullptr);

// --- Bänder für Linien und Flächen ----------------------------------------------------------------------------------

// Vieleck der Vorderseite (geschlossen, Ebene z = 0) von z0 bis z1 nach hinten gezogen: die Seiten, die zum Betrachter
// zeigen (gleiche Töne zusammengefasst, von hinten nach vorne), dann die Vorderseite in der Grundfarbe
QList<Face> prism(const QPolygonF& front, double z0, double z1, const Color& color, const Oblique& view, QPainterPath* outline = nullptr);

// Pfad als Vieleck (Kurven auf tolerance mm genau), alle Teilpfade hintereinander
QPolygonF flatten(const QPainterPath& path, double tolerance = 0.04);

} // namespace vek::chart::d3
