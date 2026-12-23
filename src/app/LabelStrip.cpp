#include "LabelStrip.h"

#include "Icons.h"
#include "LabelUi.h"
#include "Theme.h"

#include <QAction>
#include <QApplication>
#include <QButtonGroup>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStyle>
#include <QStyleOptionButton>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <functional>

namespace vek {

using labelui::kRow;

LabelStrip::~LabelStrip()
{
    if (m_rowA && !m_rowA->parentWidget())
        delete m_rowA.data(); // nie in einen Abschnitt eingesetzt
}

LabelStrip::LabelStrip(QWidget* parent) : QFrame(parent)
{
    setObjectName(QStringLiteral("labelStrip"));
    setProperty("labelStrip", true); // Stilregeln über die Eigenschaft (der Objektname setzt das Hauptfenster)
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto* top = new QVBoxLayout(this);
    top->setContentsMargins(0, 0, 0, 0);
    top->setSpacing(labelui::kTight);
    m_outer = new QVBoxLayout;
    m_outer->setSpacing(labelui::kTight);
    top->addLayout(m_outer);

    // Die Navigation ‹ n von m › gehört in die Werkzeugzeile des Abschnitts «Liste» (über die Tabelle): das Hauptfenster setzt sie dort ein
    m_rowA = new QWidget;
    m_rowA->setObjectName(QStringLiteral("labelStripNavigation"));
    m_navLayout = new QHBoxLayout(m_rowA);
    m_navLayout->setContentsMargins(0, 0, 0, 0);
    m_navLayout->setSpacing(0);
    m_prev = labelui::toolButton(m_rowA, QStringLiteral("labelStripPrevious"), QStringLiteral("chevron-left"), tr("Voriges Etikett"),
                                 tr("Voriges Etikett (Bild↑)"));
    m_next = labelui::toolButton(m_rowA, QStringLiteral("labelStripNext"), QStringLiteral("chevron-right"), tr("Nächstes Etikett"),
                                 tr("Nächstes Etikett (Bild↓)"));
    m_number = new QSpinBox(m_rowA);
    m_number->setObjectName(QStringLiteral("labelStripNumber"));
    m_number->setMinimum(1);
    m_number->setToolTip(tr("Nummer des Etiketts eingeben, um dorthin zu springen"));
    m_number->setAccessibleName(tr("Etikettnummer"));
    m_number->setKeyboardTracking(false);
    m_number->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_number->setAlignment(Qt::AlignCenter);
    m_number->setFixedHeight(kRow);
    m_navLayout->addWidget(m_prev);
    m_navLayout->addWidget(m_number);
    m_navLayout->addWidget(m_next);
    theme::bind(m_rowA, [this] {
        // Das Nummernfeld liegt ruhig in der Zeile: Rahmen erst unter der Maus und beim Tippen
        m_rowA->setStyleSheet(labelui::css() + theme::css(QStringLiteral(R"(
            QSpinBox#labelStripNumber { border: 1px solid transparent; border-radius: 3px; background: transparent; color: @text; padding: 0; }
            QSpinBox#labelStripNumber::up-button, QSpinBox#labelStripNumber::down-button { width: 0; border: 0; }
            QSpinBox#labelStripNumber:hover { border-color: @fieldBorder; background: @field; }
            QSpinBox#labelStripNumber:focus { border-color: @accent; background: @field; }
        )")));
    });

    // Anzeige «Daten | Platzhalter»: das Etikett mit den Werten der Zeile oder mit den Feldern als {Name}
    auto option = [this](const QString& name, const QString& text, const QString& tip) {
        auto* b = new QRadioButton(text, this);
        b->setObjectName(name);
        b->setToolTip(tip);
        b->setFocusPolicy(Qt::NoFocus);
        b->setFixedHeight(kRow);
        return b;
    };
    m_data = option(QStringLiteral("labelStripData"), tr("Daten"), tr("Das Etikett zeigt die Werte der Liste"));
    m_names = option(QStringLiteral("labelStripNames"), tr("Platzhalter"),
                     tr("Das Etikett zeigt die Felder als {Name}, z. B. {Vorname}: so baut man die Vorlage um und tippt neue Felder"));
    auto* view = new QButtonGroup(this);
    view->setExclusive(true);
    view->addButton(m_data, 0);
    view->addButton(m_names, 1);
    m_data->setChecked(true);
    connect(view, &QButtonGroup::idClicked, this, [this](int id) {
        if (!m_busy)
            emit fieldNamesChanged(id == 1);
    });

    // Gilt für «Alle | Nur dieses»
    m_all = option(QStringLiteral("labelStripAll"), tr("Alle"), tr("Änderungen gelten für alle Etiketten"));
    m_only = option(QStringLiteral("labelStripOnly"), tr("Nur dieses"), tr("Änderungen gelten nur für dieses Etikett"));
    auto* group = new QButtonGroup(this);
    group->setExclusive(true);
    group->addButton(m_all, 0);
    group->addButton(m_only, 1);
    m_all->setChecked(true);

    // «Wie die anderen»
    m_reset = labelui::toolButton(this, QStringLiteral("labelStripReset"), QStringLiteral("label-reset"), tr("Wie die anderen"),
                                  tr("Dieses Etikett wieder wie die anderen machen: seine eigenen Werte entfallen"), true);

    // Gestaltung: Auswahl wie ein Kombinationsfeld (Menü mit Einträgen, Neu, Umbenennen, Löschen)
    m_design = new LabelComboButton(this);
    m_design->setObjectName(QStringLiteral("labelStripDesign"));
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

    // «Feld einfügen» (Menü mit den Feldern der Liste)
    m_field = labelui::toolButton(this, QStringLiteral("labelStripField"), QStringLiteral("label-field-insert"), tr("Feld einfügen"),
                                  tr("Ein Feld der Liste ins Etikett setzen, z. B. {Vorname}"), true);
    m_field->setPopupMode(QToolButton::InstantPopup);
    m_fieldMenu = new QMenu(m_field);
    m_fieldMenu->setObjectName(QStringLiteral("labelStripFieldMenu"));
    m_field->setMenu(m_fieldMenu);
    connect(m_designCopy, &QAction::triggered, this, [this] { emit newDesignRequested(true); });
    connect(m_designEmpty, &QAction::triggered, this, [this] { emit newDesignRequested(false); });
    connect(m_designRename, &QAction::triggered, this, &LabelStrip::renameDesignRequested);

    // Bezeichnungen der Eigenschaftszeilen
    m_viewLabel = labelui::propertyLabel(tr("Anzeige"), this);
    m_scopeLabel = labelui::propertyLabel(tr("Gilt für"), this);
    m_designLabel = labelui::propertyLabel(tr("Gestaltung"), this);
    m_separator = labelui::separator(this);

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
    connect(group, &QButtonGroup::idClicked, this, [this](int id) {
        if (!m_busy)
            emit scopeChanged(id);
    });
    connect(m_reset, &QToolButton::clicked, this, &LabelStrip::resetRequested);

    theme::bind(this, [this] {
        setStyleSheet(labelui::css() + theme::css(QStringLiteral(R"(
            QFrame[labelStrip="true"] { background: transparent; }
            QFrame[labelStrip="true"] QLabel#labelStripHint { color: @mutedText; padding: 2px 0; }
        )")));
        // Im dunklen Schema zeichnet der Grundstil den Kreis der Optionsfelder aus der Fensterfarbe (dunkler) und fast unsichtbar: dort
        // eine hellere Fensterfarbe als Grundlage für den Rand und die Feldfarbe als Füllung (hell bleibt der Systemstil unverändert)
        for (QRadioButton* b : {m_data, m_names, m_all, m_only}) {
            QPalette pal = QApplication::palette(b);
            if (theme::isDark()) {
                pal.setColor(QPalette::Window, QColor(0x9a, 0xa3, 0xb2));
                pal.setColor(QPalette::Base, theme::color(theme::Ui::Field));
            }
            b->setPalette(pal);
        }
        alignOptions(); // der Stil wechselt mit dem Farbschema
    });
    arrange();
    setState({});
}

// Oben die Werkzeugzeile «Feld einfügen» | «Wie die anderen», darunter die Eigenschaftszeilen Anzeige ◉ Daten ○ Platzhalter, Gilt für
// ◉ Alle ○ Nur dieses und Gestaltung [ … ]: die ersten Optionsfelder beginnen auf der Linie der Auswahl «Gestaltung», die zweiten stehen
// untereinander
void LabelStrip::arrange()
{
    auto* tools = new QHBoxLayout;
    tools->setContentsMargins(0, 0, 0, 0);
    tools->setSpacing(2);
    tools->addWidget(m_field);
    tools->addSpacing(labelui::kTight - 2);
    tools->addWidget(m_separator, 0, Qt::AlignVCenter);
    tools->addSpacing(labelui::kTight - 2);
    tools->addWidget(m_reset);
    tools->addStretch(1);
    m_outer->addLayout(tools);
    auto row = [this](QWidget* label, QWidget* a, QWidget* b) {
        auto* r = new QHBoxLayout;
        r->setContentsMargins(0, 0, 0, 0);
        r->setSpacing(0);
        r->addWidget(label);
        r->addWidget(a);
        if (b) {
            r->addWidget(b);
            r->addStretch(1);
        }
        m_outer->addLayout(r);
    };
    row(m_viewLabel, m_data, m_names);
    row(m_scopeLabel, m_all, m_only);
    row(m_designLabel, m_design, nullptr);
    m_design->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    alignOptions();
}

void LabelStrip::alignOptions()
{
    for (QRadioButton* b : {m_data, m_all}) {
        b->setMinimumWidth(0);
        b->setMaximumWidth(QWIDGETSIZE_MAX);
    }
    QStyleOptionButton opt;
    opt.initFrom(m_data);
    opt.text = m_data->text();
    const int inset = std::clamp(m_data->style()->subElementRect(QStyle::SE_RadioButtonIndicator, &opt, m_data).left(), 0, 8);
    m_viewLabel->setFixedWidth(labelui::propertyColumn() - inset);
    m_scopeLabel->setFixedWidth(labelui::propertyColumn() - inset);
    // die zweiten Optionsfelder stehen untereinander
    const int first = std::max(m_data->sizeHint().width(), m_all->sizeHint().width()) + 2 * labelui::kGap;
    m_data->setFixedWidth(first);
    m_all->setFixedWidth(first);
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
        // Breite nach der längsten Anzeige, damit die Zeile beim Blättern nicht springt
        const QFontMetrics fm(m_number->font());
        m_number->setFixedWidth(fm.horizontalAdvance(tr("%1 von %2").arg(m_total).arg(m_total)) + 20);
    }
    m_prev->setEnabled(cur > 0);
    m_next->setEnabled(cur < m_total - 1);
    m_all->setChecked(s.scope == 0);
    m_only->setChecked(s.scope != 0);
    m_reset->setEnabled(s.deviates);
    m_data->setEnabled(s.hasFields || s.fieldsAsNames);
    m_names->setEnabled(s.hasFields || s.fieldsAsNames);
    m_data->setChecked(!s.fieldsAsNames);
    m_names->setChecked(s.fieldsAsNames);
    // Gestaltung: Menü neu aufbauen
    {
        const QStringList names = s.designNames.isEmpty() ? QStringList{tr("Gestaltung 1")} : s.designNames;
        const int dsg = std::clamp(s.design, 0, int(names.size()) - 1);
        m_design->setText(names[dsg]);
        m_design->setToolTip(tr("Gestaltung «%1»: wählen, neu anlegen, umbenennen, löschen").arg(names[dsg]));
        m_design->setProperty("designName", names[dsg]);
        m_design->updateGeometry();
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
    // Felder der Liste für «Feld einfügen»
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
