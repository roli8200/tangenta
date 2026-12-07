#include "BundledFonts.h"

#include "FontMatch.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPair>
#include <QSettings>
#include <QScopeGuard>
#include <QThread>

#include <algorithm>
#include <memory>
#include <vector>

#ifdef Q_OS_WIN
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>
#endif

namespace vek::bundledfonts {

namespace {

const QString kIndex = QStringLiteral("fonts-index.json");
const QString kRecordGroup = QStringLiteral("InstalledFonts");
const QString kChosen = QStringLiteral("FontsChosen");

int scopeIndex(Scope scope) { return scope == Scope::Machine ? 0 : 1; }

// Tests: Registry und Schriftordner liegen unter TANGENTA_FONTS_TEST_ROOT (Ini-Dateien statt Registry)
QString testRoot() { return qEnvironmentVariable("TANGENTA_FONTS_TEST_ROOT"); }

// Liste der Schriften des Systems (Windows: ...\CurrentVersion\Fonts, Wert «<Voller Name> (TrueType)»)
std::unique_ptr<QSettings> systemFonts(Scope scope)
{
    const QString root = testRoot();
    if (!root.isEmpty())
        return std::make_unique<QSettings>(root + (scope == Scope::Machine ? QStringLiteral("/hklm-fonts.ini") : QStringLiteral("/hkcu-fonts.ini")),
                                           QSettings::IniFormat);
#ifdef Q_OS_WIN
    return std::make_unique<QSettings>((scope == Scope::Machine ? QStringLiteral("HKEY_LOCAL_MACHINE\\") : QStringLiteral("HKEY_CURRENT_USER\\"))
                                           + QStringLiteral("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Fonts"),
                                       QSettings::Registry64Format);
#else
    return nullptr;
#endif
}

// Eigene Angaben: Software\TANGENTA (FontsChosen, Gruppe InstalledFonts: Registry-Name -> installierte Datei)
std::unique_ptr<QSettings> tangentaKey(Scope scope)
{
    const QString root = testRoot();
    if (!root.isEmpty())
        return std::make_unique<QSettings>(root + (scope == Scope::Machine ? QStringLiteral("/hklm-tangenta.ini") : QStringLiteral("/hkcu-tangenta.ini")),
                                           QSettings::IniFormat);
#ifdef Q_OS_WIN
    return std::make_unique<QSettings>((scope == Scope::Machine ? QStringLiteral("HKEY_LOCAL_MACHINE\\") : QStringLiteral("HKEY_CURRENT_USER\\"))
                                           + QStringLiteral("SOFTWARE\\TANGENTA"),
                                       QSettings::Registry64Format);
#else
    if (scope == Scope::Machine)
        return nullptr;
    return std::make_unique<QSettings>(QSettings::IniFormat, QSettings::UserScope, QStringLiteral("Tangenta"), QStringLiteral("bundled-fonts"));
#endif
}

QString fontDir(Scope scope)
{
    const QString root = testRoot();
    if (!root.isEmpty())
        return root + (scope == Scope::Machine ? QStringLiteral("/machine-fonts") : QStringLiteral("/user-fonts"));
#ifdef Q_OS_WIN
    if (scope == Scope::Machine)
        return qEnvironmentVariable("WINDIR", QStringLiteral("C:\\Windows")) + QStringLiteral("\\Fonts");
    return qEnvironmentVariable("LOCALAPPDATA") + QStringLiteral("\\Microsoft\\Windows\\Fonts");
#elif defined(Q_OS_MACOS)
    return scope == Scope::User ? QDir::homePath() + QStringLiteral("/Library/Fonts") : QString();
#else
    return scope == Scope::User ? QDir::homePath() + QStringLiteral("/.local/share/fonts/tangenta") : QString();
#endif
}

// Stand von Registry und eigener Liste; einmal gelesen, nach jeder Änderung neu
struct Snapshot {
    QSet<QString> registered[2];          // Registry-Namen (klein geschrieben)
    QHash<QString, QString> recorded[2];  // eigener Eintrag: Registry-Name (klein) -> Datei
    QHash<QString, QString> recordedKey[2]; // klein -> Originalschreibweise
};

std::unique_ptr<Snapshot>& snapshotSlot()
{
    static std::unique_ptr<Snapshot> slot;
    return slot;
}

const Snapshot& snapshot()
{
    auto& slot = snapshotSlot();
    if (slot)
        return *slot;
    slot = std::make_unique<Snapshot>();
    for (Scope scope : {Scope::Machine, Scope::User}) {
        const int i = scopeIndex(scope);
        if (auto reg = systemFonts(scope))
            for (const QString& key : reg->childKeys())
                slot->registered[i].insert(key.toLower());
        if (auto own = tangentaKey(scope)) {
            own->beginGroup(kRecordGroup);
            for (const QString& key : own->childKeys()) {
                slot->recorded[i].insert(key.toLower(), own->value(key).toString());
                slot->recordedKey[i].insert(key.toLower(), key);
            }
        }
    }
    return *slot;
}

void invalidate() { snapshotSlot().reset(); }

QString registryName(const Face& face);
QStringList registryNames(const Face& face);

// Eigener Eintrag (klein geschriebener Registry-Name) zu einem Schnitt: über den Namen oder, falls Windows ihn
// anders eingetragen hat, über den Dateinamen (auch die umbenannte Kopie «<Name>-tangenta….ttf»)
QString recordedKey(const Snapshot& s, const Face& face, Scope scope)
{
    const int i = scopeIndex(scope);
    for (const QString& name : registryNames(face))
        if (s.recorded[i].contains(name.toLower()))
            return name.toLower();
    const QFileInfo info(face.file);
    const QString exact = info.fileName().toLower();
    const QString renamed = (info.completeBaseName() + QStringLiteral("-tangenta")).toLower();
    for (auto it = s.recorded[i].cbegin(); it != s.recorded[i].cend(); ++it) {
        const QString file = QFileInfo(QString(it.value()).replace(QLatin1Char('\\'), QLatin1Char('/'))).fileName().toLower();
        if (file == exact || (file.startsWith(renamed) && file.endsWith(QLatin1Char('.') + info.suffix().toLower())))
            return it.key();
    }
    return {};
}

QString registryName(const Face& face) { return face.fullName + QStringLiteral(" (") + face.kind + QLatin1Char(')'); }

QStringList registryNames(const Face& face)
{
    return {face.fullName + QStringLiteral(" (TrueType)"), face.fullName + QStringLiteral(" (OpenType)")};
}

bool sameContent(const QString& a, const QString& b)
{
    QFile fa(a), fb(b);
    if (fa.size() != fb.size() || !fa.open(QIODevice::ReadOnly) || !fb.open(QIODevice::ReadOnly))
        return false;
    return fa.readAll() == fb.readAll();
}

void announce(const QString& path, bool add)
{
    if (!testRoot().isEmpty())
        return;
#ifdef Q_OS_WIN
    const std::wstring native = QDir::toNativeSeparators(path).toStdWString();
    if (add)
        AddFontResourceW(native.c_str());
    else
        RemoveFontResourceW(native.c_str());
#else
    Q_UNUSED(path)
    Q_UNUSED(add)
#endif
}

void broadcastChange()
{
    if (!testRoot().isEmpty())
        return;
#ifdef Q_OS_WIN
    DWORD_PTR ignored = 0;
    SendMessageTimeoutW(HWND_BROADCAST, WM_FONTCHANGE, 0, 0, SMTO_ABORTIFHUNG, 1000, &ignored);
#endif
}

#ifdef Q_OS_WIN
// Schriftdateien eines Ordners über die Windows-Shell installieren, wie im Explorer markiert: Kontextmenü-Befehl
// «install» (nur dieser Benutzer) bzw. «installAllUsers» (alle Benutzer, braucht Administratorrechte), ein Aufruf
// für alle (ROKA 06.12.; einzeln gut 2 s je Schnitt, als Stapel 0,2 s), synchron und ohne Oberfläche. Leer = gelungen.
QString shellInstallFiles(const QString& dir, const QStringList& fileNames, Scope scope)
{
    const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const auto done = qScopeGuard([init] {
        if (SUCCEEDED(init))
            CoUninitialize();
    });
    const auto hex = [](HRESULT hr) { return QStringLiteral("0x%1").arg(quint32(hr), 8, 16, QLatin1Char('0')); };
    IShellFolder* desktop = nullptr;
    HRESULT hr = SHGetDesktopFolder(&desktop);
    if (FAILED(hr))
        return QStringLiteral("Shell nicht erreichbar (%1)").arg(hex(hr));
    std::wstring dirW = QDir::toNativeSeparators(dir).toStdWString();
    PIDLIST_RELATIVE dirPidl = nullptr;
    hr = desktop->ParseDisplayName(nullptr, nullptr, dirW.data(), nullptr, &dirPidl, nullptr);
    IShellFolder* folder = nullptr;
    if (SUCCEEDED(hr))
        hr = desktop->BindToObject(dirPidl, nullptr, IID_PPV_ARGS(&folder));
    CoTaskMemFree(dirPidl);
    desktop->Release();
    if (FAILED(hr) || !folder)
        return QStringLiteral("Ordner für die Shell nicht lesbar (%1)").arg(hex(hr));
    std::vector<LPCITEMIDLIST> items;
    for (const QString& name : fileNames) {
        std::wstring nameW = name.toStdWString();
        PIDLIST_RELATIVE child = nullptr;
        if (SUCCEEDED(folder->ParseDisplayName(nullptr, nullptr, nameW.data(), nullptr, &child, nullptr)))
            items.push_back(child);
    }
    const auto freeItems = qScopeGuard([&items, folder] {
        for (LPCITEMIDLIST item : items)
            CoTaskMemFree(const_cast<LPITEMIDLIST>(item));
        folder->Release();
    });
    if (items.empty())
        return QStringLiteral("keine Dateien");
    IContextMenu* menu = nullptr;
    hr = folder->GetUIObjectOf(nullptr, UINT(items.size()), items.data(), IID_IContextMenu, nullptr, reinterpret_cast<void**>(&menu));
    if (FAILED(hr) || !menu)
        return QStringLiteral("kein Kontextmenü (%1)").arg(hex(hr));
    // Erst das Menü aufbauen, damit die Schriften-Erweiterung von Windows ihre Befehle anmeldet
    HMENU popup = CreatePopupMenu();
    menu->QueryContextMenu(popup, 0, 1, 0x7fff, CMF_NORMAL | CMF_EXTENDEDVERBS);
    CMINVOKECOMMANDINFOEX info{};
    info.cbSize = sizeof(info);
    info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_FLAG_NO_UI | CMIC_MASK_NOASYNC;
    info.lpVerb = scope == Scope::Machine ? "installAllUsers" : "install";
    info.lpVerbW = scope == Scope::Machine ? L"installAllUsers" : L"install";
    info.nShow = SW_HIDE;
    hr = menu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    DestroyMenu(popup);
    menu->Release();
    if (FAILED(hr))
        return QStringLiteral("Windows-Installation abgelehnt (%1)").arg(hex(hr));
    return {};
}
#endif

#ifdef Q_OS_WIN
// Windows: die gewählten Dateien in Stapeln in einen Zwischenordner legen und je Stapel einmal installieren lassen.
// Danach in der Registry nachsehen, unter welchem Namen Windows jede Datei eingetragen hat, und das festhalten.
void installWindows(const QList<Face>& faces, Scope scope, const QString& folder, Result& result, const Progress& progress)
{
    QList<Face> todo;
    for (const Face& face : faces) {
        if (state(face).state != State::Missing)
            ++result.skipped;
        else if (!QFileInfo::exists(QDir(folder).filePath(face.file)))
            result.errors << QStringLiteral("%1: Datei fehlt").arg(face.fullName);
        else
            todo << face;
    }
    if (todo.isEmpty())
        return;
    const QString dir = fontDir(scope);
    auto own = tangentaKey(scope);
    const QString temp = QDir(QDir::tempPath()).filePath(QStringLiteral("tangenta-fonts-%1").arg(QCoreApplication::applicationPid()));
    constexpr int kBatch = 150;
    int done = 0;
    for (int start = 0; start < todo.size(); start += kBatch) {
        QDir(temp).removeRecursively();
        QDir().mkpath(temp);
        QHash<QString, Face> byFile; // Dateiname (klein) im Zwischenordner -> Schnitt
        QStringList names;
        for (const Face& face : todo.mid(start, kBatch)) {
            const QFileInfo info(QDir(folder).filePath(face.file));
            // Gleichnamige Datei schon im Schriftenordner: Windows fragte mit einem Fenster nach (als SYSTEM
            // im MSI bliebe das hängen), deshalb unter eigenem Namen installieren
            QString name = info.fileName();
            for (int n = 1; QFileInfo::exists(QDir(dir).filePath(name)) && n < 100; ++n)
                name = info.completeBaseName() + (n == 1 ? QStringLiteral("-tangenta.") : QStringLiteral("-tangenta%1.").arg(n)) + info.suffix();
            if (!QFile::copy(info.filePath(), QDir(temp).filePath(name))) {
                result.errors << QStringLiteral("%1: nicht in den Zwischenordner kopiert").arg(face.fullName);
                continue;
            }
            byFile.insert(name.toLower(), face);
            names << name;
        }
        const QString error = shellInstallFiles(temp, names, scope);
        if (!error.isEmpty()) {
            for (const Face& face : std::as_const(byFile))
                result.errors << QStringLiteral("%1: %2").arg(face.fullName, error);
            continue;
        }
        // Registry einmal je Stapel lesen: Dateiname -> von Windows gewählter Name
        auto fresh = systemFonts(scope);
        QHash<QString, QString> keyByFile;
        for (const QString& key : fresh->childKeys()) {
            const QString file = QFileInfo(fresh->value(key).toString().replace(QLatin1Char('\\'), QLatin1Char('/'))).fileName().toLower();
            if (byFile.contains(file) && (!keyByFile.contains(file) || key.compare(registryName(byFile.value(file)), Qt::CaseInsensitive) == 0))
                keyByFile.insert(file, key);
        }
        own->beginGroup(kRecordGroup);
        for (auto it = byFile.cbegin(); it != byFile.cend(); ++it) {
            const QString key = keyByFile.value(it.key());
            if (key.isEmpty()) {
                result.errors << QStringLiteral("%1: Windows hat die Schrift nicht eingetragen").arg(it.value().fullName);
                continue;
            }
            const QString value = fresh->value(key).toString();
            const QString target = QDir::toNativeSeparators(QFileInfo(value).isAbsolute() ? value : QDir(dir).filePath(value));
            own->setValue(key, target);
            ++result.installed;
            if (auto& slot = snapshotSlot()) {
                const int i = scopeIndex(scope);
                slot->recorded[i].insert(key.toLower(), target);
                slot->recordedKey[i].insert(key.toLower(), key);
                slot->registered[i].insert(key.toLower());
            }
        }
        own->endGroup();
        own->sync();
        done += int(byFile.size());
        if (progress)
            progress(done, int(todo.size()));
    }
    QDir(temp).removeRecursively();
}
#endif

void installFace(const Face& face, Scope scope, const QString& folder, Result& result)
{
    const FaceState current = state(face);
    if (current.state != State::Missing) {
        ++result.skipped;
        return;
    }
    const QString source = QDir(folder).filePath(face.file);
    const QString dir = fontDir(scope);
    auto reg = systemFonts(scope);
    auto own = tangentaKey(scope);
    if (dir.isEmpty() || !own || !QFileInfo::exists(source)) {
        result.errors << QStringLiteral("%1: %2").arg(face.fullName, QFileInfo::exists(source) ? QStringLiteral("kein Zielordner") : QStringLiteral("Datei fehlt"));
        return;
    }
    QDir().mkpath(dir);
    const QFileInfo info(source);
    QString name = registryName(face);
    QString target;
    {
        // Tests (TANGENTA_FONTS_TEST_ROOT) und andere Systeme: Datei in den Schriftenordner, Eintrag in die Liste
        target = QDir(dir).filePath(info.fileName());
        // Gleichnamige fremde Datei: nie überschreiben, eigenen Namen nehmen
        if (QFileInfo::exists(target) && !sameContent(source, target))
            target = QDir(dir).filePath(info.completeBaseName() + QStringLiteral("-tangenta.") + info.suffix());
        if (!QFileInfo::exists(target) && !QFile::copy(source, target)) {
            result.errors << QStringLiteral("%1: nicht kopiert nach %2").arg(face.fullName, QDir::toNativeSeparators(target));
            return;
        }
        if (reg) {
            reg->setValue(name, scope == Scope::Machine ? QFileInfo(target).fileName() : QDir::toNativeSeparators(target));
            reg->sync();
            if (reg->status() != QSettings::NoError) {
                QFile::remove(target);
                result.errors << QStringLiteral("%1: Liste nicht beschreibbar").arg(face.fullName);
                return;
            }
        }
    }
    own->beginGroup(kRecordGroup);
    own->setValue(name, QDir::toNativeSeparators(target));
    own->endGroup();
    own->sync();
    ++result.installed;
    // Stand nachführen statt die Registry für jeden Schnitt neu zu lesen
    if (auto& slot = snapshotSlot()) {
        const int i = scopeIndex(scope);
        slot->recorded[i].insert(name.toLower(), QDir::toNativeSeparators(target));
        slot->recordedKey[i].insert(name.toLower(), name);
        slot->registered[i].insert(name.toLower());
    }
}

void removeFace(const QString& name, const QString& file, Scope scope, Result& result)
{
    announce(file, false);
    if (auto reg = systemFonts(scope)) {
        // Nur den eigenen Eintrag löschen (Wert zeigt auf unsere Datei)
        const QString value = reg->value(name).toString();
        if (!value.isEmpty() && QFileInfo(value).fileName().compare(QFileInfo(file).fileName(), Qt::CaseInsensitive) == 0)
            reg->remove(name);
        reg->sync();
    }
    if (QFileInfo::exists(file) && !QFile::remove(file)) {
#ifdef Q_OS_WIN
        // In Gebrauch (z.B. von einem offenen Programm): beim nächsten Neustart löschen
        if (testRoot().isEmpty())
            MoveFileExW(QDir::toNativeSeparators(file).toStdWString().c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
#endif
    }
    if (auto own = tangentaKey(scope)) {
        own->beginGroup(kRecordGroup);
        own->remove(name);
        own->endGroup();
        own->sync();
    }
    ++result.removed;
    if (auto& slot = snapshotSlot()) {
        const int i = scopeIndex(scope);
        slot->recorded[i].remove(name.toLower());
        slot->recordedKey[i].remove(name.toLower());
        slot->registered[i].remove(name.toLower());
    }
}

void markChosen(Scope scope)
{
    if (auto own = tangentaKey(scope)) {
        own->setValue(kChosen, 1);
        own->sync();
    }
}

void log(const QString& line)
{
    qInfo("%s", qPrintable(line));
    QFile file(QDir(QDir::tempPath()).filePath(QStringLiteral("tangenta-fonts.log")));
    if (file.open(QIODevice::Append | QIODevice::Text))
        file.write((QDateTime::currentDateTime().toString(Qt::ISODate) + QLatin1Char(' ') + line + QLatin1Char('\n')).toUtf8());
}

QString summary(const Result& r)
{
    return QStringLiteral("installiert %1, entfernt %2, übersprungen %3, Fehler %4").arg(r.installed).arg(r.removed).arg(r.skipped).arg(r.errors.size());
}

Face faceFromJson(const QJsonObject& o, const QString& folder)
{
    Face f;
    f.family = o.value(QStringLiteral("family")).toString();
    f.style = o.value(QStringLiteral("style")).toString();
    f.fullName = o.value(QStringLiteral("fullname")).toString();
    f.kind = o.value(QStringLiteral("kind")).toString(QStringLiteral("TrueType"));
    f.file = o.value(QStringLiteral("file")).toString();
    f.license = o.value(QStringLiteral("license")).toString();
    f.category = o.value(QStringLiteral("category")).toString();
    f.bytes = QFileInfo(QDir(folder).filePath(f.file)).size();
    return f;
}

} // namespace

QString folder()
{
    const QString override = qEnvironmentVariable("TANGENTA_FONTS_DIR");
    if (!override.isEmpty())
        return QFileInfo::exists(QDir(override).filePath(kIndex)) ? override : QString();
    const QString app = QCoreApplication::applicationDirPath();
    for (const QString& candidate : {app + QStringLiteral("/fonts"), app + QStringLiteral("/../Resources/fonts")})
        if (QFileInfo::exists(QDir(candidate).filePath(kIndex)))
            return QDir::cleanPath(candidate);
    return {};
}

QStringList categories()
{
    return {QStringLiteral("san"), QStringLiteral("ser"), QStringLiteral("dis"), QStringLiteral("hand"),
            QStringLiteral("tech"), QStringLiteral("dek"), QStringLiteral("hist")};
}

QString categoryKey(const QString& category)
{
    static const QHash<QString, QString> keys = {
        {QStringLiteral("san"), QStringLiteral("Sans")},     {QStringLiteral("ser"), QStringLiteral("Serif")},
        {QStringLiteral("dis"), QStringLiteral("Display")},  {QStringLiteral("hand"), QStringLiteral("Script")},
        {QStringLiteral("tech"), QStringLiteral("Mono")},    {QStringLiteral("dek"), QStringLiteral("Decorative")},
        {QStringLiteral("hist"), QStringLiteral("Historic")}};
    return keys.value(category);
}

QList<Family> families(const QString& folder)
{
    QList<Family> out;
    if (folder.isEmpty())
        return out;
    QFile file(QDir(folder).filePath(kIndex));
    if (!file.open(QIODevice::ReadOnly))
        return out;
    // Freigegebene Familien (ROKA 03.12.): «Barlow Condensed Black» gehört zur längsten passenden, «Barlow Condensed»
    QList<QPair<QString, QString>> approved; // Name, Kategorie
    QFile approvedFile(QDir(folder).filePath(QStringLiteral("fonts-approved.json")));
    if (approvedFile.open(QIODevice::ReadOnly))
        for (const QJsonValue& v : QJsonDocument::fromJson(approvedFile.readAll()).array())
            approved.append({v.toObject().value(QStringLiteral("family")).toString(), v.toObject().value(QStringLiteral("category")).toString()});
    const auto groupOf = [&approved](const QString& family) -> QPair<QString, QString> {
        QPair<QString, QString> best;
        for (const auto& a : std::as_const(approved)) {
            const bool hit = family.compare(a.first, Qt::CaseInsensitive) == 0
                             || (family.startsWith(a.first + QLatin1Char(' '), Qt::CaseInsensitive));
            if (hit && a.first.size() > best.first.size())
                best = a;
        }
        return best;
    };
    QHash<QString, int> byName;
    for (const QJsonValue& v : QJsonDocument::fromJson(file.readAll()).array()) {
        Face face = faceFromJson(v.toObject(), folder);
        if (face.fullName.isEmpty() || face.bytes <= 0)
            continue; // Datei fehlt (z.B. nicht geladen): nicht anbieten
        QString group = face.family;
        const QPair<QString, QString> a = groupOf(face.family);
        if (!a.first.isEmpty()) {
            group = a.first;
            if (!a.second.isEmpty())
                face.category = a.second;
        }
        // Schnitt innerhalb der Familie: Rest des Windows-Familiennamens + Stil («Black Italic», «Condensed Light»)
        const QString rest = face.family.mid(group.size()).trimmed();
        if (rest.isEmpty())
            face.label = face.style;
        else
            face.label = face.style.compare(QLatin1String("Regular"), Qt::CaseInsensitive) == 0 ? rest : rest + QLatin1Char(' ') + face.style;
        int i = byName.value(group.toLower(), -1);
        if (i < 0) {
            i = int(out.size());
            byName.insert(group.toLower(), i);
            Family f;
            f.name = group;
            f.category = face.category;
            f.license = face.license;
            out << f;
        }
        out[i].faces << face;
        out[i].bytes += face.bytes;
    }
    const QStringList order = categories();
    std::stable_sort(out.begin(), out.end(), [&order](const Family& a, const Family& b) {
        const qsizetype ca = order.indexOf(a.category), cb = order.indexOf(b.category);
        if (ca != cb)
            return ca < cb;
        return a.name.compare(b.name, Qt::CaseInsensitive) < 0;
    });
    return out;
}

FaceState state(const Face& face)
{
    const Snapshot& s = snapshot();
    const QStringList names = registryNames(face);
    for (Scope scope : {Scope::Machine, Scope::User})
        if (!recordedKey(s, face, scope).isEmpty())
            return {State::Installed, scope};
    for (Scope scope : {Scope::Machine, Scope::User})
        for (const QString& name : names)
            if (s.registered[scopeIndex(scope)].contains(name.toLower()))
                return {State::Present, scope};
    return {};
}

void refresh() { invalidate(); }

bool chosen(Scope scope)
{
    auto own = tangentaKey(scope);
    return own && own->value(kChosen).toInt() == 1;
}

bool canInstallForAllUsers()
{
    if (!testRoot().isEmpty())
        return true;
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

Result apply(const QList<Face>& install, const QList<Face>& remove, Scope scope, const QString& folder, const Progress& progress)
{
    Result result;
    invalidate();
    for (const Face& face : remove) {
        const FaceState current = state(face);
        if (current.state != State::Installed || current.scope != scope) {
            ++result.skipped;
            continue;
        }
        const Snapshot& s = snapshot();
        const QString key = recordedKey(s, face, scope);
        if (!key.isEmpty()) {
            const QString original = s.recordedKey[scopeIndex(scope)].value(key);
            const QString file = s.recorded[scopeIndex(scope)].value(key);
            removeFace(original, file, scope, result);
        }
    }
#ifdef Q_OS_WIN
    if (testRoot().isEmpty())
        installWindows(install, scope, folder, result, progress);
    else
#endif
    {
        for (int i = 0; i < install.size(); ++i) {
            installFace(install.at(i), scope, folder, result);
            if (progress && (i + 1) % 50 == 0)
                progress(i + 1, int(install.size()));
        }
    }
    markChosen(scope);
    if (result.installed + result.removed > 0)
        broadcastChange();
    return result;
}

Result removeAll(Scope scope)
{
    Result result;
    invalidate();
    const Snapshot s = snapshot();
    const int i = scopeIndex(scope);
    for (auto it = s.recorded[i].cbegin(); it != s.recorded[i].cend(); ++it)
        removeFace(s.recordedKey[i].value(it.key()), it.value(), scope, result);
    if (auto own = tangentaKey(scope)) {
        own->remove(kChosen);
        own->remove(kRecordGroup);
        own->sync();
    }
    invalidate();
    if (result.removed > 0)
        broadcastChange();
    return result;
}

QList<Face> select(const QList<Family>& all, const QString& spec, Scope scope)
{
    const QString s = spec.trimmed();
    QList<Face> out;
    bool everything = s.compare(QLatin1String("All"), Qt::CaseInsensitive) == 0;
    if (s.compare(QLatin1String("Default"), Qt::CaseInsensitive) == 0 || s.isEmpty())
        everything = !chosen(scope);
    QSet<QString> wanted;
    if (!everything)
        for (const QString& part : s.split(QLatin1Char(','), Qt::SkipEmptyParts))
            wanted.insert(part.trimmed().toLower());
    for (const Family& family : all)
        if (everything || wanted.contains(categoryKey(family.category).toLower()))
            out += family.faces;
    return out;
}

int runCommandLine(const QStringList& args)
{
    const bool user = args.contains(QLatin1String("--user"));
    const Scope scope = user ? Scope::User : Scope::Machine;
    const auto valueAfter = [&args](const QString& option) {
        const qsizetype i = args.indexOf(option);
        return i >= 0 && i + 1 < args.size() ? args.at(i + 1) : QString();
    };
    if (args.contains(QLatin1String("--install-fonts"))) {
        const QString spec = valueAfter(QStringLiteral("--install-fonts"));
        const QString dir = folder();
        const QList<Face> faces = select(families(dir), spec, scope);
        const Result r = apply(faces, {}, scope, dir);
        log(QStringLiteral("--install-fonts %1: %2").arg(spec, summary(r)));
        for (const QString& e : r.errors)
            log(QStringLiteral("  ") + e);
        return r.errors.isEmpty() ? 0 : 1;
    }
    if (args.contains(QLatin1String("--remove-fonts"))) {
        const Result r = removeAll(scope);
        log(QStringLiteral("--remove-fonts: %1").arg(summary(r)));
        return 0;
    }
    if (args.contains(QLatin1String("--apply-fonts"))) {
        QFile file(valueAfter(QStringLiteral("--apply-fonts")));
        if (!file.open(QIODevice::ReadOnly))
            return 2;
        const QJsonObject o = QJsonDocument::fromJson(file.readAll()).object();
        const Scope target = o.value(QStringLiteral("scope")).toString() == QLatin1String("user") ? Scope::User : Scope::Machine;
        // Nur Schnitte aus dem eigenen Index (Name -> Schnitt): die Datei steuert nie, was kopiert wird
        const QString dir = folder();
        QHash<QString, Face> byName;
        for (const Family& family : families(dir))
            for (const Face& face : family.faces)
                byName.insert(face.fullName, face);
        QList<Face> install, remove;
        for (const QJsonValue& v : o.value(QStringLiteral("install")).toArray())
            if (byName.contains(v.toString()))
                install << byName.value(v.toString());
        for (const QJsonValue& v : o.value(QStringLiteral("remove")).toArray())
            if (byName.contains(v.toString()))
                remove << byName.value(v.toString());
        const Result r = apply(install, remove, target, dir);
        log(QStringLiteral("--apply-fonts: %1").arg(summary(r)));
        for (const QString& e : r.errors)
            log(QStringLiteral("  ") + e);
        return r.errors.isEmpty() ? 0 : 1;
    }
    return -1;
}

int loadForDocument(const QSet<QString>& wanted)
{
    if (wanted.isEmpty() || !qobject_cast<QGuiApplication*>(QCoreApplication::instance())
        || QThread::currentThread() != QCoreApplication::instance()->thread())
        return 0;
    // Familie (klein) -> Dateien; einmal aus dem Index
    static QHash<QString, QStringList> files;
    static QString indexed = QStringLiteral("-");
    static QSet<QString> loaded;
    const QString dir = folder();
    if (dir != indexed) {
        indexed = dir;
        files.clear();
        for (const Family& family : families(dir))
            for (const Face& face : family.faces) {
                // Unter dem Familiennamen und dem Windows-Namen («Barlow» bzw. «Barlow Black»)
                files[family.name.toLower()] << QDir(dir).filePath(face.file);
                if (face.family.compare(family.name, Qt::CaseInsensitive) != 0)
                    files[face.family.toLower()] << QDir(dir).filePath(face.file);
            }
    }
    if (files.isEmpty())
        return 0;
    QSet<QString> available;
    int count = 0;
    for (const QString& family : wanted) {
        const QString key = family.toLower();
        if (loaded.contains(key) || !files.contains(key))
            continue;
        if (available.isEmpty())
            for (const QString& f : QFontDatabase::families())
                available.insert(f.toLower());
        loaded.insert(key);
        if (available.contains(key))
            continue;
        for (const QString& path : files.value(key))
            if (QFontDatabase::addApplicationFont(path) >= 0)
                ++count;
    }
    if (count > 0)
        fontmatch::familiesChanged();
    return count;
}

} // namespace vek::bundledfonts
