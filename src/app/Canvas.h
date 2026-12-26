#pragma once

#include "BaselineGrid.h"
#include "Output3D.h"
#include "Scene3D.h"
#include "TextFlow.h"
#include "Editor.h"
#include "Languages.h"
#include "SnapEngine.h"
#include "Tool.h"

#include <QHash>
#include <QSet>
#include <QVariant>
#include <QWidget>

#include <array>
#include <atomic>
#include <memory>
#include <optional>
#include <QCursor>
#include <QImage>

class QVariantAnimation;

namespace vek {

class TableObject;

class Object3D;
class MockupObject;
class Rotate3DTool;

enum class ToolId {
    Pick, Shape, Crop, Knife, Eraser, Zoom, Freehand, Line, Bezier, ArtisticMedia, Rectangle, Ellipse, Polygon,
    Star, ComplexStar, InteractiveFill, Text, Transparency, Blur, Spiral, GraphPaper, Pan, DimensionParallel,
    DimensionHV, DimensionAngle, Connector, ConnectorAngle, ConnectorRound, SmartDrawing, Table, Mesh, ColorPipette, AttributePipette, Perspective, DropShadow, Blend, Contour, Distort, Envelope, Extrude, BSpline, VirtualDelete, Pen, Polyline, ThreePointCurve,
    ThreePointRectangle, ThreePointEllipse, Smear, Smudge, Roughen, Twirl, Attract, Repel, FreeTransform, SmartFill, PerfectBasic, PerfectArrow,
    PerfectFlowchart, PerfectBanner, PerfectCallout, BlockShadow, LiveSketch, Rotate3D, Count
};

// Lage eines Mengentextrahmens (für Ketten): lokal 0..size, transform = lokal -> Seite
struct TextFrameGeometry {
    NodeId id = 0;
    QTransform transform;
    QSizeF size;
    bool visible = true; // liegt auf der angezeigten Seite oder der Masterseite
    QList<double> grid;  // Grundlinienraster lokal zum Rahmen (mm), leer = keins
    TextFlow::FrameOptions options; // Spalten und Textumfluss
    bool autoHeight = false; // Höhe folgt dem Text (TextObject::growsWithText)
};

class ArtisticMediaTool;
class CropTool;
class EraserTool;
class PickTool;
class ShapeTool;
class MeshTool;
class TableTool;
class TextTool;

// Zeichenfläche: zeigt die aktuelle Seite samt Masterseite und Hilfslinien, verteilt Maus
// und Tastatur an das aktive Werkzeug. Ansicht = Zoom (Pixel je mm) + Lage des Seitenursprungs.
class Canvas : public QWidget {
    Q_OBJECT

public:
    explicit Canvas(Editor& editor, QWidget* parent = nullptr);
    ~Canvas() override;

    Editor& editor() { return m_editor; }
    const Editor& editor() const { return m_editor; }

    void setTool(ToolId id);
    // Leertaste: zwischen Auswahl und zuletzt benutztem Zeichenwerkzeug wechseln
    void togglePickTool();
    // Auswahl schubsen; scale 1 = Super-Schubsen, -1 = Mikro-Schubsen
    void nudge(int dx, int dy, int scale);
    ToolId toolId() const { return m_toolId; }
    ShapeTool& shapeTool() const;
    MeshTool& meshTool() const;
    TableTool& tableTool() const;
    Tool* currentTool() const { return tool(); }
    // Griffe und Hilfslinien des Werkzeugs zeichnen (aus: Release-Prüfung vergleicht Bilder mit und ohne)
    void setToolOverlayVisible(bool on)
    {
        m_toolOverlay = on;
        update();
    }
    PickTool& pickTool() const;
    // Griffe für Einsteiger (Perspektive «Einfach», ROKA 15.12.2026; das Hauptfenster schaltet sie): sichtbarer Drehgriff
    // unter der Auswahl, kein Dreh-/Neigemodus beim zweiten Klick, Text ohne Strecken (Seitengriffe ändern die Breite
    // eines Textfelds, Ecken skalieren samt Schrift), keine Laschen zum Verketten
    void setBeginnerHandles(bool on)
    {
        m_beginnerHandles = on;
        update();
    }
    bool beginnerHandles() const { return m_beginnerHandles; }
    Rotate3DTool& rotate3DTool() const;
    CropTool& cropTool() const;
    EraserTool& eraserTool() const;
    ArtisticMediaTool& mediaTool() const;
    TextTool& textTool() const;
    // Objekte werden gerade vom Werkzeug als Arbeitskopie gezeigt (Text bearbeiten)
    void setHiddenObjects(const QList<NodeId>& ids);
    void setHiddenObject(NodeId id) { setHiddenObjects(id != 0 ? QList<NodeId>{id} : QList<NodeId>()); }

    // Verkettete Mengentextrahmen: alle Rahmen der Kette von id in Flussreihenfolge
    QList<TextFrameGeometry> textChainGeometry(NodeId id) const;
    // Laschen oben und unten in der Mitte der Rahmen und blaue Pfeile von
    // Rahmen zu Rahmen. Die untere Lasche des letzten Rahmens zeigt Überlauf (▼); overflow
    // leer = Zustand aus dem Dokument.
    void paintTextChain(QPainter& p, const QList<TextFrameGeometry>& frames, std::optional<bool> overflow) const;
    // Untere Lasche des letzten Rahmens unter der Maus (Bildschirmkoordinaten): Index in frames,
    // sonst -1. Ein Rahmen hat höchstens einen Folgerahmen; verknüpfte Laschen bieten nichts an.
    int textLinkTabAt(const QPointF& screen, const QList<TextFrameGeometry>& frames) const;
    // Werkzeug meldet geänderten Zustand (z.B. gewählte Knoten) an die Eigenschaftsleiste
    void notifyToolState() { emit toolStateChanged(); }

    double zoom() const { return m_zoom; }
    // Bildschirmlage von Seitenpunkt (0,0); setOrigin verschiebt die Ansicht (Rollbalken)
    QPointF origin() const { return m_origin; }
    void setOrigin(const QPointF& origin);
    // Bereich für die Rollbalken (Koordinaten der aktuellen Seite): Seite(n) und alle Objekte, ringsum eine
    // halbe Seite Arbeitsfläche
    QRectF scrollExtent() const;
    // Zoom und Lage zum Merken je Dokumentfenster; ungültig = Seite einpassen
    QVariant viewState() const { return QVariantList{m_zoom, m_origin}; }
    void setViewState(const QVariant& state);
    QTransform viewTransform() const;
    // Übersetzte Seite: was sich im Original geändert hat, orange umrahmt (ROKA 01.12.)
    const QList<doclang::SourceChange>& sourceChanges() const;
    QPointF toDoc(const QPointF& screen) const;
    QPointF toScreen(const QPointF& doc) const;
    double pixelsToDoc(double px) const { return px / m_zoom; }

    // Zoom in Prozent: 100 % = Originalgrösse am Bildschirm
    double zoomPercent() const;
    void setZoomPercent(double percent);
    void fitPage();
    // Gemerkte Zwischenbilder (Effekte, Überblendungen, Ausschnitte) verwerfen und neu malen: die Etikettenvorschau ändert den Datensatz, ohne dass sich
    // ein Objekt ändert, und ein Text mit Schatten oder Ausschnitt zeigte sonst das Bild der vorigen Zeile
    void invalidateRenderCaches();
    void zoomToRect(const QRectF& docRect);
    void zoomBy(double factor, const QPointF& screenAnchor);
    void zoomIn() { zoomBy(1.25, rect().center()); }
    void zoomOut() { zoomBy(1.0 / 1.25, rect().center()); }

    bool guidesVisible() const { return m_guidesVisible; }
    void setGuidesVisible(bool visible);
    // Ausgewählte Hilfslinie (liegt im Editor), Vorschau beim Ziehen und Drehen
    int selectedGuide() const { return m_editor.selectedGuide(); }
    void setSelectedGuide(int index) { m_editor.setSelectedGuide(index); }
    void setGuidePreview(std::optional<Guide> guide);
    int guideAt(const QPointF& screen) const;
    // Sichtbares Stück einer Hilfslinie in Bildschirmkoordinaten, inset px vom Rand entfernt
    bool guideSegment(const Guide& guide, double inset, QPointF* a, QPointF* b) const;

    // Grundlinienraster: Griffe links und rechts der Seite (Auswahlwerkzeug), Vorschau beim Ziehen
    bool baselineGridShown() const;
    int baselineHandleAt(const QPointF& screen) const;
    void setBaselinePreview(std::optional<BaselineGrid> grid);

    // Farbe aus der Palette zuerst dem Werkzeug anbieten (z.B. Farbstopp der interaktiven Füllung)
    bool offerPaletteColor(const std::optional<Color>& color, bool fill);

    // Vorschau eines Effekts (Transparenz, Unschärfe) beim Ziehen, bevor er ins Dokument kommt
    void setEffectPreview(NodeId id, Effect effect, const Ramp& ramp);
    void clearEffectPreview();

    // Seite ohne Werkzeuge, Hilfslinien und Gitter in einen beliebigen Maler zeichnen (Drucken,
    // Export, Vollbildvorschau): pxPerMm Massstab, offset = Lage des Seitenursprungs im Gerät.
    // background: Seitenhintergrund mitzeichnen (Optionen > Hintergrund drucken und exportieren)
    void renderPage(QPainter& p, int pageIndex, double pxPerMm, const QPointF& offset, bool background) const;
    // Wie renderPage, aber für eine beliebige Seite (auch eine lose, nicht im Dokument: Etikett mit eigenen Werten);
    // pageIndex dient der Seitennummer und dem Grösse-Rückfall. Klone, Verbinder und Textketten suchen ihr Ziel im Dokument.
    void renderPageNode(QPainter& p, const Page& page, int pageIndex, double pxPerMm, const QPointF& offset, bool background) const;
    // Seitenhintergrund (Farbe oder Bitmap) in Bildschirmkoordinaten des aktuellen Massstabs
    void paintBackground(QPainter& p, const QRectF& pageRect) const;
    // Objekt mit zusätzlicher Transformation (Seitenkoordinaten) zeichnen, z.B. beim Ziehen
    void paintObjectPreview(QPainter& p, const DrawObject& o, const QTransform& extra) const;
    // Objekt, das (noch) nicht im Dokument steht, wie im Dokument zeichnen (Arbeitskopien der Werkzeuge)
    void paintObjectDirect(QPainter& p, const DrawObject& o) const;
    // Mockups (CanvasMockup.cpp): Foto mit dem Design in den Flächen. scale = Anteil der vollen Fotogrösse (1 = volle
    // Auflösung); das Design einer Fläche (Seite bzw. Objekte auf Papierweiss) in px Bildpunkten, null = keine Quelle
    QImage mockupImage(const MockupObject& o, double scale = 1.0) const;
    QImage mockupDesign(const MockupObject& o, int surface, const QSize& px) const;
    void paintMockup(QPainter& p, const MockupObject& o) const;
    // Objekt samt seinen Bitmap-Effekten gerastert (ohne Unschärfe/Transparenz/Schatten):
    // image deckt rect (Seite, mm) mit pxPerMm. count = nur die ersten count Effekte (-1 = alle).
    // silhouette: statt Füllung und Kontur die Form deckend (Maske eines SuperClip-Rahmens).
    struct EffectRaster {
        QImage image;
        QRectF rect;
    };
    EffectRaster rasterizeWithEffects(const DrawObject& o, double pxPerMm, int count = -1, bool silhouette = false) const;
    // Bild darin (auch in Gruppen): als SuperClip-Rahmen maskiert es mit seiner Deckkraft
    static bool containsImage(const DrawObject& o);
    // Rechnet gerade Live-Effekte im Hintergrund (Anzahl Objekte)
    int pendingEffects() const { return int(m_fxPending.size()); }
    // Doppelseiten: zweite Seite neben der aktuellen (Index, Versatz in mm), -1 = keine
    std::pair<int, double> facingPartner() const;

    // --- Buchansicht (ROKA 30.11.) -------------------------------------------------------------------
    // Das Dokument liegt wie ein Büchlein auf dem Tisch (Dokumentoption doc/layout/book): Titelseite allein rechts,
    // dann Doppelseiten; Eselsohr unten rechts blättert vor, unten links zurück. Objekte über den Bund erscheinen auf
    // beiden Seiten (auch in PDF und Druck).
    bool bookView() const;
    void setBookView(bool on);
    // Doppelseiten gehören zum Dokument, nicht zur Ansicht (Dokumentoption doc/layout/spreads, gesetzt sobald die
    // Buchansicht einmal an war): Objekte über den Bund werden in jeder Ansicht auf beiden Seiten gezeigt und ausgegeben
    bool spreadsDocument() const;
    // Um eine Doppelseite weiter (+1) bzw. zurück (-1), mit Blätter-Animation
    void flipPage(int direction, bool animate = true);
    bool isFlipping() const { return m_flip.has_value(); }
    // Doppelseite der Seite index in der Buchansicht: (linke, rechte) Seite, -1 = keine
    std::pair<int, int> spreadOf(int index) const;

    // --- Sprachen nebeneinander (mehrsprachige Dokumente, ROKA 30.11.) ----------------------------
    // Dieselbe Seite in einer zweiten Sprache daneben (nur Anzeige; ein Klick darauf wechselt die Sprache). Mit
    // Doppelseiten liegt die Doppelseite der zweiten Sprache darunter, so bleibt die Buchansicht Zeile für Zeile.
    void setCompareLanguage(const QString& code);
    QString compareLanguage() const { return m_compareLanguage; }
    // Versatz der Vergleichsseite zur aktuellen Seite (mm); leer = keine Vergleichsansicht
    std::optional<QPointF> compareOffset() const;
    // Aktuelle Seite (mit Partnerseite) und Vergleichsseite einpassen
    void fitCompare();

    // --- Mehrseitenansicht --------------------------------------------------------------------
    // Alle Seiten nebeneinander und bearbeitbar (Dokumentoption doc/layout/multiPage). Werkzeuge
    // rechnen weiter in Koordinaten der aktuellen Seite; ein Klick auf eine andere Seite macht
    // sie zur aktuellen, ohne dass sich die Ansicht verschiebt.
    bool multiPageView() const;
    // Schaltet um und passt alle Seiten (bzw. die aktuelle Seite) ein
    void setMultiPageView(bool on);
    // Lage aller Seiten im Arbeitsbereich (mm); in der Einzelseitenansicht alle bei (0,0)
    QList<QRectF> pageLayout() const;
    // Seite index in Koordinaten der aktuellen Seite
    QRectF pageRect(int index) const;
    // Seite unter einem Bildschirmpunkt (-1 = keine); Einzelseitenansicht: nur die aktuelle
    int pageAt(const QPointF& screen) const;
    // Seitenname über einer Seite (Bildschirmkoordinaten), -1 = keiner
    QRectF pageLabelRect(int index) const;
    int pageLabelAt(const QPointF& screen) const;
    QString pageTitle(int index) const;
    void fitAllPages();
    // Am Namen markierte Seite (blau, mit Griffen zum Ändern der Grösse)
    bool pageSelected() const { return m_pageSelected; }
    void setPageSelected(bool on);
    // Griffe der markierten Seite: 0..7 im Uhrzeigersinn ab oben links, -1 = keiner
    int pageHandleAt(const QPointF& screen) const;

    // Blauer Hinweis wie "Knoten" oder "Hilfslinie" an der Einrast-Stelle
    void paintSnapHint(QPainter& p, const SnapResult& snap) const;
    void paintSpacingMarks(QPainter& p, const SnapResult& snap) const; // gleiche Abstände (B3)

    static QColor previewColor() { return QColor(0x1e, 0x88, 0xe5); }

signals:
    void cursorMoved(const QPointF& doc);
    void toolChanged(ToolId id);
    void toolStateChanged();
    // Rechtsklick auf ausgewählte Objekte: das Hauptfenster zeigt das Kontextmenü
    void contextMenuRequested(const QPoint& globalPos);
    // Rechtsklick auf eine Hilfslinie (Index in Editor::guides(), schon ausgewählt)
    void guideContextMenuRequested(int index, const QPoint& globalPos);
    // Rechtsklick auf den Griff einer Grundlinie (Index im Grundlinienraster)
    void baselineContextMenuRequested(int index, const QPoint& globalPos);
    // Mehrseitenansicht: Rechtsklick auf den Namen einer Seite (schon aktuell und markiert)
    void pageContextMenuRequested(int index, const QPoint& globalPos);
    // Doppelklick mit dem Auswahlwerkzeug auf ein Objekt mit eigenem Dialog (QR-Code)
    void objectEditRequested(vek::NodeId id);
    // Vektordateien (PDF, SVG, EPS, AI, DXF, CDR …) auf die Seite gezogen; at = Stelle auf der Seite
    void vectorFilesDropped(const QStringList& paths, const QPointF& at);
    void viewChanged();
    // Klick auf die Vergleichsseite: in diese Sprache wechseln (page: angeklickte Seite)
    void compareLanguageClicked(const QString& code, int page);

private:
    QString m_compareLanguage;
    mutable QString m_changesKey;
    mutable QList<doclang::SourceChange> m_changes;
    struct Flip {
        int direction = 0;
        double spine = 0.0, top = 0.0; // Rücken und Oberkante am Bildschirm
        QSizeF size;                   // Seite in Bildschirmpunkten
        QImage fromLeft, fromRight, toLeft, toRight;
        double t = 0.0;
    };
    std::optional<Flip> m_flip;
    QVariantAnimation* m_flipAnimation = nullptr;
    double m_curlHover[2] = {0.0, 0.0}; // 0 zurück (links), 1 vor (rechts)
    QVariantAnimation* m_curlAnimation[2] = {nullptr, nullptr};
    bool m_curlCursor = false;
    QCursor m_cursorBeforeCurl;
    int m_lastBookPage = -1;
    std::optional<std::pair<int, double>> bookPartner(int index) const;
    void paintBookTable(QPainter& p) const;
    void paintBookShadow(QPainter& p, const QRectF& spread) const;
    // curls: Eselsohren (nicht beim zweiten Büchlein der Vergleichssprache)
    void paintBookDecor(QPainter& p, const QRectF& pageRect, bool curls = true);
    void paintCurl(QPainter& p, const QRectF& page, bool leftSide, double hover);
    double curlSize(double hover) const;
    int curlAt(const QPointF& pos) const;
    void setCurlHover(int side);
    void paintFlip(QPainter& p);
    // Vergleichsseiten zeichnen (aktuelle Seite und Partner in der zweiten Sprache), Sprachnamen über den Seiten
    void paintCompare(QPainter& p, const QRectF& pageRect, bool border);
    void paintCompareLabels(QPainter& p, const QRectF& pageRect);
    void paintSourceChanges(QPainter& p) const;

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseDoubleClickEvent(QMouseEvent* e) override;
    void wheelEvent(QWheelEvent* e) override;
    void keyPressEvent(QKeyEvent* e) override;
    bool event(QEvent* e) override;
    void dragEnterEvent(QDragEnterEvent* e) override;
    void dragMoveEvent(QDragMoveEvent* e) override;
    void dropEvent(QDropEvent* e) override;
    void resizeEvent(QResizeEvent* e) override;
    void leaveEvent(QEvent* e) override;

private:
    void paintPage(QPainter& p, const Page& page) const;
    // Buch: Ablage auf dem Tisch, ausserhalb des Papiers (nicht zugeschnitten)
    void paintDesktop(QPainter& p) const;
    // Nur Objekte, die within (Koordinaten dieser Seite) berühren: Überstand der Nachbarseite über den Bund. Der ganze
    // Rest der Nachbarseite stünde sonst unsichtbar (beschnitten) im PDF – Leser und der eigene Import zeigten ihn doppelt
    void paintPageWithin(QPainter& p, const Page& page, const QRectF& within) const;
    void paintObject(QPainter& p, const DrawObject& o) const;
    void paintObjectSharp(QPainter& p, const DrawObject& o) const;
    // Wie paintObjectSharp, aber mit den Bitmap-Effekten des Objekts (gerastert)
    void paintObjectBody(QPainter& p, const DrawObject& o) const;
    bool showsBitmapEffects(const DrawObject& o) const;
    // Gerastertes Objekt mit Effekten für die aktuelle Ansicht bzw. Ausgabe (zwischengespeichert)
    EffectRaster liveEffectRaster(const DrawObject& o, bool silhouette = false) const;
    // Linse: was unter o liegt (Seite, Masterseite, Objekte davor) in ein Bild, verändert, auf o beschnitten
    void paintLens(QPainter& p, const DrawObject& o) const;
    void paintBelow(QPainter& p, const DrawObject& stop) const;
    void paintBevel(QPainter& p, const DrawObject& o) const;
    void paintSuperClipEdit(QPainter& p) const;
    // Kleine Leiste unter einem ausgewählten SuperClip (Bearbeiten, Auswählen, Extrahieren,
    // Sperren, Einpassen) bzw. "Fertig" während der Bearbeitung
    void updateClipBar();
    class SuperClipBar* m_clipBar = nullptr;
    struct ClipBarState {
        bool show = false;
        QPoint pos;
        bool editing = false;
        bool locked = false;
        bool cutOut = false;
        bool frameHidden = false;
        friend bool operator==(const ClipBarState&, const ClipBarState&) = default;
    };
    ClipBarState m_clipBarState;
public:
    SuperClipBar* superClipBar() const { return m_clipBar; }
private:
    // Drahtmodell-Linse: Objekte darunter in Kontur- und Füllfarbe der Linse
    mutable std::optional<std::pair<QColor, QColor>> m_wireLens;
public:
    // Hinterlegter Schatten unter o (auch für die Vorschau des Schattenwerkzeugs)
    void paintShadow(QPainter& p, const DrawObject& o, const DropShadow& shadow) const;
    // Abbildung Objekt -> Schatten (Seitenkoordinaten), perspektivisch an Unter-/Oberkante
    static QTransform shadowTransform(const QRectF& bounds, const DropShadow& shadow);
    // Bezugsrechteck des Schattens: bei freigestellten Bildern nur der deckende Teil (der Schlagschatten setzt an den
    // Füssen des Motivs an, nicht am durchsichtigen Rand darunter), sonst das Begrenzungsrechteck
    static QRectF shadowBounds(const DrawObject& o);
    // Kontur-Stufen eines Objekts (Seitenkoordinaten, von hinten nach vorn) mit Farben
    struct ContourStep {
        QPainterPath path;
        Color fill;
        std::optional<Color> stroke;
        bool front; // über dem Objekt (Stufen nach innen)
    };
    static QList<ContourStep> contourSteps(const DrawObject& o, const ContourEffect& c);
    // Seitenflächen der Extrusion (Seitenkoordinaten, von hinten nach vorn) mit Farben; nur die
    // hinter dem Objekt liegenden
    static QList<std::pair<QPolygonF, QColor>> extrusionFaces(const DrawObject& o, const Extrusion& e);
    // Alle Flächen von hinten nach vorn; front = vor der (gedrehten) Vorderfläche
    struct ExtrusionFace {
        QPolygonF polygon;
        QColor color;
        bool front = false;
    };
    static QList<ExtrusionFace> extrusionModel(const DrawObject& o, const Extrusion& e);
    // Fläche des Objekts (Seitenkoordinaten): Füllfläche, bei Text die Glyphen; withOutline:
    // samt Konturbreite
    static QPainterPath objectArea(const DrawObject& o, bool withOutline);
    // Fläche des Blockschattens (Seitenkoordinaten); zwischengespeichert, solange sich Objekt und
    // Einstellungen nicht ändern
    static QPainterPath blockShadowShape(const DrawObject& o, const BlockShadow& s);
    // Innenschatten: im Objekt über seiner Füllung, auf die Form beschnitten
    void paintInnerShadow(QPainter& p, const DrawObject& o, const DropShadow& shadow) const;
    // Was beim Mischen als Untergrund gilt, wenn er neu gezeichnet werden muss (PDF, SVG, Drucker)
    enum class Backdrop { Below, Underlay, Whole };
    // Zwischenbild layer (logische Lage topLeft) mit Mischmodus auf p zeichnen. Rastergeräte:
    // QPainter-Modus bzw. Untergrund aus dem Gerät gelesen; sonst Untergrund neu zeichnen und
    // das Ergebnis als Bild einsetzen (was unter o liegt; Underlay: samt Schatten/Extrusion von
    // o, Whole: samt o)
    void drawBlended(QPainter& p, const QImage& layer, const QPointF& topLeft, BlendMode mode, const DrawObject& o,
                     Backdrop backdrop) const;
    // SVG-Ausgabe: Mischmodi mit CSS-Entsprechung als mix-blend-mode statt gerastert. Solange die
    // Seite in einen QSvgGenerator gezeichnet wird, bekommen gemischte Teile eine Kenn-Deckkraft;
    // svgWithBlendModes ersetzt sie danach durch Deckkraft und style="mix-blend-mode:…".
    void beginSvgBlendModes() const;
    QByteArray svgWithBlendModes(const QByteArray& svg) const;
private:
    struct SvgBlendMark {
        QString mark;
        double opacity;
        QString css;
    };
    mutable std::optional<QList<SvgBlendMark>> m_svgBlend;
    // Kenn-Deckkraft für ein gemischtes Teil, nullopt = hier nicht möglich (dann rastern)
    std::optional<double> svgBlendMark(const QPainter& p, double opacity, BlendMode mode) const;
    // Alles unter stop (Seite, Masterseite, frühere Objekte auch in Gruppen und SuperClips)
    void paintBackdrop(QPainter& p, const DrawObject& stop, Backdrop backdrop) const;
    // Schatten, hintere Extrusionsflächen und hintere Konturstufen eines Objekts
    void paintUnderlay(QPainter& p, const DrawObject& o) const;
    mutable int m_warp = 0;                        // gedrehte Extrusion: Maler projektiv verzerrt
    // Platzierte Seite: Objekte der Quellseite unter der Transformation des Objekts, am Rahmen beschnitten (Maler
    // verzerrt wie bei der gedrehten Extrusion), dazu am Bildschirm Warnzeichen (Datei fehlt, Selbstbezug).
    // wireframe: nur Umrisse (Ansicht Drahtmodell)
    void paintPlacedPage(QPainter& p, const PlacedPageObject& o, bool wireframe = false, bool simple = false) const;
    void paintPlacedWarning(QPainter& p, const PlacedPageObject& o, const QString& text, bool error) const;
    // Dokumente, deren platzierte Seiten gerade gezeichnet werden (verschachtelt), und die gezeigten Seiten (Schutz
    // gegen Selbstbezug)
    mutable QList<placed::Context> m_placedContext;
    mutable QList<std::pair<const Document*, const Page*>> m_placedStack;
    mutable const DrawObject* m_noInner = nullptr; // Innenschatten dieses Objekts auslassen
public:
private:
    void strokeOnly(QPainter& p, const DrawObject& o) const;
public:
    // Kontur nach dem Konturstift (Ecken, Enden, Lage, Kalligrafie, Pfeile) in Bildschirmkoordinaten;
    // closed: die Form ist eine Fläche (innen/aussen gelten nur dann)
    static void strokeStyled(QPainter& p, const QPainterPath& screenPath, const Style& s, double zoom, bool closed,
                             const QPainterPath& arrowsPage = {}, const QTransform& view = {});
    // Tabelle zeichnen (Hintergründe, Text, Linien), nur der sichtbare Ausschnitt; auch für Vorschauen
    static void paintTable(QPainter& p, const TableObject& table, const QTransform& toScreen, double zoom);
private:
    void paintWireframe(QPainter& p, const DrawObject& o, bool simple) const;
public:
    // Ansicht > Einfacher Umriss … Pixel (Dokumentoption doc/general/viewMode)
    enum class ViewMode { Draft = 0, Enhanced = 1, SimpleWireframe = 2, Wireframe = 3, Normal = 4, Pixel = 5 };
    ViewMode viewMode() const;
    // Ganzseitenvorschau/Vorschau markierter Objekte: nur diese Objekte zeichnen (leer = alle)
    void setRenderFilter(const QList<NodeId>& ids) { m_renderFilter = ids; }
    // PDF-Ausgabe: Text als echte Schrift (Glyphenläufe, Schrift eingebettet) statt als Kurven
    void setTextAsGlyphs(bool on) { m_textAsGlyphs = on; }
    // PDF-Ausgabe: Verläufe, Muster und Maschen als Bitmap (für ältere RIPs)
    void setComplexFillsAsBitmaps(bool on) { m_complexFillsAsBitmaps = on; }
private:
    bool m_textAsGlyphs = false;
    bool m_complexFillsAsBitmaps = false;
    QList<NodeId> m_renderFilter;
    void paintGuides(QPainter& p) const;
    void paintGrid(QPainter& p, const QRectF& pageRect) const;
    void paintBaselineGrid(QPainter& p, const QRectF& pageRect) const;
    void paintBaselineHandles(QPainter& p, const QRectF& pageRect) const;
    // Lage der Griffe des Grundlinienrasters: rechte Kante der linken, linke Kante der rechten Griffe
    std::pair<double, double> baselineHandleColumns(const QRectF& pageRect) const;
    Tool* tool() const { return m_tools[static_cast<std::size_t>(m_toolId)].get(); }
    double pixelsPerMm100() const;
    double physicalPixelsPerMm() const;
public:
    // Schwenken (Hilfsmittel 'Schwenken'): Ansicht um Bildschirmpixel verschieben
    void panBy(const QPointF& delta);
private:
    // Mehrseitenansicht: Ansicht so nachführen, dass der Arbeitsbereich stehen bleibt, wenn die
    // aktuelle Seite wechselt oder sich die Anordnung ändert
    void syncLayoutOrigin();
    void paintOtherPages(QPainter& p, const QList<QRectF>& layout) const;
    void paintPageLabels(QPainter& p, const QList<QRectF>& layout) const;
    // Klick soll auf der aktuellen Seite bleiben (Auswahl oder eines ihrer Objekte unter dem Zeiger)
    bool keepsCurrentPage(const QPointF& screen) const;
    // Ein anklickbares Objekt der Seite «page» (ohne Masterseite) an «point» in deren Koordinaten, auch ausserhalb
    // ihres Seitenrands (Doppelseiten: Objekte über den Bund)
    bool pageHasObjectAt(int page, const QPointF& point, double tolerance) const;
    // Nach dem Verschieben: liegt die Mitte der Auswahl auf einer anderen Seite, kommt sie dorthin
    void moveSelectionToPageUnderIt(std::size_t undoMark);
    QRectF draggedPageRect(const QPointF& doc, Qt::KeyboardModifiers mods) const;
    QRectF labelRectAbove(const QRectF& screenPage) const;
    bool m_layoutMulti = false;
    QPointF m_layoutOffset;
    bool m_pageSelected = false;
    int m_pageHandle = -1;
    QPointF m_pageDragStart;
    std::optional<QRectF> m_pageDragRect;

    Editor& m_editor;
    std::array<std::unique_ptr<Tool>, static_cast<std::size_t>(ToolId::Count)> m_tools;
    bool m_toolOverlay = true;
    bool m_beginnerHandles = false;
    ToolId m_toolId = ToolId::Pick;
    ToolId m_lastDrawingTool = ToolId::Rectangle;
    double m_zoom = 2.0;
    QPointF m_origin; // Bildschirmlage von Seitenpunkt (0,0)
    bool m_panning = false;
    QPointF m_panStart;
    bool m_fitPending = true;
    // Ansicht seit der letzten automatischen Einpassung unberührt (gleicher Zoom und Ursprung): ändert sich die Grösse
    // (neues Dokumentfenster wird erst klein angelegt, dann maximiert), wird neu eingepasst (Video 61: 32 % statt ganze Seite)
    double m_autoFitZoom = 0.0;
    QPointF m_autoFitOrigin;
    void autoFit();
    bool m_guidesVisible = true;
    std::optional<Guide> m_guidePreview;
    std::optional<BaselineGrid> m_baselinePreview;
    QList<NodeId> m_hidden;
    // Beim Rendern ausserhalb der Zeichenfläche: Bereich des Geräts statt rect()
    mutable std::optional<QRectF> m_renderArea;
    mutable bool m_rendering = false;
    mutable bool m_output = false; // Druck/Export: nicht druckbare Ebenen auslassen
    mutable bool m_skipDesktop = false; // Buch: Ablage nicht mit dem Papier zuschneiden, sie kommt danach
    QRectF paintArea() const { return m_renderArea.value_or(QRectF(rect())); }
    // Hintergrund-Bitmap (eingebettet im Bildpool oder verknüpfte Datei), zwischengespeichert
    mutable QString m_backgroundSource;
    mutable QImage m_backgroundImage;
    QImage backgroundImage() const;
    struct EffectPreview {
        std::optional<Ramp> transparency;
        std::optional<Ramp> blur;
    };
    QHash<NodeId, EffectPreview> m_effectPreview;
    // Fertig berechnete Unschärfe/Transparenz je Objekt, gültig bis zur nächsten Änderung am
    // Dokument oder an der Ansicht (Weichzeichnen grosser Fotos dauert sonst bei jedem Neuzeichnen)
    struct EffectCache {
        QImage image;
        QRect target;
        QTransform view;
        qreal dpr = 1.0;
    };
    mutable QHash<NodeId, EffectCache> m_effectCache;
    // Gerasterte Überblendungen mit vielen Stufen, gültig solange Inhalt (fxKey) und Ansicht gleich bleiben
    struct BlendCache {
        QByteArray key;
        QImage image;
        QRect target;
        QTransform view;
        qreal dpr = 1.0;
    };
    mutable QHash<NodeId, BlendCache> m_blendCache;
    // SuperClip mit Bild- oder Effektrahmen: gerasterte Inhalte (ohne Maske) am Bildschirm; Umschalten innen/aussen
    // oder Rahmen zeigen maskiert dann nur neu (Video 59: ~3 s bei 6000 Zeichen Text)
    mutable QHash<NodeId, BlendCache> m_clipContentCache;
    mutable QHash<NodeId, BlendCache> m_clipMaskCache;
    // Gerasterte Bitmap-Effekte je Objekt: gültig, solange sich das Objekt (Inhalt laut
    // Serialisierung) und die Zoomstufe (Zweierpotenz) nicht ändern; Verschieben der Ansicht
    // rechnet nichts neu
    struct FxCache {
        QByteArray key;
        double pxPerMm = 0.0;
        EffectRaster raster;
    };
    // Je Objekt die letzten Stände, neuester zuerst: Rückgängig zeigt den vorigen sofort
    mutable QHash<quint64, QList<FxCache>> m_fxCache;
    // Auf dem Bildschirm rechnen die Effekte im Hintergrund (Impressionismus braucht Sekunden);
    // bis dahin zeigt die Ansicht den letzten Stand bzw. das Objekt ohne Effekt
    mutable QSet<QByteArray> m_fxPending;
    // je Objekt die zuletzt bestellte Rechnung; ältere, noch wartende werden übersprungen
    mutable QHash<quint64, std::shared_ptr<std::atomic<bool>>> m_fxLatest;
    mutable std::shared_ptr<class BusyScopeHolder> m_fxBusy;
    int m_fxEpoch = 0; // neues Dokument: Ergebnisse älterer Rechnungen verwerfen
    struct EffectSource {
        QImage image; // Objekt ohne Effekte, in der Grösse des Effektbilds
        QRectF rect;
        double pxPerMm = 0.0;
        QList<BitmapEffect> stack;
    };
    EffectSource effectSource(const DrawObject& o, double pxPerMm, int count, bool silhouette) const;
    void rememberEffect(quint64 slot, const QByteArray& key, double pxPerMm, const EffectRaster& raster) const;
    mutable QHash<NodeId, QByteArray> m_fxKeys; // Inhaltsschlüssel bis zur nächsten Dokumentänderung
    QByteArray fxKey(const DrawObject& o) const;
public:
    // 3D-Objekte: Szene statt der gespeicherten zeigen (Werkzeug "3D drehen" beim Ziehen);
    // interactive = gröber und mit wenigen Abtastwerten rechnen, damit es flüssig bleibt
    void set3DPreview(NodeId id, const std::optional<d3::Scene>& scene, bool interactive = true);
    const d3::Scene* preview3D(NodeId id) const;
    // Rechnet gerade ein 3D-Objekt der Ansicht (Fortschritt für die Statusleiste); done/total Abtastwerte
    bool rendering3D(int* done = nullptr, int* total = nullptr) const;
    // Druck und Export: alle 3D-Objekte der Seiten (Dokumentindizes) vorab in Ausgabeauflösung rechnen, mit Fortschritt
    // und «Abbrechen». pxPerMm = Auflösung des Geräts. false = abgebrochen oder Fehler (error: Meldung)
    bool prepare3DOutput(const QList<int>& pages, double pxPerMm, output3d::Device device, QString* error = nullptr) const;
    // Was ein 3D-Objekt in der Ausgabe rechnen lässt (pageScale = Massstab des Objekts auf der Seite, zoom = Bildpunkte
    // des Geräts je mm der Seite)
    output3d::Job outputJob3D(const Object3D& o, double pageScale, double zoom, output3d::Device device) const;
private:
    void paint3D(QPainter& p, const Object3D& o) const;
    QHash<NodeId, d3::Scene> m_3dPreview;
    bool m_3dInteractive = false;
    // Was unter einem 3D-Objekt mit Glas oder Spiegel liegt (gültig bis zur nächsten Dokumentänderung)
    struct Backdrop3D {
        double pxPerMm = 0.0;
        QRectF area;
        QImage image;
        QByteArray key;
    };
    Backdrop3D backdrop3D(const Object3D& o, const QRectF& area, double r, bool output) const;
    QByteArray sceneKey3D(const Object3D& o, const d3::Scene& scene, bool preview) const;
    mutable QHash<NodeId, Backdrop3D> m_3dBackdrop;
    mutable QHash<NodeId, Backdrop3D> m_3dBackdropOut; // Ausgabe: feiner
    mutable QHash<NodeId, std::pair<int, int>> m_3dProgress;
    mutable QHash<NodeId, QByteArray> m_3dSceneKeys; // Szenen-Hash bis zur nächsten Dokumentänderung
};

} // namespace vek
