#include "LabelStrip.h"

#include "LabelUi.h"
#include "Theme.h"

#include <QAction>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStyle>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <functional>

namespace vek {

namespace {
constexpr int kHeight = 26; // Höhe aller Bedienelemente der Leiste
}

LabelStrip::LabelStrip(QWidget* parent) : QFrame(parent)
{
    setObjectName(QStringLiteral("labelStrip"));
    setProperty("labelStrip", true); // Stilregeln über die Eigenschaft: der Objektname wechselt je Einbauort (labelStripTop, labelStripDock)
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto* top = new QVBoxLayout(this);
    top->setContentsMargins(6, 3, 6, 3);
    top->setSpacing(4);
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

    // Gruppe Navigation: ◀ «Etikett n von m» ▶ und «+ Neues Etikett»
    m_rowA = new QWidget(this);
    m_navLayout = new QHBoxLayout(m_rowA);
    m_navLayout->setContentsMargins(0, 0, 0, 0);
    m_navLayout->setSpacing(4);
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
    m_navLayout->addWidget(m_prev);
    m_navLayout->addWidget(m_number);
    m_navLayout->addWidget(m_next);
    m_navLayout->addSpacing(4);
    m_navLayout->addStretch(0);
    m_navLayout->addWidget(m_new);

    // Gruppe Umfang: «Alle | Nur dieses»
    m_rowB = new QWidget(this);
    auto* b = new QHBoxLayout(m_rowB);
    b->setContentsMargins(0, 0, 0, 0);
    b->setSpacing(0);
    m_all = new QPushButton(this);
    m_all->setObjectName(QStringLiteral("labelStripAll"));
    m_all->setToolTip(tr("Änderungen gelten für alle Etiketten"));
    m_only = new QPushButton(this);
    m_only->setObjectName(QStringLiteral("labelStripOnly"));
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
    b->addWidget(m_all, 1);
    b->addWidget(m_only, 1);

    // Gruppe Anzahl und «Wie die anderen»
    m_reset = new QPushButton(tr("Wie die anderen"), this);
    m_reset->setObjectName(QStringLiteral("labelStripReset"));
    m_reset->setToolTip(tr("Dieses Etikett wieder wie die anderen machen: seine eigenen Werte entfallen"));
    m_reset->setFocusPolicy(Qt::NoFocus);
    m_reset->setFlat(true);
    m_reset->setCursor(Qt::PointingHandCursor);
    m_rowC = new QWidget(this);
    auto* c = new QHBoxLayout(m_rowC);
    c->setContentsMargins(0, 0, 0, 0);
    c->setSpacing(4);
    m_countLabel = new QLabel(tr("Anzahl"), this);
    m_count = new QSpinBox(this);
    m_count->setObjectName(QStringLiteral("labelStripCount"));
    m_count->setRange(0, 9999);
    m_count->setSpecialValueText(tr("ganzer Bogen"));
    m_count->setToolTip(tr("Wie oft dieses Etikett gedruckt wird"));
    m_count->setKeyboardTracking(false);
    c->addWidget(m_countLabel);
    c->addWidget(m_count);

    // Gestaltung
    m_design = new QToolButton(this);
    m_design->setObjectName(QStringLiteral("labelStripDesign"));
    m_design->setPopupMode(QToolButton::InstantPopup);
    m_design->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_design->setFocusPolicy(Qt::NoFocus);
    m_design->setCursor(Qt::PointingHandCursor);
    m_design->setToolTip(tr("Mehrere Gestaltungen auf einem Bogen: wählen, neu anlegen, umbenennen, löschen"));
    m_design->setAccessibleName(tr("Gestaltung"));
    m_designMenu = new QMenu(m_design);
    m_designMenu->setObjectName(QStringLiteral("labelStripDesignMenu"));
    m_design->setMenu(m_designMenu);
    m_designCopy = new QAction(tr("+ Neue Gestaltung (Kopie der aktuellen)"), this);
    m_designCopy->setObjectName(QStringLiteral("labelStripDesignCopy"));
    m_designEmpty = new QAction(tr("+ Neue Gestaltung (leer)"), this);
    m_designEmpty->setObjectName(QStringLiteral("labelStripDesignEmpty"));
    m_designRename = new QAction(tr("Gestaltung umbenennen …"), this);
    m_designRename->setObjectName(QStringLiteral("labelStripDesignRename"));
    m_designDelete = new QMenu(tr("Gestaltung löschen"), m_designMenu);
    m_designDelete->setObjectName(QStringLiteral("labelStripDesignDelete"));
    m_rowD = m_design;

    // «Feld einfügen ▾» (nur im Andockfenster; in «Einfach» steht der Befehl in der oberen Leiste)
    m_field = new QToolButton(this);
    m_field->setObjectName(QStringLiteral("labelStripField"));
    m_field->setText(tr("Feld einfügen ▾"));
    m_field->setToolTip(tr("Ein Feld der Liste ins Etikett setzen, z. B. {Vorname}"));
    m_field->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_field->setPopupMode(QToolButton::InstantPopup);
    m_field->setFocusPolicy(Qt::NoFocus);
    m_field->setCursor(Qt::PointingHandCursor);
    m_fieldMenu = new QMenu(m_field);
    m_fieldMenu->setObjectName(QStringLiteral("labelStripFieldMenu"));
    m_field->setMenu(m_fieldMenu);

    // «Daten | Platzhalter»: das Etikett mit den Werten der Zeile oder mit den Feldern als {Name}
    m_data = new QPushButton(tr("Daten"), this);
    m_data->setObjectName(QStringLiteral("labelStripData"));
    m_data->setToolTip(tr("Das Etikett zeigt die Werte der Liste"));
    m_names = new QPushButton(tr("Platzhalter"), this);
    m_names->setObjectName(QStringLiteral("labelStripNames"));
    m_names->setToolTip(tr("Das Etikett zeigt die Felder als {Name}, z. B. {Vorname}: so baut man die Vorlage um und tippt neue Felder"));
    m_viewRow = new QWidget(this);
    auto* d = new QHBoxLayout(m_viewRow);
    d->setContentsMargins(0, 0, 0, 0);
    d->setSpacing(0);
    auto* view = new QButtonGroup(this);
    view->setExclusive(true);
    for (QPushButton* t : {m_data, m_names}) {
        t->setCheckable(true);
        t->setFocusPolicy(Qt::NoFocus);
        t->setCursor(Qt::PointingHandCursor);
        t->setProperty("segment", true);
        d->addWidget(t, 1);
    }
    view->addButton(m_data, 0);
    view->addButton(m_names, 1);
    m_data->setChecked(true);
    connect(view, &QButtonGroup::idClicked, this, [this](int id) {
        if (!m_busy)
            emit fieldNamesChanged(id == 1);
    });
    connect(m_designCopy, &QAction::triggered, this, [this] { emit newDesignRequested(true); });
    connect(m_designEmpty, &QAction::triggered, this, [this] { emit newDesignRequested(false); });
    connect(m_designRename, &QAction::triggered, this, &LabelStrip::renameDesignRequested);

    m_hint = new QLabel(this);
    m_hint->setObjectName(QStringLiteral("labelStripHint"));
    m_hint->setWordWrap(true);
    m_hint->setTextFormat(Qt::RichText); // mit dem Link «Auch dort ändern»
    m_hint->setTextInteractionFlags(Qt::TextBrowserInteraction);
    connect(m_hint, &QLabel::linkActivated, this, [this](const QString& href) {
        if (href == QLatin1String("undo"))
            emit undoHintRequested();
        else
            emit alsoThereRequested();
    });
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

    // Gleiche Höhe für alle Bedienelemente der Leiste
    for (QWidget* w : std::initializer_list<QWidget*>{m_number, m_new, m_all, m_only, m_data, m_names, m_design, m_field, m_count, m_reset})
        w->setFixedHeight(kHeight);
    m_new->setProperty("lbtn", true);
    m_new->setProperty("accent", false);
    m_field->setProperty("lbtn", true);
    m_reset->setProperty("flatlink", true);
    m_reset->setProperty("lbtn", true);

    theme::bind(this, [this] {
        // «Daten | Platzhalter» und «Alle | Nur dieses»: eigenes Stylesheet je Knopf (die Auswahl über das Eltern-Stylesheet griff im Andockfenster nicht)
        const QString segment = theme::css(QStringLiteral(
            "QPushButton { padding: 0 8px; border: 1px solid @fieldBorder; background: @field; color: @text; }"
            "QPushButton:hover { background: @hover; }"
            "QPushButton:checked { background: @checked; color: @text; border-color: @blue; }"
            "QPushButton:disabled { color: @disabledText; }"));
        const QString left = segment + QStringLiteral("QPushButton { border-top-left-radius: 4px; border-bottom-left-radius: 4px; }");
        const QString right = segment + QStringLiteral("QPushButton { border-top-right-radius: 4px; border-bottom-right-radius: 4px; border-left: 0; }");
        m_data->setStyleSheet(left);
        m_names->setStyleSheet(right);
        m_all->setStyleSheet(left);
        m_only->setStyleSheet(right);
        setStyleSheet(labelui::buttonCss() + theme::css(QStringLiteral(R"(
            QFrame[labelStrip="true"] { background: transparent; }
            QFrame[labelStrip="true"][card="true"] { background: @panel; border: 1px solid @fieldBorder; border-radius: 6px; }
            QFrame[labelStrip="true"] QToolButton#labelStripDesign { padding: 0 8px; border: 1px solid @fieldBorder; border-radius: 4px; background: @field; color: @text; }
            QFrame[labelStrip="true"] QToolButton#labelStripDesign::menu-indicator { image: none; }
            QFrame[labelStrip="true"] QLabel#labelStripHint { color: @mutedText; padding: 2px 4px; }
            QFrame[labelStrip="true"] QLabel#labelStripCountLabel { color: @mutedText; }
        )")));
    });
    m_countLabel->setObjectName(QStringLiteral("labelStripCountLabel"));
    setCompact(false);
    setState({});
}

// Gruppen auf zwei Anordnungen verteilen. Schmal (Andockfenster, Karte): Zeile 1 Navigation und «+ Neues Etikett», Zeile 2 die beiden
// Umschalter gleich breit, Zeile 3 Gestaltung und Anzahl, Zeile 4 «Feld einfügen» und «Wie die anderen». Sonst eine Zeile über dem Etikett.
void LabelStrip::setCompact(bool compact)
{
    m_compact = compact;
    // alles aus den Layouts nehmen (die Gruppen gehören der Leiste und bleiben)
    std::function<void(QLayout*)> clear = [&clear](QLayout* l) {
        while (QLayoutItem* item = l->takeAt(0)) {
            if (QLayout* sub = item->layout())
                clear(sub);
            delete item;
        }
    };
    clear(m_outer);
    m_outer->setDirection(compact ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    m_outer->setSpacing(compact ? 6 : 10);
    if (compact) {
        auto* r1 = new QHBoxLayout;
        r1->setContentsMargins(0, 0, 0, 0);
        r1->addWidget(m_rowA);
        auto* r2 = new QHBoxLayout;
        r2->setContentsMargins(0, 0, 0, 0);
        r2->setSpacing(8);
        r2->addWidget(m_rowB, 1);
        r2->addWidget(m_viewRow, 1);
        auto* r3 = new QHBoxLayout;
        r3->setContentsMargins(0, 0, 0, 0);
        r3->setSpacing(8);
        r3->addWidget(m_design, 1);
        r3->addWidget(m_rowC, 0);
        auto* r4 = new QHBoxLayout;
        r4->setContentsMargins(0, 0, 0, 0);
        r4->setSpacing(8);
        r4->addWidget(m_field, 0);
        r4->addStretch(1);
        r4->addWidget(m_reset, 0);
        for (QBoxLayout* r : {r1, r2, r3, r4})
            m_outer->addLayout(r);
        m_navLayout->setStretch(4, 1);
    } else {
        m_navLayout->setStretch(4, 0);
        for (QWidget* w : {static_cast<QWidget*>(m_rowA), static_cast<QWidget*>(m_rowB), static_cast<QWidget*>(m_reset), static_cast<QWidget*>(m_rowC),
                           static_cast<QWidget*>(m_design), static_cast<QWidget*>(m_viewRow)})
            m_outer->addWidget(w);
        m_outer->addStretch(1);
    }
    m_all->setText(compact ? tr("Alle") : tr("Alle Etiketten"));
    m_only->setText(compact ? tr("Nur dieses") : tr("Nur dieses Etikett"));
    m_number->setPrefix(compact ? QString() : tr("Etikett "));
    m_field->setVisible(compact);
    setProperty("card", compact);
    style()->unpolish(this);
    style()->polish(this);
    if (auto* l = qobject_cast<QVBoxLayout*>(layout()))
        l->setContentsMargins(compact ? 8 : 6, compact ? 8 : 3, compact ? 8 : 6, compact ? 8 : 3);
    layout()->invalidate();
    setState(m_state);
}

void LabelStrip::setState(const State& s)
{
    m_state = s;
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
        m_number->setFixedWidth(fm.horizontalAdvance(m_compact ? tr("%1 von %2").arg(m_total).arg(m_total) : tr("Etikett %1 von %2").arg(m_total).arg(m_total)) + 22);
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
    m_data->setEnabled(s.hasFields || s.fieldsAsNames);
    m_names->setEnabled(s.hasFields || s.fieldsAsNames);
    m_data->setChecked(!s.fieldsAsNames);
    m_names->setChecked(s.fieldsAsNames);
    // Gestaltung: Menü neu aufbauen
    {
        const QStringList names = s.designNames.isEmpty() ? QStringList{tr("Gestaltung 1")} : s.designNames;
        const int dsg = std::clamp(s.design, 0, int(names.size()) - 1);
        const QFontMetrics fm(m_design->font());
        const QString label = tr("Gestaltung: %1 ▾").arg(fm.elidedText(names[dsg], Qt::ElideRight, 130));
        m_design->setText(label);
        m_design->setProperty("designName", names[dsg]);
        m_designMenu->clear();
        m_designDelete->clear();
        for (int i = 0; i < names.size(); ++i) {
            const int used = i < s.designLabels.size() ? s.designLabels[i] : 1;
            QAction* a = m_designMenu->addAction(tr("%1 (%2 Etiketten)").arg(names[i]).arg(used));
            a->setObjectName(QStringLiteral("labelStripDesign%1").arg(i));
            a->setCheckable(true);
            a->setChecked(i == dsg);
            connect(a, &QAction::triggered, this, [this, i] { emit designChosen(i); });
        }
        m_designMenu->addSeparator();
        m_designMenu->addAction(m_designCopy);
        m_designMenu->addAction(m_designEmpty);
        m_designMenu->addAction(m_designRename);
        for (int i = 0; i < names.size(); ++i) {
            const int used = i < s.designLabels.size() ? s.designLabels[i] : 1;
            QAction* a = m_designDelete->addAction(names[i]);
            a->setObjectName(QStringLiteral("labelStripDesignDelete%1").arg(i));
            a->setEnabled(used == 0 && names.size() > 1 && i != dsg);
            a->setToolTip(tr("Eine Gestaltung lässt sich nur löschen, wenn kein Etikett sie braucht"));
            connect(a, &QAction::triggered, this, [this, i] { emit deleteDesignRequested(i); });
        }
        m_designMenu->addMenu(m_designDelete);
    }
    // Felder der Liste für «Feld einfügen ▾»
    m_fieldMenu->clear();
    for (const QString& name : s.columns)
        m_fieldMenu->addAction(QStringLiteral("{%1}").arg(name), this, [this, name] { emit fieldRequested(name); });
    m_field->setEnabled(!s.columns.isEmpty());
    m_hint->setVisible(!s.hint.isEmpty());
    m_hint->setText(s.hint.toHtmlEscaped() + (s.alsoThere ? QStringLiteral(" · <a href=\"also\">%1</a>").arg(tr("Auch dort ändern")) : QString())
                    + (s.hintUndo ? QStringLiteral(" · <a href=\"undo\">%1</a>").arg(tr("Rückgängig")) : QString()));
    m_busy = false;
}

} // namespace vek
