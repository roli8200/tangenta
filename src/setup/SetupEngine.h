#pragma once

#include "SetupPlan.h"

#include <QJsonObject>
#include <QObject>
#include <QPair>
#include <QPointer>
#include <QStringList>

class QLocalServer;
class QLocalSocket;
class QTimer;

namespace vek::setup {

// Auftrag der Oberfläche an den erhöhten Teil (über die benannte Pipe, nie über eine Datei)
struct Job {
    Action action = Action::Install;
    QList<QPair<QString, QString>> properties; // MSI-Eigenschaften
    QStringList models;       // abzulegende Modelle (laden bzw. aus dem Paket)
    QStringList removeModels; // beim Ändern abgewählte
    QString folder;           // Zielordner (Modelle, «Apps»)
    QString productCode;      // installierte Fassung (Reparieren, Entfernen)
    QString legacyBundleKey;  // altes Burn-Setup ablösen
    qint64 msiBytes = 0;      // Gewichte für den Fortschritt
    qint64 modelBytes = 0;
    qint64 totalBytes = 0;    // installierter Umfang (Grösse in «Apps»)
    bool keepSetup = true;    // Setup-Kopie im Zwischenspeicher behalten bzw. ablegen
    QString setupUrl;         // Herkunft des Setups für «Ändern» ohne Kopie (leer = Release)
    bool removeDirectMl = false; // beim Ändern/Aktualisieren abgewählt: vorhandene DirectML.dll entfernen
    bool directMl = false;    // DirectML.dll von nuget.org in den Zielordner laden (SetupWorker::placeDirectMl)

    static Job fromPlan(const SetupPlan& plan);
    QJsonObject toJson() const;
    static Job fromJson(const QJsonObject& o);
};

struct Result {
    int code = 0;          // Windows-Installer-Code: 0, 3010 (Neustart), 1602 (abgebrochen), …
    bool reboot = false;
    bool cancelled = false;
    QString message;       // Einzelheiten bei Fehlern
    QString log;           // Protokolldatei
    QStringList missingModels; // nicht geladen (online)
    bool ok() const { return code == 0 || code == 3010; }
};

// Nachrichten zwischen Oberfläche und erhöhtem Teil: eine JSON-Zeile je Nachricht
//   {"t":"p","v":0.42}                                   Fortschritt 0…1
//   {"t":"s","k":"install|font|remove|download|model|prepare|finish|cancelling","d":"…","a":12,"b":34}
//   {"t":"done","code":0,"reboot":false,"message":"…","log":"…","missing":[…]}
//   {"t":"cancel"}                                       Oberfläche → erhöhter Teil
//   {"t":"job",…}                                        Oberfläche → erhöhter Teil, erste Nachricht
QByteArray message(const QJsonObject& o);

class Engine : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    virtual void start(const Job& job) = 0;
    virtual void cancel() = 0;

signals:
    void progress(double fraction);
    void status(const QString& kind, const QString& detail, qint64 done, qint64 total);
    void finished(const vek::setup::Result& result);
};

// Probelauf (--dry-run): spielt die Installation mit den Namen aus dem Manifest nach, ändert nichts
class DryRunEngine : public Engine {
    Q_OBJECT
public:
    DryRunEngine(const Manifest& manifest, int durationMs, QObject* parent = nullptr);
    void start(const Job& job) override;
    void cancel() override;
    // Zum Anhalten in Tests/Bildschirmfotos: bei diesem Anteil stehen bleiben (negativ = nie)
    void setPauseAt(double fraction) { m_pauseAt = fraction; }
    // Ausgang erzwingen (Tests): 0 = Erfolg, sonst Fehlercode
    void setOutcome(int code) { m_outcome = code; }

private:
    struct Step {
        QString kind, detail;
        double weight = 1;
        qint64 bytes = 0;
    };
    void tick();
    Manifest m_manifest;
    int m_duration = 6000;
    QList<Step> m_steps;
    double m_total = 0;
    double m_done = 0;
    int m_index = 0;
    double m_inStep = 0;
    bool m_cancelling = false;
    double m_pauseAt = -1;
    int m_outcome = 0;
    QTimer* m_timer = nullptr;
};

// Echt: startet das Setup-Paket mit «runas» (UAC), reicht den Auftrag über eine benannte Pipe an den erhöhten
// Teil und meldet dessen Fortschritt
class ElevatedEngine : public Engine {
    Q_OBJECT
public:
    ElevatedEngine(const QString& package, QObject* parent = nullptr);
    void start(const Job& job) override;
    void cancel() override;

private:
    void readLines();
    void processExited(int code);
    QString m_package;
    QLocalServer* m_server = nullptr;
    QPointer<QLocalSocket> m_socket;
    QByteArray m_buffer;
    QJsonObject m_job;
    void* m_process = nullptr; // HANDLE
    QTimer* m_watch = nullptr;
    bool m_done = false;
    bool m_cancelRequested = false;
};

} // namespace vek::setup
