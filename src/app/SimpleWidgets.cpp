#include "SimpleWidgets.h"

#include "Theme.h"

#include <QDrag>
#include <QMimeData>
#include <QWidget>

#include <algorithm>

namespace vek {

FlowLayout::FlowLayout(QWidget* parent, int spacing)
    : QLayout(parent)
    , m_spacing(spacing)
{
    setContentsMargins(0, 0, 0, 0);
}

FlowLayout::~FlowLayout()
{
    while (QLayoutItem* item = takeAt(0))
        delete item;
}

void FlowLayout::addItem(QLayoutItem* item)
{
    m_items.append(item);
}

void FlowLayout::insertWidget(int index, QWidget* widget)
{
    addChildWidget(widget);
    m_items.insert(std::clamp(index, 0, int(m_items.size())), new QWidgetItem(widget));
    invalidate();
}

QLayoutItem* FlowLayout::takeAt(int index)
{
    if (index < 0 || index >= m_items.size())
        return nullptr;
    return m_items.takeAt(index);
}

int FlowLayout::heightForWidth(int width) const
{
    return arrange(QRect(0, 0, width, 0), false);
}

QSize FlowLayout::minimumSize() const
{
    QSize size;
    for (const QLayoutItem* item : m_items)
        size = size.expandedTo(item->minimumSize());
    const QMargins m = contentsMargins();
    return size + QSize(m.left() + m.right(), m.top() + m.bottom());
}

QSize FlowLayout::sizeHint() const
{
    return minimumSize();
}

void FlowLayout::setGeometry(const QRect& rect)
{
    QLayout::setGeometry(rect);
    arrange(rect, true);
}

int FlowLayout::arrange(const QRect& rect, bool apply) const
{
    const QMargins m = contentsMargins();
    const QRect area = rect.adjusted(m.left(), m.top(), -m.right(), -m.bottom());
    int x = area.x(), y = area.y(), line = 0;
    for (QLayoutItem* item : m_items) {
        if (item->widget() && item->widget()->isHidden())
            continue;
        const QSize hint = item->sizeHint();
        if (x > area.x() && x + hint.width() > area.right() + 1) {
            x = area.x();
            y += line + m_spacing;
            line = 0;
        }
        if (apply)
            item->setGeometry(QRect(QPoint(x, y), hint));
        x += hint.width() + m_spacing;
        line = std::max(line, hint.height());
    }
    return y + line - rect.y() + m.bottom();
}

namespace simplestyle {

QString radioSheet()
{
    if (!theme::isDark())
        return {};
    return theme::css(QStringLiteral(
        "QRadioButton::indicator { width: 12px; height: 12px; border: 2px solid @mutedText; border-radius: 8px; background: @field; }"
        "QRadioButton::indicator:hover { border-color: @blue; }"
        "QRadioButton::indicator:checked { border-color: @blue; background: qradialgradient(cx: 0.5, cy: 0.5, radius: 0.5, fx: 0.5,"
        " fy: 0.5, stop: 0 @blue, stop: 0.5 @blue, stop: 0.62 @field, stop: 1 @field); }"
        "QRadioButton::indicator:disabled { border-color: @disabledText; background: @bar; }"));
}

} // namespace simplestyle

namespace simpledrag {

namespace {
std::function<void(QMimeData*)>& handler()
{
    static std::function<void(QMimeData*)> h;
    return h;
}
} // namespace

void start(QWidget* source, QMimeData* mime, const QPixmap& pixmap)
{
    if (handler()) {
        handler()(mime);
        return;
    }
    auto* drag = new QDrag(source);
    drag->setMimeData(mime);
    if (!pixmap.isNull()) {
        drag->setPixmap(pixmap);
        drag->setHotSpot(QPoint(pixmap.width() / 2, pixmap.height() / 2) / pixmap.devicePixelRatio());
    }
    drag->exec(Qt::CopyAction);
}

void setHandler(std::function<void(QMimeData*)> h)
{
    handler() = std::move(h);
}

} // namespace simpledrag

} // namespace vek
