#pragma once

#include "CiCascade.h"

#include <QString>
#include <QStringList>

namespace vek::cisupport {

// Globaler CI-Ordner und Richtlinien der IT (ROKA 07.12.2026), an denselben drei Stellen wie der globale
// Vorlagenordner (TemplateLibrary.h):
//   Windows  HKLM\Software\TANGENTA: GlobalCiFolder, GlobalCiFolderHasPriority (DWORD 1), TrustedCiKeys (Text),
//            RequireSignedCi (DWORD 1)
//   Linux    /etc/tangenta/tangenta.ini, Abschnitt [Ci] mit denselben Schlüsseln
//   macOS    Profil bzw. plist ch.tangenta.Tangenta, Schlüssel auf oberster Ebene
// Rangfolge des Ordners wie bei den Vorlagen: Vorgabe mit Vorrang, Wahl des Benutzers (Optionen global/ci/folder,
// sonst HKCU GlobalCiFolder), Vorgabe ohne Vorrang, sonst der Standardordner.
struct SystemPolicy {
    QString folder;
    bool folderPriority = false;
    QList<QByteArray> trustedKeys;
    bool requireSigned = false;
};
// Eine Datei lesen (ini oder plist); false, wenn sie fehlt
bool readSystemConfig(const QString& file, SystemPolicy* policy);
SystemPolicy systemPolicy();

QString defaultGlobalFolder();
QString globalFolder();
bool globalFolderLocked();
void storeUserGlobalFolder(const QString& folder);
// Vertrauensregel aus den Richtlinien
ci::TrustPolicy trustPolicy();
// Für Tests: Richtlinie ersetzen (leer = wieder aus dem System)
void setPolicyOverride(const std::optional<SystemPolicy>& policy);

// Paket laden und Kette auflösen (globaler Ordner, Vertrauensregel)
ci::Resolved resolveFile(const QString& path);
// Paket des Dokumentverweises: Pfad relativ zum Dokument, absolut, sonst nach Dateiname/Kennung im globalen Ordner
QString findLinkedPackage(const ci::Link& link, const QString& documentFile);
// CI-Pakete im globalen Ordner
QStringList globalPackages();

} // namespace vek::cisupport
