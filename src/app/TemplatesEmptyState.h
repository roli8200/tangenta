#pragma once

#include <QUrl>
#include <QWidget>

#include <functional>

class QLabel;
class QPushButton;

namespace vek {

// Leerer Zustand, wenn die Suche in den Vorlagenordnern nichts findet (ROKA 15.12.2026; Register «Vorlagen» von «Einfach»
// und Startseite): Symbol, «Keine Vorlagen gefunden», ein Satz warum (die Vorlagen bringt das Setup; gesucht wird im
// Ordner …), «Ordner wählen …» (globaler Vorlagenordner wie Extras › Optionen › Global › Vorlagen) und unter Windows
// «Vorlagen mit dem Setup installieren …» («Ändern» des installierten Setups, sonst die Download-Seite tangenta.ch).
class TemplatesEmptyState : public QWidget {
    Q_OBJECT

public:
    explicit TemplatesEmptyState(QWidget* parent = nullptr);
    // Ordner und Knöpfe neu (anderer Ordner, Vorgabe der IT)
    void refresh();
    QPushButton* chooseButton() const { return m_choose; }
    QPushButton* setupButton() const { return m_setup; } // nullptr ausserhalb von Windows
    QLabel* reasonLabel() const { return m_reason; }

    // Befehl «Ändern» des installierten Setups (Uninstall-Eintrag von TANGENTA, ModifyPath; das Setup vor dem MSI), leer =
    // keiner gefunden
    static QString setupModifyCommand();
    // Für Tests: Ordnerwahl, Starten eines Programms und Öffnen einer Webseite ersetzen (leer = wieder die echten)
    static void setFolderChooser(std::function<QString(QWidget* parent, const QString& start)> chooser);
    static void setLauncher(std::function<bool(const QString& program, const QStringList& arguments)> launch,
                            std::function<void(const QUrl&)> openUrl);

signals:
    // Der globale Vorlagenordner wurde geändert: neu einlesen
    void folderChanged();

private:
    void chooseFolder();
    void runSetup();
    QLabel* m_reason = nullptr;
    QPushButton* m_choose = nullptr;
    QPushButton* m_setup = nullptr;
};

} // namespace vek
