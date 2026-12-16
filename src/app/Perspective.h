#pragma once

#include <QByteArray>
#include <QHash>
#include <QKeySequence>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QStringList>

#include <array>
#include <functional>
#include <optional>

class QAction;
class QActionGroup;
class QDockWidget;
class QHBoxLayout;
class QMainWindow;
class QMenu;
class QToolButton;
class QWidget;
class QWidgetAction;

namespace vek {

// Perspektiven (ROKA 14.12.2026): gespeicherte Arbeitsplätze wie in Eclipse. Sie ändern nur, was zu sehen ist, nie
// das Dokument: Dokument, Auswahl, Rückgängig und Optionen bleiben beim Wechsel, wie sie sind.
//   «Einfach» (Simple)            Anfänger: verkürzte Menüs, ohne Standardleiste, Hilfsmittel, Farbpalette und
//                                 Andockfenster; dazu die eigenen Bedienelemente der Etappen B1–B3
//   «Fortgeschritten» (Advanced)  die bisherige Oberfläche, unverändert
//   Für Umsteiger (ROKA 15.12.2026): «Adobe® Illustrator®» (Illustrator) und «Adobe® InDesign®» (InDesign) mit allen
//                                 Befehlen von «Fortgeschritten» (volle Menüs); anders sind nur die Anordnung der
//                                 Leisten und Andockfenster und die Tastenkürzel (Tabelle in PerspectiveShortcuts.cpp)
// Eigene Perspektiven («Perspektive speichern unter …») merken die Lage der Leisten und Andockfenster unter einem
// Namen; sie gehören zu einer der eingebauten (Menüs, eigene Bedienelemente und Tastenkürzel wie dort).
// Die Beschreibung der Schnittstelle für die Etappen B1–B3 steht in docs/architecture.md, «Perspektiven».
enum class Perspective { Simple, Advanced, Illustrator, InDesign };

namespace perspective {

// Alle eingebauten in der Reihenfolge der Oberfläche
const QList<Perspective>& all();
// Für Umsteiger: Illustrator und InDesign (volle Menüs wie «Fortgeschritten», eigene Anordnung und Kürzel)
bool forSwitchers(Perspective p);
// Kennung in Einstellungen und Rechnervorgabe: "Simple", "Advanced", "Illustrator" bzw. "InDesign"
QString key(Perspective p);
std::optional<Perspective> fromKey(const QString& key);
// Name in der Oberfläche: «Einfach», «Fortgeschritten», «Adobe® Illustrator®» bzw. «Adobe® InDesign®»
QString displayName(Perspective p);
// Kurze Beschreibung (Frage beim Öffnen, Kurzinfo des Umschalters)
QString description(Perspective p);
// Symbol (perspective-simple, -advanced, -illustrator bzw. -indesign)
QString iconName(Perspective p);
// Markenhinweis zu den Perspektiven für Umsteiger (Über TANGENTA, Hilfe)
QString trademarkNote();

// Vorgabe des Rechners (Schulen, Vereine), wie der globale Vorlagenordner: Windows HKLM\Software\TANGENTA, Linux
// /etc/tangenta/tangenta.ini (Abschnitt [Perspective], Flatpak /run/host/etc/…), macOS ch.tangenta.Tangenta (oberste
// Ebene). VEK_SYSTEM_CONFIG ersetzt die Datei (Tests, auch unter Windows).
//   DefaultPerspective = Simple|Advanced|Illustrator|InDesign   Perspektive, solange der Benutzer noch keine
//                                                               verwendet hat
//   AskPerspective = 0|1                   Vorgabe von «Beim Anlegen und Öffnen nach der Perspektive fragen»
//   UpdateCheck = 0|1                      Wahl beim Installieren «Automatisch nach neuen Versionen suchen» (Setup,
//                                          MSI UPDATECHECK; ROKA 16.12.2026); fehlt sie, fragt TANGENTA einmal
//                                          (UpdateCheck.h). In der ini-Datei oberste Ebene ([General]) oder [Perspective]
struct MachinePolicy {
    std::optional<Perspective> perspective;
    std::optional<bool> ask;
    std::optional<bool> updateCheck;
};
MachinePolicy machinePolicy();
bool readSystemConfig(const QString& file, MachinePolicy* policy);

// Die Frage beim Anlegen und Öffnen gibt es nur im Programm selbst (main.cpp schaltet sie ein), nie in Werkzeugen
// ohne Fenster und nie in Tests, ausser ein Test schaltet sie ausdrücklich ein
void setAskEnabled(bool on);
bool askEnabled();

// Die Menüs mit allen Befehlen (Menüleiste von «Fortgeschritten»), auch während «Einfach» die verkürzten zeigt: für
// Tastenkürzel, eigene Symbolleisten, Optionen › Befehle und die Befehle der KI
QList<QAction*> commandMenus(const QMainWindow* window);

// Die Menüs von «Einfach» (die zentrale Liste). menu = objectName des Menüs von «Fortgeschritten» (Titel und
// Zustände beim Aufklappen kommen von dort); commands = objectName je QAction oder Untermenü (QMenu), "-" = Trennlinie,
// "*" = das ganze Menü von «Fortgeschritten» (Hilfe). Fehlende Kennungen werden übergangen, leere Menüs nicht gezeigt.
// Etappen B1–B3: den eigenen Befehlen einen objectName geben und ihn hier eintragen.
struct SimpleMenu {
    QString menu;
    QStringList commands;
};
const QList<SimpleMenu>& simpleMenus();

// Taste, die beim Schreiben dem Eingabefeld bzw. dem Textwerkzeug gehört (ohne Strg, Alt und Meta, keine
// Funktionstaste): solche Kürzel einer Perspektive gehen über registerShortcut (nie beim Schreiben)
bool isTypingKey(const QKeySequence& key);

// Ist das Andockfenster zu sehen, in einer Reitergruppe als vorderster Reiter? (Hinter einem Reiter gilt ein
// Andockfenster für Qt als sichtbar.)
bool dockInFront(const QMainWindow* window, const QDockWidget* dock);

} // namespace perspective

// Die Perspektive eines Hauptfensters (gehört dem Fenster). Wechselt Menüleiste, Lage der Leisten und Andockfenster,
// die Bedienelemente einer Perspektive und deren Kürzel; das Hauptfenster liefert über Host die Lage seiner Leisten.
class PerspectiveManager : public QObject {
    Q_OBJECT

public:
    // Anbindung an das Hauptfenster (Startseite ohne Dokument: dort sind Leisten und Andockfenster ausgeblendet)
    struct Host {
        std::function<QByteArray()> saveState;                // Lage jetzt (ohne Dokument: die vor der Startseite)
        std::function<void(const QByteArray&)> restoreState;  // Lage herstellen (ohne Dokument: erst beim Verlassen)
        std::function<bool()> layoutHidden;                   // Startseite: Leisten und Andockfenster ausgeblendet
    };

    explicit PerspectiveManager(QMainWindow* window);
    ~PerspectiveManager() override;
    void setHost(Host host) { m_host = std::move(host); }

    Perspective current() const { return m_current; }
    // Name der aktiven eigenen Perspektive, leer = eingebaute
    QString customName() const { return m_custom; }
    // Anzeige: «Einfach», «Fortgeschritten», «Adobe® Illustrator®», «Adobe® InDesign®» oder der Name der eigenen
    QString currentTitle() const;

    // Eingebaute Perspektive wählen (auch aus einer eigenen derselben Stufe heraus)
    void setCurrent(Perspective p);
    // Eigene Perspektive wählen; false = gibt es nicht
    bool setCustom(const QString& name);
    QStringList customNames() const;
    std::optional<Perspective> customLevel(const QString& name) const;
    bool hasCustom(const QString& name) const;
    // Aktuelle Lage unter name speichern (überschreibt eine gleichnamige), Stufe = current(); wird die aktive
    void saveAs(const QString& name);
    // Vorgabe der aktiven Perspektive: eingebaute Lage bzw. die gespeicherte der eigenen
    void reset();
    // Eigene löschen; war sie aktiv, gilt die eingebaute ihrer Stufe
    bool remove(const QString& name);

    // --- Für das Hauptfenster -----------------------------------------------------------------------------------
    // Anordnung ab Werk einer Perspektive für Umsteiger (Illustrator, InDesign): arrange stellt Leisten und
    // Andockfenster, ausgehend von der Lage von «Fortgeschritten»; captureDefaults merkt sich das Ergebnis
    void setDefaultLayout(Perspective p, std::function<void()> arrange);
    // Eingebaute Vorgaben festhalten: vor dem Wiederherstellen der gespeicherten Lage aufrufen (Lage wie neu
    // installiert = «Fortgeschritten»; «Einfach» = davon alle Leisten und Andockfenster aus, ausser shownInSimple;
    // Illustrator und InDesign = die Anordnung aus setDefaultLayout)
    void captureDefaults(const QList<QWidget*>& shownInSimple);
    // Beim Start: Perspektive nach Optionen (Perspektive beim Start), zuletzt verwendeter und Rechnervorgabe wählen und
    // ihre Lage herstellen; legacyAdvancedState = bisheriges window/state (gilt für «Fortgeschritten», bis es eine
    // eigene Ablage gibt)
    void start(const QByteArray& legacyAdvancedState);
    // Beim Beenden: Perspektive, Lage je Perspektive und window/state (Lage von «Fortgeschritten» für ältere Versionen)
    void saveSettings();
    // Gespeicherte Lage einer Perspektive (Tests, Rückfall); leer = noch keine
    QByteArray storedState(Perspective p, const QString& custom = QString()) const;
    // Eingebaute Vorgabe einer Perspektive (Zurücksetzen)
    QByteArray defaultState(Perspective p) const { return m_defaults[std::size_t(p)]; }
    // Die Menüs von «Fortgeschritten» (perspective::commandMenus)
    QList<QAction*> commandMenuActions() const;
    // Sichtbarkeit der angemeldeten Bedienelemente nachführen (nach dem Verlassen der Startseite)
    void refreshWidgets() { applyWidgets(); }

    // Menü Fenster › Perspektive (eingebaute, eigene, Speichern unter, Zurücksetzen, Löschen)
    QMenu* menu() const { return m_menu; }
    // «Alle Befehle: zu «Fortgeschritten» wechseln» (Ende jedes verkürzten Menüs)
    QAction* showAllAction() const { return m_showAll; }
    // Umschalter oben rechts in der Menüleiste: Dropdown mit Symbol und Name der aktuellen Perspektive, Menü = menu()
    // (in der Ecke der Menüleiste, links neben den Knöpfen eines maximierten Dokumentfensters)
    QToolButton* switcher() const { return m_switch; }
    // Eintrag einer eingebauten Perspektive in Fenster › Perspektive (auch im Menü des Umschalters)
    QAction* chooseAction(Perspective p) const { return m_choose[std::size_t(p)]; }

    // --- Für die Etappen B1–B3 ---------------------------------------------------------------------------------
    // Bedienelement, das nur zu einer Perspektive gehört: wird beim Wechsel ein- bzw. ausgeblendet. Leisten und
    // Andockfenster (mit objectName) behalten in ihrer Perspektive die gespeicherte Sichtbarkeit (neu: sichtbar); in
    // der anderen sind sie immer aus, auch wenn deren gespeicherte Lage etwas anderes sagt.
    void registerWidget(QWidget* widget, Perspective p);
    QList<QWidget*> registeredWidgets(Perspective p) const;
    // Kürzel nur in einer Perspektive (B1: T, R, C, L in «Einfach»): die Aktion hängt am Hauptfenster, ihr Kürzel
    // (action->shortcut() beim Anmelden) gilt nur in p und nie beim Schreiben (Eingabefeld mit Fokus oder typing()
    // des Hauptfensters, z. B. Textwerkzeug). Befehle mit demselben Kürzel (T = Oben ausrichten) ruhen so lange.
    void registerShortcut(QAction* action, Perspective p);
    // Tastenkürzel einer Perspektive für einen vorhandenen Befehl (Umsteiger): solange p gilt, hat action vorne die
    // Tasten keys (die Menüs zeigen sie); seine übrigen Kürzel bleiben, sofern die Perspektive die Taste nicht anders
    // belegt. Befehle mit denselben Tasten ruhen so lange. Nur für Tasten mit Strg oder Alt und Funktionstasten
    // (perspective::isTypingKey: sonst registerShortcut)
    void assignShortcut(QAction* action, Perspective p, const QList<QKeySequence>& keys);
    // Schreibt der Benutzer gerade (Textwerkzeug)? Dann greifen die Kürzel der Perspektive nicht
    void setTypingGuard(std::function<bool()> typing) { m_typing = std::move(typing); }
    // Nach dem Neusetzen der Tastenkürzel (Optionen): gleich belegte Befehle wieder ruhen lassen
    void refreshShortcuts();

signals:
    // Nach jedem Wechsel (Stufe oder eigene Perspektive), auch nach Zurücksetzen
    void changed(vek::Perspective p);
    // Liste der eigenen Perspektiven geändert
    void customListChanged();
    // Die Kürzel sind neu verteilt (Wechsel, Optionen › Befehle): z. B. die Kurzinfos der Werkzeuge nachführen
    void shortcutsRefreshed();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    struct Registered {
        QPointer<QWidget> widget;
        Perspective perspective;
    };
    struct Shortcut {
        QPointer<QAction> action;
        Perspective perspective;
        QList<QKeySequence> keys;
    };
    struct Custom {
        QString name;
        Perspective level = Perspective::Advanced;
        QByteArray definition; // gespeichert mit «Speichern unter»
    };
    enum class Mode { Initial, Switch, Discard };
    QString stateKey(Perspective p, const QString& custom) const;
    QByteArray defaultState(Perspective p, const QString& custom) const;
    void activate(Perspective p, const QString& custom, Mode mode);
    void switchLater(const std::function<void()>& fn);
    void applyLevel();
    void applyMenus();
    void buildSimpleMenus();
    void applyWidgets();
    void syncSwitch();
    void adoptCorner();
    void createMenuActions();
    void fillMenu();
    void loadCustoms();
    void storeCustoms() const;
    int customIndex(const QString& name) const;
    QStringList knownWidgets(Perspective p) const;
    bool typingNow() const;

    QMainWindow* m_window;
    Host m_host;
    Perspective m_current = Perspective::Advanced;
    QString m_custom;
    bool m_started = false;
    std::array<QByteArray, 4> m_defaults; // je Perspective
    QHash<int, std::function<void()>> m_layouts; // Perspective -> Anordnung ab Werk (Umsteiger)
    QList<Custom> m_customs;
    // Lage je Perspektive in dieser Sitzung (stateKey -> saveState); beim Beenden in die Einstellungen
    QHash<QString, QByteArray> m_states;
    QHash<QString, QStringList> m_known; // stateKey -> Bedienelemente der Perspektive, die in der Lage vorkommen

    QMenu* m_menu = nullptr;
    QAction* m_showAll = nullptr;
    QToolButton* m_switch = nullptr; // Dropdown
    static constexpr int kSwitchTextWidth = 170; // längere Namen in der Mitte gekürzt (passt auch bei 1024 Pixel Breite)
    // Ecke oben rechts: Umschalter und daneben die Knöpfe des maximierten Dokumentfensters (QMdiSubWindow legt sie sonst
    // an Stelle des Umschalters in die Ecke)
    QWidget* m_corner = nullptr;
    QHBoxLayout* m_cornerLayout = nullptr;
    // Menüleisten: alle Befehle bzw. verkürzt
    QList<QAction*> m_advancedMenus;
    QList<QAction*> m_simpleBar;
    QList<QMenu*> m_simpleMenus;
    bool m_simpleBuilt = false;
    // Hält die Menüs von «Fortgeschritten» in «Einfach» am Fenster: ihre Kürzel gelten weiter
    QWidget* m_shortcutHolder = nullptr;

    QList<Registered> m_registered;
    QList<Shortcut> m_shortcuts;
    QList<Shortcut> m_assigned; // assignShortcut: Tasten vorhandener Befehle je Perspektive
    QList<QPointer<QAction>> m_suspended; // Befehle, deren Kürzel gerade ruhen oder ergänzt sind
    bool m_filterInstalled = false;
    std::function<bool()> m_typing;
    // Fenster › Perspektive: feste Einträge (bleiben beim Neuaufbau des Menüs dieselben Objekte)
    QActionGroup* m_menuGroup = nullptr;
    std::array<QAction*, 4> m_choose{}; // je Perspective
    QWidgetAction* m_switchersCaption = nullptr; // Überschrift «Für Umsteiger»
    QAction* m_saveAsAction = nullptr;
    QAction* m_resetAction = nullptr;
    QAction* m_removeAction = nullptr;
};

} // namespace vek
