#pragma once

#include "BitmapEffect.h"
#include "Node.h"
#include "Vectorizer.h"

#include <QDialog>
#include <QImage>
#include <QObject>
#include <QPointer>

#include <functional>

class QAction;
class QPushButton;
class QHBoxLayout;

namespace vek {

class Editor;
class ImageObject;
class MainWindow;

// Bild und KI in der Perspektive «Einfach» (ROKA 14.12.2026, Entscheid 5): dieselben Funktionen wie in
// «Fortgeschritten», nur einfacher – ein Klick oder wenige Vorgaben mit Vorschaubildern, höchstens ein Regler
// «Stärke», dann «Anwenden» (ein Rückgängig-Schritt); «Mehr …» öffnet den vollen Dialog. Gerechnet wird immer mit den
// vorhandenen Verfahren (fx-Effekte, cutout/matting, SuperTrace, AiImageDialog/AiExpandDialog/AiArtDialog).
namespace simpleimage {

// Gruppen der Effekt-Galerie
enum class Group { Art, Photo, Creative, ThreeD };
QList<Group> groups();
QString groupName(Group group);

// Vorgabe der Galerie: ein vorhandener Bitmap-Effekt mit festen Werten; der Regler «Stärke» (0..100) stellt entweder
// Werte des Effekts (setup) oder mischt Original und Effekt (mix).
struct Preset {
    QString key;         // feste Kennung, z.B. "pencil"
    const char* name;    // deutsch, Kontext "vek::SimpleImageTools"
    Group group;
    QString effect;      // Kennung in fx::definitions()
    int strength = 100;  // Vorgabe des Reglers
    bool mix = false;    // Stärke = Anteil des Effekts über dem Original
    // Werte des Effekts für die Stärke (0..1) und die lange Seite des Originals in Pixeln (Pixelwerte relativ zum Bild,
    // damit das Ergebnis bei jeder Auflösung gleich aussieht); leer = Vorgaben des Effekts
    std::function<void(QList<int>& values, double strength, double longSide)> setup = {};
    QString more = {};   // voller Dialog für «Mehr …» (leer = effect)
};
const QList<Preset>& presets();
QList<const Preset*> presets(Group group);
const Preset* findPreset(const QString& key);
QString presetName(const Preset& preset);
// Effekt mit den Werten der Vorgabe für ein Original dieser Grösse
BitmapEffect effectFor(const Preset& preset, int strength, const QSize& original);
// Vorgabe auf ein Bild anwenden; image darf eine verkleinerte Kopie sein (original = Grösse des Originals)
QImage apply(const QImage& image, const Preset& preset, int strength, const QSize& original);
// Bild höchstens longSide Pixel lang (ARGB32_Premultiplied); kleinere bleiben
QImage scaledCopy(const QImage& image, int longSide);
// Effekt zu t (0..1) über das Original mischen
QImage mixed(const QImage& original, const QImage& effect, double t);

// Nachzeichnen (SuperTrace): drei Vorgaben
struct TracePreset {
    QString key;
    const char* name;
    const char* description;
    trace::Preset preset;
};
const QList<TracePreset>& tracePresets();
// Ergebnis von SuperTrace als Bild (für Vorschauen)
QImage renderTrace(const trace::Result& result, const QSize& size);

// KI-Zugänge: mit Bildmodell (OpenAI, Google Gemini) bzw. irgendeiner
bool hasImageAccess();
bool hasAnyAccess();

} // namespace simpleimage

// Rahmen der einfachen Bilddialoge: Inhalt oben, unten «Mehr …» links, «Abbrechen» und «Anwenden» rechts.
// «Mehr …» schliesst mit Ergebnis More; der Aufrufer öffnet dann den vollen Dialog.
class SimpleImageDialog : public QDialog {
    Q_OBJECT

public:
    enum { More = 2 };
    SimpleImageDialog(const QString& title, QWidget* parent);
    void setContent(QWidget* content);
    QWidget* content() const { return m_content; }
    QPushButton* moreButton() const { return m_more; }
    QPushButton* applyButton() const { return m_apply; }
    QPushButton* cancelButton() const { return m_cancel; }
    // Zusätzlicher Knopf links neben «Abbrechen» (z.B. «Ohne KI automatisch anpassen»)
    QPushButton* addButton(const QString& text);

private:
    QWidget* m_content = nullptr;
    QHBoxLayout* m_buttons = nullptr;
    QPushButton* m_more = nullptr;
    QPushButton* m_apply = nullptr;
    QPushButton* m_cancel = nullptr;
};

// Die einfachen Bild- und KI-Werkzeuge; ein Objekt je Hauptfenster (MainWindow::simpleImageTools()). Arbeitet auf dem
// ausgewählten Bild (Editor::selectedImage) und mit den Verfahren des Hauptfensters.
class SimpleImageTools : public QObject {
    Q_OBJECT

public:
    explicit SimpleImageTools(MainWindow& window);
    MainWindow& window() const { return m_window; }
    Editor& editor() const;

    // Was geht gerade? reason: warum nicht (für Tooltips), leer wenn es geht
    // Upscale: Bitmaps › Auflösung mit KI erhöhen (QAction «bitmapUpscale», kommt aus einem anderen Zweig)
    // AiGenerate: Zugang mit Bildmodell und ein Dokument, kein Bild nötig («Bild mit KI erzeugen», AiGenerate.h)
    enum class Need { Image, AiImage, AiText, Document, Upscale, AiGenerate };
    bool available(Need need, QString* reason = nullptr) const;

    // --- Einstiege (Kontextleiste, Register KI) ---
    void enhance();                       // «Verbessern»: Bild mit KI optimieren
    void expand();                        // «Erweitern»: Bild mit KI erweitern (Seitenrand, Seitenverhältnis, Frei)
    void cutout();                        // «Freistellen»: ein Klick, lokales Modell
    void cutoutMore();                    // Freistellungs-Assistent
    void effects(simpleimage::Group group = simpleimage::Group::Photo); // Galerie
    void straighten();                    // «Geraderichten»: nur ein Regler
    void crop();                          // «Zuschneiden»: Beschneidungswerkzeug mit Rahmen ums Bild
    void traceImage();                    // «Nachzeichnen»: SuperTrace-Vorgaben
    void drawWithAi();                    // «Mit KI zeichnen lassen»: Wunsch und Stil
    void upscale();                       // «Auflösung erhöhen»: löst die QAction «bitmapUpscale» aus
    // Die QAction «bitmapUpscale» des Hauptfensters (nullptr, solange es sie in dieser Fassung nicht gibt)
    QAction* upscaleAction() const;
    void translateText();                 // Text übersetzen (mehrsprachige Dokumente)
    void showAssistant();                 // KI-Assistent
    void setupAi();                       // Optionen › Global › KI
    // «Mehr …» der Kontextleiste: das ganze Menü Bitmaps aus «Fortgeschritten» an dieser Stelle
    void showBitmapMenu(const QPoint& globalPos);

    // Für Tests: der gerade offene einfache Dialog (sonst nullptr)
    SimpleImageDialog* openDialog() const { return m_dialog; }

signals:
    // Auswahl, Dokument oder KI-Zugänge haben sich geändert: Knöpfe neu prüfen
    void stateChanged();

private:
    const ImageObject* image(QString* reason = nullptr) const;
    // Effekt-Dialog von «Fortgeschritten» mit diesen Werten (Mehr … der Galerie)
    void runFullEffect(const QString& id, const BitmapEffect& values);
    // Ergebnis im Hintergrund rechnen (Fortschritt mit «Abbrechen») und als ein Rückgängig-Schritt setzen
    bool applyPixels(NodeId id, const QString& label, std::function<QImage()> job);
    int runDialog(SimpleImageDialog& dialog);

    MainWindow& m_window;
    QPointer<SimpleImageDialog> m_dialog;
};

} // namespace vek
