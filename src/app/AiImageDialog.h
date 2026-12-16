#pragma once

#include "Ai.h"
#include "ImageAdjust.h"
#include "ImageDialogs.h"

#include <QDialog>
#include <QElapsedTimer>
#include <QPointer>

#include <functional>

class QCheckBox;
class QPlainTextEdit;
class QProgressBar;
class QTimer;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QNetworkAccessManager;
class QNetworkReply;
class QFormLayout;
class QSlider;

namespace vek {

// Bild mit KI optimieren, zwei Verfahren:
// - KI bearbeitet das Bild (Vorgabe): Ein Bildmodell (OpenAI gpt-image, Google Gemini) bearbeitet
//   eine Kopie nach Aufgaben, Stil und Wunsch. Übernommen werden entweder nur Farbe und Licht
//   (colortransfer: das Original bleibt in voller Auflösung, Farbtiefe und Schärfe) oder das
//   KI-Bild selbst (für Schärfen, Entrauschen, Restaurieren, Kolorieren; Details können sich ändern).
//   Jede Anfrage gibt eine weitere Variante; Stärke mischt zwischen Original und KI.
// - KI schlägt Reglerwerte vor: Die KI sieht eine verkleinerte Kopie samt Tonwertstatistik und
//   schlägt Werte für den Bildanpassungseditor vor. TANGENTA rechnet selbst auf dem Original.
// Die Regler dienen in beiden Verfahren der Feinabstimmung.
//
// Freistellen steht seit 27.11. im Freistellungs-Assistenten («Mit KI freistellen», SubjectFinder).
namespace aiopt {

enum class Goal { Natural, Vivid, Warm, Cool, Bright, Moody, Print };

struct Settings {
    Goal goal = Goal::Natural;
    bool color = true;      // Farbstich (Temperatur, Tönung)
    bool tone = true;       // Belichtung (Helligkeit, Kontrast, Glanzlichter, Schatten, Mitteltöne)
    bool saturation = true; // Sättigung
    QString wish;           // freier Wunsch, z.B. "Himmel etwas blauer"
};

struct Suggestion {
    bool ok = false;
    adjust::Basic basic;
    bool stretch = false; // vorher Tonwerte strecken (wie Automatische Anpassung)
    QString comment;
    QString error;
};

// Anweisung an die KI (Antwort als JSON) und die Frage zum Bild
QString systemPrompt();
QString question(const Settings& settings, const QImage& image, const QString& language);
// Kurze Tonwertstatistik (Perzentile je Kanal, Sättigung), damit die KI nicht nur schätzt
QString statistics(const QImage& image);
// Antwort der KI lesen: JSON (auch in Text oder Codeblock eingebettet), Werte auf -100..100,
// gesperrte Bereiche (settings) bleiben 0
Suggestion parse(const QString& reply, const Settings& settings);
// Vorschlag mit Stärke (Prozent) skalieren
adjust::Basic scaled(const adjust::Basic& basic, int percent);
// --- KI bearbeitet das Bild ---
enum Task {
    CastTask = 1,        // Farbstich, Weissabgleich
    ExposureTask = 2,    // Belichtung und Kontrast
    ColorsTask = 4,      // natürliche, kräftige Farben
    SkyTask = 8,         // Himmel
    SharpenTask = 16,    // schärfen
    DenoiseTask = 32,    // entrauschen
    SkinTask = 64,       // Haut glätten
    RestoreTask = 128,   // altes Foto restaurieren
    ColorizeTask = 256,  // Schwarzweiss kolorieren
};
struct TaskInfo {
    int flag;
    QString label;
    const char* prompt;
    bool changesContent; // nur mit dem KI-Bild selbst übertragbar
};
QList<TaskInfo> tasks();
bool changesContent(int tasks);

struct EditSettings {
    Goal goal = Goal::Natural;
    int tasks = CastTask | ExposureTask | ColorsTask;
    QString wish;
};
// Auftrag an das Bildmodell (englisch)
QString editPrompt(const EditSettings& settings);
// Bildmodelle je Zugangsart (erstes = Vorgabe); leer = Art kann keine Bilder bearbeiten
QStringList imageModels(const QString& kind);
// Google Gemini (generateContent): Anfrage, Antwort (Bild; sonst Text der KI in *text), Adresse
QByteArray geminiRequest(const QString& prompt, const QByteArray& png);
QImage geminiImage(const QByteArray& body, QString* text = nullptr);
QString geminiEndpoint(const QString& baseUrl, const QString& model);

// OpenAI-Bildformate: das nächstgelegene Seitenverhältnis, Bild darauf mit Rand aufgefüllt, und
// zurück (Rand weg, Originalgrösse)
QSize cloudSize(const QSize& image);
QImage padForCloud(const QImage& image, QRect* content);
QImage unpadFromCloud(const QImage& result, const QRect& content, const QSize& original);
// Server-Sent Events: fertige Ereignisse («data: {…}» bis Leerzeile) aus dem Puffer nehmen und als JSON liefern;
// ein angefangenes Ereignis bleibt im Puffer
QList<QJsonObject> takeSseEvents(QByteArray& buffer);
// Grobe Schätzung der Text-Tokens (rund 4 Zeichen je Token)
int estimateTokens(const QString& text);

} // namespace aiopt

// Fortschrittsfenster, solange die KI arbeitet (ROKA 27.11.): laufender Balken (beim Hochladen mit Prozent),
// verstrichene Zeit, die Ausgaben der KI und die verbrauchten Tokens; «Abbrechen» bricht die Anfrage ab.
// Bei Erfolg schliesst es sich, bei einem Fehler bleibt es mit der Meldung offen.
// Gestaltung (ROKA 28.11.): Kopf mit Titel und Anbieter, drei Schritte (Senden, KI arbeitet, Übernehmen),
// breiter Balken mit Prozent (während die KI arbeitet geschätzt, mit Zwischenbildern genauer), Vorschau des
// entstehenden Bildes, Tokens (vorher geschätzt, nachher wie gemeldet).
class AiStepIndicator;

class AiProgressWindow : public QDialog {
    Q_OBJECT

public:
    AiProgressWindow(const QString& title, QWidget* parent);
    void log(const QString& line);
    // Text der KI, Stück für Stück (gestreamt)
    void appendText(const QString& piece);
    void setUpload(qint64 sent, qint64 total);
    void setWaiting(const QString& what);
    // Schritt mit bekanntem Fortschritt (z.B. TANGENTA rechnet nach der KI weiter): Balken mit Prozent
    void setStep(const QString& what, int percent);
    void setTokens(int in, int out);
    // Vor der Antwort: geschätzte Text-Tokens des Auftrags; die Bild-Tokens meldet der Anbieter erst am Schluss
    void setTokenEstimate(int textTokens, const QString& provider);
    // Zwischenbild der KI (OpenAI liefert es schrittweise): Vorschau und genauerer Fortschritt
    void setPartialImage(const QImage& image, int index, int total);
    // Typische Dauer der KI-Arbeit in Sekunden (für den geschätzten Fortschritt)
    void setExpectedSeconds(int seconds);
    // Unterzeile im Kopf (Anbieter, Modell)
    void setDetail(const QString& detail);
    // Namen der drei Schritte (Vorgabe: Senden, KI arbeitet, Übernehmen)
    void setStageNames(const QStringList& names);
    int stage() const { return m_stage; }
    int percent() const;
    QString tokensText() const;
    void finish(bool ok, const QString& message = {});
    std::function<void()> onCancel;
    QString logText() const;

private:
    void setStage(int stage);
    void updateBar();
    void scrollLogToEnd();

    QLabel* m_title = nullptr;
    QLabel* m_detail = nullptr;
    AiStepIndicator* m_steps = nullptr;
    QLabel* m_what = nullptr;
    QProgressBar* m_bar = nullptr;
    QLabel* m_percent = nullptr;
    QLabel* m_time = nullptr;
    QLabel* m_preview = nullptr;
    QPlainTextEdit* m_log = nullptr;
    QLabel* m_tokens = nullptr;
    QPushButton* m_button = nullptr;
    QTimer* m_clock = nullptr;
    QElapsedTimer m_elapsed;
    QElapsedTimer m_stageClock;
    int m_stage = 0;
    double m_upload = 0.0;   // Anteil hochgeladen
    double m_partial = 0.0;  // Anteil aus Zwischenbildern
    int m_stepPercent = 0;   // Schritt 3 (TANGENTA rechnet)
    int m_expected = 60;
    bool m_estimated = false; // Prozent geschätzt (Zeit), nicht gemessen
    int m_in = -1, m_out = -1;
    int m_estimate = -1;
    QString m_provider;
    bool m_finished = false;
    bool m_midLine = false;
};

class AiImageDialog : public ImagePreviewDialog {
    Q_OBJECT

public:
    enum class Method { Edit, Values };
    enum class Apply { Transfer, Replace };

    explicit AiImageDialog(const QImage& image, QWidget* parent = nullptr);
    ~AiImageDialog() override;

    Method method() const;
    void setMethod(Method method);
    Apply applyMode() const;
    void setApplyMode(Apply apply);
    aiopt::EditSettings editSettings() const;
    // Ziel (Natürlich, Lebendig, Warm …), z.B. aus der einfachen Seite in «Einfach»
    void setGoal(aiopt::Goal goal);
    // KI bearbeitet das Bild (Knopf); jedes Ergebnis wird eine weitere Variante
    void editImage();
    // Ergebnis der KI als neue Variante (auch für Tests)
    void addEditedImage(const QImage& edited, const QString& note = {});
    int variantCount() const { return int(m_edits.size()); }

    aiopt::Settings settings() const;
    adjust::Basic basic() const;
    void setSuggestion(const aiopt::Suggestion& suggestion);
    // KI fragen (Knopf); läuft im Hintergrund, Ergebnis landet in den Reglern
    void ask();
    bool asking() const;
    // Zugänge neu einlesen (nach Optionen > Global > KI)
    void reloadAccounts();
    // Fortschrittsfenster der laufenden Anfrage (sonst nullptr)
    AiProgressWindow* progressWindow() const { return m_progress; }

signals:
    // Knopf „Einrichten …“: Hauptfenster öffnet Optionen > Global > KI
    void accountSetupRequested();

protected:
    QImage process(const QImage& image) const override;

private:
    void setBusy(bool busy, const QString& status = {});
    void saveSettings() const;
    void updateMode();
    void fillImageModels();
    const ai::Account* selectedAccount() const;
    void requestOpenAiEdit(const ai::Account& account, const QString& prompt, bool retry = false);
    void requestGeminiEdit(const ai::Account& account, const QString& prompt);
    void editFailed(const QString& message);
    QImage editedBase(const QImage& image) const;
    QList<ai::Account> m_accounts;
    QComboBox* m_method = nullptr;
    QComboBox* m_imageModel = nullptr;
    QComboBox* m_quality = nullptr;
    QWidget* m_taskBox = nullptr;
    QList<QCheckBox*> m_tasks;
    QWidget* m_allowedBox = nullptr;
    QComboBox* m_apply = nullptr;
    QComboBox* m_variant = nullptr;
    QSlider* m_local = nullptr;
    QList<QImage> m_edits;
    QPointer<QNetworkReply> m_editReply;
    QPointer<AiProgressWindow> m_progress;
    AiProgressWindow* openProgress(const QString& title);
    void watchReply(QNetworkReply* reply);
    mutable QList<std::pair<QString, QImage>> m_baseCache;
    QFormLayout* m_form = nullptr;
    QFormLayout* m_values = nullptr;
    QComboBox* m_account = nullptr;
    QComboBox* m_goal = nullptr;
    QCheckBox* m_color = nullptr;
    QCheckBox* m_tone = nullptr;
    QCheckBox* m_saturation = nullptr;
    QLineEdit* m_wish = nullptr;
    QPushButton* m_ask = nullptr;
    QLabel* m_status = nullptr;
    QSlider* m_strength = nullptr;
    QCheckBox* m_stretch = nullptr;
    QList<QSlider*> m_sliders;
    QPointer<ai::Provider> m_provider;

    QNetworkAccessManager* m_net = nullptr;
    bool m_openAiNoStream = false; // der Anbieter kann keine Zwischenbilder (dann wie früher am Stück)
};

} // namespace vek
