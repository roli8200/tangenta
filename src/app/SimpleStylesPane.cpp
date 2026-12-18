// «Einfach» › Marke › Stil des Dokuments (ROKA 16.12.2026, Teil B, Punkt 3): Farbrollen, «Farbe überall ändern …»,
// Farbpaletten, Farben aus Fotos und Schriftpaare. Die Rechnungen stehen in SimpleStyles.cpp.
#include "SimpleStyles.h"

#include "DocumentPalette.h"
#include "Editor.h"
#include "Icons.h"
#include "SimpleColorPopup.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleWidgets.h"
#include "TextObject.h"
#include "Theme.h"

#include <QApplication>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QPushButton>
#include <QScreen>
#include <QShowEvent>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <utility>

namespace vek::simple::docstyle {

namespace {

constexpr int kPalettesShown = 12;
constexpr int kFontsShown = 6;

qreal screenRatio(const QWidget* w)
{
    return w && w->screen() ? w->screen()->devicePixelRatio() : qApp->devicePixelRatio();
}

// Farbstreifen einer Palette: Hauptfarbe breit, dann Zweitfarbe, Akzent, Text; Hintergrund als Grund
QPixmap paletteStrip(const Palette& p, const QSize& size, qreal dpr)
{
    QPixmap pm(size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter painter(&pm);
    painter.setRenderHint(QPainter::Antialiasing);
    const QRectF r(0.5, 0.5, size.width() - 1.0, size.height() - 1.0);
    QPainterPath clip;
    clip.addRoundedRect(r, 6, 6);
    painter.setClipPath(clip);
    painter.fillRect(r, p.colors[std::size_t(Role::Background)].toQColor());
    // Haupt 40 %, Zweit 24 %, Akzent 16 %, Text-Balken unten über die Breite
    const double w = r.width();
    const double band = r.height() * 0.70;
    const QList<std::pair<Role, double>> parts{{Role::Main, 0.40}, {Role::Second, 0.24}, {Role::Accent, 0.16}};
    double x = r.left();
    for (const auto& [role, share] : parts) {
        painter.fillRect(QRectF(x, r.top(), w * share, band), p.colors[std::size_t(role)].toQColor());
        x += w * share;
    }
    // rechts der Grund mit einer Textzeile in der Textfarbe
    painter.fillRect(QRectF(x + w * 0.04, r.top() + band * 0.30, w * 0.12, band * 0.12), p.colors[std::size_t(Role::Text)].toQColor());
    painter.fillRect(QRectF(x + w * 0.04, r.top() + band * 0.55, w * 0.08, band * 0.12), p.colors[std::size_t(Role::Text)].toQColor());
    painter.fillRect(QRectF(r.left(), r.top() + band, w, r.height() - band), p.colors[std::size_t(Role::Text)].toQColor());
    painter.setClipping(false);
    painter.setPen(QPen(QColor(0, 0, 0, 60), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(r, 6, 6);
    return pm;
}

// Muster eines Schriftpaars: «Titel» in der Titelschrift, darunter eine Zeile Fliesstext
QPixmap fontPairSample(const FontPair& pair, const QSize& size, qreal dpr, bool available)
{
    QPixmap pm(size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    QColor ink = theme::color(theme::Ui::Text);
    QColor muted = theme::color(theme::Ui::MutedText);
    if (!available) {
        ink = theme::color(theme::Ui::FaintText);
        muted = ink;
    }
    QFont heading(TextObject::resolvedFamily(pair.heading));
    heading.setPixelSize(int(size.height() * 0.42));
    heading.setBold(pair.headingBold.value_or(false));
    p.setFont(heading);
    p.setPen(ink);
    const QRectF top(6, 2, size.width() - 12, size.height() * 0.58);
    p.drawText(top, Qt::AlignLeft | Qt::AlignBottom, QFontMetrics(heading).elidedText(SimpleSidebar::tr("Titel"), Qt::ElideRight, int(top.width())));
    QFont body(TextObject::resolvedFamily(pair.body));
    body.setPixelSize(std::max(9, int(size.height() * 0.2)));
    p.setFont(body);
    p.setPen(muted);
    const QRectF bottom(6, size.height() * 0.62, size.width() - 12, size.height() * 0.36);
    p.drawText(bottom, Qt::AlignLeft | Qt::AlignTop,
               QFontMetrics(body).elidedText(SimpleSidebar::tr("Fliesstext und Angaben"), Qt::ElideRight, int(bottom.width())));
    return pm;
}

// Rundes Farbfeld einer Rolle (leer: gestrichelter Kreis)
QPixmap roleSwatch(const std::optional<Color>& c, int side, qreal dpr)
{
    QPixmap pm(QSize(side, side) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF r(1.5, 1.5, side - 3.0, side - 3.0);
    if (c) {
        // Rand in der Farbe der Felder: dunkle Farben bleiben im dunklen Schema sichtbar
        p.setPen(QPen(theme::color(theme::Ui::FieldBorder), 1));
        p.setBrush(c->toQColor());
        p.drawEllipse(r);
    } else {
        QPen pen(theme::color(theme::Ui::FieldBorder), 1.4, Qt::DashLine);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(r);
    }
    return pm;
}

// Farbfeld als Symbol, das auch ausgegraut seine Farbe zeigt (ein CI ohne fremde Farben sperrt die Knöpfe)
QIcon swatchIcon(const QPixmap& pm)
{
    QIcon icon;
    icon.addPixmap(pm, QIcon::Normal);
    icon.addPixmap(pm, QIcon::Disabled);
    return icon;
}

QLabel* subHeading(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    l->setContentsMargins(0, 4, 0, 0);
    return l;
}

QLabel* hintLabel(const QString& text, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    l->setWordWrap(true);
    theme::bind(l, [l] { l->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    return l;
}

QToolButton* tileButton(QWidget* parent)
{
    auto* b = new QToolButton(parent);
    b->setCursor(Qt::PointingHandCursor);
    b->setAutoRaise(true);
    b->setCheckable(true);
    b->setStyleSheet(theme::css(QStringLiteral("QToolButton { border: 1px solid transparent; border-radius: 8px; padding: 2px; background: transparent; }"
                                               "QToolButton:hover { border-color: @accent; background: @hover; }"
                                               "QToolButton:checked { border: 2px solid @accent; }")));
    return b;
}

// Aufklapper «Welche Farbe ersetzen?»: die Farben des Dokuments; ein Klick wählt sie
class ReplacePicker final : public QFrame {
public:
    ReplacePicker(const QList<Color>& colors, std::function<void(const Color&)> chosen, QWidget* parent)
        : QFrame(parent, Qt::Popup)
    {
        setObjectName(QStringLiteral("simpleReplacePicker"));
        setAttribute(Qt::WA_DeleteOnClose);
        setFrameShape(QFrame::StyledPanel);
        theme::bind(this, [this] {
            setStyleSheet(theme::css(QStringLiteral("QFrame#simpleReplacePicker { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }"
                                                    "QFrame#simpleReplacePicker QToolButton { border: 1px solid transparent; border-radius: 4px; padding: 1px; }"
                                                    "QFrame#simpleReplacePicker QToolButton:hover { border-color: @accent; background: @hover; }")));
        });
        auto* box = new QVBoxLayout(this);
        box->setContentsMargins(10, 8, 10, 10);
        box->setSpacing(6);
        box->addWidget(subHeading(SimpleSidebar::tr("Welche Farbe ersetzen?"), this));
        auto* grid = new QGridLayout;
        grid->setSpacing(2);
        const qreal dpr = screenRatio(parent);
        for (int i = 0; i < colors.size(); ++i) {
            const Color c = colors[i];
            auto* b = new QToolButton(this);
            b->setObjectName(QStringLiteral("simpleReplaceSource"));
            b->setProperty("color", c.toHex());
            b->setIcon(QIcon(roleSwatch(c, 22, dpr)));
            b->setIconSize(QSize(22, 22));
            b->setFixedSize(28, 28);
            b->setToolTip(c.toHex().toUpper());
            b->setAccessibleName(c.toHex());
            QObject::connect(b, &QToolButton::clicked, this, [this, c, chosen] {
                close();
                chosen(c);
            });
            grid->addWidget(b, i / 8, i % 8);
        }
        grid->setColumnStretch(8, 1);
        box->addLayout(grid);
        box->addWidget(hintLabel(SimpleSidebar::tr("Danach die neue Farbe wählen: sie ersetzt diese überall, auf allen Seiten."), this));
        setMaximumWidth(300);
    }
    void popupAt(QWidget* anchor)
    {
        adjustSize();
        QPoint pos = anchor->mapToGlobal(QPoint(0, anchor->height() + 2));
        if (const QScreen* screen = anchor->screen()) {
            const QRect avail = screen->availableGeometry();
            if (pos.y() + height() > avail.bottom())
                pos.setY(anchor->mapToGlobal(QPoint(0, 0)).y() - height() - 2);
            pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - width())));
        }
        move(pos);
        show();
    }
};

} // namespace

StylesPane::StylesPane(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleStyles"));
    m_box = new QVBoxLayout(this);
    m_box->setContentsMargins(0, 0, 0, 0);
    m_box->setSpacing(6);
    // Nachführen gebündelt (Ziehen ändert das Dokument laufend) und nur sichtbar
    auto* timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->setInterval(150);
    connect(timer, &QTimer::timeout, this, [this] { refresh(); });
    connect(&m_bar.editor(), &Editor::documentChanged, timer, qOverload<>(&QTimer::start));
    connect(&m_bar.editor(), &Editor::documentReplaced, this, [this] { refresh(); });
    theme::bind(this, [this] {
        m_key.clear(); // Muster in den Farben des Schemas neu zeichnen
        refresh();
    });
    m_dirty = true; // erst beim ersten Zeigen aufbauen (das Hauptfenster entsteht schneller)
}

void StylesPane::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (std::exchange(m_dirty, false))
        rebuild();
}

void StylesPane::refresh()
{
    if (isVisible())
        rebuild();
    else
        m_dirty = true;
}

void StylesPane::setShowAll(bool palettes, bool fonts)
{
    m_allPalettes = palettes;
    m_allFonts = fonts;
    m_key.clear();
    rebuild();
}

QToolButton* StylesPane::paletteButton(const QString& id) const
{
    return findChild<QToolButton*>(QStringLiteral("simpleStylePalette-") + id);
}

QToolButton* StylesPane::fontPairButton(const QString& id) const
{
    return findChild<QToolButton*>(QStringLiteral("simpleStyleFonts-") + id);
}

void StylesPane::report(const QString& text) const
{
    if (m_bar.hooks().message)
        m_bar.hooks().message(text);
}

void StylesPane::rebuild()
{
    Editor& ed = m_bar.editor();
    const Analysis analysis = analyze(ed);
    const Stored current = stored(ed.document());
    const QList<Color> photos = photoColors(ed, 6);
    const std::optional<Palette> ci = ciPalette(ed);
    const std::optional<FontPair> ciFonts = ciFontPair(ed);
    const bool foreignColors = foreignColorsAllowed(ed);
    const bool foreignFonts = foreignFontsAllowed(ed);
    // Nur neu aufbauen, wenn sich etwas Sichtbares geändert hat
    QByteArray key;
    for (const std::optional<Color>& c : analysis.roles.colors)
        key += c ? c->toHex().toLatin1() : QByteArrayLiteral("-");
    for (const Color& c : photos)
        key += c.toHex().toLatin1();
    key += (current.palette ? current.palette->id.toUtf8() : QByteArray()) + '|' + (current.fonts ? current.fonts->id.toUtf8() : QByteArray());
    key += '|' + (ci ? ci->name.toUtf8() : QByteArray()) + (ciFonts ? ciFonts->heading.toUtf8() + ciFonts->body.toUtf8() : QByteArray());
    key += QByteArray::number(int(foreignColors)) + QByteArray::number(int(foreignFonts)) + QByteArray::number(int(m_allPalettes))
           + QByteArray::number(int(m_allFonts));
    if (key == m_key && m_box->count() > 0)
        return;
    m_key = key;
    while (QLayoutItem* item = m_box->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            // nicht mehr auffindbar (Tests, Barrierefreiheit), gelöscht wird später
            w->hide();
            w->setObjectName(QString());
            for (QWidget* child : w->findChildren<QWidget*>())
                child->setObjectName(QString());
            w->deleteLater();
        }
        delete item;
    }
    m_roleButtons.clear();
    const qreal dpr = screenRatio(this);

    m_box->addWidget(sectionLabel(SimpleSidebar::tr("Stil des Dokuments"), this));
    m_box->addWidget(hintLabel(SimpleSidebar::tr("Farben und Schriften für das ganze Dokument: ein Klick, alle Seiten, ein Rückgängig-Schritt."), this));

    // Farbrollen
    m_box->addWidget(subHeading(SimpleSidebar::tr("Farbrollen"), this));
    auto* roles = new QWidget(this);
    auto* roleRow = new QHBoxLayout(roles);
    roleRow->setContentsMargins(0, 0, 0, 0);
    roleRow->setSpacing(2);
    for (int i = 0; i < RoleCount; ++i) {
        const Role role = Role(i);
        const std::optional<Color> c = analysis.roles.at(role);
        auto* b = new QToolButton(roles);
        b->setObjectName(QStringLiteral("simpleStyleRole-%1").arg(i));
        b->setIcon(swatchIcon(roleSwatch(c, 30, dpr)));
        b->setIconSize(QSize(30, 30));
        b->setText(roleShort(role));
        b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        b->setAutoRaise(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumWidth(40);
        b->setProperty("color", c ? c->toHex() : QString());
        b->setAccessibleName(roleName(role));
        // Ohne Farbe dieser Rolle gibt es nichts umzufärben; der Hintergrund lässt sich trotzdem setzen
        const bool usable = (c.has_value() || role == Role::Background) && foreignColors;
        b->setEnabled(usable);
        b->setToolTip(!foreignColors ? SimpleSidebar::tr("%1 %2 (das CI erlaubt nur seine Hausfarben)").arg(roleName(role), c ? c->toHex().toUpper() : QString())
                      : c ? SimpleSidebar::tr("%1 %2: klicken ändert sie im ganzen Dokument, hellere und dunklere Töne gehen mit").arg(roleName(role), c->toHex().toUpper())
                      : role == Role::Background ? SimpleSidebar::tr("Hintergrund: noch keiner; klicken setzt die Hintergrundfarbe der Seiten")
                                                 : SimpleSidebar::tr("%1: kommt im Dokument noch nicht vor").arg(roleName(role)));
        connect(b, &QToolButton::clicked, this, [this, i, b] { chooseRole(i, b); });
        roleRow->addWidget(b, 1);
        m_roleButtons << b;
    }
    m_box->addWidget(roles);

    // Farbe überall ändern
    auto* replace = new QPushButton(icon(QStringLiteral("fx-adjust-replacecolors")), SimpleSidebar::tr("Farbe überall ändern …"), this);
    replace->setObjectName(QStringLiteral("simpleStyleReplace"));
    replace->setToolTip(SimpleSidebar::tr("Eine Farbe des Dokuments wählen und auf allen Seiten durch eine neue ersetzen: Flächen, Konturen, "
                                          "Verläufe und Text"));
    replace->setCursor(Qt::PointingHandCursor);
    replace->setEnabled(foreignColors);
    connect(replace, &QPushButton::clicked, this, [this, replace] { startReplace(replace); });
    m_box->addWidget(replace, 0, Qt::AlignLeft);

    // Farbpaletten: im CI-Dokument die Hausfarben zuerst; verbietet das CI fremde Farben, nur diese
    m_box->addWidget(subHeading(SimpleSidebar::tr("Farbpaletten"), this));
    QList<Palette> shown;
    if (ci)
        shown << *ci;
    if (foreignColors) {
        const QList<Palette>& all = palettes();
        for (int i = 0; i < all.size() && (m_allPalettes || i < kPalettesShown); ++i)
            shown << all[i];
    } else {
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Das CI «%1» erlaubt nur seine Hausfarben.").arg(ed.ciLink().name), this));
    }
    auto* paletteHolder = new QWidget(this);
    auto* paletteFlow = new FlowLayout(paletteHolder, 4);
    const QSize stripSize(74, 36);
    for (const Palette& p : std::as_const(shown)) {
        QToolButton* b = tileButton(paletteHolder);
        b->setObjectName(QStringLiteral("simpleStylePalette-") + p.id);
        b->setIcon(QIcon(paletteStrip(p, stripSize, dpr)));
        b->setIconSize(stripSize);
        b->setToolTip(SimpleSidebar::tr("Farbpalette «%1»: aufs ganze Dokument").arg(p.name));
        b->setAccessibleName(p.name);
        b->setChecked(current.palette && current.palette->id == p.id);
        connect(b, &QToolButton::clicked, this, [this, p] {
            const int n = applyPalette(m_bar.editor(), p);
            report(n > 0 ? SimpleSidebar::tr("Farbpalette «%1»: %n Objekt(e) umgefärbt.", nullptr, n).arg(p.name)
                         : SimpleSidebar::tr("Farbpalette «%1» gewählt: neue Elemente kommen in diesen Farben.").arg(p.name));
            m_key.clear();
            rebuild();
        });
        paletteFlow->addWidget(b);
    }
    m_box->addWidget(paletteHolder);
    if (foreignColors && palettes().size() > kPalettesShown) {
        auto* more = new QToolButton(this);
        more->setObjectName(QStringLiteral("simpleStylePalettesAll"));
        more->setAutoRaise(true);
        more->setCursor(Qt::PointingHandCursor);
        more->setText(m_allPalettes ? SimpleSidebar::tr("Weniger anzeigen") : SimpleSidebar::tr("Alle %1 Paletten anzeigen ›").arg(palettes().size()));
        connect(more, &QToolButton::clicked, this, [this] { setShowAll(!m_allPalettes, m_allFonts); });
        m_box->addWidget(more, 0, Qt::AlignLeft);
    }

    // Farben aus Fotos
    if (!photos.isEmpty()) {
        m_box->addWidget(subHeading(SimpleSidebar::tr("Farben aus Fotos"), this));
        auto* swatches = new QWidget(this);
        auto* flow = new FlowLayout(swatches, 4);
        for (const Color& c : photos) {
            auto* b = new QToolButton(swatches);
            b->setObjectName(QStringLiteral("simpleStylePhotoColor"));
            b->setIcon(swatchIcon(roleSwatch(c, 24, dpr)));
            b->setIconSize(QSize(24, 24));
            b->setAutoRaise(true);
            b->setCursor(Qt::PointingHandCursor);
            b->setToolTip(SimpleSidebar::tr("%1 aus den Fotos: klicken färbt das markierte Objekt").arg(c.toHex().toUpper()));
            b->setAccessibleName(c.toHex());
            b->setEnabled(foreignColors);
            connect(b, &QToolButton::clicked, this, [this, c] {
                Editor& editor = m_bar.editor();
                if (editor.selection().isEmpty()) {
                    report(SimpleSidebar::tr("Zuerst ein Objekt markieren."));
                    return;
                }
                if (!editor.selectedTexts().isEmpty() && editor.selectedTexts().size() == editor.selectedObjects().size())
                    editor.applyTextFormat([c](CharFormat& f) {
                        f.color = c;
                        f.colorStyle.clear();
                    }, SimpleSidebar::tr("Textfarbe"));
                else
                    editor.setSelectionFill(Fill::solid(c));
            });
            flow->addWidget(b);
        }
        m_box->addWidget(swatches);
        if (const std::optional<Palette> fromPhotos = photoPalette(ed); fromPhotos && foreignColors) {
            QToolButton* b = tileButton(this);
            b->setObjectName(QStringLiteral("simpleStylePalette-photos"));
            b->setCheckable(false);
            b->setIcon(QIcon(paletteStrip(*fromPhotos, stripSize, dpr)));
            b->setIconSize(stripSize);
            b->setText(QStringLiteral(" ") + SimpleSidebar::tr("Als Farbpalette anwenden"));
            b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            b->setToolTip(SimpleSidebar::tr("Die Farben der Fotos als Farbpalette aufs ganze Dokument"));
            connect(b, &QToolButton::clicked, this, [this, p = *fromPhotos] {
                const int n = applyPalette(m_bar.editor(), p);
                report(SimpleSidebar::tr("Farben aus Fotos: %n Objekt(e) umgefärbt.", nullptr, n));
                m_key.clear();
                rebuild();
            });
            m_box->addWidget(b, 0, Qt::AlignLeft);
        }
    }

    // Schriftpaare
    m_box->addWidget(subHeading(SimpleSidebar::tr("Schriftpaare"), this));
    QList<FontPair> pairs;
    if (ciFonts)
        pairs << *ciFonts;
    if (foreignFonts) {
        const QList<FontPair>& all = fontPairs();
        for (int i = 0; i < all.size() && (m_allFonts || i < kFontsShown); ++i)
            pairs << all[i];
    } else {
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Das CI «%1» erlaubt nur seine Schriften.").arg(ed.ciLink().name), this));
    }
    // Graue Paare: eine ihrer Schriften fehlt auf diesem Computer (ROKA 18.12.2026: ohne Hinweis unverständlich); das
    // Setup installiert die mitgelieferten Schriften, Extras › Schriften installieren führt dorthin
    QList<bool> pairUsable;
    for (const FontPair& pair : pairs)
        pairUsable << pairAvailable(pair);
    if (const qsizetype missing = pairUsable.count(false); missing > 0) {
        auto* note = hintLabel(missing == pairUsable.size()
                                   ? SimpleSidebar::tr("Die Schriften der Schriftpaare sind auf diesem Computer nicht installiert. "
                                                       "TANGENTA bringt sie mit, das Setup installiert sie.")
                                   : SimpleSidebar::tr("Grau: Eine Schrift des Paars ist auf diesem Computer nicht installiert. "
                                                       "TANGENTA bringt sie mit, das Setup installiert sie."),
                               this);
        note->setObjectName(QStringLiteral("simpleStyleFontsMissing"));
        m_box->addWidget(note);
        auto* install = new QToolButton(this);
        install->setObjectName(QStringLiteral("simpleStyleFontsInstall"));
        install->setAutoRaise(true);
        install->setCursor(Qt::PointingHandCursor);
        install->setText(SimpleSidebar::tr("Schriften installieren …"));
        connect(install, &QToolButton::clicked, this, [this] {
            QWidget* top = window();
            if (top->parentWidget()) // Leiste ausserhalb des Hauptfensters
                top = top->parentWidget()->window();
            if (QAction* a = top->findChild<QAction*>(QStringLiteral("installFonts")))
                a->trigger();
        });
        m_box->addWidget(install, 0, Qt::AlignLeft);
    }
    auto* fontHolder = new QWidget(this);
    auto* fontGrid = new QGridLayout(fontHolder);
    fontGrid->setContentsMargins(0, 0, 0, 0);
    fontGrid->setSpacing(4);
    const QSize sampleSize(118, 48);
    for (int i = 0; i < pairs.size(); ++i) {
        const FontPair& pair = pairs[i];
        const bool available = pairUsable[i];
        QToolButton* b = tileButton(fontHolder);
        b->setObjectName(QStringLiteral("simpleStyleFonts-") + pair.id);
        b->setIcon(QIcon(fontPairSample(pair, sampleSize, dpr, available)));
        b->setIconSize(sampleSize);
        b->setAccessibleName(pair.name);
        b->setChecked(current.fonts && current.fonts->id == pair.id);
        QStringList missing;
        for (const QString& family : {pair.heading, pair.body})
            if (!fontAvailable(family) && !missing.contains(family))
                missing << family;
        b->setToolTip(missing.isEmpty() ? SimpleSidebar::tr("Schriftpaar «%1»: Titel in %2, Text in %3").arg(pair.name, pair.heading, pair.body)
                                        : SimpleSidebar::tr("Schriftpaar «%1»: es fehlt %2 (Extras › Schriften installieren)").arg(pair.name, missing.join(QStringLiteral(", "))));
        b->setEnabled(available);
        connect(b, &QToolButton::clicked, this, [this, pair] {
            const int n = applyFontPair(m_bar.editor(), pair);
            report(n > 0 ? SimpleSidebar::tr("Schriftpaar «%1»: %n Text(e) geändert.", nullptr, n).arg(pair.name)
                         : SimpleSidebar::tr("Schriftpaar «%1» gewählt: neue Texte kommen in diesen Schriften.").arg(pair.name));
            m_key.clear();
            rebuild();
        });
        fontGrid->addWidget(b, i / 2, i % 2);
    }
    m_box->addWidget(fontHolder);
    if (foreignFonts && fontPairs().size() > kFontsShown) {
        auto* more = new QToolButton(this);
        more->setObjectName(QStringLiteral("simpleStyleFontsAll"));
        more->setAutoRaise(true);
        more->setCursor(Qt::PointingHandCursor);
        more->setText(m_allFonts ? SimpleSidebar::tr("Weniger anzeigen") : SimpleSidebar::tr("Alle %1 Schriftpaare anzeigen ›").arg(fontPairs().size()));
        connect(more, &QToolButton::clicked, this, [this] { setShowAll(m_allPalettes, !m_allFonts); });
        m_box->addWidget(more, 0, Qt::AlignLeft);
    }
}

void StylesPane::chooseRole(int index, QToolButton* anchor)
{
    const Role role = Role(index);
    auto* popup = new SimpleColorPopup(m_bar.editor(), roleName(role), false, anchor);
    connect(popup, &SimpleColorPopup::colorChosen, this, [this, role](std::optional<Color> c, const QString&) {
        if (!c)
            return;
        const int n = applyRole(m_bar.editor(), role, *c);
        report(SimpleSidebar::tr("%1: %n Objekt(e) umgefärbt.", nullptr, n).arg(roleName(role)));
        m_key.clear();
        rebuild();
    });
    popup->popup(anchor);
}

void StylesPane::startReplace(QWidget* anchor)
{
    Editor& ed = m_bar.editor();
    QList<Color> colors;
    for (const Color& c : DocumentPalette::documentColors(ed.document())) {
        const Color o(c.r, c.g, c.b);
        if (!colors.contains(o) && colorUsage(ed, o).objects > 0)
            colors << o;
    }
    if (colors.isEmpty()) {
        report(SimpleSidebar::tr("Noch keine Farben im Dokument."));
        return;
    }
    QPointer<QWidget> guard(anchor);
    auto* picker = new ReplacePicker(colors, [this, guard](const Color& from) {
        if (!guard)
            return;
        auto* popup = new SimpleColorPopup(m_bar.editor(), SimpleSidebar::tr("Neue Farbe für %1").arg(from.toHex().toUpper()), false, guard);
        connect(popup, &SimpleColorPopup::colorChosen, this, [this, from](std::optional<Color> c, const QString&) {
            if (!c)
                return;
            int n = 0;
            if (replaceColorAsking(m_bar.editor(), from, *c, window(), &n))
                report(SimpleSidebar::tr("Farbe %1 überall ersetzt: %n Objekt(e).", nullptr, n).arg(from.toHex().toUpper()));
            m_key.clear();
            rebuild();
        });
        popup->popup(guard);
    }, anchor);
    picker->popupAt(anchor);
}

} // namespace vek::simple::docstyle
