#pragma once

#include <QImage>
#include <QList>
#include <QString>
#include <QStringList>

namespace vek {

class Canvas;
class Editor;

// Vorlagenordner (ROKA 03.12.2026): ein globaler für alle Benutzer (mitgelieferte und Firmenvorlagen, vom Setup
// befüllt) und ein lokaler je Benutzer (eigene Vorlagen). Beide in den Optionen einstellbar; den globalen kann die IT
// unter Windows auch mit HKLM\Software\TANGENTA GlobalTemplateFolder vorgeben (z. B. ein Netzlaufwerk).
// Kategorien sind die Unterordner der ersten Ebene; Vorlagen direkt im Ordner gehören zu «Allgemein».
// Sprachordner (ROKA 07.12.2026): Heisst ein Unterordner der ersten Ebene genau wie eine Sprache der Oberfläche (de, en,
// fr, it, es, pt, zh), enthält er die Vorlagen dieser Sprache mit ihren Kategorien (<Ordner>/fr/Cartes-de-visite/…).
// Gezeigt wird nur ein Sprachordner: der der Oberflächensprache, sonst en, sonst de, sonst der erste. Die übrigen
// Unterordner bleiben Kategorien (von der IT direkt dazugelegte Vorlagen erscheinen weiter).
struct TemplateInfo {
    QString path;
    QString title;    // «title» aus manifest.json, sonst der Dateiname ohne Endung, Bindestriche als Leerzeichen
    QString category; // Unterordner bzw. «Allgemein»
    bool own = false; // aus dem lokalen Ordner
};

namespace templates {

// Eingestellter bzw. vorgegebener Ordner. Rangfolge des globalen Ordners (ROKA 03.12.):
//  1. HKLM\Software\TANGENTA GlobalTemplateFolder, wenn GlobalTemplateFolderHasPriority = 1 (Gruppenrichtlinie)
//  2. Wahl des Benutzers: Optionen (global/templates/global), sonst HKCU\Software\TANGENTA GlobalTemplateFolder
//  3. HKLM GlobalTemplateFolder ohne Vorrang (vom Setup geschrieben), sonst die Vorgabe
// Lokaler Ordner: Optionen (global/templates/local), sonst HKCU\Software\TANGENTA LocalTemplateFolder, sonst die Vorgabe
QString globalFolder();
// Rangfolge ohne Registry (für Tests): machine = HKLM-Wert, priority = HasPriority, user = Wahl des Benutzers
QString resolveGlobalFolder(const QString& machine, bool priority, const QString& user, const QString& fallback);
// Vorgabe der IT ausserhalb von Windows (ROKA 04.12.): Linux /etc/tangenta/tangenta.ini ([Templates]
// GlobalTemplateFolder=..., GlobalTemplateFolderHasPriority=1 als Vorgabe), Mac das Profil bzw. die plist
// ch.tangenta.Tangenta unter /Library/Managed Preferences bzw. /Library/Preferences. Ohne Datei bleibt der Ordner
// frei wählbar (die Pakete legen nur das leere Verzeichnis /etc/tangenta an). VEK_SYSTEM_CONFIG ersetzt die Liste.
QStringList systemConfigFiles();
bool readSystemConfig(const QString& file, QString* folder, bool* priority);
// Gibt die IT den globalen Ordner mit Vorrang vor? (Optionen sperren dann das Feld)
bool globalFolderLocked();
// Wahl des Benutzers zusätzlich unter HKCU\Software\TANGENTA ablegen (Windows): GlobalTemplateFolder bzw. LocalTemplateFolder
void storeUserGlobalFolder(const QString& folder);
void storeUserLocalFolder(const QString& folder);
QString localFolder();
// Vorgaben ohne Einstellung (für die Optionen)
QString defaultGlobalFolder();
QString defaultLocalFolder();
// Alle Vorlagen beider Ordner, nach Kategorie und Titel sortiert (Sprachordner der Oberflächensprache)
QList<TemplateInfo> scan();
// Vorlagen eines Ordners für die Sprache language (Sprachordner wie oben), unsortiert
QList<TemplateInfo> scanFolder(const QString& folder, bool own, const QString& language);
// Ist der Ordnername ein Sprachkürzel der Oberfläche?
bool isLanguageFolder(const QString& name);
// Gezeigter Sprachordner unter den vorhandenen: language, sonst en, sonst de, sonst der erste (alphabetisch)
QString chooseLanguage(const QStringList& available, const QString& language);
// Titel einer Vorlage: «title» aus manifest.json, sonst aus dem Dateinamen
QString templateTitle(const QString& path);
// Darf der Benutzer in den Ordner schreiben?
bool writable(const QString& folder);
// Vorschaubild: eingebettet in der Datei, sonst die erste Seite gerechnet (im Zwischenspeicher gemerkt)
QImage preview(const TemplateInfo& t, int maxSide = 360);
// Vorschaubild der ersten Seite eines Dokuments als PNG (zum Einbetten beim Speichern einer Vorlage)
QByteArray renderThumbnail(const Editor& editor, int maxSide = 480);
// Seite einer Zeichenfläche als PNG
QByteArray renderThumbnail(const Canvas& canvas, int pageIndex, int maxSide);

} // namespace templates
} // namespace vek
