#include "Render3DQueue.h"

#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QMutexLocker>
#include <QThread>

namespace vek {

Render3DQueue& Render3DQueue::instance()
{
    static Render3DQueue queue;
    return queue;
}

Render3DQueue::Render3DQueue()
{
    // GPU-Zugänge im eigenen Faden schliessen, solange die Anwendung noch läuft
    if (auto* app = QCoreApplication::instance())
        connect(app, &QCoreApplication::aboutToQuit, this, [this] {
            {
                QMutexLocker lock(&m_mutex);
                m_stop = true;
                m_cancel = true;
                m_wake.wakeAll();
            }
            if (m_thread) {
                m_thread->wait();
                delete m_thread;
                m_thread = nullptr;
            }
        });
}

Render3DQueue::~Render3DQueue()
{
    {
        QMutexLocker lock(&m_mutex);
        m_stop = true;
        m_cancel = true;
        m_wake.wakeAll();
    }
    if (m_thread) {
        m_thread->wait();
        delete m_thread;
    }
}

void Render3DQueue::startWorker()
{
    // unter m_mutex
    if (m_thread || m_stop)
        return;
    m_thread = QThread::create([this] { workerLoop(); });
    m_thread->setObjectName(QStringLiteral("render3d"));
    m_thread->start(QThread::LowPriority);
}

void Render3DQueue::workerLoop()
{
    for (;;) {
        Job job;
        {
            QMutexLocker lock(&m_mutex);
            while (!m_stop && m_jobs.empty())
                m_wake.wait(&m_mutex);
            if (m_stop)
                break;
            auto best = m_jobs.begin();
            for (auto it = m_jobs.begin(); it != m_jobs.end(); ++it)
                if (it->priority < best->priority)
                    best = it;
            job = std::move(*best);
            m_jobs.erase(best);
            m_running = std::make_unique<Job>();
            m_running->slot = job.slot;
            m_running->key = job.key;
            m_running->priority = job.priority;
            m_running->syncResult = job.syncResult;
            m_cancel = false;
            m_preempted = false;
        }
        if (job.task) {
            job.task();
            QMutexLocker lock(&m_mutex);
            if (job.syncDone)
                *job.syncDone = true;
            if (job.asyncDone)
                job.asyncDone->store(true);
            m_running.reset();
            m_finished.wakeAll();
            continue;
        }
        d3::RenderRequest req = job.request;
        req.backend = m_backend.load();
        if (!job.syncResult) {
            req.cancel = &m_cancel;
            req.progress = [this, &job](const QImage& image, int done, int total) {
                {
                    QMutexLocker lock(&m_mutex);
                    Shot& s = m_shots[job.slot];
                    s.image = image;
                    s.area = job.request.area;
                    s.key = job.key;
                    s.done = done;
                    s.total = total;
                    s.finished = false;
                    s.error.clear();
                }
                QMetaObject::invokeMethod(this, [this, slot = job.slot] { emit updated(slot); }, Qt::QueuedConnection);
            };
        }
        const d3::RenderResult r = d3::render(req);
        bool notify = false;
        {
            QMutexLocker lock(&m_mutex);
            if (!r.cancelled && !r.image.isNull()) {
                m_lastBackend = d3::backendName(r.backend);
                if (!r.error.isEmpty())
                    m_lastBackend += QStringLiteral(" (") + r.error + QLatin1Char(')');
            }
            if (job.syncResult) {
                *job.syncResult = r;
                *job.syncDone = true;
            } else if (r.cancelled) {
                // Von einem synchronen Auftrag verdrängt: danach weiterrechnen
                if (m_preempted && !m_stop)
                    m_jobs.push_front(std::move(job));
            } else {
                Shot s;
                s.image = r.image;
                s.area = job.request.area;
                s.key = job.key;
                s.done = s.total = r.samples;
                s.current = true;
                s.finished = !r.image.isNull();
                s.backend = r.backend;
                s.milliseconds = r.milliseconds;
                s.error = r.error;
                // Kein Bild (kein Rechenweg): das vorige Bild behalten, Fehler merken
                if (r.image.isNull())
                    s.image = m_shots.value(job.slot).image;
                m_shots.insert(job.slot, s);
                notify = true;
            }
            m_running.reset();
            m_finished.wakeAll();
        }
        if (notify)
            QMetaObject::invokeMethod(this, [this, slot = job.slot] { emit updated(slot); }, Qt::QueuedConnection);
    }
    d3::releaseDevices();
}

Render3DQueue::Shot Render3DQueue::request(quint64 slot, const QByteArray& key, const std::function<d3::RenderRequest()>& make, int priority)
{
    Shot s;
    {
        QMutexLocker lock(&m_mutex);
        s = m_shots.value(slot);
        s.current = s.key == key;
        if (s.current && (s.finished || !s.error.isEmpty()))
            return s;
        if (m_running && !m_running->syncResult && m_running->slot == slot && m_running->key == key)
            return s;
        for (const Job& j : m_jobs)
            if (j.slot == slot && !j.syncResult && !j.task && j.key == key)
                return s;
    }
    // Auftrag ausserhalb der Sperre bauen (der Hintergrund kann Zeichnen brauchen)
    Job job;
    job.slot = slot;
    job.key = key;
    job.request = make();
    job.priority = priority;
    QMutexLocker lock(&m_mutex);
    if (m_stop)
        return s;
    for (auto it = m_jobs.begin(); it != m_jobs.end();) {
        if (it->slot == slot && !it->syncResult && !it->task)
            it = m_jobs.erase(it);
        else
            ++it;
    }
    if (m_running && !m_running->syncResult && m_running->slot == slot && m_running->key != key)
        m_cancel = true;
    m_jobs.push_back(std::move(job));
    startWorker();
    m_wake.wakeOne();
    return s;
}

Render3DQueue::Shot Render3DQueue::shot(quint64 slot) const
{
    QMutexLocker lock(&m_mutex);
    return m_shots.value(slot);
}

d3::RenderResult Render3DQueue::renderNow(d3::RenderRequest request)
{
    auto result = std::make_shared<d3::RenderResult>();
    auto done = std::make_shared<bool>(false);
    QMutexLocker lock(&m_mutex);
    if (m_stop) {
        lock.unlock();
        request.progress = nullptr;
        request.cancel = nullptr;
        request.backend = m_backend.load();
        return d3::render(request);
    }
    Job job;
    job.request = std::move(request);
    job.request.progress = nullptr;
    job.priority = -1;
    job.syncResult = result;
    job.syncDone = done;
    m_jobs.push_front(std::move(job));
    if (m_running && !m_running->syncResult) {
        m_preempted = true;
        m_cancel = true;
    }
    startWorker();
    m_wake.wakeOne();
    while (!*done)
        m_finished.wait(&m_mutex);
    return *result;
}

void Render3DQueue::runInWorker(const std::function<void()>& fn)
{
    auto done = std::make_shared<bool>(false);
    QMutexLocker lock(&m_mutex);
    if (m_stop) {
        lock.unlock();
        fn();
        return;
    }
    Job job;
    job.task = fn;
    job.priority = -2;
    job.syncDone = done;
    m_jobs.push_front(std::move(job));
    startWorker();
    m_wake.wakeOne();
    while (!*done)
        m_finished.wait(&m_mutex);
}

std::shared_ptr<std::atomic<bool>> Render3DQueue::post(const std::function<void()>& fn)
{
    auto done = std::make_shared<std::atomic<bool>>(false);
    QMutexLocker lock(&m_mutex);
    if (m_stop) {
        lock.unlock();
        fn();
        done->store(true);
        return done;
    }
    Job job;
    job.task = fn;
    job.priority = -1;
    job.asyncDone = done;
    m_jobs.push_back(std::move(job));
    // laufende Ansicht unterbrechen und danach neu rechnen (wie renderNow)
    if (m_running && !m_running->syncResult) {
        m_preempted = true;
        m_cancel = true;
    }
    startWorker();
    m_wake.wakeOne();
    return done;
}

void Render3DQueue::forget(quint64 slot)
{
    QMutexLocker lock(&m_mutex);
    m_shots.remove(slot);
    for (auto it = m_jobs.begin(); it != m_jobs.end();) {
        if (it->slot == slot && !it->syncResult && !it->task)
            it = m_jobs.erase(it);
        else
            ++it;
    }
    if (m_running && !m_running->syncResult && m_running->slot == slot)
        m_cancel = true;
}

void Render3DQueue::clear()
{
    QMutexLocker lock(&m_mutex);
    m_shots.clear();
    for (auto it = m_jobs.begin(); it != m_jobs.end();) {
        if (!it->syncResult && !it->task)
            it = m_jobs.erase(it);
        else
            ++it;
    }
    if (m_running && !m_running->syncResult)
        m_cancel = true;
}

void Render3DQueue::setBackend(d3::Backend b)
{
    if (m_backend.exchange(b) == b)
        return;
    // Bisherige Bilder bleiben stehen, werden aber mit dem neuen Weg neu gerechnet
    QMutexLocker lock(&m_mutex);
    for (Shot& s : m_shots)
        s.key.clear();
}

QStringList Render3DQueue::describeBackends()
{
    QStringList out;
    runInWorker([&out] {
        for (d3::Backend b : d3::candidateBackends()) {
            QString error;
            if (d3::backendAvailable(b, &error)) {
                const QString device = d3::backendDevice(b);
                out << (device.isEmpty() ? d3::backendName(b) : d3::backendName(b) + QStringLiteral(": ") + device);
            } else {
                out << d3::backendName(b) + QStringLiteral(": ") + error;
            }
        }
    });
    return out;
}

QString Render3DQueue::lastBackendText() const
{
    QMutexLocker lock(&m_mutex);
    return m_lastBackend;
}

bool Render3DQueue::idle() const
{
    QMutexLocker lock(&m_mutex);
    return m_jobs.empty() && !m_running;
}

bool Render3DQueue::waitIdle(int msecs)
{
    QDeadlineTimer deadline(msecs);
    QMutexLocker lock(&m_mutex);
    while (!m_jobs.empty() || m_running) {
        if (!m_finished.wait(&m_mutex, deadline))
            return false;
    }
    return true;
}

} // namespace vek
