#pragma once

#include "Node.h"

#include <QByteArray>
#include <QImage>
#include <QList>
#include <QSize>
#include <QSizeF>
#include <QString>
#include <QTransform>

#include <atomic>
#include <functional>
#include <vector>

namespace vek {

class Document;

namespace matting {
struct Model;
}

// Auflösung mit KI erhöhen (ROKA 14.12.2026: Fotos im Kalender hatten für die Druckerei zu wenig Auflösung).
// Real-ESRGAN rechnet lokal die vierfache Auflösung (matting::upscaleModel bzw. upscaleFastModel); das Ergebnis wird mit
// Flächenmittelung genau auf die gewünschte Pixelgrösse verkleinert. Gerechnet wird in Kacheln mit Überlappung und
// weich überblendeten Nähten, so bleibt der Speicher auch bei grossen Fotos begrenzt. Die Grösse auf der Seite bleibt.
namespace upscale {

enum class Quality { Best, Fast };
const matting::Model& model(Quality quality);
// Modell vorhanden und ONNX Runtime geladen (oder ein Prüfmodell gesetzt); sonst false mit Grund
bool ready(Quality quality, QString* why = nullptr);

// Höchstens achtfach (zweimal vierfach gerechnet, dann verkleinert)
constexpr double kMaxFactor = 8.0;
// Darunter lohnt sich das Hochrechnen nicht
constexpr double kMinFactor = 1.01;

// Grösse des Bildrechtecks auf der Seite (mm, entlang seiner Kanten; Drehen ändert sie nicht, Strecken schon)
QSizeF placedSize(const QSizeF& localSize, const QTransform& transform);
// Wirksame Auflösung (dpi) bei dieser Grösse auf der Seite: die kleinere der beiden Richtungen; 0 ohne Fläche.
// Ein Rahmen (Beschneiden mit dem Formwerkzeug) ändert sie nicht: er verdeckt nur Pixel.
double effectiveDpi(const QSize& pixels, const QSizeF& localSize, const QTransform& transform);

enum class Target { Print300, Print400, Double, Quadruple };
// Faktor für ein Ziel; bei den dpi-Zielen aus der wirksamen Auflösung (<= 1: nichts zu tun), höchstens kMaxFactor
double factorFor(Target target, double dpi);
// Pixelgrösse nach dem Hochrechnen (Seitenverhältnis bleibt)
QSize targetSize(const QSize& pixels, double factor);
// Durchläufe des Modells: 0 = nichts zu tun (Ziel nicht grösser), 1 = bis vierfach, 2 = bis sechzehnfach
int passes(const QSize& from, const QSize& to);
// Bildpunkte, die das Modell insgesamt sieht (Zeitschätzung)
qint64 workPixels(const QSize& from, const QSize& to);
// Wo das Modell einer Qualität rechnet (Grafikkarte oder Prozessor, AiDevice.h)
enum class DeviceKind { Cpu, Discrete, Integrated };
DeviceKind deviceKind(Quality quality);
// Kennung des Rechenwegs für die gemessenen Zeiten («cpu» oder Karte/Rechenweg)
QString deviceKey(Quality quality);
// Vorgabe im Dialog (ROKA 14./15.12.2026): mit eigenständiger Grafikkarte «Beste Qualität», sonst «Schnell»
Quality defaultQuality(DeviceKind best);
Quality defaultQuality();
// Rechenzeit je Megapixel Eingabe (Sekunden), gemessen auf dem Entwicklungsrechner (8 Kerne; Quadro P620 mit 2 GB;
// UHD Graphics 630). Der Dialog nimmt danach die auf dem Rechner gemessene Zeit je Rechenweg
// Auf dem Prozessor gilt die Zeit für so viele Fäden, wie der Rechner hat (threads <= 0: die dieses Rechners); die Messung
// stammt von 8 Kernen, ein Rechner mit weniger braucht entsprechend länger (Aufnahme-Box ohne Grafikkarte, ROKA 25.12.2026)
double referenceSecondsPerMegapixel(Quality quality, DeviceKind device = DeviceKind::Cpu, int threads = 0);
// Faktor für die Referenzzeit auf dem Prozessor: 8 / Fäden, nie unter 1 (mehr Kerne rechnen nicht schneller als gemessen)
double cpuThreadFactor(int threads);

// Bilder im Dokument mit weniger als belowDpi wirksamer Auflösung (auf ganze dpi gerundet): alle Seiten, die Masterseite und
// alle Sprachfassungen, auch in Gruppen und SuperClip-Rahmen
struct Candidate {
    NodeId id = InvalidNodeId;
    QString key;
    QSize pixels;
    QSizeF placed; // mm auf der Seite
    double dpi = 0;
};
QList<Candidate> lowResolutionImages(const Document& doc, double belowDpi);

// Ein Lauf des Modells auf einer Kachel: in = 3 x h x w (RGB 0..1), out = 3 x oh x ow (vierfach). Für Tests ersetzbar.
using TileFunction = std::function<bool(const std::vector<float>& in, int w, int h, std::vector<float>& out, int& ow, int& oh, QString* error)>;
using Progress = std::function<void(double fraction)>;
struct Tiling {
    int tile = 0;     // Kantenlänge einer Kachel (Eingabepixel); 0 = nach Rechenweg (automaticTiling)
    int overlap = 32; // Überlappung benachbarter Kacheln (Eingabepixel)
    int margin = 8;   // so viel am inneren Rand jeder Kachel wird verworfen (wenig Umgebung), dahinter weich überblendet
};
// Kacheln für den Rechenweg: Prozessor und Karten bis 4 GB 256 (auf 2 GB rechnet x4plus mit 384 schon langsamer, mit 512
// wird ausgelagert), bis 8 GB 384, darüber 512; grössere Kacheln überlappen anteilig weniger
Tiling automaticTiling(DeviceKind device, qint64 memoryMB);
Tiling automaticTiling(Quality quality);
// Kachelanfänge entlang einer Seite der Länge length (letzte Kachel endet genau am Rand)
QList<int> tileStarts(int length, int tile, int overlap);
// Vierfach in Kacheln rechnen und dabei flächengemittelt auf target verkleinern (target höchstens vierfach). RGB, ohne Alpha.
// Leeres Bild bei Fehler oder Abbruch (error sagt, was war).
QImage upscaleTiled(const QImage& image, const QSize& target, const TileFunction& model, const Tiling& tiling = {},
                    const std::atomic<bool>* cancel = nullptr, const Progress& progress = {}, QString* error = nullptr);
// Das ganze Verfahren: beliebiges Bild (8 oder 16 Bit, mit oder ohne Alpha) genau auf target Pixel. Alpha wird getrennt weich
// skaliert. Format_RGB32 bzw. Format_ARGB32. Darf in einem eigenen Faden laufen.
QImage upscale(const QImage& image, const QSize& target, Quality quality, const std::atomic<bool>* cancel = nullptr,
               const Progress& progress = {}, QString* error = nullptr, const Tiling& tiling = {});

// Dateiformat des Ergebnisses: «jpg» für JPEG-Quellen und deckende Fotos (Qualität 95), «png» bei Alpha und verlustfreien
// Quellen (PNG, GIF, BMP …), damit die Dateien nicht explodieren
QString outputSuffix(const QString& sourceSuffix, bool hasAlpha);
QByteArray encode(const QImage& image, const QString& suffix, double dpi);
// Geschätzte Dateigrösse (Bytes) für den Dialog
qint64 estimatedBytes(const QSize& pixels, const QString& suffix);

// Ein Bild aus dem Bildpool hochrechnen und als neue Datei in den Pool legen; liefert den neuen Schlüssel (leer bei Fehler
// oder Abbruch). dpi = wirksame Auflösung danach (steht in der Datei).
QString process(const QString& key, const QSize& target, double dpi, Quality quality, const std::atomic<bool>* cancel = nullptr,
                const Progress& progress = {}, QString* error = nullptr);

// Tests: Modell ersetzen (z.B. vierfach ohne KI), leer = wieder das echte Modell
void setTestModel(TileFunction model);
bool hasTestModel();

} // namespace upscale
} // namespace vek
