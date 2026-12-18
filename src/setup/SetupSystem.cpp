#include "SetupSystem.h"
#include "DirectMlDownload.h"

#include <QDir>
#include <QFileInfo>
#include <QLocale>
#include <QRegularExpression>
#include <QSet>
#include <QSettings>
#include <QStorageInfo>

#include <memory>
#include <vector>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dxgi.h>
#include <msi.h>
#include <tlhelp32.h>
#endif

namespace vek::setup::sys {

bool hardwareGpu()
{
#ifdef Q_OS_WIN
    IDXGIFactory1* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(IID_IDXGIFactory1, reinterpret_cast<void**>(&factory))))
        return false;
    bool found = false;
    IDXGIAdapter1* adapter = nullptr;
    for (UINT i = 0; !found && factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i) {
        DXGI_ADAPTER_DESC1 d{};
        // Software-Grafik (Microsoft Basic Render Driver, WARP) zählt nicht
        if (SUCCEEDED(adapter->GetDesc1(&d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && d.VendorId != 0x1414)
            found = true;
        adapter->Release();
    }
    factory->Release();
    return found;
#else
    return false;
#endif
}

// Derselbe Bau? Unbekannte Baunummer (0: Paket oder Installation bis 0.96) zählt als gleich, dann entscheidet der ProductCode
bool sameBuild(int installed, int package)
{
    return installed == 0 || package == 0 || installed == package;
}

int compareVersions(const QString& a, const QString& b)
{
    const QStringList pa = a.split(QLatin1Char('.')), pb = b.split(QLatin1Char('.'));
    for (qsizetype i = 0; i < std::max(pa.size(), pb.size()); ++i) {
        const int x = pa.value(i).toInt(), y = pb.value(i).toInt();
        if (x != y)
            return x < y ? -1 : 1;
    }
    return 0;
}

QString driveRoot(const QString& path)
{
    const QString p = QDir::fromNativeSeparators(path);
    if (p.size() >= 2 && p.at(1) == QLatin1Char(':'))
        return p.left(2).toUpper() + QLatin1Char('/');
    return QStorageInfo(p).rootPath();
}

QString systemRoot()
{
    const QString windows = qEnvironmentVariable("SystemRoot", QStringLiteral("C:\\Windows"));
    return driveRoot(windows);
}

qint64 freeBytes(const QString& path)
{
    QString probe = QDir::fromNativeSeparators(path);
    while (!probe.isEmpty() && !QFileInfo::exists(probe)) {
        const QString parent = QFileInfo(probe).path();
        if (parent == probe)
            break;
        probe = parent;
    }
    if (probe.isEmpty())
        return -1;
    const QStorageInfo info(probe);
    return info.isValid() ? info.bytesAvailable() : -1;
}

QStringList uiLanguages()
{
#ifdef Q_OS_WIN
    ULONG count = 0, size = 0;
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, nullptr, &size) && size > 0) {
        std::wstring buffer(size, L'\0');
        if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, buffer.data(), &size)) {
            QStringList out;
            for (const wchar_t* p = buffer.c_str(); *p; p += wcslen(p) + 1)
                out << QString::fromWCharArray(p);
            if (!out.isEmpty())
                return out;
        }
    }
#endif
    return QLocale::system().uiLanguages();
}

bool isElevated()
{
#ifdef Q_OS_WIN
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return false;
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    const bool ok = GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size) && elevation.TokenIsElevated;
    CloseHandle(token);
    return ok;
#else
    return false;
#endif
}

bool programRunning()
{
    if (qEnvironmentVariableIsSet("TANGENTA_SETUP_FAKE_RUNNING"))
        return qEnvironmentVariableIntValue("TANGENTA_SETUP_FAKE_RUNNING") != 0;
#ifdef Q_OS_WIN
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return false;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    bool found = false;
    for (BOOL more = Process32FirstW(snap, &entry); more && !found; more = Process32NextW(snap, &entry))
        found = _wcsicmp(entry.szExeFile, L"tangenta.exe") == 0;
    CloseHandle(snap);
    return found;
#else
    return false;
#endif
}

// QSettings legt einen fehlenden Registry-Schlüssel an, sobald es schreiben darf (erhöhter Teil). Ohne diese Prüfung
// blieb nach einer abgebrochenen Installation ein leeres HKLM\SOFTWARE\TANGENTA\InstalledFonts zurück (Test-VM 14.12.)
static bool hklmKeyExists(const wchar_t* path)
{
#ifdef Q_OS_WIN
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, 0, KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
        return false;
    RegCloseKey(key);
    return true;
#else
    Q_UNUSED(path);
    return false;
#endif
}

InstalledState detect(const Manifest& manifest)
{
    InstalledState s;
    const QString fake = qEnvironmentVariable("TANGENTA_SETUP_FAKE_INSTALLED");
    if (!fake.isEmpty() || qEnvironmentVariableIsSet("TANGENTA_SETUP_FAKE_INSTALLED")) {
        // Grafikkarte im Probelauf nur mit TANGENTA_SETUP_FAKE_GPU=1 (Tests rechnen ohne)
        s.gpu = qEnvironmentVariable("TANGENTA_SETUP_FAKE_GPU") == QLatin1String("1");
        // Probelauf: «0.94», «0.95», «0.94;legacy», leer = nichts installiert
        const QStringList parts = fake.split(QLatin1Char(';'));
        if (!parts.value(0).isEmpty()) {
            s.version = parts.value(0);
            if (parts.contains(QLatin1String("legacy"))) {
                s.legacyBundleKey = QStringLiteral("{00000000-0000-0000-0000-000000000000}");
            } else {
                s.installed = true;
                s.productCode = QStringLiteral("{00000000-0000-0000-0000-000000000001}");
                s.fonts = QStringLiteral("Recommended");
            }
            s.folder = SetupPlan::defaultFolder();
            s.setupKept = !parts.contains(QLatin1String("nocopy")); // «0.95;nocopy»: ohne Setup-Kopie
            s.directMlPresent = parts.contains(QLatin1String("directml")); // «0.95;directml»: DirectML.dll liegt da
            if (parts.contains(QLatin1String("update0")) || parts.contains(QLatin1String("update1"))) // Wahl gespeichert
                s.updateCheck = parts.contains(QLatin1String("update1")) ? 1 : 0;
            for (const QString& part : parts) // «0.95;build=8400»: Baunummer der installierten Fassung
                if (part.startsWith(QLatin1String("build=")))
                    s.build = part.mid(6).toInt();
            const int cmp = compareVersions(s.version, manifest.version);
            s.sameVersion = cmp == 0 && sameBuild(s.build, manifest.build);
            s.newerInstalled = cmp > 0;
        }
        return s;
    }
#ifdef Q_OS_WIN
    if (!manifest.upgradeCode.isEmpty()) {
        const std::wstring upgrade = manifest.upgradeCode.toStdWString();
        wchar_t product[39];
        for (DWORD i = 0; MsiEnumRelatedProductsW(upgrade.c_str(), 0, i, product) == ERROR_SUCCESS; ++i) {
            wchar_t version[64];
            DWORD n = 64;
            if (MsiGetProductInfoW(product, INSTALLPROPERTY_VERSIONSTRING, version, &n) != ERROR_SUCCESS)
                continue;
            const QString v = QString::fromWCharArray(version, int(n));
            if (!s.installed || compareVersions(v, s.version) > 0) {
                s.installed = true;
                s.version = v;
                s.productCode = QString::fromWCharArray(product);
            }
        }
    }
    std::unique_ptr<QSettings> reg;
    if (hklmKeyExists(L"SOFTWARE\\TANGENTA"))
        reg = std::make_unique<QSettings>(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\TANGENTA"), QSettings::Registry64Format);
    const auto value = [&reg](const QString& name, const QVariant& fallback = {}) {
        return reg ? reg->value(name, fallback) : fallback;
    };
    s.folder = QDir::toNativeSeparators(value(QStringLiteral("InstallFolder")).toString());
    if (s.folder.endsWith(QLatin1Char('\\')) && s.folder.size() > 3)
        s.folder.chop(1);
    s.directMlPresent = !s.folder.isEmpty() && QFileInfo::exists(QDir(s.folder).filePath(directml::dllName()));
    s.fonts = value(QStringLiteral("FontSelection")).toString();
    if (s.fonts.isEmpty() && hklmKeyExists(L"SOFTWARE\\TANGENTA\\InstalledFonts")) {
        // Altes Setup (bis 0.94): keine FontSelection, aber die Liste der installierten Schriften. Daraus die Familien,
        // damit «Aktualisieren» die bisherige Auswahl behält (umbenannte Kopien «Name-tangenta2.ttf» mitgezählt)
        QSettings legacy(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\TANGENTA\\InstalledFonts"), QSettings::Registry64Format);
        static const QRegularExpression renamed(QStringLiteral("-tangenta\\d*(\\.[a-z]+)$"));
        QSet<QString> files;
        for (const QString& key : legacy.childKeys()) {
            QString file = QFileInfo(legacy.value(key).toString().replace(QLatin1Char('\\'), QLatin1Char('/'))).fileName().toLower();
            files.insert(file.replace(renamed, QStringLiteral("\\1")));
        }
        QStringList families;
        for (const FontInfo& f : manifest.fonts)
            for (const QString& file : f.files)
                if (files.contains(file)) {
                    families << f.name;
                    break;
                }
        s.fonts = families.join(QLatin1Char(','));
    }
    s.templateLangs = value(QStringLiteral("TemplateLanguages")).toString();
    s.templateCats = value(QStringLiteral("TemplateCategories")).toString();
    s.uiLangs = value(QStringLiteral("UiLanguages")).toString();
    s.build = value(QStringLiteral("Build")).toInt();
    s.desktopShortcut = value(QStringLiteral("DesktopShortcut")).toInt() == 1;
    // Automatisch nach neuen Versionen suchen: Wahl der letzten Installation (fehlt bis 0.95: noch nie gefragt)
    if (const QString update = value(QStringLiteral("UpdateCheck")).toString().trimmed(); !update.isEmpty())
        s.updateCheck = update == QLatin1String("0") ? 0 : 1;
    s.gpu = hardwareGpu();
    s.associate = value(QStringLiteral("Associate"), 1).toInt() == 1;
    if (!s.folder.isEmpty())
        for (const QFileInfo& f : QDir(s.folder + QStringLiteral("\\models")).entryInfoList({QStringLiteral("*.onnx")}, QDir::Files))
            s.models << f.fileName();
    // Setup-Kopie behalten? (Eintrag des eigenen Setups in «Apps»; ohne Wert wie bis 14.12.2026: ja)
    if (hklmKeyExists(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\TANGENTA")) {
        QSettings apps(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\TANGENTA"),
                       QSettings::Registry64Format);
        s.setupKept = apps.value(QStringLiteral("KeepSetup"), 1).toInt() != 0;
    }
    // Altes Burn-Setup: Eintrag in «Apps» mit BundleUpgradeCode (32- und 64-Bit-Ansicht)
    for (const auto format : {QSettings::Registry32Format, QSettings::Registry64Format}) {
        QSettings uninstall(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), format);
        for (const QString& key : uninstall.childGroups()) {
            uninstall.beginGroup(key);
            const QString codes = uninstall.value(QStringLiteral("BundleUpgradeCode")).toStringList().join(QLatin1Char(' '))
                                  + uninstall.value(QStringLiteral("BundleUpgradeCode")).toString();
            if (codes.contains(QLatin1String(legacyBundleUpgradeCode()), Qt::CaseInsensitive)) {
                s.legacyBundleKey = key;
                s.legacyQuietUninstall = uninstall.value(QStringLiteral("QuietUninstallString")).toString();
                if (!s.installed)
                    s.version = uninstall.value(QStringLiteral("DisplayVersion")).toString();
            }
            uninstall.endGroup();
        }
    }
    if (s.installed || !s.legacyBundleKey.isEmpty()) {
        const int cmp = compareVersions(s.version, manifest.version);
        // Gleich nur mit demselben MSI (ProductCode) und derselben Baunummer; ein neu gebautes Setup derselben Version
        // aktualisiert (MajorUpgrade, die eigenen Dateien haben eine höhere Dateiversion)
        s.sameVersion = s.installed && cmp == 0 && sameBuild(s.build, manifest.build)
                        && (manifest.productCode.isEmpty() || manifest.productCode.compare(s.productCode, Qt::CaseInsensitive) == 0);
        s.newerInstalled = cmp > 0;
    }
#endif
    return s;
}

QStringList withoutPendingDeletes(const QStringList& operations, const QString& folder)
{
    const QString prefix = QStringLiteral("\\??\\") + QDir::toNativeSeparators(folder);
    QStringList kept;
    for (qsizetype i = 0; i + 1 < operations.size(); i += 2) {
        const QString& source = operations.at(i);
        const QString& target = operations.at(i + 1);
        const bool inFolder = source.startsWith(prefix, Qt::CaseInsensitive)
                              && (source.size() == prefix.size() || source.at(prefix.size()) == QLatin1Char('\\'));
        if (inFolder && target.isEmpty())
            continue;
        kept << source << target;
    }
    return kept;
}

void cancelPendingDeletes(const QString& folder)
{
#ifdef Q_OS_WIN
    // Ein Entfernen aus dem Zwischenspeicher merkt das laufende Setup und den Ordner zum Löschen beim Neustart vor.
    // Installiert man vor dem Neustart erneut, löschte Windows sonst das eben abgelegte Setup (Test-VM 14.12.)
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Session Manager", 0,
                      KEY_QUERY_VALUE | KEY_SET_VALUE | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
        return;
    const wchar_t* name = L"PendingFileRenameOperations";
    DWORD type = 0, size = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &size) == ERROR_SUCCESS && type == REG_MULTI_SZ && size > 0) {
        std::vector<wchar_t> data(size / sizeof(wchar_t) + 2, L'\0');
        if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(data.data()), &size) == ERROR_SUCCESS) {
            // Leere Einträge (Ziel = löschen) gehören dazu: nach Länge zerlegen, nicht bis zur ersten Doppel-Null
            const qsizetype chars = qsizetype(size / sizeof(wchar_t));
            QStringList operations;
            qsizetype start = 0;
            for (qsizetype i = 0; i < chars; ++i)
                if (data[size_t(i)] == L'\0') {
                    operations << QString::fromWCharArray(data.data() + start, int(i - start));
                    start = i + 1;
                }
            if (operations.size() % 2 == 1)
                operations.removeLast(); // abschliessende Null
            const QStringList kept = withoutPendingDeletes(operations, folder);
            if (kept.size() != operations.size()) {
                if (kept.isEmpty()) {
                    RegDeleteValueW(key, name);
                } else {
                    std::wstring joined;
                    for (const QString& item : kept) {
                        joined += item.toStdWString();
                        joined += L'\0';
                    }
                    joined += L'\0';
                    RegSetValueExW(key, name, 0, REG_MULTI_SZ, reinterpret_cast<const BYTE*>(joined.data()),
                                   DWORD(joined.size() * sizeof(wchar_t)));
                }
            }
        }
    }
    RegCloseKey(key);
#else
    Q_UNUSED(folder);
#endif
}

} // namespace vek::setup::sys
