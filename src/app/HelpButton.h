#pragma once

#include <QObject>
#include <QString>

#include <functional>

class QDialog;
class QDockWidget;
class QToolButton;
class QWidget;

namespace vek {

// «?»-Knopf (ROKA 08.12.): Dialoge bekommen ihn oben rechts, Andockfenster in der Titelleiste links neben Abdocken
// und Schliessen. Ein Klick öffnet die Hilfe an der Kennung des Fensters, wie F1 dort.
//
// Dialoge: anwendungsweiter Ereignisfilter beim ersten Zeigen. Einen Knopf gibt es nur, wenn topicFor eine Kennung
// liefert; Meldungen, Datei-, Eingabe- und Fortschrittsfenster von Qt bleiben ohne. Abschalten je Dialog mit
// dialog->setProperty(HelpButtons::EnableProperty, false). Der Knopf überdeckt nichts: Ist die Ecke oben rechts
// belegt (Eingabefeld, Knopf, Rahmen), rückt der Inhalt um die Knopfhöhe nach unten; frei bleibt sie z. B. neben
// Registern oder kurzen Überschriften.
class HelpButtons final : public QObject {
    Q_OBJECT

public:
    using TopicFor = std::function<QString(const QWidget*)>;
    using Show = std::function<void(const QString&)>;

    // Eigenschaft am Dialog: false = kein «?»-Knopf
    static constexpr char EnableProperty[] = "helpButton";
    // objectName des Knopfs
    static constexpr char ButtonName[] = "helpButton";

    // Richtet den Filter für alle Dialoge ein, solange parent lebt
    HelpButtons(TopicFor topicFor, Show show, QObject* parent);

    // Knopf in die Titelleiste eines Andockfensters
    void addTo(QDockWidget* dock);
    // «?»-Knopf eines Dialogs oder Andockfensters, sonst nullptr
    static QToolButton* buttonOf(const QWidget* window);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void addTo(QDialog* dialog);
    QToolButton* createButton(QWidget* window, const QString& toolTip) const;

    TopicFor m_topicFor;
    Show m_show;
};

} // namespace vek
