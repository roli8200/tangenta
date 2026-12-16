#pragma once

#include "BitmapEffect.h"
#include "Color.h"
#include "ImageAdjust.h"

#include <QDialog>
#include <QImage>
#include <QLabel>
#include <QWidget>

#include <atomic>
#include <functional>
#include <memory>

class QProgressBar;
class QComboBox;
class QFormLayout;
class QPushButton;
class QLabel;
class QListWidget;
class QSlider;
class QSpinBox;

class QTimer;

namespace vek {

// Histogramm der drei Farbkanäle
class HistogramWidget : public QWidget {
public:
    explicit HistogramWidget(QWidget* parent = nullptr);
    void setImage(const QImage& image);
    QSize sizeHint() const override { return QSize(220, 70); }

protected:
    void paintEvent(QPaintEvent*) override;

private:
    std::array<std::array<int, 256>, 3> m_counts{};
};

// Vorschau der Bilddialoge (ROKA 27.11.): das Bild füllt das Feld und wächst mit dem Fenster; Mausrad oder
// Knöpfe zoomen, Ziehen verschiebt, Doppelklick passt wieder ein. Bei Vorher/Nachher trennt eine Linie mit
// Griff Original (links) und Ergebnis (rechts); der Griff lässt sich ziehen.
// Ein QLabel, damit pixmap() wie bisher das gezeigte Bild liefert (Prüfungen); gezeichnet wird selbst.
class PreviewView : public QLabel {
public:
    explicit PreviewView(QWidget* parent);
    void setImages(const QImage& before, const QImage& after, bool split);
    double split() const { return m_splitAt; }
    void setSplit(double at);
    // 1 = eingepasst; grösser = hineingezoomt (höchstens 16)
    double zoom() const { return m_zoom; }
    void setZoom(double zoom, const QPointF& anchor = QPointF(-1, -1));
    // Feldpunkt -> Bildpunkt (in der Grösse der Vorschaubilder)
    QPointF toImage(const QPointF& widget) const;
    // Lage der Teilungslinie im Feld (x), nur bei Vorher/Nachher sinnvoll
    double splitX() const;
    // Grösse der gezeigten Vorschaubilder (wächst, sobald die schärfere Vorschau da ist)
    QSize imageSize() const { return m_after.size(); }
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    std::function<void()> changed; // Teilung oder Zoom geändert

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    QRectF imageRect() const;
    void clampCenter();
    QImage m_before, m_after;
    bool m_split = false;
    double m_splitAt = 0.5;
    double m_zoom = 1.0;
    QPointF m_center; // Bildpunkt in der Feldmitte (beim Zoomen)
    enum class Drag { None, Split, Pan } m_drag = Drag::None;
    QPointF m_dragStart, m_centerStart;
};

// Gemeinsame Grundlage: Vorschau links (wächst mit dem Fenster, live), Einstellungen rechts (feste Breite)
class ImagePreviewDialog : public QDialog {
    Q_OBJECT

public:
    ImagePreviewDialog(const QString& title, const QImage& image, QWidget* parent = nullptr);
    // Ergebnis in voller Auflösung
    QImage result() const { return process(m_original); }
    // Rechnung für einen anderen Faden: hält alle Einstellungen fest (Kopien, keine Bedienelemente).
    // Leer = der Dialog rechnet nur im Hauptfaden.
    virtual std::function<QImage(const QImage&)> processor() const { return {}; }
    const QImage& originalImage() const { return m_original; }

protected:
    // Bild mit den aktuellen Einstellungen bearbeiten
    virtual QImage process(const QImage& image) const = 0;
    // Vorschau neu rechnen (gebündelt, kurz nach der letzten Änderung)
    void refreshPreview();
    QWidget* settingsArea() const { return m_settings; }
    HistogramWidget* histogram() const { return m_histogram; }
    void finishLayout();
    // Grösste Auflösung der Vorschau (Vorgabe 520 x 380; grösser = schärfer beim Zoomen, aber langsamer)
    void setPreviewResolution(const QSize& limit);

    QImage m_original;
    QImage m_small;

public:
    // Vorschau: 0 = nur Ergebnis, 1 = vorher/nachher (links Original, rechts Ergebnis)
    int previewMode() const;
    void setPreviewMode(int mode);
    QImage previewImage() const;
    // Pipette: Klick in die Vorschau liefert die Farbe des Originals an dieser Stelle
    QLabel* previewLabel() const { return m_preview; }
    PreviewView* previewView() const { return m_preview; }
    bool isPicking() const { return bool(m_pick); }
    void beginPick(std::function<void(const Color&)> done);
    // Dialoge mit eigenen Bedienelementen: Werte als Effektwerte (Regler, Farben) wie in fx::Definition
    virtual bool effectValues(QList<int>& values, QList<Color>& colors) const
    {
        Q_UNUSED(values);
        Q_UNUSED(colors);
        return false;
    }
    virtual void setEffectValues(const QList<int>& values, const QList<Color>& colors)
    {
        Q_UNUSED(values);
        Q_UNUSED(colors);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void renderPreview();
    void showPreview(const QImage& result);
    // Schärfere Vorschau aus dem Original im Hintergrund, sobald die kleine steht
    void renderSharp(int generation);
    void setBusy(bool busy);
    void showProgress();

    std::function<void(const Color&)> m_pick;
    int m_generation = 0;      // jede neue Vorschau verwirft ältere Hintergrundrechnungen
    bool m_smallPending = false;
    bool m_sharpPending = false;
    std::shared_ptr<std::atomic<int>> m_jobProgress; // Promille der laufenden Rechnung, -1 = unbekannt
    QProgressBar* m_bar = nullptr;
    QTimer* m_poll = nullptr;
    double m_viewScale = 1.0;  // Breite der Vorschaubilder im Feld / Breite von m_small
    QLabel* m_busy = nullptr;
    QTimer* m_previewTimer = nullptr;
    QComboBox* m_mode = nullptr;
    QImage m_shown;
    QImage m_result;
    PreviewView* m_preview = nullptr;
    QWidget* m_settings = nullptr;
    HistogramWidget* m_histogram = nullptr;
};

// Regler mit Zahlenfeld
struct SliderSpec {
    QString label;
    int minimum = -100;
    int maximum = 100;
    int value = 0;
    QStringList choices; // nicht leer: Auswahlliste statt Regler (Wert = Index)
};

// Regler mit gekoppeltem Zahlenfeld als Zeile eines Formulars
QSlider* addEffectSlider(QFormLayout* form, const SliderSpec& spec, QWidget* parent);

// Farbfeld (Knopf öffnet den Farbdialog)
struct ColorSpec {
    QString label;
    Color value;
};

// "Bildanpassungseditor": Automatische Anpassung, Temperatur, Tönung,
// Sättigung, Helligkeit, Kontrast, Glanzlichter, Schatten, Mitteltöne, Histogramm
class ImageAdjustDialog : public ImagePreviewDialog {
    Q_OBJECT

public:
    explicit ImageAdjustDialog(const QImage& image, QWidget* parent = nullptr);
    adjust::Basic basic() const;
    void setBasic(const adjust::Basic& basic);
    bool autoAdjust() const { return m_auto; }
    void setAutoAdjust(bool on);

protected:
    QImage process(const QImage& image) const override;

private:
    QList<QSlider*> m_sliders;
    QPushButton* m_autoButton = nullptr;
    bool m_auto = false;
};

// Effekt mit einigen Reglern (Helligkeit/Kontrast/Intensität, Gamma, Farbton/Sättigung/
// Helligkeit, Farbbalance, Abstufen)
class EffectDialog : public ImagePreviewDialog {
    Q_OBJECT

public:
    using Function = std::function<QImage(const QImage&, const QList<int>&)>;
    using ColorFunction = std::function<QImage(const QImage&, const QList<int>&, const QList<Color>&)>;
    EffectDialog(const QString& title, const QImage& image, const QList<SliderSpec>& sliders, Function fn,
                 QWidget* parent = nullptr);
    // Mit Farbfeldern über den Reglern (Duoton, Rauchglas)
    EffectDialog(const QString& title, const QImage& image, const QList<ColorSpec>& colors,
                 const QList<SliderSpec>& sliders, ColorFunction fn, QWidget* parent = nullptr);
    QList<int> values() const;
    void setValues(const QList<int>& values);
    QList<Color> colors() const { return m_colors; }
    void setColors(const QList<Color>& colors);
    std::function<QImage(const QImage&)> processor() const override;
    // Künstlerische Striche: fehlen die Zeichenmodelle, oben einen Hinweis mit «Herunterladen» zeigen
    void offerDrawingModels();

protected:
    QImage process(const QImage& image) const override;

private:
    void build(const QList<ColorSpec>& colors, const QList<SliderSpec>& sliders);
    void showColor(int index);

    QList<QSlider*> m_sliders;
    QList<QPushButton*> m_colorButtons;
    QList<Color> m_colors;
    ColorFunction m_fn;
};

// Kreativ > Rahmen: Vorlagen als Vorschaubilder, Maske oder Farbrand als Auswahl; die übrigen
// Einstellungen als Regler (Werte wie fx-Definition "creative.frame")
class FrameDialog : public EffectDialog {
    Q_OBJECT

public:
    FrameDialog(const QString& title, const QImage& image, const QList<ColorSpec>& colors, const QList<SliderSpec>& sliders,
                ColorFunction fn, QWidget* parent = nullptr);
    QListWidget* templates() const { return m_templates; }
    QComboBox* modeBox() const { return m_mode; }

private:
    QListWidget* m_templates = nullptr;
    QComboBox* m_mode = nullptr;
};

// Dialoge der Bitmap-Effekte (fx::definitions()). referenceWidth = Breite des Bildes in den
// Pixeln, auf die sich die Pixelregler beziehen (bei Bitmaps die Bildbreite, bei Objekten in
// der Referenzauflösung fx::kReferenceDpi). nullptr bei Effekten ohne Dialog.
std::unique_ptr<ImagePreviewDialog> createBitmapEffectDialog(const fx::Definition& def, const QImage& image, double referenceWidth,
                                                             QWidget* parent);
// Kennung der Hilfe zu einem Effekt-Dialog (F1, «?»): «fx-<gruppe>-<name>» im Kapitel «Bitmap-Effekte im Einzelnen»;
// Bildanpassungseditor und die Abschnitte des Andockfensters Anpassungen springen zu ihrem eigenen Abschnitt
QString effectHelpTopic(const fx::Definition& def);
void setBitmapEffectValues(ImagePreviewDialog& dialog, const BitmapEffect& effect);
// Rechnet job in einem anderen Faden; das Fenster bleibt bedienbar, nach kurzer Zeit erscheint ein
// Fortschrittsfenster mit «Abbrechen». Abgebrochen: leeres Bild.
QImage computeInBackground(QWidget* parent, const QString& text, std::function<QImage()> job);
BitmapEffect bitmapEffectValues(const ImagePreviewDialog& dialog, const fx::Definition& def);
// Dialog mit den Werten von effect öffnen; bei OK stehen die neuen Werte in effect (true).
// Effekte ohne Dialog: sofort true.
bool editBitmapEffect(QWidget* parent, const QImage& image, double referenceWidth, BitmapEffect& effect);

// Kurve mit ziehbaren Punkten: Klick fügt hinzu, aus dem Feld ziehen entfernt
class CurveWidget : public QWidget {
    Q_OBJECT

public:
    explicit CurveWidget(QWidget* parent = nullptr);
    QList<QPointF> points() const { return m_points; }
    void setPoints(const QList<QPointF>& points);
    QSize sizeHint() const override { return QSize(260, 260); }

signals:
    void changed();

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;

private:
    QRectF plot() const;
    QPointF toValue(const QPointF& pos) const;
    QPointF toPos(const QPointF& value) const;

    QList<QPointF> m_points; // 0..255
    int m_dragged = -1;
};

// "Tonkurve": je Kanal (RGB, Rot, Grün, Blau) eine Kurve
class ToneCurveDialog : public ImagePreviewDialog {
    Q_OBJECT

public:
    explicit ToneCurveDialog(const QImage& image, QWidget* parent = nullptr);
    CurveWidget* curve() const { return m_curve; }

protected:
    QImage process(const QImage& image) const override;

private:
    CurveWidget* m_curve = nullptr;
    QComboBox* m_channel = nullptr;
    std::array<QList<QPointF>, 4> m_curves; // RGB, R, G, B
};

} // namespace vek
