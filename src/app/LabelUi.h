#pragma once

#include <QFrame>
#include <QString>

class QAbstractButton;
class QLabel;
class QToolButton;

namespace vek {

// Gemeinsame Bildsprache des Andockfensters «Etiketten» (ROKA 21.12.2026): Kopfzeile eines Abschnitts und der Knopfstil.
// Knöpfe der Etiketten tragen die Eigenschaft lbtn="true" (gleiche Höhe, gleiche Abstände); accent="true" ist der eine
// hervorgehobene Knopf je Abschnitt, flatlink="true" ein leiser Textknopf.
namespace labelui {
QString buttonCss();
// Knopf für den Stil vorbereiten (Eigenschaft, Zeiger, kein Fokus) und seine Mindestbreite nach dem Text setzen
void style(QAbstractButton* button, bool accent = false);
void setAccent(QAbstractButton* button, bool accent);
} // namespace labelui

// Kopfzeile eines Abschnitts: Pfeil und Titel links, rechts leise ein Zusatztext, darunter eine dünne Trennlinie. Mit
// setCollapsible(true) klappt ein Klick den Abschnitt auf und zu; der Zustand wird je Abschnitt in QSettings gemerkt
// («labelDock/<Schlüssel>Open»). Der Abschnitt selbst zeigt oder verbirgt seinen Inhalt nach toggled().
class LabelSectionHeader : public QFrame {
    Q_OBJECT

public:
    LabelSectionHeader(const QString& title, const QString& settingsKey, QWidget* parent = nullptr);

    void setInfo(const QString& text);
    QString info() const { return m_info; }
    void setCollapsible(bool collapsible);
    bool collapsible() const { return m_collapsible; }
    // Gemerkter Zustand (unabhängig davon, ob der Abschnitt gerade zuklappbar ist)
    bool isOpen() const { return m_open; }
    void setOpen(bool open);
    QLabel* titleLabel() const { return m_title; }
    QLabel* infoLabel() const { return m_infoLabel; }
    QToolButton* arrowButton() const { return m_arrow; }

signals:
    void toggled(bool open);

protected:
    void mousePressEvent(QMouseEvent* e) override;
    void resizeEvent(QResizeEvent* e) override;

private:
    void updateInfo();
    void updateArrow();

    QString m_key;
    QString m_info;
    QToolButton* m_arrow = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_infoLabel = nullptr;
    bool m_collapsible = false;
    bool m_open = true;
};

} // namespace vek
