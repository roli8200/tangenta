#pragma once

#include <QDialog>
#include <QJsonObject>
#include <QList>
#include <QPair>
#include <QPointer>
#include <QString>
#include <QUrl>

#include <atomic>
#include <memory>
#include <optional>

class QButtonGroup;
class QCheckBox;
class QLabel;
class QLineEdit;
class QNetworkAccessManager;
class QNetworkReply;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QThread;
class QToolButton;

namespace vek {

// Hilfe › «Feedback senden …» (ROKA 18.12.2026): Rückmeldung direkt an tangenta.ch/feedback.php, mit
// Arbeitsnachweis nach ALTCHA statt Captcha; ohne Verbindung bleiben «Text kopieren» und «E-Mail öffnen».
namespace feedback {

// Adresse des Dienstes; VEK_FEEDBACK_URL ersetzt sie (Tests)
inline constexpr char DefaultUrl[] = "https://tangenta.ch/feedback.php";
inline constexpr char MailAddress[] = "info@intersoft-networks.ch";
inline constexpr int MaxMessage = 5000;
QUrl endpoint();
QUrl challengeUrl();
// Einfache Prüfung wie im Formular der Webseite (der Server prüft genauer)
bool validEmail(const QString& email);

enum class Kind { Bug, Wish, Praise, Question };
QString kindKey(Kind kind);  // bug, wish, praise, question (wie feedback.php)
QString kindName(Kind kind); // Fehler, Wunsch, Lob, Frage

// Mitgesendete Angaben zum System; lines() zeigt genau das, was gesendet wird
struct SystemInfo {
    QString version;
    QString build;
    QString os;
    QString language;
    QString perspective;
    static SystemInfo current(const QString& perspective);
    QList<QPair<QString, QString>> lines() const; // (Beschriftung, Wert)
    QJsonObject toJson() const;
    QString text() const; // «Version: 0.95» … je Zeile
};

// Aufgabe nach ALTCHA: SHA-256(salt + Zahl) == challenge, Zahl ≤ maxnumber, signiert mit HMAC-SHA256 (Server)
struct Challenge {
    QString algorithm;
    QString challenge;
    QString salt;
    QString signature;
    qint64 maxNumber = 0;
    static std::optional<Challenge> fromJson(const QByteArray& json);
};
// Sucht die Zahl (−1: keine gefunden oder abgebrochen); läuft im Arbeitsfaden
qint64 solve(const Challenge& c, const std::atomic_bool* cancel = nullptr);
// Lösung wie das ALTCHA-Widget: Base64 von {algorithm, challenge, number, salt, signature, took}
QByteArray solutionPayload(const Challenge& c, qint64 number, qint64 tookMs);

// Inhalt einer Rückmeldung
struct Message {
    Kind kind = Kind::Bug;
    QString text;
    QString email;
    std::optional<SystemInfo> system; // leer: nicht mitsenden
    QString subject() const;          // «TANGENTA-Feedback: Fehler (Programm)»
    QString plainText() const;        // für die Zwischenablage und die E-Mail
    QJsonObject toJson() const;       // ohne Lösung
    QUrl mailto() const;              // mailto:info@… mit Betreff und Text (Text gekürzt, wenn sehr lang)
    bool mailtoShortened() const;
};

// Ergebnis des Sendens
struct Result {
    bool ok = false;
    bool offline = false; // keine Verbindung zum Server
    int httpStatus = 0;
    QString code;         // Antwortcode des Servers (ok, rate_limited, …) oder network
    QString text() const; // Meldung für den Dialog
};

// Holt die Aufgabe, löst sie im Arbeitsfaden und sendet die Nachricht (Systemproxy)
class Sender : public QObject {
    Q_OBJECT
public:
    explicit Sender(QObject* parent = nullptr);
    ~Sender() override;
    void send(const Message& message);
    void cancel();
    bool busy() const { return m_busy; }

signals:
    void progress(const QString& text);
    void finished(const vek::feedback::Result& result);

private:
    void post(const Challenge& c, qint64 number, qint64 tookMs);
    void finish(const Result& result);
    Result resultOf(QNetworkReply* reply) const;

    QNetworkAccessManager* m_net = nullptr;
    QPointer<QNetworkReply> m_reply;
    QPointer<QThread> m_thread;
    std::shared_ptr<std::atomic_bool> m_cancel;
    Message m_message;
    bool m_busy = false;
};

} // namespace feedback

class FeedbackDialog : public QDialog {
    Q_OBJECT
public:
    FeedbackDialog(const feedback::SystemInfo& info, QWidget* parent = nullptr);

    feedback::Message message() const;
    feedback::Sender* sender() const { return m_sender; }
    // Für Tests und das Menü: Art vorwählen
    void setKind(feedback::Kind kind);

protected:
    void reject() override;

private:
    void updateState();
    void updateCount();
    void updatePlaceholder();
    void send();
    void showResult(const feedback::Result& result);
    void setSending(bool sending);

    feedback::SystemInfo m_info;
    feedback::Sender* m_sender = nullptr;
    QStackedWidget* m_pages = nullptr;
    QButtonGroup* m_kinds = nullptr;
    QPlainTextEdit* m_text = nullptr;
    QLabel* m_count = nullptr;
    QLineEdit* m_email = nullptr;
    QLabel* m_emailHint = nullptr;
    QCheckBox* m_system = nullptr;
    QToolButton* m_detailsToggle = nullptr;
    QLabel* m_details = nullptr;
    QProgressBar* m_progress = nullptr;
    QLabel* m_status = nullptr;
    QWidget* m_fallback = nullptr;
    QPushButton* m_copy = nullptr;
    QPushButton* m_mail = nullptr;
    QPushButton* m_send = nullptr;
    QPushButton* m_cancel = nullptr;
    QPushButton* m_close = nullptr;
    QLabel* m_doneText = nullptr;
};

} // namespace vek
