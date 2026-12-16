#pragma once

#include "Color.h"

#include <QJsonObject>
#include <QList>
#include <QPainterPath>
#include <QPointF>
#include <QRectF>
#include <QString>

#include <optional>
#include <utility>

namespace vek::d3 {

// Echtes 3D: Datenmodell einer Szene (3D-Objekt). Masse in mm. Szenenkoordinaten: x rechts,
// y unten wie auf der Seite, z zur Kamera hin; die Seite liegt unter dem tiefsten Punkt.
// Gerechnet wird im Raytracer (Render3D), die Bedienung kommt später dazu.

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }
    Vec3 operator-() const { return {-x, -y, -z}; }
    double dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    Vec3 cross(const Vec3& o) const { return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x}; }
    double length() const;
    Vec3 normalized() const;
    friend bool operator==(const Vec3&, const Vec3&) = default;
};

// Drehmatrix; rotation(grad): erst um x (kippt die Oberkante nach hinten), dann um y (rechte
// Seite nach hinten), dann um z (in der Ebene, im Uhrzeigersinn)
struct Mat3 {
    double m[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    static Mat3 rotation(const Vec3& degrees);
    static Mat3 axisAngle(const Vec3& axis, double degrees);
    Vec3 operator*(const Vec3& v) const;
    Mat3 operator*(const Mat3& o) const;
    Mat3 transposed() const;
    // Zurück in Winkel (x, y, z) wie rotation()
    Vec3 eulerDegrees() const;
};

enum class Shape { Extrude, Inflate, Revolve, Primitive, Mesh, Fire };

// Feuer: Partikel steigen von einer Quelle auf (Teile mit Profil: deren Fläche in der Tiefe; ohne Profil: eine
// waagrechte Scheibe wie ein Docht), wirbeln, kühlen ab und werden zu Rauch. Ohne Zeitablauf: die Bahnen werden
// einmal aus dem Zufallswert gerechnet und in ein Volumen gesammelt; die Farbe kommt aus der Temperatur.
struct FireParams {
    double height = 24.0;       // mm, so hoch steigen die Flammen
    double width = 6.0;         // mm, Durchmesser der Scheibe (ohne Profil)
    double turbulence = 30.0;   // % Wirbel
    double temperature = 1900.0; // K im heissesten Teil
    double intensity = 100.0;   // % Helligkeit
    double smoke = 0.0;         // % Rauch über den Flammen
    int seed = 1;               // Zufallswert: anderer Wert, andere Flamme

    QJsonObject toJson() const;
    static FireParams fromJson(const QJsonObject& json);
    friend bool operator==(const FireParams&, const FireParams&) = default;
};
enum class BevelShape { None, Flat, Round, Cove };
enum class Primitive { Sphere, Box, Cylinder, Cone, Torus, Capsule };

struct Geometry {
    Shape shape = Shape::Extrude;
    double depth = 10.0;                 // Extrusion: Tiefe; Aufblasen: Höhe der Wölbung
    BevelShape bevel = BevelShape::None; // Abschrägung vorn
    double bevelWidth = 1.0;             // mm nach innen
    double bevelDepth = 1.0;             // mm in die Tiefe
    bool bevelBack = false;              // hinten gleich abschrägen
    double inflate = 100.0;              // Aufblasen: wie weit die Wölbung nach innen reicht (% der Form)
    bool bothSides = false;              // Aufblasen: vorn und hinten
    double axis = 0.0;                   // Rotation: Achse über die Profilbreite (0 links .. 1 rechts)
    Primitive primitive = Primitive::Sphere;
    Vec3 size{40.0, 40.0, 40.0};         // Grundkörper: Breite, Höhe, Tiefe (Torus: Tiefe = Rohr)
    double rounding = 0.0;               // Grundkörper: Kantenrundung mm
    double topRadius = 0.0;              // Kegel: Radius oben in % des Grundradius
    QString mesh;                        // Netz: Schlüssel im Netzpool
    double scale = 1.0;                  // Netz: Massstab
    QPointF anchor;                      // Grundkörper/Netz: Mitte in der Szenenebene
    // In waagrechte Scheiben schneiden (nicht bei Netzen): Anzahl, Fuge dazwischen, Drehung je Scheibe um die
    // Senkrechte, Farben der Scheiben (0 gleich, 1 Regenbogen ab der Grundfarbe, 2 nach unten dunkler)
    int slices = 1;
    double sliceGap = 2.0;
    double sliceTwist = 0.0;
    int sliceColors = 0;
    FireParams fire;                     // Feuer

    QJsonObject toJson() const;
    static Geometry fromJson(const QJsonObject& json);
    friend bool operator==(const Geometry&, const Geometry&) = default;
};

struct Texture {
    // Bild oder gerechnetes Muster (Reihenfolge = Nummer im Raytracer-Kern, nur hinten ergänzen)
    enum class Kind {
        None, Image, Checker, Stripes, Wood, Marble, Noise, Brushed, Granite, Concrete, Bricks, Tiles, Hexagons, Terrazzo,
        Cork, Leather, Fabric, Carbon, Hammered, Rust, Flakes, Planks, DiamondPlate, Stucco, Camouflage, Dots, Ripples,
        Clouds, Lava, Scales, Herringbone, Basket, Perforated, Malachite, Count
    };
    enum class Mapping { Planar, Box, Cylinder, Sphere, Uv };
    Kind kind = Kind::None;
    Mapping mapping = Mapping::Planar;
    QString image;          // Bildpool-Schlüssel (Farbe)
    QString normalMap;      // Normalenkarte (OpenGL-Richtung, grün = oben), Bildpool
    QString roughnessMap;   // Rauheitskarte (hell = rau), Bildpool
    QString metalMap;       // Metallkarte, Bildpool
    double normalStrength = 100.0; // %
    QRectF rect;            // eben: Lage des Bildes in der Szenenebene (leer = Profilrechteck)
    double scale = 10.0;    // mm je Wiederholung
    Color color2{60, 60, 60};
    Color color3{20, 20, 20};
    double bump = 0.0;      // Relief %

    static QString kindName(Kind k); // übersetzt

    QJsonObject toJson() const;
    static Texture fromJson(const QJsonObject& json);
    friend bool operator==(const Texture&, const Texture&) = default;
};

struct Material {
    Color color{200, 60, 40};
    std::optional<Color> side; // eigene Farbe für Seiten und Abschrägung
    double gloss = 50.0;       // Glanzlichter %
    double roughness = 30.0;   // Rauheit %
    double metal = 0.0;        // Metall %
    double reflection = 0.0;   // Spiegelung %
    double transparency = 0.0; // Durchsichtigkeit % (Glas)
    double ior = 1.5;          // Brechzahl
    double glow = 0.0;         // Leuchten %
    double anisotropy = 0.0;   // gerichteter Glanz % (gebürstetes Metall: Rillen entlang x des Körpers)
    double dispersion = 0.0;   // Farbzerstreuung % (100 % = Brechzahl blau - rot 0,1; Diamant 44 %)
    double translucency = 0.0; // Durchscheinen % (Marmor, Wachs, Jade, Haut): Licht streut im Inneren
    double scatterDistance = 3.0; // mm, wie weit Licht im Inneren im Mittel kommt
    Texture texture;

    // Vorlagen: (unübersetzter) Name; apply übernimmt die Oberfläche, Farben nur bei Metall,
    // Holz und Marmor
    static QList<const char*> presetNames();
    static Material preset(int index, const Material& current);

    QJsonObject toJson() const;
    static Material fromJson(const QJsonObject& json);
    friend bool operator==(const Material&, const Material&) = default;
};

// Ein Teil eines Körpers: eigene Form (Profil) und eigenes Material. Bei Netzen entspricht
// Teil i der Materialgruppe i des Netzes, das Profil bleibt leer.
struct Part {
    QPainterPath profile; // Szenenebene (mm)
    Material material;
    QString name;

    QJsonObject toJson() const;
    static Part fromJson(const QJsonObject& json);
    friend bool operator==(const Part& a, const Part& b);
};

// Verknüpfen wie Verschmelzen, Zuschneiden und Schnittmenge bei Vektoren (nicht für Netze). Ein Körper mit
// combine != None wirkt auf das, was die Körper davor seit dem letzten eigenständigen Körper ergeben; beim
// Zuschneiden und bei der Schnittmenge ist er Werkzeug und selbst unsichtbar. Klammern fassen Körper zu einem
// Werkzeug zusammen (open vor dem Körper, die erste mit seiner Verknüpfung; close danach), damit sich bereits
// verknüpfte Objekte als Ganzes verknüpfen lassen.
enum class Combine { None, Weld, Trim, Intersect };

// Körper: bewegt und dreht sich als Einheit (eine Gruppe wird ein Körper mit mehreren Teilen)
struct Body {
    QList<Part> parts;
    Geometry geometry;
    Vec3 offset;     // mm
    Vec3 rotation;   // Grad um die eigene Mitte
    bool castShadow = true;
    bool receiveShadow = true;
    QString name;
    Combine combine = Combine::None;
    double blend = 0.0; // weicher Übergang beim Verknüpfen, mm
    int open = 0;       // Klammern
    int close = 0;

    QJsonObject toJson() const;
    static Body fromJson(const QJsonObject& json);
    friend bool operator==(const Body&, const Body&) = default;
};

// Licht. Punktlicht ohne Abstand = Sonne (unendlich weit, Weichheit = Grösse der Sonnenscheibe); mit Abstand
// eine leuchtende Kugel (Glühbirne), mit Öffnungswinkel ein Scheinwerfer. Röhre (Neonröhre) und Fläche
// (Softbox, LED indirekt) stehen im Abstand vom Szenenmittelpunkt und sind ihm zugewandt. Die Stärke gilt
// am Szenenmittelpunkt: weiter weg = gleich hell dort, aber paralleleres Licht und härtere Schatten.
enum class LightKind { Point, Tube, Panel };
struct Environment;

struct Light {
    double azimuth = 135.0;   // Grad, 0 = von rechts, gegen den Uhrzeigersinn
    double elevation = 50.0;  // Grad, 0 = streifend, 90 = von vorn
    Color color{255, 255, 255};
    double intensity = 90.0;  // %
    bool shadows = true;
    double softness = 25.0;   // % (Sonne: Grösse der Scheibe)
    LightKind kind = LightKind::Point;
    double distance = 0.0;    // mm vom Szenenmittelpunkt, 0 = unendlich (nur Punktlicht)
    double size = 60.0;       // mm: Kugeldurchmesser, Röhrenlänge, Flächenbreite
    double size2 = 60.0;      // mm: Röhrendurchmesser, Flächenhöhe
    double spotAngle = 0.0;   // Punktlicht mit Abstand: Öffnungswinkel des Lichtkegels in Grad, 0 = rundum
    double spotSoftness = 30.0; // % des Kegels, über die das Licht ausläuft
    double temperature = 0.0; // Farbtemperatur in Kelvin, 0 = nur die Farbe
    Vec3 direction() const;   // zum Licht hin (Welt)
    bool isSun() const { return kind == LightKind::Point && distance <= 0.0; }
    // Farbe samt Farbtemperatur (sRGB), wie sie das Licht abgibt
    Color shownColor() const;

    // Lichtarten (unübersetzte Namen); apply setzt Art, Grösse, Abstand, Farbtemperatur und bei den Sonnen
    // auch den Himmel
    static QList<const char*> presetNames();
    static void applyPreset(int index, Light& light, Environment& env);

    QJsonObject toJson() const;
    static Light fromJson(const QJsonObject& json);
    friend bool operator==(const Light&, const Light&) = default;
};

struct Camera {
    double distance = 800.0;  // mm vom Ziel
    double yaw = 0.0;         // Grad, positiv = Kamera nach rechts
    double pitch = 0.0;       // Grad, positiv = Kamera nach oben
    bool orthographic = false;
    double aperture = 0.0;    // Blendendurchmesser mm, 0 = keine Tiefenschärfe
    double focus = 0.0;       // Schärfeebene vor (-) oder hinter (+) dem Ziel, mm
    double bloom = 20.0;      // Überstrahlen heller Stellen %
    double glare = 0.0;       // Sternfilter auf Glanzpunkten %

    QJsonObject toJson() const;
    static Camera fromJson(const QJsonObject& json);
    friend bool operator==(const Camera&, const Camera&) = default;
};

struct Environment {
    // Studio: dunkel gegenüber der Kamera, hell am Horizont, dazu die Lichter als Leuchtflächen
    Color sky{112, 116, 126};
    Color horizon{226, 229, 236};
    double ambient = 18.0;       // %
    bool groundShadow = true;    // Schatten auf der Seite
    double shadowOpacity = 55.0; // %
    double groundGap = 0.0;      // Seite so viele mm unter dem tiefsten Punkt
    bool occlusion = true;       // Umgebungsverdeckung
    // HDRI-Umgebung (hdrpool-Schlüssel): spiegelt sich, beleuchtet diffus statt ambient
    QString hdri;
    double hdriRotation = 0.0;   // Grad um die Senkrechte zur Seite
    double hdriIntensity = 100.0; // %
    // Ohne HDRI: Fotostudio oder gerechneter Himmel (Sonnenstand = erste Sonne unter den Lichtern)
    enum class Kind { Studio, Sky };
    Kind kind = Kind::Studio;
    double turbidity = 3.0;      // Himmel: Dunst 2 (klar) .. 10 (diesig)
    double overcast = 0.0;       // Himmel: Bewölkung %

    QJsonObject toJson() const;
    static Environment fromJson(const QJsonObject& json);
    friend bool operator==(const Environment&, const Environment&) = default;
};

enum class Quality { Draft, Normal, High };

// Ausgabe in Druck und Export (Stufe 5): das Bild in Ausgabeauflösung, die Kante der Körper als Vektorpfad; für
// deckende, nicht spiegelnde Szenen auch ganz als Vektorflächen (vereinfacht schattiert)
struct PrintOutput {
    enum class Mode { Raster, Vector };
    Mode mode = Mode::Raster;
    double dpi = 600.0;      // höchste Auflösung des Bildes (Drucker und Bilder mit weniger: deren Auflösung)
    int samples = 0;         // Abtastwerte je Bildpunkt, 0 = nach der Qualitätsstufe
    bool sharpEdges = true;  // Körper mit ihrer Silhouette (Vektorpfad) beschneiden

    QJsonObject toJson() const;
    static PrintOutput fromJson(const QJsonObject& json);
    friend bool operator==(const PrintOutput&, const PrintOutput&) = default;
};

struct Scene {
    QList<Body> bodies;
    Vec3 rotation;  // Grad, ganze Szene um ihre Mitte
    Vec3 position;  // mm
    Camera camera;
    QList<Light> lights = defaultLights();
    Environment environment;
    Quality quality = Quality::Normal;
    bool mutualShadows = true; // Körper beschatten sich gegenseitig
    PrintOutput output;        // Druck und Export

    static QList<Light> defaultLights();
    QJsonObject toJson() const;
    static Scene fromJson(const QJsonObject& json);
    friend bool operator==(const Scene&, const Scene&) = default;
};

// Farbe einer Farbtemperatur (Kelvin, 1000..40000), linear, Helligkeit 1
Vec3 kelvinToLinear(double kelvin);

// Lage aller Körper im Raum, Kamera und Projektion auf die Szenenebene
struct BodyFrame {
    Mat3 rot;           // Körper -> Welt
    Vec3 trans;
    Vec3 localMin, localMax; // Grenzen in Körperkoordinaten
    QList<Vec3> support;     // Stützpunkte (Welt) für Umriss und Seite
    bool tool = false;       // Werkzeug (Zuschneiden, Schnittmenge): zählt nicht für Umriss und Seite
    bool volume = false;     // Feuer: support = Raum der Flammen (Welt), zählt nicht für die Lage der Seite
    Vec3 toWorld(const Vec3& q) const { return rot * q + trans; }
};

struct Layout {
    QList<BodyFrame> bodies;
    Vec3 pivot;    // Drehmitte der Szene
    Vec3 target;   // Ziel der Kamera; in seiner Ebene ist der Massstab 1
    Vec3 camPos, right, down, back;
    double distance = 800.0;
    bool orthographic = false;
    double groundZ = 0.0;
    Vec3 worldMin, worldMax;

    // Weltpunkt -> Szenenebene (mm); nullopt hinter der Kamera
    std::optional<QPointF> project(const Vec3& world) const;
    // Konvexer Umriss aller Körper in der Szenenebene; withShadow: samt Schatten auf der Seite
    QPainterPath outline(const Scene& scene, bool withShadow) const;
    // Konvexer Umriss eines Körpers in der Szenenebene
    QPainterPath bodyOutline(int index) const;
};

Layout layout(const Scene& scene);
// Scheibe i eines geschnittenen Körpers: Lage in den ungeschnittenen Körperkoordinaten (y von/bis), Versatz
// entlang y und Drehung um die Senkrechte durch center (Körperkoordinaten)
struct SliceFrame {
    double y0 = 0.0, y1 = 0.0;
    double shift = 0.0;
    double twist = 0.0; // Grad
    Vec3 center;
};
// Scheiben eines Körpers; leer = ungeschnitten. unslicedMin/Max = Grenzen ohne Schnitt
QList<SliceFrame> sliceFrames(const Geometry& g, const Vec3& unslicedMin, const Vec3& unslicedMax);
// Farbe der Scheibe i von n zur Grundfarbe
Color sliceColor(const Color& base, int mode, int i, int n);

// Je Körper: sichtbar (false = Werkzeug beim Zuschneiden oder der Schnittmenge, auch geklammert)
QList<bool> visibleBodies(const Scene& scene);
// Körper eines Objekts zu einem Ganzen zusammenfassen: jede weitere eigenständige Gruppe verschmilzt mit dem
// Ergebnis davor (Gruppen mit Werkzeugen in Klammern)
void joinBodies(QList<Body>& bodies);

// Feuer: Quelle ist die Fläche der Teile (sonst eine Scheibe um den Anker)
bool fireFromProfile(const Body& body);
// Feuer: Raum, den Flammen und Rauch in der Welt einnehmen (frame = Lage des Körpers)
void fireBounds(const Body& body, const BodyFrame& frame, Vec3* worldMin, Vec3* worldMax);

// Grenzen eines Körpers in seinen Koordinaten und Lage seiner Ruhestellung (vor dem Drehen)
void bodyExtent(const Body& body, Vec3* localMin, Vec3* localMax, Vec3* restShift, QList<Vec3>* support);

// QPainterPath <-> JSON (Elemente als Zahlenfolge)
QJsonValue pathToJson(const QPainterPath& path);
QPainterPath pathFromJson(const QJsonValue& json);

} // namespace vek::d3
