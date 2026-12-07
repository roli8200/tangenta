#pragma once

#include <QWidget>

class QLabel;
class QStackedWidget;
class QVBoxLayout;

namespace vek {

class BusyStripe;

// Arbeitsbereich ohne offenes Dokument (ROKA 30.11.: das letzte Dokument muss sich schliessen lassen; beim Öffnen
// per Doppelklick darf vorher keine leere Seite erscheinen). Startseite mit «Start» (Neu, Öffnen), «Hilfe» und den
// zuletzt geöffneten Dateien; nimmt Dateien per Ziehen an und zeigt während des Ladens Datei und Fortschritt.
class StartPanel : public QWidget {
    Q_OBJECT

public:
    explicit StartPanel(QWidget* parent = nullptr);

    void setRecentFiles(const QStringList& files);
    // Ladeanzeige statt der Startseite: what = Vorgang, detail = Datei (darf leer sein)
    void showLoading(const QString& what, const QString& detail = {});
    void setProgress(int done, int total);
    void hideLoading();
    bool isLoading() const;

signals:
    void newRequested();
    void openRequested();
    void templateRequested();
    void fileRequested(const QString& path);
    void helpRequested();
    void videosRequested();

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void updateLoadingStatus();

    QStackedWidget* m_pages = nullptr;
    QWidget* m_home = nullptr;
    QWidget* m_loading = nullptr;
    QVBoxLayout* m_recentList = nullptr;
    QLabel* m_recentEmpty = nullptr;
    QLabel* m_loadingIcon = nullptr;
    QLabel* m_loadingName = nullptr;
    QLabel* m_loadingFolder = nullptr;
    QLabel* m_loadingStatus = nullptr;
    QString m_loadingWhat;
    BusyStripe* m_stripe = nullptr;
    QWidget* m_dropOverlay = nullptr;
};

} // namespace vek
