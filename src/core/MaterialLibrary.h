#pragma once

#include "Scene3D.h"

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>

#include <optional>

namespace vek::d3::library {

// Materialbibliothek für 3D-Objekte:
//  - gerechnete Materialien (Muster im Raytracer, in jeder Auflösung scharf)
//  - Fotomaterialien (CC0, ambientCG und Poly Haven): Farb-, Normalen-, Rauheits- und
//    Metallkarte. Eine Grundauswahl liegt TANGENTA bei (resources/materials3d), weitere lädt
//    man herunter (Benutzerordner)
//  - HDRI-Umgebungen (CC0, Poly Haven) für Spiegelungen und Umgebungslicht
// Ordner einer Bibliothek: materials/<id>/{color,normal,roughness,metalness,preview}.jpg + meta.json,
// environments/<id>/{environment.hdr,preview.jpg} + meta.json

struct Entry {
    QString id;        // "proc:eiche", "ambientcg:Wood049", "polyhaven:brown_planks_03"
    QString name;      // in der Sprache der Oberfläche
    QString category;  // Kennung: wood, stone, wall, floor, metal, fabric, plastic, nature, other, studio, outdoor, indoor
    QString source;    // TANGENTA, ambientCG, Poly Haven
    QString license;   // CC0
    QString url;       // Herkunft
    QString directory; // Fotomaterial/HDRI: Ordner; leer bei gerechneten Materialien
    QString preview;   // Vorschaubild (Datei), kann fehlen
    double size = 0.0; // reale Kachelgrösse in mm (Foto), 0 = unbekannt
    bool procedural = false;
    bool userInstalled = false;
};

// Übersetzter Name einer Kategorie
QString categoryName(const QString& category);

// Ordner, in denen mitgelieferte Bibliotheken gesucht werden (neben dem Programm, share/tangenta,
// App-Paket, Quellbaum), und der Benutzerordner für Heruntergeladenes
void setSearchPaths(const QStringList& paths);
QStringList searchPaths();
void setUserDirectory(const QString& path);
// Sprache für die Namen der Fotomaterialien (meta.json "names"), Vorgabe de
void setLanguage(const QString& code);
QString userDirectory();

QList<Entry> materials();
QList<Entry> environments();
std::optional<Entry> find(const QString& id);

// Material zu einem Eintrag. Fotos: Karten in den Bildpool, Würfelprojektion mit der realen
// Kachelgrösse; current liefert die Farbe für gerechnete Materialien ohne eigene Farbe
// tileSize > 0: Kachelgrösse in mm statt der realen Grösse (Objekte auf der Seite sind selten
// lebensgross; die Oberfläche nimmt dafür einen Teil der Objektgrösse)
std::optional<Material> material(const QString& id, const Material& current = Material(), double tileSize = 0.0);
// HDRI eines Eintrags in den hdrpool; Schlüssel oder leer
QString environment(const QString& id);

// Heruntergeladenes ablegen (vom Downloader der Oberfläche). maps: color, normal, roughness,
// metalness (Bilddateien, beliebiges von Qt lesbares Format)
bool installMaterial(const Entry& meta, const QHash<QString, QByteArray>& maps, const QByteArray& preview, QString* error);
// ambientCG-ZIP (…_1K-JPG.zip) auspacken und ablegen
bool installAmbientCgZip(const Entry& meta, const QByteArray& zip, const QByteArray& preview, QString* error);
bool installEnvironment(const Entry& meta, const QByteArray& hdr, const QByteArray& preview, QString* error);
bool remove(const QString& id);

// Ablagename einer Kennung ("ambientcg:Wood049" -> "ambientcg_Wood049")
QString folderName(const QString& id);

} // namespace vek::d3::library
