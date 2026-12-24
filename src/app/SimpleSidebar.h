#pragma once

#include "Node.h"

#include <QDockWidget>
#include <QHash>
#include <QIcon>
#include <QPointer>
#include <QStringList>

#include <functional>
#include <optional>

class QAction;
class QButtonGroup;
class QLabel;
class QMainWindow;
class QMimeData;
class QScrollArea;
class QStackedWidget;
class QToolButton;
class QVBoxLayout;

namespace vek {

class Canvas;
class DrawObject;
class Editor;
class PerspectiveManager;
class SuperClipObject;

// Seitenleiste von «Einfach» (ROKA 14.12.2026, Etappe B1): Andockfenster links (objectName simpleSidebar, nur in
// «Einfach», ohne Schliessen und Abdocken) mit einer schmalen Leiste der Register (Symbol und Name je Register) und
// einer Schublade mit dem aktiven Register. Ein Klick auf das aktive Register klappt die Schublade zu.
// Register (Kennungen): vorlagen, layouts, elemente, text, fotos, bildersuche, marke, ki, etiketten, ebenen (SimpleRegisters.h,
// SimpleLayouts.h). Reicht die Höhe nicht für alle Knöpfe, werden sie kompakter (kleinere Symbole und Schrift, zuletzt
// nur Symbole); die Leiste lässt sich zudem rollen.
// Dazu die Buchstaben T, R, C, L (Text, Rechteck, Kreis, Linie mitten auf der Seite) und das Ablegen auf der Seite: Formen
// und Fotos aus der Leiste, Bilder auf einen Fotorahmen (SuperClip) aus Leiste und Dateimanager.
class SimpleSidebar : public QDockWidget {
    Q_OBJECT

public:
    // Was die Leiste vom Hauptfenster braucht (MainWindow füllt das im Konstruktor)
    struct Hooks {
        std::function<void(const QString& topic)> showHelp;   // «?» je Register
        std::function<void()> importImage;                    // «Bild einfügen …» (Datei › Importieren)
        std::function<void()> insertQrCode;                   // QR-Code (Dialog wie Bearbeiten › QR-Code einfügen)
        std::function<void()> insertBarcode;                  // Strichcode (wie Bearbeiten › Strichcode einfügen)
        std::function<void()> insertQrBill;                   // Schweizer QR-Rechnung (wie Bearbeiten › Schweizer QR-Rechnung)
        std::function<void()> linkCi;                         // «CI-Paket verknüpfen …» (vorhandener Dialog)
        std::function<void(const QString& path)> openTemplate; // Vorlage als neues Dokument (mit der Frage nach der Perspektive)
        std::function<void(QWidget* parent)> imageSearchOptions; // Schlüssel der Bildersuche (Optionen › Global › Bildersuche)
        std::function<void(const QString& text)> message;     // Meldung in der Statusleiste
    };

    SimpleSidebar(QMainWindow* window, Editor& editor, Canvas& canvas, Hooks hooks);
    ~SimpleSidebar() override;

    // --- Register (für Etappe C) -------------------------------------------------------------------------------------
    // Register anhängen: Kennung (z.B. "ki"), Name in der Leiste, Symbol, Inhalt (gehört danach der Leiste). scroll: in
    // einen senkrechten Rollbereich (Inhalte mit eigenen Listen ohne)
    void addRegister(const QString& id, const QString& title, const QIcon& icon, QWidget* content, bool scroll = true);
    // Inhalt eines Registers ersetzen (Etappe C: setRegisterWidget("ki", SimpleKiPanel)); der alte wird gelöscht
    void setRegisterWidget(const QString& id, QWidget* content);
    QWidget* registerWidget(const QString& id) const;
    // Breite der Schublade, solange dieses Register offen ist (0 = die übliche); «etiketten» ist breiter
    void setRegisterWidth(const QString& id, int drawerWidth);
    int drawerWidth() const;
    // Register zeigen (Schublade auf); leere Kennung = Schublade zu
    void setCurrent(const QString& id);
    QString current() const { return m_expanded ? m_current : QString(); }
    bool isExpanded() const { return m_expanded; }
    QStringList registers() const { return m_order; }
    QToolButton* registerButton(const QString& id) const;
    // Hilfe-Kennung je Register: simple-<id>, solange die deutsche Hilfe sie nicht kennt der nächste vorhandene Abschnitt
    static QString helpTopic(const QString& id);

    // --- Einfügen (Register, Buchstaben, Ablegen) --------------------------------------------------------------------
    // Format der Ziehdaten aus der Leiste: «shape:<Kennung>», «frame:<Kennung>», «text:<Stufe>», «photo:<Zeile>» (Bildersuche),
    // «layout:<Kennung>», «docimage:<Schlüssel>» (Fotos › Bilder im Dokument)
    static QString mimeFormat();
    Editor& editor() const { return m_editor; }
    Canvas& canvas() const { return m_canvas; }
    const Hooks& hooks() const { return m_hooks; }
    // Element (Kennung wie in den Ziehdaten ohne «shape:»/«frame:», SimpleElements.h) mitten auf der Seite bzw. an at;
    // gewählt, ein Rückgängig-Schritt. Raster füllen den Satzspiegel, Hintergründe die Seite (Ebene «Hintergrund»,
    // bg-none entfernt ihn), Diagramme lösen ihren Befehl im Hauptfenster aus, «Mehr» die Dialoge (Hooks)
    NodeId insertElement(const QString& id, std::optional<QPointF> at = std::nullopt);
    // Text der Stufe heading | subtitle | body (Text-Register), bzw. mit Absatzstil styleName
    NodeId insertText(const QString& level, std::optional<QPointF> at = std::nullopt, const QString& styleName = QString());
    // Bild (Datei-Inhalt): in den gewählten bzw. angegebenen Fotorahmen, sonst als Bild mitten auf der Seite bzw. an at
    NodeId insertImage(const QByteArray& data, const QString& name, std::optional<QPointF> at = std::nullopt, NodeId frame = 0);
    // Gewählter Fotorahmen (SuperClip, leer oder mit einem Bild; auch der einzige in einer gewählten Gruppe), sonst 0
    NodeId selectedPhotoFrame() const;
    // Ziel von «Bild einfügen …»: der gewählte Fotorahmen, ohne Auswahl der einzige leere Rahmen der Seite, sonst 0
    NodeId importTargetFrame() const;
    // Fotorahmen unter einem Punkt der Seite (oberster), sonst 0
    NodeId photoFrameAt(const QPointF& doc) const;
    static bool isPhotoFrame(const SuperClipObject& clip);
    // Die Befehle der Buchstaben (objectName simpleInsertText, simpleInsertRectangle, simpleInsertEllipse, simpleInsertLine)
    QList<QAction*> letterActions() const { return m_letters; }
    // Leere Fotorahmen der aktuellen Seite, die gerade den Platzhalter «Foto hierher ziehen» zeigen (nur in «Einfach»)
    QList<NodeId> placeholderFrames() const;
    // Layout (basiclayout::all) auf die aktuelle Seite, ein Rückgängig-Schritt. Liegt schon etwas auf der Seite, fragt
    // die Leiste (objectName simpleLayoutQuestion: «Layout hinzufügen», «Seite ersetzen», Abbrechen, «Nicht mehr fragen»),
    // ausser die Antwort ist gespeichert (simple::layoutMode). false = abgebrochen oder unbekannt
    bool applyLayout(const QString& id);
    // Layouts setzen Hilfslinien an die Kanten ihrer Felder («Einfügen › Layout …» in «Fortgeschritten»)
    void setLayoutGuides(bool on) { m_layoutGuides = on; }
    bool layoutGuides() const { return m_layoutGuides; }
    // Dichte der Registerknöpfe: normal, compact (kleiner) oder tight (nur Symbole), nach der verfügbaren Höhe
    QString railDensity() const;

signals:
    // Ein Layout liegt auf der Seite (auch aus Einfügen › Layout … in «Fortgeschritten»)
    void layoutApplied(const QString& id);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void createRegisters();
    void updateWidth();
    void fitRail();
    void dropOnCanvas(const QMimeData* mime, const QPointF& doc);

    QMainWindow* m_window;
    Editor& m_editor;
    Canvas& m_canvas;
    Hooks m_hooks;
    QWidget* m_rail = nullptr;
    QScrollArea* m_railScroll = nullptr;
    QVBoxLayout* m_railLayout = nullptr;
    int m_railHeight = -1; // Höhe, für die die Dichte zuletzt bestimmt wurde
    QWidget* m_drawer = nullptr;
    QLabel* m_drawerTitle = nullptr;
    QToolButton* m_help = nullptr;
    QStackedWidget* m_stack = nullptr;
    QButtonGroup* m_buttons = nullptr;
    struct Register {
        QString title;
        QToolButton* button = nullptr;
        QWidget* page = nullptr;    // Seite im Stapel (Rollbereich oder Halter)
        QPointer<QWidget> content;
        bool scroll = true;
        int width = 0; // Breite der Schublade (0 = kDrawerWidth)
    };
    QHash<QString, Register> m_registers;
    QStringList m_order;
    QString m_current;
    bool m_expanded = true;
    bool m_layoutGuides = false; // setLayoutGuides
    QList<QAction*> m_letters;
    QPointer<QWidget> m_placeholders; // Platzhalter «Foto hierher ziehen» über leeren Fotorahmen (Kind der Zeichenfläche)
    QPointer<PerspectiveManager> m_perspectives;
    bool simpleActive() const;
};

} // namespace vek
