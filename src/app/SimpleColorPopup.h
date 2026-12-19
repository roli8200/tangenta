#pragma once

#include "Color.h"
#include "Style.h"

#include <QFrame>
#include <QList>
#include <QString>
#include <QStringList>

#include <optional>
#include <utility>

class QGridLayout;
class QLabel;
class QScrollArea;
class QToolButton;
class QVBoxLayout;

namespace vek {

class Editor;

// Farbwahl der Perspektive «Einfach» (ROKA 14.12.2026): Aufklapper unter einem Knopf der Kontextleiste mit den
// Hausfarben des CI (als Verweis: der Name kommt mit, damit eine CI-Änderung die Objekte erreicht), den Farben der
// Dokumentpalette, Grundfarben, «Keine» und «Weitere Farben …» (der volle Farbdialog).
class SimpleColorPopup : public QFrame {
    Q_OBJECT

public:
    // allowNone: «Keine» anbieten (Füllung, Kontur); title: Titel des Farbdialogs
    SimpleColorPopup(Editor& editor, const QString& title, bool allowNone, QWidget* parent = nullptr);

    // Unter anchor aufklappen (linksbündig, nach oben, wenn unten kein Platz ist)
    void popup(QWidget* anchor);
    // Die Felder (Tests): Hausfarben mit Namen, übrige Farben, Farben aus den Fotos des Dokuments
    QList<std::pair<QString, Color>> ciColors() const { return m_ci; }
    QList<Color> documentColors() const { return m_document; }
    QList<Color> photoColors() const { return m_photos; }
    static QList<Color> basicColors();
    // «Überall ändern» (ROKA 16.12.2026, Teil B): die bisherige Farbe der Auswahl. Kommt sie im Dokument vor, zeigt der
    // Aufklapper den Schalter «Überall ändern» (objectName replaceEverywhere); eingeschaltet ersetzt die gewählte Farbe sie
    // auf allen Seiten (SimpleStyles.h: replaceColorAsking) statt nur die Auswahl zu färben, dann replacedEverywhere()
    void setReplaceSource(const std::optional<Color>& from);
    bool replaceEverywhere() const;
    void setReplaceEverywhere(bool on);
    // Farbverläufe (ROKA 19.12.2026, nur für Füllungen): Abschnitt «Farbverläufe» mit den Verläufen von Elemente ›
    // Hintergründe (simple::backgroundGradients, in den Farben des Dokuments), zuerst zwei Reihen, «Alle anzeigen» zeigt
    // alle (rollbar). current = jetzige Füllung; ein gleicher Verlauf ist markiert. Klick: gradientChosen
    void setGradients(const std::optional<Fill>& current);
    // Kennungen der Verlaufskacheln (leer = kein Abschnitt) und die markierte (Tests)
    QStringList gradientIds() const;
    QString markedGradient() const;

signals:
    // Gewählte Farbe; nullopt = keine; ciName = Name der Hausfarbe (Farbstil), leer = Farbe als Wert
    void colorChosen(std::optional<vek::Color> color, const QString& ciName);
    // Die Farbe wurde überall ersetzt (statt colorChosen); changed = Zahl der geänderten Objekte
    void replacedEverywhere(int changed);
    // Ein Farbverlauf (setGradients); Lage relativ zum Objekt wie bei den Hintergründen
    void gradientChosen(const vek::Fill& fill);

private:
    void rebuild();
    void addSwatches(QVBoxLayout* into, const QString& heading, const QList<std::pair<QString, Color>>& colors, bool ci);
    void choose(const std::optional<Color>& color, const QString& ciName);

    Editor& m_editor;
    QString m_title;
    bool m_allowNone = true;
    QList<std::pair<QString, Color>> m_ci;
    QList<Color> m_document;
    QList<Color> m_photos;
    std::optional<Color> m_replaceFrom;
    QToolButton* m_replace = nullptr;
    QLabel* m_replaceHint = nullptr;
    QVBoxLayout* m_layout = nullptr;
    QWidget* m_gradients = nullptr;
    QScrollArea* m_gradientScroll = nullptr;
    QToolButton* m_allGradients = nullptr;
    int m_gradientRows = 0;
    void showAllGradients(bool all);
};

} // namespace vek
