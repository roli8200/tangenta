#pragma once

#include "BundledFontIndex.h"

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

enum class Scope { Machine, User };

// Ordner mit fonts-index.json; leer, wenn keine Schriften mitgeliefert sind. TANGENTA_FONTS_DIR ersetzt ihn (Tests).
// Familien, Kategorien und FONTS=-Angaben: BundledFontIndex.h
QString folder();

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
// Auswahl nach FONTS= (familiesForSpec): All, None, Recommended, Gruppen «Sans,Serif,…», Familiennamen oder @Datei;
// Default (und leer) = All, solange in diesem Bereich noch nie gewählt wurde
QList<Face> select(const QList<Family>& all, const QString& spec, Scope scope);

// Darf dieser Prozess für alle Benutzer installieren (Windows: erhöhte Rechte)?
bool canInstallForAllUsers();

// Befehlszeile (vor dem Aufbau der Oberfläche, auch als SYSTEM aus dem MSI):
//   --install-fonts SPEC [--user]   still installieren (SPEC wie FONTS=, auch Familiennamen und @Datei)
//   --remove-fonts                  alles von TANGENTA Installierte entfernen (Deinstallation)
//   --apply-fonts DATEI             Auswahl aus dem Dialog (JSON) mit erhöhten Rechten ausführen
// Rückgabe: Exitcode, -1 = kein Schriftenbefehl
int runCommandLine(const QStringList& args);

// TANGENTA selbst: Familien eines Dokuments, die mitgeliefert, aber nicht installiert sind, für das Programm laden
// (Vorlagen sehen richtig aus, auch wenn ihre Schriften nicht gewählt wurden). Anzahl geladener Schnitte.
int loadForDocument(const QSet<QString>& families);

} // namespace vek::bundledfonts
