#pragma once
// «Einfach» › Elemente als Daten (ROKA 17.12.2026): die Kataloge (Formen, Linien, Striche, Sticker, Rahmen und Raster,
// Hintergründe, Layouts, Textdesigns, Farbpaletten) liegen nicht mehr als C++ in der exe, sondern je Abschnitt in
// data/elements-<abschnitt>.rcc (Quellen: resources/elements/<abschnitt>/; tools/element-export schreibt sie normiert neu,
// prüft sie und zeichnet Kontaktbögen).
//   index.json    Einträge: id, group, name, english, keywords (+ weitere Felder je Abschnitt); klein, für Übersicht und Suche
//   objects.json  Vorlagen der Objekte, erst beim ersten Gebrauch gelesen
// Eine Vorlage ist das Objekt im Dateiformat (serial::toJson) bei der Breite 100 mm mit Platzhaltern:
//   Zahlen          wachsen mit der Breite (Wert bei 100 mm); {"$k": v} fest, {"$a": [a, b]} = a + b·Breite, {"$c": [k, lo, hi]} k·Breite begrenzt
//   {"$color": "…"} Farbrolle des Dokuments: primary, second, text, dark, light, Rollen des Abschnitts (ink …),
//                   mix(a,b,t), best(grund,a,b,…), alpha(a,wert), #rrggbb
//   {"$tr": "…"}    übersetzter Text (Kontext vek::SimpleSidebar, sonst "ctx"; "cmt" Unterscheidung; "args" für %1 …);
//                   {"$cat": […]} zusammengesetzt
//   {"$op": {…}}    Baustein, den der Abschnitt berechnet (Texte nach Schrift und Sprache), Einheiten 1/100 der Breite
//   "$rotate"       Gruppe nach dem Aufbau um ihre Mitte drehen (Grad)
#include "SimpleElements.h"

#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QString>

#include <functional>
#include <memory>

namespace vek {

class DrawObject;

namespace simple::elementdata {

// --- Pakete -------------------------------------------------------------------------------------------------------
// Datei des Abschnitts relativ zum Programm ("data/elements-shapes.rcc")
QString packFile(const QString& key);
// Paket anmelden; false = fehlt (dann ein Hinweis statt der Kacheln)
bool ensurePack(const QString& key);
// Freundlicher Hinweis, wenn ein Paket fehlt (title = Name des Abschnitts)
QString missingHint(const QString& title, const QString& key);
// Quellordner statt der Pakete (Exporter, Tests): <dir>/<abschnitt>/index.json …; leer = Pakete
void setSourceDirectory(const QString& dir);
// Ganze Datei eines Abschnitts (":/elements/<key>/<file>" bzw. aus dem Quellordner); leer = fehlt
QJsonObject readJson(const QString& key, const QString& file);

struct Entry {
    QString id;
    QString group;
    QString name;
    QString english;
    QString keywords;
    QJsonObject extra; // weitere Felder des Abschnitts (ausgewertet: Übersetzungen als Text)
};
// Einträge eines Abschnitts (index.json, beim ersten Aufruf gelesen); leer, wenn das Paket fehlt
const QList<Entry>& entries(const QString& key);
const Entry* entry(const QString& key, const QString& id);
bool available(const QString& key);
// Übersetzungen neu auswerten (Sprache gewechselt)
void reset();
// Zähler für abgeleitete Zwischenspeicher: ändert sich mit setSourceDirectory und reset
int generation();

// Vorlage (objects.json, beim ersten Gebrauch des Abschnitts gelesen); leer = unbekannt
QJsonObject objectTemplate(const QString& key, const QString& id);

// Abschnitt einer Kennung mit Vorlage ("" = keine)
QString sectionOf(const QString& id);
// Objekt eines Abschnitts aus seiner Vorlage, Sticker und Textdesigns mit ihren Bausteinen (Textdesigns: Schriften des
// Dokuments, leer = die bevorzugten); nullptr = unbekannt
std::unique_ptr<DrawObject> make(const QString& key, const QString& id, double width, const ElementColors& colors,
                                 const QString& headingFont = QString(), const QString& bodyFont = QString());

// --- Auswerten ----------------------------------------------------------------------------------------------------
using OpHandler = std::function<std::unique_ptr<DrawObject>(const QJsonObject& op)>;
struct Context {
    double width = 100.0;
    ElementColors colors;
    QHash<QString, Color> roles; // weitere Rollen des Abschnitts (ink, muted …)
    OpHandler ops;
};
std::unique_ptr<DrawObject> instantiate(const QJsonObject& tmpl, const Context& context);
// Text ($tr, $cat oder Zeichenkette) in der Sprache der Oberfläche
QString text(const QJsonValue& value);
// Farbe eines Ausdrucks
Color color(const QString& expression, const Context& context);
// Wert ohne Platzhalter (Übersetzungen, Farben, Zahlen mit scale)
QJsonValue resolve(const QJsonValue& value, const Context& context, double scale);
// Bessere Lesbarkeit: die Farbe aus options mit dem grössten Kontrast zu bg
Color bestContrast(const Color& bg, const QList<Color>& options);


} // namespace simple::elementdata
} // namespace vek
