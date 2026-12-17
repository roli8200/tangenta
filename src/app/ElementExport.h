#pragma once
// Exporter der Elementdaten (tools/element-export, Tests). Die Kataloge kamen einmalig aus dem bisherigen C++ (Commit
// e3235073f3, Befehle export und check); seither sind resources/elements/<abschnitt>/ (index.json, objects.json) die Quelle.
// Der Exporter schreibt sie normiert neu, prüft den Rundlauf und zeichnet Kontaktbögen. Format: ElementData.h.
#include <QJsonObject>
#include <QJsonValue>
#include <QString>
#include <QStringList>

#include <memory>

namespace vek {

class DrawObject;

namespace simple::elementexport {

// Abschnitte mit Objektvorlagen und alle Abschnitte mit Daten
QStringList objectSections();
QStringList dataSections();

// Vorlage aus Aufnahmen bei den Breiten kWidths zusammenführen (Zahlen: wachsend, fest, linear, begrenzt). Kurven, die
// das Programm je Breite neu anpasst (Vereinigungen, geglättete Umrisse), nimmt es von 100 mm und skaliert sie (fitted)
inline constexpr double kWidths[] = {100.0, 200.0, 37.0, 9.0, 600.0};
QJsonValue mergeWidths(const QList<QJsonValue>& snapshots, QString* error, bool* fitted = nullptr, bool forcePaths = false);
// Zahlen einer Vorlage bei der Breite width (Farben, Texte und Bausteine bleiben Platzhalter)
QJsonValue numbersAt(const QJsonValue& tmpl, double width, double scale = -1);
// Zwei Objekte im Dateiformat gleich (Zahlen auf 1e-6 relativ)? where = erste Abweichung
bool sameJson(const QJsonValue& a, const QJsonValue& b, QString* where = nullptr, const QString& path = QString());
// Elementdaten eines Ordners erneut schreiben (normiert: sortiert, gleiche Formatierung) – Rundlauf
bool rewrite(const QString& fromDir, const QString& toDir, QString* error);
// Rundlauf: fromDir nach workDir neu schreiben, beide laden und vergleichen (Einträge und Objekte); Zahl der Abweichungen
int roundTrip(const QString& fromDir, const QString& workDir, QString* where);
// Abschnitt als Kontaktbogen (aus den Daten in setSourceDirectory bzw. den Paketen)
bool contactSheet(const QString& key, const QString& pngFile, int* count);
// Werkzeug: rewrite <von> <nach> | verify <von> <arbeitsordner> | sheets <ordner|-> <ziel>
int run(const QStringList& args);

} // namespace simple::elementexport
} // namespace vek
