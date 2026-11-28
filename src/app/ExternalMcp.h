#pragma once

#include <QObject>
#include <QString>

class QMainWindow;

namespace vek {

class AiTools;
class Canvas;
class Editor;
class McpServer;

// MCP-Schnittstelle für externe Programme (Claude Code, Claude Desktop, eigene Agenten): ein fester
// Port auf 127.0.0.1 mit einem dauerhaften Schlüssel (Extras > Optionen > Global > MCP), oder für eine
// Sitzung über den Startparameter --mcp[=PORT]. Adresse und Schlüssel stehen zusätzlich in
// mcp.json im Einstellungsordner, damit Skripte und der Claude-Skill sie finden.
class ExternalMcp final : public QObject {
    Q_OBJECT

public:
    ExternalMcp(Editor& editor, Canvas& canvas, QMainWindow* window, QObject* parent = nullptr);
    ~ExternalMcp() override;

    // Optionen übernehmen (starten, anhalten, Port/Schlüssel wechseln)
    void apply();
    // Startparameter: unabhängig von der Option einschalten; port 0 = Port aus den Optionen
    void forceOn(int port);
    bool running() const;
    QString url() const;
    QString token() const;
    QString error() const { return m_error; }
    // Datei mit Adresse und Schlüssel (für Skripte)
    static QString discoveryFile();
    // Befehl, der TANGENTA in Claude Code einträgt
    static QString claudeCommand(const QString& url, const QString& token);
    // Schlüssel erzeugen (Base64url, 32 Bytes Zufall)
    static QString newToken();
    // Claude-Skill nach ~/.claude/skills/tangenta/SKILL.md schreiben
    static bool installSkill(QString* path = nullptr, QString* error = nullptr);

signals:
    void stateChanged();

private:
    void writeDiscovery() const;

    Editor& m_editor;
    AiTools* m_tools = nullptr;
    McpServer* m_server = nullptr;
    int m_forcedPort = -1; // -1 = nicht per Startparameter
    int m_port = 0;
    QString m_token;
    QString m_error;
};

} // namespace vek
