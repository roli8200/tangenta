#pragma once

#include <QObject>
#include <QPointer>
#include <QString>

class QNetworkAccessManager;
class QWidget;

namespace vek {

// Hinweis auf neue Versionen: fragt die neueste Veröffentlichung auf GitHub ab (ohne Kennung,
// nur die öffentliche Release-Liste) und zeigt einen Hinweis mit Link zur Download-Seite.
// Beim Start abschaltbar (Optionen > Arbeitsbereich > Allgemein); eine übersprungene Version
// meldet sich nicht wieder.
namespace update {
// -1: a älter als b, 0 gleich, 1 neuer; «v0.92», «0.92.1» und «0.93» werden numerisch verglichen
int compareVersions(const QString& a, const QString& b);
// Download-Seite von tangenta.ch in der Sprache der Oberfläche
QString downloadPage(const QString& language);
} // namespace update

class UpdateChecker : public QObject {
    Q_OBJECT

public:
    explicit UpdateChecker(QWidget* window);
    // manual: auch «aktuell» und Fehler melden, übersprungene Versionen trotzdem zeigen
    void check(bool manual);
    // Für Tests: Antwort der GitHub-API auswerten wie nach dem Abruf
    void handleReply(const QByteArray& body, bool manual);

signals:
    // Ergebnis (auch für Tests): neueste Version, leer bei Fehler
    void checked(const QString& latest, bool newer);

private:
    QPointer<QWidget> m_window;
    QNetworkAccessManager* m_net = nullptr;
    bool m_busy = false;
};

} // namespace vek
