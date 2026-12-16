#pragma once

#include "Ai.h"
#include "AiGenerate.h"
#include "AiImageJob.h"

#include <QDialog>
#include <QImage>
#include <QPointer>

class QButtonGroup;
class QCheckBox;
class QComboBox;
class QFormLayout;
class QFrame;
class QLabel;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QStackedWidget;
class QToolButton;

namespace vek {

// Dialog «Bild mit KI erzeugen» (ROKA 16.12.2026, aigen::run): links Beschreibung, Stil als Chips, Seitenverhältnis
// (vom gewählten Rahmen, Bild oder der Seite), 2 bis 4 Varianten, KI-Zugang mit dem Hinweis, wohin die Beschreibung geht
// und wer abrechnet; rechts die Varianten zum Auswählen. Unten «Einfügen» bzw. «In den Rahmen setzen» oder «Bild ersetzen»
// und «Als neues Bild einfügen». Auf Papierformaten das Angebot, danach die Auflösung für den Druck zu erhöhen.
// Beide Perspektiven nutzen denselben Dialog.
class AiGenerateDialog : public QDialog {
    Q_OBJECT

public:
    // target: Ziel im Dokument; pageSize/pageName: aktuelle Seite; print: Papierformat (Angebot «Auflösung erhöhen»)
    AiGenerateDialog(const aigen::Target& target, const QSizeF& pageSize, const QString& pageName, bool print,
                     QWidget* parent = nullptr);
    ~AiGenerateDialog() override;

    // --- Eingaben ----------------------------------------------------------------------------------------------------
    QString description() const;
    void setDescription(const QString& text);
    QString styleKey() const;
    void setStyle(const QString& key);
    QString ratioKey() const;
    void setRatio(const QString& key);
    double ratio() const;
    int count() const; // 2 bis 4
    void setCount(int count);
    // Haken «Danach die Auflösung für den Druck erhöhen» (nur auf Papierformaten)
    bool upscaleAfter() const;
    // Auftrag an das Bildmodell mit den aktuellen Eingaben
    QString currentPrompt() const;
    // Erwartete Auflösung in dpi der gewählten Platzierung (für den Hinweis beim Haken)
    double expectedDpi() const;

    // --- Anfrage -----------------------------------------------------------------------------------------------------
    // Knopf «Bilder erzeugen» bzw. «Weitere Varianten erzeugen»
    void generate();
    bool busy() const { return m_job && m_job->running(); }
    // Was generate() schicken würde (für Tests)
    AiImageJob::Request request() const;
    // Bilder der KI als neue Varianten, auf das Seitenverhältnis zugeschnitten (auch für Tests)
    void addResults(const QList<QImage>& images, const QString& provider = QString(), const QString& model = QString());
    int variantCount() const { return int(m_variants.size()); }
    int currentVariant() const { return m_current; }
    void selectVariant(int index);
    // Gewählte Variante (leer = keine) und wie sie ins Dokument kommt (nach «Einfügen», «In den Rahmen setzen» …)
    QImage resultImage() const;
    aigen::Placement placement() const { return m_placement; }
    // Variante im Seitenverhältnis der Seite und als neues Bild: so gross wie die Seite
    bool resultFillsPage() const;
    QString resultProvider() const;
    QString resultModel() const;

    // --- Zugänge -----------------------------------------------------------------------------------------------------
    void reloadAccounts();
    void setAccounts(const QList<ai::Account>& accounts);

    // --- Für Tests ---------------------------------------------------------------------------------------------------
    QPlainTextEdit* descriptionField() const { return m_description; }
    QList<QToolButton*> styleChips() const { return m_styleChips; }
    QList<QToolButton*> countChips() const { return m_countChips; }
    QComboBox* ratioBox() const { return m_ratio; }
    QPushButton* generateButton() const { return m_generate; }
    QListWidget* variantList() const { return m_list; }
    // «Einfügen» bzw. «Als neues Bild einfügen»; placeButton: «In den Rahmen setzen» / «Bild ersetzen» (sonst nullptr)
    QPushButton* insertButton() const { return m_insert; }
    QPushButton* placeButton() const { return m_place; }
    QFrame* accessHint() const { return m_hint; }
    QLabel* notice() const { return m_notice; }
    QLabel* statusLabel() const { return m_status; }
    QCheckBox* upscaleBox() const { return m_upscale; }

signals:
    // «KI einrichten …»: Hauptfenster öffnet Optionen › Global › KI
    void accountSetupRequested();

protected:
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    struct Variant {
        QImage image;
        QString ratioKey;
        QString provider;
        QString model;
    };
    void updateButtons();
    void updateNotice();
    void updatePlaceholder();
    void layoutVariants();
    void fillImageModels();
    void saveSettings() const;
    const ai::Account* selectedAccount() const;
    void finish(aigen::Placement placement);

    aigen::Target m_target;
    QSizeF m_page;
    bool m_print = false;
    QList<aigen::Ratio> m_ratios;
    QList<ai::Account> m_accounts;
    QList<Variant> m_variants;
    int m_current = -1;
    aigen::Placement m_placement = aigen::Placement::Insert;
    QPointer<AiImageJob> m_job;
    QString m_jobRatioKey;
    double m_jobRatio = 1.0;
    QString m_jobProvider;

    QPlainTextEdit* m_description = nullptr;
    QList<QToolButton*> m_styleChips;
    QButtonGroup* m_styleGroup = nullptr;
    QComboBox* m_ratio = nullptr;
    QList<QToolButton*> m_countChips;
    QButtonGroup* m_countGroup = nullptr;
    QFormLayout* m_form = nullptr;
    QWidget* m_accountRow = nullptr;
    QComboBox* m_account = nullptr;
    QComboBox* m_imageModel = nullptr;
    QComboBox* m_quality = nullptr;
    QFrame* m_noticeBox = nullptr;
    QLabel* m_notice = nullptr;
    QFrame* m_hint = nullptr;
    QPushButton* m_generate = nullptr;
    QCheckBox* m_upscale = nullptr;
    QLabel* m_dpiNote = nullptr;
    QStackedWidget* m_stack = nullptr;
    QLabel* m_placeholder = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_status = nullptr;
    QPushButton* m_insert = nullptr;
    QPushButton* m_place = nullptr;
};

} // namespace vek
