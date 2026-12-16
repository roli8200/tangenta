#include "FlyoutButton.h"
#include "Theme.h"

#include <QAccessible>
#include <QAccessibleWidget>
#include <QAction>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>

namespace vek {

namespace {

constexpr int kTriangle = 5;     // Kantenlänge des Dreiecks in px
constexpr int kTriangleHit = 11; // Klickfläche unten rechts, die die Liste öffnet

// Barrierefreiheit: Qt hängt die Liste eines Knopfs nicht an den Knopf, Bildschirmleser (und der Prüfstand) fänden die
// Werkzeuge darin nicht. Hier ist die Liste das Kind des Knopfs, und der Knopf heisst wie sein Tooltip bzw. sein
// aktuelles Werkzeug (Kontur und Füllung haben nur ein Symbol und hatten sonst keinen Namen).
class FlyoutAccessible final : public QAccessibleWidget {
public:
    explicit FlyoutAccessible(QToolButton* button) : QAccessibleWidget(button, QAccessible::ButtonMenu) {}

    QToolButton* button() const { return static_cast<QToolButton*>(widget()); }
    int childCount() const override { return button()->menu() ? 1 : 0; }
    QAccessibleInterface* child(int index) const override
    {
        return index == 0 && button()->menu() ? QAccessible::queryAccessibleInterface(button()->menu()) : nullptr;
    }
    int indexOfChild(const QAccessibleInterface* child) const override
    {
        return child && button()->menu() && child->object() == button()->menu() ? 0 : -1;
    }
    QString text(QAccessible::Text t) const override
    {
        if (t != QAccessible::Name)
            return QAccessibleWidget::text(t);
        QString s = button()->accessibleName();
        if (s.isEmpty() && button()->defaultAction())
            s = button()->defaultAction()->text();
        if (s.isEmpty())
            s = button()->toolTip();
        return s.remove(QLatin1Char('&'));
    }
    QStringList actionNames() const override { return {pressAction(), showMenuAction()}; }
    void doAction(const QString& name) override
    {
        if (name == showMenuAction())
            button()->showMenu();
        else if (name == pressAction())
            button()->click();
    }
};

QAccessibleInterface* flyoutAccessible(const QString&, QObject* object)
{
    if (auto* b = qobject_cast<FlyoutButton*>(object))
        return new FlyoutAccessible(b);
    return nullptr;
}

} // namespace

FlyoutButton::FlyoutButton(Kind kind, const QList<QAction*>& actions, QWidget* parent)
    : QToolButton(parent), m_kind(kind)
{
    static const bool registered = [] {
        QAccessible::installFactory(flyoutAccessible);
        return true;
    }();
    Q_UNUSED(registered);
    auto* menu = new QMenu(this);
    menu->setObjectName(QStringLiteral("flyout"));
    menu->addActions(actions);
    setMenu(menu);
    setPopupMode(kind == Kind::ToolGroup ? QToolButton::DelayedPopup : QToolButton::InstantPopup);
    if (kind == Kind::Commands)
        return;
    // Der Knopf zeigt das zuletzt gewählte Werkzeug der Gruppe
    for (QAction* a : actions) {
        if (!a->isCheckable())
            continue;
        if (!defaultAction())
            setDefaultAction(a);
        connect(a, &QAction::toggled, this, [this, a](bool on) {
            if (on)
                setDefaultAction(a);
        });
    }
}

void FlyoutButton::mousePressEvent(QMouseEvent* event)
{
    const QPoint p = event->position().toPoint();
    if (m_kind == Kind::ToolGroup && event->button() == Qt::LeftButton && p.x() >= width() - kTriangleHit
        && p.y() >= height() - kTriangleHit) {
        showMenu();
        return;
    }
    QToolButton::mousePressEvent(event);
}

void FlyoutButton::paintEvent(QPaintEvent* event)
{
    QToolButton::paintEvent(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(isEnabled() ? theme::color(theme::Ui::Glyph) : theme::pick(QColor(0xa0, 0xa0, 0xa0), QColor(0x6c, 0x71, 0x79)));
    const QPointF corner(width() - 2.0, height() - 2.0);
    p.drawPolygon(QPolygonF{corner, corner - QPointF(kTriangle, 0), corner - QPointF(0, kTriangle)});
}

} // namespace vek
