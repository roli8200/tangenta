#pragma once

#include "SetupEngine.h"
#include "SetupPlan.h"

#include <QPixmap>
#include <QPointer>
#include <QWidget>

class QAbstractButton;
class QCheckBox;
class QFrame;
class QLabel;
class QLineEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QTabWidget;
class QTextBrowser;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;

namespace vek::setup {

class OptionCard;
class Slideshow;
class StatusBadge;

// Fenster des Setups (760 × 560, hell): Lizenz, Installationsart, Register Modelle/Fonts/Vorlagen, Zielordner,
// Installation mit Bilderschau, Abschluss; ist TANGENTA installiert: Aktualisieren, Ändern, Reparieren, Entfernen.
class SetupWindow : public QWidget {
    Q_OBJECT
public:
    enum Page { Maintenance, License, Type, Custom, Folder, Progress, Finish };
    Q_ENUM(Page)

    struct Options {
        QString uiFolder;   // ui-Ordner des Pakets (Manifest, Lizenz, Bilder, Schriftproben)
        QString package;    // Paketdatei (für den erhöhten Teil)
        bool dryRun = false;
        int dryRunMs = 9000;
        bool passive = false;
        QString preselect;  // modify, repair, uninstall
    };

    SetupWindow(const SetupPlan& plan, const Options& options, QWidget* parent = nullptr);
    // Stil Fusion und Schrift Inter (aus den Ressourcen) für die ganze Anwendung; Chinesisch mit der Systemschrift
    static void applyAppearance(const QString& language);

    SetupPlan& plan() { return m_plan; }
    Page page() const { return m_page; }
    void goTo(Page page);
    void next();
    void back();
    // Tests und Bildschirmfotos
    QPushButton* nextButton() const { return m_next; }
    QPushButton* backButton() const { return m_back; }
    QPushButton* cancelButton() const { return m_cancel; }
    QCheckBox* licenseCheck() const { return m_licenseRead; }
    QCheckBox* keepSetupCheck() const { return m_keepSetup; }
    QTabWidget* tabs() const { return m_tabs; }
    QTreeWidget* fontTree() const { return m_fontTree; }
    QTreeWidget* modelTree() const { return m_modelTree; }
    QTreeWidget* templateTree() const { return m_templateTree; }
    QLineEdit* fontSearch() const { return m_fontSearch; }
    QLineEdit* folderEdit() const { return m_folderEdit; }
    QLabel* statusLabel() const { return m_status; }
    QLabel* spaceLabel() const { return m_customSpace; }
    Engine* engine() const { return m_engine; }
    void chooseTypical(bool typical);
    void chooseMaintenance(Action action);
    const Result& result() const { return m_result; }
    // Alle Seiten als PNG ablegen (Probelauf): Rückgabe Dateien
    QStringList saveScreenshots(const QString& folder, const QString& prefix);

signals:
    void installationFinished(int code);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    QWidget* buildHeader();
    QWidget* buildMaintenancePage();
    QWidget* buildLicensePage();
    QWidget* buildTypePage();
    QWidget* buildCustomPage();
    QWidget* buildModelsTab();
    QWidget* buildFontsTab();
    QWidget* buildTemplatesTab();
    QWidget* buildFolderPage();
    QWidget* buildProgressPage();
    QWidget* buildFinishPage();
    QLabel* title(const QString& text, QWidget* parent);
    QLabel* muted(const QString& text, QWidget* parent, bool wrap = true);
    QPushButton* smallButton(const QString& text, QWidget* parent);

    QList<Page> flow() const;
    void updateButtons();
    void refreshSizes();
    void fillModels();
    void fillFonts();
    void fillTemplates();
    void filterFonts(const QString& text);
    void syncFromTrees();
    void startInstallation();
    void onFinished(const Result& r);
    void showStatus(const QString& kind, const QString& detail, qint64 done, qint64 total);
    QString spaceText(bool* enough = nullptr) const;
    void loadPreviewFonts();
    QString licenseHtml() const;

    SetupPlan m_plan;
    Options m_options;
    Page m_page = License;
    bool m_custom = false;
    bool m_filling = false;
    bool m_running = false;
    bool m_finished = false;
    Result m_result;

    QStackedWidget* m_stack = nullptr;
    QPushButton* m_back = nullptr;
    QPushButton* m_next = nullptr;
    QPushButton* m_cancel = nullptr;
    QPushButton* m_reset = nullptr;
    // Wartung
    QLabel* m_maintTitle = nullptr;
    QLabel* m_maintText = nullptr;
    OptionCard* m_cardUpgrade = nullptr;
    OptionCard* m_cardModify = nullptr;
    OptionCard* m_cardRepair = nullptr;
    OptionCard* m_cardRemove = nullptr;
    // Lizenz
    QCheckBox* m_licenseRead = nullptr;
    // Art
    OptionCard* m_cardTypical = nullptr;
    OptionCard* m_cardCustom = nullptr;
    QLabel* m_typicalParts = nullptr;
    QLabel* m_typicalTotal = nullptr;
    // Angepasst
    QTabWidget* m_tabs = nullptr;
    QTreeWidget* m_modelTree = nullptr;
    QTreeWidget* m_fontTree = nullptr;
    QLineEdit* m_fontSearch = nullptr;
    QLabel* m_fontCount = nullptr;
    QTreeWidget* m_templateTree = nullptr;
    QList<QCheckBox*> m_langChecks;
    QList<QCheckBox*> m_uiLangChecks; // Sprachen des Programms (ohne Deutsch)
    QLabel* m_customSpace = nullptr;
    // Zielordner
    QLineEdit* m_folderEdit = nullptr;
    QLabel* m_folderSpace = nullptr;
    QCheckBox* m_desktop = nullptr;
    QCheckBox* m_keepSetup = nullptr;
    QPushButton* m_browse = nullptr;
    QCheckBox* m_associate = nullptr;
    QCheckBox* m_updateCheck = nullptr; // Automatisch nach neuen Versionen suchen (Seite Zielordner und Optionen)
    QCheckBox* m_directMl = nullptr;    // DirectML von nuget.org laden (Register Modelle)
    // Fortschritt
    QLabel* m_progressTitle = nullptr;
    Slideshow* m_slides = nullptr;
    QLabel* m_status = nullptr;
    QProgressBar* m_bar = nullptr;
    QLabel* m_percent = nullptr;
    // Abschluss
    StatusBadge* m_badge = nullptr;
    QLabel* m_finishTitle = nullptr;
    QLabel* m_finishText = nullptr;
    QCheckBox* m_launch = nullptr;
    QLabel* m_videos = nullptr;
    QLabel* m_finishNote = nullptr;

    QPointer<Engine> m_engine;
};

} // namespace vek::setup
