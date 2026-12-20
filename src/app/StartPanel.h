#pragma once

#include "TemplateLibrary.h"
#include "TemplateSearch.h"

#include <QHash>
#include <QImage>
#include <QPointer>
#include <QSizeF>
#include <QWidget>

class QAbstractButton;
class QButtonGroup;
class QLabel;
class QLineEdit;
class QLocale;
class QScrollArea;
class QStackedWidget;
class QThreadPool;
class QVBoxLayout;

namespace vek {

class TemplatesEmptyState;

class BusyStripe;

// Arbeitsbereich ohne offenes Dokument (ROKA 30.11.: das letzte Dokument muss sich schliessen lassen; beim Öffnen
// per Doppelklick darf vorher keine leere Seite erscheinen). Startseite mit «Start» (Neu, Öffnen), «Hilfe» und den
// zuletzt geöffneten Dateien; nimmt Dateien per Ziehen an und zeigt während des Ladens Datei und Fortschritt.
//
// Suche (Perspektiven B3, ROKA 14.12.2026), in beiden Perspektiven: «Was möchten Sie gestalten?» mit einem Suchfeld
// über Formate mit echten Massen und die Vorlagen (Name, Kategorie, Stichwörter in der Sprache der Oberfläche),
// Kategorie-Chips und Filter nach Hauptfarbe (je Vorschaubild einmal gerechnet und zwischengespeichert). Die Treffer
// folgen dem Tippen; Enter öffnet den ersten, Pfeil nach unten springt in die Treffer.
//
// Leere Seite (ROKA 18.12.2026): unter den Zweck-Kacheln eine ruhigere Reihe mit A3–A6 (in den USA und Kanada auch
// Letter und Legal), dem Schalter «Hochformat | Querformat» (gemerkt) und «Eigene Grösse …».
class StartPanel : public QWidget {
    Q_OBJECT

public:
    explicit StartPanel(QWidget* parent = nullptr);
    ~StartPanel() override;

    void setRecentFiles(const QStringList& files);
    // Ladeanzeige statt der Startseite: what = Vorgang, detail = Datei (darf leer sein)
    void showLoading(const QString& what, const QString& detail = {});
    void setProgress(int done, int total);
    void hideLoading();
    bool isLoading() const;

    // --- Suche über Formate und Vorlagen (B3)
    struct Format {
        QString id;       // plakat-a3, … , custom
        QString name;     // «Plakat A3»
        QString detail;   // «297 × 420 mm»
        QSizeF size;      // mm; leer = Eigene Grösse (Dialog «Neues Dokument erstellen»)
        bool pixels = false; // Dokument in Pixeln (96 dpi) messen
        QString keywords; // weitere Suchwörter
    };
    static QList<Format> formats();
    // Reihe «Leere Seite»: Papierformate im Hochformat, Letter und Legal nur in den USA und Kanada; zuletzt «Eigene Grösse …»
    static QList<Format> blankFormats(const QLocale& locale);
    bool blankLandscape() const { return m_blankLandscape; }
    void setBlankLandscape(bool landscape); // auch gemerkt (Einstellungen)
    // Vorlagen neu einlesen (geschieht beim Zeigen der Startseite von selbst)
    void reloadTemplates();
    // Öffnet den ersten Treffer (Enter im Suchfeld); false = keiner
    bool openFirstHit();
    // Für Tests
    QLineEdit* searchField() const { return m_search; }
    QStringList visibleFormats() const;   // ids (Zweck-Kacheln, dann «Leere Seite»), in der gezeigten Reihenfolge
    QStringList visibleTemplates() const; // Pfade, in der gezeigten Reihenfolge
    // Kachel einer Vorlage; eine Seite weiterblättern wie beim Überfahren (liefert die gezeigte Seite, -1 = keine Kachel);
    // Stern der Kachel (Kachelkoordinaten)
    QAbstractButton* templateTile(const QString& path) const;
    int stepTemplatePage(const QString& path);
    QRect templateStarRect(const QString& path) const;
    QStringList categories() const;       // Kategorien der Chips (ohne «Alle»)
    void setCategoryFilter(const QString& category); // leer = alle
    void setColorFilter(templates::ColorBucket bucket); // Unknown = alle Farben
    templates::ColorBucket templateColor(const QString& path) const;
    bool previewsPending() const; // Vorschaubilder bzw. Hauptfarben noch nicht alle gerechnet
    // Leerer Zustand, wenn die Vorlagenordner nichts enthalten (Ordner wählen, Setup)
    TemplatesEmptyState* templatesMissing() const { return m_templatesMissing; }

signals:
    void newRequested();
    void openRequested();
    void templateRequested();
    // Kachel «Etiketten»: Dialog «Etiketten» (Zweck, Bogen), dann ein Etikettendokument
    void labelsRequested();
    void fileRequested(const QString& path);
    void helpRequested();
    void videosRequested();
    // B3: neues Dokument in einem Format (name für die Frage nach der Perspektive); Vorlage als neues Dokument
    void formatRequested(const QString& name, const QSizeF& sizeMm, bool pixelUnits);
    void templateOpenRequested(const QString& path, const QString& title);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    struct TemplateEntry {
        TemplateInfo info;
        templates::SearchFields fields;
        templates::ColorBucket color = templates::ColorBucket::Unknown;
        QAbstractButton* tile = nullptr;
        bool previewDone = false;
    };

    void updateLoadingStatus();
    QWidget* buildHome();
    void applyFilter();
    void loadPreviews();
    void previewReady(int generation, int index, const QImage& image, templates::ColorBucket color);
    void renderMissingPreview();
    QList<QAbstractButton*> visibleHits() const;
    void moveFocus(QAbstractButton* from, int key);
    bool isFormatTile(const QObject* object) const;

    QStackedWidget* m_pages = nullptr;
    QScrollArea* m_home = nullptr;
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

    // Suche (B3)
    QLineEdit* m_search = nullptr;
    QWidget* m_formatBox = nullptr;
    QList<std::pair<Format, QAbstractButton*>> m_formatTiles;
    QList<templates::SearchFields> m_formatFields;
    QWidget* m_blankRow = nullptr; // «Leere Seite»: Überschrift, Schalter, Kacheln
    QWidget* m_blankBox = nullptr;
    QAbstractButton* m_portrait = nullptr;
    QAbstractButton* m_landscape = nullptr;
    bool m_blankLandscape = false;
    QWidget* m_chipBox = nullptr;
    QButtonGroup* m_chips = nullptr;
    QList<QAbstractButton*> m_swatches;
    QWidget* m_tileBox = nullptr;
    QLabel* m_templateCount = nullptr;
    QLabel* m_templateEmpty = nullptr;
    TemplatesEmptyState* m_templatesMissing = nullptr; // keine Vorlagen gefunden
    QWidget* m_colorRow = nullptr;
    QList<TemplateEntry> m_templates;
    QString m_category; // leer = alle
    templates::ColorBucket m_color = templates::ColorBucket::Unknown;
    QThreadPool* m_pool = nullptr;
    int m_generation = 0;
    int m_pending = 0;       // Vorschaubilder im Hintergrund
    QList<int> m_renderQueue; // ohne eingebettetes Vorschaubild: im Hauptfaden rechnen
    bool m_scanned = false;
    QHash<QString, QImage> m_previewCache; // Pfad|Änderungszeit -> Vorschau (bleibt beim Wiederzeigen)
};

} // namespace vek
