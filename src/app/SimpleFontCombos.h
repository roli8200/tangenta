#pragma once

#include "Node.h"
#include "SimpleElements.h"
#include "SimpleElementsRegister.h"

#include <QHash>
#include <QPixmap>
#include <QPointF>
#include <QStringList>
#include <QWidget>

#include <memory>
#include <optional>

class QLabel;
class QToolButton;
class QTimer;

namespace vek {

class Editor;
class GroupObject;
class SimpleSidebar;

// Schriftkombinationen im Register «Text» von «Einfach» (ROKA 16.12.2026, Teil B, Punkt 4): rund 40 fertige
// Textgestaltungen (Titel mit Unterzeile, Zitat, Preis, Sale, Anlass, Einladung …) als Gruppe aus bearbeitbaren Texten und
// wenigen Formen. Eigene Entwürfe; Texte aus tr(); Schriften nur aus packaging/fonts/fonts-approved.json (die erste
// vorhandene einer Vorzugsliste, sonst eine installierte). Mit «Schriften des Dokuments» kommen sie in den Schriften des
// CI bzw. des Schriftpaars (SimpleStyles.h): Titelschriften werden die Titelschrift, Textschriften die Textschrift.
namespace simple::combos {

// Schriften des Dokuments: Titel- und Textschrift
struct Fonts {
    QString heading;
    QString body;
};
// CI (Titelstil und Grundschrift), sonst das Schriftpaar des Dokuments; leer = keine
std::optional<Fonts> documentFonts(const Editor& editor);

// Kennungen combo-<Name>
QStringList ids();
QString name(const QString& id);
// Gruppe, width mm breit (Höhe nach Entwurf), in den Farben des Dokuments; fonts = Schriften des Dokuments verwenden
std::unique_ptr<GroupObject> make(const QString& id, double width, const ElementColors& colors, const std::optional<Fonts>& fonts = std::nullopt);
// Für Tests: alle Texte (aus tr()) und die gewünschten Schriften (Vorzugslisten) einer Kombination
QStringList texts(const QString& id);
// Daten (ElementData.h): Farbrollen der Textdesigns (ink, muted, onInk) und Bausteine (Texte, Flächen nach dem Text)
QHash<QString, Color> roles(const ElementColors& colors);
std::unique_ptr<DrawObject> part(const QJsonObject& op, double width, const ElementColors& colors, const std::optional<Fonts>& fonts);
QStringList wantedFamilies();
// Rubriken (titles, sale, offers, events, invitations, quotes, menus, info, labels, greetings), ihr Name in der Sprache der
// Oberfläche, ihre Kombinationen und die Rubrik einer Kombination
QStringList categories();
QString categoryName(const QString& key);
QStringList inCategory(const QString& key);
QString categoryOf(const QString& id);

// Abschnitt «Schriftkombinationen» im Register «Text»: Rubriken mit je vier Kacheln und «Alle anzeigen ›» (eine Rubrik
// ganz, «‹ Alle Kombinationen» zurück); Klick fügt ein, Ziehen legt ab (Ziehdaten text:combo-…); darüber der Schalter «In den Schriften des CI» bzw. «In den Schriften des Dokuments» (Chip, objectName
// simpleComboDocumentFonts)
class CombosPane : public QWidget, public TileSource {
    Q_OBJECT
public:
    explicit CombosPane(SimpleSidebar& bar, QWidget* parent = nullptr);
    // Kacheln von «Alle anzeigen» (die offene Rubrik) bzw. der Übersicht einer Rubrik
    TileView* tiles() const { return m_tiles; }
    TileView* overviewTiles(const QString& category) const;
    void openCategory(const QString& key);
    void showOverview();
    QString currentCategory() const { return m_category; } // leer = Übersicht
    QToolButton* documentFontsBox() const { return m_documentFonts; }
    // Kombination mitten auf die Seite bzw. an at (ein Rückgängig-Schritt)
    NodeId insert(const QString& id, std::optional<QPointF> at = std::nullopt);
    // Alle Vorschaubilder sofort (Tests, Bildschirmfotos)
    void flushThumbnails();

    QString tileId(int item) const override;
    QString tileName(int item) const override;
    QString tileToolTip(int item) const override;
    QPixmap tileThumbnail(int item, const QSize& size, qreal dpr) override;
    QString tileDragData(int item) const override;

protected:
    void showEvent(QShowEvent* event) override;

private:
    void updateContext();
    QString cacheKey(int item, const QSize& size, qreal dpr) const;
    QPixmap render(int item, const QSize& size, qreal dpr) const;
    std::optional<Fonts> fontsInUse() const;
    void refreshViews();
    void scrollToTop();
    SimpleSidebar& m_bar;
    QStringList m_ids;
    TileView* m_tiles = nullptr;
    QWidget* m_overview = nullptr;
    QWidget* m_groupPage = nullptr;
    QLabel* m_groupTitle = nullptr;
    QHash<QString, TileView*> m_overviewTiles;
    QList<TileView*> m_views;
    QString m_category;
    QToolButton* m_documentFonts = nullptr;
    QHash<QString, QPixmap> m_cache;
    struct Request {
        int item;
        QSize size;
        qreal dpr;
    };
    QList<Request> m_queue;
    QTimer* m_timer = nullptr;
    QString m_context; // Farben und Schriften, mit denen die Vorschaubilder gerechnet sind
};

} // namespace simple::combos
} // namespace vek
