#pragma once

#include <QHash>
#include <QWidget>

class QLineEdit;
class QListWidget;
class QTextBrowser;
class QTreeWidget;
class QTreeWidgetItem;

namespace vek {

// Benutzerhilfe (Hilfe > Hilfe-Inhalt, F1): Inhaltsverzeichnis mit Kapiteln und Abschnitten,
// Volltextsuche über alle Seiten, Anzeige im QTextBrowser. Die Seiten erzeugt
// tools/build-help.py aus docs/help/<sprache>/*.md; sie liegen als Ressource unter :/help/<sprache>/.
class HelpWindow : public QWidget {
    Q_OBJECT

public:
    explicit HelpWindow(QWidget* parent = nullptr);

    // Sprache der Hilfe zur Oberflächensprache (gibt es sie nicht: Englisch, sonst Deutsch)
    static QString helpLanguage(const QString& uiLanguage);
    // Seite zu einer Kennung (z.B. «dlg-cutout-assistant»), leer = unbekannt
    QString pageFor(const QString& topic) const;
    // Kennung anzeigen; unbekannte Kennungen zeigen die Startseite
    void showTopic(const QString& topic);
    // Suche: Seiten (Dateinamen), die alle Wörter enthalten, nach Treffern geordnet
    QStringList search(const QString& text) const;
    // Suchfeld füllen und die Treffer zeigen (Befehlssuche: «In der ganzen Hilfe suchen»)
    void setSearchText(const QString& text);
    QString currentPage() const;
    QTextBrowser* browser() const { return m_browser; }

    // Hilfe-Fenster öffnen bzw. nach vorn holen. Ist ein modaler Dialog offen, gehört das Fenster
    // zu ihm (sonst wäre es gesperrt) und schliesst mit ihm.
    static HelpWindow* open(QWidget* mainWindow, const QString& topic);

protected:
    // Escape: erst die Suche leeren, dann das Fenster schliessen
    void keyPressEvent(QKeyEvent* event) override;

private:
    void loadContents();
    void runSearch();
    QString m_base; // :/help/<sprache>/
    QHash<QString, QString> m_anchors; // Kennung -> Seite (ohne .html)
    QHash<QString, QString> m_text;    // Seite -> Klartext (Suche)
    QTreeWidget* m_tree = nullptr;
    QLineEdit* m_search = nullptr;
    QListWidget* m_results = nullptr;
    QTextBrowser* m_browser = nullptr;
};

} // namespace vek
