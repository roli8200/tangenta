#pragma once

#include "Ai.h"
#include "AiImageJob.h"

#include <QDialog>
#include <QHash>
#include <QImage>
#include <QPointer>

class QComboBox;
class QFormLayout;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;

namespace vek {

// Mit KI zeichnen lassen (ROKA 29.11., «Zweitmeinung» zu Bitmaps > Künstlerische Striche): Ein Bildmodell zeichnet
// das Foto als Bleistiftskizze, Kohle-, Tusche-, Aquarell- oder impressionistisches Bild. Jede Anfrage gibt eine
// Variante; «Übernehmen» ersetzt die Pixel des Bildes (rückgängig machbar).
class AiArtDialog : public QDialog {
    Q_OBJECT

public:
    enum Style { Pencil, Charcoal, Ink, Watercolor, Impressionism };
    explicit AiArtDialog(const QImage& image, QWidget* parent = nullptr);
    ~AiArtDialog() override;

    // Regler wie bei den Künstlerischen Strichen (ROKA 01.12.): Bildmodelle haben keine Stilregler, darum wird jede
    // Stellung als Anweisung in den Auftrag geschrieben; 0..100, die Vorgabe (Mitte des Stils) schreibt nichts.
    struct Knob {
        QString key;
        QString label;   // übersetzt
        QString tooltip; // übersetzt
        int value = 50;  // Vorgabe
    };
    static QList<Knob> knobs(Style style);
    // Auftrag an das Bildmodell (englisch); painter: Index in painters() (nur Impressionismus); values: Regler (key -> 0..100)
    static QString prompt(Style style, int painter, const QString& wish, const QHash<QString, int>& values = {});
    // Regler setzen/lesen (für Tests); «fidelity» = Nähe zum Foto
    void setKnob(const QString& key, int value);
    QHash<QString, int> knobValues() const;
    QString currentPrompt() const;
    bool highFidelity() const;
    static QStringList painters();

    Style style() const;
    void setStyle(Style style, int painter = 0);
    // Freier Wunsch (Feld «Wunsch»), z.B. aus der einfachen Seite in «Einfach»
    void setWish(const QString& wish);
    void draw(); // Knopf «Zeichnen» bzw. «Weitere Variante»
    bool busy() const { return m_job && m_job->running(); }
    // Antwort des Modells (im gesendeten Format) als neue Variante; auch für Tests
    void addResult(const QImage& answer, const QString& note = {});
    int variantCount() const { return int(m_variants.size()); }
    void showVariant(int index);
    // Gewählte Variante in der Grösse des Originals (leer = noch keine)
    QImage resultImage() const;
    void reloadAccounts();
    void setAccounts(const QList<ai::Account>& accounts);

signals:
    void accountSetupRequested();

private:
    void updatePreview();
    void updateButtons();
    void fillImageModels();
    const ai::Account* selectedAccount() const;
    void saveSettings() const;
    void rebuildKnobs();

    QImage m_original;
    QImage m_thumb;
    QRect m_content; // Original im gesendeten Bild
    QList<QImage> m_variants;
    int m_current = -1;
    QList<ai::Account> m_accounts;
    QPointer<AiImageJob> m_job;

    QComboBox* m_style = nullptr;
    QComboBox* m_painter = nullptr;
    QLineEdit* m_wish = nullptr;
    QComboBox* m_account = nullptr;
    QComboBox* m_imageModel = nullptr;
    QComboBox* m_quality = nullptr;
    QPushButton* m_draw = nullptr;
    QPushButton* m_prev = nullptr;
    QPushButton* m_next = nullptr;
    QLabel* m_variantLabel = nullptr;
    QLabel* m_before = nullptr;
    QLabel* m_after = nullptr;
    QLabel* m_status = nullptr;
    QGroupBox* m_knobBox = nullptr;
    QFormLayout* m_knobForm = nullptr;
    QHash<QString, int> m_knobs; // Regler des aktuellen Stils
    int m_knobStyle = -1;
    QHash<int, QHash<QString, int>> m_knobMemory; // Stellungen je Stil in diesem Dialog
    QPushButton* m_apply = nullptr;
};

} // namespace vek
