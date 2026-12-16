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

// Automatisch suchen nur mit Zustimmung (ROKA 16.12.2026, Datenschutz für SignPath): Das Setup bzw. MSI
// (UPDATECHECK=1|0) legt die Wahl für den Rechner ab (perspective::MachinePolicy::updateCheck), sie ist die Vorgabe von
// ws/general/updateCheck. Fehlt sie (ohne unser Setup installiert: tragbar, macOS, Linux) und hat der Benutzer die
// Option nie selbst gesetzt, fragt TANGENTA einmal «Automatisch nach neuen Versionen suchen?» und sucht bis dahin nicht.
bool questionNeeded();
// Die Frage (Ja/Nein, objectName «updateCheckQuestion»); speichert die Antwort und gibt sie zurück
bool askQuestion(QWidget* parent);
// Antwort speichern (Option setzen, gefragt merken)
void storeAnswer(bool yes);
// Beim Start suchen? (gefragt bzw. Vorgabe des Rechners, und die Option ist ein)
bool automaticCheck();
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
