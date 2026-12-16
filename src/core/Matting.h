#pragma once

#include "AiDevice.h"

#include <QByteArray>
#include <QImage>
#include <QList>
#include <QStringList>
#include <QString>

#include <atomic>
#include <functional>
#include <vector>

namespace vek::matting {

// Motiv freistellen mit einem lokalen Segmentierungsmodell (ONNX). Die Maske wird auf dem Bild
// selbst berechnet und auf das Original gelegt: Kein Pixel des Motivs wird verändert, und kein Bild
// verlässt den Rechner.
//
// ONNX Runtime (MIT, Microsoft) wird zur Laufzeit geladen (onnxruntime.dll neben dem Programm,
// libonnxruntime.so(.1) bzw. .dylib aus dem System oder neben dem Programm, oder die Datei aus
// VEK_ONNXRUNTIME). Fehlt sie, ist die Funktion nicht verfügbar; TANGENTA läuft trotzdem.
// Alle Modelle rechnen auf der Grafikkarte, wenn eine passende da ist (AiDevice.h), sonst auf dem Prozessor.
struct Model {
    QString file;        // Dateiname im Modellordner
    QString name;        // für die Oberfläche
    QString url;         // Herkunft für den einmaligen Download
    QByteArray sha256;   // hex
    qint64 bytes = 0;
    QString license;
    int size = 1024;     // Eingabe size x size
    float mean[3] = {0.485f, 0.456f, 0.406f};
    float std[3] = {0.229f, 0.224f, 0.225f};
    bool sigmoid = true; // Ausgabe sind Logits
    aidevice::Needs needs; // was das Modell von der Grafikkarte braucht
    QString group;         // Modelle, die zusammen rechnen (AdaIN: Encoder und Decoder), bleiben zusammen auf der Karte
};
// BiRefNet (general, Swin-T, MIT): saubere Kanten, auch Haare
const Model& defaultModel();

// Ordner der Modelle (AppLocalDataLocation/models), VEK_MATTING_MODEL_DIR überschreibt ihn
QString modelDirectory();
QString modelPath(const Model& model);
bool modelPresent(const Model& model);

// ONNX Runtime laden; false mit verständlicher Meldung, wenn sie fehlt
bool runtimeAvailable(QString* error = nullptr);
QString runtimeVersion();

// Maske (Format_Grayscale8, Grösse des Bildes): 255 = Motiv, 0 = Hintergrund. Dauert je nach
// Rechner einige Sekunden; darf in einem eigenen Thread laufen. Leeres Bild bei Fehler.
QImage subjectMask(const QImage& image, const Model& model, QString* error = nullptr);

// Zeichenmodelle «Informative Drawings» (C. Chan, F. Durand, P. Isola, CVPR 2022; MIT): aus einem Foto eine
// Strichzeichnung wie von Hand. Line-Art = detaillierte saubere Linien, OpenSketch = lockere Skizze
const Model& lineArtModel();
const Model& sketchModel();
// beide Zeichenmodelle vorhanden und ONNX Runtime da (sonst rechnen die Effekte ohne Modell)
bool drawingModelsReady();
// Strichzeichnung: Graustufen in Bildgrösse, 255 = Papier, 0 = Linie. maxSide = lange Seite, in der das Modell rechnet
// (kleiner = weniger Einzelheiten, schneller; unabhängig von der Bildgrösse). Leeres Bild bei Fehler; darf in einem
// eigenen Thread laufen.
QImage lineDrawing(const QImage& image, const Model& model, int maxSide, QString* error = nullptr);

// Tiefenmodell «Depth Anything V2 Small» (L. Yang u. a., 2024; Apache-2.0): wie weit jeder Bildpunkt entfernt ist.
// Damit sehen die Künstlerischen Striche, was vorne liegt und ausgeführt wird und was in der Ferne nur angedeutet wird.
const Model& depthModel();
bool depthModelReady();
// Nähe: Graustufen in Bildgrösse, 255 = ganz nah, 0 = am weitesten weg (relativ im Bild). Leeres Bild bei Fehler; darf in
// einem eigenen Thread laufen. Rechnet mit kurzer Seite 518 (Vielfache von 14), etwa eine Sekunde.
QImage depthMap(const QImage& image, const Model& model, QString* error = nullptr);

// Stiltransfer «AdaIN» (X. Huang, S. Belongie 2017; Gewichte aus naoto0804/pytorch-AdaIN, MIT): überträgt die
// Malstruktur eines Bildes (Pinselspuren, Leinwand, Farbklang) auf ein anderes. Encoder (VGG bis relu4_1) und Decoder,
// mit dem Programm geliefert (Ordner «models»). Die künstlerischen Striche bereiten das Bild vor (was ausgeführt, was
// angedeutet wird), der Stiltransfer malt es dann in der Handschrift des Vorbilds.
const Model& styleEncoderModel();
const Model& styleDecoderModel();
bool styleTransferReady();
// content in der Malweise von style; alpha 0..1 = Anteil des Stils an den Merkmalen; maxSide = Rechengrösse (lange
// Seite). Ergebnis in der Grösse von content (ARGB32), leer bei Fehler. Darf in einem eigenen Thread laufen.
QImage styleTransfer(const QImage& content, const QImage& style, double alpha, int maxSide, QString* error = nullptr);

// Hochrechnen «Real-ESRGAN» (X. Wang, L. Xie, C. Dong, Y. Shan 2021; BSD-3-Clause; ONNX-Fassung julienkay/Real-ESRGAN-onnx):
// vierfache Auflösung mit erfundenen, aber passenden Einzelheiten. x4plus = beste Qualität für Fotos, General x4v3 = schnell.
// Eingabe 1x3xHxW RGB 0..1, Ausgabe 1x3x4Hx4W; H und W beliebig. Gerechnet wird in Kacheln (Upscale.h).
const Model& upscaleModel();
const Model& upscaleFastModel();

// Ein Lauf eines Bildmodells mit beliebiger Eingabegrösse: input = 3 x height x width (NCHW, float), output = 3 x outHeight x
// outWidth. false mit Meldung bei Fehler. Eine Rechnung zur Zeit (ONNX nutzt dafür alle Kerne); darf in einem eigenen Faden laufen.
bool runImageModel(const Model& model, const std::vector<float>& input, int width, int height, std::vector<float>& output, int& outWidth,
                   int& outHeight, QString* error = nullptr);

// --- Grafikkarte (AiDevice.h) ---
// Grafikkarten, die ONNX Runtime auf diesem Rechner erreicht (lädt dazu ONNX Runtime und die Erweiterungen WebGPU bzw.
// CUDA, falls sie da sind); leer ohne Karte oder ohne ONNX Runtime 1.22+
QList<aidevice::Adapter> adapters();
// Was bei der Suche schiefging (z.B. Erweiterung ohne Treiber), für die Optionen
QStringList deviceNotes();
// Womit ein Modell rechnen wird (oder zuletzt gerechnet hat): Rechenweg, Kennung (aidevice::attemptKey), Name
struct DeviceUse {
    aidevice::Provider provider = aidevice::Provider::Cpu;
    QString key = QStringLiteral("cpu");
    QString label;
    qint64 memoryMB = 0;
    bool discrete = false;
};
DeviceUse deviceFor(const Model& model);
// --- DirectML (Windows, ROKA 16.12.2026) ---
// DirectML.dll (Microsoft, nicht quelloffen) liegt nicht im Paket. Setup bzw. MSI legen sie neben onnxruntime.dll; fehlt
// sie dort, lädt TANGENTA sie auf Wunsch nach directMlDirectory() (ohne Administratorrechte) und lädt sie vor ONNX
// Runtime selbst (gleicher Modulname: ONNX Runtime nimmt dann diese). Ohne DirectML rechnen die Modelle mit WebGPU oder
// auf dem Prozessor (ONNX Runtime lädt DirectML.dll erst bei Bedarf).
QString directMlDirectory();
// DirectML nutzbar (neben ONNX Runtime oder geladen); false ohne Windows
bool directMlActive();
// ONNX Runtime könnte DirectML nutzen und eine Grafikkarte ist da, aber DirectML.dll fehlt (nach der Suche der Karten)
bool directMlMissing();
// Wird einmal je Programmlauf aufgerufen, wenn die Suche der Karten directMlMissing() ergibt und die Einstellung nicht
// «Prozessor» ist (aus dem Faden der Rechnung: der Empfänger reicht es an die Oberfläche weiter)
void setDirectMlMissingHandler(std::function<void()> handler);
// Nach dem Laden nach directMlDirectory(): DLL laden und die Karten neu suchen. false (mit Grund), wenn schon eine andere
// DirectML.dll im Prozess ist; dann gilt sie ab dem nächsten Start.
bool activateDirectMl(QString* error = nullptr);

// Geladene Modelle freigeben (Tests; eine neue Einstellung tut es von selbst)
void releaseSessions();
// Geladene Modelle als «Datei@Rechenweg» (aidevice::attemptKey), für Prüfungen
QStringList loadedModels();
// Tests: Scheitern der Grafikkarte vortäuschen (beim Laden bzw. beim ersten Rechnen); der Prozessor rechnet normal
enum class SimulatedFailure { None, Session, Run };
void simulateGpuFailure(SimulatedFailure failure);

// Maske mit Kantenhärte anwenden: hardness 0 = Maske wie berechnet, 100 = fast hart. Das Ergebnis
// behält die Farbtiefe (16 Bit bleibt 16 Bit), der Hintergrund wird durchsichtig.
QImage applyMask(const QImage& image, const QImage& mask, int hardness = 0);

} // namespace vek::matting
