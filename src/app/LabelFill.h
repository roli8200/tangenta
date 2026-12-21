#pragma once

#include "SpreadsheetImport.h"
#include "TextObject.h"

#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QMetaType>
#include <QSet>
#include <QString>
#include <QStringList>

namespace vek {

// Etiketten aus einer Tabelle füllen, nach Beispiel (ROKA 20.12.2026): Etikett 1 trägt eine Beispieladresse in
// gewöhnlichem Text. Aus dem Beispiel erkennt TANGENTA, welches Stück Text zu welcher Spalte gehört, und macht daraus
// die {Platzhalter} des Seriendrucks. Dieser Teil ist ohne Oberfläche (Tests); die Liste steht in SimpleLabelPanel.
namespace labelfill {

// Tabelle der Adressen. raw ist die Tabelle wie gelesen; ist header gesetzt, sind die Überschriften die erste Zeile.
struct Table {
    QList<QStringList> raw;
    bool header = true;
    QString source;           // Dateiname (Anzeige)
    QSet<int> excluded;       // abgewählte Datenzeilen (0-basiert ohne Überschrift); nur ältere Dokumente (früherer Dialog)
    QList<int> counts;        // «Anzahl» je Datenzeile (Liste in «Einfach»): fehlt = 1, 0 = ganzer Bogen
    // Etikett für Etikett (LabelModel): Abweichungen der Zeile von der Gestaltung ({"p":{id:{Eigenschaft:Wert}}, "rm":[id],
    // "add":[{parent,index,node}], "own":Seitenbaum, "keep":true}); fehlt oder leer = keine. dsg = Gestaltung je Zeile
    // (0 = die erste). bind = Spalte -> Objekt-Id (Text), deren Zellen den Text dieses Objekts auf dem Etikett setzen.
    QList<QJsonObject> dev;
    QList<int> dsg;
    QMap<QString, QString> bind;

    int columnCount() const;
    // Namen der Spalten: Überschriften, sonst «Spalte A» …; leere und doppelte Namen werden eindeutig gemacht
    QStringList columns() const;
    int rowCount() const { return std::max(0, int(raw.size()) - (header ? 1 : 0)); }
    QString cell(int row, int column) const;
    QStringList row(int row) const;
    bool isEmpty() const { return raw.isEmpty(); }
    // Zeilen, die gedruckt werden (ohne abgewählte; mit skipEmpty ohne ganz leere Zeilen)
    QList<int> activeRows(bool skipEmpty = true) const;
    TextObject::MergeRecord record(int row) const;
    // Anzahl der Etiketten dieser Zeile (1, wenn nichts gesetzt; 0 = den Bogen füllen)
    int count(int row) const { return row >= 0 && row < counts.size() ? std::max(0, counts[row]) : 1; }
    void setCount(int row, int count);
    // Abweichungen und Gestaltung einer Zeile
    QJsonObject deviation(int row) const { return row >= 0 && row < dev.size() ? dev[row] : QJsonObject(); }
    void setDeviation(int row, const QJsonObject& deviation);
    // Weicht die Zeile von der Gestaltung ab (sichtbar: Punkt im Bogen)? «keep» allein zählt nicht.
    bool hasDeviation(int row) const;
    int design(int row) const { return row >= 0 && row < dsg.size() ? dsg[row] : 0; }
    void setDesign(int row, int design);

    // Bearbeiten (Liste in «Einfach»); die Überschriftenzeile wird bei Bedarf angelegt
    void makeHeader();
    // Neue Tabelle mit diesen Spalten und ohne Zeilen
    static Table withColumns(const QStringList& names);
    // Zeile anfügen (at < 0 ans Ende) und ihre Nummer liefern
    int addRow(int at = -1, const QStringList& values = {});
    void removeRows(const QList<int>& rows);
    void setCell(int row, int column, const QString& value);
    // Spalte anfügen, umbenennen (der Name wird eindeutig und ohne Klammern; liefert den neuen Namen), löschen
    QString addColumn(const QString& name);
    QString renameColumn(int column, const QString& name);
    void removeColumn(int column);
    // Zeile ohne jeden Wert (sie wird beim Drucken übergangen)
    bool rowIsEmpty(int row) const { return deviation(row).isEmpty() && this->row(row).join(QString()).trimmed().isEmpty(); }
};

// Tabelle aus gelesenen Daten; die Überschriftenzeile wird erkannt (alle Zellen der ersten Zeile Text, mindestens eine
// Zeile darunter ist anders aufgebaut oder die Zellen kommen als Synonym einer bekannten Spalte vor)
Table tableFromSheet(const sheet::Data& data, const QString& source);
bool guessHeader(const QList<QStringList>& raw);

// Ein erkanntes Stück des Beispieltexts: Zeichenbereich im Klartext (Absätze durch «\n» getrennt) und Spalte
struct Piece {
    int pos = 0;
    int length = 0;
    int column = -1; // -1 = nicht füllen
    friend bool operator==(const Piece&, const Piece&) = default;
};
struct Mapping {
    QList<Piece> pieces; // nach Lage sortiert, ohne Überlappung
    int row = -1;        // Zeile der Tabelle, aus der das Beispiel stammt (Wertabgleich), sonst -1
    bool byValues = false;
};

// a) Wertabgleich: in allen Zeilen suchen, welche Zellwerte im Beispiel vorkommen; die Zeile mit den meisten Treffern gewinnt
Mapping matchByValues(const QString& plain, const Table& table);
// b) erfundenes Beispiel: nach Überschriften (Synonyme in vier Sprachen) und nach Gestalt (PLZ, Ort, Strasse mit Hausnummer)
Mapping matchByShape(const QString& plain, const Table& table);
// a), sonst b)
Mapping detect(const QString& plain, const Table& table);
// Rolle einer Spalte nach der Überschrift: salutation, first, last, company, street, zip, city, country, name; leer = unbekannt
QString columnRole(const QString& heading);
// Spalte mit der Anzahl der Etiketten je Zeile («Anzahl», «Menge», «Kopien»): kommt nicht aufs Etikett
bool isCountColumn(const QString& heading);
// Alle Rollen, die eine Spalte abdeckt: «PLZ Ort» zip und city, ein voller «Name» auch first und last, sonst nur ihre eigene
QStringList columnRoleSet(const QString& heading);
QStringList columnRoles(const Table& table);
// Adressblock aus den Spalten der Liste (Import): eine Zeile je Spalte in der Reihenfolge der Liste; Vorname und Nachname bzw. Name
// stehen in einer Zeile, PLZ und Ort ebenso. Die Absatzform und die Schrift nimmt es von base.
QList<TextParagraph> listLayout(const Table& table, const TextParagraph& base);

// Der Beispieltext mit {Spalte} statt der erkannten Stücke
QString withPlaceholders(const QString& plain, const Mapping& mapping, const Table& table);
// Die Stücke im Text des Objekts durch {Spalte} ersetzen; die Schrift der ersetzten Zeichen bleibt. false = nichts zu tun.
bool applyMapping(TextObject& text, const Mapping& mapping, const Table& table);
// Aus den {Platzhaltern} eines Texts das Beispiel zurückgewinnen (Werte einer Zeile), mit den Stücken
std::pair<QString, Mapping> sampleFromPlaceholders(const QString& plainWithPlaceholders, const Table& table, int row);
// Etikett 1 leer: schlichtes Adresslayout aus den Spalten (Platzhalter), im Format base
QList<TextParagraph> addressLayout(const Table& table, const CharFormat& base);

// Einstellungen und Daten im Dokument (Option doc/label/table, JSON)
struct Settings {
    bool skipEmpty = true;
    bool shrink = true;
};
QString toJson(const Table& table, const Settings& settings);
bool fromJson(const QString& json, Table* table, Settings* settings = nullptr);
// Tabelle des offenen Dokuments (leer = Etiketten ohne Tabelle)
Table tableFromOptions(Settings* settings = nullptr);

// Passt der Text mit dem Datensatz in seinen Rahmen (bzw. bei Grafiktext in die Seite)?
// shrink: mit «Zu lange Texte verkleinern» zählt der Text erst als zu lang, wenn er auch bei 50 % nicht passt
bool textFits(const TextObject& text, const TextObject::MergeRecord& record, const QSizeF& page, bool shrink = false);

} // namespace labelfill

} // namespace vek

Q_DECLARE_METATYPE(vek::labelfill::Table)
