#pragma once

#include "Node.h"
#include "SimpleElements.h"
#include "TableObject.h"

#include <QIcon>
#include <QList>
#include <QPainterPath>
#include <QString>
#include <QStringList>

#include <memory>
#include <optional>

namespace vek {

class DrawObject;
class Editor;

// «Einfach» › Elemente › Tabellen (ROKA 15.12.2026): gestaltete Tabellen nach Zweck (Start, Nachverfolgen, Berechnung,
// Aufgaben, Planen, Bildung, Preise) mit farbigem Kopf, Streifen, Etiketten, Bildzellen und Zahlenformaten; dazu die
// Tabellenstile zum Umschalten (Kontextleiste «Einfach», Eigenschaftsleiste «Fortgeschritten») und die Bildzellen.
namespace simple::tables {

struct Info {
    QString id;      // «table-<Zweck>-<Name>»
    QString group;   // Gruppe in «Alle anzeigen» (Sprache der Oberfläche)
    QString name;    // Name in der Sprache der Oberfläche
    QString english; // englischer Name (Suche)
    QString keywords;
};
// Alle Vorlagen in der Reihenfolge der Übersicht (Gruppen nacheinander)
const QList<Info>& all();
const Info* find(const QString& id);
QStringList ids();
QStringList groups();
// Die beiden Kacheln der Übersicht
QStringList overviewIds();

// Neue Tabelle bei (0,0): etwa 2,2-mal so breit wie die Formen (width), Schrift des Dokuments, Akzentfarbe aus dem CI
// (sonst die eigene der Vorlage); nullptr = unbekannt
std::unique_ptr<TableObject> make(const QString& id, const Editor& editor, double width, const ElementColors& colors);

// --- Tabellenstile ----------------------------------------------------------------------------------------------------
// Ein Stil ändert nur das Aussehen (Streifen, Linien, Ecken); Titel, Kopf, Summenzeile und erste Spalte bleiben
struct StylePreset {
    QString id;   // «plain», «rows», «bands», «bands-rows», «frame», «grid», «rounded», «header-line»
    QString name;
};
QList<StylePreset> stylePresets();
// Stil auf einen Tabellenstil anwenden; fontSizePt bestimmt die Rundung der Ecken
TableObject::Look applyStyle(const QString& id, TableObject::Look look, const Color& fallbackAccent, double fontSizePt);
// Welcher Stil passt zum Tabellenstil (leer = eigener)
QString styleOf(const TableObject::Look& look);
// Kleines Bild eines Stils in der Akzentfarbe (Menüs)
QIcon styleIcon(const QString& id, const Color& accent, const QSize& size);

// --- Bildzellen -------------------------------------------------------------------------------------------------------
struct PictureCell {
    NodeId table = InvalidNodeId;
    int row = -1;
    int column = -1;
    QPainterPath shape; // Dokumentkoordinaten
};
// Leere Bildzellen eines Objekts (auch in Gruppen), Dokumentkoordinaten
QList<PictureCell> emptyPictureCells(const DrawObject& object);
// Bildzelle unter einer Stelle (zuoberst; auch gefüllte, ein neues Foto ersetzt das alte)
std::optional<PictureCell> pictureCellAt(const QList<const DrawObject*>& objects, const QPointF& doc, double tolerance);
// Erste leere Bildzelle einer ausgewählten Tabelle
std::optional<PictureCell> firstEmptyPictureCell(const DrawObject& object);

} // namespace simple::tables

} // namespace vek
