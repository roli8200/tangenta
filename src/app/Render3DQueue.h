#pragma once

#include "Render3D.h"

#include <QByteArray>
#include <QHash>
#include <QImage>
#include <QMutex>
#include <QObject>
#include <QRectF>
#include <QWaitCondition>

#include <atomic>
#include <functional>
#include <list>
#include <memory>

class QThread;

namespace vek {

// Rechnet 3D-Objekte im Hintergrund, in einem eigenen Faden (dort liegen die GPU-Zugänge, siehe
// d3::render). Jede Ansicht hat einen Platz (slot, z. B. die Objekt-Id auf der Arbeitsfläche oder
// ein Vorschaubild der Materialbibliothek). Ein neuer Auftrag für denselben Platz ersetzt den
// wartenden bzw. bricht den laufenden ab; Zwischenstände (fortschreitend feiner) werden gemeldet.
class Render3DQueue final : public QObject {
    Q_OBJECT

public:
    static Render3DQueue& instance();
    ~Render3DQueue() override;

    struct Shot {
        QImage image;          // leer = noch nichts gerechnet
        QRectF area;           // Ausschnitt der Szenenebene, den das Bild zeigt
        QByteArray key;        // Auftrag, zu dem das Bild gehört
        int done = 0;          // Abtastwerte
        int total = 0;
        bool current = false;  // gehört zum verlangten Auftrag (sonst ein älteres Bild)
        bool finished = false; // alle Abtastwerte gerechnet
        d3::Backend backend = d3::Backend::Cpu;
        double milliseconds = 0.0;
        QString error;
    };

    // Letztes Bild des Platzes; ist es nicht das zum Schlüssel, wird der Auftrag (make) angestellt.
    // Kleinere Priorität kommt zuerst (Arbeitsfläche 0, Vorschaubilder 10).
    Shot request(quint64 slot, const QByteArray& key, const std::function<d3::RenderRequest()>& make, int priority = 0);
    // Letztes Bild ohne neuen Auftrag
    Shot shot(quint64 slot) const;
    // Synchron rechnen (Ausgabe): im Hintergrundfaden vor allen anderen, laufende Aufträge werden
    // unterbrochen und danach neu gerechnet
    d3::RenderResult renderNow(d3::RenderRequest request);
    // Beliebige Arbeit im Hintergrundfaden ausführen und warten (Geräteabfrage)
    void runInWorker(const std::function<void()>& fn);
    // Arbeit im Hintergrundfaden vor allen Ansichtsaufträgen anstellen, ohne zu warten (Druck und Export in hoher
    // Auflösung, während ein Fenster den Fortschritt zeigt); das Ergebnis wird true, sobald sie fertig ist
    std::shared_ptr<std::atomic<bool>> post(const std::function<void()>& fn);
    void forget(quint64 slot);
    void clear();

    // Rechenweg aller Aufträge (Optionen > Global > 3D)
    void setBackend(d3::Backend b);
    d3::Backend backend() const { return m_backend.load(); }
    // Wege dieses Rechners mit Grafikkarte, z. B. "CUDA: Quadro P620"; nicht verfügbare mit Grund
    QStringList describeBackends();
    // Zuletzt benutzter Weg samt Hinweis bei Rückfall
    QString lastBackendText() const;
    // Warten, bis nichts mehr ansteht (Tests)
    bool waitIdle(int msecs);
    bool idle() const;

signals:
    void updated(quint64 slot);

private:
    Render3DQueue();
    struct Job {
        quint64 slot = 0;
        QByteArray key;
        d3::RenderRequest request;
        int priority = 0;
        std::function<void()> task;                  // statt eines Bildes: Arbeit im Faden
        std::shared_ptr<d3::RenderResult> syncResult; // synchroner Auftrag
        std::shared_ptr<bool> syncDone;
        std::shared_ptr<std::atomic<bool>> asyncDone; // post()
    };
    void workerLoop();
    void startWorker();

    mutable QMutex m_mutex;
    QWaitCondition m_wake;
    QWaitCondition m_finished;
    std::list<Job> m_jobs;
    std::unique_ptr<Job> m_running;
    std::atomic<bool> m_cancel{false};
    bool m_preempted = false;
    bool m_stop = false;
    QHash<quint64, Shot> m_shots;
    std::atomic<d3::Backend> m_backend{d3::Backend::Auto};
    QString m_lastBackend;
    QThread* m_thread = nullptr;
};

} // namespace vek
