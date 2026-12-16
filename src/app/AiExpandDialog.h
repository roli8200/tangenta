#pragma once

#include "Ai.h"
#include "AiImageJob.h"
#include "ImageExpand.h"

#include <QDialog>
#include <QElapsedTimer>
#include <QImage>
#include <QPointer>
#include <QTransform>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;

namespace vek {

// Bild mit KI erweitern (ROKA 30.11.): Das Bild reicht nicht bis an den Rahmen, den Seitenrand mit Anschnitt oder in
// ein anderes Seitenverhältnis; das Bildmodell (OpenAI mit Maske, Google Gemini) malt den fehlenden Rand dazu. Jede
// Anfrage gibt eine Variante zum Durchblättern; übernommen wird die gewählte. Das Original bleibt Pixel für Pixel.
class AiExpandDialog : public QDialog {
    Q_OBJECT

public:
    struct Context {
        QImage image;         // Original in voller Genauigkeit
        QSizeF size;          // Bildgrösse in lokalen mm
        QTransform transform; // lokal -> Dokument
        QMarginsF frame;      // Ränder bis zum Rahmen (eigener Bildrahmen oder SuperClip-Rahmen), leer = keiner
        QSizeF page;          // Seitengrösse (mm)
        double bleed = 2.0;   // Vorschlag für den Anschnitt (mm)
    };
    enum class Target { Frame, PageEdge, Aspect, Free };

    explicit AiExpandDialog(const Context& context, QWidget* parent = nullptr);
    ~AiExpandDialog() override;
    // Umgebung eines Bildes: Grösse, Lage, Seite, Anschnitt und Rahmen (der eigene, mit dem Formwerkzeug grösser
    // gezogene, oder der SuperClip-Rahmen, in dem das Bild steckt)
    static Context contextFor(const ImageObject& image, const QSizeF& page, double bleed);
    // Seitenverhältnisse der Auswahl (Beschriftungen, z.B. «4:3») und Wahl eines davon (Ausrichtung bleibt)
    static QStringList aspectLabels();
    void setAspect(int index);

    Target target() const;
    void setTarget(Target target);
    // Ränder in lokalen mm, genau auf ganze Pixel gerundet (für Editor::expandImage)
    QMarginsF margins() const;
    QMargins pixelMargins() const;
    // Ränder so, wie sie im Dokument erscheinen (mm); setzt das Ziel auf «Frei»
    void setDocumentMargins(const QMarginsF& doc);
    QMarginsF documentMargins() const;

    // Anfrage an das Bildmodell (Knopf «Erweitern» bzw. «Weitere Variante»)
    void expand();
    bool busy() const { return m_job && m_job->running(); }
    // Antwort des Modells (Bild im gesendeten Format) als neue Variante; auch für Tests
    void addResult(const QImage& answer, const QString& note = {});
    int variantCount() const { return int(m_variants.size()); }
    // Letzte Antwort des Modells, wie sie kam (Fehlersuche)
    QImage lastAnswer() const { return m_lastAnswer; }
    int currentVariant() const { return m_current; }
    void showVariant(int index);
    // Gewählte Variante, fertig zusammengesetzt (leer = noch keine)
    QImage resultImage() const;
    QMarginsF resultMargins() const;
    // Was an das Modell geht (für Tests und den Fortschritt)
    expand::Request request() const;
    void reloadAccounts();
    // Zugänge direkt setzen, ohne etwas zu speichern (Tests mit Schlüssel aus der Umgebung)
    void setAccounts(const QList<ai::Account>& accounts);

signals:
    void accountSetupRequested();

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    struct Variant {
        QImage image;      // zusammengesetzt, volle Auflösung
        QMargins pixels;   // Ränder in Pixeln
        QString note;
    };
    void recompute();
    void updatePreview();
    void updateButtons();
    void fillImageModels();
    const ai::Account* selectedAccount() const;
    void saveSettings() const;

    Context m_context;
    QImage m_thumb; // kleines Original für die Vorschau
    QMargins m_pixels;
    bool m_loading = true;
    QList<Variant> m_variants;
    int m_current = -1;
    expand::Request m_sent;
    QMargins m_sentPixels;
    // Ränder einzeln: Warteschlange, bisher zusammengesetztes Bild, laufender Streifen
    QList<expand::Strip> m_strips;
    QImage m_stripImage;
    expand::Strip m_strip;
    int m_stripCount = 0;
    void sendStrip();
    void finishVariant(const QImage& image, const QString& note);
    QImage m_lastAnswer;

    QComboBox* m_target = nullptr;
    QDoubleSpinBox* m_bleed = nullptr;
    QComboBox* m_aspect = nullptr;
    QComboBox* m_orientation = nullptr;
    QDoubleSpinBox* m_side[4] = {};
    QLabel* m_summary = nullptr;
    QLineEdit* m_wish = nullptr;
    QComboBox* m_account = nullptr;
    QComboBox* m_imageModel = nullptr;
    QComboBox* m_quality = nullptr;
    QPushButton* m_expand = nullptr;
    QPushButton* m_prev = nullptr;
    QPushButton* m_next = nullptr;
    QLabel* m_variantLabel = nullptr;
    QLabel* m_preview = nullptr;
    QLabel* m_status = nullptr;
    QPushButton* m_apply = nullptr;
    QList<ai::Account> m_accounts;
    QPointer<AiImageJob> m_job;
};

} // namespace vek
