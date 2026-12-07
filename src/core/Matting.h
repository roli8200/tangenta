#pragma once

#include <QByteArray>
#include <QImage>
#include <QString>

#include <atomic>

namespace vek::matting {

// Motiv freistellen mit einem lokalen Segmentierungsmodell (ONNX). Die Maske wird auf dem Bild
// selbst berechnet und auf das Original gelegt: Kein Pixel des Motivs wird verändert, und kein Bild
// verlässt den Rechner.
//
// ONNX Runtime (MIT, Microsoft) wird zur Laufzeit geladen (onnxruntime.dll neben dem Programm,
// libonnxruntime.so(.1) bzw. .dylib aus dem System oder neben dem Programm, oder die Datei aus
// VEK_ONNXRUNTIME). Fehlt sie, ist die Funktion nicht verfügbar; TANGENTA läuft trotzdem.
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

// Maske mit Kantenhärte anwenden: hardness 0 = Maske wie berechnet, 100 = fast hart. Das Ergebnis
// behält die Farbtiefe (16 Bit bleibt 16 Bit), der Hintergrund wird durchsichtig.
QImage applyMask(const QImage& image, const QImage& mask, int hardness = 0);

} // namespace vek::matting
