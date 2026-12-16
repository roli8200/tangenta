#pragma once

#include "ImageSearch.h"

#include <QDialog>
#include <QHash>
#include <QThreadPool>

class QCheckBox;
class QDialog;
class QComboBox;
class QHBoxLayout;
class QKeyEvent;
class QLabel;
class QLayout;
class QLineEdit;
class QListWidget;
class QPushButton;
class QToolButton;

namespace vek {

// Die Suche der Bildersuche als eigenes Bedienelement (ROKA 14.12.2026): im Dialog Datei › Bildersuche (Layout::Dialog,
// wie bisher) und im Register «Fotos» der Seitenleiste von «Einfach» (Layout::Compact: schmal, kleinere Kacheln, die
// Quellen einklappbar, ein Klick auf eine Kachel meldet hitClicked). Jede Kachel zeigt Quelle, Urheber und Lizenz;
// lizenzpflichtige Vorschauen (Wasserzeichen) sind sichtbar, aber nicht einfügbar.
class ImageSearchPanel : public QWidget {
    Q_OBJECT

public:
    enum class Layout { Dialog, Compact };
    explicit ImageSearchPanel(Layout layout, QWidget* parent = nullptr);
    ~ImageSearchPanel() override;
    Layout layoutKind() const { return m_layoutKind; }

    // Für Tests und die KI: Suchbegriff setzen, Ergebnisse direkt zeigen
    void setTerm(const QString& term);
    QString term() const;
    void showResults(const QList<imagesearch::Hit>& hits, const QStringList& complaints, bool append = false);
    QStringList checkedSources() const;
    int visibleCount() const;
    // Treffer an Position (in der Liste) einfügbar?
    bool canInsert(int row) const;
    // Treffer an Position (in der Liste), nullptr = keiner
    const imagesearch::Hit* hitAt(int row) const;
    // Auswahl der Auflösung des gewählten Treffers (0 = grösste)
    QComboBox* sizeBox() const { return m_size; }
    // Anzeige auf diese Archive eingrenzen (wie die Kästchen über den Kacheln)
    void showSources(const QStringList& shown);
    void search(bool more = false);
    ImageSearch* engine() const { return m_search; }
    QListWidget* list() const { return m_list; }
    // Betrachter für den Treffer in dieser Listenzeile öffnen (Doppelklick, Leertaste)
    QDialog* showViewer(int row);
    QDialog* viewer() const { return m_viewer; }
    // Globus auf der Kachel und "Im Browser": wie Links geöffnet werden (Tests ersetzen das)
    void setUrlOpener(std::function<void(const QUrl&)> open);
    // Wo der Globus auf einer Kachel zuletzt gezeichnet wurde (Viewport-Koordinaten)
    QRect globeRect(int row) const;
    // Zeile unten (Mehr laden, Auflösung): der Dialog hängt seine Knöpfe an
    QHBoxLayout* bottomRow() const { return m_bottom; }
    // Gewählten Treffer in der gewählten Auflösung herunterladen: danach downloaded() bzw. eine Meldung
    void insertCurrent();
    // Treffer der Listenzeile row herunterladen (Auflösung aus sizeBox, wenn er gewählt ist, sonst die grösste)
    void download(int row, std::function<void(const imagesearch::Hit& hit, const QByteArray& data)> done);
    // Kacheln lassen sich ziehen: Ziehdaten im Format mimeFormat mit der Listenzeile als Text («photo:<Zeile>»)
    void setDragFormat(const QString& mimeFormat);
    // Hinweis oder Fehler unter der Suche zeigen (z.B. «Das Bild liess sich nicht herunterladen.»)
    void showComplaint(const QString& text);

signals:
    void optionsRequested();
    // Gewählter Treffer einfügbar (Knopf «Einfügen» im Dialog)
    void insertableChanged(bool insertable);
    // Nach insertCurrent: das heruntergeladene Bild bzw. SVG
    void downloaded(const imagesearch::Hit& hit, const QByteArray& data);
    // Klick auf eine Kachel (nicht auf den Globus)
    void hitClicked(int row);

private:
    void updateSources();
    void updateDetails();
    void filter();
    void loadPreview(int index, bool fallback = false);
    void setPreview(int index, const QImage& tile);
    void showNoHits();
    void updateViewBoxes();
    void updateViewAll();
    QIcon placeholder(const QString& text) const;

    Layout m_layoutKind = Layout::Dialog;
    int m_tile = 140; // Kachelgrösse (Compact kleiner)
    ImageSearch* m_search = nullptr;
    QLineEdit* m_term = nullptr;
    QComboBox* m_kind = nullptr;
    QCheckBox* m_onlyFree = nullptr;
    QHash<QString, QCheckBox*> m_sourceBoxes;
    QLabel* m_complaints = nullptr;
    QWidget* m_viewRow = nullptr;
    QLayout* m_viewLayout = nullptr;
    QCheckBox* m_viewAll = nullptr;
    QHash<QString, QCheckBox*> m_viewBoxes; // Anzeige je Archiv
    QListWidget* m_list = nullptr;
    QLabel* m_details = nullptr;
    QPushButton* m_more = nullptr;
    QHBoxLayout* m_bottom = nullptr;
    class TileDelegate* m_delegate = nullptr;
    QDialog* m_viewer = nullptr;
    int m_viewerRow = -1;
    int m_viewerToken = 0;
    std::function<void(const QUrl&)> m_openUrl;
    QLabel* m_sizeLabel = nullptr;
    QComboBox* m_size = nullptr;
    QList<imagesearch::Hit> m_hits;
    QString m_lastTerm;
    int m_page = 1;
    bool m_fresh = false; // nächste Antwort ersetzt die Liste
    bool m_busy = false;  // Suche läuft
    int m_generation = 0;   // je neue Trefferliste
    QThreadPool* m_decoder = nullptr; // verkleinert Vorschaubilder im Hintergrund
};

// Datei > Bildersuche: in Bildarchiven und Symbolsammlungen suchen und einfügen (wie die
// Bildersuche in ThurWiki), mit der Suche aus ImageSearchPanel. Nach OK liegen das
// heruntergeladene Bild bzw. SVG in data() und der Treffer in hit().
class ImageSearchDialog : public QDialog {
    Q_OBJECT

public:
    explicit ImageSearchDialog(QWidget* parent = nullptr);
    ~ImageSearchDialog() override;

    const imagesearch::Hit& hit() const { return m_hit; }
    const QByteArray& data() const { return m_data; }
    ImageSearchPanel* panel() const { return m_panel; }

    // Für Tests und die KI: wie ImageSearchPanel
    void setTerm(const QString& term) { m_panel->setTerm(term); }
    void showResults(const QList<imagesearch::Hit>& hits, const QStringList& complaints, bool append = false)
    {
        m_panel->showResults(hits, complaints, append);
    }
    QStringList checkedSources() const { return m_panel->checkedSources(); }
    int visibleCount() const { return m_panel->visibleCount(); }
    bool canInsert(int row) const { return m_panel->canInsert(row); }
    QComboBox* sizeBox() const { return m_panel->sizeBox(); }
    void showSources(const QStringList& shown) { m_panel->showSources(shown); }
    void search(bool more = false) { m_panel->search(more); }
    ImageSearch* engine() const { return m_panel->engine(); }
    QDialog* showViewer(int row) { return m_panel->showViewer(row); }
    QDialog* viewer() const { return m_panel->viewer(); }
    void setUrlOpener(std::function<void(const QUrl&)> open) { m_panel->setUrlOpener(std::move(open)); }
    QRect globeRect(int row) const { return m_panel->globeRect(row); }

signals:
    void optionsRequested();

protected:
    // Escape bei offener grosser Vorschau schliesst nur die Vorschau
    void keyPressEvent(QKeyEvent* event) override;

private:
    ImageSearchPanel* m_panel = nullptr;
    QPushButton* m_insert = nullptr;
    imagesearch::Hit m_hit;
    QByteArray m_data;
};

} // namespace vek
