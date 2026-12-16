#pragma once

#include "Document.h"

#include <QImage>
#include <QJsonObject>
#include <QSizeF>
#include <QString>

#include <memory>

namespace vek {

// Natives Dateiformat (.vek): ZIP-Container
//
//   mimetype        application/x-vektoreditor, unkomprimiert, erster Eintrag
//   manifest.json   {"format": "vektoreditor", "version": 1, "generator": "...", Vorlagen auch "title": "...", "language": "fr"}
//   document.json   {"unit": "mm", "root": <Knotenbaum, siehe Serialization.h>}
//
// Bilder und eingebettete Schriften kommen später als eigene Einträge (media/…) dazu.
namespace io {

inline constexpr int FormatVersion = 1;
inline constexpr char MimeType[] = "application/x-vektoreditor";
inline constexpr char FileSuffix[] = "vek";
// Vorlage (ROKA 30.11., wie Word-Vorlagen): gleiches Format; Öffnen ergibt ein neues, unbenanntes Dokument
inline constexpr char TemplateSuffix[] = "vte";

// thumbnailPng: Vorschaubild (PNG) der ersten Seite, kommt als «thumbnail.png» in den Container (Vorlagen-Dialog)
bool save(const Document& doc, const QString& path, QString* error = nullptr, const QByteArray& thumbnailPng = {});
// Vorschaubild aus einer gespeicherten Datei, ohne das Dokument zu laden; leer, wenn keines drin ist
QImage thumbnail(const QString& path);
// Dasselbe als unveränderte PNG-Datei (Vorlagen-Werkzeug: Vorschaubild beim erneuten Speichern behalten)
QByteArray thumbnailPng(const QString& path);
// Schlüssel aller Bilder, die das Speichern unter root mitnimmt (Bildobjekte, Muster, 3D, Tabellen, platzierte
// Seiten …); imageObjects = false: ohne die Bildobjekte des Baums selbst (die platzierter Seiten zählen weiter)
QStringList imageKeys(const Node& root, bool imageObjects = true);
// manifest.json einer gespeicherten Datei (Vorlagen-Dialog: Titel und Sprache). Liest nur das Inhaltsverzeichnis des
// Containers und den kleinen Eintrag, nicht das ganze Dokument (Netzlaufwerke); leer bei Fehler
QJsonObject manifest(const QString& path);
// Grösse der ersten Seite (mm) einer gespeicherten Datei, ohne Bilder und Objekte aufzubauen («Einfach» › Vorlagen:
// passende Vorlagen zuerst); ungültig bei Fehler
QSizeF firstPageSize(const QString& path);
// Grössen aller Seiten (mm) einer gespeicherten Datei, ebenso ohne Bilder und Objekte («Einfach» › Vorlagen: Seitenzahl,
// Seitenwahl); leer bei Fehler
QList<QSizeF> pageSizes(const QString& path);
std::unique_ptr<Document> load(const QString& path, QString* error = nullptr);

// Ohne Datei, für Tests und Zwischenablage
QByteArray saveToBytes(const Document& doc, QString* error = nullptr, const QByteArray& thumbnailPng = {});
std::unique_ptr<Document> loadFromBytes(const QByteArray& data, QString* error = nullptr);

} // namespace io

} // namespace vek
