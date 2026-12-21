#pragma once

#include "Color.h"
#include "DrawObject.h"
#include "TextFlow.h"

#include <QList>
#include <QStringList>
#include <QHash>
#include <QSizeF>
#include <QString>
#include <QTextCharFormat>
#include <QTextBlockFormat>

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include <tuple>

class QTextDocument;

namespace vek {

// Zeichenformat eines Textbereichs
struct CharFormat {
    CharFormat() = default;
    CharFormat(QString fontFamily, double size, bool isBold = false, bool isItalic = false, bool isUnderline = false,
               std::optional<Color> textColor = std::nullopt)
        : family(std::move(fontFamily)), sizePt(size), bold(isBold), italic(isItalic), underline(isUnderline),
          color(textColor)
    {
    }

    QString family = QStringLiteral("Arial");
    double sizePt = 24.0;
    bool bold = false;
    bool italic = false;
    bool underline = false;
    std::optional<Color> color; // leer = Füllung des Objekts
    double tracking = 0.0;      // Zeichenabstand in 1/1000 Geviert (0 = normal)
    QString style;              // Zeichenstil (Name), leer = keiner
    // Farbstil der Textfarbe (Name, ROKA 08.12.2026): die Farbe folgt jeder Änderung des Farbstils, wie die verknüpfte
    // Füllung eines Objekts (StyleSheet::restyle). Leer = Farbe als Wert
    QString colorStyle;
    // Durchgestrichen und Gross-/Kleinschreibung (ROKA 15.12.2026, Kontextleiste «Einfach»): nur die Darstellung, der
    // gespeicherte Text behält seine Schreibweise
    bool strikeout = false;
    enum class Caps { Normal, Upper, Lower, SmallCaps };
    Caps caps = Caps::Normal;
    // Link dieser Textstelle (ROKA 15.12.2026): Webadresse, mailto:, tel: oder #seite-N, leer = keiner. Im
    // QTextDocument als Anker (anchorHref), im PDF je Zeile eine anklickbare Fläche
    QString hyperlink;

    friend bool operator==(const CharFormat&, const CharFormat&) = default;
};

struct TextRun {
    QString text;
    CharFormat format;
    friend bool operator==(const TextRun&, const TextRun&) = default;
};

struct TextParagraph {
    enum class Align { Left, Center, Right, Justify };

    // Mindestens ein Lauf, auch bei leerem Absatz: er trägt das Format für die Zeilenhöhe
    QList<TextRun> runs;
    Align align = Align::Left;
    QList<double> tabs; // Tabulatoren in mm ab dem linken Rand
    bool bullet = false; // Aufzählungszeichen (hängender Einzug)
    // Nummerierung «1.», «2.» … (hängender Einzug wie das Aufzählungszeichen; ROKA 15.12.2026). Gezählt wird über die
    // aufeinander folgenden nummerierten Absätze eines Textes
    bool numbered = false;
    int dropCap = 0;     // Initiale über so viele Zeilen (0 = keine)
    double lineSpacing = 100.0; // Zeilenabstand in % des natürlichen
    double spaceBefore = 0.0;   // Abstand vor dem Absatz (pt)
    double spaceAfter = 0.0;    // Abstand nach dem Absatz (pt)
    double indentLeft = 0.0;    // Einzug links (mm)
    double indentRight = 0.0;   // Einzug rechts (mm)
    double indentFirst = 0.0;   // Einzug der ersten Zeile, relativ zu links (mm, negativ = hängend)
    QString style;              // Absatzstil (Name), leer = keiner
    // Hurenkinder und Schusterjungen (ROKA 02.12.): bricht der Absatz in die nächste Spalte bzw. den nächsten Rahmen um,
    // bleiben mindestens so viele Zeilen am Anfang (keepFirst, gegen Schusterjungen) und am Ende (keepLast, gegen
    // Hurenkinder) beisammen; 1 = aus
    int keepFirst = 1;
    int keepLast = 1;
    // Rechter Tabulator (Inhaltsverzeichnis, Preislisten): der letzte Tabulator springt rechtsbündig an den Rahmenrand;
    // tabLeader füllt die Lücke («.» Punkte, «_» Linie, «-» Striche; leer = frei)
    bool rightTab = false;
    QString tabLeader;
    // Fester Anker des Absatzes für Verweise (Inhaltsverzeichnis, Querverweise); leer = keiner
    QString anchor;
    // Verhalten zum Grundlinienraster des Dokuments (ROKA 03.12., wie InDesign): alle Zeilen (Fliesstext), nur die
    // erste Zeile (Überschriften: weitere Zeilen im eigenen Zeilenabstand) oder gar nicht (Legenden, Fussnoten)
    enum class GridAlign { AllLines, FirstLine, None };
    GridAlign gridAlign = GridAlign::AllLines;

    friend bool operator==(const TextParagraph&, const TextParagraph&) = default;
};

// Text in zwei Arten:
//  - Grafiktext (Artistic): eine oder mehrere Zeilen ohne Umbruch, verhält sich wie ein Objekt.
//    Skalieren und Neigen bleiben in der Matrix, die Schrift wird mit verzerrt.
//  - Mengentext (Paragraph): fliesst in einen Rahmen und bricht an dessen Breite um. Wird der
//    Rahmen skaliert, ändert sich nur seine Grösse und der Text bricht neu um. Text, der nicht
//    in den Rahmen passt, ist ausgeblendet. Rahmen lassen sich verketten (auch über Seiten
//    hinweg): Der Text steht im ersten Rahmen der Kette und fliesst durch die folgenden.
//
// Lokale Koordinaten: (0,0) ist die linke obere Ecke des Textblocks bzw. Rahmens, Masse in mm.
// Gesetzt wird mit QTextDocument; die Glyphen werden zu Pfaden, damit Füllung, Kontur,
// Transformation, Treffertest und "In Kurven" wie bei jedem anderen Objekt funktionieren.
class TextObject final : public DrawObject {
public:
    enum class Kind { Artistic, Paragraph };

    using Piece = TextPiece;

    // Layout-Einheiten je mm (QFont-Pixelgrössen müssen ganzzahlig sein)
    static constexpr double kUnitsPerMm = 100.0;
    // Absatzeigenschaften im QTextBlockFormat (QTextFormat::UserProperty + n)
    static constexpr int kBulletProperty = 0x100000 + 10;
    static constexpr int kDropCapProperty = 0x100000 + 11;
    static constexpr int kKeepFirstProperty = 0x100000 + 40;
    static constexpr int kKeepLastProperty = 0x100000 + 41;
    static constexpr int kRightTabProperty = 0x100000 + 42;
    static constexpr int kTabLeaderProperty = 0x100000 + 43;
    static constexpr int kAnchorProperty = 0x100000 + 44;
    static constexpr int kGridAlignProperty = 0x100000 + 45;
    static constexpr int kNumberedProperty = 0x100000 + 46;
    // Standard-Tabulatorabstand (0,5 Zoll)
    static constexpr double kDefaultTabMm = 12.7;

    TextObject() = default;
    explicit TextObject(Kind kind, const QSizeF& frame = {});

    QString typeName() const override { return QStringLiteral("text"); }
    QPainterPath localPath() const override;
    QRectF boundingRect() const override;
    // An einen Pfad angepasster Text liegt in Seitenkoordinaten auf dem Pfad
    QPainterPath path() const override;
    // Rahmen (Mengentext) bzw. Ausdehnung (Grafiktext) statt der Glyphen
    QPainterPath snapPath() const override;
    // Grundlinien der Zeilen in diesem Rahmen, über die Rahmenbreite, in Seitenkoordinaten
    // (Einrasten «Textbasislinie»); leer bei Hülle oder Text an Pfad
    QList<QLineF> baselines() const;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;
    void applyTransform(const QTransform& m) override;

    Kind kind() const { return m_kind; }
    // Mengentext: Rahmengrösse (bei growsWithText() die Höhe, die der Text gerade braucht)
    QSizeF frameSize() const;
    void setFrameSize(const QSizeF& size);
    // Textfeld für Einsteiger (ROKA 15.12.2026, «Einfach»): Mengentext, dessen Höhe dem Text folgt. Der Text bricht an
    // der Rahmenbreite um, der Rahmen wächst und schrumpft mit dem Inhalt. Nicht in verketteten Rahmen. Wird der Rahmen
    // nur in der Höhe gestreckt (oberer oder unterer Griff in «Fortgeschritten»), wird er zum festen Rahmen.
    bool autoHeight() const { return m_autoHeight; }
    void setAutoHeight(bool on);
    // Die Höhe folgt gerade dem Text (autoHeight, Mengentext, nicht verkettet, eine Spalte)
    bool growsWithText() const;
    double frameWidth() const { return m_frame.width(); }
    // Rahmen (Mengentext) bzw. Ausdehnung des gesetzten Textes (Grafiktext), lokal
    QRectF frameRect() const;

    const QList<TextParagraph>& paragraphs() const { return m_paragraphs; }
    void setParagraphs(const QList<TextParagraph>& paragraphs);
    // Ganzer Text als ein Absatz je Zeile, alle im selben Format
    void setPlainText(const QString& text, const CharFormat& format = {});
    QString plainText() const;
    bool isEmpty() const { return plainText().isEmpty(); }

    // Format auf den ganzen Text anwenden (Eigenschaftsleiste ohne Textbearbeitung)
    void applyToAll(const std::function<void(CharFormat&)>& fn);
    void applyToParagraphs(const std::function<void(TextParagraph&)>& fn);
    void setAlignment(TextParagraph::Align align);
    // Silbentrennung (Mengentext): weiche Trennstriche nur beim Setzen, nie im gespeicherten Text
    bool hyphenate() const { return m_hyphenate; }
    // Erzeugter Inhalt (Inhaltsverzeichnis …): Einstellungen, aus denen der Text neu aufgebaut wird; leer = gewöhnlicher Text
    QJsonObject generator() const { return m_generator; }
    void setGenerator(const QJsonObject& spec) { m_generator = spec; }
    // Mustertext (ROKA 16.12.2026, Schriftkombinationen in «Einfach»): der Text, mit dem das Objekt eingefügt wurde. Solange
    // plainText() gleich ist, meldet «Vor dem Druck prüfen» ihn als Mustertext; leer = eigener Text
    const QString& sampleText() const { return m_sampleText; }
    void setSampleText(const QString& text) { m_sampleText = text; }
    bool isUnchangedSample() const { return !m_sampleText.isEmpty() && plainText() == m_sampleText; }
    void setHyphenate(bool on);
    // Mengentext: Zeilen am Grundlinienraster ausrichten, wenn das Dokument es verlangt (Vorgabe ja)
    bool followsBaselineGrid() const { return m_followGrid; }
    void setFollowsBaselineGrid(bool on);
    // Rasterlinien in mm lokal zum Rahmen; setzt Document::updateTextFlow, leer = kein Raster
    const QList<double>& baselineGridLines() const { return m_grid; }
    // Sprache für die Silbentrennung (Sprache der Seite, setzt das Dokument); leer = Deutsch wie bisher
    void setHyphenationLanguage(const QString& code) const;
    QString hyphenationLanguage() const { return m_hyphenLanguage; }
    void setBaselineGridLines(const QList<double>& lines) const;
    // Spalten im Mengentextrahmen
    int columns() const { return m_columns; }
    double columnGutter() const { return m_gutter; }
    void setColumns(int count, double gutterMm);
    // Textumfluss: Flächen anderer Objekte (lokal zum Rahmen, mm); setzt das Dokument
    const QPainterPath& wrapObstacles() const { return m_wrap; }
    void setWrapObstacles(const QPainterPath& area) const;
    // Spalten und Umfluss aller Rahmen der Kette, für TextFlow
    QList<TextFlow::FrameOptions> flowOptions() const;

    // Gefärbte Glyphenpfade, lokal in mm (bei Folgerahmen der Teil des Kettentextes, der hier steht)
    const QList<Piece>& pieces() const;
    // Wie pieces(), aber durch die Hüllen verformt (so wie der Text erscheint)
    QList<Piece> shownPieces() const;

    // Text an Pfad anpassen (Grafiktext): Buchstaben laufen einzeln gedreht
    // am Umriss von pathObject entlang. offset = Abstand vom Pfadanfang, distance = Abstand
    // vom Pfad (mm), flip = auf die andere Seite/in Gegenrichtung. Die Transformation des Textes
    // gilt dann nicht; der Text folgt dem Pfadobjekt.
    NodeId pathObject() const { return m_pathId; }
    bool onPath() const { return m_pathId != 0; }
    // Als echte Schrift ausgebbar (PDF): weder an einen Pfad angepasst noch durch eine Hülle verformt
    bool exportableAsText() const { return !fitted() && !hasEnvelope(); }
    double pathOffset() const { return m_pathOffset; }
    double pathDistance() const { return m_pathDistance; }
    bool pathFlip() const { return m_pathFlip; }
    void setPathFit(NodeId pathObject, double offset, double distance, bool flip);
    // Vom Dokument nach jeder Änderung gesetzt: Umriss des Pfadobjekts (Seite)
    void resolvePath(const std::function<const DrawObject*(NodeId)>& find) const;

    // Verketteter Mengentext: Folgerahmen (0 = keiner). Gespeichert wird nur dieser Verweis.
    NodeId nextFrame() const { return m_next; }
    void setNextFrame(NodeId id) { m_next = id; }
    // Kette, in der dieser Rahmen liegt, in Flussreihenfolge; leer = nicht verkettet.
    // Das Dokument setzt sie nach jeder Änderung neu (linkChains).
    QList<NodeId> chain() const { return m_chain ? *m_chain : QList<NodeId>(); }
    // Erster Rahmen der Kette (hält den Text); eigene Id, wenn nicht verkettet
    NodeId chainHead() const { return m_chain ? m_chain->first() : id(); }
    bool isFollower() const { return m_chainIndex > 0; }
    // Text passt nicht in den Rahmen bzw. in alle Rahmen der Kette
    bool overflows() const;
    // Ketten aus den nextFrame-Verweisen aufbauen und den Text durch die Rahmen fliessen lassen.
    // Ungültige Verweise (Ziel fehlt, hat schon einen Vorgänger, Kreis) zählen nicht.
    static void linkChains(std::vector<const TextObject*> texts);
    // Erster Rahmen einer Kette: der Text, der gerade in jedem Rahmen steht (der letzte bekommt
    // auch den Überlauf). Zum Aufheben der Verknüpfung.
    QList<QList<TextParagraph>> paragraphsByFrame() const;

    // Arbeitskopie zum Bearbeiten und zurück. Das Dokument ist schon gesetzt (Breite, Umbruch).
    // withHyphens: Text mit weichen Trennstrichen für die Anzeige (nicht zum Bearbeiten)
    std::unique_ptr<QTextDocument> toDocument(bool withHyphens = false) const;

    // Felder im Text: Seitenzahl und Seitenanzahl. Im Satz (Zeichnen, Export) steht die Nummer der
    // Seite, die gerade gezeichnet wird (FieldScope), beim Bearbeiten ein «#».
    static constexpr char16_t kPageNumberField = 0xE100;
    static constexpr char16_t kPageCountField = 0xE101;
    // Eigenschaft des «#» im QTextDocument beim Bearbeiten (Wert: Feldzeichen)
    // Hintergrund eines Felds, das die Liste nicht kennt (Etiketten, nur Bildschirm): Warnfarbe
    static QColor unknownFieldColor() { return QColor(0xf5, 0x9e, 0x0b, 110); }
    static constexpr int kFieldFormatProperty = QTextFormat::UserProperty + 5;
    // Textvariablen (ROKA 02.12.): lebender Kolumnentitel, Datum, Dateiname, später Querverweise. Im Text als
    // kVariableStart + «Art:Parameter» + kVariableEnd gespeichert, im Satz durch den Wert ersetzt, den das Dokument je
    // Seite liefert (setVariableResolver), beim Bearbeiten als ein Zeichen-Schild «‹Name›» mit der Angabe als Eigenschaft.
    static constexpr char16_t kVariableStart = 0xE102;
    static constexpr char16_t kVariableEnd = 0xE103;
    static constexpr int kVariableFormatProperty = QTextFormat::UserProperty + 6;
    // Fussnote (ROKA 02.12.): Variable «fn:<Text>»; im Satz hochgestellte Nummer, der Text unten im Rahmen
    static constexpr int kFootnoteFormatProperty = QTextFormat::UserProperty + 7;
    static QString variableText(const QString& spec);
    // Familie, mit der der Satz einen Namen wie «Montserrat SemiBold» setzt (Familie ohne Schnitt, wenn nur sie
    // installiert ist), sonst der Name selbst
    static QString resolvedFamily(const QString& name);
    // Schild beim Bearbeiten, z. B. «‹Kolumnentitel: Überschrift 1›»
    static QString variableLabel(const QString& spec);
    // Angaben aller Variablen in einem Text (in Reihenfolge)
    static QStringList variableSpecs(const QString& text);
    using VariableResolver = std::function<QString(int page, const QString& spec)>;
    // Vom Dokument nach jeder Änderung gesetzt; revision ändert sich mit jeder Änderung (Zwischenspeicher)
    void setVariableResolver(VariableResolver resolver, quint64 revision) const;
    bool hasVariables() const;
    struct FieldContext {
        int page = 1;  // 1-basiert
        int count = 1;
    };
    // Für Zeichnen ohne FieldScope (aktuelle Seite des Editors)
    static void setDefaultFieldContext(const FieldContext& context);
    static FieldContext fieldContext();
    class FieldScope {
    public:
        FieldScope(int page, int count);
        ~FieldScope();
        FieldScope(const FieldScope&) = delete;
        FieldScope& operator=(const FieldScope&) = delete;

    private:
        FieldContext m_context;
        const FieldContext* m_saved;
    };
    bool hasFields() const;
    // Seriendruck: {Feldname} (älter «Feldname») im Text wird im Satz durch den Wert des aktuellen Datensatzes ersetzt
    // (MergeScope beim Ausgeben, setDefaultMergeRecord für die Vorschau; id 0 = kein Datensatz)
    struct MergeRecord {
        int id = 0;
        QHash<QString, QString> values;
        // Etiketten: ein Feld, das der Datensatz nicht kennt, druckt leer (am Bildschirm bleibt es als unbekanntes Feld stehen)
        bool blankUnknown = false;
    };
    static void setDefaultMergeRecord(const MergeRecord& record);
    // Etiketten (ROKA 20.12.2026): ohne Datensatz die {Felder} im Satz dezent hinterlegt, damit man sie als Felder erkennt;
    // nur für die Zeichenfläche (beim Ausgeben gilt immer ein Datensatz)
    static void setHighlightFields(bool on);
    static bool highlightFields();
    // Etikett für Etikett: die eingesetzten Werte der Liste dezent hinterlegt (nur Bildschirm, wie highlightFields)
    static void setMarkMergedValues(bool on);
    static bool markMergedValues();
    // Etiketten: die Spalten der Liste. Ist die Liste nicht leer, gelten {Felder} ausserhalb davon am Bildschirm als unbekannt
    // (Warnfarbe, nur Bildschirm), auch ohne Datensatz in der Ansicht «Platzhalter»
    static void setKnownFields(const QStringList& names);
    // Etikett für Etikett: Name des Felds, dessen eingesetzter Wert unter dem Punkt (Dokumentkoordinaten) steht; sonst leer
    QString fieldAt(const QPointF& docPoint) const;
    // Die Zeichenfläche malt auf den Bildschirm: nur dann gilt die Hinterlegung (Ausgabe und Export nie)
    class ScreenScope {
    public:
        ScreenScope();
        ~ScreenScope();
        ScreenScope(const ScreenScope&) = delete;
        ScreenScope& operator=(const ScreenScope&) = delete;

    private:
        bool m_saved;
    };
    // Zu lange Texte verkleinern (Etiketten aus Tabelle, ROKA 20.12.2026): mit on passt ein Text, der mit dem Datensatz nicht in
    // seinen Rahmen (Mengentext) bzw. die Seite (Grafiktext) passt, die Schrift proportional an, höchstens bis 50 %
    struct ShrinkState {
        bool on = false;
        QSizeF page; // Seite = Etikett (mm)
    };
    static void setDefaultShrink(const ShrinkState& state);
    class ShrinkScope {
    public:
        explicit ShrinkScope(const ShrinkState& state);
        ~ShrinkScope();
        ShrinkScope(const ShrinkScope&) = delete;
        ShrinkScope& operator=(const ShrinkScope&) = delete;

    private:
        const ShrinkState* m_saved;
        ShrinkState m_state;
    };
    static constexpr double kMinShrink = 0.5;
    // Passt der Text mit dem aktuellen Datensatz bei dieser Schriftgrösse (Faktor) in seinen Rahmen bzw. die Seite?
    bool fitsAt(const QSizeF& page, double scale) const;
    // Faktor, mit dem der Satz die Schrift gerade verkleinert (1 = nicht)
    double shrinkScale() const;
    static const MergeRecord& mergeRecord();
    class MergeScope {
    public:
        explicit MergeScope(const MergeRecord& record);
        ~MergeScope();
        MergeScope(const MergeScope&) = delete;
        MergeScope& operator=(const MergeScope&) = delete;

    private:
        const MergeRecord* m_saved;
    };
    // «Feldnamen» in einem Text
    static QStringList mergeFieldNames(const QString& text);
    static QString applyMerge(const QString& text, const MergeRecord& record);
    void setFromDocument(const QTextDocument& doc);
    // Setzt ein Dokument so, wie dieses Objekt es setzen würde (Breite bei Mengentext)
    void prepareLayout(QTextDocument& doc) const;
    static QTextCharFormat toQtFormat(const CharFormat& format);
    static CharFormat fromQtFormat(const QTextCharFormat& format);
    static Qt::Alignment toQtAlignment(TextParagraph::Align align);
    // Ankerpunkt von Grafiktext entlang der Breite: links 0, zentriert 0.5, rechts 1 (bleibt beim Tippen stehen)
    static double anchorFactor(TextParagraph::Align align)
    {
        return align == TextParagraph::Align::Center ? 0.5 : align == TextParagraph::Align::Right ? 1.0 : 0.0;
    }
    // Absatzeigenschaften (ohne Läufe) <-> Blockformat des QTextDocument
    static TextParagraph paragraphFormat(const QTextBlockFormat& format);
    static QTextBlockFormat blockFormatFor(const TextParagraph& paragraph);
    static TextParagraph::Align fromQtAlignment(Qt::Alignment align);

    // Verlinkte Textstellen (CharFormat::hyperlink), je Zeile ein Rechteck lokal zum Rahmen frame der Kette (0 = dieser
    // bzw. der erste Rahmen); nur am ersten Rahmen einer Kette (er hält den Text). Text an Pfad oder mit Hülle: das
    // Rechteck um den ganzen Text. Umgesetzt in Hyperlink.cpp
    struct LinkSpan {
        QString url;
        int frame = 0;
        QRectF rect;
    };
    QList<LinkSpan> linkSpans() const;
    bool hasTextLinks() const;

    // Kombination aufheben (Grafiktext): mehrere Zeilen -> ein Objekt je Zeile, sonst je Wort,
    // sonst je Zeichen. Die Teile stehen genau dort, wo sie im Original standen, mit Stil,
    // Effekten und Zeichenformaten. Leer, wenn sich nichts weiter teilen lässt.
    std::vector<std::unique_ptr<TextObject>> breakApart() const;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    struct FrameContent {
        QList<Piece> pieces;
        QPainterPath all;
    };
    struct Cache {
        QList<FrameContent> frames; // je Rahmen der Kette
        QRectF extent;
        bool overflow = false;
        QList<TextGlyph> glyphs; // erster Rahmen, für Text an Pfad
        double autoHeight = 0.0;  // growsWithText(): Höhe des gesetzten Textes (mm)
    };
    bool fitted() const { return m_pathId != 0 && !m_pathShape.isEmpty(); }
    const FrameContent& fittedContent() const;
    const Cache& cache() const;
    const FrameContent* content() const;
    void invalidate() const
    {
        m_cache.reset();
        m_fieldCaches.clear();
        m_hasFields = -1;
        m_hasVariables = -1;
    }
    std::shared_ptr<const Cache> buildCache() const;
    void clearChain() const;

    Kind m_kind = Kind::Artistic;
    QSizeF m_frame;
    QList<TextParagraph> m_paragraphs;
    bool m_hyphenate = false;
    bool m_autoHeight = false;
    QJsonObject m_generator;
    QString m_sampleText;
    bool m_followGrid = true;
    mutable QList<double> m_grid;
    mutable QString m_hyphenLanguage;
    mutable QList<QList<double>> m_followerGrids;
    int m_columns = 1;
    double m_gutter = 5.0;
    mutable QPainterPath m_wrap;
    mutable QList<TextFlow::FrameOptions> m_followerOptions;
    TextFlow::FrameOptions ownOptions() const;
    QList<QList<double>> flowGrids() const;
    NodeId m_next = 0;
    NodeId m_pathId = 0;
    double m_pathOffset = 0.0;
    double m_pathDistance = 0.0;
    bool m_pathFlip = false;
    mutable QPainterPath m_pathShape;
    struct FitCache {
        QPainterPath shape;
        double offset = 0, distance = 0;
        bool flip = false;
        std::shared_ptr<const Cache> source;
        FrameContent content;
    };
    mutable FitCache m_fit;
    mutable std::shared_ptr<const Cache> m_cache;
    mutable std::map<std::tuple<int, int, int, quint64>, std::shared_ptr<const Cache>> m_fieldCaches;
    mutable int m_hasFields = -1;
    mutable int m_hasVariables = -1;
    mutable VariableResolver m_variables;
    mutable quint64 m_variableRevision = 0;
    // Von linkChains gesetzt: Kette, eigene Stelle darin, Grössen der Folgerahmen (nur erster
    // Rahmen) und dessen Satz (nur Folgerahmen)
    mutable std::shared_ptr<const QList<NodeId>> m_chain;
    mutable int m_chainIndex = 0;
    mutable QList<QSizeF> m_followerSizes;
    mutable std::shared_ptr<const Cache> m_source;
};

} // namespace vek
