#pragma once

#include "Node.h"

#include <QByteArray>
#include <QHash>
#include <QImage>
#include <QPointer>
#include <QWidget>

class QBoxLayout;
class QComboBox;
class QDockWidget;
class QMainWindow;
class QTimer;
class QToolButton;

namespace vek {

class Canvas;
class Editor;
class PageThumbnailList;

// Seitenstreifen der Perspektive «Einfach» (ROKA 14.12.2026, Etappe B2): unten ein Streifen mit den Miniaturen aller
// Seiten (zwischengespeichert, erst kurz nach einer Änderung und nur sichtbar neu gezeichnet), die aktuelle Seite
// markiert. Klick = zur Seite, «+» = Seite gleicher Grösse nach der aktuellen, Ziehen = Reihenfolge (ein
// Rückgängig-Schritt), Kontextmenü Duplizieren / Löschen, «Rasteransicht» (Mehrseitenansicht), Zoomfeld.
class SimplePageStrip : public QWidget {
    Q_OBJECT

public:
    SimplePageStrip(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    // Andockfenster unten (objectName simplePageStrip, ohne Titel, nicht lösbar, nicht schliessbar)
    static QDockWidget* createDock(QMainWindow* window, SimplePageStrip* strip);

    PageThumbnailList* list() const { return m_list; }
    QToolButton* addPageButton() const { return m_add; }
    QToolButton* gridButton() const { return m_grid; }
    QComboBox* zoomBox() const { return m_zoom; }
    // Kontextmenü einer Seite (Duplizieren, Löschen)
    void showPageMenu(int index, const QPoint& globalPos);
    // Miniaturen gleich neu zeichnen (sonst kurz nach einer Änderung); Zahl der gezeichneten
    void updateThumbnails();
    int thumbnailCount() const;
    // Neu gezeichnete Miniaturen seit dem Start (Tests: der Zwischenspeicher wirkt)
    int renderedCount() const { return m_rendered; }
    // Kompakt (kleinere Miniaturen mit der Nummer darin, Rasteransicht und Zoom in einer Zeile): von selbst, solange das
    // Fenster niedriger als kCompactBelow ist, damit die Seite gross bleibt (ROKA 15.12.2026: bei 768 px Höhe)
    void setCompact(bool on);
    bool isCompact() const { return m_compact; }
    static constexpr int kCompactBelow = 900;

protected:
    void showEvent(QShowEvent* e) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void rebuild();
    void scheduleThumbnails();
    void syncZoom();
    QImage renderThumbnail(int index, int extent) const;

    Editor& m_editor;
    Canvas& m_canvas;
    PageThumbnailList* m_list = nullptr;
    QToolButton* m_add = nullptr;
    QToolButton* m_grid = nullptr;
    QComboBox* m_zoom = nullptr;
    QTimer* m_timer = nullptr;
    struct Thumbnail {
        QImage image;
        QByteArray signature;
    };
    QHash<NodeId, Thumbnail> m_thumbnails;
    bool m_dirty = true;
    int m_rendered = 0;
    bool m_compact = false;
    int m_extent = 64;
    QBoxLayout* m_right = nullptr;
    QPointer<QWidget> m_watched; // Fenster, dessen Höhe den kompakten Streifen bestimmt
    void applyExtent();
    void fitListHeight();
};

} // namespace vek
