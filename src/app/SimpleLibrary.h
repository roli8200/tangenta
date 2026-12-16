#pragma once

#include "SimpleElements.h"

#include <QList>
#include <QRectF>
#include <QString>
#include <QStringList>

#include <memory>

namespace vek {

class DrawObject;

// «Einfach» › Elemente, Runde 3 (ROKA 15.12.2026): Formen, Linien, Fotorahmen und Raster in der Menge eines
// Gestaltungsprogramms. Alles ist berechnet (keine fremden Zeichnungen): Formen sind echte TANGENTA-Objekte (perfekte
// Formen, Polygone, Sterne, Rechtecke und Ellipsen, wo es sie gibt, sonst Kurven) in der Hauptfarbe; Rahmen sind
// SuperClips (Etappe B1), Raster entstehen aus einer kurzen Beschreibung (Baum aus Zeilen und Spalten).
// Die Einträge von Etappe B1 (rect, perfect-…, line-arrow, frame-circle, grid-4 …) sind eingereiht; ihre Objekte baut
// weiter SimpleElements.cpp.
namespace simple::library {

struct Item {
    QString id;
    QString group;    // Gruppe in «Alle anzeigen» (Sprache der Oberfläche)
    QString name;     // Name in der Sprache der Oberfläche
    QString english;  // englischer Name (Suche)
    QString keywords; // weitere Suchwörter
};

// Formen (SimpleShapes.cpp): Gruppen wie im Vorbild (Einfache Formen, Polygone, Sterne und Siegel, Pfeile …)
const QList<Item>& shapes();
QStringList shapeGroups();
// Linien (SimpleShapes.cpp): Stricharten, Pfeile, Linienenden, geschwungen und gewinkelt
const QList<Item>& lines();
// Fotorahmen und Raster (SimpleFrames.cpp)
const QList<Item>& frames();
const QList<Item>& grids();
const Item* find(const QString& id);

// Übersicht eines Abschnitts (die nützlichsten zuerst); leer = die ersten Einträge des Abschnitts
QStringList overviewIds(Section section);

// Objekte zu den neuen Kennungen; nullptr = keine Kennung der Bibliothek (B1-Kennungen baut SimpleElements.cpp).
// width = Breite der Formen (Formen passen in ein Quadrat dieser Seitenlänge)
std::unique_ptr<DrawObject> makeShape(const QString& id, double width, const ElementColors& colors);
std::unique_ptr<DrawObject> makeLine(const QString& id, double width, const ElementColors& colors);
std::unique_ptr<DrawObject> makeFrame(const QString& id, double width, const ElementColors& colors);

// Raster der Bibliothek: Felder in area mit Abstand gap; leer = unbekannt. Beschreibung: h(…) nebeneinander,
// v(…) übereinander, x ein Feld, eine Zahl davor das Gewicht (h(2x v(x x)) = links gross, rechts zwei übereinander),
// gCxR ein gleichmässiges Raster, cCxR:… Felder in einem Gitter (Spalte, Zeile, Breite, Höhe)
QList<QRectF> gridCells(const QString& id, const QRectF& area, double gap);
QList<QRectF> layoutCells(const QString& description, const QRectF& area, double gap);

// Umriss einer Form der Bibliothek im Quadrat 0..size (für Rahmen in Formen); leer = unbekannt
QPainterPath shapeOutline(const QString& id, double size);

// Buchstaben und Ziffern als fette Umrisse (eigene geometrische Schrift, Versalhöhe height); leer = kein Zeichen
QPainterPath glyphOutline(QChar c, double height);

} // namespace simple::library
} // namespace vek
