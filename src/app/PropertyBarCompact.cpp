// Kurze Stufe der Eigenschaftsleiste für die Perspektive «Einfach» (ROKA 14.12.2026): Kontextleiste mit grösseren Knöpfen
// und nur dem Nötigsten je Auswahl. «Fortgeschritten» bleibt unverändert (PropertyBar.cpp).
#include "PropertyBar.h"

#include "AiGenerate.h"
#include "Canvas.h"
#include "ChartObject.h"
#include "MockupObject.h"
#include "CurveObject.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "FontBox.h"
#include "Icons.h"
#include "Language.h"
#include "ImageObject.h"
#include "Options.h"
#include "PageFormats.h"
#include "RectangleObject.h"
#include "TableObject.h"
#include "SimpleColorPopup.h"
#include "SimpleGraphics.h"
#include "SimpleTextEffects.h"
#include "TextTool.h"
#include "Theme.h"

#include <QActionGroup>
#include <QButtonGroup>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QResizeEvent>
#include <QTimer>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QMenu>
#include <QPainter>
#include <QSignalBlocker>
#include <QSlider>
#include <QToolButton>
#include <QWidgetAction>

#include <cmath>
#include <tuple>

namespace vek {

namespace {

constexpr int kCompactIcon = 22;
constexpr int kCompactFontWidth = 190; // Schriftfeld, in schmalen Fenstern bis 120 px

// Grössere Klickflächen in der kurzen Stufe (Farben kommen weiter aus dem Leistenstil des Hauptfensters)
const QString kCompactSheet = QStringLiteral(
    "QToolButton { padding: 3px 6px; min-height: 26px; min-width: 26px; }"
    "QToolButton[popupMode=\"2\"] { padding-right: 8px; }"
    // Knopf mit Pfeil daneben (Freistellen): ohne eigene Regel zeichnete der Stil das Pfeilfeld schwarz
    "QToolButton[popupMode=\"1\"] { padding-right: 20px; }"
    "QToolButton::menu-button { border: none; background: transparent; width: 16px; }"
    "QComboBox, QAbstractSpinBox { min-height: 24px; }");
// Sehr schmales Fenster (etwa 1024 px mit Text ausgewählt): Knöpfe enger, damit nichts abgeschnitten wird
const QString kNarrowSheet = QStringLiteral("QToolButton { padding: 3px 3px; min-width: 24px; }");

// Schriftgrössen für «−» und «+»
const double kTextSizes[] = {6, 7, 8, 9, 10, 11, 12, 14, 16, 18, 20, 24, 28, 32, 36, 40, 48, 60, 72, 96, 120, 150, 200, 300, 400};

double nextTextSize(double pt, bool up)
{
    if (up) {
        for (double s : kTextSizes)
            if (s > pt + 0.01)
                return s;
        return std::round(pt * 1.25);
    }
    double below = 0.0;
    for (double s : kTextSizes)
        if (s < pt - 0.01)
            below = s;
    return below > 0.0 ? below : std::max(1.0, std::round(pt * 0.8 * 10.0) / 10.0);
}

QIcon colorIcon(const std::optional<Color>& c, bool text)
{
    QPixmap pm(kCompactIcon, kCompactIcon);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QColor ink = theme::color(theme::Ui::BarText);
    if (text) {
        // «A» mit Farbbalken darunter
        QFont f = p.font();
        f.setPixelSize(14);
        f.setBold(true);
        p.setFont(f);
        p.setPen(ink);
        p.drawText(QRectF(0, 0, kCompactIcon, kCompactIcon - 6), Qt::AlignCenter, QStringLiteral("A"));
        p.setPen(QPen(QColor(0, 0, 0, 90), 1));
        p.setBrush(c ? c->toQColor() : QColor(Qt::transparent));
        p.drawRect(QRectF(3.5, kCompactIcon - 6.5, kCompactIcon - 7, 4));
        return QIcon(pm);
    }
    const QRectF r(2.5, 2.5, kCompactIcon - 5, kCompactIcon - 5);
    p.setPen(QPen(QColor(0, 0, 0, 110), 1));
    p.setBrush(c ? c->toQColor() : QColor(Qt::white));
    p.drawRoundedRect(r, 4, 4);
    if (!c) {
        // keine Farbe: roter Schrägstrich
        p.setPen(QPen(QColor(0xd3, 0x2f, 0x2f), 1.6));
        p.drawLine(r.bottomLeft() + QPointF(2, -2), r.topRight() + QPointF(-2, 2));
    }
    return QIcon(pm);
}

bool hasColorStyle(const Editor& editor, const QString& name)
{
    if (name.isEmpty())
        return false;
    for (const ColorStyle& s : editor.styles().colors)
        if (s.name == name)
            return true;
    return false;
}

} // namespace

void PropertyBar::setCompact(bool on)
{
    if (on == m_compact)
        return;
    m_compact = on;
    rebuild();
}

QString PropertyBar::compactKind() const
{
    if (m_canvas.toolId() == ToolId::Text && (m_canvas.textTool().editing() || m_editor.selection().isEmpty()))
        return QStringLiteral("text");
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (objects.isEmpty())
        return QStringLiteral("page");
    if (m_editor.pageBackgroundSelected())
        return QStringLiteral("background");
    bool allText = true;
    bool allLines = true;
    for (const DrawObject* o : objects) {
        allText = allText && node_cast<TextObject>(o);
        const auto* c = dynamic_cast<const CurveObject*>(o);
        bool open = false;
        if (c)
            for (const SubPath& s : c->subPaths())
                open = open || !s.closed;
        allLines = allLines && c && open && o->style().fill.isNone();
    }
    if (allText)
        return QStringLiteral("text");
    if (objects.size() == 1 && node_cast<ImageObject>(objects.first()))
        return QStringLiteral("image");
    if (objects.size() == 1 && node_cast<RectangleObject>(objects.first()))
        return QStringLiteral("rectangle");
    if (objects.size() == 1 && node_cast<ChartObject>(objects.first()))
        return QStringLiteral("chart");
    if (objects.size() == 1 && node_cast<TableObject>(objects.first()))
        return QStringLiteral("table");
    if (objects.size() == 1 && node_cast<MockupObject>(objects.first()))
        return QStringLiteral("mockup");
    if (allLines)
        return QStringLiteral("line");
    return QStringLiteral("shape");
}

QString PropertyBar::compactSignature(const QString& full) const
{
    if (!m_compact)
        return full;
    // Werkzeuge mit eigener Leiste (Beschneiden, Knoten, Schatten …) behalten die volle Leiste
    if (full == QLatin1String("page") || full.startsWith(QLatin1String("objects:")) || full == QLatin1String("textpath")
        || full == QLatin1String("text:edit") || full == QLatin1String("text:defaults"))
        return QStringLiteral("compact:") + compactKind();
    return full;
}

void PropertyBar::fitCompact()
{
    m_fitPending = false;
    if (!m_host || !m_signature.startsWith(QLatin1String("compact:")))
        return;
    const int available = m_scroller->width(); // Rollbereich ohne Rahmen und ohne senkrechten Rollbalken
    if (available <= 0)
        return;
    QList<QToolButton*> buttons;
    // (nicht die Knöpfe in Aufklappern wie «Position»: die behalten ihren Namen)
    auto inPopup = [this](const QWidget* w) {
        for (const QWidget* p = w->parentWidget(); p && p != m_host; p = p->parentWidget())
            if (qobject_cast<const QMenu*>(p))
                return true;
        return false;
    };
    for (QToolButton* b : m_host->findChildren<QToolButton*>())
        if (!b->icon().isNull() && !b->text().isEmpty() && b->objectName() != QLatin1String("compactMore")
            && (b->toolButtonStyle() == Qt::ToolButtonTextBesideIcon || b->property("squeezed").toBool()) && !inPopup(b))
            buttons << b;
    auto squeeze = [this](QToolButton* b, bool on) {
        b->setProperty("squeezed", on);
        b->setToolButtonStyle(on ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextBesideIcon);
        // Grössen gleich neu rechnen (Abschnitte wie die Bildleiste merken sich sonst bis zum nächsten Anordnen die alten)
        for (QWidget* w = b->parentWidget(); w && w != m_host; w = w->parentWidget()) {
            if (QLayout* l = w->layout())
                l->invalidate();
            w->updateGeometry();
        }
        m_row->invalidate();
    };
    auto setNarrow = [this](bool on) {
        if (m_host->property("narrow").toBool() == on)
            return;
        m_host->setProperty("narrow", on);
        m_host->setStyleSheet(on ? kCompactSheet + kNarrowSheet : kCompactSheet);
        m_row->setSpacing(on ? 2 : 4);
        m_row->invalidate();
    };
    setNarrow(false);
    QWidget* font = m_host->findChild<QWidget*>(QStringLiteral("compactFont"));
    if (font)
        font->setFixedWidth(kCompactFontWidth);
    for (QToolButton* b : std::as_const(buttons))
        squeeze(b, false);
    // Von rechts nach links, bis die Zeile passt: die vorderen (wichtigeren) behalten ihren Namen am längsten
    for (qsizetype i = buttons.size() - 1; i >= 0 && m_host->sizeHint().width() > available; --i)
        squeeze(buttons[i], true);
    // Reicht es noch nicht (schmales Fenster, Text): engere Knöpfe, dann ein schmaleres Schriftfeld (bis 120 px)
    if (m_host->sizeHint().width() > available)
        setNarrow(true);
    if (font && m_host->sizeHint().width() > available) {
        font->setFixedWidth(std::max(120, kCompactFontWidth - (m_host->sizeHint().width() - available)));
        m_row->invalidate();
    }
}

void PropertyBar::resizeEvent(QResizeEvent* event)
{
    QToolBar::resizeEvent(event);
    if (m_compact && !m_fitPending) {
        m_fitPending = true; // nach dem Anordnen der Leiste (Breite des Rollbereichs)
        QTimer::singleShot(0, this, &PropertyBar::fitCompact);
    }
}

void PropertyBar::releaseImageSection(QWidget* host)
{
    if (m_imageSection && host && host->isAncestorOf(m_imageSection)) {
        m_imageSection->hide();
        m_imageSection->setParent(this);
    }
}

void PropertyBar::setImageSection(QWidget* section)
{
    if (m_imageSection == section)
        return;
    QWidget* old = m_imageSection;
    m_imageSection = section;
    if (section) {
        section->hide();
        section->setParent(this);
    }
    // Die aufbewahrte Bild-Leiste neu bauen (mit dem alten Abschnitt darin, er gehörte der Leiste)
    const QString key = QStringLiteral("compact:image");
    if (auto it = m_sections.find(key); it != m_sections.end()) {
        QWidget* host = it->host;
        m_sections.erase(it);
        const bool current = host == m_host;
        if (current) {
            m_host = nullptr;
            m_signature.clear();
        }
        host->hide();
        host->deleteLater();
        if (current)
            rebuild();
    }
    if (old && old != section)
        old->deleteLater(); // gehörte der Leiste
}

// --- Bausteine ---------------------------------------------------------------------------------------------------

QToolButton* PropertyBar::addCompactButton(const QString& iconName, const QString& text, const QString& tooltip,
                                           std::function<void()> onClick)
{
    auto* b = new QToolButton(m_host);
    if (!iconName.isEmpty())
        b->setIcon(icon(iconName));
    b->setIconSize(QSize(kCompactIcon, kCompactIcon));
    b->setText(text);
    b->setToolButtonStyle(text.isEmpty() ? Qt::ToolButtonIconOnly : iconName.isEmpty() ? Qt::ToolButtonTextOnly : Qt::ToolButtonTextBesideIcon);
    b->setToolTip(tooltip.isEmpty() ? text : tooltip);
    b->setAccessibleName(text.isEmpty() ? tooltip : text);
    b->setAutoRaise(true);
    if (onClick)
        connect(b, &QToolButton::clicked, this, std::move(onClick));
    m_row->addWidget(b);
    return b;
}

QToolButton* PropertyBar::addCompactColorButton(const QString& label, const QString& tooltip, bool stroke, bool forText)
{
    QToolButton* b = addCompactButton(QString(), label, tooltip, {});
    b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    b->setObjectName(forText ? QStringLiteral("compactTextColor") : stroke ? QStringLiteral("compactStrokeColor")
                                                                            : QStringLiteral("compactFillColor"));
    // Aktuelle Farbe: Textfarbe, Kontur bzw. Füllung des ersten Objekts
    auto current = [this, stroke, forText]() -> std::optional<Color> {
        if (forText) {
            const TextTool& tool = m_canvas.textTool();
            CharFormat f = m_editor.textDefaults(TextObject::Kind::Artistic);
            const QList<const TextObject*> texts = m_editor.selectedTexts();
            if (tool.editing())
                f = tool.currentFormat();
            else if (!texts.isEmpty())
                f = texts.first()->paragraphs().first().runs.first().format;
            if (f.color)
                return f.color;
            if (!texts.isEmpty())
                return texts.first()->style().fill.representativeColor();
            return Color(0, 0, 0);
        }
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        if (objects.isEmpty())
            return std::nullopt;
        return stroke ? objects.first()->style().stroke : objects.first()->style().fill.representativeColor();
    };
    m_refreshers.append([b, current, forText] { b->setIcon(colorIcon(current(), forText)); });
    connect(b, &QToolButton::clicked, this, [this, b, stroke, forText, label, current] {
        auto* popup = new SimpleColorPopup(m_editor, label, !forText, b);
        // «Überall ändern»: die bisherige Farbe der Auswahl auf allen Seiten ersetzen (SimpleStyles.h)
        if (!m_editor.selection().isEmpty() || m_canvas.textTool().editing())
            popup->setReplaceSource(current());
        connect(popup, &SimpleColorPopup::replacedEverywhere, this, [this] { refresh(); });
        // Füllung: auch die Farbverläufe von Elemente › Hintergründe (ROKA 19.12.2026), Richtung relativ zum Objekt
        if (!stroke && !forText) {
            const QList<const DrawObject*> objects = m_editor.selectedObjects();
            popup->setGradients(objects.isEmpty() ? std::nullopt : std::optional<Fill>(objects.first()->style().fill));
            connect(popup, &SimpleColorPopup::gradientChosen, this, [this](const Fill& fill) {
                m_editor.setSelectionFill(fill);
                refresh();
            });
        }
        connect(popup, &SimpleColorPopup::colorChosen, this, [this, stroke, forText](std::optional<Color> c, const QString& ciName) {
            const bool reference = hasColorStyle(m_editor, ciName);
            if (forText) {
                if (!c)
                    return;
                const QString style = reference ? ciName : QString();
                auto fn = [c, style](CharFormat& f) {
                    f.color = c;
                    f.colorStyle = style;
                };
                TextTool& tool = m_canvas.textTool();
                if (tool.editing()) {
                    tool.applyFormat(fn);
                    m_canvas.setFocus();
                } else if (!m_editor.selectedTexts().isEmpty()) {
                    m_editor.applyTextFormat(fn, tr("Textfarbe"));
                } else {
                    fn(m_editor.shapeDefaults().artisticText);
                    fn(m_editor.shapeDefaults().paragraphText);
                }
            } else if (c && reference) {
                m_editor.applyStyle(QStringLiteral("color"), ciName, !stroke); // CI-Farbe als Verweis
            } else if (stroke) {
                m_editor.setSelectionStroke(c);
            } else {
                m_editor.setSelectionFill(c ? Fill::solid(*c) : Fill::none());
            }
            refresh();
        });
        popup->popup(b);
    });
    return b;
}

QToolButton* PropertyBar::addCompactSlider(const QString& iconName, const QString& text, const QString& tooltip, int maximum,
                                           const QString& suffix, std::function<double()> get, std::function<void(double)> preview,
                                           std::function<void(double)> commit)
{
    QToolButton* b = addCompactButton(iconName, text, tooltip, {});
    b->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(b);
    auto* panel = new QWidget(menu);
    auto* row = new QHBoxLayout(panel);
    row->setContentsMargins(12, 8, 12, 8);
    row->setSpacing(8);
    auto* slider = new QSlider(Qt::Horizontal, panel);
    slider->setObjectName(QStringLiteral("compactSlider"));
    slider->setRange(0, maximum);
    slider->setMinimumWidth(180);
    slider->setAccessibleName(text);
    auto* value = new QLabel(panel);
    value->setMinimumWidth(value->fontMetrics().horizontalAdvance(QStringLiteral("100 %")) + 6);
    row->addWidget(slider, 1);
    row->addWidget(value);
    auto* action = new QWidgetAction(menu);
    action->setDefaultWidget(panel);
    menu->addAction(action);
    b->setMenu(menu);
    auto show = [value, suffix](int v) { value->setText(QStringLiteral("%1%2").arg(v).arg(suffix)); };
    connect(menu, &QMenu::aboutToShow, this, [slider, get, show] {
        const QSignalBlocker block(slider);
        slider->setValue(int(std::lround(get())));
        show(slider->value());
    });
    connect(slider, &QSlider::sliderMoved, this, [preview, show](int v) {
        show(v);
        if (preview)
            preview(v);
    });
    connect(slider, &QSlider::sliderReleased, this, [slider, commit] { commit(slider->value()); });
    // Klick in die Schiene, Pfeiltasten: gleich übernehmen (ein Rückgängig-Schritt)
    connect(slider, &QSlider::valueChanged, this, [slider, commit, show](int v) {
        show(v);
        if (!slider->isSliderDown())
            commit(v);
    });
    m_refreshers.append([b, get, text, suffix] {
        const int v = int(std::lround(get()));
        b->setToolTip(QStringLiteral("%1: %2%3").arg(text).arg(v).arg(suffix));
    });
    return b;
}

// --- Abschnitte --------------------------------------------------------------------------------------------------

void PropertyBar::buildCompactSections()
{
    m_host->setProperty("compact", true);
    m_host->setStyleSheet(kCompactSheet);
    m_row->setSpacing(4);
    const QString kind = m_signature.mid(QStringLiteral("compact:").size());
    if (kind == QLatin1String("page")) {
        buildCompactPage();
        return;
    }
    if (kind == QLatin1String("background")) {
        buildCompactBackground(); // eigene Gruppe, ohne Position, Duplizieren, Sperren (PropertyBarBackground.cpp)
        return;
    }
    if (kind == QLatin1String("text")) {
        buildCompactText();
        buildCompactTextExtras(); // PropertyBarCompactExtras.cpp
        // Texteffekte mit Vorschau und Regler «Stärke» (SimpleTextEffects.h, ROKA 16.12.2026)
        QToolButton* effects = simple::texteffects::button(m_editor, m_host, [this] { refresh(); });
        m_row->addWidget(effects);
        m_refreshers.append([this, effects] { simple::texteffects::refreshButton(effects, m_editor); });
        buildCompactTransparency();
    } else if (kind == QLatin1String("image")) {
        buildCompactImage();
    } else if (kind == QLatin1String("chart")) {
        buildCompactChart();
        buildCompactTransparency();
    } else if (kind == QLatin1String("table")) {
        buildCompactTable();
    } else if (kind == QLatin1String("mockup")) {
        buildMockupSection(true);
    } else {
        buildCompactShape(kind == QLatin1String("line"), kind == QLatin1String("rectangle"));
    }
    buildCompactCommon(kind);
}

void PropertyBar::buildCompactPage()
{
    // Seitenformat: Papier und Bildschirmformate, sonst «Eigene Grösse»
    auto* format = new QComboBox(m_host);
    format->setObjectName(QStringLiteral("compactPageFormat"));
    format->setToolTip(tr("Seitenformat"));
    for (const pageformat::Format& f : pageformat::formats())
        format->addItem(f.screen() ? QStringLiteral("%1 (%2)").arg(f.name, pageformat::sizeText(f.mm, true)) : f.name, f.id);
    format->addItem(tr("Eigene Grösse"));
    format->setMaxVisibleItems(format->count());
    m_row->addWidget(format);
    auto pageSize = [this] { return m_editor.currentPage().size(); };
    auto apply = [this](const QSizeF& s) {
        m_editor.setPageSize(s, m_editor.pageSizeForAllPages());
        m_canvas.fitPage();
    };
    connect(format, &QComboBox::activated, this, [=, this](int index) {
        const QString id = format->itemData(index).toString();
        for (const pageformat::Format& f : pageformat::formats()) {
            if (f.id != id)
                continue;
            QSizeF s = f.mm;
            // Papier behält die Ausrichtung der Seite
            if (!f.screen() && (pageSize().width() > pageSize().height()) != (s.width() > s.height()))
                s.transpose();
            apply(s);
        }
    });
    m_refreshers.append([=, this] {
        const std::optional<pageformat::Format> f = pageformat::match(pageSize());
        const QSignalBlocker block(format);
        format->setCurrentIndex(f ? std::max(0, format->findData(f->id)) : format->count() - 1);
    });

    // Breite × Höhe
    QDoubleSpinBox* w = addField(m_row, QStringLiteral("width"), tr("Seitenbreite"), QStringLiteral(" mm"), 1,
                                 [=, this] { return pageSize().width(); }, [=, this](double v) { apply(QSizeF(v, pageSize().height())); });
    w->setObjectName(QStringLiteral("compactPageWidth"));
    m_row->addWidget(new QLabel(QStringLiteral("×"), m_host));
    QDoubleSpinBox* h = addField(m_row, QStringLiteral("height"), tr("Seitenhöhe"), QStringLiteral(" mm"), 1,
                                 [=, this] { return pageSize().height(); }, [=, this](double v) { apply(QSizeF(pageSize().width(), v)); });
    h->setObjectName(QStringLiteral("compactPageHeight"));
    for (QDoubleSpinBox* spin : {w, h}) {
        spin->setRange(1.0, 100000.0);
        spin->setLocale(uiLocale()); // wie die Formatanzeige oben (Deutsch mit Komma)
    }

    // Hoch / Quer
    QToolButton* portrait = addCompactButton(QStringLiteral("page-portrait"), QString(), tr("Hochformat"), [=, this] {
        if (pageSize().width() > pageSize().height())
            apply(pageSize().transposed());
    });
    QToolButton* landscape = addCompactButton(QStringLiteral("page-landscape"), QString(), tr("Querformat"), [=, this] {
        if (pageSize().height() > pageSize().width())
            apply(pageSize().transposed());
    });
    portrait->setObjectName(QStringLiteral("compactPortrait"));
    landscape->setObjectName(QStringLiteral("compactLandscape"));
    portrait->setCheckable(true);
    landscape->setCheckable(true);
    m_refreshers.append([=, this] {
        const bool wide = pageSize().width() > pageSize().height();
        portrait->setChecked(!wide);
        landscape->setChecked(wide);
    });
    // Seitenformat durch das CI gesperrt: ausgegraut mit dem Grund (wie die volle Leiste)
    m_refreshers.append([=, this] {
        const ci::Link link = m_editor.ciLink();
        const ci::ResolvedElement* page = link.pageSetup();
        const bool locked = page && page->element.locked;
        for (QWidget* c : QList<QWidget*>{format, w, h, portrait, landscape}) {
            c->setEnabled(!locked);
            if (locked)
                c->setToolTip(Editor::ciLockedText(page->origin.name));
        }
    });
    addSeparator();

    // Hintergrundfarbe der Seiten (Dokument › Hintergrund: durchgezogen bzw. keiner)
    QToolButton* background = addCompactButton(QString(), tr("Hintergrund"), tr("Hintergrundfarbe der Seiten"), {});
    background->setObjectName(QStringLiteral("compactBackground"));
    background->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_refreshers.append([background] {
        const Options& o = Options::instance();
        const std::optional<Color> c = o.integer(QStringLiteral("doc/background/type")) == 1
                                           ? Color::fromHex(o.text(QStringLiteral("doc/background/color")))
                                           : std::nullopt;
        background->setIcon(colorIcon(c, false));
    });
    connect(background, &QToolButton::clicked, this, [this, background] {
        auto* popup = new SimpleColorPopup(m_editor, tr("Hintergrundfarbe"), true, background);
        connect(popup, &SimpleColorPopup::colorChosen, this, [this](std::optional<Color> c, const QString&) {
            if (c)
                Options::instance().apply({{QStringLiteral("doc/background/type"), 1}, {QStringLiteral("doc/background/color"), c->toQColor().name()}},
                                          tr("Hintergrundfarbe"));
            else
                Options::instance().apply({{QStringLiteral("doc/background/type"), 0}}, tr("Hintergrundfarbe"));
            refresh();
        });
        popup->popup(background);
    });
    addSeparator();

    // Anschnitt (Dokument › Seitengrösse): Wert und Anzeige
    auto* bleedLabel = new QLabel(tr("Anschnitt:"), m_host);
    m_row->addWidget(bleedLabel);
    auto* bleed = new ExpressionSpinBox(m_host);
    bleed->setObjectName(QStringLiteral("compactBleed"));
    bleed->setToolTip(tr("Anschnitt: so weit dürfen Hintergründe und Bilder über den Seitenrand ragen (Druckerei meist 3 mm)"));
    bleed->setAccessibleName(tr("Anschnitt"));
    bleed->setLocale(uiLocale());
    bleed->setDecimals(1);
    bleed->setRange(0.0, 50.0);
    bleed->setSingleStep(0.5);
    bleed->setSuffix(QStringLiteral(" mm"));
    bleed->setKeyboardTracking(false);
    bleed->setFixedWidth(84);
    m_row->addWidget(bleed);
    connect(bleed, &QDoubleSpinBox::valueChanged, this, [](double v) {
        if (std::abs(v - Options::instance().number(QStringLiteral("doc/page/bleed"))) < 1e-9)
            return;
        Options::instance().apply({{QStringLiteral("doc/page/bleed"), v}, {QStringLiteral("doc/page/showBleed"), v > 0.0}}, tr("Anschnitt"));
    });
    m_refreshers.append([bleed] {
        const QSignalBlocker block(bleed);
        bleed->setValue(Options::instance().number(QStringLiteral("doc/page/bleed")));
    });
    addSeparator();
    // «Grösse ändern …» steht gleich darüber in der oberen Leiste
    QToolButton* more = addCompactButton(QString(), tr("Mehr …"), tr("Alle Einstellungen der Seite"), {});
    more->setObjectName(QStringLiteral("compactMore"));
    more->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(more);
    connect(menu, &QMenu::aboutToShow, this, [this, menu] {
        menu->clear();
        if (m_moreMenu)
            m_moreMenu(menu, QStringLiteral("page"));
    });
    more->setMenu(menu);
    m_refreshers.append([this, more] { more->setEnabled(bool(m_moreMenu)); });
}

void PropertyBar::buildCompactText()
{
    // Wie die volle Leiste: beim Schreiben die Markierung, sonst der ausgewählte Text bzw. die Vorgabe für neuen Text
    auto format = [this] { return compactTextFormat(); };
    auto apply = [this](const std::function<void(CharFormat&)>& fn, const QString& label) { applyCompactText(fn, label); };

    auto* font = new FontBox(m_editor, m_host);
    font->setObjectName(QStringLiteral("compactFont"));
    font->setToolTip(tr("Schrift"));
    font->setFixedWidth(kCompactFontWidth);
    m_row->addWidget(font);
    connect(font, &FontBox::familyActivated, this, [apply](const QString& family) {
        FontBox::noteUsed(family);
        apply([family](CharFormat& f) { f.family = family; }, tr("Schriftart"));
    });

    // Grösse − / Feld / +
    QToolButton* smaller = addCompactButton(QString(), QStringLiteral("−"), tr("Kleiner"), {});
    smaller->setObjectName(QStringLiteral("compactSmaller"));
    auto* size = new QComboBox(m_host);
    size->setObjectName(QStringLiteral("compactSize"));
    size->setToolTip(tr("Schriftgrösse in Punkt"));
    size->setEditable(true);
    size->setInsertPolicy(QComboBox::NoInsert);
    size->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    size->setMinimumContentsLength(6);
    for (double pt : kTextSizes)
        size->addItem(QStringLiteral("%1 pt").arg(pt), pt);
    m_row->addWidget(size);
    QToolButton* bigger = addCompactButton(QString(), QStringLiteral("+"), tr("Grösser"), {});
    bigger->setObjectName(QStringLiteral("compactBigger"));
    for (QToolButton* b : {smaller, bigger}) {
        QFont f = b->font();
        f.setPointSizeF(f.pointSizeF() * 1.3);
        f.setBold(true);
        b->setFont(f);
    }
    auto applySize = [apply](double pt) {
        if (pt > 0.0 && pt <= 3000.0)
            apply([pt](CharFormat& f) { f.sizePt = pt; }, tr("Schriftgrösse"));
    };
    connect(smaller, &QToolButton::clicked, this, [format, applySize] { applySize(nextTextSize(format().sizePt, false)); });
    connect(bigger, &QToolButton::clicked, this, [format, applySize] { applySize(nextTextSize(format().sizePt, true)); });
    connect(size, &QComboBox::activated, this, [size, applySize](int index) { applySize(size->itemData(index).toDouble()); });
    connect(size->lineEdit(), &QLineEdit::editingFinished, this, [size, applySize] {
        QString text = size->currentText();
        text.remove(QStringLiteral("pt")).replace(QLatin1Char(','), QLatin1Char('.'));
        bool ok = false;
        const double pt = text.trimmed().toDouble(&ok);
        if (ok)
            applySize(pt);
    });
    addSeparator();

    addCompactColorButton(tr("Farbe"), tr("Textfarbe"), false, true);
    QToolButton* bold = addCompactButton(QStringLiteral("text-bold"), QString(), tr("Fett (Strg+B)"), {});
    QToolButton* italic = addCompactButton(QStringLiteral("text-italic"), QString(), tr("Kursiv (Strg+I)"), {});
    bold->setObjectName(QStringLiteral("compactBold"));
    italic->setObjectName(QStringLiteral("compactItalic"));
    bold->setCheckable(true);
    italic->setCheckable(true);
    connect(bold, &QToolButton::clicked, this, [apply](bool on) { apply([on](CharFormat& f) { f.bold = on; }, tr("Fett")); });
    connect(italic, &QToolButton::clicked, this, [apply](bool on) { apply([on](CharFormat& f) { f.italic = on; }, tr("Kursiv")); });

    // Ausrichtung: ein Knopf mit der aktuellen, das Menü mit allen vier
    const QStringList alignIcons{QStringLiteral("align-left"), QStringLiteral("align-center"), QStringLiteral("align-right"),
                                 QStringLiteral("align-justify")};
    const QStringList alignTexts{tr("Linksbündig"), tr("Zentriert"), tr("Rechtsbündig"), tr("Blocksatz")};
    QToolButton* align = addCompactButton(alignIcons[0], QString(), tr("Ausrichtung"), {});
    align->setObjectName(QStringLiteral("compactAlign"));
    align->setPopupMode(QToolButton::InstantPopup);
    auto* alignMenu = new QMenu(align);
    auto* alignGroup = new QActionGroup(alignMenu);
    for (int i = 0; i < alignIcons.size(); ++i) {
        QAction* a = alignMenu->addAction(icon(alignIcons[i]), alignTexts[i]);
        a->setCheckable(true);
        a->setData(i);
        alignGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, i] {
            const auto how = TextParagraph::Align(i);
            TextTool& tool = m_canvas.textTool();
            if (tool.editing()) {
                tool.setAlignment(how);
                m_canvas.setFocus();
            } else {
                m_editor.setTextAlignment(how);
            }
            refresh();
        });
    }
    align->setMenu(alignMenu);

    m_refreshers.append([=, this] {
        const CharFormat f = format();
        {
            const QSignalBlocker block(font);
            font->setCurrentFamily(f.family);
        }
        if (!(size->lineEdit() && size->lineEdit()->hasFocus()) && !(size->view() && size->view()->isVisible())) {
            const QSignalBlocker block(size);
            size->setEditText(QStringLiteral("%1 pt").arg(uiLocale().toString(f.sizePt, 'g', 4))); // 9,5 pt (Eingabe: Komma oder Punkt)
        }
        bold->setChecked(f.bold);
        italic->setChecked(f.italic);
        const TextTool& tool = m_canvas.textTool();
        const QList<const TextObject*> texts = m_editor.selectedTexts();
        int how = 0;
        if (tool.editing())
            how = int(tool.currentAlignment());
        else if (!texts.isEmpty())
            how = int(texts.first()->paragraphs().first().align);
        how = std::clamp(how, 0, int(alignIcons.size()) - 1);
        align->setIcon(icon(alignIcons[how]));
        align->setToolTip(tr("Ausrichtung: %1").arg(alignTexts[how]));
        align->setEnabled(tool.editing() || !texts.isEmpty());
        for (QAction* a : alignGroup->actions())
            a->setChecked(a->data().toInt() == how);
    });
}

void PropertyBar::buildCompactShape(bool line, bool rectangle)
{
    if (line) {
        // Linien: Farbe der Linie und Stärke
        addCompactColorButton(tr("Farbe"), tr("Farbe der Linie"), true, false);
    } else {
        // Leerer Fotorahmen: zuerst «KI-Bild …» (Bild mit KI erzeugen im Seitenverhältnis des Rahmens, AiGenerate.h)
        QToolButton* aiImage = addCompactButton(QStringLiteral("bitmap-ai"), tr("KI-Bild …"),
                                                tr("Bild mit KI erzeugen: die KI malt ein Bild im Seitenverhältnis dieses Rahmens"),
                                                [this] { aigen::trigger(this); });
        aiImage->setObjectName(QStringLiteral("compactAiImage"));
        m_refreshers.append([this, aiImage] { aiImage->setVisible(aigen::emptyPhotoFrame(m_editor) != InvalidNodeId); });
        QToolButton* fill = addCompactColorButton(tr("Füllung"), tr("Füllfarbe"), false, false);
        // Mehrfarbige Grafiken und Gruppen: «Farben ändern» (die Hauptfarben einzeln) statt einer Füllfarbe für alles
        QToolButton* colors = simple::graphics::colorsButton(m_editor, m_host, [this] { refresh(); });
        m_row->addWidget(colors);
        m_refreshers.append([this, fill, colors] {
            const bool multi = simple::graphics::colorsApplicable(m_editor);
            colors->setVisible(multi);
            fill->setVisible(!multi);
            if (multi)
                simple::graphics::refreshColorsButton(colors, m_editor);
        });
    }
    addCompactOutline(line, false);
    if (line) {
        buildCompactLineStyle(); // Strichart und Linienenden (PropertyBarCompactExtras.cpp)
        buildCompactLineEnds();  // dazu Anfang und Ende einzeln im Menü «Linienenden» (PropertyBarLineEnds.cpp)
    }

    if (rectangle) {
        // Ecken: Rundung in Prozent der halben kürzeren Seite, alle vier gleich (ein Rückgängig-Schritt)
        auto rect = [this]() -> const RectangleObject* {
            const QList<const DrawObject*> objects = m_editor.selectedObjects();
            return objects.size() == 1 ? node_cast<RectangleObject>(objects.first()) : nullptr;
        };
        auto half = [this] {
            const QSizeF s = m_editor.selectionLocalSize();
            return std::max(0.01, std::min(std::abs(s.width()), std::abs(s.height())) / 2.0);
        };
        QToolButton* corners = addCompactSlider(
            QStringLiteral("corner-round"), tr("Ecken"), tr("Ecken abrunden"), 100, QStringLiteral(" %"),
            [rect, half] {
                const RectangleObject* r = rect();
                return r ? std::clamp(r->propertyValue(QStringLiteral("radiusTopLeft")).toDouble() / half() * 100.0, 0.0, 100.0) : 0.0;
            },
            {},
            [this, rect, half](double percent) {
                const RectangleObject* r = rect();
                if (!r)
                    return;
                const double radius = half() * percent / 100.0;
                if (std::abs(r->propertyValue(QStringLiteral("radiusTopLeft")).toDouble() - radius) < 1e-6
                    && r->propertyValue(QStringLiteral("cornersLinked")).toBool())
                    return;
                m_editor.modifyObject(r->id(), [radius](DrawObject& o) {
                    o.setPropertyValue(QStringLiteral("cornersLinked"), true);
                    o.setPropertyValue(QStringLiteral("radiusTopLeft"), radius);
                }, tr("Ecken"));
            });
        corners->setObjectName(QStringLiteral("compactCorners"));
    }

    buildCompactTransparency();
}

QToolButton* PropertyBar::addCompactOutline(bool line, bool image)
{
    // Kontur: keine oder eine Stärke, dazu die Farbe (Bilder: «Rand»)
    QToolButton* outline = addCompactButton(QStringLiteral("outline-width"), line ? tr("Stärke", "Linienstärke") : image ? tr("Rand") : tr("Kontur", "Umrisslinie"),
                                            line ? tr("Stärke der Linie") : image ? tr("Rand: Stärke und Farbe") : tr("Kontur: Stärke und Farbe"), {});
    outline->setObjectName(QStringLiteral("compactOutline"));
    outline->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(outline);
    if (!line)
        menu->addAction(icon(QStringLiteral("fill-none")), image ? tr("Kein Rand") : tr("Keine Kontur"), this,
                        [this] { m_editor.setSelectionStroke(std::nullopt); });
    for (double pt : {0.5, 1.0, 2.0, 4.0, 8.0, 16.0}) {
        const double mm = pt * 25.4 / 72.0;
        QAction* a = menu->addAction(tr("%1 pt").arg(uiLocale().toString(pt)), this, [this, mm, image] {
            // Bild ohne Rand: zuerst eine Farbe (dunkelgrau, auf weissem Papier sichtbar), sonst bliebe die Stärke unsichtbar
            if (image && m_editor.selectedObjects().value(0) && !m_editor.selectedObjects().first()->style().stroke)
                m_editor.setSelectionStroke(Color(0x3a, 0x3a, 0x3a));
            m_editor.setSelectionStrokeWidth(mm);
        });
        a->setData(mm);
    }
    if (!line) {
        menu->addSeparator();
        menu->addAction(icon(QStringLiteral("outline-pen")), image ? tr("Randfarbe …") : tr("Konturfarbe …"), this, [this, outline, image] {
            auto* popup = new SimpleColorPopup(m_editor, image ? tr("Randfarbe") : tr("Konturfarbe"), true, outline);
            connect(popup, &SimpleColorPopup::colorChosen, this, [this](std::optional<Color> c, const QString& ciName) {
                if (c && hasColorStyle(m_editor, ciName))
                    m_editor.applyStyle(QStringLiteral("color"), ciName, false);
                else
                    m_editor.setSelectionStroke(c);
                refresh();
            });
            popup->popup(outline);
        });
    }
    outline->setMenu(menu);
    return outline;
}

void PropertyBar::buildCompactTransparency()
{
    // Transparenz (gleichmässig, 0 = deckend)
    QToolButton* fade = addCompactSlider(
        QStringLiteral("tool-transparency"), tr("Transparenz"), tr("Transparenz"), 100, QStringLiteral(" %"),
        [this] {
            const QList<const DrawObject*> objects = m_editor.selectedObjects();
            return objects.isEmpty() ? 0.0 : objects.first()->effect(Effect::Transparency).maximum();
        },
        [this](double v) {
            for (const DrawObject* o : m_editor.selectedObjects())
                m_canvas.setEffectPreview(o->id(), Effect::Transparency, Ramp::uniform(v));
        },
        [this](double v) {
            m_canvas.clearEffectPreview();
            const QList<const DrawObject*> objects = m_editor.selectedObjects();
            if (!objects.isEmpty() && std::abs(objects.first()->effect(Effect::Transparency).maximum() - v) < 1e-9)
                return;
            m_editor.setSelectionEffect(Effect::Transparency, [v](Ramp& r) { r = v > 0.0 ? Ramp::uniform(v) : Ramp{}; }, tr("Transparenz"));
        });
    fade->setObjectName(QStringLiteral("compactTransparency"));}

void PropertyBar::buildCompactImage()
{
    // Die einfachen Bildwerkzeuge (SimpleImageBar, vom Hauptfenster gesetzt)
    if (m_imageSection) {
        m_row->addWidget(m_imageSection);
        m_imageSection->show();
    }
}

void PropertyBar::buildCompactCommon(const QString& kind)
{
    if (kind == QLatin1String("image")) {
        addCompactOutline(false, true); // Rand
        buildCompactTransparency();     // auch für Bilder
    }
    // Spiegeln (nicht für Text, Diagramme, Tabellen und Mockups), «Position» und «Format übertragen» (PropertyBarCompactExtras.cpp)
    if (kind != QLatin1String("text") && kind != QLatin1String("chart") && kind != QLatin1String("table") && kind != QLatin1String("mockup"))
        buildCompactFlip();
    addSeparator();
    // «Position» mit Nach vorne / Nach hinten und «An Seite ausrichten», «Format übertragen» (PropertyBarCompactExtras.cpp)
    buildCompactPosition();
    buildCompactFormatPainter();
    QToolButton* duplicate = addCompactButton(QStringLiteral("edit-duplicate"), QString(), tr("Duplizieren (Strg+D)"),
                                              [this] { m_editor.duplicateSelection(); });
    duplicate->setObjectName(QStringLiteral("compactDuplicate"));
    QToolButton* remove = addCompactButton(QStringLiteral("edit-delete"), QString(), tr("Löschen (Entf)"), [this] { m_editor.deleteSelection(); });
    remove->setObjectName(QStringLiteral("compactDelete"));
    QToolButton* lock = addCompactButton(QStringLiteral("lock"), QString(), tr("Sperren"), {});
    lock->setObjectName(QStringLiteral("compactLock"));
    lock->setCheckable(true);
    connect(lock, &QToolButton::clicked, this, [this] { m_editor.setSelectionLocked(!m_editor.selectionHasLocked()); });
    m_refreshers.append([this, duplicate, remove, lock] {
        const bool any = !m_editor.selection().isEmpty();
        duplicate->setEnabled(any);
        remove->setEnabled(any);
        lock->setEnabled(any);
        const bool locked = any && m_editor.selectionHasLocked();
        lock->setChecked(locked);
        lock->setIcon(icon(locked ? QStringLiteral("lock") : QStringLiteral("lock-open")));
        lock->setToolTip(locked ? tr("Entsperren") : tr("Sperren"));
    });
    QToolButton* more = addCompactButton(QString(), tr("Mehr …"), tr("Die vollen Dialoge wie in «Fortgeschritten»"), {});
    more->setObjectName(QStringLiteral("compactMore"));
    more->setPopupMode(QToolButton::InstantPopup);
    auto* menu = new QMenu(more);
    connect(menu, &QMenu::aboutToShow, this, [this, menu, kind] {
        menu->clear();
        if (m_moreMenu)
            m_moreMenu(menu, kind);
    });
    more->setMenu(menu);
    m_refreshers.append([this, more] { more->setEnabled(bool(m_moreMenu)); });
}

} // namespace vek
