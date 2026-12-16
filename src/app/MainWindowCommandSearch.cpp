// Befehlssuche im Hauptfenster (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil C): Hilfe › Befehlssuche …
// mit Strg+F in allen Perspektiven (in «Adobe® InDesign®» gehört Strg+F wie dort zu Suchen/Ersetzen), «/» in «Einfach»
// (nie beim Schreiben) und «Suchen» in der oberen Leiste. Liste und Suche stehen in CommandSearch.cpp.
#include "MainWindow.h"

#include "Canvas.h"
#include "CommandSearch.h"
#include "HelpWindow.h"
#include "Icons.h"
#include "Options.h"
#include "SimpleTopBar.h"
#include "TextObject.h"

#include <QAction>
#include <QLineEdit>
#include <QMenu>
#include <QSignalBlocker>
#include <QToolButton>

namespace vek {

void MainWindow::createSearchAndCheck()
{
    // Hilfe › Befehlssuche … (zuoberst): Strg+F; geht auch ohne Dokument (Hilfe)
    auto* search = new QAction(icon(QStringLiteral("edit-find")), tr("Befehlssuche …"), this);
    search->setObjectName(QStringLiteral("helpCommandSearch"));
    search->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_F));
    search->setStatusTip(tr("Jeden Befehl beider Perspektiven und die Hilfe durchsuchen und gleich ausführen"));
    search->setProperty("commandSearchSkip", true);
    search->setProperty("withoutDocument", true);
    connect(search, &QAction::triggered, this, [this] { showCommandSearch(); });
    if (QMenu* help = findChild<QMenu*>(QStringLiteral("menu-help"))) {
        QAction* first = help->actions().value(0);
        help->insertAction(first, search);
        help->insertSeparator(first);
    } else {
        addAction(search);
    }
    // «/» nur in «Einfach» und nie beim Schreiben (PerspectiveManager::registerShortcut)
    auto* slash = new QAction(tr("Befehlssuche"), this);
    slash->setObjectName(QStringLiteral("simpleSlashSearch"));
    slash->setShortcut(QKeySequence(Qt::Key_Slash));
    slash->setProperty("commandSearchSkip", true);
    connect(slash, &QAction::triggered, this, [this] { showCommandSearch(); });
    m_perspectives->registerShortcut(slash, Perspective::Simple);

    // Vor dem Druck prüfen, Sicherheitsabstand, Spalten und Ränder (MainWindowPrintCheck.cpp)
    auto* check = new QAction(icon(QStringLiteral("print-check")), tr("Vor dem Druck prüfen …"), this);
    check->setObjectName(QStringLiteral("filePrintCheck"));
    check->setStatusTip(tr("Ränder, Anschnitt, Bildauflösung, Platzhalter, kleine Schrift und Kontrast prüfen, mit «Gehe zu» und «Beheben»"));
    check->setProperty("commandKeywords", tr("Preflight Druckerei Druck Kontrolle Fehler Anschnitt dpi Auflösung"));
    connect(check, &QAction::triggered, this, [this] { showPrintCheck(); });
    addAction(check);
    auto* safety = new QAction(icon(QStringLiteral("safety-margin")), tr("Sicherheitsabstand anzeigen"), this);
    safety->setObjectName(QStringLiteral("viewSafetyMargin"));
    safety->setCheckable(true);
    safety->setChecked(Options::instance().flag(QStringLiteral("ws/display/safetyMargin")));
    safety->setStatusTip(tr("Gestrichelte Linie innen auf der Seite: Text und Wichtiges gehören innerhalb dieser Linie"));
    safety->setProperty("commandKeywords", tr("Rand Ränder Schnitt Druck Satzspiegel"));
    connect(safety, &QAction::toggled, this, [this](bool on) {
        if (Options::instance().flag(QStringLiteral("ws/display/safetyMargin")) != on)
            Options::instance().set(QStringLiteral("ws/display/safetyMargin"), on);
        m_canvas->update();
    });
    connect(&Options::instance(), &Options::changed, safety, [safety] {
        const QSignalBlocker block(safety);
        safety->setChecked(Options::instance().flag(QStringLiteral("ws/display/safetyMargin")));
    });
    addAction(safety);
    auto* columns = new QAction(icon(QStringLiteral("guide-columns")), tr("Spalten und Ränder …"), this);
    columns->setObjectName(QStringLiteral("viewColumnGuides"));
    columns->setStatusTip(tr("Hilfslinien für einen Rand rundum und gleich breite Spalten"));
    columns->setProperty("commandKeywords", tr("Hilfslinien Raster Spalte Satzspiegel Layout"));
    connect(columns, &QAction::triggered, this, &MainWindow::showColumnGuides);
    addAction(columns);
}

CommandSearchPopup* MainWindow::showCommandSearch(const QString& query)
{
    if (auto* open = findChild<CommandSearchPopup*>(); open && open->isVisible()) {
        if (!query.isEmpty())
            open->setQuery(query);
        open->field()->setFocus();
        return open;
    }
    updateActions(); // Zustände wie beim Aufklappen eines Menüs
    CommandSearchPopup::Hooks hooks;
    hooks.commands = [this] {
        return commandsearch::commands(this, [this](const QAction* a) { return commandDisabledReason(a); });
    };
    hooks.suggestions = [this] { return commandSuggestions(); };
    hooks.showHelp = [this](const QString& topic) { showHelp(topic); };
    hooks.searchHelp = [this](const QString& text) {
        if (HelpWindow* help = HelpWindow::open(this, QString()))
            help->setSearchText(text);
    };
    auto* popup = new CommandSearchPopup(std::move(hooks), this);
    if (!query.isEmpty())
        popup->setQuery(query);
    QWidget* anchor = m_simpleTopBar && m_simpleTopBar->isVisible() ? static_cast<QWidget*>(m_simpleTopBar->searchButton()) : nullptr;
    popup->popup(this, anchor);
    return popup;
}

QString MainWindow::commandDisabledReason(const QAction* a) const
{
    if (!a || a->isEnabled())
        return {};
    if (const QString own = a->property("disabledReason").toString(); !own.isEmpty())
        return own;
    if (m_documentless)
        return tr("Erst ein Dokument anlegen oder öffnen.");
    if (a == m_undo)
        return tr("Es gibt nichts rückgängig zu machen.");
    if (a == m_redo)
        return tr("Es gibt nichts wiederherzustellen.");
    if (a == m_paste || a == m_pasteSpecial)
        return tr("In der Zwischenablage ist nichts zum Einfügen.");
    auto* action = const_cast<QAction*>(a);
    const bool any = !m_editor.selection().isEmpty();
    if (m_bitmapActions.contains(action))
        return m_editor.selectedImage() ? tr("Das Bild ist gesperrt. Zum Bearbeiten erst entsperren.") : tr("Erst ein Bild auswählen.");
    const bool needsSelection = m_selectionActions.contains(action) || m_fxActions.contains(action) || m_placeActions.contains(action)
                                || action == m_cut || action == m_copy || action == m_delete || action == m_lock || action == m_toCurves
                                || m_arrangeActions.values().contains(action) || m_shapeActions.values().contains(action);
    if (!any && (needsSelection || action == m_group || action == m_ungroup || action == m_combine || action == m_breakApart))
        return tr("Erst ein Objekt auswählen.");
    if (any && needsSelection && !m_editor.selectionHasUnlocked())
        return tr("Die Auswahl ist gesperrt. Zum Bearbeiten erst entsperren.");
    if (action == m_group)
        return tr("Zum Gruppieren mindestens zwei Objekte auswählen.");
    if (action == m_ungroup)
        return tr("In der Auswahl ist keine Gruppe.");
    if (action == m_combine)
        return tr("Zum Kombinieren mindestens zwei Kurven oder Formen auswählen.");
    if (action == m_unlock)
        return tr("In der Auswahl ist nichts gesperrt.");
    return any ? tr("Passt nicht zur jetzigen Auswahl.") : tr("Erst ein passendes Objekt auswählen.");
}

QStringList MainWindow::commandSuggestions() const
{
    if (m_documentless)
        return {QStringLiteral("fileNew"), QStringLiteral("fileNewFromTemplate"), QStringLiteral("fileOpen"), QStringLiteral("helpContents")};
    // Befehle ohne objectName heissen nach Menü und Text («Bitmaps › Bild mit KI optimieren …», wie in commandsearch)
    auto inMenu = [](const QString& menu, const QString& text) {
        return commandsearch::plainText(menu) + QStringLiteral(" › ") + commandsearch::plainText(text);
    };
    const QList<const DrawObject*> selection = m_editor.selectedObjects();
    QStringList keys;
    if (m_editor.selectedImage())
        keys << QStringLiteral("bitmapUpscale") << inMenu(tr("&Bitmaps"), tr("Bild mit &KI optimieren …"))
             << inMenu(tr("&Bitmaps"), tr("Bild mit KI &erweitern …")) << inMenu(tr("&Bitmaps"), tr("Freistellungs-&Assistent …"))
             << QStringLiteral("objectAltText");
    else if (selection.size() == 1 && node_cast<TextObject>(selection.first()))
        keys << inMenu(tr("&Text"), tr("Text an &Pfad anpassen")) << QStringLiteral("textSpelling") << QStringLiteral("objectLink")
             << QStringLiteral("arrangeToCurves");
    else if (!selection.isEmpty())
        keys << QStringLiteral("arrangeAlignDialog") << QStringLiteral("objectLink") << QStringLiteral("arrangeGroup")
             << QStringLiteral("arrangeLock");
    keys << QStringLiteral("fileDownload") << QStringLiteral("filePrintCheck") << QStringLiteral("fileResizeDocument")
         << QStringLiteral("viewSafetyMargin") << QStringLiteral("viewColumnGuides") << QStringLiteral("editReplaceText");
    return keys;
}

} // namespace vek
