#pragma once

#include <QIcon>
#include <QProxyStyle>

namespace vek {

// Programmstil über dem Systemstil. Er zeichnet einige Teile selbst:
// - den Griff verschiebbarer Symbolleisten (zwei feine Striche),
// - die Fensterknöpfe eines maximierten Dokuments rechts in der Menüleiste (flach, feine Zeichen),
// - und rückt das Dokumentsymbol links in der Menüleiste so weit ein wie die Symbole der Leisten darunter.
// Knopfleisten der Dialoge: Zusatzknöpfe links, rechts [Abbrechen] [Hauptaktion] (Hauptaktion ganz rechts).
// Menüs mit ankreuzbaren Einträgen, die ein Symbol haben (z.B. «Ausrichten an»): Der Systemstil zeigt dort
// keinen Haken, nur einen kaum sichtbaren Rahmen ums Symbol. Solche Menüs bekommen links eine Spalte mit
// Kästchen vor den Symbolen (ROKA 27.11.). Unter einem Stylesheet (Hauptfenster) zeichnet Qt die Menüzeilen
// selbst; dann bekommt das Menü die Eigenschaft «checkColumn» (das Stylesheet rückt damit Symbol und Text ein),
// und der Stil malt die Kästchen nach dem Menü darüber.
class TangentaStyle final : public QProxyStyle {
public:
    using QProxyStyle::QProxyStyle;

    // Abstand des Dokumentsymbols vom linken Rand der Menüleiste
    static constexpr int DocumentIconInset = 7;
    // Breite des Dokumentsymbols in der Menüleiste samt Einzug
    static constexpr int MenuBarIconWidth = 16 + DocumentIconInset;

    // Symbol für Dokumentfenster: gewöhnlich wie icon, in der Menüleiste mit Einzug
    static QIcon documentIcon(const QIcon& icon);

    int pixelMetric(PixelMetric metric, const QStyleOption* option = nullptr, const QWidget* widget = nullptr) const override;
    int styleHint(StyleHint hint, const QStyleOption* option = nullptr, const QWidget* widget = nullptr,
                  QStyleHintReturn* returnData = nullptr) const override;
    void drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter,
                       const QWidget* widget = nullptr) const override;
    void drawComplexControl(ComplexControl control, const QStyleOptionComplex* option, QPainter* painter,
                            const QWidget* widget = nullptr) const override;
    QRect subControlRect(ComplexControl control, const QStyleOptionComplex* option, SubControl sub,
                         const QWidget* widget = nullptr) const override;
    SubControl hitTestComplexControl(ComplexControl control, const QStyleOptionComplex* option, const QPoint& pos,
                                     const QWidget* widget = nullptr) const override;
    QSize sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size,
                           const QWidget* widget = nullptr) const override;
    void drawControl(ControlElement element, const QStyleOption* option, QPainter* painter,
                     const QWidget* widget = nullptr) const override;
    using QProxyStyle::polish;
    using QProxyStyle::unpolish;
    void polish(QWidget* widget) override;
    void polish(QPalette& palette) override;
    void unpolish(QWidget* widget) override;

    // Markierter Text gut lesbar, unabhängig vom Systemstil: kräftiges Blau mit weisser Schrift, im inaktiven
    // Fenster helles Blau mit dunkler Schrift (im dunklen Farbschema gedämpft). Gibt zurück, ob etwas geändert wurde.
    static bool fixSelection(QPalette& palette);

    // Breite der Kästchenspalte in solchen Menüs
    static constexpr int MenuCheckColumn = 22;
    // Hat dieses Menü ankreuzbare Einträge mit Symbol (dann zeichnet der Stil die Kästchenspalte)?
    static bool menuNeedsCheckColumn(const QWidget* widget);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void paintMenuCheckBoxes(QWidget* menu, const QRect& area) const;
};

} // namespace vek
