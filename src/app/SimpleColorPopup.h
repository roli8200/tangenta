#pragma once

#include "Color.h"

#include <QFrame>
#include <QList>
#include <QString>

#include <optional>
#include <utility>

class QGridLayout;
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
    // Die Felder (Tests): Hausfarben mit Namen, übrige Farben
    QList<std::pair<QString, Color>> ciColors() const { return m_ci; }
    QList<Color> documentColors() const { return m_document; }
    static QList<Color> basicColors();

signals:
    // Gewählte Farbe; nullopt = keine; ciName = Name der Hausfarbe (Farbstil), leer = Farbe als Wert
    void colorChosen(std::optional<vek::Color> color, const QString& ciName);

private:
    void rebuild();
    void addSwatches(QVBoxLayout* into, const QString& heading, const QList<std::pair<QString, Color>>& colors, bool ci);

    Editor& m_editor;
    QString m_title;
    bool m_allowNone = true;
    QList<std::pair<QString, Color>> m_ci;
    QList<Color> m_document;
};

} // namespace vek
