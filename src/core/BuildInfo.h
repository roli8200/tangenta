#pragma once

#include <QString>

namespace vek {

// Baunummer (ROKA 18.12.2026): fortlaufende Zählung seit Beginn von TANGENTA (CMakeLists.txt: VEK_BUILD_NUMBER, Datei
// BUILD_NUMBER oder git rev-list --count HEAD), auch 4. Feld der Dateiversion unter Windows. 0 = unbekannt.
int buildNumber();
// «0.95 Build 673»; ohne Baunummer nur die Version
QString versionWithBuild(const QString& version);
// Name der Ausgabe (CMakeLists.txt: VEK_RELEASE_NAME, für 0.95 «Christmas Release»): Eigenname, nie übersetzt; leer = keiner
QString releaseName();
// «0.95 Build 673 · Christmas Release» («Über TANGENTA»); ohne Namen wie versionWithBuild
QString versionWithRelease(const QString& version, const QString& name = releaseName());

} // namespace vek
