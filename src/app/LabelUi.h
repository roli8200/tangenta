#pragma once

#include <QFrame>
#include <QList>
#include <QString>
#include <QToolButton>

class QAbstractButton;
class QLabel;

namespace vek {

// Gemeinsame Bildsprache des Andockfensters «Etiketten» (ROKA 23.12.2026, nach Art der Werkbank-Ansichten): je Abschnitt eine ruhige
// Kopfzeile, höchstens eine flache Werkzeugzeile (Symbole, Rahmen nur unter der Maus, gedrückt oder eingeschaltet), Eigenschaftszeilen
// mit grauer Bezeichnung links und dem Wert rechts auf einer gemeinsamen Fluchtlinie, Befehle wie «Bogen wechseln …» als Link. Ein
// gerahmter Knopf steht nur bei den Druckbefehlen. Alle Steuerelemente einer Zeile sind kRow hoch, Ränder und Abstände folgen dem 8er-Raster.
namespace labelui {
inline constexpr int kRow = 24;    // Höhe aller Steuerelemente einer Zeile
inline constexpr int kMargin = 8;  // Rand links und rechts in jedem Abschnitt
inline constexpr int kGap = 8;     // Abstand zwischen Zeilen und Gruppen
inline constexpr int kTight = 4;   // Abstand innerhalb einer Gruppe
inline constexpr int kPrintRow = 28; // Höhe der Druckbefehle

// Stylesheet der Etiketten: Druckknöpfe (lprint), Bezeichnungen der Eigenschaftszeilen (lprop), Nebentext (muted), Trennstriche (lsep).
// Werkzeugknöpfe, Links und die Auswahl zeichnen sich selbst.
QString css();
// Schmale, ruhige Rollbalken (Liste, Rollbereich des Andockfensters)
QString scrollBarCss();
// Flacher Werkzeugknopf: Symbol 16 px, Kurzinfo; text ist der Befehlsname (Kurzinfo, Vorlesen) und steht nur mit showText neben dem Symbol
QToolButton* toolButton(QWidget* parent, const QString& name, const QString& iconName, const QString& text, const QString& tip, bool showText = false);
// Befehl als Link (blau, unterstrichen unter der Maus)
QToolButton* linkButton(QWidget* parent, const QString& name, const QString& text, const QString& tip);
// Bezeichnung einer Eigenschaftszeile (grau, feste Breite: alle Werte des Andockfensters beginnen auf derselben Linie)
QLabel* propertyLabel(const QString& text, QWidget* parent);
int propertyColumn();
// Senkrechter Trennstrich zwischen Gruppen einer Werkzeugzeile
QFrame* separator(QWidget* parent);
// Hervorhebung eines Werkzeugknopfs (blau, mit Text): «Importieren …» bei leerer Liste
void setAccent(QAbstractButton* button, bool accent);
// Stil nach einer Änderung einer Eigenschaft neu anwenden
void repolish(QWidget* widget);
} // namespace labelui

// Flacher Werkzeugknopf, selbst gezeichnet, damit alle Knöpfe exakt gleich aussehen (unabhängig vom Systemstil): Fläche und 1-px-Rahmen nur
// unter der Maus, gedrückt oder eingeschaltet; Symbol, Text und der Menüwinkel stehen dicht beieinander und gehören zu einem Ziel
class LabelToolButton : public QToolButton {
public:
    explicit LabelToolButton(QWidget* parent = nullptr);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    // Befehl als Link: blauer Text ohne Rand, unterstrichen unter der Maus; so breit wie der Text (bündig an beiden Kanten)
    void setLink(bool link) { m_link = link; }
    // Quadratischer Symbolknopf mit immer sichtbarem, schwachem Rahmen; eingeschaltet blau getönt mit blauem Rahmen
    void setFramed(bool framed) { m_framed = framed; }

protected:
    void paintEvent(QPaintEvent* e) override;

private:
    QFont contentFont() const;
    bool m_link = false;
    bool m_framed = false;
};

// Auswahl, die wie ein Kombinationsfeld des Systemstils aussieht und ein Menü öffnet (Gestaltung: Einträge, Neu, Umbenennen, Löschen).
// Ein QToolButton, damit das Menü Untermenüs und Befehle tragen kann; der Text wird bei Platzmangel gekürzt (ganz in der Kurzinfo).
class LabelComboButton : public QToolButton {
public:
    explicit LabelComboButton(QWidget* parent = nullptr);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* e) override;
};

// Kopfzeile eines Abschnitts: Pfeil (nur zuklappbar), Schrittnummer leise, Titel halbfett, rechts leise ein Zusatztext, darunter eine feine
// Linie. Mit setCollapsible(true) klappt ein Klick den Abschnitt auf und zu; der Zustand wird je Abschnitt in QSettings gemerkt
// («labelDock/<Schlüssel>Open»). Der Abschnitt selbst zeigt oder verbirgt seinen Inhalt nach toggled(). Titel wie «1  Bogen»: die
// führende Zahl ist die Schrittnummer.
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
    // Ganzer Titel wie übergeben («1  Bogen»), Schrittnummer (0 = keine) und die Teile
    QString title() const { return m_fullTitle; }
    int step() const { return m_stepNumber; }
    QLabel* stepLabel() const { return m_step; }
    QLabel* titleLabel() const { return m_title; }
    QLabel* infoLabel() const { return m_infoLabel; }
    QToolButton* arrowButton() const { return m_arrow; }

signals:
    void toggled(bool open);

protected:
    void mousePressEvent(QMouseEvent* e) override;
    void resizeEvent(QResizeEvent* e) override;
    void paintEvent(QPaintEvent* e) override;
    bool event(QEvent* e) override;

private:
    void updateInfo();
    void updateArrow();

    QString m_key;
    QString m_info;
    QString m_fullTitle;
    int m_stepNumber = 0;
    QToolButton* m_arrow = nullptr;
    QLabel* m_step = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_infoLabel = nullptr;
    bool m_collapsible = false;
    bool m_open = true;
};

} // namespace vek
