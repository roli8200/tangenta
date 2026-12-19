// Kontextleiste «Hintergrund» der Perspektive «Einfach» (ROKA 19.12.2026): Ein Klick auf eine Stelle der Seite, an der nur
// der Hintergrund liegt (Elemente › Hintergründe), wählt ihn; er bleibt gesperrt. Hier lässt er sich direkt anpassen: je
// nach Art Farbe, Verlauf (zwei Farben, Richtung) oder Muster (Muster- und Grundfarbe, Grösse), dazu Transparenz, «Ändern …»
// (Elemente › Hintergründe), «Lösen» (gewöhnliches Objekt) und «Entfernen». Jede Änderung ein Rückgängig-Schritt.
#include "PropertyBar.h"

#include "Canvas.h"
#include "Editor.h"
#include "Icons.h"
#include "SimpleColorPopup.h"
#include "SimpleElements.h"
#include "Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QSlider>
#include <QTimer>
#include <QToolButton>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

constexpr int kSwatch = 22;
constexpr double kMinTile = 3.0; // mm
constexpr int kMaxTile = 40;

QPixmap canvasPixmap(const QSize& size)
{
    QPixmap pm(size * 2);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    return pm;
}

// Farbfeld wie die übrigen Farbknöpfe der Kontextleiste
QIcon swatchIcon(const std::optional<Color>& c)
{
    QPixmap pm = canvasPixmap(QSize(kSwatch, kSwatch));
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor(0, 0, 0, 110), 1));
    p.setBrush(c ? c->toQColor() : QColor(Qt::white));
    p.drawRoundedRect(QRectF(2.5, 2.5, kSwatch - 5, kSwatch - 5), 4, 4);
    return QIcon(pm);
}

// Vorschau einer Füllung im Feld (Verlauf in seiner Richtung, Muster mit kleiner Kachel)
QIcon fillIcon(Fill fill, const QSize& size)
{
    QPixmap pm = canvasPixmap(size);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF r(1.5, 1.5, size.width() - 3, size.height() - 3);
    if (fill.isPattern())
        fill.pattern.tile = 7.0; // Bildpunkte: zwei, drei Kacheln im Feld
    QPainterPath path;
    path.addRoundedRect(r, 3, 3);
    p.fillPath(path, fill.brush(r));
    p.setPen(QPen(QColor(0, 0, 0, 110), 1));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    return QIcon(pm);
}

QString directionName(int kind)
{
    switch (kind) {
    case 0: return PropertyBar::tr("Von oben");
    case 1: return PropertyBar::tr("Diagonal");
    case 2: return PropertyBar::tr("Von links");
    case 3: return PropertyBar::tr("Kreisförmig");
    default: return PropertyBar::tr("Eigene");
    }
}

// Muster mit eigenen Farben (zweifarbig, Textur); Bitmap-Muster haben keine
bool colouredPattern(const Fill& f)
{
    return f.isPattern() && f.pattern.kind != PatternFill::Kind::Bitmap;
}

} // namespace

void PropertyBar::buildCompactBackground()
{
    auto background = [this]() -> const DrawObject* { return m_editor.pageBackgroundSelected() ? m_editor.pageBackground() : nullptr; };
    auto fill = [background] {
        const DrawObject* o = background();
        return o ? o->style().fill : Fill();
    };

    auto* title = new QLabel(tr("Hintergrund"), m_host);
    title->setObjectName(QStringLiteral("compactBackgroundTitle"));
    title->setStyleSheet(QStringLiteral("font-weight: bold; padding: 0px 4px 0px 2px;"));
    m_row->addWidget(title);

    // Farbknopf: aktuelle Farbe als Feld, Klick öffnet die Farbwahl von «Einfach» (Hausfarben, Dokument, Grundfarben)
    auto colorButton = [this](const QString& name, const QString& text, const QString& tooltip, const QString& dialogTitle,
                              std::function<std::optional<Color>()> get, std::function<void(const Color&, const QString&)> set) {
        QToolButton* b = addCompactButton(QString(), text, tooltip, {});
        b->setObjectName(name);
        b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        m_refreshers.append([b, get] { b->setIcon(swatchIcon(get())); });
        connect(b, &QToolButton::clicked, this, [this, b, dialogTitle, set] {
            auto* popup = new SimpleColorPopup(m_editor, dialogTitle, false, b);
            connect(popup, &SimpleColorPopup::colorChosen, this, [this, set](std::optional<Color> c, const QString& ciName) {
                if (c)
                    set(*c, ciName);
                refresh();
            });
            // Farbe bzw. Verlauf: auch die Farbverläufe (wie im Register), der jetzige ist markiert (nicht bei Mustern)
            if (const DrawObject* bg = m_editor.pageBackgroundSelected() ? m_editor.pageBackground() : nullptr; bg && !bg->style().fill.isPattern()) {
                popup->setGradients(bg->style().fill);
                connect(popup, &SimpleColorPopup::gradientChosen, this, [this](const Fill& fill) {
                    m_editor.setPageBackgroundFill(fill, tr("Verlauf"));
                    refresh();
                });
            }
            popup->popup(b);
        });
        return b;
    };
    // Füllung ändern (ein Rückgängig-Schritt; das CI kann fremde Farben ablehnen)
    auto apply = [this, fill](const std::function<void(Fill&)>& fn, const QString& label, const QString& ciName = QString()) {
        Fill f = fill();
        fn(f);
        m_editor.setPageBackgroundFill(f, label, ciName);
    };

    // Farbe
    QToolButton* color = colorButton(
        QStringLiteral("compactBackgroundColor"), tr("Farbe"), tr("Farbe des Hintergrunds"), tr("Hintergrundfarbe"),
        [fill]() -> std::optional<Color> { return fill().color; },
        [apply](const Color& c, const QString& ciName) { apply([c](Fill& f) { f = Fill::solid(c); }, tr("Hintergrundfarbe"), ciName); });

    // Verlauf: erste und letzte Farbe, Richtung wie die Hintergründe des Registers
    QToolButton* from = colorButton(
        QStringLiteral("compactBackgroundFrom"), tr("Farbe 1"), tr("Erste Farbe des Verlaufs"), tr("Erste Verlaufsfarbe"),
        [fill]() -> std::optional<Color> {
            const Fill f = fill();
            return f.stops.isEmpty() ? std::nullopt : std::optional<Color>(f.stops.first().color);
        },
        [apply](const Color& c, const QString&) {
            apply([c](Fill& f) {
                if (!f.stops.isEmpty())
                    f.stops.first().color = c;
            }, tr("Verlauf"));
        });
    QToolButton* to = colorButton(
        QStringLiteral("compactBackgroundTo"), tr("Farbe 2"), tr("Zweite Farbe des Verlaufs"), tr("Zweite Verlaufsfarbe"),
        [fill]() -> std::optional<Color> {
            const Fill f = fill();
            return f.stops.isEmpty() ? std::nullopt : std::optional<Color>(f.stops.last().color);
        },
        [apply](const Color& c, const QString&) {
            apply([c](Fill& f) {
                if (!f.stops.isEmpty())
                    f.stops.last().color = c;
            }, tr("Verlauf"));
        });
    QToolButton* direction = addCompactButton(QString(), tr("Richtung"), tr("Richtung des Verlaufs"), {});
    direction->setObjectName(QStringLiteral("compactBackgroundDirection"));
    direction->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    direction->setPopupMode(QToolButton::InstantPopup);
    auto* directions = new QMenu(direction);
    directions->setObjectName(QStringLiteral("compactBackgroundDirections"));
    for (int kind = 0; kind < 4; ++kind) {
        QAction* a = directions->addAction(directionName(kind));
        a->setObjectName(QStringLiteral("compactBackgroundDirection-%1").arg(kind));
        a->setCheckable(true);
        a->setData(kind);
        connect(a, &QAction::triggered, this, [apply, kind] {
            apply([kind](Fill& f) {
                if (f.stops.isEmpty())
                    return;
                Fill g = simple::backgroundGradient(f.stops.first().color, f.stops.last().color, kind);
                g.stops = f.stops; // Zwischenfarben bleiben
                f = g;
            }, tr("Verlaufsrichtung"));
        });
    }
    // Menü mit den aktuellen Farben als Vorschau
    connect(directions, &QMenu::aboutToShow, this, [directions, fill] {
        const Fill f = fill();
        const int current = simple::backgroundGradientKind(f);
        for (QAction* a : directions->actions()) {
            const int kind = a->data().toInt();
            Fill g = simple::backgroundGradient(f.stops.isEmpty() ? Color(255, 255, 255) : f.stops.first().color,
                                                f.stops.isEmpty() ? Color(0, 0, 0) : f.stops.last().color, kind);
            if (!f.stops.isEmpty())
                g.stops = f.stops;
            a->setIcon(fillIcon(g, QSize(28, 20)));
            a->setChecked(kind == current);
        }
    });
    direction->setMenu(directions);

    // Muster: Farbe des Musters, Grundfarbe, Grösse der Kachel
    QToolButton* patternColor = colorButton(
        QStringLiteral("compactBackgroundPatternColor"), tr("Muster"), tr("Farbe des Musters"), tr("Musterfarbe"),
        [fill]() -> std::optional<Color> { return fill().pattern.fg; },
        [apply](const Color& c, const QString&) { apply([c](Fill& f) { f.pattern.fg = c; }, tr("Musterfarbe")); });
    QToolButton* patternBase = colorButton(
        QStringLiteral("compactBackgroundPatternBase"), tr("Grund"), tr("Grundfarbe hinter dem Muster"), tr("Grundfarbe"),
        [fill]() -> std::optional<Color> { return fill().pattern.bg; },
        [apply](const Color& c, const QString&) { apply([c](Fill& f) { f.pattern.bg = c; }, tr("Grundfarbe")); });
    QToolButton* tile = addCompactSlider(
        QString(), tr("Grösse"), tr("Grösse des Musters"), kMaxTile, QStringLiteral(" mm"),
        [fill] { return fill().pattern.tile; }, {},
        [apply](double mm) {
            mm = std::max(kMinTile, mm);
            apply([mm](Fill& f) { f.pattern.tile = mm; }, tr("Mustergrösse"));
        });
    tile->setObjectName(QStringLiteral("compactBackgroundTile"));
    tile->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    if (auto* slider = tile->menu()->findChild<QSlider*>(QStringLiteral("compactSlider")))
        slider->setMinimum(int(kMinTile));

    // Nur die Knöpfe der aktuellen Art
    m_refreshers.append([=, this] {
        const Fill f = fill();
        const bool solid = f.type == Fill::Type::Solid;
        const bool gradient = f.isGradient() && !f.stops.isEmpty();
        const bool pattern = f.isPattern();
        bool changed = false;
        auto show = [&changed](QWidget* w, bool on) {
            if (w->isVisibleTo(w->parentWidget()) != on) {
                w->setVisible(on);
                changed = true;
            }
        };
        show(color, solid);
        show(from, gradient);
        show(to, gradient);
        show(direction, gradient);
        show(patternColor, pattern && colouredPattern(f));
        show(patternBase, pattern && colouredPattern(f));
        show(tile, pattern);
        if (gradient) {
            const int kind = simple::backgroundGradientKind(f);
            direction->setIcon(fillIcon(f, QSize(kSwatch, kSwatch)));
            direction->setToolTip(tr("Richtung des Verlaufs: %1").arg(directionName(kind)));
        }
        if (pattern)
            tile->setIcon(fillIcon(f, QSize(kSwatch, kSwatch)));
        if (changed && !m_fitPending) {
            m_fitPending = true; // andere Knöpfe: Breite neu einteilen
            QTimer::singleShot(0, this, &PropertyBar::fitCompact);
        }
    });
    addSeparator();

    // Transparenz wie bei den übrigen Objekten (gleichmässig, 0 = deckend)
    QToolButton* fade = addCompactSlider(
        QStringLiteral("tool-transparency"), tr("Transparenz"), tr("Transparenz"), 100, QStringLiteral(" %"),
        [background] {
            const DrawObject* o = background();
            return o ? o->effect(Effect::Transparency).maximum() : 0.0;
        },
        [this, background](double v) {
            if (const DrawObject* o = background())
                m_canvas.setEffectPreview(o->id(), Effect::Transparency, Ramp::uniform(v));
        },
        [this](double v) {
            m_canvas.clearEffectPreview();
            m_editor.modifyPageBackground([v](DrawObject& o) { o.setEffect(Effect::Transparency, v > 0.0 ? Ramp::uniform(v) : Ramp{}); },
                                          tr("Transparenz"));
        });
    fade->setObjectName(QStringLiteral("compactBackgroundTransparency"));
    addSeparator();

    QToolButton* change = addCompactButton(QStringLiteral("edit-replace"), tr("Ändern …"), tr("Einen anderen Hintergrund wählen (Elemente › Hintergründe)"),
                                           [this] { emit backgroundCatalogRequested(); });
    change->setObjectName(QStringLiteral("compactBackgroundChange"));
    QToolButton* detach = addCompactButton(QStringLiteral("lock-open"), tr("Lösen"),
                                           tr("Zum gewöhnlichen Objekt machen: lässt sich dann verschieben, skalieren und drehen"),
                                           [this] { m_editor.detachPageBackground(tr("Hintergrund lösen")); });
    detach->setObjectName(QStringLiteral("compactBackgroundDetach"));
    QToolButton* remove = addCompactButton(QStringLiteral("edit-delete"), tr("Entfernen"), tr("Hintergrund entfernen (Entf)"),
                                           [this] { m_editor.removePageBackground(tr("Hintergrund entfernen")); });
    remove->setObjectName(QStringLiteral("compactBackgroundRemove"));
}

} // namespace vek
