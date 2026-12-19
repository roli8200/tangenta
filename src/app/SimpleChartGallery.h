#pragma once

#include "Chart.h"

#include <QImage>
#include <QList>
#include <QSize>
#include <QString>
#include <QStringList>

namespace vek {

class ChartObject;
class Editor;

// «Einfach» › Elemente › Diagramme (ROKA 15.12.2026): Galerie wie in Gestaltungsprogrammen. Jede Kachel ist eine Vorlage
// des Diagrammobjekts mit passenden Beispieldaten: Säulen und Balken (einfach, gruppiert, gestapelt, 100 %), Linien (eine,
// mehrere, mit Punkten, geglättet), Kreis und Ring (Kreis, Ring, Halbring, Halbkreis), Flächen (einfach, gestapelt,
// geglättet), Fortschritt (Ring, Balken, Tacho) und 3D (Säulen und Balken als Quader, Zylinder, Kegel, Pyramiden; Kreis und
// Ring geneigt, auch herausgezogen; Flächen und Linien als Bänder). Eingefügt wird über den Befehl der Art (insertChart…),
// danach übernimmt das Diagramm die Vorgaben der Vorlage (ein Rückgängig-Schritt).
namespace simple::charts {

struct Info {
    QString id;      // «chart-<Art>» (die sieben von Etappe B), «chart-<Art>-<Spielart>» bzw. «chart-3d-<Körper>[-<Spielart>]»
    QString group;   // Gruppe in «Alle anzeigen»
    QString name;
    QString english; // englischer Name (Suche)
    QString keywords;
    chart::Kind kind = chart::Kind::Column;
};
const QList<Info>& all();
const Info* find(const QString& id);
QStringList ids();
// objectName der QAction, die die Art mit Beispieldaten einfügt (insertChartColumn …); leer = unbekannt
QString actionName(const QString& id);
// objectName der QAction «Diagramm …» (Art wählen, eigene Daten eingeben oder einfügen)
QString dataActionName();
// Vorgaben der Vorlage auf ein neu eingefügtes Diagramm: Daten, gestapelt, 100 %, Punkte, geglättet, Halbkreis, Titel;
// Grösse nur, wo die Form es verlangt (Fortschrittsbalken, Tacho), die Mitte bleibt
void apply(const QString& id, ChartObject& chart);
// Vorschaubild ohne Schrift (Marken, Spuren, Grundlinie) in den Farben des Dokuments; px = Grösse in Gerätepixeln
QImage thumbnail(const QString& id, const Editor& editor, const QSize& px);

} // namespace simple::charts

} // namespace vek
