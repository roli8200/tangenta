#pragma once

#include <QObject>
#include <QString>
#include <QUrl>

#include <functional>
#include <optional>

class QAuthenticator;
class QNetworkAccessManager;
class QNetworkReply;
class QTimer;
class QWidget;

namespace vek {

// Dokument direkt aus einem Wiki, SharePoint-Server oder anderem WebDAV-Speicher bearbeiten (ROKA 03.12.):
// Herunterladen in einen Zwischenspeicher, für die Dauer der Bearbeitung sperren (WebDAV LOCK, wird alle 20 Minuten
// verlängert), Speichern lädt mit dem Sperrschlüssel zurück (PUT; ThurWiki legt daraus eine neue Fassung an),
// Schliessen entsperrt. Anmeldung: Windows-Anmeldung (NTLM/Kerberos), sonst Benutzer und Passwort bzw. App-Passwort,
// auf Wunsch im Anmeldespeicher des Systems gemerkt.
//
// Links wie bei Office/LibreOffice: tangenta:ofe|u|https://wiki.example.ch/dav/...  (auch tangenta:https://… und
// die Adresse allein).
class RemoteDocument : public QObject {
    Q_OBJECT

public:
    explicit RemoteDocument(const QUrl& url, QWidget* ui, QObject* parent = nullptr);
    ~RemoteDocument() override;

    // Link aus Befehlszeile, Browser oder Eingabe; ungültig, wenn es keiner ist
    static QUrl parseLink(const QString& text);
    static bool isLink(const QString& text) { return parseLink(text).isValid(); }

    QUrl url() const { return m_url; }
    // Datei im Zwischenspeicher (Name wie auf dem Server)
    QString localPath() const { return m_localPath; }
    QString fileName() const;
    bool locked() const { return !m_lockToken.isEmpty(); }
    // Von jemand anderem gesperrt: nur lesen
    bool readOnly() const { return m_readOnly; }
    QString lockOwner() const { return m_lockOwner; }

    // Herunterladen und sperren; false mit Fehlertext. askReadOnly fragt bei fremder Sperre, ob nur gelesen werden soll.
    bool open(QString* error, const std::function<bool(const QString& owner)>& askReadOnly = {});
    // Zwischenspeicher-Datei zurückladen
    bool upload(QString* error);
    // Sperre aufheben (beim Schliessen); danach nicht mehr verwenden
    void release();

    // Für Tests und Skripte: feste Anmeldung statt Rückfrage
    static void setTestCredentials(const QString& user, const QString& password);
    // Anmeldespeicher des Systems (Windows: Anmeldeinformationsverwaltung, Ziel «TANGENTA:<Host>»)
    static bool storeCredentials(const QString& host, const QString& user, const QString& password);
    static std::optional<std::pair<QString, QString>> loadCredentials(const QString& host);
    static void forgetCredentials(const QString& host);

private:
    QNetworkReply* send(const QByteArray& verb, const QByteArray& body, const QList<std::pair<QByteArray, QByteArray>>& headers,
                        int* status, QString* error);
    bool lock(bool refresh, QString* error);
    void onAuthentication(QNetworkReply* reply, QAuthenticator* auth);

    QUrl m_url;
    QWidget* m_ui = nullptr;
    QNetworkAccessManager* m_net = nullptr;
    QTimer* m_refresh = nullptr;
    QString m_localPath;
    QString m_lockToken;
    QString m_lockOwner;
    QByteArray m_etag;
    bool m_readOnly = false;
    bool m_lockedByOther = false;
    int m_authAttempts = 0;
};

} // namespace vek
