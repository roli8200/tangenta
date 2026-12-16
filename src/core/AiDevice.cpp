#include "AiDevice.h"

#include <QCoreApplication>
#include <QMutex>
#include <QMutexLocker>
#include <QSet>
#include <QSettings>
#include <QtDebug>

#include <cmath>

namespace vek::aidevice {

namespace {

QMutex& stateMutex()
{
    static QMutex m;
    return m;
}

struct State {
    QString preference; // leer = noch nie gesetzt (Programmstart)
    int generation = 0;
    std::function<void(const QString&)> notice;
    QSet<QString> failed; // Rückfälle dieses Programmlaufs (gelten auch, wenn QSettings nicht schreiben kann)
};

State& state()
{
    static State s;
    return s;
}

// Rechenweg als feste Kennung (Einstellungen, Gedächtnis), nicht übersetzt
QString providerId(Provider p)
{
    switch (p) {
    case Provider::DirectML: return QStringLiteral("dml");
    case Provider::WebGpu: return QStringLiteral("webgpu");
    case Provider::Cuda: return QStringLiteral("cuda");
    case Provider::Cpu: break;
    }
    return QStringLiteral("cpu");
}

QString failureKey(const QString& model, const QString& attempt)
{
    QString a = attempt;
    a.replace(QLatin1Char('/'), QLatin1Char('_'));
    return QStringLiteral("ai/gpuFailed/") + model + QLatin1Char('@') + a;
}

} // namespace

QString providerName(Provider provider)
{
    switch (provider) {
    case Provider::DirectML: return QStringLiteral("DirectML");
    case Provider::WebGpu: return QStringLiteral("WebGPU");
    case Provider::Cuda: return QStringLiteral("CUDA");
    case Provider::Cpu: break;
    }
    return QCoreApplication::translate("vek::aidevice", "Prozessor");
}

QList<Provider> platformProviders()
{
#if defined(Q_OS_WIN)
    return {Provider::DirectML, Provider::WebGpu};
#elif defined(Q_OS_MACOS)
    return {}; // später: WebGPU über Metal oder CoreML
#else
    return {Provider::WebGpu, Provider::Cuda};
#endif
}

QString Adapter::key() const
{
    return QStringLiteral("%1:%2:%3").arg(vendorId, 4, 16, QLatin1Char('0')).arg(deviceId, 4, 16, QLatin1Char('0')).arg(index);
}

QString Adapter::label() const
{
    if (!discrete)
        return QCoreApplication::translate("vek::aidevice", "%1 (im Prozessor)").arg(name);
    if (memoryMB >= 900)
        return QCoreApplication::translate("vek::aidevice", "%1 (%2 GB)").arg(name).arg(std::lround(memoryMB / 1024.0));
    if (memoryMB > 0)
        return QCoreApplication::translate("vek::aidevice", "%1 (%2 MB)").arg(name).arg(memoryMB);
    return name;
}

int automaticAdapter(const QList<Adapter>& adapters)
{
    int best = -1;
    for (int i = 0; i < adapters.size(); ++i) {
        const Adapter& a = adapters[i];
        if (a.providers.isEmpty())
            continue;
        if (best < 0) {
            best = i;
            continue;
        }
        const Adapter& b = adapters[best];
        // eigenständig vor integriert, dann mehr Speicher
        if (a.discrete != b.discrete ? a.discrete : a.memoryMB > b.memoryMB)
            best = i;
    }
    return best;
}

QList<Attempt> plan(const QList<Adapter>& adapters, const QString& setting, const Needs& needs,
                    const std::function<bool(const Attempt&)>& failed)
{
    QList<Attempt> out;
    if (needs.gpu && setting != QLatin1String(kCpu)) {
        int chosen = -1;
        for (int i = 0; i < adapters.size() && setting != QLatin1String(kAuto); ++i)
            if (adapters[i].key() == setting && !adapters[i].providers.isEmpty())
                chosen = i;
        if (chosen < 0) // «auto», oder die genannte Karte ist nicht (mehr) da
            chosen = automaticAdapter(adapters);
        if (chosen >= 0) {
            const Adapter& a = adapters[chosen];
            // Grafik im Prozessor teilt den Arbeitsspeicher: dort zählt nur, ob das Modell dafür taugt; unbekannter Speicher
            // (manche Rechenwege melden ihn nicht) wird versucht
            const bool fits = a.discrete ? (needs.minMemoryMB <= 0 || a.memoryMB <= 0 || a.memoryMB >= needs.minMemoryMB) : needs.integrated;
            if (fits)
                for (Provider p : a.providers) {
                    const Attempt t{p, chosen};
                    if (p != Provider::Cpu && !(failed && failed(t)))
                        out << t;
                }
        }
    }
    out << Attempt{};
    return out;
}

QString attemptKey(const QList<Adapter>& adapters, const Attempt& attempt)
{
    if (attempt.provider == Provider::Cpu || attempt.adapter < 0 || attempt.adapter >= adapters.size())
        return QStringLiteral("cpu");
    return adapters[attempt.adapter].key() + QLatin1Char('/') + providerId(attempt.provider);
}

QString attemptLabel(const QList<Adapter>& adapters, const Attempt& attempt)
{
    if (attempt.provider == Provider::Cpu || attempt.adapter < 0 || attempt.adapter >= adapters.size())
        return providerName(Provider::Cpu);
    return QStringLiteral("%1 (%2)").arg(adapters[attempt.adapter].name, providerName(attempt.provider));
}

void setPreference(const QString& setting)
{
    const QString value = setting.isEmpty() ? QString::fromLatin1(kAuto) : setting;
    {
        QMutexLocker lock(&stateMutex());
        State& s = state();
        if (s.preference == value)
            return;
        const bool startup = s.preference.isEmpty();
        s.preference = value;
        ++s.generation;
        if (startup)
            return; // erste Einstellung beim Start: gemerkte Rückfälle gelten weiter
    }
    forgetFailures();
}

QString preference()
{
    if (const QString env = qEnvironmentVariable("VEK_AI_DEVICE"); !env.isEmpty())
        return env;
    QMutexLocker lock(&stateMutex());
    return state().preference.isEmpty() ? QString::fromLatin1(kAuto) : state().preference;
}

int generation()
{
    QMutexLocker lock(&stateMutex());
    return state().generation;
}

bool hasFailed(const QString& model, const QString& attempt, const QString& runtimeVersion)
{
    {
        QMutexLocker lock(&stateMutex());
        if (state().failed.contains(failureKey(model, attempt) + QLatin1Char('@') + runtimeVersion))
            return true;
    }
    const QString value = QSettings().value(failureKey(model, attempt)).toString();
    return !value.isEmpty() && value.section(QLatin1Char('\n'), 0, 0) == runtimeVersion;
}

void markFailed(const QString& model, const QString& attempt, const QString& runtimeVersion, const QString& error)
{
    {
        QMutexLocker lock(&stateMutex());
        state().failed.insert(failureKey(model, attempt) + QLatin1Char('@') + runtimeVersion);
    }
    QSettings().setValue(failureKey(model, attempt), runtimeVersion + QLatin1Char('\n') + error.left(500));
}

void forgetFailures()
{
    {
        QMutexLocker lock(&stateMutex());
        state().failed.clear();
    }
    QSettings settings;
    settings.remove(QStringLiteral("ai/gpuFailed"));
}

void setNoticeHandler(std::function<void(const QString&)> handler)
{
    QMutexLocker lock(&stateMutex());
    state().notice = std::move(handler);
}

void notice(const QString& message)
{
    std::function<void(const QString&)> handler;
    {
        QMutexLocker lock(&stateMutex());
        handler = state().notice;
    }
    if (handler)
        handler(message);
    else
        qInfo("%s", qUtf8Printable(message));
}

} // namespace vek::aidevice
