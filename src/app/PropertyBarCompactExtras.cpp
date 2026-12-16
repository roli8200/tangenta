// Kontextleiste von «Einfach», weitere Knöpfe (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil A):
// Text (Unterstrichen, Durchgestrichen, Gross/Klein, Liste, Abstände), Linien (Strichart, Linienenden), Spiegeln,
// «Position» (Ebene, An Seite ausrichten) und «Format übertragen». Die Grundknöpfe stehen in PropertyBarCompact.cpp.
#include "PropertyBar.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "Language.h"
#include "Outline.h"
#include "SimpleContext.h"
#include "TextTool.h"
#include "Theme.h"

#include <QActionGroup>
#include <QGridLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMenu>
#include <QSignalBlocker>
#include <QSlider>
#include <QStatusBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidgetAction>

#include <cmath>

namespace vek {

namespace {

// Kopfzeile in einem Aufklapper («Ebene», «An Seite ausrichten»)
QLabel* popupHeading(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    QFont f = label->font();
    f.setBold(true);
    label->setFont(f);
    return label;
}

// Knopf mit Symbol und Text in einem Aufklapper
QToolButton* popupButton(const QString& id, const QString& iconName, const QString& text, QWidget* parent)
{
    auto* b = new QToolButton(parent);
    b->setObjectName(id);
    b->setIcon(icon(iconName));
    b->setIconSize(QSize(20, 20));
    b->setText(text);
    b->setToolTip(text);
    b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    b->setAutoRaise(true);
    b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    b->setMinimumHeight(30);
    return b;
}

} // namespace

// --- Text ---------------------------------------------------------------------------------------------------------

CharFormat PropertyBar::compactTextFormat() const
{
    // Beim Schreiben die Markierung, sonst der ausgewählte Text bzw. die Vorgabe für neuen Text
    const TextTool& tool = m_canvas.textTool();
    if (tool.editing())
        return tool.currentFormat();
    const QList<const TextObject*> texts = m_editor.selectedTexts();
    if (!texts.isEmpty())
        return texts.first()->paragraphs().first().runs.first().format;
    return m_editor.textDefaults(TextObject::Kind::Artistic);
}

TextParagraph PropertyBar::compactParagraph() const
{
    const TextTool& tool = m_canvas.textTool();
    if (tool.editing())
        return tool.currentParagraph();
    const QList<const TextObject*> texts = m_editor.selectedTexts();
    return texts.isEmpty() ? TextParagraph{} : texts.first()->paragraphs().first();
}

void PropertyBar::applyCompactText(const std::function<void(CharFormat&)>& fn, const QString& label)
{
    TextTool& tool = m_canvas.textTool();
    if (tool.editing()) {
        tool.applyFormat(fn);
        m_canvas.setFocus();
    } else if (!m_editor.selectedTexts().isEmpty()) {
        m_editor.applyTextFormat(fn, label);
    } else {
        fn(m_editor.shapeDefaults().artisticText);
        fn(m_editor.shapeDefaults().paragraphText);
    }
    refresh();
}

void PropertyBar::applyCompactParagraph(const std::function<void(TextParagraph&)>& fn, const QString& label)
{
    TextTool& tool = m_canvas.textTool();
    if (tool.editing()) {
        tool.applyParagraphFormat(fn);
        m_canvas.setFocus();
    } else {
        m_editor.applyParagraphFormat(fn, label);
    }
    refresh();
}

void PropertyBar::buildCompactTextExtras()
{
    // Unterstrichen, Durchgestrichen
    QToolButton* underline = addCompactButton(QStringLiteral("text-underline"), QString(), tr("Unterstrichen (Strg+U)"), {});
    QToolButton* strike = addCompactButton(QStringLiteral("text-strikeout"), QString(), tr("Durchgestrichen"), {});
    underline->setObjectName(QStringLiteral("compactUnderline"));
    strike->setObjectName(QStringLiteral("compactStrikeout"));
    underline->setCheckable(true);
    strike->setCheckable(true);
    connect(underline, &QToolButton::clicked, this,
            [this](bool on) { applyCompactText([on](CharFormat& f) { f.underline = on; }, tr("Unterstrichen")); });
    connect(strike, &QToolButton::clicked, this,
            [this](bool on) { applyCompactText([on](CharFormat& f) { f.strikeout = on; }, tr("Durchgestrichen")); });

    // Gross/Klein: Darstellung, der Text selbst bleibt, wie er geschrieben ist
    QToolButton* caps = addCompactButton(QStringLiteral("text-case"), QString(), tr("Gross- und Kleinschreibung"), {});
    caps->setObjectName(QStringLiteral("compactCase"));
    caps->setPopupMode(QToolButton::InstantPopup);
    caps->setCheckable(true);
    auto* capsMenu = new QMenu(caps);
    auto* capsGroup = new QActionGroup(capsMenu);
    using Caps = CharFormat::Caps;
    for (auto [how, text] : {std::pair{Caps::Normal, tr("Wie geschrieben")}, std::pair{Caps::Upper, tr("GROSSBUCHSTABEN")},
                             std::pair{Caps::Lower, tr("kleinbuchstaben")}, std::pair{Caps::SmallCaps, tr("Kapitälchen")}}) {
        QAction* a = capsMenu->addAction(text);
        a->setCheckable(true);
        a->setData(int(how));
        capsGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, how] { applyCompactText([how](CharFormat& f) { f.caps = how; }, tr("Gross- und Kleinschreibung")); });
    }
    caps->setMenu(capsMenu);

    // Liste: keine, Aufzählung, Nummerierung
    QToolButton* list = addCompactButton(QStringLiteral("text-bullets"), QString(), tr("Liste"), {});
    list->setObjectName(QStringLiteral("compactList"));
    list->setPopupMode(QToolButton::InstantPopup);
    list->setCheckable(true);
    auto* listMenu = new QMenu(list);
    auto* listGroup = new QActionGroup(listMenu);
    const QStringList listTexts{tr("Keine Liste"), tr("Aufzählung"), tr("Nummerierung")};
    const QStringList listIcons{QString(), QStringLiteral("text-bullets"), QStringLiteral("text-numbering")};
    for (int i = 0; i < 3; ++i) {
        QAction* a = listIcons[i].isEmpty() ? listMenu->addAction(listTexts[i]) : listMenu->addAction(icon(listIcons[i]), listTexts[i]);
        a->setCheckable(true);
        a->setData(i);
        listGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, i] {
            applyCompactParagraph([i](TextParagraph& p) {
                p.bullet = i == 1;
                p.numbered = i == 2;
            }, tr("Liste"));
        });
    }
    list->setMenu(listMenu);

    // Abstände: Zeichenabstand und Zeilenabstand, je ein Regler (beim Ziehen sichtbar, ein Rückgängig-Schritt)
    QToolButton* spacing = addCompactButton(QStringLiteral("text-spacing"), QString(), tr("Abstände"), {});
    spacing->setObjectName(QStringLiteral("compactSpacing"));
    spacing->setPopupMode(QToolButton::InstantPopup);
    auto* spacingMenu = new QMenu(spacing);
    auto* panel = new QWidget(spacingMenu);
    auto* grid = new QGridLayout(panel);
    grid->setContentsMargins(12, 10, 12, 10);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(8);
    struct Row {
        QSlider* slider;
        QLabel* value;
    };
    auto addRow = [&](int row, const QString& name, const QString& id, int from, int to, int step) {
        auto* label = new QLabel(name, panel);
        auto* slider = new QSlider(Qt::Horizontal, panel);
        slider->setObjectName(id);
        slider->setRange(from, to);
        slider->setSingleStep(step);
        slider->setPageStep(step * 5);
        slider->setMinimumWidth(180);
        slider->setAccessibleName(name);
        auto* value = new QLabel(panel);
        value->setMinimumWidth(value->fontMetrics().horizontalAdvance(QStringLiteral("−1000 %")) + 4);
        value->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        grid->addWidget(label, row, 0);
        grid->addWidget(slider, row, 1);
        grid->addWidget(value, row, 2);
        return Row{slider, value};
    };
    const Row letters = addRow(0, tr("Zeichenabstand"), QStringLiteral("compactLetterSpacing"), -200, 800, 10);
    const Row lines = addRow(1, tr("Zeilenabstand"), QStringLiteral("compactLineSpacing"), 50, 300, 5);
    auto* hint = new QLabel(tr("Zeichenabstand in Tausendstel der Schriftgrösse, Zeilenabstand in Prozent"), panel);
    hint->setWordWrap(true);
    hint->setForegroundRole(QPalette::PlaceholderText);
    QFont small = hint->font();
    small.setPointSizeF(small.pointSizeF() * 0.9);
    hint->setFont(small);
    grid->addWidget(hint, 2, 0, 1, 3);
    auto* spacingAction = new QWidgetAction(spacingMenu);
    spacingAction->setDefaultWidget(panel);
    spacingMenu->addAction(spacingAction);
    spacing->setMenu(spacingMenu);
    auto showLetters = [value = letters.value](int v) { value->setText(uiLocale().toString(v)); };
    auto showLines = [value = lines.value](int v) { value->setText(QStringLiteral("%1 %").arg(v)); };
    connect(spacingMenu, &QMenu::aboutToShow, this, [this, letters, lines, showLetters, showLines] {
        const QSignalBlocker a(letters.slider);
        const QSignalBlocker b(lines.slider);
        letters.slider->setValue(int(std::lround(compactTextFormat().tracking)));
        lines.slider->setValue(int(std::lround(compactParagraph().lineSpacing)));
        showLetters(letters.slider->value());
        showLines(lines.slider->value());
    });
    // Ziehen: laufend anwenden und beim Loslassen zu einem Rückgängig-Schritt zusammenfassen
    auto wire = [this](QSlider* slider, std::function<void(int)> show, std::function<void(int)> set, const QString& label) {
        auto mark = std::make_shared<std::size_t>(0);
        connect(slider, &QSlider::sliderPressed, this, [this, mark] { *mark = m_editor.document().undoMark(); });
        connect(slider, &QSlider::valueChanged, this, [show, set](int v) {
            show(v);
            set(v);
        });
        connect(slider, &QSlider::sliderReleased, this, [this, mark, label] {
            if (!m_canvas.textTool().editing())
                m_editor.document().mergeUndo(*mark, label);
        });
    };
    wire(letters.slider, showLetters, [this](int v) { applyCompactText([v](CharFormat& f) { f.tracking = v; }, tr("Zeichenabstand")); },
         tr("Zeichenabstand"));
    wire(lines.slider, showLines, [this](int v) { applyCompactParagraph([v](TextParagraph& p) { p.lineSpacing = v; }, tr("Zeilenabstand")); },
         tr("Zeilenabstand"));

    m_refreshers.append([=, this] {
        const CharFormat f = compactTextFormat();
        underline->setChecked(f.underline);
        strike->setChecked(f.strikeout);
        caps->setChecked(f.caps != CharFormat::Caps::Normal);
        for (QAction* a : capsGroup->actions())
            a->setChecked(a->data().toInt() == int(f.caps));
        const TextTool& tool = m_canvas.textTool();
        const bool hasText = tool.editing() || !m_editor.selectedTexts().isEmpty();
        const TextParagraph p = compactParagraph();
        const int kind = p.bullet ? 1 : p.numbered ? 2 : 0;
        list->setEnabled(hasText);
        spacing->setEnabled(hasText);
        list->setChecked(kind != 0);
        list->setIcon(icon(kind == 2 ? QStringLiteral("text-numbering") : QStringLiteral("text-bullets")));
        for (QAction* a : listGroup->actions())
            a->setChecked(a->data().toInt() == kind);
    });
}

// --- Linien ------------------------------------------------------------------------------------------------------

void PropertyBar::buildCompactLineStyle()
{
    // Strichart: durchgehend, gestrichelt, gepunktet … (die ersten Linienstile der vollen Leiste)
    QToolButton* dash = addCompactButton(QStringLiteral("line-dash"), QString(), tr("Strichart"), {});
    dash->setObjectName(QStringLiteral("compactDash"));
    dash->setPopupMode(QToolButton::InstantPopup);
    auto* dashMenu = new QMenu(dash);
    auto* dashPanel = new QWidget(dashMenu);
    auto* dashColumn = new QVBoxLayout(dashPanel);
    dashColumn->setContentsMargins(6, 6, 6, 6);
    dashColumn->setSpacing(2);
    QList<QToolButton*> dashButtons;
    for (int i = 0; i < std::min(outline::dashCount(), 10); ++i) {
        auto* b = new QToolButton(dashPanel);
        b->setObjectName(QStringLiteral("compactDash%1").arg(i));
        b->setIcon(dashIcon(i, QSize(110, 14)));
        b->setIconSize(QSize(110, 14));
        b->setCheckable(true);
        b->setAutoRaise(true);
        b->setToolTip(i == 0 ? tr("Durchgehend") : tr("Linienstil %1").arg(i));
        b->setAccessibleName(b->toolTip());
        b->setProperty("dash", i);
        b->setMinimumHeight(24);
        dashColumn->addWidget(b);
        dashButtons << b;
        connect(b, &QToolButton::clicked, this, [this, i, dashMenu] {
            m_editor.setSelectionOutlineShape(i, std::nullopt, std::nullopt);
            dashMenu->close();
        });
    }
    auto* dashAction = new QWidgetAction(dashMenu);
    dashAction->setDefaultWidget(dashPanel);
    dashMenu->addAction(dashAction);
    dash->setMenu(dashMenu);

    // Linienenden: keine, Pfeil am Ende, am Anfang, an beiden Enden
    QToolButton* ends = addCompactButton(QStringLiteral("line-ends"), QString(), tr("Linienenden"), {});
    ends->setObjectName(QStringLiteral("compactLineEnds"));
    ends->setPopupMode(QToolButton::InstantPopup);
    auto* endsMenu = new QMenu(ends);
    auto* endsGroup = new QActionGroup(endsMenu);
    struct End {
        QString text;
        int start;
        int end;
    };
    const QList<End> choices{{tr("Ohne Pfeil"), 0, 0}, {tr("Pfeil am Ende"), 0, 2}, {tr("Pfeil am Anfang"), 2, 0}, {tr("Pfeile an beiden Enden"), 2, 2}};
    for (int i = 0; i < choices.size(); ++i) {
        const End e = choices[i];
        QAction* a = endsMenu->addAction(e.text);
        a->setCheckable(true);
        a->setData(i);
        endsGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, e] { m_editor.setSelectionOutlineShape(std::nullopt, e.start, e.end); });
    }
    ends->setMenu(endsMenu);
    m_refreshers.append([this, dashButtons, endsGroup, choices] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        if (objects.isEmpty())
            return;
        const Style s = objects.first()->style();
        for (QToolButton* b : dashButtons)
            b->setChecked(b->property("dash").toInt() == s.dash);
        for (QAction* a : endsGroup->actions()) {
            const End& e = choices[a->data().toInt()];
            a->setChecked((e.start != 0) == (s.startArrow != 0) && (e.end != 0) == (s.endArrow != 0));
        }
    });
}

// --- Für alle Objekte ----------------------------------------------------------------------------------------------

void PropertyBar::buildCompactFlip()
{
    QToolButton* flip = addCompactButton(QStringLiteral("mirror-h"), tr("Spiegeln"), tr("Waagrecht oder senkrecht spiegeln"), {});
    flip->setObjectName(QStringLiteral("compactFlip"));
    flip->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(flip);
    QAction* h = menu->addAction(icon(QStringLiteral("mirror-h")), tr("Waagrecht spiegeln"), this, [this] { m_editor.mirrorSelection(Qt::Horizontal); });
    QAction* v = menu->addAction(icon(QStringLiteral("mirror-v")), tr("Senkrecht spiegeln"), this, [this] { m_editor.mirrorSelection(Qt::Vertical); });
    h->setObjectName(QStringLiteral("compactFlipH"));
    v->setObjectName(QStringLiteral("compactFlipV"));
    flip->setMenu(menu);
    m_refreshers.append([this, flip] { flip->setEnabled(m_editor.selectionHasUnlocked()); });
}

void PropertyBar::buildCompactPosition()
{
    // «Position»: Ebene (vorne/hinten) und «An Seite ausrichten»; der Aufklapper bleibt offen, bis man daneben klickt
    QToolButton* position = addCompactButton(QStringLiteral("position"), tr("Position"), tr("Ebene und an der Seite ausrichten"), {});
    position->setObjectName(QStringLiteral("compactPosition"));
    position->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(position);
    menu->setObjectName(QStringLiteral("compactPositionMenu"));
    auto* panel = new QWidget(menu);
    panel->setObjectName(QStringLiteral("compactPositionPanel"));
    auto* column = new QVBoxLayout(panel);
    column->setContentsMargins(12, 10, 12, 12);
    column->setSpacing(6);
    column->addWidget(popupHeading(tr("Ebene"), panel));
    auto* layerGrid = new QGridLayout;
    layerGrid->setSpacing(4);
    QList<std::pair<QToolButton*, Editor::Arrange>> arrange;
    const QList<simple::ArrangeStep> steps = simple::arrangeSteps();
    for (int i = 0; i < steps.size(); ++i) {
        const simple::ArrangeStep& s = steps[i];
        QToolButton* b = popupButton(s.id, s.iconName, s.text, panel);
        layerGrid->addWidget(b, i / 2, i % 2);
        arrange << std::pair{b, s.how};
        connect(b, &QToolButton::clicked, this, [this, how = s.how] {
            m_editor.arrangeSelection(how);
            refresh();
        });
    }
    column->addLayout(layerGrid);
    column->addSpacing(4);
    column->addWidget(popupHeading(tr("An Seite ausrichten"), panel));
    auto* alignGrid = new QGridLayout;
    alignGrid->setSpacing(4);
    const QList<simple::PageAlignment> alignments = simple::pageAlignments();
    for (int i = 0; i < alignments.size(); ++i) {
        const simple::PageAlignment& a = alignments[i];
        QToolButton* b = popupButton(a.id, a.iconName, a.text, panel);
        alignGrid->addWidget(b, i / 3, i % 3);
        connect(b, &QToolButton::clicked, this, [this, h = a.h, v = a.v] { m_editor.alignSelectionToPage(h, v); });
    }
    column->addLayout(alignGrid);
    auto* action = new QWidgetAction(menu);
    action->setDefaultWidget(panel);
    menu->addAction(action);
    position->setMenu(menu);
    auto sync = [this, arrange, panel] {
        const bool movable = m_editor.selectionHasUnlocked();
        for (const auto& [b, how] : arrange)
            b->setEnabled(m_editor.canArrange(how));
        for (QToolButton* b : panel->findChildren<QToolButton*>())
            if (b->objectName().startsWith(QLatin1String("simpleAlign")))
                b->setEnabled(movable);
    };
    connect(menu, &QMenu::aboutToShow, this, sync);
    m_refreshers.append([this, position, sync] {
        position->setEnabled(!m_editor.selection().isEmpty());
        sync();
    });
}

void PropertyBar::buildCompactFormatPainter()
{
    QToolButton* painter = addCompactButton(QStringLiteral("format-painter"), QString(),
                                            tr("Format übertragen: danach auf das Objekt klicken, das dieses Format bekommen soll"), {});
    painter->setObjectName(QStringLiteral("compactFormatPainter"));
    connect(painter, &QToolButton::clicked, this, [this] {
        simple::startFormatTransfer(m_canvas, [this](const QString& text) { showCompactMessage(text); });
    });
    m_refreshers.append([this, painter] { painter->setEnabled(m_editor.selection().size() == 1); });
}

void PropertyBar::showCompactMessage(const QString& text)
{
    for (QWidget* w = parentWidget(); w; w = w->parentWidget())
        if (auto* main = qobject_cast<QMainWindow*>(w)) {
            main->statusBar()->showMessage(text, 10000);
            return;
        }
}

} // namespace vek
