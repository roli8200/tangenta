#pragma once

#include "LabelFill.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>

namespace vek {

class Document;
class Page;
class Transaction;

// Jedes Etikett einzeln bearbeiten (Modell T, ROKA 21.12.2026): Die Liste (labelfill::Table) hält je Zeile die Werte und
// die Abweichungen von der gemeinsamen Gestaltung G. Die Seite im Editor ist immer materialize(G, Zeile cur). Ändert man
// sie, rechnet der Commit-Haken des Dokuments die Änderung in dasselbe ChangeSet zurück: «Alle» ändert G, «Nur dieses»
// legt eine Abweichung der Zeile an. Alles steht in den Optionen der Masterseite (alte Builds ignorieren es):
//   doc/label/table   Liste mit dev / dsg / bind (LabelFill.h)
//   doc/label/design  G als Seitenbaum (JSON-Text); fehlt = G ist die Seite selbst
//   doc/label/designs Mehrere Gestaltungen (Etappe 3): JSON-Liste {name, tree}; die Zeile wählt mit dsg (Tabelle) eine davon.
//                     Steht die Liste, gilt sie statt doc/label/design und jede Gestaltung steht ausdrücklich darin.
//   doc/label/cur     Zeile des Etiketts im Editor (0-basiert)
//   doc/label/scope   0 Alle, 1 Nur dieses (Ansichtszustand)
//   doc/label/v       2 = das Dokument hat eigene Werte (erst beim ersten eigenen Wert geschrieben)
namespace labelmodel {

// Was an einem «Alle»-Schritt vorbeigegangen ist: Zeile row hat für Objekt id die Eigenschaft key selbst gesetzt
// (key «own»: die Zeile hat eine eigene Gestaltung)
struct Kept {
    int row = 0;
    QString id;
    QString key;
    QString what; // was es ist: color, text, font, position, size, visible, image, style, other, own
};

// --- Reine Funktionen (ohne Oberfläche) -------------------------------------------------------------------------------

// Seitenbaum des Etiketts row: G, Abweichungen der Zeile angewendet, gebundener Text aus den Zellen gesetzt
QJsonObject materialize(const QJsonObject& design, const labelfill::Table& table, int row);
// Klartext von Absätzen (Absätze durch «\n») und Text mit dem Format der Absätze setzen (Zelle einer gebundenen Spalte)
QString plainText(const QJsonArray& paragraphs);
QJsonArray applyCellText(const QJsonArray& paragraphs, const QString& text);
// Teilbaum mit dieser Id in einem Seitenbaum (leer = keiner)
QJsonObject findNode(const QJsonObject& tree, const QString& id);

// --- Zustand im Dokument ----------------------------------------------------------------------------------------------

// Eine benannte Gestaltung (gemischter Bogen)
struct Design {
    QString name;
    QJsonObject tree;
};

struct State {
    labelfill::Table table;
    labelfill::Settings settings;
    QJsonObject design; // G der Gestaltung des jetzigen Etiketts; leer = die Seite selbst
    QList<Design> designs; // leer = eine einzige Gestaltung ohne Namen (design)
    int cur = 0;
    int scope = 0;      // 0 Alle, 1 Nur dieses
    bool valid = false; // Etikettenmodus, eine Seite, Liste mit Zeilen
};
State read(const Document& doc);
// Gestaltung der Zeile (0 ohne Liste der Gestaltungen), ihr Baum und ihr Name (leer benannt: «Gestaltung n»)
int designIndex(const State& st, int row);
QJsonObject designOf(const State& st, int row);
QString designName(const State& st, int index);
int designCount(const State& st);
// Zahl der Etiketten (Zeilen ohne die leere Schlusszeile) einer Gestaltung
int designLabels(const State& st, int index);
// Neue Gestaltung (Kopie der jetzigen oder leer) mit einem ersten Etikett hinter dem jetzigen; wechselt dorthin; ein Undo-Schritt.
// Liefert die Zeile (-1: kein Etikettendokument)
int newDesign(Document& doc, bool copy, const QString& name = QString());
bool renameDesign(Document& doc, int index, const QString& name);
// Nur ohne Etiketten; false sonst
bool deleteDesign(Document& doc, int index);

// Hat dieses Dokument eine Etikettenleiste: Etikettenmodus, genau eine Seite und eine Liste mit Zeilen
bool available(const Document& doc);

// Seitengrösse ändern: alle Gestaltungen (und eigene Gestaltungen einzelner Etiketten) im selben Schritt auf die Grösse bringen,
// der Inhalt bleibt in der Mitte. Ruft Editor::setPageSize in dessen Transaktion (der Haken ist dabei aus, siehe Suppress).
void resizeDesigns(Transaction& tx, Document& doc, const QSizeF& size);

// Haken ins Dokument legen (Editor::install ruft es für jedes Dokument)
void install(Document& doc);
// Solange ein Objekt lebt, rechnet der Haken nichts zurück (Import, Platzhalter setzen, Bogen wechseln, Etikett wechseln)
class Suppress {
public:
    Suppress();
    ~Suppress();
    Suppress(const Suppress&) = delete;
    Suppress& operator=(const Suppress&) = delete;
};
// Der Haken selbst (Document::setCommitHook)
void commitHook(Transaction& tx);
// Die Abweichungen, die der letzte «Alle»-Schritt unangetastet liess
QList<Kept> keptOverrides();
void clearKept();
// «Auch dort ändern»: die eigenen Werte, die der letzte «Alle»-Schritt liess, entfallen (ein Undo-Schritt). false: nichts zu tun
bool alsoThere(Document& doc);
// Hinweiszeile «Etikett 4 und 7 behalten ihre eigene Farbe» (leer: nichts); canAlso: «Auch dort ändern» hilft (nicht bei eigener Gestaltung)
QString keptHint(const QList<Kept>& kept, bool* canAlso = nullptr);
// Hat das Objekt id im Etikett row eigene Werte (Abweichung oder eigener Text)? Dann wirkt «Wie bei allen».
bool objectDeviates(const State& st, int row, const QString& id);
// Rechtsklick «Wie bei allen»: die eigenen Werte der Objekte im jetzigen Etikett entfallen; ein Undo-Schritt
bool resetObjects(Document& doc, const QStringList& ids);

// Ansichtszustand (ohne Undo-Schritt)
void setScope(Document& doc, int scope);
// «Daten | Platzhalter»: je Dokument gemerkt (Vorgabe Daten)
bool namesView(const Document& doc);
void setNamesView(Document& doc, bool names);
// Auf Etikett row wechseln: ein Undo-Schritt «Etikett wechseln» (Seite und doc/label/cur im selben ChangeSet)
bool go(Document& doc, int row);

// Neues Etikett hinter dem jetzigen: Kopie seiner Werte und Abweichungen, «Nur dieses»; ein Undo-Schritt «Neues Etikett».
// Liefert die Zeile des neuen Etiketts (-1: kein Etikettendokument)
int newLabel(Document& doc);
// «Wie die anderen»: die Abweichungen des jetzigen Etiketts entfallen; ein Undo-Schritt
bool resetLabel(Document& doc);
// Liste ändern (Zelle, Zeilen, Spalten, Anzahl …): die Seite im Editor folgt dem jetzigen Etikett (gebundener Text), alles in einem
// Undo-Schritt. false: kein Etikettendokument (der Aufrufer schreibt die Liste selbst).
bool storeTable(Document& doc, const labelfill::Table& table, const labelfill::Settings& settings, const QString& label);
// Hat das Etikett eigene Werte (Abweichungen oder eigener Text einer Textspalte)? Dann hat es im Bogen einen Punkt und «Wie die anderen» wirkt.
bool rowDeviates(const State& st, int row);
// Zahl der Etiketten für die Leiste («von m»): ohne die leere Schlusszeile der Liste, mindestens das jetzige
int labelCount(const State& st);
// Vorgabe des Schalters nach Zweck (Schlüssel doc/label/purpose): 1 = «Nur dieses», 0 = «Alle»
int defaultScope(const QString& purposeKey);

// Ausgabe: Seite des Etiketts row für Drucken, PDF, Bilder (null = die Seite des Dokuments). Der Zustand wird beim Aufruf
// festgehalten; gebaute Seiten werden zwischengespeichert.
std::function<std::shared_ptr<const Page>(int row)> pageForRows(const Document& doc);

} // namespace labelmodel

} // namespace vek
