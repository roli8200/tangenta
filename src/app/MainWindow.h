#pragma once

#include "Editor.h"

#include "PdfSettings.h"

#include <optional>

#include <QMainWindow>
#include <QPointer>

#include <functional>

class QAction;
class QComboBox;
class QDockWidget;
class QLabel;
class QMdiArea;
class QMdiSubWindow;
class QMenu;
class QProgressBar;
class QScrollBar;
class QTabBar;
class QToolBar;
class QToolButton;

class QFileSystemWatcher;

namespace vek {

// Markierter Zellbereich für Tabellenbefehle (wie TableObject::Range)
struct TableRange {
    int row0 = 0, col0 = 0, row1 = 0, col1 = 0;
};

class Canvas;
class DocumentWindow;
class PagesDocker;
class Ruler;
class RulerCorner;
class StyleIndicator;
enum class ToolId;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    // Startparameter --mcp[=PORT]: MCP-Schnittstelle für externe Programme einschalten
    void enableMcp(int port);
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    bool openFile(const QString& path);
    // Filter für Datei/Öffnen: eigene Dokumente, Fremdformate (CDR, PDF, AI, SVG …) und Bilder
    static QString openFilter();
    // Optionen > Allgemein > "Beim Starten von TANGENTA" (nur ohne Datei in der Befehlszeile)
    void applyStartup();
    // Hilfe > Nach neuer Version suchen (manual) bzw. beim Start (still, nur bei neuer Version)
    void checkForUpdates(bool manual);
    // Hilfe (F1): Kennung der Stelle, die zum Fenster mit dem Fokus passt (Dialog, Andockfenster, Werkzeug)
    QString helpTopic() const;
    void showHelp(const QString& topic);
    // Neues Dokument mit Seitengrösse/Seitenzahl (Dialog "Neues Dokument erstellen" je nach Option)
    // multiPageView: Mehrseitenansicht (Dialog "Neues Dokument")
    void createDocument(const QSizeF& pageSize, int pages, bool multiPageView = false);
    // Kontextmenü einer Seite (Register, Seitenname in der Mehrseitenansicht)
    void showPageContextMenu(int index, const QPoint& globalPos);
    Canvas* canvas() const { return m_canvas; }

protected:
    void closeEvent(QCloseEvent* e) override;
    // Kontextmenü der Leisten: Leisten ein/aus, dazu eigene Symbolleiste anlegen und Anpassen
    QMenu* createPopupMenu() override;

private:
    void runCutoutAssistant();

protected:
    void showEvent(QShowEvent* e) override;

private:
    QWidget* createCanvasArea();
    QWidget* createPageNavigator();
    void createMenusAndToolbars();
    void createToolbox();
    void createDockers();
    QDockWidget* addDocker(const QString& title, const QString& objectName, QWidget* content);
    void rebuildPageTabs();
    void updateActions();
    void updateTitle();
    void updateStatus();
    void updateZoomCombo();
    bool maybeSave();
    bool save();
    bool saveAs();
    void newDocument();
    void open();
    // MDI: jedes offene Dokument hat ein eigenes Fenster im Arbeitsbereich. Die Zeichenfläche
    // (mit Linealen und Seitennavigation) wandert ins aktive Fenster, die übrigen zeigen ein
    // Standbild ihrer letzten Ansicht. Fensterreihenfolge = Dokumentreihenfolge im Editor.
    void showDocument(std::unique_ptr<Document> doc, const QString& path);
    void onSubWindowActivated(QMdiSubWindow* sub);
    void attachCanvas(DocumentWindow* window);
    bool closeDocumentWindow(DocumentWindow* window);
    bool closeAllDocuments();
    void fillWindowMenu();
    QMdiArea* m_mdi = nullptr;
    QWidget* m_canvasArea = nullptr;
    QList<DocumentWindow*> m_windows;
    QMenu* m_windowMenu = nullptr;
    QList<QAction*> m_windowCommands; // nullptr = Trennlinie
    bool m_switching = false;
    void importFiles();
    // Bilder und Vektorgrafik aus Dateien in das aktive Dokument
    void importPaths(const QStringList& paths);
    // Tabellen (CSV, Excel, Calc): importieren oder verknüpfen; verknüpfte Dateien beobachten
    void importSpreadsheet(const QString& path);
    void watchTableLinks();
    void refreshTableLink(const QString& path);
    void import3DModels();
    // Zwischenablage: eigenes Format plus SVG, PNG/Bitmap und Text für andere Programme
    void copyToClipboard(bool cut);
    // format leer = bestes vorhandenes Format (eigenes, Dateien, SVG, Bild, Text)
    bool pasteFromClipboard(const QString& format = QString());
    void pasteSpecial();
    void searchImages();
    void exportFile();
    bool exportGlyph(const QString& path);
    void sharePdf();
    bool writePdf(const QString& path, const PdfSettings& settings);
    void showAlignDialog(int tab);
    // QR-Code: neu auf die Seitenmitte bzw. bestehenden im Dialog bearbeiten
    void insertQrCode();
    void editQrCode(NodeId id);
    void blendAlongPath();
    class AlignDialog* m_alignDialog = nullptr;
    class TransformDocker* m_transformDocker = nullptr;
    QDockWidget* m_transformDock = nullptr;
    void showTransformDocker(int page);
    QDockWidget* m_propertiesDock = nullptr;
    QDockWidget* m_symbolDock = nullptr;
    void multiDuplicate();
    void copyPropertiesDialog();
    void findObjectsDialog();
    void replaceTextDialog();
    void lensDialog();
    void editOutlinePen();
    // Vektorformate (SVG, DXF, PDF, AI, EPS): importieren bzw. als neues Dokument öffnen
    static QStringList vectorImportSuffixes();
    // at: abgelegt an dieser Stelle der Seite (Ziehen und Ablegen)
    bool importVectorFile(const QString& path, bool asNewDocument, std::optional<QPointF> at = std::nullopt);
    // Welche Seiten einer mehrseitigen Datei importieren (1-basiert, von/bis); nullopt = Abbrechen
    std::optional<std::pair<int, int>> askImportPages(const QString& path, int count);
    void editPatternFill(PatternFill::Kind kind);
    void showFullPreview(bool selectedOnly);
    void createTableMenu();
    void addBitmapCommands(QMenu* bitmaps);
    // Bitmap-Effekt aus fx::definitions() ins Menü; an Bitmaps destruktiv, sonst Effektstapel
    QAction* addBitmapEffectAction(QMenu* menu, const QString& id);
    void runBitmapEffect(const QString& id);
    void convertToBitmap();
    // Tabellenbefehl auf die bearbeitete bzw. ausgewählte Tabelle mit dem markierten Bereich
    void tableCommand(const QString& label, const std::function<void(class TableObject&, const struct TableRange&)>& fn);
    void bevelDialog();
    class ScriptDocker* m_scriptDocker = nullptr;
    QDockWidget* m_scriptDock = nullptr;
    QDockWidget* m_aiDock = nullptr;
    class AiPanel* m_aiPanel = nullptr;
    class LensDocker* m_lensDocker = nullptr;
    QDockWidget* m_lensDock = nullptr;
    class EnvelopeDocker* m_envelopeDocker = nullptr;
    QDockWidget* m_envelopeDock = nullptr;
    QDockWidget* m_cornersDock = nullptr;
    QDockWidget* m_textPropsDock = nullptr;
    QAction* m_insertPageNumberField = nullptr;
    QAction* m_insertPageCountField = nullptr;
    QDockWidget* m_stylesDock = nullptr;
    QDockWidget* m_pathEffectsDock = nullptr;
    QDockWidget* m_3dDock = nullptr;
    class ExternalMcp* m_externalMcp = nullptr;
    class BitmapEffectsDocker* m_fxDocker = nullptr;
    QDockWidget* m_fxDock = nullptr;
    class MediaDocker* m_mediaDocker = nullptr;
    QDockWidget* m_mediaDock = nullptr;
    class PagesDocker* m_pagesDocker = nullptr;
    QDockWidget* m_pagesDock = nullptr;
public:
    LensDocker* lensDocker() const { return m_lensDocker; }
    EnvelopeDocker* envelopeDocker() const { return m_envelopeDocker; }
    PagesDocker* pagesDocker() const { return m_pagesDocker; }
    BitmapEffectsDocker* bitmapEffectsDocker() const { return m_fxDocker; }
    MediaDocker* mediaDocker() const { return m_mediaDocker; }
private:
    void rememberLastFile(const QString& path);
    void forgetRecentFile(const QString& path);
public:
    // Zuletzt geöffnete Zeichnungen (QSettings files/recent), neueste zuerst
    static QStringList recentFiles();
private:
    // Optionen > Global > Filter > Verknüpfen (Windows, Benutzer-Registry)
    void registerFileTypes(const QStringList& suffixes);
    void publishHtml();
    void printDocument();
    void printPreview();
    QList<int> allPages() const;
    // Bitmaps: vektorisieren (quick = Blitzvektorisierung ohne Dialog)
    void traceImage(int preset, bool quick);
    void editBitmap();
    // Bitmaps > Mittellinienvektorisierung: Strichzeichnung zu offenen Linien
    void traceCenterline();
    // Effekt auf das ausgewählte Bild: direkt (fn) oder über einen Dialog
    void applyImageEffect(const QString& label, const std::function<QImage(const QImage&)>& fn);
    void runImageDialog(const QString& label, class ImagePreviewDialog& dialog);
    QList<QAction*> m_bitmapActions; // nur mit einem ausgewählten Bild
    QList<QAction*> m_fxActions;     // Bitmap-Effekte: Bild (destruktiv) oder beliebige Objekte (Effektstapel)
    void deleteSelectionOrGuide();
    void showGuideContextMenu(int index, const QPoint& globalPos);
    void showBaselineContextMenu(int index, const QPoint& globalPos);
    // Kontextmenü auf Objekten
    void showObjectContextMenu(const QPoint& globalPos);
    // Oberflächengrösse geändert: Neustart anbieten
    // Fragt nach einem Neustart; leer = Text für die Oberflächengrösse
    void offerRestart(const QString& title = QString(), const QString& question = QString());
    void editUniformFill();
    void editFountainFill();
    void editOutlineColor();
    // Optionen (Extras > Optionen) auf Fenster, Zeichenfläche und Werkzeuge übertragen
    void applyOptions();
    void applyShortcuts();
    void autosave();
    void autosaveDocument(Document& document, const QString& filePath);
    void openOptions();
    QToolButton* flyoutButton(QToolBar* bar, const QString& iconName, const QString& tooltip,
                              const QList<QAction*>& actions);

    Editor m_editor;
    Canvas* m_canvas = nullptr;
    Ruler* m_hRuler = nullptr;
    Ruler* m_vRuler = nullptr;
    RulerCorner* m_rulerCorner = nullptr;
    // Rollbalken der Zeichenfläche (ROKA 27.11.: fehlten, nur die Lineale waren da)
    QScrollBar* m_hScroll = nullptr;
    QScrollBar* m_vScroll = nullptr;
    void syncScrollBars();
    QTabBar* m_pageTabs = nullptr;
    QLabel* m_pageLabel = nullptr;
    QLabel* m_positionLabel = nullptr;
    QLabel* m_infoLabel = nullptr;
    // Fortschritt langer Vorgänge unten rechts (busy::Scope)
    QLabel* m_busyLabel = nullptr;
    QProgressBar* m_busyBar = nullptr;
    StyleIndicator* m_styleIndicator = nullptr;
    QComboBox* m_zoomCombo = nullptr;
    QMenu* m_dockerMenu = nullptr;
    QAction* m_rulersAction = nullptr;
    QAction* m_guidesAction = nullptr;
    QList<QAction*> m_snapActions; // Hilfslinien, Objekte, Seite
    QPointer<QToolBar> m_standardBar;
    QToolBar* m_propertyBar = nullptr;
    QToolBar* m_toolbox = nullptr;
    class CustomToolbars* m_customBars = nullptr;
    class QTimer* m_autosaveTimer = nullptr;
    class QObject* m_tooltipFilter = nullptr;
    QDockWidget* m_firstDocker = nullptr;

    QAction* m_undo = nullptr;
    QAction* m_redo = nullptr;
    QAction* m_paste = nullptr;
    QAction* m_pasteSpecial = nullptr;
    QHash<int, QAction*> m_toolActions;
    QMenu* m_toolCommands = nullptr; // Werkzeuge als Befehle (nicht in der Menüleiste), Tastaturbefehle frei belegbar
    QList<QAction*> m_selectionActions;
    // Objektbefehle, die je nach Auswahl ein- oder ausgeschaltet werden
    QAction* m_cut = nullptr;
    QAction* m_copy = nullptr;
    QAction* m_delete = nullptr;
    QAction* m_toCurves = nullptr;
    bool m_fittedToScreen = false;
    QAction* m_group = nullptr;
    QAction* m_ungroup = nullptr;
    QAction* m_combine = nullptr;
    QAction* m_breakApart = nullptr;
    QAction* m_lock = nullptr;
    QAction* m_unlock = nullptr;
    QAction* m_wrapText = nullptr;
    QAction* m_breakConnector = nullptr;
    QAction* m_linkText = nullptr;
    QAction* m_unlinkText = nullptr;
    QMenu* m_arrangeMenu = nullptr;
    QHash<int, QAction*> m_arrangeActions; // Editor::Arrange
    QHash<int, QAction*> m_shapeActions;   // Objekt > Formen
    QDockWidget* m_shapingDock = nullptr;
    QList<QAction*> m_placeActions;        // Vor..., Hinter...
    QList<QAction*> m_fillActions;
    QList<QAction*> m_outlineActions;
    QFileSystemWatcher* m_linkWatcher = nullptr;
};

} // namespace vek
