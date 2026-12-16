// Favoriten und «Zuletzt verwendet» in den Registern von «Einfach» (ROKA 15.12.2026)
#include "SimpleUsage.h"

#include "SimpleElementsRegister.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"

#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QSettings>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vek::simple {

namespace {

QString key(const QString& area, const char* what)
{
    return QStringLiteral("simple/%1/%2").arg(area, QLatin1String(what));
}

} // namespace

Usage& Usage::instance()
{
    static Usage* usage = new Usage; // lebt bis zum Ende des Programms
    return *usage;
}

QStringList Usage::favorites(const QString& area) const
{
    // Im Speicher gemerkt: die Kacheln fragen bei jedem Zeichnen
    const QString k = key(area, "favorites");
    auto it = m_cache.constFind(k);
    if (it == m_cache.constEnd())
        it = m_cache.insert(k, QSettings().value(k).toStringList());
    return *it;
}

bool Usage::isFavorite(const QString& area, const QString& id) const
{
    return !id.isEmpty() && favorites(area).contains(id);
}

void Usage::setFavorite(const QString& area, const QString& id, bool on)
{
    if (id.isEmpty())
        return;
    QStringList list = favorites(area);
    const bool was = list.contains(id);
    if (was == on)
        return;
    if (on)
        list.prepend(id); // der neueste Favorit zuerst
    else
        list.removeAll(id);
    QSettings().setValue(key(area, "favorites"), list);
    m_cache.insert(key(area, "favorites"), list);
    emit changed(area);
}

void Usage::toggleFavorite(const QString& area, const QString& id)
{
    setFavorite(area, id, !isFavorite(area, id));
}

QStringList Usage::recent(const QString& area) const
{
    return QSettings().value(key(area, "recent")).toStringList();
}

void Usage::noteUsed(const QString& area, const QString& id)
{
    if (id.isEmpty())
        return;
    QStringList list = recent(area);
    if (!list.isEmpty() && list.first() == id)
        return;
    list.removeAll(id);
    list.prepend(id);
    while (list.size() > RecentMax)
        list.removeLast();
    QSettings().setValue(key(area, "recent"), list);
    emit changed(area);
}

void Usage::clear(const QString& area)
{
    m_cache.clear();
    QSettings s;
    s.remove(key(area, "favorites"));
    s.remove(key(area, "recent"));
    emit changed(area);
}

QRect favoriteStarRect(const QRect& tile)
{
    // Kleine Kacheln (Symbole, 40 Pixel): kleiner Stern ganz in der Ecke, die Mitte bleibt zum Einfügen frei
    const int m = std::min(tile.width(), tile.height());
    const int side = std::clamp(int(std::lround(m * 0.26)), 11, 22);
    const int inset = m < 48 ? 1 : 3;
    return QRect(tile.right() - side - inset + 1, tile.top() + inset, side, side);
}

void paintFavoriteStar(QPainter& p, const QRectF& r, bool favorite)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // Plakette: lesbar auf hellen und dunklen Vorschaubildern
    p.setPen(QPen(QColor(0, 0, 0, 60), 0.8));
    p.setBrush(QColor(255, 255, 255, favorite ? 235 : 215));
    p.drawEllipse(r.adjusted(0.5, 0.5, -0.5, -0.5));
    QPainterPath star;
    const QPointF c = r.center();
    const double outer = r.width() * 0.36, inner = outer * 0.45;
    for (int i = 0; i < 10; ++i) {
        const double a = -std::numbers::pi / 2 + i * std::numbers::pi / 5;
        const double radius = i % 2 ? inner : outer;
        const QPointF pt(c.x() + radius * std::cos(a), c.y() + radius * std::sin(a) + r.height() * 0.02);
        if (i == 0)
            star.moveTo(pt);
        else
            star.lineTo(pt);
    }
    star.closeSubpath();
    if (favorite) {
        p.setPen(QPen(QColor(0xc7, 0x8a, 0x00), 0.9));
        p.setBrush(QColor(0xf5, 0xb3, 0x01));
    } else {
        p.setPen(QPen(QColor(0x4a, 0x50, 0x5a), 1.1));
        p.setBrush(Qt::NoBrush);
    }
    p.drawPath(star);
    p.restore();
}

UsageSections::UsageSections(TileSource& source, const QString& area, std::function<int(const QString&)> indexOf, int columns, QWidget* parent)
    : QWidget(parent)
    , m_area(area)
    , m_indexOf(std::move(indexOf))
{
    setObjectName(QStringLiteral("simpleUsage-") + area);
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 6);
    box->setSpacing(4);
    m_favoritesLabel = sectionLabel(SimpleSidebar::tr("Favoriten"), this);
    box->addWidget(m_favoritesLabel);
    m_favorites = new TileView(source, columns, false, this);
    m_favorites->setObjectName(QStringLiteral("simpleFavorites-") + area);
    m_favorites->setMaxRows(2);
    box->addWidget(m_favorites);
    m_recentLabel = sectionLabel(SimpleSidebar::tr("Zuletzt verwendet"), this);
    box->addWidget(m_recentLabel);
    m_recent = new TileView(source, columns, false, this);
    m_recent->setObjectName(QStringLiteral("simpleRecent-") + area);
    m_recent->setMaxRows(1);
    box->addWidget(m_recent);
    for (TileView* v : {m_favorites, m_recent})
        connect(v, &TileView::elementActivated, this, &UsageSections::activated);
    connect(&Usage::instance(), &Usage::changed, this, [this](const QString& changed) {
        if (changed == m_area)
            refresh();
    });
    refresh();
}

void UsageSections::setAspect(double heightPerWidth)
{
    m_favorites->setAspect(heightPerWidth);
    m_recent->setAspect(heightPerWidth);
}

void UsageSections::setColumns(int columns)
{
    m_favorites->setColumns(columns);
    m_recent->setColumns(columns);
}

void UsageSections::refresh()
{
    auto items = [this](const QStringList& ids) {
        QList<int> out;
        for (const QString& id : ids)
            if (const int i = m_indexOf(id); i >= 0)
                out << i;
        return out;
    };
    const QList<int> favorites = items(Usage::instance().favorites(m_area));
    const QList<int> recent = items(Usage::instance().recent(m_area));
    m_favorites->setItems(favorites);
    m_recent->setItems(recent);
    m_favoritesLabel->setVisible(!favorites.isEmpty());
    m_favorites->setVisible(!favorites.isEmpty());
    m_recentLabel->setVisible(!recent.isEmpty());
    m_recent->setVisible(!recent.isEmpty());
    setVisible(!favorites.isEmpty() || !recent.isEmpty());
}

} // namespace vek::simple
