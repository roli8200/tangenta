#pragma once

#include <QLayout>
#include <QList>
#include <QPixmap>

#include <functional>

class QMimeData;
class QWidget;

namespace vek {

// Bausteine der Seitenleiste von «Einfach» (ROKA 14.12.2026, Etappe B1), auch in der Bildersuche verwendet

// Fliesslayout: Elemente nebeneinander, am rechten Rand umbrechen (Kategorie-Chips, Farben, Filter der Bildersuche)
class FlowLayout : public QLayout {
public:
    explicit FlowLayout(QWidget* parent = nullptr, int spacing = 6);
    ~FlowLayout() override;

    void addItem(QLayoutItem* item) override;
    // An Position index einfügen (wie QBoxLayout::insertWidget)
    void insertWidget(int index, QWidget* widget);
    int count() const override { return int(m_items.size()); }
    QLayoutItem* itemAt(int index) const override { return m_items.value(index); }
    QLayoutItem* takeAt(int index) override;
    Qt::Orientations expandingDirections() const override { return {}; }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override;
    QSize minimumSize() const override;
    QSize sizeHint() const override;
    void setGeometry(const QRect& rect) override;

private:
    int arrange(const QRect& rect, bool apply) const;
    QList<QLayoutItem*> m_items;
    int m_spacing = 6;
};

namespace simplestyle {

// Optionsfelder (QRadioButton) mit deutlichem Ring und Punkt in der Akzentfarbe: im dunklen Schema zeichnet der Grundstil
// sie dunkel auf dunkel (Dialoge und Leisten von «Einfach»). Im hellen Schema leer (Systemaussehen wie überall)
QString radioSheet();

} // namespace simplestyle

namespace simpledrag {

// Ziehen aus der Seitenleiste (Formen, Fotos): QDrag mit mime starten (Bild unter der Maus: pixmap). Tests ersetzen das
// Ziehen mit setHandler (die Ablage schicken sie selbst an die Zeichenfläche); der Handler übernimmt mime.
void start(QWidget* source, QMimeData* mime, const QPixmap& pixmap = {});
void setHandler(std::function<void(QMimeData*)> handler);

} // namespace simpledrag

} // namespace vek
