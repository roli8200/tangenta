#include "SingleInstance.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QLocalServer>
#include <QLocalSocket>
#include <QThread>
#include <QUrl>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace vek {

namespace {
const char kHello[] = "TANGENTA-PID ";

// Eine Zeile (bis \n) vom Socket lesen, höchstens timeoutMs warten
bool readLine(QLocalSocket& s, QByteArray* line, int timeoutMs)
{
    QByteArray buf;
    while (!buf.contains('\n')) {
        if (s.bytesAvailable() == 0 && !s.waitForReadyRead(timeoutMs))
            return false;
        buf += s.readAll();
    }
    *line = buf.left(buf.indexOf('\n'));
    return true;
}
} // namespace

QString SingleInstance::serverNameFor(const QString& exePath, const QString& user)
{
    QString canon = QFileInfo(exePath).canonicalFilePath();
    if (canon.isEmpty())
        canon = QFileInfo(exePath).absoluteFilePath();
    const QByteArray key = (QDir::cleanPath(canon).toLower() + QLatin1Char('|') + user.toLower()).toUtf8();
    return QStringLiteral("tangenta-") + QString::fromLatin1(QCryptographicHash::hash(key, QCryptographicHash::Sha1).toHex().left(16));
}

QString SingleInstance::defaultServerName()
{
    QString user = qEnvironmentVariable("USERNAME");
    if (user.isEmpty())
        user = qEnvironmentVariable("USER");
    return serverNameFor(QCoreApplication::applicationFilePath(), user);
}

bool SingleInstance::parseArguments(const QStringList& args, const QString& workDir, QStringList* files)
{
    files->clear();
    for (const QString& a : args) {
        if (a.startsWith(QLatin1String("--")) || a == QLatin1String("-h") || a == QLatin1String("/?"))
            return false; // --mcp, --startup-trace, --fonts-dialog, --new-instance …: bewusst ein eigenes Programm
        if (a.startsWith(QLatin1String("tangenta:"), Qt::CaseInsensitive)) {
            files->append(a);
            continue;
        }
        const QString local = a.startsWith(QLatin1String("file://")) ? QUrl(a).toLocalFile() : a;
        if (local.isEmpty())
            continue;
        files->append(QDir::cleanPath(QDir(workDir).absoluteFilePath(local)));
    }
    return true;
}

SingleInstance::SingleInstance(const QString& serverName, QObject* parent)
    : QObject(parent)
    , m_name(serverName)
{
    m_retry.setSingleShot(true);
    m_retry.setInterval(200);
    connect(&m_retry, &QTimer::timeout, this, &SingleInstance::flush);
}

SingleInstance::~SingleInstance()
{
    if (m_server)
        m_server->close();
}

bool SingleInstance::listening() const
{
    return m_server && m_server->isListening();
}

SingleInstance::ForwardResult SingleInstance::forward(const QStringList& files, int timeoutMs) const
{
    QLocalSocket socket;
    socket.connectToServer(m_name);
    if (!socket.waitForConnected(timeoutMs))
        return ForwardResult::NoInstance;
    QByteArray line;
    if (!readLine(socket, &line, timeoutMs) || !line.startsWith(kHello))
        return ForwardResult::NoAnswer;
#ifdef Q_OS_WIN
    // Die laufende Instanz darf uns zuliebe das Fenster nach vorne holen
    if (const DWORD pid = line.mid(int(sizeof(kHello)) - 1).toUInt())
        AllowSetForegroundWindow(pid);
#endif
    QJsonArray list;
    for (const QString& f : files)
        list.append(f);
    socket.write(QJsonDocument(QJsonObject{{QStringLiteral("files"), list}}).toJson(QJsonDocument::Compact) + '\n');
    if (!socket.waitForBytesWritten(timeoutMs))
        return ForwardResult::NoAnswer;
    // Bestätigung abwarten, damit nichts verloren geht, wenn dieser Prozess sofort endet
    readLine(socket, &line, timeoutMs);
    socket.disconnectFromServer();
    return ForwardResult::Forwarded;
}

SingleInstance::Role SingleInstance::start(const QStringList& files, int timeoutMs)
{
    if (!m_server) {
        m_server = new QLocalServer(this);
        m_server->setSocketOptions(QLocalServer::UserAccessOption);
        connect(m_server, &QLocalServer::newConnection, this, &SingleInstance::onConnection);
    }
    // Gleichzeitige Starts: wer zuerst hört, ist die Instanz; die anderen verbinden sich (kurze Wiederholschleife)
    for (int attempt = 0; attempt < 40; ++attempt) {
        const ForwardResult r = forward(files, timeoutMs);
        if (r == ForwardResult::Forwarded)
            return Role::Forwarded;
        if (r == ForwardResult::NoAnswer)
            return Role::Standalone; // hängende Instanz: normal starten
        // Unter Windows können mehrere Server denselben Pipe-Namen belegen: wer die Sperrdatei hält, ist die Instanz
        // (QLockFile räumt auch die Sperre eines abgestürzten Prozesses weg)
        if (!m_lock) {
            m_lock = std::make_unique<QLockFile>(QDir::temp().absoluteFilePath(m_name + QStringLiteral(".lock")));
            m_lock->setStaleLockTime(0); // nie nach Zeit, nur wenn der Prozess nicht mehr lebt
        }
        if (m_lock->tryLock(0)) {
            QLocalServer::removeServer(m_name); // verwaister Socket nach einem Absturz (Linux)
            if (m_server->listen(m_name))
                return Role::Primary;
            m_lock->unlock();
        }
        QThread::msleep(50);
    }
    return Role::Standalone;
}

void SingleInstance::onConnection()
{
    while (QLocalSocket* socket = m_server->nextPendingConnection()) {
        connect(socket, &QLocalSocket::disconnected, socket, &QObject::deleteLater);
        socket->write(QByteArray(kHello) + QByteArray::number(qulonglong(QCoreApplication::applicationPid())) + '\n');
        auto* buffer = new QByteArray;
        connect(socket, &QObject::destroyed, socket, [buffer] { delete buffer; });
        connect(socket, &QLocalSocket::readyRead, this, [this, socket, buffer] {
            *buffer += socket->readAll();
            const int end = buffer->indexOf('\n');
            if (end < 0)
                return;
            QStringList files;
            const QJsonArray list = QJsonDocument::fromJson(buffer->left(end)).object().value(QStringLiteral("files")).toArray();
            for (const QJsonValue& v : list)
                files << v.toString();
            buffer->clear();
            socket->write("ok\n");
            socket->flush();
            m_queue.append(files);
            flush();
        });
    }
}

void SingleInstance::setReady(bool ready)
{
    m_ready = ready;
    flush();
}

void SingleInstance::flush()
{
    // Nie verschachtelt ausliefern (eine Datei kann einen Dialog öffnen, dessen Ereignisschleife neue Anfragen annimmt)
    if (!m_ready || m_delivering)
        return;
    while (!m_queue.isEmpty()) {
        if (m_busy && m_busy()) {
            if (!m_waitingAnnounced)
                emit waiting(); // nur einmal je Wartezeit
            m_waitingAnnounced = true;
            m_retry.start(); // Dialog offen: später nochmals
            return;
        }
        const QStringList files = m_queue.takeFirst();
        m_delivering = true;
        emit requested(files);
        m_delivering = false;
    }
    m_waitingAnnounced = false;
}

} // namespace vek
