#include "ResourcePacks.h"

#include "StartupTrace.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QResource>

namespace vek::resourcepacks {

QString directory()
{
    static QMutex mutex;
    static QString found;
    static bool searched = false;
    QMutexLocker lock(&mutex);
    if (searched || !QCoreApplication::instance())
        return found;
    searched = true;
    const QString app = QCoreApplication::applicationDirPath();
    for (const QString& candidate : {app, app + QStringLiteral("/../Resources"), app + QStringLiteral("/../share/tangenta")})
        if (QFileInfo(candidate + QStringLiteral("/lang")).isDir() || QFileInfo(candidate + QStringLiteral("/data")).isDir()) {
            found = QDir::cleanPath(candidate);
            break;
        }
    return found;
}

bool ensure(const QString& relativePath)
{
    static QMutex mutex;
    static QHash<QString, bool> done;
    QMutexLocker lock(&mutex);
    if (const auto it = done.constFind(relativePath); it != done.constEnd())
        return *it;
    const QString dir = directory();
    bool ok = false;
    if (!dir.isEmpty()) {
        startuptrace::Scope trace("Ressourcendatei anmelden");
        const QString file = dir + QLatin1Char('/') + relativePath;
        ok = QFileInfo(file).isFile() && QResource::registerResource(file);
    }
    done.insert(relativePath, ok);
    return ok;
}

bool ensureLanguage(const QString& code)
{
    return !code.isEmpty() && ensure(QStringLiteral("lang/%1.rcc").arg(code));
}

void ensureHelp()
{
    ensure(QStringLiteral("lang/help-images.rcc"));
    for (const QString& code : languages())
        ensureLanguage(code);
}

QStringList languages()
{
    QStringList out;
    const QString dir = directory();
    if (dir.isEmpty())
        return out;
    for (const QFileInfo& f : QDir(dir + QStringLiteral("/lang")).entryInfoList({QStringLiteral("*.rcc")}, QDir::Files, QDir::Name))
        if (f.completeBaseName() != QLatin1String("help-images"))
            out << f.completeBaseName();
    return out;
}

} // namespace vek::resourcepacks
