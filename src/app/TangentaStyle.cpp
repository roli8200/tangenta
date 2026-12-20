#include "TangentaStyle.h"

#include "Theme.h"

#include <QActionGroup>
#include <QCoreApplication>
#include <QAbstractScrollArea>
#include <QAbstractSpinBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QPaintEvent>
#include <QPainterPath>

#include <QIconEngine>
#include <QMenu>
#include <QMenuBar>
#include <QPainter>
#include <QStyleOption>

namespace vek {

namespace {

constexpr int MdiButtonWidth = 28;
// Eigenschaft der Menüs mit Kästchenspalte, für das Stylesheet des Hauptfensters
constexpr char CheckColumnProperty[] = "checkColumn";
constexpr int MdiButtonHeight = 20;

// Liefert das Symbol unverändert, nur in der Menüleiste (angefragt mit MenuBarIconWidth) links eingerückt
class InsetIconEngine final : public QIconEngine {
public:
    explicit InsetIconEngine(QIcon icon) : m_icon(std::move(icon)) {}

    void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override
    {
        m_icon.paint(painter, rect, Qt::AlignCenter, mode, state);
    }
    QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override
    {
        return scaledPixmap(size, mode, state, 1.0);
    }
    QPixmap scaledPixmap(const QSize& size, QIcon::Mode mode, QIcon::State state, qreal scale) override
    {
        if (size.width() != TangentaStyle::MenuBarIconWidth)
            return m_icon.pixmap(size, scale, mode, state);
        const int side = TangentaStyle::MenuBarIconWidth - TangentaStyle::DocumentIconInset;
        const QPixmap icon = m_icon.pixmap(QSize(side, side), scale, mode, state);
        QPixmap out(QSize(TangentaStyle::MenuBarIconWidth, side) * scale);
        out.setDevicePixelRatio(scale);
        out.fill(Qt::transparent);
        QPainter p(&out);
        p.drawPixmap(QPointF(TangentaStyle::DocumentIconInset, 0), icon);
        return out;
    }
    QSize actualSize(const QSize& size, QIcon::Mode mode, QIcon::State state) override
    {
        if (size.width() == TangentaStyle::MenuBarIconWidth)
            return {TangentaStyle::MenuBarIconWidth, TangentaStyle::MenuBarIconWidth - TangentaStyle::DocumentIconInset};
        return m_icon.actualSize(size, mode, state);
    }
    QList<QSize> availableSizes(QIcon::Mode mode, QIcon::State state) override
    {
        return m_icon.availableSizes(mode, state);
    }
    QString key() const override { return QStringLiteral("vek-inset"); }
    QIconEngine* clone() const override { return new InsetIconEngine(m_icon); }

private:
    QIcon m_icon;
};

bool isMdiControls(const QWidget* widget)
{
    return widget && widget->inherits("QMdi::ControllerWidget");
}

// Reihenfolge links nach rechts: Minimieren, Wiederherstellen, Schliessen; nur die sichtbaren, rechtsbündig
QRect mdiButtonRect(const QStyleOptionComplex* option, QStyle::SubControl sub)
{
    if (!(option->subControls & sub))
        return {};
    const QStyle::SubControl order[] = {QStyle::SC_MdiMinButton, QStyle::SC_MdiNormalButton, QStyle::SC_MdiCloseButton};
    int fromRight = 0;
    bool after = false;
    for (QStyle::SubControl s : order) {
        if (s == sub)
            after = true;
        else if (after && (option->subControls & s))
            ++fromRight;
    }
    const QRect r = option->rect;
    const int h = qMin(r.height(), MdiButtonHeight);
    return {r.right() + 1 - (fromRight + 1) * MdiButtonWidth, r.top() + (r.height() - h) / 2, MdiButtonWidth, h};
}

void drawMdiButton(QPainter* p, const QRect& rect, QStyle::SubControl sub, bool hover, bool pressed, bool enabled)
{
    const bool close = sub == QStyle::SC_MdiCloseButton;
    if (hover || pressed) {
        QColor fill = close ? QColor(pressed ? 0xc4 : 0xe8, pressed ? 0x2b : 0x11, pressed ? 0x1c : 0x23)
                            : theme::color(pressed ? theme::Ui::Checked : theme::Ui::Hover);
        p->fillRect(rect.adjusted(1, 1, -1, -1), fill);
        if (!close) {
            p->setPen(theme::color(pressed ? theme::Ui::CheckedBorder : theme::Ui::HoverBorder));
            p->drawRect(rect.adjusted(1, 1, -2, -2));
        }
    }
    QColor ink = !enabled ? theme::color(theme::Ui::DisabledText)
                 : (close && (hover || pressed)) ? QColor(Qt::white)
                                                 : theme::color(theme::Ui::BarText);
    const qreal dpr = p->device() ? p->device()->devicePixelRatioF() : 1.0;
    // Zeichen 10x10, auf Gerätepixel ausgerichtet, damit die Striche scharf bleiben
    const qreal g = 10.0;
    const QPointF c = QRectF(rect).center();
    const qreal x0 = std::round((c.x() - g / 2) * dpr) / dpr;
    const qreal y0 = std::round((c.y() - g / 2) * dpr) / dpr;
    const qreal half = 0.5 / dpr;
    p->save();
    QPen pen(ink, 1.0);
    pen.setCapStyle(Qt::FlatCap);
    pen.setJoinStyle(Qt::MiterJoin);
    p->setPen(pen);
    p->setBrush(Qt::NoBrush);
    switch (sub) {
    case QStyle::SC_MdiMinButton:
        p->drawLine(QPointF(x0, y0 + 5 + half), QPointF(x0 + g, y0 + 5 + half));
        break;
    case QStyle::SC_MdiNormalButton:
        // zwei versetzte Fenster: vorne 8x8 unten links, hinten oben rechts angedeutet
        p->drawRect(QRectF(x0 + half, y0 + 2 + half, 8 - 1.0 / dpr, 8 - 1.0 / dpr));
        p->drawPolyline(QPolygonF({QPointF(x0 + 2 + half, y0 + 2), QPointF(x0 + 2 + half, y0 + half),
                                   QPointF(x0 + g - half, y0 + half), QPointF(x0 + g - half, y0 + 8 - half),
                                   QPointF(x0 + 8, y0 + 8 - half)}));
        break;
    case QStyle::SC_MdiCloseButton:
        p->setRenderHint(QPainter::Antialiasing);
        pen.setWidthF(1.1);
        p->setPen(pen);
        p->drawLine(QPointF(x0 + 0.5, y0 + 0.5), QPointF(x0 + g - 0.5, y0 + g - 0.5));
        p->drawLine(QPointF(x0 + g - 0.5, y0 + 0.5), QPointF(x0 + 0.5, y0 + g - 0.5));
        break;
    default:
        break;
    }
    p->restore();
}

} // namespace

QIcon TangentaStyle::documentIcon(const QIcon& icon)
{
    return QIcon(new InsetIconEngine(icon));
}

int TangentaStyle::styleHint(StyleHint hint, const QStyleOption* option, const QWidget* widget, QStyleHintReturn* returnData) const
{
    // Hauptaktion ganz rechts, Abbrechen davor, Zusatzknöpfe links (Entscheid für alle Dialoge)
    if (hint == SH_DialogButtonLayout)
        return QDialogButtonBox::MacLayout;
    return QProxyStyle::styleHint(hint, option, widget, returnData);
}

int TangentaStyle::pixelMetric(PixelMetric metric, const QStyleOption* option, const QWidget* widget) const
{
    switch (metric) {
    case PM_ToolBarHandleExtent:
        return 9;
    case PM_TitleBarButtonIconSize:
        // Das Dokumentsymbol in der Menüleiste fragt mit der Menüleiste als Widget an
        if (qobject_cast<const QMenuBar*>(widget))
            return MenuBarIconWidth;
        break;
    case PM_TitleBarButtonSize:
        if (isMdiControls(widget))
            return MdiButtonWidth;
        break;
    case PM_SmallIconSize:
        // Menüs mit Bildern statt Symbolen (Seitenwahl der Vorlagen) legen ihre Grösse selbst fest
        if (widget)
            if (const QVariant size = widget->property("vekMenuIconSize"); size.isValid())
                return size.toInt();
        break;
    default:
        break;
    }
    return QProxyStyle::pixelMetric(metric, option, widget);
}

void TangentaStyle::drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                                  const QWidget* widget) const
{
    if (element == PE_IndicatorToolBarHandle) {
        // Griff: zwei feine Striche quer zur Leiste
        const bool horizontal = option->state & State_Horizontal;
        const QRect r = option->rect;
        painter->save();
        painter->setPen(QPen(theme::pick(QColor(0x9aa0a8), QColor(0x6c7179)), 1.0));
        const int inset = 4;
        if (horizontal) {
            const int cx = r.center().x();
            for (int x : {cx - 1, cx + 2})
                painter->drawLine(x, r.top() + inset, x, r.bottom() - inset);
        } else {
            const int cy = r.center().y();
            for (int y : {cy - 1, cy + 2})
                painter->drawLine(r.left() + inset, y, r.right() - inset, y);
        }
        painter->restore();
        return;
    }
    if (element == PE_IndicatorCheckBox && theme::isDark()) {
        // Fusion nimmt für den Rand des Kästchens die Fensterfarbe abgedunkelt: im dunklen Schema so dunkel wie die
        // Listenfläche, die Kästchen in Häkchenlisten verschwanden. Heller Rand über eine hellere «Fensterfarbe».
        QStyleOption lighter(*option);
        lighter.palette.setColor(QPalette::Window, QColor(0x9aa0a8));
        if (const auto* button = qstyleoption_cast<const QStyleOptionButton*>(option)) {
            QStyleOptionButton b(*button);
            b.palette = lighter.palette;
            QProxyStyle::drawPrimitive(element, &b, painter, widget);
        } else {
            QProxyStyle::drawPrimitive(element, &lighter, painter, widget);
        }
        return;
    }
    QProxyStyle::drawPrimitive(element, option, painter, widget);
}

void TangentaStyle::drawComplexControl(ComplexControl control, const QStyleOptionComplex* option, QPainter* painter,
                                       const QWidget* widget) const
{
    if (control != CC_MdiControls) {
        QProxyStyle::drawComplexControl(control, option, painter, widget);
        return;
    }
    const bool enabled = option->state & State_Enabled;
    for (SubControl sub : {SC_MdiMinButton, SC_MdiNormalButton, SC_MdiCloseButton}) {
        const QRect r = mdiButtonRect(option, sub);
        if (r.isNull())
            continue;
        const bool active = option->activeSubControls & sub;
        drawMdiButton(painter, r, sub, active && (option->state & State_MouseOver), active && (option->state & State_Sunken),
                      enabled);
    }
}

QRect TangentaStyle::subControlRect(ComplexControl control, const QStyleOptionComplex* option, SubControl sub,
                                    const QWidget* widget) const
{
    if (control == CC_MdiControls)
        return mdiButtonRect(option, sub);
    return QProxyStyle::subControlRect(control, option, sub, widget);
}

QStyle::SubControl TangentaStyle::hitTestComplexControl(ComplexControl control, const QStyleOptionComplex* option,
                                                        const QPoint& pos, const QWidget* widget) const
{
    if (control == CC_MdiControls) {
        for (SubControl sub : {SC_MdiMinButton, SC_MdiNormalButton, SC_MdiCloseButton})
            if (mdiButtonRect(option, sub).contains(pos))
                return sub;
        return SC_None;
    }
    return QProxyStyle::hitTestComplexControl(control, option, pos, widget);
}

bool TangentaStyle::menuNeedsCheckColumn(const QWidget* widget)
{
    const auto* menu = qobject_cast<const QMenu*>(widget);
    // Ausklappmenüs der Werkzeugleiste (flyout) zeigen den gewählten Eintrag mit einem Rahmen ums Symbol
    if (!menu || QCoreApplication::testAttribute(Qt::AA_DontShowIconsInMenus) || menu->objectName() == QLatin1String("flyout"))
        return false;
    for (const QAction* a : menu->actions())
        if (a->isVisible() && a->isCheckable() && !a->icon().isNull() && a->isIconVisibleInMenu())
            return true;
    return false;
}

namespace {

// Kästchen bzw. Auswahlpunkt einer Menüzeile, selbst gezeichnet. Der Windows-11-Stil malt sein Kästchen mit
// Akzentfarbe und dem Häkchen aus einem Symbolzeichensatz; im Menü kam so nur ein graues Feld ohne Häkchen
// (ROKA 27.11., «Ausrichten an > Hilfslinien»). So sieht es in jedem Stil gleich aus.
void drawMenuCheck(QPainter* painter, const QRect& rect, bool checked, bool exclusive, bool enabled, const QPalette& palette)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    const QColor ink = palette.color(enabled ? QPalette::Active : QPalette::Disabled, QPalette::WindowText);
    QColor frame = ink;
    frame.setAlphaF(enabled ? 0.7f : 0.35f);
    const QRectF box = QRectF(rect).adjusted(0.5, 0.5, -0.5, -0.5);
    painter->setPen(QPen(frame, 1));
    painter->setBrush(palette.color(QPalette::Base));
    if (exclusive)
        painter->drawEllipse(box);
    else
        painter->drawRoundedRect(box, 2, 2);
    if (checked) {
        if (exclusive) {
            painter->setPen(Qt::NoPen);
            painter->setBrush(ink);
            painter->drawEllipse(box.center(), box.width() * 0.22, box.height() * 0.22);
        } else {
            QPainterPath tick;
            tick.moveTo(box.left() + box.width() * 0.2, box.top() + box.height() * 0.52);
            tick.lineTo(box.left() + box.width() * 0.42, box.top() + box.height() * 0.74);
            tick.lineTo(box.left() + box.width() * 0.82, box.top() + box.height() * 0.26);
            painter->setPen(QPen(ink, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter->setBrush(Qt::NoBrush);
            painter->drawPath(tick);
        }
    }
    painter->restore();
}

} // namespace

void TangentaStyle::drawControl(ControlElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const
{
    // Titel eines Andockfensters mit «?»-Knopf (HelpButtons): der Titel endet vor dem Knopf
    if (const auto* title = qstyleoption_cast<const QStyleOptionDockWidget*>(option);
        element == CE_DockWidgetTitle && title && widget && !title->verticalTitleBar) {
        const QWidget* help = widget->findChild<QWidget*>(QStringLiteral("helpButton"), Qt::FindDirectChildrenOnly);
        if (help && !help->isHidden()) {
            QStyleOptionDockWidget shorter = *title;
            shorter.rect.setRight(shorter.rect.right() - help->width() - 1);
            QProxyStyle::drawControl(element, &shorter, painter, widget);
            return;
        }
    }
    const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
    if (element != CE_MenuItem || !item || item->menuItemType == QStyleOptionMenuItem::Separator || !menuNeedsCheckColumn(widget)) {
        QProxyStyle::drawControl(element, option, painter, widget);
        return;
    }
    const bool selected = item->state & State_Selected;
    if (selected) {
        // Hervorhebung über die ganze Zeile (auch die Kästchenspalte)
        QStyleOptionMenuItem band = *item;
        band.text.clear();
        band.icon = QIcon();
        band.checkType = QStyleOptionMenuItem::NotCheckable;
        band.menuItemType = QStyleOptionMenuItem::Normal;
        QProxyStyle::drawControl(element, &band, painter, widget);
    }
    // Der Eintrag selbst rechts neben der Spalte, ohne den (unsichtbaren) Haken des Systemstils
    QStyleOptionMenuItem shifted = *item;
    shifted.rect = item->rect.adjusted(MenuCheckColumn, 0, 0, 0);
    shifted.checkType = item->icon.isNull() ? item->checkType : QStyleOptionMenuItem::NotCheckable;
    if (!item->icon.isNull())
        shifted.checked = false;
    if (selected)
        shifted.state &= ~State_Selected;
    QProxyStyle::drawControl(element, &shifted, painter, widget);
    if (item->checkType == QStyleOptionMenuItem::NotCheckable || item->icon.isNull())
        return;
    // Kästchen (bzw. Auswahlpunkt bei Auswahlgruppen) in der Spalte
    const int side = 13;
    drawMenuCheck(painter, QRect(item->rect.left() + (MenuCheckColumn - side) / 2 + 2, item->rect.center().y() - side / 2, side, side),
                  item->checked, item->checkType == QStyleOptionMenuItem::Exclusive, item->state & State_Enabled, item->palette);
}

// ROKA 28.11.: unter dem Windows-11-Stil verschwand markierter Text in Ausgabe- und Eingabefeldern
// (Markierung und Schrift fast gleich hell). Die Markierungsfarben setzt TANGENTA darum selbst.
// Im dunklen Schema ein etwas dunkleres Blau (weisse Schrift darauf mindestens 4.5:1) und gedämpft im inaktiven Fenster.
bool TangentaStyle::fixSelection(QPalette& palette)
{
    bool changed = false;
    auto set = [&](QPalette::ColorGroup group, QPalette::ColorRole role, const QColor& color) {
        if (palette.color(group, role) != color) {
            palette.setColor(group, role, color);
            changed = true;
        }
    };
    const bool dark = theme::isDark();
    set(QPalette::Active, QPalette::Highlight, dark ? QColor(0x2f, 0x68, 0xc4) : QColor(0x3d, 0x7b, 0xd6));
    set(QPalette::Active, QPalette::HighlightedText, Qt::white);
    set(QPalette::Inactive, QPalette::Highlight, dark ? QColor(0x3a, 0x4a, 0x62) : QColor(0xc5, 0xd7, 0xee));
    set(QPalette::Inactive, QPalette::HighlightedText, dark ? QColor(0xe3, 0xe5, 0xe8) : QColor(0x1d, 0x1d, 0x1d));
    return changed;
}

void TangentaStyle::polish(QPalette& palette)
{
    QProxyStyle::polish(palette);
    fixSelection(palette);
}

void TangentaStyle::polish(QWidget* widget)
{
    QProxyStyle::polish(widget);
    // Text- und Eingabefelder, denen der Systemstil eine eigene Palette gibt, ebenfalls
    if (qobject_cast<QLineEdit*>(widget) || qobject_cast<QAbstractScrollArea*>(widget) || qobject_cast<QAbstractSpinBox*>(widget)
        || qobject_cast<QComboBox*>(widget)) {
        QPalette palette = widget->palette();
        if (fixSelection(palette))
            widget->setPalette(palette);
    }
    if (qobject_cast<QMenu*>(widget)) {
        // vor dem Stylesheet gesetzt: das Stylesheet liest die Eigenschaft gleich danach
        widget->setProperty(CheckColumnProperty, menuNeedsCheckColumn(widget));
        widget->installEventFilter(this);
    }
}

void TangentaStyle::unpolish(QWidget* widget)
{
    if (qobject_cast<QMenu*>(widget))
        widget->removeEventFilter(this);
    QProxyStyle::unpolish(widget);
}

bool TangentaStyle::eventFilter(QObject* watched, QEvent* event)
{
    auto* menu = qobject_cast<QMenu*>(watched);
    if (!menu)
        return QProxyStyle::eventFilter(watched, event);
    switch (event->type()) {
    case QEvent::ActionAdded:
    case QEvent::ActionChanged:
    case QEvent::ActionRemoved:
        if (const bool need = menuNeedsCheckColumn(menu); menu->property(CheckColumnProperty).toBool() != need) {
            menu->setProperty(CheckColumnProperty, need);
            if (QStyle* style = menu->style(); style != this) {
                style->unpolish(menu); // Stylesheet neu anwenden (Einzug für die Spalte)
                style->polish(menu);
            }
        }
        break;
    case QEvent::Paint:
        // Unter einem Stylesheet zeichnet Qt die Zeilen ohne diesen Stil: erst das Menü, dann die Kästchen darüber
        if (menu->style() != this && menu->property(CheckColumnProperty).toBool()) {
            static_cast<QObject*>(menu)->event(event);
            paintMenuCheckBoxes(menu, static_cast<QPaintEvent*>(event)->rect());
            return true;
        }
        break;
    default:
        break;
    }
    return QProxyStyle::eventFilter(watched, event);
}

void TangentaStyle::paintMenuCheckBoxes(QWidget* widget, const QRect& area) const
{
    auto* menu = qobject_cast<QMenu*>(widget);
    QPainter painter(widget);
    painter.setClipRect(area);
    const int side = 13;
    for (QAction* a : menu->actions()) {
        if (!a->isVisible() || a->isSeparator() || !a->isCheckable() || a->icon().isNull() || !a->isIconVisibleInMenu())
            continue;
        const QRect row = menu->actionGeometry(a);
        if (!row.intersects(area))
            continue;
        const bool exclusive = a->actionGroup() && a->actionGroup()->isExclusive();
        drawMenuCheck(&painter, QRect(row.left() + 9, row.center().y() - side / 2 + 1, side, side), a->isChecked(), exclusive,
                      a->isEnabled() && menu->isEnabled(), menu->palette());
    }
}

QSize TangentaStyle::sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size,
                                      const QWidget* widget) const
{
    if (type == CT_MenuItem && menuNeedsCheckColumn(widget)) {
        const auto* item = qstyleoption_cast<const QStyleOptionMenuItem*>(option);
        QSize s = QProxyStyle::sizeFromContents(type, option, size, widget);
        if (item && item->menuItemType != QStyleOptionMenuItem::Separator)
            s.rwidth() += MenuCheckColumn;
        return s;
    }
    if (type == CT_MdiControls) {
        int count = 0;
        if (const auto* complex = qstyleoption_cast<const QStyleOptionComplex*>(option)) {
            for (SubControl sub : {SC_MdiMinButton, SC_MdiNormalButton, SC_MdiCloseButton})
                if (complex->subControls & sub)
                    ++count;
        } else {
            count = 3;
        }
        return {count * MdiButtonWidth + 2, MdiButtonHeight};
    }
    return QProxyStyle::sizeFromContents(type, option, size, widget);
}

} // namespace vek
