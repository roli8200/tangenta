#pragma once

#include "Cutout.h"

#include <QPointer>

#include <QDialog>
#include <QImage>
#include <QList>

#include <atomic>
#include <memory>

class QAbstractButton;
class QCheckBox;
class QComboBox;
class QLabel;
class QProgressBar;
class QPushButton;
class QRadioButton;
class QSlider;
class QSpinBox;
class QTimer;
class QToolButton;

namespace vek {

class AiProgressWindow;

class CutoutView;
class SubjectFinder;

// Freistellungs-Assistent (Bitmaps > Freistellungs-Assistent). Zuerst mit KI: «Mit KI freistellen» lässt ein
// Freistellmodell das Motiv suchen; daraus werden das grüne Kantenband und die blaue Füllung, und die Vorschau
// erscheint gleich (ROKA 27.11.: erst KI versuchen, sonst von Hand). Von Hand: mit dem grünen Marker ein Band
// über die Kante des Motivs ziehen, das Innere füllen, Vorschau. Die Kante rechnet cutout::solveAlpha
// pixelgenau aus den Farben (auch Haare und Fell); mit den Pinseln "Detail behalten/entfernen"
// lässt sich das Ergebnis nachbessern.
class CutoutAssistant : public QDialog {
    Q_OBJECT

public:
    enum class Tool { Marker, Eraser, Fill, Keep, Remove, Pan };

    explicit CutoutAssistant(const QImage& image, QWidget* parent = nullptr);
    ~CutoutAssistant() override;

    // Freigestelltes Bild in voller Auflösung (rechnet nach, falls die Vorschau veraltet ist)
    QImage result();
    // Ausschnitt und Originalbild: das Original bleibt als eigenes Objekt darunter
    bool keepOriginal() const;

    // Für Tests und Videos
    CutoutView* view() const { return m_view; }
    void setTool(Tool tool);
    Tool tool() const { return m_tool; }
    void setBrushSize(int pixels);
    int brushSize() const;
    // Pinselstrich in Bildkoordinaten mit dem aktuellen Werkzeug
    void stroke(const QList<QPointF>& points);
    void fillAt(const QPoint& imagePoint);
    void undo();
    void redo();
    void reset();
    // Vorschau rechnen (im Hintergrund); wait = blockierend
    void preview(bool wait = false);
    bool working() const { return m_busy; }
    QImage alpha() const { return m_alpha; }
    QImage trimapImage() const;
    // Mit KI freistellen (Knopf): Verfahren 0 = lokal, 1 = OpenAI
    void findSubject();
    bool findingSubject() const;
    // Maske der KI (Grayscale8, Bildgrösse, 255 = Motiv) als Kantenband und Füllung übernehmen; auch für Tests
    void applySubjectMask(const QImage& mask);
    // Kantenband: alle Bildpunkte höchstens radius vom Rand der Maske (Schwelle 50 %) entfernt, dazu die weichen
    // Bildpunkte der Maske
    static QImage edgeBand(const QImage& mask, int radius);
    // Kantenband und Füllung aus der Maske der KI, wie «Mit KI freistellen» sie anlegt (brush = Spitzengrösse)
    static void subjectLayers(const QImage& mask, const QSize& size, int brush, QImage* band, QImage* fill);
    // Ein Klick ohne Dialog («Freistellen» in «Einfach»): dasselbe wie «Mit KI freistellen» und «OK» mit den Vorgaben
    // des Assistenten (Spitzengrösse nach Bildgrösse, Farbsaum entfernen); leer bei Abbruch. Darf in einem eigenen
    // Faden laufen.
    static QImage cutOutWithMask(const QImage& image, const QImage& mask, const cutout::Progress& progress = {});
    static int defaultBrushSize(const QSize& image);

signals:
    void previewReady();

private:
    friend class CutoutView;
    struct Layers {
        QImage marker, fill, keep, remove;
        // nur in Rückgängig-Schritten: Ergebnis dieses Stands, damit Rückgängig nicht neu rechnen muss
        QImage alpha, composite;
    };
    Layers snapshot() const;
    void restore(Layers state);
    void pushUndo();
    void paintSegment(const QPointF& from, const QPointF& to);
    void strokeFinished();
    void layersChanged(const QRect& imageRect);
    void updateHint(const QString& extra = {});
    void updateButtons();
    void startSolve();
    void startCompose();
    QImage refined() const;

    QImage m_image;   // Original (Farbtiefe wie geliefert)
    Layers m_layers;
    QList<Layers> m_undo, m_redo;
    int m_undoLimit = 30;
    Tool m_tool = Tool::Marker;

    QImage m_alpha;        // berechnete Deckkraft
    QImage m_alphaTrimap;  // Trimap, zu der m_alpha gehört (für das schnelle Nachrechnen eines Bereichs)
    QImage m_composite;    // Vorschau des Ergebnisses (ARGB32)
    bool m_alphaStale = true;
    bool m_busy = false;
    int m_generation = 0;
    std::shared_ptr<std::atomic_bool> m_cancel;
    QImage m_prior;        // Modell (BiRefNet), einmal je Bild
    SubjectFinder* m_finder = nullptr;
    // «Mit KI freistellen»: Fortschritt der KI und danach der Kantenberechnung (ROKA 27.11.)
    QPointer<AiProgressWindow> m_findProgress;
    QComboBox* m_findMethod = nullptr;
    QPushButton* m_findButton = nullptr;
    QLabel* m_findStatus = nullptr;

    CutoutView* m_view = nullptr;
    QList<QToolButton*> m_toolButtons;
    QSpinBox* m_size = nullptr;
    QSpinBox* m_bandWidth = nullptr; // «1. Mit KI freistellen»: Breite des Kantenbands (= Spitzengrösse)
    QImage m_subjectMask;            // letzte Maske der KI, für eine neue Kantenbreite ohne neue Anfrage
    bool m_editedSinceSubject = false;
    QSlider* m_sizeSlider = nullptr;
    QCheckBox* m_showMarker = nullptr;
    QCheckBox* m_showFill = nullptr;
    QCheckBox* m_showOriginal = nullptr;
    QComboBox* m_background = nullptr;
    QCheckBox* m_decontaminate = nullptr;
    QSlider* m_shift = nullptr;
    QSlider* m_feather = nullptr;
    QSlider* m_hardness = nullptr;
    QRadioButton* m_resultCutout = nullptr;
    QRadioButton* m_resultBoth = nullptr;
    QPushButton* m_previewButton = nullptr; // Ansicht «Vorschau» (rechnet, wenn etwas geändert wurde)
    QPushButton* m_drawButton = nullptr;    // Ansicht «Zeichnen»
    void showDrawing();
    void showPreview();
    QPushButton* m_ok = nullptr;
    QToolButton* m_undoButton = nullptr;
    QToolButton* m_redoButton = nullptr;
    QLabel* m_hint = nullptr;
    QString m_aiHint; // Hinweis nach «Mit KI freistellen», bis gezeichnet oder das Werkzeug gewechselt wird
    QLabel* m_status = nullptr;
    QProgressBar* m_progress = nullptr;
    QTimer* m_autoPreview = nullptr;
    QTimer* m_recompose = nullptr;
    QList<class QThread*> m_threads;
};

// Arbeitsfläche: Bild, Marker (grün), Füllung (blau), Detailpinsel; Zoom mit dem Mausrad,
// Verschieben mit Hand, mittlerer Maustaste oder Leertaste
class CutoutView : public QWidget {
    Q_OBJECT

public:
    explicit CutoutView(CutoutAssistant& owner);

    void fitToWindow();
    void setZoom(double zoom, const QPointF& anchorWidget = QPointF(-1, -1));
    double zoom() const { return m_zoom; }
    QPointF toImage(const QPointF& widget) const;
    QPointF toWidget(const QPointF& image) const;
    void updateOverlay(const QRect& imageRect);
    void rebuildOverlay();
    QPointF offset() const { return m_offset; }
    void setOffset(const QPointF& imagePoint);
    QSize imageSize() const { return m_display.size(); }

signals:
    // Zoom oder Ausschnitt geändert (für die Rollbalken)
    void viewChanged();

public:
    QColor markerColor = QColor(40, 220, 60);
    QColor fillColor = QColor(30, 80, 230);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    CutoutAssistant& m_owner;
    QImage m_display;  // Original als ARGB32 für die Anzeige
    QImage m_overlay;  // Ebenen eingefärbt (ARGB32_Premultiplied, Bildgrösse)
    double m_zoom = 1.0;
    QPointF m_offset;  // Bildpunkt an der linken oberen Ecke
    QPointF m_mouse{-1, -1};
    QList<QPointF> m_stroke;
    bool m_panning = false;
    bool m_space = false;
    bool m_fitted = false;
    QPoint m_panStart;
    QPointF m_panOffset;
};

} // namespace vek
