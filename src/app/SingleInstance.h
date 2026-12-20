#pragma once

#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QTimer>

#include <functional>
#include <memory>

class QLocalServer;
class QLockFile;
class QLocalSocket;

namespace vek {

// Nur ein laufendes TANGENTA je Benutzer und Programm (ROKA 20.12.2026): ein Doppelklick auf eine .vek-Datei öffnet sie
// im schon laufenden Programm und holt dessen Fenster nach vorne. Der Ablauf:
//  - Der erste Start hört auf einem lokalen Socket (QLocalServer) und puffert Anfragen, bis setReady() gerufen wird.
//  - Spätere Starts verbinden sich, bekommen die Prozessnummer der laufenden Instanz zurück (für AllowSetForegroundWindow),
//    schicken ihre Dateien und beenden sich.
//  - Antwortet niemand rechtzeitig (hängende Instanz), startet das Programm normal.
class SingleInstance : public QObject
{
    Q_OBJECT
public:
    enum class Role {
        Primary,    // wir sind die Instanz und hören
        Forwarded,  // die Dateien sind bei der laufenden Instanz, dieser Prozess soll sich beenden
        Standalone, // keine Absprache möglich (hängende Instanz, Socket nicht anlegbar): normal starten
    };
    enum class ForwardResult { Forwarded, NoInstance, NoAnswer };

    explicit SingleInstance(const QString& serverName, QObject* parent = nullptr);
    ~SingleInstance() override;

    // Name je Benutzer und Programmpfad (kanonisch, ohne Gross-/Kleinschreibung)
    static QString defaultServerName();
    static QString serverNameFor(const QString& exePath, const QString& user);

    // Startargumente (ohne Programmname) → Dateien/Links; false, wenn nicht weitergeleitet werden darf
    // (--mcp, --startup-trace, --fonts-dialog, --new-instance, unbekannte Optionen)
    static bool parseArguments(const QStringList& args, const QString& workDir, QStringList* files);

    // Erster Start oder weiterleiten. files bereits aufgelöst (parseArguments).
    Role start(const QStringList& files, int timeoutMs = 2000);
    // Nur der Clientteil (blockiert höchstens ca. timeoutMs je Schritt)
    ForwardResult forward(const QStringList& files, int timeoutMs = 2000) const;

    // Anfragen werden ausgeliefert (Signal requested), sobald das Fenster bereit ist
    void setReady(bool ready = true);
    // Solange das zutrifft (z. B. offener Modaldialog), warten Anfragen
    void setBusyCheck(std::function<bool()> busy) { m_busy = std::move(busy); }
    bool listening() const;
    int pendingCount() const { return int(m_queue.size()); }

signals:
    // Leere Liste: nur das Fenster nach vorne holen
    void requested(const QStringList& files);
    // Es wartet etwas, weil busy (z. B. Dialog offen): Fenster/Dialog auf sich aufmerksam machen lassen
    void waiting();

private:
    void onConnection();
    void flush();

    QString m_name;
    QLocalServer* m_server = nullptr;
    std::unique_ptr<QLockFile> m_lock; // gehalten, solange wir die Instanz sind
    QList<QStringList> m_queue;
    bool m_ready = false;
    bool m_delivering = false;
    bool m_waitingAnnounced = false;
    std::function<bool()> m_busy;
    QTimer m_retry;
};

} // namespace vek
