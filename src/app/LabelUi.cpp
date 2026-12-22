#include "LabelUi.h"

#include "Theme.h"

#include <QAbstractButton>
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <algorithm>
#include <QSettings>
#include <QStyle>
#include <QToolButton>

namespace vek {

namespace labelui {

QString buttonCss()
{
    return theme::css(QStringLiteral(R"(
        QPushButton[lbtn="true"], QToolButton[lbtn="true"] { padding: 0 8px; min-height: 26px; max-height: 26px; border: 1px solid @fieldBorder; border-radius: 4px; background: @field; color: @text; }
        QPushButton[lbtn="true"]:hover, QToolButton[lbtn="true"]:hover { background: @hover; border-color: @hoverBorder; }
        QPushButton[lbtn="true"]:pressed, QToolButton[lbtn="true"]:pressed { background: @checked; }
        QPushButton[lbtn="true"]:checked { background: @checked; border-color: @blue; }
        QPushButton[lbtn="true"]:disabled, QToolButton[lbtn="true"]:disabled { color: @disabledText; background: transparent; border-color: @dropBorder; }
        QPushButton[lbtn="true"][accent="true"], QToolButton[lbtn="true"][accent="true"] { background: @blue; color: @{#ffffff|#0f2340}; border: 1px solid @blue; }
        QPushButton[lbtn="true"][accent="true"]:hover, QToolButton[lbtn="true"][accent="true"]:hover { background: @darkBlue; border-color: @darkBlue; }
        QPushButton[lbtn="true"][accent="true"]:disabled, QToolButton[lbtn="true"][accent="true"]:disabled { background: @{#b7cdea|#2a3a52}; border-color: @{#b7cdea|#2a3a52}; color: @{#f4f7fb|#7d8ea8}; }
        QPushButton[lbtn="true"][flatlink="true"], QToolButton[lbtn="true"][flatlink="true"] { background: transparent; border: 0; color: @blue; padding: 0 4px; }
        QPushButton[lbtn="true"][flatlink="true"]:hover, QToolButton[lbtn="true"][flatlink="true"]:hover { text-decoration: underline; }
        QPushButton[lbtn="true"][flatlink="true"]:disabled { color: @disabledText; background: transparent; border: 0; }
        QToolButton[lbtn="true"]::menu-indicator { image: none; width: 0; }
    )"));
}

void style(QAbstractButton* button, bool accent)
{
    button->setProperty("lbtn", true);
    button->setProperty("accent", accent);
    button->setCursor(Qt::PointingHandCursor);
    button->setFocusPolicy(Qt::NoFocus);
}

void setAccent(QAbstractButton* button, bool accent)
{
    if (button->property("accent").toBool() == accent)
        return;
    button->setProperty("accent", accent);
    button->style()->unpolish(button);
    button->style()->polish(button);
}

} // namespace labelui

LabelSectionHeader::LabelSectionHeader(const QString& title, const QString& settingsKey, QWidget* parent) : QFrame(parent), m_key(settingsKey)
{
    setObjectName(QStringLiteral("labelSectionHeader-") + settingsKey);
    setProperty("labelSection", true);
    m_open = QSettings().value(QStringLiteral("labelDock/%1Open").arg(settingsKey), true).toBool();
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(0, 4, 0, 4);
    row->setSpacing(4);
    m_arrow = new QToolButton(this);
    m_arrow->setObjectName(QStringLiteral("labelSectionArrow-") + settingsKey);
    m_arrow->setAutoRaise(true);
    m_arrow->setFocusPolicy(Qt::NoFocus);
    m_arrow->setCursor(Qt::PointingHandCursor);
    m_arrow->setFixedSize(26, 22);
    m_arrow->setAccessibleName(title);
    connect(m_arrow, &QToolButton::clicked, this, [this] { setOpen(!m_open); });
    row->addWidget(m_arrow);
    m_title = new QLabel(title, this);
    m_title->setObjectName(QStringLiteral("labelSectionTitle-") + settingsKey);
    QFont f = m_title->font();
    f.setBold(true);
    m_title->setFont(f);
    row->addWidget(m_title);
    row->addStretch(1);
    m_infoLabel = new QLabel(this);
    m_infoLabel->setObjectName(QStringLiteral("labelSectionInfo-") + settingsKey);
    m_infoLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred); // darf schmaler werden als der Text
    m_infoLabel->setMinimumWidth(0);
    m_infoLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    row->addWidget(m_infoLabel, 100);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(R"(
            QFrame[labelSection="true"] { border: 0; border-bottom: 1px solid @barSeparator; }
            QFrame[labelSection="true"] QLabel { border: 0; }
            QFrame[labelSection="true"] QLabel[muted="true"] { color: @mutedText; }
        )")));
    });
    m_infoLabel->setProperty("muted", true);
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
    m_arrow->setText(m_open ? QStringLiteral("▾") : QStringLiteral("▸"));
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

} // namespace vek
