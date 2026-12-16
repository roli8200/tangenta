#pragma once

#include "Node.h"

#include <QImage>
#include <QList>
#include <QSize>
#include <QSizeF>
#include <QString>

class QWidget;

namespace vek {

class Editor;
class MainWindow;

// Bild mit KI erzeugen (ROKA 16.12.2026, Canva-Lücke L28): Ein Bildmodell (OpenAI oder Google Gemini über die
// eingerichteten KI-Zugänge, AiImageJob) malt nach einer Beschreibung 2 bis 4 Varianten im Seitenverhältnis des
// gewählten Fotorahmens, des gewählten Bildes oder der Seite. Die gewählte Variante kommt als neues Bild auf die Seite,
// in den Rahmen oder ersetzt das Bild (ein Rückgängig-Schritt); Herkunft im Objektnamen, die Beschreibung als
// Alternativtext. Danach auf Wunsch «Auflösung mit KI erhöhen» für den Druck.
// Einstiege: Bitmaps › Bild mit KI erzeugen … (QAction kActionName), in «Einfach» das Register Elemente (auch als
// Vorschlag, wenn die Suche nichts findet), das Register KI, die Bildersuche ohne Treffer und die Kontextleiste eines
// leeren Fotorahmens. Die Oberfläche steht in AiGenerateDialog.h.
namespace aigen {

// objectName des Befehls im Hauptfenster; «Einfach» löst ihn über diesen Namen aus (trigger)
inline constexpr char kActionName[] = "bitmapAiGenerate";

// --- Stil ------------------------------------------------------------------------------------------------------------
struct Style {
    QString key;        // feste Kennung, z.B. "photo"
    const char* name;   // deutsch, Kontext "vek::AiGenerateDialog"
    const char* prompt; // Satz für den Auftrag (englisch)
};
const QList<Style>& styles();
const Style* findStyle(const QString& key);
QString styleName(const Style& style);

// --- Ziel im Dokument ------------------------------------------------------------------------------------------------
enum class TargetKind { Page, Frame, Image };
struct Target {
    TargetKind kind = TargetKind::Page;
    NodeId id = InvalidNodeId; // Fotorahmen (SuperClip) bzw. Bild
    QSizeF size;               // Fläche auf der Seite in mm (Rahmen, Bild, Seite)
};
// Gewählter Fotorahmen (leer oder mit einem Bild, auch der einzige in einer gewählten Gruppe), sonst ein gewähltes,
// nicht gesperrtes Bild, sonst die Seite
Target target(const Editor& editor);
// Gewählter leerer Fotorahmen (Kontextleiste von «Einfach»), sonst 0
NodeId emptyPhotoFrame(const Editor& editor);

// --- Seitenverhältnis ------------------------------------------------------------------------------------------------
struct Ratio {
    QString key;   // "frame", "image", "page", "1:1", "3:2", "2:3", "16:9"
    QString label; // übersetzt, z.B. «Wie die Seite (A4 Hochformat)»
    double value;  // Breite / Höhe
};
// Erste Wahl = das Ziel (Rahmen, Bild oder Seite), danach feste Verhältnisse
QList<Ratio> ratios(const Target& target, const QSizeF& pageSize, const QString& pageName);
// Kurze Schreibweise, z.B. «3:2», «A-Format hoch», sonst «1,25 : 1»
QString ratioText(double ratio);
// Bildgrösse für OpenAI (1024 × 1024, 1536 × 1024 oder 1024 × 1536) und nächstes Seitenverhältnis für Gemini («16:9» …)
QSize openAiSize(double ratio);
QString geminiAspect(double ratio);
// Mittig auf das Seitenverhältnis zuschneiden (gleiche Pixel, nichts skaliert)
QSize cropSize(const QSize& size, double ratio);
QImage cropToRatio(const QImage& image, double ratio);

// --- Auftrag und Herkunft --------------------------------------------------------------------------------------------
// Auftrag an das Bildmodell (englisch): Beschreibung wörtlich, Stil, Format, keine Schrift ohne ausdrücklichen Wunsch
QString prompt(const QString& description, const QString& styleKey, double ratio);
// Herkunftsvermerk im Objektnamen: «KI-Bild (OpenAI, gpt-image-2): Sonnenblumenfeld im Abendlicht»
QString objectName(const QString& description, const QString& provider, const QString& model);

// --- Einfügen --------------------------------------------------------------------------------------------------------
// Grösse eines neuen Bildes in mm: im Seitenverhältnis der Seite die ganze Seite, sonst eingepasst in 60 % der Seite
QSizeF insertSize(const QSizeF& pageSize, double ratio, bool fillPage);
// Auflösung (dpi) von pixels auf der Fläche mm
double dpiFor(const QSize& pixels, const QSizeF& mm);
enum class Placement { Insert, Frame, Replace };
// Ins Dokument, ein Rückgängig-Schritt «Bild mit KI erzeugen»: Insert = neues Bild mitten auf der Seite (fillPage: so gross
// wie die Seite), Frame = in den Fotorahmen target.id (deckend), Replace = Pixel des Bildes target.id (Lage und Grösse
// bleiben; ein anderes Seitenverhältnis wird mittig zugeschnitten). Name und Alternativtext am Bild. Liefert das Bild.
NodeId place(Editor& editor, const QImage& image, Placement how, const Target& target, bool fillPage, const QString& name,
             const QString& altText);

// --- Ablauf ----------------------------------------------------------------------------------------------------------
// Befehl «Bild mit KI erzeugen …» des Hauptfensters von from aus auslösen, wahlweise mit Beschreibung; false = kein
// Hauptfenster mit diesem Befehl
bool trigger(QWidget* from, const QString& description = QString());
// Dialog, Einfügen, danach auf Wunsch «Auflösung mit KI erhöhen» (Bitmaps-Befehl des Hauptfensters)
void run(MainWindow& window, const QString& description);

// --- Einstiege in «Einfach» --------------------------------------------------------------------------------------------
// Abschnitt im Register Elemente (objectName simpleAiBlock): Überschrift «KI-Bilder», grosser Knopf «Bild mit KI erzeugen …»
// (simpleAiGenerate) und zwei Beispielsätze zum Anklicken (simpleAiExample)
QWidget* elementsBlock(QWidget* parent);
// Vorschlag, wenn eine Suche nichts findet (objectName simpleAiSuggestion): «Bild mit KI erzeugen: «Wort»»
QWidget* searchSuggestion(const QString& query, QWidget* parent);

} // namespace aigen

} // namespace vek
