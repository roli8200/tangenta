#pragma once

#include <QWidget>

class QLabel;
class QMenu;
class QTabBar;
class QToolButton;

namespace vek {

class BusySpinner;
class Document;

// Sprachleiste über dem Lineal (mehrsprachige Dokumente, ROKA 30.11., Vorschlag A): ein Reiter je Sprache mit dem
// Zustand der aktuellen Seite (Punkt: grün übersetzt, grau noch nicht übersetzt, orange veraltet), «+» für eine neue
// Sprache, rechts der Zustand in Worten mit dem passenden Knopf, «Nebeneinander» (Vorschlag D) und weitere Befehle.
// Nur sichtbar, wenn das Dokument mehrere Sprachen hat.
class LanguageBar : public QWidget {
    Q_OBJECT

public:
    explicit LanguageBar(QWidget* parent = nullptr);
    // Punkt in der Farbe eines Zustands (auch für die Seitenreiter)
    static QIcon stateIcon(int state);
    // Stand übernehmen (Sprachen, aktive Sprache, Zustand der Seite index)
    void sync(const Document& doc, int pageIndex);
    // Während eine Übersetzung läuft: Text und Abbrechen statt des Knopfs
    void setWorking(const QString& text);
    void setCompare(const QString& code);

signals:
    void languageRequested(const QString& code);
    void addRequested();
    void translatePageRequested();
    void translateAllRequested();
    void translateWholeRequested(); // ganze Seite neu übersetzen
    void refreshRequested();
    void removeRequested(const QString& code);
    void compareRequested(const QString& code); // leer = aus
    void abortRequested();

private:
    QTabBar* m_tabs = nullptr;
    QToolButton* m_add = nullptr;
    QLabel* m_state = nullptr;
    BusySpinner* m_spinner = nullptr;
    QToolButton* m_action = nullptr;
    QToolButton* m_compare = nullptr;
    QMenu* m_compareMenu = nullptr;
    QToolButton* m_more = nullptr;
    QMenu* m_moreMenu = nullptr;
    QStringList m_codes;
    QString m_active;
    QString m_compareCode;
    QString m_working;
    bool m_syncing = false;
    enum class Action { None, Translate, Retranslate, Create, Abort } m_actionKind = Action::None;
};

} // namespace vek
