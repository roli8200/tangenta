#pragma once

#include "Color.h"
#include "History.h"
#include "Page.h"

#include <QObject>

#include <functional>
#include <memory>
#include <map>
#include <unordered_map>

namespace vek {

class Transaction;

// Das Dokument besitzt den Knotenbaum
//
//   document
//   ├── masterPage      globaler Objektbaum, auf allen Seiten sichtbar
//   │   └── layer …
//   ├── page            Seite 1
//   │   └── layer …
//   └── page …
//
// Von aussen ist der Baum nur lesbar. Jede Änderung läuft über eine Transaction und
// landet als ChangeSet im Verlauf; Undo/Redo spielt diese Daten zurück bzw. erneut ab.
struct StyleSheet;
class DrawObject;

class Document : public QObject {
    Q_OBJECT

public:
    // Neues Dokument: Masterseite und eine Seite, je mit einer Ebene
    explicit Document(const QSizeF& pageSize = Page::A4, QObject* parent = nullptr);
    // Aus geladenem Baum; liefert nullptr, wenn die Wurzel nicht der Strukturregel entspricht
    static std::unique_ptr<Document> fromTree(std::unique_ptr<Node> root, QString* error = nullptr);
    ~Document() override;

    const DocumentRoot& root() const { return *m_root; }
    const Page& masterPage() const;
    // Seiten in der aktiven Sprache (bei einsprachigen Dokumenten die Seiten des Dokuments). Fehlt einer Originalseite
    // die Fassung der aktiven Sprache, steht dort das Original.
    int pageCount() const;
    const Page& page(int index) const;
    int pageIndex(NodeId pageId) const;

    // --- Mehrsprachige Dokumente (ROKA 30.11.) -------------------------------------------------------------------
    // Baum: Masterseite, dann die Originalseiten in Seitenfolge, danach die Sprachfassungen (Seiten mit language und
    // variantOf, Reihenfolge beliebig). Die Sprachen stehen in den Optionen der Masterseite («languages»), die erste
    // ist die Originalsprache. Die aktive Sprache gehört zur Ansicht, nicht zum Verlauf.
    QStringList languages() const;
    bool isMultilingual() const { return languages().size() > 1; }
    QString originalLanguage() const;
    QString activeLanguage() const;
    void setActiveLanguage(const QString& code);
    // Originalseiten in Seitenfolge (Index wie page(); Wurzelkind index + 1)
    int originalPageCount() const;
    const Page& originalPage(int index) const;
    // Seite index in einer bestimmten Sprache (Rückfall: Original)
    const Page& page(int index, const QString& language) const;
    // Fassung einer Originalseite in einer Sprache, nullptr = keine
    const Page* variant(NodeId originalId, const QString& language) const;
    QList<const Page*> variants(NodeId originalId) const;
    // Originalseite zu einer Seite (sich selbst, wenn sie schon das Original ist)
    const Page& originalOf(const Page& page) const;
    // Sprache einer Seite (Original: Originalsprache)
    QString languageOf(const Page& page) const;
    enum class VariantState { Original, Copy, Translated, Outdated, Missing };
    // Zustand der Seite index in einer Sprache: Original, nur kopiert, übersetzt, veraltet (Original seither
    // geändert) oder fehlt (es gibt keine Fassung)
    VariantState variantState(int index, const QString& language) const;
    // Fingerabdruck des Inhalts einer Seite (Grösse, Ebenen, Objekte); zwischengespeichert, solange sich auf der
    // Seite nichts ändert
    QString contentHash(const Page& page) const;
    // Erste Id, die noch frei ist (für Kopien mit neu vergebenen Ids)
    NodeId unusedId() const { return m_nextId; }
    // Ids, die nur in Optionen stehen (Etiketten-Abweichungen), nach dem Laden freihalten
    // Grösste Id in den Etiketten-Optionen (doc/label/table, design, designs) einer Masterseite; 0 = keine
    static NodeId labelOptionIds(const QJsonObject& options);
    void reserveIds(NodeId next) { if (next > m_nextId) m_nextId = next; }
    // Haken vor dem Ablegen einer Transaktion (Etiketten: Rückrechnung in dasselbe ChangeSet); leer = keiner
    void setCommitHook(std::function<void(Transaction&)> hook) { m_commitHook = std::move(hook); }

    const Node* find(NodeId id) const;
    template <class T>
    const T* findAs(NodeId id) const { return node_cast<T>(find(id)); }
    // Seite, auf der ein Knoten liegt (auch die Masterseite)
    const Page* pageOf(NodeId id) const;
    // Hinweis aus dem Laden (z.B. reparierte doppelte Ids); leer = nichts. Nur im Speicher.
    QString loadNotice() const { return m_loadNotice; }
    void setLoadNotice(const QString& notice) { m_loadNotice = notice; }
    // Vorlage (ROKA 07.12.2026): Anzeigename im Vorlagen-Dialog und Sprache (de, en, fr …) aus manifest.json; beim
    // Laden übernommen, beim Speichern wieder ins Manifest geschrieben. Leer = keine Angabe (Titel aus dem Dateinamen).
    // Nicht Teil des Dokuments (kein Rückgängig); Datumsfelder und QR-Zahlteil einer Vorlage folgen aber ihrer Sprache.
    QString templateTitle() const { return m_templateTitle; }
    void setTemplateTitle(const QString& title) { m_templateTitle = title; }
    QString templateLanguage() const { return m_templateLanguage; }
    void setTemplateLanguage(const QString& code);
    // Stile des Dokuments (Optionen der Masterseite, Schlüssel «styles»)
    StyleSheet styles() const;
    // Eigene Farben der Dokumentpalette (ROKA 03.12.; Optionen der Masterseite, Schlüssel «palette», Hex-Werte)
    QList<Color> paletteColors() const;
    // Textvariablen (ROKA 02.12.): Wert einer Variable auf Seite page (1-basiert), Angaben siehe TextObject:
    //  heading:<Absatzstil>[:first|last]  lebender Kolumnentitel: erster (bzw. letzter) Absatz dieses Stils auf der
    //                                     Seite, sonst der letzte davor
    //  date[:<Format>]                    heutiges Datum (Format wie QDate, sonst kurz in der Sprache)
    //  file                               Dateiname ohne Endung (setFileName)
    //  ci:<Name>                          Textvariable aus dem verknüpften CI (CiCascade.h)
    QString variableValue(int page, const QString& spec) const;
    // Absätze eines Stils in Lesereihenfolge: Seite (0-basiert) und Text; zwischengespeichert bis zur nächsten Änderung
    struct StyledParagraph {
        int page = 0;
        QString text;
        NodeId object = InvalidNodeId; // Rahmen (bei Ketten der erste der Kette)
        int paragraph = 0;             // Absatzindex im Text des Rahmens bzw. der Kette
    };
    QList<StyledParagraph> paragraphsWithStyle(const QString& style) const;
    // Alle Absätze der Seiten in Lesereihenfolge mit Seite, Stil und Anker (zwischengespeichert bis zur nächsten Änderung)
    struct PlacedParagraph {
        int page = 0;          // 0-basiert
        QString text;          // ohne Felder und Variablen
        QString style;
        QString anchor;
        NodeId object = InvalidNodeId; // Text bzw. erster Rahmen der Kette
        int paragraph = 0;     // Absatzindex im Text
    };
    const QList<PlacedParagraph>& placedParagraphs() const;
    // Absatz mit diesem Anker, nullptr = keiner
    const PlacedParagraph* paragraphWithAnchor(const QString& anchor) const;
    // Dateiname für die Variable «file» (vom Editor beim Öffnen/Speichern gesetzt, nicht gespeichert)
    void setFileName(const QString& path) { m_fileName = path; }
    QString fileName() const { return m_fileName; }
    // Alle Zeichenobjekte (Seiten und Masterseite, auch in Gruppen)
    QList<const DrawObject*> allObjects() const;

    bool canUndo() const { return m_history.canUndo(); }
    int undoCount() const { return int(m_history.undoCount()); }
    bool canRedo() const { return m_history.canRedo(); }
    QString undoText() const { return canUndo() ? m_history.nextUndo().label : QString(); }
    QString redoText() const { return canRedo() ? m_history.nextRedo().label : QString(); }
    void undo();
    // Rückgängig-Tiefe wie in den Optionen (Anzahl Schritte), 0 = unbegrenzt
    void setUndoLimit(int steps) { m_history.setLimit(steps > 0 ? std::size_t(steps) : 0); }
    void redo();

    // Marke für mergeUndo(): alles danach wird ein einziger Rückgängig-Schritt
    std::size_t undoMark() const { return m_history.pushed(); }
    bool mergeUndo(std::size_t mark, const QString& label);

    bool isModified() const { return !m_history.isClean(); }
    void setClean();
    // Abgeleitete Stände (Textfluss, Klone, platzierte Seiten) neu bestimmen und changed() melden, ohne Verlauf und
    // ohne das Dokument als geändert zu markieren (z.B. eine verknüpfte Datei hat sich geändert)
    void refreshDerived();

signals:
    // Nach jeder abgeschlossenen Transaktion, nach Undo und Redo
    void changed();
    void modifiedChanged(bool modified);
    // Aktive Sprache gewechselt (danach folgt changed())
    void languageChanged();

private:
    friend class Transaction;

    Document(std::unique_ptr<DocumentRoot> root, QObject* parent);

    Node* findMutable(NodeId id);
    NodeId insertNode(NodeId parentId, int index, std::unique_ptr<Node> node);
    std::unique_ptr<Node> detachNode(NodeId id);
    void indexSubtree(Node& node);
    void unindexSubtree(const Node& node);
    void apply(const Change& change, bool forward);
    void commitChanges(ChangeSet set);
    void commitWithoutUndo();
    void emitChanged(bool wasModified);
    // Textketten neu verknüpfen und den Text durch die Rahmen fliessen lassen
    void updateTextFlow();
    // Seitenlisten und Fingerabdrücke nach einer Änderung neu bestimmen
    void touch(const Change& change);
    void touchNode(NodeId id);
    void ensurePageList() const;

    std::unique_ptr<DocumentRoot> m_root;
    std::unordered_map<NodeId, Node*> m_nodes;
    NodeId m_nextId = 1;
    History m_history;
    bool m_inTransaction = false;
    std::function<void(Transaction&)> m_commitHook;
    bool m_inHook = false;
    QString m_loadNotice;
    QString m_templateTitle, m_templateLanguage;
    QString m_language; // aktive Sprache, leer = Originalsprache
    // Zwischenspeicher: Seiten der aktiven Sprache, Originalseiten, Index je Seiten-Id
    mutable bool m_listDirty = true;
    quint64 m_flowRevision = 0; // zählt jede Änderung (Zwischenspeicher der Textvariablen)
    QString m_fileName;
    mutable std::map<QString, std::pair<quint64, QList<StyledParagraph>>> m_styledParagraphs;
    mutable quint64 m_placedRevision = 0;
    mutable QList<PlacedParagraph> m_placed;
    mutable std::vector<const Page*> m_pages;
    mutable std::vector<const Page*> m_originals;
    mutable std::unordered_map<NodeId, int> m_pageIndex;
    // Änderungszähler je Seite und Fingerabdruck dazu
    std::unordered_map<NodeId, quint64> m_pageRevision;
    mutable std::unordered_map<NodeId, std::pair<quint64, QString>> m_hashes;
};

} // namespace vek
