#include "UpdateCheck.h"

#include "Language.h"
#include "Options.h"
#include "Perspective.h"

#include <QApplication>
#include <QDesktopServices>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPushButton>
#include <QSettings>
#include <QUrl>

namespace vek {

namespace update {

int compareVersions(const QString& a, const QString& b)
{
    auto parts = [](QString v) {
        v = v.trimmed();
        if (v.startsWith(QLatin1Char('v')) || v.startsWith(QLatin1Char('V')))
            v.remove(0, 1);
        QList<int> out;
        for (const QString& p : v.split(QLatin1Char('.')))
            out << p.toInt();
        return out;
    };
    const QList<int> x = parts(a), y = parts(b);
    for (int i = 0; i < std::max(x.size(), y.size()); ++i) {
        const int u = i < x.size() ? x[i] : 0, w = i < y.size() ? y[i] : 0;
        if (u != w)
            return u < w ? -1 : 1;
    }
    return 0;
}

QString downloadPage(const QString& language)
{
    const QString lang = language.left(2);
    if (lang == QLatin1String("de"))
        return QStringLiteral("https://tangenta.ch/download.html");
    if (lang == QLatin1String("fr") || lang == QLatin1String("it"))
        return QStringLiteral("https://tangenta.ch/%1/download.html").arg(lang);
    return QStringLiteral("https://tangenta.ch/en/download.html");
}

namespace {
const QString kOption = QStringLiteral("ws/general/updateCheck");
const QString kAsked = QStringLiteral("updates/asked");
} // namespace

bool questionNeeded()
{
    if (perspective::machinePolicy().updateCheck)
        return false; // beim Installieren gewählt
    const QSettings settings;
    // schon gefragt, oder die Option selbst umgestellt (Optionen speichert nur Abweichungen)
    return !settings.value(kAsked).toBool() && !settings.contains(QStringLiteral("options/") + kOption);
}

void storeAnswer(bool yes)
{
    QSettings().setValue(kAsked, true);
    Options::instance().set(kOption, yes);
    // gleich der Vorgabe: ausdrücklich ablegen, damit eine spätere Vorgabe des Rechners die Antwort nicht ändert
    QSettings().setValue(QStringLiteral("options/") + kOption, yes);
}

bool askQuestion(QWidget* parent)
{
    QMessageBox box(QMessageBox::Question, UpdateChecker::tr("Nach neuen Versionen suchen"),
                    UpdateChecker::tr("Automatisch nach neuen Versionen suchen?"), QMessageBox::Yes | QMessageBox::No, parent);
    box.setObjectName(QStringLiteral("updateCheckQuestion"));
    box.setInformativeText(UpdateChecker::tr("TANGENTA fragt dann nach dem Start bei GitHub (api.github.com), ob es eine neuere "
                                             "Version gibt, und sendet dabei nur die Programmversion. Sie können das später unter "
                                             "Extras > Optionen > Arbeitsbereich > Allgemein ändern."));
    box.setDefaultButton(QMessageBox::Yes);
    const bool yes = box.exec() == QMessageBox::Yes;
    storeAnswer(yes);
    return yes;
}

bool automaticCheck()
{
    return !questionNeeded() && Options::instance().flag(kOption);
}

} // namespace update

UpdateChecker::UpdateChecker(QWidget* window) : QObject(window), m_window(window) {}

void UpdateChecker::check(bool manual)
{
    if (m_busy)
        return;
    m_busy = true;
    if (!m_net)
        m_net = new QNetworkAccessManager(this);
    QNetworkRequest request{QUrl(QStringLiteral("https://api.github.com/repos/roli8200/tangenta/releases/latest"))};
    request.setRawHeader("Accept", "application/vnd.github+json");
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("TANGENTA/%1").arg(QApplication::applicationVersion()));
    request.setTransferTimeout(15000);
    QNetworkReply* reply = m_net->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, manual] {
        reply->deleteLater();
        m_busy = false;
        if (reply->error() != QNetworkReply::NoError) {
            emit checked(QString(), false);
            if (manual && m_window)
                QMessageBox::warning(m_window, tr("Nach neuer Version suchen"),
                                     tr("Die Abfrage bei GitHub ging nicht: %1").arg(reply->errorString()));
            return;
        }
        handleReply(reply->readAll(), manual);
    });
}

void UpdateChecker::handleReply(const QByteArray& body, bool manual)
{
    const QJsonObject release = QJsonDocument::fromJson(body).object();
    const QString latest = release.value(QStringLiteral("tag_name")).toString().remove(0, 1);
    if (latest.isEmpty() || release.value(QStringLiteral("draft")).toBool()) {
        emit checked(QString(), false);
        return;
    }
    const QString current = QApplication::applicationVersion();
    const bool newer = !current.isEmpty() && update::compareVersions(latest, current) > 0;
    emit checked(latest, newer);
    QSettings settings;
    const QString skipped = settings.value(QStringLiteral("updates/skipped")).toString();
    if (!m_window || (!newer && !manual) || (newer && !manual && skipped == latest))
        return;
    if (!newer) {
        QMessageBox::information(m_window, tr("Nach neuer Version suchen"),
                                 tr("TANGENTA %1 ist die neueste Version.").arg(current));
        return;
    }
    QMessageBox box(QMessageBox::Information, tr("Neue Version"),
                    tr("TANGENTA %1 ist erschienen. Sie verwenden Version %2.").arg(latest, current), QMessageBox::NoButton,
                    m_window);
    box.setInformativeText(tr("Auf der Download-Seite stehen die Pakete für Windows, macOS und Linux und die Neuerungen."));
    QPushButton* open = box.addButton(tr("Zur Download-Seite"), QMessageBox::AcceptRole);
    QPushButton* skip = box.addButton(tr("Diese Version überspringen"), QMessageBox::DestructiveRole);
    box.addButton(tr("Später"), QMessageBox::RejectRole);
    box.setDefaultButton(open);
    box.exec();
    if (box.clickedButton() == open)
        QDesktopServices::openUrl(QUrl(update::downloadPage(activeLanguage())));
    else if (box.clickedButton() == skip)
        settings.setValue(QStringLiteral("updates/skipped"), latest);
}

} // namespace vek
