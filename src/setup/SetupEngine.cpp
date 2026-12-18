#include "SetupEngine.h"

#include "DirectMlDownload.h"

#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLocalServer>
#include <QLocalSocket>
#include <QRandomGenerator>
#include <QTimer>

#ifdef Q_OS_WIN
#include <windows.h>
#include <shellapi.h>
#endif

namespace vek::setup {

namespace {

QString actionName(Action a)
{
    switch (a) {
    case Action::Install: return QStringLiteral("install");
    case Action::Upgrade: return QStringLiteral("upgrade");
    case Action::Modify: return QStringLiteral("modify");
    case Action::Repair: return QStringLiteral("repair");
    case Action::Uninstall: return QStringLiteral("uninstall");
    }
    return {};
}

Action actionFrom(const QString& name)
{
    if (name == QLatin1String("upgrade"))
        return Action::Upgrade;
    if (name == QLatin1String("modify"))
        return Action::Modify;
    if (name == QLatin1String("repair"))
        return Action::Repair;
    if (name == QLatin1String("uninstall"))
        return Action::Uninstall;
    return Action::Install;
}

QJsonArray toArray(const QStringList& list)
{
    QJsonArray a;
    for (const QString& s : list)
        a << s;
    return a;
}

QStringList fromArray(const QJsonValue& v)
{
    QStringList out;
    for (const QJsonValue& x : v.toArray())
        out << x.toString();
    return out;
}

} // namespace

QByteArray message(const QJsonObject& o) { return QJsonDocument(o).toJson(QJsonDocument::Compact) + '\n'; }

Job Job::fromPlan(const SetupPlan& plan)
{
    Job job;
    job.action = plan.action;
    job.properties = plan.msiProperties();
    if (plan.action != Action::Uninstall && plan.action != Action::Repair)
        job.models = plan.selectedModelFiles();
    if (plan.action == Action::Repair) // Reparieren legt fehlende Modelle wieder ab
        for (const QString& file : plan.installed().models)
            if (plan.manifest().model(file))
                job.models << file;
    job.removeModels = plan.removedModelFiles();
    job.folder = plan.action == Action::Install || plan.action == Action::Upgrade ? plan.folder : plan.installed().folder;
    if (job.folder.isEmpty())
        job.folder = plan.folder;
    job.productCode = plan.installed().productCode;
    job.legacyBundleKey = plan.installed().legacyBundleKey;
    job.msiBytes = plan.programBytes() + plan.fontBytes() + plan.templateBytes();
    job.keepSetup = plan.keepSetup;
    job.totalBytes = plan.totalBytes();
    job.setupUrl = plan.setupUrl;
    job.directMl = plan.directMl && plan.action != Action::Uninstall;
    job.removeDirectMl = !plan.directMl && plan.installed().directMlPresent
                         && (plan.action == Action::Modify || plan.action == Action::Upgrade);
    for (const QString& file : job.models)
        if (const ModelInfo* m = plan.manifest().model(file); m && !plan.installed().models.contains(file, Qt::CaseInsensitive))
            job.modelBytes += m->bytes;
    return job;
}

QJsonObject Job::toJson() const
{
    QJsonObject props;
    QJsonArray order;
    for (const auto& p : properties) {
        order << p.first;
        props.insert(p.first, p.second);
    }
    return {{QStringLiteral("t"), QStringLiteral("job")},
            {QStringLiteral("action"), actionName(action)},
            {QStringLiteral("properties"), props},
            {QStringLiteral("order"), order},
            {QStringLiteral("models"), toArray(models)},
            {QStringLiteral("removeModels"), toArray(removeModels)},
            {QStringLiteral("folder"), folder},
            {QStringLiteral("productCode"), productCode},
            {QStringLiteral("legacyBundleKey"), legacyBundleKey},
            {QStringLiteral("msiBytes"), double(msiBytes)},
            {QStringLiteral("modelBytes"), double(modelBytes)},
            {QStringLiteral("totalBytes"), double(totalBytes)},
            {QStringLiteral("keepSetup"), keepSetup},
            {QStringLiteral("setupUrl"), setupUrl},
            {QStringLiteral("directMl"), directMl},
            {QStringLiteral("removeDirectMl"), removeDirectMl}};
}

Job Job::fromJson(const QJsonObject& o)
{
    Job job;
    job.action = actionFrom(o.value(QStringLiteral("action")).toString());
    const QJsonObject props = o.value(QStringLiteral("properties")).toObject();
    for (const QString& key : fromArray(o.value(QStringLiteral("order"))))
        if (props.contains(key))
            job.properties.append({key, props.value(key).toString()});
    job.models = fromArray(o.value(QStringLiteral("models")));
    job.removeModels = fromArray(o.value(QStringLiteral("removeModels")));
    job.folder = o.value(QStringLiteral("folder")).toString();
    job.productCode = o.value(QStringLiteral("productCode")).toString();
    job.legacyBundleKey = o.value(QStringLiteral("legacyBundleKey")).toString();
    job.msiBytes = qint64(o.value(QStringLiteral("msiBytes")).toDouble());
    job.modelBytes = qint64(o.value(QStringLiteral("modelBytes")).toDouble());
    job.totalBytes = qint64(o.value(QStringLiteral("totalBytes")).toDouble());
    job.keepSetup = o.value(QStringLiteral("keepSetup")).toBool(true);
    job.setupUrl = o.value(QStringLiteral("setupUrl")).toString();
    job.directMl = o.value(QStringLiteral("directMl")).toBool();
    job.removeDirectMl = o.value(QStringLiteral("removeDirectMl")).toBool();
    return job;
}

// --- Probelauf ------------------------------------------------------------------------------------------------------

DryRunEngine::DryRunEngine(const Manifest& manifest, int durationMs, QObject* parent)
    : Engine(parent), m_manifest(manifest), m_duration(std::max(100, durationMs))
{
    m_timer = new QTimer(this);
    m_timer->setInterval(30);
    connect(m_timer, &QTimer::timeout, this, &DryRunEngine::tick);
}

void DryRunEngine::start(const Job& job)
{
    m_steps.clear();
    const bool removing = job.action == Action::Uninstall;
    const QString fileKind = removing ? QStringLiteral("remove") : QStringLiteral("install");
    m_steps << Step{QStringLiteral("prepare"), QString(), 2, 0};
    // Programmdateien (beispielhaft), Schriften, Vorlagen
    const QStringList program = {QStringLiteral("tangenta.exe"), QStringLiteral("Qt6Core.dll"), QStringLiteral("Qt6Gui.dll"),
                                 QStringLiteral("Qt6Widgets.dll"), QStringLiteral("onnxruntime.dll"), QStringLiteral("gsdll64.dll"),
                                 QStringLiteral("adain-encoder.onnx"), QStringLiteral("tangenta-thumbs.dll")};
    for (const QString& f : program)
        m_steps << Step{fileKind, f, 4, 0};
    QStringList fonts;
    for (const auto& p : job.properties)
        if (p.first == QLatin1String("FONTS"))
            fonts << p.second;
    int fontSteps = 0;
    for (const FontInfo& f : m_manifest.fonts) {
        if (fontSteps++ >= 40)
            break;
        m_steps << Step{removing ? fileKind : QStringLiteral("font"), f.name, 0.6, 0};
    }
    for (const TemplateInfo& t : m_manifest.templates.mid(0, 12))
        m_steps << Step{fileKind, QStringLiteral("Vorlagen\\%1\\%2").arg(t.lang, t.folder), 0.8, 0};
    if (!removing)
        for (const QString& file : job.models) {
            const ModelInfo* m = m_manifest.model(file);
            const qint64 bytes = m ? m->bytes : 0;
            m_steps << Step{m_manifest.offline() ? QStringLiteral("model") : QStringLiteral("download"), m ? m->name : file,
                            2 + double(bytes) / (40.0 * 1024 * 1024), bytes};
        }
    // DirectML von nuget.org bzw. aus dem Offline-Setup (wie SetupWorker::placeDirectMl)
    if (!removing && job.directMl) {
        const bool embedded = m_manifest.offline() && m_manifest.directMlEmbedded;
        m_steps << Step{embedded ? QStringLiteral("model") : QStringLiteral("download"), QStringLiteral("DirectML"), 2,
                        embedded ? directml::source().bytes : directml::source().packed};
    }
    m_steps << Step{QStringLiteral("finish"), QString(), 2, 0};
    m_total = 0;
    for (const Step& s : std::as_const(m_steps))
        m_total += s.weight;
    m_done = 0;
    m_index = 0;
    m_inStep = 0;
    m_cancelling = false;
    m_timer->start();
}

void DryRunEngine::cancel()
{
    if (!m_timer->isActive() || m_cancelling)
        return;
    m_cancelling = true;
    emit status(QStringLiteral("cancelling"), QString(), 0, 0);
}

void DryRunEngine::tick()
{
    const double perTick = m_total * 30.0 / double(m_duration);
    if (m_cancelling) {
        // Zurückrollen: Fortschritt läuft rückwärts
        m_done = std::max(0.0, m_done - perTick * 3);
        emit progress(m_done / m_total);
        if (m_done <= 0) {
            m_timer->stop();
            Result r;
            r.code = 1602;
            r.cancelled = true;
            emit finished(r);
        }
        return;
    }
    if (m_pauseAt >= 0 && m_done / m_total >= m_pauseAt)
        return;
    if (m_index >= m_steps.size()) {
        m_timer->stop();
        Result r;
        r.code = m_outcome;
        if (m_outcome != 0 && m_outcome != 3010)
            r.message = QStringLiteral("Probelauf: Fehler %1").arg(m_outcome);
        r.reboot = m_outcome == 3010;
        emit finished(r);
        return;
    }
    const Step& step = m_steps.at(m_index);
    if (m_inStep == 0 || step.bytes > 0)
        emit status(step.kind, step.detail, qint64(double(step.bytes) * std::min(1.0, m_inStep / step.weight)), step.bytes);
    m_inStep += perTick;
    m_done += perTick;
    if (m_inStep >= step.weight) {
        m_done += step.weight - m_inStep;
        ++m_index;
        m_inStep = 0;
    }
    emit progress(std::min(1.0, m_done / m_total));
}

// --- Mit erhöhten Rechten -------------------------------------------------------------------------------------------

ElevatedEngine::ElevatedEngine(const QString& package, QObject* parent) : Engine(parent), m_package(package)
{
    m_watch = new QTimer(this);
    m_watch->setInterval(200);
    connect(m_watch, &QTimer::timeout, this, [this] {
#ifdef Q_OS_WIN
        if (m_process && WaitForSingleObject(static_cast<HANDLE>(m_process), 0) == WAIT_OBJECT_0) {
            DWORD code = 1603;
            GetExitCodeProcess(static_cast<HANDLE>(m_process), &code);
            CloseHandle(static_cast<HANDLE>(m_process));
            m_process = nullptr;
            m_watch->stop();
            // Letzte Zeilen noch lesen, dann melden
            QTimer::singleShot(300, this, [this, code] { processExited(int(code)); });
        }
#endif
    });
}

void ElevatedEngine::start(const Job& job)
{
    m_job = job.toJson();
    m_done = false;
    m_buffer.clear();
    m_server = new QLocalServer(this);
    m_server->setMaxPendingConnections(1);
    const QString name = QStringLiteral("tangenta-setup-%1").arg(QRandomGenerator::system()->generate64(), 16, 16, QLatin1Char('0'));
    if (!m_server->listen(name)) {
        Result r;
        r.code = 1603;
        r.message = m_server->errorString();
        QTimer::singleShot(0, this, [this, r] { emit finished(r); });
        return;
    }
    connect(m_server, &QLocalServer::newConnection, this, [this] {
        if (m_socket)
            return;
        m_socket = m_server->nextPendingConnection();
        m_server->close(); // nur ein Gegenüber
        connect(m_socket, &QLocalSocket::readyRead, this, &ElevatedEngine::readLines);
        m_socket->write(message(m_job));
        if (m_cancelRequested)
            m_socket->write(message({{QStringLiteral("t"), QStringLiteral("cancel")}}));
        m_socket->flush();
    });
    emit status(QStringLiteral("elevate"), QString(), 0, 0);
#ifdef Q_OS_WIN
    const std::wstring file = QDir::toNativeSeparators(m_package).toStdWString();
    const std::wstring params = (QStringLiteral("--elevated ") + name).toStdWString();
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOCLOSEPROCESS;
    info.lpVerb = L"runas";
    info.lpFile = file.c_str();
    info.lpParameters = params.c_str();
    info.nShow = SW_HIDE;
    if (!ShellExecuteExW(&info) || !info.hProcess) {
        const DWORD error = GetLastError();
        Result r;
        r.code = error == ERROR_CANCELLED ? 1602 : 1603;
        r.message = error == ERROR_CANCELLED ? QStringLiteral("elevation") : QStringLiteral("ShellExecuteEx %1").arg(error);
        r.cancelled = false;
        QTimer::singleShot(0, this, [this, r] { emit finished(r); });
        return;
    }
    m_process = info.hProcess;
    m_watch->start();
    emit status(QStringLiteral("prepare"), QString(), 0, 0); // Rechte erteilt: Paket wird entpackt
#else
    Result r;
    r.code = 1603;
    r.message = QStringLiteral("nur unter Windows");
    QTimer::singleShot(0, this, [this, r] { emit finished(r); });
#endif
}

void ElevatedEngine::cancel()
{
    m_cancelRequested = true;
    emit status(QStringLiteral("cancelling"), QString(), 0, 0);
    if (m_socket) {
        m_socket->write(message({{QStringLiteral("t"), QStringLiteral("cancel")}}));
        m_socket->flush();
    }
}

void ElevatedEngine::readLines()
{
    m_buffer += m_socket->readAll();
    qsizetype nl;
    while ((nl = m_buffer.indexOf('\n')) >= 0) {
        const QJsonObject o = QJsonDocument::fromJson(m_buffer.left(nl)).object();
        m_buffer.remove(0, nl + 1);
        const QString t = o.value(QStringLiteral("t")).toString();
        if (t == QLatin1String("p")) {
            emit progress(o.value(QStringLiteral("v")).toDouble());
        } else if (t == QLatin1String("s")) {
            emit status(o.value(QStringLiteral("k")).toString(), o.value(QStringLiteral("d")).toString(),
                        qint64(o.value(QStringLiteral("a")).toDouble()), qint64(o.value(QStringLiteral("b")).toDouble()));
        } else if (t == QLatin1String("done") && !m_done) {
            m_done = true;
            Result r;
            r.code = o.value(QStringLiteral("code")).toInt();
            r.reboot = o.value(QStringLiteral("reboot")).toBool() || r.code == 3010;
            r.cancelled = r.code == 1602;
            r.message = o.value(QStringLiteral("message")).toString();
            r.log = o.value(QStringLiteral("log")).toString();
            r.missingModels = fromArray(o.value(QStringLiteral("missing")));
            emit finished(r);
        }
    }
}

void ElevatedEngine::processExited(int code)
{
    if (m_socket && m_socket->bytesAvailable() > 0)
        readLines();
    if (m_done)
        return;
    m_done = true;
    Result r;
    r.code = code == 0 ? 1603 : code; // ohne Abschlussmeldung ist es nie ein Erfolg
    r.cancelled = code == 1602;
    r.message = QStringLiteral("Setup-Prozess beendet (%1)").arg(code);
    emit finished(r);
}

} // namespace vek::setup
