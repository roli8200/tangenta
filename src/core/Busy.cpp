#include "Busy.h"

#include <QCoreApplication>
#include <QThread>

namespace vek::busy {

namespace {

Handler& handler()
{
    static Handler h;
    return h;
}

int& depth()
{
    static int d = 0;
    return d;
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

Scope::Scope(const QString& what)
{
    if (!onMainThread())
        return;
    m_outer = depth()++ == 0;
    if (m_outer && handler().begin)
        handler().begin(what);
}

Scope::~Scope()
{
    if (!onMainThread())
        return;
    if (--depth() == 0 && m_outer && handler().end)
        handler().end();
}

void Scope::step(int done, int total)
{
    if (m_outer)
        busy::step(done, total);
}

void step(int done, int total)
{
    if (onMainThread() && depth() > 0 && handler().step)
        handler().step(done, total);
}

} // namespace vek::busy
