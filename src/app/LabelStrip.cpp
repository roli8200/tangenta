#include "LabelStrip.h"

#include "Theme.h"

#include <QAction>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

LabelStrip::LabelStrip(QWidget* parent) : QFrame(parent)
{
    setObjectName(QStringLiteral("labelStrip"));
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto* top = new QVBoxLayout(this);
    top->setContentsMargins(6, 3, 6, 3);
    top->setSpacing(2);
    m_outer = new QBoxLayout(QBoxLayout::LeftToRight);
    m_outer->setSpacing(10);
    top->addLayout(m_outer);

    auto tool = [this](const QString& name, const QString& text, const QString& tip) {
        auto* b = new QToolButton(this);
        b->setObjectName(name);
        b->setText(text);
        b->setToolTip(tip);
        b->setAccessibleName(tip);
        b->setAutoRaise(true);
        b->setFocusPolicy(Qt::NoFocus);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    };

    // Zeile A: Navigation und Neu
    m_rowA = new QWidget(this);
    auto* a = new QHBoxLayout(m_rowA);
    a->setContentsMargins(0, 0, 0, 0);
    a->setSpacing(4);
    m_prev = tool(QStringLiteral("labelStripPrevious"), QStringLiteral("◀"), tr("Voriges Etikett (Bild↑)"));
    m_next = tool(QStringLiteral("labelStripNext"), QStringLiteral("▶"), tr("Nächstes Etikett (Bild↓)"));
    m_number = new QSpinBox(this);
    m_number->setObjectName(QStringLiteral("labelStripNumber"));
    m_number->setPrefix(tr("Etikett "));
    m_number->setMinimum(1);
    m_number->setToolTip(tr("Nummer des Etiketts eingeben, um dorthin zu springen"));
    m_number->setAccessibleName(tr("Etikettnummer"));
    m_number->setKeyboardTracking(false);
    m_number->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_number->setAlignment(Qt::AlignCenter);
    m_new = new QPushButton(tr("+ Neues Etikett"), this);
    m_new->setObjectName(QStringLiteral("labelStripNew"));
    m_new->setToolTip(tr("Ein neues Etikett hinter dem jetzigen anlegen, als Kopie (%1)").arg(QKeySequence(Qt::CTRL | Qt::Key_Return).toString(QKeySequence::NativeText)));
    m_new->setFocusPolicy(Qt::NoFocus);
    m_new->setCursor(Qt::PointingHandCursor);
    a->addWidget(m_prev);
    a->addWidget(m_number);
    a->addWidget(m_next);
    a->addSpacing(4);
    a->addWidget(m_new);

    // Zeile B: Schalter, «Wie die anderen», Anzahl, Menü
    m_rowB = new QWidget(this);
    auto* b = new QHBoxLayout(m_rowB);
    b->setContentsMargins(0, 0, 0, 0);
    b->setSpacing(0);
    m_all = new QPushButton(this);
    m_all->setObjectName(QStringLiteral("labelStripAll"));
    m_all->setText(tr("Alle Etiketten"));
    m_all->setToolTip(tr("Änderungen gelten für alle Etiketten"));
    m_only = new QPushButton(this);
    m_only->setObjectName(QStringLiteral("labelStripOnly"));
    m_only->setText(tr("Nur dieses Etikett"));
    m_only->setToolTip(tr("Änderungen gelten nur für dieses Etikett"));
    for (QPushButton* t : {m_all, m_only}) {
        t->setCheckable(true);
        t->setFocusPolicy(Qt::NoFocus);
        t->setCursor(Qt::PointingHandCursor);
        t->setProperty("segment", true);
    }
    auto* group = new QButtonGroup(this);
    group->setExclusive(true);
    group->addButton(m_all, 0);
    group->addButton(m_only, 1);
    m_all->setChecked(true);
    b->addWidget(m_all);
    b->addWidget(m_only);
    b->addStretch(0);
    // Zeile C: «Wie die anderen», Anzahl, Menü
    m_rowC = new QWidget(this);
    auto* c = new QHBoxLayout(m_rowC);
    c->setContentsMargins(0, 0, 0, 0);
    c->setSpacing(0);
    m_reset = new QPushButton(tr("Wie die anderen"), this);
    m_reset->setObjectName(QStringLiteral("labelStripReset"));
    m_reset->setToolTip(tr("Dieses Etikett wieder wie die anderen machen: seine eigenen Werte entfallen"));
    m_reset->setFocusPolicy(Qt::NoFocus);
    m_reset->setFlat(true);
    m_reset->setCursor(Qt::PointingHandCursor);
    c->addWidget(m_reset);
    c->addSpacing(8);
    m_countLabel = new QLabel(tr("Anzahl"), this);
    m_count = new QSpinBox(this);
    m_count->setObjectName(QStringLiteral("labelStripCount"));
    m_count->setRange(0, 9999);
    m_count->setSpecialValueText(tr("ganzer Bogen"));
    m_count->setToolTip(tr("Wie oft dieses Etikett gedruckt wird"));
    m_count->setKeyboardTracking(false);
    c->addWidget(m_countLabel);
    c->addSpacing(4);
    c->addWidget(m_count);
    c->addSpacing(4);
    m_more = tool(QStringLiteral("labelStripMore"), QStringLiteral("⋯"), tr("Mehr"));
    m_more->setPopupMode(QToolButton::InstantPopup);
    m_menu = new QMenu(m_more);
    m_menu->setObjectName(QStringLiteral("labelStripMenu"));
    m_namesAction = m_menu->addAction(tr("Felder als {Name} zeigen"));
    m_namesAction->setCheckable(true);
    m_namesAction->setToolTip(tr("Statt der Werte der Liste die Namen der Felder zeigen, z. B. {Vorname}, um die Vorlage umzubauen"));
    m_more->setMenu(m_menu);
    c->addWidget(m_more);

    m_outer->addWidget(m_rowA);
    m_outer->addWidget(m_rowB);
    m_outer->addWidget(m_rowC);
    m_outer->addStretch(1);

    m_hint = new QLabel(this);
    m_hint->setObjectName(QStringLiteral("labelStripHint"));
    m_hint->setWordWrap(true);
    m_hint->setTextFormat(Qt::RichText); // mit dem Link «Auch dort ändern»
    m_hint->setTextInteractionFlags(Qt::TextBrowserInteraction);
    connect(m_hint, &QLabel::linkActivated, this, [this] { emit alsoThereRequested(); });
    m_hint->hide();
    top->addWidget(m_hint);

    connect(m_prev, &QToolButton::clicked, this, [this] { emit goRequested(m_number->value() - 2); });
    connect(m_next, &QToolButton::clicked, this, [this] { emit goRequested(m_number->value()); });
    connect(m_number, &QSpinBox::valueChanged, this, [this](int v) {
        if (!m_busy)
            emit goRequested(v - 1);
    });
    connect(m_new, &QPushButton::clicked, this, &LabelStrip::newRequested);
    connect(group, &QButtonGroup::idClicked, this, [this](int id) {
        if (!m_busy)
            emit scopeChanged(id);
    });
    connect(m_reset, &QPushButton::clicked, this, &LabelStrip::resetRequested);
    connect(m_count, &QSpinBox::valueChanged, this, [this](int v) {
        if (!m_busy)
            emit countChanged(v);
    });
    connect(m_namesAction, &QAction::toggled, this, [this](bool on) {
        if (!m_busy)
            emit fieldNamesChanged(on);
    });

    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(R"(
            QFrame#labelStrip { background: transparent; }
            QFrame#labelStrip QPushButton[segment="true"] { padding: 3px 10px; border: 1px solid @fieldBorder; background: @field; color: @text; }
            QFrame#labelStrip QPushButton#labelStripAll { border-top-left-radius: 4px; border-bottom-left-radius: 4px; }
            QFrame#labelStrip QPushButton#labelStripOnly { border-top-right-radius: 4px; border-bottom-right-radius: 4px; border-left: 0; }
            QFrame#labelStrip QPushButton[segment="true"]:checked { background: @checked; color: @text; border-color: @blue; }
            QFrame#labelStrip QLabel#labelStripHint { color: @text; padding: 2px 4px; }
        )")));
    });
    setState({});
}

void LabelStrip::setCompact(bool compact)
{
    m_outer->setDirection(compact ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    layout()->invalidate();
}

void LabelStrip::setState(const State& s)
{
    m_busy = true;
    m_total = std::max(1, s.total);
    const int cur = std::clamp(s.current, 0, m_total - 1);
    {
        const QSignalBlocker block(m_number);
        m_number->setMaximum(m_total);
        m_number->setSuffix(tr(" von %1").arg(m_total));
        m_number->setValue(cur + 1);
        // Breite nach der längsten Anzeige, damit die Leiste beim Blättern nicht springt
        const QFontMetrics fm(m_number->font());
        m_number->setFixedWidth(fm.horizontalAdvance(tr("Etikett %1 von %2").arg(m_total).arg(m_total)) + 22);
    }
    m_prev->setEnabled(cur > 0);
    m_next->setEnabled(cur < m_total - 1);
    m_all->setChecked(s.scope == 0);
    m_only->setChecked(s.scope != 0);
    m_reset->setEnabled(s.deviates);
    {
        const QSignalBlocker block(m_count);
        m_count->setValue(s.count);
    }
    m_namesAction->setEnabled(s.hasFields || s.fieldsAsNames);
    m_namesAction->setChecked(s.fieldsAsNames);
    m_hint->setVisible(!s.hint.isEmpty());
    m_hint->setText(s.hint.toHtmlEscaped() + (s.alsoThere ? QStringLiteral(" · <a href=\"also\">%1</a>").arg(tr("Auch dort ändern")) : QString()));
    m_busy = false;
}

} // namespace vek
