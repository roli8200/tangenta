#pragma once

#include <QFrame>
#include <QIcon>
#include <QList>
#include <QPointer>
#include <QString>
#include <QStringList>

#include <functional>

class QAction;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QMainWindow;

namespace vek {

// Befehlssuche (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil C): eine Suchzeile über alle Befehle
// beider Perspektiven (auch die, die «Einfach» in seinen kurzen Menüs nicht zeigt) und über die Abschnitte der Hilfe.
// Ein Treffer zeigt Menüpfad und Tastenkürzel; ein grauer Befehl nennt den Grund. Eingabe führt den Befehl aus bzw.
// öffnet die Hilfe an dieser Stelle. Ohne Oberfläche: die Liste und die Suche; den Aufklapper baut CommandSearchPopup.
namespace commandsearch {

struct Entry {
    enum class Kind { Command, Help };
    Kind kind = Kind::Command;
    QPointer<QAction> action; // Befehl
    QString key;              // Kennung für «Zuletzt verwendet»: objectName, sonst der Menüpfad mit Befehl
    QString title;            // Name ohne & («Auflösung mit KI erhöhen …»)
    QString path;             // Menüpfad ohne den Befehl («Bitmaps», «Hilfe»), Hilfe: Kapitel
    QString shortcut;         // Tastenkürzel wie im Menü, leer = keines
    QIcon icon;
    bool enabled = true;
    bool checkable = false;
    bool checked = false;
    QString reason;  // grauer Befehl: warum (leer = allgemeiner Hinweis)
    QString topic;   // Hilfe: Kennung des Abschnitts
    QString excerpt; // Hilfe: Anfang des Abschnitts
    QString search;  // vereinheitlichte Stichwörter (Kurzinfo, Statuszeile, Kennung)
};

// Text eines Menüeintrags ohne & und Tabulator («&Datei» -> «Datei»)
QString plainText(const QString& menuText);

// Alle Befehle eines Hauptfensters: die Menüs mit allen Befehlen (perspective::commandMenus), Befehle, die nur die
// kurzen Menüs von «Einfach» haben, und die Werkzeuge. Untermenüs werden vorher wie beim Aufklappen aufgefrischt
// (aboutToShow), damit Zustände und Listen (zuletzt geöffnet) stimmen. reason liefert für graue Befehle den Grund.
// Ausgelassen: Trennlinien, unsichtbare Einträge und Aktionen mit der Eigenschaft «commandSearchSkip».
QList<Entry> commands(QMainWindow* window, const std::function<QString(const QAction*)>& reason = {});

// Abschnitte der Hilfe (Überschriften mit Kennung) in der Sprache der Hilfe; einmal gelesen
const QList<Entry>& helpSections();

// Treffer zu query, die besten zuerst: Wortanfang im Namen vor Name, Menüpfad, Stichwörtern (Hilfe: dazu wie oft der
// Abschnitt die Wörter nennt); bei gleicher Güte die ausführbaren vor den grauen. cutoff: schwächere Treffer als
// cutoff × bester fallen weg. Leere Suche = nichts
QList<Entry> match(const QList<Entry>& entries, const QString& query, int limit, double cutoff = 0.0);

// Zuletzt ausgeführte Befehle (Kennungen, neueste zuerst; QSettings commandSearch/recent)
QStringList recent();
void remember(const QString& key);

} // namespace commandsearch

// Aufklapper der Befehlssuche: Suchfeld, darunter die Treffer in Gruppen («Befehle», «Hilfe»; ohne Suchwort
// «Zuletzt verwendet» und «Vorschläge»), unten die Tasten. Pfeiltasten wählen, Eingabe führt aus, Esc schliesst.
class CommandSearchPopup : public QFrame {
    Q_OBJECT

public:
    struct Hooks {
        std::function<QList<commandsearch::Entry>()> commands; // beim Öffnen einmal gelesen
        std::function<QStringList()> suggestions;               // Kennungen für «Vorschläge» (ohne Suchwort)
        std::function<void(const QString& topic)> showHelp;
        std::function<void(const QString& text)> searchHelp; // Volltextsuche im Hilfefenster
    };

    explicit CommandSearchPopup(Hooks hooks, QWidget* parent = nullptr);

    QLineEdit* field() const { return m_field; }
    QListWidget* list() const { return m_list; }
    QLabel* status() const { return m_status; }
    void setQuery(const QString& text);
    // Zeilen mit Treffern (ohne Überschriften), in der Reihenfolge der Liste
    QList<commandsearch::Entry> shownEntries() const;
    int currentEntry() const; // Index in shownEntries, -1 = keiner
    void setCurrentEntry(int index);
    // Treffer ausführen: Befehl (nach dem Schliessen), Hilfe öffnen; grauer Befehl: nur der Grund unten
    bool activate(int index);
    // Unter anchor (rechtsbündig) bzw. oben mittig über window aufklappen
    void popup(QWidget* window, QWidget* anchor = nullptr);

signals:
    // Ein Befehl wurde ausgeführt (Kennung)
    void commandRun(const QString& key);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void refill();
    void addHeader(const QString& text);
    void addEntry(const commandsearch::Entry& entry);
    void moveCurrent(int step);

    Hooks m_hooks;
    QList<commandsearch::Entry> m_commands;
    QList<commandsearch::Entry> m_shown;
    QLineEdit* m_field = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_status = nullptr;
    QLabel* m_keys = nullptr;
};

} // namespace vek
