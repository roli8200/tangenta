#pragma once

#include "Output.h"
#include "PrintCheck.h"

#include <QDialog>
#include <QImage>
#include <QList>
#include <QPrinterInfo>
#include <QSizeF>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QVariantMap>
#include <QWidget>

#include <memory>
#include <optional>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPrinter;
class QPushButton;
class QRadioButton;
class QSpinBox;
class QFrame;
class QStackedWidget;
class QTabBar;

namespace vek {

class Canvas;
class Editor;

// Eigener Druckdialog «Drucken» (ROKA 20.12.2026: Vorlage mit Reitern Allgemein, Farbe, Layout, Probleme und Vorschau).
// Die Einstellungen und ihre Auswertung (Druckbereich, Optionen für output::print, Prüfungen, Druckstile) stehen ohne
// Oberfläche in printdlg; PrintDialog zeigt sie und druckt.
namespace printdlg {

enum class Range { All = 0, Current = 1, Selection = 2, Pages = 3 };
enum class Parity { Both = 0, Odd = 1, Even = 2 };

struct Settings {
    QString paper;           // leer = wie Dokument, sonst QPageSize::PageSizeId als Zahl
    int orientation = 0;     // 0 anpassen (je Seite), 1 Hochformat, 2 Querformat
    int scale = 0;           // 0 tatsächliche Grösse, 1 an Papier anpassen, 2 eigener Wert
    int percent = 100;
    Range range = Range::All;
    QString pages;           // «1-3, 5»
    Parity parity = Parity::Both;
    int copies = 1;
    bool collate = true;
    int duplex = 0;          // 0 aus, 1 lange Kante, 2 kurze Kante
    int color = 0;           // 0 Farbe, 1 Graustufen, 2 Schwarzweiss
    bool asBitmap = false;
    int dpi = 300;

    bool operator==(const Settings&) const = default;
};

// Vorgabe («TANGENTA-Standard»)
Settings defaults();
// Im Dokument gemerkt (doc/print/*); ohne gemerkte Einstellungen die Vorgabe (Option «Standardmässig nur aktuelle Seite
// drucken» und Standarddruckstil beachtet)
Settings load();
// Ins Dokument schreiben (nur, wenn es sich ändert)
void store(const Settings& settings);

// Druckbereich: «1-3, 5» (auch «-3» und «5-»); ok = false bei Unsinn oder wenn keine Seite übrig bleibt
QList<int> parsePages(const QString& text, int pageCount, bool* ok = nullptr);
// Zu druckende Seiten (0-basiert) für Bereich und Gerade/Ungerade; Auswahl und aktuelle Seite = die aktuelle Seite
QList<int> pagesFor(const Settings& settings, int pageCount, int currentPage);
// Optionen für output::print (paperLikeDocument setzt der Aufrufer); selection = gewählte Objekte für Range::Selection
output::PrintOptions toOptions(const Settings& settings, const QList<NodeId>& selection);

// Zusätzliche Prüfungen zu Seite und Papier (je Bogen): feste Ausrichtung gegen Seite, Seite grösser als Papier bei 100 %,
// Verkleinerung. pageOfSheet nennt die Seite (0-basiert) für die Meldung.
QList<printcheck::Finding> paperFindings(const output::Imposition& imposition, const QList<int>& pageOfSheet, const QSizeF& paperPortrait,
                                         const output::PrintOptions& options);

// Druckstile (global in QSettings): Standard und gespeicherte
QString standardStyleName();
QStringList styleNames(); // nur gespeicherte, ohne Standard
std::optional<Settings> loadStyle(const QString& name);
void saveStyle(const QString& name, const Settings& settings);
void removeStyle(const QString& name);
// Gehören die Einstellungen zu diesem Stil (nur die Teile, die ein Stil enthält: Papier bis Auflösung)?
bool matchesStyle(const Settings& settings, const Settings& style);

} // namespace printdlg

// Vorschau des Blatts: Papier im richtigen Seitenverhältnis, nicht bedruckbarer Rand schraffiert, darauf der Bogen
class PrintPreview : public QWidget {
    Q_OBJECT

public:
    explicit PrintPreview(QWidget* parent = nullptr);
    // sheet = Bild des Bogens (Seitenverhältnis wie sheetMm); plan = Lage auf dem Papier; marginMm = nicht bedruckbarer Rand
    void setContent(const QImage& sheet, const QSizeF& sheetMm, const output::SheetPlan& plan, double marginMm, bool warn);
    QSize sizeHint() const override { return QSize(230, 300); }
    QSize minimumSizeHint() const override { return QSize(200, 250); }
    // Papier (mm) und Lage; Tests
    QSizeF paperMm() const { return m_plan.paper; }
    const output::SheetPlan& plan() const { return m_plan; }
    bool warning() const { return m_warn; }

signals:
    // Grösse geändert: der Dialog rechnet das Bild in der neuen Auflösung
    void resized();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    bool dark() const;
    QImage m_sheet;
    QSizeF m_sheetMm;
    output::SheetPlan m_plan;
    double m_margin = 0.0;
    bool m_warn = false;
};

// Skizze der Stapel bei «Sortieren»
class CollateSketch : public QWidget {
    Q_OBJECT

public:
    explicit CollateSketch(QWidget* parent = nullptr);
    void setCollate(bool on);
    QSize sizeHint() const override { return QSize(112, 40); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    bool m_collate = true;
};

class PrintDialog : public QDialog {
    Q_OBJECT

public:
    PrintDialog(Canvas& canvas, const QString& documentName, QWidget* parent = nullptr);
    ~PrintDialog() override;

    // Statt auf einen Drucker in eine PDF-Datei drucken (Tests; ohne Drucker auch ein Notbehelf)
    void setOutputFile(const QString& path);

    printdlg::Settings settings() const;
    void setSettings(const printdlg::Settings& settings);
    QList<int> pages() const; // 0-basiert, wie gedruckt
    output::PrintOptions options() const;
    // Drucken ohne den Dialog zu schliessen (Knopf «Drucken» ruft es und schliesst bei Erfolg)
    bool printNow(QString* error = nullptr);
    // Einstellungen ins Dokument und den Drucker global merken (Knopf «Übernehmen»)
    void remember();
    // Alle aufgeschobenen Änderungen sofort auswerten (Vorschau, Prüfung); Tests
    void flush();
    int problemCount() const { return m_problemCount; }
    const QList<printcheck::Finding>& findings() const { return m_findings; }
    // Blatt der Vorschau (0-basiert) und Zahl der Blätter
    int previewSheet() const { return m_sheet; }
    int sheetCount() const { return int(m_imposition.sheets.size()); }
    void setPreviewSheet(int sheet);
    bool goToFinding(int index);

    QTabBar* tabs() const { return m_tabs; }
    // Vorschau rechts auf- oder zuklappen (gemerkt)
    void setPreviewOpen(bool open);
    bool previewOpen() const { return m_previewPanel && !m_previewPanel->isHidden(); }
    PrintPreview* preview() const { return m_preview; }
    QLabel* previewInfo() const { return m_previewInfo; }
    QComboBox* styleCombo() const { return m_style; }
    QComboBox* printerCombo() const { return m_printerCombo; }
    QComboBox* paperCombo() const { return m_paper; }
    QComboBox* orientationCombo() const { return m_orientation; }
    QPrinter* printer() const { return m_printer.get(); }
    QListWidget* problemList() const { return m_problems; }
    QPushButton* printButton() const { return m_print; }
    QCheckBox* toFileCheck() const { return m_toFile; }
    QLineEdit* pagesEdit() const { return m_pagesEdit; }
    QComboBox* duplexCombo() const { return m_duplex; }

signals:
    // Knopf «Hilfe»: Hilfethema
    void helpRequested(const QString& topic);

private:
    void build();
    QWidget* buildGeneral();
    QWidget* buildColor();
    QWidget* buildLayout();
    QWidget* buildProblems();
    void setPrinter(const QString& name);
    void fillPapers();
    void syncPrinter();
    void readSettingsToWidgets(const printdlg::Settings& s);
    printdlg::Settings fromWidgets() const;
    void changed();
    void refreshNow();
    void refreshStyleCombo();
    void refreshProblems();
    void refreshLayoutInfo();
    void refreshPreview();
    void showPrinterDialog();
    void showFullPreview();
    void saveStyleAs();
    void deleteStyle();
    QSizeF paperPortrait() const;
    bool likeDocumentSupported() const;
    QImage renderSheet(int sheet, int longSidePx);
    void enableRangeWidgets();

    Canvas& m_canvas;
    Editor& m_editor;
    QString m_documentName;
    QString m_outputFile;
    std::unique_ptr<QPrinter> m_printer;
    QPrinterInfo m_info;

    output::Imposition m_imposition;
    QList<int> m_pageOfSheet;
    int m_sheet = 0;
    QList<printcheck::Finding> m_findings;
    int m_problemCount = 0;
    QImage m_sheetImage;
    QString m_sheetKey;
    bool m_loading = false;
    QTimer m_timer;

    QTabBar* m_tabs = nullptr;
    QStackedWidget* m_stack = nullptr;
    QWidget* m_previewPanel = nullptr;
    QPushButton* m_previewToggle = nullptr;
    QCheckBox* m_toFile = nullptr;
    bool m_previewPanelSet = false;
    bool m_tempFile = false;
    QComboBox* m_printerCombo = nullptr;
    QPushButton* m_printerSettings = nullptr;
    QComboBox* m_paper = nullptr;
    QComboBox* m_orientation = nullptr;
    QComboBox* m_scale = nullptr;
    QSpinBox* m_percent = nullptr;
    QLabel* m_status = nullptr;
    QLabel* m_location = nullptr;
    QLabel* m_comment = nullptr;
    QComboBox* m_duplex = nullptr;
    QRadioButton* m_rangeAll = nullptr;
    QRadioButton* m_rangeCurrent = nullptr;
    QRadioButton* m_rangeSelection = nullptr;
    QRadioButton* m_rangePages = nullptr;
    QLineEdit* m_pagesEdit = nullptr;
    QComboBox* m_parity = nullptr;
    QSpinBox* m_copies = nullptr;
    QCheckBox* m_collate = nullptr;
    CollateSketch* m_sketch = nullptr;
    QComboBox* m_style = nullptr;
    QPushButton* m_styleSave = nullptr;
    QPushButton* m_styleDelete = nullptr;
    QRadioButton* m_colorColor = nullptr;
    QRadioButton* m_colorGray = nullptr;
    QRadioButton* m_colorBw = nullptr;
    QCheckBox* m_bitmap = nullptr;
    QComboBox* m_dpi = nullptr;
    QLabel* m_layoutInfo = nullptr;
    QPushButton* m_impose = nullptr;
    QListWidget* m_problems = nullptr;
    QLabel* m_problemSummary = nullptr;
    PrintPreview* m_preview = nullptr;
    QLabel* m_previewInfo = nullptr;
    QPushButton* m_prev = nullptr;
    QPushButton* m_next = nullptr;
    QPushButton* m_print = nullptr;
};

} // namespace vek
