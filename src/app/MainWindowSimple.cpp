// Perspektive «Einfach» im Hauptfenster (ROKA 14.12.2026): Seitenleiste (Etappe B1; die Leiste selbst steht in
// SimpleSidebar.cpp und SimpleRegisters.cpp), obere Leiste, Kontextleiste (kurze Stufe der Eigenschaftsleiste),
// Seitenstreifen, «Herunterladen» nach Zweck und «Grösse ändern …» (Etappe B2). Der Konstruktor des Hauptfensters ruft
// nur createSimpleSidebar() und setupSimpleBars().
#include "MainWindow.h"
#include "StartupTrace.h"

#include "Busy.h"
#include "Canvas.h"
#include "DocumentIO.h"
#include "HelpButton.h"
#include "Icons.h"
#include "OptionsDialog.h"
#include "PageFormats.h"
#include "PropertyBar.h"
#include "ResizeDocumentDialog.h"
#include "SimpleDownload.h"
#include "Options.h"
#include "LabelFill.h"
#include "LabelModel.h"
#include <QTableWidget>
#include "LabelStrip.h"
#include "LabelUi.h"
#include "SimpleLabelPanel.h"
#include "SimpleLabels.h"
#include "SimpleElementsRegister.h"
#include "SimpleHints.h"
#include "SimpleImageWidgets.h"
#include "SimpleLayouts.h"
#include "SimplePageStrip.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleTopBar.h"
#include "StartPanel.h"
#include "Theme.h"
#include "TransformDocker.h"

#include <QMenuBar>
#include <QDialog>
#include <QDialogButtonBox>
#include <QScreen>
#include <QVBoxLayout>
#include <QAction>
#include <QApplication>
#include <QKeyEvent>
#include <QDir>
#include <QDockWidget>
#include <QFileInfo>
#include <QInputDialog>
#include <QLineEdit>
#include <QScrollArea>
#include <QScrollBar>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QToolBar>
#include <QTimer>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolButton>

namespace vek {

// --- Seitenleiste (Etappe B1) ---------------------------------------------------------------------------------------

void MainWindow::createSimpleSidebar()
{
    SimpleSidebar::Hooks hooks;
    hooks.showHelp = [this](const QString& topic) { showHelp(topic); };
    // «Bild einfügen …»: Der markierte Fotorahmen bekommt das Bild, ohne Auswahl der einzige leere Rahmen der Seite
    // («Foto hierher ziehen»); sonst landet es frei auf der Seite (ROKA-Videos 75/76, 23.12.2026)
    hooks.importImage = [this] { importFiles(m_simpleSidebar ? m_simpleSidebar->importTargetFrame() : InvalidNodeId); };
    hooks.insertQrCode = [this] { insertQrCode(); };
    hooks.insertBarcode = [this] {
        if (auto* a = findChild<QAction*>(QStringLiteral("editInsertBarcode")))
            a->trigger();
    };
    hooks.insertQrBill = [this] { insertQrBill(); };
    hooks.linkCi = [this] {
        if (auto* a = findChild<QAction*>(QStringLiteral("linkCi")))
            a->trigger();
    };
    hooks.openTemplate = [this](const QString& path) { withPerspectiveQuestion([this, path] { openFile(path); }); };
    hooks.imageSearchOptions = [this](QWidget* parent) {
        OptionsDialog options(m_editor, this, parent);
        options.selectPage(tr("Global/Bildersuche"));
        options.exec();
    };
    hooks.message = [this](const QString& text) { statusBar()->showMessage(text, 10000); };

    m_simpleSidebar = new SimpleSidebar(this, m_editor, *m_canvas, std::move(hooks));
    // Register KI: die einfachen Bild- und KI-Werkzeuge (Etappe B4)
    {
        startuptrace::Scope trace("Register ki: Bild- und KI-Werkzeuge");
        m_simpleSidebar->setRegisterWidget(QStringLiteral("ki"), new SimpleKiPanel(*simpleImageTools()));
    }
    addDockWidget(Qt::LeftDockWidgetArea, m_simpleSidebar);
    m_simpleSidebar->hide(); // «Fortgeschritten» wie bisher; in «Einfach» zeigt die Perspektive sie
}

// --- Leisten (Etappe B2) ------------------------------------------------------------------------------------------

PropertyBar* MainWindow::propertyBar() const
{
    return static_cast<PropertyBar*>(m_propertyBar);
}

namespace {

// Einbuchstabige Kürzel (Werkzeuge, Ausrichten …) gehören nicht dem Hauptfenster, solange der Fokus in einem Eingabe- oder Bedienelement
// des Etiketten-Bereichs liegt: Qt reicht die Taste sonst nicht an einen Knopf, sondern löst das Kürzel aus. Dieselbe Quelle wie beim
// Schreiben in Textfeldern (ShortcutOverride annehmen, dann kommt der Tastendruck beim Element an und verfällt dort).
class LabelKeyGuard : public QObject {
public:
    LabelKeyGuard(QObject* parent, std::function<bool()> inLabelArea) : QObject(parent), m_inArea(std::move(inLabelArea)) {}

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::ShortcutOverride && watched == QApplication::focusWidget()) {
            const auto* key = static_cast<QKeyEvent*>(event);
            const Qt::KeyboardModifiers mods = key->modifiers() & ~(Qt::ShiftModifier | Qt::KeypadModifier);
            if (mods == Qt::NoModifier && !key->text().isEmpty() && key->text().at(0).isPrint() && m_inArea && m_inArea()) {
                event->accept();
                return true;
            }
        }
        return QObject::eventFilter(watched, event);
    }

private:
    std::function<bool()> m_inArea;
};

// Meldet, wenn ein Andockfenster geschlossen wird (X, Menü); verbergen per hide() meldet es nicht
class CloseWatcher : public QObject {
public:
    CloseWatcher(QObject* parent, std::function<void()> closed) : QObject(parent), m_closed(std::move(closed)) {}

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::Close && m_closed)
            m_closed();
        return QObject::eventFilter(watched, event);
    }

private:
    std::function<void()> m_closed;
};

} // namespace

void MainWindow::setupSimpleBars()
{
    // Obere Leiste: eigene Zeile unter der Menüleiste, über der Eigenschaftsleiste (die Standardleiste ist in «Einfach» aus)
    m_simpleTopBar = new SimpleTopBar(m_editor, m_undo, m_redo, this);
    m_simpleTopBar->setNameProvider([this] { return documentBaseName(); });
    m_simpleTopBar->setToolActions(m_toolActions.value(static_cast<int>(ToolId::Pick)), m_toolActions.value(static_cast<int>(ToolId::Shape)));
    insertToolBar(m_propertyBar, m_simpleTopBar);
    insertToolBarBreak(m_propertyBar);
    connect(m_simpleTopBar, &SimpleTopBar::startPageRequested, this, &MainWindow::showStartPage);
    connect(m_simpleTopBar, &SimpleTopBar::resizeRequested, this, &MainWindow::resizeDocument);
    connect(m_simpleTopBar, &SimpleTopBar::labelSheetRequested, this, &MainWindow::editLabelSheet);
    connect(m_simpleTopBar, &SimpleTopBar::labelFieldRequested, this, &MainWindow::insertLabelField);
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        m_labelRegisterOpened = false; // ein Etikettendokument öffnet das Register «Etiketten» wieder von selbst
        m_labelRecord = 0;
        updateLabelMode();
        updateLabelTable();
    });
    // Etikett, Liste und Bögen halten Schritt mit dem Dokument (entprellt: viele Zeilen sind teuer)
    m_labelTimer = new QTimer(this);
    m_labelTimer->setSingleShot(true);
    m_labelTimer->setInterval(150);
    connect(m_labelTimer, &QTimer::timeout, this, [this] {
        updateLabelMode();
        updateLabelTable();
    });
    connect(&m_editor, &Editor::documentChanged, this, [this] {
        if (Options::instance().integer(QStringLiteral("doc/label/labels")) == 1 || m_labelPreviewSet)
            scheduleLabelRefresh();
    });
    connect(m_simpleTopBar, &SimpleTopBar::searchRequested, this, [this] { showCommandSearch(); });
    connect(m_simpleTopBar, &SimpleTopBar::optionsRequested, this, &MainWindow::openOptions);
    m_perspectives->registerWidget(m_simpleTopBar, Perspective::Simple);

    // Seitenstreifen rechts oder unten (Ansicht › Seiten rechts / Seiten unten)
    m_simplePageStrip = new SimplePageStrip(m_editor, *m_canvas, this);
    m_simplePageDock = SimplePageStrip::createDock(this, m_simplePageStrip);
    m_perspectives->registerWidget(m_simplePageDock, Perspective::Simple);
    // Gehören zur Perspektive: nicht über die Kontextmenüs der Leisten ein- oder ausschaltbar
    m_simpleTopBar->toggleViewAction()->setVisible(false);
    m_simplePageDock->toggleViewAction()->setVisible(false);

    // Etiketten: Bogen, Liste, Gestalten und Drucken (nur in einem Etikettendokument)
    m_labelPanel = new SimpleLabelPanel;
    m_labelSheets = new SimpleLabelSheets(*m_canvas);
    // Aufbau nach dem Arbeitsablauf (ROKA 21.12.2026): 1 Bogen → 2 Liste (Blätterzeile in ihrer Werkzeugzeile) → 3 Gestalten → 4 Drucken,
    // untereinander in einem Rollbereich (zugeklappte geben Platz frei, das Ganze rollt, wenn es nicht reicht). Der Rollbereich steht in
    // «Fortgeschritten» im Andockfenster rechts, in «Einfach» im Register «Etiketten» der Seitenleiste (ROKA 23.12.2026; placeLabelSections).
    m_labelDock = new QDockWidget(tr("Etiketten"), this);
    m_labelDock->setObjectName(QStringLiteral("simpleLabelDock"));
    // Abschnitt 3 «Gestalten» im Andockfenster: Kopfzeile und Leiste
    m_labelDesignSection = new QWidget;
    m_labelDesignSection->setObjectName(QStringLiteral("simpleLabelDesignSection"));
    auto* designLayout = new QVBoxLayout(m_labelDesignSection);
    designLayout->setContentsMargins(labelui::kMargin, 4, labelui::kMargin, labelui::kMargin);
    designLayout->setSpacing(labelui::kGap);
    m_labelDesignHeader = new LabelSectionHeader(tr("3  Gestalten"), QStringLiteral("design"), m_labelDesignSection);
    designLayout->addWidget(m_labelDesignHeader);
    m_labelStrip = new LabelStrip;
    m_labelStrip->setObjectName(QStringLiteral("labelStripDock"));
    designLayout->addWidget(m_labelStrip);
    connect(m_labelDesignHeader, &LabelSectionHeader::toggled, this,
            [this](bool open) { m_labelStrip->setVisible(open || !m_labelDesignHeader->collapsible()); });
    m_labelStrip->setVisible(m_labelDesignHeader->isOpen());
    m_labelDesignSection->hide();
    // Rollbereich mit den Abschnitten («Fortgeschritten»)
    auto* labelHost = new QWidget;
    labelHost->setObjectName(QStringLiteral("simpleLabelHost"));
    auto* hostLayout = new QVBoxLayout(labelHost);
    hostLayout->setContentsMargins(0, 0, 0, 0);
    hostLayout->setSpacing(0);
    auto* labelScroll = new QScrollArea;
    labelScroll->setObjectName(QStringLiteral("simpleLabelScroll"));
    labelScroll->setFrameShape(QFrame::NoFrame);
    labelScroll->setWidgetResizable(true);
    labelScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    labelScroll->setWidget(labelHost);
    theme::bind(labelScroll, [labelScroll] { labelScroll->verticalScrollBar()->setStyleSheet(labelui::scrollBarCss()); });
    auto* dockBody = new QWidget;
    dockBody->setObjectName(QStringLiteral("simpleLabelDockBody"));
    auto* dockLayout = new QVBoxLayout(dockBody);
    dockLayout->setContentsMargins(0, 0, 0, 0);
    dockLayout->setSpacing(0);
    dockLayout->addWidget(labelScroll, 1);
    m_labelScroll = labelScroll;
    m_labelDock->setWidget(dockBody);
    // Register «Etiketten» in «Einfach»: im Etikettendokument der Rollbereich mit den Abschnitten, sonst ein leerer Zustand mit dem
    // bestehenden Befehl «Neue Etiketten …»
    if (m_simpleSidebar) {
        auto* reg = new QStackedWidget;
        reg->setObjectName(QStringLiteral("simpleLabelRegister"));
        auto* empty = new QWidget(reg);
        empty->setObjectName(QStringLiteral("simpleLabelRegisterEmpty"));
        auto* box = new QVBoxLayout(empty);
        box->setContentsMargins(12, 18, 12, 12);
        box->setSpacing(8);
        auto* picture = new QLabel(empty);
        picture->setPixmap(icon(QStringLiteral("label-sheet")).pixmap(48, 48));
        picture->setAlignment(Qt::AlignHCenter);
        box->addWidget(picture);
        auto* title = new QLabel(tr("Dieses Dokument hat keine Etiketten"), empty);
        title->setObjectName(QStringLiteral("simpleLabelRegisterTitle"));
        title->setAlignment(Qt::AlignHCenter);
        title->setWordWrap(true);
        QFont f = title->font();
        f.setPointSizeF(f.pointSizeF() * 1.2);
        f.setBold(true);
        title->setFont(f);
        box->addWidget(title);
        auto* reason = new QLabel(tr("Adressetiketten, Namensschilder oder Ordnerrücken legen Sie als eigenes Dokument an: Zweck und Bogen wählen, "
                                     "dann die Liste holen."),
                                  empty);
        reason->setObjectName(QStringLiteral("simpleLabelRegisterReason"));
        reason->setAlignment(Qt::AlignHCenter);
        reason->setWordWrap(true);
        box->addWidget(reason);
        box->addSpacing(4);
        QPushButton* create = simple::bigButton(tr("Etiketten anlegen …"), tr("Zweck und Bogen wählen, die Liste mit Adressen holen"),
                                                icon(QStringLiteral("doc-new")), empty);
        create->setObjectName(QStringLiteral("simpleLabelRegisterCreate"));
        connect(create, &QPushButton::clicked, this, [this] {
            if (m_labelNewAction)
                m_labelNewAction->trigger(); // Datei › Neue Etiketten …
        });
        box->addWidget(create);
        box->addStretch(1);
        theme::bind(empty, [empty, title, reason] {
            empty->setStyleSheet(simple::registerStyleSheet());
            title->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Text)));
            reason->setStyleSheet(theme::hintStyle());
        });
        reg->addWidget(empty);
        auto* holder = new QWidget(reg);
        holder->setObjectName(QStringLiteral("simpleLabelRegisterHost"));
        auto* holderLayout = new QVBoxLayout(holder);
        holderLayout->setContentsMargins(0, 0, 0, 0);
        holderLayout->setSpacing(0);
        reg->addWidget(holder);
        m_labelRegister = reg;
        m_labelRegisterHost = holder;
        m_simpleSidebar->setRegisterWidget(QStringLiteral("etiketten"), reg);
    }
    m_helpButtons->addTo(m_labelDock);
    m_labelDockMode = -1; // noch keine Perspektive eingerichtet: applyLabelDockMode baut den Aufbau
    applyLabelDockMode(true);
    addDockWidget(Qt::RightDockWidgetArea, m_labelDock);
    m_labelDock->hide();
    // Nicht bei den Perspektiven angemeldet: zeigen und verbergen regelt updateLabelMode (Perspektive, Dokument, Startseite)
    // Schliesst der Benutzer das Andockfenster (X, Menü Fenster), bleibt es für dieses Dokument zu
    m_labelDock->installEventFilter(new CloseWatcher(m_labelDock, [this] {
        if (m_labelDockMode == 1 && !m_documentless && !m_startOverlay && Options::instance().integer(QStringLiteral("doc/label/labels")) == 1)
            m_labelDockClosed.insert(&m_editor.document());
        if (m_labelDockAction)
            m_labelDockAction->setChecked(false);
    }));
    connect(m_labelDock, &QDockWidget::visibilityChanged, this, [this](bool visible) {
        if (m_labelDockAction)
            m_labelDockAction->setChecked(visible);
    });
    connect(m_labelDock->toggleViewAction(), &QAction::toggled, this, [this](bool on) {
        if (on && m_labelDockMode == 1)
            m_labelDockClosed.remove(&m_editor.document()); // über Fenster › Andockfenster wieder geöffnet
    });
    // Befehle der Abschnitte
    connect(m_labelSheets, &SimpleLabelSheets::sheetRequested, this, &MainWindow::editLabelSheet);
    // Hinweisband über dem Etikett
    m_labelBandBar = new QToolBar(tr("Hinweis zu den Etiketten"), this);
    m_labelBandBar->setObjectName(QStringLiteral("simpleLabelBandBar"));
    m_labelBandBar->setMovable(false);
    m_labelBandBar->setFloatable(false);
    m_labelBandBar->setContextMenuPolicy(Qt::PreventContextMenu);
    m_labelBand = new SimpleLabelBand(m_labelBandBar);
    m_labelBandBar->addWidget(m_labelBand);
    insertToolBar(m_propertyBar, m_labelBandBar);
    insertToolBarBreak(m_propertyBar);
    m_labelBandBar->hide();
    placeLabelSections(m_labelDockMode == 0);
    {
        LabelStrip* strip = m_labelStrip;
        connect(strip, &LabelStrip::goRequested, this, &MainWindow::goLabel);
        connect(strip, &LabelStrip::fieldRequested, this, &MainWindow::insertLabelField);
        connect(strip, &LabelStrip::scopeChanged, this, &MainWindow::setLabelScope);
        connect(strip, &LabelStrip::resetRequested, this, &MainWindow::resetLabel);
        connect(strip, &LabelStrip::alsoThereRequested, this, &MainWindow::alsoChangeThere);
        connect(strip, &LabelStrip::undoHintRequested, this, &MainWindow::undoLabelNote);
        connect(strip, &LabelStrip::designChosen, this, &MainWindow::goDesign);
        connect(strip, &LabelStrip::newDesignRequested, this, &MainWindow::newDesign);
        connect(strip, &LabelStrip::renameDesignRequested, this, &MainWindow::renameDesign);
        connect(strip, &LabelStrip::deleteDesignRequested, this, &MainWindow::deleteDesign);
        connect(strip, &LabelStrip::fieldNamesChanged, this, [this](bool names) { setLabelDataView(!names); });
    }
    qApp->installEventFilter(new LabelKeyGuard(this, [this] { return labelAreaHasFocus(); }));
    m_labelBandBar->toggleViewAction()->setVisible(false);
    connect(m_labelBand, &SimpleLabelBand::closed, this, [this] {
        m_labelBandDone.insert(&m_editor.document());
        m_labelBandBar->hide();
    });
    connect(m_labelPanel, &SimpleLabelPanel::importRequested, this, &MainWindow::importLabelFile);
    connect(m_labelPanel, &SimpleLabelPanel::createListRequested, this, &MainWindow::createLabelList);
    // «+ Etikett» (Abschnitt Liste) = «Neues Etikett»: hinter dem gewählten, eine neue Zeile; die erste Zelle ist gleich zum Schreiben offen
    connect(m_labelPanel, &SimpleLabelPanel::addRowRequested, this, [this] {
        if (!labelAvailable()) {
            addLabelRow();
            return;
        }
        newLabel();
        QTableWidget* table = m_labelPanel->table();
        const int row = labelmodel::read(m_editor.document()).cur;
        if (row >= 0 && row < table->rowCount() && table->columnCount() > 1 && table->item(row, 0)) {
            table->setCurrentCell(row, 0);
            table->editItem(table->item(row, 0));
        }
    });
    connect(m_labelPanel, &SimpleLabelPanel::deleteRowsRequested, this, &MainWindow::deleteLabelRows);
    connect(m_labelPanel, &SimpleLabelPanel::cellEdited, this, &MainWindow::setLabelCell);
    connect(m_labelPanel, &SimpleLabelPanel::countEdited, this, &MainWindow::setLabelCount);
    connect(m_labelPanel, &SimpleLabelPanel::singleCountChanged, this, &MainWindow::setLabelSingleCount);
    connect(m_labelPanel, &SimpleLabelPanel::insertFieldRequested, this, &MainWindow::insertLabelField);
    connect(m_labelPanel, &SimpleLabelPanel::addColumnRequested, this, [this] {
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Spalte hinzufügen"), tr("Name der Spalte:"), QLineEdit::Normal, QString(), &ok);
        if (ok && !name.trimmed().isEmpty())
            addLabelColumn(name);
    });
    connect(m_labelPanel, &SimpleLabelPanel::renameColumnRequested, this, [this](int column) {
        bool ok = false;
        const QString old = labelfill::tableFromOptions().columns().value(column);
        const QString name = QInputDialog::getText(this, tr("Spalte umbenennen"), tr("Neuer Name der Spalte:"), QLineEdit::Normal, old, &ok);
        if (ok && !name.trimmed().isEmpty())
            renameLabelColumn(column, name);
    });
    connect(m_labelPanel, &SimpleLabelPanel::removeColumnRequested, this, &MainWindow::removeLabelColumnAsk);
    connect(m_labelPanel, &SimpleLabelPanel::numbersRequested, this, &MainWindow::askLabelNumbers);
    connect(m_labelPanel, &SimpleLabelPanel::pasted, this, &MainWindow::pasteLabelCells);
    connect(m_labelPanel, &SimpleLabelPanel::rowSelected, this, [this](int row) {
        if (row == m_labelRecord)
            return;
        if (labelAvailable()) {
            // Etikett für Etikett: die gewählte Zeile ist das Etikett im Editor (die leere Schlusszeile nicht)
            if (row < labelmodel::labelCount(labelmodel::read(m_editor.document())))
                goLabel(row);
            return;
        }
        m_labelRecord = row;
        if (m_labelDataView)
            updateLabelTable();
    });
    connect(m_labelSheets, &SimpleLabelSheets::slotToggled, this, &MainWindow::toggleLabelSlot);
    connect(m_labelSheets, &SimpleLabelSheets::labelClicked, this, &MainWindow::goLabel);
    connect(m_labelSheets, &SimpleLabelSheets::freeSlotClicked, this, [this] {
        // Freier Platz: neues Etikett hinter dem letzten
        goLabel(labelmodel::labelCount(labelmodel::read(m_editor.document())) - 1);
        newLabel();
    });
    m_editor.setLabelValueSink([this](const QHash<QString, QString>& values) { applyLabelValues(values); });
    {
        Editor::LabelFieldHooks hooks;
        hooks.columns = [this] { return labelfill::tableFromOptions().columns(); };
        hooks.changed = [this](const QStringList& typed, const QStringList& removed) { labelFieldsChanged(typed, removed); };
        m_editor.setLabelFieldHooks(std::move(hooks));
    }
    // Wechsel und nächste Änderung zu einem Rückgängig-Schritt
    connect(&m_editor, &Editor::documentChanged, this, &MainWindow::mergeLabelUndo);
    connect(m_labelSheets, &SimpleLabelSheets::printRequested, this, [this] { printLabelSheets(false); });
    connect(m_labelSheets, &SimpleLabelSheets::proofRequested, this, [this] { printLabelSheets(true); });

    // Kontextleiste: die Eigenschaftsleiste in der kurzen Stufe
    PropertyBar* bar = propertyBar();
    bar->setMoreMenu([this](QMenu* menu, const QString& kind) { fillSimpleMoreMenu(menu, kind); });
    // Ausgewähltes Bild: die einfachen Bild- und KI-Werkzeuge (Etappe B4); «Mehr …» hat die Leiste schon am Ende (mit dem
    // Menü Bitmaps), der eigene der Bildleiste entfällt hier
    auto* imageBar = new SimpleImageBar(*simpleImageTools());
    if (QToolButton* more = imageBar->button(QStringLiteral("more")))
        more->setVisible(false);
    bar->setImageSection(imageBar);
    // Gewählter Seitenhintergrund › «Ändern …»: Elemente › Hintergründe
    connect(bar, &PropertyBar::backgroundCatalogRequested, this, [this] {
        m_simpleSidebar->setCurrent(QStringLiteral("elemente"));
        if (auto* reg = qobject_cast<simple::ElementsRegister*>(m_simpleSidebar->registerWidget(QStringLiteral("elemente")))) {
            reg->ensureBuilt();
            reg->openSection(simple::Section::Backgrounds);
        }
    });
    connect(m_perspectives, &PerspectiveManager::changed, this, [this] {
        const bool simple = m_perspectives->current() == Perspective::Simple;
        propertyBar()->setCompact(simple);
        m_canvas->setBeginnerHandles(simple); // Drehgriff, Text ohne Strecken (PickTool)
        if (m_pageNavigator)
            m_pageNavigator->setVisible(!simple); // in «Einfach» zeigt der Seitenstreifen die Seiten
        // Gespeicherte Lagen (auch älterer Versionen) haben den Streifen dort, wo er damals war: die gewählte Lage gilt
        m_simplePageStrip->applyPlacement();
        if (!simple && m_startOverlay)
            showStartPage(false);
        updateLabelMode();
    });

    // Befehle für das Menü Datei von «Einfach» (perspective::simpleMenus)
    auto* download = new QAction(icon(QStringLiteral("download")), tr("Herunterladen …"), this);
    download->setObjectName(QStringLiteral("fileDownload"));
    download->setStatusTip(tr("PDF für die Druckerei, PDF zum Verschicken, Bild oder SVG"));
    connect(download, &QAction::triggered, this, &MainWindow::showDownloadPanel);
    auto* resize = new QAction(icon(QStringLiteral("page-resize")), tr("Grösse ändern …"), this);
    resize->setObjectName(QStringLiteral("fileResizeDocument"));
    resize->setStatusTip(tr("Dasselbe Dokument in einem anderen Format, der Inhalt wird eingepasst"));
    connect(resize, &QAction::triggered, this, &MainWindow::resizeDocument);
    setupSimpleHints();
}

// --- Hinweise beim ersten Arbeiten in «Einfach» -------------------------------------------------------------------

void MainWindow::setupSimpleHints()
{
    m_simpleHints = new SimpleHints(this);
    m_simpleHints->setSteps({
        {[this]() -> QWidget* { return m_simpleSidebar; }, tr("Alles zum Einfügen"),
         tr("Hier finden Sie Vorlagen, Elemente, Text und Fotos: anklicken oder auf die Seite ziehen.")},
        {[this]() -> QWidget* { return m_propertyBar; }, tr("Ändern"),
         tr("Wählen Sie etwas auf der Seite aus – hier oben ändern Sie dann Farbe, Schrift und Grösse.")},
        {[this]() -> QWidget* { return menuBar(); }, tr("Fertig?"),
         tr("Unter Datei › Herunterladen … speichern Sie als PDF für die Druckerei oder als Bild für Web und Social Media.")},
    });
    m_simpleHints->setReady([this] {
        return m_perspectives && m_perspectives->current() == Perspective::Simple && !m_documentless && !m_startOverlay && isVisible()
               && !QApplication::activeModalWidget();
    });
    // Hilfe › «Hinweise wieder anzeigen» (nur in «Einfach»; das Menü Hilfe ist in beiden Perspektiven dasselbe)
    auto* again = new QAction(icon(QStringLiteral("help-contents")), tr("Hinweise wieder anzeigen"), this);
    again->setObjectName(QStringLiteral("helpShowHints"));
    again->setStatusTip(tr("Die drei Hinweise zu Seitenleiste, Kontextleiste und «Datei › Herunterladen …» noch einmal zeigen"));
    connect(again, &QAction::triggered, this, [this] { m_simpleHints->reset(); });
    if (QMenu* help = findChild<QMenu*>(QStringLiteral("menu-help"))) {
        QAction* about = findChild<QAction*>(QStringLiteral("about"));
        help->insertAction(about && help->actions().contains(about) ? about : nullptr, again);
    }
    auto sync = [this, again] {
        const bool simple = m_perspectives->current() == Perspective::Simple;
        again->setVisible(simple);
        if (simple)
            m_simpleHints->maybeShow();
        else
            m_simpleHints->cancel();
    };
    connect(m_perspectives, &PerspectiveManager::changed, this, sync);
    sync();
}

void MainWindow::fillSimpleMoreMenu(QMenu* menu, const QString& kind)
{
    auto showDock = [](QDockWidget* dock) {
        if (!dock)
            return;
        dock->show();
        dock->raise();
    };
    auto add = [menu](const QString& iconName, const QString& text, const std::function<void()>& fn) {
        QAction* a = menu->addAction(icon(iconName), text);
        QObject::connect(a, &QAction::triggered, menu, fn);
        return a;
    };
    // Etikett mit Liste: «Feld einfügen» auch beim Bearbeiten von Text (Kontextleiste › Mehr …)
    if (kind == QLatin1String("text")) {
        const labelfill::Table list = labelfill::tableFromOptions();
        if (Options::instance().integer(QStringLiteral("doc/label/labels")) == 1 && !list.isEmpty()) {
            QMenu* fields = menu->addMenu(icon(QStringLiteral("edit")), tr("Feld einfügen"));
            fields->setObjectName(QStringLiteral("simpleLabelFieldMoreMenu"));
            for (const QString& name : list.columns())
                fields->addAction(QStringLiteral("{%1}").arg(name), this, [this, name] { insertLabelField(name); });
            menu->addSeparator();
        }
    }
    if (kind == QLatin1String("page")) {
        add(QStringLiteral("page-settings"), tr("Seite einrichten …"), [this] {
            OptionsDialog dialog(m_editor, this, this);
            dialog.selectPage(tr("Dokument") + tr("/Seitengrösse"));
            dialog.exec();
        });
        add(QStringLiteral("fill-uniform"), tr("Hintergrund …"), [this] {
            OptionsDialog dialog(m_editor, this, this);
            dialog.selectPage(tr("Dokument") + tr("/Hintergrund"));
            dialog.exec();
        });
        add(QStringLiteral("pages-list"), tr("Seiten verwalten …"), [this, showDock] { showDock(m_pagesDock); });
        return;
    }
    if (kind == QLatin1String("chart")) {
        // Diagramm: Daten, Umwandeln in eine Gruppe (Füllung und Kontur des Objekts gelten hier nicht)
        add(QStringLiteral("chart-data"), tr("Diagrammdaten bearbeiten …"), [this] {
            if (const QList<const DrawObject*> sel = m_editor.selectedObjects(); sel.size() == 1)
                editChart(sel.first()->id());
        });
        add(QStringLiteral("to-curves"), tr("In Formen und Texte umwandeln"), [this] { m_editor.convertSelectionToCurves(); });
        menu->addSeparator();
        add(QStringLiteral("tool-transform"), tr("Transformieren …"), [this] { showTransformDocker(0); });
        add(QStringLiteral("docker"), tr("Objekteigenschaften …"), [this, showDock] { showDock(m_propertiesDock); });
        return;
    }
    if (kind == QLatin1String("image")) {
        if (QMenu* bitmaps = findChild<QMenu*>(QStringLiteral("menu-bitmaps")))
            menu->addMenu(bitmaps); // alle Bildbefehle wie in «Fortgeschritten»
        menu->addSeparator();
    }
    if (kind == QLatin1String("text")) {
        add(QStringLiteral("docker-text"), tr("Zeichen und Absatz …"), [this, showDock] { showDock(m_textPropsDock); });
        add(QStringLiteral("docker-styles"), tr("Stile …"), [this, showDock] { showDock(m_stylesDock); });
    }
    if (kind != QLatin1String("image") && kind != QLatin1String("line")) {
        add(QStringLiteral("fill-uniform"), tr("Füllung …"), [this] { editUniformFill(); });
        add(QStringLiteral("fill-linear"), tr("Farbverlauf …"), [this] { editFountainFill(); });
    }
    if (kind != QLatin1String("image") && kind != QLatin1String("text"))
        add(QStringLiteral("outline-pen"), tr("Konturstift …"), [this] { editOutlinePen(); });
    if (kind == QLatin1String("rectangle") || kind == QLatin1String("shape"))
        add(QStringLiteral("corner-round"), tr("Ecken …"), [this, showDock] { showDock(m_cornersDock); });
    menu->addSeparator();
    add(QStringLiteral("tool-transform"), tr("Transformieren …"), [this] { showTransformDocker(0); });
    add(QStringLiteral("docker"), tr("Objekteigenschaften …"), [this, showDock] { showDock(m_propertiesDock); });
}

// --- Startseite über den Dokumenten -------------------------------------------------------------------------------

void MainWindow::showStartPage(bool show)
{
    if (show && m_documentless)
        show = false; // ohne Dokument ist die Startseite ohnehin da
    if (show == m_startOverlay) {
        if (m_simpleTopBar)
            m_simpleTopBar->setStartPageShown(show);
        return;
    }
    m_startOverlay = show;
    if (show) {
        m_startPanel->hideLoading();
        m_startPanel->setRecentFiles(recentFiles());
        m_workspace->setCurrentWidget(m_startPanel);
        // Wie ohne Dokument: Seitenleiste, Kontextleiste und Seitenstreifen weg (ausgegraut verwirrten sie), die Lage
        // merken (gilt auch, wenn die Perspektive gespeichert wird); die obere Leiste bleibt für den Weg zurück
        m_stateBeforeDocumentless = saveState(4);
        hideForDocumentless();
        if (m_simpleTopBar)
            m_simpleTopBar->show();
        // Befehle, die ein Dokument brauchen, ruhen wie ohne Dokument; die obere Leiste bleibt bedienbar (zurück)
        lockForDocumentless();
        if (m_simpleTopBar && m_lockedWidgets.removeAll(QPointer<QWidget>(m_simpleTopBar)) > 0)
            m_simpleTopBar->setEnabled(true);
        m_startPanel->setFocus();
        if (m_simpleHints)
            m_simpleHints->cancel();
    } else {
        m_workspace->setCurrentWidget(m_mdi);
        // Lage von vorher bzw. der inzwischen gewählten Perspektive (PerspectiveManager legt sie hier ab)
        if (!m_stateBeforeDocumentless.isEmpty())
            restoreState(m_stateBeforeDocumentless, 4);
        m_stateBeforeDocumentless.clear();
        if (m_perspectives)
            m_perspectives->refreshWidgets();
        if (m_simplePageStrip)
            m_simplePageStrip->applyPlacement(); // die gewählte Lage des Seitenstreifens gilt
        updateLabelMode();
        for (const QPointer<QAction>& a : std::as_const(m_lockedActions))
            if (a)
                a->setEnabled(true);
        for (const QPointer<QWidget>& w : std::as_const(m_lockedWidgets))
            if (w)
                w->setEnabled(true);
        m_lockedActions.clear();
        m_lockedWidgets.clear();
        updateActions();
        if (m_canvas)
            m_canvas->setFocus();
        if (m_simpleHints)
            m_simpleHints->maybeShow();
    }
    if (m_simpleTopBar)
        m_simpleTopBar->setStartPageShown(show);
}

// --- Herunterladen ------------------------------------------------------------------------------------------------

void MainWindow::showDownloadPanel()
{
    if (m_documentless)
        return;
    auto* panel = new DownloadPanel(m_editor.document().pageCount(), m_editor.currentPageIndex(), this);
    connect(panel, &DownloadPanel::downloadRequested, this,
            [this](download::Purpose purpose, const QList<int>& pages) { downloadFor(int(purpose), pages); });
    connect(panel, &DownloadPanel::checkRequested, this, [this](const QList<int>& pages) { showPrintCheck(pages); });
    QWidget* anchor = menuBar() && menuBar()->isVisible() ? static_cast<QWidget*>(menuBar()) : m_canvas;
    panel->popup(anchor);
}

QStringList MainWindow::downloadFor(int purposeId, const QList<int>& pages, const QString& givenPath, QString* errorOut)
{
    const auto purpose = download::Purpose(purposeId);
    const bool pdf = purpose == download::Purpose::PrintPdf || purpose == download::Purpose::SendPdf;
    if (purpose == download::Purpose::PrintPdf && !errorOut) {
        // Vor dem Druck prüfen: Ränder, Anschnitt, Bilder, Platzhalter, Schrift und das CI (PrintCheck.h)
        if (!checkBeforePrint(pages))
            return {};
    } else if (pdf && !errorOut && !confirmCiBeforeExport()) { // CI-Prüfung wie bei «Als PDF freigeben»
        return {};
    }
    QString path = givenPath;
    if (path.isEmpty()) {
        // Name wie beim Speichern; zur Druckerei mit dem Zusatz «druckfertig»
        QString suggestion = suggestedExportPath(download::suffix(purpose));
        if (purpose == download::Purpose::PrintPdf) {
            const QFileInfo info(suggestion);
            suggestion = info.absoluteDir().filePath(tr("%1 – druckfertig.pdf").arg(info.completeBaseName()));
        }
        path = download::askPath(this, purpose, suggestion);
        if (path.isEmpty())
            return {};
    }
    QStringList written;
    QStringList notes;
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Wird heruntergeladen: %1 …").arg(QFileInfo(path).fileName()));
        ok = download::write(*m_canvas, purpose, pages, path, documentBaseName(), &written, &error, &notes);
    }
    if (!ok) {
        if (errorOut)
            *errorOut = error;
        else
            QMessageBox::warning(this, download::title(purpose), tr("%1 konnte nicht geschrieben werden.\n\n%2").arg(QDir::toNativeSeparators(path), error));
        return written;
    }
    QSettings().setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
    // Rückmeldung mit dem Ort (Statusleiste; ohne Ghostscript auch, was fehlt)
    QString message = written.size() == 1
                          ? tr("Heruntergeladen: %1").arg(QDir::toNativeSeparators(written.first()))
                          : tr("%1 Dateien heruntergeladen nach %2").arg(written.size()).arg(QDir::toNativeSeparators(QFileInfo(path).absolutePath()));
    if (!notes.isEmpty())
        message += tr(" (ohne Ghostscript fehlt: %1)").arg(notes.join(QStringLiteral(", ")));
    statusBar()->showMessage(message, 10000);
    return written;
}

// --- Grösse ändern ------------------------------------------------------------------------------------------------

void MainWindow::resizeDocument()
{
    if (m_documentless)
        return;
    // Etikettendokument: die Grösse bestimmt der Bogen
    if (Options::instance().integer(QStringLiteral("doc/label/labels")) == 1) {
        editLabelSheet();
        return;
    }
    ResizeDocumentDialog dialog(documentBaseName(), m_editor.currentPage().size(), this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    resizeDocumentTo(dialog.chosenSize(), !dialog.changeThisDocument(), dialog.formatName());
}

bool MainWindow::resizeDocumentTo(const QSizeF& size, bool copy, const QString& formatName)
{
    if (m_documentless || size.width() < 1.0 || size.height() < 1.0)
        return false;
    const QString format = formatName.isEmpty() ? pageformat::sizeText(size, false) : formatName;
    if (copy) {
        // Kopie des Dokuments als neues, ungespeichertes Dokument; erst dann skalieren (ein Schritt in der Kopie)
        QString error;
        const QByteArray bytes = io::saveToBytes(m_editor.document(), &error);
        std::unique_ptr<Document> twin;
        if (!bytes.isEmpty())
            twin = io::loadFromBytes(bytes, &error);
        if (!twin) {
            QMessageBox::warning(this, tr("Grösse ändern"), tr("Die Kopie liess sich nicht anlegen.\n\n%1").arg(error));
            return false;
        }
        const QString name = documentBaseName();
        showDocument(std::move(twin), QString());
        // Name der Kopie: «Plakat (A4 Hochformat)»; Punkte würden den Namen beim Speichern abschneiden
        if (QMdiSubWindow* window = m_mdi->subWindowList(QMdiArea::CreationOrder).value(m_editor.activeDocumentIndex()))
            window->setProperty("sourceName", tr("%1 (%2)").arg(name, QString(format).replace(QLatin1Char('.'), QLatin1Char(','))));
    }
    if (!m_editor.scaleDocumentToPageSize(size, tr("Grösse ändern"))) {
        statusBar()->showMessage(tr("Das Seitenformat ist durch das CI gesperrt."), 8000);
        updateTitle();
        return false;
    }
    m_canvas->fitPage();
    updateTitle();
    if (m_simpleTopBar)
        m_simpleTopBar->refresh();
    statusBar()->showMessage(copy ? tr("Kopie im Format %1 angelegt; der Inhalt ist eingepasst und mittig.").arg(format)
                                  : tr("Format %1: der Inhalt ist eingepasst und mittig.").arg(format),
                             8000);
    return true;
}

// Einfügen › Layout … (ROKA 23.12.2026): die Layouts aus «Einfach» auch in «Fortgeschritten» und den Umsteiger-Perspektiven.
// Derselbe Inhalt wie das Register Layouts (Anlässe, Suche, Favoriten, zuletzt verwendet) in einem Dialog; ein Klick legt
// das Layout auf die Seite (bei belegter Seite mit der Frage hinzufügen/ersetzen) und schliesst den Dialog.
void MainWindow::insertLayoutDialog()
{
    if (!m_simpleSidebar)
        return;
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("insertLayoutDialog"));
    dialog.setWindowTitle(tr("Layout einfügen"));
    auto* box = new QVBoxLayout(&dialog);
    box->setContentsMargins(4, 10, 4, 12);
    box->setSpacing(8);
    auto* layouts = new simple::LayoutsRegister(*m_simpleSidebar, &dialog);
    layouts->setObjectName(QStringLiteral("insertLayoutBrowser"));
    box->addWidget(layouts, 1);
    auto* buttons = new QDialogButtonBox(&dialog);
    buttons->setContentsMargins(12, 0, 12, 0);
    buttons->addButton(tr("Schliessen"), QDialogButtonBox::RejectRole)->setObjectName(QStringLiteral("insertLayoutClose"));
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    box->addWidget(buttons);
    connect(m_simpleSidebar, &SimpleSidebar::layoutApplied, &dialog, &QDialog::accept);
    // Fläche wie die Schublade in «Einfach», die Rollbereiche der Layouts durchsichtig darauf
    theme::bind(&dialog, [&dialog] {
        dialog.setStyleSheet(theme::css(QStringLiteral(
            "QDialog#insertLayoutDialog { background: @panel; }"
            "QDialog#insertLayoutDialog QScrollArea, QDialog#insertLayoutDialog QScrollArea > QWidget > QWidget { background: transparent; border: none; }")));
    });
    // drei Spalten Vorschaubilder in handlicher Grösse (wie in der Schublade, etwas grösser); passt auf 1366 × 768
    const QRect area = screen() ? screen()->availableGeometry() : QRect(0, 0, 1366, 768);
    dialog.resize(std::min(540, area.width() - 80), std::min(660, area.height() - 70));
    // Hier ohne die Felder von «Einfach»: Hilfslinien an den Kanten der Felder, zum Einpassen von Fotos und Texten
    m_simpleSidebar->setLayoutGuides(true);
    dialog.exec();
    m_simpleSidebar->setLayoutGuides(false);
}

} // namespace vek
