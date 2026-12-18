#include "SetupWorker.h"

#include "SetupSystem.h"
#include "DirectMlDownload.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLocalSocket>
#include <QNetworkAccessManager>
#include <QNetworkProxyFactory>
#include <QNetworkReply>
#include <QRegularExpression>
#include <QSettings>
#include <QThread>
#include <QTimer>

#ifdef Q_OS_WIN
#include <windows.h>
#include <aclapi.h>
#include <msi.h>
#include <msiquery.h>
#include <sddl.h>
#endif

namespace vek::setup {

namespace {

QString nowStamp() { return QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss")); }

#ifdef Q_OS_WIN
// Zustand der Rückmeldung von Windows Installer (Fortschrittsberechnung nach «Parsing Windows Installer Messages»)
struct MsiContext {
    Worker* worker = nullptr;
    std::function<void(double)> progress;
    std::function<void(const QString&, const QString&)> status;
    std::function<void(const QString&)> error;
    std::atomic<bool>* cancel = nullptr;
    qint64 total = 0;
    qint64 done = 0;
    bool forward = true;
    bool actionData = false;
    qint64 step = 0;
    bool script = false; // Skript wird erstellt (erste Phase)
    int resets = 0;
    QString kind = QStringLiteral("install");
};

QString recordString(MSIHANDLE record, UINT field)
{
    DWORD size = 0;
    wchar_t empty[1] = {0};
    if (MsiRecordGetStringW(record, field, empty, &size) != ERROR_MORE_DATA && size == 0)
        return {};
    std::wstring buffer(size + 1, L'\0');
    DWORD n = DWORD(buffer.size());
    if (MsiRecordGetStringW(record, field, buffer.data(), &n) != ERROR_SUCCESS)
        return {};
    return QString::fromWCharArray(buffer.c_str(), int(n));
}

INT CALLBACK msiHandler(LPVOID context, UINT type, MSIHANDLE record)
{
    auto* c = static_cast<MsiContext*>(context);
    const auto message = INSTALLMESSAGE(type & 0xFF000000);
    const bool cancel = c->cancel && c->cancel->load();
    switch (message) {
    case INSTALLMESSAGE_PROGRESS: {
        if (!record)
            return 0;
        const int f1 = MsiRecordGetInteger(record, 1), f2 = MsiRecordGetInteger(record, 2), f3 = MsiRecordGetInteger(record, 3);
        switch (f1) {
        case 0: // Zurücksetzen: neue Phase
            c->total = f2;
            c->forward = f3 == 0;
            c->done = c->forward ? 0 : c->total;
            c->actionData = false;
            c->script = MsiRecordGetInteger(record, 4) == 1;
            ++c->resets;
            break;
        case 1:
            c->actionData = f3 == 1;
            c->step = f2;
            break;
        case 2:
            if (c->total > 0)
                c->done += c->forward ? f2 : -f2;
            break;
        case 3:
            c->total += f2;
            break;
        default:
            break;
        }
        if (c->total > 0) {
            const double p = std::clamp(double(c->done) / double(c->total), 0.0, 1.0);
            c->progress(c->script ? 0.08 * p : 0.08 + 0.92 * p);
        }
        return cancel ? IDCANCEL : IDOK;
    }
    case INSTALLMESSAGE_ACTIONSTART: {
        const QString action = recordString(record, 1);
        if (action == QLatin1String("RegisterFonts"))
            c->kind = QStringLiteral("font");
        else if (action == QLatin1String("RemoveFiles") || action == QLatin1String("UnregisterFonts") || action == QLatin1String("RemoveExistingProducts"))
            c->kind = QStringLiteral("remove");
        else if (action == QLatin1String("InstallFiles") || action == QLatin1String("CreateShortcuts"))
            c->kind = QStringLiteral("install");
        else
            c->kind.clear();
        return cancel ? IDCANCEL : IDOK;
    }
    case INSTALLMESSAGE_ACTIONDATA: {
        if (c->actionData && c->total > 0) {
            c->done += c->forward ? c->step : -c->step;
            const double p = std::clamp(double(c->done) / double(c->total), 0.0, 1.0);
            c->progress(c->script ? 0.08 * p : 0.08 + 0.92 * p);
        }
        if (!c->kind.isEmpty() && !c->script) {
            QString detail = recordString(record, 1);
            if (detail.contains(QLatin1Char('|'))) // kurzer|langer Name
                detail = detail.section(QLatin1Char('|'), 1);
            if (!detail.isEmpty())
                c->status(c->kind, detail);
        }
        return cancel ? IDCANCEL : IDOK;
    }
    case INSTALLMESSAGE_ERROR:
    case INSTALLMESSAGE_FATALEXIT:
    case INSTALLMESSAGE_OUTOFDISKSPACE: {
        // Text festhalten; Windows Installer entscheidet ohne Oberfläche selbst (0 = keine Antwort)
        wchar_t buffer[2048];
        DWORD n = 2048;
        if (MsiFormatRecordW(0, record, buffer, &n) == ERROR_SUCCESS)
            c->error(QString::fromWCharArray(buffer, int(n)));
        return 0;
    }
    default:
        return 0;
    }
}

bool setSecureAcl(const QString& path)
{
    // SYSTEM und Administratoren: alles; Benutzer: lesen und ausführen; Eigentümer Administratoren, nicht vererbt
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(L"O:BAD:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)(A;OICI;0x1200a9;;;BU)", SDDL_REVISION_1, &sd, nullptr))
        return false;
    BOOL present = FALSE, defaulted = FALSE;
    PACL dacl = nullptr;
    PSID owner = nullptr;
    GetSecurityDescriptorDacl(sd, &present, &dacl, &defaulted);
    GetSecurityDescriptorOwner(sd, &owner, &defaulted);
    std::wstring p = QDir::toNativeSeparators(path).toStdWString();
    const DWORD r = SetNamedSecurityInfoW(p.data(), SE_FILE_OBJECT,
                                          OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION, owner,
                                          nullptr, dacl, nullptr);
    LocalFree(sd);
    return r == ERROR_SUCCESS;
}
// Der erhöhte Stub übergibt sein Paket als Gerätepfad (\\?\GLOBALROOT\Device\HarddiskVolume3\…). QFile liest ihn
// nicht (Prüfsumme leer, Test-VM 15.12.) und er lässt sich nicht mit dem Zwischenspeicher vergleichen: über das
// geöffnete Handle in den gewohnten Pfad (C:\…) umsetzen
QString dosPath(const QString& path)
{
    if (path.isEmpty())
        return path;
    HANDLE file = CreateFileW(QDir::toNativeSeparators(path).toStdWString().c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return path;
    std::wstring buffer(32768, L'\0');
    const DWORD n = GetFinalPathNameByHandleW(file, buffer.data(), DWORD(buffer.size()), FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    CloseHandle(file);
    if (n == 0 || n >= buffer.size())
        return path;
    QString out = QString::fromWCharArray(buffer.data(), int(n));
    if (out.startsWith(QLatin1String("\\\\?\\UNC\\")))
        out = QStringLiteral("\\\\") + out.mid(8);
    else if (out.startsWith(QLatin1String("\\\\?\\")))
        out = out.mid(4);
    return out;
}
#endif

bool validFolder(const QString& folder)
{
    static const QRegularExpression local(QStringLiteral("^[A-Za-z]:\\\\"));
    return local.match(QDir::toNativeSeparators(folder)).hasMatch() && !folder.contains(QLatin1String(".."));
}

} // namespace

Worker::Worker(const QString& payload, const QString& package, QObject* parent) : QObject(parent), m_payload(payload), m_package(package)
{
#ifdef Q_OS_WIN
    m_package = dosPath(package);
#endif
    m_manifest = Manifest::load(QDir(m_payload).filePath(QStringLiteral("ui/setup-manifest.json")));
}

QString Worker::sha256(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QCryptographicHash h(QCryptographicHash::Sha256);
    h.addData(&file);
    return QString::fromLatin1(h.result().toHex());
}

QString Worker::cacheFolder()
{
    return QDir::toNativeSeparators(qEnvironmentVariable("ProgramData", QStringLiteral("C:\\ProgramData")) + QStringLiteral("\\TANGENTA-Setup"));
}

QString Worker::logFolder()
{
    return QDir::toNativeSeparators(qEnvironmentVariable("SystemRoot", QStringLiteral("C:\\Windows")) + QStringLiteral("\\Logs\\TANGENTA"));
}

void Worker::log(const QString& line)
{
    if (m_logFile.isEmpty())
        return;
    QFile file(m_logFile);
    if (file.open(QIODevice::Append | QIODevice::Text))
        file.write((QDateTime::currentDateTime().toString(Qt::ISODate) + QStringLiteral(" TANGENTA-Setup: ") + line + QLatin1Char('\n')).toUtf8());
}

void Worker::report(const QString& kind, const QString& detail, qint64 done, qint64 total)
{
    if (emitMessage)
        emitMessage({{QStringLiteral("t"), QStringLiteral("s")}, {QStringLiteral("k"), kind}, {QStringLiteral("d"), detail},
                     {QStringLiteral("a"), double(done)}, {QStringLiteral("b"), double(total)}});
}

void Worker::reportProgress(double fraction)
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (std::abs(fraction - m_lastProgress) < 0.002 && now - m_lastSent < 250)
        return;
    m_lastProgress = fraction;
    m_lastSent = now;
    if (emitMessage)
        emitMessage({{QStringLiteral("t"), QStringLiteral("p")}, {QStringLiteral("v"), std::clamp(fraction, 0.0, 1.0)}});
}

Result Worker::perform(const Job& job)
{
    Result result;
    QDir().mkpath(logFolder());
    m_logFile = QDir(logFolder()).filePath(QStringLiteral("setup-%1-%2.log").arg(m_manifest.version, nowStamp()));
    result.log = m_logFile;
    if (m_manifest.version.isEmpty()) {
        result.code = 1603;
        result.message = QStringLiteral("setup-manifest.json fehlt im Paket");
        return result;
    }
    if (job.action != Action::Uninstall && !validFolder(job.folder)) {
        result.code = 1603;
        result.message = QStringLiteral("Zielordner ungültig: %1").arg(job.folder);
        return result;
    }
    report(QStringLiteral("prepare"), QString());
    // Anteile am Fortschritt: MSI nach Grösse, Modelle (Laden ist langsamer als Kopieren)
    const double msiWeight = double(std::max<qint64>(job.msiBytes, 50 << 20));
    const double modelWeight = double(job.modelBytes) * (m_manifest.offline() ? 0.2 : 1.5);
    const double msiSpan = job.action == Action::Uninstall ? 1.0 : msiWeight / (msiWeight + modelWeight);
    m_msiSpan = msiSpan;

    // Vorhandene DirectML.dll vor dem MSI sichern: eine ältere Fassung mit der DLL als Komponente entfernt sie beim
    // Aktualisieren (VM-Test 18.12.2026); bleibt sie gewählt, legt placeDirectMl sie danach zurück
    if (job.directMl && job.action != Action::Uninstall && directml::present(job.folder)) {
        const QDir keep(QDir(m_payload).filePath(QStringLiteral("directml-keep")));
        QDir().mkpath(keep.path());
        for (const QString& name : {directml::dllName(), directml::source().licenseFile}) {
            QFile::remove(keep.filePath(name));
            QFile::copy(QDir(job.folder).filePath(name), keep.filePath(name));
        }
    }
    QString error;
    const int code = runMsi(job, &error);
    result.code = code;
    result.reboot = code == 3010;
    if (code != 0 && code != 3010) {
        result.cancelled = code == 1602;
        result.message = error;
        log(QStringLiteral("Windows Installer: %1 %2").arg(code).arg(error));
        return result;
    }
    // WM_FONTCHANGE sendet das MSI selbst einmal (Commit-Aktion AnnounceFonts, in der Sitzung dieses Prozesses;
    // auf der Test-VM geprüft), hier nicht noch einmal
    if (job.action == Action::Uninstall) {
        unregisterApps();
        reportProgress(1.0);
        return result;
    }
    if (!job.legacyBundleKey.isEmpty())
        removeLegacyBundle(job);
    result.missingModels = placeModels(job, msiSpan, 1.0 - msiSpan);
    if (!cancelRequested.load() && !placeDirectMl(job))
        result.missingModels << QStringLiteral("DirectML");
    report(QStringLiteral("finish"), QString());
    if (!registerApps(job, &error))
        log(QStringLiteral("«Apps»-Eintrag: %1").arg(error));
    reportProgress(1.0);
    return result;
}

int Worker::runMsi(const Job& job, QString* error)
{
#ifdef Q_OS_WIN
    MsiContext c;
    c.worker = this;
    c.cancel = &cancelRequested;
    c.progress = [this](double p) { reportProgress(p * m_msiSpan); };
    c.status = [this](const QString& kind, const QString& detail) { report(kind, detail); };
    c.error = [this, error](const QString& text) {
        log(text);
        if (error && error->isEmpty())
            *error = text;
    };
    MsiSetInternalUI(INSTALLUILEVEL_NONE, nullptr);
    const DWORD filter = INSTALLLOGMODE_PROGRESS | INSTALLLOGMODE_ACTIONSTART | INSTALLLOGMODE_ACTIONDATA | INSTALLLOGMODE_ERROR
                         | INSTALLLOGMODE_FATALEXIT | INSTALLLOGMODE_OUTOFDISKSPACE;
    MsiSetExternalUIRecord(msiHandler, filter, &c, nullptr);
    const std::wstring logPath = QDir::toNativeSeparators(m_logFile).toStdWString();
    MsiEnableLogW(INSTALLLOGMODE_FATALEXIT | INSTALLLOGMODE_ERROR | INSTALLLOGMODE_WARNING | INSTALLLOGMODE_USER | INSTALLLOGMODE_INFO
                      | INSTALLLOGMODE_RESOLVESOURCE | INSTALLLOGMODE_OUTOFDISKSPACE | INSTALLLOGMODE_ACTIONSTART | INSTALLLOGMODE_ACTIONDATA
                      | INSTALLLOGMODE_COMMONDATA | INSTALLLOGMODE_PROPERTYDUMP | INSTALLLOGMODE_VERBOSE,
                  logPath.c_str(), INSTALLLOGATTRIBUTES_FLUSHEACHLINE);
    QStringList parts;
    for (const auto& p : job.properties)
        parts << p.first + QLatin1Char('=') + SetupPlan::quoteProperty(p.second);
    const std::wstring commandLine = parts.join(QLatin1Char(' ')).toStdWString();
    UINT r = ERROR_SUCCESS;
    if (job.action == Action::Uninstall) {
        // Nur ein TANGENTA-Produkt (gleicher UpgradeCode) entfernen
        bool ours = false;
        wchar_t product[39];
        const std::wstring upgrade = m_manifest.upgradeCode.toStdWString();
        for (DWORD i = 0; !ours && MsiEnumRelatedProductsW(upgrade.c_str(), 0, i, product) == ERROR_SUCCESS; ++i)
            ours = QString::fromWCharArray(product).compare(job.productCode, Qt::CaseInsensitive) == 0;
        if (!ours) {
            *error = QStringLiteral("kein TANGENTA-Produkt: %1").arg(job.productCode);
            return 1605;
        }
        r = MsiConfigureProductExW(job.productCode.toStdWString().c_str(), INSTALLLEVEL_DEFAULT, INSTALLSTATE_ABSENT, commandLine.c_str());
    } else {
        const QString msi = QDir(m_payload).filePath(m_manifest.msi);
        if (m_manifest.msi.isEmpty() || !QFileInfo::exists(msi)) {
            *error = QStringLiteral("MSI fehlt im Paket");
            return 1603;
        }
        r = MsiInstallProductW(QDir::toNativeSeparators(msi).toStdWString().c_str(), commandLine.c_str());
    }
    MsiSetExternalUIRecord(nullptr, 0, nullptr, nullptr);
    MsiEnableLogW(0, nullptr, 0);
    return int(r);
#else
    Q_UNUSED(job)
    *error = QStringLiteral("nur unter Windows");
    return 1603;
#endif
}

void Worker::removeLegacyBundle(const Job& job)
{
#ifdef Q_OS_WIN
    // Schlüssel muss eine GUID sein; der Befehl kommt aus der Registry, nie aus dem Auftrag
    static const QRegularExpression guid(QStringLiteral("^\\{[0-9A-Fa-f-]{36}\\}$"));
    if (!guid.match(job.legacyBundleKey).hasMatch())
        return;
    QString command;
    for (const auto format : {QSettings::Registry32Format, QSettings::Registry64Format}) {
        QSettings uninstall(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\") + job.legacyBundleKey, format);
        const QString codes = uninstall.value(QStringLiteral("BundleUpgradeCode")).toStringList().join(QLatin1Char(' '))
                              + uninstall.value(QStringLiteral("BundleUpgradeCode")).toString();
        if (codes.contains(QLatin1String(sys::legacyBundleUpgradeCode()), Qt::CaseInsensitive))
            command = uninstall.value(QStringLiteral("QuietUninstallString")).toString();
    }
    if (command.isEmpty())
        return;
    report(QStringLiteral("remove"), QStringLiteral("TANGENTA (Setup bis 0.94)"));
    // Das alte Setup löscht beim Entfernen die Modelle im Zielordner: vorher beiseite legen
    const QString models = QDir(job.folder).filePath(QStringLiteral("models"));
    const QString keep = QDir(m_payload).filePath(QStringLiteral("keep-models"));
    QDir().mkpath(keep);
    QStringList moved;
    for (const QFileInfo& f : QDir(models).entryInfoList({QStringLiteral("*.onnx")}, QDir::Files))
        if (QFile::rename(f.filePath(), QDir(keep).filePath(f.fileName())))
            moved << f.fileName();
    std::wstring cmd = command.toStdWString() + L" /norestart";
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 10 * 60 * 1000);
        DWORD code = 0;
        GetExitCodeProcess(pi.hProcess, &code);
        log(QStringLiteral("altes Setup entfernt: %1 → %2").arg(command).arg(code));
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    } else {
        log(QStringLiteral("altes Setup nicht startbar: %1").arg(command));
    }
    QDir().mkpath(models);
    for (const QString& name : moved) {
        QFile::remove(QDir(models).filePath(name));
        if (!QFile::rename(QDir(keep).filePath(name), QDir(models).filePath(name)))
            log(QStringLiteral("Modell nicht zurückgelegt: %1").arg(name));
    }
#else
    Q_UNUSED(job)
#endif
}

QStringList Worker::placeModels(const Job& job, double base, double span)
{
    QStringList missing;
    const QString models = QDir(job.folder).filePath(QStringLiteral("models"));
    for (const QString& file : job.removeModels) {
        if (m_manifest.model(file) && !m_manifest.model(file)->always) {
            report(QStringLiteral("remove"), file);
            QFile::remove(QDir(models).filePath(m_manifest.model(file)->file));
        }
    }
    if (job.models.isEmpty())
        return missing;
    QDir().mkpath(models);
    qint64 total = 0;
    for (const QString& file : job.models)
        if (const ModelInfo* m = m_manifest.model(file))
            total += m->bytes;
    qint64 done = 0;
    const auto advance = [&](qint64 bytes) { reportProgress(base + span * (total > 0 ? double(done + bytes) / double(total) : 1.0)); };
    QNetworkAccessManager* network = nullptr;
    for (const QString& file : job.models) {
        const ModelInfo* m = m_manifest.model(file);
        if (!m || m->always || m->sha256.size() != 64)
            continue;
        const QString target = QDir(models).filePath(m->file);
        if (QFileInfo(target).size() == m->bytes && sha256(target) == m->sha256) {
            done += m->bytes;
            advance(0);
            continue; // schon da (Update)
        }
        const QString part = target + QStringLiteral(".part");
        QFile::remove(part);
        bool ok = false;
        const QString packaged = QDir(m_payload).filePath(QStringLiteral("models/") + m->file);
        if (QFileInfo::exists(packaged)) {
            report(QStringLiteral("model"), m->name);
            ok = QFile::copy(packaged, part);
        } else if (!m->url.startsWith(QLatin1String("https://"))) {
            log(QStringLiteral("Modell ohne Quelle: %1").arg(m->file));
        } else {
            // Laden mit Fortschritt; Proxy wie im System eingestellt
            if (!network) {
                QNetworkProxyFactory::setUseSystemConfiguration(true);
                network = new QNetworkAccessManager;
            }
            QFile out(part);
            if (out.open(QIODevice::WriteOnly)) {
                QNetworkRequest request{QUrl(m->url)};
                request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
                request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("TANGENTA-Setup/%1").arg(m_manifest.version));
                request.setTransferTimeout(60000);
                QNetworkReply* reply = network->get(request);
                QEventLoop loop;
                QObject::connect(reply, &QNetworkReply::readyRead, &loop, [&] { out.write(reply->readAll()); });
                QObject::connect(reply, &QNetworkReply::downloadProgress, &loop, [&](qint64 got, qint64) {
                    report(QStringLiteral("download"), m->name, got, m->bytes);
                    advance(std::min(got, m->bytes));
                });
                QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
                QTimer cancelCheck;
                QObject::connect(&cancelCheck, &QTimer::timeout, &loop, [&] {
                    if (cancelRequested.load())
                        reply->abort();
                });
                cancelCheck.start(200);
                loop.exec();
                out.write(reply->readAll());
                out.close();
                ok = reply->error() == QNetworkReply::NoError;
                if (!ok)
                    log(QStringLiteral("Laden fehlgeschlagen: %1 (%2)").arg(m->url, reply->errorString()));
                reply->deleteLater();
            }
        }
        if (ok && sha256(part) != m->sha256) {
            log(QStringLiteral("Prüfsumme falsch: %1").arg(m->file));
            ok = false;
        }
        if (ok) {
            QFile::remove(target);
            ok = QFile::rename(part, target);
        }
        if (!ok) {
            QFile::remove(part);
            missing << m->name;
        }
        done += m->bytes;
        advance(0);
        if (cancelRequested.load()) {
            // Abbrechen beim Laden: Programm bleibt installiert, fehlende Modelle lädt TANGENTA bei Bedarf
            for (const QString& rest : job.models.mid(job.models.indexOf(file) + 1))
                if (const ModelInfo* r = m_manifest.model(rest))
                    missing << r->name;
            break;
        }
    }
    delete network;
    return missing;
}

namespace {
// Datei kopieren und mit SHA-256 (hex, klein) prüfen, erst dann unter ihrem Namen
bool copyChecked(const QString& from, const QString& to, const QByteArray& sha256)
{
    const QString part = to + QStringLiteral(".part");
    QFile::remove(part);
    if (!QFile::copy(from, part))
        return false;
    QFile file(part);
    QCryptographicHash hash(QCryptographicHash::Sha256);
    const bool ok = file.open(QIODevice::ReadOnly) && hash.addData(&file) && hash.result().toHex() == sha256;
    file.close();
    if (!ok) {
        QFile::remove(part);
        return false;
    }
    QFile::remove(to);
    return QFile::rename(part, to);
}
} // namespace

bool Worker::placeDirectMl(const Job& job)
{
    const directml::Source source = directml::source();
    if (!job.directMl) {
        // Nur abgewählt entfernen (Ändern, Aktualisieren); sonst bleibt eine vorhandene DLL
        if (job.removeDirectMl)
            for (const QString& name : {directml::dllName(), source.licenseFile})
                if (QFile::remove(QDir(job.folder).filePath(name)))
                    log(QStringLiteral("Entfernt: %1").arg(name));
        return true;
    }
    if (directml::present(job.folder, source)) {
        log(QStringLiteral("DirectML %1 schon vorhanden").arg(source.version));
        return true;
    }
    // Im Offline-Setup enthalten (ROKA 18.12.2026) bzw. vor dem MSI gesichert: kopieren, Prüfsummen wie beim Laden
    for (const char* sub : {"directml", "directml-keep"}) {
        const QDir from(QDir(m_payload).filePath(QLatin1String(sub)));
        if (!QFileInfo::exists(from.filePath(directml::dllName())))
            continue;
        report(QStringLiteral("model"), QStringLiteral("DirectML"));
        const bool dll = copyChecked(from.filePath(directml::dllName()), QDir(job.folder).filePath(directml::dllName()), source.sha256);
        const bool license = copyChecked(from.filePath(source.licenseFile), QDir(job.folder).filePath(source.licenseFile), source.licenseSha256);
        log(QStringLiteral("DirectML %1 aus %2: %3").arg(source.version, QLatin1String(sub), dll && license ? QStringLiteral("abgelegt") : QStringLiteral("Prüfsumme falsch")));
        if (dll && license)
            return true;
    }
    report(QStringLiteral("download"), QStringLiteral("DirectML"), 0, source.packed);
    QNetworkProxyFactory::setUseSystemConfiguration(true);
    QNetworkAccessManager network;
    QString error;
    QStringList lines;
    const bool ok = directml::fetch(&network, job.folder, source,
                                    [this](qint64 done, qint64 total) { report(QStringLiteral("download"), QStringLiteral("DirectML"), done, total); },
                                    [this] { return cancelRequested.load(); }, &error, &lines);
    for (const QString& line : std::as_const(lines))
        log(line);
    if (!ok)
        log(QStringLiteral("DirectML nicht geladen: %1").arg(error));
    return ok;
}

QList<QPair<QString, QVariant>> Worker::appsEntry(const AppsInfo& info)
{
    const QString cached = QDir::toNativeSeparators(QDir(info.cache).filePath(QStringLiteral("TANGENTA-%1-x64-setup.exe").arg(info.version)));
    const QString helper = QDir::toNativeSeparators(QDir(info.cache).filePath(helperName()));
    QList<QPair<QString, QVariant>> v;
    v.append({QStringLiteral("DisplayName"), QStringLiteral("TANGENTA")});
    v.append({QStringLiteral("DisplayVersion"), info.version});
    v.append({QStringLiteral("Publisher"), info.manufacturer.isEmpty() ? QStringLiteral("Roland Käser (InterSoft Networks)") : info.manufacturer});
    v.append({QStringLiteral("DisplayIcon"), QDir::toNativeSeparators(QDir(info.folder).filePath(QStringLiteral("tangenta.exe"))) + QStringLiteral(",0")});
    v.append({QStringLiteral("InstallLocation"), QDir::toNativeSeparators(info.folder)});
    if (info.keep || info.productCode.isEmpty()) {
        v.append({QStringLiteral("UninstallString"), QStringLiteral("\"%1\" --uninstall").arg(cached)});
        v.append({QStringLiteral("QuietUninstallString"), QStringLiteral("\"%1\" --uninstall --quiet").arg(cached)});
    } else {
        // Ohne Kopie: Windows Installer entfernt selbst (fragt nach, erhöht, Fortschritt); RemoveSetupEntry im MSI
        // löscht danach diesen Eintrag und den Zwischenspeicher
        v.append({QStringLiteral("UninstallString"), QStringLiteral("MsiExec.exe /X%1").arg(info.productCode)});
        v.append({QStringLiteral("QuietUninstallString"), QStringLiteral("MsiExec.exe /X%1 /qn").arg(info.productCode)});
    }
    v.append({QStringLiteral("ModifyPath"), QStringLiteral("\"%1\" --modify").arg(helper)});
    v.append({QStringLiteral("NoRepair"), 1}); // Reparieren steht im Setup unter «Ändern»
    v.append({QStringLiteral("URLInfoAbout"), QStringLiteral("https://tangenta.ch")});
    v.append({QStringLiteral("HelpLink"), QStringLiteral("https://tangenta.ch")});
    v.append({QStringLiteral("InstallDate"), info.date});
    v.append({QStringLiteral("EstimatedSize"), int(info.estimatedBytes / 1024)});
    // Für das Hilfsprogramm: welches Setup «Ändern» braucht und woran es erkannt wird
    v.append({QStringLiteral("KeepSetup"), info.keep ? 1 : 0});
    v.append({QStringLiteral("SetupFile"), info.setupFile});
    v.append({QStringLiteral("SetupSha256"), info.setupSha256});
    v.append({QStringLiteral("SetupBytes"), QString::number(info.setupBytes)});
    v.append({QStringLiteral("SetupUrl"), info.setupUrl});
    return v;
}

bool Worker::registerApps(const Job& job, QString* error)
{
#ifdef Q_OS_WIN
    // Zwischenspeicher (eigener Ordner, nicht C:\ProgramData\Tangenta: dort liegen die Vorlagen); nur Administratoren
    // schreiben. Darin immer das Hilfsprogramm für «Ändern», auf Wunsch die Kopie des Setups (ROKA 15.12.2026)
    const QString cache = cacheFolder();
    sys::cancelPendingDeletes(cache);
    QDir().mkpath(cache);
    if (!setSecureAcl(cache))
        log(QStringLiteral("Rechte des Zwischenspeichers nicht gesetzt"));
    const QString name = QStringLiteral("TANGENTA-%1-x64-setup.exe").arg(m_manifest.version);
    const QString cached = QDir(cache).filePath(name);
    const auto removeOrLater = [this](const QString& path) {
        if (QFileInfo::exists(path) && !QFile::remove(path)) {
            MoveFileExW(QDir::toNativeSeparators(path).toStdWString().c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
            log(QStringLiteral("wird beim Neustart gelöscht: %1").arg(path));
        }
    };
    const QString helperSource = QDir(m_payload).filePath(helperName());
    const QString helper = QDir(cache).filePath(helperName());
    if (QFileInfo::exists(helperSource)) {
        removeOrLater(helper);
        if (!QFile::copy(helperSource, helper))
            log(QStringLiteral("Hilfsprogramm nicht abgelegt: %1").arg(helper));
    }
    // Prüfsumme des Pakets: «Ändern» ohne Kopie erkennt daran das richtige Setup (gewählt oder geladen)
    const bool samePackage = !m_package.isEmpty() && QDir::toNativeSeparators(m_package).compare(QDir::toNativeSeparators(cached), Qt::CaseInsensitive) == 0;
    QString packageSha;
    qint64 packageBytes = 0;
    if (!m_package.isEmpty()) {
        packageSha = sha256(m_package);
        packageBytes = QFileInfo(m_package).size();
    }
    if (job.keepSetup) {
        if (!m_package.isEmpty() && !samePackage) {
            removeOrLater(cached);
            if (!CopyFileW(QDir::toNativeSeparators(m_package).toStdWString().c_str(), QDir::toNativeSeparators(cached).toStdWString().c_str(), FALSE)) {
                *error = QStringLiteral("Setup nicht in den Zwischenspeicher kopiert (%1)").arg(GetLastError());
                return false;
            }
        }
    } else {
        removeOrLater(cached); // Option abgewählt: die Kopie (auch eine frühere) geht
    }
    for (const QFileInfo& old : QDir(cache).entryInfoList({QStringLiteral("TANGENTA-*-setup*.exe")}, QDir::Files))
        if (old.fileName().compare(name, Qt::CaseInsensitive) != 0)
            removeOrLater(old.filePath());

    AppsInfo info;
    info.version = m_manifest.version;
    info.manufacturer = m_manifest.manufacturer;
    info.folder = job.folder;
    info.cache = cache;
    info.productCode = m_manifest.productCode;
    info.keep = job.keepSetup;
    info.setupFile = m_manifest.setupFileName();
    info.setupSha256 = packageSha;
    info.setupBytes = packageBytes;
    // Grösse in «Apps»: der ganze installierte Umfang (msiBytes/modelBytes zählen beim Ändern nur Neues)
    info.estimatedBytes = job.totalBytes > 0 ? job.totalBytes : job.msiBytes + job.modelBytes;
    info.date = QDate::currentDate().toString(QStringLiteral("yyyyMMdd"));
    QSettings arp(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\TANGENTA"), QSettings::Registry64Format);
    // Dieselbe Version (Ändern, Reparieren): beim Installieren angegebene Herkunft (SETUPURL) behalten; ohne Paketdatei
    // (sollte nicht vorkommen) auch die bisherige Prüfsumme
    const bool sameVersion = arp.value(QStringLiteral("DisplayVersion")).toString() == m_manifest.version;
    const QString previousUrl = sameVersion ? arp.value(QStringLiteral("SetupUrl")).toString() : QString();
    info.setupUrl = !job.setupUrl.isEmpty() ? job.setupUrl : !previousUrl.isEmpty() ? previousUrl : m_manifest.setupDownloadUrl();
    if (packageSha.isEmpty() && sameVersion) {
        info.setupSha256 = arp.value(QStringLiteral("SetupSha256")).toString();
        info.setupBytes = arp.value(QStringLiteral("SetupBytes")).toLongLong();
    }
    for (const auto& [key, value] : appsEntry(info))
        arp.setValue(key, value);
    arp.sync();
    log(QStringLiteral("«Apps»: Setup-Kopie %1, %2").arg(job.keepSetup ? QStringLiteral("behalten") : QStringLiteral("nicht behalten"), info.setupFile));
    return arp.status() == QSettings::NoError;
#else
    Q_UNUSED(job)
    Q_UNUSED(error)
    return true;
#endif
}

void Worker::unregisterApps()
{
#ifdef Q_OS_WIN
    QSettings uninstall(QStringLiteral("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), QSettings::Registry64Format);
    uninstall.remove(QStringLiteral("TANGENTA"));
    uninstall.sync();
    // Zwischenspeicher leeren; das laufende Setup daraus erst nach einem Neustart
    const QString cache = cacheFolder();
    for (const QFileInfo& f : QDir(cache).entryInfoList(QDir::Files))
        if (!QFile::remove(f.filePath()))
            MoveFileExW(QDir::toNativeSeparators(f.filePath()).toStdWString().c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
    if (!QDir().rmdir(cache))
        MoveFileExW(QDir::toNativeSeparators(cache).toStdWString().c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
#endif
}

int Worker::runWithPipe(const QString& pipe)
{
    QLocalSocket socket;
    socket.connectToServer(pipe);
    if (!socket.waitForConnected(15000))
        return 1603;
    // Nachrichten aus dem Arbeits-Thread über die Hauptschleife an die Pipe
    emitMessage = [this, &socket](const QJsonObject& o) {
        const QByteArray line = message(o);
        QMetaObject::invokeMethod(this, [&socket, line] {
            socket.write(line);
            socket.flush();
        }, Qt::QueuedConnection);
    };
    QByteArray buffer;
    Job job;
    bool haveJob = false;
    QElapsedTimer wait;
    wait.start();
    while (!haveJob && wait.elapsed() < 30000) {
        if (!socket.waitForReadyRead(500) && socket.state() != QLocalSocket::ConnectedState)
            return 1603;
        buffer += socket.readAll();
        qsizetype nl;
        while ((nl = buffer.indexOf('\n')) >= 0) {
            const QJsonObject o = QJsonDocument::fromJson(buffer.left(nl)).object();
            buffer.remove(0, nl + 1);
            if (o.value(QStringLiteral("t")).toString() == QLatin1String("job")) {
                job = Job::fromJson(o);
                haveJob = true;
            } else if (o.value(QStringLiteral("t")).toString() == QLatin1String("cancel"))
                cancelRequested = true;
        }
    }
    if (!haveJob)
        return 1603;
    connect(&socket, &QLocalSocket::readyRead, this, [this, &socket, &buffer] {
        buffer += socket.readAll();
        if (buffer.contains("\"cancel\""))
            cancelRequested = true;
    });
    connect(&socket, &QLocalSocket::disconnected, this, [this] { cancelRequested = true; }); // Oberfläche weg: zurückrollen
    Result result;
    QThread* thread = QThread::create([this, &job, &result] { result = perform(job); });
    QEventLoop loop;
    connect(thread, &QThread::finished, &loop, &QEventLoop::quit);
    thread->start();
    loop.exec();
    thread->wait();
    delete thread;
    QJsonArray missing;
    for (const QString& m : result.missingModels)
        missing << m;
    socket.write(message({{QStringLiteral("t"), QStringLiteral("done")}, {QStringLiteral("code"), result.code},
                          {QStringLiteral("reboot"), result.reboot}, {QStringLiteral("message"), result.message},
                          {QStringLiteral("log"), result.log}, {QStringLiteral("missing"), missing}}));
    socket.flush();
    socket.waitForBytesWritten(3000);
    socket.disconnectFromServer();
    return result.code;
}

int Worker::runQuiet(const QStringList& args)
{
    SetupPlan plan(m_manifest);
    plan.setUiLanguage(SetupPlan::typicalTemplateLanguage(sys::uiLanguages(), m_manifest.templateLanguages()));
    plan.setInstalled(sys::detect(m_manifest));
    if (plan.installed().newerInstalled)
        return 1638;
    // --uninstall, --repair wie im Fenster (SetupPlan::applyMaintenance); --uninstall ohne Installation: nichts zu tun
    if (!plan.applyMaintenance(SetupPlan::maintenanceSwitch(args)))
        return 0;
    QStringList errors;
    if (plan.action != Action::Uninstall && !plan.applyCommandLine(args, &errors)) {
        const QString path = QDir(logFolder()).filePath(QStringLiteral("setup-%1-%2.log").arg(m_manifest.version, nowStamp()));
        QDir().mkpath(logFolder());
        QFile f(path);
        if (f.open(QIODevice::WriteOnly | QIODevice::Text))
            f.write(errors.join(QLatin1Char('\n')).toUtf8());
        return 1639; // ungültige Befehlszeile
    }
    const Result r = perform(Job::fromPlan(plan));
    // /log <datei> wie beim alten Setup: Protokoll zusätzlich dorthin
    for (qsizetype i = 0; i + 1 < args.size(); ++i)
        if (args.at(i).compare(QLatin1String("/log"), Qt::CaseInsensitive) == 0 || args.at(i) == QLatin1String("--log")) {
            QFile::remove(args.at(i + 1));
            QFile::copy(r.log, args.at(i + 1));
        }
    return r.code;
}

} // namespace vek::setup
