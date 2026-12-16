#pragma once

#include <QHash>
#include <QObject>
#include <QRectF>
#include <QStringList>
#include <QWidget>

#include <functional>

class QLabel;
class QPainter;

namespace vek::simple {

class TileSource;
class TileView;

// Favoriten und «Zuletzt verwendet» der Register von «Einfach» (ROKA 15.12.2026): je Bereich (vorlagen, layouts, elemente)
// die Kennungen in QSettings simple/<Bereich>/favorites bzw. simple/<Bereich>/recent (neueste zuerst, höchstens
// RecentMax), je Benutzer. Ein Signal meldet jede Änderung, damit alle Ansichten nachziehen.
class Usage : public QObject {
    Q_OBJECT

public:
    static Usage& instance();
    static constexpr int RecentMax = 12;

    QStringList favorites(const QString& area) const;
    bool isFavorite(const QString& area, const QString& id) const;
    void setFavorite(const QString& area, const QString& id, bool on);
    void toggleFavorite(const QString& area, const QString& id);
    QStringList recent(const QString& area) const;
    // Verwendet: an den Anfang von «Zuletzt verwendet»
    void noteUsed(const QString& area, const QString& id);
    // Beides leeren (Tests)
    void clear(const QString& area);

signals:
    void changed(const QString& area);

private:
    Usage() = default;
    mutable QHash<QString, QStringList> m_cache; // Favoriten je Schlüssel
};

// Stern für Favoriten (Kachel oben rechts): gefüllt (Favorit) oder als Umriss (unter der Maus) auf einer runden Plakette
void paintFavoriteStar(QPainter& p, const QRectF& r, bool favorite);
// Wo der Stern auf einer Kachel steht
QRect favoriteStarRect(const QRect& tile);

// Abschnitte «Favoriten» und «Zuletzt verwendet» über der Übersicht eines Registers mit Kacheln (Layouts, Elemente):
// erscheinen nur, wenn es etwas zu zeigen gibt. indexOf bildet eine Kennung auf den Eintrag der Kachelquelle ab (-1 =
// unbekannt, wird übergangen)
class UsageSections : public QWidget {
    Q_OBJECT

public:
    UsageSections(TileSource& source, const QString& area, std::function<int(const QString& id)> indexOf, int columns, QWidget* parent = nullptr);
    TileView* favoritesView() const { return m_favorites; }
    TileView* recentView() const { return m_recent; }
    void setAspect(double heightPerWidth);
    void setColumns(int columns);
    void refresh();

signals:
    void activated(const QString& id);

private:
    QString m_area;
    std::function<int(const QString&)> m_indexOf;
    QLabel* m_favoritesLabel = nullptr;
    QLabel* m_recentLabel = nullptr;
    TileView* m_favorites = nullptr;
    TileView* m_recent = nullptr;
};

} // namespace vek::simple
