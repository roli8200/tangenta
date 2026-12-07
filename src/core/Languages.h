#pragma once

#include "Node.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QRectF>
#include <QString>

#include <memory>

namespace vek {

class Document;
class Page;
class Transaction;

// Mehrsprachige Dokumente (ROKA 30.11.): Hilfen für Sprachcodes und für das Anlegen der Sprachfassungen.
// Jede Seite gibt es in jeder Sprache als eigene Seite (Texte, Bilder und Lage je Sprache frei); siehe Document.
namespace doclang {

struct Choice {
    QString code; // «de-CH», «en-US», «fr» …
    QString name; // in der Sprache selbst, z.B. «Deutsch (Schweiz)», «English (United States)»
};
// Sprachen für die Auswahl beim Anlegen (die Sprachen der Oberfläche zuerst, dann weitere häufige)
const QList<Choice>& choices();
// Name eines Codes in der Sprache selbst («Français»), sonst der Code
QString displayName(const QString& code);
// Kurzform für Reiter («DE», «EN», «PT-BR»)
QString shortName(const QString& code);
// Hauptsprache ohne Region («de» aus «de-CH»)
QString primary(const QString& code);

// Kopie einer Seite mit neuen Ids. Verweise innerhalb der kopierten Seiten (verkettete Textrahmen, Text an Pfad,
// Verbinder, Klone, verknüpfte Effekte) zeigen auf die Kopien; Verweise nach aussen (z.B. auf die Masterseite)
// bleiben. remap sammelt alte -> neue Ids über mehrere Seiten, damit Ketten über Seiten hinweg mitkommen.
class Copier {
public:
    explicit Copier(const Document& doc);
    // Erster Durchgang: Ids der Seite vergeben (für alle Seiten, bevor eine eingefügt wird)
    void plan(const Page& page);
    // Gegenstücke auf anderen Seiten derselben Sprache (Original-Id -> Id der Fassung) für Verweise nach aussen
    void addCounterparts(const QHash<NodeId, NodeId>& counterparts);
    // Zweiter Durchgang: die Kopie mit den vergebenen Ids und umgeschriebenen Verweisen
    std::unique_ptr<Page> copy(const Page& page) const;
    // Dasselbe für ein einzelnes Objekt (mit Kindern)
    void planNode(const Node& node);
    std::unique_ptr<Node> copyNode(const Node& node) const;
    // Eigenschaften eines Objekts (ohne Kinder) mit umgeschriebenen Verweisen
    QJsonObject mapped(const QJsonObject& properties) const;

private:
    const Document& m_doc;
    NodeId m_next;
    QHash<QString, QString> m_remap; // alte -> neue Id, als Text wie in der Speicherform
};

// Neue Sprache: setzt beim ersten Mal die Originalsprache, legt jede Originalseite als Kopie in der neuen Sprache
// an (noch nicht übersetzt) und nimmt die Sprache in die Liste auf. Gibt false zurück, wenn es die Sprache schon gibt.
bool addLanguage(Transaction& tx, const Document& doc, const QString& code, const QString& originalCode);
// Sprache mit allen ihren Seiten entfernen (nicht die Originalsprache). Bleibt nur eine Sprache, ist das Dokument
// wieder einsprachig.
bool removeLanguage(Transaction& tx, const Document& doc, const QString& code);
// Fassung einer Originalseite in einer Sprache durch eine frische Kopie des Originals ersetzen bzw. anlegen
// (für neue Seiten, fehlende Fassungen und «neu aus dem Original übersetzen»). Liefert die Id der Fassung.
NodeId refreshVariant(Transaction& tx, const Document& doc, NodeId originalId, const QString& code, bool translated);
// Nach dem Einfügen neuer Originalseiten: in jeder weiteren Sprache eine Fassung anlegen
void addVariantsFor(Transaction& tx, const Document& doc, const QList<NodeId>& originals);

// Was hat sich am Original geändert (ROKA 01.12.)? Jede Fassung merkt sich beim Kopieren bzw. Übersetzen eine
// Kurzfassung der Originalseite: je Objekt (Gruppen aufgelöst) Fingerabdruck, Text und Lage.
QJsonObject snapshotOf(const Page& original);
struct SourceChange {
    enum class Kind { Text, Changed, Added, Removed };
    Kind kind = Kind::Changed;            // Text geändert; sonst geändert (Lage, Format, Bild); neu; gelöscht
    NodeId originalId = InvalidNodeId;   // Objekt im Original (gelöscht: das frühere)
    NodeId variantId = InvalidNodeId;    // Gegenstück in der Fassung, falls es eines gibt
    QRectF rect;                         // Lage auf der Seite (mm), für den Rahmen
    QString before, after;               // Text im Original vorher und jetzt
};
// Änderungen am Original seit dem Schnappschuss der Fassung (leer ohne Schnappschuss, z.B. ältere Dateien)
QList<SourceChange> sourceChanges(const Document& doc, const Page& variant);
// Wortweiser Vergleich als HTML: Gestrichenes rot durchgestrichen, Neues grün
QString wordDiffHtml(const QString& before, const QString& after);
// Nur Geändertes aus dem Original in die Fassung übernehmen; Unverändertes samt eigenen Korrekturen bleibt.
// Liefert die Objekte der Fassung, deren Text neu übersetzt werden muss. Fingerabdruck und Schnappschuss neu.
QList<NodeId> applySourceChanges(Transaction& tx, const Document& doc, const Page& variant);

} // namespace doclang
} // namespace vek
