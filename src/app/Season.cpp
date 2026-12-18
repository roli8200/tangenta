#include "Season.h"

#include <QEvent>
#include <QIcon>
#include <QLabel>
#include <QPainter>
#include <QPointer>
#include <QStyle>
#include <QSvgRenderer>
#include <QTransform>

#include <cmath>

namespace vek::season {

namespace {

// santa-hat.svg (viewBox 0 0 120 100): Mitte und Breite des Pelzrands
constexpr qreal kViewWidth = 120, kViewHeight = 100;
constexpr qreal kBrimX = 52, kBrimY = 82, kBrimWidth = 80;
// Auf dem Zeichen: Pelzrand so breit wie 70 % der Kante, Mitte bei 64 % der Oberkante und leicht darunter, ein wenig
// nach rechts geneigt (die Spitze fällt nach rechts)
constexpr qreal kScale = 0.70, kAnchorX = 0.64, kAnchorY = 0.04, kAngle = 12.0;

QTransform hatTransform(const QRectF& head)
{
    const qreal k = kScale * head.width() / kBrimWidth;
    QTransform t;
    t.translate(head.left() + kAnchorX * head.width(), head.top() + kAnchorY * head.width());
    t.rotate(kAngle);
    t.scale(k, k);
    t.translate(-kBrimX, -kBrimY);
    return t;
}

} // namespace

Season forDate(const QDate& date)
{
    if (!date.isValid())
        return Season::None;
    return date.month() == 12 || (date.month() == 1 && date.day() <= 6) ? Season::Christmas : Season::None;
}

Season current()
{
    const QString forced = qEnvironmentVariable("VEK_SEASON").trimmed().toLower();
    if (forced == QLatin1String("christmas"))
        return Season::Christmas;
    if (forced == QLatin1String("none"))
        return Season::None;
    return forDate(QDate::currentDate());
}

QRectF hatBounds(const QRectF& head)
{
    return hatTransform(head).mapRect(QRectF(0, 0, kViewWidth, kViewHeight));
}

namespace {

void drawHat(QPainter& p, const QRectF& head)
{
    static QSvgRenderer hat(QStringLiteral(":/brand/santa-hat.svg"));
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setTransform(hatTransform(head), true);
    hat.render(&p, QRectF(0, 0, kViewWidth, kViewHeight));
    p.restore();
}

// Mütze über einem Zeichen-Label: folgt Lage und Sichtbarkeit des Labels (Filter auf dem Label und seinen Eltern bis host)
class HatOverlay : public QLabel {
public:
    HatOverlay(QLabel* mark, int side, QWidget* host) : QLabel(host), m_mark(mark), m_side(side)
    {
        setObjectName(QStringLiteral("seasonHat"));
        setAttribute(Qt::WA_TransparentForMouseEvents);
        const QRectF tile(0, 0, side, side);
        const QRectF bounds = hatBounds(tile);
        m_origin = QPoint(int(std::floor(bounds.left())), int(std::floor(bounds.top())));
        const QSize size(int(std::ceil(bounds.right())) - m_origin.x(), int(std::ceil(bounds.bottom())) - m_origin.y());
        const qreal dpr = mark->devicePixelRatioF();
        QPixmap pixmap(size * dpr);
        pixmap.setDevicePixelRatio(dpr);
        pixmap.fill(Qt::transparent);
        QPainter p(&pixmap);
        p.translate(-m_origin);
        drawHat(p, tile);
        p.end();
        setPixmap(pixmap);
        resize(size);
        for (QWidget* w = mark; w && w != host; w = w->parentWidget())
            w->installEventFilter(this);
        place();
    }

protected:
    bool eventFilter(QObject*, QEvent* event) override
    {
        switch (event->type()) {
        case QEvent::Move:
        case QEvent::Resize:
        case QEvent::Show:
        case QEvent::Hide:
            place();
            break;
        default:
            break;
        }
        return false;
    }

private:
    void place()
    {
        if (!m_mark)
            return;
        // wie QLabel die Kachel setzt (Ausrichtung im Inhaltsbereich)
        const QRect tile = QStyle::alignedRect(m_mark->layoutDirection(), m_mark->alignment(), QSize(m_side, m_side), m_mark->contentsRect());
        move(m_mark->mapTo(parentWidget(), tile.topLeft()) + m_origin);
        setVisible(m_mark->isVisibleTo(parentWidget()));
        raise();
    }

    QPointer<QLabel> m_mark;
    int m_side;
    QPoint m_origin;
};

} // namespace

bool overlayMark(QPainter& p, const QRectF& head)
{
    if (current() != Season::Christmas || head.width() < kMinHatSize)
        return false;
    drawHat(p, head);
    return true;
}

QWidget* setBrandMark(QLabel* label, int side, QWidget* host)
{
    label->setPixmap(QIcon(QStringLiteral(":/brand/tangenta.svg")).pixmap(QSize(side, side), label->devicePixelRatioF()));
    if (current() != Season::Christmas || side < kMinHatSize || !host)
        return nullptr;
    return new HatOverlay(label, side, host);
}

} // namespace vek::season
