#pragma once

#include "Editor.h"

#include "PdfSettings.h"
#include "Perspective.h"
#include "Project.h"

#include <optional>

#include <QHash>
#include <QJsonObject>
#include <QMainWindow>
#include <QPointer>
#include <QSet>
#include <QStringList>

#include <functional>
#include <memory>

class QAction;
class QComboBox;
class QDockWidget;
class QScrollArea;
class QSplitter;
class QTimer;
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

namespace labelfill {
struct Table;
struct Settings;
}
class BusySpinner;
class CiNoticeBar;
class ProjectDocker;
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
class SimpleImageTools;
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
    // Beim Start (main.cpp): ohne Wahl beim Installieren einmal fragen «Automatisch nach neuen Versionen suchen?»
    // (nicht über einem anderen Dialog, sonst später), dann suchen, wenn eingeschaltet (UpdateCheck.h)
    void startupUpdateCheck();
    // Hilfe (F1): Kennung der Stelle, die zum Fenster mit dem Fokus passt (Dialog, Andockfenster, Werkzeug)
    QString helpTopic() const;
    void showHelp(const QString& topic);
    // Kennung des Dialogs bzw. Andockfensters, zu dem widget gehört («?»-Knopf); found = false: keine eigene
    static QString windowHelpTopic(const QWidget* widget, bool* found = nullptr);
    // Die Tabellen dazu: Dialogklasse (ad-hoc-Dialoge: objectName) bzw. Name des Andockfensters -> Kennung
    static const QHash<QString, QString>& dialogHelpTopics();
    static const QHash<QString, QString>& dockerHelpTopics();
    // Seiten des Optionen-Dialogs (Teile des Pfads wie in OptionsDialog, je übersetzt) -> Kennung; Lookup mit dem
    // übersetzten Pfad (OptionsDialog::currentPagePath), leer = unbekannt
    static const QList<std::pair<QStringList, QString>>& optionPageHelpTopics();
    static QString optionPageHelpTopic(const QString& translatedPath);
    // Neues Dokument mit Seitengrösse/Seitenzahl (Dialog "Neues Dokument erstellen" je nach Option)
    // multiPageView: Mehrseitenansicht (Dialog "Neues Dokument")
    // docOptions: Dokumentoptionen der Masterseite von Anfang an, ohne Rückgängig-Schritt (Startseite: Pixel als Einheit)
    void createDocument(const QSizeF& pageSize, int pages, bool multiPageView = false, bool bookView = false,
                        const QJsonObject& docOptions = {});
    // Bitmaps > Bild mit KI erweitern …
    void expandImageWithAi();
    // Bitmaps > Auflösung mit KI erhöhen … (QAction «bitmapUpscale»)
    void upscaleImagesWithAi();
    // Bitmaps > Künstlerische Striche > Mit KI zeichnen lassen …
    void drawWithAi();
    // Kontextmenü einer Seite (Register, Seitenname in der Mehrseitenansicht)
    void showPageContextMenu(int index, const QPoint& globalPos);
    Canvas* canvas() const { return m_canvas; }
    // Pixelbild aus einer Datei in einen Fotorahmen aus «Einfach» (Bild einfügen …); false: kein Bild oder kein Rahmen
    bool importIntoPhotoFrame(const QString& path, NodeId frame);
    // Name des aktiven Dokuments ohne Endung für Titel, Speichern und Export: Dateiname, bei einem geöffneten
    // Fremdformat (PDF, SVG …) dessen Name, sonst «Unbenannt»
    QString documentBaseName() const;
    // Vorschlag für Exporte (PDF, Exportieren, HTML): Name wie beim Speichern; im Projekt der Ordner «Ausgabe», sonst
    // der zuletzt verwendete Exportordner bzw. der Ordner der Zeichnung
    QString suggestedExportPath(const QString& suffix) const;
    // Vorlagen (.vte): neues Dokument aus einer Vorlage (Dateiwahl im Vorlagenordner); Dokument als Vorlage speichern
    // (eine Kopie: das Dokument selbst behält Namen und Zustand)
    void newFromTemplate();
    bool saveAsTemplate(const QString& path = QString());
    static QString templateFolder();

    // --- Projekte und CI (ROKA 07.12.2026, MainWindowCi.cpp) ---------------------------------------------------------
    // Projekt öffnen (project.json oder Ordner) bzw. anlegen; das Andockfenster Projekt/CI zeigt es
    bool openProject(const QString& path);
    bool createProject(const QString& location, const QString& name, const QString& customerCi);
    void closeProject();
    const std::optional<project::Project>& currentProject() const { return m_project; }
    // Aktives Dokument mit einem CI-Paket verknüpfen und das CI übernehmen; false mit Meldung bei Fehler
    bool linkCi(const QString& packagePath, bool quiet = false);
    // Verknüpftes CI des aktiven Dokuments neu lesen: neuerer Stand → Hinweisleiste «CI aktualisiert – übernehmen?»;
    // liefert die Änderungen (leer = aktuell oder kein CI)
    QList<ci::Change> checkCiUpdate();
    // Den neueren Stand übernehmen (ein Rückgängig-Schritt)
    bool applyCiUpdate();
    void showCiCheck();
    void showCiEditor(const QString& path = {});
    // Vor dem PDF-Export: Verstösse gegen das CI? true = weiter exportieren
    bool confirmCiBeforeExport();
    CiNoticeBar* ciNoticeBar() const { return m_ciNotice; }
    ProjectDocker* projectDocker() const { return m_projectDocker; }

    // --- Perspektiven «Einfach» / «Fortgeschritten» (ROKA 14.12.2026, Perspective.h) -----------------------------
    PerspectiveManager* perspectives() const { return m_perspectives; }
    // Anlegen oder Öffnen durch den Benutzer (Datei › Neu/Öffnen, zuletzt geöffnete, Startseite, Ablegen): fn ausführen;
    // kam dabei ein Dokument dazu, nach der Perspektive fragen. name leer = Name des neuen Dokuments.
    void withPerspectiveQuestion(const std::function<void()>& fn, const QString& name = QString());
    // «Wie möchten Sie an «<Name>» arbeiten?», wenn eingeschaltet (perspective::askEnabled() und die Option)
    void askPerspective(const QString& name = QString());
    // --- «Einfach»: Bild und KI (Stufe B4, SimpleImageTools.h) ------------------------------------------------------
    // Die einfachen Bild- und KI-Werkzeuge (für SimpleImageBar und SimpleKiPanel), beim ersten Aufruf angelegt
    SimpleImageTools* simpleImageTools();

    // --- «Einfach», Etappe B2 (MainWindowSimple.cpp): obere Leiste, Kontextleiste, Seitenstreifen, Herunterladen,
    // Grösse ändern ---------------------------------------------------------------------------------------------------
    class SimpleTopBar* simpleTopBar() const { return m_simpleTopBar; }
    class SimplePageStrip* simplePageStrip() const { return m_simplePageStrip; }
    // Eigenschaftsleiste (in «Einfach» die kurze Stufe, PropertyBar::setCompact)
    class PropertyBar* propertyBar() const;
    // «Startseite» der oberen Leiste: Startseite über den offenen Dokumenten zeigen bzw. zurück zum Dokument
    void showStartPage(bool show);
    bool isStartPageShown() const { return m_startOverlay; }
    // Datei › «Herunterladen …»: Aufklapper unter der Menüleiste (Zweck, Seiten), danach Datei wählen und schreiben
    void showDownloadPanel();
    // Ohne Aufklapper: purpose = download::Purpose, path leer = Dateidialog; liefert die geschriebenen Dateien.
    // error gesetzt = keine Meldung im Fenster (Tests), sonst Meldung bei Fehlern
    QStringList downloadFor(int purpose, const QList<int>& pages, const QString& path = QString(), QString* error = nullptr);
    // «Grösse ändern …»: Dialog; resizeDocumentTo ohne Dialog (copy = neues Dokument im Format, sonst dieses ändern)
    void resizeDocument();
    // Etiketten in «Einfach» (ROKA 20.12.2026, MainWindowLabels.cpp): «Etiketten» auf der Startseite fragt erst nach dem Zweck,
    // dann nach dem Bogen und legt das gestaltete Etikett mit seiner Liste an; «Etikettenbogen …» wechselt den Bogen.
    void newLabelDocument();
    void editLabelSheet();
    // Liste «Was steht drauf?» (doc/label/table, jede Änderung ein Rückgängig-Schritt)
    void importLabelFile();
    bool loadLabelTable(const QString& path, const QString& sheetName = QString());
    // Liste aus einer fertigen Tabelle: Platzhalter im Etikett anpassen bzw. setzen (leeres Etikett: Adressblock; Beispieladresse:
    // Wertabgleich); replace = Zeilen ersetzen, sonst anhängen
    bool importLabelTable(const labelfill::Table& table, bool replace = true);
    void addLabelRow();
    void deleteLabelRows(const QList<int>& rows);
    void setLabelCell(int row, int column, const QString& text);
    void setLabelCount(int row, int count);
    void pasteLabelCells(int row, int column, const QList<QStringList>& cells);
    void setLabelSingleCount(int count);
    void createLabelList();
    QString addLabelColumn(const QString& name);
    QString renameLabelColumn(int column, const QString& name);
    void removeLabelColumn(int column);
    // Platzhalter im Etikett, zu denen die Liste keine Spalte hat
    QStringList labelOrphans();
    bool createLabelNumbers(const QString& prefix, int from, int to, int digits);
    void askLabelNumbers();
    // {Spalte} an der Schreibmarke einfügen, sonst als neue Zeile ins Etikett
    void insertLabelField(const QString& column);
    // «Platzhalter | Daten»: das Etikett mit {Feldern} oder mit den Werten der gewählten Zeile
    bool labelDataView() const { return m_labelDataView; }
    void setLabelDataView(bool data);
    void toggleLabelSlot(int slot);
    void printLabelSheets(bool proof);
    void showLabelBand();
    // Liste, Bögen, Band, Platzhalter neu nachführen; updateLabelMode zeigt bzw. verbirgt sie nach Perspektive und Dokument
    void updateLabelTable();
    void updateLabelMode();
    // Menüeinträge für Etiketten (Datei › Neue Etiketten …, Extras › Etiketten): gesperrt ohne Etikettendokument, mit Grund in der Statuszeile
    void updateLabelActions();
    // «Neue Etiketten …» (Datei, Extras, Befehlssuche)
    QAction* labelNewAction() const { return m_labelNewAction; }
    QAction* labelImportAction() const { return m_labelImportAction; }
    QAction* labelDockAction() const { return m_labelDockAction; }
    QScrollArea* labelScroll() const { return m_labelScroll; }
    // Andockfenster wieder öffnen, auch wenn es für dieses Dokument geschlossen wurde (Extras › Etiketten › Andockfenster)
    void showLabelDock(bool show);
    void scheduleLabelRefresh();
    // Zeilen der Liste (Nummern in der Liste), deren Text auch verkleinert nicht auf das Etikett passt
    QList<int> longLabelRows();
    // Etikettenleiste (ROKA 21.12.2026, LabelModel): Etikett wechseln, neu (Strg+Enter), Alle | Nur dieses, «Wie die anderen»
    bool labelAvailable() const;
    void goLabel(int row);
    void newLabel();
    bool labelAreaHasFocus() const;
    void focusLabelList(int column);
    // Gestaltungen (Etappe 3): wählen, neu (Kopie | leer), umbenennen, löschen
    void goDesign(int index);
    void newDesign(bool copy);
    void renameDesign();
    void renameDesignTo(int index, const QString& name);
    void deleteDesign(int index);
    bool ensureLabelList(std::size_t* mark);
    void setLabelScope(int scope);
    void resetLabel();
    // «Auch dort ändern» (Hinweiszeile) und Rechtsklick «Wie bei allen»
    void alsoChangeThere();
    void resetLabelObjects(const QList<NodeId>& ids);
    // Fügt dem Kontextmenü «Wie bei allen» an, wenn ein gewähltes Objekt im Etikett eigene Werte hat (liefert die Aktion oder null)
    QAction* addLabelObjectAction(QMenu& menu);
    void mergeLabelUndo();
    // Werte, die man auf dem Etikett umgeschrieben hat (Spalte -> Wert): in die Zeile des jetzigen Etiketts
    void applyLabelValues(const QHash<QString, QString>& values);
    // Getippte oder gelöschte Platzhalter im Etikett (Textwerkzeug): neue Spalte anlegen (nie bei importierter Liste), leere eigene
    // Spalten wieder entfernen, Hinweiszeile setzen. Die Daten der Liste bleiben immer stehen.
    void labelFieldsChanged(const QStringList& typed, const QStringList& removed);
    bool labelFieldUsed(const QString& name);
    void undoLabelNote();
    // «Spalte löschen» aus der Liste: fragt nach, wenn die Spalte Daten enthält
    void removeLabelColumnAsk(int column);
    // Hinweiszeile (statt der «Auch dort ändern»-Zeile) und ob «Rückgängig» daran steht; leer = keine
    QString labelNote() const { return m_labelNote; }
    // Abschnitt 3 «Gestalten» (in beiden Perspektiven bei den anderen Abschnitten)
    class LabelStrip* labelStrip() const { return m_labelStrip; }
    QList<NodeId> labelTextObjects();
    int labelRecord() const { return m_labelRecord; }
    class SimpleLabelPanel* labelPanel() const;
    class SimpleLabelSheets* labelSheets() const;
    class SimpleLabelBand* labelBand() const;
    QDockWidget* labelDock() const;
    bool resizeDocumentTo(const QSizeF& size, bool copy, const QString& formatName = QString());
    // Seitenleiste von «Einfach» (Etappe B1, SimpleSidebar.h; Etappe C setzt dort das KI-Register ein)
    class SimpleSidebar* simpleSidebar() const { return m_simpleSidebar; }
    // Hinweise beim ersten Arbeiten in «Einfach» (SimpleHints.h)
    class SimpleHints* simpleHints() const { return m_simpleHints; }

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
    // photoFrame: Fotorahmen aus «Einfach», der ein einzelnes gewähltes Pixelbild bekommt
    void importFiles(NodeId photoFrame = InvalidNodeId);
    // Bilder und Vektorgrafik aus Dateien in das aktive Dokument
    void importPaths(const QStringList& paths);
    // Tabellen (CSV, Excel, Calc): importieren oder verknüpfen; verknüpfte Dateien beobachten
    void importSpreadsheet(const QString& path);
    void watchTableLinks();
    void refreshTableLink(const QString& path);
    // Datei > Seite platzieren …: Dialog, dann das verknüpfte Objekt; Quelldateien beobachten (neu laden bei Änderung)
    void placePage();
    void watchPlacedPages();
    // Quelle bearbeiten (Doppelklick): dieses Dokument = zur Seite springen, andere Datei = öffnen
    void editPlacedPageSource(NodeId id);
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
    // Schweizer QR-Rechnung: neu an den unteren Seitenrand bzw. bestehende im Dialog bearbeiten
    void insertQrBill();
    void editQrBill(NodeId id);
    // Extras › Optionen auf der Seite Global > QR-Rechnung, modal über parent
    void openQrBillOptions(QWidget* parent);
    // Doppelklick auf QR-Code oder QR-Rechnung
    void editObject(NodeId id);
public:
    // Diagramme (ROKA 15.12.2026): eine Art mit Beispieldaten in die Mitte der sichtbaren Seite (ausgewählt, ein
    // Rückgängig-Schritt), «Diagramm …» mit Auswahl der Art und den Daten, «Diagrammdaten bearbeiten …»
    NodeId insertChart(int kind);
    void insertChartDialog();
    // Einfügen › Layout …: die Layouts aus «Einfach» in einem Dialog, auch in «Fortgeschritten» (MainWindowSimple.cpp)
    void insertLayoutDialog();
    void editChart(NodeId id);
    // Mitte des sichtbaren Teils der aktuellen Seite
    QPointF visiblePageCenter() const;
private:
    QPointF chartCenter(const QSizeF& size) const;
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
    // «?»-Knöpfe in Dialogen und Andockfenstern
    class HelpButtons* m_helpButtons = nullptr;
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
    void createCiMenus(QMenu* file, QAction* before, QMenu* layout);
    void setupCi();
    // Neues Dokument (auch aus Vorlage) im offenen Projekt: Projekt-CI übernehmen
    void applyProjectCi();
    void refreshCiNotice();
public:
    // «Rösterei Talwind (Kunde), Version 1 → 2» je geändertem CI der Kette
    static QStringList ciChangedLevels(const ci::Link& link, const ci::Resolved& resolved);
private:
    std::optional<project::Project> m_project;
    ci::Resolved m_projectCi;
    ProjectDocker* m_projectDocker = nullptr;
    QDockWidget* m_projectDock = nullptr;
    CiNoticeBar* m_ciNotice = nullptr;
    QPointer<class CiCheckDialog> m_ciCheck; // CI-Prüfung aus dem Menü (nicht modal)
    // Je Dokument: neuerer, noch nicht übernommener CI-Stand (Paketpfad und Ergebnis)
    QHash<const Document*, std::pair<QString, ci::Resolved>> m_ciPending;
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
    // Kontextmenü auf Objekten (in «Einfach» das kurze, sonst das volle)
    void showObjectContextMenu(const QPoint& globalPos);
    // Volles Kontextmenü wie in «Fortgeschritten»
    void showAdvancedContextMenu(const QPoint& globalPos);
public:
    // Kontextmenü von «Einfach» (ROKA 15.12.2026, MainWindowSimpleMenu.cpp): nur was Einsteiger brauchen (Kopieren,
    // Einfügen, Duplizieren, Löschen, Format übertragen, An Seite ausrichten ›, Ebene ›, Sperren, Gruppieren);
    // «Alle Befehle …» öffnet danach das volle Menü. fill: Menü nur füllen, nicht zeigen (Tests); zurück kommt die
    // Aktion für «Alle Befehle …»
    QAction* fillSimpleContextMenu(QMenu& menu, const QPoint& globalPos);
private:
    void showSimpleContextMenu(const QPoint& globalPos);
    // Links und Alternativtext (MainWindowLinks.cpp, ROKA 15.12.2026): «Link …» (Strg+H, auch beim
    // Schreiben) und «Alternativtext …» im Menü Bearbeiten, Kontextmenü und Kontextmenü des Textwerkzeugs
    void createLinkActions(QMenu* edit);
    void editHyperlink();
    void editAltText();
    QAction* m_hyperlink = nullptr;
    QAction* m_altText = nullptr;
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
    QMenu* m_insertMenu = nullptr;          // Einfügen (ROKA 23.12.2026)
    QAction* m_insertImagesEnd = nullptr;   // Trennlinie nach den Bild-Befehlen im Menü Einfügen
    QHash<int, QAction*> m_arrangeActions; // Editor::Arrange
    QHash<int, QAction*> m_shapeActions;   // Objekt > Formen
    QDockWidget* m_shapingDock = nullptr;
    QList<QAction*> m_placeActions;        // Vor..., Hinter...
    QList<QAction*> m_fillActions;
    QList<QAction*> m_outlineActions;
    QFileSystemWatcher* m_linkWatcher = nullptr;
    QFileSystemWatcher* m_placedWatcher = nullptr;
    // Perspektiven: Wechsel, Lage je Perspektive, verkürzte Menüs; gezählte neue/geöffnete Dokumente (Frage)
    PerspectiveManager* m_perspectives = nullptr;
    quint64 m_documentsShown = 0;
    class LabelStrip* m_labelStrip = nullptr; // Abschnitt 3 «Gestalten»
    QAction* m_labelNewShortcut = nullptr;
    std::size_t m_labelGoMark = 0;  // Marke vor dem ersten Etikettwechsel (mergeUndo)
    std::size_t m_labelGoLast = 0;  // Stand des Verlaufs nach dem letzten Wechsel
    bool m_labelGoOpen = false;
    bool m_labelInGo = false;
    quint64 m_labelPreviewKey = 0; // Datensatz und Ansicht der Vorschau (Zwischenbilder des Canvas verwerfen, wenn sie wechseln)
    bool m_labelDataForced = false; // setLabelDataView(true) ausdrücklich (ältere Dokumente zeigen sonst Platzhalter)
    QString m_labelNote;            // Hinweis nach getipptem oder gelöschtem Platzhalter
    bool m_labelNoteUndo = false;
    std::size_t m_labelNoteMark = 0;
    QSet<QString> m_labelAutoColumns; // Spalten, die TANGENTA für einen getippten Platzhalter angelegt hat
    QString m_labelHint;            // Hinweiszeile unter der Etikettenleiste
    QTimer* m_labelHintTimer = nullptr; // blendet die Hinweiszeile nach 12 s aus
    int m_labelRecord = 0;          // gewählte Zeile der Etikettenliste (Nummer in der Liste)
    bool m_labelPreviewSet = false; // Vorschau-Datensatz gesetzt (siehe updateLabelTable)
    bool m_labelDataView = true;    // Werte der Liste auf dem Etikett (sonst «Felder als {Name} zeigen»)
    class SimpleLabelPanel* m_labelPanel = nullptr;
    class SimpleLabelSheets* m_labelSheets = nullptr;
    class SimpleLabelBand* m_labelBand = nullptr;
    QDockWidget* m_labelDock = nullptr;
    QScrollArea* m_labelScroll = nullptr; // Rollbereich mit den Abschnitten (Andockfenster bzw. Register «Etiketten»)
    class QStackedWidget* m_labelRegister = nullptr; // Register «Etiketten» in «Einfach»: leerer Zustand | Abschnitte
    QWidget* m_labelRegisterHost = nullptr;          // dort steht in «Einfach» der Rollbereich m_labelScroll
    bool m_labelRegisterOpened = false;              // das Register hat sich für dieses Dokument schon von selbst geöffnet
    QWidget* m_labelDesignSection = nullptr; // Abschnitt «3 Gestalten» im Andockfenster (Kopfzeile und Leiste)
    class LabelSectionHeader* m_labelDesignHeader = nullptr;
    QAction* m_labelNewAction = nullptr;
    QAction* m_labelImportAction = nullptr;
    QAction* m_labelSheetAction = nullptr;
    QAction* m_labelDockAction = nullptr;
    QAction* m_labelProofAction = nullptr;
    QAction* m_labelPrintAction = nullptr;
    QSet<const Document*> m_labelDockClosed; // Dokumente, deren Etiketten-Andockfenster der Benutzer geschlossen hat
    int m_labelDockMode = -1;                // 0 «Einfach» (fest, ohne Titel), 1 «Fortgeschritten» (normales Andockfenster)
    bool m_labelDockPlaced = false;
    void applyLabelDockMode(bool simple);
    void placeLabelSections(bool simple);
    void createLabelActions();
    QMenu* m_labelMenu = nullptr;
    class QToolBar* m_labelBandBar = nullptr;
    QTimer* m_labelTimer = nullptr;
    bool m_labelHidPageStrip = false; // der Seitenstreifen ist wegen der Bögen verborgen
    QSet<const Document*> m_labelBandDone; // Dokumente, deren Hinweisband geschlossen wurde
    labelfill::Table labelTable(labelfill::Settings* settings = nullptr) const;
    void storeLabelTable(const labelfill::Table& table, const labelfill::Settings& settings, const QString& label);
    bool m_perspectiveQuestion = false;
    // Leisten nach den Optionen (Arbeitsbereich › Anpassung › Anwendung); in «Einfach» und eigenen Perspektiven gilt
    // deren gespeicherte Lage
    void applyBarOptions();
    // «Einfach»: Bild und KI (Stufe B4) – benutzt die Bildbefehle dieses Fensters
    friend class SimpleImageTools;
    SimpleImageTools* m_simpleImageTools = nullptr;
    // Bitmaps › Bild geraderichten … (tenths: Startwinkel in Zehntelgrad)
    void straightenImage(int tenths = 0);
    // «Einfach», Etappe B2 (MainWindowSimple.cpp)
    void setupSimpleBars();
    void fillSimpleMoreMenu(QMenu* menu, const QString& kind);
    class SimpleTopBar* m_simpleTopBar = nullptr;
    class SimplePageStrip* m_simplePageStrip = nullptr;
    QDockWidget* m_simplePageDock = nullptr;
    bool m_startOverlay = false; // Startseite über offenen Dokumenten («Startseite» in «Einfach»)
    QWidget* m_pageNavigator = nullptr; // Seiten unter der Zeichenfläche; in «Einfach» ersetzt sie der Seitenstreifen
    // «Einfach»: Seitenleiste (MainWindowSimple.cpp)
    class SimpleSidebar* m_simpleSidebar = nullptr;
    void createSimpleSidebar();
    class SimpleHints* m_simpleHints = nullptr;
    void setupSimpleHints();
    // Für Umsteiger «Adobe® Illustrator®» und «Adobe® InDesign®»: Anordnung ab Werk und Kürzel (MainWindowSwitchers.cpp)
    void setupSwitcherPerspectives();

    // --- Lücken zum Online-Gestaltungsprogramm, Teil C (ROKA 15.12.2026) --------------------------------------------
public:
    // Befehlssuche (MainWindowCommandSearch.cpp): Hilfe › Befehlssuche … (Strg+F), in «Einfach» auch «/» und «Suchen»
    // in der oberen Leiste; query: gleich danach suchen
    class CommandSearchPopup* showCommandSearch(const QString& query = QString());
    // Warum ein grauer Befehl gerade nicht geht (Eigenschaft «disabledReason» oder aus Dokument und Auswahl)
    QString commandDisabledReason(const QAction* action) const;
    // Vor dem Druck prüfen (MainWindowPrintCheck.cpp): Liste mit «Gehe zu» und «Beheben»; pages leer = alle Seiten
    void showPrintCheck(const QList<int>& pages = {});
    // Vor «PDF für die Druckerei»: bei Problemen die Liste zeigen; true = herunterladen
    bool checkBeforePrint(const QList<int>& pages);
    // «Spalten und Ränder …» (Hilfslinien in «Einfach»)
    void showColumnGuides();

private:
    void createSearchAndCheck();
    QStringList commandSuggestions() const;
    bool m_printChecked = false; // eben geprüft («PDF für die Druckerei herunterladen …» aus der Liste)
};

} // namespace vek
