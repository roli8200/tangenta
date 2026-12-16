#pragma once

#include <QDateTime>
#include <QLocale>
#include <QString>

namespace vek {

class Document;

// Datumsfelder in Vorlagen (ROKA 01.12., wie die Datumsfelder in Word): Beim Öffnen einer Vorlage (.vte) werden
// Felder in eckigen Klammern in Texten und Tabellenzellen durch das aktuelle Datum bzw. die Uhrzeit ersetzt:
//   [YYYY] Jahr 2026   [YY] 26        [MM] Monat 03   [M] 3          [MMM] Monat ausgeschrieben («März»)
//   [DD]   Tag 07      [D]  7         [DDDD] Wochentag («Samstag»)
//   [HH]   Stunde 09   [H]  9         [mm] Minute 05  [ss] Sekunde 04
// Grossschreibung zählt ([MM] Monat, [mm] Minute). Monats- und Wochentagsnamen in der Sprache der Seite, sonst der
// Vorlage (Document::templateLanguage), sonst der Oberfläche.
namespace templatefields {

// Ersetzt die Felder in einem Text (locale für Monats- und Wochentagsnamen)
QString fill(const QString& text, const QDateTime& now, const QLocale& locale);
// Enthält der Text ein Feld?
bool contains(const QString& text);
// Alle Texte, Tabellenzellen und Felder von QR-Rechnungen des Dokuments (ohne Rückgängig-Schritt, das Dokument bleibt «unverändert»);
// liefert die Zahl geänderter Objekte
int fillDocument(Document& doc, const QDateTime& now);
// Sprache für Seiten ohne eigene Sprache: die Oberflächensprache (Video 61: englische Oberfläche zeigte «Dezember»)
void setFallbackLanguage(const QString& code);
QString fallbackLanguage();

} // namespace templatefields
} // namespace vek
