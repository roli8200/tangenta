// Hinweise beim ersten Arbeiten in «Einfach» (ROKA 15.12.2026)
#include "SimpleHints.h"

#include "Theme.h"

#include <QApplication>
#include <QEvent>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QSettings>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

bool& enabledFlag()
{
    static bool on = false;
    return on;
}

constexpr int kArrow = 10;  // Länge des Pfeils
constexpr int kShadow = 6;  // Rand für den Schatten
constexpr int kWidth = 300; // Breite der Blase

// Sprechblase mit Pfeil (links oder oben) und weichem Schatten
class Bubble : public QWidget {
public:
    enum class Side { Left, Top };
    explicit Bubble(QWidget* parent)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("simpleHintBubble"));
        setAttribute(Qt::WA_NoSystemBackground);
        setFocusPolicy(Qt::NoFocus);
    }
    void setArrow(Side side, int offset)
    {
        m_side = side;
        m_offset = offset;
        const int left = kShadow + 14 + (side == Side::Left ? kArrow : 0);
        const int top = kShadow + 12 + (side == Side::Top ? kArrow : 0);
        if (layout())
            layout()->setContentsMargins(left, top, kShadow + 14, kShadow + 12);
        update();
    }
    Side side() const { return m_side; }
    // Rechteck der Blase ohne Pfeil und Schatten
    QRectF body() const
    {
        QRectF r = QRectF(rect()).adjusted(kShadow, kShadow, -kShadow, -kShadow);
        if (m_side == Side::Left)
            r.setLeft(r.left() + kArrow);
        else
            r.setTop(r.top() + kArrow);
        return r;
    }
    // Spitze des Pfeils (Widget-Koordinaten)
    QPointF tip() const
    {
        return m_side == Side::Left ? QPointF(kShadow, m_offset) : QPointF(m_offset, kShadow);
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF b = body();
        QPainterPath shape;
        shape.addRoundedRect(b, 10, 10);
        QPainterPath arrow;
        if (m_side == Side::Left) {
            const double y = std::clamp(double(m_offset), b.top() + 16, b.bottom() - 16);
            arrow.moveTo(b.left() + 1, y - kArrow);
            arrow.lineTo(kShadow, y);
            arrow.lineTo(b.left() + 1, y + kArrow);
        } else {
            const double x = std::clamp(double(m_offset), b.left() + 16, b.right() - 16);
            arrow.moveTo(x - kArrow, b.top() + 1);
            arrow.lineTo(x, kShadow);
            arrow.lineTo(x + kArrow, b.top() + 1);
        }
        arrow.closeSubpath();
        shape = shape.united(arrow);
        // Weicher Schatten
        p.setPen(Qt::NoPen);
        for (int i = kShadow; i > 0; --i) {
            p.setBrush(QColor(0, 0, 0, theme::isDark() ? 20 : 9));
            p.drawRoundedRect(b.adjusted(-i, -i + 2, i, i + 2), 10 + i, 10 + i);
        }
        p.setPen(QPen(theme::color(theme::Ui::Accent), 1.5));
        p.setBrush(theme::color(theme::Ui::Menu));
        p.drawPath(shape);
        // Farbstreifen oben in der Blase
        p.save();
        p.setClipPath(shape);
        p.setPen(Qt::NoPen);
        p.setBrush(theme::color(theme::Ui::Accent));
        p.drawRect(QRectF(b.left(), b.top(), 5, b.height()));
        p.restore();
    }

private:
    Side m_side = Side::Top;
    int m_offset = 40;
};

} // namespace

void SimpleHints::setEnabled(bool on)
{
    enabledFlag() = on;
}

bool SimpleHints::enabled()
{
    return enabledFlag();
}

SimpleHints::SimpleHints(QWidget* window)
    : QObject(window)
    , m_window(window)
{
    setObjectName(QStringLiteral("simpleHints"));
    window->installEventFilter(this);
}

SimpleHints::~SimpleHints()
{
    if (m_bubble)
        m_bubble->deleteLater();
}

bool SimpleHints::alreadyShown() const
{
    return QSettings().value(settingsKey(), false).toBool();
}

bool SimpleHints::isShowing() const
{
    return m_bubble && m_bubble->isVisible();
}

QWidget* SimpleHints::currentTarget() const
{
    if (m_step < 0 || m_step >= m_steps.size() || !m_steps[m_step].target)
        return nullptr;
    return m_steps[m_step].target();
}

void SimpleHints::maybeShow()
{
    if (!enabled() || m_pending || isShowing() || alreadyShown())
        return;
    // Ohne Bildschirm nie (Werkzeuge, Prüfstände)
    if (QGuiApplication::platformName() == QLatin1String("offscreen") || QGuiApplication::platformName() == QLatin1String("minimal"))
        return;
    m_pending = true;
    QTimer::singleShot(700, this, [this] {
        m_pending = false;
        if (QApplication::activeModalWidget() || QApplication::activePopupWidget()) {
            maybeShow(); // nach dem Dialog nochmals versuchen
            return;
        }
        start(false);
    });
}

bool SimpleHints::start(bool force)
{
    if (!force && (!enabled() || alreadyShown()))
        return false;
    if (m_ready && !m_ready())
        return false;
    if (m_steps.isEmpty())
        return false;
    if (!m_bubble) {
        auto* bubble = new Bubble(m_window);
        m_bubble = bubble;
        auto* box = new QVBoxLayout(bubble);
        box->setSpacing(6);
        m_title = new QLabel(bubble);
        m_title->setObjectName(QStringLiteral("simpleHintTitle"));
        QFont tf = m_title->font();
        tf.setBold(true);
        tf.setPointSizeF(tf.pointSizeF() * 1.08);
        m_title->setFont(tf);
        box->addWidget(m_title);
        m_text = new QLabel(bubble);
        m_text->setObjectName(QStringLiteral("simpleHintText"));
        m_text->setWordWrap(true);
        m_text->setFixedWidth(kWidth - 2 * (kShadow + 14) - kArrow);
        box->addWidget(m_text);
        box->addSpacing(4);
        auto* row = new QHBoxLayout;
        row->setSpacing(8);
        m_counter = new QLabel(bubble);
        m_counter->setObjectName(QStringLiteral("simpleHintCounter"));
        row->addWidget(m_counter);
        row->addStretch(1);
        m_skip = new QToolButton(bubble);
        m_skip->setObjectName(QStringLiteral("simpleHintSkip"));
        m_skip->setText(tr("Überspringen"));
        m_skip->setCursor(Qt::PointingHandCursor);
        connect(m_skip, &QToolButton::clicked, this, &SimpleHints::skip);
        row->addWidget(m_skip);
        m_next = new QPushButton(bubble);
        m_next->setObjectName(QStringLiteral("simpleHintNext"));
        m_next->setCursor(Qt::PointingHandCursor);
        m_next->setDefault(true);
        connect(m_next, &QPushButton::clicked, this, &SimpleHints::next);
        row->addWidget(m_next);
        box->addLayout(row);
        theme::bind(bubble, [this] {
            if (!m_bubble)
                return;
            m_bubble->setStyleSheet(theme::css(QStringLiteral(
                "QLabel#simpleHintTitle { color: @text; }"
                "QLabel#simpleHintText { color: @text; }"
                "QLabel#simpleHintCounter { color: @mutedText; font-size: 11px; }"
                "QToolButton#simpleHintSkip { border: none; background: transparent; color: @mutedText; padding: 4px 6px; }"
                "QToolButton#simpleHintSkip:hover { color: @text; text-decoration: underline; }"
                "QPushButton#simpleHintNext { background: @accent; color: #ffffff; border: none; border-radius: 6px; padding: 5px 16px;"
                " font-weight: bold; }"
                "QPushButton#simpleHintNext:hover { background: @blue; }")));
            m_bubble->update();
        });
        bubble->installEventFilter(this);
    }
    showStep(0);
    return true;
}

void SimpleHints::showStep(int index)
{
    m_step = index;
    if (index < 0 || index >= m_steps.size() || !m_bubble)
        return;
    const Step& s = m_steps[index];
    m_title->setText(s.title);
    m_text->setText(s.text);
    m_counter->setText(tr("%1 von %2").arg(index + 1).arg(m_steps.size()));
    m_next->setText(index + 1 < m_steps.size() ? tr("Weiter") : tr("Fertig"));
    m_skip->setVisible(index + 1 < m_steps.size());
    if (QWidget* target = currentTarget())
        target->installEventFilter(this);
    m_bubble->show();
    m_bubble->raise();
    place();
}

void SimpleHints::place()
{
    auto* bubble = static_cast<Bubble*>(m_bubble.data());
    QWidget* target = currentTarget();
    if (!bubble)
        return;
    if (!target || !target->isVisible()) {
        bubble->hide();
        return;
    }
    bubble->show();
    const QRect t(target->mapTo(m_window, QPoint(0, 0)), target->size());
    const QRect area = m_window->rect().adjusted(8, 8, -8, -8);
    const bool beside = t.height() > t.width(); // Seitenleiste: rechts daneben; Leisten und Knöpfe: darunter
    bubble->setArrow(beside ? Bubble::Side::Left : Bubble::Side::Top, 40);
    bubble->layout()->activate();
    const QSize size(kWidth + 2 * kShadow, bubble->sizeHint().height());
    QPoint anchor;
    QPoint pos;
    if (beside) {
        anchor = QPoint(t.right() + 2, t.top() + std::min(t.height() / 4, 150));
        pos = QPoint(anchor.x(), anchor.y() - 44);
    } else {
        const int x = t.width() > 400 ? t.left() + std::min(t.width() / 5, 220) : t.center().x();
        anchor = QPoint(x, t.bottom() + 2);
        pos = QPoint(anchor.x() - 48, anchor.y());
    }
    pos.setX(std::clamp(pos.x(), area.left(), std::max(area.left(), area.right() - size.width())));
    pos.setY(std::clamp(pos.y(), area.top(), std::max(area.top(), area.bottom() - size.height())));
    bubble->setArrow(beside ? Bubble::Side::Left : Bubble::Side::Top, beside ? anchor.y() - pos.y() : anchor.x() - pos.x());
    bubble->setGeometry(QRect(pos, size));
    bubble->raise();
}

void SimpleHints::next()
{
    if (m_step + 1 < m_steps.size())
        showStep(m_step + 1);
    else
        finish();
}

void SimpleHints::skip()
{
    finish();
}

void SimpleHints::finish()
{
    QSettings().setValue(settingsKey(), true);
    m_step = -1;
    if (m_bubble)
        m_bubble->hide();
}

void SimpleHints::reset()
{
    QSettings().remove(settingsKey());
    if (isShowing())
        showStep(0);
    else
        start(true);
}

void SimpleHints::cancel()
{
    m_step = -1;
    if (m_bubble)
        m_bubble->hide();
}

bool SimpleHints::eventFilter(QObject* watched, QEvent* event)
{
    if (m_step < 0 || !m_bubble)
        return QObject::eventFilter(watched, event);
    switch (event->type()) {
    case QEvent::Resize:
    case QEvent::Move:
    case QEvent::Show:
    case QEvent::Hide:
        if (watched != m_bubble)
            QTimer::singleShot(0, this, [this] {
                if (m_step >= 0 && m_bubble)
                    place();
            });
        break;
    case QEvent::KeyPress:
        if (watched == m_bubble && static_cast<QKeyEvent*>(event)->key() == Qt::Key_Escape) {
            skip();
            return true;
        }
        break;
    default:
        break;
    }
    return QObject::eventFilter(watched, event);
}

} // namespace vek
