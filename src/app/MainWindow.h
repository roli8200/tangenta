#pragma once

#include "Editor.h"

#include "PdfSettings.h"

#include <optional>

#include <QMainWindow>
#include <QPointer>

#include <functional>
#include <memory>

class QAction;
class QComboBox;
class QDockWidget;
class QLabel;
class QMdiArea;
class QMdiSubWindow;
class QMenu;
class QMimeData;
class QStackedWidget;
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

class BusySpinner;
class BusyStripe;
class Canvas;
class LanguageBar;
class PageTranslator;
namespace busy {
class Scope;
}
class DocumentWindow;
class StartPanel;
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
    // Dokument aus Wiki/SharePoint/WebDAV bearbeiten (ROKA 03.12.): Link tangenta:ofe|u|<Adresse> oder Adresse
    bool openRemote(const QString& link);
    // Zum Dokument mit dieser Datei (Zwischenspeicher) gehörende Fernverbindung, sonst nullptr
    class RemoteDocument* remoteFor(const QString& localPath) const { return m_remote.value(localPath); }
    // Filter für Datei/Öffnen: eigene Dokumente, Fremdformate (CDR, PDF, AI, SVG …) und Bilder
    static QString openFilter();
    // Optionen > Allgemein > "Beim Starten von TANGENTA" (nur ohne Datei in der Befehlszeile)
    void applyStartup();
    // Vor dem ersten Zeigen des Fensters: mit Datei (Doppelklick im Explorer, «Letztes Dokument öffnen») gleich die
    // Ladeanzeige statt einer leeren Seite, bei «Begrüssungsbildschirm»/«Nichts» der Startbereich ohne Dokument.
    // Gibt die Datei zurück, die danach mit openFile zu öffnen ist (leer: applyStartup aufrufen).
    QString prepareStartup(const QString& fileFromCommandLine);
    // Arbeitsbereich ohne Dokument (Startbereich); jedes neue oder geöffnete Dokument beendet ihn
    void setDocumentless(bool on);
    bool isDocumentless() const { return m_documentless; }
    // Hilfe > Nach neuer Version suchen (manual) bzw. beim Start (still, nur bei neuer Version)
    void checkForUpdates(bool manual);
    // Hilfe (F1): Kennung der Stelle, die zum Fenster mit dem Fokus passt (Dialog, Andockfenster, Werkzeug)
    QString helpTopic() const;
    void showHelp(const QString& topic);
    // Neues Dokument mit Seitengrösse/Seitenzahl (Dialog "Neues Dokument erstellen" je nach Option)
    // multiPageView: Mehrseitenansicht (Dialog "Neues Dokument")
    void createDocument(const QSizeF& pageSize, int pages, bool multiPageView = false, bool bookView = false);
    // Bitmaps > Bild mit KI erweitern …
    void expandImageWithAi();
    // Bitmaps > Künstlerische Striche > Mit KI zeichnen lassen …
    void drawWithAi();
    // Kontextmenü einer Seite (Register, Seitenname in der Mehrseitenansicht)
    void showPageContextMenu(int index, const QPoint& globalPos);
    Canvas* canvas() const { return m_canvas; }
    // Name des aktiven Dokuments ohne Endung für Titel, Speichern und Export: Dateiname, bei einem geöffneten
    // Fremdformat (PDF, SVG …) dessen Name, sonst «Unbenannt»
    QString documentBaseName() const;
    // Vorlagen (.vte): neues Dokument aus einer Vorlage (Dateiwahl im Vorlagenordner); Dokument als Vorlage speichern
    // (eine Kopie: das Dokument selbst behält Namen und Zustand)
    void newFromTemplate();
    bool saveAsTemplate(const QString& path = QString());
    static QString templateFolder();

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
    // ask: Dialog «Neues Dokument erstellen» auch dann, wenn er in den Optionen aus ist (Startseite)
    void newDocument(bool ask = false);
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
    // Zellen aus Excel/Calc: in die bearbeitete bzw. markierte Tabelle (nur Werte) oder als neue Tabelle (Dialog);
    // false = nur eine Zelle und keine Tabelle (dann als Text)
    bool pasteCells(const QMimeData* mime);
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
    // Menü «Einfügen» beim Schreiben (Text-Menü und Kontextmenü des Textwerkzeugs)
    void fillTextInsertMenu(QMenu* menu);
    // Text zum Einfügen bereitmachen: beim Schreiben nichts tun, ausgewählten Text öffnen (Ende), sonst neuer Text (allowNew)
    bool prepareTextInsertion(bool allowNew);
    void showTableOfContentsDialog();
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
    QDockWidget* m_adjustDock = nullptr;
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
    // Windows: Link-Protokoll «tangenta:» für den Benutzer eintragen (Wiki-Knopf «In TANGENTA bearbeiten»)
    void registerUrlProtocol();
    void registerThumbnailHandler();
    QByteArray explorerThumbnail() const;
    void openFromAddress();
    void releaseRemote(const QString& localPath);
    QHash<QString, class RemoteDocument*> m_remote;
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
    // Fortschritt langer Vorgänge unten rechts (busy::Scope): farbiges Feld mit Text und Balken, dazu die Sanduhr
    QWidget* m_busyPanel = nullptr;
    BusySpinner* m_busySpinner = nullptr;
    QLabel* m_busyLabel = nullptr;
    BusyStripe* m_busyBar = nullptr;
    bool m_busyBlocking = false;
    bool m_busyBackground = false;
    bool m_busyBackgroundDue = false; // Hintergrundarbeit erst nach kurzer Zeit zeigen (kein Flackern)
    QString m_busyBlockingText;
    QString m_busyBackgroundText;
    class QTimer* m_busyDelay = nullptr;
    int m_busyCursor = -1; // gesetzte Qt::CursorShape, -1 = keine
    void refreshBusy();
    void setBusyCursor(int shape);
    // Hält die Sanduhr, bis die Zeichenfläche das neue Dokument einmal gezeichnet hat (Bilder werden erst dann dekodiert)
    void holdBusyUntilPainted(const QString& what);
    // Ohne Dokument: Startbereich statt Fenster, Befehle und Leisten, die ein Dokument brauchen, gesperrt
    QStackedWidget* m_workspace = nullptr;
    StartPanel* m_startPanel = nullptr;
    bool m_documentless = false;
    QList<QPointer<QAction>> m_lockedActions;
    QList<QPointer<QWidget>> m_lockedWidgets;
    // Lage der Leisten und Andockfenster vor dem Startbereich (sie sind dort ausgeblendet; beim Beenden gespeichert)
    QByteArray m_stateBeforeDocumentless;
    // ohne Dokument: Leisten (ausser Standard) und Andockfenster ausblenden
    void hideForDocumentless();
    void lockForDocumentless();
    // Mehrsprachige Dokumente (ROKA 30.11.): Sprachleiste über dem Lineal (A), kompakte Wahl neben den Seitenreitern
    // (C), Layout > Sprachen, Übersetzen mit der KI Seite für Seite, Sprachen nebeneinander (D)
    LanguageBar* m_languageBar = nullptr;
    class LanguagePicker* m_languageButton = nullptr;
    QMenu* m_languageMenu = nullptr;
    PageTranslator* m_translator = nullptr;
    QList<int> m_translateQueue;
    QString m_translateLanguage;
    int m_translateIndex = -1;
    int m_translateTotal = 0;
    bool m_translateRefresh = false;
    bool m_translateWhole = false; // ganze Seite neu (sonst bei veralteten Seiten nur Geändertes)
    std::optional<std::size_t> m_translateMark; // Übernehmen + Übersetzen = ein Rückgängig-Schritt
    std::unique_ptr<busy::Scope> m_translateBusy;
    void syncLanguageUi();
    // Rechtschreibung in der Sprache der angezeigten Fassung (einsprachig: Sprache aus den Optionen)
    void syncSpellLanguage();
    QString m_spellOptionLanguage;
    void fillLanguageMenu(QMenu* menu);
    void addLanguage();
    void removeLanguage(const QString& code);
    void setCompareLanguage(const QString& code);
    void startTranslation(const QList<int>& pages);
    void translateNext();
    void stopTranslation(const QString& message);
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
    QAction* m_documentPaletteAction = nullptr;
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
