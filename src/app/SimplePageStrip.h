#pragma once

#include "Node.h"

#include <QByteArray>
#include <QHash>
#include <QImage>
#include <QPointer>
#include <QWidget>

class QAction;
class QBoxLayout;
class QComboBox;
class QDockWidget;
class QMainWindow;
class QTimer;
class QToolButton;

namespace vek {

class Canvas;
class Editor;
class PageThumbnailList;

// Seitenstreifen der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2): ein Streifen mit den Miniaturen aller Seiten
// (zwischengespeichert, erst kurz nach einer Änderung und nur sichtbar neu gezeichnet), die aktuelle Seite markiert.
// Klick = zur Seite, Doppelklick = Seite einpassen, «+» = Seite gleicher Grösse nach der aktuellen, Ziehen = Reihenfolge
// (ein Rückgängig-Schritt), Kontextmenü Duplizieren / Löschen / Lage, «Rasteransicht» (Mehrseitenansicht), Zoomfeld.
// Lage (ROKA 18.12.2026): rechts senkrecht (Vorgabe: auf 16:9-Bildschirmen ist die Höhe knapp, Hochformate richten
// sich nach ihr) oder unten waagrecht wie bisher; Ansicht › Seiten rechts / Seiten unten, in den Einstellungen.
class SimplePageStrip : public QWidget {
    Q_OBJECT

public:
    SimplePageStrip(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    // Andockfenster (objectName simplePageStrip, ohne Titel, nicht lösbar, nicht schliessbar); zuerst unten, an seine
    // Lage kommt es mit applyPlacement, sobald «Einfach» es zeigt (die Andockfenster von «Fortgeschritten» bleiben)
    static QDockWidget* createDock(QMainWindow* window, SimplePageStrip* strip);

    enum class Placement { Right, Bottom };
    Placement placement() const { return m_placement; }
    bool isVertical() const { return m_placement == Placement::Right; }
    // Lage wählen: Streifen umordnen, Andockfenster verlegen, in den Einstellungen merken
    void setPlacement(Placement placement);
    // Andockfenster in den Bereich der Lage (nach restoreState: gespeicherte Lagen älterer Versionen haben es unten);
    // nur, solange es gezeigt wird, und erst, wenn das Hauptfenster steht (vor dem ersten Zeigen: danach)
    void applyPlacement();
    // Gespeicherte Lage; ältere Einstellungen (ohne Version) einmal auf die Vorgabe rechts
    static Placement storedPlacement();
    static constexpr auto kPlacementKey = "ui/simplePageStrip";
    static constexpr auto kPlacementVersionKey = "ui/simplePageStripVersion";
    static constexpr int kPlacementVersion = 1;
    // Ansicht › Seiten rechts / Seiten unten (objectName viewPageStripRight / viewPageStripBottom, eine Gruppe)
    QAction* placementAction(Placement placement) const { return placement == Placement::Right ? m_rightAction : m_bottomAction; }

    PageThumbnailList* list() const { return m_list; }
    QToolButton* addPageButton() const { return m_add; }
    QToolButton* gridButton() const { return m_grid; }
    QComboBox* zoomBox() const { return m_zoom; }
    // Kontextmenü einer Seite (Duplizieren, Löschen, Lage) bzw. des Streifens (Lage)
    void showPageMenu(int index, const QPoint& globalPos);
    void showStripMenu(const QPoint& globalPos);
    // Miniaturen gleich neu zeichnen (sonst kurz nach einer Änderung); Zahl der gezeichneten
    void updateThumbnails();
    int thumbnailCount() const;
    // Neu gezeichnete Miniaturen seit dem Start (Tests: der Zwischenspeicher wirkt)
    int renderedCount() const { return m_rendered; }
    // Grösse der Miniaturen (ROKA 19.12.2026: Streifen verstellbar): rechts ziehbar in der Breite, unten in der Höhe; die
    // Miniaturen, ihre Nummern, das «+» und die Raster-/Zoom-Bedienelemente skalieren mit. Je Lage in den Einstellungen
    // gemerkt (kExtentKeyRight / kExtentKeyBottom); ohne eigene Wahl richtet sich die Vorgabe nach der Fenstergrösse
    // (kompaktes Fenster: kleine Miniaturen, damit die Seite gross bleibt)
    int extent() const { return m_extent; }
    // Kompakt = kleine Miniaturen (unter kCompactBelowExtent): die Nummer steht in der Miniatur, unten Rasteransicht und
    // Zoom in einer Zeile
    bool isCompact() const { return m_compact; }
    // Streifen folgt dem Ziehen erst, wenn seine Grösse beim Start gesetzt ist (Tests warten darauf)
    bool isSizeTracking() const { return m_tracking; }
    static constexpr int kMinExtent = 40;
    static constexpr int kMaxExtent = 240;
    static constexpr int kDefaultExtent = 64;
    static constexpr int kCompactBelowExtent = 52;
    static constexpr auto kExtentKeyRight = "ui/simplePageStripExtentRight";
    static constexpr auto kExtentKeyBottom = "ui/simplePageStripExtentBottom";
    // Vorgabe nach der Fenstergrösse: rechts kompakt unter kCompactNarrowerThan Breite, unten unter kCompactBelow Höhe
    // (ROKA 15.12.2026: bei 768 px Höhe)
    static constexpr int kCompactBelow = 900;
    static constexpr int kCompactNarrowerThan = 1400;

protected:
    void showEvent(QShowEvent* e) override;
    void resizeEvent(QResizeEvent* e) override;
    void hideEvent(QHideEvent* e) override;
    void paintEvent(QPaintEvent* e) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void rebuild();
    void scheduleThumbnails();
    void syncZoom();
    QImage renderThumbnail(int index, int extent) const;

    Editor& m_editor;
    Canvas& m_canvas;
    PageThumbnailList* m_list = nullptr;
    QToolButton* m_add = nullptr;
    QToolButton* m_grid = nullptr;
    QComboBox* m_zoom = nullptr;
    QTimer* m_timer = nullptr;
    struct Thumbnail {
        QImage image;
        QByteArray signature;
        int extent = 0; // Grösse, in der sie gezeichnet ist
    };
    QHash<NodeId, Thumbnail> m_thumbnails;
    bool m_dirty = true;
    int m_rendered = 0;
    bool m_compact = false;
    int m_extent = 64;
    QBoxLayout* m_row = nullptr;
    QBoxLayout* m_right = nullptr;
    QPointer<QWidget> m_watched; // Fenster, dessen Grösse den kompakten Streifen bestimmt
    QPointer<QDockWidget> m_dock;
    Placement m_placement = Placement::Right;
    bool m_placementPending = false; // applyPlacement wartet, bis das Hauptfenster gezeigt ist
    static constexpr int kPlacementSettleMs = 300;
    QAction* m_rightAction = nullptr;
    QAction* m_bottomAction = nullptr;
    bool m_userSized = false; // eigene Grösse gewählt (sonst Vorgabe nach der Fenstergrösse)
    bool m_tracking = false; // Ziehen wird gelesen (erst nach dem Setzen der Grösse beim Start)
    bool m_overflow = false; // der Streifen rollt (Rollbalken braucht Platz)
    bool m_measurePending = false;
    bool m_dockShifted = false; // ein anderes Andockfenster kam oder ging
    int m_fitSerial = 0;
    bool m_windowSettling = false; // das Fenster ändert gerade seine Grösse: das ist kein Ziehen am Streifen
    QTimer* m_sizeTimer = nullptr; // merkt die gezogene Grösse (entprellt)
    QTimer* m_settleTimer = nullptr;
    static QString extentKey(Placement placement);
    static bool compactFor(int extent) { return extent < kCompactBelowExtent; }
    // Länge des Streifens quer zur Richtung (rechts Breite, unten Höhe) für eine Miniaturgrösse, und zurück
    int perpLength(int extent, bool overflow) const;
    int extentForLength(int length) const;
    void setExtent(int extent);
    void measureSize();
    void centerThumbnails(int listWidth, bool retry);
    void loadExtent();
    void applyOrientation();
    void applyExtent();
    void fitList();
    void fitDock();
    void updateAutoExtent();
};

} // namespace vek
