#include "DocumentPalette.h"
#include "Editor.h"
#include "Theme.h"

#include "ColorDialog.h"
#include "CiCascade.h"
#include "ColorPalette.h"
#include "Document.h"
#include "DrawObject.h"
#include "Icons.h"
#include "TextObject.h"

#include <QApplication>
#include <QDrag>
#include <QHelpEvent>
#include <QMenu>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>
#include <QToolTip>
#include <QWheelEvent>

namespace vek {

namespace {
constexpr int Gap = 2;
constexpr int Margin = 4;
constexpr int GroupGap = 8; // Abstand zwischen eigenen und vorkommenden Farben
} // namespace

DocumentPalette::DocumentPalette(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("documentPalette"));
    setMouseTracking(true);
    setAcceptDrops(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setAccessibleName(tr("Dokumentpalette"));
    m_hold = new QTimer(this);
    m_hold->setSingleShot(true);
    m_hold->setInterval(450);
    connect(m_hold, &QTimer::timeout, this, [this] {
        if (m_pressButton != Qt::RightButton || m_pressed < 0)
            return;
        m_menuShown = true;
        showMenu(m_pressed, mapToGlobal(m_pressPos));
    });
}

QSize DocumentPalette::sizeHint() const
{
    return {Margin * 2 + (count() + 1) * (Cell + Gap) + GroupGap * 2, Cell + 2 * Margin};
}

QSize DocumentPalette::minimumSizeHint() const
{
    return {Margin * 2 + 4 * (Cell + Gap), Cell + 2 * Margin};
}

QList<Color> DocumentPalette::colorsOf(const QList<const DrawObject*>& objects)
{
    QList<Color> out;
    auto add = [&](const Color& c) {
        if (!out.contains(c))
            out << c;
    };
    for (const DrawObject* o : objects) {
        const Style& st = o->style();
        // Nur sichtbare Füllungen: bei Text mit eigenen Zeichenfarben (oder leerem Text) wirkt sie nicht
        if (ci::fillVisible(*o)) {
            if (st.fill.type == Fill::Type::Solid)
                add(st.fill.color);
            else if (st.fill.isGradient())
                for (const GradientStop& s : st.fill.stops)
                    add(s.color);
        }
        if (st.stroke)
            add(*st.stroke);
        if (const auto* t = dynamic_cast<const TextObject*>(o))
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (r.format.color)
                        add(*r.format.color);
    }
    return out;
}

QList<Color> DocumentPalette::documentColors(const Document& doc)
{
    return colorsOf(doc.allObjects());
}

void DocumentPalette::setColors(const QList<Color>& own, const QList<Color>& used)
{
    QList<Color> rest;
    for (const Color& c : used)
        if (!own.contains(c))
            rest << c;
    if (own == m_own && rest == m_used)
        return;
    m_own = own;
    m_used = rest;
    m_first = std::clamp(m_first, 0, std::max(0, count() - 2));
    m_hover = -1;
    updateGeometry();
    update();
}

std::optional<Color> DocumentPalette::colorAt(int index) const
{
    if (index <= 0 || index >= count())
        return std::nullopt;
    return index - 1 < m_own.size() ? m_own[index - 1] : m_used[index - 1 - m_own.size()];
}

void DocumentPalette::choose(int index, Qt::MouseButton button)
{
    if (index < 0 || index >= count())
        return;
    if (button == Qt::RightButton)
        emit strokeChosen(colorAt(index));
    else
        emit fillChosen(colorAt(index));
}

void DocumentPalette::addOwnColor(const Color& color)
{
    if (m_own.contains(color))
        return;
    QList<Color> own = m_own;
    own << color;
    emit ownColorsChanged(own);
}

void DocumentPalette::removeOwnColor(int index)
{
    if (index < 1 || index > m_own.size())
        return;
    QList<Color> own = m_own;
    own.removeAt(index - 1);
    emit ownColorsChanged(own);
}

void DocumentPalette::newColor()
{
    const Color start = m_own.isEmpty() ? Color(0, 120, 215) : m_own.last();
    if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Neue Farbe der Dokumentpalette"), start))
        addOwnColor(*c);
}

void DocumentPalette::setLockedColors(const QList<std::pair<Color, QString>>& locked)
{
    m_locked = locked;
    update();
}

QString DocumentPalette::lockedBy(const Color& color) const
{
    for (const auto& [c, by] : m_locked)
        if (c.r == color.r && c.g == color.g && c.b == color.b)
            return by;
    return {};
}

QMenu* DocumentPalette::contextMenu(int index)
{
    auto* menu = new QMenu(this);
    menu->setAttribute(Qt::WA_DeleteOnClose);
    menu->addAction(icon(QStringLiteral("node-add")), tr("&Neue Farbe …"), this, &DocumentPalette::newColor);
    QAction* fromSelection = menu->addAction(icon(QStringLiteral("color-palettes")), tr("Farben der &Auswahl hinzufügen"), this, [this] {
        if (!m_selectionColors)
            return;
        QList<Color> own = m_own;
        for (const Color& c : m_selectionColors())
            if (!own.contains(c))
                own << c;
        if (own != m_own)
            emit ownColorsChanged(own);
    });
    fromSelection->setEnabled(m_selectionColors && !m_selectionColors().isEmpty());
    if (index >= 1 && index <= m_own.size()) {
        menu->addSeparator();
        const int at = index;
        QAction* edit = menu->addAction(icon(QStringLiteral("color-models")), tr("Farbe &bearbeiten …"), this, [this, at] {
            if (at > m_own.size())
                return;
            if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Farbe der Dokumentpalette"), m_own[at - 1])) {
                QList<Color> own = m_own;
                own[at - 1] = *c;
                emit ownColorsChanged(own);
            }
        });
        QAction* remove = menu->addAction(icon(QStringLiteral("fx-clear")), tr("Aus der Palette &entfernen"), this, [this, at] { removeOwnColor(at); });
        // Durch das CI gesperrte Farbe (ROKA 07.12.2026): ausgegraut mit dem Grund
        if (const QString by = lockedBy(m_own[at - 1]); !by.isEmpty()) {
            menu->setToolTipsVisible(true);
            for (QAction* a : {edit, remove}) {
                a->setEnabled(false);
                a->setToolTip(Editor::ciLockedText(by));
            }
        }
    } else if (index > m_own.size()) {
        menu->addSeparator();
        const Color c = *colorAt(index);
        menu->addAction(icon(QStringLiteral("node-add")), tr("Farbe in der Palette &festhalten"), this, [this, c] { addOwnColor(c); });
    }
    if (!m_own.isEmpty()) {
        menu->addSeparator();
        menu->addAction(icon(QStringLiteral("fx-clear")), tr("Alle eigenen Farben entfernen"), this, [this] { emit ownColorsChanged({}); });
    }
    return menu;
}

void DocumentPalette::showMenu(int index, const QPoint& globalPos)
{
    contextMenu(index)->popup(globalPos);
}

int DocumentPalette::visibleCount() const
{
    return std::max(1, (width() - 2 * Margin - GroupGap * 2) / (Cell + Gap) - 2);
}

QRect DocumentPalette::addButton() const
{
    return {Margin, Margin, Cell, Cell};
}

QRect DocumentPalette::cellRect(int index) const
{
    // «+» und «keine» stehen fest vorne, die Farben rollen dahinter; zwischen eigenen und vorkommenden eine Lücke
    if (index == 0)
        return {Margin + (Cell + Gap) + 2, Margin, Cell, Cell};
    const int slot = index - m_first;
    int x = Margin + 2 * (Cell + Gap) + 2 + GroupGap + (slot - 1) * (Cell + Gap);
    if (index > m_own.size() && !m_own.isEmpty() && m_first < int(m_own.size()))
        x += GroupGap;
    return {x, Margin, Cell, Cell};
}

int DocumentPalette::indexAt(const QPoint& pos) const
{
    if (cellRect(0).contains(pos))
        return 0;
    const int last = std::min(count() - 1, m_first + visibleCount());
    for (int i = m_first + 1; i <= last; ++i)
        if (cellRect(i).contains(pos))
            return i;
    return -1;
}

void DocumentPalette::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    // «+»: neue Farbe
    const QRectF add = QRectF(addButton()).adjusted(0.5, 0.5, -0.5, -0.5);
    if (m_hoverAdd) {
        p.setPen(theme::pick(QColor(0x7f, 0xb0, 0xe0), theme::color(theme::Ui::HoverBorder)));
        p.setBrush(theme::pick(QColor(0xe8, 0xf1, 0xfb), theme::color(theme::Ui::Hover)));
        p.drawRoundedRect(add, 3, 3);
    }
    p.setPen(QPen(theme::pick(QColor(87, 87, 87), QColor(0xc8, 0xcc, 0xd2)), 1.6));
    const QPointF c = add.center();
    p.drawLine(QPointF(c.x() - 4.5, c.y()), QPointF(c.x() + 4.5, c.y()));
    p.drawLine(QPointF(c.x(), c.y() - 4.5), QPointF(c.x(), c.y() + 4.5));
    p.setRenderHint(QPainter::Antialiasing, false);
    paintSwatch(p, cellRect(0), std::nullopt, m_hover == 0);
    const int last = std::min(count() - 1, m_first + visibleCount());
    for (int i = m_first + 1; i <= last; ++i) {
        paintSwatch(p, cellRect(i), colorAt(i), m_hover == i);
        // Schloss an gesperrten CI-Farben
        if (i <= int(m_own.size()) && !lockedBy(m_own[i - 1]).isEmpty()) {
            const QRect r = cellRect(i);
            p.drawPixmap(QRect(r.right() - 7, r.bottom() - 7, 8, 8), icon(QStringLiteral("lock")).pixmap(16, 16));
        }
    }
    // Trennstrich zwischen eigenen und vorkommenden Farben
    if (!m_own.isEmpty() && !m_used.isEmpty() && m_first < int(m_own.size()) && int(m_own.size()) + 1 <= last) {
        const int x = cellRect(int(m_own.size()) + 1).left() - GroupGap / 2 - 1;
        p.setPen(palette().color(QPalette::Mid));
        p.drawLine(x, Margin, x, Margin + Cell - 1);
    }
    if (count() == 1) {
        p.setPen(palette().color(QPalette::PlaceholderText));
        p.drawText(QRect(cellRect(0).right() + GroupGap + 4, 0, width(), height()), Qt::AlignVCenter | Qt::AlignLeft,
                   tr("Dokumentpalette: Farben hierher ziehen oder mit + anlegen; die Farben des Dokuments erscheinen von selbst"));
    }
}

void DocumentPalette::mousePressEvent(QMouseEvent* e)
{
    m_menuShown = false;
    if (addButton().contains(e->position().toPoint())) {
        m_pressed = -1;
        m_pressButton = Qt::NoButton;
        if (e->button() == Qt::LeftButton)
            newColor();
        else if (e->button() == Qt::RightButton)
            showMenu(-1, e->globalPosition().toPoint());
        return;
    }
    m_pressed = indexAt(e->position().toPoint());
    m_pressButton = e->button();
    m_pressPos = e->position().toPoint();
    if (e->button() == Qt::RightButton) {
        if (m_pressed < 0) {
            m_menuShown = true;
            showMenu(-1, e->globalPosition().toPoint());
        } else if (m_pressed > 0) {
            m_hold->start();
        }
    }
}

void DocumentPalette::mouseMoveEvent(QMouseEvent* e)
{
    if (m_pressed > 0 && m_pressButton == Qt::LeftButton && (e->buttons() & Qt::LeftButton)
        && (e->position().toPoint() - m_pressPos).manhattanLength() >= QApplication::startDragDistance()) {
        const Color c = *colorAt(m_pressed);
        m_pressed = -1;
        auto* drag = new QDrag(this);
        auto* mime = new QMimeData;
        mime->setColorData(c.toQColor());
        drag->setMimeData(mime);
        QPixmap pm(Cell, Cell);
        pm.fill(c.toQColor());
        drag->setPixmap(pm);
        drag->exec(Qt::CopyAction);
        return;
    }
    const int i = indexAt(e->position().toPoint());
    const bool overAdd = addButton().contains(e->position().toPoint());
    if (i != m_hover || overAdd != m_hoverAdd) {
        m_hover = i;
        m_hoverAdd = overAdd;
        update();
    }
}

void DocumentPalette::mouseReleaseEvent(QMouseEvent* e)
{
    m_hold->stop();
    const int i = indexAt(e->position().toPoint());
    if (!m_menuShown && i >= 0 && i == m_pressed)
        choose(i, m_pressButton);
    m_pressed = -1;
    m_menuShown = false;
}

void DocumentPalette::wheelEvent(QWheelEvent* e)
{
    const int step = e->angleDelta().y() + e->angleDelta().x() < 0 ? 1 : -1;
    const int maxFirst = std::max(0, count() - 1 - visibleCount());
    m_first = std::clamp(m_first + step, 0, maxFirst);
    update();
}

void DocumentPalette::leaveEvent(QEvent*)
{
    m_hover = -1;
    m_hoverAdd = false;
    update();
}

bool DocumentPalette::event(QEvent* e)
{
    if (e->type() == QEvent::ToolTip) {
        auto* help = static_cast<QHelpEvent*>(e);
        const int i = indexAt(help->pos());
        if (addButton().contains(help->pos()))
            QToolTip::showText(help->globalPos(), tr("Neue Farbe der Dokumentpalette anlegen"), this);
        else if (i == 0)
            QToolTip::showText(help->globalPos(), tr("Keine Farbe\nLinksklick: Füllung entfernen · Rechtsklick: Kontur entfernen"), this);
        else if (i > 0)
            QToolTip::showText(help->globalPos(),
                               tr("%1 – %2\nLinksklick: Füllung · Rechtsklick: Kontur · Rechtsklick halten: Menü")
                                   .arg(colorAt(i)->toHex().toUpper(),
                                        i <= m_own.size() ? tr("eigene Farbe") : tr("kommt im Dokument vor")),
                               this);
        else
            QToolTip::showText(help->globalPos(), tr("Farben hierher ziehen, um sie in die Dokumentpalette aufzunehmen\nRechtsklick: Menü"), this);
        return true;
    }
    return QWidget::event(e);
}

void DocumentPalette::dragEnterEvent(QDragEnterEvent* e)
{
    // Farben von aussen (Farbleiste, Farbdialog …) aufnehmen; eigene Felder nicht wieder in sich selbst
    if (e->mimeData()->hasColor() && e->source() != this)
        e->acceptProposedAction();
}

void DocumentPalette::dragMoveEvent(QDragMoveEvent* e)
{
    if (e->mimeData()->hasColor() && e->source() != this)
        e->acceptProposedAction();
}

bool DocumentPalette::dropColor(const QMimeData* mime)
{
    if (!mime || !mime->hasColor())
        return false;
    const QColor qc = qvariant_cast<QColor>(mime->colorData());
    if (!qc.isValid())
        return false;
    addOwnColor(Color::fromQColor(qc));
    return true;
}

void DocumentPalette::dropEvent(QDropEvent* e)
{
    if (e->source() != this && dropColor(e->mimeData()))
        e->acceptProposedAction();
}

} // namespace vek
