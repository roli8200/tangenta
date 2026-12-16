#pragma once

#include <QHash>
#include <QString>
#include <QStringList>

namespace vek {

class Canvas;

// Datei > Für Ausgabe sammeln …: alles, was eine Druckerei oder ein anderer Rechner braucht, in einen
// Ordner: Kopie des Dokuments, PDF aller Seiten, die benutzten Schriftdateien, die Bilder in Originalform,
// die Quelldateien platzierter Seiten (Pfade in den Kopien zeigen auf sie) und ein Bericht (Ausgabe-Info.txt) mit
// Seiten, Schriften, Bildern und ihrer wirksamen Auflösung.
namespace collect {

struct Report {
    QString folder;
    QStringList fontsCopied;  // Familien
    QStringList fontsMissing; // ohne Datei gefunden
    int images = 0;
    QStringList lowResolution; // Bilder unter 200 dpi
    QStringList linkedDocuments; // kopierte Quelldateien platzierter Seiten (Ordner «Verknüpfte Dokumente»)
    QStringList linksMissing;    // Quelldateien, die fehlen
    bool ok = false;
    QString error;
};

// Familiennamen in einer Schriftdatei (TTF, OTF, TTC; Namenstabelle)
QStringList familyNames(const QString& fontFile);
// Schriftdateien je Familie in den Schriftordnern des Systems (klein geschriebener Name -> Dateien)
QHash<QString, QStringList> installedFontFiles();

Report run(const Canvas& canvas, const QString& folder, const QString& baseName, bool pdf = true);

} // namespace collect
} // namespace vek
