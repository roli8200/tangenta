#include "SimpleTopBar.h"

#include "Editor.h"
#include "Icons.h"
#include "Labels.h"
#include "Options.h"
#include "PageFormats.h"
#include "Theme.h"

#include <QAction>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QSignalBlocker>
#include <QToolButton>

namespace vek {

SimpleTopBar::SimpleTopBar(Editor& editor, QAction* undo, QAction* redo, QWidget* parent)
    : QToolBar(tr("Obere Leiste (Einfach)"), parent), m_editor(editor)
{
    setObjectName(QStringLiteral("simpleTopBar"));
    setMovable(false);
    setFloatable(false);
    setContextMenuPolicy(Qt::PreventContextMenu);
    setIconSize(QSize(20, 20));
    // Grosse Klickflächen (Farben aus dem Schema)
    static const QString kSheet = QStringLiteral(R"(
        QToolBar#simpleTopBar { padding: 3px 8px; spacing: 4px; }
        QToolBar#simpleTopBar QToolButton { padding: 4px 8px; min-height: 26px; }
        QToolBar#simpleTopBar QLabel#simpleDocName { color: @text; font-weight: 600; padding-left: 4px; }
        QToolBar#simpleTopBar QLabel#simpleDocFormat { color: @mutedText; padding: 0px 6px; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });

    // Alles in einer Zeile (ein Widget): bei schmalem Fenster werden Name und Format gekürzt, «Suchen» bleibt
    // sichtbar (eine Leiste schöbe die hinteren Knöpfe sonst in ihr Erweiterungsmenü)
    auto* row = new QWidget(this);
    row->setObjectName(QStringLiteral("simpleTopRow"));
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    auto textButton = [row, layout](const QString& iconName, const QString& text, const QString& tip, const QString& name) {
        auto* b = new QToolButton(row);
        b->setObjectName(name);
        b->setIcon(icon(iconName));
        b->setIconSize(QSize(20, 20));
        b->setText(text);
        b->setToolTip(tip);
        b->setAccessibleName(text.isEmpty() ? tip : text);
        b->setToolButtonStyle(text.isEmpty() ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextBesideIcon);
        b->setAutoRaise(true);
        b->setFocusPolicy(Qt::NoFocus);
        layout->addWidget(b);
        return b;
    };
    auto separator = [row, layout] {
        auto* line = new QFrame(row);
        line->setObjectName(QStringLiteral("barSeparator"));
        line->setFixedSize(1, 24);
        layout->addSpacing(4);
        layout->addWidget(line);
        layout->addSpacing(4);
    };
    m_start = textButton(QStringLiteral("start-page"), tr("Startseite"), tr("Startseite: neues Dokument, Vorlage oder zuletzt geöffnete Datei"),
                         QStringLiteral("simpleStartPage"));
    m_start->setCheckable(true);
    connect(m_start, &QToolButton::clicked, this, [this](bool on) { emit startPageRequested(on); });
    separator();
    // Rückgängig und Wiederholen: dieselben Befehle wie im Menü (Text und Zustand kommen von dort)
    m_undo = new QToolButton(row);
    m_undo->setObjectName(QStringLiteral("simpleUndo"));
    m_redo = new QToolButton(row);
    m_redo->setObjectName(QStringLiteral("simpleRedo"));
    for (auto [button, action] : {std::pair{m_undo, undo}, std::pair{m_redo, redo}}) {
        if (action)
            button->setDefaultAction(action);
        button->setIconSize(QSize(20, 20));
        button->setToolButtonStyle(Qt::ToolButtonIconOnly);
        button->setAutoRaise(true);
        button->setFocusPolicy(Qt::NoFocus);
        layout->addWidget(button);
    }
    separator();
    // Werkzeuge: ohne Werkzeugfach käme man in «Einfach» sonst nicht zurück zum Auswählen und nie an die Punkte einer Form
    m_pickTool = textButton(QStringLiteral("tool-pick"), QString(),
                            tr("Auswählen: markieren, verschieben, Grösse ändern, drehen und dehnen (Leertaste)"), QStringLiteral("simplePickTool"));
    m_shapeTool = textButton(QStringLiteral("tool-shape"), QString(),
                             tr("Pfad bearbeiten: Punkte und Kurven einer Form oder Linie ändern (F10)"), QStringLiteral("simpleShapeTool"));
    for (QToolButton* b : {m_pickTool, m_shapeTool}) {
        b->setCheckable(true);
        b->setEnabled(false); // bis setToolActions
    }
    m_pickTool->setAccessibleName(tr("Auswählen"));
    m_shapeTool->setAccessibleName(tr("Pfad bearbeiten"));
    separator();
    m_name = new QLabel(row);
    m_name->setObjectName(QStringLiteral("simpleDocName"));
    m_format = new QLabel(row);
    m_format->setObjectName(QStringLiteral("simpleDocFormat"));
    for (QLabel* label : {m_name, m_format}) {
        label->setMinimumWidth(1); // darf schmaler werden als der Text
        label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        layout->addWidget(label);
    }
    m_resize = textButton(QStringLiteral("page-resize"), tr("Grösse ändern …"),
                          tr("Dasselbe Dokument in einem anderen Format, der Inhalt wird eingepasst"), QStringLiteral("simpleResize"));
    connect(m_resize, &QToolButton::clicked, this, &SimpleTopBar::resizeRequested);
    m_labelSheet = textButton(QStringLiteral("page-resize"), tr("Etikettenbogen …"), tr("Anderen Bogen wählen"), QStringLiteral("simpleLabelSheet"));
    connect(m_labelSheet, &QToolButton::clicked, this, &SimpleTopBar::labelSheetRequested);
    // «Feld einfügen» in einer eigenen Gruppe: nur mit Liste da, sonst ohne jede Breite
    auto* group = new QWidget(row);
    group->setObjectName(QStringLiteral("simpleLabelGroup"));
    auto* gl = new QHBoxLayout(group);
    gl->setContentsMargins(0, 0, 0, 0);
    gl->setSpacing(4);
    auto* line = new QFrame(group);
    line->setObjectName(QStringLiteral("barSeparator"));
    line->setFixedSize(1, 24);
    gl->addSpacing(4);
    gl->addWidget(line);
    gl->addSpacing(4);
    auto groupButton = [group, gl](const QString& iconName, const QString& text, const QString& tip, const QString& name) {
        auto* b = new QToolButton(group);
        b->setObjectName(name);
        if (!iconName.isEmpty())
            b->setIcon(icon(iconName));
        b->setIconSize(QSize(20, 20));
        b->setText(text);
        b->setToolTip(tip);
        b->setAccessibleName(text);
        b->setToolButtonStyle(iconName.isEmpty() ? Qt::ToolButtonTextOnly : Qt::ToolButtonTextBesideIcon);
        b->setAutoRaise(true);
        b->setFocusPolicy(Qt::NoFocus);
        gl->addWidget(b);
        return b;
    };
    m_fieldsButton = groupButton(QStringLiteral("edit"), tr("Feld einfügen"), tr("Ein Feld der Liste ins Etikett setzen, z. B. {Vorname}"), QStringLiteral("simpleLabelFieldBar"));
    m_fieldsButton->setPopupMode(QToolButton::InstantPopup);
    m_fieldsMenu = new QMenu(m_fieldsButton);
    m_fieldsMenu->setObjectName(QStringLiteral("simpleLabelFieldBarMenu"));
    m_fieldsButton->setMenu(m_fieldsMenu);
    layout->addWidget(group);
    group->hide();
    m_labelWidgets << group;
    layout->addStretch(1);
    // Befehlssuche (Teil C): alle Befehle beider Perspektiven und die Hilfe; «/» und Strg+F öffnen sie auch
    m_search = textButton(QStringLiteral("edit-find"), tr("Suchen"),
                          tr("Befehle und Hilfe suchen (/ oder %1)").arg(QKeySequence(Qt::CTRL | Qt::Key_F).toString(QKeySequence::NativeText)),
                          QStringLiteral("simpleSearch"));
    connect(m_search, &QToolButton::clicked, this, &SimpleTopBar::searchRequested);
    // Optionen (ROKA 20.12.2026): nur das Zahnrad, ganz rechts; dasselbe wie Fenster › Optionen …
    m_options = textButton(QStringLiteral("options"), QString(), tr("Optionen: Einstellungen für Programm und Dokument"),
                           QStringLiteral("simpleOptions"));
    connect(m_options, &QToolButton::clicked, this, &SimpleTopBar::optionsRequested);
    row->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    addWidget(row);

    for (auto signal : {&Editor::documentChanged, &Editor::documentReplaced})
        connect(&m_editor, signal, this, &SimpleTopBar::refresh);
    // nach dem Speichern unter einem neuen Namen bzw. auf einer anderen Seite
    connect(&m_editor, &Editor::modifiedChanged, this, [this] { refresh(); });
    connect(&m_editor, &Editor::currentPageChanged, this, [this] { refresh(); });
    refresh();
}

void SimpleTopBar::setNameProvider(std::function<QString()> name)
{
    m_nameProvider = std::move(name);
    refresh();
}

void SimpleTopBar::refresh()
{
    const QString name = m_nameProvider ? m_nameProvider() : QString();
    m_name->setText(name);
    m_name->setVisible(!name.isEmpty());
    const QSizeF size = m_editor.currentPage().size();
    const bool labels = Options::instance().integer(QStringLiteral("doc/label/labels")) == 1;
    if (labels) {
        // «Etikett 70 × 37 mm (Avery Zweckform 3474)»
        const LabelStock stock = labelStockFromOptions(Options::instance());
        QString text = tr("Etikett %1 × %2 mm").arg(labelNumber(size.width(), 1), labelNumber(size.height(), 1));
        if (!stock.name.isEmpty())
            text += QStringLiteral(" (%1)").arg(stock.fullName().section(QLatin1String(" ("), 0, 0));
        m_format->setText(text);
    } else {
        m_format->setText(pageformat::describe(size));
    }
    // «Bogen wechseln …» steht im Abschnitt «1 Bogen», «Feld einfügen» im Abschnitt «3 Gestalten» (jeder Befehl einmal)
    m_labelSheet->setVisible(false);
    Q_UNUSED(labels);
    if (!labels)
        for (QWidget* w : std::as_const(m_labelWidgets))
            w->setVisible(false);
    m_name->setToolTip(name);
    m_format->setToolTip(tr("Format der aktuellen Seite: %1").arg(m_format->text()));
}

void SimpleTopBar::setLabelColumns(const QStringList& columns, bool dataView)
{
    for (QWidget* w : std::as_const(m_labelWidgets))
        w->setVisible(false);
    m_fieldsMenu->clear();
    for (const QString& name : columns)
        m_fieldsMenu->addAction(QStringLiteral("{%1}").arg(name), this, [this, name] { emit labelFieldRequested(name); });
    Q_UNUSED(dataView);
}

void SimpleTopBar::setStartPageShown(bool shown)
{
    m_start->setChecked(shown);
    // Auf der Startseite gibt es nichts herunterzuladen oder umzuformatieren
    m_resize->setEnabled(!shown);
}

void SimpleTopBar::setToolActions(QAction* pick, QAction* shape)
{
    for (auto [button, action] : {std::pair{m_pickTool, pick}, std::pair{m_shapeTool, shape}}) {
        if (!action)
            continue;
        button->setEnabled(true);
        button->setChecked(action->isChecked());
        connect(button, &QToolButton::clicked, action, [button, action] {
            action->trigger();
            button->setChecked(action->isChecked());
        });
        connect(action, &QAction::toggled, button, &QToolButton::setChecked);
    }
}

} // namespace vek
