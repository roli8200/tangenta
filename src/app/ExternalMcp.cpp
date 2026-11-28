#include "ExternalMcp.h"

#include "AiTools.h"
#include "McpServer.h"
#include "Options.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QStandardPaths>

namespace vek {

ExternalMcp::ExternalMcp(Editor& editor, Canvas& canvas, QMainWindow* window, QObject* parent)
    : QObject(parent), m_editor(editor)
{
    m_tools = new AiTools(editor, canvas, window, this);
    connect(&Options::instance(), &Options::changed, this, &ExternalMcp::apply);
    apply();
}

ExternalMcp::~ExternalMcp()
{
    // Datei entfernen: die Adresse gilt nicht mehr
    if (running())
        QFile::remove(discoveryFile());
}

QString ExternalMcp::newToken()
{
    QByteArray random(32, Qt::Uninitialized);
    for (char& c : random)
        c = char(QRandomGenerator::system()->bounded(256));
    return QString::fromLatin1(random.toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals));
}

void ExternalMcp::forceOn(int port)
{
    m_forcedPort = std::max(0, port);
    apply();
}

void ExternalMcp::apply()
{
    Options& o = Options::instance();
    const bool on = m_forcedPort >= 0 || o.flag(QStringLiteral("global/mcp/enabled"));
    const int port = m_forcedPort > 0 ? m_forcedPort : std::clamp(o.integer(QStringLiteral("global/mcp/port")), 1024, 65535);
    QString token = o.text(QStringLiteral("global/mcp/token"));
    if (on && token.isEmpty()) {
        token = newToken();
        o.set(QStringLiteral("global/mcp/token"), token); // löst apply() erneut aus
        return;
    }
    const bool same = running() == on && (!on || (port == m_port && token == m_token));
    if (same)
        return;
    if (m_server) {
        m_server->deleteLater();
        m_server = nullptr;
        QFile::remove(discoveryFile());
    }
    m_error.clear();
    m_port = port;
    m_token = token;
    if (on) {
        m_server = new McpServer(*m_tools, [] { return Options::instance().flag(QStringLiteral("global/mcp/write")); }, this);
        m_server->setToken(token);
        if (!m_server->start(quint16(port))) {
            m_error = tr("Port %1 ist belegt (läuft TANGENTA schon?).").arg(port);
            m_server->deleteLater();
            m_server = nullptr;
        } else {
            writeDiscovery();
        }
    }
    emit stateChanged();
}

bool ExternalMcp::running() const
{
    return m_server && m_server->running();
}

QString ExternalMcp::url() const
{
    return running() ? m_server->url() : QString();
}

QString ExternalMcp::token() const
{
    return m_token;
}

QString ExternalMcp::discoveryFile()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation)).filePath(QStringLiteral("mcp.json"));
}

void ExternalMcp::writeDiscovery() const
{
    QDir().mkpath(QFileInfo(discoveryFile()).absolutePath());
    QFile f(discoveryFile());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return;
    f.write(QJsonDocument(QJsonObject{{QStringLiteral("url"), url()}, {QStringLiteral("token"), m_token},
                                      {QStringLiteral("write"), Options::instance().flag(QStringLiteral("global/mcp/write"))}})
                .toJson());
    f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
}

QString ExternalMcp::claudeCommand(const QString& url, const QString& token)
{
    return QStringLiteral("claude mcp add --transport http tangenta %1 --header \"Authorization: Bearer %2\"").arg(url, token);
}

bool ExternalMcp::installSkill(QString* path, QString* error)
{
    const QString dir = QDir::homePath() + QStringLiteral("/.claude/skills/tangenta");
    if (!QDir().mkpath(dir)) {
        if (error)
            *error = tr("Der Ordner %1 lässt sich nicht anlegen.").arg(QDir::toNativeSeparators(dir));
        return false;
    }
    QFile in(QStringLiteral(":/claude-skill/SKILL.md"));
    QFile out(dir + QStringLiteral("/SKILL.md"));
    if (!in.open(QIODevice::ReadOnly) || !out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (error)
            *error = tr("%1 lässt sich nicht schreiben.").arg(QDir::toNativeSeparators(out.fileName()));
        return false;
    }
    out.write(in.readAll());
    if (path)
        *path = out.fileName();
    return true;
}

} // namespace vek
