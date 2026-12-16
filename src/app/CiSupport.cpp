#include "CiSupport.h"

#include "Options.h"
#include "TemplateLibrary.h"

#include <QDir>
#include <QFileInfo>
#include <QSettings>

namespace vek::cisupport {

namespace {
std::optional<SystemPolicy> g_override;

QString userChoice()
{
    QString user = Options::instance().text(QStringLiteral("global/ci/folder")).trimmed();
#ifdef Q_OS_WIN
    if (user.isEmpty())
        user = QSettings(QStringLiteral("HKEY_CURRENT_USER\\Software\\TANGENTA"), QSettings::NativeFormat)
                   .value(QStringLiteral("GlobalCiFolder"))
                   .toString()
                   .trimmed();
#endif
    return user;
}

bool truthy(const QVariant& v)
{
    const QString s = v.toString().trimmed();
    return s == QLatin1String("1") || s.compare(QStringLiteral("true"), Qt::CaseInsensitive) == 0;
}
} // namespace

bool readSystemConfig(const QString& file, SystemPolicy* policy)
{
    if (!QFileInfo(file).isFile())
        return false;
    const bool plist = file.endsWith(QStringLiteral(".plist"), Qt::CaseInsensitive);
    QSettings s(file, plist ? QSettings::NativeFormat : QSettings::IniFormat);
    // ini: Abschnitt [Ci]; plist (Mac): Schlüssel auf oberster Ebene
    auto value = [&s](const QString& key, const QVariant& fallback = {}) {
        const QString grouped = QStringLiteral("Ci/") + key;
        return s.contains(grouped) ? s.value(grouped) : s.value(key, fallback);
    };
    SystemPolicy p;
    p.folder = value(QStringLiteral("GlobalCiFolder")).toString().trimmed();
    // Wer den Ordner in der Datei vorgibt, gibt ihn vor (wie bei den Vorlagen); HasPriority=0 macht ihn zum Vorschlag
    p.folderPriority = !p.folder.isEmpty() && value(QStringLiteral("GlobalCiFolderHasPriority"), 1).toString().trimmed() != QLatin1String("0")
                       && value(QStringLiteral("GlobalCiFolderHasPriority"), 1).toString().compare(QStringLiteral("false"), Qt::CaseInsensitive) != 0;
    // Mehrere Schlüssel: ini-Liste (Komma) kommt als QStringList
    const QVariant keys = value(QStringLiteral("TrustedCiKeys"));
    p.trustedKeys = ci::keysFromText(keys.typeId() == QMetaType::QStringList ? keys.toStringList().join(QLatin1Char(',')) : keys.toString());
    p.requireSigned = truthy(value(QStringLiteral("RequireSignedCi"), 0));
    *policy = p;
    return true;
}

SystemPolicy systemPolicy()
{
    if (g_override)
        return *g_override;
    SystemPolicy p;
#ifdef Q_OS_WIN
    if (qEnvironmentVariableIsSet("VEK_SYSTEM_CONFIG")) {
        readSystemConfig(qEnvironmentVariable("VEK_SYSTEM_CONFIG"), &p);
        return p;
    }
    QSettings hklm(QStringLiteral("HKEY_LOCAL_MACHINE\\Software\\TANGENTA"), QSettings::NativeFormat);
    p.folder = hklm.value(QStringLiteral("GlobalCiFolder")).toString().trimmed();
    p.folderPriority = hklm.value(QStringLiteral("GlobalCiFolderHasPriority"), 0).toInt() == 1;
    p.trustedKeys = ci::keysFromText(hklm.value(QStringLiteral("TrustedCiKeys")).toString());
    p.requireSigned = hklm.value(QStringLiteral("RequireSignedCi"), 0).toInt() == 1;
#else
    for (const QString& file : templates::systemConfigFiles())
        if (readSystemConfig(file, &p))
            break;
#endif
    return p;
}

void setPolicyOverride(const std::optional<SystemPolicy>& policy)
{
    g_override = policy;
}

QString defaultGlobalFolder()
{
    // Neben dem globalen Vorlagenordner: …/Tangenta/Vorlagen → …/Tangenta/CI
    const QString templatesFolder = templates::defaultGlobalFolder();
    const QFileInfo info(templatesFolder);
    const bool lower = info.fileName() == info.fileName().toLower();
    return QDir::cleanPath(info.absolutePath() + (lower ? QStringLiteral("/ci") : QStringLiteral("/CI")));
}

QString globalFolder()
{
    const SystemPolicy p = systemPolicy();
    return templates::resolveGlobalFolder(p.folder, p.folderPriority, userChoice(), defaultGlobalFolder());
}

bool globalFolderLocked()
{
    const SystemPolicy p = systemPolicy();
    return p.folderPriority && !p.folder.isEmpty();
}

void storeUserGlobalFolder(const QString& folder)
{
#ifdef Q_OS_WIN
    QSettings hkcu(QStringLiteral("HKEY_CURRENT_USER\\Software\\TANGENTA"), QSettings::NativeFormat);
    if (folder.trimmed().isEmpty())
        hkcu.remove(QStringLiteral("GlobalCiFolder"));
    else
        hkcu.setValue(QStringLiteral("GlobalCiFolder"), QDir::toNativeSeparators(folder.trimmed()));
#else
    Q_UNUSED(folder);
#endif
}

ci::TrustPolicy trustPolicy()
{
    const SystemPolicy p = systemPolicy();
    return ci::TrustPolicy{p.trustedKeys, p.requireSigned};
}

ci::Resolved resolveFile(const QString& path)
{
    return ci::resolveFile(path, {globalFolder()}, trustPolicy());
}

QString findLinkedPackage(const ci::Link& link, const QString& documentFile)
{
    if (link.isEmpty())
        return {};
    const QString base = documentFile.isEmpty() ? QDir::currentPath() : QFileInfo(documentFile).absolutePath();
    QStringList candidates;
    if (!link.path.isEmpty()) {
        candidates << QDir::cleanPath(QDir(base).filePath(link.path));
        candidates << QDir(globalFolder()).filePath(QFileInfo(link.path).fileName());
    }
    for (const QString& c : std::as_const(candidates))
        if (QFileInfo(c).isFile() && ci::manifest(c).value(QStringLiteral("id")).toString() == link.id)
            return c;
    for (const QString& file : globalPackages())
        if (ci::manifest(file).value(QStringLiteral("id")).toString() == link.id)
            return file;
    return {};
}

QStringList globalPackages()
{
    return ci::packagesIn(globalFolder());
}

} // namespace vek::cisupport
