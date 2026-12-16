#pragma once

#include "SetupPlan.h"

#include <QString>

namespace vek::setup::sys {

// Altes Burn-Setup (bis 0.94): UpgradeCode des Bundles, damit das neue Setup dessen Eintrag in «Apps» ablöst
inline const char* legacyBundleUpgradeCode() { return "{B4D7E2A9-1F53-4C8E-A0B6-5E9D3C71F2A8}"; }

// Was ist installiert? (nur lesen: Windows Installer, HKLM\Software\TANGENTA, «Apps»). Für Probeläufe und Tests
// ersetzt TANGENTA_SETUP_FAKE_INSTALLED=<Version>[;legacy] den Befund.
InstalledState detect(const Manifest& manifest);
// -1, 0, 1 wie strcmp, Teile numerisch («0.95» > «0.94.1»)
int compareVersions(const QString& a, const QString& b);
// Freier Platz auf dem Laufwerk des Pfads (auch wenn der Ordner noch nicht existiert); -1 = unbekannt
qint64 freeBytes(const QString& path);
// Wurzel des Laufwerks («C:/»)
QString driveRoot(const QString& path);
QString systemRoot();
// Eine Grafikkarte (auch im Prozessor), keine Software-Grafik: DirectML lohnt sich
bool hardwareGpu();
// Läuft TANGENTA (tangenta.exe) gerade?
bool programRunning();
bool isElevated();
// Sprachen der Windows-Oberfläche (GetUserPreferredUILanguages), z.B. «de-CH»
QStringList uiLanguages();
// PendingFileRenameOperations (Paare Quelle/Ziel, «\??\»-Pfade) ohne die Löschaufträge für den Ordner und seinen
// Inhalt; Umbenennungen und Löschaufträge anderer Pfade bleiben, wie sie sind
QStringList withoutPendingDeletes(const QStringList& operations, const QString& folder);
// Löschaufträge für den Ordner beim nächsten Neustart zurücknehmen (Registry, braucht Administratorrechte)
void cancelPendingDeletes(const QString& folder);

} // namespace vek::setup::sys
