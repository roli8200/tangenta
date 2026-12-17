#include "StartupTrace.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QMutex>
#include <QThread>

#include <atomic>
#include <vector>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace vek::startuptrace {

namespace {

struct Entry {
    QString phase;
    int depth = 0;
    qint64 start = 0;     // ns seit begin()
    qint64 duration = -1; // ns; -1 = Zeitpunkt
    bool background = false;
};

struct State {
    QMutex mutex;
    QElapsedTimer clock;
    QString file;
    std::vector<Entry> entries;
    double beforeMainMs = -1;
};

std::atomic<bool> g_active{false};
thread_local int t_depth = 0;

State& state()
{
    static State s;
    return s;
}

bool mainThread()
{
    return !QCoreApplication::instance() || QThread::currentThread() == QCoreApplication::instance()->thread();
}

// Zeit vom Anlegen des Prozesses bis main(): Laden der DLLs, statische Initialisierung
double processAgeMs()
{
#ifdef Q_OS_WIN
    FILETIME creation, exit, kernel, user, now;
    if (!GetProcessTimes(GetCurrentProcess(), &creation, &exit, &kernel, &user))
        return -1;
    GetSystemTimePreciseAsFileTime(&now);
    const auto value = [](const FILETIME& f) { return (qint64(f.dwHighDateTime) << 32) | f.dwLowDateTime; };
    return double(value(now) - value(creation)) / 1e4; // 100 ns → ms
#else
    return -1;
#endif
}

QString ms(qint64 ns) { return QString::number(double(ns) / 1e6, 'f', 1); }

} // namespace

void begin(const QString& file)
{
    State& s = state();
    QMutexLocker lock(&s.mutex);
    s.file = file;
    s.entries.clear();
    s.beforeMainMs = processAgeMs();
    s.clock.start();
    g_active = true;
}

bool active() { return g_active.load(std::memory_order_relaxed); }

double elapsedMs()
{
    if (!active())
        return 0;
    return double(state().clock.nsecsElapsed()) / 1e6;
}

void mark(const char* phase)
{
    if (!active())
        return;
    State& s = state();
    QMutexLocker lock(&s.mutex);
    s.entries.push_back({QString::fromUtf8(phase), mainThread() ? t_depth : 0, s.clock.nsecsElapsed(), -1, !mainThread()});
}

Scope::Scope(const char* phase)
{
    if (!active())
        return;
    State& s = state();
    QMutexLocker lock(&s.mutex);
    m_phase = phase;
    m_start = s.clock.nsecsElapsed();
    m_index = int(s.entries.size());
    s.entries.push_back({QString::fromUtf8(phase), mainThread() ? t_depth : 0, m_start, 0, !mainThread()});
    ++t_depth;
}

Scope::~Scope()
{
    if (m_index < 0)
        return;
    --t_depth;
    State& s = state();
    QMutexLocker lock(&s.mutex);
    if (m_index < int(s.entries.size()))
        s.entries[size_t(m_index)].duration = s.clock.nsecsElapsed() - m_start;
}

bool finish(const QString& summary)
{
    if (!active())
        return false;
    State& s = state();
    QMutexLocker lock(&s.mutex);
    g_active = false;
    QString text = QStringLiteral("TANGENTA %1 – Startmessung (--startup-trace)\n").arg(QCoreApplication::applicationVersion());
    if (s.beforeMainMs >= 0)
        text += QStringLiteral("Prozessstart bis main(): %1 ms (DLLs laden, statische Initialisierung)\n").arg(s.beforeMainMs, 0, 'f', 1);
    text += QStringLiteral("%1 %2  Phase\n").arg(QStringLiteral("Beginn ms"), 10).arg(QStringLiteral("Dauer ms"), 10);
    for (const Entry& e : s.entries) {
        const QString duration = e.duration < 0 ? QStringLiteral("·") : ms(e.duration);
        text += QStringLiteral("%1 %2  %3%4%5\n")
                    .arg(ms(e.start), 10)
                    .arg(duration, 10)
                    .arg(QString(e.depth * 2, QLatin1Char(' ')))
                    .arg(e.background ? QStringLiteral("[Hintergrund] ") : QString())
                    .arg(e.phase);
    }
    if (!summary.isEmpty())
        text += summary + QLatin1Char('\n');
    QFile out(s.file);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    return out.write(text.toUtf8()) >= 0;
}

} // namespace vek::startuptrace
