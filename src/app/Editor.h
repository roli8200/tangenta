#pragma once

#include "SpreadsheetImport.h"
#include "TableObject.h"
#include "Align.h"
#include "CiCascade.h"

#include "CurveObject.h"
#include "Document.h"
#include "StyleSheet.h"
#include "DrawObject.h"
#include "EllipseObject.h"
#include "PathOps.h"
#include "PlacedPageObject.h"
#include "PolygonObject.h"
#include "Scene3D.h"
#include "TextObject.h"
#include "Vectorizer.h"

#include <QHash>
#include <QList>
#include <QMarginsF>
#include <QMimeData>
#include <QObject>
#include <QTransform>
#include <QVariant>

#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace vek {

class ImageObject;
class Object3D;
class GroupObject;
class Transaction;
class TableObject;

// Vorgaben für neue Ellipsen und Polygone (Eigenschaftsleiste ohne Auswahl)
struct ShapeDefaults {
    EllipseObject::Kind ellipseKind = EllipseObject::Kind::Ellipse;
    double startAngle = 0.0;
    double endAngle = 270.0;
    bool clockwise = false;
    int polygonPoints = 5;
    int starPoints = 5;
    int starSharpness = 53;
    int complexStarPoints = 9;
    int complexStarSharpness = 2;
    // Textwerkzeug ohne Auswahl: Format für neuen Grafik- bzw. Mengentext (wie)
    CharFormat artisticText{QStringLiteral("Arial"), 24.0};
    CharFormat paragraphText{QStringLiteral("Arial"), 12.0};
    // "In Kurven" eines unscharfen Objekts: Stufenkonturen je Unschärfe, Bänder je Verlauf
    int blurSteps = 48;
    int blurBands = 32;
};

// "Ausrichten an"
struct SnapSettings {
    bool guides = true;
    bool objects = true;
    bool page = true;
};

// Bearbeitungszustand rund um ein Dokument: aktuelle Seite, Auswahl, Befehle.
// Werkzeuge und Fenster sprechen nur mit dem Editor, nie direkt mit der Transaction.
// Die Auswahl hält Ids, keine Zeiger: Undo baut Knoten neu auf.
class Editor : public QObject {
    Q_OBJECT

public:
    explicit Editor(QObject* parent = nullptr);
    ~Editor() override;

    Document& document() { return *m_doc; }
    const Document& document() const { return *m_doc; }
    // Etikett für Etikett: schreibt man auf dem Etikett einen Wert aus der Liste um, meldet das Textwerkzeug die neuen Werte
    // (Spalte -> Wert) hierhin; das Hauptfenster setzt sie in die Zelle des jetzigen Etiketts
    using LabelValueSink = std::function<void(const QHash<QString, QString>&)>;
    void setLabelValueSink(LabelValueSink sink) { m_labelValueSink = std::move(sink); }
    const LabelValueSink& labelValueSink() const { return m_labelValueSink; }
    // Etiketten: Spalten der Liste (leer = keine Liste) und «Felder geändert»: nach dem Schreiben melden sich die neu getippten
    // {Name} ohne Spalte (typed) und die Felder, die aus dem Text verschwunden sind (removed)
    struct LabelFieldHooks {
        std::function<QStringList()> columns;
        std::function<void(const QStringList& typed, const QStringList& removed)> changed;
        explicit operator bool() const { return bool(columns) && bool(changed); }
    };
    void setLabelFieldHooks(LabelFieldHooks hooks) { m_labelFieldHooks = std::move(hooks); }
    const LabelFieldHooks& labelFieldHooks() const { return m_labelFieldHooks; }
    void setDocument(std::unique_ptr<Document> doc, const QString& filePath);
    QString filePath() const { return m_filePath; }
    // Neuer Speicherort: relative Pfade platzierter Seiten folgen (ohne Rückgängig-Schritt)
    void setFilePath(const QString& path);

    // --- Mehrere offene Dokumente ---------------------------------------------------------
    // Genau eines ist aktiv (document()); die übrigen ruhen mit Seite und Auswahl.
    // setDocument() ersetzt das aktive, addDocument() legt ein weiteres an und aktiviert es.
    int documentCount() const { return int(m_slots.size()); }
    int activeDocumentIndex() const { return m_active; }
    Document& documentAt(int index) { return index == m_active ? *m_doc : *m_slots[std::size_t(index)].doc; }
    QString documentFilePath(int index) const { return index == m_active ? m_filePath : m_slots[std::size_t(index)].filePath; }
    void addDocument(std::unique_ptr<Document> doc, const QString& filePath);
    void activateDocument(int index);
    // Schliesst das aktive Dokument und aktiviert das in der Liste davor
    void closeActiveDocument();
    // Ansicht (Zoom, Lage) des aktiven Dokuments, vom Fenster gemerkt
    QVariant viewState() const { return m_slots[std::size_t(m_active)].view; }
    void setViewState(const QVariant& view) { m_slots[std::size_t(m_active)].view = view; }

    int currentPageIndex() const { return m_currentPage; }
    const Page& currentPage() const { return m_doc->page(m_currentPage); }
    void setCurrentPageIndex(int index);
    // Ebene, in die neue Objekte kommen: die gewählte aktive Ebene (falls sichtbar, nicht gesperrt und
    // auf der aktuellen Seite oder der Masterseite), sonst die oberste bearbeitbare Ebene der Seite
    NodeId activeLayer() const;
    void setActiveLayer(NodeId layer);

    // Ebenen (Objekt-Manager). master: Ebene der Masterseite (auf allen Seiten sichtbar)
    NodeId addLayer(const QString& name, bool master = false);
    bool deleteLayer(NodeId layer); // nicht die letzte Ebene einer Seite; Inhalt wird mitgelöscht
    void setLayerVisible(NodeId layer, bool on);
    void setLayerLocked(NodeId layer, bool on);
    void setLayerPrintable(NodeId layer, bool on);
    void moveLayer(NodeId layer, int delta); // +1 = nach oben (vor), -1 = nach unten
    void renameNode(NodeId id, const QString& name);
    // Gewählte Objekte zuoberst in eine andere Ebene
    void moveSelectionToLayer(NodeId layer);
    // Seitenzahl als Text unten in der Mitte: allPages = auf der Masterebene «Seitenzahlen» (jede Seite
    // zeigt ihre Nummer), sonst auf der aktiven Ebene der aktuellen Seite. Gibt das Textobjekt zurück.
    NodeId insertPageNumber(bool allPages, const CharFormat& format);

    // Live-Pfadeffekte (Andockfenster "Pfadeffekte")
    void setPathEffects(NodeId id, const QList<PathEffect>& effects);
    // An die gewählten Objekte anhängen. Muster entlang Pfad ohne Muster: das oberste gewählte Objekt
    // ist das Muster, die übrigen bekommen den Effekt. Symmetrie ohne Mittelpunkt: Mitte der Auswahl
    bool addPathEffect(const PathEffect& effect);
    // Effekt klonen > Verknüpft: Effekte von source übernehmen und künftig mit ihm nachführen
    void linkEffectsFrom(NodeId source);
    void unlinkEffects();
    // Kachel-Klone aus dem gewählten Objekt (in eine Gruppe neben dem Original); gibt die Gruppe zurück
    NodeId createTiledClones(const struct TileSettings& settings);
    // Symmetrie-Zeichnen: neu gezeichnete Formen bekommen diesen Effekt (nullopt = aus)
    void setDrawingSymmetry(const std::optional<PathEffect>& symmetry);
    const std::optional<PathEffect>& drawingSymmetry() const { return m_drawingSymmetry; }
    // Perspektivisch zeichnen: neue Formen liegen auf dieser Ebene (Effekt Perspektive; nullopt = aus)
    void setDrawingPerspective(const std::optional<PathEffect>& plane);
    const std::optional<PathEffect>& drawingPerspective() const { return m_drawingPerspective; }
    // Ebene aus einem gewählten Viereck (Kurve mit vier Knoten oder Rechteck in Perspektive)
    std::optional<PathEffect> perspectivePlaneFromSelection() const;
    // Vorgaben: 0 Boden, 1 Wand links, 2 Wand rechts (aus der Seitengrösse)
    PathEffect perspectivePreset(int which) const;

    // --- Auswahl ------------------------------------------------------------------------
    const QList<NodeId>& selection() const { return m_selection; }
    QList<const DrawObject*> selectedObjects() const;
    QRectF selectionBounds() const;
    bool isSelected(NodeId id) const { return m_selection.contains(id); }
    // marquee: mit dem Auswahlrahmen gewählt (Bezugsobjekt beim Ausrichten = oben links statt
    // zuletzt gewählt)
    void setSelection(const QList<NodeId>& ids, bool marquee = false);
    bool selectedByMarquee() const { return m_marquee; }

    // Anordnen > Ausrichten und verteilen
    enum class AlignTo { ActiveObjects, PageEdge, PageCenter, Grid, Point };
    // Bezugsobjekt für "Aktive Objekte": zuletzt angeklickt bzw. beim Rahmen oben links
    NodeId alignReference() const;
    void alignSelection(align::H h, align::V v, AlignTo to = AlignTo::ActiveObjects, const QPointF& point = {});
    void distributeSelection(align::Spread h, align::Spread v, bool toPage);
    void clearSelection() { setSelection({}); }
    void selectAll();

    // Oberste Objekte der sichtbaren, nicht gesperrten Ebenen: erst Masterseite, dann Seite
    // (Zeichenreihenfolge, hinten nach vorn)
    QList<const DrawObject*> pickableObjects() const;
    const DrawObject* objectAt(const QPointF& point, double tolerance) const;
    // Strg+Klick: das innerste getroffene Objekt in Gruppen (wie im Objekt-Manager ein Kind auswählen)
    const DrawObject* innermostObjectAt(const QPointF& point, double tolerance) const;
    bool treatAllObjectsAsFilled() const { return m_treatAllAsFilled; }
    void setTreatAllObjectsAsFilled(bool on) { m_treatAllAsFilled = on; }

    // Vorgabe für neue Objekte. Im CI-Dokument mit verbotenen fremden Farben ohne fremde Werte: Füllung «keine», Kontur
    // in der dunkelsten CI-Farbe (EditorCi.cpp)
    Style defaultStyle() const;
    // Vorgaben für neuen Text: im CI-Dokument Schrift und Farbe des Grund-Absatzstils (Link::baseParagraphStyle), sonst
    // die Vorgaben der Eigenschaftsleiste (shapeDefaults)
    CharFormat textDefaults(TextObject::Kind kind) const;
    // Füllung und Kontur für neuen Text: Farbe des Grundstils bzw. CI-Farbe statt Schwarz
    Style newTextStyle() const;
    // Neuen Text vorbereiten: im CI-Dokument bekommen seine Absätze den Grundstil (verknüpft, folgt dem CI)
    void prepareNewText(TextObject& text) const;
    ShapeDefaults& shapeDefaults() { return m_shapeDefaults; }
    const ShapeDefaults& shapeDefaults() const { return m_shapeDefaults; }
    SnapSettings& snapSettings() { return m_snap; }
    const SnapSettings& snapSettings() const { return m_snap; }

    // Hilfslinien liegen auf der Masterseite und gelten für alle Seiten
    // Sichtbare Hilfslinien: erst die globalen (Masterseite), dann die der aktuellen Seite.
    // Indizes beziehen sich auf diese Liste.
    QList<Guide> guides() const;
    // Neue Hilfslinien sind global
    void addGuide(const Guide& guide);
    bool isGuidePageSpecific(int index) const;
    // Alle Hilfslinien auf einmal (Optionen > Hilfslinien): globale und die der aktuellen Seite
    void replaceGuides(const QList<Guide>& global, const QList<Guide>& currentPageOnly);
    // Hilfslinie zwischen global und "nur diese Seite" verschieben; bleibt ausgewählt
    void setGuidePageSpecific(int index, bool pageSpecific);
    void setGuide(int index, const Guide& guide, const QString& label);
    void removeGuide(int index);
    // Ausgewählte Hilfslinie (-1 = keine); schliesst eine Objektauswahl aus
    int selectedGuide() const { return m_selectedGuide; }
    void setSelectedGuide(int index);

    // --- Befehle (je ein Undo-Schritt) ------------------------------------------------------
    NodeId addObject(std::unique_ptr<DrawObject> object, const QString& label);
    // Gezogene Ecken (Start, Ende) für das nächste addObject: auf einer Perspektive-Ebene bleiben genau diese Ecken stehen,
    // in welche Richtung auch gezogen wurde (Video 64)
    void setDragCorners(const QPointF& start, const QPointF& end) { m_dragCorners = std::make_pair(start, end); }
    // Bild einfügen (Datei unverändert bzw. Bild aus der Zwischenablage), mittig um center oder
    // auf der Seitenmitte. Grösse aus der Auflösung der Datei (sonst 96 dpi).
    // Liefert InvalidNodeId, wenn die Daten kein lesbares Bild sind.
    // name: Objektname (z.B. Bildnachweis aus der Bildersuche)
    NodeId importImage(const QByteArray& encoded, std::optional<QPointF> center = std::nullopt, const QString& name = QString());
    NodeId importImage(const QImage& image, std::optional<QPointF> center = std::nullopt);
    // Vektorimport (SVG, DXF, PDF …): die Objekte kommen als Gruppe auf die aktuelle Ebene,
    // mit centerOnPage mittig auf die Seite (sonst an ihre Koordinaten); wird ausgewählt
    NodeId importGroup(std::unique_ptr<GroupObject> group, bool centerOnPage, const QString& label);
    // Inhalt der Gruppe einzeln auf die aktive Ebene (Datei als neues Dokument öffnen)
    QList<NodeId> importObjects(std::unique_ptr<GroupObject> group, const QString& label);
    // Seiten einer Datei (PDF, CDR …) ins Dokument: eine Seite kommt wie ein Bild auf die aktuelle Seite (mittig
    // um at, sonst auf die Seitenmitte); mehrere werden neue Seiten nach der aktuellen, je in ihrer Grösse und mit
    // dem Inhalt an seiner Stelle. Folgende Seiten rücken nach hinten, bestehende bleiben unberührt (nur eine
    // leere aktuelle Seite nimmt die erste auf). Ein Rückgängig-Schritt; liefert die Indizes der gefüllten Seiten.
    struct ImportedPage {
        std::unique_ptr<GroupObject> group;
        QSizeF size;
    };
    QList<int> importPages(std::vector<ImportedPage> pages, std::optional<QPointF> at, const QString& label);
    void transformSelection(const QTransform& m, const QString& label);
    // Eigenschaftsleiste
    void setSelectionBounds(const QRectF& target);
    void scaleSelection(double sx, double sy);
    // Winkel gegen den Uhrzeigersinn; nur bei genau einem Objekt sinnvoll
    void rotateSelectionTo(double degreesCcw);
    void mirrorSelection(Qt::Orientation orientation);
    void setSelectionStrokeWidth(double width);
    // Linienstil und Pfeilspitzen; nicht angegebene Teile bleiben, wie sie sind
    void setSelectionOutlineShape(std::optional<int> dash, std::optional<int> startArrow, std::optional<int> endArrow);
    // Konturstift (F12): alle Konturfelder von pen übernehmen (Farbe, Breite, Stil, Ecken, Enden,
    // Lage, Pfeile, Kalligrafie, hinter Füllung, mit Objekt skalieren); ohne Auswahl die Vorgabe
    void setSelectionOutlinePen(const Style& pen);
    void setObjectProperty(const QString& id, const QVariant& value, const QString& label);
    // Zwischenablage. Eigenes Format; Bild, SVG und Text ergänzt MainWindow::copyToClipboard,
    // fremde Formate liest MainWindow::pasteFromClipboard
    static const QString& clipboardMime();
    QMimeData* selectionMimeData() const; // nullptr ohne Auswahl
    void copySelection();
    void cutSelection();
    void paste();
    // Etwas Einfügbares in der Zwischenablage (eigene Objekte, Bild, SVG, Dateien, Text)
    static bool canPaste();
    void deleteSelection();
    void duplicateSelection();
    // "Verbindung trennen": ausgewählte Verbindungslinien von ihren Objekten lösen
    bool canBreakConnectors() const;
    void breakConnectors();
    // Kopie der Auswahl mit Transformation (Ziehen mit Strg im Windows-Modus)
    void duplicateSelectionWith(const QTransform& m, const QString& label);
    // An Ort und Stelle duplizieren (Ziffernblock +): Kopie ohne Versatz, die Kopie wird gewählt
    void duplicateInPlace();
    // Auswahlwerkzeug, Kopie beim Ziehen: je Stempel (Leertaste) eine Kopie; final gilt für das
    // Original oder, mit finalAsCopy (Rechtsklick während des Ziehens), für eine weitere Kopie.
    // Ein Rückgängig-Schritt
    void transformSelectionStamped(const QList<QTransform>& stamps, const QTransform& final, bool finalAsCopy,
                                   const QString& label);
    void groupSelection();
    void ungroupSelection();
    bool canGroupSelection() const;   // mindestens zwei Objekte
    bool canUngroupSelection() const; // mindestens eine Gruppe in der Auswahl
    // Anordnen-Menü
    void ungroupAll();                 // Gruppierung aller Objekte aufheben (auch verschachtelt)
    void unlockAll();                  // Alle Objekte freigeben
    void clearTransformations();       // Änderungen zurücknehmen: Drehung/Neigung/Spiegelung weg
    bool outlineToObject();            // Umriss in Objekt umwandeln (Strg+Umschalt+Q)
    bool joinCurves(double tolerance); // Kurven verbinden: nahe Endpunkte zusammenführen
    // Änderungen-Andockfenster: m auf die Auswahl, mit copies > 0 auf so viele Kopien (jede
    // relativ zur vorigen); ein Rückgängig-Schritt
    void transformSelectionCopies(const QTransform& m, int copies, const QString& label);

    // Bearbeiten-Menü
    bool canRepeat() const { return bool(m_repeat); }
    QString repeatLabel() const { return m_repeatLabel; }
    void repeatLast(); // Wiederholen (Strg+R): letzten Befehl auf die aktuelle Auswahl
    void cloneSelection();
    void convertClonesToObjects(); // Klone/Symbolinstanzen in eigenständige Objekte
    NodeId createSymbol(const QString& name);
    QList<NodeId> symbols() const; // Symboldefinitionen (verborgene Ebene "Symbole" der Masterseite)
    NodeId placeSymbol(NodeId symbol, const QPointF& center);
    bool deleteSymbol(NodeId symbol); // nur unbenutzte
    void renameSymbol(NodeId symbol, const QString& name);
    void renameObject(NodeId id, const QString& name);
    // Link und Alternativtext (ROKA 15.12.2026, EditorLinks.cpp): je ein Undo-Schritt, leer = entfernen; gesperrte
    // Objekte bleiben, wie sie sind. url wird nicht mehr geprüft (hyperlink::normalized vorher)
    void setObjectsHyperlink(const QList<NodeId>& ids, const QString& url);
    void setObjectsAltText(const QList<NodeId>& ids, const QString& text);
    int symbolUses(NodeId symbol) const;
    enum CopyWhat { CopyOutlinePen = 1, CopyOutlineColor = 2, CopyFill = 4, CopyText = 8 };
    void copyPropertiesFrom(NodeId source, int what);
    void selectAllText();
    // Objekte der aktuellen Seite (oberste Ebene), die pred erfüllen, werden ausgewählt
    int selectWhere(const std::function<bool(const DrawObject&)>& pred);
    int replaceText(const QString& find, const QString& with, bool caseSensitive, bool wholeWords);
    void setSelectionFill(const Fill& fill);
    void setObjectFill(NodeId id, const Fill& fill, const QString& label);
    void setObjectStroke(NodeId id, const std::optional<Color>& color, const QString& label);
    // Attributpipette: Eigenschaften (1), Transformationen (2), Effekte (4) von source auf target
    void applyAttributes(const DrawObject& source, NodeId target, int what);

    // Effekte-Menü
    // SuperClip: Auswahl in den Rahmen frame setzen (frame darf schon ein SuperClip sein)
    // replace: der bisherige Inhalt eines SuperClip-Rahmens fällt weg (Ziehen mit R)
    NodeId placeInsideFrame(NodeId frame, bool replace = false);
    void extractContents();          // Inhalt extrahieren
    void createEmptySuperClipFrame();
    enum class ClipFit { Center, FitProportional, FillProportional, Stretch };
    void fitSuperClipContents(ClipFit fit);
    void setSuperClipContentsLocked(bool locked);
    // Gewählte SuperClips: Inhalt ausserhalb der Rahmenform zeigen (ausstanzen) bzw. Rahmen nur als Maske
    void setSuperClipCutOut(bool on);
    void setSuperClipFrameHidden(bool hidden);
    void setSelectionLens(const Lens& lens);
    void setSelectionBevel(const Bevel& bevel);
    void setSelectionShadow(const DropShadow& shadow, const QString& label);
    // Interaktive Effekte
    NodeId blendObjects(NodeId from, NodeId to, int steps);
    // Überblendung an einen Pfad hängen (der Pfad wird ihr drittes Kind) bzw. wieder lösen
    bool blendAlongPath(NodeId blend, NodeId path);
    bool detachBlendPath(NodeId blend);
    void setObjectContour(NodeId id, const ContourEffect& c, const QString& label);
    void setSelectionContour(const ContourEffect& c, const QString& label);
    void setObjectExtrusion(NodeId id, const Extrusion& e, const QString& label);
    void setSelectionExtrusion(const Extrusion& e, const QString& label);
    // Erzeugtes Objekt (Fotomosaik, Punktraster; auch eine Gruppe mit Inhalt) direkt über above
    // einfügen und die Objekte in replaced entfernen. Ein Undo-Schritt, das Ergebnis wird ausgewählt.
    NodeId insertGenerated(std::unique_ptr<DrawObject> object, NodeId above, const QList<NodeId>& replaced, const QString& label);
    // Blockschatten (ein Undo-Schritt)
    void setObjectBlockShadow(NodeId id, const BlockShadow& s, const QString& label);
    void setSelectionBlockShadow(const BlockShadow& s, const QString& label);
    // Objekt durch eine Kurve mit gleichem Stil und gleichen Effekten ersetzen (Verzerren, Hülle)
    NodeId replaceObjectWithCurve(NodeId id, const QList<SubPath>& paths, const QString& label);
    // Überblendung, Kontur, Extrusion in Einzelobjekte trennen (Strg+K); false = nichts zu trennen
    bool separateEffects();
    void setObjectShadow(NodeId id, const DropShadow& shadow, const QString& label);
    void clearSelectionEffects();    // Effekt löschen
    void copyEffectsFrom(NodeId source, const QString& label);
    // Effektstapel (nicht-destruktive Bitmap-Effekte): an alle ausgewählten Objekte anhängen,
    // einen Stapel ersetzen, oder einbrennen (Objekt durch ein Bild ersetzen; Unschärfe,
    // Transparenz, Mischmodus und Schatten bleiben am Bild). Je ein Rückgängig-Schritt.
    bool addBitmapEffect(const BitmapEffect& effect, const QString& label);
    void setBitmapEffects(NodeId id, const QList<BitmapEffect>& effects, const QString& label);
    // Mehrere Objekte in einem Rückgängig-Schritt (Andockfenster Anpassungen bei Mehrfachauswahl)
    void setBitmapEffects(const QList<std::pair<NodeId, QList<BitmapEffect>>>& changes, const QString& label);
    NodeId bakeBitmapEffects(NodeId id, const QImage& pixels, const QRectF& bounds, const QString& label);

    // Hülle (Effekte > Hülle): Grundformen, Kurven und Text; das Objekt bleibt, was es ist
    static bool canEnvelope(const DrawObject& o);
    void setObjectEnvelopes(NodeId id, const QList<Envelope>& envelopes, const QString& label);
    // Form als Hülle auf die Auswahl (Vorlage oder "Form aus Objekt"): shape wird in die Form
    // des Objekts eingepasst; pageCoordinates = shape liegt auf der Seite (ein anderes Objekt) und
    // wird erst in die lokalen Koordinaten des Ziels gebracht. addNew: weitere Hülle über die
    // bestehende, sonst ersetzt sie die oberste. Leere Form = Rechteck (Neue Hülle).
    bool applyEnvelopeShape(const QPainterPath& shape, bool pageCoordinates, Envelope::Mode mode, bool addNew,
                            Envelope::Mapping mapping = Envelope::Mapping::Standard);
    void setSelectionEnvelopeMode(Envelope::Mode mode);
    // Zuordnungsmodus der obersten Hülle (Frei, Horizontal, Original, Kitt, Vertikal)
    void setSelectionEnvelopeMapping(Envelope::Mapping mapping);
    void clearSelectionEnvelopes();
    // Linse "Fixiert": was die Linse gerade zeigt, wird zu eigenen Objekten (SuperClip in der
    // Form der Linse, Inhalt mit der Linse verändert); ersetzt die Linse, liefert den SuperClip
    NodeId freezeLens(NodeId lens);
    // Objekte unter stop in Zeichenreihenfolge (Masterseite, dann Seite), oberste Ebene
    QList<const DrawObject*> objectsBelow(const DrawObject& stop) const;

    // SuperClip-Inhalt bearbeiten (wie "SuperClip bearbeiten"): solange er läuft,
    // wählt und ändert man nur die Inhalte dieses SuperClips
    NodeId editedSuperClip() const;
    bool beginSuperClipEdit(NodeId clip);
    void endSuperClipEdit();
    // Inhalte des ausgewählten SuperClips auswählen (beginnt die Bearbeitung)
    bool selectSuperClipContents();
    // Eigenschaften von source auf target (Rechts ziehen: Füllung/Kontur hierher kopieren)
    void copyPropertiesTo(NodeId source, NodeId target, int what);

    // Tabelle-Menü: Text der Auswahl in eine Tabelle (Zeilen = Absätze, Spalten = Trennzeichen;
    // leeres Trennzeichen = eine Spalte) und zurück
    NodeId textToTable(const QString& separator);
    // Bitmaps-Menü: Auswahl durch ein Bild ersetzen (In Bitmap konvertieren), Bild auf seinen
    // Rahmen zuschneiden
    NodeId replaceSelectionWithImage(const QImage& pixels, const QRectF& bounds, const QString& label);
    bool cropBitmapToFrame(NodeId id);
    NodeId tableToText(const QString& separator);
    // Grösse der Grundform des ersten ausgewählten Objekts (für den Verlaufsdialog)
    QSizeF selectionLocalSize() const;
    void setSelectionStroke(std::optional<Color> color);
    void setSelectionBlur(double mm);
    // Transparenz/Unschärfe: ein Objekt (interaktives Werkzeug) bzw. alle ausgewählten
    void setObjectEffect(NodeId id, Effect effect, const Ramp& ramp, const QString& label);
    void setSelectionEffect(Effect effect, const std::function<void(Ramp&)>& fn, const QString& label);
    // Mischmodus der Auswahl (Transparenzwerkzeug, Objekteigenschaften)
    void setSelectionBlendMode(BlendMode mode);
    // Formwerkzeug: Knotenbearbeitung an einer Kurve als ein Undo-Schritt
    void modifyCurve(NodeId id, const std::function<void(CurveObject&)>& fn, const QString& label);
    void modifyText(NodeId id, const std::function<void(TextObject&)>& fn, const QString& label);
    // Beliebiges Objekt als ein Undo-Schritt ändern (z.B. Glyphengriff einer perfekten Form)
    void modifyObject(NodeId id, const std::function<void(DrawObject&)>& fn, const QString& label);
    void modifyTable(NodeId id, const std::function<void(TableObject&)>& fn, const QString& label);
    // Tabelle aus Tabellendaten (CSV, Excel, Calc) mittig auf der Seite; link = verknüpfte Datei (leer = Kopie)
    // Tabelle aus einer Tabellendatei: mit Spaltenbreiten, Zeilenhöhen, Formaten, verbundenen Zellen und Regeln
    // window: sichtbarer Ausschnitt; ohne Angabe passend zur Seite (feste Kopfzeilen aus Excel «Fenster fixieren»)
    NodeId importTable(const sheet::Data& data, const QString& link, const QString& label, const QString& sheet = {},
                       const std::optional<TableObject::Window>& window = std::nullopt);
    // Vorschlag für den Ausschnitt: alle Spalten (bei sehr breiten Tabellen so viele, wie lesbar auf die Seite
    // passen), so viele Zeilen, wie auf die Seite passen
    TableObject::Window defaultTableWindow(const sheet::Data& data) const;
    NodeId importTable(const QList<QStringList>& rows, const QString& link, const QString& label, const QString& sheet = {});
    // Werte (z.B. aus Excel kopiert) in eine bestehende Tabelle ab Zeile/Spalte: Formatierung, Breiten und Rahmen bleiben;
    // fehlende Zeilen/Spalten kommen dazu. Anzahl gesetzter Zellen
    int pasteTableValues(NodeId table, const QList<QStringList>& rows, int row = 0, int column = 0);
    // Verknüpfte Tabellen dieser Datei (und dieses Blatts) auf den neuen Inhalt bringen; Anzahl geänderter Tabellen
    int refreshLinkedTables(const QString& path, const sheet::Data& data, const QString& sheet = {});
    int refreshLinkedTables(const QString& path, const QList<QStringList>& rows, const QString& sheet = {});
    // Blätter einer verknüpften Datei, die Tabellen im Dokument zeigen
    QStringList linkedSheets(const QString& path) const;
    // Alle Dateien, mit denen Tabellen im Dokument verknüpft sind
    QStringList tableLinks() const;

    // --- Platzierte Seiten (ROKA 02.12., Datei > Seite platzieren) -----------------------------------------------
    // Ausgangspunkt der Auflösung: dieses Dokument mit seiner Datei
    placed::Context placedContext() const;
    // Seite pageId (Originalseite) aus file (leer = dieses Dokument) als verknüpftes Objekt mittig auf die aktuelle
    // Seite, ein Rückgängig-Schritt. Lädt die Datei. InvalidNodeId mit error, wenn sie fehlt, die Seite fehlt oder
    // sich die Seite selbst zeigen würde (auch über andere Dateien: A→B→A).
    NodeId placePage(const QString& file, NodeId pageId, QString* error = nullptr);
    // Quelle eines platzierten Objekts (in der aktiven Sprache)
    placed::Source placedSource(NodeId id) const;
    // Andere Seite derselben Quelle zeigen (ein Rückgängig-Schritt); false bei Selbstbezug
    bool setPlacedPageSource(NodeId id, NodeId pageId, QString* error = nullptr);
    // Fremde Quellen laden bzw. neu laden (force: auch unveränderte); true, wenn sich etwas geändert hat. Ohne
    // Rückgängig-Schritt: die platzierten Seiten folgen der Quelle, die Ansicht wird neu gezeichnet.
    bool refreshPlacedPages(bool force = false);
    // Alle Dateien (auch verschachtelte), die platzierte Seiten zeigen und gefunden wurden
    QStringList placedPageFiles() const;
    // Platzierte Seiten, deren Quelle fehlt (Datei oder Seite) oder die sich selbst zeigen
    QList<NodeId> brokenPlacedPages() const;
    // Verknüpfung lösen: das Objekt durch eine Gruppe aus Kopien der Quellobjekte ersetzen (an seiner Stelle, mit
    // seiner Transformation; ragt der Inhalt über den Rahmen, ein SuperClip). Ein Rückgängig-Schritt; liefert die Gruppe.
    NodeId unlinkPlacedPage(NodeId id);
    // Vor dem Speichern unter filePath: relative Pfade neu berechnen (ohne Rückgängig-Schritt)
    void updatePlacedPagePaths(const QString& filePath);
    // Zwischenablage: platzierte Seiten aus «diesem Dokument» merken sich ihr Dokument; in ein anderes eingefügt, zeigen
    // sie auf dessen Datei (sonst träfe die Seitennummer dort eine beliebige Seite)
    QJsonObject placedPagesForClipboard(const QJsonObject& json) const;
    QJsonObject placedPagesFromClipboard(const QJsonObject& json) const;
    // Rahmen eines Bildes (Beschneiden mit dem Formwerkzeug)
    void setImageFrame(NodeId id, const QList<SubPath>& frame, const QString& label);
    // Ausgewähltes Bild (genau eines), sonst nullptr
    const ImageObject* selectedImage() const;
    // Vektorisieren wie SuperTrace: Gruppe aus Kurven je Farbe deckungsgleich über dem Bild;
    // liefert die Gruppe (ausgewählt) oder InvalidNodeId
    NodeId vectorizeImage(NodeId id, const trace::Result& result, bool deleteOriginal);
    // Bearbeitete Pixel übernehmen (Bildanpassung, Effekte); Grösse und Rahmen bleiben
    void setImagePixels(NodeId id, const QImage& pixels, const QString& label);
    // Neue Pixel für mehrere Bilder auf einmal (Schlüssel aus dem Bildpool, z.B. mit KI hochgerechnet): ein Rückgängig-Schritt;
    // Grösse auf der Seite, Rahmen, Transformation und Effekte bleiben. Gesperrte Bilder bleiben, wie sie sind. Liefert die
    // Zahl der geänderten Bilder.
    int setImageKeys(const QHash<NodeId, QString>& keys, const QString& label);
    // Bild mit KI erweitert: neue, grössere Pixel; margins = neue Ränder in lokalen mm. Das Original bleibt an seinem Platz,
    // der Rahmen wächst mit (ein mit dem Formwerkzeug beschnittener Rahmen bleibt, wie er war)
    void expandImage(NodeId id, const QImage& pixels, const QMarginsF& margins, const QString& label);
    // Auf allen ausgewählten Text als Ganzes (Eigenschaftsleiste ohne Textbearbeitung)
    void applyTextFormat(const std::function<void(CharFormat&)>& fn, const QString& label);
    void setTextAlignment(TextParagraph::Align align);
    // Absatzformat (Abstände, Einzüge, Stil) auf alle Absätze der gewählten Texte
    void applyParagraphFormat(const std::function<void(TextParagraph&)>& fn, const QString& label);
    // Spalten der gewählten Mengentextrahmen
    void setTextColumns(int count, double gutterMm);
    // Textumfluss der gewählten Objekte
    void setTextWrap(DrawObject::TextWrap wrap, double offsetMm);

    // Stile (Stile-Andockfenster). kind: "paragraph", "character", "object", "color"
    StyleSheet styles() const;
    // Stylesheet ersetzen und alle verknüpften Objekte nachführen (ein Rückgängig-Schritt)
    void setStyles(const StyleSheet& sheet, const QString& label);
    // Eigene Farben der Dokumentpalette (rückgängig machbar, im Dokument gespeichert)
    void setPaletteColors(const QList<Color>& colors, const QString& label);
    // Neuer Stil aus der Auswahl (bzw. Stil mit diesem Namen neu festlegen) und gleich zuweisen
    bool defineStyleFromSelection(const QString& kind, const QString& name);
    void defineColorStyle(const QString& name, const Color& color);
    // Stil den gewählten Objekten zuweisen (Farbstil: fill = Füllung, sonst Kontur)
    void applyStyle(const QString& kind, const QString& name, bool fill = true);
    void renameStyle(const QString& kind, const QString& from, const QString& to);
    void deleteStyle(const QString& kind, const QString& name);
    // Text > Text an Pfad anpassen / Text begradigen (Grafiktext)
    bool fitTextToPath(NodeId text, NodeId pathObject);
    bool canFitSelectedTextToPath() const;
    bool fitSelectedTextToPath(); // Auswahl aus einem Grafiktext und einem anderen Objekt
    void straightenSelectedText();
    // Text an Pfad: nicht angegebene Werte bleiben
    void setTextPathParams(std::optional<double> offset, std::optional<double> distance, std::optional<bool> flip);
    // Aufzählungszeichen und Initiale für alle Absätze der ausgewählten Texte
    void setTextBullets(bool on);
    void setTextDropCap(int lines);
    void setTextHyphenation(bool on);
    // Mengentext am Grundlinienraster ausrichten (ganze Ketten der gewählten bzw. dieser Rahmen)
    void setTextBaselineGrid(bool on);
    void setTextBaselineGrid(const QList<NodeId>& frames, bool on);
    // Ausgewählter Text; Folgerahmen einer Kette stehen für deren ersten Rahmen (der den Text hält)
    QList<const TextObject*> selectedTexts() const;
    // Mengentextrahmen verketten: Text, der in from keinen Platz hat, fliesst
    // in to weiter (auch auf einer anderen Seite). Nur 1:1: from darf noch keinen Folgerahmen
    // haben, to keinen Vorgänger und nicht schon in der Kette liegen; eigener Text von to kommt hinten an den
    // Kettentext.
    bool canLinkTextFrame(NodeId from, NodeId to) const;
    bool linkTextFrame(NodeId from, NodeId to);
    // Neuer, leerer Folgerahmen für from (Seitenkoordinaten, aktuelle Ebene); wird ausgewählt
    NodeId linkNewTextFrame(NodeId from, const QRectF& rect);
    // Text > Verknüpfen: ausgewählte Mengentextrahmen in Auswahlreihenfolge verketten
    bool canLinkSelectedTextFrames() const;
    void linkSelectedTextFrames();
    // Verknüpfung aufheben: jeder Rahmen der betroffenen Ketten behält den Text, der darin steht
    bool canUnlinkSelectedTextFrames() const;
    void unlinkSelectedTextFrames();
    // --- Echtes 3D (Editor3D.cpp)
    // Auswahl in 3D umwandeln: shared = alle in einer Szene (je oberstes Objekt ein Körper, eine
    // Gruppe ist ein Körper), sonst je Objekt ein eigenes 3D-Objekt. Liefert die neuen Objekte.
    QList<NodeId> convertSelectionTo3D(bool shared = true);
    // 3D-Objekte der Auswahl in ihre Ausgangsobjekte zurückverwandeln ("3D aufheben")
    QList<NodeId> revertSelection3D();
    bool canRevertSelection3D() const;
    // Grundkörper bzw. OBJ/STL-Modell einfügen (Mitte: Auswahl bzw. Seitenmitte)
    NodeId insert3DPrimitive(d3::Primitive type, std::optional<QPointF> center = std::nullopt, double size = 40.0);
    // Flamme: in ein gewähltes 3D-Objekt auf seinen höchsten Punkt (Kerze -> Docht), sonst als eigenes 3D-Objekt
    NodeId insert3DFire(std::optional<QPointF> center = std::nullopt);
    // Flammen aus den Oberkanten der Profilkörper des gewählten 3D-Objekts (brennende Schrift)
    bool burnSelection3D();
    bool canBurnSelection3D() const;
    NodeId import3DModel(const QString& path, QString* error = nullptr, std::optional<QPointF> center = std::nullopt,
                         double fitSize = 60.0);
    // Szene eines 3D-Objekts ersetzen (ein Rückgängig-Schritt)
    void set3DScene(NodeId id, const d3::Scene& scene, const QString& label = QString());
    // Erstes 3D-Objekt der Auswahl
    const Object3D* selected3D() const;
    // Wo Eingefügtes hinkommt: Mitte der Auswahl, sonst Seitenmitte
    QPointF insertionCenter() const;
    // "In Kurven umwandeln" (Strg+Q): Grundformen werden zu Kurven gleicher Form und Lage
    void convertSelectionToCurves();
    bool canConvertSelectionToCurves() const;
    // Kombinieren (Strg+L) und Kombination aufheben (Strg+K)
    void combineSelection();
    bool canCombineSelection() const;
    void breakApartSelection();
    // Künstlerische Medien auf die Auswahl anwenden (ein Rückgängig-Schritt); Grundformen
    // werden dabei zu Kurven. Pinsel und Sprühdose lassen sich mit breakApartSelection trennen.
    bool applyMediaToSelection(const ArtisticMedia& media, const QString& label);
    bool canBreakApartSelection() const;

    // Sperren: gesperrte Objekte bleiben wählbar, Befehle lassen sie aber unverändert
    void setSelectionLocked(bool locked);
    bool selectionHasLocked() const;
    bool selectionHasUnlocked() const;
    // true, wenn das Objekt oder eine Gruppe darüber gesperrt ist; ebenso der Seitenhintergrund auf der gesperrten Ebene
    // «Hintergrund» (wählbar in «Einfach», aber nie verschoben, skaliert oder über die Auswahl gelöscht)
    bool isLocked(NodeId id) const;

    // Anordnung (Stapelreihenfolge)
    enum class Arrange { ToPageFront, ToPageBack, ToLayerFront, ToLayerBack, ForwardOne, BackOne, Reverse };
    void arrangeSelection(Arrange how);
    bool canArrange(Arrange how) const;
    // "Vor..." / "Hinter...": Auswahl direkt vor bzw. hinter target legen
    void placeSelectionRelativeTo(NodeId target, bool inFront);

    // Formen (Objekt > Formen, Andockfenster "Formen"). Ergebnisse sind
    // Kurven mit dem Stil des Ziels.
    enum class ShapeOp { Weld, Trim, Intersect, Simplify, FrontMinusBack, BackMinusFront, Boundary };
    static QString shapeOpName(ShapeOp op);
    // Abstand beim Zuschneiden und bei der Schnittmenge (ROKA 02.12.): Zuschneiden rechnet mit dem um den Abstand
    // vergrösserten Werkzeug (Luft um das schneidende Objekt), die Schnittmenge wird um den Abstand verkleinert (Luft zu
    // beiden Originalen). Eingeschaltet und Wert (mm) in den Optionen ws/tools/shaping/marginOn und .../margin.
    static double shapeMargin();
    // Inhaltsverzeichnis (ROKA 02.12.): als Mengentext auf der aktuellen Seite einfügen bzw. ein bestehendes (generator
    // «toc») mit neuen Einstellungen neu aufbauen; fehlende Anker der Überschriften werden im selben Schritt gesetzt
    NodeId insertTableOfContents(const QJsonObject& settings);
    bool updateTableOfContents(NodeId id, const QJsonObject& settings = {});
    // alle Inhaltsverzeichnisse des Dokuments neu aufbauen; Anzahl
    int updateAllTablesOfContents();
    // Anker eines Absatzes (Querverweise); fehlt er, wird er gesetzt (eigener Rückgängig-Schritt). Leer = kein solcher Absatz
    QString ensureAnchor(NodeId text, int paragraph);
    // Verschmelzen, Zuschneiden, Schnittmenge: Quellen auf ein Ziel anwenden
    bool shapeWithTarget(ShapeOp op, const QList<NodeId>& sources, NodeId target, bool keepSources, bool keepTarget);
    // Auf die Auswahl (Menü, Leiste); Ziel ist das zuletzt ausgewählte Objekt
    bool shapeSelection(ShapeOp op);
    // Dasselbe mit 3D-Objekten (alle Beteiligten 3D, keine importierten Modelle): die Körper der Quellen
    // kommen in die Szene des Ziels und verschmelzen echt räumlich mit ihm, schneiden es zu oder lassen nur
    // die Schnittmenge stehen. Die Werkzeuge bleiben als unsichtbare Körper verschiebbar.
    bool shape3D(ShapeOp op, const QList<NodeId>& sources, NodeId target, bool keepSources, bool keepTarget);
    // 0 = keine 3D-Objekte dabei, 1 = alles 3D und verknüpfbar, -1 = gemischt oder mit Modellen
    int shapeKind3D(const QList<NodeId>& ids) const;
    // Andockfenster "Ecken": Abrunden, Ausbuchten oder Abschrägen der spitzen Ecken der Auswahl
    // (Kurven, Rechtecke, Ellipsen, Polygone; Grundformen werden zu Kurven). Radius in mm auf der
    // Seite. nodes: nur diese Knoten, wenn genau eine Kurve gewählt ist (leer = alle Ecken)
    bool applyCorners(pathops::CornerOp op, double radius, const QList<NodeRef>& nodes = {});
    bool canApplyCorners() const;
    bool canShapeSelection(ShapeOp op) const;

    void moveSelectionToMaster();
    void moveSelectionToCurrentPage();
    // Arbeitsfläche wie in klassischen Vektorprogrammen: ganz neben die Seite geschobene Objekte kommen auf die nicht druckbare Ebene
    // «Arbeitsfläche» der Masterseite und sind so von jeder Seite aus zu sehen; wieder auf die Seite geschoben,
    // gehören sie der aktuellen Seite. Für die Auswahl nach dem Verschieben; true = etwas verlegt.
    // keep: Bereich, der als Seite zählt (Doppelseite); leer = aktuelle Seite
    bool relocateSelectionForDesktop(const QString& label, const QRectF& keep = {});
    // Ebene der Arbeitsfläche (Ablage neben der Seite) auf der Masterseite, nullptr = noch keine
    const Layer* desktopLayer() const;
    // Ablage mitverschieben, wenn die aktuelle Seite innerhalb der Doppelseite wechselt (kein Rückgängig-Schritt)
    void shiftDesktop(double dx);
    static QString desktopLayerName() { return QStringLiteral("Arbeitsfläche"); }
    void insertPage(int index);
    void deletePage(int index);
    void setPageSize(const QSizeF& size, bool allPages);
    // Schalter der Seiten-Eigenschaftsleiste: Seitengrösse (Feld oder Ziehen) für alle Seiten oder nur
    // für die aktuelle
    bool pageSizeForAllPages() const { return m_pageSizeForAllPages; }
    void setPageSizeForAllPages(bool all) { m_pageSizeForAllPages = all; }
    // Seitenbefehle (je ein Undo-Schritt). Leerer Name = wieder "Seite n".
    void renamePage(int index, const QString& name);
    // count leere Seiten (Grösse der aktuellen Seite) ab index einfügen; die erste wird aktuell
    void insertPages(int index, int count);
    // Kopie der Seite (Ebenen, mit withContent auch die Objekte) davor oder danach; wird aktuell.
    // Liefert den Index der Kopie.
    int duplicatePage(int index, bool withContent, bool after);
    // Seite an Position to verschieben (Index nach dem Verschieben); die aktuelle Seite bleibt aktuell
    void movePage(int from, int to);
    // «Grösse ändern …» (Perspektive «Einfach», EditorResize.cpp): alle Seiten in jeder Sprache und die Masterseite auf
    // size; der Inhalt jeder Seite wird gleichmässig skaliert, bis er hineinpasst, und mittig gesetzt (Hilfslinien
    // ebenso). Ein Rückgängig-Schritt; false = CI sperrt das Seitenformat oder ungültige Grösse
    bool scaleDocumentToPageSize(const QSizeF& size, const QString& label = QString());
    // Abbildung dafür: gleichmässig skaliert und mittig, aus der Seite from wird die Seite to
    static QTransform fitTransform(const QSizeF& from, const QSizeF& to);

    // --- Mehrsprachige Dokumente (ROKA 30.11.) ---
    // Aktive Sprache wechseln; die Seite bleibt dieselbe
    void setLanguage(const QString& code);
    QString language() const { return m_doc->activeLanguage(); }
    // Neue Sprache (beim ersten Mal mit der Originalsprache): jede Seite als Kopie, danach ist sie aktiv
    bool addLanguage(const QString& code, const QString& originalCode);
    bool removeLanguage(const QString& code);
    // Fassung der Seite index in der aktiven Sprache neu aus dem Original anlegen
    void refreshPageVariant(int index, bool translated);
    // Übersetzte Texte in die Fassung der Seite index (Sprache code) einsetzen: Absätze je Textobjekt, Zelltexte je
    // Tabelle (Zeile, Spalte); danach gilt die Fassung als übersetzt und aktuell
    struct PageTranslation {
        QHash<NodeId, QList<TextParagraph>> texts;
        QHash<NodeId, QHash<QPair<int, int>, QString>> cells;
    };
    void applyTranslation(int index, const QString& code, const PageTranslation& translation, bool refreshFirst);
    // Nur Geändertes aus dem Original in die Fassung übernehmen (eigene Korrekturen bleiben); liefert die Objekte der
    // Fassung, deren Text danach übersetzt werden muss (doclang::applySourceChanges)
    QList<NodeId> takeOverSourceChanges(int index, const QString& code);
    // Hoch-/Querformat nur dieser Seite (Breite und Höhe tauschen, wenn nötig)
    void setPageOrientation(int index, bool landscape);
    bool isPageLandscape(int index) const;
    // Mehrseitenansicht: Objekte auf eine andere Seite legen (in die gleichnamige Ebene, sonst die
    // oberste bearbeitbare), um shift (mm) versetzt; die Seite wird aktuell, die Objekte bleiben ausgewählt
    bool moveObjectsToPage(const QList<NodeId>& ids, int pageIndex, const QPointF& shift, const QString& label);
    // Seitengrösse durch Ziehen: area = neue Seitenfläche in bisherigen Seitenkoordinaten. Objekte
    // und Hilfslinien der Seite bleiben an ihrer Stelle (werden um -area.topLeft() versetzt).
    // Mit pageSizeForAllPages() bekommen alle Seiten (und die Masterseite) die neue Grösse, ihre
    // Objekte werden gleich versetzt.
    void resizePage(int index, const QRectF& area);
    // Dokumenteinstellungen der Seiten-Eigenschaftsleiste (liegen auf der Masterseite)
    double nudge() const { return m_doc->masterPage().nudge(); }
    void setNudge(double mm);
    QPointF duplicateOffset() const { return m_doc->masterPage().duplicateOffset(); }
    void setDuplicateOffset(const QPointF& offset);

    // --- Beschneiden, Messer, Radierer ---------------------------------------------------
    // Objekte, auf die sich ein Schnitt bezieht: die Auswahl (Gruppen aufgelöst) oder, ohne
    // Auswahl, alle bearbeitbaren Objekte der aktuellen Seite
    QList<NodeId> cutTargets(bool wholePageIfNoSelection) const;
    // Jedes Ziel durch das Ergebnis von fn ersetzen; nullopt = unverändert, leere Liste = löschen.
    // Ein Undo-Schritt; die neuen Objekte werden ausgewählt.
    using Replacement = std::optional<std::vector<std::unique_ptr<DrawObject>>>;
    bool replaceObjects(const QList<NodeId>& targets, const std::function<Replacement(const DrawObject&)>& fn,
                        const QString& label);

    // --- CI (ROKA 07.12.2026, EditorCi.cpp) ----------------------------------------------------------------------
    // Verweis des Dokuments auf sein CI (leer = kein CI) und der darin gehaltene zusammengeführte Stand
    ci::Link ciLink() const;
    bool hasCi() const { return !ciLink().isEmpty(); }
    // Zusammengeführtes CI übernehmen: Absatz-, Zeichen- und Farbstile (gleichnamige werden ersetzt), Farben in die
    // Dokumentpalette, Seitenformat mit Satzspiegel und Raster, Masterseite (Ebene «CI: <Name>») und der Verweis.
    // Ein Rückgängig-Schritt. packagePath wird relativ zum Dokument gespeichert, wenn möglich.
    void applyCi(const ci::Resolved& resolved, const QString& packagePath, const QString& label);
    // Verweis lösen: Stile und Farben bleiben als eigene des Dokuments, Sperren entfallen
    void unlinkCi();
    // Gesperrt durch das CI? lockedBy = Name des sperrenden CI («gesperrt durch CI <Name>»)
    bool isCiLocked(ci::Kind kind, const QString& name, QString* lockedBy = nullptr) const;
    // Stilart des Stile-Andockfensters ("paragraph", "character", "color", "object") und Name
    bool isStyleCiLocked(const QString& kind, const QString& name, QString* lockedBy = nullptr) const;
    bool isStyleFromCi(const QString& kind, const QString& name) const;
    // Fremde Farben bzw. Schriften verboten: nur CI-Werte
    bool ciAllowsColor(const Color& color) const;
    bool ciAllowsFill(const Fill& fill) const;
    bool ciAllowsFont(const QString& family) const;
    // CI-Prüfung (Menü und vor dem PDF-Export)
    QList<ci::Violation> checkCi() const { return ci::check(*m_doc, ciLink()); }
    // Objekte (JSON wie in der Zwischenablage) einfügen, mittig an center bzw. auf der Seite; ein Rückgängig-Schritt,
    // die neuen Objekte werden ausgewählt (Logo aus dem CI hineinziehen)
    QList<NodeId> insertObjects(const QJsonArray& objects, std::optional<QPointF> center, const QString& label);
    // Tooltip für gesperrte Bedienelemente
    static QString ciLockedText(const QString& ciName);

    // --- «Einfach»: Seitenleiste (ROKA 14.12.2026, Etappe B1; EditorSimple.cpp) ---------------------------------------
    // Objekt mittig um center (Seite) bzw. auf der Seitenmitte einfügen und wählen; ein Rückgängig-Schritt
    NodeId insertCentered(std::unique_ptr<DrawObject> object, std::optional<QPointF> center, const QString& label);
    // Vorlage «Auf diese Seite anwenden»: die Objekte der Seite page von source (davor die ihrer Masterseite) ersetzen die
    // Objekte der aktuellen Seite (bearbeitbare Ebenen), gleichmässig eingepasst und mittig. Fehlende Stile der Vorlage
    // kommen dazu. Ein Rückgängig-Schritt; false = nichts zu übernehmen
    bool applyTemplatePage(const Document& source, int page, const QString& label);
    // Vorlage «Als neue Seite einfügen»: alle Seiten von source nach der aktuellen Seite, in der Grösse der aktuellen Seite
    // (Inhalt eingepasst und mittig). Ein Rückgängig-Schritt; die erste neue Seite wird aktuell. Index (-1 = nichts)
    int insertTemplatePages(const Document& source, const QString& label);
    // Nur die Seiten pages (Indizes in source, in dieser Reihenfolge) als neue Seiten nach der aktuellen (ROKA 15.12.2026)
    int insertTemplatePages(const Document& source, const QList<int>& pages, const QString& label);
    // «Alle Seiten ersetzen»: das Dokument bekommt die Seiten von source (in der Seitengrösse der aktuellen Seite, Inhalt
    // eingepasst und mittig), die bisherigen Seiten fallen weg (in allen Sprachen). Ein Rückgängig-Schritt; erste Seite aktuell
    bool replacePagesWithTemplate(const Document& source, const QString& label);
    // Fotorahmen: Bild als einziger Inhalt des SuperClips clip (deckend und mittig); bisheriger Inhalt fällt weg.
    // Ein Rückgängig-Schritt; liefert das Bild (InvalidNodeId = kein lesbares Bild oder kein SuperClip)
    NodeId fillPhotoFrame(NodeId clip, const QByteArray& encoded, const QString& name, const QString& label);
    // Ausblenden («Einfach» › Ebenen, Auge); ein Rückgängig-Schritt
    void setObjectHidden(NodeId id, bool hidden);
    // Stapelreihenfolge: id direkt vor bzw. hinter target legen (auch in dessen Ebene); ein Rückgängig-Schritt
    void moveObjectRelativeTo(NodeId id, NodeId target, bool inFront);
    // Hintergrund der aktuellen Seite («Einfach» › Elemente › Hintergründe, ROKA 15.12.2026): object kommt allein auf die
    // gesperrte Ebene «Hintergrund» ganz unten (wird bei Bedarf angelegt); ein vorhandener Hintergrund wird ersetzt, nie
    // gestapelt. Ein Rückgängig-Schritt; liefert das Objekt
    NodeId setPageBackground(std::unique_ptr<DrawObject> object, const QString& label);
    // Hintergrund der aktuellen Seite entfernen (die Ebene fällt mit weg); false = es gab keinen
    bool removePageBackground(const QString& label);
    // Ebene «Hintergrund» der aktuellen Seite bzw. das Hintergrundobjekt darauf (nullptr = keine)
    const Layer* pageBackgroundLayer() const;
    const DrawObject* pageBackground() const;
    static QString backgroundLayerName() { return QStringLiteral("Hintergrund"); }
    // Hintergrund bearbeiten («Einfach», ROKA 19.12.2026): Liegt id auf der gesperrten Ebene «Hintergrund» (unterste Ebene
    // einer Seite)? Ist genau der Hintergrund der aktuellen Seite gewählt?
    bool isPageBackground(NodeId id) const;
    bool pageBackgroundSelected() const;
    // Hintergrund der aktuellen Seite wählen (bleibt gesperrt); false = keiner bzw. ausgeblendet
    bool selectPageBackground();
    // Hintergrund der aktuellen Seite ändern (Füllung, Transparenz), trotz Sperre; ein Rückgängig-Schritt.
    // false = keiner oder nichts geändert
    bool modifyPageBackground(const std::function<void(DrawObject&)>& fn, const QString& label);
    // Füllung des Hintergrunds der aktuellen Seite; colorStyle: Hausfarbe als Verweis (nur bei gleichmässiger Füllung). Das
    // CI kann fremde Farben ablehnen. Ein Rückgängig-Schritt; false = keiner, abgelehnt oder unverändert
    bool setPageBackgroundFill(const Fill& fill, const QString& label, const QString& colorStyle = QString());
    // «Lösen»: der Hintergrund wird ein gewöhnliches, entsperrtes Objekt zuunterst auf der untersten bearbeitbaren Ebene der
    // Seite (gleiche Lage), die Ebene «Hintergrund» fällt weg; gewählt, ein Rückgängig-Schritt. InvalidNodeId = keiner
    NodeId detachPageBackground(const QString& label);
    // Layout («Einfach» › Layouts, ROKA 15.12.2026): objects (Seitenkoordinaten) auf die aktuelle Seite, mit replace werden
    // vorher die Objekte der Seite entfernt (bearbeitbare Ebenen; der gesperrte Hintergrund bleibt). Ein Rückgängig-Schritt,
    // nichts gewählt; liefert die neuen Objekte (leer = nichts eingefügt). guides: Hilfslinien des Layouts auf die Seite
    // (Guide::layout, «Fortgeschritten», ROKA 24.12.2026); replace entfernt auch die Layout-Linien der Seite
    QList<NodeId> applyPageLayout(std::vector<std::unique_ptr<DrawObject>> objects, bool replace, const QString& label,
                                  const QList<Guide>& guides = {});
    // Liegen auf der aktuellen Seite Objekte, die ein Layout ersetzen würde (sichtbare, nicht gesperrte Ebenen)?
    bool pageHasEditableObjects() const;

    // --- «Einfach»: Textfeld und Griffe für Einsteiger (ROKA 15.12.2026; EditorSimpleText.cpp) --------------------------
    // Schrift eines Mengentexts gleichmässig skalieren: Grösse, Abstände, Einzüge und Tabulatoren (der Rahmen nimmt eine
    // Skalierung der Matrix auf, die Schrift nicht)
    static void scaleTextContent(TextObject& text, double s);
    // Lässt sich die Breite des Textes am Seitengriff ändern, ohne die Schrift zu strecken? (nicht gedreht, gespiegelt,
    // an einem Pfad, in einer Hülle; Grafiktext nur gleichmässig skaliert)
    static bool textWidthAdjustable(const TextObject& text);
    // Seitengriff an einem Text («Einfach»): Rahmen von left bis right (Seite, mm), oben bleibt; keepRight = die rechte
    // Kante bleibt, wenn die Breite das Minimum (ein Geviert) unterschreitet. Mengentext bricht neu um; Grafiktext wird
    // zum Textfeld mit automatischer Höhe (gleiche Schrift, die Skalierung der Matrix geht in die Schriftgrösse).
    // Ein Rückgängig-Schritt; false = geht nicht (textWidthAdjustable)
    bool setTextFrameSpan(NodeId id, double left, double right, bool keepRight, const QString& label);
    // Eckgriff in «Einfach»: Auswahl mit m gleichmässig um s skalieren, Mengentext und Textfelder samt Schrift (auch in
    // Gruppen); ein Rückgängig-Schritt
    void scaleSelectionWithText(const QTransform& m, double s, const QString& label);
    // «An Seite ausrichten» (Kontextleiste und Kontextmenü von «Einfach»): die Auswahl als Ganzes an Kante bzw. Mitte der
    // Seite; ein Rückgängig-Schritt
    void alignSelectionToPage(align::H h, align::V v);
    // «Format übertragen»: Kontur, Füllung bzw. Textformat und Transparenz von source auf target (zwischen Text und Form
    // die Farbe, bei Bildern nur Rand und Transparenz); ein Rückgängig-Schritt, false = nichts geändert
    bool transferFormat(NodeId source, NodeId target);

signals:
    // Eine Änderung wurde abgelehnt, weil das CI sie verbietet (Meldung für die Statusleiste)
    void ciRefused(const QString& message);
    void superClipEditChanged(NodeId clip);
    void documentReplaced();
    void documentChanged();
    void selectionChanged();
    void guideSelectionChanged(int index);
    void currentPageChanged(int index);
    void modifiedChanged(bool modified);
    void drawingSymmetryChanged();

private:
    LabelValueSink m_labelValueSink;
    LabelFieldHooks m_labelFieldHooks;
    // CI-Sperren durchsetzen (EditorCi.cpp): gesperrte Stile und Farbstile bekommen ihren CI-Wert zurück, gelöschte
    // kommen wieder. true = etwas wurde zurückgesetzt (message: Meldung dazu)
    bool enforceCiLocks(StyleSheet& sheet, QString* message) const;
    // Farbe verboten? Dann ciRefused melden und true liefern
    bool refuseCiFill(const Fill& fill);
    bool refuseCiColor(const std::optional<Color>& color);
    // Seitenformat durch das CI gesperrt? Dann melden und true liefern
    bool refuseCiPage();
    // Neuer Speicherort: Pfad des CI-Pakets im Verweis relativ dazu (ohne Rückgängig-Schritt)
    void updateCiPath(const QString& filePath);
    // Gelesener CI-Verweis, solange sich sein JSON nicht ändert (wird bei jeder Änderung des Dokuments gefragt)
    mutable QJsonValue m_ciRaw;
    mutable ci::Link m_ciCached;
    void onDocumentChanged();
    // Oberste ausgewählte Objekte in Baumreihenfolge; gesperrte nur auf Wunsch
    QList<NodeId> topLevelSelection(bool includeLocked = false) const;
    NodeId m_activeLayer = InvalidNodeId;
    std::optional<PathEffect> m_drawingSymmetry;
    std::optional<PathEffect> m_drawingPerspective;
    std::optional<std::pair<QPointF, QPointF>> m_dragCorners;
    bool m_syncingEffects = false;
    // Verknüpfte Effekte nachführen (ohne eigenen Rückgängig-Schritt: sie folgen immer der Quelle)
    void syncLinkedEffects();
    // Seitenzahl-Felder ohne eigenen Zeichenkontext: aktuelle Seite
    void syncFieldContext() const;
    // Auswahl ohne Objekte auf verborgenen oder gesperrten Ebenen
    void dropUneditableFromSelection();
    // Vor dem Löschen: Ketten um die gelöschten Rahmen herum neu schliessen; fällt der erste
    // Rahmen weg, übernimmt der nächste verbleibende den Text
    void closeTextChains(Transaction& tx, const QList<NodeId>& removed) const;
    // Vor dem Löschen: Verbindungslinien zu gelöschten Objekten an Ort und Stelle lösen
    void detachConnectors(Transaction& tx, const QList<NodeId>& removed) const;
    // Seite und Index in deren Liste für einen Index in guides()
    std::pair<NodeId, int> guideSlot(int index) const;
    // Kinder von parent in die Reihenfolge order bringen (nur nötige Verschiebungen)
    void reorder(class Transaction& tx, NodeId parent, const QList<NodeId>& order);

    // Ausgewählte Objekte auf target(s) übertragen (Eigenschaften kopieren, Rechts ziehen)
    void copyProperties(const DrawObject& source, const QList<NodeId>& targets, int what);

    std::unique_ptr<Document> m_doc;
    struct DocumentSlot {
        std::unique_ptr<Document> doc; // leer beim aktiven Dokument (liegt in m_doc)
        QString filePath;
        int page = 0;
        QList<NodeId> selection;
        QVariant view;
    };
    std::vector<DocumentSlot> m_slots;
    int m_active = 0;
    void parkActive();
    void install(std::unique_ptr<Document> doc, const QString& filePath);
    NodeId m_clipEdit = InvalidNodeId;
    QString m_filePath;
    int m_currentPage = 0;
    QList<NodeId> m_selection;
    bool m_marquee = false;
    bool m_pageSizeForAllPages = true;
    std::function<void()> m_repeat;
    QString m_repeatLabel;
    void remember(const QString& label, std::function<void()> fn)
    {
        m_repeatLabel = label;
        m_repeat = std::move(fn);
    }
    NodeId symbolLayer(Transaction* tx);
    int m_selectedGuide = -1;
    bool m_treatAllAsFilled = true;
    Style m_defaultStyle;
    ShapeDefaults m_shapeDefaults;
    SnapSettings m_snap;
};

} // namespace vek
