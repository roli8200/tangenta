#include "SimpleTopBar.h"

#include "Editor.h"
#include "Icons.h"
#include "PageFormats.h"
#include "Theme.h"

#include <QAction>
#include <QFrame>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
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
    // Grosse Klickflächen; der Akzentknopf in der Markenfarbe (Farben aus dem Schema)
    static const QString kSheet = QStringLiteral(R"(
        QToolBar#simpleTopBar { padding: 3px 8px; spacing: 4px; }
        QToolBar#simpleTopBar QToolButton { padding: 4px 8px; min-height: 26px; }
        QToolBar#simpleTopBar QLabel#simpleDocName { color: @text; font-weight: 600; padding-left: 4px; }
        QToolBar#simpleTopBar QLabel#simpleDocFormat { color: @mutedText; padding: 0px 6px; }
        QToolBar#simpleTopBar QToolButton#simpleDownload { background: @accent; color: #ffffff; border: 1px solid @accent;
            border-radius: 5px; padding: 4px 14px; font-weight: 600; }
        QToolBar#simpleTopBar QToolButton#simpleDownload:hover { background: @blue; border-color: @blue; }
        QToolBar#simpleTopBar QToolButton#simpleDownload:pressed { background: @{#2559a8|#2559a8}; }
        QToolBar#simpleTopBar QToolButton#simpleDownload:disabled { background: @barSeparator; border-color: @barSeparator; color: @disabledText; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });

    // Alles in einer Zeile (ein Widget): bei schmalem Fenster werden Name und Format gekürzt, «Herunterladen» bleibt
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
    layout->addStretch(1);
    // Befehlssuche (Teil C): alle Befehle beider Perspektiven und die Hilfe; «/» und Strg+F öffnen sie auch
    m_search = textButton(QStringLiteral("edit-find"), tr("Suchen"),
                          tr("Befehle und Hilfe suchen (/ oder %1)").arg(QKeySequence(Qt::CTRL | Qt::Key_F).toString(QKeySequence::NativeText)),
                          QStringLiteral("simpleSearch"));
    connect(m_search, &QToolButton::clicked, this, &SimpleTopBar::searchRequested);
    m_download = textButton(QStringLiteral("download"), tr("Herunterladen"),
                            tr("PDF für die Druckerei, PDF zum Verschicken, Bild oder SVG"), QStringLiteral("simpleDownload"));
    m_download->setAutoRaise(false);
    connect(m_download, &QToolButton::clicked, this, &SimpleTopBar::downloadRequested);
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
    m_format->setText(pageformat::describe(size));
    m_name->setToolTip(name);
    m_format->setToolTip(tr("Format der aktuellen Seite: %1").arg(m_format->text()));
}

void SimpleTopBar::setStartPageShown(bool shown)
{
    m_start->setChecked(shown);
    // Auf der Startseite gibt es nichts herunterzuladen oder umzuformatieren
    m_resize->setEnabled(!shown);
    m_download->setEnabled(!shown);
}

} // namespace vek
