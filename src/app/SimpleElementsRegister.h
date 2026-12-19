#pragma once

#include "SimpleElements.h"

#include <QAbstractListModel>
#include <QHash>
#include <QListView>
#include <QPixmap>
#include <QPointer>
#include <QWidget>

#include <algorithm>
#include <functional>
#include <memory>

class QComboBox;
class QLabel;
class QLineEdit;
class QPainter;
class QScrollArea;
class QStackedWidget;
class QTimer;
class QToolButton;
class QVBoxLayout;

namespace vek {

class Canvas;
class SimpleSidebar;

namespace simple {

class ElementsRegister;
class GraphicsPane;

// Was eine Kachelliste zeigt (Register Elemente, Layouts, Fotos › Bilder im Dokument): Einträge sind Indizes der Quelle
class TileSource {
public:
    virtual ~TileSource() = default;
    virtual QString tileId(int item) const = 0;
    virtual QString tileName(int item) const = 0;
    virtual QString tileToolTip(int item) const = 0;
    virtual bool tileEnabled(int item) const { return item >= 0; }
    // Vorschaubild (logische Grösse size); null = noch nicht gerechnet (die Quelle zeichnet die Listen dann neu)
    virtual QPixmap tileThumbnail(int item, const QSize& size, qreal dpr) = 0;
    // Ziehdaten im Format SimpleSidebar::mimeFormat (z.B. «shape:rect», «layout:photos-3l»)
    virtual QString tileDragData(int item) const = 0;
    // Bereich für Favoriten (SimpleUsage.h: «layouts», «elemente»); leer = Kacheln ohne Stern
    virtual QString tileUsageArea() const { return {}; }
    // Markiert wie eine gewählte Kachel (z. B. der aktuelle Hintergrund der Seite)
    virtual bool tileMarked(int) const { return false; }
};

// Kacheln eines Abschnitts: virtuelle Liste (QListView im Symbolmodus, gleich grosse Kacheln) mit Vorschaubildern aus dem
// Zwischenspeicher der Quelle. Die Kacheln füllen die Breite (columns je Zeile). Klick fügt ein, Ziehen legt das Element
// an die Ablagestelle. scrolling = eigene Rollleiste (grosse Sammlungen); sonst so hoch wie der Inhalt (höchstens maxRows)
class TileView : public QListView {
    Q_OBJECT

public:
    TileView(TileSource& source, int columns, bool scrolling, QWidget* parent = nullptr);
    void setItems(const QList<int>& items); // Indizes in Catalog::elements()
    const QList<int>& items() const;
    void setMaxRows(int rows) { m_maxRows = rows; fit(); }
    void setColumns(int columns) { m_columns = std::max(1, columns); fit(); }
    void setAspect(double heightPerWidth) { m_aspect = heightPerWidth; fit(); }
    int columns() const { return m_columns; }
    QSize tileSize() const { return m_tile; }
    // Kennung der Kachel in Zeile row (Reihenfolge der Liste) und ihr Rechteck im Viewport
    QString idAt(int row) const;
    int rowOf(const QString& id) const;
    QRect tileRect(int row) const;
    // Stern der Kachel in Zeile row (Favorit an/aus; nur mit TileSource::tileUsageArea)
    QRect starRect(int row) const;
    void refresh(); // Vorschaubilder und Zustände neu zeichnen
    // Ein Vorschaubild fehlte noch: gleich noch einmal zeichnen (die Quelle rechnet es nach und nach)
    void repaintSoon();

signals:
    void elementActivated(const QString& id);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    bool viewportEvent(QEvent* event) override;

private:
    void fit();
    TileSource& m_source;
    class TileModel* m_model = nullptr;
    int m_columns = 3;
    bool m_scrolling = false;
    int m_maxRows = 0;
    double m_aspect = 1.0;
    QSize m_tile{72, 72};
    QPoint m_pressPos;
    QPersistentModelIndex m_pressed;
    bool m_dragging = false;
    int m_retries = 0;      // repaintSoon nacheinander (begrenzt)
    bool m_fitting = false; // fit() läuft (Grösse ändern löst Resize aus: nicht rekursiv)
    bool m_refit = false;   // fit() danach noch einmal
};

// Register «Elemente» (ROKA 15.12.2026): oben die Suche über alles; darunter die Abschnitte (Formen, Linien, Symbole,
// Abzeichen und Sticker, Rahmen und Raster, Diagramme, Hintergründe, Mehr) mit den nützlichsten Kacheln und «Alle
// anzeigen ›» (eigene Seite mit «‹ Elemente», Suche nur im Abschnitt, Gruppen). Vorschaubilder entstehen erst, wenn
// eine Kachel zu sehen ist, und bleiben im Zwischenspeicher (neu bei anderen Dokumentfarben, Seitengrösse, Schema).
class ElementsRegister : public QWidget, public TileSource {
    Q_OBJECT

public:
    explicit ElementsRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    ~ElementsRegister() override;

    SimpleSidebar& bar() const { return m_bar; }
    const Catalog& catalog() const { return *m_catalog; }
    // Aufbau beim ersten Zeigen (Symbole lesen); Tests rufen es direkt
    void ensureBuilt();

    // --- Seiten ---------------------------------------------------------------------------------------------------
    QLineEdit* searchField() const { return m_search; }
    void setSearchText(const QString& text); // sofort suchen (ohne Verzögerung)
    // Übersicht, Suchergebnisse oder «Alle anzeigen» eines Abschnitts (query: Suche im Abschnitt)
    void showOverview();
    void openSection(Section section, const QString& query = QString());
    QString currentPage() const; // "overview", "results" oder "section:<key>"
    // Grosse Abschnitte (Formen, Rahmen, Striche) zeigen je Gruppe eine Reihe mit «Alle anzeigen ›»; openGroup zeigt
    // die ganze Gruppe (leer = wieder alle Gruppen)
    void openGroup(const QString& group);
    QString currentGroup() const { return m_group; }
    TileView* overviewView(Section section) const { return m_overview.value(int(section)); }
    QToolButton* showAllButton(Section section) const { return m_showAll.value(int(section)); }
    // Suchergebnisse: Abschnitte in der gezeigten Reihenfolge und ihre Kacheln
    QList<Section> resultSections() const { return m_resultSections; }
    QList<TileView*> resultViews() const { return m_resultViews; }
    // «Alle anzeigen»: Kacheln (Gruppen der Reihe nach)
    QList<TileView*> sectionViews() const { return m_sectionViews; }
    QLineEdit* sectionSearchField() const { return m_sectionSearch; }
    QToolButton* backButton() const { return m_back; }
    // «Alle anzeigen» der Grafiken: Themen, ein Thema, Treffer (SimpleGraphicsPane.h)
    GraphicsPane* graphicsPane() const { return m_graphicsPane; }

    // --- Kacheln --------------------------------------------------------------------------------------------------
    // Vorschaubild (logische Grösse size); null = noch nicht gerechnet (kommt gleich, die Liste zeichnet dann neu)
    QPixmap thumbnail(int item, const QSize& size, qreal dpr);
    // Alle angeforderten Vorschaubilder sofort rechnen (Tests, Bildschirmfotos)
    void flushThumbnails();
    int pendingThumbnails() const { return int(m_queue.size()); }
    // Bedienbar? Diagramme nur, wenn ihr Befehl im Hauptfenster da ist
    bool isEnabled(int item) const;
    QString toolTip(int item) const;
    void activate(const QString& id);
    // Kachelquelle
    QString tileId(int item) const override;
    QString tileName(int item) const override;
    QString tileToolTip(int item) const override { return toolTip(item); }
    bool tileEnabled(int item) const override { return isEnabled(item); }
    QPixmap tileThumbnail(int item, const QSize& size, qreal dpr) override { return thumbnail(item, size, dpr); }
    QString tileDragData(int item) const override;
    QString tileUsageArea() const override { return QStringLiteral("elemente"); }
    bool tileMarked(int item) const override;
    void refreshStates(); // Diagrammbefehle neu suchen, Kacheln neu zeichnen
    // Kachel des aktuellen Hintergrunds der Seite (markiert), solange er unverändert dem Eintrag entspricht; leer = keine
    // (ROKA 19.12.2026). Folgt Änderungen am Dokument mit kurzer Verzögerung
    QString markedBackground() const { return m_markedBackground; }

protected:
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    struct Request {
        int item;
        QSize size;
        qreal dpr;
        QString key;
    };
    void buildOverview();
    void runSearch();
    void fillSection();
    void renderQueued();
    QImage render(int item, const QSize& size, qreal dpr);
    void updateContext(bool force = false);
    QString cacheKey(int item, const QSize& size, qreal dpr) const;
    QList<int> overviewItems(Section section) const;
    TileView* addTiles(QVBoxLayout* box, QWidget* parent, Section section, bool scrolling, int maxRows);
    void allViews(const std::function<void(TileView*)>& fn) const;

    SimpleSidebar& m_bar;
    std::unique_ptr<Catalog> m_catalog;
    bool m_built = false;
    QLineEdit* m_search = nullptr;
    QTimer* m_searchTimer = nullptr;
    QStackedWidget* m_pages = nullptr;
    QScrollArea* m_overviewPage = nullptr;
    QScrollArea* m_resultsPage = nullptr;
    QWidget* m_resultsBody = nullptr;
    QVBoxLayout* m_resultsBox = nullptr;
    QWidget* m_sectionPage = nullptr;
    QToolButton* m_back = nullptr;
    QLabel* m_sectionTitle = nullptr;
    QLineEdit* m_sectionSearch = nullptr;
    QWidget* m_iconFilters = nullptr;
    QToolButton* m_outlineChip = nullptr;
    QToolButton* m_filledChip = nullptr;
    QComboBox* m_iconCategory = nullptr;
    QScrollArea* m_sectionScroll = nullptr;
    QWidget* m_sectionBody = nullptr;
    QVBoxLayout* m_sectionBox = nullptr;
    QWidget* m_iconPane = nullptr;
    TileView* m_iconView = nullptr; // Symbole: eine grosse, rollende Liste
    GraphicsPane* m_graphicsPane = nullptr; // Grafiken: Themen und Listen
    Section m_section = Section::Shapes;
    QString m_group; // «Alle anzeigen» einer Gruppe im Abschnitt (leer = alle Gruppen)
    int m_groupsScroll = 0; // Stelle in «alle Gruppen» beim Öffnen einer Gruppe (zurück wieder dort)
    QHash<int, TileView*> m_overview;
    QHash<int, QToolButton*> m_showAll;
    QList<Section> m_resultSections;
    QList<TileView*> m_resultViews;
    QList<TileView*> m_sectionViews;
    // Vorschaubilder
    QHash<QString, QPixmap> m_thumbs;
    QList<Request> m_queue;
    QTimer* m_queueTimer = nullptr;
    QTimer* m_contextTimer = nullptr;
    QString m_context; // Farben, Schrift, Seitengrösse, Schema
    ElementColors m_colors;
    QString m_markedBackground;
    void updateMarkedBackground();
    struct Renderer;
    std::unique_ptr<Renderer> m_renderer;
};

} // namespace simple
} // namespace vek
