#pragma once

#include "Color.h"

#include <QWidget>

#include <functional>
#include <optional>

class QMenu;
class QMimeData;
class QTimer;

namespace vek {

class Document;
class DrawObject;

// Dokumentpalette (ROKA 03.12.): waagrechte Leiste unten. Vorne «+» (neue Farbe) und das Feld
// «keine», dann die eigenen Farben des Dokuments (im Dokument gespeichert), dahinter abgesetzt die übrigen Farben, die
// im Dokument vorkommen (Füllungen, Verlaufsfarben, Konturen, Textfarben).
//  - Linksklick = Füllung, Rechtsklick = Kontur, Ziehen auf die Zeichenfläche wie in der Farbleiste
//  - Rechtsklick auf eine freie Stelle oder Rechtsklick gedrückt halten: Menü (Neue Farbe, Farben der Auswahl,
//    Farbe bearbeiten/entfernen, Farbe festhalten)
//  - Farben aus der Farbleiste rechts (oder irgendwoher) hineinziehen: werden eigene Farben
class DocumentPalette : public QWidget {
    Q_OBJECT

public:
    explicit DocumentPalette(QWidget* parent = nullptr);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    static constexpr int Cell = 16;
    // Alle Farben der Objekte ohne Doppelte (Deckkraft zählt mit)
    static QList<Color> colorsOf(const QList<const DrawObject*>& objects);
    static QList<Color> documentColors(const Document& doc);
    // own = eigene Farben des Dokuments, used = vorkommende Farben (eigene darin werden nicht doppelt gezeigt)
    void setColors(const QList<Color>& own, const QList<Color>& used);
    // Lieferant der Farben der Auswahl (für «Farben der Auswahl hinzufügen»)
    void setSelectionColors(std::function<QList<Color>()> provider) { m_selectionColors = std::move(provider); }
    // Feld 0 = «keine», danach eigene, dann vorkommende Farben
    int count() const { return int(m_own.size() + m_used.size()) + 1; }
    int ownCount() const { return int(m_own.size()); }
    std::optional<Color> colorAt(int index) const;
    void choose(int index, Qt::MouseButton button);
    // Eigene Farbe anhängen (Ablegen, Menü); vorhandene bleiben, wo sie sind
    void addOwnColor(const Color& color);
    void removeOwnColor(int index);
    // Abgelegte Farbe aufnehmen (Ziehen aus der Farbleiste); true, wenn die Daten eine Farbe enthielten
    bool dropColor(const QMimeData* mime);
    // Menü für Feld index (-1 = freie Stelle); für Tests ohne exec
    QMenu* contextMenu(int index);
    // Durch das CI gesperrte Farben mit dem Namen des sperrenden CI (ROKA 07.12.2026): Schloss im Feld, «bearbeiten»
    // und «entfernen» ausgegraut
    void setLockedColors(const QList<std::pair<Color, QString>>& locked);
    QString lockedBy(const Color& color) const;

signals:
    void fillChosen(std::optional<vek::Color> color);
    void strokeChosen(std::optional<vek::Color> color);
    // Eigene Farben geändert: neue Liste
    void ownColorsChanged(const QList<vek::Color>& colors);

protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void wheelEvent(QWheelEvent* e) override;
    void leaveEvent(QEvent*) override;
    bool event(QEvent* e) override;
    void dragEnterEvent(QDragEnterEvent* e) override;
    void dragMoveEvent(QDragMoveEvent* e) override;
    void dropEvent(QDropEvent* e) override;

private:
    QRect addButton() const;
    QRect cellRect(int index) const;
    int indexAt(const QPoint& pos) const;
    int visibleCount() const;
    void newColor();
    void showMenu(int index, const QPoint& globalPos);

    QList<Color> m_own;
    QList<Color> m_used;
    std::function<QList<Color>()> m_selectionColors;
    int m_first = 0; // erste sichtbare Farbe nach «keine» (Rollen mit dem Mausrad)
    int m_hover = -1;
    bool m_hoverAdd = false;
    int m_pressed = -1;
    Qt::MouseButton m_pressButton = Qt::NoButton;
    QPoint m_pressPos;
    QTimer* m_hold = nullptr; // Rechtsklick gedrückt halten öffnet das Menü
    bool m_menuShown = false;
    QList<std::pair<Color, QString>> m_locked;
};

} // namespace vek
