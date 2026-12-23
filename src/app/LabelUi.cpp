#include "LabelUi.h"

#include "Icons.h"
#include "Theme.h"

#include <QAbstractButton>
#include <QApplication>
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QSettings>
#include <QStyle>

#include <algorithm>

namespace vek {

namespace labelui {

QString css()
{
    return theme::css(QStringLiteral(R"(
        QPushButton[lprint="primary"] { background: @blue; border: 1px solid @blue; border-radius: 4px; color: @{#ffffff|#0f2340};
                                        font-weight: 600; padding: 0 16px; }
        QPushButton[lprint="primary"]:hover { background: @{#255fb8|#7fb0ef}; border-color: @{#255fb8|#7fb0ef}; }
        QPushButton[lprint="primary"]:pressed { background: @{#1f4f9c|#6a9ee3}; border-color: @{#1f4f9c|#6a9ee3}; }
        QPushButton[lprint="primary"]:disabled { background: @{#b7cdea|#2a3a52}; border-color: @{#b7cdea|#2a3a52}; color: @{#f4f7fb|#7d8ea8}; }
        QPushButton[lprint="secondary"] { background: transparent; border: 1px solid @fieldBorder; border-radius: 4px; color: @text; padding: 0 12px; }
        QPushButton[lprint="secondary"]:hover { background: @hover; border-color: @hoverBorder; }
        QPushButton[lprint="secondary"]:pressed { background: @checked; border-color: @checkedBorder; }
        QPushButton[lprint="secondary"]:disabled { color: @disabledText; border-color: @dropBorder; }
        QLabel[lprop="true"] { color: @mutedText; }
        QLabel[muted="true"] { color: @mutedText; }
        QFrame[lsep="true"] { background: @barSeparator; border: 0; }
    )"));
}

QString scrollBarCss()
{
    return theme::css(QStringLiteral(R"(
        QScrollBar:vertical { background: transparent; width: 10px; margin: 0; border: 0; }
        QScrollBar:horizontal { background: transparent; height: 10px; margin: 0; border: 0; }
        QScrollBar::handle:vertical { background: @{#c4c9d0|#4a515d}; border-radius: 3px; min-height: 28px; margin: 2px; }
        QScrollBar::handle:horizontal { background: @{#c4c9d0|#4a515d}; border-radius: 3px; min-width: 28px; margin: 2px; }
        QScrollBar::handle:vertical:hover, QScrollBar::handle:horizontal:hover { background: @{#9aa1ab|#626b79}; }
        QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; border: 0; background: transparent; }
        QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
    )"));
}

QToolButton* toolButton(QWidget* parent, const QString& name, const QString& iconName, const QString& text, const QString& tip, bool showText)
{
    auto* b = new LabelToolButton(parent);
    b->setObjectName(name);
    b->setAutoRaise(true);
    b->setFocusPolicy(Qt::NoFocus);
    b->setCursor(Qt::PointingHandCursor);
    b->setText(text);
    b->setToolTip(tip.isEmpty() ? text : tip);
    b->setAccessibleName(text);
    if (!iconName.isEmpty())
        b->setIcon(icon(iconName));
    b->setIconSize(QSize(16, 16));
    b->setToolButtonStyle(showText ? (iconName.isEmpty() ? Qt::ToolButtonTextOnly : Qt::ToolButtonTextBesideIcon) : Qt::ToolButtonIconOnly);
    b->setFixedHeight(kRow);
    return b;
}

QToolButton* linkButton(QWidget* parent, const QString& name, const QString& text, const QString& tip)
{
    auto* b = new LabelToolButton(parent);
    b->setLink(true);
    b->setObjectName(name);
    b->setAutoRaise(true);
    b->setFocusPolicy(Qt::NoFocus);
    b->setCursor(Qt::PointingHandCursor);
    b->setToolButtonStyle(Qt::ToolButtonTextOnly);
    b->setText(text);
    b->setToolTip(tip.isEmpty() ? text : tip);
    b->setAccessibleName(text);
    b->setFixedHeight(kRow);
    return b;
}

int propertyColumn()
{
    // Die längste Bezeichnung aller Eigenschaftszeilen des Andockfensters bestimmt die Linie, an der die Werte beginnen
    const QFontMetrics fm(QApplication::font());
    int width = 0;
    for (const char* text : {QT_TRANSLATE_NOOP("vek::labelui", "Anzeige"), QT_TRANSLATE_NOOP("vek::labelui", "Gilt für"),
                             QT_TRANSLATE_NOOP("vek::labelui", "Gestaltung"), QT_TRANSLATE_NOOP("vek::labelui", "Anzahl")})
        width = std::max(width, fm.horizontalAdvance(QCoreApplication::translate("vek::labelui", text)));
    return std::max(72, width + 16);
}

QLabel* propertyLabel(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setProperty("lprop", true);
    label->setFixedWidth(propertyColumn());
    label->setFixedHeight(kRow);
    label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    return label;
}

QFrame* separator(QWidget* parent)
{
    auto* line = new QFrame(parent);
    line->setProperty("lsep", true);
    line->setFrameShape(QFrame::NoFrame);
    line->setFixedSize(1, 16);
    return line;
}

void repolish(QWidget* widget)
{
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

void setAccent(QAbstractButton* button, bool accent)
{
    if (button->property("accent").toBool() == accent)
        return;
    button->setProperty("accent", accent);
    button->updateGeometry();
    repolish(button);
}

} // namespace labelui

// --- Flacher Werkzeugknopf ------------------------------------------------------------------------------------------------------

namespace {
constexpr int kIcon = 16;      // Symbolgrösse
constexpr int kIconGap = 4;    // Symbol – Text
constexpr int kArrowGap = 3;   // Inhalt – Menüwinkel
constexpr int kArrow = 7;      // Breite des Menüwinkels

void paintChevronDown(QPainter& p, const QPointF& c, const QColor& color, qreal half = 3.0)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(color, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    QPainterPath path;
    path.moveTo(c.x() - half, c.y() - half / 2);
    path.lineTo(c.x(), c.y() + half / 2);
    path.lineTo(c.x() + half, c.y() - half / 2);
    p.drawPath(path);
    p.restore();
}
} // namespace

LabelToolButton::LabelToolButton(QWidget* parent) : QToolButton(parent)
{
    setAttribute(Qt::WA_Hover, true);
    setAutoRaise(true);
}

QFont LabelToolButton::contentFont() const
{
    QFont f = font();
    if (property("accent").toBool() || (m_link && property("strong").toBool()))
        f.setWeight(QFont::DemiBold);
    if (m_link && underMouse() && isEnabled())
        f.setUnderline(true);
    return f;
}

QSize LabelToolButton::sizeHint() const
{
    const QFontMetrics fm(contentFont());
    const bool showText = toolButtonStyle() != Qt::ToolButtonIconOnly && !text().isEmpty();
    const bool showIcon = !icon().isNull() && toolButtonStyle() != Qt::ToolButtonTextOnly;
    if (m_link)
        return QSize(fm.horizontalAdvance(text()) + 1, labelui::kRow);
    int w = (showIcon ? kIcon : 0) + (showIcon && showText ? kIconGap : 0) + (showText ? fm.horizontalAdvance(text()) : 0);
    if (menu())
        w += kArrowGap + kArrow;
    w += showText ? 2 * 6 : 2 * 4;
    return QSize(std::max(w, labelui::kRow), labelui::kRow);
}

QSize LabelToolButton::minimumSizeHint() const
{
    return sizeHint();
}

void LabelToolButton::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    if (m_link) {
        p.setFont(contentFont());
        p.setPen(theme::color(isEnabled() ? theme::Ui::Blue : theme::Ui::DisabledText));
        p.drawText(rect(), Qt::AlignLeft | Qt::AlignVCenter, QFontMetrics(contentFont()).elidedText(text(), Qt::ElideRight, width()));
        return;
    }
    const bool open = menu() && menu()->isVisible();
    const bool down = isDown() || open;
    const bool hot = underMouse() && isEnabled();
    {
        QColor fill, border;
        if (m_framed && isEnabled() && isChecked()) {
            fill = theme::pick(QColor(0xdc, 0xe8, 0xf8), QColor(0x23, 0x3a, 0x58));
            border = theme::color(theme::Ui::Blue);
        } else if (isEnabled() && (down || isChecked())) {
            fill = theme::color(theme::Ui::Checked);
            border = theme::color(theme::Ui::CheckedBorder);
        } else if (hot) {
            fill = theme::color(theme::Ui::Hover);
            border = theme::color(theme::Ui::HoverBorder);
        } else if (m_framed) {
            border = theme::pick(QColor(0xc8, 0xcd, 0xd4), QColor(0x4a, 0x51, 0x5c)); // schwach, immer sichtbar
        }
        if (border.isValid() && !fill.isValid()) {
            p.setPen(QPen(border, 1));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 3, 3);
        }
        if (fill.isValid()) {
            p.setPen(QPen(border, 1));
            p.setBrush(fill);
            p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 3, 3);
        }
    }
    const QFont f = contentFont();
    p.setFont(f);
    const QFontMetrics fm(f);
    const bool showText = toolButtonStyle() != Qt::ToolButtonIconOnly && !text().isEmpty();
    const bool showIcon = !icon().isNull() && toolButtonStyle() != Qt::ToolButtonTextOnly;
    const int textWidth = showText ? fm.horizontalAdvance(text()) : 0;
    int content = (showIcon ? kIcon : 0) + (showIcon && showText ? kIconGap : 0) + textWidth + (menu() ? kArrowGap + kArrow : 0);
    content = std::min(content, width());
    int x = (width() - content) / 2;
    if (showIcon) {
        icon().paint(&p, QRect(x, (height() - kIcon) / 2, kIcon, kIcon), Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        x += kIcon + (showText ? kIconGap : 0);
    }
    if (showText) {
        const theme::Ui role = !isEnabled() ? theme::Ui::DisabledText : property("accent").toBool() ? theme::Ui::Blue : theme::Ui::Text;
        p.setPen(theme::color(role));
        const int room = std::max(0, width() - x - (menu() ? kArrowGap + kArrow + 4 : 4));
        p.drawText(QRect(x, 0, room, height()), Qt::AlignLeft | Qt::AlignVCenter, fm.elidedText(text(), Qt::ElideRight, room));
        x += std::min(textWidth, room);
    }
    if (menu())
        paintChevronDown(p, QPointF(x + kArrowGap + kArrow / 2.0, height() / 2.0 + 0.5),
                         theme::color(isEnabled() ? theme::Ui::Glyph : theme::Ui::DisabledText), 3.0);
}

// --- Auswahl wie ein Kombinationsfeld --------------------------------------------------------------------------------------------

LabelComboButton::LabelComboButton(QWidget* parent) : QToolButton(parent)
{
    setPopupMode(QToolButton::InstantPopup);
    setToolButtonStyle(Qt::ToolButtonTextOnly);
    setFocusPolicy(Qt::NoFocus);
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(labelui::kRow);
    setAttribute(Qt::WA_Hover, true);
}

QSize LabelComboButton::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(std::max(120, std::min(fm.horizontalAdvance(text()), 220) + 8 + 26), labelui::kRow);
}

QSize LabelComboButton::minimumSizeHint() const
{
    return QSize(96, labelui::kRow);
}

// Selbst gezeichnet (nicht über den Systemstil, der ein Kombinationsfeld nur für echte QComboBox richtig zeichnet): Feld mit feinem Rahmen,
// Text links (bei Platzmangel gekürzt), rechts ein geglätteter Winkel
void LabelComboButton::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const bool open = isDown() || (menu() && menu()->isVisible());
    const bool hot = underMouse() && isEnabled();
    const QRectF frame = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(QPen(theme::color(open ? theme::Ui::Accent : hot ? theme::Ui::HoverBorder : theme::Ui::FieldBorder), 1));
    p.setBrush(theme::color(theme::Ui::Field));
    p.drawRoundedRect(frame, 3, 3);
    const QPointF c(width() - 13, height() / 2.0);
    p.setPen(QPen(theme::color(isEnabled() ? theme::Ui::Glyph : theme::Ui::DisabledText), 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    QPainterPath chevron;
    chevron.moveTo(c.x() - 3.5, c.y() - 1.75);
    chevron.lineTo(c.x(), c.y() + 1.75);
    chevron.lineTo(c.x() + 3.5, c.y() - 1.75);
    p.drawPath(chevron);
    p.setPen(theme::color(isEnabled() ? theme::Ui::Text : theme::Ui::DisabledText));
    const QRect textRect = rect().adjusted(8, 0, -26, 0);
    p.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, fontMetrics().elidedText(text(), Qt::ElideRight, textRect.width()));
}

// --- Kopfzeile eines Abschnitts --------------------------------------------------------------------------------------------------

namespace {

// Pfeil zum Auf- und Zuklappen: geglätteter Winkel (keine Schriftzeichen, die je nach Schrift anders aussehen)
class TwistieButton final : public QToolButton {
public:
    explicit TwistieButton(QWidget* parent) : QToolButton(parent) { setAttribute(Qt::WA_Hover, true); }
    QSize sizeHint() const override { return QSize(18, labelui::kRow); }
    QSize minimumSizeHint() const override { return sizeHint(); }
    void setOpen(bool open)
    {
        m_open = open;
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        const bool hot = underMouse() || (parentWidget() && parentWidget()->underMouse());
        p.setPen(QPen(theme::color(hot ? theme::Ui::Text : theme::Ui::MutedText), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const QPointF m = QRectF(rect()).center();
        QPainterPath path;
        if (m_open) {
            path.moveTo(m.x() - 3.5, m.y() - 1.75);
            path.lineTo(m.x(), m.y() + 1.75);
            path.lineTo(m.x() + 3.5, m.y() - 1.75);
        } else {
            path.moveTo(m.x() - 1.75, m.y() - 3.5);
            path.lineTo(m.x() + 1.75, m.y());
            path.lineTo(m.x() - 1.75, m.y() + 3.5);
        }
        p.drawPath(path);
    }

private:
    bool m_open = true;
};

} // namespace

LabelSectionHeader::LabelSectionHeader(const QString& title, const QString& settingsKey, QWidget* parent)
    : QFrame(parent), m_key(settingsKey), m_fullTitle(title)
{
    setObjectName(QStringLiteral("labelSectionHeader-") + settingsKey);
    setProperty("labelSection", true);
    setAttribute(Qt::WA_Hover, true);
    setFixedHeight(28);
    m_open = QSettings().value(QStringLiteral("labelDock/%1Open").arg(settingsKey), true).toBool();
    // «1  Bogen»: Schrittnummer und Titel
    static const QRegularExpression numbered(QStringLiteral("^\\s*(\\d+)\\s+(.*)$"));
    const QRegularExpressionMatch m = numbered.match(title);
    const QString name = m.hasMatch() ? m.captured(2) : title;
    m_stepNumber = m.hasMatch() ? m.captured(1).toInt() : 0;
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 1);
    row->setSpacing(0);
    m_arrow = new TwistieButton(this);
    m_arrow->setObjectName(QStringLiteral("labelSectionArrow-") + settingsKey);
    m_arrow->setAutoRaise(true);
    m_arrow->setFocusPolicy(Qt::NoFocus);
    m_arrow->setCursor(Qt::PointingHandCursor);
    m_arrow->setFixedSize(18, 24);
    m_arrow->setAccessibleName(name);
    connect(m_arrow, &QToolButton::clicked, this, [this] { setOpen(!m_open); });
    row->addWidget(m_arrow);
    m_step = new QLabel(m_stepNumber > 0 ? QString::number(m_stepNumber) : QString(), this);
    m_step->setObjectName(QStringLiteral("labelSectionStep-") + settingsKey);
    m_title = new QLabel(name, this);
    m_title->setObjectName(QStringLiteral("labelSectionTitle-") + settingsKey);
    QFont f = m_title->font();
    f.setWeight(QFont::DemiBold);
    m_title->setFont(f);
    m_step->setFont(f);
    m_step->setFixedWidth(QFontMetrics(f).horizontalAdvance(QStringLiteral("8")) + 8);
    m_step->setVisible(m_stepNumber > 0);
    row->addWidget(m_step);
    row->addWidget(m_title);
    row->addSpacing(labelui::kGap);
    m_infoLabel = new QLabel(this);
    m_infoLabel->setObjectName(QStringLiteral("labelSectionInfo-") + settingsKey);
    m_infoLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred); // darf schmaler werden als der Text
    m_infoLabel->setMinimumWidth(0);
    m_infoLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    row->addWidget(m_infoLabel, 100);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(R"(
            QFrame[labelSection="true"] { border: 0; background: transparent; }
            QFrame[labelSection="true"] QLabel { border: 0; color: @text; }
            QFrame[labelSection="true"] QLabel[muted="true"] { color: @mutedText; }
        )")));
        update();
    });
    m_infoLabel->setProperty("muted", true);
    m_step->setProperty("muted", true);
    updateArrow();
}

void LabelSectionHeader::setInfo(const QString& text)
{
    m_info = text;
    updateInfo();
}

void LabelSectionHeader::setCollapsible(bool collapsible)
{
    m_collapsible = collapsible;
    setCursor(collapsible ? Qt::PointingHandCursor : Qt::ArrowCursor);
    updateArrow();
}

void LabelSectionHeader::setOpen(bool open)
{
    if (m_open == open)
        return;
    m_open = open;
    QSettings().setValue(QStringLiteral("labelDock/%1Open").arg(m_key), open);
    updateArrow();
    emit toggled(open);
}

void LabelSectionHeader::updateArrow()
{
    m_arrow->setVisible(m_collapsible);
    static_cast<TwistieButton*>(m_arrow)->setOpen(m_open);
    m_arrow->setToolTip(m_open ? tr("Abschnitt zuklappen") : tr("Abschnitt aufklappen"));
}

void LabelSectionHeader::updateInfo()
{
    const QFontMetrics fm(m_infoLabel->font());
    m_infoLabel->setText(fm.elidedText(m_info, Qt::ElideRight, std::max(0, m_infoLabel->width())));
    m_infoLabel->setToolTip(m_info);
}

void LabelSectionHeader::mousePressEvent(QMouseEvent* e)
{
    if (m_collapsible && e->button() == Qt::LeftButton)
        setOpen(!m_open);
    else
        QFrame::mousePressEvent(e);
}

void LabelSectionHeader::resizeEvent(QResizeEvent* e)
{
    QFrame::resizeEvent(e);
    updateInfo();
}

void LabelSectionHeader::paintEvent(QPaintEvent* e)
{
    QFrame::paintEvent(e);
    // feine Linie unter dem Titel über die ganze Breite des Abschnitts
    QPainter p(this);
    p.fillRect(QRect(0, height() - 1, width(), 1), theme::color(theme::Ui::BarSeparator));
}

bool LabelSectionHeader::event(QEvent* e)
{
    // Unter der Maus wird der Pfeil dunkler (die ganze Kopfzeile ist klickbar)
    if (e->type() == QEvent::HoverEnter || e->type() == QEvent::HoverLeave)
        m_arrow->update();
    return QFrame::event(e);
}

} // namespace vek
