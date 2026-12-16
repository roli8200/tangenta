#include "HelpButton.h"

#include "Icons.h"

#include <QAbstractButton>
#include <QAbstractScrollArea>
#include <QApplication>
#include <QDialog>
#include <QDockWidget>
#include <QEvent>
#include <QFileDialog>
#include <QLabel>
#include <QLayout>
#include <QPointer>
#include <QStackedWidget>
#include <QStyle>
#include <QTabBar>
#include <QTabWidget>
#include <QTextDocument>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>

#include <algorithm>

namespace vek {

namespace {

// Knopf in Dialogen: Symbol 16 Punkte, Knopf 20 Punkte, Abstand zum Fensterrand und zum Inhalt darunter
constexpr int DialogIcon = 16;
constexpr int DialogButton = 20;
constexpr int Gap = 4;

// Würde der Knopf an dieser Stelle (Dialogkoordinaten) nichts verdecken? Frei sind leere Flächen, der Platz neben
// Registern und Symbolen einer Leiste und der Teil einer Beschriftung, den ihr Text nicht erreicht.
bool isPassive(const QDialog* dialog, const QWidget* button, const QPoint& p)
{
    QWidget* c = dialog->childAt(p);
    if (!c || c == button || button->isAncestorOf(c))
        return true;
    // In Rollflächen kann der Inhalt unter den Knopf wandern
    for (const QWidget* a = c->parentWidget(); a && a != dialog; a = a->parentWidget())
        if (qobject_cast<const QAbstractScrollArea*>(a))
            return false;
    const QMetaObject* type = c->metaObject();
    if (type == &QWidget::staticMetaObject || qobject_cast<QTabWidget*>(c) || qobject_cast<QStackedWidget*>(c)
        || qobject_cast<QToolBar*>(c))
        return true;
    if (type == &QFrame::staticMetaObject && static_cast<QFrame*>(c)->frameShape() == QFrame::NoFrame)
        return true;
    if (auto* bar = qobject_cast<QTabBar*>(c))
        return bar->tabAt(bar->mapFrom(dialog, p)) < 0;
    if (type == &QLabel::staticMetaObject) {
        auto* label = static_cast<QLabel*>(c);
        if (!label->pixmap().isNull() || label->movie())
            return false;
        QString text = label->text();
        if (Qt::mightBeRichText(text)) {
            QTextDocument doc;
            doc.setHtml(text);
            text = doc.toPlainText();
        }
        int flags = int(label->alignment());
        if (label->wordWrap())
            flags |= Qt::TextWordWrap;
        const QRect used = label->fontMetrics().boundingRect(label->contentsRect(), flags, text);
        return !used.adjusted(-Gap, -Gap, Gap, Gap).contains(label->mapFrom(dialog, p));
    }
    return false;
}

bool isFree(const QDialog* dialog, QWidget* button, const QRect& area)
{
    // Der Knopf selbst zählt nicht (childAt übergeht für die Maus durchlässige Widgets)
    const bool transparent = button->testAttribute(Qt::WA_TransparentForMouseEvents);
    button->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    bool free = true;
    const QRect probe = area.adjusted(-2, -2, 2, 2);
    for (int y = probe.top(); free && y <= probe.bottom(); y += 3)
        for (int x = probe.left(); free && x <= probe.right(); x += 3)
            free = isPassive(dialog, button, QPoint(x, y));
    button->setAttribute(Qt::WA_TransparentForMouseEvents, transparent);
    return free;
}

// Hält den Knopf oben rechts im Dialog. Ist die Ecke belegt, bekommt das Layout oben Platz für den Knopf (einmal;
// danach bleibt der Platz, damit der Inhalt nicht springt).
class DialogPlacer final : public QObject {
public:
    DialogPlacer(QDialog* dialog, QToolButton* button) : QObject(button), m_dialog(dialog), m_button(button)
    {
        if (QLayout* layout = dialog->layout())
            m_contentTop = layout->contentsMargins().top();
        dialog->installEventFilter(this);
        place(true);
    }

    bool eventFilter(QObject*, QEvent* event) override
    {
        switch (event->type()) {
        case QEvent::Resize:
        case QEvent::Show:
            place(false);
            break;
        case QEvent::LayoutRequest:
            // erst nach dem neuen Layout prüfen (z. B. anderes Register, andere Seite)
            QTimer::singleShot(0, this, [this] { place(false); });
            break;
        default:
            break;
        }
        return false;
    }

private:
    void place(bool firstShow)
    {
        const QSize size = m_button->size();
        QLayout* layout = m_dialog->layout();
        const int right = layout ? std::max(layout->contentsMargins().right(), Gap) : Gap;
        const int x = m_dialog->width() - right - size.width();
        if (!m_strip) {
            const QPoint corner(x, std::max(m_contentTop, Gap));
            m_button->move(corner);
            if (isFree(m_dialog, m_button, QRect(corner, size))) {
                m_button->raise();
                return;
            }
            makeRoom(firstShow);
        }
        m_button->move(x, Gap);
        m_button->raise();
    }

    void makeRoom(bool firstShow)
    {
        m_strip = true;
        QLayout* layout = m_dialog->layout();
        if (!layout)
            return;
        QMargins margins = layout->contentsMargins();
        const int top = Gap + m_button->height() + Gap;
        if (margins.top() >= top)
            return;
        const int added = top - margins.top();
        margins.setTop(top);
        layout->setContentsMargins(margins);
        layout->activate();
        // Vor dem ersten Zeigen in natürlicher Grösse: um den Streifen höher statt den Inhalt zu stauchen
        int height = m_dialog->height();
        if (firstShow && !m_dialog->testAttribute(Qt::WA_Resized))
            height += added;
        height = std::max(height, layout->totalMinimumSize().height());
        if (height != m_dialog->height()) {
            if (m_dialog->maximumHeight() < height)
                m_dialog->setMaximumHeight(height);
            m_dialog->resize(m_dialog->width(), height);
        }
    }

    QDialog* m_dialog;
    QToolButton* m_button;
    int m_contentTop = 0;
    bool m_strip = false;
};

// Hält den Knopf in der Titelleiste eines Andockfensters links neben Abdocken/Schliessen. Ohne diese Knöpfe
// (schwebend mit Fensterrahmen des Systems, eigene Titelleiste) ist er ausgeblendet; F1 gilt weiter.
class DockPlacer final : public QObject {
public:
    DockPlacer(QDockWidget* dock, QToolButton* button) : QObject(button), m_dock(dock), m_button(button)
    {
        for (const char* name : {"qt_dockwidget_floatbutton", "qt_dockwidget_closebutton"})
            if (auto* b = dock->findChild<QAbstractButton*>(QLatin1String(name), Qt::FindDirectChildrenOnly)) {
                b->installEventFilter(this);
                m_titleButtons << b;
            }
        dock->installEventFilter(this);
        connect(dock, &QDockWidget::topLevelChanged, this, [this] { QTimer::singleShot(0, this, [this] { place(); }); });
        connect(dock, &QDockWidget::featuresChanged, this, [this] { place(); });
        place();
    }

    bool eventFilter(QObject*, QEvent* event) override
    {
        switch (event->type()) {
        case QEvent::Move:
        case QEvent::Resize:
        case QEvent::Show:
        case QEvent::Hide:
        case QEvent::StyleChange:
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
        QAbstractButton* first = nullptr;
        for (QAbstractButton* b : std::as_const(m_titleButtons))
            if (!b->isHidden() && (!first || b->x() < first->x()))
                first = b;
        if (!first || m_dock->titleBarWidget()) {
            m_button->hide();
            return;
        }
        const QRect r = first->geometry();
        const int margin = m_dock->style()->pixelMetric(QStyle::PM_DockWidgetTitleBarButtonMargin, nullptr, m_dock);
        const int side = std::max(10, r.height() - 2 * std::max(1, margin));
        m_button->setIconSize(QSize(side, side));
        m_button->setGeometry(r.translated(-(r.width() + 1), 0));
        m_button->show();
        m_button->raise();
    }

    QDockWidget* m_dock;
    QToolButton* m_button;
    QList<QAbstractButton*> m_titleButtons;
};

} // namespace

HelpButtons::HelpButtons(TopicFor topicFor, Show show, QObject* parent)
    : QObject(parent), m_topicFor(std::move(topicFor)), m_show(std::move(show))
{
    qApp->installEventFilter(this);
}

QToolButton* HelpButtons::buttonOf(const QWidget* window)
{
    return window ? window->findChild<QToolButton*>(QLatin1String(ButtonName), Qt::FindDirectChildrenOnly) : nullptr;
}

QToolButton* HelpButtons::createButton(QWidget* window, const QString& toolTip) const
{
    auto* button = new QToolButton(window);
    button->setObjectName(QLatin1String(ButtonName));
    button->setIcon(icon(QStringLiteral("help-context")));
    button->setAutoRaise(true);
    button->setFocusPolicy(Qt::NoFocus);
    button->setToolTip(toolTip);
    button->setAccessibleName(tr("Hilfe"));
    button->setCursor(Qt::PointingHandCursor);
    QPointer<QWidget> target(window);
    connect(button, &QToolButton::clicked, this, [this, target] {
        if (target)
            m_show(m_topicFor(target));
    });
    return button;
}

void HelpButtons::addTo(QDockWidget* dock)
{
    if (!dock || buttonOf(dock))
        return;
    QToolButton* button = createButton(dock, tr("Hilfe zu diesem Andockfenster (F1)"));
    new DockPlacer(dock, button);
}

void HelpButtons::addTo(QDialog* dialog)
{
    QToolButton* button = createButton(dialog, tr("Hilfe zu diesem Dialog (F1)"));
    button->setIconSize(QSize(DialogIcon, DialogIcon));
    button->setFixedSize(DialogButton, DialogButton);
    button->show();
    new DialogPlacer(dialog, button);
}

bool HelpButtons::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::Show || !watched->isWidgetType())
        return false;
    auto* dialog = qobject_cast<QDialog*>(watched);
    // Dateiauswahl (auch die eigene mit PDF-Voreinstellung): oben rechts liegen ihre Ansichtsknöpfe
    if (!dialog || qobject_cast<QFileDialog*>(dialog) || buttonOf(dialog))
        return false;
    if (const QVariant enabled = dialog->property(EnableProperty); enabled.isValid() && !enabled.toBool())
        return false;
    if (!m_topicFor(dialog).isEmpty())
        addTo(dialog);
    return false;
}

} // namespace vek
