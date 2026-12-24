#pragma once

#include "BasicLayouts.h"
#include "Page.h"
#include "SimpleElements.h"
#include "SimpleElementsRegister.h"

#include <QHash>
#include <QImage>
#include <QPixmap>
#include <QWidget>

#include <functional>
#include <memory>
#include <optional>
#include <vector>

class QLabel;
class QLineEdit;
class QScrollArea;
class QStackedWidget;
class QTimer;
class QToolButton;
class QVBoxLayout;

namespace vek {

class DrawObject;
class Editor;
class SimpleSidebar;

// Register «Layouts» der Perspektive «Einfach» (ROKA 15.12.2026): Grundlayouts richten die aktuelle Seite mit
// Fotofeldern, Texten und Farbflächen ein. Geometrie und Katalog: BasicLayouts.h (vekcore)
namespace simple {

class UsageSections;

// Wie die Layouts aussehen: Farben (CI bzw. Dokument), Schriften und Absatzstile für Titel, Untertitel und Text
struct LayoutLook {
    ElementColors colors;
    QString titleFamily, bodyFamily;
    QString titleStyle, subtitleStyle, bodyStyle; // Absatzstile des CI bzw. Dokuments (leer = keiner)
    Color title, subtitle, body, caption;
    Color pale; // zarte Fläche (Einladungskarte, Bildunterschrift)
};
LayoutLook layoutLook(const Editor& editor);

// Die Seite, auf die ein Layout kommt: Grösse, Satzspiegel, Anschnitt und Abstand der Felder
struct LayoutPage {
    QSizeF size;
    QRectF margins;
    double bleed = 3.0;
    double gap = 4.0;
};
LayoutPage layoutPage(const Editor& editor);

// Objekte eines Layouts für die aktuelle Seite (Zeichenreihenfolge): Fotorahmen (leere SuperClips mit «Foto n»),
// Mengentexte mit Mustertext und Farbflächen. Leer = unbekannte Kennung
std::vector<std::unique_ptr<DrawObject>> makeLayout(const QString& id, const Editor& editor);
// Hilfslinien an den Kanten der Felder eines Layouts («Einfügen › Layout …» in «Fortgeschritten», ROKA 24.12.2026):
// je Kante eine waagrechte bzw. senkrechte Linie, gleiche Kanten nur einmal; Kanten am oder ausserhalb des Seitenrands
// (Anschnitt) fallen weg, ebenso die Längskanten dünner Linien und Bänder (unter 3 mm)
QList<Guide> layoutGuides(const std::vector<std::unique_ptr<DrawObject>>& objects, const QSizeF& page);
// Vorschaubild in den Proportionen der Seite (px Gerätepixel): Seite mit Verlaufsfeldern für Fotos, Titel in der
// Titelschrift, Text als Zeilen
QImage layoutThumbnail(const basiclayout::Layout& layout, const LayoutPage& page, const LayoutLook& look, const QSize& px);

// Was ein Klick auf ein Layout mit einer Seite tut, auf der schon etwas liegt
enum class LayoutMode { Ask, Add, Replace };
LayoutMode layoutMode();          // QSettings simple/layoutMode
void setLayoutMode(LayoutMode mode);

class LayoutsRegister : public QWidget, public TileSource {
    Q_OBJECT

public:
    explicit LayoutsRegister(SimpleSidebar& bar, QWidget* parent = nullptr);
    ~LayoutsRegister() override;

    QLineEdit* searchField() const { return m_search; }
    void setSearchText(const QString& text); // sofort suchen
    void showOverview();
    void openGroup(basiclayout::Group group, const QString& query = QString());
    QString currentPage() const; // "overview", "results" oder "group:<Kennung>"
    TileView* overviewView(basiclayout::Group group) const { return m_overview.value(int(group)); }
    QToolButton* showAllButton(basiclayout::Group group) const { return m_showAll.value(int(group)); }
    QList<TileView*> resultViews() const { return m_resultViews; }
    QList<basiclayout::Group> resultGroups() const { return m_resultGroups; }
    TileView* groupView() const { return m_groupView; }
    QToolButton* backButton() const { return m_back; }
    QLabel* modeLabel() const { return m_mode; }
    // Gleich zeichnen (Tests): alle Vorschaubilder neu
    void refreshThumbnails();
    // Zeile «Layouts kommen dazu / ersetzen … Wieder fragen» nach der gespeicherten Antwort
    void updateModeLabel();

    // Kachelquelle (Eintrag = Index in basiclayout::all())
    QString tileId(int item) const override;
    QString tileName(int item) const override;
    QString tileToolTip(int item) const override;
    QPixmap tileThumbnail(int item, const QSize& size, qreal dpr) override;
    QString tileDragData(int item) const override;
    QString tileUsageArea() const override { return QStringLiteral("layouts"); }
    // Favoriten und «Zuletzt verwendet» zuoberst
    UsageSections* usageSections() const { return m_usage; }

protected:
    void showEvent(QShowEvent* event) override;

private:
    void runSearch();
    void fillGroup();
    void updateContext(bool force = false);
    QList<int> search(const QString& query, std::optional<basiclayout::Group> within = std::nullopt) const;
    TileView* addTiles(QVBoxLayout* box, QWidget* parent, int maxRows);
    // Layouts einer Gruppe: die für die Ausrichtung der Seite gedachten zuerst
    QList<int> groupItems(basiclayout::Group group) const;
    void allViews(const std::function<void(TileView*)>& fn) const;
    double aspect() const;

    SimpleSidebar& m_bar;
    QLineEdit* m_search = nullptr;
    QTimer* m_searchTimer = nullptr;
    QStackedWidget* m_pages = nullptr;
    QScrollArea* m_overviewPage = nullptr;
    QScrollArea* m_resultsPage = nullptr;
    QWidget* m_resultsBody = nullptr;
    QVBoxLayout* m_resultsBox = nullptr;
    QWidget* m_groupPage = nullptr;
    QToolButton* m_back = nullptr;
    QLabel* m_groupTitle = nullptr;
    QLineEdit* m_groupSearch = nullptr;
    QScrollArea* m_groupScroll = nullptr;
    TileView* m_groupView = nullptr;
    QLabel* m_groupEmpty = nullptr;
    QLabel* m_mode = nullptr;
    UsageSections* m_usage = nullptr;
    basiclayout::Group m_group = basiclayout::Group::Photos;
    QHash<int, TileView*> m_overview;
    QHash<int, QToolButton*> m_showAll;
    QList<TileView*> m_resultViews;
    QList<basiclayout::Group> m_resultGroups;
    QList<templates::SearchFields> m_fields; // je Layout, vereinheitlicht
    QHash<QString, QPixmap> m_thumbs;
    QTimer* m_contextTimer = nullptr;
    QString m_context;
    LayoutLook m_look;
    LayoutPage m_page;
    int m_orientation = 0; // Fit-Bit der Seite, für die die Reihenfolge gilt
};

} // namespace simple
} // namespace vek
