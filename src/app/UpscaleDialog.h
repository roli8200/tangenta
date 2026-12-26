#pragma once

#include "Node.h"
#include "Upscale.h"

#include <QDialog>
#include <QHash>
#include <QImage>
#include <QList>

#include <atomic>
#include <memory>

class QComboBox;
class QDialogButtonBox;
class QFrame;
class QLabel;
class QProgressBar;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QTimer;

namespace vek {

class Editor;
class ModelDownload;
class PreviewView;

// Ein Bild, das hochgerechnet wird: Objekt, Datei im Bildpool, Zielgrösse in Pixeln, wirksame Auflösung danach
struct UpscaleJob {
    NodeId id = InvalidNodeId;
    QString key;
    QSize pixels;
    QSize target;
    double dpi = 0;
};

// Bitmaps > Auflösung mit KI erhöhen … (ROKA 14.12.2026, Kalenderfotos für die Druckerei): zeigt Pixel, Grösse auf der Seite und
// wirksame Auflösung des gewählten Bildes, das Ziel (300 dpi für den Druck, 400 dpi für grosse Drucke, doppelt, vierfach) mit
// Pixeln und Dateigrösse, die Qualität (Real-ESRGAN x4plus bzw. General x4v3) mit geschätzter Dauer und wahlweise alle Bilder des
// Dokuments unter einer Auflösung. Vorschau: die Bildmitte 1:1 in der Zielauflösung, links ohne, rechts mit KI, im Hintergrund
// gerechnet. Fehlen die Modelle, bietet der Dialog den Download an (mit Prüfsumme, wie bei den anderen KI-Modellen).
class UpscaleDialog : public QDialog {
    Q_OBJECT

public:
    UpscaleDialog(Editor& editor, QWidget* parent = nullptr);
    ~UpscaleDialog() override;

    upscale::Target target() const;
    void setTarget(upscale::Target target);
    upscale::Quality quality() const;
    void setQuality(upscale::Quality quality);
    bool allImages() const;
    void setAllImages(bool on);
    int threshold() const;
    void setThreshold(int dpi);

    // Zahlen des gewählten Bildes
    QSize pixels() const { return m_pixels; }
    QSizeF placedSize() const { return m_placed; }
    double effectiveDpi() const { return m_dpi; }
    QSize targetPixels() const;
    // Bilder unter der Schwelle im Dokument (gesperrte nicht)
    int batchCount() const { return int(m_batch.size()); }
    // Was beim Bestätigen gerechnet wird (Bilder ohne Gewinn fallen weg)
    QList<UpscaleJob> jobs() const;
    // geschätzte Rechenzeit in Sekunden
    double estimatedSeconds() const;
    // Vorschau: KI-Ausschnitt fertig (Tests warten darauf)
    bool previewDone() const { return m_previewDone; }
    QImage previewBefore() const { return m_before; }
    QImage previewAfter() const { return m_after; }
    // Wo die gewählte Qualität rechnet (beim Öffnen bestimmt): Prozessor, Grafikkarte oder Grafik im Prozessor
    upscale::DeviceKind device() const { return m_device[quality() == upscale::Quality::Fast ? 1 : 0].kind; }

signals:
    void previewFinished();

protected:
    void showEvent(QShowEvent* event) override;

private:
    void updateNumbers();
    void updateBatch();
    void updateModelOffer();
    void schedulePreview();
    void startPreview();
    void showPreviewImages();

    Editor& m_editor;
    NodeId m_id = InvalidNodeId;
    QString m_key;
    QImage m_source; // Bild in voller Auflösung (für den Ausschnitt)
    QSize m_pixels;
    QSizeF m_placed;
    double m_dpi = 0;
    QList<upscale::Candidate> m_batch;

    QComboBox* m_target = nullptr;
    QComboBox* m_quality = nullptr;
    QRadioButton* m_selectedOnly = nullptr;
    QRadioButton* m_all = nullptr;
    QSpinBox* m_threshold = nullptr;
    QLabel* m_batchLabel = nullptr;
    QLabel* m_info = nullptr;
    QLabel* m_dpiLabel = nullptr;
    QLabel* m_result = nullptr;
    QLabel* m_time = nullptr;
    QLabel* m_previewNote = nullptr;
    QFrame* m_offer = nullptr;
    QLabel* m_offerText = nullptr;
    QPushButton* m_download = nullptr;
    QProgressBar* m_downloadBar = nullptr;
    ModelDownload* m_downloader = nullptr;
    PreviewView* m_preview = nullptr;
    QLabel* m_busy = nullptr;
    QDialogButtonBox* m_buttons = nullptr;
    QTimer* m_previewTimer = nullptr;

    QImage m_before, m_after;
    bool m_previewDone = false;
    bool m_shown = false;
    int m_generation = 0;
    std::shared_ptr<std::atomic<bool>> m_previewCancel;
    double m_bytesPerPixel = 0; // aus der Vorschau gemessen (0 = Schätzwert)
    // Rechenweg je Qualität (0 = Beste, 1 = Schnell); beim Öffnen bestimmt, damit die Anzeige nicht auf eine laufende
    // Rechnung wartet
    struct Device {
        upscale::DeviceKind kind = upscale::DeviceKind::Cpu;
        QString key;
        QString label;
    };
    Device m_device[2];
};

// Rechnet die Bilder im Hintergrund: Fortschrittsfenster mit «Abbrechen», Balken unten rechts. Liefert je Bild den neuen
// Schlüssel im Bildpool; gleiche Bilder mit gleichem Ziel nur einmal. Abgebrochen: leer und cancelled = true.
QHash<NodeId, QString> runUpscaleJobs(QWidget* parent, const QList<UpscaleJob>& jobs, upscale::Quality quality, bool* cancelled = nullptr,
                                      QString* error = nullptr);
// Rechenzeit je Megapixel auf diesem Rechner und Rechenweg: zuletzt bei einem ganzen Lauf gemessen; sonst aus der
// Vorschau (auf dem Prozessor mal kPreviewToRunCpu); sonst der Referenzwert der Geräteart
double secondsPerMegapixel(upscale::Quality quality, const QString& deviceKey, upscale::DeviceKind kind);
double secondsPerMegapixel(upscale::Quality quality);
// Schlüssel der gemessenen Zeit in QSettings (je Qualität und Rechenweg): ganzer Lauf bzw. Vorschau
QString speedSettingsKey(upscale::Quality quality, const QString& deviceKey);
QString previewSpeedSettingsKey(upscale::Quality quality, const QString& deviceKey);
// Die Vorschau misst nur das Rechnen eines kleinen Ausschnitts mit schon geladenem Modell; ein ganzer Lauf lädt, rechnet
// mit Kachelrändern, kodiert und speichert. Auf dem Prozessor dauerte er doppelt so lange (Aufnahme-Box 25.12.2026:
// Anzeige «etwa 20 Sekunden», gerechnet 35-40 s). Karten unverändert (dort nicht beobachtet)
constexpr double kPreviewToRunCpu = 2.0;
// «etwa 3 Minuten»
QString durationText(double seconds);

} // namespace vek
