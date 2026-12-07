#pragma once

#include <QList>
#include <QSet>
#include <QString>
#include <QStringList>

#include <functional>

namespace vek::bundledfonts {

// Mitgelieferte Schriften (ROKA 06.12.2026):Das Windows-Setup kopiert alle Schriften samt
// fonts-index.json (tools/fonts/fetch_fonts.py) nach <Programmordner>/fonts. Installiert werden nur die gewählten:
// im Dialog Extras > Schriften installieren (vom Setup am Ende geöffnet) oder still mit FONTS=… beim Setup.
// Windows installiert die Schriften selbst (Shell-Befehl «Installieren» bzw. «Für alle Benutzer installieren»,
// ROKA 06.12.). Was TANGENTA installiert hat, steht in Software\TANGENTA\InstalledFonts (HKLM bzw. HKCU); nur das
// wird wieder entfernt (RemoveFontResource, Eintrag, Datei: still geht das über die Shell nicht). Schriften, die schon anders im System sind, bleiben unangetastet.

struct Face {
    QString family;
    QString style;
    QString label; // Schnitt innerhalb der Familie (z.B. «Condensed Black Italic»)
    QString fullName;
    QString kind; // TrueType oder OpenType (Name des Registry-Werts «<Voller Name> (<kind>)»)
    QString file; // relativ zum Schriftenordner
    QString license;
    QString category;
    qint64 bytes = 0;
};

struct Family {
    QString name;
    QString category;
    QString license;
    QList<Face> faces;
    qint64 bytes = 0;
};

enum class Scope { Machine, User };

// Ordner mit fonts-index.json; leer, wenn keine Schriften mitgeliefert sind. TANGENTA_FONTS_DIR ersetzt ihn (Tests).
QString folder();
// Familien nach Kategorie und Name sortiert; Windows-Familien wie «Barlow Black» gehören zu «Barlow» (Liste
// fonts-approved.json im Schriftenordner, sonst der Name aus dem Index)
QList<Family> families(const QString& folder);
// Reihenfolge der Kategorien im Index (san, ser, dis, hand, tech, dek, hist) und ihr Schlüssel für FONTS=
QStringList categories();
QString categoryKey(const QString& category);

enum class State {
    Missing,   // nicht installiert
    Installed, // von TANGENTA installiert (scope sagt wo)
    Present,   // anderweitig im System vorhanden: wird weder installiert noch entfernt
};
struct FaceState {
    State state = State::Missing;
    Scope scope = Scope::Machine;
};
FaceState state(const Face& face);
// Registry neu lesen (nach Änderungen durch einen anderen Prozess)
void refresh();

// Wurde für diesen Bereich schon gewählt (Dialog oder Setup)? Dann installiert FONTS=Default nichts mehr.
bool chosen(Scope scope);

struct Result {
    int installed = 0;
    int removed = 0;
    int skipped = 0;
    QStringList errors;
};
// Fortschritt beim Installieren: erledigt, gesamt
using Progress = std::function<void(int, int)>;
// Schnitte installieren bzw. entfernen (entfernt nur von TANGENTA installierte) und die Wahl als getroffen markieren
Result apply(const QList<Face>& install, const QList<Face>& remove, Scope scope, const QString& folder, const Progress& progress = {});
// Alle von TANGENTA installierten Schnitte eines Bereichs entfernen (Deinstallation)
Result removeAll(Scope scope);
// Auswahl nach FONTS=: All, None, Default (All, solange noch nie gewählt wurde) oder Kategorien «Sans,Serif,…»
QList<Face> select(const QList<Family>& all, const QString& spec, Scope scope);

// Darf dieser Prozess für alle Benutzer installieren (Windows: erhöhte Rechte)?
bool canInstallForAllUsers();

// Befehlszeile (vor dem Aufbau der Oberfläche, auch als SYSTEM aus dem MSI):
//   --install-fonts SPEC [--user]   still installieren (SPEC wie FONTS=)
//   --remove-fonts                  alles von TANGENTA Installierte entfernen (Deinstallation)
//   --apply-fonts DATEI             Auswahl aus dem Dialog (JSON) mit erhöhten Rechten ausführen
// Rückgabe: Exitcode, -1 = kein Schriftenbefehl
int runCommandLine(const QStringList& args);

// TANGENTA selbst: Familien eines Dokuments, die mitgeliefert, aber nicht installiert sind, für das Programm laden
// (Vorlagen sehen richtig aus, auch wenn ihre Schriften nicht gewählt wurden). Anzahl geladener Schnitte.
int loadForDocument(const QSet<QString>& families);

} // namespace vek::bundledfonts
