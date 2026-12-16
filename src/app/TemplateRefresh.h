#pragma once

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>

class QTranslator;

namespace vek {

class Document;

// Werkzeug für die mitgelieferten Vorlagen und ihre Übersetzungen (ROKA 07.12.2026). Versteckter Startparameter, ohne
// Fenster (offscreen):
//
//   tangenta --template-refresh <datei.vte> [weitere …] [--pages <ordner>] [--report <bericht.json>]
//            [--compare <referenz.vte>] [--fonts <ordner>] [--no-save]
//
// Je Datei: laden, das eingebettete Vorschaubild neu rechnen (erste Seite, 480 px, Datumsfelder wie beim Öffnen der
// Vorlage gefüllt) und die Datei wieder speichern, sonst unverändert (Manifest mit Titel und Sprache bleibt).
//   --pages    jede Seite als PNG <Name>-s<N>.png (längere Seite 800 px) zur Sichtprüfung
//   --report   Bericht als JSON in diese Datei statt auf die Standardausgabe
//   --compare  Referenz (die deutsche Vorlage): Verhältnis Breite/Höhe jedes Textes zur Referenz (gleiche Objekt-Id);
//              zentrierter/rechtsbündiger Grafiktext behält dabei Mitte bzw. rechte Kante der Referenz
//   --fonts    Ordner mit fonts-index.json (mitgelieferte Schriften); fehlende Schriften werden von dort geladen
//   --no-save  nur prüfen (Bericht, Seitenbilder), die Datei bleibt unberührt
// Bericht: fehlende Schriften, Mengentext mit Überlauf (auch Tabellenzellen), Texte, die die Seite samt Anschnitt
// verlassen, mit --compare die Verhältnisse. Rückgabe 0; 1 bei Lade- oder Speicherfehlern, 2 bei falschen Angaben.
// Gerechnet wird ohne Benutzerdaten (QR-Rechnung «aus den Optionen» als neutrales Muster) und mit den Texten, die
// TANGENTA selbst setzt, in der Sprache der Vorlage (manifest.json «language», :/i18n/tangenta_<sprache>.qm).
namespace templaterefresh {

// Vor dem Anlegen der QApplication: ohne Fenster und mit den Schriften des Systems
void prepareEnvironment();
// Befehlszeile (QCoreApplication::arguments()); Exitcode
int run(const QStringList& args);
// Zentrierten bzw. rechtsbündigen Grafiktext, der noch wie in der Referenz liegt, an Mitte bzw. rechte Kante der
// Referenz schieben (wie beim Tippen in TANGENTA; texts.py ersetzt nur den Text). Liste der verschobenen Texte
QJsonArray keepAnchors(Document& doc, const Document& reference);
// Bericht zu einem Dokument (overflow, outside, compare); reference = Referenz für die Verhältnisse oder nullptr
QJsonObject check(const Document& doc, const Document* reference);
// Familien der Texte und Tabellen, die Qt nicht kennt
QStringList missingFonts(const Document& doc);
// Übersetzung von TANGENTA für eine Vorlagensprache laden (nicht für Deutsch, die Sprache des Quelltexts); false, wenn
// es keine gibt
bool loadTranslation(QTranslator& translator, const QString& language);

// Bilder auf Druckauflösung (ROKA 16.12.2026, Release 0.95: Setup rund 1 GB wegen der KI-Fotos in den Vorlagen):
//
//   tangenta --template-shrink-images <ordner|datei.vte> [weitere …] [--dpi 300] [--report <bericht.json>]
//            [--pages <ordner>] [--no-save]
//
// Je Vorlage (Ordner: alle .vte darunter) imageshrink::shrink: Bilder über 1.2 × dpi in ihrer grössten Platzierung
// werden auf dpi verkleinert, deckende Fotos JPEG (Qualität 90), Transparenz bleibt PNG. Gespeichert wird mit dem
// unveränderten Vorschaubild und Manifest. Die Druckprüfung zählt «Bild unter 300 dpi» vorher und nachher (lowBefore,
// lowAfter). --pages: Seitenbilder <Name>-s<N>-vor.png und -nach.png zur Sichtprüfung. Rückgabe wie run.
int runShrinkImages(const QStringList& args);

} // namespace templaterefresh
} // namespace vek
