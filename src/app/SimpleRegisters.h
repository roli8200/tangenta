#pragma once

#include "Node.h"
#include "SimpleElements.h"
#include "SimpleElementsRegister.h"
#include "TemplateLibrary.h"
#include "TemplateSearch.h"

#include <QHash>
#include <QIcon>
#include <QPointer>
#include <QPixmap>
#include <QPointF>
#include <QSizeF>
#include <QToolButton>
#include <QWidget>

#include <memory>
#include <optional>

class QHBoxLayout;
class QLabel;
class QScrollArea;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QMenu;
class QPushButton;
class QTimer;
class QVBoxLayout;

namespace vek {

class Document;
class DrawObject;
class Editor;
class TextObject;
class ImageSearchPanel;
class SimpleSidebar;
class TemplatesEmptyState;

// Die Register der Seitenleiste von «Einfach» (ROKA 14.12.2026, Etappe B1; Layouts und Bildersuche 15.12.2026)
namespace simple {

// Gleiches Seitenverhältnis (±1,5 %): passt eingepasst ohne Rand
bool sameProportions(const QSizeF& a, const QSizeF& b);
// Überschrift eines Abschnitts (klein, grau, Grossbuchstaben wie im Entwurf)
QLabel* sectionLabel(const QString& text, QWidget* parent);

// Elemente: Kennungen, Namen und Objekte stehen in SimpleElements.h, die Oberfläche in SimpleElementsRegister.h

// Text der Stufe heading | subtitle | body | letter (Buchstabe T): mit dem passenden Absatzstil des CI (Titel/Untertitel/
// Grundtext oder der nächste), sonst in einer zur Seitenbreite passenden Grösse; styleName: genau dieser Absatzstil
std::unique_ptr<TextObject> makeText(const QString& level, const Editor& editor, const QString& styleName = QString());
// Absatzstil für eine Stufe im CI-Dokument (leer = keiner)
QString ciStyleFor(const QString& level, const Editor& editor);
// Absatzstil für eine Stufe: im CI-Dokument wie ciStyleFor, sonst ein Stil des Dokuments mit passendem Namen (Titel,
// Untertitel, Grundtext …); leer = keiner
QString documentStyleFor(const QString& level, const Editor& editor);

// Grosser Knopf mit Titel, einer Zeile Beschreibung und Symbol (Register Text, Fotos, Marke, Elemente › Mehr); Stil aus
// registerStyleSheet() (objectName simpleBigButton)
QPushButton* bigButton(const QString& title, const QString& description, const QIcon& icon, QWidget* parent);
QString registerStyleSheet();

// Kacheln der Vorlagen (Register «Vorlagen», Detailansicht): Vorschaubild in 104 × 136, Platzhalter, Liste im Symbolmodus,
// Höhe der Liste nach ihrem Inhalt
QIcon templateTileIcon(const QImage& image);
QIcon templateTilePlaceholder();
QListWidget* templateTileList(QWidget* parent, const QString& objectName);
void fitListHeight(QListWidget* list);

class TemplateDetail;

// 1. Vorlagen: Suche über die Vorlagenbibliothek wie auf der Startseite (TemplateSearch.h: Name, Kategorie, Stichwörter
// der Kategorie in der Sprache der Oberfläche, ä/ae und Akzente gleich, beste Treffer zuerst), Kategorien als Chips,
// Vorschaubilder; zum Seitenformat passende zuerst. Zuoberst Favoriten (Stern auf der Kachel) und «Zuletzt verwendet»
// (SimpleUsage.h). Beim Überfahren blättert eine mehrseitige Vorlage ihre Seiten durch («2 von 5»). Klick: Menü mit
// «Auf diese Seite anwenden» und «Als neue Seite einfügen» (bei mehreren Seiten je Seite wählbar, dazu «Alle Seiten»),
// «Alle Seiten durch diese ersetzen …», «Als neues Dokument öffnen», Detailansicht (ROKA 15.12.2026).
class TemplatesRegister : public QWidget {
    Q_OBJECT
public:
    explicit TemplatesRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    enum class Use { ThisPage, NewPages, NewDocument, ReplaceAll };
    // Vorlagen neu einlesen (beim ersten Zeigen und bei «Aktualisieren»)
    void reload();
    // Vorlage verwenden. page = Seite der Vorlage: ThisPage (-1 = erste), NewPages (-1 = alle). ReplaceAll fragt nach
    // (objectName simpleTemplateReplaceQuestion), ausser nach «Nicht mehr fragen». false = nicht lesbar oder abgebrochen
    bool use(const QString& path, Use how, int page = -1);
    // Menü der Kachel (Test: Einträge simpleTemplateThisPage, simpleTemplateNewPages, simpleTemplateNewDocument,
    // simpleTemplateReplaceAll, simpleTemplateDetails, simpleTemplateFavorite; Seiten simpleTemplateThisPage-<n>,
    // simpleTemplateNewPage-<n>). shownPage = beim Durchblättern gezeigte Seite (vorgewählt)
    QMenu* showMenu(const QString& path, const QPoint& globalPos, int shownPage = 0);
    // Detailansicht (alle Seiten, Befehle je Seite, ähnliche Vorlagen) bzw. zurück zur Liste
    void showDetail(const QString& path, int page = 0);
    void showList();
    bool detailShown() const;
    TemplateDetail* detail() const { return m_detail; }
    QListWidget* matchingList() const { return m_matching; }
    QListWidget* otherList() const { return m_other; }
    QListWidget* favoritesList() const { return m_favorites; }
    QListWidget* recentList() const { return m_recent; }
    QLineEdit* searchField() const { return m_search; }
    QStringList categories() const;
    void setCategory(const QString& category);
    // Gezeigte Vorlagen (Pfade): erst die zum Seitenformat passenden, dann die übrigen, je in der gezeigten Reihenfolge
    QStringList shownPaths() const;
    // Leerer Zustand, wenn die Vorlagenordner nichts enthalten (Ordner wählen, Setup)
    TemplatesEmptyState* missingState() const { return m_missing; }
    // Durchblättern beim Überfahren: Maus über item (nullptr = weg), nächste Seite (wie der Zeitgeber), gezeigte Seite
    void hoverItem(QListWidget* list, QListWidgetItem* item);
    void stepHover();
    int shownPage(const QListWidgetItem* item) const;
    // Stern einer Kachel (Viewport-Koordinaten der Liste)
    QRect starRect(const QListWidget* list, const QListWidgetItem* item) const;
    // Alle ausstehenden Vorschaubilder sofort (Tests, Bildschirmfotos)
    void flushPreviews();

protected:
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void fill();
    void fillUsage();
    void loadPreviews();
    QList<QListWidget*> lists() const;
    QListWidgetItem* addTile(QListWidget* list, int index);
    SimpleSidebar& m_bar;
    QWidget* m_listPane = nullptr;
    TemplateDetail* m_detail = nullptr;
    QLineEdit* m_search = nullptr;
    QScrollArea* m_chipScroll = nullptr; // eine Zeile Kategorien, seitlich rollbar
    QWidget* m_chips = nullptr;
    QHBoxLayout* m_chipLayout = nullptr;
    QLabel* m_favoritesLabel = nullptr;
    QListWidget* m_favorites = nullptr;
    QLabel* m_recentLabel = nullptr;
    QListWidget* m_recent = nullptr;
    QLabel* m_matchingLabel = nullptr;
    QLabel* m_otherLabel = nullptr;
    QLabel* m_empty = nullptr;
    TemplatesEmptyState* m_missing = nullptr;
    QListWidget* m_matching = nullptr;
    QListWidget* m_other = nullptr;
    QList<TemplateInfo> m_all;
    QHash<QString, int> m_byPath;
    QList<templates::SearchFields> m_fields; // je Vorlage, vereinheitlicht für die Suche
    QString m_category;
    bool m_loaded = false;
    bool m_dirty = false; // Seitenformat geändert, während das Register verborgen war
    QList<QListWidgetItem*> m_pendingPreviews;
    QHash<QString, QIcon> m_firstIcons; // Vorschau der ersten Seite je Vorlage (zurück nach dem Durchblättern)
    QPointer<QListWidget> m_hoverList;
    int m_hoverRow = -1;
    QString m_hoverPath;
    QTimer* m_hoverTimer = nullptr;
};

// 5. Fotos: eigene Bilder (Datei einfügen, Ablagefläche, die Bilder des Dokuments zum Wiederverwenden) und der Weg zur
// Bildersuche («Bilder im Internet suchen ›» öffnet das Register «Bildersuche»)
class PhotosRegister : public QWidget, public TileSource {
    Q_OBJECT
public:
    explicit PhotosRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    // Bilder des Dokuments (Schlüssel im Bildspeicher, erst die der aktuellen Seite, dann die übrigen; ohne doppelte)
    QStringList documentImageKeys() const;
    TileView* documentImages() const { return m_images; }
    QToolButton* searchLink() const { return m_searchLink; }
    // Bild des Dokuments noch einmal einfügen: in den angegebenen bzw. gewählten Fotorahmen, sonst an at bzw. mitten auf
    // die Seite; ein Rückgängig-Schritt
    NodeId insertDocumentImage(const QString& key, std::optional<QPointF> at = std::nullopt, NodeId frame = 0);
    void rebuild(); // Bilder des Dokuments neu einlesen

    // Kachelquelle (Eintrag = Index in documentImageKeys())
    QString tileId(int item) const override;
    QString tileName(int item) const override;
    QString tileToolTip(int item) const override;
    QPixmap tileThumbnail(int item, const QSize& size, qreal dpr) override;
    QString tileDragData(int item) const override;

protected:
    void showEvent(QShowEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    SimpleSidebar& m_bar;
    QToolButton* m_searchLink = nullptr;
    TileView* m_images = nullptr;
    QLabel* m_noImages = nullptr;
    struct Picture {
        QString key;
        QString name;
    };
    QList<Picture> m_pictures;
    QHash<QString, QPixmap> m_thumbs;
    bool m_dirty = true;
};

// 6. Bildersuche: die eingebaute Bildersuche (ImageSearchPanel wie Bitmaps › Bildersuche: Quellen, Lizenzen, Nachweis,
// Filter) als eigenes Register. Klick fügt ein, Ziehen legt das Bild an die Ablagestelle, ein gewählter Fotorahmen bekommt
// das Bild
class ImageSearchRegister : public QWidget {
    Q_OBJECT
public:
    explicit ImageSearchRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    ImageSearchPanel* search() const { return m_search; }
    // Treffer der Listenzeile row einfügen (bzw. in den gewählten Fotorahmen), at = Ablagestelle
    void insertHit(int row, std::optional<QPointF> at = std::nullopt, NodeId frame = 0);

private:
    SimpleSidebar& m_bar;
    ImageSearchPanel* m_search = nullptr;
};

// 9. Ebenen: Objekte der aktuellen Seite (oben = vorne), Klick wählt, Ziehen ordnet (ein Rückgängig-Schritt), Auge und
// Schloss je Zeile
class LayersRegister : public QWidget {
    Q_OBJECT
public:
    explicit LayersRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    QListWidget* list() const { return m_list; }
    // Objekt der Zeile row; 0 = keine
    NodeId objectAt(int row) const;
    // Zeile from vor bzw. hinter Zeile to legen (wie Ziehen in der Liste)
    void moveRow(int from, int to, bool above);
    // Auge bzw. Schloss der Zeile (wie ein Klick darauf)
    void toggleHidden(int row);
    void toggleLocked(int row);
    // Bildschirmrechteck von Auge bzw. Schloss einer Zeile (Viewport-Koordinaten)
    QRect eyeRect(int row) const;
    QRect lockRect(int row) const;

protected:
    void showEvent(QShowEvent* event) override;

private:
    void rebuild();
    void syncSelection();
    SimpleSidebar& m_bar;
    QListWidget* m_list = nullptr;
    QLabel* m_hint = nullptr;
    bool m_syncing = false;
    bool m_dirty = false; // geändert, während die Liste verborgen war
};

QWidget* createElementsRegister(SimpleSidebar& bar);
QWidget* createTextRegister(SimpleSidebar& bar);
QWidget* createBrandRegister(SimpleSidebar& bar);

} // namespace simple
} // namespace vek
