#include "Busy.h"

#include <QCoreApplication>
#include <QThread>

#include <algorithm>

namespace vek::busy {

namespace {

Handler& handler()
{
    static Handler h;
    return h;
}

int& depth(Kind kind)
{
    static int d[2] = {0, 0};
    return d[kind == Kind::Background ? 1 : 0];
}

// Nur im Hauptfaden anzeigen (Hintergrundfäden melden nichts)
bool onMainThread()
{
    const QCoreApplication* app = QCoreApplication::instance();
    return app && QThread::currentThread() == app->thread();
}

} // namespace

void setHandler(Handler h)
{
    handler() = std::move(h);
}

Scope::Scope(const QString& what, Kind kind) : m_kind(kind)
{
    if (!onMainThread())
        return;
    m_counted = true;
    m_outer = depth(kind)++ == 0;
    if (m_outer && handler().begin)
        handler().begin(what, kind);
}

Scope::~Scope()
{
    if (!m_counted)
        return;
    if (--depth(m_kind) == 0 && m_outer && handler().end)
        handler().end(m_kind);
}

void Scope::step(int done, int total)
{
    if (m_outer && m_kind == Kind::Blocking)
        busy::step(done, total);
}

void step(int done, int total)
{
    if (onMainThread() && depth(Kind::Blocking) > 0 && handler().step)
        handler().step(done, total);
}

namespace {
thread_local std::atomic<int>* t_progress = nullptr;
}

ThreadProgress::ThreadProgress(std::shared_ptr<std::atomic<int>> permille) : m_target(std::move(permille))
{
    m_previous = t_progress;
    t_progress = m_target.get();
}

ThreadProgress::~ThreadProgress()
{
    t_progress = m_previous;
}

void report(double fraction)
{
    if (t_progress)
        t_progress->store(std::clamp(int(fraction * 1000.0), 0, 1000));
}

} // namespace vek::busy
