#pragma once

#include "Color.h"

#include <QImage>

namespace vek::filters {

// Künstlerische Bitmap-Effekte, Ergänzung zu BitmapFilters.h mit denselben Regeln: beliebiges
// QImage hinein, Gleitkomma, Transparenz bleibt, Ergebnis Format_RGBA64, Zufall nur über seed.
// Grössen in Pixeln (Vorschau auf verkleinerter Kopie: Grössen mitskalieren); Prozentwerte 0..100,
// Helligkeit −100..100.

// Farbänderung
QImage posterize(const QImage& in, int levels); // Tontrennung, 2..32 Stufen je Kanal
QImage soften(const QImage& in, double percent); // Weichzeichnen: sanft, 0..100 %
// Künstlerische Striche
QImage impressionism(const QImage& in, double strokeSize, double coloration, double brightness, quint32 seed = 1); // kurze Pinselstriche
QImage watercolor(const QImage& in, double brushSize, double granulation, double water, double brightness,
                  quint32 seed = 1); // Flächen, verlaufene Ränder, Papierkörnung
QImage scraperboard(const QImage& in, double density, double size, bool color); // Schabkarton: helle Linien auf Schwarz
// Als echte Zeichnung aus einzelnen Strichen (BitmapDrawing.cpp): Bleistiftumrisse und Schraffur, Kohle mit
// Flächen, Konturen und Papierkorn, gebogene Pinselstriche mit Borsten
QImage pencilSketch(const QImage& in, double strokeWidth, quint32 seed = 1);
// Skizzenblock mit allen Einstellungen (0..100, Strichbreite in Pixeln, Handwinkel in Grad). Mit den Zeichenmodellen
// (matting::drawingModelsReady) zeichnen sie die Linien, sonst eigene Rechnung
struct PencilSettings {
    double strokeWidth = 3;
    double details = 50;    // sparsam (schnelle Skizze) ... detailliert
    double lines = 70;      // Stärke der Umrisse, 0 = keine
    double looseness = 40;  // saubere Strichzeichnung ... lockere Skizze mit Suchstrichen
    double shading = 60;    // Schraffur (Ton), 0 = nur Linien
    double spacing = 50;    // Schraffur eng ... weit
    double direction = 25;  // Schraffur folgt der Form ... immer im Handwinkel
    double handAngle = -50; // Grad
    double crossHatch = 50; // Kreuzschraffur in den Schatten
    double lights = 50;     // wie viel Helles weisses Papier bleibt
    double hardness = 50;   // Bleistift H (hell, fein) ... 6B (weich, dunkel)
    double paper = 50;      // Papierstruktur
    double openEdge = 0;    // Zeichnung läuft zum Rand hin aus
};
QImage pencilSketch(const QImage& in, const PencilSettings& settings, quint32 seed = 1);
QImage charcoalDrawing(const QImage& in, double size, double edge, quint32 seed = 1);
// Kohle mit allen Einstellungen (0..100, Grösse in Pixeln, Handwinkel in Grad)
struct CharcoalSettings {
    double size = 3;
    double edge = 50;       // Kraft der Umrisse
    double details = 40;    // sparsam ... detailliert
    double looseness = 65;  // saubere Umrisse ... gestisch
    double shading = 60;    // Kohle auf den Flächen
    double smudge = 50;     // mit dem Finger verrieben
    double lights = 50;     // mit dem Radiergummi herausgehobene Lichter
    double paper = 50;      // Papierkorn
    double handAngle = -55; // Grad
    double openEdge = 0;    // Zeichnung läuft zum Rand hin aus
};
QImage charcoalDrawing(const QImage& in, const CharcoalSettings& settings, quint32 seed = 1);
// Impressionismus mit Stil und allen Einstellungen (0..100, Strichgrösse in Pixeln, Helligkeit -100..100)
struct ImpressionismSettings {
    double strokeSize = 16;
    double coloration = 30;
    double brightness = 0;
    double looseness = 40;
    double style = 0;           // 0 ohne Vorbild, 1 Monet, 2 Renoir, 3 Pissarro, 4 Sisley, 5 Van Gogh, 6 Seurat, 7 Cézanne
    double strokeLength = 50;   // 50 = wie der Stil
    double coloredShadows = 50; // 50 = wie der Stil
    double canvas = 0;          // Leinwand scheint durch
    double outlines = 0;        // dunkle Konturen (zusätzlich zum Stil)
    double paintTexture = 80;   // Monet: Malstruktur des Vorbilds per Stiltransfer, 0 = aus
    double styleColors = 0;     // Monet: 0 = Farben des Fotos ... 100 = Farben des Vorbilds
};
QImage impressionismStrokes(const QImage& in, const ImpressionismSettings& settings, quint32 seed = 1);
QImage impressionismStrokes(const QImage& in, double strokeSize, double coloration, double brightness, double looseness = 40,
                             quint32 seed = 1); // looseness 0 = detailliert (Renoir) .. 100 = locker (Monet)
// Wasserfarben mit allen Einstellungen (0..100, Pinselgrösse in Pixeln, Helligkeit -100..100)
struct WatercolorSettings {
    double brushSize = 5;
    double granulation = 50;
    double water = 50;
    double brightness = 0;
    double looseness = 40;
    double details = 50;      // sparsam ... detailliert
    double underdrawing = 30; // Bleistift-Vorzeichnung, 0 = keine
    double lights = 30;       // Lichter als weisses Papier aussparen
    double saturation = 50;   // Farbkraft, 50 = wie im Bild
    double openEdge = 0;      // läuft zum Rand hin aus
};
QImage watercolorStrokes(const QImage& in, const WatercolorSettings& settings, quint32 seed = 1);
QImage watercolorStrokes(const QImage& in, double brushSize, double granulation, double water, double brightness,
                         double looseness = 40, quint32 seed = 1); // Lasuren hell -> dunkel, Papierweiss bleibt
// Struktur
QImage wavyPaper(const QImage& in, double pressure, bool color); // Wellenpapier mit Faserstruktur
QImage fabric(const QImage& in, double cellSize, double complexity, double brightness, double angleDeg); // Gewebe
// Kreativ
QImage glassBlock(const QImage& in, double blockWidth, double blockHeight); // Glasbausteine
QImage smokedGlass(const QImage& in, const Color& tint, double tintPercent, double blurPercent); // Rauchglas: getönt, mattiert

} // namespace vek::filters
