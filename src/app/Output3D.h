#pragma once

#include "Print3D.h"

#include <QByteArray>
#include <QImage>
#include <QList>
#include <QPainterPath>
#include <QRectF>
#include <QString>

#include <atomic>
#include <memory>

class QPainter;
class QWidget;

namespace vek::output3d {

// 3D-Objekte in Druck und Export (Stufe 5): das Bild in Ausgabeauflösung, in Kacheln (d3::renderPrint), die Körper
// mit ihrer Silhouette als Vektorpfad beschnitten, Schatten und Schein weich darunter. Ergebnisse bleiben je
// Szene, Ausschnitt und Auflösung gemerkt (kleine im Speicher, grosse als PNG-Kacheln im Sitzungsordner), so dass
// ein zweiter Export nicht neu rechnet.

// Art des Ausgabegeräts: Bilder bekommen ihre eigene Auflösung ohne Beschnitt, Drucker ihre Auflösung mit
// Beschnitt, Vektorformate (PDF, SVG, EPS) die Auflösung der Szene mit Beschnitt
enum class Device { Image, Printer, Vector };

// Was ausgegeben wird: Auftrag an den Raytracer und Schlüssel des Ergebnisses
struct Job {
    QByteArray key;
    d3::RenderRequest request; // ganzes Bild: area (Szenenebene, mm) und size
    bool silhouette = true;
    bool vector = false;       // Vektor vereinfacht (d3::renderVector) statt Bild
};

// Kachel eines Ergebnisses: im Speicher oder als Datei
struct Tile {
    QRect rect;               // Bildpunkte im ganzen Bild (rest)
    QRect bodyRect;           // Lage von body (überlappt die Nachbarn um einen Bildpunkt)
    QImage body, rest;        // im Speicher
    QString bodyFile, restFile; // im Sitzungsordner (statt im Speicher)
    bool hasBody() const { return !body.isNull() || !bodyFile.isEmpty(); }
    bool hasRest() const { return !rest.isNull() || !restFile.isEmpty(); }
    QImage bodyImage() const;
    QImage restImage() const;
};

struct Shot {
    QByteArray key;
    QRectF area;               // Szenenebene (mm), die das ganze Bild deckt
    QSize size;                // Bildpunkte des ganzen Bildes
    QPainterPath silhouette;   // Szenenebene; leer = ohne Beschnitt
    QList<Tile> tiles;
    QList<d3::VectorFace> shadow, faces; // Vektorausgabe: Schatten (unbeschnitten), Flächen (in der Silhouette)
    qint64 memoryBytes = 0;
    qint64 diskBytes = 0;
    d3::Backend backend = d3::Backend::Cpu;
    int samples = 0;
    double milliseconds = 0.0;
    ~Shot();
};

// Höchstens so viele Bildpunkte je Objekt in der Ausgabe (darüber wird die Auflösung gesenkt)
constexpr double kMaxPixels = 400e6;

// Gemerktes Ergebnis oder null
std::shared_ptr<const Shot> find(const QByteArray& key);
// Synchron rechnen (im Rechenfaden der 3D-Ansicht; wartet). Null bei Fehler oder Abbruch.
std::shared_ptr<const Shot> render(const Job& job, QString* error = nullptr);
// Mehrere Aufträge vor der Ausgabe rechnen: Fortschritt in der Statusleiste und in einem Fenster mit «Abbrechen»
// (parent: dessen Fenster). false = abgebrochen (error: Meldung) oder Fehler.
bool renderAll(QWidget* parent, const QList<Job>& jobs, QString* error = nullptr);
// Ergebnis zeichnen; der Maler steht in der Szenenebene des Objekts (lokale Koordinaten in mm)
void paint(QPainter& p, const Shot& shot);

// Läuft gerade eine Ausgaberechnung im Hintergrund (dann keine synchronen Vorschaubilder)?
bool busy();

// Tests: Kantenlänge der Kacheln, Zahl der Rechnungen, Ergebnisse vergessen, Abbrechen auslösen
void setTileSize(int px);
int tileSize();
int renderCount();
void clear();
void requestCancel();

} // namespace vek::output3d
