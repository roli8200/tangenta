#include "RemoteDocument.h"
#include "Theme.h"

#include <QAuthenticator>
#include <QCheckBox>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPushButton>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTimer>
#include <QVBoxLayout>

#ifdef Q_OS_WIN
#include <windows.h>
#include <wincred.h>
#endif

namespace vek {

namespace {

std::optional<std::pair<QString, QString>>& testCredentials()
{
    static std::optional<std::pair<QString, QString>> creds;
    return creds;
}

// In-Sitzung gemerkte Anmeldungen (ohne «Merken»): Host -> Benutzer, Passwort
QHash<QString, std::pair<QString, QString>>& sessionCredentials()
{
    static QHash<QString, std::pair<QString, QString>> creds;
    return creds;
}

QString target(const QString& host)
{
    return QStringLiteral("TANGENTA:") + host.toLower();
}

constexpr int kTimeoutMs = 120000;
constexpr int kLockSeconds = 3600;
constexpr int kRefreshMs = 20 * 60 * 1000;

} // namespace

RemoteDocument::RemoteDocument(const QUrl& url, QWidget* ui, QObject* parent)
    : QObject(parent), m_url(url), m_ui(ui), m_net(new QNetworkAccessManager(this)), m_refresh(new QTimer(this))
{
    connect(m_net, &QNetworkAccessManager::authenticationRequired, this, &RemoteDocument::onAuthentication);
    m_refresh->setInterval(kRefreshMs);
    connect(m_refresh, &QTimer::timeout, this, [this] {
        QString error;
        lock(true, &error);
    });
}

RemoteDocument::~RemoteDocument()
{
    release();
}

QUrl RemoteDocument::parseLink(const QString& text)
{
    QString s = text.trimmed();
    // tangenta:ofe|u|<Adresse> (wie ms-word:ofe|u| bzw. vnd.libreoffice.command:ofe|u|), tangenta:<Adresse>
    if (s.startsWith(QLatin1String("tangenta:"), Qt::CaseInsensitive)) {
        s = s.mid(9);
        static const QRegularExpression command(QStringLiteral("^(ofe|ofv|nft)\\|u\\|"), QRegularExpression::CaseInsensitiveOption);
        s.remove(command);
        if (s.startsWith(QLatin1String("//")))
            s = s.mid(2);
    }
    const QUrl url(s, QUrl::StrictMode);
    if (!url.isValid() || url.host().isEmpty())
        return {};
    const QString scheme = url.scheme().toLower();
    if (scheme != QLatin1String("https") && scheme != QLatin1String("http"))
        return {};
    return url;
}

QString RemoteDocument::fileName() const
{
    const QString name = QFileInfo(m_url.path(QUrl::FullyDecoded)).fileName();
    return name.isEmpty() ? QStringLiteral("Dokument.vek") : name;
}

QNetworkReply* RemoteDocument::send(const QByteArray& verb, const QByteArray& body,
                                    const QList<std::pair<QByteArray, QByteArray>>& headers, int* status, QString* error)
{
    QNetworkRequest request(m_url);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      QStringLiteral("TANGENTA/%1 (WebDAV)").arg(QCoreApplication::applicationVersion()));
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setTransferTimeout(kTimeoutMs);
    for (const auto& [name, value] : headers)
        request.setRawHeader(name, value);
    m_authAttempts = 0;
    QNetworkReply* reply = m_net->sendCustomRequest(request, verb, body);
    QEventLoop loop;
    connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec(QEventLoop::ExcludeUserInputEvents);
    *status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (*status == 0 && error)
        *error = reply->errorString();
    else if (*status == 401 && error)
        *error = tr("Anmeldung abgelehnt (Benutzer oder Passwort falsch).");
    else if (*status == 403 && error)
        *error = tr("Keine Berechtigung, dieses Dokument zu ändern.");
    else if (*status == 404 && error)
        *error = tr("Das Dokument gibt es auf dem Server nicht (mehr).");
    else if (*status >= 400 && error)
        *error = tr("Der Server meldet %1 %2.").arg(*status).arg(reply->attribute(QNetworkRequest::HttpReasonPhraseAttribute).toString());
    return reply;
}

void RemoteDocument::onAuthentication(QNetworkReply* reply, QAuthenticator* auth)
{
    const QString host = m_url.host();
    ++m_authAttempts;
    if (testCredentials()) {
        if (m_authAttempts > 1)
            return; // falsch: Anfrage endet mit 401
        auth->setUser(testCredentials()->first);
        auth->setPassword(testCredentials()->second);
        return;
    }
    // Windows-Anmeldung (NTLM/Kerberos, z. B. SharePoint im Haus): erst ohne Angaben, dann nimmt Qt das Konto des
    // angemeldeten Benutzers
    const QByteArray challenge = reply->rawHeader("WWW-Authenticate");
    if (m_authAttempts == 1 && (challenge.contains("Negotiate") || challenge.contains("NTLM")))
        return;
    if (m_authAttempts <= 2) {
        std::optional<std::pair<QString, QString>> saved = sessionCredentials().contains(host)
                                                               ? std::optional(sessionCredentials().value(host))
                                                               : loadCredentials(host);
        if (saved && m_authAttempts == 1) {
            auth->setUser(saved->first);
            auth->setPassword(saved->second);
            return;
        }
    }
    if (!m_ui || m_authAttempts > 4)
        return;
    // Anmeldedialog
    QDialog dialog(m_ui);
    dialog.setObjectName(QStringLiteral("remoteLoginDialog"));
    dialog.setWindowTitle(tr("Anmelden"));
    dialog.setMinimumWidth(420);
    auto* layout = new QVBoxLayout(&dialog);
    auto* text = new QLabel(tr("<b>%1</b> verlangt eine Anmeldung, um «%2» zu öffnen und zu speichern.")
                                .arg(host.toHtmlEscaped(), fileName().toHtmlEscaped()),
                            &dialog);
    text->setWordWrap(true);
    layout->addWidget(text);
    if (m_authAttempts > 1) {
        auto* wrong = new QLabel(tr("Benutzer oder Passwort war falsch."), &dialog);
        wrong->setStyleSheet(QStringLiteral("color: %1;").arg(theme::pick(QColor(0xb0, 0x00, 0x20), theme::color(theme::Ui::Error)).name()));
        layout->addWidget(wrong);
    }
    auto* form = new QFormLayout;
    auto* user = new QLineEdit(&dialog);
    auto* pass = new QLineEdit(&dialog);
    pass->setEchoMode(QLineEdit::Password);
    if (const auto saved = loadCredentials(host))
        user->setText(saved->first);
    form->addRow(tr("Benutzer:"), user);
    form->addRow(tr("Passwort:"), pass);
    layout->addLayout(form);
    auto* hint = new QLabel(tr("Beim ThurWiki: Ihr Benutzername und ein App-Passwort aus Ihrem Profil (nicht Ihr Kontopasswort)."),
                            &dialog);
    hint->setWordWrap(true);
    hint->setStyleSheet(theme::hintStyle());
    layout->addWidget(hint);
    auto* remember = new QCheckBox(tr("Anmeldung auf diesem Computer merken"), &dialog);
    remember->setChecked(true);
    layout->addWidget(remember);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Anmelden"));
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    (user->text().isEmpty() ? user : pass)->setFocus();
    if (dialog.exec() != QDialog::Accepted)
        return;
    auth->setUser(user->text());
    auth->setPassword(pass->text());
    sessionCredentials().insert(host, {user->text(), pass->text()});
    if (remember->isChecked())
        storeCredentials(host, user->text(), pass->text());
}

bool RemoteDocument::lock(bool refresh, QString* error)
{
    int status = 0;
    QList<std::pair<QByteArray, QByteArray>> headers{{"Timeout", "Second-" + QByteArray::number(kLockSeconds)}, {"Depth", "0"}};
    QByteArray body;
    if (refresh) {
        if (m_lockToken.isEmpty())
            return true;
        headers.append(std::pair<QByteArray, QByteArray>("If", "(<" + m_lockToken.toUtf8() + ">)"));
    } else {
        headers.append(std::pair<QByteArray, QByteArray>("Content-Type", "application/xml; charset=utf-8"));
        body = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
               "<D:lockinfo xmlns:D=\"DAV:\"><D:lockscope><D:exclusive/></D:lockscope><D:locktype><D:write/></D:locktype>"
               "<D:owner><D:href>TANGENTA</D:href></D:owner></D:lockinfo>";
    }
    QNetworkReply* reply = send("LOCK", body, headers, &status, error);
    const QByteArray answer = reply->readAll();
    const QByteArray token = reply->rawHeader("Lock-Token");
    reply->deleteLater();
    if (status == 200 || status == 201) {
        if (!refresh) {
            QString t = QString::fromUtf8(token).trimmed();
            if (t.startsWith(QLatin1Char('<')) && t.endsWith(QLatin1Char('>')))
                t = t.mid(1, t.size() - 2);
            if (t.isEmpty()) {
                // Manche Server nennen den Schlüssel nur in der Antwort
                static const QRegularExpression href(QStringLiteral("<[^>]*locktoken>\\s*<[^>]*href>([^<]+)<"));
                t = href.match(QString::fromUtf8(answer)).captured(1).trimmed();
            }
            m_lockToken = t;
            if (!m_lockToken.isEmpty())
                m_refresh->start();
        }
        return true;
    }
    if (status == 423 && !refresh) {
        static const QRegularExpression owner(QStringLiteral("<[^>]*owner>(.*?)</[^>]*owner>"),
                                              QRegularExpression::DotMatchesEverythingOption);
        QString who = owner.match(QString::fromUtf8(answer)).captured(1);
        who.remove(QRegularExpression(QStringLiteral("<[^>]+>")));
        m_lockOwner = who.trimmed();
        m_lockedByOther = true;
        if (error)
            *error = m_lockOwner.isEmpty() ? tr("Das Dokument wird gerade von jemand anderem bearbeitet.")
                                           : tr("Das Dokument wird gerade bearbeitet (%1).").arg(m_lockOwner);
        return false;
    }
    // Server ohne Sperren (405/501): trotzdem bearbeiten, ohne Schutz vor gleichzeitigem Speichern
    if (status == 405 || status == 501)
        return true;
    return false;
}

bool RemoteDocument::open(QString* error, const std::function<bool(const QString& owner)>& askReadOnly)
{
    int status = 0;
    QNetworkReply* reply = send("GET", {}, {}, &status, error);
    const QByteArray data = reply->readAll();
    m_etag = reply->rawHeader("ETag");
    reply->deleteLater();
    if (status != 200)
        return false;
    // Zwischenspeicher: je Adresse ein eigener Ordner, Dateiname wie auf dem Server (Titel, Dateityp)
    const QString base = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/remote/")
                         + QString::fromLatin1(QCryptographicHash::hash(m_url.toString().toUtf8(), QCryptographicHash::Sha1).toHex().left(16));
    QDir().mkpath(base);
    m_localPath = base + QLatin1Char('/') + fileName();
    QFile file(m_localPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate) || file.write(data) != data.size()) {
        if (error)
            *error = tr("Zwischenspeicher nicht beschreibbar: %1").arg(m_localPath);
        return false;
    }
    file.close();
    QString lockError;
    if (!lock(false, &lockError)) {
        if (m_lockedByOther) {
            if (askReadOnly && askReadOnly(m_lockOwner)) {
                m_readOnly = true;
                return true;
            }
            if (error)
                *error = lockError;
            return false;
        }
        if (error)
            *error = tr("Das Dokument liess sich nicht sperren: %1").arg(lockError);
        return false;
    }
    return true;
}

bool RemoteDocument::upload(QString* error)
{
    if (m_readOnly) {
        if (error)
            *error = tr("Das Dokument ist von jemand anderem gesperrt und nur zum Lesen geöffnet.");
        return false;
    }
    QFile file(m_localPath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error)
            *error = tr("Zwischenspeicher nicht lesbar: %1").arg(m_localPath);
        return false;
    }
    const QByteArray data = file.readAll();
    QList<std::pair<QByteArray, QByteArray>> headers{{"Content-Type", "application/octet-stream"}};
    if (!m_lockToken.isEmpty())
        headers.append(std::pair<QByteArray, QByteArray>("If", "(<" + m_lockToken.toUtf8() + ">)"));
    int status = 0;
    QNetworkReply* reply = send("PUT", data, headers, &status, error);
    if (const QByteArray etag = reply->rawHeader("ETag"); !etag.isEmpty())
        m_etag = etag;
    reply->deleteLater();
    if (status == 423 && error)
        *error = tr("Die Sperre ist abgelaufen und jemand anderes bearbeitet das Dokument jetzt. Speichern Sie Ihre Fassung mit «Speichern unter» lokal.");
    if (status == 412 && error)
        *error = tr("Das Dokument wurde inzwischen auf dem Server geändert. Speichern Sie Ihre Fassung mit «Speichern unter» lokal.");
    return status == 200 || status == 201 || status == 204;
}

void RemoteDocument::release()
{
    m_refresh->stop();
    if (m_lockToken.isEmpty())
        return;
    int status = 0;
    QNetworkReply* reply = send("UNLOCK", {}, {{"Lock-Token", "<" + m_lockToken.toUtf8() + ">"}}, &status, nullptr);
    reply->deleteLater();
    m_lockToken.clear();
}

void RemoteDocument::setTestCredentials(const QString& user, const QString& password)
{
    if (user.isEmpty())
        testCredentials().reset();
    else
        testCredentials() = std::pair{user, password};
}

bool RemoteDocument::storeCredentials(const QString& host, const QString& user, const QString& password)
{
#ifdef Q_OS_WIN
    const std::wstring name = target(host).toStdWString();
    const std::wstring account = user.toStdWString();
    const QByteArray secret = password.toUtf8();
    CREDENTIALW cred{};
    cred.Type = CRED_TYPE_GENERIC;
    cred.TargetName = const_cast<LPWSTR>(name.c_str());
    cred.UserName = const_cast<LPWSTR>(account.c_str());
    cred.CredentialBlobSize = DWORD(secret.size());
    cred.CredentialBlob = reinterpret_cast<LPBYTE>(const_cast<char*>(secret.constData()));
    cred.Persist = CRED_PERSIST_LOCAL_MACHINE;
    return CredWriteW(&cred, 0) != FALSE;
#else
    sessionCredentials().insert(host, {user, password});
    return false;
#endif
}

std::optional<std::pair<QString, QString>> RemoteDocument::loadCredentials(const QString& host)
{
#ifdef Q_OS_WIN
    const std::wstring name = target(host).toStdWString();
    PCREDENTIALW cred = nullptr;
    if (!CredReadW(name.c_str(), CRED_TYPE_GENERIC, 0, &cred))
        return std::nullopt;
    const QString user = QString::fromWCharArray(cred->UserName ? cred->UserName : L"");
    const QString pass = QString::fromUtf8(reinterpret_cast<const char*>(cred->CredentialBlob), int(cred->CredentialBlobSize));
    CredFree(cred);
    return std::pair{user, pass};
#else
    if (sessionCredentials().contains(host))
        return sessionCredentials().value(host);
    return std::nullopt;
#endif
}

void RemoteDocument::forgetCredentials(const QString& host)
{
    sessionCredentials().remove(host);
#ifdef Q_OS_WIN
    CredDeleteW(target(host).toStdWString().c_str(), CRED_TYPE_GENERIC, 0);
#endif
}

} // namespace vek
