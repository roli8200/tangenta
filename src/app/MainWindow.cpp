#include "MainWindow.h"
#include "AiDevice.h"
#include "CrossRefDialog.h"
#include "TableOfContents.h"
#include "TocDialog.h"
#include "StyleSheet.h"
#include "ViewportDialog.h"
#include <QFileSystemWatcher>
#include <QGuiApplication>
#include "SpreadsheetImport.h"
#include "Busy.h"
#include "MaterialLibrary.h"
#include "HelpButton.h"
#include "HelpWindow.h"
#include "Splash.h"
#include "StartupTrace.h"
#include "StartPanel.h"
#include "LabelModel.h"
#include "LanguageBar.h"
#include "CiDialogs.h"
#include "ProjectDocker.h"
#include "LanguagePicker.h"
#include "Ai.h"
#include "Languages.h"
#include "TemplateFields.h"
#include "PageTranslator.h"
#include "BusyStripe.h"
#include "UpdateCheck.h"
#include "TangentaStyle.h"

#include "Canvas.h"
#include "CustomToolbars.h"
#include "CutoutAssistant.h"
#include "ColorDialog.h"
#include "ColorPalette.h"
#include "DocumentPalette.h"
#include "RemoteDocument.h"
#include "TemplateDialog.h"
#include "TemplateLibrary.h"
#include "AdjustmentsDocker.h"
#include "DocumentIO.h"
#include "ExpressionSpinBox.h"
#include "FlyoutButton.h"
#include "GradientDialog.h"
#include "ImageObject.h"
#include "DisplayDepth.h"
#include "ImageDialogs.h"
#include "ImageSearch.h"
#include "ImageSearchDialog.h"
#include "ImagePool.h"
#include "TraceDialog.h"
#include "Icons.h"
#include "ObjectManager.h"
#include "PagesDocker.h"
#include "Options.h"
#include "RectangleObject.h"
#include "EllipseObject.h"
#include "OptionsDialog.h"
#include "CutTools.h"
#include "ShapingDocker.h"
#include "CornersDocker.h"
#include "TextDockers.h"
#include "PathEffectsDocker.h"
#include "Docker3D.h"
#include "Object3D.h"
#include "Render3DQueue.h"
#include "PrintMerge.h"
#include "TiledClones.h"
#include "CollectOutput.h"
#include "ExternalMcp.h"
#include "MediaDocker.h"
#include "EffectDockers.h"
#include "OutlineDialog.h"
#include "PatternDialog.h"
#include "QrCodeDialog.h"
#include "QrBillDialog.h"
#include "ChartDialog.h"
#include "ChartObject.h"
#include "BarcodeObject.h"
#include "ExportDialog.h"
#include "SvgImport.h"
#include "PdfImport.h"
#include "CdrImport.h"
#include "DxfImport.h"
#include "FontFile.h"
#include "FeedbackDialog.h"
#include "FontInstallDialog.h"
#include "FontMatchDialog.h"
#include "ImpositionDialog.h"
#include "PrintDialog.h"
#include "PdfExport.h"
#include "PdfSettingsDialog.h"
#include "PerspectiveDialog.h"
#include "SimpleHints.h"
#include "SimpleImageTools.h"
#include "SimplePageStrip.h"
#include "SimpleSidebar.h"
#include "PickTool.h"
#include "PlacePageDialog.h"
#include "PlacedPageObject.h"
#include "SimpleMockups.h"
#include "PropertyBar.h"
#include "Output.h"
#include "SpellChecker.h"
#include "SpellDialog.h"
#include "AiArtDialog.h"
#include "AiExpandDialog.h"
#include "AiGenerate.h"
#include "UpscaleDialog.h"
#include "AiImageDialog.h"
#include "MenuIcons.h"
#include "AiPanel.h"
#include "ScriptDocker.h"
#include "AlignDialog.h"
#include "TransformDocker.h"
#include "EditDockers.h"
#include "ShapeTool.h"
#include "CloneObject.h"
#include "SuperClipObject.h"
#include "BlendObject.h"
#include "PerspectiveTool.h"
#include "TableObject.h"
#include "TableTool.h"
#include "BitmapArt.h"
#include "BitmapFilters.h"
#include "BitmapEffect.h"
#include "TextTool.h"
#include "Language.h"
#include "UiScale.h"
#include "Theme.h"
#include "Ruler.h"

#include <QActionGroup>
#include <QKeyEvent>
#include <QPushButton>
#include <QRadioButton>
#include "MosaicDialogs.h"
#include <QDirIterator>
#include <QInputDialog>
#include <QBuffer>
#include <QUrl>
#include <QDesktopServices>
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QFormLayout>
#include <QPrintDialog>
#include <QPrintPreviewDialog>
#include <QPrinter>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QComboBox>
#include <QDockWidget>
#include <QFile>
#include <QFileDialog>
#include <QImageReader>
#include <QFileInfo>
#include <QElapsedTimer>
#include <QGridLayout>
#include <QProgressBar>
#include <QScrollBar>
#include <QHBoxLayout>
#include <QFrame>
#include <QScopeGuard>
#include <QStackedWidget>
#include <QTimer>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QProcess>
#include <QMenuBar>
#include <QMessageBox>
#include <QPainter>
#include <QScreen>
#include <QScrollArea>
#include <QStyle>
#include <QSettings>
#include <QDir>
#include <QStandardPaths>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>
#include <QStatusBar>
#include <QTabBar>
#include <QToolBar>
#include <QPointer>
#include <QToolButton>
#include <QVBoxLayout>

#include <cmath>

#ifdef Q_OS_WIN
#include <shlobj.h>
#endif

namespace vek {

namespace {

// Ein Knopf so hoch wie ein anderer: «KI-Assistent» neben «Ausrichten an» (mit Symbol wäre er sonst höher, ROKA 24.12.2026)
class SameHeightToolButton final : public QToolButton {
public:
    SameHeightToolButton(QToolButton* match, QWidget* parent)
        : QToolButton(parent), m_match(match)
    {
    }
    QSize sizeHint() const override { return matched(QToolButton::sizeHint()); }
    QSize minimumSizeHint() const override { return matched(QToolButton::minimumSizeHint()); }

private:
    QSize matched(QSize size) const
    {
        if (m_match)
            size.setHeight(m_match->sizeHint().height());
        return size;
    }
    QPointer<QToolButton> m_match;
};

} // namespace


// Füllung und Kontur der Auswahl in der Statusleiste, wie unten rechts
class StyleIndicator : public QWidget {
public:
    explicit StyleIndicator(QWidget* parent = nullptr) : QWidget(parent)
    {
        setMinimumWidth(300);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    }
    void setStyle(const std::optional<Style>& style)
    {
        m_style = style;
        // Für Screenreader (und Tests): dieselben Zeilen, die das Feld zeichnet
        setAccessibleDescription(m_style ? fillText() + QLatin1Char('\n') + strokeText() : QString());
        update();
    }
    QSize sizeHint() const override { return QSize(300, 2 * fontMetrics().height() + 4); }

protected:
    static QString describe(const std::optional<Color>& c)
    {
        return c ? QStringLiteral("R:%1 G:%2 B:%3 (%4)").arg(c->r).arg(c->g).arg(c->b).arg(c->toHex().toUpper()) : MainWindow::tr("Keine");
    }
    QString fillExtra() const { return m_style && m_style->fill.isGradient() ? MainWindow::tr("  Farbverlauf") : QString(); }
    // Konturbreite in der Sprache der Oberfläche (Deutsch: 0,200 mm), nicht in der Regionaleinstellung des Systems
    QString strokeExtra() const
    {
        return m_style && m_style->stroke ? QStringLiteral("  %1 mm").arg(uiLocale().toString(m_style->strokeWidth, 'f', 3)) : QString();
    }
    QString fillText() const { return describe(m_style->fill.representativeColor()) + fillExtra(); }
    QString strokeText() const { return describe(m_style->stroke) + strokeExtra(); }

    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        const int lineH = height() / 2;
        auto row = [&](int y, const QString& iconName, const std::optional<Color>& c, const QString& extra) {
            p.drawPixmap(0, y + (lineH - 16) / 2, icon(iconName).pixmap(16));
            const QRect swatch(22, y + (lineH - 12) / 2, 12, 12);
            if (c) {
                p.fillRect(swatch, c->toQColor());
            } else {
                p.fillRect(swatch, Qt::white);
                p.setPen(Qt::black);
                p.drawLine(swatch.topLeft(), swatch.bottomRight());
                p.drawLine(swatch.topRight(), swatch.bottomLeft());
            }
            p.setPen(QColor(120, 120, 120));
            p.drawRect(swatch.adjusted(0, 0, -1, -1));
            p.setPen(palette().color(QPalette::WindowText));
            p.drawText(QRect(40, y, width() - 40, lineH), Qt::AlignVCenter, describe(c) + extra);
        };
        if (!m_style)
            return;
        row(0, QStringLiteral("tool-fill"), m_style->fill.representativeColor(), fillExtra());
        row(lineH, QStringLiteral("tool-outline"), m_style->stroke, strokeExtra());
    }

private:
    std::optional<Style> m_style;
};

namespace {

// Inhalt eines Andockfensters erst beim ersten Anzeigen bauen (Startzeit, ROKA 17.12.2026); bis dahin leer
class LazyPanel final : public QWidget
{
public:
    LazyPanel(std::function<QWidget*(QWidget*)> factory, QWidget* parent) : QWidget(parent), m_factory(std::move(factory))
    {
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QWidget::showEvent(event);
        if (!m_factory)
            return;
        startuptrace::Scope trace("Andockfenster bei Bedarf bauen");
        layout()->addWidget(m_factory(this));
        m_factory = nullptr;
    }

private:
    std::function<QWidget*(QWidget*)> m_factory;
};


QString fileFilter()
{
    return MainWindow::tr("TANGENTA-Dokument (*.%1)").arg(QLatin1String(io::FileSuffix));
}

QString templateFilter()
{
    return MainWindow::tr("TANGENTA-Vorlage (*.%1)").arg(QLatin1String(io::TemplateSuffix));
}

// Zahlen der Statusleiste in der Sprache der Oberfläche (Deutsch: 210,0 × 297,0 mm), wie in «Einfach»
QString number(double v, int decimals = 3)
{
    return uiLocale().toString(v, 'f', decimals);
}

} // namespace

// Dokumentfenster im MDI-Arbeitsbereich. Aktiv enthält es die Zeichenfläche, sonst zeigt es
// das Standbild der letzten Ansicht. Schliessen fragt das Hauptfenster (Speichern?).
class DocumentWindow final : public QMdiSubWindow {
public:
    DocumentWindow(std::function<bool(DocumentWindow*)> onClose) : m_onClose(std::move(onClose))
    {
        setAttribute(Qt::WA_DeleteOnClose, false);
        auto* view = new SnapshotView;
        // Standbild der Zeichnung: echte Farben auch im dunklen Farbschema
        view->setProperty("documentPreview", true);
        auto* layout = new QVBoxLayout(view);
        layout->setContentsMargins(0, 0, 0, 0);
        setWidget(view);
        QIcon icon(QStringLiteral(":/brand/tangenta-16.png"));
        icon.addFile(QStringLiteral(":/brand/tangenta-32.png"));
        setWindowIcon(TangentaStyle::documentIcon(icon));
    }
    void setSnapshot(const QPixmap& pixmap)
    {
        static_cast<SnapshotView*>(widget())->snapshot = pixmap;
        widget()->update();
    }

protected:
    void closeEvent(QCloseEvent* e) override
    {
        // Das Hauptfenster entfernt das Fenster selbst, wenn es geschlossen werden darf
        e->ignore();
        if (m_onClose)
            m_onClose(this);
    }

private:
    struct SnapshotView final : QWidget {
        QPixmap snapshot;
        void paintEvent(QPaintEvent*) override
        {
            if (!layout() || layout()->count() > 0)
                return;
            QPainter p(this);
            p.fillRect(rect(), theme::isDark() ? theme::color(theme::Ui::Desk) : palette().color(QPalette::Mid));
            p.drawPixmap(0, 0, snapshot);
        }
    };
    std::function<bool(DocumentWindow*)> m_onClose;
};

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    startuptrace::Steps steps;
    steps.next("Wörterbücher, 3D-Materialien");
    installEnterAppliesFilter();
    {
        // Wörterbücher: neben dem Programm, unter share/tangenta (Linux), im App-Paket (macOS), sonst im Quellbaum
        const QString app = QCoreApplication::applicationDirPath();
        SpellChecker& sc = SpellChecker::instance();
        if (sc.searchPaths().isEmpty())
            sc.setSearchPaths({app + QStringLiteral("/dictionaries"), app + QStringLiteral("/../share/tangenta/dictionaries"),
                               app + QStringLiteral("/../Resources/dictionaries"), QStringLiteral(VEK_DICTIONARY_SOURCE)});
        sc.setUserDictionary(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                             + QStringLiteral("/benutzerwoerterbuch.txt"));
        // 3D-Materialbibliothek: mitgeliefert wie die Wörterbücher, Heruntergeladenes im Benutzerordner
        if (d3::library::searchPaths().isEmpty())
            d3::library::setSearchPaths({app + QStringLiteral("/materials3d"), app + QStringLiteral("/../share/tangenta/materials3d"),
                                         app + QStringLiteral("/../Resources/materials3d"), QStringLiteral(VEK_MATERIALS3D_SOURCE)});
        if (d3::library::userDirectory().isEmpty())
            d3::library::setUserDirectory(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + QStringLiteral("/materials3d"));
        d3::library::setLanguage(activeLanguage());
    }
    setDockOptions(QMainWindow::AllowTabbedDocks | QMainWindow::AnimatedDocks);
    // Leisten im klassischen Stil: flach, feine Trennlinien, kompakte Felder mit dünnem Rand.
    // Nur Leisten sind gemeint; Dialoge behalten den Systemstil.
    static const QString kBarSheet = QStringLiteral(R"(
        QToolBar { background: @bar; border: none; border-bottom: 1px solid @barBorder; spacing: 1px; padding: 1px 3px; }
        QToolBar::separator { background: @barSeparator; width: 1px; height: 1px; margin: 4px 5px; }
        QToolBar QToolButton { border: 1px solid transparent; border-radius: 2px; padding: 2px; background: transparent; }
        QToolBar QToolButton:hover { background: @hover; border-color: @hoverBorder; }
        QToolBar QToolButton:pressed, QToolBar QToolButton:checked { background: @checked; border-color: @checkedBorder; }
        QToolBar QToolButton:disabled { background: transparent; border-color: transparent; }
        QToolBar QFrame#barSeparator { background: @barSeparator; }
        QToolBar QLabel { color: @barText; }
        QToolBar QAbstractSpinBox, QToolBar QComboBox {
            background: @field; border: 1px solid @fieldBorder; border-radius: 2px;
            padding: 0px 3px; min-height: 15px; selection-background-color: @accent; }
        QToolBar QAbstractSpinBox[stacked="true"] { padding: 1px 3px; min-height: 17px; }
        QToolBar QAbstractSpinBox[stacked="true"] { min-height: 13px; max-height: 13px; }
        QToolBar QAbstractSpinBox:focus, QToolBar QComboBox:focus, QToolBar QComboBox:on { border-color: @accent; }
        QToolBar QAbstractSpinBox:disabled, QToolBar QComboBox:disabled { background: @bar; color: @disabledText; border-color: @barSeparator; }
        QToolBar QComboBox { padding-right: 16px; }
        QToolBar QComboBox::drop-down { width: 15px; border: none; border-left: 1px solid @dropBorder; }
        QToolBar QComboBox::down-arrow { image: url(@arrowDown); width: 12px; height: 12px; }
        QToolBar QAbstractSpinBox::up-button, QToolBar QAbstractSpinBox::down-button {
            width: 13px; border: none; border-left: 1px solid @dropBorder; background: @spinButton; }
        QToolBar QAbstractSpinBox::up-button { subcontrol-position: top right; }
        QToolBar QAbstractSpinBox::down-button { subcontrol-position: bottom right; }
        QToolBar QAbstractSpinBox::up-button:hover, QToolBar QAbstractSpinBox::down-button:hover { background: @hover; }
        QToolBar QAbstractSpinBox::up-arrow { image: url(@arrowUp); width: 10px; height: 10px; }
        QToolBar QAbstractSpinBox::down-arrow { image: url(@arrowDown); width: 10px; height: 10px; }
        QToolBar QToolButton::menu-indicator { image: none; width: 0px; }
        QToolBar QToolButton#snapButton, QToolBar QToolButton#aiAssistantButton {
            border: 1px solid @snapBorder; background: @field; padding: 2px 18px 2px 6px; }
        QToolBar QToolButton#snapButton:hover, QToolBar QToolButton#aiAssistantButton:hover { background: @hover; border-color: @hoverBorder; }
        QToolBar QToolButton#snapButton::menu-indicator, QToolBar QToolButton#aiAssistantButton::menu-indicator {
            image: url(@arrowDown); width: 12px; height: 12px;
            subcontrol-origin: padding; subcontrol-position: right center; right: 3px; }
        QMenu { background: @menu; border: 1px solid @menuBorder; padding: 3px 0px; }
        QMenu::item { padding: 4px 26px 4px 8px; color: @menuText; border: 1px solid transparent; margin: 0px 3px; }
        QMenu::item:selected { background: @menuSelected; border-color: @menuSelectedBorder; border-radius: 2px; }
        QMenu::item:disabled { color: @disabledText; }
        QMenu::icon { padding-left: 6px; }
        QMenu[checkColumn="true"]::item { padding-left: 30px; }
        QMenu[checkColumn="true"]::icon { padding-left: 50px; }
        QMenu::separator { height: 1px; background: @menuSeparator; margin: 3px 8px; }
        QMenu#flyout::item { padding: 5px 30px 5px 8px; }
        QMenu#flyout::indicator { width: 0px; }
        QMenu#flyout::icon:checked { background: @checked; border: 1px solid @checkedBorder; border-radius: 2px; }
    )");
    steps.next("Stilvorlage der Leisten");
    theme::bind(this, [this] { setStyleSheet(theme::css(kBarSheet)); });
    steps.next("Zeichenfläche, Startseite, erstes Dokument");
    m_canvasArea = createCanvasArea();
    m_mdi = new QMdiArea(this);
    {
        // Fläche hinter nicht maximierten Dokumentfenstern: im dunklen Schema wie die Ablage
        const QBrush lightBackground = m_mdi->background();
        theme::bind(m_mdi, [this, lightBackground] {
            m_mdi->setBackground(theme::isDark() ? QBrush(theme::color(theme::Ui::Desk).darker(115)) : lightBackground);
        });
    }
    m_mdi->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_mdi->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    // Arbeitsbereich: die Fenster der Dokumente oder, ohne Dokument, der Startbereich (ROKA 30.11.)
    m_workspace = new QStackedWidget(this);
    m_workspace->addWidget(m_mdi);
    m_startPanel = new StartPanel(m_workspace);
    m_workspace->addWidget(m_startPanel);
    setCentralWidget(m_workspace);
    // «Neues Dokument …» auf der Startseite fragt immer nach Format, Seiten und Ansicht (auch Buchansicht)
    // Anlegen und Öffnen auf der Startseite (auch Ablegen von Dateien) fragen nach der Perspektive
    connect(m_startPanel, &StartPanel::newRequested, this, [this] { withPerspectiveQuestion([this] { newDocument(true); }); });
    connect(m_startPanel, &StartPanel::openRequested, this, [this] { withPerspectiveQuestion([this] { open(); }); });
    connect(m_startPanel, &StartPanel::templateRequested, this, [this] { withPerspectiveQuestion([this] { newFromTemplate(); }); });
    connect(m_startPanel, &StartPanel::fileRequested, this,
            [this](const QString& path) { withPerspectiveQuestion([this, path] { openFile(path); }); });
    connect(m_startPanel, &StartPanel::helpRequested, this, [this] { showHelp(QStringLiteral("first-start")); });
    // Startseite mit Suche (Perspektiven B3): Format bzw. Vorlage anlegen, mit der Frage nach der Perspektive
    connect(m_startPanel, &StartPanel::formatRequested, this, [this](const QString& name, const QSizeF& size, bool pixels) {
        const QJsonObject units{{QStringLiteral("doc/rulers/units"), 5}, {QStringLiteral("doc/rulers/unitsV"), 5}}; // Pixel
        withPerspectiveQuestion([this, size, pixels, units] { createDocument(size, 1, false, false, pixels ? units : QJsonObject()); }, name);
    });
    connect(m_startPanel, &StartPanel::labelsRequested, this,
            [this] { withPerspectiveQuestion([this] { newLabelDocument(); }, tr("Etiketten")); });
    connect(m_startPanel, &StartPanel::templateOpenRequested, this,
            [this](const QString& path, const QString& title) { withPerspectiveQuestion([this, path] { openFile(path); }, title); });
    connect(m_startPanel, &StartPanel::videosRequested, this, [] {
        QDesktopServices::openUrl(QUrl(QStringLiteral("https://www.youtube.com/channel/UCaCO4A6aae508OXRuN7OF1g")));
    });
    {
        auto* first = new DocumentWindow([this](DocumentWindow* w) { return closeDocumentWindow(w); });
        m_windows.append(first);
        m_mdi->addSubWindow(first);
        attachCanvas(first);
        first->showMaximized();
    }
    connect(m_mdi, &QMdiArea::subWindowActivated, this, &MainWindow::onSubWindowActivated);
    steps.next("Menüs und Leisten");
    m_customBars = new CustomToolbars(this); // vor den Leisten: die Standardleiste gehört dazu
    // Perspektiven «Einfach» / «Fortgeschritten» (ROKA 14.12.2026): vor den Menüs, Fenster › Perspektive gehört dazu
    m_perspectives = new PerspectiveManager(this);
    createMenusAndToolbars();
    steps.next("Werkzeugkasten");
    createToolbox();
    steps.next("Andockfenster");
    createDockers();
    steps.next("Menüsymbole");
    assignMenuIcons(menuBar());
    steps.next("tangenta:-Links und Vorschau-Handler registrieren");
    registerUrlProtocol();
    registerThumbnailHandler();
    steps.next("CI-Prüfung (setupCi)");
    setupCi();
    steps.next("Seitenleiste «Einfach»");
    createSimpleSidebar(); // «Einfach»: Seitenleiste (Etappe B1), vor den Vorgaben der Perspektiven
    steps.next("Befehlssuche, Druckprüfung");
    createSearchAndCheck(); // Befehlssuche, Vor dem Druck prüfen, Sicherheitsabstand, Spalten (Teil C)
    steps.next("Farbpaletten");

    // Farbpalette ganz rechts, ausserhalb der Andockfenster: als feste Leiste im
    // rechten Leistenbereich, der immer rechts vom Andockbereich liegt. Andockfenster bilden davor
    // senkrechte Reiter; die Palette gehört nie dazu.
    auto* colors = new ColorPalette(this);
    colors->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    auto* paletteBar = new QToolBar(tr("Farbpalette"), this);
    paletteBar->setObjectName(QStringLiteral("palette"));
    paletteBar->setMovable(false);
    paletteBar->setFloatable(false);
    paletteBar->setContextMenuPolicy(Qt::PreventContextMenu);
    paletteBar->setStyleSheet(QStringLiteral("QToolBar#palette { padding: 0px; spacing: 0px; border: none; }"));
    paletteBar->addWidget(colors);
    addToolBar(Qt::RightToolBarArea, paletteBar);
    // Eigene Symbolleisten (Optionen > Anpassung): vor restoreState, damit ihre Lage zurückkommt
    m_customBars->load();
    // Erst dem Werkzeug anbieten (z.B. Farbstopp der interaktiven Füllung), sonst auf die Auswahl
    connect(colors, &ColorPalette::fillChosen, this, [this](std::optional<Color> c) {
        if (!m_canvas->offerPaletteColor(c, true))
            m_editor.setSelectionFill(c ? Fill::solid(*c) : Fill::none());
    });
    connect(colors, &ColorPalette::strokeChosen, this, [this](std::optional<Color> c) {
        if (!m_canvas->offerPaletteColor(c, false))
            m_editor.setSelectionStroke(c);
    });

    // Dokumentpalette (ROKA 03.12.): Leiste unten über der Statusleiste mit den Farben des Dokuments
    auto* docColors = new DocumentPalette(this);
    auto* docBar = new QToolBar(tr("Dokumentpalette"), this);
    docBar->setObjectName(QStringLiteral("documentPaletteBar"));
    docBar->setMovable(false);
    docBar->setFloatable(false);
    docBar->setContextMenuPolicy(Qt::PreventContextMenu);
    docBar->setStyleSheet(QStringLiteral("QToolBar#documentPaletteBar { padding: 0px; spacing: 0px; border: none; }"));
    docBar->addWidget(docColors);
    addToolBar(Qt::BottomToolBarArea, docBar);
    m_documentPaletteAction = docBar->toggleViewAction();
    m_documentPaletteAction->setText(tr("Dokument&palette"));
    m_documentPaletteAction->setIcon(icon(QStringLiteral("color-palettes")));
    auto refreshDocColors = [this, docColors] {
        docColors->setColors(m_editor.document().paletteColors(), DocumentPalette::documentColors(m_editor.document()));
        QList<std::pair<Color, QString>> locked;
        for (const ci::ResolvedElement& r : m_editor.ciLink().elements)
            if (const std::optional<Color> c = r.element.color(); c && r.element.locked)
                locked << std::pair{*c, r.origin.name};
        docColors->setLockedColors(locked);
    };
    docColors->setSelectionColors([this] { return DocumentPalette::colorsOf(m_editor.selectedObjects()); });
    connect(docColors, &DocumentPalette::ownColorsChanged, this,
            [this](const QList<Color>& colors) { m_editor.setPaletteColors(colors, tr("Dokumentpalette ändern")); });
    connect(&m_editor, &Editor::documentChanged, docColors, refreshDocColors);
    connect(&m_editor, &Editor::documentReplaced, docColors, refreshDocColors);
    refreshDocColors();
    connect(docColors, &DocumentPalette::fillChosen, this, [this](std::optional<Color> c) {
        if (!m_canvas->offerPaletteColor(c, true))
            m_editor.setSelectionFill(c ? Fill::solid(*c) : Fill::none());
    });
    connect(docColors, &DocumentPalette::strokeChosen, this, [this](std::optional<Color> c) {
        if (!m_canvas->offerPaletteColor(c, false))
            m_editor.setSelectionStroke(c);
    });

    // Statusleiste: Mausposition | Objektinfo | Füllung/Kontur
    steps.next("Statusleiste, Verbindungen");
    m_positionLabel = new QLabel(this);
    m_positionLabel->setObjectName(QStringLiteral("statusPosition"));
    m_positionLabel->setMinimumWidth(180);
    m_infoLabel = new QLabel(this);
    m_infoLabel->setObjectName(QStringLiteral("statusInfo"));
    m_infoLabel->setAlignment(Qt::AlignCenter);
    m_infoLabel->setMinimumWidth(40); // darf schmaler werden als ihr Text, wenn unten rechts ein Vorgang läuft
    m_styleIndicator = new StyleIndicator(this);
    m_styleIndicator->setObjectName(QStringLiteral("statusStyle"));
    statusBar()->addWidget(m_positionLabel);
    statusBar()->addWidget(m_infoLabel, 1);
    // Lange Vorgänge (Speichern, PDF, Drucken, Export, Öffnen): Text und Balken unten rechts (ROKA 27.11.), seit 30.11.
    // als farbiges Feld mit grossem Balken und mit Sanduhr, damit man gleich sieht, dass TANGENTA arbeitet
    m_busyPanel = new QWidget(this);
    m_busyPanel->setObjectName(QStringLiteral("busyPanel"));
    {
        auto* row = new QHBoxLayout(m_busyPanel);
        row->setContentsMargins(6, 0, 8, 0);
        row->setSpacing(8);
        m_busySpinner = new BusySpinner(m_busyPanel);
        row->addWidget(m_busySpinner);
        m_busyLabel = new QLabel(m_busyPanel);
        m_busyLabel->setObjectName(QStringLiteral("busyLabel"));
        QFont bold = m_busyLabel->font();
        bold.setWeight(QFont::DemiBold);
        m_busyLabel->setFont(bold);
        theme::bind(m_busyLabel, [this] { m_busyLabel->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::DarkBlue))); });
        // Der Text weicht nie; enger wird zuerst die Seiteninfo in der Mitte, dann der Balken
        m_busyLabel->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);
        row->addWidget(m_busyLabel);
        m_busyBar = new BusyStripe(m_busyPanel);
        m_busyBar->setObjectName(QStringLiteral("busyBar"));
        m_busyBar->setAccessibleName(tr("Fortschritt"));
        m_busyBar->setFixedHeight(10);
        m_busyBar->setMaximumWidth(240);
        row->addWidget(m_busyBar, 1);
    }
    m_busyLabel->setMinimumWidth(m_busyLabel->fontMetrics().horizontalAdvance(tr("Datei wird gespeichert …") + QStringLiteral("  100 %"))
                                 + 4);
    m_busyPanel->hide();
    statusBar()->addPermanentWidget(m_busyPanel);
    // Ein- und Ausblenden ändert die Höhe der Statusleiste nicht (sonst sässe eine gerade eingepasste Seite danach
    // verschoben, Prüfstand 27.11.): feste Mindesthöhe statt reserviertem Platz. Der reservierte Platz kostete in der
    // Breite gut 400 px, die Objektinfo in der Mitte wurde abgeschnitten (ROKA 15.12.2026)
    statusBar()->setMinimumHeight(std::max(m_busyPanel->sizeHint().height(), m_styleIndicator->sizeHint().height()) + 4);
    {
        // Ohne Dokument ausgeblendet; die Statusleiste behält ihre Höhe
        QSizePolicy policy = m_styleIndicator->sizePolicy();
        policy.setRetainSizeWhenHidden(true);
        m_styleIndicator->setSizePolicy(policy);
    }
    statusBar()->addPermanentWidget(m_styleIndicator);
    m_busyDelay = new QTimer(this);
    m_busyDelay->setSingleShot(true);
    m_busyDelay->setInterval(400);
    connect(m_busyDelay, &QTimer::timeout, this, [this] {
        m_busyBackgroundDue = m_busyBackground;
        refreshBusy();
    });
    // KI-Modelle: fällt eines von der Grafikkarte auf den Prozessor zurück, einmal unten in der Statusleiste sagen
    {
        QPointer<MainWindow> self(this);
        aidevice::setNoticeHandler([self](const QString& message) {
            QMetaObject::invokeMethod(
                qApp,
                [self, message] {
                    if (self)
                        self->statusBar()->showMessage(message, 15000);
                },
                Qt::QueuedConnection);
        });
    }
    {
        auto clock = std::make_shared<QElapsedTimer>();
        busy::setHandler({[this, clock](const QString& what, busy::Kind kind) {
                              if (kind == busy::Kind::Background) {
                                  // Hintergrund: erst zeigen, wenn es länger dauert (kurze Neuberechnungen flackern sonst)
                                  m_busyBackground = true;
                                  m_busyBackgroundText = what;
                                  m_busyDelay->start();
                                  return;
                              }
                              m_busyBlocking = true;
                              m_busyBlockingText = what;
                              m_busyBar->setProgress(0, 0);
                              if (m_startPanel && m_documentless)
                                  m_startPanel->setProgress(0, 0);
                              refreshBusy();
                              clock->start();
                              // gleich zeigen, bevor die Arbeit beginnt
                              QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
                          },
                          [this, clock](int done, int total) {
                              if (total > 0) {
                                  m_busyBar->setProgress(done, total);
                                  if (m_startPanel && m_documentless)
                                      m_startPanel->setProgress(done, total);
                                  const int percent = qRound(100.0 * std::clamp(done, 0, total) / total);
                                  m_busyLabel->setText(QStringLiteral("%1  %2 %").arg(m_busyBlockingText).arg(percent));
                              }
                              // höchstens zehnmal je Sekunde neu zeichnen
                              if (clock->elapsed() >= 100) {
                                  clock->restart();
                                  QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
                              }
                          },
                          [this](busy::Kind kind) {
                              if (kind == busy::Kind::Background) {
                                  m_busyBackground = false;
                                  m_busyBackgroundDue = false;
                                  m_busyDelay->stop();
                              } else {
                                  m_busyBlocking = false;
                              }
                              refreshBusy();
                          }});
    }

    connect(m_canvas, &Canvas::cursorMoved, this, [this](const QPointF& doc) {
        if (std::isnan(doc.x()))
            m_positionLabel->clear();
        else
            m_positionLabel->setText(Options::instance().positionText(doc));
    });
    connect(m_canvas, &Canvas::viewChanged, this, &MainWindow::updateZoomCombo);
    connect(m_canvas, &Canvas::contextMenuRequested, this, &MainWindow::showObjectContextMenu);
    connect(m_canvas, &Canvas::guideContextMenuRequested, this, &MainWindow::showGuideContextMenu);
    connect(m_canvas, &Canvas::baselineContextMenuRequested, this, &MainWindow::showBaselineContextMenu);
    connect(m_canvas, &Canvas::pageContextMenuRequested, this, &MainWindow::showPageContextMenu);
    connect(m_canvas, &Canvas::objectEditRequested, this, &MainWindow::editObject);
    connect(m_canvas, &Canvas::vectorFilesDropped, this, [this](const QStringList& paths, const QPointF& at) {
        for (const QString& path : paths)
            importVectorFile(path, false, at);
    });
    connect(&m_editor, &Editor::documentChanged, this, [this] {
        // Ohne Dokument hat etwas das ruhende leere Dokument verändert (Skript, MCP, ein Kürzel): dann zeigen
        if (m_documentless && m_editor.document().isModified())
            setDocumentless(false);
        rebuildPageTabs();
        updateActions();
        updateStatus();
    });
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        rebuildPageTabs();
        updateActions();
        updateTitle();
        updateStatus();
        // verknüpfte Tabellen: Datei kann sich geändert haben, seit das Dokument zu war; weiter beobachten
        QTimer::singleShot(0, this, [this] {
            for (const QString& path : m_editor.tableLinks())
                if (QFileInfo::exists(path))
                    refreshTableLink(path);
            watchTableLinks();
            // Platzierte Seiten: Quelldateien laden (auch geänderte), beobachten, fehlende melden
            m_editor.refreshPlacedPages();
            watchPlacedPages();
            if (const int broken = int(m_editor.brokenPlacedPages().size()); broken > 0)
                statusBar()->showMessage(tr("%n platzierte Seite(n) ohne Quelle (Datei oder Seite fehlt, oder Selbstbezug).", nullptr, broken),
                                         10000);
            else
                for (const DrawObject* o : m_editor.document().allObjects())
                    if (const auto* bill = node_cast<QrBillObject>(o); bill && bill->creditorMissing()) {
                        statusBar()->showMessage(tr("QR-Rechnung: %1").arg(QrBillObject::missingCreditorText()), 15000);
                        break;
                    }
        });
    });
    connect(&m_editor, &Editor::selectionChanged, this, [this] {
        updateActions();
        updateStatus();
    });
    connect(&m_editor, &Editor::currentPageChanged, this, [this] {
        rebuildPageTabs();
        updateStatus();
    });
    connect(&m_editor, &Editor::modifiedChanged, this, [this] { updateTitle(); });
    connect(QApplication::clipboard(), &QClipboard::dataChanged, this, &MainWindow::updateActions);

    steps.next("Seitenreiter, Aktionen, Titel");
    rebuildPageTabs();
    updateActions();
    updateTitle();
    updateStatus();

    steps.next("Optionen und Tastenkürzel anwenden");
    // Optionen: Vorgaben der Menübefehle merken, eigene Tastenkürzel und Einstellungen anwenden
    Options::instance().attach(&m_editor);
    // QR-Rechnung: Zahlungsempfänger aus Extras › Optionen › Global › QR-Rechnung (danach bei jeder Änderung von selbst)
    Options::instance().publishQrBillCreditor();
    connect(&Options::instance(), &Options::changed, this, &MainWindow::applyOptions);
    applyShortcuts();
    applyOptions();

    steps.next("Fensterlage, Perspektiven");
    QSettings settings;
    m_editor.shapeDefaults().blurSteps = settings.value(QStringLiteral("bake/steps"), 48).toInt();
    m_editor.shapeDefaults().blurBands = settings.value(QStringLiteral("bake/bands"), 32).toInt();
    if (!restoreGeometry(settings.value(QStringLiteral("window/geometry")).toByteArray())) {
        const QRect avail = screen()->availableGeometry();
        resize(std::min(1400, avail.width() * 9 / 10), std::min(900, avail.height() * 9 / 10));
    }
    // Perspektiven: Lage der Leisten und Andockfenster je Perspektive (ohne Dokument die vor der Startseite gemerkte)
    // Startseite ohne Dokument oder über den Dokumenten («Startseite» in «Einfach»): die Lage davor zählt
    m_perspectives->setHost({[this] {
                                 return (m_documentless || m_startOverlay) && !m_stateBeforeDocumentless.isEmpty() ? m_stateBeforeDocumentless
                                                                                                                  : saveState(4);
                             },
                             [this](const QByteArray& state) {
                                 if (m_documentless || m_startOverlay)
                                     m_stateBeforeDocumentless = state; // gilt beim Verlassen der Startseite
                                 else
                                     restoreState(state, 4);
                             },
                             [this] { return m_documentless || m_startOverlay; }});
    // Beim Schreiben (Textwerkzeug) gehören einzelne Buchstaben dem Text, nicht den Kürzeln einer Perspektive
    m_perspectives->setTypingGuard([this] { return m_canvas->toolId() == ToolId::Text && m_canvas->textTool().capturesKeyboard(); });
    connect(m_perspectives, &PerspectiveManager::changed, this, [this] {
        applyBarOptions();
        if (m_documentless) {
            // Startseite: in «Einfach» auch ohne Standardleiste (die Lage der Perspektive gilt erst beim Verlassen)
            if (m_standardBar && m_perspectives->current() == Perspective::Simple)
                m_standardBar->hide();
            hideForDocumentless();
            lockForDocumentless();
        }
    });
    // «Einfach», Etappe B2: obere Leiste, Seitenstreifen, kurze Stufe der Eigenschaftsleiste (MainWindowSimple.cpp)
    steps.next("Leisten «Einfach»");
    setupSimpleBars();
    // Für Umsteiger: «Adobe® Illustrator®» und «Adobe® InDesign®», Anordnung und Kürzel (MainWindowSwitchers.cpp)
    steps.next("Perspektiven-Umschalter");
    setupSwitcherPerspectives();
    // Eingebaute Vorgaben (wie frisch installiert), dann die Perspektive beim Start mit ihrer Lage. 4: Andockfenster als
    // Reiter (ältere Stände hatten sie übereinander). «Fortgeschritten» übernimmt nach dem Update window/state.
    steps.next("Perspektiven: Vorgaben");
    m_perspectives->captureDefaults({m_propertyBar});
    steps.next("Perspektive wiederherstellen");
    m_perspectives->start(settings.value(QStringLiteral("window/state")).toByteArray());
    m_canvas->setFocus();
}

MainWindow::~MainWindow()
{
    busy::setHandler({});
    aidevice::setNoticeHandler({});
    ColorDialog::setRestriction({}); // fragt sonst das Dokument dieses Fensters (CI-Farben)
    setBusyCursor(-1);
    // Etikettenansicht: was dieses Fenster als Vorgabe in TextObject gesetzt hat, räumt es auf (Datensatz, Verkleinern, Hinterlegung)
    TextObject::setDefaultMergeRecord({});
    TextObject::setDefaultShrink({});
    TextObject::setHighlightFields(false);
    TextObject::setMarkMergedValues(false);
    TextObject::setKnownFields({});
    // Ein Feld der Eigenschaftsleiste übernimmt seine Eingabe beim Fokusverlust und schreibt dabei
    // in m_editor. Das muss jetzt geschehen: Beim Schliessen in ~QWidget gibt es m_editor nicht mehr.
    if (QWidget* f = QApplication::focusWidget(); f && isAncestorOf(f))
        f->clearFocus();
    // Der Arbeitsbereich meldet beim Abbau noch Fensterwechsel; dann gibt es MainWindow nicht mehr
    m_mdi->disconnect(this);
    // Eigene Leisten vor den Menüaktionen abbauen (sonst melden sie jede gelöschte Aktion)
    if (m_customBars)
        m_customBars->shutdown();
}

QWidget* MainWindow::createCanvasArea()
{
    m_canvas = new Canvas(m_editor, this);
    m_hRuler = new Ruler(Qt::Horizontal, *m_canvas, this);
    m_vRuler = new Ruler(Qt::Vertical, *m_canvas, this);
    m_rulerCorner = new RulerCorner(this, m_canvas);
    connect(m_rulerCorner, &RulerCorner::optionsRequested, this, [this] {
        OptionsDialog dialog(m_editor, this, this);
        dialog.selectPage(tr("Dokument/Lineale"));
        dialog.exec();
    });

    m_hScroll = new QScrollBar(Qt::Horizontal, this);
    m_vScroll = new QScrollBar(Qt::Vertical, this);
    m_hScroll->setAccessibleName(tr("Waagrecht rollen"));
    m_vScroll->setAccessibleName(tr("Senkrecht rollen"));
    // Wert = linker bzw. oberer Rand der Ansicht in Bildschirmpunkten (= -Lage des Seitenursprungs)
    connect(m_hScroll, &QScrollBar::valueChanged, this, [this](int v) { m_canvas->setOrigin(QPointF(-v, m_canvas->origin().y())); });
    connect(m_vScroll, &QScrollBar::valueChanged, this, [this](int v) { m_canvas->setOrigin(QPointF(m_canvas->origin().x(), -v)); });
    connect(m_canvas, &Canvas::viewChanged, this, &MainWindow::syncScrollBars);
    connect(&m_editor, &Editor::documentChanged, this, &MainWindow::syncScrollBars);

    auto* area = new QWidget(this);
    auto* grid = new QGridLayout(area);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(0);
    // Sprachleiste über dem Lineal (nur bei mehrsprachigen Dokumenten sichtbar)
    // Darüber die CI-Hinweisleiste («CI aktualisiert – übernehmen?», ROKA 07.12.2026)
    auto* bars = new QWidget(area);
    auto* barsLayout = new QVBoxLayout(bars);
    barsLayout->setContentsMargins(0, 0, 0, 0);
    barsLayout->setSpacing(0);
    m_ciNotice = new CiNoticeBar(bars);
    barsLayout->addWidget(m_ciNotice);
    m_languageBar = new LanguageBar(bars);
    m_languageBar->hide();
    barsLayout->addWidget(m_languageBar);
    grid->addWidget(bars, 0, 0, 1, 3);
    grid->addWidget(m_rulerCorner, 1, 0);
    grid->addWidget(m_hRuler, 1, 1);
    grid->addWidget(m_vRuler, 2, 0);
    grid->addWidget(m_canvas, 2, 1);
    grid->addWidget(m_vScroll, 2, 2);
    grid->addWidget(m_hScroll, 3, 1);
    m_pageNavigator = createPageNavigator();
    grid->addWidget(m_pageNavigator, 4, 0, 1, 3);
    grid->setRowStretch(2, 1);
    grid->setColumnStretch(1, 1);
    connect(m_languageBar, &LanguageBar::languageRequested, this, [this](const QString& code) { m_editor.setLanguage(code); });
    connect(m_languageBar, &LanguageBar::addRequested, this, [this] { addLanguage(); });
    connect(m_languageBar, &LanguageBar::translatePageRequested, this, [this] { startTranslation({m_editor.currentPageIndex()}); });
    connect(m_languageBar, &LanguageBar::translateWholeRequested, this, [this] {
        m_translateWhole = true;
        startTranslation({m_editor.currentPageIndex()});
    });
    connect(m_languageBar, &LanguageBar::translateAllRequested, this, [this] {
        QList<int> pages;
        for (int i = 0; i < m_editor.document().pageCount(); ++i)
            if (m_editor.document().variantState(i, m_editor.language()) != Document::VariantState::Translated)
                pages << i;
        startTranslation(pages);
    });
    connect(m_languageBar, &LanguageBar::refreshRequested, this, [this] {
        if (QMessageBox::question(this, tr("Sprachen"),
                                  tr("Die Seite wird in «%1» durch eine Kopie des Originals ersetzt. Eigene Änderungen auf dieser "
                                     "Seite gehen dabei verloren (Rückgängig ist möglich). Fortfahren?")
                                      .arg(doclang::displayName(m_editor.language())))
            == QMessageBox::Yes)
            m_editor.refreshPageVariant(m_editor.currentPageIndex(), false);
    });
    connect(m_languageBar, &LanguageBar::removeRequested, this, [this](const QString& code) { removeLanguage(code); });
    connect(m_languageBar, &LanguageBar::compareRequested, this, [this](const QString& code) { setCompareLanguage(code); });
    connect(m_languageBar, &LanguageBar::abortRequested, this, [this] { stopTranslation(QString()); });
    // Klick auf die Vergleichsseite: Sprachen tauschen
    connect(m_canvas, &Canvas::compareLanguageClicked, this, [this](const QString& code, int page) {
        const QString previous = m_editor.language();
        m_editor.setLanguage(code);
        m_editor.setCurrentPageIndex(page);
        setCompareLanguage(previous);
    });
    connect(&m_editor, &Editor::documentChanged, this, &MainWindow::syncLanguageUi);
    connect(&m_editor, &Editor::currentPageChanged, this, &MainWindow::syncLanguageUi);
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        stopTranslation(QString());
        setCompareLanguage(QString());
        syncLanguageUi();
    });
    return area;
}

void MainWindow::syncScrollBars()
{
    if (!m_hScroll || !m_vScroll || m_canvas->width() <= 0 || m_canvas->height() <= 0)
        return;
    // Bereich: Seite(n), Objekte und Arbeitsfläche; dazu immer das gerade Sichtbare (sonst spränge die Ansicht)
    const double z = m_canvas->zoom();
    const QRectF visible(m_canvas->toDoc(QPointF(0, 0)), m_canvas->toDoc(QPointF(m_canvas->width(), m_canvas->height())));
    const QRectF extent = m_canvas->scrollExtent().united(visible.normalized());
    const QSignalBlocker bh(m_hScroll), bv(m_vScroll);
    const int w = m_canvas->width(), h = m_canvas->height();
    m_hScroll->setRange(int(std::floor(extent.left() * z)), std::max(int(std::floor(extent.left() * z)), int(std::ceil(extent.right() * z)) - w));
    m_hScroll->setPageStep(w);
    m_hScroll->setSingleStep(std::max(1, w / 20));
    m_hScroll->setValue(int(std::lround(-m_canvas->origin().x())));
    m_vScroll->setRange(int(std::floor(extent.top() * z)), std::max(int(std::floor(extent.top() * z)), int(std::ceil(extent.bottom() * z)) - h));
    m_vScroll->setPageStep(h);
    m_vScroll->setSingleStep(std::max(1, h / 20));
    m_vScroll->setValue(int(std::lround(-m_canvas->origin().y())));
}

namespace {

// Meldet das Drücken einer Maustaste auf einem Widget (ohne es zu verbrauchen)
class PressWatcher final : public QObject {
public:
    PressWatcher(QObject* parent, std::function<void()> onPress) : QObject(parent), m_onPress(std::move(onPress)) {}
    bool eventFilter(QObject*, QEvent* e) override
    {
        if (e->type() == QEvent::MouseButtonPress)
            m_onPress();
        return false;
    }

private:
    std::function<void()> m_onPress;
};

} // namespace

QWidget* MainWindow::createPageNavigator()
{
    auto* bar = new QWidget(this);
    bar->setObjectName(QStringLiteral("pageNavigator"));
    auto* row = new QHBoxLayout(bar);
    row->setContentsMargins(4, 1, 4, 1);
    row->setSpacing(1);
    auto button = [&](const QString& iconName, const QString& tip, auto slot) {
        auto* b = new QToolButton(bar);
        b->setIcon(icon(iconName));
        b->setIconSize(QSize(16, 16));
        b->setToolTip(tip);
        b->setAutoRaise(true);
        connect(b, &QToolButton::clicked, this, slot);
        row->addWidget(b);
        return b;
    };
    button(QStringLiteral("page-insert"), tr("Seite davor einfügen"),
           [this] { m_editor.insertPage(m_editor.currentPageIndex()); });
    button(QStringLiteral("nav-first"), tr("Erste Seite"), [this] { m_editor.setCurrentPageIndex(0); });
    button(QStringLiteral("nav-prev"), tr("Vorige Seite"),
           [this] { m_editor.setCurrentPageIndex(m_editor.currentPageIndex() - 1); });
    m_pageLabel = new QLabel(bar);
    m_pageLabel->setMinimumWidth(60);
    m_pageLabel->setAlignment(Qt::AlignCenter);
    row->addWidget(m_pageLabel);
    button(QStringLiteral("nav-next"), tr("Nächste Seite"),
           [this] { m_editor.setCurrentPageIndex(m_editor.currentPageIndex() + 1); });
    button(QStringLiteral("nav-last"), tr("Letzte Seite"),
           [this] { m_editor.setCurrentPageIndex(m_editor.document().pageCount() - 1); });
    button(QStringLiteral("page-insert"), tr("Seite danach einfügen"),
           [this] { m_editor.insertPage(m_editor.currentPageIndex() + 1); });

    // Sprachwahl (mehrsprachige Dokumente): Pille mit Kürzel und Name, Klappliste mit Zustand je Sprache
    m_languageButton = new LanguagePicker(bar);
    connect(m_languageButton, &LanguagePicker::languageRequested, this, [this](const QString& code) { m_editor.setLanguage(code); });
    connect(m_languageButton, &LanguagePicker::addRequested, this, [this] { addLanguage(); });
    connect(m_languageButton, &LanguagePicker::compareToggled, this, [this](bool on) {
        const Document& d = m_editor.document();
        setCompareLanguage(on ? (d.activeLanguage() == d.originalLanguage() ? d.languages().value(1) : d.originalLanguage()) : QString());
    });
    m_languageButton->hide();
    row->addSpacing(6);
    row->addWidget(m_languageButton);

    m_pageTabs = new QTabBar(bar);
    m_pageTabs->setShape(QTabBar::RoundedSouth);
    m_pageTabs->setExpanding(false);
    m_pageTabs->setDrawBase(false);
    m_pageTabs->setContextMenuPolicy(Qt::CustomContextMenu);
    m_pageTabs->setMovable(true); // Register ziehen ordnet die Seiten um
    row->addSpacing(6);
    row->addWidget(m_pageTabs);
    row->addStretch(1);
    connect(m_pageTabs, &QTabBar::currentChanged, this, [this](int index) {
        if (index >= 0)
            m_editor.setCurrentPageIndex(index);
    });
    // Ein Zug am Register kann die Seite über mehrere Plätze schieben: ein Rückgängig-Schritt
    auto dragMark = std::make_shared<std::size_t>(0);
    m_pageTabs->installEventFilter(new PressWatcher(m_pageTabs, [this, dragMark] { *dragMark = m_editor.document().undoMark(); }));
    connect(m_pageTabs, &QTabBar::tabMoved, this, [this, dragMark](int from, int to) {
        // Die Registerleiste hat schon umgestellt; das Dokument folgt (danach baut
        // rebuildPageTabs die Beschriftungen aus dem Dokument neu auf)
        m_editor.movePage(from, to);
        if (m_editor.document().undoMark() > *dragMark + 1)
            m_editor.document().mergeUndo(*dragMark, tr("Seite verschieben"));
        rebuildPageTabs();
    });
    connect(m_pageTabs, &QTabBar::customContextMenuRequested, this, [this](const QPoint& pos) {
        const int index = m_pageTabs->tabAt(pos);
        if (index >= 0)
            showPageContextMenu(index, m_pageTabs->mapToGlobal(pos));
    });
    return bar;
}

void MainWindow::createMenusAndToolbars()
{
    auto action = [this](const QString& iconName, const QString& text, const QKeySequence& key, auto slot) {
        auto* a = new QAction(iconName.isEmpty() ? QIcon() : icon(iconName), text, this);
        if (!key.isEmpty())
            a->setShortcut(key);
        connect(a, &QAction::triggered, this, slot);
        return a;
    };

    // Anlegen und Öffnen fragen nach der Perspektive (withPerspectiveQuestion)
    QAction* newDoc = action(QStringLiteral("doc-new"), tr("&Neu"), QKeySequence::New, [this] { withPerspectiveQuestion([this] { newDocument(); }); });
    QAction* openDoc = action(QStringLiteral("doc-open"), tr("Ö&ffnen …"), QKeySequence::Open, [this] { withPerspectiveQuestion([this] { open(); }); });
    QAction* openUrl = action(QStringLiteral("help-web"), tr("Von &Adresse öffnen …"), QKeySequence(),
                              [this] { withPerspectiveQuestion([this] { openFromAddress(); }); });
    openUrl->setToolTip(tr("Dokument aus ThurWiki, SharePoint oder einem anderen WebDAV-Speicher bearbeiten und dorthin zurückspeichern"));
    QAction* saveDoc = action(QStringLiteral("doc-save"), tr("&Speichern"), QKeySequence::Save, [this] { save(); });
    QAction* saveDocAs = action(QString(), tr("Speichern &unter …"), QKeySequence::SaveAs, [this] { saveAs(); });
    QAction* newTemplate = action(QStringLiteral("doc-template"), tr("Neu aus &Vorlage …"), QKeySequence(),
                                  [this] { withPerspectiveQuestion([this] { newFromTemplate(); }); });
    QAction* saveTemplate = action(QStringLiteral("doc-save-template"), tr("Als Vorla&ge speichern …"), QKeySequence(), [this] { saveAsTemplate(); });
    QAction* importDoc = action(QStringLiteral("doc-import"), tr("&Importieren …"), QKeySequence(Qt::CTRL | Qt::Key_I),
                                [this] { importFiles(); });
    QAction* placePageAction = action(QStringLiteral("page-place"), tr("Seite pla&tzieren …"), QKeySequence(), [this] { placePage(); });
    placePageAction->setObjectName(QStringLiteral("placePage"));
    placePageAction->setToolTip(tr("Eine Seite dieses oder eines anderen Dokuments als verknüpftes Objekt einfügen"));
    QAction* imageSearch = action(QStringLiteral("image-search"), tr("&Bildersuche …"), QKeySequence(), [this] { searchImages(); });
    QAction* exportDoc = action(QStringLiteral("doc-export"), tr("&Exportieren …"), QKeySequence(Qt::CTRL | Qt::Key_E),
                                [this] { exportFile(); });
    QAction* html = action(QString(), tr("Im Web veröffentlichen: &HTML …"), QKeySequence(), [this] { publishHtml(); });
    QAction* pdf = action(QStringLiteral("doc-pdf"), tr("Als &PDF freigeben …"), QKeySequence(), [this] { sharePdf(); });
    QAction* printDoc = action(QStringLiteral("doc-print"), tr("&Drucken …"), QKeySequence::Print, [this] { printDocument(); });
    QAction* preview = action(QString(), tr("Druck&vorschau …"), QKeySequence(), [this] { printPreview(); });
    QAction* collectDoc = action(QStringLiteral("collect-output"), tr("Für Ausgabe &sammeln …"), QKeySequence(), [this] {
        const QString base = documentBaseName(); // wie Speichern: Name der Datei bzw. der Vorlage
        const QString parent = QFileDialog::getExistingDirectory(this, tr("Für Ausgabe sammeln: Zielordner"),
                                                                 m_editor.filePath().isEmpty() ? QDir::homePath() : QFileInfo(m_editor.filePath()).absolutePath());
        if (parent.isEmpty())
            return;
        collect::Report report;
        {
            busy::Scope busy(tr("Für Ausgabe sammeln …"));
            report = collect::run(*m_canvas, QDir(parent).filePath(base + tr(" – Ausgabe")), base);
        }
        if (!report.ok) {
            QMessageBox::warning(this, tr("Für Ausgabe sammeln"), report.error);
            return;
        }
        QString text = tr("Gesammelt in %1:\n%2 Schriften, %3 Bilder, PDF und Bericht.").arg(QDir::toNativeSeparators(report.folder))
                           .arg(report.fontsCopied.size()).arg(report.images);
        if (!report.fontsMissing.isEmpty())
            text += QLatin1Char('\n') + tr("Ohne Schriftdatei: %1").arg(report.fontsMissing.join(QStringLiteral(", ")));
        if (!report.lowResolution.isEmpty())
            text += QLatin1Char('\n') + tr("Geringe Auflösung: %1").arg(report.lowResolution.join(QStringLiteral(", "))) + QLatin1Char('\n')
                    + tr("Abhilfe: «Bitmaps › Auflösung mit KI erhöhen …» rechnet sie hoch.");
        QMessageBox::information(this, tr("Für Ausgabe sammeln"), text);
    });
    QAction* mergeDoc = action(QStringLiteral("print-merge"), tr("Seriend&ruck …"), QKeySequence(), [this] {
        PrintMergeDialog dialog(m_editor, *m_canvas, this);
        dialog.setDocumentName(documentBaseName());
        dialog.exec();
    });
    QAction* imposeDoc = action(QStringLiteral("doc-impose"), tr("&Ausschiessen …"), QKeySequence(), [this] {
        ImpositionDialog dialog(*m_canvas, documentBaseName(), this);
        dialog.exec();
    });
    QAction* closeDoc = action(QString(), tr("S&chliessen"), QKeySequence(Qt::CTRL | Qt::Key_F4), [this] {
        if (!m_windows.isEmpty())
            closeDocumentWindow(m_windows.value(m_editor.activeDocumentIndex()));
    });
    QAction* closeAll = action(QString(), tr("A&lle schliessen"), QKeySequence(), [this] { closeAllDocuments(); });
    // Alt+F4 statt Strg+Q: Strg+Q ist "In Kurven umwandeln"
    QAction* quit = action(QString(), tr("&Beenden"), QKeySequence(Qt::ALT | Qt::Key_F4), [this] { close(); });
    // Kennungen der Befehle in den Menüs von «Einfach» (perspective::simpleMenus)
    newDoc->setObjectName(QStringLiteral("fileNew"));
    newTemplate->setObjectName(QStringLiteral("fileNewFromTemplate"));
    createLabelActions(); // Datei › Neue Etiketten …, Extras › Etiketten (MainWindowLabels.cpp)
    openDoc->setObjectName(QStringLiteral("fileOpen"));
    openUrl->setObjectName(QStringLiteral("fileOpenAddress"));
    saveDoc->setObjectName(QStringLiteral("fileSave"));
    saveDocAs->setObjectName(QStringLiteral("fileSaveAs"));
    saveTemplate->setObjectName(QStringLiteral("fileSaveAsTemplate"));
    importDoc->setObjectName(QStringLiteral("fileImport"));
    exportDoc->setObjectName(QStringLiteral("fileExport"));
    pdf->setObjectName(QStringLiteral("fileSharePdf"));
    printDoc->setObjectName(QStringLiteral("filePrint"));
    closeDoc->setObjectName(QStringLiteral("fileClose"));
    quit->setObjectName(QStringLiteral("fileQuit"));
    // Kennungen für die Kürzel der Perspektiven für Umsteiger (PerspectiveShortcuts.cpp)
    closeAll->setObjectName(QStringLiteral("fileCloseAll"));
    collectDoc->setObjectName(QStringLiteral("fileCollect"));

    m_undo = action(QStringLiteral("edit-undo"), tr("&Rückgängig"), QKeySequence::Undo,
                    [this] { m_editor.document().undo(); });
    // Vorbelegung wie beim Vorbild: Strg+Umschalt+Z (Strg+Y ist "Am Gitter ausrichten"); "Wiederholen" = Strg+R
    m_redo = action(QStringLiteral("edit-redo"), tr("Wieder&herstellen"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Z),
                    [this] { m_editor.document().redo(); });
    QAction* cut = action(QStringLiteral("edit-cut"), tr("&Ausschneiden"), QKeySequence::Cut,
                          [this] { copyToClipboard(true); });
    QAction* copy = action(QStringLiteral("edit-copy"), tr("&Kopieren"), QKeySequence::Copy,
                           [this] { copyToClipboard(false); });
    m_paste = action(QStringLiteral("edit-paste"), tr("&Einfügen"), QKeySequence::Paste, [this] { pasteFromClipboard(); });
    m_pasteSpecial = action(QString(), tr("&Inhalte einfügen …"), QKeySequence(), [this] { pasteSpecial(); });
    QAction* duplicate = action(QString(), tr("&Duplizieren"), QKeySequence(Qt::CTRL | Qt::Key_D),
                                [this] { m_editor.duplicateSelection(); });
    // Ziffernblock +: Kopie ohne Versatz
    QAction* duplicateInPlace = action(QString(), tr("An &Ort und Stelle duplizieren"),
                                       QKeySequence(Qt::KeypadModifier | Qt::Key_Plus),
                                       [this] { m_editor.duplicateInPlace(); });
    QAction* del = action(QStringLiteral("edit-delete"), tr("&Löschen"), QKeySequence::Delete, [this] { deleteSelectionOrGuide(); });
    QAction* selectAll = action(QString(), tr("Alles &auswählen"), QKeySequence::SelectAll,
                                [this] { m_editor.selectAll(); });
    m_undo->setObjectName(QStringLiteral("editUndo"));
    m_redo->setObjectName(QStringLiteral("editRedo"));
    cut->setObjectName(QStringLiteral("editCut"));
    copy->setObjectName(QStringLiteral("editCopy"));
    m_paste->setObjectName(QStringLiteral("editPaste"));
    duplicate->setObjectName(QStringLiteral("editDuplicate"));
    del->setObjectName(QStringLiteral("editDelete"));
    selectAll->setObjectName(QStringLiteral("editSelectAll"));
    m_selectionActions = {cut, copy, duplicate, duplicateInPlace};
    m_cut = cut;
    m_copy = copy;
    m_delete = del;

    // --- Menüs ---
    QMenu* file = menuBar()->addMenu(tr("&Datei"));
    file->setObjectName(QStringLiteral("menu-file"));
    file->addActions({newDoc, newTemplate, m_labelNewAction, openDoc});
    // Zuletzt geöffnete Zeichnungen (neueste zuerst); beim Aufklappen frisch, fehlende Dateien grau
    QMenu* recent = file->addMenu(icon(QStringLiteral("doc-open")), tr("&Zuletzt geöffnete"));
    recent->setObjectName(QStringLiteral("menu-recent"));
    connect(recent, &QMenu::aboutToShow, this, [this, recent] {
        recent->clear();
        const QStringList files = recentFiles();
        int n = 0;
        for (const QString& path : files) {
            ++n;
            const QFileInfo fi(path);
            const QString label = (n < 10 ? QStringLiteral("&%1 ").arg(n) : QStringLiteral("%1 ").arg(n)) + fi.fileName().replace(QLatin1Char('&'), QStringLiteral("&&"));
            QAction* a = recent->addAction(icon(QStringLiteral("doc-new")), label, this, [this, path] {
                if (!QFileInfo::exists(path)) {
                    QMessageBox::warning(this, tr("Zuletzt geöffnete"), tr("%1 gibt es nicht mehr.").arg(QDir::toNativeSeparators(path)));
                    forgetRecentFile(path);
                    return;
                }
                withPerspectiveQuestion([this, path] { openFile(path); });
            });
            a->setToolTip(QDir::toNativeSeparators(path));
            a->setStatusTip(QDir::toNativeSeparators(path));
            a->setEnabled(fi.exists());
        }
        if (files.isEmpty()) {
            recent->addAction(icon(QStringLiteral("doc-new")), tr("(noch keine)"))->setEnabled(false);
            return;
        }
        recent->addSeparator();
        recent->addAction(icon(QStringLiteral("doc-close-all")), tr("Liste &leeren"), this, [] { QSettings().remove(QStringLiteral("files/recent")); });
    });
    file->addAction(openUrl); // nach «Zuletzt geöffnete» (das bleibt direkt unter «Öffnen»)
    file->addActions({closeDoc, closeAll, saveDoc, saveDocAs, saveTemplate});
    file->addSeparator();
    file->addActions({importDoc, exportDoc, html, pdf});
    file->addSeparator();
    file->addActions({printDoc, preview, mergeDoc, imposeDoc, collectDoc});
    file->addSeparator();
    file->addAction(quit);
    // Auch ohne offenes Dokument verfügbar (Startbereich); alles übrige sperrt lockForDocumentless
    for (QAction* a : {newDoc, newTemplate, openDoc, openUrl, quit, recent->menuAction()})
        a->setProperty("withoutDocument", true);

    QMenu* edit = menuBar()->addMenu(tr("&Bearbeiten"));
    edit->setObjectName(QStringLiteral("menu-edit"));
    edit->addActions({m_undo, m_redo});
    // Wiederholen: letzten Befehl auf die aktuelle Auswahl
    QAction* repeat = edit->addAction(icon(QStringLiteral("edit-repeat")), tr("W&iederholen"), QKeySequence(Qt::CTRL | Qt::Key_R),
                                      this, [this] { m_editor.repeatLast(); });
    repeat->setObjectName(QStringLiteral("editRepeat"));
    connect(edit, &QMenu::aboutToShow, this, [this, repeat] {
        repeat->setEnabled(m_editor.canRepeat());
        repeat->setText(m_editor.canRepeat() ? tr("W&iederholen: %1").arg(m_editor.repeatLabel()) : tr("W&iederholen"));
    });
    edit->addSeparator();
    edit->addActions({cut, copy, m_paste, m_pasteSpecial, del});
    QMenu* symbolMenu = edit->addMenu(icon(QStringLiteral("symbol")), tr("S&ymbol"));
    m_selectionActions << symbolMenu->addAction(tr("&Neues Symbol …"), this, [this] {
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Neues Symbol"), tr("Name:"), QLineEdit::Normal,
                                                   tr("Symbol %1").arg(m_editor.symbols().size() + 1), &ok);
        if (ok && !name.trimmed().isEmpty())
            m_editor.createSymbol(name.trimmed());
    });
    m_selectionActions.last()->setObjectName(QStringLiteral("symbolNew"));
    m_selectionActions << symbolMenu->addAction(tr("In &Objekte zurückwandeln"), this, [this] { m_editor.convertClonesToObjects(); });
    symbolMenu->addSeparator();
    symbolMenu->addAction(tr("Symbol-&Manager"), QKeySequence(Qt::CTRL | Qt::Key_F3), this, [this] {
        m_symbolDock->show();
        m_symbolDock->raise();
    })->setObjectName(QStringLiteral("symbolManager"));
    edit->addSeparator();
    edit->addAction(duplicate);
    edit->addAction(duplicateInPlace);
    m_selectionActions << edit->addAction(icon(QStringLiteral("edit-clone")), tr("&Klonen"), this, [this] { m_editor.cloneSelection(); });
    m_selectionActions << edit->addAction(icon(QStringLiteral("tiled-clones")), tr("Kachel-Klo&ne …"), this, [this] {
        const QList<const DrawObject*> sel = m_editor.selectedObjects();
        if (sel.size() != 1) {
            statusBar()->showMessage(tr("Genau ein Objekt auswählen"), 6000);
            return;
        }
        TiledClonesDialog dialog(*sel.first(), this);
        if (dialog.exec() == QDialog::Accepted)
            m_editor.createTiledClones(dialog.settings());
    });
    m_selectionActions << edit->addAction(tr("&Eigenschaften kopieren von …"), this, [this] { copyPropertiesDialog(); });
    QAction* multi = edit->addAction(tr("&Vielfach duplizieren …"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_D), this,
                                     [this] { multiDuplicate(); });
    m_selectionActions << multi;
    multi->setObjectName(QStringLiteral("editMultiDuplicate"));
    edit->addSeparator();
    // Auswahl aufheben (Video 70: Esc wirkt nur mit Fokus auf der Zeichenfläche, nicht im Andockfenster)
    m_selectionActions << edit->addAction(icon(QStringLiteral("fx-clear")), tr("Auswahl auf&heben"), this, [this] {
        m_canvas->textTool().finishEditing();
        m_editor.clearSelection();
        m_canvas->setFocus();
    });
    m_selectionActions.last()->setObjectName(QStringLiteral("editDeselect"));
    QMenu* selectMenu = edit->addMenu(tr("Alles a&uswählen"));
    selectMenu->addAction(selectAll);
    selectMenu->addAction(tr("&Text"), this, [this] { m_editor.selectAllText(); });
    QAction* allNodes = selectMenu->addAction(tr("&Knoten"), QKeySequence(QKeyCombination(Qt::CTRL | Qt::SHIFT | Qt::ALT, Qt::Key_A)), this, [this] {
        ShapeTool& shape = m_canvas->shapeTool();
        if (const CurveObject* c = shape.curve()) {
            QList<NodeRef> all;
            for (int p = 0; p < c->subPaths().size(); ++p)
                for (int n = 0; n < c->subPaths()[p].nodes.size(); ++n)
                    all << NodeRef{p, n};
            shape.setSelectedNodes(all);
            m_canvas->update();
        }
    });
    connect(selectMenu, &QMenu::aboutToShow, this, [this, allNodes] {
        allNodes->setEnabled(m_canvas->toolId() == ToolId::Shape && m_canvas->shapeTool().curve());
    });
    QMenu* findMenu = edit->addMenu(tr("&Suchen und ersetzen"));
    findMenu->addAction(tr("Objekte &suchen …"), this, [this] { findObjectsDialog(); });
    findMenu->addAction(tr("Text &ersetzen …"), this, [this] { replaceTextDialog(); })->setObjectName(QStringLiteral("editReplaceText"));
    edit->addSeparator();
    edit->addAction(icon(QStringLiteral("object-properties")), tr("&Objekteigenschaften"), QKeySequence(Qt::ALT | Qt::Key_Return), this, [this] {
        m_propertiesDock->show();
        m_propertiesDock->raise();
    })->setObjectName(QStringLiteral("editObjectProperties"));
    createLinkActions(edit); // Link …, Alternativtext … (MainWindowLinks.cpp)

    // Menü «Einfügen» (ROKA 23.12.2026): alles, was neu auf die Seite kommt, an einem Ort statt verstreut über Datei,
    // Bearbeiten und Extras. Eigener Titel mit eigener Zugriffstaste: «Bearbeiten › Einfügen» bleibt Strg+V.
    QMenu* insertMenu = menuBar()->addMenu(tr("E&infügen"));
    insertMenu->setObjectName(QStringLiteral("menu-insert"));
    m_insertMenu = insertMenu;
    QAction* insertImageFile = insertMenu->addAction(icon(QStringLiteral("doc-import")), tr("&Bild aus Datei …"), this, [this] {
        // in «Einfach» wie «Fotos › Bild einfügen …»: der gewählte bzw. einzige leere Fotorahmen bekommt das Bild; sonst
        // nur ein gewählter leerer Rahmen (Felder eines Layouts aus Einfügen › Layout …), ersetzt wird dort nichts
        const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
        NodeId frame = InvalidNodeId;
        if (m_simpleSidebar) {
            frame = simple ? m_simpleSidebar->importTargetFrame() : m_simpleSidebar->selectedPhotoFrame();
            if (!simple && frame != InvalidNodeId)
                if (const auto* clip = m_editor.document().findAs<SuperClipObject>(frame); !clip || !clip->contents().isEmpty())
                    frame = InvalidNodeId;
        }
        importFiles(frame);
    });
    insertImageFile->setObjectName(QStringLiteral("insertImageFile"));
    QAction* insertImageSearch = insertMenu->addAction(icon(QStringLiteral("image-search")), tr("Bild aus &Suche …"), this, [this] { searchImages(); });
    insertImageSearch->setObjectName(QStringLiteral("insertImageSearch"));
    m_insertImagesEnd = insertMenu->addSeparator(); // davor kommt «Bild mit KI erzeugen …» (Menü Bitmaps)
    QAction* insertLayout = insertMenu->addAction(icon(QStringLiteral("pages-grid")), tr("&Layout …"), this, [this] { insertLayoutDialog(); });
    insertLayout->setObjectName(QStringLiteral("insertLayout"));
    insertLayout->setToolTip(tr("Ein Layout aus «Einfach» auf die Seite legen: Felder für Fotos und Texte, fertig angeordnet"));
    insertMenu->addAction(placePageAction);
    insertMenu->addSeparator();
    {
        // Diagramme: «Diagramm …» (Art wählen, Daten eingeben) und je Art direkt mit Beispieldaten (auch «Einfach» › Elemente)
        QMenu* charts = insertMenu->addMenu(icon(QStringLiteral("chart")), tr("Dia&gramm"));
        charts->setObjectName(QStringLiteral("menu-insert-chart"));
        QAction* dialog = charts->addAction(icon(QStringLiteral("chart-data")), tr("&Diagramm …"), this, [this] { insertChartDialog(); });
        dialog->setObjectName(QStringLiteral("insertChart"));
        dialog->setToolTip(tr("Diagramm einfügen: Art wählen und Daten eingeben oder einfügen"));
        charts->addSeparator();
        for (int k = 0; k < chart::kKindCount; ++k) {
            const auto kind = chart::Kind(k);
            QAction* a = charts->addAction(icon(chartui::kindIconName(kind)), chartui::kindCommandText(kind), this, [this, k] { insertChart(k); });
            a->setObjectName(chartui::kindActionName(kind));
            a->setToolTip(tr("%1 mit Beispieldaten in die Mitte der Seite einfügen").arg(chartui::kindCommandText(kind)));
        }
    }
    insertMenu->addAction(icon(QStringLiteral("qr-code")), tr("&QR-Code …"), this, [this] { insertQrCode(); })
        ->setObjectName(QStringLiteral("insertQrCode"));
    insertMenu->addAction(icon(QStringLiteral("barcode")), tr("&Strichcode"), this, [this] {
        // EAN-13 mit Beispielnummer; Art, Inhalt und Klarschrift in der Eigenschaftsleiste
        auto code = std::make_unique<BarcodeObject>();
        code->setNaturalSize();
        const QPointF c = QRectF(QPointF(0, 0), m_editor.currentPage().size()).center();
        code->setTransform(QTransform::fromTranslate(c.x() - code->size().width() / 2.0, c.y() - code->size().height() / 2.0));
        m_editor.addObject(std::move(code), tr("Strichcode einfügen"));
    })->setObjectName(QStringLiteral("editInsertBarcode")); // auch «Einfach» › Elemente
    insertMenu->addAction(icon(QStringLiteral("qr-bill")), tr("Schweizer QR-&Rechnung …"), this, [this] { insertQrBill(); })
        ->setObjectName(QStringLiteral("insertQrBill"));
    insertMenu->addSeparator();
    // Etiketten: wie Datei › Neue Etiketten … (ein eigenes Dokument mit dem Bogen)
    insertMenu->addAction(icon(QStringLiteral("label-sheet")), tr("&Etiketten …"), this, [this] { m_labelNewAction->trigger(); })
        ->setObjectName(QStringLiteral("insertLabels"));
    // Mockups: Design auf Fotos (auch «Einfach» › Elemente › Mockups)
    insertMenu->addAction(icon(QStringLiteral("mockup")), tr("Mock&up …"), this, [this] { simple::mockups::showDialog(this, m_editor); })
        ->setObjectName(QStringLiteral("insertMockup"));

    QMenu* view = menuBar()->addMenu(tr("&Ansicht"));
    view->setObjectName(QStringLiteral("menu-view"));
    // Darstellungsarten (Reihenfolge des Menüs, Wert = doc/general/viewMode)
    {
        auto* modes = new QActionGroup(view);
        const QList<std::pair<QString, int>> entries{{tr("Ein&facher Umriss"), 2}, {tr("&Umriss"), 3}, {tr("&Entwurf"), 0},
                                                    {tr("&Normal"), 4}, {tr("Er&weitert"), 1}, {tr("&Pixel"), 5}};
        QList<QAction*> modeActions;
        for (const auto& [text, value] : entries) {
            QAction* a = view->addAction(text);
            a->setCheckable(true);
            a->setData(value);
            modes->addAction(a);
            modeActions << a;
            connect(a, &QAction::triggered, this, [v = value] { Options::instance().set(QStringLiteral("doc/general/viewMode"), v); });
        }
        connect(view, &QMenu::aboutToShow, this, [modeActions] {
            const int now = Options::instance().integer(QStringLiteral("doc/general/viewMode"));
            for (QAction* a : modeActions)
                a->setChecked(a->data().toInt() == now);
        });
        view->addSeparator();
        QAction* multi = view->addAction(icon(QStringLiteral("pages-multi")), tr("&Mehrseitenansicht"));
        multi->setObjectName(QStringLiteral("multiPageView"));
        multi->setCheckable(true);
        connect(multi, &QAction::triggered, this, [this](bool on) { m_canvas->setMultiPageView(on); });
        // Buchansicht (ROKA 30.11.): das Dokument liegt wie ein Büchlein auf dem Tisch, Eselsohr zum Umblättern
        QAction* book = view->addAction(icon(QStringLiteral("fx-3d-pagecurl")), tr("&Buchansicht"));
        book->setObjectName(QStringLiteral("bookView"));
        book->setCheckable(true);
        connect(book, &QAction::triggered, this, [this](bool on) { m_canvas->setBookView(on); });
        connect(view, &QMenu::aboutToShow, this, [this, multi, book] {
            multi->setChecked(m_canvas->multiPageView());
            book->setChecked(m_canvas->bookView());
        });
        view->addAction(tr("A&lle Seiten einpassen"), this, [this] { m_canvas->fitAllPages(); })->setObjectName(QStringLiteral("viewFitAllPages"));
        view->addSeparator();
        view->addAction(icon(QStringLiteral("view-fullscreen")), tr("&Ganzseitenvorschau"), QKeySequence(Qt::Key_F9), this,
                        [this] { showFullPreview(false); });
        m_selectionActions << view->addAction(tr("&Vorschau markierter Objekte"), this, [this] { showFullPreview(true); });
        view->addSeparator();
    }
    QAction* zoomIn = action(QStringLiteral("zoom-in"), tr("Ver&grössern"), QKeySequence::ZoomIn, [this] { m_canvas->zoomIn(); });
    zoomIn->setObjectName(QStringLiteral("viewZoomIn"));
    view->addAction(zoomIn);
    QAction* zoomOut = action(QStringLiteral("zoom-out"), tr("Ver&kleinern"), QKeySequence(Qt::Key_F3), [this] { m_canvas->zoomOut(); });
    zoomOut->setObjectName(QStringLiteral("viewZoomOut"));
    view->addAction(zoomOut);
    QAction* fitPage = action(QStringLiteral("zoom-page"), tr("&Seite einpassen"), QKeySequence(Qt::SHIFT | Qt::Key_F4),
                              [this] { m_canvas->fitPage(); });
    fitPage->setObjectName(QStringLiteral("viewFitPage"));
    view->addAction(fitPage);
    // Auf Auswahl bzw. alle Objekte zoomen, mit etwas Rand wie bei "Seite einpassen"
    auto zoomWithMargin = [this](const QRectF& r) {
        if (r.isNull())
            return;
        const double m = std::max(r.width(), r.height()) * 0.05;
        m_canvas->zoomToRect(r.adjusted(-m, -m, m, m));
    };
    m_selectionActions << view->addAction(tr("Auf &Auswahl zoomen"), QKeySequence(Qt::SHIFT | Qt::Key_F2), this,
                                          [this, zoomWithMargin] { zoomWithMargin(m_editor.selectionBounds()); });
    m_selectionActions.last()->setObjectName(QStringLiteral("viewZoomSelection"));
    view->addAction(tr("Auf a&lle Objekte zoomen"), QKeySequence(Qt::Key_F4), this, [this, zoomWithMargin] {
        QRectF all;
        for (const DrawObject* o : m_editor.pickableObjects())
            all = all.isNull() ? o->boundingRect() : all.united(o->boundingRect());
        zoomWithMargin(all);
    });
    view->addSeparator();
    // Lineale, Hilfslinien, Gitter und "Ausrichten an" sind Optionen (Extras > Optionen)
    auto optionToggle = [this](QMenu* menu, const QString& text, const QString& key) {
        QAction* a = menu->addAction(text);
        a->setCheckable(true);
        a->setData(key);
        connect(a, &QAction::triggered, this, [key](bool on) { Options::instance().set(key, on); });
        return a;
    };
    m_rulersAction = optionToggle(view, tr("&Lineale"), QStringLiteral("ws/custom/bar/rulers"));
    m_guidesAction = optionToggle(view, tr("&Hilfslinien"), QStringLiteral("doc/guides/show"));
    m_snapActions << optionToggle(view, tr("&Gitter"), QStringLiteral("doc/grid/show"));
    QAction* baselineGrid = optionToggle(view, tr("G&rundlinienraster"), QStringLiteral("doc/grid/baseline/show"));

    // "Ausrichten an"
    auto* snapMenu = new QMenu(tr("A&usrichten an"), this);
    m_snapActions << optionToggle(snapMenu, tr("&Hilfslinien"), QStringLiteral("doc/guides/snap"))
                  << optionToggle(snapMenu, tr("&Objekte"), QStringLiteral("ws/snap/enabled"))
                  << optionToggle(snapMenu, tr("&Seite"), QStringLiteral("ws/snap/page"))
                  << optionToggle(snapMenu, tr("G&itter"), QStringLiteral("doc/grid/snap"));
    snapMenu->addSeparator();
    QAction* dyn = optionToggle(snapMenu, tr("&Dynamische Hilfslinien"), QStringLiteral("ws/dynguides/enabled"));
    dyn->setShortcut(QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_D));
    QAction* alignGuides = optionToggle(snapMenu, tr("Aus&richtungshilfslinien"), QStringLiteral("ws/alignguides/enabled"));
    alignGuides->setShortcut(QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_A));
    QAction* baselineSnap = optionToggle(snapMenu, tr("G&rundlinienraster"), QStringLiteral("doc/grid/baseline/snap"));
    m_snapActions << dyn << alignGuides << baselineGrid << baselineSnap;
    m_snapActions[2]->setShortcut(QKeySequence(Qt::ALT | Qt::Key_Z)); // An Objekten ausrichten
    m_snapActions[4]->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Y)); // Am Gitter ausrichten
    m_rulersAction->setObjectName(QStringLiteral("viewRulers"));
    m_guidesAction->setObjectName(QStringLiteral("viewGuides"));
    m_snapActions[0]->setObjectName(QStringLiteral("viewGrid"));
    m_snapActions[1]->setObjectName(QStringLiteral("viewSnapGuides"));
    m_snapActions[4]->setObjectName(QStringLiteral("viewSnapGrid"));
    baselineGrid->setObjectName(QStringLiteral("viewBaselineGrid"));
    alignGuides->setObjectName(QStringLiteral("viewAlignGuides"));
    snapMenu->addSeparator();
    snapMenu->addAction(tr("Einstellungen …"), this, [this] {
        OptionsDialog dialog(m_editor, this, this);
        dialog.selectPage(tr("Arbeitsbereich/An Objekten ausrichten"));
        dialog.exec();
    });
    view->addMenu(snapMenu);

    // Was der Bildschirm kann und wie TANGENTA Bilder darauf ausgibt
    view->addSeparator();
    view->addAction(tr("&Farbtiefe des Bildschirms …"), this, [this] {
        QStringList lines;
        for (QScreen* screen : QGuiApplication::screens()) {
            const DisplayDepth d = displayDepth(screen);
            lines << tr("%1: %2 Bit je Farbkanal%3 (%4)%5")
                         .arg(d.name)
                         .arg(d.bitsPerColor)
                         .arg(d.hdr ? tr(", HDR") : QString(), d.source,
                              screen == this->screen() ? tr(" – dieses Fenster") : QString());
        }
        QMessageBox::information(
            this, tr("Farbtiefe des Bildschirms"),
            lines.join(QLatin1Char('\n'))
                + tr("\n\nBilder rechnet TANGENTA intern mit 16 Bit je Kanal (Kamera-Rohdaten, 16-Bit-TIFF/PNG). "
                     "Am Bildschirm werden feinere Abstufungen als 8 Bit gerastert, damit Verläufe keine "
                     "Stufen zeigen."));
    });

    // Oberflächengrösse: wirkt nach einem Neustart
    view->addSeparator();
    QMenu* sizeMenu = view->addMenu(tr("&Oberflächengrösse"));
    sizeMenu->menuAction()->setProperty("withoutDocument", true);
    const InterfaceScale current = interfaceScale();
    QAction* fit = sizeMenu->addAction(
        icon(QStringLiteral("view-ui-fit")), tr("An &Bildschirmgrösse anpassen (jetzt %1 %)").arg(qRound(devicePixelRatioF() * 100)));
    fit->setCheckable(true);
    fit->setChecked(current.fitScreen);
    fit->setToolTip(tr("Symbole, Leisten und Farbpalette sind auf jedem Bildschirm gleich gross"));
    connect(fit, &QAction::toggled, this, [this](bool on) {
        InterfaceScale s = interfaceScale();
        s.fitScreen = on;
        setInterfaceScale(s);
        offerRestart();
    });
    sizeMenu->addSeparator();
    auto* steps = new QActionGroup(sizeMenu);
    for (double step : interfaceScaleSteps()) {
        QAction* a = sizeMenu->addAction(tr("%1 %").arg(qRound(step * 100)));
        a->setProperty("dynamicEntry", true); // Auswahlliste: ohne Symbol
        a->setCheckable(true);
        a->setChecked(std::abs(step - current.factor) < 1e-6);
        steps->addAction(a);
        connect(a, &QAction::triggered, this, [this, step] {
            InterfaceScale s = interfaceScale();
            s.factor = step;
            setInterfaceScale(s);
            offerRestart();
        });
    }

    // Sprache: wirkt nach einem Neustart. "Language" steht immer dabei, damit man auch aus
    // einer fremden Sprache zurückfindet.
    const QString languageTitle = tr("&Sprache");
    QMenu* languageMenu = view->addMenu(activeLanguage() == QLatin1String("en")
                                            ? languageTitle
                                            : languageTitle + QStringLiteral(" (Language)"));
    languageMenu->setIcon(icon(QStringLiteral("view-language")));
    languageMenu->setObjectName(QStringLiteral("menu-ui-language"));
    languageMenu->menuAction()->setProperty("withoutDocument", true);
    auto* languageGroup = new QActionGroup(languageMenu);
    QAction* systemLanguage = languageMenu->addAction(tr("Wie das &System"));
    systemLanguage->setData(QString());
    languageMenu->addSeparator();
    for (const Language& l : installedLanguages()) { // nur installierte Sprachpakete
        QAction* a = languageMenu->addAction(l.name);
        a->setData(l.code);
    }
    for (QAction* a : languageMenu->actions()) {
        if (a->isSeparator())
            continue;
        a->setProperty("dynamicEntry", true); // Auswahlliste: ohne Symbol
        a->setCheckable(true);
        a->setChecked(a->data().toString() == languageSetting());
        languageGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, code = a->data().toString()] {
            if (code == languageSetting())
                return;
            setLanguageSetting(code);
            offerRestart(tr("Sprache"), tr("Die neue Sprache gilt ab dem nächsten Start. Jetzt neu starten?"));
        });
    }

    QMenu* layoutMenu = menuBar()->addMenu(tr("&Layout"));
    layoutMenu->setObjectName(QStringLiteral("menu-layout"));
    // Öffnet den Dialog "Seiten einfügen" (Text wie bisher, damit er übersetzt bleibt)
    layoutMenu->addAction(icon(QStringLiteral("page-insert")), tr("Seite &einfügen"), this,
                          [this] { pagecommands::insertPages(this, m_editor, m_editor.currentPageIndex()); })
        ->setObjectName(QStringLiteral("layoutInsertPage"));
    layoutMenu->addAction(icon(QStringLiteral("page-duplicate")), tr("Seite d&uplizieren …"), this,
                          [this] { pagecommands::duplicate(this, m_editor, m_editor.currentPageIndex()); });
    layoutMenu->addAction(tr("Seite &umbenennen …"), this,
                          [this] { pagecommands::rename(this, m_editor, m_editor.currentPageIndex()); });
    layoutMenu->addAction(icon(QStringLiteral("page-delete")), tr("Seite &löschen"), this,
                          [this] { m_editor.deletePage(m_editor.currentPageIndex()); });
    layoutMenu->addAction(tr("Seite &verschieben …"), this,
                          [this] { pagecommands::move(this, m_editor, m_editor.currentPageIndex()); });
    layoutMenu->addSeparator();
    // Mehrsprachige Dokumente: Sprachen anlegen, wechseln, übersetzen, nebeneinander
    m_languageMenu = layoutMenu->addMenu(icon(QStringLiteral("view-language")), tr("&Sprachen"));
    m_languageMenu->setObjectName(QStringLiteral("menu-languages"));
    connect(m_languageMenu, &QMenu::aboutToShow, this, [this] { fillLanguageMenu(m_languageMenu); });
    fillLanguageMenu(m_languageMenu);
    layoutMenu->addSeparator();
    // In der Buchansicht blättern Bild auf/ab um eine Doppelseite (mit Animation)
    layoutMenu->addAction(tr("Vorige Seite"), QKeySequence(Qt::Key_PageUp), this, [this] {
        if (labelAvailable()) // Etikettendokument: Bild↑ schaltet das Etikett (es gibt nur eine Seite)
            goLabel(labelmodel::read(m_editor.document()).cur - 1);
        else if (m_canvas->bookView())
            m_canvas->flipPage(-1);
        else
            m_editor.setCurrentPageIndex(m_editor.currentPageIndex() - 1);
    })->setObjectName(QStringLiteral("layoutPreviousPage"));
    layoutMenu->addAction(tr("Nächste Seite"), QKeySequence(Qt::Key_PageDown), this, [this] {
        if (labelAvailable())
            goLabel(labelmodel::read(m_editor.document()).cur + 1);
        else if (m_canvas->bookView())
            m_canvas->flipPage(1);
        else
            m_editor.setCurrentPageIndex(m_editor.currentPageIndex() + 1);
    })->setObjectName(QStringLiteral("layoutNextPage"));
    layoutMenu->addSeparator();
    layoutMenu->addAction(tr("Seitenausrichtung &wechseln"), this,
                          [this] { pagecommands::toggleOrientation(m_editor, m_editor.currentPageIndex()); });
    layoutMenu->addSeparator();
    // Seitenzahlen: als Text unten in der Mitte (alle Seiten über die Masterseite) oder als Feld im Text
    // Inhaltsverzeichnis (ROKA 02.12.): einfügen bzw. das ausgewählte bearbeiten; alle aktualisieren
    layoutMenu->addAction(icon(QStringLiteral("text-bullets")), tr("&Inhaltsverzeichnis …"), this, [this] { showTableOfContentsDialog(); });
    layoutMenu->addAction(icon(QStringLiteral("help-update")), tr("Inhaltsverzeichnisse &aktualisieren"), this, [this] {
        const int n = m_editor.updateAllTablesOfContents();
        statusBar()->showMessage(n > 0 ? tr("%n Inhaltsverzeichnis(se) aktualisiert", nullptr, n) : tr("Kein Inhaltsverzeichnis im Dokument"), 4000);
    });
    layoutMenu->addSeparator();
    QMenu* numbers = layoutMenu->addMenu(icon(QStringLiteral("page-number")), tr("Seiten&zahl einfügen"));
    numbers->addAction(tr("Auf &allen Seiten"), this, [this] { m_editor.insertPageNumber(true, m_editor.textDefaults(TextObject::Kind::Artistic)); });
    numbers->addAction(tr("Auf der aktiven &Ebene"), this, [this] { m_editor.insertPageNumber(false, m_editor.textDefaults(TextObject::Kind::Artistic)); });
    numbers->addSeparator();
    m_insertPageNumberField = numbers->addAction(tr("Seitenzahl als &Feld im Text"), this,
                                                 [this] { m_canvas->textTool().insertField(TextObject::kPageNumberField); });
    m_insertPageCountField = numbers->addAction(tr("Seiten&anzahl als Feld im Text"), this,
                                                [this] { m_canvas->textTool().insertField(TextObject::kPageCountField); });
    connect(numbers, &QMenu::aboutToShow, this, [this] {
        const bool editing = m_canvas->textTool().editing() && m_canvas->currentTool() == &m_canvas->textTool();
        m_insertPageNumberField->setEnabled(editing);
        m_insertPageCountField->setEnabled(editing);
    });

    createCiMenus(file, closeDoc, layoutMenu);

    // Menü "Anordnen"
    QMenu* object = menuBar()->addMenu(tr("An&ordnen"));
    object->setObjectName(QStringLiteral("menu-arrange"));
    m_group = object->addAction(tr("&Gruppieren"), QKeySequence(Qt::CTRL | Qt::Key_G), this,
                                [this] { m_editor.groupSelection(); });
    m_group->setObjectName(QStringLiteral("arrangeGroup"));
    m_ungroup = object->addAction(tr("Gruppierung &aufheben"), QKeySequence(Qt::CTRL | Qt::Key_U), this,
                                  [this] { m_editor.ungroupSelection(); });
    m_ungroup->setObjectName(QStringLiteral("arrangeUngroup"));
    m_selectionActions << object->addAction(tr("Gruppierung a&ller Objekte aufheben"), this, [this] { m_editor.ungroupAll(); });
    object->addSeparator();
    m_toCurves = object->addAction(icon(QStringLiteral("to-curves")), tr("In &Kurven konvertieren"),
                                   QKeySequence(Qt::CTRL | Qt::Key_Q), this, [this] { m_editor.convertSelectionToCurves(); });
    m_combine = object->addAction(icon(QStringLiteral("combine")), tr("&Kombinieren"), QKeySequence(Qt::CTRL | Qt::Key_L),
                                  this, [this] { m_editor.combineSelection(); });
    m_breakApart = object->addAction(icon(QStringLiteral("break-apart")), tr("Kom&bination aufheben"),
                                     QKeySequence(Qt::CTRL | Qt::Key_K), this, [this] {
                                         // Überblendung/Kontur/Extrusion trennen, sonst Kombination aufheben
                                         if (!m_editor.separateEffects())
                                             m_editor.breakApartSelection();
                                     });
    m_selectionActions << object->addAction(icon(QStringLiteral("outline-to-object")), tr("&Umriss in Objekt umwandeln"),
                                            QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Q), this,
                                            [this] { m_editor.outlineToObject(); });
    m_selectionActions << object->addAction(icon(QStringLiteral("join-curves")), tr("Kurven &verbinden"), this,
                                            [this] { m_editor.joinCurves(Options::instance().number(QStringLiteral("ws/edit/joinTolerance"))); });
    m_selectionActions.last()->setObjectName(QStringLiteral("arrangeJoinCurves"));
    m_toCurves->setObjectName(QStringLiteral("arrangeToCurves"));
    m_combine->setObjectName(QStringLiteral("arrangeCombine"));
    m_breakApart->setObjectName(QStringLiteral("arrangeBreakApart"));
    // Ausrichten und verteilen (Anordnen > Ausrichten und verteilen)
    {
        QMenu* alignMenu = object->addMenu(icon(QStringLiteral("align-dialog")), tr("Aus&richten und verteilen"));
        using H = align::H;
        using V = align::V;
        struct Entry {
            QString iconName;
            QString text;
            QKeySequence key;
            H h;
            V v;
            Editor::AlignTo to;
        };
        const QList<Entry> entries{
            {QStringLiteral("obj-align-left"), tr("&Linksbündig ausrichten"), QKeySequence(Qt::Key_L), H::Left, V::None, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-right"), tr("&Rechtsbündig ausrichten"), QKeySequence(Qt::Key_R), H::Right, V::None, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-top"), tr("&Oben ausrichten"), QKeySequence(Qt::Key_T), H::None, V::Top, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-bottom"), tr("&Unten ausrichten"), QKeySequence(Qt::Key_B), H::None, V::Bottom, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-hcenter"), tr("&Horizontal zentrieren"), QKeySequence(Qt::Key_E), H::Center, V::None, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-vcenter"), tr("&Vertikal zentrieren"), QKeySequence(Qt::Key_C), H::None, V::Center, Editor::AlignTo::ActiveObjects},
            {QStringLiteral("obj-align-page"), tr("&Mittelpunkt auf Seite"), QKeySequence(Qt::Key_P), H::Center, V::Center, Editor::AlignTo::PageEdge},
            {QStringLiteral("obj-align-page-h"), tr("Mittelpunkt &horizontal auf Seite"), QKeySequence(), H::Center, V::None, Editor::AlignTo::PageEdge},
            {QStringLiteral("obj-align-page-v"), tr("Mittelpunkt v&ertikal auf Seite"), QKeySequence(), H::None, V::Center, Editor::AlignTo::PageEdge},
        };
        for (int i = 0; i < entries.size(); ++i) {
            const Entry& e = entries[i];
            if (i == 6)
                alignMenu->addSeparator();
            QAction* a = alignMenu->addAction(icon(e.iconName), e.text, this,
                                              [this, h = e.h, v = e.v, to = e.to] { m_editor.alignSelection(h, v, to); });
            a->setShortcut(e.key);
            m_selectionActions << a;
        }
        alignMenu->addSeparator();
        QAction* dialog = alignMenu->addAction(icon(QStringLiteral("align-dialog")), tr("&Ausrichten und verteilen …"), this,
                                               [this] { showAlignDialog(0); });
        dialog->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_A));
        dialog->setObjectName(QStringLiteral("arrangeAlignDialog"));
    }
    // Kommen mit dem Text- und dem Verbindungswerkzeug
    m_wrapText = new QAction(icon(QStringLiteral("wrap-text")), tr("&Mengentext umbrechen – folgt mit dem Textwerkzeug"), this);
    m_wrapText->setEnabled(false);
    m_breakConnector = new QAction(icon(QStringLiteral("break-connector")),
                                   tr("&Verbindung trennen"), this);
    m_breakConnector->setEnabled(false);
    connect(m_breakConnector, &QAction::triggered, this, [this] { m_editor.breakConnectors(); });
    object->addSeparator();

    // Anordnung mit den Kurzbefehlen
    // Formen: direkt auf die Auswahl oder über das Andockfenster
    QMenu* shaping = object->addMenu(icon(QStringLiteral("shape-weld")), tr("&Formen"));
    using Op = Editor::ShapeOp;
    for (auto [op, iconName] : {std::pair{Op::Weld, QStringLiteral("shape-weld")}, std::pair{Op::Trim, QStringLiteral("shape-trim")},
                                std::pair{Op::Intersect, QStringLiteral("shape-intersect")},
                                std::pair{Op::Simplify, QStringLiteral("shape-simplify")},
                                std::pair{Op::FrontMinusBack, QStringLiteral("shape-front-minus-back")},
                                std::pair{Op::BackMinusFront, QStringLiteral("shape-back-minus-front")},
                                std::pair{Op::Boundary, QStringLiteral("shape-boundary")}}) {
        m_shapeActions.insert(int(op), shaping->addAction(icon(iconName), Editor::shapeOpName(op), this,
                                                         [this, op] { m_editor.shapeSelection(op); }));
    }
    shaping->addSeparator();
    shaping->addAction(tr("F&ormen …"), this, [this] {
        m_shapingDock->show();
        m_shapingDock->raise();
    })->setObjectName(QStringLiteral("arrangeShapingDocker"));
    m_arrangeMenu = object->addMenu(icon(QStringLiteral("arrange-front")), tr("A&nordnung"));
    auto arrange = [this](Editor::Arrange how, const QString& iconName, const QString& text, const QKeySequence& key) {
        QAction* a = m_arrangeMenu->addAction(icon(iconName), text, key, this, [this, how] { m_editor.arrangeSelection(how); });
        m_arrangeActions.insert(int(how), a);
        // Kennungen für «Einfach»: Ganz nach vorne/hinten = auf der Seite, Nach vorne/hinten = eins
        static const QHash<int, QString> ids{{int(Editor::Arrange::ToPageFront), QStringLiteral("arrangeToFront")},
                                             {int(Editor::Arrange::ToPageBack), QStringLiteral("arrangeToBack")},
                                             {int(Editor::Arrange::ForwardOne), QStringLiteral("arrangeForward")},
                                             {int(Editor::Arrange::BackOne), QStringLiteral("arrangeBackward")},
                                             // Umsteiger: In den Vordergrund / Hintergrund (auf der Ebene)
                                             {int(Editor::Arrange::ToLayerFront), QStringLiteral("arrangeToLayerFront")},
                                             {int(Editor::Arrange::ToLayerBack), QStringLiteral("arrangeToLayerBack")}};
        a->setObjectName(ids.value(int(how)));
    };
    using A = Editor::Arrange;
    arrange(A::ToPageFront, QStringLiteral("arrange-page-front"), tr("Nach &vorn auf der Seite"),
            QKeySequence(Qt::CTRL | Qt::Key_Home));
    arrange(A::ToPageBack, QStringLiteral("arrange-page-back"), tr("Nach &hinten auf der Seite"),
            QKeySequence(Qt::CTRL | Qt::Key_End));
    m_arrangeMenu->addSeparator();
    arrange(A::ToLayerFront, QStringLiteral("arrange-front"), tr("Nach vorn auf der &Ebene"),
            QKeySequence(Qt::SHIFT | Qt::Key_PageUp));
    arrange(A::ToLayerBack, QStringLiteral("arrange-back"), tr("Nach hinten auf der E&bene"),
            QKeySequence(Qt::SHIFT | Qt::Key_PageDown));
    arrange(A::ForwardOne, QStringLiteral("arrange-forward"), tr("&Eins nach vorn"), QKeySequence(Qt::CTRL | Qt::Key_PageUp));
    arrange(A::BackOne, QStringLiteral("arrange-backward"), tr("Eins nach h&inten"),
            QKeySequence(Qt::CTRL | Qt::Key_PageDown));
    m_arrangeMenu->addSeparator();
    m_placeActions << m_arrangeMenu->addAction(icon(QStringLiteral("arrange-before")), tr("V&or …"), this, [this] {
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPlaceRelative(true);
    });
    m_placeActions << m_arrangeMenu->addAction(icon(QStringLiteral("arrange-behind")), tr("Hin&ter …"), this, [this] {
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPlaceRelative(false);
    });
    m_arrangeMenu->addSeparator();
    arrange(A::Reverse, QStringLiteral("arrange-reverse"), tr("&Reihenfolge umkehren"), QKeySequence());

    m_lock = object->addAction(icon(QStringLiteral("lock")), tr("Objekt &sperren"), this,
                               [this] { m_editor.setSelectionLocked(true); });
    m_unlock = object->addAction(icon(QStringLiteral("unlock")), tr("Objekt &entsperren"), this,
                                 [this] { m_editor.setSelectionLocked(false); });
    object->addAction(icon(QStringLiteral("unlock-all")), tr("Alle Objekte &freigeben"), this, [this] { m_editor.unlockAll(); })
        ->setObjectName(QStringLiteral("arrangeUnlockAll"));
    m_lock->setObjectName(QStringLiteral("arrangeLock"));
    object->addSeparator();
    m_selectionActions << object->addAction(icon(QStringLiteral("mirror-h")), tr("Waagrecht spiegeln"), this,
                                            [this] { m_editor.mirrorSelection(Qt::Horizontal); });
    m_selectionActions << object->addAction(icon(QStringLiteral("mirror-v")), tr("Senkrecht spiegeln"), this,
                                            [this] { m_editor.mirrorSelection(Qt::Vertical); });
    object->addSeparator();
    m_selectionActions << object->addAction(tr("Auf &Masterseite verschieben"), this,
                                            [this] { m_editor.moveSelectionToMaster(); });
    m_selectionActions << object->addAction(tr("Auf aktuelle &Seite verschieben"), this,
                                            [this] { m_editor.moveSelectionToCurrentPage(); });

    // Füllung und Kontur: Menü Objekt und Ausklappmenüs der Hilfsmittelleiste
    m_fillActions = {
        action(QStringLiteral("fill-uniform"), tr("&Gleichmässige Füllung …"), QKeySequence(Qt::SHIFT | Qt::Key_F11),
               [this] { editUniformFill(); }),
        action(QStringLiteral("fill-linear"), tr("&Farbverlauf …"), QKeySequence(Qt::Key_F11),
               [this] { editFountainFill(); }),
        action(QStringLiteral("fill-pattern"), tr("&Musterfüllung …"), QKeySequence(), [this] { editPatternFill(PatternFill::Kind::TwoColor); }),
        action(QStringLiteral("fill-texture"), tr("&Texturfüllung …"), QKeySequence(), [this] { editPatternFill(PatternFill::Kind::Texture); }),
        action(QStringLiteral("fill-none"), tr("&Keine Füllung"), QKeySequence(),
               [this] { m_editor.setSelectionFill(Fill::none()); }),
    };
    m_outlineActions = {
        action(QStringLiteral("outline-pen"), tr("Kontur&stift …"), QKeySequence(Qt::Key_F12), [this] { editOutlinePen(); }),
        action(QStringLiteral("tool-outline"), tr("&Konturfarbe …"), QKeySequence(Qt::SHIFT | Qt::Key_F12),
               [this] { editOutlineColor(); }),
        action(QStringLiteral("fill-none"), tr("K&eine Kontur"), QKeySequence(),
               [this] { m_editor.setSelectionStroke(std::nullopt); }),
    };
    m_fillActions[0]->setObjectName(QStringLiteral("fillUniform"));
    m_fillActions[1]->setObjectName(QStringLiteral("fillFountain"));
    m_outlineActions[0]->setObjectName(QStringLiteral("outlinePen"));
    for (const auto& [text, width] : {std::pair{tr("Haarlinie"), 0.076}, std::pair{tr("0,25 mm"), 0.25},
                                      std::pair{tr("0,5 mm"), 0.5}, std::pair{tr("1 mm"), 1.0}, std::pair{tr("2 mm"), 2.0}}) {
        const double w = width;
        m_outlineActions << action(QStringLiteral("outline-width"), text, QKeySequence(),
                                   [this, w] { m_editor.setSelectionStrokeWidth(w); });
    }
    object->addSeparator();
    QMenu* fillMenu = object->addMenu(icon(QStringLiteral("tool-fill")), tr("&Füllung"));
    fillMenu->addActions(m_fillActions);
    QMenu* outlineMenu = object->addMenu(icon(QStringLiteral("tool-outline")), tr("&Kontur"));
    outlineMenu->addActions(m_outlineActions);

    // Oben im Menü: Änderungen, Ausrichten und verteilen, Anordnung
    {
        QMenu* changes = new QMenu(tr("Ä&nderungen"), object);
        changes->setIcon(icon(QStringLiteral("xf-position")));
        const QList<std::tuple<QString, QString, QKeySequence>> pages{
            {QStringLiteral("xf-position"), tr("&Position"), QKeySequence(Qt::ALT | Qt::Key_F7)},
            {QStringLiteral("xf-rotate"), tr("&Drehen"), QKeySequence(Qt::ALT | Qt::Key_F8)},
            {QStringLiteral("xf-scale"), tr("&Skalieren und spiegeln"), QKeySequence(Qt::ALT | Qt::Key_F9)},
            {QStringLiteral("xf-size"), tr("&Grösse"), QKeySequence(Qt::ALT | Qt::Key_F10)},
            {QStringLiteral("xf-skew"), tr("&Neigung"), QKeySequence()}};
        for (int i = 0; i < int(pages.size()); ++i) {
            const auto& [iconName, text, key] = pages[i];
            QAction* a = changes->addAction(icon(iconName), text, this, [this, i] { showTransformDocker(i); });
            a->setShortcut(key);
            if (i == 0)
                a->setObjectName(QStringLiteral("arrangePosition"));
        }
        QAction* clear = new QAction(icon(QStringLiteral("xf-clear")), tr("Änderungen &zurücknehmen"), object);
        connect(clear, &QAction::triggered, this, [this] { m_editor.clearTransformations(); });
        m_selectionActions << clear;
        QAction* first = object->actions().value(0);
        QAction* alignAct = nullptr;
        for (QAction* a : object->actions())
            if (a->menu() && a->text() == tr("Aus&richten und verteilen"))
                alignAct = a;
        auto separator = [object] {
            auto* s = new QAction(object);
            s->setSeparator(true);
            return s;
        };
        QList<QAction*> top{changes->menuAction(), clear, separator()};
        if (alignAct) {
            object->removeAction(alignAct);
            top << alignAct;
        }
        object->removeAction(m_arrangeMenu->menuAction());
        top << m_arrangeMenu->menuAction() << separator();
        object->insertActions(first, top);
    }

    // Effekte (vorerst für Bitmaps)
    QMenu* effects = menuBar()->addMenu(tr("Effe&kte"));
    effects->setObjectName(QStringLiteral("menu-effects"));
    // Für jedes Objekt: interaktive Werkzeuge mit Verläufen (linear, radial, konisch)
    effects->addAction(icon(QStringLiteral("tool-blur")), tr("&Blur (Unschärfe) …"), this,
                       [this] { m_canvas->setTool(ToolId::Blur); })
        ->setStatusTip(tr("Unschärfe gleichmässig oder als Verlauf über das Objekt ziehen"));
    effects->addAction(icon(QStringLiteral("tool-transparency")), tr("&Transparenz …"), this,
                       [this] { m_canvas->setTool(ToolId::Transparency); })
        ->setStatusTip(tr("Transparenz gleichmässig oder als Verlauf über das Objekt ziehen"));
    effects->addSeparator();
    QMenu* adjustMenu = effects->addMenu(tr("&Anpassen"));
    auto effectAction = [this](QMenu* menu, const QString& text, const QKeySequence& key, auto slot) {
        QAction* a = menu->addAction(text, this, slot);
        if (!key.isEmpty())
            a->setShortcut(key);
        m_bitmapActions << a;
        return a;
    };
    for (const char* id : {"adjust.contrast", "adjust.localequalize", "adjust.sampletarget"})
        addBitmapEffectAction(adjustMenu, QString::fromLatin1(id));
    effectAction(adjustMenu, tr("&Tonkurve …"), {}, [this] {
        if (const ImageObject* image = m_editor.selectedImage()) {
            ToneCurveDialog dialog(image->image(), this);
            runImageDialog(tr("Tonkurve"), dialog);
        }
    });
    adjustMenu->addSeparator();
    for (const char* id : {"adjust.bci", "adjust.colorbalance", "adjust.gamma"})
        addBitmapEffectAction(adjustMenu, QString::fromLatin1(id));
    adjustMenu->addSeparator();
    for (const char* id : {"adjust.hsl", "adjust.selectivecolor", "adjust.replacecolors", "adjust.desaturate", "adjust.channelmixer"})
        addBitmapEffectAction(adjustMenu, QString::fromLatin1(id));
    QMenu* correction = effects->addMenu(tr("&Korrektur"));
    for (const char* id : {"correction.invert", "correction.posterize"})
        addBitmapEffectAction(correction, QString::fromLatin1(id));

    // Bitmaps
    // Effekte: Überblendung, Kontur, Hülle, Extrudieren, Linse, Abschrägung, …
    effects->addSeparator();
    effects->addAction(icon(QStringLiteral("tool-media")), tr("Künstlerische Medien"), this, [this] {
        m_mediaDock->show();
        m_mediaDock->raise();
    });
    effects->addAction(icon(QStringLiteral("tool-blend")), tr("Ü&berblendung"), this, [this] { m_canvas->setTool(ToolId::Blend); });
    m_selectionActions << effects->addAction(icon(QStringLiteral("blend-path")), tr("Überblendung an &Pfad …"), this, [this] { blendAlongPath(); });
    effects->addAction(icon(QStringLiteral("tool-contour")), tr("&Kontur", "Effekt"), QKeySequence(Qt::CTRL | Qt::Key_F9), this,
                       [this] { m_canvas->setTool(ToolId::Contour); });
    effects->addAction(icon(QStringLiteral("tool-envelope")), tr("&Hülle"), QKeySequence(Qt::CTRL | Qt::Key_F7), this, [this] {
        m_envelopeDock->show();
        m_envelopeDock->raise();
    });
    effects->addAction(icon(QStringLiteral("tool-extrude")), tr("E&xtrudieren"), this, [this] { m_canvas->setTool(ToolId::Extrude); });
    {
        // Echtes 3D: Körper im Raum, gerechnet vom Raytracer (Grafikkarte oder CPU)
        QMenu* d3menu = effects->addMenu(icon(QStringLiteral("docker-3d")), tr("&3D"));
        d3menu->setObjectName(QStringLiteral("menu-3d"));
        m_selectionActions << d3menu->addAction(icon(QStringLiteral("d3-convert")), tr("In &3D umwandeln"), QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_3),
                                                this, [this] {
                                                    if (!m_editor.convertSelectionTo3D(true).isEmpty()) {
                                                        m_3dDock->show();
                                                        m_3dDock->raise();
                                                    }
                                                });
        m_selectionActions << d3menu->addAction(icon(QStringLiteral("d3-convert")), tr("&Einzeln in 3D umwandeln"), this, [this] { m_editor.convertSelectionTo3D(false); });
        QAction* revert3d = d3menu->addAction(icon(QStringLiteral("d3-revert")), tr("3D &aufheben"), this, [this] { m_editor.revertSelection3D(); });
        m_selectionActions << revert3d;
        d3menu->addSeparator();
        QMenu* primitives = d3menu->addMenu(icon(QStringLiteral("d3-sphere")), tr("&Grundkörper einfügen"));
        const QList<std::tuple<d3::Primitive, QString, QString>> kinds{
            {d3::Primitive::Sphere, QStringLiteral("d3-sphere"), tr("&Kugel")},
            {d3::Primitive::Box, QStringLiteral("d3-box"), tr("&Würfel")},
            {d3::Primitive::Cylinder, QStringLiteral("d3-cylinder"), tr("&Zylinder")},
            {d3::Primitive::Cone, QStringLiteral("d3-cone"), tr("K&egel")},
            {d3::Primitive::Torus, QStringLiteral("d3-torus"), tr("&Torus")},
            {d3::Primitive::Capsule, QStringLiteral("d3-capsule"), tr("Ka&psel")}};
        for (const auto& [kind, iconName, text] : kinds)
            primitives->addAction(icon(iconName), text, this, [this, k = kind] {
                m_editor.insert3DPrimitive(k);
                m_3dDock->show();
                m_3dDock->raise();
            });
        d3menu->addAction(icon(QStringLiteral("d3-import")), tr("3D-&Modell importieren (OBJ, STL) …"), this, [this] { import3DModels(); });
        // Feuer: auf ein gewähltes 3D-Objekt setzen (Kerze) oder allein; brennende Schrift aus Profilkörpern
        d3menu->addAction(icon(QStringLiteral("d3-fire")), tr("&Flamme einfügen"), this, [this] {
            if (m_editor.insert3DFire() != InvalidNodeId) {
                m_3dDock->show();
                m_3dDock->raise();
            }
        });
        QAction* burn = d3menu->addAction(icon(QStringLiteral("d3-burn")), tr("Flammen aus dem &Körper"), this, [this] { m_editor.burnSelection3D(); });
        m_selectionActions << burn;
        d3menu->addSeparator();
        d3menu->addAction(icon(QStringLiteral("tool-3d-rotate")), tr("3D &drehen"), this, [this] { m_canvas->setTool(ToolId::Rotate3D); });
        d3menu->addAction(icon(QStringLiteral("docker-3d")), tr("Andockfenster 3&D"), this, [this] {
            m_3dDock->show();
            m_3dDock->raise();
        });
        connect(d3menu, &QMenu::aboutToShow, this, [this, revert3d, burn] {
            revert3d->setEnabled(m_editor.canRevertSelection3D());
            burn->setEnabled(m_editor.canBurnSelection3D());
        });
    }
    effects->addAction(icon(QStringLiteral("tool-distort")), tr("&Verzerren"), this, [this] { m_canvas->setTool(ToolId::Distort); });
    m_selectionActions << effects->addAction(icon(QStringLiteral("fx-bevel")), tr("Ab&schrägung …"), this, [this] { bevelDialog(); });
    QAction* lens = effects->addAction(icon(QStringLiteral("fx-lens")), tr("&Linse …"), QKeySequence(Qt::ALT | Qt::Key_F3), this,
                                       [this] { lensDialog(); });
    m_selectionActions << lens;
    // Fotomosaik und Punktraster aus einem Bild (oder der Auswahl als Bild)
    m_selectionActions << effects->addAction(icon(QStringLiteral("fx-photomosaic")), tr("&Fotomosaik …"), this, [this] {
        std::optional<MosaicSource> src = mosaicSource(*m_canvas);
        if (!src)
            return;
        PhotoMosaicDialog dialog(*m_canvas, std::move(*src), this);
        if (dialog.exec() == QDialog::Accepted)
            dialog.apply();
    });
    m_selectionActions << effects->addAction(icon(QStringLiteral("fx-pointillize")), tr("P&unktraster …"), this, [this] {
        // Bild und ein weiteres Objekt ausgewählt: das Objekt ist die eigene Form
        QPainterPath custom;
        bool hasImage = false;
        for (const DrawObject* o : m_editor.selectedObjects()) {
            if (node_cast<ImageObject>(o))
                hasImage = true;
            else if (custom.isEmpty())
                custom = o->path();
        }
        if (!hasImage || m_editor.selectedObjects().size() != 2)
            custom = QPainterPath();
        std::optional<MosaicSource> src = mosaicSource(*m_canvas, 150.0, !custom.isEmpty());
        if (!src)
            return;
        PointillizeDialog dialog(*m_canvas, std::move(*src), custom, this);
        if (dialog.exec() == QDialog::Accepted)
            dialog.apply();
    });
    m_selectionActions << effects->addAction(icon(QStringLiteral("fx-perspective")), tr("&Perspektive hinzufügen"), this,
                                             [this] { m_canvas->setTool(ToolId::Perspective); });
    QMenu* superclip = effects->addMenu(icon(QStringLiteral("fx-superclip")), tr("Super&Clip"));
    m_selectionActions << superclip->addAction(tr("In &Rahmen platzieren …"), this, [this] {
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPickTarget([this](NodeId frame) { m_editor.placeInsideFrame(frame); });
        statusBar()->showMessage(tr("Rahmen anklicken, in den die Auswahl kommt"), 8000);
    });
    m_selectionActions.last()->setObjectName(QStringLiteral("superclipPlaceInside"));
    m_selectionActions << superclip->addAction(tr("Inhalt e&xtrahieren"), this, [this] { m_editor.extractContents(); });
    m_selectionActions.last()->setObjectName(QStringLiteral("superclipExtract"));
    m_selectionActions << superclip->addAction(icon(QStringLiteral("clip-edit")), tr("SuperClip &bearbeiten"), this,
                                               [this] { m_editor.selectSuperClipContents(); });
    superclip->addAction(icon(QStringLiteral("clip-finish")), tr("Bearbeitung &beenden"), this, [this] { m_editor.endSuperClipEdit(); });
    superclip->addSeparator();
    m_selectionActions << superclip->addAction(tr("&Leeren SuperClip-Rahmen erstellen"), this, [this] { m_editor.createEmptySuperClipFrame(); });
    QAction* lockClip = superclip->addAction(tr("Inhalt in SuperClip &sperren"));
    lockClip->setCheckable(true);
    connect(lockClip, &QAction::toggled, this, [this](bool on) { m_editor.setSuperClipContentsLocked(on); });
    QAction* cutOutClip = superclip->addAction(icon(QStringLiteral("clip-cutout")), tr("&Aussen zeigen (Form ausstanzen)"));
    cutOutClip->setObjectName(QStringLiteral("clipCutOut"));
    cutOutClip->setCheckable(true);
    connect(cutOutClip, &QAction::toggled, this, [this](bool on) { m_editor.setSuperClipCutOut(on); });
    QAction* hideFrame = superclip->addAction(icon(QStringLiteral("clip-frame-hidden")), tr("Rahmen ausblenden (nur als &Maske)"));
    hideFrame->setObjectName(QStringLiteral("clipFrameHidden"));
    hideFrame->setCheckable(true);
    connect(hideFrame, &QAction::toggled, this, [this](bool on) { m_editor.setSuperClipFrameHidden(on); });
    connect(superclip, &QMenu::aboutToShow, this, [this, lockClip, cutOutClip, hideFrame] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        const auto* clip = objects.size() == 1 ? node_cast<SuperClipObject>(objects.first()) : nullptr;
        const QSignalBlocker block(lockClip), blockCut(cutOutClip), blockFrame(hideFrame);
        lockClip->setEnabled(clip);
        lockClip->setChecked(clip && clip->contentsLocked());
        cutOutClip->setEnabled(clip);
        cutOutClip->setChecked(clip && clip->cutOut());
        hideFrame->setEnabled(clip);
        hideFrame->setChecked(clip && clip->frameHidden());
    });
    superclip->addSeparator();
    using Fit = Editor::ClipFit;
    for (const auto& [fit, text] : {std::pair{Fit::Center, tr("Inhalt &zentrieren")}, std::pair{Fit::FitProportional, tr("Inhalt proportional &einpassen")},
                                    std::pair{Fit::FillProportional, tr("Rahmen proportional &füllen")}, std::pair{Fit::Stretch, tr("Inhalt auf Rahmengrösse &strecken")}})
        m_selectionActions << superclip->addAction(text, this, [this, f = fit] { m_editor.fitSuperClipContents(f); });
    effects->addSeparator();
    m_selectionActions << effects->addAction(icon(QStringLiteral("fx-clear")), tr("Effekt l&öschen"), this, [this] { m_editor.clearSelectionEffects(); });
    auto pickEffects = [this](const QString& label) {
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPickTarget([this, label](NodeId source) { m_editor.copyEffectsFrom(source, label); });
        statusBar()->showMessage(tr("Objekt anklicken, dessen Effekte übernommen werden"), 8000);
    };
    QMenu* copyFx = effects->addMenu(tr("Effekt &kopieren"));
    m_selectionActions << copyFx->addAction(tr("Effekte von …"), this, [pickEffects] { pickEffects(tr("Effekt kopieren")); });
    QMenu* cloneFx = effects->addMenu(tr("Effekt kl&onen"));
    m_selectionActions << cloneFx->addAction(tr("Effekte von …"), this, [pickEffects] { pickEffects(tr("Effekt klonen")); });
    m_selectionActions << cloneFx->addAction(tr("&Verknüpft mit …"), this, [this] {
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPickTarget([this](NodeId source) { m_editor.linkEffectsFrom(source); });
        statusBar()->showMessage(tr("Objekt anklicken, dessen Effekte übernommen und künftig nachgeführt werden"), 8000);
    });
    m_selectionActions << cloneFx->addAction(tr("Verknüpfung &lösen"), this, [this] { m_editor.unlinkEffects(); });

    QMenu* bitmaps = menuBar()->addMenu(tr("&Bitmaps"));
    bitmaps->setObjectName(QStringLiteral("menu-bitmaps"));
    // Bildersuche auch hier, wo man Bilder bearbeitet (zusätzlich zu Datei)
    bitmaps->addAction(imageSearch);
    // Bild aus einer Beschreibung (ROKA 16.12.2026, AiGenerate.h); «Einfach» löst den Befehl über seinen Namen aus,
    // wahlweise mit einer Beschreibung in der Eigenschaft «description»
    QAction* generateImage = bitmaps->addAction(icon(QStringLiteral("bitmap-ai")), tr("Bild mit KI e&rzeugen …"));
    generateImage->setObjectName(QLatin1String(aigen::kActionName));
    generateImage->setStatusTip(tr("Ein Bild nach Ihrer Beschreibung von einer KI malen lassen, im Seitenverhältnis von Rahmen, Bild oder Seite"));
    connect(generateImage, &QAction::triggered, this, [this, generateImage] {
        const QString description = generateImage->property("description").toString();
        generateImage->setProperty("description", QVariant());
        aigen::run(*this, description);
    });
    if (m_insertMenu)
        m_insertMenu->insertAction(m_insertImagesEnd, generateImage);
    bitmaps->addSeparator();
    addBitmapEffectAction(bitmaps, QStringLiteral("adjust.auto"));
    QAction* aiOptimize = bitmaps->addAction(icon(QStringLiteral("bitmap-ai")), tr("Bild mit &KI optimieren …"), this, [this] {
        if (const ImageObject* image = m_editor.selectedImage()) {
            AiImageDialog dialog(image->image(), this);
            connect(&dialog, &AiImageDialog::accountSetupRequested, this, [this, &dialog] {
                OptionsDialog options(m_editor, this, &dialog);
                options.selectPage(tr("Global/KI"));
                options.exec();
                dialog.reloadAccounts();
                m_aiPanel->reloadAccounts();
            });
            runImageDialog(tr("Bild mit KI optimieren"), dialog);
        }
    });
    aiOptimize->setObjectName(QStringLiteral("bitmapAiOptimize"));
    m_bitmapActions << aiOptimize;
    // Zu wenig Auflösung für den Druck (ROKA 14.12.2026): lokal mit Real-ESRGAN; «Einfach» löst den Befehl über seinen Namen aus
    QAction* upscaleAction = bitmaps->addAction(icon(QStringLiteral("bitmap-upscale")), tr("Auflösung mit KI &erhöhen …"), this,
                                                [this] { upscaleImagesWithAi(); });
    upscaleAction->setObjectName(QStringLiteral("bitmapUpscale"));
    upscaleAction->setStatusTip(tr("Fotos mit zu wenig Auflösung für den Druck mit KI hochrechnen; die Grösse auf der Seite bleibt"));
    m_bitmapActions << upscaleAction;
    QAction* aiExpand = bitmaps->addAction(icon(QStringLiteral("bitmap-expand")), tr("Bild mit KI &erweitern …"), this,
                                           [this] { expandImageWithAi(); });
    aiExpand->setObjectName(QStringLiteral("bitmapAiExpand"));
    m_bitmapActions << aiExpand;
    m_bitmapActions << bitmaps->addAction(icon(QStringLiteral("bitmap-cutout-lab")), tr("Freistellungs-&Assistent …"), this,
                                          [this] { runCutoutAssistant(); });
    addBitmapEffectAction(bitmaps, QStringLiteral("adjust.lab"))->setIcon(icon(QStringLiteral("bitmap-edit")));
    m_bitmapActions << bitmaps->addAction(tr("Bild &geraderichten …"), this, [this] { straightenImage(); });
    bitmaps->addSeparator();
    m_bitmapActions << bitmaps->addAction(icon(QStringLiteral("bitmap-trace")), tr("&Blitzvektorisierung"), this,
                                          [this] { traceImage(-1, true); });
    QMenu* outlineTrace = bitmaps->addMenu(tr("&Umrissvektorisierung"));
    static const char* const traceIcons[] = {"trace-lineart", "trace-logo", "trace-logo-detail", "trace-clipart",
                                             "trace-photo-low", "trace-photo-high"};
    for (trace::Preset p : trace::presets())
        m_bitmapActions << outlineTrace->addAction(icon(QString::fromLatin1(traceIcons[int(p)])), trace::presetName(p) + QStringLiteral(" …"),
                                                   this, [this, p] { traceImage(int(p), false); });
    m_bitmapActions << bitmaps->addAction(icon(QStringLiteral("trace-centerline")), tr("&Mittellinienvektorisierung …"), this,
                                          [this] { traceCenterline(); });
    addBitmapCommands(bitmaps);

    // Text: Mengentextrahmen verketten
    QMenu* textMenu = menuBar()->addMenu(tr("&Text"));
    textMenu->setObjectName(QStringLiteral("menu-text"));
    // Einfügen beim Schreiben (ROKA 02.12.: nicht unter Layout, dort sucht es niemand): Fussnote, Querverweis, Felder
    QMenu* textInsert = textMenu->addMenu(icon(QStringLiteral("docker-text")), tr("&Einfügen", "Text: Fussnote, Querverweis, Feld einfügen"));
    textInsert->setObjectName(QStringLiteral("menu-text-insert"));
    connect(textInsert, &QMenu::aboutToShow, this, [this, textInsert] { fillTextInsertMenu(textInsert); });
    // dasselbe im Kontextmenü des Textwerkzeugs (Rechtsklick beim Schreiben)
    m_canvas->textTool().setContextMenuExtension([this](QMenu& menu) {
        QMenu* sub = menu.addMenu(icon(QStringLiteral("docker-text")), tr("&Einfügen", "Text: Fussnote, Querverweis, Feld einfügen"));
        fillTextInsertMenu(sub);
        menu.addAction(icon(QStringLiteral("hyperlink")), tr("&Link …"), this, [this] { editHyperlink(); })->setObjectName(QStringLiteral("textLink"));
    });
    textMenu->addSeparator();
    // Text an Pfad, Aufzählung, Initiale
    m_selectionActions << textMenu->addAction(icon(QStringLiteral("text-on-path")), tr("Text an &Pfad anpassen"), this, [this] {
        if (m_editor.fitSelectedTextToPath())
            return;
        // Nur der Text ausgewählt: als Nächstes den Pfad anklicken
        const QList<const DrawObject*> sel = m_editor.selectedObjects();
        if (sel.size() != 1 || !node_cast<TextObject>(sel.first()))
            return;
        const NodeId text = sel.first()->id();
        m_canvas->setTool(ToolId::Pick);
        m_canvas->pickTool().beginPickTarget([this, text](NodeId path) { m_editor.fitTextToPath(text, path); });
        statusBar()->showMessage(tr("Objekt anklicken, an dessen Umriss der Text laufen soll"), 8000);
    });
    m_selectionActions << textMenu->addAction(tr("Text &begradigen"), this, [this] { m_editor.straightenSelectedText(); });
    textMenu->addSeparator();
    auto paragraphCommand = [this](const std::function<void(TextTool&)>& editing, const std::function<void()>& selected) {
        TextTool& tool = m_canvas->textTool();
        if (tool.editing())
            editing(tool);
        else
            selected();
    };
    QAction* bullets = textMenu->addAction(icon(QStringLiteral("text-bullets")), tr("&Aufzählungszeichen"));
    bullets->setCheckable(true);
    connect(bullets, &QAction::triggered, this, [paragraphCommand, this](bool on) {
        paragraphCommand([on](TextTool& t) { t.setBullet(on); }, [this, on] { m_editor.setTextBullets(on); });
    });
    QAction* dropCap = textMenu->addAction(icon(QStringLiteral("text-dropcap")), tr("&Initiale"));
    dropCap->setCheckable(true);
    connect(dropCap, &QAction::triggered, this, [paragraphCommand, this](bool on) {
        paragraphCommand([on](TextTool& t) { t.setDropCap(on ? 3 : 0); }, [this, on] { m_editor.setTextDropCap(on ? 3 : 0); });
    });
    connect(textMenu, &QMenu::aboutToShow, this, [this, bullets, dropCap] {
        const QList<const TextObject*> texts = m_editor.selectedTexts();
        const TextParagraph* first = !texts.isEmpty() && !texts.first()->paragraphs().isEmpty() ? &texts.first()->paragraphs().first() : nullptr;
        bullets->setChecked(first && first->bullet);
        dropCap->setChecked(first && first->dropCap > 0);
    });
    textMenu->addSeparator();
    QMenu* frameMenu = textMenu->addMenu(tr("&Mengentextrahmen"));
    m_linkText = frameMenu->addAction(tr("&Verknüpfen"), this, [this] { m_editor.linkSelectedTextFrames(); });
    m_linkText->setStatusTip(tr("Ausgewählte Mengentextrahmen in Auswahlreihenfolge verketten"));
    m_unlinkText = frameMenu->addAction(tr("Verknüpfung &aufheben"), this, [this] { m_editor.unlinkSelectedTextFrames(); });
    m_unlinkText->setStatusTip(tr("Jeder Rahmen behält den Text, der gerade darin steht"));
    textMenu->addSeparator();
    QAction* spell = textMenu->addAction(tr("&Rechtschreibprüfung …"), this, [this] {
        m_canvas->textTool().finishEditing();
        SpellDialog dialog(m_editor, this);
        dialog.exec();
    });
    spell->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_F12));
    spell->setObjectName(QStringLiteral("textSpelling"));

    createTableMenu();

    // Extras
    QMenu* extras = menuBar()->addMenu(tr("E&xtras"));
    extras->setObjectName(QStringLiteral("menu-tools"));
    QAction* options = extras->addAction(tr("&Optionen …"), this, &MainWindow::openOptions);
    options->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_J));
    options->setObjectName(QStringLiteral("toolsOptions"));
    options->setIcon(icon(QStringLiteral("options")));
    options->setProperty("commandKeywords", tr("Einstellungen Voreinstellungen Preferences Settings Zahnrad"));
    options->setStatusTip(tr("Einstellungen für Arbeitsbereich, Dokument und Programm"));
    options->setProperty("withoutDocument", true);
    QAction* assistant = extras->addAction(tr("&KI-Assistent"), this, [this] {
        m_aiDock->show();
        m_aiDock->raise();
        if (auto* input = m_aiPanel->findChild<QWidget*>(QStringLiteral("ai-input")))
            input->setFocus();
    });
    assistant->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_K));
    assistant->setObjectName(QStringLiteral("toolsAiAssistant"));
    assistant->setStatusTip(tr("Mit der KI im Dokument arbeiten (Zugänge unter Optionen > Global > KI)"));
    // Mitgelieferte Schriften wählen und installieren (ROKA 06.12.2026): mit Schriften im Programmordner der Dialog,
    // unter Windows sonst der Hinweis auf «Ändern» im Setup (ab 0.95 installiert das Setup die Schriften, ROKA 14.12.)
#ifdef Q_OS_WIN
    const bool fontsEntry = true;
#else
    const bool fontsEntry = FontInstallDialog::available();
#endif
    if (fontsEntry) {
        QAction* fonts = extras->addAction(icon(QStringLiteral("font")), tr("Schriften &installieren …"), this, [this] {
            if (!FontInstallDialog::available()) {
                FontInstallDialog::showSetupHint(this);
                return;
            }
            FontInstallDialog dialog(this);
            dialog.exec();
        });
        fonts->setObjectName(QStringLiteral("installFonts"));
        fonts->setStatusTip(tr("Mitgelieferte Schriften auswählen, installieren oder wieder entfernen"));
        fonts->setProperty("withoutDocument", true);
    }
    // Etiketten: neue anlegen, Liste holen, Bogen wechseln, Andockfenster, Probedruck (ROKA 21.12.2026)
    extras->addMenu(m_labelMenu);
    // Skripte (JavaScript) statt VBA
    QMenu* scriptMenu = extras->addMenu(tr("&Skripte"));
    connect(scriptMenu, &QMenu::aboutToShow, this, [this, scriptMenu] {
        scriptMenu->clear();
        scriptMenu->addAction(icon(QStringLiteral("script-editor")), tr("Skript-&Editor"), this, [this] {
            m_scriptDock->show();
            m_scriptDock->raise();
        });
        scriptMenu->addAction(icon(QStringLiteral("script-run")), tr("Skript &ausführen …"), this, [this] {
            const QString path = QFileDialog::getOpenFileName(this, tr("Skript ausführen"), ScriptDocker::scriptFolder(),
                                                              tr("JavaScript (*.js)"));
            if (path.isEmpty())
                return;
            if (!m_scriptDocker->runFile(path)) {
                m_scriptDock->show();
                m_scriptDock->raise();
            }
        });
        const QStringList scripts = ScriptDocker::scripts();
        if (!scripts.isEmpty())
            scriptMenu->addSeparator();
        for (const QString& path : scripts)
            scriptMenu->addAction(icon(QStringLiteral("script-run")), QFileInfo(path).completeBaseName(), this, [this, path] {
                if (!m_scriptDocker->runFile(path)) {
                    m_scriptDock->show();
                    m_scriptDock->raise();
                }
            });
        scriptMenu->addSeparator();
        scriptMenu->addAction(icon(QStringLiteral("script-folder")), tr("Skript&ordner öffnen"), this, [] {
            QDir().mkpath(ScriptDocker::scriptFolder());
            QDesktopServices::openUrl(QUrl::fromLocalFile(ScriptDocker::scriptFolder()));
        });
    });
    scriptMenu->addAction(tr("Skript-&Editor")); // Platzhalter, damit das Menü aufklappbar ist

    QMenu* window = menuBar()->addMenu(tr("&Fenster"));
    window->setObjectName(QStringLiteral("menu-window"));
    m_windowMenu = window;
    m_dockerMenu = new QMenu(tr("&Andockfenster"), window);
    connect(window, &QMenu::aboutToShow, this, &MainWindow::fillWindowMenu);
    // Fensterbefehle; das Menü wird beim Aufklappen mit der Fensterliste neu gefüllt
    m_windowCommands = {
        action(QString(), tr("Ü&berlappend"), QKeySequence(), [this] { m_mdi->cascadeSubWindows(); }),
        action(QString(), tr("&Nebeneinander"), QKeySequence(), [this] { m_mdi->tileSubWindows(); }),
        nullptr,
        action(QString(), tr("Nä&chstes Fenster"), QKeySequence(Qt::CTRL | Qt::Key_F6), [this] { m_mdi->activateNextSubWindow(); }),
        action(QString(), tr("&Vorheriges Fenster"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_F6),
               [this] { m_mdi->activatePreviousSubWindow(); }),
        nullptr,
        closeDoc,
        closeAll,
    };
    // Kürzel gelten auch, solange das Menü noch nie aufgeklappt war
    for (QAction* a : std::as_const(m_windowCommands))
        if (a)
            addAction(a);
    fillWindowMenu();

    // F1 in Dialogen: das Kürzel des Menüs greift dort nicht, deshalb ein Filter auf das Programm
    struct HelpKeyFilter : QObject {
        MainWindow* window;
        explicit HelpKeyFilter(MainWindow* w) : QObject(w), window(w) {}
        bool eventFilter(QObject* watched, QEvent* event) override
        {
            if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent*>(event)->key() == Qt::Key_F1
                && QApplication::activeModalWidget() && watched == QApplication::focusWidget()) {
                window->showHelp(window->helpTopic());
                return true;
            }
            return QObject::eventFilter(watched, event);
        }
    };
    qApp->installEventFilter(new HelpKeyFilter(this));
    // Optionen › Allgemein › «Dialogfelder beim Anzeigen zentrieren»: an = Qt zentriert über dem Hauptfenster;
    // aus = jeder Dialog (Klasse + objectName) öffnet an der Stelle, an der er zuletzt geschlossen wurde
    class DialogPlacement : public QObject {
    public:
        using QObject::QObject;
        bool eventFilter(QObject* watched, QEvent* event) override
        {
            if (event->type() != QEvent::Show && event->type() != QEvent::Hide)
                return QObject::eventFilter(watched, event);
            auto* dialog = qobject_cast<QDialog*>(watched);
            if (!dialog || qobject_cast<QFileDialog*>(dialog) || qobject_cast<QMessageBox*>(dialog) || !dialog->isWindow())
                return QObject::eventFilter(watched, event);
            const QString key = QStringLiteral("dialogs/position/%1-%2")
                                    .arg(QString::fromLatin1(dialog->metaObject()->className()), dialog->objectName());
            QSettings settings;
            if (event->type() == QEvent::Hide) {
                settings.setValue(key, dialog->pos());
            } else if (!Options::instance().flag(QStringLiteral("ws/general/centerDialogs")) && settings.contains(key)) {
                // nur, wenn die gemerkte Stelle noch auf einem Bildschirm liegt
                const QPoint pos = settings.value(key).toPoint();
                if (QGuiApplication::screenAt(pos + QPoint(40, 20)))
                    dialog->move(pos);
            }
            return QObject::eventFilter(watched, event);
        }
    };
    qApp->installEventFilter(new DialogPlacement(this));
    // «?»-Knopf oben rechts in Dialogen und in den Titelleisten der Andockfenster (ROKA 08.12.)
    m_helpButtons = new HelpButtons([](const QWidget* w) { return windowHelpTopic(w); }, [this](const QString& topic) { showHelp(topic); }, this);
    QMenu* help = menuBar()->addMenu(tr("&Hilfe"));
    help->setObjectName(QStringLiteral("menu-help"));
    help->menuAction()->setProperty("withoutDocument", true);
    QAction* contents = help->addAction(icon(QStringLiteral("help-contents")), tr("&Hilfe-Inhalt"), this,
                                        [this] { showHelp(helpTopic()); });
    contents->setObjectName(QStringLiteral("helpContents"));
    contents->setShortcut(QKeySequence::HelpContents);
    contents->setShortcutContext(Qt::ApplicationShortcut);
    help->addSeparator();
    help->addAction(icon(QStringLiteral("help-web")), tr("TANGENTA im &Web (tangenta.ch)"), this,
                    [] { QDesktopServices::openUrl(QUrl(QStringLiteral("https://tangenta.ch"))); });
    // Tutorial-Videos auf ROKAs YouTube-Kanal (28.11.)
    QAction* videos = help->addAction(icon(QStringLiteral("help-video")), tr("&Tutorial-Videos (YouTube)"), this, [] {
        QDesktopServices::openUrl(QUrl(QStringLiteral("https://www.youtube.com/channel/UCaCO4A6aae508OXRuN7OF1g")));
    });
    videos->setObjectName(QStringLiteral("tutorialVideos"));
    help->addAction(icon(QStringLiteral("help-update")), tr("Nach neuer &Version suchen …"), this, [this] { checkForUpdates(true); });
    // Rückmeldung an tangenta.ch (ROKA 18.12.2026)
    QAction* feedbackAction = help->addAction(icon(QStringLiteral("help-feedback")), tr("&Feedback senden …"), this, [this] {
        auto* dialog = new FeedbackDialog(feedback::SystemInfo::current(perspective::key(m_perspectives->current())), this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->open();
    });
    feedbackAction->setObjectName(QStringLiteral("helpFeedback"));
    help->addSeparator();
    QAction* about = help->addAction(icon(QStringLiteral("help-about")), tr("Ü&ber TANGENTA …"), this, [this] { showAbout(this); });
    about->setObjectName(QStringLiteral("about"));
    about->setMenuRole(QAction::AboutRole);

    // --- Standardleiste ---
    CustomToolBar* standard = m_customBars->createBuiltin(QStringLiteral("standard"), tr("Standard"));
    addToolBar(standard);
    m_standardBar = standard;
    standard->setObjectName(QStringLiteral("standard"));
    standard->setMovable(false);
    standard->setIconSize(QSize(20, 20));
    standard->addActions({newDoc, openDoc, saveDoc});
    standard->addSeparator();
    standard->addActions({cut, copy, m_paste});
    standard->addSeparator();
    standard->addActions({m_undo, m_redo});
    standard->addSeparator();

    m_zoomCombo = new QComboBox(standard);
    m_zoomCombo->setEditable(true);
    m_zoomCombo->setInsertPolicy(QComboBox::NoInsert);
    m_zoomCombo->setMinimumWidth(110);
    m_zoomCombo->setToolTip(tr("Zoomstufe"));
    m_zoomCombo->addItem(tr("Seite einpassen"), -1.0);
    for (double z : {10.0, 25.0, 50.0, 75.0, 100.0, 200.0, 400.0, 800.0, 1600.0})
        m_zoomCombo->addItem(QStringLiteral("%1 %").arg(z), z);
    standard->addWidget(m_zoomCombo)->setObjectName(QStringLiteral("@zoom"));
    connect(m_zoomCombo, &QComboBox::activated, this, [this](int index) {
        const double z = m_zoomCombo->itemData(index).toDouble();
        if (z < 0)
            m_canvas->fitPage();
        else
            m_canvas->setZoomPercent(z);
        m_canvas->setFocus();
    });
    connect(m_zoomCombo->lineEdit(), &QLineEdit::editingFinished, this, [this] {
        QString text = m_zoomCombo->currentText();
        text.remove(QLatin1Char('%')).replace(QLatin1Char(','), QLatin1Char('.'));
        bool ok = false;
        const double z = text.trimmed().toDouble(&ok);
        if (ok && z > 0)
            m_canvas->setZoomPercent(z);
        m_canvas->setFocus();
    });

    standard->addSeparator();
    // Wie ein Auswahlfeld: Text und Pfeil, ohne Symbol (ROKA 27.11.)
    auto* snapButton = new QToolButton(standard);
    snapButton->setObjectName(QStringLiteral("snapButton"));
    snapButton->setText(tr("Ausrichten an"));
    snapButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    snapButton->setPopupMode(QToolButton::InstantPopup);
    snapButton->setMenu(snapMenu);
    standard->addWidget(snapButton)->setObjectName(QStringLiteral("@snap"));
    // «✦ KI-Assistent» (ROKA 23.12.2026): Dropdown wie «Ausrichten an» mit den KI-Befehlen an einem Ort. Die Bild-Befehle
    // sind dieselben wie unter Bitmaps und Einfügen, darum grau, wo sie gerade nicht gehen (kein Bild gewählt …)
    auto* aiMenu = new QMenu(tr("KI-Assistent"), standard);
    aiMenu->setObjectName(QStringLiteral("menu-ai-assistant"));
    QAction* aiContent = aiMenu->addAction(icon(QStringLiteral("ai-assistant")), tr("&Inhalt mit KI erstellen …"), this, [this] {
        if (auto* a = findChild<QAction*>(QStringLiteral("toolsAiAssistant")))
            a->trigger(); // Andockfenster KI, Eingabe bereit
    });
    aiContent->setObjectName(QStringLiteral("aiCreateContent"));
    aiContent->setToolTip(tr("Texte und Inhalte mit der KI im Andockfenster KI erarbeiten"));
    for (const char* name : {aigen::kActionName, "bitmapAiOptimize", "bitmapAiExpand", "bitmapUpscale"})
        if (auto* a = findChild<QAction*>(QLatin1String(name)))
            aiMenu->addAction(a);
    auto* aiButton = new SameHeightToolButton(snapButton, standard);
    aiButton->setObjectName(QStringLiteral("aiAssistantButton"));
    aiButton->setText(tr("KI-Assistent"));
    aiButton->setIcon(icon(QStringLiteral("ai-sparkle")));
    aiButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    // Symbol so hoch wie die Schrift: der Knopf ist dann gleich hoch wie «Ausrichten an» daneben (ROKA 24.12.2026)
    const int aiIcon = std::min(16, aiButton->fontMetrics().height());
    aiButton->setIconSize(QSize(aiIcon, aiIcon));
    aiButton->setToolTip(tr("Inhalte und Bilder mit KI erstellen, optimieren, erweitern oder hochrechnen"));
    aiButton->setPopupMode(QToolButton::InstantPopup);
    aiButton->setMenu(aiMenu);
    standard->addSeparator(); // Trennstrich: «Ausrichten an» und «KI-Assistent» heben sich voneinander ab (ROKA 24.12.2026)
    standard->addWidget(aiButton)->setObjectName(QStringLiteral("@ai"));
    standard->captureDefaults();

    // --- Eigenschaftsleiste in eigener Zeile ---
    addToolBarBreak();
    auto* propertyBar = new PropertyBar(m_editor, *m_canvas, this);
    connect(propertyBar, &PropertyBar::traceRequested, this, &MainWindow::traceImage);
    connect(propertyBar, &PropertyBar::alignDialogRequested, this, [this] { showAlignDialog(0); });
    connect(propertyBar, &PropertyBar::editBitmapRequested, this, &MainWindow::editBitmap);
    connect(propertyBar, &PropertyBar::problemReported, this, [this](const QString& problem) { statusBar()->showMessage(problem, 8000); });
    connect(propertyBar, &PropertyBar::objectActionRequested, this, [this](const QString& id) {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        if (id == QLatin1String("qrEdit") && objects.size() == 1)
            editQrCode(objects.first()->id());
        else if (id == QLatin1String("qrbillEdit") && objects.size() == 1)
            editQrBill(objects.first()->id());
        else if (id == ChartObject::EditAction && objects.size() == 1)
            editChart(objects.first()->id());
        else if (id == QLatin1String("blendPath"))
            blendAlongPath();
        else if (id == QLatin1String("blendDetach") && objects.size() == 1)
            m_editor.detachBlendPath(objects.first()->id());
        else if (id == QLatin1String("placedEdit") && objects.size() == 1)
            editPlacedPageSource(objects.first()->id());
        else if (id == QLatin1String("placedRefresh")) {
            m_editor.refreshPlacedPages(true);
            watchPlacedPages();
            statusBar()->showMessage(m_editor.brokenPlacedPages().isEmpty() ? tr("Platzierte Seiten aktualisiert.")
                                                                           : tr("Aktualisiert; bei einer platzierten Seite fehlt die Quelle."),
                                     6000);
        } else if (id == QLatin1String("placedUnlink") && objects.size() == 1)
            m_editor.unlinkPlacedPage(objects.first()->id());
    });
    addToolBar(propertyBar);
    m_propertyBar = propertyBar;
}

void MainWindow::createToolbox()
{
    QToolBar* tools = new QToolBar(tr("Hilfsmittel"), this);
    m_toolbox = tools;
    tools->setObjectName(QStringLiteral("toolbox"));
    tools->setMovable(false);
    tools->setIconSize(QSize(22, 22));
    addToolBar(Qt::LeftToolBarArea, tools);

    auto* group = new QActionGroup(this);
    // Werkzeug als Aktion mit vorbelegtem Tastaturbefehl (Optionen > Befehle > Hilfsmittel). Die Aktionen
    // hängen auch am Fenster, sonst greifen die Kürzel nicht (die Ausklapplisten sind meist zu).
    m_toolCommands = new QMenu(tr("Hilfsmittel"), this);
    m_toolCommands->setObjectName(QStringLiteral("toolCommands"));
    m_toolCommands->setProperty("commandGroup", true);
    auto tool = [&](ToolId id, const QString& iconName, const QString& name, const QKeySequence& key = {}) {
        auto* a = new QAction(icon(iconName), name, this);
        // Kennung "tool:<Symbol ohne tool->", z. B. tool:rectangle (Kürzel der Umsteiger, PerspectiveShortcuts.cpp)
        a->setObjectName(QStringLiteral("tool:") + (iconName.startsWith(QLatin1String("tool-")) ? iconName.mid(5) : iconName));
        a->setProperty("toolName", name);
        a->setShortcut(key);
        a->setCheckable(true);
        connect(a, &QAction::triggered, this, [this, id] { m_canvas->setTool(id); });
        group->addAction(a);
        m_toolCommands->addAction(a);
        addAction(a);
        m_toolActions.insert(static_cast<int>(id), a);
        return a;
    };
    auto flyout = [&](const QList<QAction*>& actions) {
        tools->addWidget(new FlyoutButton(FlyoutButton::Kind::ToolGroup, actions, tools));
    };
    // Reihenfolge und Gruppen
    tools->addAction(tool(ToolId::Pick, QStringLiteral("tool-pick"), tr("Auswahl")));
    // Leertaste wechselt in der Arbeitsfläche zwischen Auswahl und dem letzten Zeichenwerkzeug
    m_toolActions.value(static_cast<int>(ToolId::Pick))->setProperty("toolHint", tr("Leertaste"));
    // Form mit den Formgebungswerkzeugen
    flyout({tool(ToolId::Shape, QStringLiteral("tool-shape"), tr("Form"), QKeySequence(Qt::Key_F10)),
            tool(ToolId::Smear, QStringLiteral("tool-smear"), tr("Verschmieren")),
            tool(ToolId::Twirl, QStringLiteral("tool-twirl"), tr("Wirbel")),
            tool(ToolId::Attract, QStringLiteral("tool-attract"), tr("Anziehen")),
            tool(ToolId::Repel, QStringLiteral("tool-repel"), tr("Abstossen")),
            tool(ToolId::Smudge, QStringLiteral("tool-smudge"), tr("Verwischen")),
            tool(ToolId::Roughen, QStringLiteral("tool-roughen"), tr("Aufrauen")),
            tool(ToolId::FreeTransform, QStringLiteral("tool-free-transform"), tr("Freie Transformation"))});
    flyout({tool(ToolId::Crop, QStringLiteral("tool-crop"), tr("Beschneiden")),
            tool(ToolId::Knife, QStringLiteral("tool-knife"), tr("Messer")),
            tool(ToolId::Eraser, QStringLiteral("tool-eraser"), tr("Radierer"), QKeySequence(Qt::Key_X)),
            tool(ToolId::VirtualDelete, QStringLiteral("tool-virtual-delete"), tr("Virtuelles Segment löschen"))});
    flyout({tool(ToolId::Zoom, QStringLiteral("tool-zoom"), tr("Zoom"), QKeySequence(Qt::Key_Z)),
            tool(ToolId::Pan, QStringLiteral("tool-pan"), tr("Schwenken"), QKeySequence(Qt::Key_H))});
    flyout({tool(ToolId::Freehand, QStringLiteral("tool-freehand"), tr("Freihand"), QKeySequence(Qt::Key_F5)),
            tool(ToolId::Line, QStringLiteral("tool-line"), tr("2-Punkt-Linie")),
            tool(ToolId::LiveSketch, QStringLiteral("tool-livesketch"), tr("LiveSketch")),
            tool(ToolId::Bezier, QStringLiteral("tool-bezier"), tr("Bézier")),
            tool(ToolId::ArtisticMedia, QStringLiteral("tool-media"), tr("Künstlerische Medien"), QKeySequence(Qt::Key_I)),
            tool(ToolId::SmartDrawing, QStringLiteral("tool-smart"), tr("Smart-Zeichnen"), QKeySequence(Qt::SHIFT | Qt::Key_S)),
            tool(ToolId::Pen, QStringLiteral("tool-pen"), tr("Stift")),
            tool(ToolId::BSpline, QStringLiteral("tool-bspline"), tr("B-Spline")),
            tool(ToolId::Polyline, QStringLiteral("tool-polyline"), tr("Polylinie")),
            tool(ToolId::ThreePointCurve, QStringLiteral("tool-3point"), tr("3-Punkt-Kurve"))});
    tools->addSeparator();
    flyout({tool(ToolId::Rectangle, QStringLiteral("tool-rectangle"), tr("Rechteck"), QKeySequence(Qt::Key_F6)),
            tool(ToolId::ThreePointRectangle, QStringLiteral("tool-rectangle-3point"), tr("3-Punkt-Rechteck"))});
    flyout({tool(ToolId::Ellipse, QStringLiteral("tool-ellipse"), tr("Ellipse"), QKeySequence(Qt::Key_F7)),
            tool(ToolId::ThreePointEllipse, QStringLiteral("tool-ellipse-3point"), tr("3-Punkt-Ellipse"))});
    flyout({tool(ToolId::Polygon, QStringLiteral("tool-polygon"), tr("Polygon"), QKeySequence(Qt::Key_Y)),
            tool(ToolId::Star, QStringLiteral("tool-star"), tr("Stern")),
            tool(ToolId::ComplexStar, QStringLiteral("tool-complex-star"), tr("Komplexer Stern")),
            tool(ToolId::GraphPaper, QStringLiteral("tool-graph-paper"), tr("Millimeterpapier"), QKeySequence(Qt::Key_D)),
            tool(ToolId::Spiral, QStringLiteral("tool-spiral"), tr("Spirale"), QKeySequence(Qt::Key_A))});
    // Perfekte Formen
    flyout({tool(ToolId::PerfectBasic, QStringLiteral("perfect-basic"), tr("Grundformen")),
            tool(ToolId::PerfectArrow, QStringLiteral("perfect-arrow"), tr("Pfeilformen")),
            tool(ToolId::PerfectFlowchart, QStringLiteral("perfect-flowchart"), tr("Flussdiagrammformen")),
            tool(ToolId::PerfectBanner, QStringLiteral("perfect-banner"), tr("Banner- und Sternformen")),
            tool(ToolId::PerfectCallout, QStringLiteral("perfect-callout"), tr("Legendenformen"))});
    tools->addAction(tool(ToolId::Text, QStringLiteral("tool-text"), tr("Text"), QKeySequence(Qt::Key_F8)));
    tools->addAction(tool(ToolId::Table, QStringLiteral("tool-table"), tr("Tabelle")));
    flyout({tool(ToolId::DimensionParallel, QStringLiteral("tool-dimension"), tr("Parallelbemassung")),
            tool(ToolId::DimensionHV, QStringLiteral("tool-dimension-hv"), tr("Horizontal- oder Vertikalbemassung")),
            tool(ToolId::DimensionAngle, QStringLiteral("tool-dimension-angle"), tr("Winkelbemassung"))});
    flyout({tool(ToolId::Connector, QStringLiteral("tool-connector"), tr("Gerade Verbindung")),
            tool(ToolId::ConnectorAngle, QStringLiteral("tool-connector-angle"), tr("Rechtwinklige Verbindung")),
            tool(ToolId::ConnectorRound, QStringLiteral("tool-connector-round"), tr("Abgerundete rechtwinklige Verbindung"))});
    flyout({tool(ToolId::ColorPipette, QStringLiteral("tool-pipette"), tr("Farbpipette")),
            tool(ToolId::AttributePipette, QStringLiteral("tool-attr-pipette"), tr("Attributpipette"))});
    tools->addSeparator();
    flyoutButton(tools, QStringLiteral("tool-outline"), tr("Kontur", "Umrisslinie"), m_outlineActions);
    flyoutButton(tools, QStringLiteral("tool-fill"), tr("Füllung"), m_fillActions);
    flyout({tool(ToolId::InteractiveFill, QStringLiteral("tool-interactive-fill"), tr("Interaktive Füllung"), QKeySequence(Qt::Key_G)),
            tool(ToolId::Mesh, QStringLiteral("tool-mesh"), tr("Maschenfüllung"), QKeySequence(Qt::Key_M)),
            tool(ToolId::SmartFill, QStringLiteral("tool-smart-fill"), tr("Smart-Füllung")),
            tool(ToolId::Blend, QStringLiteral("tool-blend"), tr("Überblendung")),
            tool(ToolId::Contour, QStringLiteral("tool-contour"), tr("Kontur")),
            tool(ToolId::Distort, QStringLiteral("tool-distort"), tr("Verzerren")),
            tool(ToolId::DropShadow, QStringLiteral("tool-shadow"), tr("Hinterlegter Schatten")),
            tool(ToolId::BlockShadow, QStringLiteral("tool-block-shadow"), tr("Blockschatten")),
            tool(ToolId::Envelope, QStringLiteral("tool-envelope"), tr("Hülle")),
            tool(ToolId::Extrude, QStringLiteral("tool-extrude"), tr("Extrusion")),
            tool(ToolId::Rotate3D, QStringLiteral("tool-3d-rotate"), tr("3D drehen")),
            tool(ToolId::Transparency, QStringLiteral("tool-transparency"), tr("Transparenz")),
            tool(ToolId::Blur, QStringLiteral("tool-blur"), tr("Blur (Unschärfe)"))});
    // Kein Werkzeug, sondern ein Befehl: freie Fotos und Symbole suchen und einfügen
    tools->addSeparator();
    QAction* search = tools->addAction(icon(QStringLiteral("image-search")), tr("Bildersuche"), this, [this] { searchImages(); });
    search->setToolTip(tr("Bildersuche: freie Fotos und Symbole suchen und einfügen"));
    search->setObjectName(QStringLiteral("toolbox-image-search"));

    m_toolActions.value(static_cast<int>(ToolId::Pick))->setChecked(true);

    // Befehle der Arbeitsfläche: greifen nur, wenn sie den Fokus hat (Pfeile und Leertaste bleiben in
    // Feldern und Listen der Andockfenster normal)
    auto canvasCommand = [this](QMenu* group, const QString& text, const QKeySequence& key, auto slot) {
        auto* a = new QAction(text, this);
        a->setShortcut(key);
        a->setShortcutContext(Qt::WidgetShortcut);
        connect(a, &QAction::triggered, this, slot);
        group->addAction(a);
        m_canvas->addAction(a);
        return a;
    };
    canvasCommand(m_toolCommands, tr("Auswahl und letztes Werkzeug wechseln"), QKeySequence(Qt::Key_Space),
                  [this] { m_canvas->togglePickTool(); });
    auto* nudgeCommands = new QMenu(tr("Schubsen"), this);
    nudgeCommands->setProperty("commandGroup", true);
    const QList<std::tuple<QString, int, int, Qt::Key>> directions{
        {tr("nach oben"), 0, -1, Qt::Key_Up}, {tr("nach unten"), 0, 1, Qt::Key_Down},
        {tr("nach links"), -1, 0, Qt::Key_Left}, {tr("nach rechts"), 1, 0, Qt::Key_Right}};
    const QList<std::tuple<QString, int, Qt::KeyboardModifiers>> kinds{
        {tr("Schubsen"), 0, Qt::NoModifier}, {tr("Super-Schubsen"), 1, Qt::ShiftModifier},
        {tr("Mikro-Schubsen"), -1, Qt::ControlModifier}};
    for (const auto& [kind, scale, mods] : kinds) {
        for (const auto& [dir, dx, dy, key] : directions) {
            canvasCommand(nudgeCommands, kind + QLatin1Char(' ') + dir, QKeySequence(QKeyCombination(mods, key)),
                          [this, dx, dy, scale] { m_canvas->nudge(dx, dy, scale); });
        }
    }
    connect(m_canvas, &Canvas::toolChanged, this, [this](ToolId id) {
        if (QAction* a = m_toolActions.value(static_cast<int>(id)))
            a->setChecked(true);
    });
}

QToolButton* MainWindow::flyoutButton(QToolBar* bar, const QString& iconName, const QString& tooltip,
                                      const QList<QAction*>& actions)
{
    // Ausklappliste: Klick öffnet die Liste
    auto* button = new FlyoutButton(FlyoutButton::Kind::Commands, actions, bar);
    button->setIcon(icon(iconName));
    button->setToolTip(tooltip);
    bar->addWidget(button);
    return button;
}

void MainWindow::editUniformFill()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    const Fill current = objects.isEmpty() ? m_editor.defaultStyle().fill : objects.first()->style().fill;
    if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Gleichmässige Füllung"),
                                                             current.representativeColor().value_or(Color(0, 0, 0))))
        m_editor.setSelectionFill(Fill::solid(*c));
}

void MainWindow::editFountainFill()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    const Fill current = objects.isEmpty() ? m_editor.defaultStyle().fill : objects.first()->style().fill;
    if (const std::optional<Fill> f = GradientDialog::getFill(this, current, m_editor.selectionLocalSize()))
        m_editor.setSelectionFill(*f);
}

void MainWindow::editPatternFill(PatternFill::Kind kind)
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    PatternFill p;
    if (!objects.isEmpty() && objects.first()->style().fill.isPattern())
        p = objects.first()->style().fill.pattern;
    else
        p.kind = kind;
    PatternFillDialog dialog(p, this);
    dialog.setKind(p.kind == kind || objects.isEmpty() || !objects.first()->style().fill.isPattern() ? kind : p.kind);
    if (dialog.exec() == QDialog::Accepted)
        m_editor.setSelectionFill(Fill::patternFill(dialog.pattern()));
}

void MainWindow::editOutlinePen()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    OutlinePenDialog dialog(objects.isEmpty() ? m_editor.defaultStyle() : objects.first()->style(), this);
    if (dialog.exec() == QDialog::Accepted)
        m_editor.setSelectionOutlinePen(dialog.style());
}

void MainWindow::editOutlineColor()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    const Style style = objects.isEmpty() ? m_editor.defaultStyle() : objects.first()->style();
    if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Konturfarbe"), style.stroke.value_or(Color(0, 0, 0))))
        m_editor.setSelectionStroke(*c);
}

namespace {

// Ruft bei jeder Layout-Anfrage des beobachteten Widgets eine Funktion auf
class LayoutWatcher : public QObject
{
public:
    LayoutWatcher(std::function<void()> fn, QObject* parent) : QObject(parent), m_fn(std::move(fn)) {}
    bool eventFilter(QObject*, QEvent* e) override
    {
        if (e->type() == QEvent::LayoutRequest)
            m_fn();
        return false;
    }

private:
    std::function<void()> m_fn;
};

} // namespace

QDockWidget* MainWindow::addDocker(const QString& title, const QString& objectName, QWidget* content)
{
    auto* dock = new QDockWidget(title, this);
    dock->setObjectName(objectName);
    // In einer Rollfläche: übereinander angedockt bestimmt sonst die Summe der Mindesthöhen
    // die Mindesthöhe des ganzen Fensters (auf kleinen Bildschirmen höher als der Bildschirm)
    auto* scroll = new QScrollArea(dock);
    scroll->setWidget(content);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    // Breite samt senkrechtem Rollbalken: sonst ist der Inhalt schmaler als seine Mindestbreite, es erscheint ein
    // waagrechter Rollbalken und umbrochene Hinweise werden rechts abgeschnitten
    // (wächst mit, wenn der Inhalt später breiter wird, z. B. ein anderer Reiter oder längere Namen)
    auto fitWidth = [scroll, content] {
        scroll->setMinimumSize(content->minimumSizeHint().width() + scroll->style()->pixelMetric(QStyle::PM_ScrollBarExtent, nullptr, scroll), 80);
    };
    fitWidth();
    content->installEventFilter(new LayoutWatcher(fitWidth, scroll));
    dock->setWidget(scroll);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    addDockWidget(Qt::RightDockWidgetArea, dock);
    m_helpButtons->addTo(dock);
    m_dockerMenu->addAction(dock->toggleViewAction());
    // Über das Menü eingeblendet: als Reiter nach vorn holen, nicht hinter dem bisherigen verstecken
    connect(dock->toggleViewAction(), &QAction::triggered, dock, [dock](bool on) {
        if (on)
            dock->raise();
    });
    return dock;
}

void MainWindow::createDockers()
{
    startuptrace::Steps steps;
    // Mehrere Andockfenster als Reiter, die Reiter senkrecht rechts daneben
    setDockOptions(QMainWindow::AnimatedDocks | QMainWindow::AllowTabbedDocks);
    setTabPosition(Qt::RightDockWidgetArea, QTabWidget::East);
    setTabPosition(Qt::LeftDockWidgetArea, QTabWidget::West);
    steps.next("Andockfenster: m_firstDocker");
    m_firstDocker = addDocker(tr("Objekt-Manager"), QStringLiteral("objectManager"), createObjectManagerPanel(m_editor, this));
    steps.next("Andockfenster: m_shapingDock");
    m_shapingDock = addDocker(tr("Formen"), QStringLiteral("shaping"), new ShapingDocker(m_editor, *m_canvas, this));
    steps.next("Andockfenster: m_propertiesDock");
    m_propertiesDock = addDocker(tr("Objekteigenschaften"), QStringLiteral("objectProperties"), new ObjectPropertiesDocker(m_editor, this));
    steps.next("Andockfenster: m_symbolDock");
    m_symbolDock = addDocker(tr("Symbol-Manager"), QStringLiteral("symbols"), new SymbolDocker(m_editor, this));
    steps.next("Andockfenster: m_transformDocker");
    m_transformDocker = new TransformDocker(m_editor, this);
    steps.next("Andockfenster: m_transformDock");
    m_transformDock = addDocker(tr("Änderungen"), QStringLiteral("transform"), m_transformDocker);
    steps.next("Andockfenster: m_scriptDocker");
    m_scriptDocker = new ScriptDocker(m_editor, this);
    steps.next("Andockfenster: m_scriptDock");
    m_scriptDock = addDocker(tr("Skripte"), QStringLiteral("scripts"), m_scriptDocker);
    steps.next("Andockfenster: m_lensDocker");
    m_lensDocker = new LensDocker(m_editor, this);
    steps.next("Andockfenster: m_lensDock");
    m_lensDock = addDocker(tr("Linse"), QStringLiteral("lens"), m_lensDocker);
    steps.next("Andockfenster: m_envelopeDocker");
    m_envelopeDocker = new EnvelopeDocker(m_editor, *m_canvas, this);
    steps.next("Andockfenster: m_envelopeDock");
    m_envelopeDock = addDocker(tr("Hülle"), QStringLiteral("envelope"), m_envelopeDocker);
    steps.next("Andockfenster: m_cornersDock");
    m_cornersDock = addDocker(tr("Ecken"), QStringLiteral("corners"), new CornersDocker(m_editor, *m_canvas, this));
    steps.next("Andockfenster: m_textPropsDock");
    m_textPropsDock = addDocker(tr("Texteigenschaften"), QStringLiteral("textProperties"), new TextPropertiesDocker(m_editor, *m_canvas, this));
    steps.next("Andockfenster: m_stylesDock");
    m_stylesDock = addDocker(tr("Stile"), QStringLiteral("styles"), new StylesDocker(m_editor, *m_canvas, this));
    steps.next("Andockfenster: m_pathEffectsDock");
    m_pathEffectsDock = addDocker(tr("Pfadeffekte"), QStringLiteral("pathEffects"), new PathEffectsDocker(m_editor, this));
    steps.next("Andockfenster: m_3dDock");
    // 3D: Aufbau kostet beim Start bis 0,9 s (Startmessung), daher erst beim ersten Anzeigen
    m_3dDock = addDocker(tr("3D"), QStringLiteral("object3d"),
                         new LazyPanel([this](QWidget* parent) { return new Object3DDocker(m_editor, *m_canvas, parent); }, this));
    steps.next("Andockfenster: m_fxDocker");
    m_fxDocker = new BitmapEffectsDocker(m_editor, *m_canvas, this);
    steps.next("Andockfenster: m_fxDock");
    m_fxDock = addDocker(tr("Effekte"), QStringLiteral("bitmapEffects"), m_fxDocker);
    // Anpassungen (ROKA 03.12.): Korrekturen mit Reglern direkt im Andockfenster
    steps.next("Andockfenster: m_adjustDock");
    m_adjustDock = addDocker(tr("Anpassungen"), QStringLiteral("adjustments"),
                             new AdjustmentsDocker(m_editor, [this] { m_fxDocker->applyEffects(); }, this));
    steps.next("Andockfenster: m_mediaDocker");
    m_mediaDocker = new MediaDocker(m_editor, *m_canvas, this);
    steps.next("Andockfenster: m_mediaDock");
    m_mediaDock = addDocker(tr("Künstlerische Medien"), QStringLiteral("artisticMedia"), m_mediaDocker);
    steps.next("Andockfenster: m_pagesDocker");
    m_pagesDocker = new PagesDocker(m_editor, *m_canvas, this);
    steps.next("Andockfenster: m_pagesDock");
    m_pagesDock = addDocker(tr("Seiten"), QStringLiteral("pages"), m_pagesDocker);
    // KI-Assistent (Extras > KI-Assistent)
    steps.next("Andockfenster: m_aiPanel");
    m_aiPanel = new AiPanel(m_editor, *m_canvas, this, this);
    steps.next("Andockfenster: m_externalMcp");
    m_externalMcp = new ExternalMcp(m_editor, *m_canvas, this, this);
    steps.next("Andockfenster: m_aiDock");
    m_aiDock = addDocker(tr("KI"), QStringLiteral("ai"), m_aiPanel);
    connect(m_aiPanel, &AiPanel::optionsRequested, this, [this] {
        OptionsDialog dialog(m_editor, this);
        dialog.selectPage(tr("Global/KI"));
        dialog.exec();
        m_aiPanel->reloadAccounts();
    });
    // Projekt/CI (ROKA 07.12.2026)
    steps.next("Andockfenster: m_projectDocker");
    m_projectDocker = new ProjectDocker(m_editor, *m_canvas, this);
    steps.next("Andockfenster: m_projectDock");
    m_projectDock = addDocker(tr("Projekt/CI"), QStringLiteral("projectCi"), m_projectDocker);
    // Alle als Reiter einer Gruppe (wie gewohnt), nicht übereinander
    for (QDockWidget* d : {m_propertiesDock, m_symbolDock, m_transformDock, m_scriptDock})
        tabifyDockWidget(m_firstDocker, d);
    tabifyDockWidget(m_firstDocker, m_shapingDock);
    tabifyDockWidget(m_firstDocker, m_lensDock);
    tabifyDockWidget(m_firstDocker, m_envelopeDock);
    tabifyDockWidget(m_firstDocker, m_cornersDock);
    m_cornersDock->hide();
    tabifyDockWidget(m_firstDocker, m_textPropsDock);
    m_textPropsDock->hide();
    tabifyDockWidget(m_firstDocker, m_stylesDock);
    m_stylesDock->hide();
    tabifyDockWidget(m_firstDocker, m_pathEffectsDock);
    m_pathEffectsDock->hide();
    tabifyDockWidget(m_firstDocker, m_3dDock);
    m_3dDock->hide();
    tabifyDockWidget(m_firstDocker, m_fxDock);
    m_fxDock->hide();
    tabifyDockWidget(m_firstDocker, m_adjustDock);
    m_adjustDock->hide();
    tabifyDockWidget(m_firstDocker, m_mediaDock);
    m_mediaDock->hide();
    tabifyDockWidget(m_firstDocker, m_pagesDock);
    m_pagesDock->hide();
    m_shapingDock->hide();
    m_lensDock->hide();
    m_envelopeDock->hide();
    tabifyDockWidget(m_firstDocker, m_aiDock);
    m_aiDock->hide();
    tabifyDockWidget(m_firstDocker, m_projectDock);
    m_projectDock->hide();
    m_firstDocker->raise();
}

void MainWindow::rebuildPageTabs()
{
    QSignalBlocker block(m_pageTabs);
    const Document& doc = m_editor.document();
    while (m_pageTabs->count() > doc.pageCount())
        m_pageTabs->removeTab(m_pageTabs->count() - 1);
    const bool translated = doc.isMultilingual() && doc.activeLanguage() != doc.originalLanguage();
    for (int i = 0; i < doc.pageCount(); ++i) {
        const QString title = displayName(doc.page(i));
        if (i < m_pageTabs->count())
            m_pageTabs->setTabText(i, title);
        else
            m_pageTabs->addTab(title);
        // In einer übersetzten Sprache: Zustand je Seite als Punkt (grün übersetzt, grau Kopie, orange veraltet)
        m_pageTabs->setTabIcon(i, translated ? LanguageBar::stateIcon(int(doc.variantState(i, doc.activeLanguage()))) : QIcon());
    }
    m_pageTabs->setCurrentIndex(m_editor.currentPageIndex());
    m_pageLabel->setText(tr("%1 von %2").arg(m_editor.currentPageIndex() + 1).arg(doc.pageCount()));
}

void MainWindow::updateActions()
{
    const Document& doc = m_editor.document();
    m_undo->setEnabled(doc.canUndo());
    m_redo->setEnabled(doc.canRedo());
    m_undo->setText(doc.canUndo() ? tr("&Rückgängig: %1").arg(doc.undoText()) : tr("&Rückgängig"));
    m_redo->setText(doc.canRedo() ? tr("Wieder&herstellen: %1").arg(doc.redoText()) : tr("Wieder&herstellen"));
    m_paste->setEnabled(Editor::canPaste());
    m_pasteSpecial->setEnabled(Editor::canPaste());
    updateLabelActions();
    const bool hasSelection = !m_editor.selection().isEmpty();
    for (QAction* a : std::as_const(m_selectionActions))
        a->setEnabled(hasSelection);
    // Gesperrte Objekte lassen sich kopieren, aber nicht ausschneiden oder löschen
    const bool editable = m_editor.selectionHasUnlocked();
    m_cut->setEnabled(editable);
    m_toCurves->setEnabled(m_editor.canConvertSelectionToCurves());
    m_group->setEnabled(m_editor.canGroupSelection());
    m_ungroup->setEnabled(m_editor.canUngroupSelection());
    m_combine->setEnabled(m_editor.canCombineSelection());
    m_breakApart->setEnabled(m_editor.canBreakApartSelection());
    m_lock->setEnabled(editable);
    m_unlock->setEnabled(m_editor.selectionHasLocked());
    for (auto it = m_arrangeActions.cbegin(); it != m_arrangeActions.cend(); ++it)
        it.value()->setEnabled(m_editor.canArrange(Editor::Arrange(it.key())));
    for (QAction* a : std::as_const(m_placeActions))
        a->setEnabled(editable);
    for (auto it = m_shapeActions.cbegin(); it != m_shapeActions.cend(); ++it)
        it.value()->setEnabled(m_editor.canShapeSelection(Editor::ShapeOp(it.key())));
    m_breakConnector->setEnabled(m_editor.canBreakConnectors());
    m_linkText->setEnabled(m_editor.canLinkSelectedTextFrames());
    m_unlinkText->setEnabled(m_editor.canUnlinkSelectedTextFrames());
    const bool image = m_editor.selectedImage() && editable;
    for (QAction* a : std::as_const(m_bitmapActions))
        a->setEnabled(image);
    // Bitmap-Effekte: an Bitmaps destruktiv, an allen anderen Objekten als Effektstapel
    for (QAction* a : std::as_const(m_fxActions))
        a->setEnabled(editable && !m_editor.selection().isEmpty());
    // Ohne Dokument bleibt gesperrt, was eben wieder eingeschaltet wurde (z.B. Einfügen bei neuer Zwischenablage)
    if (m_documentless)
        lockForDocumentless();
}

void MainWindow::traceImage(int preset, bool quick)
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    Options& options = Options::instance();
    if (quick) {
        // Blitzvektorisierung ohne Dialog; Bildtyp aus Optionen > SuperTrace (0 = zuletzt benutzt)
        const int choice = options.integer(QStringLiteral("ws/trace/quick"));
        const int quickPreset = choice > 0 ? choice - 1 : options.integer(QStringLiteral("ws/trace/lastPreset"));
        trace::Settings settings = trace::presetSettings(trace::Preset(std::clamp(quickPreset, 0, int(trace::presets().size()) - 1)));
        settings.maxSide = 400 + 12 * std::clamp(options.integer(QStringLiteral("ws/trace/performance")), 0, 100);
        trace::Result result;
        {
            busy::Scope busy(tr("Bild wird vektorisiert …"));
            result = trace::run(image->image(), settings);
        }
        m_editor.vectorizeImage(id, result, false);
        return;
    }
    TraceDialog dialog(image->image(), trace::Preset(preset), this);
    connect(&dialog, &TraceDialog::optionsRequested, this, [this, &dialog] {
        OptionsDialog optionsDialog(m_editor, this, &dialog);
        optionsDialog.selectPage(tr("Arbeitsbereich/SuperTrace"));
        optionsDialog.exec();
    });
    if (dialog.exec() == QDialog::Accepted) {
        options.set(QStringLiteral("ws/trace/lastPreset"), int(dialog.preset()));
        m_editor.vectorizeImage(id, dialog.result(), dialog.deleteOriginal());
    }
}

void MainWindow::enableMcp(int port)
{
    m_externalMcp->forceOn(port);
    if (!m_externalMcp->error().isEmpty())
        statusBar()->showMessage(m_externalMcp->error(), 10000);
    else
        statusBar()->showMessage(tr("MCP-Schnittstelle: %1").arg(m_externalMcp->url()), 10000);
}

void MainWindow::traceCenterline()
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    auto settingsFor = [](const QList<int>& v) {
        trace::CenterlineSettings s;
        s.threshold = v.value(0);
        s.minLength = v.value(1);
        s.smoothing = v.value(2);
        s.uniformWidth = v.value(3) == 1;
        s.maxSide = 1200; // Vorschau schneller
        return s;
    };
    // Vorschau: Bild blass, die gefundenen Mittellinien rot darüber
    EffectDialog dialog(tr("Mittellinienvektorisierung"), image->image(),
                        {SliderSpec{tr("Schwelle (0 = automatisch):"), 0, 254, 0}, SliderSpec{tr("Kürzeste Linie (Pixel):"), 1, 200, 8},
                         SliderSpec{tr("Glätten:"), 0, 100, 50}, SliderSpec{tr("Gleiche Breite (1/0):"), 0, 1, 1}},
                        [settingsFor](const QImage& img, const QList<int>& v) {
                            const trace::Result r = trace::centerline(img, settingsFor(v));
                            QImage out(img.size(), QImage::Format_ARGB32_Premultiplied);
                            out.fill(Qt::white);
                            QPainter p(&out);
                            p.setOpacity(0.3);
                            p.drawImage(0, 0, img);
                            p.setOpacity(1.0);
                            p.setRenderHint(QPainter::Antialiasing);
                            for (const trace::Shape& shape : r.shapes) {
                                QPen pen(QColor(220, 40, 40), std::max(1.0, shape.strokeWidth), Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
                                p.strokePath(CurveObject::toPainterPath(shape.paths), pen);
                            }
                            return out;
                        },
                        this);
    dialog.setProperty("helpTopic", QStringLiteral("trace-centerline"));
    if (dialog.exec() != QDialog::Accepted)
        return;
    trace::CenterlineSettings settings = settingsFor(dialog.values());
    settings.maxSide = 2000;
    trace::Result result;
    {
        busy::Scope busy(tr("Mittellinien werden nachgezeichnet …"));
        result = trace::centerline(m_editor.document().findAs<ImageObject>(id)->image(), settings);
    }
    if (result.shapes.isEmpty()) {
        statusBar()->showMessage(tr("Keine Linien gefunden"), 6000);
        return;
    }
    m_editor.vectorizeImage(id, result, false);
}

void MainWindow::editBitmap()
{
    runBitmapEffect(QStringLiteral("adjust.lab"));
}

void MainWindow::applyImageEffect(const QString& label, const std::function<QImage(const QImage&)>& fn)
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    busy::Scope busy(tr("Effekt wird berechnet: %1 …").arg(label));
    const QImage source = image->image();
    // Im Hintergrund: das Fenster bleibt bedienbar, lange Effekte lassen sich abbrechen
    const QImage result = computeInBackground(this, tr("Effekt wird berechnet: %1 …").arg(label), [fn, source] { return fn(source); });
    if (result.isNull())
        return;
    if (qEnvironmentVariableIsSet("VEK_POOL_DEBUG"))
        qInfo("applyImageEffect %s: Quelle %dx%d fmt %d, Ergebnis %dx%d fmt %d", qPrintable(label), source.width(), source.height(),
              int(source.format()), result.width(), result.height(), int(result.format()));
    m_editor.setImagePixels(id, result, label);
}

void MainWindow::runImageDialog(const QString& label, ImagePreviewDialog& dialog)
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    if (dialog.exec() != QDialog::Accepted)
        return;
    busy::Scope busy(tr("Effekt wird berechnet: %1 …").arg(label));
    QImage result;
    if (const auto job = dialog.processor()) {
        // Im Hintergrund (Impressionismus an einem Foto braucht eine halbe Minute): das Fenster bleibt bedienbar
        result = computeInBackground(this, tr("Effekt wird berechnet: %1 …").arg(label),
                                     [job, original = dialog.originalImage()] { return job(original); });
        if (result.isNull())
            return; // abgebrochen
    } else {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        result = dialog.result();
        QApplication::restoreOverrideCursor();
    }
    m_editor.setImagePixels(id, result, label);
}

void MainWindow::runCutoutAssistant()
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    NodeId id = image->id();
    CutoutAssistant dialog(image->image(), this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    QImage result;
    {
        busy::Scope busy(tr("Motiv wird freigestellt …"));
        result = dialog.result();
    }
    if (dialog.keepOriginal()) {
        // Ausschnitt und Originalbild: Kopie an Ort und Stelle bekommt den Ausschnitt, das Original bleibt darunter
        m_editor.duplicateInPlace();
        if (const ImageObject* copy = m_editor.selectedImage())
            id = copy->id();
    }
    m_editor.setImagePixels(id, result, tr("Freistellungs-Assistent"));
}

void MainWindow::offerRestart(const QString& title, const QString& question)
{
    const auto answer = QMessageBox::question(
        this, title.isEmpty() ? tr("Oberflächengrösse") : title,
        question.isEmpty() ? tr("Die neue Oberflächengrösse gilt ab dem nächsten Start. Jetzt neu starten?") : question);
    if (answer != QMessageBox::Yes)
        return;
    // Erst schliessen (fragt nach ungespeicherten Änderungen), dann neu starten
    const QStringList arguments{m_editor.filePath()};
    if (close())
        QProcess::startDetached(QApplication::applicationFilePath(),
                                m_editor.filePath().isEmpty() ? QStringList() : arguments);
}

void MainWindow::showObjectContextMenu(const QPoint& globalPos)
{
    if (m_perspectives && m_perspectives->current() == Perspective::Simple) {
        showSimpleContextMenu(globalPos); // MainWindowSimpleMenu.cpp
        return;
    }
    showAdvancedContextMenu(globalPos);
}

void MainWindow::showAdvancedContextMenu(const QPoint& globalPos)
{
    updateActions();
    QMenu menu(this); // erbt das Stylesheet des Fensters
    if (const QList<const DrawObject*> sel = m_editor.selectedObjects(); sel.size() == 1 && node_cast<ChartObject>(sel.first())) {
        const NodeId id = sel.first()->id();
        QAction* data = menu.addAction(icon(QStringLiteral("chart-data")), tr("Diagrammdaten bearbeiten …"), this, [this, id] { editChart(id); });
        data->setObjectName(QStringLiteral("chartEditData"));
        data->setEnabled(!m_editor.isLocked(id));
        menu.addSeparator();
    }
    menu.addActions({m_group, m_ungroup});
    menu.addSeparator();
    menu.addActions({m_toCurves, m_breakApart, m_wrapText, m_breakConnector});
    if (m_linkText->isEnabled() || m_unlinkText->isEnabled()) {
        menu.addSeparator();
        menu.addAction(m_linkText->isEnabled() ? m_linkText : m_unlinkText);
    }
    menu.addSeparator();
    menu.addActions({m_undo, m_cut, m_copy, m_delete});
    // Wie gewohnt nur der passende der beiden Einträge
    menu.addAction(m_editor.selectionHasUnlocked() ? m_lock : m_unlock);
    menu.addSeparator();
    menu.addActions({m_hyperlink, m_altText});
    menu.addSeparator();
    menu.addMenu(m_arrangeMenu);
    addLabelObjectAction(menu);
    menu.exec(globalPos);
}

QString MainWindow::documentBaseName() const
{
    if (!m_editor.filePath().isEmpty())
        return QFileInfo(m_editor.filePath()).completeBaseName();
    if (const QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
        if (const QString source = window->property("sourceName").toString(); !source.isEmpty())
            return QFileInfo(source).completeBaseName();
    return tr("Unbenannt");
}

QString MainWindow::suggestedExportPath(const QString& suffix) const
{
    const QString file = documentBaseName() + QLatin1Char('.') + suffix;
    // Projektdokument (gespeichert im Projektordner oder neu im offenen Projekt): Ordner «Ausgabe» (ROKA 09.12.2026)
    std::optional<project::Project> p;
    if (m_project && (m_editor.filePath().isEmpty() || m_project->contains(m_editor.filePath())))
        p = m_project;
    else
        p = project::findForFile(m_editor.filePath());
    if (p) {
        QDir().mkpath(p->outputPath());
        return QDir(p->outputPath()).filePath(file);
    }
    // Sonst: zuletzt verwendet, sonst der Ordner der Zeichnung, sonst «Dokumente» (nicht der Benutzerordner mit .cache usw.)
    QString dir = QSettings().value(QStringLiteral("files/exportDir")).toString();
    if (dir.isEmpty() || !QFileInfo(dir).isDir())
        dir = m_editor.filePath().isEmpty() ? QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)
                                             : QFileInfo(m_editor.filePath()).absolutePath();
    return QDir(dir).filePath(file);
}

void MainWindow::updateTitle()
{
    QString name = m_editor.filePath().isEmpty() ? tr("Unbenannt") : QFileInfo(m_editor.filePath()).fileName();
    if (const RemoteDocument* remote = m_remote.value(m_editor.filePath()))
        name = remote->readOnly() ? tr("%1 – %2 (nur lesen)").arg(remote->fileName(), remote->url().host())
                                  : tr("%1 – %2").arg(remote->fileName(), remote->url().host());
    if (m_editor.filePath().isEmpty())
        if (const QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            if (const QString source = window->property("sourceName").toString(); !source.isEmpty())
                name = source;
    // Maximiert hängt Qt den Fenstertitel des Dokuments an: "TANGENTA - [Name]"
    setWindowTitle(QStringLiteral("TANGENTA"));
    if (m_documentless) {
        // Ohne Dokument: kein «[Unbenannt]» im Titel
        if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            window->setWindowTitle(QString());
        return;
    }
    if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex())) {
        window->setWindowTitle(name + QStringLiteral("[*]"));
        window->setWindowModified(m_editor.document().isModified());
    }
}

void MainWindow::updateStatus()
{
    // Ohne Dokument: keine Seitenmasse und Farben des ruhenden leeren Dokuments
    m_styleIndicator->setVisible(!m_documentless);
    if (m_documentless) {
        m_infoLabel->clear();
        m_positionLabel->clear();
        return;
    }
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty()) {
        const QSizeF size = m_editor.currentPage().size();
        m_infoLabel->setText(tr("%1 — %2 × %3 mm")
                                 .arg(displayName(m_editor.currentPage()))
                                 .arg(number(size.width(), 1), number(size.height(), 1)));
        std::optional<Style> defaults = m_editor.defaultStyle();
        m_styleIndicator->setStyle(defaults);
        return;
    }
    if (objects.size() == 1) {
        const bool onMaster = m_editor.document().pageOf(objects.first()->id()) == &m_editor.document().masterPage();
        QString text = tr("%1 auf %2%3").arg(displayName(*objects.first()), displayName(*objects.first()->parent()),
                                             onMaster ? tr(" (Masterseite)") : QString());
        // QR-Rechnung mit «Zahlungsempfänger aus den Optionen», die Optionen sind leer
        if (const auto* bill = node_cast<QrBillObject>(objects.first()); bill && bill->creditorMissing())
            text += QStringLiteral(" — ") + QrBillObject::missingCreditorText();
        m_infoLabel->setText(text);
    } else {
        m_infoLabel->setText(tr("%1 Objekte ausgewählt").arg(objects.size()));
    }
    m_styleIndicator->setStyle(objects.first()->style());
}

void MainWindow::updateZoomCombo()
{
    if (m_zoomCombo->lineEdit()->hasFocus())
        return;
    if (m_documentless) {
        m_zoomCombo->setEditText(QString());
        return;
    }
    m_zoomCombo->setEditText(QStringLiteral("%1 %").arg(std::lround(m_canvas->zoomPercent())));
}

namespace {

// Kurzinfos ausblenden (Optionen > Anzeige)
class TooltipFilter : public QObject {
public:
    using QObject::QObject;
    bool eventFilter(QObject*, QEvent* e) override { return e->type() == QEvent::ToolTip; }
};

QString plainMenuText(QString text)
{
    text.remove(QLatin1Char('&'));
    const int tab = text.indexOf(QLatin1Char('\t'));
    if (tab >= 0)
        text.truncate(tab);
    return text.trimmed();
}

void forEachMenuAction(QMenu* menu, const QString& path, const std::function<void(const QString&, QAction*)>& fn)
{
    for (QAction* a : menu->actions()) {
        if (a->isSeparator())
            continue;
        if (a->menu())
            forEachMenuAction(a->menu(), path + QLatin1Char('/') + plainMenuText(a->text()), fn);
        else
            fn(path + QLatin1Char('/') + plainMenuText(a->text()), a);
    }
}

} // namespace

void MainWindow::openOptions()
{
    OptionsDialog dialog(m_editor, this, this);
    dialog.exec();
    // Ohne Dokument: Der Dialog gibt beim Schliessen Menüleiste und Leisten wieder frei (Video 57) – danach erneut sperren
    if (m_documentless) {
        hideForDocumentless();
        lockForDocumentless();
    }
}

void MainWindow::applyShortcuts()
{
    const QJsonObject custom =
        QJsonDocument::fromJson(Options::instance().text(QStringLiteral("ws/custom/shortcuts")).toUtf8()).object();
    for (QAction* top : perspective::commandMenus(this)) { // auch in «Einfach»: alle Befehle
        if (!top->menu())
            continue;
        forEachMenuAction(top->menu(), plainMenuText(top->text()), [&custom](const QString& path, QAction* a) {
            if (!a->property("defaultShortcut").isValid())
                a->setProperty("defaultShortcut", a->shortcut().toString());
            a->setShortcut(custom.contains(path) ? QKeySequence(custom.value(path).toString())
                                                 : QKeySequence(a->property("defaultShortcut").toString()));
        });
    }
    // Befehle ausserhalb der Menüleiste (Werkzeuge, Schubsen): gleiche Ablage unter "<Gruppe>/<Befehl>";
    // der Tooltip eines Werkzeugs nennt das aktuelle Kürzel
    for (QMenu* group : findChildren<QMenu*>()) {
        if (!group->property("commandGroup").toBool())
            continue;
        forEachMenuAction(group, plainMenuText(group->title()), [&custom](const QString& path, QAction* a) {
            if (!a->property("defaultShortcut").isValid())
                a->setProperty("defaultShortcut", a->shortcut().toString());
            a->setShortcut(custom.contains(path) ? QKeySequence(custom.value(path).toString())
                                                 : QKeySequence(a->property("defaultShortcut").toString()));
            const QString name = a->property("toolName").toString();
            if (name.isEmpty())
                return;
            const QString key = a->shortcut().isEmpty() ? a->property("toolHint").toString()
                                                        : a->shortcut().toString(QKeySequence::NativeText);
            a->setToolTip(key.isEmpty() ? name : MainWindow::tr("%1 (%2)").arg(name, key));
        });
    }
    // Kürzel nur einer Perspektive (z. B. T in «Einfach»): gleich belegte Befehle ruhen wieder
    if (m_perspectives)
        m_perspectives->refreshShortcuts();
}

void MainWindow::applyOptions()
{
    const Options& o = Options::instance();
    // Farbschema: wechselt nur, wenn die Wahl neu ist
    theme::applySetting();
    {
        // 3D: Rechenweg (Optionen > Global > 3D)
        static const QList<d3::Backend> kBackends{d3::Backend::Auto, d3::Backend::Cuda, d3::Backend::Vulkan, d3::Backend::D3D11,
                                                  d3::Backend::OpenGL, d3::Backend::Metal, d3::Backend::Cpu};
        Render3DQueue::instance().setBackend(kBackends.value(o.integer(QStringLiteral("global/3d/backend")), d3::Backend::Auto));
    }
    // KI-Modelle: Grafikkarte (Optionen > Global > KI); eine neue Wahl verwirft die geladenen Modelle
    aidevice::setPreference(o.text(QStringLiteral("global/ai/gpu")));
    m_editor.document().setUndoLimit(o.integer(QStringLiteral("ws/general/undo")));
    RectangleObject::setScaleCorners(o.flag(QStringLiteral("ws/tools/rect/scaleCorners")));
    {
        // Dateizuordnung nur nachführen, wenn sie im Optionsdialog geändert wurde (beim ersten
        // Start wird nichts in die Registry geschrieben)
        QSettings settings;
        const QString wanted = o.value(QStringLiteral("global/filters/associate")).toString();
        if (!settings.contains(QStringLiteral("files/associated"))) {
            settings.setValue(QStringLiteral("files/associated"), wanted);
        } else if (settings.value(QStringLiteral("files/associated")).toString() != wanted) {
            registerFileTypes(wanted.split(QLatin1Char(','), Qt::SkipEmptyParts));
            settings.setValue(QStringLiteral("files/associated"), wanted);
        }
    }
    // Rechtschreibung in der Sprache der Blitzkorrektur
    static const QStringList kSpellLanguages{QStringLiteral("de_CH"), QStringLiteral("de_DE"), QStringLiteral("en_US"),
                                             QStringLiteral("fr_FR")};
    m_spellOptionLanguage = kSpellLanguages.value(o.integer(QStringLiteral("ws/text/autocorrect/language")), kSpellLanguages.first());
    syncSpellLanguage();
    // Leisten
    statusBar()->setVisible(o.flag(QStringLiteral("ws/custom/bar/status")));
    applyBarOptions();
    const bool rulers = o.flag(QStringLiteral("ws/custom/bar/rulers"));
    m_hRuler->setVisible(rulers);
    m_vRuler->setVisible(rulers);
    m_rulerCorner->setVisible(rulers);
    // Menühäkchen
    for (QAction* a : QList<QAction*>{m_rulersAction, m_guidesAction} + m_snapActions) {
        if (a) {
            const QSignalBlocker block(a);
            a->setChecked(o.flag(a->data().toString()));
        }
    }
    // Hilfslinien und Einrasten
    m_canvas->setGuidesVisible(o.flag(QStringLiteral("doc/guides/show")));
    SnapSettings& snap = m_editor.snapSettings();
    snap.guides = o.flag(QStringLiteral("doc/guides/snap"));
    snap.objects = o.flag(QStringLiteral("ws/snap/enabled"));
    snap.page = o.flag(QStringLiteral("ws/snap/page"));
    m_editor.setTreatAllObjectsAsFilled(o.flag(QStringLiteral("ws/tools/pick/treatFilled")));
    // Werkzeuge
    ShapeDefaults& d = m_editor.shapeDefaults();
    d.ellipseKind = EllipseObject::Kind(std::clamp(o.integer(QStringLiteral("ws/tools/ellipse/kind")), 0, 2));
    d.startAngle = o.number(QStringLiteral("ws/tools/ellipse/start"));
    d.endAngle = o.number(QStringLiteral("ws/tools/ellipse/end"));
    d.clockwise = o.integer(QStringLiteral("ws/tools/ellipse/clockwise")) == 1;
    m_canvas->eraserTool().setWidth(o.number(QStringLiteral("ws/tools/eraser/width")));
    // Kurzinfos
    if (!o.flag(QStringLiteral("ws/display/tooltips")) && !m_tooltipFilter) {
        m_tooltipFilter = new TooltipFilter(this);
        qApp->installEventFilter(m_tooltipFilter);
    } else if (o.flag(QStringLiteral("ws/display/tooltips")) && m_tooltipFilter) {
        qApp->removeEventFilter(m_tooltipFilter);
        delete m_tooltipFilter;
        m_tooltipFilter = nullptr;
    }
    // Automatische Sicherung
    if (!m_autosaveTimer) {
        m_autosaveTimer = new QTimer(this);
        connect(m_autosaveTimer, &QTimer::timeout, this, &MainWindow::autosave);
    }
    const int minutes = std::max(1, o.integer(QStringLiteral("ws/save/autosaveMinutes")));
    if (o.flag(QStringLiteral("ws/save/autosave"))) {
        if (!m_autosaveTimer->isActive() || m_autosaveTimer->interval() != minutes * 60000)
            m_autosaveTimer->start(minutes * 60000);
    } else {
        m_autosaveTimer->stop();
    }
    applyShortcuts();
    m_canvas->update();
    m_hRuler->update();
    m_vRuler->update();
    // Statusleiste: z. B. QR-Rechnung, deren Zahlungsempfänger jetzt in den Optionen steht
    updateStatus();
    // Startseite ohne Dokument: Optionen > OK blendete Werkzeugkasten und Eigenschaftsleiste wieder ein (Video 57)
    if (m_documentless) {
        hideForDocumentless();
        lockForDocumentless();
    }
}

void MainWindow::withPerspectiveQuestion(const std::function<void()>& fn, const QString& name)
{
    // Verschachtelt (Neu aus Vorlage öffnet die Vorlage): nur die äusserste Stelle fragt
    if (m_perspectiveQuestion) {
        fn();
        return;
    }
    m_perspectiveQuestion = true;
    const quint64 before = m_documentsShown;
    {
        const auto done = qScopeGuard([this] { m_perspectiveQuestion = false; });
        fn();
    }
    if (m_documentsShown != before)
        askPerspective(name);
}

void MainWindow::askPerspective(const QString& name)
{
    if (!perspective::askEnabled() || !Options::instance().flag(QStringLiteral("ws/general/askPerspective")))
        return;
    // Mehrere Dateien auf einmal (auf die Startseite gezogen): nur einmal fragen
    if (property("perspectiveAsked").toBool())
        return;
    PerspectiveDialog dialog(name.isEmpty() ? documentBaseName() : name, m_perspectives->current(), this);
    const bool chosen = dialog.exec() == QDialog::Accepted;
    if (dialog.dontAskAgain())
        Options::instance().set(QStringLiteral("ws/general/askPerspective"), false);
    // Eine eigene Perspektive derselben Stufe bleibt
    if (chosen && dialog.choice() != m_perspectives->current())
        m_perspectives->setCurrent(dialog.choice());
    setProperty("perspectiveAsked", true);
    QTimer::singleShot(0, this, [this] { setProperty("perspectiveAsked", QVariant()); });
}

void MainWindow::applyBarOptions()
{
    const Options& o = Options::instance();
    const bool simple = m_perspectives && m_perspectives->current() == Perspective::Simple;
    // In «Einfach» bleibt die Menüleiste (verkürzte Menüs, Umschalter oben rechts)
    menuBar()->setVisible(simple || o.flag(QStringLiteral("ws/custom/bar/menu")));
    // Standardleiste, Eigenschaftsleiste und Hilfsmittel nach den Optionen: in «Fortgeschritten» wie bisher; «Einfach»,
    // die Perspektiven für Umsteiger und eigene Perspektiven behalten ihre gespeicherte Lage
    if (m_perspectives && (m_perspectives->current() != Perspective::Advanced || !m_perspectives->customName().isEmpty()))
        return;
    if (m_standardBar)
        m_standardBar->setVisible(o.flag(QStringLiteral("ws/custom/bar/standard")));
    if (m_propertyBar)
        m_propertyBar->setVisible(o.flag(QStringLiteral("ws/custom/bar/property")));
    if (m_toolbox)
        m_toolbox->setVisible(o.flag(QStringLiteral("ws/custom/bar/toolbox")));
}

void MainWindow::autosave()
{
    for (int i = 0; i < m_editor.documentCount(); ++i)
        autosaveDocument(m_editor.documentAt(i), m_editor.documentFilePath(i));
}

void MainWindow::autosaveDocument(Document& document, const QString& filePath)
{
    if (!document.isModified())
        return;
    const Options& o = Options::instance();
    QString folder = o.integer(QStringLiteral("ws/save/folderMode")) == 1 ? o.text(QStringLiteral("ws/save/folder")) : QString();
    if (folder.isEmpty() || !QDir(folder).exists())
        folder = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    const QString name = filePath.isEmpty() ? tr("Unbenannt") : QFileInfo(filePath).completeBaseName();
    const QString path = QDir(folder).filePath(QStringLiteral("AutoBackup_of_%1.%2").arg(name, QLatin1String(io::FileSuffix)));
    QString error;
    busy::Scope busy(tr("Automatische Sicherung …"));
    if (io::save(document, path, &error))
        statusBar()->showMessage(tr("Automatische Sicherung: %1").arg(path), 3000);
}

void MainWindow::showGuideContextMenu(int index, const QPoint& globalPos)
{
    QMenu menu(this);
    QAction* local = menu.addAction(icon(QStringLiteral("page-current")), tr("Nur auf &dieser Seite"));
    local->setCheckable(true);
    local->setChecked(m_editor.isGuidePageSpecific(index));
    connect(local, &QAction::toggled, this, [this, index](bool on) { m_editor.setGuidePageSpecific(index, on); });
    menu.addSeparator();
    menu.addAction(icon(QStringLiteral("edit-delete")), tr("&Löschen"), this, [this] { deleteSelectionOrGuide(); });
    menu.exec(globalPos);
}

void MainWindow::showBaselineContextMenu(int index, const QPoint& globalPos)
{
    const BaselineGrid grid = BaselineGrid::fromOptions();
    QMenu menu(this);
    QAction* reset = menu.addAction(tr("Grundlinie &zurücksetzen"), this, [grid, index] {
        Options::instance().apply(grid.withLineAt(index, grid.regular(index)).toOptions(), tr("Grundlinie zurücksetzen"));
    });
    reset->setEnabled(grid.moved.contains(index));
    QAction* resetAll = menu.addAction(tr("&Alle Grundlinien zurücksetzen"), this, [grid] {
        BaselineGrid g = grid;
        g.moved.clear();
        Options::instance().apply(g.toOptions(), tr("Grundlinien zurücksetzen"));
    });
    resetAll->setEnabled(!grid.moved.isEmpty());
    menu.addSeparator();
    menu.addAction(tr("Grundlinienraster &einrichten …"), this, [this] {
        OptionsDialog dialog(m_editor, this, this);
        dialog.selectPage(tr("Dokument") + tr("/Gitter"));
        dialog.exec();
    });
    menu.exec(globalPos);
}

void MainWindow::deleteSelectionOrGuide()
{
    if (m_canvas->selectedGuide() >= 0) {
        m_editor.removeGuide(m_canvas->selectedGuide());
        m_canvas->setSelectedGuide(-1);
    } else if (m_editor.pageBackgroundSelected()) {
        m_editor.removePageBackground(tr("Hintergrund entfernen")); // gesperrt, aber gewählt («Einfach»)
    } else {
        m_editor.deleteSelection();
    }
}

bool MainWindow::maybeSave()
{
    if (!m_editor.document().isModified())
        return true;
    const auto answer =
        QMessageBox::warning(this, tr("TANGENTA"), tr("Das Dokument wurde geändert. Änderungen speichern?"),
                             QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (answer == QMessageBox::Save)
        return save();
    return answer == QMessageBox::Discard;
}

bool MainWindow::save()
{
    if (m_editor.filePath().isEmpty())
        return saveAs();
    if (RemoteDocument* remote = m_remote.value(m_editor.filePath())) {
        // Aus dem Wiki/SharePoint: in den Zwischenspeicher schreiben und mit dem Sperrschlüssel zurückladen
        if (remote->readOnly()) {
            QMessageBox::information(this, tr("Nur zum Lesen geöffnet"),
                                     tr("«%1» wird gerade von jemand anderem bearbeitet und ist nur zum Lesen geöffnet. "
                                        "Speichern Sie Ihre Änderungen mit «Speichern unter» als eigene Datei.")
                                         .arg(remote->fileName()));
            return saveAs();
        }
        QString error;
        bool saved = false;
        {
            busy::Scope busy(tr("Wird zurückgespeichert nach %1 …").arg(remote->url().host()));
            saved = io::save(m_editor.document(), m_editor.filePath(), &error, explorerThumbnail()) && remote->upload(&error);
        }
        if (!saved) {
            QMessageBox::critical(this, tr("Zurückspeichern fehlgeschlagen"),
                                  tr("«%1» konnte nicht nach %2 zurückgespeichert werden.\n\n%3\n\nIhre Änderungen sind noch da: "
                                     "erneut speichern oder mit «Speichern unter» als eigene Datei sichern.")
                                      .arg(remote->fileName(), remote->url().host(), error));
            return false;
        }
        m_editor.document().setClean();
        updateTitle();
        statusBar()->showMessage(tr("Zurückgespeichert: %1").arg(remote->url().toDisplayString()), 5000);
        return true;
    }
    // Sicherungskopie beim Speichern: "Backup_of_<Name>" neben der Datei
    const QFileInfo info(m_editor.filePath());
    if (Options::instance().flag(QStringLiteral("ws/save/backupOnSave")) && info.exists()) {
        const QString backup = info.absoluteDir().filePath(QStringLiteral("Backup_of_") + info.fileName());
        QFile::remove(backup);
        QFile::copy(info.absoluteFilePath(), backup);
    }
    QString error;
    bool saved = false;
    {
        busy::Scope busy(tr("Datei wird gespeichert …"));
        // Vorschaubild für den Explorer und den Vorlagen-Dialog (erste Seite, 512 px)
        saved = io::save(m_editor.document(), m_editor.filePath(), &error, explorerThumbnail());
    }
    if (!saved) {
        QMessageBox::critical(this, tr("Speichern fehlgeschlagen"), error);
        return false;
    }
    m_editor.document().setClean();
    updateTitle();
    rememberLastFile(m_editor.filePath());
    statusBar()->showMessage(tr("Gespeichert: %1").arg(m_editor.filePath()), 3000);
    return true;
}

bool MainWindow::saveAs()
{
    QSettings settings;
    // Vorschlag: der bisherige Name (auch der eines geöffneten PDFs) als TANGENTA-Dokument
    QString folder = settings.value(QStringLiteral("files/lastDir")).toString();
    // Neues Dokument im offenen Projekt: in dessen Dokumentordner
    if (m_project && m_editor.filePath().isEmpty())
        folder = m_project->documentsPath();
    const QString suggestion = QDir(folder).filePath(documentBaseName() + QLatin1Char('.') + QLatin1String(io::FileSuffix));
    QString path = QFileDialog::getSaveFileName(this, tr("Speichern unter"), suggestion, fileFilter());
    if (path.isEmpty())
        return false;
    if (QFileInfo(path).suffix().isEmpty())
        path += QLatin1Char('.') + QLatin1String(io::FileSuffix);
    settings.setValue(QStringLiteral("files/lastDir"), QFileInfo(path).absolutePath());
    const QString previous = m_editor.filePath();
    m_editor.setFilePath(path);
    const bool saved = save();
    if (saved && previous != path && m_remote.contains(previous))
        releaseRemote(previous);
    return saved;
}

void MainWindow::newDocument(bool ask)
{
    Options& o = Options::instance();
    if (!ask && !o.flag(QStringLiteral("ws/general/newDocDialog"))) {
        createDocument(Page::A4, 1);
        return;
    }
    // "Neues Dokument erstellen"
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("newDocumentDialog"));
    dialog.setWindowTitle(tr("Neues Dokument erstellen"));
    dialog.setMinimumWidth(460); // sonst kürzte der Fenstermanager den Titel (Video 57)
    auto* form = new QFormLayout(&dialog);
    struct Format {
        QString name;
        QSizeF size;
    };
    const QList<Format> formats{{QStringLiteral("A3"), {297, 420}}, {QStringLiteral("A4"), {210, 297}},
                                {QStringLiteral("A5"), {148, 210}}, {QStringLiteral("A6"), {105, 148}},
                                {tr("Letter"), {215.9, 279.4}}, {tr("Legal"), {215.9, 355.6}}, {tr("Eigene"), {}}};
    auto* format = new QComboBox(&dialog);
    for (const Format& f : formats)
        format->addItem(f.name);
    format->setCurrentIndex(1);
    auto spin = [&dialog](double v) {
        auto* s = new ExpressionSpinBox(&dialog);
        s->setRange(1, 5000);
        s->setDecimals(1);
        s->setSuffix(QStringLiteral(" mm"));
        s->setValue(v);
        return s;
    };
    auto* width = spin(210);
    auto* height = spin(297);
    auto* landscape = new QCheckBox(tr("Querformat"), &dialog);
    auto* pages = new QSpinBox(&dialog);
    pages->setRange(1, 999);
    auto* pageView = new QComboBox(&dialog);
    pageView->setObjectName(QStringLiteral("pageView"));
    pageView->addItems({tr("Einzelseitenansicht"), tr("Mehrseitenansicht"), tr("Buchansicht (Buch, Broschüre)")});
    pageView->setItemData(2, tr("Doppelseiten wie ein Büchlein auf dem Tisch: Titelseite rechts, umblättern mit dem Eselsohr. "
                                "Für geheftete Broschüren eine durch 4 teilbare Seitenzahl wählen."),
                          Qt::ToolTipRole);
    auto* again = new QCheckBox(tr("Dieses Dialogfeld immer anzeigen"), &dialog);
    again->setChecked(true);
    connect(format, &QComboBox::currentIndexChanged, &dialog, [=](int i) {
        const QSizeF s = formats.value(i).size;
        if (s.isEmpty())
            return;
        const bool quer = landscape->isChecked();
        width->setValue(quer ? s.height() : s.width());
        height->setValue(quer ? s.width() : s.height());
    });
    connect(landscape, &QCheckBox::toggled, &dialog, [=](bool quer) {
        const double w = width->value(), h = height->value();
        if ((quer && w < h) || (!quer && w > h)) {
            width->setValue(h);
            height->setValue(w);
        }
    });
    // Eigene Grösse von Hand getippt: Querformat heisst, die Breite ist die längere Seite; der Haken folgt den Massen
    auto followSize = [=] {
        const double w = width->value(), h = height->value();
        if (w != h && landscape->isChecked() != (w > h)) {
            const QSignalBlocker block(landscape);
            landscape->setChecked(w > h);
        }
    };
    connect(width, &QDoubleSpinBox::valueChanged, &dialog, followSize);
    connect(height, &QDoubleSpinBox::valueChanged, &dialog, followSize);
    form->addRow(tr("Seitenformat:"), format);
    form->addRow(tr("Breite:"), width);
    form->addRow(tr("Höhe:"), height);
    form->addRow(QString(), landscape);
    form->addRow(tr("Seitenanzahl:"), pages);
    form->addRow(tr("Seitenansicht:"), pageView);
    form->addRow(QString(), again);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    if (!again->isChecked())
        o.set(QStringLiteral("ws/general/newDocDialog"), false);
    createDocument(QSizeF(width->value(), height->value()), pages->value(), pageView->currentIndex() == 1, pageView->currentIndex() == 2);
}

void MainWindow::straightenImage(int tenths)
{
    if (const ImageObject* image = m_editor.selectedImage()) {
        EffectDialog dialog(tr("Bild geraderichten"), image->image(),
                            {SliderSpec{tr("Drehwinkel (0,1°):"), -450, 450, 0}, SliderSpec{tr("Zuschneiden (1/0):"), 0, 1, 1}},
                            [](const QImage& i, const QList<int>& v) { return filters::straighten(i, v[0] / 10.0, v[1] == 1); }, this);
        dialog.setProperty("helpTopic", QStringLiteral("dlg-straighten"));
        if (tenths != 0)
            dialog.setValues({tenths, 1});
        runImageDialog(tr("Bild geraderichten"), dialog);
    }
}

SimpleImageTools* MainWindow::simpleImageTools()
{
    if (!m_simpleImageTools)
        m_simpleImageTools = new SimpleImageTools(*this);
    return m_simpleImageTools;
}

void MainWindow::expandImageWithAi()
{
    // Bild mit KI erweitern (ROKA 30.11.): bis an den Rahmen, den Seitenrand mit Anschnitt oder ein Seitenverhältnis
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    const double bleed = Options::instance().number(QStringLiteral("doc/page/bleed"));
    const AiExpandDialog::Context context = AiExpandDialog::contextFor(*image, m_editor.currentPage().size(), bleed > 0 ? bleed : 2.0);
    if (context.image.isNull())
        return;
    AiExpandDialog dialog(context, this);
    connect(&dialog, &AiExpandDialog::accountSetupRequested, this, [this, &dialog] {
        OptionsDialog options(m_editor, this, &dialog);
        options.selectPage(tr("Global/KI"));
        options.exec();
        dialog.reloadAccounts();
        m_aiPanel->reloadAccounts();
    });
    if (dialog.exec() != QDialog::Accepted || dialog.resultImage().isNull())
        return;
    m_editor.expandImage(id, dialog.resultImage(), dialog.resultMargins(), tr("Bild mit KI erweitern"));
}

void MainWindow::upscaleImagesWithAi()
{
    if (!m_editor.selectedImage())
        return;
    UpscaleDialog dialog(m_editor, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    const QList<UpscaleJob> jobs = dialog.jobs();
    if (jobs.isEmpty())
        return;
    const QString label = tr("Auflösung mit KI erhöhen");
    bool cancelled = false;
    QString error;
    QHash<NodeId, QString> keys;
    {
        busy::Scope busy(tr("Auflösung wird mit KI erhöht …"));
        keys = runUpscaleJobs(this, jobs, dialog.quality(), &cancelled, &error);
    }
    if (cancelled) {
        statusBar()->showMessage(tr("Abgebrochen; die Bilder bleiben, wie sie waren."), 8000);
        return;
    }
    if (!error.isEmpty()) {
        QMessageBox::warning(this, label, tr("Das Hochrechnen ging nicht: %1").arg(error));
        return;
    }
    // alle Bilder in einem Rückgängig-Schritt; Grösse auf der Seite, Rahmen und Effekte bleiben
    const int changed = m_editor.setImageKeys(keys, label);
    statusBar()->showMessage(tr("%n Bild(er) mit KI hochgerechnet.", nullptr, changed), 8000);
}

void MainWindow::createDocument(const QSizeF& pageSize, int pages, bool multiPageView, bool bookView, const QJsonObject& docOptions)
{
    if (multiPageView || bookView || !docOptions.isEmpty()) {
        // Mehrseiten- bzw. Buchansicht gehört zum Dokument: gleich auf die Masterseite, ohne Rückgängig-Schritt
        auto root = std::make_unique<DocumentRoot>();
        auto master = createPage(pageSize, QCoreApplication::translate("vek::Document", "Master-Ebene 1"), true);
        QJsonObject options = bookView        ? QJsonObject{{QStringLiteral("doc/layout/book"), true}, {QStringLiteral("doc/layout/spreads"), true}}
                              : multiPageView ? QJsonObject{{QStringLiteral("doc/layout/multiPage"), true}}
                                              : QJsonObject{};
        for (auto it = docOptions.begin(); it != docOptions.end(); ++it)
            options.insert(it.key(), it.value());
        master->setOptions(options);
        attachDetachedChild(*root, std::move(master));
        for (int i = 0; i < std::max(1, pages); ++i)
            attachDetachedChild(*root, createPage(pageSize, QCoreApplication::translate("vek::Document", "Ebene 1")));
        showDocument(Document::fromTree(std::move(root)), QString());
    } else {
        showDocument(std::make_unique<Document>(pageSize), QString());
        for (int i = 1; i < pages; ++i)
            m_editor.insertPage(i);
    }
    m_editor.setCurrentPageIndex(0);
    applyProjectCi(); // im offenen Projekt: Projekt-CI
    m_editor.document().setClean();
    updateTitle();
}

void MainWindow::showPageContextMenu(int index, const QPoint& globalPos)
{
    if (index < 0 || index >= m_editor.document().pageCount())
        return;
    QMenu menu(this);
    menu.setObjectName(QStringLiteral("pageContextMenu"));
    pagecommands::fillMenu(menu, this, m_editor, index);
    menu.exec(globalPos);
}

void MainWindow::applyStartup()
{
    QSettings settings;
    switch (Options::instance().integer(QStringLiteral("ws/general/startup"))) {
    case 3: // Neues Dokument aus Vorlage
        newFromTemplate();
        break;
    case 4:
        open();
        break;
    case 5: {
        const QString last = settings.value(QStringLiteral("files/lastFile")).toString();
        if (!last.isEmpty() && QFileInfo::exists(last))
            openFile(last);
        break;
    }
    case 2:
        if (Options::instance().flag(QStringLiteral("ws/general/newDocDialog")))
            newDocument();
        break;
    default: // «Begrüssungsbildschirm» und «Nichts»: Startbereich ohne Dokument (prepareStartup)
        setDocumentless(true);
        break;
    }
}

QString MainWindow::prepareStartup(const QString& fileFromCommandLine)
{
    QString file = fileFromCommandLine;
    const int startup = Options::instance().integer(QStringLiteral("ws/general/startup"));
    if (file.isEmpty() && startup == 5) {
        const QString last = QSettings().value(QStringLiteral("files/lastFile")).toString();
        if (!last.isEmpty() && QFileInfo::exists(last))
            file = last;
    }
    if (!file.isEmpty()) {
        // Nie eine leere Seite zeigen, solange die Datei lädt (ROKA 30.11.: man denkt sonst, die Datei sei kaputt)
        setDocumentless(true);
        m_startPanel->showLoading(tr("Datei wird geöffnet …"), QFileInfo(file).absoluteFilePath());
    } else if (startup == 0 || startup == 1) {
        setDocumentless(true);
    }
    return file;
}

void MainWindow::setDocumentless(bool on)
{
    if (m_startOverlay)
        showStartPage(false); // Startseite über den Dokumenten («Einfach»): erst zurück zum Dokument
    if (on == m_documentless)
        return;
    m_documentless = on;
    if (on) {
        m_startPanel->hideLoading();
        m_startPanel->setRecentFiles(recentFiles());
        m_workspace->setCurrentWidget(m_startPanel);
        // Startseite wie in anderen Programmen: ohne Werkzeuge, Eigenschaftsleiste, Farbpalette und Andockfenster
        // (grau und mit den Werten eines unsichtbaren Dokuments wirkten sie wie ein Fehler); Lage merken
        m_stateBeforeDocumentless = saveState(4);
        hideForDocumentless();
        lockForDocumentless();
        m_startPanel->setFocus();
    } else {
        m_startPanel->hideLoading();
        m_workspace->setCurrentWidget(m_mdi);
        if (!m_stateBeforeDocumentless.isEmpty())
            restoreState(m_stateBeforeDocumentless, 4);
        m_stateBeforeDocumentless.clear();
        if (m_perspectives)
            m_perspectives->refreshWidgets(); // Bedienelemente nur einer Perspektive
        if (m_simplePageStrip)
            m_simplePageStrip->applyPlacement(); // die gewählte Lage des Seitenstreifens gilt
        for (const QPointer<QAction>& a : std::as_const(m_lockedActions))
            if (a)
                a->setEnabled(true);
        for (const QPointer<QWidget>& w : std::as_const(m_lockedWidgets))
            if (w)
                w->setEnabled(true);
        m_lockedActions.clear();
        m_lockedWidgets.clear();
        updateActions();
        updateLabelMode(); // das gemerkte Andockfenster passt zum jetzigen Dokument, nicht zum früheren
        if (m_canvas)
            m_canvas->setFocus();
    }
    updateTitle();
    updateStatus();
    updateZoomCombo();
}

void MainWindow::hideForDocumentless()
{
    for (QDockWidget* dock : findChildren<QDockWidget*>())
        if (dock->parentWidget() == this)
            dock->hide();
    for (QToolBar* bar : findChildren<QToolBar*>())
        if (bar->parentWidget() == this && bar != m_standardBar)
            bar->hide();
}

void MainWindow::lockForDocumentless()
{
    auto lockAction = [this](QAction* a) {
        if (a && a->isEnabled()) {
            a->setEnabled(false);
            m_lockedActions << a;
        }
    };
    // Menüs: frei bleibt, was als «withoutDocument» markiert ist (samt Untermenü); ein Menü ohne Freies wird grau
    std::function<bool(QMenu*)> walk = [&](QMenu* menu) {
        bool anyFree = false;
        for (QAction* a : menu->actions()) {
            if (a->isSeparator())
                continue;
            if (a->property("withoutDocument").toBool()) {
                anyFree = true;
                continue;
            }
            if (QMenu* sub = a->menu(); sub && walk(sub)) {
                anyFree = true;
                continue;
            }
            lockAction(a);
        }
        return anyFree;
    };
    // Die gezeigten Menüs und alle Befehle (in «Einfach» sind die Menüs von «Fortgeschritten» nicht in der Leiste)
    QList<QAction*> tops = menuBar()->actions();
    for (QAction* a : perspective::commandMenus(this))
        if (!tops.contains(a))
            tops << a;
    for (QAction* top : std::as_const(tops))
        if (QMenu* menu = top->menu(); menu && !top->property("withoutDocument").toBool() && !walk(menu))
            lockAction(top);
    // Kürzel direkt am Fenster (Fensterbefehle, Werkzeuge)
    for (QAction* a : actions())
        if (!a->property("withoutDocument").toBool())
            lockAction(a);
    if (m_toolCommands)
        walk(m_toolCommands);
    auto lockWidget = [this](QWidget* w) {
        if (w && w->isEnabled()) {
            w->setEnabled(false);
            m_lockedWidgets << w;
        }
    };
    // Leisten und Andockfenster; in der Standardleiste bleiben Neu und Öffnen bedienbar
    for (QToolBar* bar : findChildren<QToolBar*>()) {
        if (bar == m_standardBar) {
            for (QAction* a : bar->actions())
                if (QWidget* w = bar->widgetForAction(a); w && !qobject_cast<QToolButton*>(w))
                    lockWidget(w);
            continue;
        }
        lockWidget(bar);
    }
    for (QDockWidget* dock : findChildren<QDockWidget*>())
        lockWidget(dock->widget());
}

// --- Mehrsprachige Dokumente (ROKA 30.11.) ------------------------------------------------------------------------

void MainWindow::syncLanguageUi()
{
    if (!m_languageBar)
        return;
    syncSpellLanguage();
    const Document& doc = m_editor.document();
    const bool multi = doc.isMultilingual();
    m_languageBar->setVisible(multi);
    if (multi)
        m_languageBar->sync(doc, m_editor.currentPageIndex());
    if (m_translateIndex >= 0)
        m_languageBar->setWorking(m_translateTotal > 1 ? tr("Übersetze Seite %1 (%2 von %3) …")
                                                             .arg(m_translateIndex + 1)
                                                             .arg(m_translateTotal - m_translateQueue.size())
                                                             .arg(m_translateTotal)
                                                       : tr("Übersetze Seite %1 …").arg(m_translateIndex + 1));
    if (m_languageButton) {
        m_languageButton->setVisible(multi);
        if (multi)
            m_languageButton->sync(doc, m_editor.currentPageIndex(), !m_canvas->compareLanguage().isEmpty());
    }
    // Vergleich nur mit einer anderen, vorhandenen Sprache
    if (!m_canvas->compareLanguage().isEmpty()
        && (!multi || !doc.languages().contains(m_canvas->compareLanguage()) || m_canvas->compareLanguage() == doc.activeLanguage()))
        setCompareLanguage(QString());
}

void MainWindow::syncSpellLanguage()
{
    const Document& doc = m_editor.document();
    QString wanted = m_spellOptionLanguage;
    if (doc.isMultilingual()) {
        // «de-CH» -> de_CH; sonst ein Wörterbuch derselben Sprache (die Wahl aus den Optionen zuerst)
        const QString code = doc.activeLanguage();
        const QString exact = QString(code).replace(QLatin1Char('-'), QLatin1Char('_'));
        const QString prefix = doclang::primary(code) + QLatin1Char('_');
        const QStringList available = SpellChecker::instance().availableLanguages();
        if (available.contains(exact))
            wanted = exact;
        else if (m_spellOptionLanguage.startsWith(prefix))
            wanted = m_spellOptionLanguage;
        else
            for (const QString& a : available)
                if (a.startsWith(prefix) || a == doclang::primary(code)) {
                    wanted = a;
                    break;
                }
    }
    if (!wanted.isEmpty() && SpellChecker::instance().language() != wanted)
        SpellChecker::instance().setLanguage(wanted);
}

void MainWindow::fillLanguageMenu(QMenu* menu)
{
    menu->clear();
    const Document& doc = m_editor.document();
    const bool multi = doc.isMultilingual();
    if (multi) {
        auto* group = new QActionGroup(menu);
        for (const QString& code : doc.languages()) {
            QAction* a = menu->addAction(QStringLiteral("%1\t%2").arg(doclang::displayName(code), doclang::shortName(code)),
                                         this, [this, code] { m_editor.setLanguage(code); });
            a->setCheckable(true);
            a->setChecked(code == doc.activeLanguage());
            a->setProperty("dynamicEntry", true);
            group->addAction(a);
        }
        menu->addSeparator();
    }
    menu->addAction(icon(QStringLiteral("view-language")), tr("&Neue Sprache …"), this, [this] { addLanguage(); });
    const bool translatable = multi && doc.activeLanguage() != doc.originalLanguage() && m_translateIndex < 0;
    menu->addAction(icon(QStringLiteral("ai-assistant")), tr("Seite &übersetzen"), this, [this] { startTranslation({m_editor.currentPageIndex()}); })
        ->setEnabled(translatable);
    menu->addAction(icon(QStringLiteral("pages-all")), tr("&Alle Seiten übersetzen"), this, [this] {
        QList<int> pages;
        for (int i = 0; i < m_editor.document().pageCount(); ++i)
            if (m_editor.document().variantState(i, m_editor.language()) != Document::VariantState::Translated)
                pages << i;
        startTranslation(pages);
    })->setEnabled(translatable);
    QAction* compare = menu->addAction(icon(QStringLiteral("pages-multi")), tr("Sprachen &nebeneinander"), this, [this](bool on) {
        const Document& d = m_editor.document();
        setCompareLanguage(on ? (d.activeLanguage() == d.originalLanguage() ? d.languages().value(1) : d.originalLanguage()) : QString());
    });
    compare->setCheckable(true);
    compare->setChecked(!m_canvas->compareLanguage().isEmpty());
    compare->setEnabled(multi);
    menu->addSeparator();
    menu->addAction(icon(QStringLiteral("page-duplicate")), tr("Seite neu aus dem &Original kopieren"), this, [this] {
        if (QMessageBox::question(this, tr("Sprachen"),
                                  tr("Die Seite wird in «%1» durch eine Kopie des Originals ersetzt. Eigene Änderungen auf dieser "
                                     "Seite gehen dabei verloren (Rückgängig ist möglich). Fortfahren?")
                                      .arg(doclang::displayName(m_editor.language())))
            == QMessageBox::Yes)
            m_editor.refreshPageVariant(m_editor.currentPageIndex(), false);
    })->setEnabled(translatable);
    menu->addAction(icon(QStringLiteral("page-delete")), tr("Sprache &entfernen …"), this, [this] { removeLanguage(m_editor.language()); })
        ->setEnabled(translatable);
}

void MainWindow::addLanguage()
{
    const Document& doc = m_editor.document();
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("newLanguageDialog"));
    dialog.setWindowTitle(tr("Neue Sprache"));
    auto* form = new QFormLayout(&dialog);
    auto* intro = new QLabel(tr("Jede Seite wird als Kopie in der neuen Sprache angelegt. Texte, Bilder und Lage lassen sich danach "
                                "je Sprache frei ändern; neue Seiten gibt es automatisch in allen Sprachen."),
                             &dialog);
    intro->setWordWrap(true);
    intro->setMinimumWidth(420);
    form->addRow(intro);
    // Originalsprache nur beim ersten Mal; Vorgabe: Sprache der Oberfläche (Deutsch: Schweiz)
    auto* original = new QComboBox(&dialog);
    original->setObjectName(QStringLiteral("languageOriginal"));
    auto* added = new QComboBox(&dialog);
    added->setObjectName(QStringLiteral("languageNew"));
    const QStringList existing = doc.languages();
    for (const doclang::Choice& c : doclang::choices()) {
        original->addItem(c.name, c.code);
        if (!existing.contains(c.code))
            added->addItem(c.name, c.code);
    }
    const QString ui = activeLanguage();
    const QString guess = ui == QLatin1String("de") ? QStringLiteral("de-CH") : ui == QLatin1String("en") ? QStringLiteral("en-US") : ui;
    if (const int i = original->findData(guess); i >= 0)
        original->setCurrentIndex(i);
    else if (const int j = original->findData(ui + QStringLiteral("-") + ui.toUpper()); j >= 0)
        original->setCurrentIndex(j);
    if (existing.isEmpty()) {
        form->addRow(tr("Sprache des Dokuments:"), original);
    } else {
        // Originalsprache steht schon fest: Auswahl gar nicht zeigen (sonst lag sie ohne Formularzeile oben links, Video 56)
        original->hide();
        form->addRow(tr("Sprache des Dokuments:"), new QLabel(doclang::displayName(existing.first()), &dialog));
    }
    form->addRow(tr("Neue Sprache:"), added);
    // Vorgabe für die neue Sprache: die nächste übliche, die es im Dokument noch nicht gibt (auch nicht als andere
    // Variante derselben Sprache): Englisch, Französisch, Italienisch, Spanisch, Deutsch, Portugiesisch, Chinesisch
    auto pickDefault = [added, original, &existing] {
        QStringList taken;
        for (const QString& code : existing)
            taken << doclang::primary(code);
        if (existing.isEmpty())
            taken << doclang::primary(original->currentData().toString());
        for (const QString& wanted : {QStringLiteral("en-US"), QStringLiteral("fr-FR"), QStringLiteral("it-IT"), QStringLiteral("es-ES"),
                                      QStringLiteral("de-CH"), QStringLiteral("pt-PT"), QStringLiteral("zh-CN")}) {
            if (taken.contains(doclang::primary(wanted)))
                continue;
            if (const int i = added->findData(wanted); i >= 0) {
                added->setCurrentIndex(i);
                return;
            }
        }
    };
    pickDefault();
    connect(original, &QComboBox::currentIndexChanged, &dialog, pickDefault);
    auto* translate = new QCheckBox(tr("Gleich alle Seiten mit der KI übersetzen"), &dialog);
    translate->setObjectName(QStringLiteral("languageTranslateNow"));
    const bool aiReady = !ai::currentAccount().id.isEmpty();
    translate->setChecked(aiReady);
    translate->setEnabled(aiReady);
    if (!aiReady)
        translate->setToolTip(tr("Dafür unter Extras > Optionen > Global > KI einen Zugang einrichten."));
    form->addRow(translate);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Sprache anlegen"));
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    const QString code = added->currentData().toString();
    const QString from = existing.isEmpty() ? original->currentData().toString() : existing.first();
    if (code.isEmpty() || doclang::primary(code) == doclang::primary(from) && code == from)
        return;
    {
        busy::Scope busy(tr("Sprache wird angelegt: %1 …").arg(doclang::displayName(code)));
        if (!m_editor.addLanguage(code, from))
            return;
    }
    if (translate->isChecked()) {
        QList<int> pages;
        for (int i = 0; i < m_editor.document().pageCount(); ++i)
            pages << i;
        startTranslation(pages);
    }
}

void MainWindow::removeLanguage(const QString& code)
{
    const Document& doc = m_editor.document();
    if (code.isEmpty() || code == doc.originalLanguage() || !doc.languages().contains(code))
        return;
    if (QMessageBox::question(this, tr("Sprache entfernen"),
                              tr("«%1» mit allen Seiten dieser Sprache entfernen? (Rückgängig ist möglich.)").arg(doclang::displayName(code)))
        != QMessageBox::Yes)
        return;
    stopTranslation(QString());
    m_editor.removeLanguage(code);
}

void MainWindow::setCompareLanguage(const QString& code)
{
    const bool was = !m_canvas->compareLanguage().isEmpty();
    m_canvas->setCompareLanguage(code);
    if (m_languageBar)
        m_languageBar->setCompare(code);
    // Beim Einschalten beide Seiten einpassen, beim Ausschalten wieder die Seite
    if (!code.isEmpty())
        m_canvas->fitCompare();
    else if (was)
        m_canvas->fitPage();
}

void MainWindow::startTranslation(const QList<int>& pages)
{
    const Document& doc = m_editor.document();
    const QString code = doc.activeLanguage();
    if (pages.isEmpty() || !doc.isMultilingual() || code == doc.originalLanguage() || m_translateIndex >= 0)
        return;
    m_translateQueue = pages;
    m_translateLanguage = code;
    m_translateTotal = int(pages.size());
    if (!m_translator) {
        m_translator = new PageTranslator(this);
        connect(m_translator, &PageTranslator::finished, this, [this](const Editor::PageTranslation& result) {
            if (m_translateIndex >= 0 && m_editor.document().languages().contains(m_translateLanguage))
                m_editor.applyTranslation(m_translateIndex, m_translateLanguage, result, m_translateRefresh);
            if (m_translateMark) {
                m_editor.document().mergeUndo(*m_translateMark, tr("Geändertes übersetzen"));
                m_translateMark.reset();
            }
            translateNext();
        });
        connect(m_translator, &PageTranslator::failed, this, [this](const QString& message) {
            stopTranslation(message.isEmpty() ? tr("Die Übersetzung ist fehlgeschlagen.") : message);
        });
    }
    m_translateBusy = std::make_unique<busy::Scope>(tr("Seiten werden übersetzt …"), busy::Kind::Background);
    translateNext();
}

void MainWindow::translateNext()
{
    const Document& doc = m_editor.document();
    while (!m_translateQueue.isEmpty()) {
        const int index = m_translateQueue.takeFirst();
        if (index < 0 || index >= doc.originalPageCount())
            continue;
        const Document::VariantState state = doc.variantState(index, m_translateLanguage);
        if (state == Document::VariantState::Original)
            continue;
        // Veraltet und der Stand beim Übersetzen bekannt: nur Geändertes übernehmen und übersetzen (ROKA 01.12.),
        // eigene Korrekturen in den übrigen Texten bleiben
        const Page* variant = doc.variant(doc.originalPage(index).id(), m_translateLanguage);
        if (state == Document::VariantState::Outdated && !m_translateWhole && variant && !variant->sourceSnapshot().isEmpty()) {
            const std::size_t mark = m_editor.document().undoMark();
            const QList<NodeId> ids = m_editor.takeOverSourceChanges(index, m_translateLanguage);
            const Page* updated = m_editor.document().variant(doc.originalPage(index).id(), m_translateLanguage);
            if (ids.isEmpty() || !updated)
                continue; // nichts zu übersetzen: die Seite ist schon aktuell
            m_translateMark = mark;
            m_translateIndex = index;
            m_translateRefresh = false;
            syncLanguageUi();
            m_translator->translate(*updated, doc.originalLanguage(), m_translateLanguage, QSet<NodeId>(ids.cbegin(), ids.cend()));
            return;
        }
        m_translateIndex = index;
        m_translateRefresh = state == Document::VariantState::Outdated || state == Document::VariantState::Missing;
        syncLanguageUi();
        m_translator->translate(doc.originalPage(index), doc.originalLanguage(), m_translateLanguage);
        return;
    }
    stopTranslation(QString());
    statusBar()->showMessage(tr("Übersetzung fertig: %1").arg(doclang::displayName(m_translateLanguage)), 6000);
}

void MainWindow::stopTranslation(const QString& message)
{
    if (m_translator && m_translator->busy())
        m_translator->abort();
    m_translateQueue.clear();
    m_translateIndex = -1;
    m_translateWhole = false;
    m_translateMark.reset();
    m_translateBusy.reset();
    if (m_languageBar)
        m_languageBar->setWorking(QString());
    syncLanguageUi();
    if (!message.isEmpty())
        QMessageBox::warning(this, tr("Seite übersetzen"), message);
}

void MainWindow::refreshBusy()
{
    const bool background = !m_busyBlocking && m_busyBackground && m_busyBackgroundDue;
    if (m_busyBlocking || background) {
        m_busyLabel->setText(m_busyBlocking ? m_busyBlockingText : m_busyBackgroundText);
        if (!m_busyBlocking)
            m_busyBar->setProgress(0, 0);
        m_busyPanel->show();
    } else {
        m_busyPanel->hide();
    }
    // Ohne Dokument zeigt der Startbereich blockierende Arbeit gross an
    if (m_startPanel && m_documentless) {
        if (m_busyBlocking && !m_startPanel->isLoading())
            m_startPanel->showLoading(m_busyBlockingText);
        else if (!m_busyBlocking && m_startPanel->isLoading())
            m_startPanel->hideLoading();
    }
    // Sanduhr: blockierend die volle, im Hintergrund der Pfeil mit Sanduhr (das Fenster bleibt bedienbar)
    setBusyCursor(m_busyBlocking ? int(Qt::WaitCursor) : background ? int(Qt::BusyCursor) : -1);
}

void MainWindow::setBusyCursor(int shape)
{
    if (shape == m_busyCursor)
        return;
    if (m_busyCursor >= 0)
        QApplication::restoreOverrideCursor();
    if (shape >= 0)
        QApplication::setOverrideCursor(QCursor(Qt::CursorShape(shape)));
    m_busyCursor = shape;
}

void MainWindow::holdBusyUntilPainted(const QString& what)
{
    if (!m_canvas || !m_canvas->isVisible())
        return;
    // Hält einen Vorgang, bis die Zeichenfläche einmal gezeichnet hat; losgelassen wird erst nach dem Zeichnen
    struct Hold : QObject {
        std::unique_ptr<busy::Scope> scope;
        bool painted = false;
        void release()
        {
            QTimer::singleShot(0, this, [this] {
                scope.reset();
                deleteLater();
            });
        }
        bool eventFilter(QObject*, QEvent* event) override
        {
            if (event->type() == QEvent::Paint && !painted) {
                painted = true;
                if (scope)
                    release();
            }
            return false;
        }
    };
    auto* hold = new Hold;
    hold->setParent(m_canvas);
    m_canvas->installEventFilter(hold);
    m_canvas->update();
    hold->scope = std::make_unique<busy::Scope>(what);
    if (hold->painted)
        hold->release();
    // Sicherheit: verdecktes oder minimiertes Fenster zeichnet nicht
    QTimer::singleShot(15000, hold, [hold] {
        hold->scope.reset();
        hold->deleteLater();
    });
}

bool MainWindow::openRemote(const QString& link)
{
    const QUrl url = RemoteDocument::parseLink(link);
    if (!url.isValid()) {
        QMessageBox::warning(this, tr("Von Adresse öffnen"), tr("«%1» ist keine gültige Adresse (https://…).").arg(link));
        return false;
    }
    // Schon offen: nach vorne holen
    for (auto it = m_remote.cbegin(); it != m_remote.cend(); ++it)
        if (it.value()->url() == url)
            for (int i = 0; i < m_editor.documentCount(); ++i)
                if (m_editor.documentFilePath(i) == it.key()) {
                    m_mdi->setActiveSubWindow(m_windows[i]);
                    return true;
                }
    auto* remote = new RemoteDocument(url, this, this);
    if (m_documentless)
        m_startPanel->showLoading(tr("Wird geladen von %1 …").arg(url.host()), url.toDisplayString());
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Wird geladen von %1 …").arg(url.host()));
        ok = remote->open(&error, [this, remote](const QString& owner) {
            return QMessageBox::question(this, tr("Dokument gesperrt"),
                                         (owner.isEmpty() ? tr("«%1» wird gerade von jemand anderem bearbeitet.").arg(remote->fileName())
                                                          : tr("«%1» wird gerade bearbeitet von: %2").arg(remote->fileName(), owner))
                                             + QStringLiteral("\n\n") + tr("Nur zum Lesen öffnen?"))
                   == QMessageBox::Yes;
        });
    }
    if (!ok) {
        if (m_documentless)
            m_startPanel->hideLoading();
        if (!error.isEmpty())
            QMessageBox::critical(this, tr("Öffnen fehlgeschlagen"), tr("%1\n\n%2").arg(url.toDisplayString(), error));
        delete remote;
        return false;
    }
    // Eine alte Kopie desselben Dokuments ist evtl. noch offen: nicht verwechseln
    m_remote.insert(remote->localPath(), remote);
    if (!openFile(remote->localPath())) {
        m_remote.remove(remote->localPath());
        delete remote;
        return false;
    }
    updateTitle();
    statusBar()->showMessage(remote->readOnly() ? tr("Nur zum Lesen geöffnet: %1").arg(url.toDisplayString())
                                                : tr("Geöffnet und gesperrt: %1 – Speichern schreibt dorthin zurück").arg(url.toDisplayString()),
                             8000);
    return true;
}

void MainWindow::releaseRemote(const QString& localPath)
{
    RemoteDocument* remote = m_remote.take(localPath);
    if (!remote)
        return;
    remote->release();
    remote->deleteLater();
}

void MainWindow::openFromAddress()
{
    bool ok = false;
    const QString link = QInputDialog::getText(this, tr("Von Adresse öffnen"),
                                               tr("Adresse des Dokuments (ThurWiki, SharePoint oder anderer WebDAV-Speicher):"),
                                               QLineEdit::Normal, QString(), &ok)
                             .trimmed();
    if (ok && !link.isEmpty())
        openRemote(link);
}

QByteArray MainWindow::explorerThumbnail() const
{
    if (!m_canvas || m_editor.document().pageCount() == 0)
        return {};
    return templates::renderThumbnail(*m_canvas, 0, 512);
}

void MainWindow::registerThumbnailHandler()
{
#ifdef Q_OS_WIN
    // Explorer-Vorschau (.vek/.vte): Miniaturansicht und Vorschaufenster (Alt+P) aus der DLL neben dem Programm für den
    // eigenen Benutzer anmelden; das Setup meldet sie zusätzlich für den ganzen Rechner an. Nur das Programm selbst,
    // nicht Prüfprogramme.
    if (QFileInfo(QCoreApplication::applicationFilePath()).baseName().compare(QLatin1String("tangenta"), Qt::CaseInsensitive) != 0)
        return;
    const QString dll = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("tangenta-thumbs.dll"));
    if (!QFileInfo::exists(dll))
        return;
    // Kennungen wie in src/shell/ShellModule.cpp und tools/package-windows.ps1 (Vergleich: tst_tools::explorerHandlerIds)
    const QString thumbnailClsid = QStringLiteral("{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}");
    const QString previewClsid = QStringLiteral("{287008CC-0A45-4405-A75D-5C7042A253BD}");
    // Schlüssel unter ShellEx (IThumbnailProvider, IPreviewHandler); prevhost.exe (64 Bit) für das Vorschaufenster
    const QString thumbnailHandler = QStringLiteral("{e357fccd-a995-4576-b01f-234630154e96}");
    const QString previewHandler = QStringLiteral("{8895b1c6-b41f-4c1c-a562-0d564250836f}");
    const QString prevhostAppId = QStringLiteral("{6d2b5079-2f0b-48dd-ab7f-97cec514d30b}");
    const QString previewName = QStringLiteral("TANGENTA-Vorschaufenster");
    QSettings classes(QStringLiteral("HKEY_CURRENT_USER\\Software\\Classes"), QSettings::NativeFormat);
    QSettings previewHandlers(QStringLiteral("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\PreviewHandlers"),
                              QSettings::NativeFormat);
    const QString native = QDir::toNativeSeparators(dll);
    if (classes.value(QStringLiteral("CLSID/%1/InprocServer32/.").arg(thumbnailClsid)).toString() == native
        && classes.value(QStringLiteral(".vek/ShellEx/%1/.").arg(thumbnailHandler)).toString() == thumbnailClsid
        && classes.value(QStringLiteral("CLSID/%1/InprocServer32/.").arg(previewClsid)).toString() == native
        && classes.value(QStringLiteral(".vek/ShellEx/%1/.").arg(previewHandler)).toString() == previewClsid
        && previewHandlers.contains(previewClsid))
        return;
    auto server = [&](const QString& clsid, const QString& name) {
        classes.setValue(QStringLiteral("CLSID/%1/.").arg(clsid), name);
        classes.setValue(QStringLiteral("CLSID/%1/InprocServer32/.").arg(clsid), native);
        classes.setValue(QStringLiteral("CLSID/%1/InprocServer32/ThreadingModel").arg(clsid), QStringLiteral("Apartment"));
    };
    server(thumbnailClsid, QStringLiteral("TANGENTA-Vorschau"));
    server(previewClsid, previewName);
    classes.setValue(QStringLiteral("CLSID/%1/DisplayName").arg(previewClsid), previewName);
    classes.setValue(QStringLiteral("CLSID/%1/AppID").arg(previewClsid), prevhostAppId);
    for (const QString& ext : {QStringLiteral(".vek"), QStringLiteral(".vte")}) {
        classes.setValue(QStringLiteral("%1/ShellEx/%2/.").arg(ext, thumbnailHandler), thumbnailClsid);
        classes.setValue(QStringLiteral("%1/ShellEx/%2/.").arg(ext, previewHandler), previewClsid);
    }
    classes.sync();
    previewHandlers.setValue(previewClsid, previewName);
    previewHandlers.sync();
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
#endif
}

void MainWindow::registerUrlProtocol()
{
#ifdef Q_OS_WIN
    // Nur das Programm selbst, nicht Prüfprogramme
    if (QFileInfo(QCoreApplication::applicationFilePath()).baseName().compare(QLatin1String("tangenta"), Qt::CaseInsensitive) != 0)
        return;
    QSettings classes(QStringLiteral("HKEY_CURRENT_USER\\Software\\Classes"), QSettings::NativeFormat);
    const QString exe = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
    const QString command = QStringLiteral("\"%1\" \"%2\"").arg(exe, QStringLiteral("%1"));
    if (classes.value(QStringLiteral("tangenta/shell/open/command/.")).toString() == command)
        return;
    classes.setValue(QStringLiteral("tangenta/."), QStringLiteral("URL:TANGENTA"));
    classes.setValue(QStringLiteral("tangenta/URL Protocol"), QString());
    classes.setValue(QStringLiteral("tangenta/DefaultIcon/."), exe + QStringLiteral(",0"));
    classes.setValue(QStringLiteral("tangenta/shell/open/command/."), command);
    classes.sync();
#endif
}

void MainWindow::registerFileTypes(const QStringList& suffixes)
{
#ifdef Q_OS_WIN
    QSettings classes(QStringLiteral("HKEY_CURRENT_USER\\Software\\Classes"), QSettings::NativeFormat);
    const QString exe = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
    const QString command = QStringLiteral("\"%1\" \"%2\"").arg(exe, QStringLiteral("%1"));
    for (const QString& progId : {QStringLiteral("Tangenta.Document"), QStringLiteral("Tangenta.Template"), QStringLiteral("Tangenta.Image")}) {
        classes.setValue(progId + QStringLiteral("/."), progId == QLatin1String("Tangenta.Document")   ? tr("TANGENTA-Zeichnung")
                                                        : progId == QLatin1String("Tangenta.Template") ? tr("TANGENTA-Vorlage")
                                                                                                       : tr("Bild (TANGENTA)"));
        classes.setValue(progId + QStringLiteral("/DefaultIcon/."), exe + QStringLiteral(",0"));
        classes.setValue(progId + QStringLiteral("/shell/open/command/."), command);
    }
    for (const QString& suffix : {QStringLiteral("vek"), QStringLiteral("svg"), QStringLiteral("nef"), QStringLiteral("png")}) {
        const QString ext = QStringLiteral(".") + suffix;
        const bool on = suffixes.contains(suffix);
        if (suffix == QLatin1String("vek")) {
            // Eigenes Format und Vorlagen: Standardprogramm
            for (const auto& [own, progId] : {std::pair{ext, QStringLiteral("Tangenta.Document")},
                                              std::pair{QStringLiteral(".vte"), QStringLiteral("Tangenta.Template")}}) {
                if (on)
                    classes.setValue(own + QStringLiteral("/."), progId);
                else if (classes.value(own + QStringLiteral("/.")).toString() == progId)
                    classes.remove(own + QStringLiteral("/."));
            }
        } else if (on) {
            classes.setValue(ext + QStringLiteral("/OpenWithProgids/Tangenta.Image"), QString());
        } else {
            classes.remove(ext + QStringLiteral("/OpenWithProgids/Tangenta.Image"));
        }
    }
    classes.sync();
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
#else
    Q_UNUSED(suffixes);
#endif
}

void MainWindow::rememberLastFile(const QString& path)
{
    if (path.isEmpty())
        return;
    if (const RemoteDocument* remote = m_remote.value(path)) {
        const QString link = remote->url().toString(QUrl::FullyEncoded);
        QSettings settings;
        QStringList list = settings.value(QStringLiteral("files/recent")).toStringList();
        list.removeAll(link);
        list.prepend(link);
        while (list.size() > 10)
            list.removeLast();
        settings.setValue(QStringLiteral("files/recent"), list);
        return;
    }
    const QString abs = QFileInfo(path).absoluteFilePath();
    QSettings settings;
    settings.setValue(QStringLiteral("files/lastFile"), abs);
    // Zuletzt geöffnete: neueste zuerst, jede Datei einmal, höchstens zehn
    QStringList list = settings.value(QStringLiteral("files/recent")).toStringList();
    list.removeIf([&abs](const QString& p) { return QFileInfo(p) == QFileInfo(abs); });
    list.prepend(abs);
    while (list.size() > 10)
        list.removeLast();
    settings.setValue(QStringLiteral("files/recent"), list);
}

QStringList MainWindow::recentFiles()
{
    return QSettings().value(QStringLiteral("files/recent")).toStringList();
}

void MainWindow::forgetRecentFile(const QString& path)
{
    QSettings settings;
    QStringList list = settings.value(QStringLiteral("files/recent")).toStringList();
    list.removeAll(path);
    settings.setValue(QStringLiteral("files/recent"), list);
}

void MainWindow::open()
{
    QSettings settings;
    const QString path = QFileDialog::getOpenFileName(this, tr("Öffnen"),
                                                      settings.value(QStringLiteral("files/lastDir")).toString(),
                                                      openFilter());
    if (path.isEmpty())
        return;
    settings.setValue(QStringLiteral("files/lastDir"), QFileInfo(path).absolutePath());
    openFile(path);
}

QString MainWindow::openFilter()
{
    auto patterns = [](const QStringList& suffixes) {
        QStringList out;
        for (const QString& s : suffixes)
            out << QStringLiteral("*.") + s;
        return out.join(QLatin1Char(' '));
    };
    QStringList images;
    for (const QString& suffix : imagepool::importSuffixes())
        if (!vectorImportSuffixes().contains(suffix) && suffix != QLatin1String(io::FileSuffix))
            images << suffix;
    const QStringList all = QStringList{QLatin1String(io::FileSuffix), QLatin1String(io::TemplateSuffix)} + vectorImportSuffixes() + images;
    return QStringList{tr("Alle unterstützten Dateien (%1)").arg(patterns(all)), fileFilter(), templateFilter(),
                       tr("Zeichnungen aus anderen Programmen (%1)")
                           .arg(patterns({QStringLiteral("cdr"), QStringLiteral("cmx")})),
                       tr("PDF und Illustrator (%1)").arg(patterns({QStringLiteral("pdf"), QStringLiteral("ai")})),
                       tr("SVG, auch aus Inkscape (%1)").arg(patterns({QStringLiteral("svg")})),
                       tr("PostScript und DXF (%1)")
                           .arg(patterns({QStringLiteral("eps"), QStringLiteral("ps"), QStringLiteral("dxf")})),
                       tr("Bilder (%1)").arg(patterns(images)), tr("Alle Dateien (*)")}
        .join(QStringLiteral(";;"));
}

QStringList MainWindow::vectorImportSuffixes()
{
    return {QStringLiteral("svg"), QStringLiteral("pdf"), QStringLiteral("ai"), QStringLiteral("eps"), QStringLiteral("ps"), QStringLiteral("dxf"),
            QStringLiteral("cdr"), QStringLiteral("cmx")};
}

std::optional<std::pair<int, int>> MainWindow::askImportPages(const QString& path, int count)
{
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("importPagesDialog"));
    dialog.setWindowTitle(tr("Seiten importieren"));
    auto* v = new QVBoxLayout(&dialog);
    v->addWidget(new QLabel(tr("%1 hat %2 Seiten. Welche sollen importiert werden?").arg(QFileInfo(path).fileName()).arg(count), &dialog));
    auto* all = new QRadioButton(tr("Alle Seiten"), &dialog);
    all->setObjectName(QStringLiteral("allPages"));
    auto* one = new QRadioButton(tr("Nur Seite:"), &dialog);
    one->setObjectName(QStringLiteral("onePage"));
    auto* range = new QRadioButton(tr("Seiten von:"), &dialog);
    range->setObjectName(QStringLiteral("pageRange"));
    auto spin = [&](int value, const QString& name) {
        auto* s = new QSpinBox(&dialog);
        s->setRange(1, count);
        s->setValue(value);
        s->setObjectName(name);
        return s;
    };
    QSpinBox* page = spin(1, QStringLiteral("page"));
    QSpinBox* from = spin(1, QStringLiteral("from"));
    QSpinBox* to = spin(count, QStringLiteral("to"));
    one->setChecked(true);
    auto* grid = new QGridLayout;
    grid->addWidget(all, 0, 0, 1, 4);
    grid->addWidget(one, 1, 0);
    grid->addWidget(page, 1, 1);
    grid->addWidget(range, 2, 0);
    grid->addWidget(from, 2, 1);
    grid->addWidget(new QLabel(tr("bis"), &dialog), 2, 2);
    grid->addWidget(to, 2, 3);
    v->addLayout(grid);
    auto* note = new QLabel(tr("Eine Seite kommt auf die aktuelle Seite. Mehrere werden als neue Seiten nach der aktuellen "
                               "eingefügt; die folgenden Seiten rücken nach hinten, bestehende bleiben unverändert."),
                            &dialog);
    note->setWordWrap(true);
    v->addWidget(note);
    connect(page, &QSpinBox::valueChanged, one, [one] { one->setChecked(true); });
    connect(from, &QSpinBox::valueChanged, range, [range, from, to] {
        range->setChecked(true);
        to->setValue(std::max(to->value(), from->value()));
    });
    connect(to, &QSpinBox::valueChanged, range, [range, from, to] {
        range->setChecked(true);
        from->setValue(std::min(to->value(), from->value()));
    });
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    v->addWidget(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return std::nullopt;
    if (all->isChecked())
        return std::pair<int, int>(1, count);
    if (one->isChecked())
        return std::pair<int, int>(page->value(), page->value());
    return std::pair<int, int>(std::min(from->value(), to->value()), std::max(from->value(), to->value()));
}

bool MainWindow::importVectorFile(const QString& path, bool asNewDocument, std::optional<QPointF> at)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return false;
    const QString suffix = QFileInfo(path).suffix().toLower();
    QString error;
    std::vector<svg::Import> pages;
    QApplication::setOverrideCursor(Qt::WaitCursor);
    // Lesen dauert bei grossen PDFs Sekunden: Fortschritt unten rechts, solange noch das alte Dokument zu sehen ist
    std::optional<busy::Scope> reading;
    reading.emplace(tr("Datei wird geöffnet …"));
    QByteArray data = file.readAll();
    if (suffix == QLatin1String("svg")) {
        pages.push_back(svg::read(data, &error));
    } else if (suffix == QLatin1String("dxf")) {
        pages.push_back(dxf::read(data, &error, QFileInfo(path).absolutePath()));
    } else if (suffix == QLatin1String("cdr") || suffix == QLatin1String("cmx")) {
        pages = cdr::read(data, &error);
    } else {
        // PDF und PDF-kompatibles AI direkt; EPS, PostScript und altes AI über Ghostscript
        if (!data.left(1024).contains("%PDF"))
            data = pdf::postscriptToPdf(data, &error);
        if (!data.isEmpty())
            pages = pdf::read(data, &error);
    }
    reading.reset();
    QApplication::restoreOverrideCursor();
    if (pages.empty() || !pages.front().group || pages.front().group->childCount() == 0) {
        QMessageBox::warning(this, tr("Importieren"), tr("%1 liess sich nicht lesen.\n\n%2").arg(path, error));
        return false;
    }
    // Fehlende Schriften: ersetzen oder als Kurven (vor dem Einfügen, Texte liegen noch in den Gruppen)
    if (FontMatchDialog::needed(pages.front().fonts)) {
        FontMatchDialog dialog(pages.front().fonts, this);
        if (dialog.exec() != QDialog::Accepted)
            return false;
        dialog.apply();
    }
    if (asNewDocument) {
        // Jede Seite der Datei wird eine Seite des Dokuments
        const QSizeF size = pages.front().size.isValid() && pages.front().size.width() > 1 ? pages.front().size : Page::A4;
        createDocument(size, int(pages.size()));
        for (int i = 0; i < int(pages.size()); ++i) {
            m_editor.setCurrentPageIndex(i);
            if (pages[std::size_t(i)].group && pages[std::size_t(i)].group->childCount() > 0)
                m_editor.importObjects(std::move(pages[std::size_t(i)].group), tr("Importieren"));
            m_editor.clearSelection();
        }
        m_editor.setCurrentPageIndex(0);
        // Wie eine geöffnete Datei: ihr Name im Titel, nicht als geändert markiert, Seite eingepasst (Video 52:
        // «Unbenannt*», Seite klein oben links)
        if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            window->setProperty("sourceName", QFileInfo(path).fileName());
        m_editor.document().setClean();
        updateTitle();
        m_canvas->fitPage();
        QTimer::singleShot(0, m_canvas, [canvas = m_canvas] { canvas->fitPage(); });
    } else {
        // Wie ein Bild: eine Seite auf die aktuelle, mehrere als neue Seiten dahinter; nichts Bestehendes ändert sich
        std::pair<int, int> chosen(1, 1);
        if (pages.size() > 1) {
            const auto asked = askImportPages(path, int(pages.size()));
            if (!asked)
                return false;
            chosen = *asked;
        }
        std::vector<Editor::ImportedPage> list;
        for (int i = chosen.first; i <= chosen.second; ++i)
            list.push_back({std::move(pages[std::size_t(i - 1)].group), pages[std::size_t(i - 1)].size});
        if (m_editor.importPages(std::move(list), at, tr("Importieren")).isEmpty())
            return false;
    }
    return true;
}

void MainWindow::searchImages()
{
    ImageSearchDialog dialog(this);
    connect(&dialog, &ImageSearchDialog::optionsRequested, this, [this, &dialog] {
        OptionsDialog optionsDialog(m_editor, this, &dialog);
        optionsDialog.selectPage(tr("Global/Bildersuche"));
        optionsDialog.exec();
    });
    if (dialog.exec() != QDialog::Accepted)
        return;
    if (imagesearch::insert(m_editor, dialog.hit(), dialog.data()) == InvalidNodeId) {
        QMessageBox::warning(this, tr("Bildersuche"), tr("Das heruntergeladene Bild lässt sich nicht lesen."));
        return;
    }
    // Der Nachweis steht im Objektnamen (Objekt-Manager); die Bedingung hier noch einmal
    statusBar()->showMessage(imagesearch::attribution(dialog.hit()) + QStringLiteral(" – ") + dialog.hit().condition, 15000);
}

void MainWindow::importFiles(NodeId photoFrame)
{
    QSettings settings;
    QStringList images, vectors;
    for (const QString& suffix : imagepool::importSuffixes())
        if (!vectorImportSuffixes().contains(suffix))
            images << QStringLiteral("*.") + suffix;
    for (const QString& suffix : vectorImportSuffixes())
        vectors << QStringLiteral("*.") + suffix;
    const QString models = QStringLiteral("*.obj *.stl");
    QStringList sheets;
    for (const QString& suffix : sheet::suffixes())
        sheets << QStringLiteral("*.") + suffix;
    const QStringList paths = QFileDialog::getOpenFileNames(
        this, tr("Importieren"), settings.value(QStringLiteral("files/importDir")).toString(),
        tr("Alle unterstützten Formate (%1 %2 %3 %4);;Vektorgrafik (%2);;Bilder (%1);;3D-Modelle (%3);;Tabellen: CSV, Excel, Calc (%4)")
            .arg(images.join(QLatin1Char(' ')), vectors.join(QLatin1Char(' ')), models, sheets.join(QLatin1Char(' '))));
    if (paths.isEmpty())
        return;
    settings.setValue(QStringLiteral("files/importDir"), QFileInfo(paths.first()).absolutePath());
    // Ein einzelnes Pixelbild in den Fotorahmen, wie beim Klick auf «Bilder im Dokument»
    if (photoFrame != InvalidNodeId && paths.size() == 1 && importIntoPhotoFrame(paths.first(), photoFrame))
        return;
    importPaths(paths);
}

bool MainWindow::importIntoPhotoFrame(const QString& path, NodeId frame)
{
    if (!m_simpleSidebar || frame == InvalidNodeId)
        return false;
    const QFileInfo info(path);
    const QString suffix = info.suffix().toLower();
    if (!imagepool::importSuffixes().contains(suffix) || vectorImportSuffixes().contains(suffix))
        return false;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return false;
    const QByteArray data = file.readAll();
    return !data.isEmpty() && m_simpleSidebar->insertImage(data, info.completeBaseName(), std::nullopt, frame) == frame;
}

// Tabellendatei: als Kopie importieren oder verknüpfen (Änderungen der Datei erscheinen in TANGENTA)
void MainWindow::importSpreadsheet(const QString& path)
{
    bool linked = false;
    const QStringList sheets = sheet::sheetNames(path);
    QString chosen = sheets.value(0);
    sheet::Data data;
    std::optional<TableObject::Window> window;
    auto noData = [this, &path](const sheet::Data& d) {
        QMessageBox::warning(this, tr("Importieren"), d.error.isEmpty() ? tr("%1 enthält keine Daten.").arg(QFileInfo(path).fileName()) : d.error);
    };
    if (qEnvironmentVariableIsSet("VEK_SHEET_LINK")) { // Tests: ohne Rückfrage (1 = verknüpfen), Blatt aus VEK_SHEET_NAME
        linked = qEnvironmentVariable("VEK_SHEET_LINK") == QLatin1String("1");
        if (qEnvironmentVariableIsSet("VEK_SHEET_NAME"))
            chosen = qEnvironmentVariable("VEK_SHEET_NAME");
        data = sheet::read(path, chosen);
    } else {
        // Dialog: Tabellenblatt (bei mehreren), Kopie oder Verknüpfung, sichtbarer Ausschnitt in der Vorschau
        TableImportDialog ask(path, sheets, [this](const sheet::Data& d) { return m_editor.defaultTableWindow(d); }, this);
        if (ask.exec() != QDialog::Accepted)
            return;
        linked = ask.linked();
        chosen = ask.sheetName();
        data = ask.data();
        window = ask.window();
    }
    if (!data.error.isEmpty() || data.rows.isEmpty()) {
        noData(data);
        return;
    }
    const QString absolute = QFileInfo(path).absoluteFilePath();
    // Blatt nur merken, wenn die Datei mehrere hat (sonst bleibt «erstes Blatt», auch nach dem Umbenennen)
    if (m_editor.importTable(data, linked ? absolute : QString(), tr("Tabelle importieren"), sheets.size() > 1 ? chosen : QString(), window)
            != InvalidNodeId
        && linked)
        watchTableLinks();
}

void MainWindow::watchTableLinks()
{
    if (!m_linkWatcher) {
        m_linkWatcher = new QFileSystemWatcher(this);
        connect(m_linkWatcher, &QFileSystemWatcher::fileChanged, this, [this](const QString& path) {
            // Excel und Calc speichern über eine Zwischendatei: kurz warten, dann neu lesen und wieder beobachten
            QTimer::singleShot(500, this, [this, path] {
                refreshTableLink(path);
                if (QFileInfo::exists(path) && !m_linkWatcher->files().contains(path))
                    m_linkWatcher->addPath(path);
            });
        });
    }
    const QStringList links = m_editor.tableLinks();
    const QStringList watched = m_linkWatcher->files();
    for (const QString& path : watched)
        if (!links.contains(path))
            m_linkWatcher->removePath(path);
    for (const QString& path : links)
        if (QFileInfo::exists(path) && !watched.contains(path))
            m_linkWatcher->addPath(path);
}

void MainWindow::refreshTableLink(const QString& path)
{
    // je Tabellenblatt, das eine Tabelle im Dokument zeigt
    int changed = 0;
    for (const QString& sheetName : m_editor.linkedSheets(path)) {
        const sheet::Data data = sheet::read(path, sheetName);
        if (data.error.isEmpty() && !data.rows.isEmpty())
            changed += m_editor.refreshLinkedTables(path, data, sheetName);
    }
    if (changed > 0)
        statusBar()->showMessage(tr("Verknüpfte Tabelle aktualisiert: %1").arg(QFileInfo(path).fileName()), 6000);
}

void MainWindow::placePage()
{
    PlacePageDialog dialog(m_editor, this);
    if (dialog.exec() != QDialog::Accepted || dialog.pageId() == InvalidNodeId)
        return;
    QString error;
    if (m_editor.placePage(dialog.sourceFile(), dialog.pageId(), &error) == InvalidNodeId) {
        QMessageBox::warning(this, tr("Seite platzieren"), error);
        return;
    }
    watchPlacedPages();
}

void MainWindow::watchPlacedPages()
{
    if (!m_placedWatcher) {
        m_placedWatcher = new QFileSystemWatcher(this);
        connect(m_placedWatcher, &QFileSystemWatcher::fileChanged, this, [this](const QString& path) {
            // Speichern ersetzt die Datei (Hilfsdatei, dann umbenennen): kurz warten, neu laden, wieder beobachten
            QTimer::singleShot(400, this, [this, path] {
                if (m_editor.refreshPlacedPages())
                    statusBar()->showMessage(tr("Platzierte Seite aktualisiert: %1").arg(QFileInfo(path).fileName()), 6000);
                watchPlacedPages();
            });
        });
    }
    const QStringList files = m_editor.placedPageFiles();
    const QStringList watched = m_placedWatcher->files();
    for (const QString& path : watched)
        if (!files.contains(path))
            m_placedWatcher->removePath(path);
    for (const QString& path : files)
        if (QFileInfo::exists(path) && !watched.contains(path))
            m_placedWatcher->addPath(path);
}

void MainWindow::editPlacedPageSource(NodeId id)
{
    const auto* o = m_editor.document().findAs<PlacedPageObject>(id);
    if (!o)
        return;
    const placed::Source src = m_editor.placedSource(id);
    if (!o->isExternal()) {
        // Dieses Dokument: zur Quellseite
        const int index = src.page ? m_editor.document().pageIndex(src.page->id()) : -1;
        if (index < 0) {
            QMessageBox::warning(this, tr("Quelle bearbeiten"), tr("Die Quellseite gibt es in diesem Dokument nicht mehr."));
            return;
        }
        m_editor.setCurrentPageIndex(index);
        return;
    }
    // Andere Datei: in TANGENTA öffnen (oder ihr Fenster nach vorne holen) und zur Seite gehen
    QString path = src.doc && !src.fromSnapshot ? src.file : QString();
    if (path.isEmpty())
        for (const QString& candidate : placed::candidatePaths(*o, m_editor.placedContext().file))
            if (QFileInfo(candidate).isFile()) {
                path = candidate;
                break;
            }
    if (path.isEmpty()) {
        QMessageBox::warning(this, tr("Quelle bearbeiten"),
                             tr("Die Datei %1 fehlt.").arg(QDir::toNativeSeparators(o->absoluteFile().isEmpty() ? o->file() : o->absoluteFile())));
        return;
    }
    const NodeId page = o->sourcePage();
    if (!openFile(path))
        return;
    if (const int index = m_editor.document().pageIndex(page); index >= 0)
        m_editor.setCurrentPageIndex(index);
}

void MainWindow::importPaths(const QStringList& paths)
{
    for (const QString& path : paths) {
        if (sheet::isSpreadsheet(path)) {
            importSpreadsheet(path);
            continue;
        }
        if (const QString suffix = QFileInfo(path).suffix().toLower(); suffix == QLatin1String("obj") || suffix == QLatin1String("stl")) {
            QString error;
            NodeId id = InvalidNodeId;
            {
                busy::Scope busy(tr("Wird importiert: %1 …").arg(QFileInfo(path).fileName()));
                id = m_editor.import3DModel(path, &error);
            }
            if (id == InvalidNodeId)
                QMessageBox::warning(this, tr("Importieren"), tr("%1 lässt sich nicht als 3D-Modell lesen: %2").arg(path, error));
            continue;
        }
        if (vectorImportSuffixes().contains(QFileInfo(path).suffix().toLower())) {
            importVectorFile(path, false);
            continue;
        }
        QFile file(path);
        bool ok = false;
        {
            busy::Scope busy(tr("Wird importiert: %1 …").arg(QFileInfo(path).fileName()));
            ok = file.open(QIODevice::ReadOnly) && m_editor.importImage(file.readAll()) != InvalidNodeId;
        }
        if (!ok)
            QMessageBox::warning(this, tr("Importieren"), tr("%1 ist kein lesbares Bild.").arg(path));
    }
}

void MainWindow::import3DModels()
{
    QSettings settings;
    const QStringList paths = QFileDialog::getOpenFileNames(this, tr("3D-Modell importieren"),
                                                            settings.value(QStringLiteral("files/importDir")).toString(),
                                                            tr("3D-Modelle (*.obj *.stl);;Alle Dateien (*)"));
    if (paths.isEmpty())
        return;
    settings.setValue(QStringLiteral("files/importDir"), QFileInfo(paths.first()).absolutePath());
    importPaths(paths);
    if (m_editor.selected3D()) {
        m_3dDock->show();
        m_3dDock->raise();
    }
}

QList<int> MainWindow::allPages() const
{
    QList<int> pages;
    for (int i = 0; i < m_editor.document().pageCount(); ++i)
        pages << i;
    return pages;
}

namespace {

// Ganzseitenvorschau (F9): nur die Zeichnung, bildschirmfüllend; Bild auf/ab
// blättert, jede andere Taste oder ein Klick schliesst
class FullPreview final : public QWidget {
public:
    FullPreview(Canvas& canvas, QList<NodeId> only) : QWidget(nullptr, Qt::Window | Qt::FramelessWindowHint), m_canvas(canvas), m_only(std::move(only))
    {
        setAttribute(Qt::WA_DeleteOnClose);
        setWindowTitle(QObject::tr("Ganzseitenvorschau"));
        m_page = canvas.editor().currentPageIndex();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.fillRect(rect(), QColor(0x30, 0x30, 0x30));
        const QSizeF mm = m_canvas.editor().document().page(m_page).size();
        const double pxPerMm = std::min((width() - 40) / mm.width(), (height() - 40) / mm.height());
        const QPointF origin((width() - mm.width() * pxPerMm) / 2.0, (height() - mm.height() * pxPerMm) / 2.0);
        p.fillRect(QRectF(origin, mm * pxPerMm), Qt::white);
        m_canvas.setRenderFilter(m_only);
        m_canvas.renderPage(p, m_page, pxPerMm, origin, true);
        m_canvas.setRenderFilter({});
    }
    void keyPressEvent(QKeyEvent* e) override
    {
        const int count = m_canvas.editor().document().pageCount();
        if (e->key() == Qt::Key_PageDown && m_page + 1 < count) {
            ++m_page;
            update();
        } else if (e->key() == Qt::Key_PageUp && m_page > 0) {
            --m_page;
            update();
        } else {
            close();
        }
    }
    void mousePressEvent(QMouseEvent*) override { close(); }

private:
    Canvas& m_canvas;
    QList<NodeId> m_only;
    int m_page = 0;
};

} // namespace

void MainWindow::tableCommand(const QString& label, const std::function<void(TableObject&, const TableRange&)>& fn)
{
    TableTool& tool = m_canvas->tableTool();
    const bool editing = m_canvas->toolId() == ToolId::Table && tool.editing();
    NodeId id = InvalidNodeId;
    TableRange range;
    if (editing) {
        id = tool.target();
        const TableObject::Range r = tool.selection();
        range = {r.row0, r.col0, r.row1, r.col1};
        tool.finishEditing();
    } else {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        const auto* table = objects.size() == 1 ? node_cast<TableObject>(objects.first()) : nullptr;
        if (!table)
            return;
        id = table->id();
        range = {0, 0, table->rows() - 1, table->columns() - 1};
    }
    m_editor.modifyTable(id, [&](TableObject& t) { fn(t, range); }, label);
    if (editing && m_editor.document().findAs<TableObject>(id)) {
        const auto* t = m_editor.document().findAs<TableObject>(id);
        tool.beginEditing(id, std::min(range.row0, t->rows() - 1), std::min(range.col0, t->columns() - 1));
    }
}

void MainWindow::convertToBitmap()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty())
        return;
    // In Bitmap konvertieren: Auflösung, transparenter Hintergrund
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("convertToBitmapDialog"));
    dialog.setWindowTitle(tr("In Bitmap konvertieren"));
    auto* form = new QFormLayout(&dialog);
    auto* dpi = new QSpinBox(&dialog);
    dpi->setRange(36, 2400);
    dpi->setSuffix(tr(" dpi"));
    dpi->setValue(Options::instance().integer(QStringLiteral("doc/page/resolution")));
    auto* transparent = new QCheckBox(tr("Transparenter Hintergrund"), &dialog);
    transparent->setChecked(true);
    form->addRow(tr("Auflösung:"), dpi);
    form->addRow(transparent);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    QRectF bounds;
    for (const DrawObject* o : objects) {
        const double pad = o->style().stroke ? o->style().strokeWidth / 2.0 : 0.0;
        const QRectF r = o->boundingRect().adjusted(-pad, -pad, pad, pad);
        bounds = bounds.isNull() ? r : bounds.united(r);
    }
    const double pxPerMm = dpi->value() / 25.4;
    const QSize size(std::max(1, int(std::ceil(bounds.width() * pxPerMm))), std::max(1, int(std::ceil(bounds.height() * pxPerMm))));
    QImage pixels(size, QImage::Format_ARGB32_Premultiplied);
    pixels.fill(transparent->isChecked() ? Qt::transparent : Qt::white);
    pixels.setDotsPerMeterX(int(std::lround(pxPerMm * 1000)));
    pixels.setDotsPerMeterY(int(std::lround(pxPerMm * 1000)));
    busy::Scope busy(tr("In Bitmap konvertieren …"));
    {
        QPainter p(&pixels);
        m_canvas->setRenderFilter(m_editor.selection());
        m_canvas->renderPage(p, m_editor.currentPageIndex(), pxPerMm, -bounds.topLeft() * pxPerMm, false);
        m_canvas->setRenderFilter({});
    }
    m_editor.replaceSelectionWithImage(pixels, QRectF(bounds.topLeft(), QSizeF(size.width() / pxPerMm, size.height() / pxPerMm)),
                                       tr("In Bitmap konvertieren"));
}

void MainWindow::addBitmapCommands(QMenu* bitmaps)
{
    // Befehle oben im Menü
    QAction* first = bitmaps->actions().value(0);
    QList<QAction*> top;
    auto* toBitmap = new QAction(icon(QStringLiteral("to-bitmap")), tr("In Bitmap &konvertieren …"), bitmaps);
    connect(toBitmap, &QAction::triggered, this, [this] { convertToBitmap(); });
    m_selectionActions << toBitmap;
    auto* sep = new QAction(bitmaps);
    sep->setSeparator(true);
    top << toBitmap << sep;
    bitmaps->insertActions(first, top);

    bitmaps->addSeparator();
    m_bitmapActions << bitmaps->addAction(tr("Bitmap &zuschneiden"), this, [this] {
        if (const ImageObject* image = m_editor.selectedImage())
            m_editor.cropBitmapToFrame(image->id());
    });
    m_bitmapActions << bitmaps->addAction(tr("Bitmap-&Farbmaske …"), this, [this] {
        const ImageObject* image = m_editor.selectedImage();
        if (!image)
            return;
        // Mit Live-Vorschau wie die übrigen Bildeffekte
        auto mask = [](const QImage& i, const QList<int>& v, const QList<Color>& c) {
            return filters::colorMask(i, {c.value(0, Color(255, 255, 255))}, v.value(0, 10));
        };
        EffectDialog dialog(tr("Bitmap-Farbmaske"), image->image(), {ColorSpec{tr("Farbe ausblenden:"), Color(255, 255, 255)}},
                            {SliderSpec{tr("Toleranz (%):"), 0, 100, 10}}, mask, this);
        dialog.setProperty("helpTopic", QStringLiteral("dlg-color-mask"));
        if (dialog.exec() == QDialog::Accepted)
            applyImageEffect(tr("Bitmap-Farbmaske"), [mask, v = dialog.values(), c = dialog.colors()](const QImage& i) { return mask(i, v, c); });
    });
    QMenu* mode = bitmaps->addMenu(tr("&Modus"));
    m_fxActions << mode->menuAction();
    for (const fx::Definition& def : fx::definitions())
        if (def.group == QStringLiteral("mode"))
            addBitmapEffectAction(mode, def.id);
    m_bitmapActions << bitmaps->addAction(tr("Bitmap &neu aufbauen …"), this, [this] {
        const ImageObject* image = m_editor.selectedImage();
        if (!image)
            return;
        const QImage pixels = image->image();
        QDialog dialog(this);
        dialog.setObjectName(QStringLiteral("resampleBitmapDialog"));
        dialog.setWindowTitle(tr("Bitmap neu aufbauen"));
        auto* form = new QFormLayout(&dialog);
        const double mmW = image->size().width();
        auto* dpi = new QSpinBox(&dialog);
        dpi->setRange(10, 4800);
        dpi->setSuffix(tr(" dpi"));
        dpi->setValue(int(std::lround(pixels.width() / (mmW / 25.4))));
        auto* info = new QLabel(&dialog);
        auto update = [&] {
            const double f = dpi->value() / (pixels.width() / (mmW / 25.4));
            info->setText(tr("%1 × %2 Pixel").arg(std::lround(pixels.width() * f)).arg(std::lround(pixels.height() * f)));
        };
        connect(dpi, &QSpinBox::valueChanged, &dialog, update);
        update();
        form->addRow(tr("Auflösung:"), dpi);
        form->addRow(tr("Neue Grösse:"), info);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        form->addRow(buttons);
        if (dialog.exec() != QDialog::Accepted)
            return;
        const double f = dpi->value() / (pixels.width() / (mmW / 25.4));
        applyImageEffect(tr("Bitmap neu aufbauen"), [f](const QImage& i) {
            return i.scaled(std::max(1, int(std::lround(i.width() * f))), std::max(1, int(std::lround(i.height() * f))), Qt::IgnoreAspectRatio,
                            Qt::SmoothTransformation);
        });
    });
    bitmaps->addSeparator();

    // Filtergruppen; jeder Filter mit Vorschau-Dialog, an Vektorobjekten als Live-Effekt
    const QList<std::pair<QString, QString>> groups{{tr("&3D-Effekte"), QStringLiteral("3d")},
                                                    {tr("Künstlerische &Striche"), QStringLiteral("art")},
                                                    {tr("&Unschärfe"), QStringLiteral("blur")},
                                                    {tr("&Farbtransformation"), QStringLiteral("color")},
                                                    {tr("&Kontur", "Bitmap-Effekte"), QStringLiteral("contour")},
                                                    {tr("Kr&eativ"), QStringLiteral("creative")},
                                                    {tr("&Verzerren", "Bitmap-Effekte"), QStringLiteral("distort")},
                                                    {tr("&Rauschen"), QStringLiteral("noise")},
                                                    {tr("&Schärfe"), QStringLiteral("sharpen")}};
    for (const auto& [groupName, key] : groups) {
        QMenu* group = bitmaps->addMenu(groupName);
        group->setIcon(icon(QStringLiteral("bitmap-") + key)); // Kategoriesymbol (tools/menu_icons.py)
        m_fxActions << group->menuAction();
        for (const fx::Definition& def : fx::definitions())
            if (def.group == key)
                addBitmapEffectAction(group, def.id);
        if (key == QLatin1String("art")) {
            // Zweitmeinung aus der Cloud: ein Bildmodell zeichnet (ROKA 29.11.)
            group->addSeparator();
            m_bitmapActions << group->addAction(icon(QStringLiteral("bitmap-ai")), tr("Mit &KI zeichnen lassen …"), this, [this] { drawWithAi(); });
        }
    }
}

void MainWindow::drawWithAi()
{
    const ImageObject* image = m_editor.selectedImage();
    if (!image)
        return;
    const NodeId id = image->id();
    AiArtDialog dialog(image->image(), this);
    connect(&dialog, &AiArtDialog::accountSetupRequested, this, [this, &dialog] {
        OptionsDialog options(m_editor, this, &dialog);
        options.selectPage(tr("Global/KI"));
        options.exec();
        dialog.reloadAccounts();
        m_aiPanel->reloadAccounts();
    });
    if (dialog.exec() != QDialog::Accepted || dialog.resultImage().isNull())
        return;
    m_editor.setImagePixels(id, dialog.resultImage(), tr("Mit KI zeichnen lassen"));
}

QAction* MainWindow::addBitmapEffectAction(QMenu* menu, const QString& id)
{
    const fx::Definition* def = fx::find(id);
    Q_ASSERT(def);
    QString text = fx::translate(def->menuText);
    // Filter ohne eigenes Kürzel im Menütext: Dialog mit " …" kennzeichnen
    if (def->dialog != fx::Dialog::None && !text.endsWith(QStringLiteral("…")))
        text += QStringLiteral(" …");
    QAction* a = menu->addAction(text, this, [this, id] { runBitmapEffect(id); });
    // Symbol nach der Effekt-ID: fx-<id mit - statt .> (tools/menu_icons.py)
    a->setIcon(icon(QStringLiteral("fx-") + QString(id).replace(QLatin1Char('.'), QLatin1Char('-'))));
    if (!def->shortcut.isEmpty())
        a->setShortcut(def->shortcut);
    m_fxActions << a;
    return a;
}

void MainWindow::runBitmapEffect(const QString& id)
{
    const fx::Definition* def = fx::find(id);
    if (!def)
        return;
    const QString name = fx::translate(def->name);
    if (const ImageObject* image = m_editor.selectedImage()) {
        // Bitmap: Pixel direkt ändern (destruktiv, wie bisher)
        if (def->dialog == fx::Dialog::None) {
            applyImageEffect(name, [def](const QImage& i) { return fx::apply(i, fx::defaults(*def), 1.0); });
            return;
        }
        const std::unique_ptr<ImagePreviewDialog> dialog = createBitmapEffectDialog(*def, image->image(), image->image().width(), this);
        runImageDialog(name, *dialog);
        return;
    }
    // Vektorobjekte, Text, Gruppen: Effekt in den Effektstapel, das Objekt bleibt bearbeitbar
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty())
        return;
    BitmapEffect effect = fx::defaults(*def);
    if (def->dialog != fx::Dialog::None) {
        double width = 1.0;
        QImage source;
        {
            busy::Scope busy(tr("Vorschau wird vorbereitet …"));
            source = BitmapEffectsDocker::dialogImage(*m_canvas, *objects.first(), -1, &width);
        }
        const std::unique_ptr<ImagePreviewDialog> dialog = createBitmapEffectDialog(*def, source, width, this);
        if (dialog->exec() != QDialog::Accepted)
            return;
        effect = bitmapEffectValues(*dialog, *def);
    }
    if (m_editor.addBitmapEffect(effect, name) && m_fxDock) {
        m_fxDock->show();
        m_fxDock->raise();
    }
}

bool MainWindow::prepareTextInsertion(bool allowNew)
{
    // ROKA 03.12.: Einfügen muss auch gehen, wenn man nicht gerade schreibt. Ausgewählter Text: öffnen, ans Ende;
    // nichts ausgewählt: neuer Text unten in der Seitenmitte (nur für Felder, nicht für Fussnoten/Querverweise)
    TextTool& tool = m_canvas->textTool();
    if (tool.editing() && m_canvas->currentTool() == &tool)
        return true;
    NodeId id = InvalidNodeId;
    if (const QList<const TextObject*> texts = m_editor.selectedTexts(); texts.size() == 1) {
        id = texts.first()->id();
    } else if (allowNew) {
        auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        text->setPlainText(QString(), m_editor.textDefaults(TextObject::Kind::Artistic));
        m_editor.prepareNewText(*text);
        const QSizeF page = m_editor.currentPage().size();
        text->setTransform(QTransform::fromTranslate(page.width() / 2.0 - 10.0, page.height() - 12.0));
        text->setStyle(m_editor.newTextStyle());
        id = m_editor.addObject(std::move(text), tr("Text"));
    }
    if (id == InvalidNodeId)
        return false;
    m_canvas->setTool(ToolId::Text);
    tool.beginEditing(id);
    QKeyEvent end(QEvent::KeyPress, Qt::Key_End, Qt::ControlModifier);
    QCoreApplication::sendEvent(m_canvas, &end);
    m_canvas->setFocus();
    return tool.editing();
}

void MainWindow::fillTextInsertMenu(QMenu* menu)
{
    // Fussnote, Querverweis, Seitenzahlen und Textvariablen (ROKA 02./03.12.): beim Schreiben an der Schreibmarke,
    // sonst am Ende des ausgewählten Textes bzw. (Felder) in einem neuen Text
    menu->clear();
    TextTool& tool = m_canvas->textTool();
    const bool editing = tool.editing() && m_canvas->currentTool() == &tool;
    const bool textAvailable = editing || m_editor.selectedTexts().size() == 1;
    menu->addAction(icon(QStringLiteral("text-bullets")), tr("&Fussnote …"), this, [this, &tool] {
        bool ok = false;
        QString text = QInputDialog::getMultiLineText(this, tr("Fussnote"), tr("Text der Fussnote:"), QString(), &ok);
        text = text.simplified();
        text.remove(QChar(TextObject::kVariableStart));
        text.remove(QChar(TextObject::kVariableEnd));
        if (ok && !text.isEmpty() && prepareTextInsertion(false))
            tool.insertVariable(QStringLiteral("fn:") + text);
    })->setEnabled(textAvailable);
    menu->addAction(icon(QStringLiteral("text-bullets")), tr("&Querverweis …"), this, [this, &tool] {
        if (!prepareTextInsertion(false))
            return;
        CrossRefDialog dialog(m_editor.document(), tool.target(), this);
        if (dialog.exec() != QDialog::Accepted)
            return;
        const std::optional<Document::PlacedParagraph> target = dialog.target();
        if (!target)
            return;
        const QString anchor = m_editor.ensureAnchor(target->object, target->paragraph);
        tool.insertCrossReference(anchor, int(dialog.form()));
    })->setEnabled(textAvailable);
    menu->addAction(icon(QStringLiteral("text-bullets")), tr("&Inhaltsverzeichnis …"), this, [this] { showTableOfContentsDialog(); });
    menu->addSeparator();
    menu->addAction(icon(QStringLiteral("page-number")), tr("Seitenzahl auf &allen Seiten"), this,
                    [this] { m_editor.insertPageNumber(true, m_editor.textDefaults(TextObject::Kind::Artistic)); });
    menu->addAction(icon(QStringLiteral("page-number")), tr("Seiten&zahl"), this, [this, &tool] {
        if (prepareTextInsertion(true))
            tool.insertField(TextObject::kPageNumberField);
    });
    menu->addAction(icon(QStringLiteral("page-number")), tr("Seiten&anzahl"), this, [this, &tool] {
        if (prepareTextInsertion(true))
            tool.insertField(TextObject::kPageCountField);
    });
    menu->addAction(icon(QStringLiteral("page-number")), tr("«Seite x von y»"), this, [this, &tool] {
        if (!prepareTextInsertion(true))
            return;
        tool.typeText(tr("Seite") + QLatin1Char(' '));
        tool.insertField(TextObject::kPageNumberField);
        tool.typeText(QLatin1Char(' ') + tr("von") + QLatin1Char(' '));
        tool.insertField(TextObject::kPageCountField);
    });
    // lebender Kolumnentitel: je Absatzstil erster bzw. letzter Absatz der Seite
    QMenu* heading = menu->addMenu(icon(QStringLiteral("docker-styles")), tr("&Kolumnentitel (Absatz eines Stils)"));
    const StyleSheet sheet = m_editor.document().styles();
    for (const ParagraphStyle& ps : sheet.paragraphs) {
        for (const bool last : {false, true}) {
            heading->addAction(icon(QStringLiteral("docker-styles")),
                               (last ? tr("%1 – letzter auf der Seite") : tr("%1 – erster auf der Seite")).arg(ps.name), this,
                               [this, &tool, name = ps.name, last] {
                                   if (prepareTextInsertion(true))
                                       tool.insertVariable(QStringLiteral("heading:") + name + (last ? QStringLiteral(":last") : QStringLiteral(":first")));
                               });
        }
    }
    if (sheet.paragraphs.isEmpty())
        heading->addAction(icon(QStringLiteral("docker-styles")), tr("(Noch keine Absatzstile – Fenster > Andockfenster > Stile)"))->setEnabled(false);
    menu->addAction(icon(QStringLiteral("doc-template")), tr("&Datum (heute)"), this, [this, &tool] {
        if (prepareTextInsertion(true))
            tool.insertVariable(QStringLiteral("date"));
    });
    menu->addAction(icon(QStringLiteral("doc-save")), tr("Datei&name"), this, [this, &tool] {
        if (prepareTextInsertion(true))
            tool.insertVariable(QStringLiteral("file"));
    });
    if (!textAvailable) {
        menu->addSeparator();
        menu->addAction(icon(QStringLiteral("help-contents")), tr("(Fussnote und Querverweis: zuerst einen Text auswählen)"))->setEnabled(false);
    }
}

void MainWindow::showTableOfContentsDialog()
{
    const StyleSheet sheet = m_editor.document().styles();
    QStringList styles;
    for (const ParagraphStyle& ps : sheet.paragraphs)
        styles << ps.name;
    const TextObject* selected = nullptr;
    if (const QList<const TextObject*> texts = m_editor.selectedTexts(); texts.size() == 1
        && texts.first()->generator().value(QStringLiteral("type")).toString() == toc::generatorType())
        selected = texts.first();
    if (styles.isEmpty()) {
        QMessageBox::information(this, tr("Inhaltsverzeichnis"),
                                 tr("Das Inhaltsverzeichnis entsteht aus Absätzen mit Absatzstilen (z. B. «Überschrift 1»). "
                                    "Legen Sie zuerst unter Fenster > Andockfenster > Stile Absatzstile an und weisen Sie "
                                    "sie den Überschriften zu."));
        return;
    }
    TocDialog dialog(styles, selected ? selected->generator() : QJsonObject(), this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    if (selected)
        m_editor.updateTableOfContents(selected->id(), dialog.settings());
    else
        m_editor.insertTableOfContents(dialog.settings());
}

void MainWindow::createTableMenu()
{
    // Tabelle
    QMenu* menu = menuBar()->addMenu(tr("Ta&belle"));
    menu->setObjectName(QStringLiteral("menu-table"));
    QAction* newTable = menu->addAction(icon(QStringLiteral("tool-table")), tr("&Neue Tabelle erstellen …"), this, [this] {
        QDialog dialog(this);
        dialog.setObjectName(QStringLiteral("newTableDialog"));
        dialog.setWindowTitle(tr("Neue Tabelle erstellen"));
        auto* form = new QFormLayout(&dialog);
        auto* rows = new QSpinBox(&dialog);
        rows->setRange(1, 200);
        rows->setValue(Options::instance().integer(QStringLiteral("ws/tools/table/rows")));
        auto* cols = new QSpinBox(&dialog);
        cols->setRange(1, 200);
        cols->setValue(Options::instance().integer(QStringLiteral("ws/tools/table/cols")));
        auto mm = [&dialog](double v) {
            auto* s = new ExpressionSpinBox(&dialog);
            s->setRange(1, 5000);
            s->setSuffix(QStringLiteral(" mm"));
            s->setValue(v);
            return s;
        };
        auto* height = mm(60);
        auto* width = mm(120);
        form->addRow(tr("Zeilen:"), rows);
        form->addRow(tr("Spalten:"), cols);
        form->addRow(tr("Höhe:"), height);
        form->addRow(tr("Breite:"), width);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        form->addRow(buttons);
        if (dialog.exec() != QDialog::Accepted)
            return;
        auto table = std::make_unique<TableObject>(QSizeF(width->value(), height->value()), rows->value(), cols->value());
        const QPointF c = QRectF(QPointF(0, 0), m_editor.currentPage().size()).center();
        table->setTransform(QTransform::fromTranslate(c.x() - width->value() / 2, c.y() - height->value() / 2));
        m_editor.addObject(std::move(table), tr("Tabelle erstellen"));
    });
    newTable->setObjectName(QStringLiteral("tableNew"));
    // auch unter Einfügen, vor dem Diagramm
    if (m_insertMenu)
        if (auto* charts = m_insertMenu->findChild<QMenu*>(QStringLiteral("menu-insert-chart")))
            m_insertMenu->insertAction(charts->menuAction(), newTable);
    auto separatorChoice = [this](const QString& title) -> std::optional<QString> {
        QStringList items{tr("Kommas"), tr("Tabulatoren"), tr("Absätze (eine Spalte)"), tr("Benutzerdefiniert")};
        bool ok = false;
        const QString pick = QInputDialog::getItem(this, title, tr("Spalten trennen durch:"), items, 1, false, &ok);
        if (!ok)
            return std::nullopt;
        const int i = int(items.indexOf(pick));
        if (i == 0)
            return QStringLiteral(",");
        if (i == 1)
            return QStringLiteral("\t");
        if (i == 2)
            return QString();
        const QString own = QInputDialog::getText(this, title, tr("Trennzeichen:"), QLineEdit::Normal, QStringLiteral(";"), &ok);
        return ok ? std::optional<QString>(own) : std::nullopt;
    };
    QAction* toTable = menu->addAction(tr("&Text in Tabelle konvertieren …"), this, [this, separatorChoice] {
        if (const auto sep = separatorChoice(tr("Text in Tabelle konvertieren")))
            m_editor.textToTable(*sep);
    });
    // Tabelle aus CSV, Excel oder Calc (Kopie oder verknüpft, mit Blattwahl)
    menu->addAction(icon(QStringLiteral("table-insert")), tr("Tabelle &importieren (CSV, Excel, Calc) …"), this, [this] {
        QSettings settings;
        QStringList patterns;
        for (const QString& suffix : sheet::suffixes())
            patterns << QStringLiteral("*.") + suffix;
        const QString path = QFileDialog::getOpenFileName(this, tr("Tabelle importieren"), settings.value(QStringLiteral("files/importDir")).toString(),
                                                          tr("Tabellen: CSV, Excel, Calc (%1)").arg(patterns.join(QLatin1Char(' '))));
        if (path.isEmpty())
            return;
        settings.setValue(QStringLiteral("files/importDir"), QFileInfo(path).absolutePath());
        importSpreadsheet(path);
    });
    menu->addSeparator();

    using T = TableObject;
    QMenu* insert = menu->addMenu(icon(QStringLiteral("table-insert")), tr("&Einfügen", "Tabelle: Zeilen oder Spalten einfügen"));
    insert->addAction(icon(QStringLiteral("table-insert-row-above")), tr("Zeile &oben"), this, [this] { tableCommand(tr("Zeile einfügen"), [](T& t, const TableRange& r) { t.insertRow(r.row0); }); });
    insert->addAction(icon(QStringLiteral("table-insert-row-below")), tr("Zeile &unten"), this, [this] { tableCommand(tr("Zeile einfügen"), [](T& t, const TableRange& r) { t.insertRow(r.row1 + 1); }); });
    insert->addAction(icon(QStringLiteral("table-insert-col-left")), tr("Spalte &links"), this, [this] { tableCommand(tr("Spalte einfügen"), [](T& t, const TableRange& r) { t.insertColumn(r.col0); }); });
    insert->addAction(icon(QStringLiteral("table-insert-col-right")), tr("Spalte &rechts"), this, [this] { tableCommand(tr("Spalte einfügen"), [](T& t, const TableRange& r) { t.insertColumn(r.col1 + 1); }); });
    insert->addSeparator();
    insert->addAction(icon(QStringLiteral("table-insert-rows")), tr("&Zeilen einfügen …"), this, [this] {
        bool ok = false;
        const int n = QInputDialog::getInt(this, tr("Zeilen einfügen"), tr("Anzahl Zeilen (unterhalb):"), 1, 1, 100, 1, &ok);
        if (ok)
            tableCommand(tr("Zeilen einfügen"), [n](T& t, const TableRange& r) {
                for (int i = 0; i < n; ++i)
                    t.insertRow(r.row1 + 1);
            });
    });
    insert->addAction(icon(QStringLiteral("table-insert-cols")), tr("&Spalten einfügen …"), this, [this] {
        bool ok = false;
        const int n = QInputDialog::getInt(this, tr("Spalten einfügen"), tr("Anzahl Spalten (rechts):"), 1, 1, 100, 1, &ok);
        if (ok)
            tableCommand(tr("Spalten einfügen"), [n](T& t, const TableRange& r) {
                for (int i = 0; i < n; ++i)
                    t.insertColumn(r.col1 + 1);
            });
    });

    QMenu* select = menu->addMenu(tr("A&uswählen"));
    auto selectWith = [this](auto make) {
        TableTool& tool = m_canvas->tableTool();
        if (m_canvas->toolId() != ToolId::Table || !tool.editing()) {
            const QList<const DrawObject*> objects = m_editor.selectedObjects();
            const auto* table = objects.size() == 1 ? node_cast<TableObject>(objects.first()) : nullptr;
            if (!table)
                return;
            m_canvas->setTool(ToolId::Table);
            tool.beginEditing(table->id(), 0, 0);
        }
        const auto* t = m_editor.document().findAs<TableObject>(tool.target());
        if (t)
            tool.selectRange(make(*t, tool.row(), tool.column()));
    };
    select->addAction(tr("&Tabelle"), this, [selectWith] { selectWith([](const T& t, int, int) { return T::Range{0, 0, t.rows() - 1, t.columns() - 1}; }); });
    select->addAction(tr("&Zeile"), this, [selectWith] { selectWith([](const T& t, int r, int) { return T::Range{r, 0, r, t.columns() - 1}; }); });
    select->addAction(tr("&Spalte"), this, [selectWith] { selectWith([](const T& t, int, int c) { return T::Range{0, c, t.rows() - 1, c}; }); });

    QMenu* remove = menu->addMenu(tr("&Löschen"));
    remove->addAction(tr("&Zeile"), this, [this] {
        tableCommand(tr("Zeile löschen"), [](T& t, const TableRange& r) {
            for (int i = r.row1; i >= r.row0; --i)
                t.removeRow(i);
        });
    });
    remove->addAction(tr("&Spalte"), this, [this] {
        tableCommand(tr("Spalte löschen"), [](T& t, const TableRange& r) {
            for (int i = r.col1; i >= r.col0; --i)
                t.removeColumn(i);
        });
    });
    remove->addAction(tr("&Tabelle"), this, [this] {
        TableTool& tool = m_canvas->tableTool();
        NodeId id = tool.editing() ? tool.target() : InvalidNodeId;
        tool.finishEditing();
        if (id)
            m_editor.setSelection({id});
        m_editor.deleteSelection();
    });

    // Zellen formatieren wie in Excel: wirkt auf die markierten Zellen, ohne Bearbeitung auf die ganze Tabelle
    menu->addSeparator();
    struct FormatMenu {
        QMenu* menu;
        int parts;
    };
    const QList<FormatMenu> formatMenus{{menu->addMenu(icon(QStringLiteral("page-number")), tr("&Zahlenformat")), TableTool::FormatNumber},
                                        {menu->addMenu(icon(QStringLiteral("align-left")), tr("Ausrichten und &Schrift")), TableTool::FormatText},
                                        {menu->addMenu(icon(QStringLiteral("outline-pen")), tr("&Rahmen")), TableTool::FormatBorders},
                                        {menu->addMenu(icon(QStringLiteral("fill-uniform")), tr("&Farben")), TableTool::FormatColors},
                                        {menu->addMenu(icon(QStringLiteral("graph-rows")), tr("&Ausschnitt")), TableTool::FormatViewport}};
    for (const FormatMenu& f : formatMenus) {
        f.menu->setProperty("dynamicMenu", true); // füllt sich beim Öffnen mit den Befehlen für die gewählte Tabelle
        connect(f.menu, &QMenu::aboutToShow, this, [this, f] {
            f.menu->clear();
            TableTool& tool = m_canvas->tableTool();
            if (!tool.editing() && !tool.beginEditingSelected(true)) {
                f.menu->addAction(tr("Zuerst eine Tabelle wählen"))->setEnabled(false);
                return;
            }
            tool.fillFormatMenu(f.menu, f.parts, true);
        });
    }
    menu->addSeparator();
    QMenu* distribute = menu->addMenu(tr("&Verteilen"));
    distribute->addAction(tr("Zeilen &gleichmässig verteilen"), this, [this] {
        tableCommand(tr("Zeilen verteilen"), [](T& t, const TableRange& r) {
            r.row0 == r.row1 ? t.distributeRows(0, t.rows() - 1) : t.distributeRows(r.row0, r.row1);
        });
    });
    distribute->addAction(tr("Spalten gleichmässig &verteilen"), this, [this] {
        tableCommand(tr("Spalten verteilen"), [](T& t, const TableRange& r) {
            r.col0 == r.col1 ? t.distributeColumns(0, t.columns() - 1) : t.distributeColumns(r.col0, r.col1);
        });
    });
    menu->addSeparator();
    menu->addAction(icon(QStringLiteral("table-merge")), tr("Zellen &verbinden"), QKeySequence(Qt::CTRL | Qt::Key_M), this, [this] {
        tableCommand(tr("Zellen verbinden"), [](T& t, const TableRange& r) { t.merge(T::Range{r.row0, r.col0, r.row1, r.col1}); });
    });
    auto splitInto = [this](bool intoRows) {
        bool ok = false;
        const int n = QInputDialog::getInt(this, intoRows ? tr("In Zeilen aufteilen") : tr("In Spalten aufteilen"),
                                           intoRows ? tr("Anzahl Zeilen:") : tr("Anzahl Spalten:"), 2, 2, 50, 1, &ok);
        if (ok)
            tableCommand(intoRows ? tr("In Zeilen aufteilen") : tr("In Spalten aufteilen"), [n, intoRows](T& t, const TableRange& r) {
                intoRows ? t.splitIntoRows(r.row0, r.col0, n) : t.splitIntoColumns(r.row0, r.col0, n);
            });
    };
    menu->addAction(tr("In &Zeilen aufteilen …"), this, [splitInto] { splitInto(true); });
    menu->addAction(tr("In &Spalten aufteilen …"), this, [splitInto] { splitInto(false); });
    menu->addAction(tr("Zellen &teilen"), this, [this] {
        tableCommand(tr("Zellen teilen"), [](T& t, const TableRange& r) {
            for (int row = r.row0; row <= r.row1; ++row)
                for (int col = r.col0; col <= r.col1; ++col)
                    if (!t.isCovered(row, col))
                        t.unmerge(row, col);
        });
    });
    menu->addSeparator();
    QAction* toText = menu->addAction(tr("Tabelle in Te&xt konvertieren …"), this, [this, separatorChoice] {
        m_canvas->tableTool().finishEditing();
        if (const auto sep = separatorChoice(tr("Tabelle in Text konvertieren")))
            m_editor.tableToText(*sep);
    });
    connect(menu, &QMenu::aboutToShow, this, [this, toTable, toText, insert, select, remove, distribute, formatMenus] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        const bool text = objects.size() == 1 && node_cast<TextObject>(objects.first());
        const bool table = (objects.size() == 1 && node_cast<TableObject>(objects.first()))
                           || (m_canvas->toolId() == ToolId::Table && m_canvas->tableTool().editing());
        toTable->setEnabled(text);
        toText->setEnabled(table);
        for (QMenu* m : {insert, select, remove, distribute})
            m->setEnabled(table);
        for (const FormatMenu& f : formatMenus)
            f.menu->setEnabled(table);
    });
}

void MainWindow::showFullPreview(bool selectedOnly)
{
    auto* preview = new FullPreview(*m_canvas, selectedOnly ? m_editor.selection() : QList<NodeId>());
    preview->showFullScreen();
}

void MainWindow::lensDialog()
{
    // Andockfenster "Linse" (Alt+F3)
    m_lensDock->show();
    m_lensDock->raise();
}

void MainWindow::bevelDialog()
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty())
        return;
    Bevel bevel = objects.first()->bevel();
    if (!bevel.isActive())
        bevel.style = Bevel::Style::Soft;
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("bevelDialog"));
    dialog.setWindowTitle(tr("Abschrägung"));
    auto* form = new QFormLayout(&dialog);
    auto* style = new QComboBox(&dialog);
    style->addItems({tr("Keine"), tr("Weiche Kante"), tr("Relief")});
    style->setCurrentIndex(int(bevel.style));
    auto spin = [&dialog](double min, double max, double v, const QString& suffix) {
        auto* s = new ExpressionSpinBox(&dialog);
        s->setRange(min, max);
        s->setValue(v);
        s->setSuffix(suffix);
        return s;
    };
    auto* width = spin(0.1, 100, bevel.width, QStringLiteral(" mm"));
    auto* intensity = spin(0, 100, bevel.intensity, QStringLiteral(" %"));
    auto* direction = spin(0, 360, bevel.direction, QStringLiteral(" °"));
    auto* altitude = spin(1, 89, bevel.altitude, QStringLiteral(" °"));
    // Abschrägungsversatz: bis zur Mitte oder fester Abstand
    auto* toCenter = new QRadioButton(tr("Bis Mitte"), &dialog);
    toCenter->setObjectName(QStringLiteral("bevelToCenter"));
    auto* byDistance = new QRadioButton(tr("Abstand:"), &dialog);
    (bevel.toCenter ? toCenter : byDistance)->setChecked(true);
    width->setEnabled(!bevel.toCenter);
    connect(byDistance, &QRadioButton::toggled, width, &QWidget::setEnabled);
    form->addRow(tr("Stil:"), style);
    form->addRow(tr("Versatz:"), toCenter);
    form->addRow(byDistance, width);
    form->addRow(tr("Intensität:"), intensity);
    form->addRow(tr("Lichtrichtung:"), direction);
    form->addRow(tr("Lichthöhe:"), altitude);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    bevel.style = Bevel::Style(style->currentIndex());
    bevel.width = width->value();
    bevel.toCenter = toCenter->isChecked();
    bevel.intensity = intensity->value();
    bevel.direction = direction->value();
    bevel.altitude = altitude->value();
    m_editor.setSelectionBevel(bevel);
}

void MainWindow::multiDuplicate()
{
    if (m_editor.selection().isEmpty())
        return;
    // Vielfach duplizieren: Anzahl und Versatz je Kopie
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("multiDuplicateDialog"));
    dialog.setWindowTitle(tr("Vielfach duplizieren"));
    auto* form = new QFormLayout(&dialog);
    auto* count = new QSpinBox(&dialog);
    count->setRange(1, 1000);
    count->setValue(3);
    auto offset = [&dialog](double v) {
        auto* s = new ExpressionSpinBox(&dialog);
        s->setRange(-10000, 10000);
        s->setDecimals(3);
        s->setSuffix(QStringLiteral(" mm"));
        s->setValue(v);
        return s;
    };
    const QPointF d = m_editor.duplicateOffset();
    auto* dx = offset(d.x());
    auto* dy = offset(d.y());
    form->addRow(tr("Anzahl Kopien:"), count);
    form->addRow(tr("Versatz waagrecht:"), dx);
    form->addRow(tr("Versatz senkrecht:"), dy);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() == QDialog::Accepted)
        m_editor.transformSelectionCopies(QTransform::fromTranslate(dx->value(), dy->value()), count->value(), tr("Vielfach duplizieren"));
}

void MainWindow::copyPropertiesDialog()
{
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("copyPropertiesDialog"));
    dialog.setWindowTitle(tr("Eigenschaften kopieren"));
    auto* layout = new QVBoxLayout(&dialog);
    auto* pen = new QCheckBox(tr("Umrissstift (Breite, Linienstil, Pfeile)"), &dialog);
    auto* color = new QCheckBox(tr("Umrissfarbe"), &dialog);
    auto* fill = new QCheckBox(tr("Füllung"), &dialog);
    auto* text = new QCheckBox(tr("Texteigenschaften"), &dialog);
    fill->setChecked(true);
    for (QCheckBox* c : {pen, color, fill, text})
        layout->addWidget(c);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    const int what = (pen->isChecked() ? Editor::CopyOutlinePen : 0) | (color->isChecked() ? Editor::CopyOutlineColor : 0)
                     | (fill->isChecked() ? Editor::CopyFill : 0) | (text->isChecked() ? Editor::CopyText : 0);
    // Danach das Objekt anklicken, von dem kopiert wird
    m_canvas->setTool(ToolId::Pick);
    m_canvas->pickTool().beginPickTarget([this, what](NodeId source) { m_editor.copyPropertiesFrom(source, what); });
    statusBar()->showMessage(tr("Objekt anklicken, von dem die Eigenschaften kopiert werden"), 8000);
}

void MainWindow::findObjectsDialog()
{
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("findObjectsDialog"));
    dialog.setWindowTitle(tr("Objekte suchen"));
    auto* form = new QFormLayout(&dialog);
    auto* type = new QComboBox(&dialog);
    const QList<std::pair<QString, QString>> types{
        {tr("Alle Arten"), QString()}, {tr("Rechtecke"), QStringLiteral("rectangle")}, {tr("Ellipsen"), QStringLiteral("ellipse")},
        {tr("Polygone und Sterne"), QStringLiteral("polygon")}, {tr("Kurven"), QStringLiteral("curve")}, {tr("Text"), QStringLiteral("text")},
        {tr("Bilder"), QStringLiteral("image")}, {tr("Gruppen"), QStringLiteral("group")}, {tr("Tabellen"), QStringLiteral("table")},
        {tr("Klone und Symbole"), QStringLiteral("clone")}};
    for (const auto& [text, id] : types)
        type->addItem(text, id);
    auto* name = new QLineEdit(&dialog);
    auto* sameFill = new QCheckBox(tr("Gleiche Füllung wie das ausgewählte Objekt"), &dialog);
    auto* sameStroke = new QCheckBox(tr("Gleiche Kontur wie das ausgewählte Objekt"), &dialog);
    const QList<const DrawObject*> sel = m_editor.selectedObjects();
    sameFill->setEnabled(!sel.isEmpty());
    sameStroke->setEnabled(!sel.isEmpty());
    form->addRow(tr("Art:"), type);
    form->addRow(tr("Name enthält:"), name);
    form->addRow(sameFill);
    form->addRow(sameStroke);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Auswählen"));
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    const QString kind = type->currentData().toString();
    const QString part = name->text().trimmed();
    const Style ref = sel.isEmpty() ? Style() : sel.first()->style();
    const bool fillOn = sameFill->isChecked() && !sel.isEmpty(), strokeOn = sameStroke->isChecked() && !sel.isEmpty();
    const int n = m_editor.selectWhere([&](const DrawObject& o) {
        return (kind.isEmpty() || o.typeName() == kind) && (part.isEmpty() || o.name().contains(part, Qt::CaseInsensitive))
               && (!fillOn || o.style().fill == ref.fill)
               && (!strokeOn || (o.style().stroke == ref.stroke && o.style().strokeWidth == ref.strokeWidth));
    });
    statusBar()->showMessage(tr("%n Objekt(e) gefunden", nullptr, n), 6000);
}

void MainWindow::replaceTextDialog()
{
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("replaceTextDialog"));
    dialog.setWindowTitle(tr("Text ersetzen"));
    auto* form = new QFormLayout(&dialog);
    auto* find = new QLineEdit(&dialog);
    auto* with = new QLineEdit(&dialog);
    auto* caseSensitive = new QCheckBox(tr("Gross-/Kleinschreibung beachten"), &dialog);
    auto* whole = new QCheckBox(tr("Nur ganze Wörter"), &dialog);
    form->addRow(tr("Suchen nach:"), find);
    form->addRow(tr("Ersetzen durch:"), with);
    form->addRow(caseSensitive);
    form->addRow(whole);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(tr("Alle ersetzen"));
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted)
        return;
    m_canvas->textTool().finishEditing();
    const int n = m_editor.replaceText(find->text(), with->text(), caseSensitive->isChecked(), whole->isChecked());
    statusBar()->showMessage(tr("%n Stelle(n) ersetzt", nullptr, n), 6000);
}

void MainWindow::showTransformDocker(int page)
{
    m_transformDocker->showPage(TransformDocker::Page(page));
    m_transformDock->show();
    m_transformDock->raise();
}

void MainWindow::showAlignDialog(int tab)
{
    if (!m_alignDialog)
        m_alignDialog = new AlignDialog(m_editor, this);
    if (tab == 1)
        m_alignDialog->showDistributeTab();
    else
        m_alignDialog->showAlignTab();
    m_alignDialog->show();
    m_alignDialog->raise();
    m_alignDialog->activateWindow();
}

void MainWindow::exportFile()
{
    QSettings settings;
    // Name wie beim Speichern, Ordner: im Projekt «Ausgabe», sonst der zuletzt verwendete
    const QString suggestion = suggestedExportPath(QStringLiteral("x"));
    const QString base = QFileInfo(suggestion).completeBaseName();
    const QString dir = QFileInfo(suggestion).absolutePath();
    // Formate wie im klassischen Dialog "Exportieren"; die erste Endung gilt, wenn keine eingetippt wurde
    const QList<std::pair<QString, QStringList>> formats{
        {tr("PDF – Adobe Portable Document Format"), {QStringLiteral("pdf")}},
        {tr("SVG – Scalable Vector Graphics"), {QStringLiteral("svg")}},
        {tr("AI – Adobe Illustrator"), {QStringLiteral("ai")}},
        {tr("EPS – Encapsulated PostScript"), {QStringLiteral("eps")}},
        {tr("DXF – AutoCAD"), {QStringLiteral("dxf")}},
        {tr("CDR – Vektorzeichnung (Version 16, X6)"), {QStringLiteral("cdr")}},
        {tr("CDR – Vektorzeichnung (Version 13, X3)"), {QStringLiteral("cdr")}},
        {tr("TTF – TrueType-Schrift (Auswahl als Zeichen)"), {QStringLiteral("ttf")}},
        {tr("PNG – Portable Network Graphics"), {QStringLiteral("png")}},
        {tr("JPEG – Bitmaps"), {QStringLiteral("jpg"), QStringLiteral("jpeg")}},
        {tr("TIFF – Bitmap"), {QStringLiteral("tif"), QStringLiteral("tiff")}},
        {tr("WebP – Bild"), {QStringLiteral("webp")}},
        {tr("BMP – Windows Bitmap"), {QStringLiteral("bmp")}},
        {tr("GIF – CompuServe Bitmap"), {QStringLiteral("gif")}},
        {tr("ICO – Windows-Symbol"), {QStringLiteral("ico")}},
        {tr("PSD – Adobe Photoshop"), {QStringLiteral("psd")}},
        {tr("PCX – PaintBrush"), {QStringLiteral("pcx")}},
        {tr("HTML – alle Seiten"), {QStringLiteral("html"), QStringLiteral("htm")}},
    };
    QStringList filters;
    for (const auto& [name, suffixes] : formats) {
        QStringList patterns;
        for (const QString& sfx : suffixes)
            patterns << QStringLiteral("*.") + sfx;
        filters << QStringLiteral("%1 (%2)").arg(name, patterns.join(QLatin1Char(' ')));
    }
    QString chosen = filters.value(settings.value(QStringLiteral("files/exportFormat"), 0).toInt(), filters.first());
    const QString defaultSuffix = formats.value(int(filters.indexOf(chosen))).second.value(0, QStringLiteral("pdf"));
    QString path = QFileDialog::getSaveFileName(this, tr("Exportieren"), QDir(dir).filePath(base + QLatin1Char('.') + defaultSuffix),
                                                filters.join(QStringLiteral(";;")), &chosen);
    if (path.isEmpty())
        return;
    const int formatIndex = int(filters.indexOf(chosen));
    if (QFileInfo(path).suffix().isEmpty() && formatIndex >= 0)
        path += QLatin1Char('.') + formats[formatIndex].second.first();
    settings.setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
    if (formatIndex >= 0)
        settings.setValue(QStringLiteral("files/exportFormat"), formatIndex);
    const QString suffix = QFileInfo(path).suffix().toLower();
    QString error;
    bool ok = false;
    if (suffix == QLatin1String("ttf")) {
        exportGlyph(path);
        return;
    }
    if (suffix == QLatin1String("html") || suffix == QLatin1String("htm")) {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        busy::Scope busy(tr("Wird exportiert: %1 …").arg(QFileInfo(path).fileName()));
        ok = output::exportHtml(*m_canvas, path, documentBaseName(), &error);
    } else {
        const bool bitmap = output::imageExportSuffixes().contains(suffix == QLatin1String("jpeg") ? QStringLiteral("jpg")
                                                                    : suffix == QLatin1String("tiff") ? QStringLiteral("tif") : suffix);
        if (suffix == QLatin1String("pdf")) {
            // PDF wie "Als PDF freigeben": Einstellungen mit Voreinstellungen und Vorabkontrolle
            QString preset;
            PdfSettings settings = PdfSettings::last(&preset);
            if (!m_editor.selection().isEmpty())
                settings.range = PdfSettings::Range::Selection;
            PdfSettingsDialog dialog(*m_canvas, path, settings, preset, this);
            if (dialog.exec() == QDialog::Accepted)
                writePdf(path, dialog.settings());
            return;
        }
        const ExportDialog::Kind kind = suffix == QLatin1String("pdf") ? ExportDialog::Kind::Pdf
                                        : bitmap                         ? ExportDialog::Kind::Bitmap
                                                                         : ExportDialog::Kind::Vector;
        const QStringList vectorExports{QStringLiteral("svg"), QStringLiteral("eps"), QStringLiteral("ai"), QStringLiteral("dxf"),
                                        QStringLiteral("cdr")};
        if (!bitmap && suffix != QLatin1String("pdf") && !vectorExports.contains(suffix)) {
            QMessageBox::warning(this, tr("Exportieren"), tr("Das Format .%1 kann TANGENTA nicht schreiben.").arg(suffix));
            return;
        }
        ExportDialog dialog(kind, suffix, *m_canvas, this);
        if (dialog.exec() != QDialog::Accepted)
            return;
        const output::ExportOptions options = dialog.options();
        busy::Scope busy(tr("Wird exportiert: %1 …").arg(QFileInfo(path).fileName()));
        QApplication::setOverrideCursor(Qt::WaitCursor);
        if (kind == ExportDialog::Kind::Pdf)
            ok = output::exportPdf(*m_canvas, path, options, &error);
        else if (bitmap)
            ok = output::exportImage(*m_canvas, path, options, &error);
        else if (suffix == QLatin1String("eps"))
            ok = output::exportEps(*m_canvas, path, options, &error);
        else if (suffix == QLatin1String("ai"))
            ok = output::exportAi(*m_canvas, path, options, &error);
        else if (suffix == QLatin1String("dxf"))
            ok = output::exportDxf(*m_canvas, path, options, &error);
        else if (suffix == QLatin1String("cdr"))
            ok = output::exportCdr(*m_canvas, path, options, &error,
                                   formatIndex >= 0 && formats[formatIndex].first == tr("CDR – Vektorzeichnung (Version 13, X3)"));
        else
            ok = output::exportSvg(*m_canvas, path, options, &error);
    }
    QApplication::restoreOverrideCursor();
    if (!ok)
        QMessageBox::warning(this, tr("Exportieren"), tr("%1 konnte nicht exportiert werden.\n\n%2").arg(path, error));
    else
        statusBar()->showMessage(tr("Exportiert: %1").arg(QDir::toNativeSeparators(path)), 6000);
}

bool MainWindow::exportGlyph(const QString& path)
{
    if (m_editor.selection().isEmpty()) {
        QMessageBox::information(this, tr("Als Schriftzeichen exportieren"),
                                 tr("Zuerst die Objekte markieren, die das Zeichen bilden."));
        return false;
    }
    // Vorhandene TANGENTA-Schrift ergänzen
    std::optional<ttf::Font> existing;
    if (QFileInfo::exists(path)) {
        QFile f(path);
        QString error;
        if (f.open(QIODevice::ReadOnly))
            existing = ttf::read(f.readAll(), &error);
        if (!existing) {
            QMessageBox::warning(this, tr("Als Schriftzeichen exportieren"),
                                 tr("%1 lässt sich nicht ergänzen.\n\n%2").arg(QDir::toNativeSeparators(path), error));
            return false;
        }
    }
    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("exportGlyphDialog"));
    dialog.setWindowTitle(tr("Als Schriftzeichen exportieren"));
    auto* form = new QFormLayout(&dialog);
    auto* family = new QLineEdit(existing && !existing->family.isEmpty() ? existing->family : QFileInfo(path).completeBaseName(), &dialog);
    auto* character = new QLineEdit(QStringLiteral("A"), &dialog);
    character->setMaxLength(2);
    auto* height = new QSpinBox(&dialog);
    height->setRange(10, 2000);
    height->setValue(700);
    height->setSuffix(tr(" Einheiten"));
    auto* bottom = new QSpinBox(&dialog);
    bottom->setRange(-1000, 1000);
    bottom->setSuffix(tr(" Einheiten"));
    auto* bearing = new QSpinBox(&dialog);
    bearing->setRange(0, 500);
    bearing->setValue(50);
    bearing->setSuffix(tr(" Einheiten"));
    form->addRow(tr("Schriftname:"), family);
    form->addRow(tr("Zeichen:"), character);
    form->addRow(tr("Höhe des Objekts:"), height);
    form->addRow(tr("Unterkante (Grundlinie = 0):"), bottom);
    form->addRow(tr("Abstand links und rechts:"), bearing);
    auto* note = new QLabel(existing ? tr("Die Schrift enthält schon %n Zeichen; dieses wird ergänzt oder ersetzt.", nullptr,
                                          int(existing->glyphs.size()))
                                     : tr("Ein Geviert hat 1000 Einheiten; Versalien sind etwa 700 hoch."),
                            &dialog);
    note->setWordWrap(true);
    form->addRow(note);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    form->addRow(buttons);
    if (dialog.exec() != QDialog::Accepted || character->text().isEmpty())
        return false;
    const QList<uint> ucs = character->text().toUcs4();
    output::ExportOptions options;
    options.page = m_editor.currentPageIndex();
    options.only = m_editor.selection();
    const QPainterPath outline = output::selectionOutline(*m_canvas, options);
    ttf::Font font = existing.value_or(ttf::Font{});
    font.family = family->text().trimmed().isEmpty() ? QStringLiteral("TANGENTA") : family->text().trimmed();
    const char32_t code = char32_t(ucs.value(0));
    font.glyphs.removeIf([&](const ttf::Glyph& g) { return g.code == code; });
    font.glyphs << ttf::glyphFromOutline(outline, code, height->value(), bottom->value(), bearing->value());
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly) || f.write(ttf::write(font)) < 0) {
        QMessageBox::warning(this, tr("Als Schriftzeichen exportieren"), f.errorString());
        return false;
    }
    statusBar()->showMessage(tr("Zeichen »%1« in %2 geschrieben (%n Zeichen)", nullptr, int(font.glyphs.size()))
                                 .arg(character->text(), QDir::toNativeSeparators(path)),
                             6000);
    return true;
}

void MainWindow::sharePdf()
{
    if (!confirmCiBeforeExport()) // CI-Prüfung als Warnung (ROKA 07.12.2026)
        return;
    QSettings settings;
    // Name wie beim Speichern; Ordner: im Projekt «Ausgabe», sonst zuletzt verwendet bzw. der Ordner der Zeichnung
    PdfSaveDialog dialog(*m_canvas, suggestedExportPath(QStringLiteral("pdf")), this);
    if (dialog.exec() != QDialog::Accepted || dialog.selectedFiles().isEmpty())
        return;
    QString path = dialog.selectedFiles().first();
    if (QFileInfo(path).suffix().isEmpty())
        path += QStringLiteral(".pdf");
    settings.setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
    PdfSettings::remember(dialog.settings(), dialog.presetName());
    // Mehrsprachig (ROKA 30.11.): je Sprache ein PDF, der Dateiname bekommt das Sprachkürzel
    const Document& doc = m_editor.document();
    if (doc.isMultilingual()) {
        const QString active = doc.activeLanguage();
        QMessageBox box(QMessageBox::Question, tr("Als PDF freigeben"),
                        tr("Das Dokument gibt es in %1 Sprachen.").arg(doc.languages().size()), QMessageBox::Cancel, this);
        box.setInformativeText(tr("Für jede Sprache ein eigenes PDF schreiben (z.B. %1) oder nur die angezeigte Sprache?")
                                   .arg(QStringLiteral("%1-%2.pdf").arg(QFileInfo(path).completeBaseName(), doc.languages().value(1))));
        QPushButton* all = box.addButton(tr("Alle Sprachen (je ein PDF)"), QMessageBox::AcceptRole);
        QPushButton* current = box.addButton(tr("Nur %1").arg(doclang::displayName(active)), QMessageBox::AcceptRole);
        box.setDefaultButton(all);
        box.exec();
        if (box.clickedButton() == all) {
            const int page = m_editor.currentPageIndex();
            // Vergleich und Ausschnitt merken: das Umschalten der Sprache für jedes PDF schaltete «Nebeneinander» ab
            // und passte die Seite neu ein (Video 56)
            const QString compare = m_canvas->compareLanguage();
            const QVariant view = m_canvas->viewState();
            const QFileInfo info(path);
            QStringList written;
            for (const QString& code : doc.languages()) {
                m_editor.setLanguage(code);
                const QString target = info.absoluteDir().filePath(QStringLiteral("%1-%2.pdf").arg(info.completeBaseName(), code));
                if (!writePdf(target, dialog.settings()))
                    break;
                written << QFileInfo(target).fileName();
            }
            m_editor.setLanguage(active);
            m_editor.setCurrentPageIndex(page);
            if (!compare.isEmpty() && compare != active && m_editor.document().languages().contains(compare))
                setCompareLanguage(compare);
            m_canvas->setViewState(view);
            if (!written.isEmpty())
                statusBar()->showMessage(tr("PDF geschrieben: %1").arg(written.join(QStringLiteral(", "))), 8000);
            return;
        }
        if (box.clickedButton() != current)
            return;
    }
    writePdf(path, dialog.settings());
}

bool MainWindow::writePdf(const QString& path, const PdfSettings& settings)
{
    QString error;
    QStringList notes;
    bool ok = false;
    {
        busy::Scope busy(tr("PDF wird geschrieben: %1 …").arg(QFileInfo(path).fileName()));
        ok = pdfexport::exportDocumentPdf(*m_canvas, path, settings, &error, &notes);
    }
    if (!ok) {
        QMessageBox::warning(this, tr("Als PDF freigeben"), tr("%1 konnte nicht geschrieben werden.\n\n%2").arg(QDir::toNativeSeparators(path), error));
        return false;
    }
    if (!notes.isEmpty())
        QMessageBox::information(this, tr("Als PDF freigeben"),
                                 tr("Das PDF ist geschrieben, aber ohne Ghostscript fehlt: %1.").arg(notes.join(QStringLiteral(", "))));
    statusBar()->showMessage(tr("PDF geschrieben: %1").arg(QDir::toNativeSeparators(path)), 6000);
    return true;
}

void MainWindow::publishHtml()
{
    QSettings settings;
    QString path = QFileDialog::getSaveFileName(this, tr("Im Web veröffentlichen"), suggestedExportPath(QStringLiteral("html")),
                                                tr("HTML (*.html *.htm)"));
    if (path.isEmpty())
        return;
    if (const QString suffix = QFileInfo(path).suffix().toLower(); suffix != QLatin1String("html") && suffix != QLatin1String("htm"))
        path += QStringLiteral(".html");
    settings.setValue(QStringLiteral("files/exportDir"), QFileInfo(path).absolutePath());
    QString error;
    bool ok = false;
    {
        busy::Scope busy(tr("Wird exportiert: %1 …").arg(QFileInfo(path).fileName()));
        ok = output::exportHtml(*m_canvas, path, documentBaseName(), &error);
    }
    if (!ok)
        QMessageBox::warning(this, tr("Im Web veröffentlichen"), error);
    else
        statusBar()->showMessage(tr("Veröffentlicht: %1").arg(QDir::toNativeSeparators(path)), 6000);
}

void MainWindow::printDocument()
{
    if (m_documentless || !m_canvas)
        return;
    // Eigener Druckdialog mit Reitern und Vorschau; er druckt selbst
    PrintDialog dialog(*m_canvas, documentBaseName(), this);
    connect(&dialog, &PrintDialog::helpRequested, this, [this](const QString& topic) { showHelp(topic); });
    if (dialog.exec() == QDialog::Accepted)
        statusBar()->showMessage(tr("Gedruckt."), 4000);
}

void MainWindow::printPreview()
{
    QPrinter printer(QPrinter::HighResolution);
    QPrintPreviewDialog dialog(&printer, this);
    dialog.setObjectName(QStringLiteral("printPreviewDialog"));
    dialog.setWindowTitle(tr("Druckvorschau"));
    const QList<int> pages = Options::instance().flag(QStringLiteral("global/print/currentOnly"))
                                 ? QList<int>{m_editor.currentPageIndex()}
                                 : allPages();
    // Papier und Grösse wie im Druckdialog zuletzt eingestellt (ohne Kopien: die Vorschau zeigt einen Satz)
    output::PrintOptions options = printdlg::toOptions(printdlg::load(), {});
    options.copies = 1;
    connect(&dialog, &QPrintPreviewDialog::paintRequested, this, [this, pages, options](QPrinter* p) { output::print(*m_canvas, *p, pages, options); });
    dialog.exec();
}

bool MainWindow::openFile(const QString& path)
{
    if (RemoteDocument::isLink(path))
        return openRemote(path);
    // Schon offen: nur sein Fenster nach vorne holen
    for (int i = 0; i < m_editor.documentCount(); ++i) {
        if (!m_editor.documentFilePath(i).isEmpty()
            && QFileInfo(m_editor.documentFilePath(i)) == QFileInfo(path)) {
            if (m_windows[i]->isMinimized())
                m_windows[i]->showNormal();
            m_mdi->setActiveSubWindow(m_windows[i]);
            return true;
        }
    }
    // Ohne Dokument zeigt der Startbereich Datei und Fortschritt gross an; danach (auch bei Fehlern) wieder die Knöpfe
    if (m_documentless)
        m_startPanel->showLoading(tr("Datei wird geöffnet …"), QFileInfo(path).absoluteFilePath());
    const auto settle = qScopeGuard([this] {
        if (m_documentless && !m_busyBlocking)
            m_startPanel->hideLoading();
    });
    // Bilder (auch Kamera-Rohdaten) öffnen sich als neues Dokument
    const QString suffix = QFileInfo(path).suffix().toLower();
    // Vektorgrafik öffnet sich als neues Dokument in ihrer Grösse
    if (vectorImportSuffixes().contains(suffix))
        return importVectorFile(path, true);
    if (suffix != QLatin1String(io::FileSuffix) && imagepool::importSuffixes().contains(suffix)) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
            return false;
        createDocument(Page::A4, 1);
        if (m_editor.importImage(file.readAll()) == InvalidNodeId) {
            QMessageBox::warning(this, tr("Öffnen"), tr("%1 ist kein lesbares Bild.").arg(path));
            return false;
        }
        return true;
    }
    QString error;
    std::unique_ptr<Document> doc;
    {
        busy::Scope busy(tr("Datei wird geöffnet …"));
        doc = io::load(path, &error);
    }
    if (!doc) {
        QMessageBox::critical(this, tr("Öffnen fehlgeschlagen"), tr("%1\n\n%2").arg(path, error));
        return false;
    }
    if (suffix == QLatin1String(io::TemplateSuffix)) {
        // Vorlage wie in Word: ein neues, unbenanntes Dokument; Speichern fragt nach einem Namen, die Vorlage bleibt
        const QString name = QFileInfo(path).completeBaseName();
        // Datumsfelder [YYYY], [MM], [MMM] … mit dem heutigen Datum füllen (ROKA 01.12.)
        templatefields::fillDocument(*doc, QDateTime::currentDateTime());
        doc->setClean();
        showDocument(std::move(doc), QString());
        if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            window->setProperty("sourceName", name);
        updateTitle();
        statusBar()->showMessage(tr("Neues Dokument aus der Vorlage «%1». Die Vorlage selbst bleibt unverändert.").arg(name), 8000);
        // Im Projekt: das Projekt-CI gilt auch für Dokumente aus Vorlagen (ohne eigenes CI)
        if (!m_editor.hasCi())
            applyProjectCi();
        else
            checkCiUpdate();
        holdBusyUntilPainted(tr("Seite wird aufgebaut …"));
        return true;
    }
    const QString notice = doc->loadNotice();
    showDocument(std::move(doc), path);
    rememberLastFile(path);
    checkCiUpdate(); // neuerer Stand des verknüpften CI → Hinweisleiste
    // Bilder werden erst beim ersten Zeichnen dekodiert: bis dahin Sanduhr und Anzeige behalten
    holdBusyUntilPainted(tr("Seite wird aufgebaut …"));
    if (!notice.isEmpty()) // z.B. doppelte Ids repariert (Fehlerbericht 05.12.)
        QTimer::singleShot(0, this, [this, notice, path] {
            QMessageBox::information(this, tr("Datei geöffnet"), tr("%1\n\n%2").arg(QFileInfo(path).fileName(), notice));
        });
    return true;
}

namespace {

// Formate der Zwischenablage in der Reihenfolge, in der Einfügen sie bevorzugt
struct ClipFormat {
    QString mime;
    const char* label;
};
const QList<ClipFormat>& clipFormats()
{
    static const QList<ClipFormat> formats{
        {Editor::clipboardMime(), QT_TRANSLATE_NOOP("vek::MainWindow", "TANGENTA-Objekte")},
        {QStringLiteral("text/uri-list"), QT_TRANSLATE_NOOP("vek::MainWindow", "Dateien (Bilder, Vektorgrafik)")},
        // Excel und Calc legen auch ein Bild der Zellen ab: die Tabelle hat Vorrang (ROKA 29.11.)
        {QStringLiteral("application/x-tangenta-cells"), QT_TRANSLATE_NOOP("vek::MainWindow", "Tabelle (Excel, Calc)")},
        {QStringLiteral("image/svg+xml"), QT_TRANSLATE_NOOP("vek::MainWindow", "SVG-Vektorgrafik")},
        {QStringLiteral("image/png"), QT_TRANSLATE_NOOP("vek::MainWindow", "Bild (PNG, mit Transparenz)")},
        {QStringLiteral("application/x-qt-image"), QT_TRANSLATE_NOOP("vek::MainWindow", "Bild (Bitmap)")},
        {QStringLiteral("text/plain"), QT_TRANSLATE_NOOP("vek::MainWindow", "Text")},
    };
    return formats;
}

// Zellen aus einer Tabellenkalkulation: Text mit Tabulatoren/Zeilen und ein Zeichen der Herkunft (Excel- oder Calc-
// Format, HTML-Tabelle). Reiner Text aus einem Editor bleibt Text.
bool clipHasCells(const QMimeData* mime)
{
    const QString text = mime->text().trimmed();
    if (text.isEmpty())
        return false;
    bool marker = mime->html().contains(QLatin1String("<table"), Qt::CaseInsensitive);
    for (const QString& f : mime->formats()) {
        const QString lower = f.toLower();
        if (lower.contains(QLatin1String("biff")) || lower.contains(QLatin1String("xml spreadsheet")) || lower.contains(QLatin1String("\"csv\""))
            || lower.contains(QLatin1String("x-openoffice")) || lower.contains(QLatin1String("embed source")))
            marker = true;
    }
    return marker;
}

bool clipHas(const QMimeData* mime, const QString& format)
{
    if (format == QLatin1String("application/x-tangenta-cells"))
        return clipHasCells(mime);
    if (format == QLatin1String("application/x-qt-image"))
        return mime->hasImage();
    if (format == QLatin1String("text/uri-list")) {
        for (const QUrl& url : mime->urls())
            if (url.isLocalFile())
                return true;
        return false;
    }
    if (format == QLatin1String("text/plain"))
        return !mime->text().trimmed().isEmpty();
    return mime->hasFormat(format);
}

} // namespace

void MainWindow::copyToClipboard(bool cut)
{
    QMimeData* mime = m_editor.selectionMimeData();
    if (!mime)
        return;
    // Für andere Programme: SVG (Vektor), PNG mit Transparenz und Bitmap, Text der Textobjekte
    output::ExportOptions options;
    options.page = m_editor.currentPageIndex();
    options.only = m_editor.selection();
    options.transparent = true;
    const QRectF area = output::exportArea(*m_canvas, options);
    if (area.isValid() && !area.isEmpty()) {
        // höchstens 300 dpi und 4000 Bildpunkte an der langen Seite
        const double longSide = std::max(area.width(), area.height()) / 25.4;
        options.dpi = std::clamp(4000.0 / longSide, 24.0, 300.0);
        const QByteArray svgData = output::areaSvg(*m_canvas, options);
        if (!svgData.isEmpty())
            mime->setData(QStringLiteral("image/svg+xml"), svgData);
        const QImage image = output::renderImage(*m_canvas, options);
        if (!image.isNull()) {
            QByteArray png;
            QBuffer buffer(&png);
            buffer.open(QIODevice::WriteOnly);
            image.save(&buffer, "PNG");
            mime->setData(QStringLiteral("image/png"), png);
            mime->setImageData(image);
        }
    }
    QStringList texts;
    for (const DrawObject* o : m_editor.selectedObjects())
        if (const auto* t = node_cast<TextObject>(o); t && !t->isEmpty())
            texts << t->plainText();
    if (!texts.isEmpty())
        mime->setText(texts.join(QLatin1Char('\n')));
    QApplication::clipboard()->setMimeData(mime);
    if (cut)
        m_editor.deleteSelection();
}

bool MainWindow::pasteFromClipboard(const QString& format)
{
    const QMimeData* mime = QApplication::clipboard()->mimeData();
    if (!mime)
        return false;
    QString use = format;
    if (use.isEmpty()) {
        for (const ClipFormat& f : clipFormats()) {
            if (clipHas(mime, f.mime)) {
                use = f.mime;
                break;
            }
        }
    }
    if (use.isEmpty() || !clipHas(mime, use))
        return false;
    const std::size_t mark = m_editor.document().undoMark();
    const int before = m_editor.document().undoCount();
    // Grosse Bildschirmfotos (ohne Auflösung = 96 dpi) auf die Seite verkleinern
    auto fitToPage = [this](NodeId id) {
        if (id == InvalidNodeId)
            return;
        const auto* o = m_editor.document().findAs<DrawObject>(id);
        const QSizeF page = m_editor.currentPage().size();
        const QRectF b = o ? o->boundingRect() : QRectF();
        const double scale = b.isEmpty() ? 1.0 : std::min(page.width() / b.width(), page.height() / b.height());
        m_editor.setSelection({id});
        if (scale < 1.0) {
            const QPointF c = b.center();
            m_editor.transformSelection(QTransform::fromTranslate(c.x(), c.y()).scale(scale, scale).translate(-c.x(), -c.y()),
                                        tr("Einfügen"));
        }
    };
    if (use == Editor::clipboardMime()) {
        m_editor.paste();
    } else if (use == QLatin1String("application/x-tangenta-cells")) {
        if (!pasteCells(mime))
            return pasteFromClipboard(QStringLiteral("text/plain")); // eine einzelne Zelle: als Text
    } else if (use == QLatin1String("text/uri-list")) {
        QStringList paths;
        for (const QUrl& url : mime->urls())
            if (url.isLocalFile())
                paths << url.toLocalFile();
        importPaths(paths);
    } else if (use == QLatin1String("image/svg+xml")) {
        QString error;
        svg::Import imported = svg::read(mime->data(use), &error);
        if (!imported.group || imported.group->childCount() == 0) {
            QMessageBox::warning(this, tr("Einfügen"), tr("Die SVG-Grafik liess sich nicht lesen.\n\n%1").arg(error));
            return false;
        }
        m_editor.importGroup(std::move(imported.group), true, tr("Einfügen"));
    } else if (use == QLatin1String("image/png")) {
        fitToPage(m_editor.importImage(mime->data(use)));
    } else if (use == QLatin1String("application/x-qt-image")) {
        fitToPage(m_editor.importImage(qvariant_cast<QImage>(mime->imageData())));
    } else if (use == QLatin1String("text/plain")) {
        // Text als Grafiktext in der Seitenmitte, Zeilenumbrüche bleiben
        QString text = mime->text();
        text.replace(QLatin1String("\r\n"), QLatin1String("\n"));
        auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        t->setPlainText(text.trimmed(), m_editor.textDefaults(TextObject::Kind::Artistic));
        m_editor.prepareNewText(*t);
        t->setStyle(m_editor.newTextStyle());
        const QRectF b = t->boundingRect();
        const QPointF c = QRectF(QPointF(0, 0), m_editor.currentPage().size()).center();
        t->setTransform(QTransform::fromTranslate(c.x() - b.center().x(), c.y() - b.center().y()));
        m_editor.setSelection({m_editor.addObject(std::move(t), tr("Einfügen"))});
    }
    // Einfügen und Verkleinern sind ein Rückgängig-Schritt
    m_editor.document().mergeUndo(mark, tr("Einfügen"));
    return m_editor.document().undoCount() > before;
}

bool MainWindow::pasteCells(const QMimeData* mime)
{
    const sheet::Data data = sheet::readTsv(mime->text());
    if (data.rows.isEmpty())
        return false;
    // Tabelle in Bearbeitung: ab der aktuellen Zelle
    if (m_canvas->toolId() == ToolId::Table && m_canvas->tableTool().editing()) {
        m_canvas->tableTool().pasteCells(data.rows);
        return true;
    }
    // Markierte Tabelle: nur die Werte, Formatierung bleibt (ROKA 29.11.)
    const QList<const DrawObject*> selected = m_editor.selectedObjects();
    if (selected.size() == 1)
        if (const auto* table = dynamic_cast<const TableObject*>(selected.first())) {
            const int n = m_editor.pasteTableValues(table->id(), data.rows);
            statusBar()->showMessage(tr("%n Zelle(n) eingesetzt; die Formatierung der Tabelle bleibt.", nullptr, n), 6000);
            return true;
        }
    // Eine einzelne Zelle ohne Tabelle: lieber Text
    if (data.rows.size() == 1 && data.rows.first().size() <= 1)
        return false;
    std::optional<TableObject::Window> window;
    if (!qEnvironmentVariableIsSet("VEK_SHEET_LINK")) { // Tests: ohne Rückfrage
        TableImportDialog ask(data, tr("der Zwischenablage"), [this](const sheet::Data& d) { return m_editor.defaultTableWindow(d); }, this);
        if (ask.exec() != QDialog::Accepted)
            return true;
        window = ask.window();
    }
    m_editor.importTable(data, QString(), tr("Tabelle einfügen"), QString(), window);
    return true;
}

QString MainWindow::templateFolder()
{
    // Eigene Vorlagen: lokaler Vorlagenordner (Extras > Optionen > Global > Vorlagen)
    return templates::localFolder();
}

void MainWindow::newFromTemplate()
{
    // Vorlagen-Dialog (ROKA 03.12.): globaler und lokaler Ordner, Kategorien, Vorschaubilder
    TemplateDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    const QString path = dialog.selectedPath();
    if (path.isEmpty())
        return;
    if (QFileInfo(path).suffix().toLower() == QLatin1String(io::TemplateSuffix)) {
        openFile(path);
        return;
    }
    // Ein gewöhnliches Dokument als Vorlage: öffnen, aber unbenannt (die Datei bleibt unverändert)
    for (int i = 0; i < m_editor.documentCount(); ++i)
        if (QFileInfo(m_editor.documentFilePath(i)) == QFileInfo(path)) {
            QMessageBox::information(this, tr("Neu aus Vorlage"), tr("%1 ist schon offen.").arg(QFileInfo(path).fileName()));
            return;
        }
    if (openFile(path)) {
        if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            window->setProperty("sourceName", QFileInfo(path).completeBaseName());
        m_editor.setFilePath(QString());
        updateTitle();
    }
}

bool MainWindow::saveAsTemplate(const QString& given)
{
    QString path = given;
    if (path.isEmpty()) {
        const QString folder = templateFolder();
        QDir().mkpath(folder);
        // Unterordner = Kategorie im Vorlagen-Dialog; der globale Ordner ist über die Seitenleiste erreichbar, wenn
        // der Benutzer dort schreiben darf
        path = QFileDialog::getSaveFileName(this, templates::writable(templates::globalFolder())
                                                      ? tr("Als Vorlage speichern (Unterordner = Kategorie; für alle Benutzer: %1)")
                                                            .arg(QDir::toNativeSeparators(templates::globalFolder()))
                                                      : tr("Als Vorlage speichern (Unterordner = Kategorie)"),
                                            QDir(folder).filePath(documentBaseName() + QLatin1Char('.') + QLatin1String(io::TemplateSuffix)),
                                            templateFilter());
        if (path.isEmpty())
            return false;
    }
    if (QFileInfo(path).suffix().toLower() != QLatin1String(io::TemplateSuffix))
        path += QLatin1Char('.') + QLatin1String(io::TemplateSuffix);
    // Titel aus dem Manifest der Vorlage gehört zu ihrem Dateinamen: unter neuem Namen zeigt der Dialog wieder den
    // Dateinamen (die Sprache bleibt)
    if (QFileInfo(path).completeBaseName() != documentBaseName())
        m_editor.document().setTemplateTitle(QString());
    QString error;
    bool saved = false;
    {
        busy::Scope busy(tr("Vorlage wird gespeichert …"));
        // Vorschaubild der ersten Seite in die Datei (Vorlagen-Dialog)
        saved = io::save(m_editor.document(), path, &error, templates::renderThumbnail(*m_canvas, 0, 480));
    }
    if (!saved) {
        QMessageBox::critical(this, tr("Speichern fehlgeschlagen"), error);
        return false;
    }
    statusBar()->showMessage(tr("Als Vorlage gespeichert: %1. Öffnen ergibt künftig ein neues Dokument.").arg(QDir::toNativeSeparators(path)), 6000);
    return true;
}

void MainWindow::pasteSpecial()
{
    const QMimeData* mime = QApplication::clipboard()->mimeData();
    if (!mime)
        return;
    QStringList labels, formats;
    for (const ClipFormat& f : clipFormats()) {
        if (clipHas(mime, f.mime)) {
            labels << tr(f.label);
            formats << f.mime;
        }
    }
    if (formats.isEmpty())
        return;
    bool ok = false;
    const QString choice = QInputDialog::getItem(this, tr("Inhalte einfügen"), tr("Als:"), labels, 0, false, &ok);
    if (ok)
        pasteFromClipboard(formats.value(labels.indexOf(choice)));
}

void MainWindow::fillWindowMenu()
{
    m_windowMenu->clear();
    // Perspektive: Einfach, Fortgeschritten, eigene, Speichern unter, Zurücksetzen, Löschen
    if (m_perspectives) {
        m_windowMenu->addMenu(m_perspectives->menu());
        m_windowMenu->addSeparator();
    }
    for (QAction* a : std::as_const(m_windowCommands)) {
        if (a)
            m_windowMenu->addAction(a);
        else
            m_windowMenu->addSeparator();
    }
    m_windowMenu->addSeparator();
    m_windowMenu->addMenu(m_dockerMenu);
    if (m_documentPaletteAction)
        m_windowMenu->addAction(m_documentPaletteAction);
    m_windowMenu->addSeparator();
    // Offene Dokumente wie gewohnt nummeriert, das aktive mit Häkchen
    for (int i = 0; i < m_windows.size(); ++i) {
        const QString path = m_editor.documentFilePath(i);
        const QString name = path.isEmpty() ? tr("Unbenannt") : QDir::toNativeSeparators(path);
        QAction* a = m_windowMenu->addAction(QStringLiteral("&%1 %2").arg(i + 1).arg(name));
        a->setProperty("dynamicEntry", true); // Fensterliste: ohne Symbol
        a->setCheckable(true);
        a->setChecked(i == m_editor.activeDocumentIndex());
        DocumentWindow* w = m_windows[i];
        connect(a, &QAction::triggered, this, [this, w] {
            if (w->isMinimized())
                w->showNormal();
            m_mdi->setActiveSubWindow(w);
        });
    }
    assignMenuIcons(m_windowMenu);
}

void MainWindow::attachCanvas(DocumentWindow* window)
{
    window->widget()->layout()->addWidget(m_canvasArea);
    m_canvasArea->show();
    window->widget()->update();
}

void MainWindow::showHelp(const QString& topic)
{
    HelpWindow::open(this, topic);
}

const QHash<QString, QString>& MainWindow::dialogHelpTopics()
{
    // Dialoge nach Klasse, ad-hoc-Dialoge (QDialog ohne eigene Klasse) nach objectName
    static const QHash<QString, QString> dialogs{
        {QStringLiteral("vek::CutoutAssistant"), QStringLiteral("dlg-cutout-assistant")},
        // «?»-Knopf (08.12.): alle übrigen Dialogklassen und die ad-hoc-Dialoge nach objectName
        {QStringLiteral("vek::AiArtDialog"), QStringLiteral("dlg-ai-art")},
        {QStringLiteral("vek::AiExpandDialog"), QStringLiteral("dlg-ai-expand")},
        {QStringLiteral("vek::AiImageDialog"), QStringLiteral("dlg-ai-image")},
        {QStringLiteral("vek::AiGenerateDialog"), QStringLiteral("dlg-ai-generate")},
        {QStringLiteral("vek::FeedbackDialog"), QStringLiteral("dlg-feedback")},
        {QStringLiteral("vek::UpscaleDialog"), QStringLiteral("dlg-ai-upscale")},
        {QStringLiteral("vek::PrintCheckDialog"), QStringLiteral("simple-print-check")},
        // Etiketten in «Einfach»
        {QStringLiteral("vek::SimpleLabelDialog"), QStringLiteral("simple-labels")},
        {QStringLiteral("vek::LabelMyAddressDialog"), QStringLiteral("simple-labels-address")},
        {QStringLiteral("vek::LabelImportDialog"), QStringLiteral("simple-labels-import")},
        {QStringLiteral("vek::LabelStockDialog"), QStringLiteral("dlg-label-stock")},
        {QStringLiteral("labelNumbersDialog"), QStringLiteral("simple-labels-numbers")},
        {QStringLiteral("vek::SimpleColumnsDialog"), QStringLiteral("simple-columns")},
        {QStringLiteral("vek::AiProgressWindow"), QStringLiteral("ai-progress")},
        {QStringLiteral("vek::OptionsDialog"), QStringLiteral("dlg-options")},
        {QStringLiteral("vek::FontInstallDialog"), QStringLiteral("dlg-fonts")},
        {QStringLiteral("vek::CrossRefDialog"), QStringLiteral("dlg-cross-reference")},
        {QStringLiteral("vek::LinkDialog"), QStringLiteral("dlg-link")},
        {QStringLiteral("vek::AltTextDialog"), QStringLiteral("dlg-alt-text")},
        {QStringLiteral("vek::TocDialog"), QStringLiteral("toc")},
        {QStringLiteral("vek::StyleDialog"), QStringLiteral("dlg-style")},
        {QStringLiteral("vek::TemplateDialog"), QStringLiteral("dlg-templates")},
        {QStringLiteral("vek::TableImportDialog"), QStringLiteral("dlg-table-import")},
        {QStringLiteral("vek::MaterialDownloadDialog"), QStringLiteral("dlg-material-download")},
        {QStringLiteral("vek::ImagePreviewDialog"), QStringLiteral("dlg-bitmap-effects")},
        {QStringLiteral("vek::FrameDialog"), QStringLiteral("fx-creative-frame")},
        {QStringLiteral("vek::CylinderDialog"), QStringLiteral("fx-3d-cylinder")},
        {QStringLiteral("vek::PageCurlDialog"), QStringLiteral("fx-3d-pagecurl")},
        {QStringLiteral("vek::SampleTargetDialog"), QStringLiteral("fx-adjust-sampletarget")},
        {QStringLiteral("vek::SelectiveColorDialog"), QStringLiteral("fx-adjust-selectivecolor")},
        {QStringLiteral("vek::ReplaceColorsDialog"), QStringLiteral("fx-adjust-replacecolors")},
        {QStringLiteral("vek::ChannelMixerDialog"), QStringLiteral("fx-adjust-channelmixer")},
        {QStringLiteral("vek::PhotoMosaicDialog"), QStringLiteral("dlg-photo-mosaic")},
        {QStringLiteral("vek::PointillizeDialog"), QStringLiteral("dlg-pointillize")},
        {QStringLiteral("newDocumentDialog"), QStringLiteral("dlg-new-document")},
        {QStringLiteral("newLanguageDialog"), QStringLiteral("dlg-new-language")},
        {QStringLiteral("importPagesDialog"), QStringLiteral("dlg-import-pages")},
        {QStringLiteral("convertToBitmapDialog"), QStringLiteral("dlg-convert-bitmap")},
        {QStringLiteral("mockupDialog"), QStringLiteral("dlg-mockup")},
        {QStringLiteral("resampleBitmapDialog"), QStringLiteral("dlg-resample")},
        {QStringLiteral("newTableDialog"), QStringLiteral("dlg-new-table")},
        {QStringLiteral("insertLayoutDialog"), QStringLiteral("dlg-insert-layout")},
        {QStringLiteral("bevelDialog"), QStringLiteral("dlg-bevel")},
        {QStringLiteral("multiDuplicateDialog"), QStringLiteral("dlg-duplicate")},
        {QStringLiteral("copyPropertiesDialog"), QStringLiteral("dlg-copy-properties")},
        {QStringLiteral("findObjectsDialog"), QStringLiteral("dlg-find-objects")},
        {QStringLiteral("replaceTextDialog"), QStringLiteral("dlg-replace-text")},
        {QStringLiteral("exportGlyphDialog"), QStringLiteral("dlg-export-glyph")},
        {QStringLiteral("calibrateRulersDialog"), QStringLiteral("dlg-calibrate-rulers")},
        {QStringLiteral("labelDialog"), QStringLiteral("dlg-label-custom")},
        {QStringLiteral("aiAccountDialog"), QStringLiteral("dlg-ai-account")},
        {QStringLiteral("insertPagesDialog"), QStringLiteral("dlg-insert-pages")},
        {QStringLiteral("duplicatePageDialog"), QStringLiteral("dlg-duplicate-page")},
        {QStringLiteral("movePageDialog"), QStringLiteral("dlg-move-page")},
        {QStringLiteral("remoteLoginDialog"), QStringLiteral("dlg-remote-login")},
        {QStringLiteral("aboutDialog"), QStringLiteral("dlg-about")},
        {QStringLiteral("tableWindowDialog"), QStringLiteral("dlg-table-window")},
        {QStringLiteral("imageViewer"), QStringLiteral("dlg-image-viewer")},
        {QStringLiteral("printPreviewDialog"), QStringLiteral("dlg-print-preview")},
        {QStringLiteral("ciFontDialog"), QStringLiteral("dlg-ci-font")},
        {QStringLiteral("ciVariableDialog"), QStringLiteral("dlg-ci-variable")},
        {QStringLiteral("ciPageDialog"), QStringLiteral("dlg-ci-page")},
        {QStringLiteral("ciTakeOverDialog"), QStringLiteral("dlg-ci-take-over")},
        {QStringLiteral("vek::TraceDialog"), QStringLiteral("dlg-trace")},
        {QStringLiteral("vek::ImageSearchDialog"), QStringLiteral("dlg-image-search")},
        {QStringLiteral("vek::ExportDialog"), QStringLiteral("dlg-export")},
        {QStringLiteral("vek::PdfSettingsDialog"), QStringLiteral("dlg-pdf")},
        {QStringLiteral("vek::PdfSaveDialog"), QStringLiteral("dlg-pdf")},
        {QStringLiteral("vek::ImpositionDialog"), QStringLiteral("dlg-imposition")},
        {QStringLiteral("vek::PrintDialog"), QStringLiteral("dlg-print")},
        {QStringLiteral("vek::ColorDialog"), QStringLiteral("dlg-color")},
        {QStringLiteral("vek::GradientDialog"), QStringLiteral("dlg-gradient")},
        {QStringLiteral("vek::PatternFillDialog"), QStringLiteral("dlg-pattern")},
        {QStringLiteral("vek::OutlinePenDialog"), QStringLiteral("dlg-outline-pen")},
        {QStringLiteral("vek::SpellDialog"), QStringLiteral("dlg-spell")},
        {QStringLiteral("vek::QrCodeDialog"), QStringLiteral("dlg-qrcode")},
        {QStringLiteral("vek::QrBillDialog"), QStringLiteral("dlg-qrbill")},
        {QStringLiteral("vek::ChartDialog"), QStringLiteral("dlg-chart")},
        {QStringLiteral("vek::TableCellPicker"), QStringLiteral("dlg-qrbill-cell")},
        {QStringLiteral("vek::FontMatchDialog"), QStringLiteral("dlg-font-match")},
        {QStringLiteral("vek::ImageAdjustDialog"), QStringLiteral("dlg-image-adjust")},
        {QStringLiteral("vek::ToneCurveDialog"), QStringLiteral("dlg-tone-curve")},
        {QStringLiteral("vek::EffectDialog"), QStringLiteral("dlg-bitmap-effects")},
        {QStringLiteral("vek::AlignDialog"), QStringLiteral("dlg-align")},
        {QStringLiteral("vek::PrintMergeDialog"), QStringLiteral("dlg-print-merge")},
        {QStringLiteral("vek::PlacePageDialog"), QStringLiteral("dlg-place-page")},
        {QStringLiteral("vek::TiledClonesDialog"), QStringLiteral("dlg-tiled-clones")},
        {QStringLiteral("vek::CiEditorDialog"), QStringLiteral("dlg-ci-editor")},
        {QStringLiteral("vek::CiLinkDialog"), QStringLiteral("dlg-ci-link")},
        {QStringLiteral("vek::CiCheckDialog"), QStringLiteral("dlg-ci-check")},
        {QStringLiteral("vek::CiUpdateDialog"), QStringLiteral("dlg-ci-update")},
        {QStringLiteral("vek::CiColorChooser"), QStringLiteral("dlg-ci-colors")},
        {QStringLiteral("vek::NewProjectDialog"), QStringLiteral("dlg-new-project")},
        // Perspektiven (Kapitel «Einfach arbeiten», 21-einfach.md): Frage beim Anlegen und Öffnen, Grösse ändern
        {QStringLiteral("vek::PerspectiveDialog"), QStringLiteral("simple-perspectives")},
        // «Einfach»: Bild und KI; jede Instanz setzt ihren Unterabschnitt (simple-image-…), sonst der Abschnitt dazu
        {QStringLiteral("vek::SimpleImageDialog"), QStringLiteral("simple-image")},
        {QStringLiteral("vek::ResizeDocumentDialog"), QStringLiteral("simple-resize")},
    };
    return dialogs;
}

const QHash<QString, QString>& MainWindow::dockerHelpTopics()
{
    // Andockfenster nach objectName (addDocker)
    static const QHash<QString, QString> dockers{
        {QStringLiteral("objectManager"), QStringLiteral("docker-objects")},
        {QStringLiteral("shaping"), QStringLiteral("docker-shaping")},
        {QStringLiteral("objectProperties"), QStringLiteral("docker-properties")},
        {QStringLiteral("symbols"), QStringLiteral("docker-symbols")},
        {QStringLiteral("transform"), QStringLiteral("docker-transform")},
        {QStringLiteral("scripts"), QStringLiteral("docker-script")},
        {QStringLiteral("lens"), QStringLiteral("docker-lens")},
        {QStringLiteral("envelope"), QStringLiteral("docker-envelope")},
        {QStringLiteral("corners"), QStringLiteral("docker-corners")},
        {QStringLiteral("textProperties"), QStringLiteral("docker-text")},
        {QStringLiteral("styles"), QStringLiteral("docker-styles")},
        {QStringLiteral("pathEffects"), QStringLiteral("docker-path-effects")},
        {QStringLiteral("object3d"), QStringLiteral("docker-3d-settings")},
        {QStringLiteral("bitmapEffects"), QStringLiteral("docker-effects")},
        {QStringLiteral("adjustments"), QStringLiteral("docker-adjustments")},
        {QStringLiteral("artisticMedia"), QStringLiteral("docker-artistic")},
        {QStringLiteral("pages"), QStringLiteral("docker-pages")},
        {QStringLiteral("ai"), QStringLiteral("docker-ai")},
        {QStringLiteral("projectCi"), QStringLiteral("docker-project-ci")},
        // «Einfach»: Seitenstreifen und Seitenleiste (das «?» des Registers öffnet simple-<Register>, SimpleSidebar::helpTopic)
        {QStringLiteral("simplePageStrip"), QStringLiteral("simple-pages")},
        {QStringLiteral("simpleLabelDock"), QStringLiteral("simple-labels-list")},
        {QStringLiteral("simpleSidebar"), QStringLiteral("simple-sidebar")},
    };
    return dockers;
}

const QList<std::pair<QStringList, QString>>& MainWindow::optionPageHelpTopics()
{
    // Seiten des Optionen-Dialogs: Pfad aus denselben Teilen wie in OptionsDialog (jeder Teil für sich übersetzt) -> Kennung.
    // Knoten ohne eigene Seite zeigen ihre erste Unterseite und springen deshalb dorthin.
    static const QList<std::pair<QStringList, QString>> pages{
        {{QStringLiteral("Arbeitsbereich")}, QStringLiteral("opt-ws-general")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Allgemein")}, QStringLiteral("opt-ws-general")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Anzeige")}, QStringLiteral("opt-ws-display")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Bearbeiten")}, QStringLiteral("opt-ws-edit")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/An Objekten ausrichten")}, QStringLiteral("opt-ws-snap")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Dynamische Hilfslinien")}, QStringLiteral("opt-ws-dynamic-guides")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Ausrichtungshilfslinien")}, QStringLiteral("opt-ws-alignment-guides")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Warnungen")}, QStringLiteral("opt-ws-warnings")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Skripte")}, QStringLiteral("opt-ws-scripts")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Speichern")}, QStringLiteral("opt-ws-save")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/SuperTrace")}, QStringLiteral("opt-ws-supertrace")},
        {{QStringLiteral("Arbeitsbereich"), QStringLiteral("/Plugins")}, QStringLiteral("opt-ws-plugins")},
        {{QStringLiteral("Arbeitsbereich/Text")}, QStringLiteral("opt-text-frames")},
        {{QStringLiteral("Arbeitsbereich/Text"), QStringLiteral("/Mengentextrahmen")}, QStringLiteral("opt-text-frames")},
        {{QStringLiteral("Arbeitsbereich/Text"), QStringLiteral("/Schriften")}, QStringLiteral("opt-text-fonts")},
        {{QStringLiteral("Arbeitsbereich/Text"), QStringLiteral("/Rechtschreibprüfung")}, QStringLiteral("opt-text-spelling")},
        {{QStringLiteral("Arbeitsbereich/Text"), QStringLiteral("/Blitzkorrektur")}, QStringLiteral("opt-text-quickcorrect")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette")}, QStringLiteral("opt-tool-dimension")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Bemassung")}, QStringLiteral("opt-tool-dimension")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Formerkennung")}, QStringLiteral("opt-tool-shape-recognition")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/"), QStringLiteral("Freihand/Bezier")}, QStringLiteral("opt-tool-freehand")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Auswahl'")}, QStringLiteral("opt-tool-pick")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Ellipse'")}, QStringLiteral("opt-tool-ellipse")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Radierer'")}, QStringLiteral("opt-tool-eraser")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Rechteck'")}, QStringLiteral("opt-tool-rectangle")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Tabelle'")}, QStringLiteral("opt-tool-table")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Hilfsmittel 'Verbindung'")}, QStringLiteral("opt-tool-connector")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Maschenfüllung")}, QStringLiteral("opt-tool-mesh")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Messer")}, QStringLiteral("opt-tool-knife")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Millimeterpapier")}, QStringLiteral("opt-tool-graph-paper")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Spirale")}, QStringLiteral("opt-tool-spiral")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/Winkelmasse")}, QStringLiteral("opt-tool-angular-dimension")},
        {{QStringLiteral("Arbeitsbereich/Hilfsmittelpalette"), QStringLiteral("/"), QStringLiteral("Zoom/Schwenken")}, QStringLiteral("opt-tool-zoom")},
        {{QStringLiteral("Arbeitsbereich/Anpassung")}, QStringLiteral("dlg-customize-toolbars")},
        {{QStringLiteral("Arbeitsbereich/Anpassung"), QStringLiteral("/Befehlsleisten")}, QStringLiteral("dlg-customize-toolbars")},
        {{QStringLiteral("Arbeitsbereich/Anpassung"), QStringLiteral("/Befehle")}, QStringLiteral("dlg-shortcuts")},
        {{QStringLiteral("Arbeitsbereich/Anpassung"), QStringLiteral("/Farbpalette")}, QStringLiteral("opt-palette")},
        {{QStringLiteral("Arbeitsbereich/Anpassung"), QStringLiteral("/Anwendung")}, QStringLiteral("opt-application")},
        {{QStringLiteral("Dokument")}, QStringLiteral("opt-doc-general")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Allgemein")}, QStringLiteral("opt-doc-general")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Seitengrösse")}, QStringLiteral("opt-doc-page-size")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Layout")}, QStringLiteral("opt-doc-layout")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Etikett")}, QStringLiteral("labels")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Hintergrund")}, QStringLiteral("opt-doc-background")},
        {{QStringLiteral("Dokument/Hilfslinien")}, QStringLiteral("opt-doc-guides")},
        {{QStringLiteral("Dokument/Hilfslinien"), QStringLiteral("/Horizontal")}, QStringLiteral("opt-doc-guides-horizontal")},
        {{QStringLiteral("Dokument/Hilfslinien"), QStringLiteral("/Vertikal")}, QStringLiteral("opt-doc-guides-vertical")},
        {{QStringLiteral("Dokument/Hilfslinien"), QStringLiteral("/Hilfslinien")}, QStringLiteral("opt-doc-guides-slanted")},
        {{QStringLiteral("Dokument/Hilfslinien"), QStringLiteral("/Voreinstellungen")}, QStringLiteral("opt-doc-guides-presets")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Gitter")}, QStringLiteral("grid")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Lineale")}, QStringLiteral("rulers")},
        {{QStringLiteral("Dokument"), QStringLiteral("/Speichern")}, QStringLiteral("opt-doc-save")},
        {{QStringLiteral("Dokument"), QStringLiteral("/HTML exportieren")}, QStringLiteral("opt-doc-html")},
        {{QStringLiteral("Global")}, QStringLiteral("opt-print")},
        {{QStringLiteral("Global"), QStringLiteral("/Drucken")}, QStringLiteral("opt-print")},
        {{QStringLiteral("Global"), QStringLiteral("/Drucken/Treiberkompatibilität")}, QStringLiteral("opt-print-driver")},
        {{QStringLiteral("Global"), QStringLiteral("/Bitmap Effects")}, QStringLiteral("opt-bitmap-effects")},
        {{QStringLiteral("Global"), QStringLiteral("/Vorlagen")}, QStringLiteral("template-folders")},
        {{QStringLiteral("Global"), QStringLiteral("/Meine Adresse")}, QStringLiteral("opt-global-me")},
        {{QStringLiteral("Global"), QStringLiteral("/QR-Rechnung")}, QStringLiteral("dlg-options-qrbill")},
        {{QStringLiteral("Global"), QStringLiteral("/Filter")}, QStringLiteral("opt-filters")},
        {{QStringLiteral("Global"), QStringLiteral("/Filter/Verknüpfen")}, QStringLiteral("opt-associate")},
        {{QStringLiteral("Global"), QStringLiteral("/Farbe")}, QStringLiteral("opt-color")},
        {{QStringLiteral("Global"), QStringLiteral("/Bildersuche")}, QStringLiteral("opt-image-search")},
        {{QStringLiteral("Global"), QStringLiteral("/KI")}, QStringLiteral("dlg-ai-accounts")},
        {{QStringLiteral("Global"), QStringLiteral("/MCP")}, QStringLiteral("dlg-mcp")},
        {{QStringLiteral("Global"), QStringLiteral("/3D")}, QStringLiteral("opt-3d")},
        {{QStringLiteral("Global"), QStringLiteral("/Websuche")}, QStringLiteral("opt-web-search")},
    };
    return pages;
}

QString MainWindow::optionPageHelpTopic(const QString& path)
{
    for (const auto& [parts, topic] : optionPageHelpTopics()) {
        QString translated;
        for (const QString& part : parts)
            translated += QCoreApplication::translate("vek::OptionsDialog", part.toUtf8().constData());
        if (translated == path)
            return topic;
    }
    return {};
}

QString MainWindow::windowHelpTopic(const QWidget* widget, bool* found)
{
    if (found)
        *found = true;
    for (const QWidget* p = widget; p; p = p->parentWidget()) {
        if (qobject_cast<const HelpWindow*>(p))
            return {};
        if (const QString t = p->property("helpTopic").toString(); !t.isEmpty())
            return t;
        if (auto* options = qobject_cast<const OptionsDialog*>(p)) {
            // je Seite ein eigener Abschnitt (Kapitel «Optionen im Einzelnen» bzw. Fachkapitel)
            const QString t = optionPageHelpTopic(options->currentPagePath());
            return t.isEmpty() ? QStringLiteral("dlg-options") : t;
        }
        if (const QString t = dialogHelpTopics().value(QString::fromLatin1(p->metaObject()->className())); !t.isEmpty())
            return t;
        if (qobject_cast<const QDialog*>(p) && !p->objectName().isEmpty())
            if (const QString t = dialogHelpTopics().value(p->objectName()); !t.isEmpty())
                return t;
        if (auto* dock = qobject_cast<const QDockWidget*>(p))
            return dockerHelpTopics().value(dock->objectName());
        if (p->isWindow())
            break; // anderes Fenster ohne eigenes Thema
    }
    if (found)
        *found = false;
    return {};
}

QString MainWindow::helpTopic() const
{
    // Dialoge und Andockfenster mit eigener Kennung, sonst das Werkzeug der Zeichenfläche
    QWidget* w = QApplication::focusWidget();
    if (!w)
        w = QApplication::activeModalWidget() ? QApplication::activeModalWidget() : QApplication::activeWindow();
    bool found = false;
    if (const QString t = windowHelpTopic(w, &found); found)
        return t;
    static const QHash<int, QString> tools{
        {int(ToolId::Pick), QStringLiteral("tool-pick")}, {int(ToolId::Shape), QStringLiteral("tool-shape")},
        {int(ToolId::Smear), QStringLiteral("tool-shape")}, {int(ToolId::Smudge), QStringLiteral("tool-shape")},
        {int(ToolId::Roughen), QStringLiteral("tool-shape")}, {int(ToolId::Twirl), QStringLiteral("tool-shape")},
        {int(ToolId::Attract), QStringLiteral("tool-shape")}, {int(ToolId::Repel), QStringLiteral("tool-shape")},
        {int(ToolId::FreeTransform), QStringLiteral("tool-transform")}, {int(ToolId::Crop), QStringLiteral("tool-crop")},
        {int(ToolId::Knife), QStringLiteral("tool-crop")}, {int(ToolId::Eraser), QStringLiteral("tool-crop")},
        {int(ToolId::VirtualDelete), QStringLiteral("tool-crop")}, {int(ToolId::Zoom), QStringLiteral("tool-zoom")},
        {int(ToolId::Pan), QStringLiteral("tool-zoom")}, {int(ToolId::Freehand), QStringLiteral("tool-curve")},
        {int(ToolId::Line), QStringLiteral("tool-curve")}, {int(ToolId::Bezier), QStringLiteral("tool-curve")},
        {int(ToolId::LiveSketch), QStringLiteral("tool-livesketch")},
        {int(ToolId::Rotate3D), QStringLiteral("docker-3d")},
        {int(ToolId::SmartDrawing), QStringLiteral("tool-curve")}, {int(ToolId::Pen), QStringLiteral("tool-curve")},
        {int(ToolId::BSpline), QStringLiteral("tool-curve")}, {int(ToolId::Polyline), QStringLiteral("tool-curve")},
        {int(ToolId::ThreePointCurve), QStringLiteral("tool-curve")}, {int(ToolId::ArtisticMedia), QStringLiteral("tool-artistic")},
        {int(ToolId::Rectangle), QStringLiteral("tool-rectangle")}, {int(ToolId::ThreePointRectangle), QStringLiteral("tool-rectangle")},
        {int(ToolId::Ellipse), QStringLiteral("tool-ellipse")}, {int(ToolId::ThreePointEllipse), QStringLiteral("tool-ellipse")},
        {int(ToolId::Polygon), QStringLiteral("tool-polygon")}, {int(ToolId::Star), QStringLiteral("tool-polygon")},
        {int(ToolId::ComplexStar), QStringLiteral("tool-polygon")}, {int(ToolId::GraphPaper), QStringLiteral("tool-polygon")},
        {int(ToolId::Spiral), QStringLiteral("tool-polygon")}, {int(ToolId::PerfectBasic), QStringLiteral("tool-shapes")},
        {int(ToolId::PerfectArrow), QStringLiteral("tool-shapes")}, {int(ToolId::PerfectFlowchart), QStringLiteral("tool-shapes")},
        {int(ToolId::PerfectBanner), QStringLiteral("tool-shapes")}, {int(ToolId::PerfectCallout), QStringLiteral("tool-shapes")},
        {int(ToolId::Text), QStringLiteral("tool-text")}, {int(ToolId::Table), QStringLiteral("tool-table")},
        {int(ToolId::DimensionParallel), QStringLiteral("tool-dimension")}, {int(ToolId::DimensionHV), QStringLiteral("tool-dimension")},
        {int(ToolId::DimensionAngle), QStringLiteral("tool-dimension")}, {int(ToolId::Connector), QStringLiteral("tool-connector")},
        {int(ToolId::ConnectorAngle), QStringLiteral("tool-connector")}, {int(ToolId::ConnectorRound), QStringLiteral("tool-connector")},
        {int(ToolId::Blend), QStringLiteral("tool-effects")}, {int(ToolId::Contour), QStringLiteral("tool-effects")},
        {int(ToolId::Distort), QStringLiteral("tool-effects")}, {int(ToolId::DropShadow), QStringLiteral("tool-effects")},
        {int(ToolId::BlockShadow), QStringLiteral("tool-effects")}, {int(ToolId::Envelope), QStringLiteral("tool-effects")},
        {int(ToolId::Extrude), QStringLiteral("tool-effects")}, {int(ToolId::Transparency), QStringLiteral("tool-effects")},
        {int(ToolId::Blur), QStringLiteral("tool-effects")}, {int(ToolId::Perspective), QStringLiteral("tool-effects")},
        {int(ToolId::InteractiveFill), QStringLiteral("tool-fill")}, {int(ToolId::Mesh), QStringLiteral("tool-mesh")},
        {int(ToolId::SmartFill), QStringLiteral("tool-smartfill")}, {int(ToolId::ColorPipette), QStringLiteral("tool-eyedropper")},
        {int(ToolId::AttributePipette), QStringLiteral("tool-eyedropper")},
    };
    return m_canvas ? tools.value(int(m_canvas->toolId())) : QString();
}

void MainWindow::startupUpdateCheck()
{
    if (update::questionNeeded()) {
        if (QApplication::activeModalWidget()) {
            QTimer::singleShot(5000, this, &MainWindow::startupUpdateCheck);
            return;
        }
        if (!update::askQuestion(this))
            return;
    }
    if (update::automaticCheck())
        checkForUpdates(false);
}

void MainWindow::checkForUpdates(bool manual)
{
    auto* checker = findChild<UpdateChecker*>();
    if (!checker)
        checker = new UpdateChecker(this);
    checker->check(manual);
}

void MainWindow::onSubWindowActivated(QMdiSubWindow* sub)
{
    auto* window = static_cast<DocumentWindow*>(sub);
    const int index = m_windows.indexOf(window);
    if (m_switching || index < 0 || index == m_editor.activeDocumentIndex())
        return;
    if (DocumentWindow* old = m_windows.value(m_editor.activeDocumentIndex())) {
        m_editor.setViewState(m_canvas->viewState());
        old->setSnapshot(m_canvasArea->grab());
    }
    m_editor.activateDocument(index);
    attachCanvas(window);
    m_canvas->setViewState(m_editor.viewState());
    updateTitle();
}

void MainWindow::showDocument(std::unique_ptr<Document> doc, const QString& path)
{
    ++m_documentsShown; // neu angelegt oder geöffnet (withPerspectiveQuestion)
    if (m_simpleHints)
        m_simpleHints->maybeShow(); // «Einfach»: Hinweise beim ersten Mal (kurz danach, nach der Frage nach der Perspektive)
    // Ein neues oder geöffnetes Dokument beendet den Startbereich
    const auto reveal = qScopeGuard([this] { setDocumentless(false); });
    // Ein unberührtes, leeres Dokument wird ersetzt statt ein weiteres Fenster zu öffnen
    auto untouched = [](const Document& d) {
        for (int i = -1; i < d.pageCount(); ++i) {
            const Page& page = i < 0 ? d.masterPage() : d.page(i);
            for (int l = 0; l < page.childCount(); ++l)
                if (page.child(l)->childCount() > 0)
                    return false;
        }
        return !d.isModified();
    };
    if (m_editor.filePath().isEmpty() && untouched(m_editor.document())) {
        m_editor.setDocument(std::move(doc), path);
        if (QMdiSubWindow* window = m_windows.value(m_editor.activeDocumentIndex()))
            window->setProperty("sourceName", QVariant());
        return;
    }
    DocumentWindow* old = m_windows.value(m_editor.activeDocumentIndex());
    const bool maximized = !old || old->isMaximized();
    if (old) {
        m_editor.setViewState(m_canvas->viewState());
        old->setSnapshot(m_canvasArea->grab());
    }
    m_switching = true;
    m_editor.addDocument(std::move(doc), path);
    auto* window = new DocumentWindow([this](DocumentWindow* w) { return closeDocumentWindow(w); });
    m_windows.append(window);
    m_mdi->addSubWindow(window);
    attachCanvas(window);
    if (maximized) {
        window->showMaximized();
    } else {
        window->resize(old->size());
        window->show();
    }
    m_mdi->setActiveSubWindow(window);
    m_switching = false;
    updateTitle();
}

bool MainWindow::closeDocumentWindow(DocumentWindow* window)
{
    if (!window)
        return false;
    if (m_mdi->activeSubWindow() != window)
        m_mdi->setActiveSubWindow(window);
    if (!maybeSave())
        return false;
    releaseRemote(m_editor.filePath());
    if (m_windows.size() == 1) {
        // Das letzte Dokument: der Editor behält ein ruhendes leeres Dokument, gezeigt wird der Startbereich
        // (ROKA 30.11.: das letzte Dokument liess sich nicht schliessen)
        m_editor.closeActiveDocument();
        setDocumentless(true);
        updateTitle();
        return true;
    }
    const bool maximized = window->isMaximized();
    m_switching = true;
    const int index = m_windows.indexOf(window);
    m_editor.closeActiveDocument();
    m_windows.removeAt(index);
    DocumentWindow* next = m_windows[m_editor.activeDocumentIndex()];
    attachCanvas(next);
    m_mdi->removeSubWindow(window);
    window->deleteLater();
    if (maximized)
        next->showMaximized();
    m_mdi->setActiveSubWindow(next);
    m_canvas->setViewState(m_editor.viewState());
    m_switching = false;
    updateTitle();
    return true;
}

bool MainWindow::closeAllDocuments()
{
    while (m_windows.size() > 1)
        if (!closeDocumentWindow(m_windows.value(m_editor.activeDocumentIndex())))
            return false;
    return closeDocumentWindow(m_windows.first());
}

void MainWindow::showEvent(QShowEvent* e)
{
    QMainWindow::showEvent(e);
    if (m_fittedToScreen || isMaximized() || isFullScreen())
        return;
    m_fittedToScreen = true;
    // Gespeicherte Grösse von einem grösseren Bildschirm: Fenster samt Rahmen in den freien Bereich
    // holen, sonst ist die Titelleiste ausserhalb und das Fenster lässt sich oben nicht mehr fassen
    const QRect avail = screen()->availableGeometry();
    const QRect frame = frameGeometry();
    const QSize border = frame.size() - size();
    const QSize fitted(std::min(width(), avail.width() - border.width()), std::min(height(), avail.height() - border.height()));
    if (fitted != size())
        resize(fitted.expandedTo(minimumSizeHint()));
    const QRect now = frameGeometry();
    const int x = std::clamp(now.x(), avail.left(), std::max(avail.left(), avail.right() + 1 - now.width()));
    const int y = std::clamp(now.y(), avail.top(), std::max(avail.top(), avail.bottom() + 1 - now.height()));
    if (x != now.x() || y != now.y())
        move(x, y);
}

QMenu* MainWindow::createPopupMenu()
{
    QMenu* menu = QMainWindow::createPopupMenu();
    if (!menu)
        menu = new QMenu(this);
    if (m_simpleSidebar) // Seitenleiste von «Einfach»: gehört zur Perspektive, nicht abschaltbar
        menu->removeAction(m_simpleSidebar->toggleViewAction());
    menu->addSeparator();
    menu->addAction(icon(QStringLiteral("toolbar-new")), tr("Neue Symbolleiste …"), this, [this] {
        OptionsDialog dialog(m_editor, this, this);
        dialog.selectPage(tr("Arbeitsbereich/Anpassung/Befehlsleisten"));
        QTimer::singleShot(0, &dialog, [&dialog] {
            if (auto* add = dialog.findChild<QPushButton*>(QStringLiteral("customBarNew")))
                add->click();
        });
        dialog.exec();
    });
    menu->addAction(icon(QStringLiteral("toolbar-customize")), tr("Anpassen …"), this, [this] {
        OptionsDialog dialog(m_editor, this, this);
        dialog.selectPage(tr("Arbeitsbereich/Anpassung/Befehle"));
        dialog.exec();
    });
    return menu;
}

void MainWindow::closeEvent(QCloseEvent* e)
{
    // Optionen offen (nicht modal, Hauptfenster gesperrt): erst die Optionen schliessen
    if (m_customBars && m_customBars->customizing()) {
        e->ignore();
        return;
    }
    // Jedes geänderte Dokument nach vorne holen und fragen
    for (DocumentWindow* window : std::as_const(m_windows)) {
        const int index = m_windows.indexOf(window);
        if (!m_editor.documentAt(index).isModified())
            continue;
        m_mdi->setActiveSubWindow(window);
        if (!maybeSave()) {
            e->ignore();
            return;
        }
    }
    QSettings settings;
    settings.setValue(QStringLiteral("window/geometry"), saveGeometry());
    settings.setValue(QStringLiteral("bake/steps"), m_editor.shapeDefaults().blurSteps);
    settings.setValue(QStringLiteral("bake/bands"), m_editor.shapeDefaults().blurBands);
    // Perspektive und Lage je Perspektive (ohne Dokument die eigentliche Lage, nicht die der Startseite); window/state
    // behält die Lage von «Fortgeschritten» für ältere Versionen
    m_perspectives->saveSettings();
    // Sperren im Wiki/SharePoint freigeben
    for (const QString& path : m_remote.keys())
        releaseRemote(path);
    e->accept();
}

void MainWindow::insertQrCode()
{
    QrCodeObject sample;
    QrCodeDialog dialog(sample, true, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    auto code = std::make_unique<QrCodeObject>();
    dialog.applyTo(*code);
    const QPointF c = QRectF(QPointF(0, 0), m_editor.currentPage().size()).center();
    code->setTransform(QTransform::fromTranslate(c.x() - code->size().width() / 2.0, c.y() - code->size().height() / 2.0));
    m_editor.addObject(std::move(code), tr("QR-Code einfügen"));
}

QPointF MainWindow::visiblePageCenter() const
{
    const QRectF page(QPointF(0, 0), m_editor.currentPage().size());
    bool invertible = false;
    const QTransform toDoc = m_canvas->viewTransform().inverted(&invertible);
    if (!invertible || !m_canvas->isVisible())
        return page.center();
    const QRectF visible = toDoc.mapRect(QRectF(m_canvas->rect())).intersected(page);
    // Fast nichts von der Seite zu sehen: dann ihre Mitte
    return visible.width() < page.width() * 0.2 || visible.height() < page.height() * 0.2 ? page.center() : visible.center();
}

NodeId MainWindow::insertChart(int kind)
{
    if (kind < 0 || kind >= chart::kKindCount || m_editor.activeLayer() == InvalidNodeId)
        return InvalidNodeId;
    if (m_canvas->toolId() != ToolId::Pick)
        m_canvas->setTool(ToolId::Pick);
    std::unique_ptr<ChartObject> c = chartui::newChart(m_editor, chart::Kind(kind));
    const QPointF at = chartCenter(c->size());
    return m_editor.insertCentered(std::move(c), at, tr("Diagramm einfügen"));
}

QPointF MainWindow::chartCenter(const QSizeF& size) const
{
    // Mitte des sichtbaren Teils der Seite, aber so, dass das Diagramm ganz auf der Seite liegt (wenn es passt)
    const QSizeF page = m_editor.currentPage().size();
    QPointF c = visiblePageCenter();
    if (page.width() >= size.width())
        c.setX(std::clamp(c.x(), size.width() / 2.0, page.width() - size.width() / 2.0));
    if (page.height() >= size.height())
        c.setY(std::clamp(c.y(), size.height() / 2.0, page.height() - size.height() / 2.0));
    return c;
}

void MainWindow::insertChartDialog()
{
    if (m_editor.activeLayer() == InvalidNodeId)
        return;
    std::unique_ptr<ChartObject> sample = chartui::newChart(m_editor, chart::Kind::Column);
    ChartDialog dialog(m_editor, *sample, true, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    // Grösse und Vorgaben der gewählten Art, Daten und Aussehen aus dem Dialog
    std::unique_ptr<ChartObject> c = chartui::newChart(m_editor, dialog.chart().kind());
    dialog.applyTo(*c);
    if (m_canvas->toolId() != ToolId::Pick)
        m_canvas->setTool(ToolId::Pick);
    const QPointF at = chartCenter(c->size());
    m_editor.insertCentered(std::move(c), at, tr("Diagramm einfügen"));
}

void MainWindow::editChart(NodeId id)
{
    const auto* c = node_cast<ChartObject>(m_editor.document().find(id));
    if (!c || m_editor.isLocked(id))
        return;
    ChartDialog dialog(m_editor, *c, false, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    m_editor.modifyObject(id, [&dialog](DrawObject& o) {
        if (auto* target = node_cast<ChartObject>(&o))
            dialog.applyTo(*target);
    }, tr("Diagrammdaten bearbeiten"));
}

void MainWindow::blendAlongPath()
{
    // Überblendung und Pfad ausgewählt: gleich anhängen; nur die Überblendung: Pfad anklicken lassen
    const QList<const DrawObject*> sel = m_editor.selectedObjects();
    const DrawObject* blend = nullptr;
    const DrawObject* guide = nullptr;
    for (const DrawObject* o : sel)
        (node_cast<BlendObject>(o) && !blend ? blend : guide) = o;
    if (!blend || sel.size() > 2) {
        statusBar()->showMessage(tr("Zuerst eine Überblendung auswählen"), 6000);
        return;
    }
    if (guide) {
        m_editor.blendAlongPath(blend->id(), guide->id());
        return;
    }
    const NodeId id = blend->id();
    m_canvas->setTool(ToolId::Pick);
    m_canvas->pickTool().beginPickTarget([this, id](NodeId path) { m_editor.blendAlongPath(id, path); });
    statusBar()->showMessage(tr("Pfad anklicken, an dem die Überblendung entlang laufen soll"), 8000);
}

void MainWindow::editObject(NodeId id)
{
    const Node* object = m_editor.document().find(id);
    if (node_cast<PlacedPageObject>(object))
        editPlacedPageSource(id);
    else if (node_cast<QrBillObject>(object))
        editQrBill(id);
    else if (node_cast<ChartObject>(object))
        editChart(id);
    else if (node_cast<ImageObject>(object)) {
        m_editor.setSelection({id});
        editBitmap();
    } else
        editQrCode(id);
}

namespace {

// Sprache der aktuellen Seite (mehrsprachige Dokumente), sonst die Oberflächensprache
QString billPageLanguage(const Editor& editor)
{
    const QString language = editor.document().languageOf(editor.currentPage());
    return language.isEmpty() ? templatefields::fallbackLanguage() : language;
}

} // namespace

void MainWindow::openQrBillOptions(QWidget* parent)
{
    // Über dem QR-Rechnungs-Dialog: modal, direkt auf der Seite Global > QR-Rechnung
    OptionsDialog options(m_editor, this, parent);
    options.selectPage(OptionsDialog::qrBillPagePath());
    options.exec();
}

void MainWindow::insertQrBill()
{
    QrBillObject sample;
    // Vorgaben aus Extras › Optionen › Global › QR-Rechnung: Zahlungsempfänger, sobald eingetragen; Währung, Sprache;
    // eine QR-IBAN verlangt die QR-Referenz
    const Options& o = Options::instance();
    const qrbill::Creditor creditor = qrbill::optionsCreditor();
    sample.setCreditorFromOptions(!creditor.isEmpty());
    sample.setCurrency(o.integer(QStringLiteral("global/qrbill/currency")) == 1 ? QStringLiteral("EUR") : QStringLiteral("CHF"));
    sample.setLanguage(qrbill::languages().value(o.integer(QStringLiteral("global/qrbill/language")) - 1));
    if (const QString iban = qrbill::compact(creditor.account); qrbill::isValidIban(iban) && qrbill::isQrIban(iban))
        sample.setReferenceType(qrbill::Reference::Qr);
    QrBillDialog dialog(sample, m_editor.document(), billPageLanguage(m_editor), true, this);
    dialog.setOptionsOpener([this, &dialog] { openQrBillOptions(&dialog); });
    if (dialog.exec() != QDialog::Accepted)
        return;
    auto bill = std::make_unique<QrBillObject>();
    dialog.applyTo(*bill);
    // Zahlteil mit Empfangsschein gehört an den unteren Rand der Rechnung
    const QSizeF page = m_editor.currentPage().size();
    bill->setTransform(QTransform::fromTranslate((page.width() - QrBillObject::kWidth) / 2.0, page.height() - QrBillObject::kHeight));
    m_editor.addObject(std::move(bill), tr("QR-Rechnung einfügen"));
}

void MainWindow::editQrBill(NodeId id)
{
    const auto* bill = node_cast<QrBillObject>(m_editor.document().find(id));
    if (!bill)
        return;
    QrBillDialog dialog(*bill, m_editor.document(), billPageLanguage(m_editor), false, this);
    dialog.setOptionsOpener([this, &dialog] { openQrBillOptions(&dialog); });
    if (dialog.exec() != QDialog::Accepted)
        return;
    m_editor.modifyObject(id, [&dialog](DrawObject& o) {
        if (auto* target = node_cast<QrBillObject>(&o))
            dialog.applyTo(*target);
    }, tr("QR-Rechnung bearbeiten"));
}

void MainWindow::editQrCode(NodeId id)
{
    const auto* code = node_cast<QrCodeObject>(m_editor.document().find(id));
    if (!code)
        return;
    QrCodeDialog dialog(*code, false, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    m_editor.modifyObject(id, [&dialog](DrawObject& o) {
        if (auto* target = node_cast<QrCodeObject>(&o))
            dialog.applyTo(*target);
    }, tr("QR-Code bearbeiten"));
}

} // namespace vek
