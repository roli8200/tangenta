// «Einfach» › Marke › Stil des Dokuments (ROKA 16.12.2026, Teil B, Punkt 3; 19.12.2026: Brandings): Farbrollen, Schriften
// des Dokuments, «Farbe überall ändern …», Brandings (Farben und Schriften zusammen, nach Kategorien, mit Vorschau beim
// Darüberfahren) und Farben aus Fotos. Die Rechnungen stehen in SimpleStyles.cpp.
#include "SimpleStyles.h"

#include "DocumentPalette.h"
#include "Editor.h"
#include "FontBox.h"
#include "Icons.h"
#include "SimpleColorPopup.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleWidgets.h"
#include "TextObject.h"
#include "Theme.h"

#include <QApplication>
#include <QEvent>
#include <QFrame>
#include <QGuiApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QPushButton>
#include <QScreen>
#include <QShowEvent>
#include <QTextOption>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <functional>
#include <cmath>
#include <utility>

namespace vek::simple::docstyle {

namespace {

constexpr int kPreviewDelayMs = 450;
constexpr int kTileOverview = 3;            // Kacheln je Kategorie in der Übersicht
const QSize kTileIcon(70, 99);              // Seite im Hochformat 100 : 141; drei Kacheln passen in den Seitenstreifen
constexpr double kPageWidth = 100.0;
constexpr double kPageHeight = 141.0;

qreal screenRatio(const QWidget* w)
{
    return w && w->screen() ? w->screen()->devicePixelRatio() : qApp->devicePixelRatio();
}

double relativeLuminance(const QColor& c)
{
    auto lin = [](double v) { return v <= 0.03928 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
    return 0.2126 * lin(c.redF()) + 0.7152 * lin(c.greenF()) + 0.0722 * lin(c.blueF());
}

double contrastRatio(const QColor& a, const QColor& b)
{
    const double la = relativeLuminance(a), lb = relativeLuminance(b);
    return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}

// Die Farbe mit dem besten Kontrast zu bg
QColor readableOn(const QColor& bg, const QList<QColor>& candidates)
{
    QColor best = candidates.value(0);
    double ratio = 0;
    for (const QColor& c : candidates)
        if (const double r = contrastRatio(bg, c); r > ratio) {
            ratio = r;
            best = c;
        }
    return best;
}

QColor mixed(const QColor& a, const QColor& b, double t)
{
    return QColor::fromRgbF(a.redF() * (1 - t) + b.redF() * t, a.greenF() * (1 - t) + b.greenF() * t, a.blueF() * (1 - t) + b.blueF() * t);
}

QFont pageFont(const QString& family, double pixelSize, bool bold)
{
    QFont f(TextObject::resolvedFamily(family));
    f.setPixelSize(std::max(1, int(std::lround(pixelSize))));
    f.setBold(bold);
    return f;
}

// Text in eine Zeile der Breite width einpassen: die Schrift schrumpft bis minimum, dann wird gekürzt
void drawFitted(QPainter& p, const QRectF& rect, const QString& text, QFont font, Qt::Alignment align, double minimumPixel)
{
    int size = font.pixelSize();
    while (size > minimumPixel && QFontMetricsF(font).horizontalAdvance(text) > rect.width()) {
        font.setPixelSize(--size);
    }
    p.setFont(font);
    p.drawText(rect, align | Qt::AlignVCenter | Qt::TextSingleLine, QFontMetricsF(font).elidedText(text, Qt::ElideRight, rect.width()));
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

QPixmap brandingPage(const Branding& branding, const QSize& size, qreal dpr, bool detailed, bool available)
{
    QPixmap pm(size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    const double s = size.width() / kPageWidth;
    auto R = [s](double x, double y, double w, double h) { return QRectF(x * s, y * s, w * s, h * s); };
    const QColor main = branding.palette.colors[std::size_t(Role::Main)].toQColor();
    const QColor second = branding.palette.colors[std::size_t(Role::Second)].toQColor();
    const QColor accent = branding.palette.colors[std::size_t(Role::Accent)].toQColor();
    const QColor ground = branding.palette.colors[std::size_t(Role::Background)].toQColor();
    const QColor ink = branding.palette.colors[std::size_t(Role::Text)].toQColor();
    const FontPair& fonts = branding.fonts;
    const double radius = detailed ? 7.0 : 5.0;
    QPainterPath clip;
    const QRectF page(0.5, 0.5, size.width() - 1.0, size.height() - 1.0);
    clip.addRoundedRect(page, radius, radius);
    p.setClipPath(clip);
    p.setOpacity(available ? 1.0 : 0.5);
    p.fillRect(page, ground);

    // Kopf in der Hauptfarbe: Titel und Untertitel in der Titelschrift
    p.fillRect(R(0, 0, 100, 50), main);
    const QColor onMain = readableOn(main, {ground, ink, QColor(255, 255, 255), QColor(0, 0, 0)});
    p.setPen(onMain);
    drawFitted(p, R(8, 12, 84, 20), SimpleSidebar::tr("Willkommen"), pageFont(fonts.heading, 13.5 * s, fonts.headingBold.value_or(false)),
               Qt::AlignLeft, 6);
    if (detailed) {
        p.setPen(mixed(main, onMain, 0.85));
        drawFitted(p, R(8, 33, 84, 9), SimpleSidebar::tr("Untertitel in der Titelschrift"), pageFont(fonts.heading, 5.4 * s, false), Qt::AlignLeft, 6);
    } else {
        p.fillRect(R(8, 36, 52, 2.6), mixed(main, onMain, 0.7));
    }

    // Fotofeld in der Zweitfarbe (Berge und Sonne als Platzhalter)
    const QRectF photo = R(8, 58, 38, 36);
    p.save();
    p.setClipRect(photo, Qt::IntersectClip);
    p.fillRect(photo, second);
    p.setPen(Qt::NoPen);
    p.setBrush(mixed(second, ground, 0.7));
    p.drawEllipse(QPointF(35 * s, 68 * s), 4.2 * s, 4.2 * s);
    QPainterPath hill1;
    hill1.moveTo(R(8, 94, 0, 0).topLeft());
    hill1.lineTo(R(22, 74, 0, 0).topLeft());
    hill1.lineTo(R(38, 94, 0, 0).topLeft());
    p.setBrush(mixed(second, ink, 0.22));
    p.drawPath(hill1);
    QPainterPath hill2;
    hill2.moveTo(R(24, 94, 0, 0).topLeft());
    hill2.lineTo(R(36, 80, 0, 0).topLeft());
    hill2.lineTo(R(48, 94, 0, 0).topLeft());
    p.setBrush(mixed(second, ink, 0.38));
    p.drawPath(hill2);
    p.restore();

    // Fliesstext in der Textschrift (in der Kachel als Zeilen)
    p.setPen(ink);
    const QRectF body = R(52, 58, 40, 36);
    if (detailed) {
        QTextOption option;
        option.setWrapMode(QTextOption::WordWrap);
        p.setFont(pageFont(fonts.body, 4.3 * s, false));
        p.drawText(body, SimpleSidebar::tr("Farben und Schriften gelten für das ganze Dokument. Ein Klick genügt."), option);
    } else {
        for (int i = 0; i < 6; ++i)
            p.fillRect(R(52, 59 + i * 6, i == 5 ? 22 : 40, 2.4), mixed(ground, ink, 0.55));
    }

    // Schaltfläche in der Akzentfarbe
    const QRectF button = R(8, 101, detailed ? 38 : 34, 11);
    p.setPen(Qt::NoPen);
    p.setBrush(accent);
    p.drawRoundedRect(button, 5.5 * s, 5.5 * s);
    if (detailed) {
        p.setPen(readableOn(accent, {ground, ink, QColor(255, 255, 255), QColor(0, 0, 0)}));
        drawFitted(p, button.adjusted(2 * s, 0, -2 * s, 0), SimpleSidebar::tr("Mehr erfahren"), pageFont(fonts.body, 4.4 * s, true), Qt::AlignHCenter, 5);
    }

    // Fusszeile: Linie und die Namen der beiden Schriften
    p.fillRect(R(8, 119, 84, 0.7), mixed(ground, ink, 0.3));
    if (detailed) {
        p.setPen(mixed(ground, ink, 0.75));
        drawFitted(p, R(8, 122, 84, 9), fonts.heading == fonts.body ? fonts.heading : fonts.heading + QStringLiteral(" · ") + fonts.body,
                   pageFont(fonts.body, 3.6 * s, false), Qt::AlignLeft, 5);
    } else {
        p.fillRect(R(8, 124, 50, 2.2), mixed(ground, ink, 0.45));
    }

    p.setClipping(false);
    p.setOpacity(1.0);
    p.setPen(QPen(QColor(0, 0, 0, detailed ? 70 : 60), 1));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(page, radius, radius);
    return pm;
}

// Grosse Vorschau beim Darüberfahren: eine Beispielseite im Branding. Eigenes Fenster ohne Fokus und ohne Mausfang, damit
// die Bedienung der Kacheln darunter nicht gestört wird (ROKA 19.12.2026)
class BrandingPreview final : public QWidget {
public:
    explicit BrandingPreview(QWidget* parent)
        : QWidget(parent, Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus | Qt::WindowStaysOnTopHint)
    {
        setObjectName(QStringLiteral("simpleBrandingPreview"));
        setAttribute(Qt::WA_ShowWithoutActivating);
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_TranslucentBackground);
        setFocusPolicy(Qt::NoFocus);
    }

    QString brandingId() const { return m_id; }
    QPixmap page() const { return m_page; }

    // Neben dem Seitenstreifen (rechts davon, sonst links der Kachel), im Bildschirm
    void showFor(const Branding& branding, bool available, const QWidget* tile, const QWidget* sidebar)
    {
        m_id = branding.id;
        m_available = available;
        const QScreen* screen = tile->screen() ? tile->screen() : QGuiApplication::primaryScreen();
        const QRect avail = screen->availableGeometry();
        // Seitenbreite 300 px, bei kleinem Bildschirm kleiner
        const int note = available ? 0 : 24;
        int pageW = 300;
        const int fullH = int(pageW * kPageHeight / kPageWidth) + 2 * kMargin + note;
        if (fullH > avail.height() - 20)
            pageW = std::max(180, int((avail.height() - 20 - 2 * kMargin - note) * kPageWidth / kPageHeight));
        const int pageH = int(std::lround(pageW * kPageHeight / kPageWidth));
        m_page = brandingPage(branding, QSize(pageW, pageH), screenRatio(tile), true, true);
        resize(pageW + 2 * kMargin, pageH + 2 * kMargin + note);
        const QRect side = QRect(sidebar->mapToGlobal(QPoint(0, 0)), sidebar->size());
        const QRect hit = QRect(tile->mapToGlobal(QPoint(0, 0)), tile->size());
        int x = side.right() + 6;
        if (x + width() > avail.right())
            x = hit.left() - width() - 6;
        x = std::clamp(x, avail.left(), std::max(avail.left(), avail.right() - width()));
        int y = hit.center().y() - height() / 2;
        y = std::clamp(y, avail.top() + 4, std::max(avail.top() + 4, avail.bottom() - height() - 4));
        move(x, y);
        show();
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QSizeF logical = m_page.deviceIndependentSize();
        const QRectF pageRect(kMargin, kMargin, logical.width(), logical.height());
        // weicher Schatten
        for (int i = 6; i >= 1; --i) {
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0, 0, 0, 9));
            p.drawRoundedRect(pageRect.adjusted(-i, -i + 3, i, i + 3), 7 + i, 7 + i);
        }
        p.drawPixmap(pageRect.topLeft(), m_page);
        if (!m_available) {
            const QRectF noteRect(kMargin, pageRect.bottom() + 4, logical.width(), 20);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0x3b, 0x3b, 0x3b, 235));
            p.drawRoundedRect(noteRect, 5, 5);
            p.setPen(QColor(255, 255, 255));
            QFont f = font();
            f.setPixelSize(11);
            p.setFont(f);
            p.drawText(noteRect, Qt::AlignCenter, SimpleSidebar::tr("Eine Schrift ist nicht installiert"));
        }
    }

private:
    static constexpr int kMargin = 10;
    QString m_id;
    bool m_available = true;
    QPixmap m_page;
};

namespace {

// Schriftwahl für Titel oder Text des Dokuments: Suchfeld und Liste, jede Schrift in ihrem eigenen Schnitt
class FontChoice final : public QFrame {
public:
    FontChoice(const Document& doc, const QString& current, std::function<void(const QString&)> chosen, QWidget* parent)
        : QFrame(parent, Qt::Popup)
    {
        setObjectName(QStringLiteral("simpleFontChoice"));
        setAttribute(Qt::WA_DeleteOnClose);
        setFrameShape(QFrame::StyledPanel);
        theme::bind(this, [this] {
            setStyleSheet(theme::css(QStringLiteral("QFrame#simpleFontChoice { background: @menu; border: 1px solid @menuBorder; border-radius: 6px; }")));
        });
        auto* box = new QVBoxLayout(this);
        box->setContentsMargins(8, 8, 8, 8);
        box->setSpacing(6);
        m_search = new QLineEdit(this);
        m_search->setObjectName(QStringLiteral("simpleFontChoiceSearch"));
        m_search->setPlaceholderText(SimpleSidebar::tr("Schrift suchen"));
        m_search->setClearButtonEnabled(true);
        box->addWidget(m_search);
        m_list = new QListWidget(this);
        m_list->setObjectName(QStringLiteral("simpleFontChoiceList"));
        m_list->setUniformItemSizes(true);
        m_list->setMinimumSize(250, 260);
        QStringList families = FontBox::recentFamilies();
        for (const QString& f : FontBox::families(doc))
            if (!families.contains(f))
                families << f;
        if (!current.isEmpty() && !families.contains(current))
            families.prepend(current);
        for (const QString& family : std::as_const(families)) {
            auto* item = new QListWidgetItem(family, m_list);
            QFont f(TextObject::resolvedFamily(family));
            f.setPixelSize(15);
            item->setFont(f);
            item->setData(Qt::UserRole, family);
            if (family == current)
                m_list->setCurrentItem(item);
        }
        box->addWidget(m_list);
        connect(m_search, &QLineEdit::textChanged, this, [this](const QString& text) {
            for (int i = 0; i < m_list->count(); ++i)
                m_list->item(i)->setHidden(!text.isEmpty() && !m_list->item(i)->text().contains(text, Qt::CaseInsensitive));
        });
        connect(m_list, &QListWidget::itemClicked, this, [this, chosen](QListWidgetItem* item) {
            const QString family = item->data(Qt::UserRole).toString();
            close();
            chosen(family);
        });
        connect(m_list, &QListWidget::itemActivated, this, [this, chosen](QListWidgetItem* item) {
            const QString family = item->data(Qt::UserRole).toString();
            close();
            chosen(family);
        });
    }
    void popupAt(QWidget* anchor)
    {
        adjustSize();
        QPoint pos = anchor->mapToGlobal(QPoint(0, anchor->height() + 2));
        if (const QScreen* screen = anchor->screen()) {
            const QRect avail = screen->availableGeometry();
            if (pos.y() + height() > avail.bottom())
                pos.setY(std::max(avail.top(), anchor->mapToGlobal(QPoint(0, 0)).y() - height() - 2));
            pos.setX(std::clamp(pos.x(), avail.left(), std::max(avail.left(), avail.right() - width())));
        }
        move(pos);
        show();
        m_search->setFocus();
        if (m_list->currentItem())
            m_list->scrollToItem(m_list->currentItem(), QAbstractItemView::PositionAtCenter);
    }

private:
    QLineEdit* m_search = nullptr;
    QListWidget* m_list = nullptr;
};

// Mustervorschau in der Karte «Aktueller Stil»: Grund, Titel in der Hauptfarbe und Titelschrift, Text in der Textfarbe und
// Textschrift, ein Strich in der Zweit- und ein Punkt in der Akzentfarbe. Ruhig, ohne Bild
class StyleSample : public QWidget {
public:
    StyleSample(const CurrentStyle& style, QWidget* parent)
        : QWidget(parent)
        , m_style(style)
    {
        setFixedHeight(66);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setAccessibleName(SimpleSidebar::tr("Vorschau"));
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        const auto& c = m_style.palette.colors;
        p.setPen(QPen(theme::color(theme::Ui::FieldBorder), 1));
        p.setBrush(c[std::size_t(Role::Background)].toQColor());
        p.drawRoundedRect(r, 6, 6);
        const QRectF inner = r.adjusted(12, 8, -12, -8);
        p.setPen(c[std::size_t(Role::Main)].toQColor());
        QFont tf = pageFont(m_style.fonts.heading, 20, m_style.fonts.headingBold.value_or(true));
        const QFontMetricsF tm(tf);
        const QRectF titleRect(inner.left(), inner.top(), inner.width(), tm.height());
        drawFitted(p, titleRect, SimpleSidebar::tr("Willkommen"), tf, Qt::AlignLeft, 11);
        // Strich (Zweitfarbe) und Punkt (Akzent) unter dem Titel
        const double y = titleRect.bottom() + 3;
        p.setPen(Qt::NoPen);
        p.setBrush(c[std::size_t(Role::Second)].toQColor());
        p.drawRoundedRect(QRectF(inner.left(), y, 34, 3), 1.5, 1.5);
        p.setBrush(c[std::size_t(Role::Accent)].toQColor());
        p.drawEllipse(QPointF(inner.left() + 44, y + 1.5), 3.0, 3.0);
        p.setPen(c[std::size_t(Role::Text)].toQColor());
        const QFont bf = pageFont(m_style.fonts.body, 12, false);
        drawFitted(p, QRectF(inner.left(), y + 6, inner.width(), QFontMetricsF(bf).height()), SimpleSidebar::tr("Ein kurzer Beispieltext."), bf, Qt::AlignLeft, 8);
    }

private:
    CurrentStyle m_style;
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
    m_previewTimer = new QTimer(this);
    m_previewTimer->setSingleShot(true);
    m_previewTimer->setInterval(kPreviewDelayMs);
    connect(m_previewTimer, &QTimer::timeout, this, [this] {
        if (!m_previewTile || !m_previewTile->isVisible() || !isVisible())
            return;
        const QString id = m_previewTile->property("branding").toString();
        std::optional<Branding> ci;
        const Branding* b = findBranding(id);
        if (!b && id == QLatin1String("ci")) {
            ci = ciBranding(m_bar.editor());
            b = ci ? &*ci : nullptr;
        }
        if (!b)
            return;
        if (!m_preview)
            m_preview = new BrandingPreview(this);
        m_preview->showFor(*b, m_previewTile->property("available").toBool(), m_previewTile, &m_bar);
    });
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

void StylesPane::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    hidePreview();
}

void StylesPane::refresh()
{
    if (isVisible())
        rebuild();
    else
        m_dirty = true;
}

void StylesPane::showCategory(const QString& category)
{
    m_category = category;
    m_key.clear();
    rebuild();
}

void StylesPane::setPreviewDelay(int ms)
{
    m_previewTimer->setInterval(ms);
}

QWidget* StylesPane::previewWindow() const
{
    return m_preview && m_preview->isVisible() ? m_preview : nullptr;
}

QString StylesPane::previewBranding() const
{
    return m_preview && m_preview->isVisible() ? m_preview->brandingId() : QString();
}

void StylesPane::hidePreview()
{
    m_previewTimer->stop();
    m_previewTile.clear();
    if (m_preview)
        m_preview->hide();
}

void StylesPane::schedulePreview(QToolButton* tile)
{
    m_previewTile = tile;
    if (m_preview && m_preview->isVisible() && m_preview->brandingId() == tile->property("branding").toString())
        return;
    m_previewTimer->start();
}

// Hover über einer Kachel: nach kurzer Verzögerung die grosse Vorschau; Verlassen, Klick oder Verschwinden schliesst sie
bool StylesPane::eventFilter(QObject* watched, QEvent* event)
{
    if (auto* tile = qobject_cast<QToolButton*>(watched); tile && tile->property("branding").isValid()) {
        switch (event->type()) {
        case QEvent::Enter:
            schedulePreview(tile);
            break;
        case QEvent::Leave:
        case QEvent::MouseButtonPress:
        case QEvent::Hide:
        case QEvent::Wheel:
            if (m_previewTile == tile || event->type() == QEvent::MouseButtonPress)
                hidePreview();
            break;
        default:
            break;
        }
    }
    return QWidget::eventFilter(watched, event);
}

QToolButton* StylesPane::brandingButton(const QString& id) const
{
    return findChild<QToolButton*>(QStringLiteral("simpleStyleBranding-") + id);
}

QToolButton* StylesPane::paletteButton(const QString& id) const
{
    return findChild<QToolButton*>(QStringLiteral("simpleStylePalette-") + id);
}

QToolButton* StylesPane::fontButton(bool heading) const
{
    return findChild<QToolButton*>(heading ? QStringLiteral("simpleStyleFont-heading") : QStringLiteral("simpleStyleFont-body"));
}

void StylesPane::report(const QString& text) const
{
    if (m_bar.hooks().message)
        m_bar.hooks().message(text);
}

void StylesPane::applyBrandingTile(const Branding& branding)
{
    const int n = applyBranding(m_bar.editor(), branding);
    report(n > 0 ? SimpleSidebar::tr("Branding «%1»: %n Objekt(e) geändert.", nullptr, n).arg(branding.name)
                 : SimpleSidebar::tr("Branding «%1» gewählt: neue Elemente kommen in diesen Farben und Schriften.").arg(branding.name));
    m_key.clear();
    rebuild();
}

void StylesPane::rebuild()
{
    Editor& ed = m_bar.editor();
    const CurrentStyle style = currentStyle(ed);
    const std::optional<FontPair> docFonts = style.fonts;
    const QList<Color> photos = photoColors(ed, 6);
    const std::optional<Branding> ci = ciBranding(ed);
    const bool hasCi = ed.hasCi();
    const bool foreignColors = foreignColorsAllowed(ed);
    const bool foreignFonts = foreignFontsAllowed(ed);
    QList<Color> usedColors; // Im Dokument verwendet (ohne CI; mit CI stehen die Hausfarben oben)
    if (!hasCi)
        for (const QList<Color>& list : {ed.document().paletteColors(), DocumentPalette::documentColors(ed.document())})
            for (const Color& c : list)
                if (!usedColors.contains(c))
                    usedColors << c;
    // Nur neu aufbauen, wenn sich etwas Sichtbares geändert hat
    QByteArray key;
    for (const Color& c : style.palette.colors)
        key += c.toHex().toLatin1();
    for (const Color& c : photos)
        key += c.toHex().toLatin1();
    for (const Color& c : std::as_const(usedColors))
        key += c.toHex().toLatin1();
    key += '|' + style.brandingId.toUtf8() + '|' + style.name.toUtf8() + QByteArray::number(int(style.modified)) + QByteArray::number(int(hasCi));
    key += '|' + style.fonts.heading.toUtf8() + '/' + style.fonts.body.toUtf8();
    key += '|' + (ci ? ci->name.toUtf8() + ci->fonts.heading.toUtf8() + ci->fonts.body.toUtf8() : QByteArray());
    key += QByteArray::number(int(foreignColors)) + QByteArray::number(int(foreignFonts)) + '|' + m_category.toUtf8();
    if (key == m_key && m_box->count() > 0)
        return;
    m_key = key;
    hidePreview(); // die Kacheln werden neu gebaut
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

    // Karte «Aktueller Stil» (ROKA 20.12.2026): Name des Brandings, die fünf Rollen immer gefüllt, Titel- und Textschrift in
    // ihrer eigenen Schrift, eine ruhige Mustervorschau; alles klickbar
    m_box->addWidget(sectionLabel(SimpleSidebar::tr("Aktueller Stil"), this));
    m_box->addWidget(hintLabel(SimpleSidebar::tr("Farben und Schriften für das ganze Dokument: ein Klick, alle Seiten, ein Rückgängig-Schritt."), this));
    auto* card = new QFrame(this);
    card->setObjectName(QStringLiteral("simpleStyleCard"));
    theme::bind(card, [card] { card->setStyleSheet(theme::css(QStringLiteral("QFrame#simpleStyleCard { border: 1px solid @fieldBorder; border-radius: 10px; background: transparent; }"))); });
    auto* cardBox = new QVBoxLayout(card);
    cardBox->setContentsMargins(10, 8, 10, 10);
    cardBox->setSpacing(6);
    auto* nameRow = new QLabel(card);
    nameRow->setObjectName(QStringLiteral("simpleStyleName"));
    nameRow->setTextFormat(Qt::RichText);
    nameRow->setWordWrap(true);
    nameRow->setProperty("branding", style.own ? QString() : style.brandingId);
    nameRow->setProperty("modified", style.modified);
    theme::bind(nameRow, [nameRow, name = style.name, modified = style.modified] {
        const QString faint = theme::color(theme::Ui::FaintText).name();
        nameRow->setText(QStringLiteral("<b>%1</b>%2").arg(name.toHtmlEscaped(),
                                                           modified ? QStringLiteral(" <span style=\"color:%1\">%2</span>").arg(faint, SimpleSidebar::tr("(angepasst)").toHtmlEscaped()) : QString()));
    });
    cardBox->addWidget(nameRow);

    // Farbrollen: gross, Name darunter, der Farbwert steht im Tooltip
    auto* roles = new QWidget(card);
    auto* roleRow = new QHBoxLayout(roles);
    roleRow->setContentsMargins(0, 0, 0, 0);
    roleRow->setSpacing(2);
    for (int i = 0; i < RoleCount; ++i) {
        const Role role = Role(i);
        const Color c = style.palette.colors[std::size_t(i)];
        auto* b = new QToolButton(roles);
        b->setObjectName(QStringLiteral("simpleStyleRole-%1").arg(i));
        b->setIcon(swatchIcon(roleSwatch(c, 36, dpr)));
        b->setIconSize(QSize(36, 36));
        b->setText(roleShort(role));
        QFont rf = b->font();
        rf.setPixelSize(11);
        b->setFont(rf);
        b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        b->setAutoRaise(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumWidth(42);
        b->setProperty("color", c.toHex());
        b->setAccessibleName(roleName(role));
        b->setEnabled(foreignColors);
        b->setToolTip(!foreignColors ? SimpleSidebar::tr("%1 %2 (das CI erlaubt nur seine Hausfarben)").arg(roleName(role), c.toHex().toUpper())
                                     : SimpleSidebar::tr("%1 %2: klicken wählt eine andere Farbe, im ganzen Dokument; hellere und dunklere Töne gehen mit").arg(roleName(role), c.toHex().toUpper()));
        connect(b, &QToolButton::clicked, this, [this, i, b] { chooseRole(i, b); });
        roleRow->addWidget(b, 1);
        m_roleButtons << b;
    }
    cardBox->addWidget(roles);

    // Schriften des Dokuments: Titel und Text, ein Klick wählt eine andere Schrift (auch ohne Text im Dokument)
    auto* fontRow = new QWidget(card);
    auto* fontGrid = new QGridLayout(fontRow);
    fontGrid->setContentsMargins(0, 0, 0, 0);
    fontGrid->setHorizontalSpacing(6);
    fontGrid->setVerticalSpacing(2);
    for (int col = 0; col < 2; ++col) {
        const bool heading = col == 0;
        const QString family = heading ? style.fonts.heading : style.fonts.body;
        auto* caption = new QLabel(heading ? SimpleSidebar::tr("Titel") : SimpleSidebar::tr("Text"), fontRow);
        theme::bind(caption, [caption] { caption->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
        fontGrid->addWidget(caption, 0, col);
        auto* b = new QToolButton(fontRow);
        b->setObjectName(heading ? QStringLiteral("simpleStyleFont-heading") : QStringLiteral("simpleStyleFont-body"));
        b->setCursor(Qt::PointingHandCursor);
        b->setToolButtonStyle(Qt::ToolButtonTextOnly);
        b->setProperty("family", family);
        const QFont f = pageFont(family, 14, false);
        b->setFont(f);
        b->setText(QFontMetrics(f).elidedText(family, Qt::ElideRight, 100));
        b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        b->setMinimumHeight(32);
        b->setAccessibleName(heading ? SimpleSidebar::tr("Titelschrift") : SimpleSidebar::tr("Textschrift"));
        b->setEnabled(foreignFonts);
        b->setToolTip(!foreignFonts ? SimpleSidebar::tr("Das CI erlaubt nur seine Schriften")
                                    : (heading ? SimpleSidebar::tr("Titelschrift %1: klicken wählt eine andere, für alle Titel").arg(family)
                                               : SimpleSidebar::tr("Textschrift %1: klicken wählt eine andere, für allen Fliesstext").arg(family)));
        b->setStyleSheet(theme::css(QStringLiteral("QToolButton { border: 1px solid @fieldBorder; border-radius: 6px; padding: 4px 8px; background: @field; text-align: left; }"
                                                   "QToolButton:hover { border-color: @accent; }"
                                                   "QToolButton:disabled { color: @faintText; }")));
        connect(b, &QToolButton::clicked, this, [this, heading, b] { chooseFont(heading, b); });
        fontGrid->addWidget(b, 1, col);
    }
    cardBox->addWidget(fontRow);

    // Mustervorschau: Titel und Text in den Rollenfarben und Schriften
    auto* sample = new StyleSample(style, card);
    sample->setObjectName(QStringLiteral("simpleStyleSample"));
    cardBox->addWidget(sample);

    // Farbe überall ändern
    auto* replace = new QPushButton(icon(QStringLiteral("fx-adjust-replacecolors")), SimpleSidebar::tr("Farbe überall ändern …"), card);
    replace->setObjectName(QStringLiteral("simpleStyleReplace"));
    replace->setToolTip(SimpleSidebar::tr("Eine Farbe des Dokuments wählen und auf allen Seiten durch eine neue ersetzen: Flächen, Konturen, "
                                          "Verläufe und Text"));
    replace->setCursor(Qt::PointingHandCursor);
    replace->setEnabled(foreignColors);
    connect(replace, &QPushButton::clicked, this, [this, replace] { startReplace(replace); });
    cardBox->addWidget(replace, 0, Qt::AlignLeft);
    m_box->addWidget(card);

    // Im Dokument verwendet (ohne CI): kompakt unter der Karte; ein Klick ersetzt die Farbe überall
    if (!hasCi) {
        m_box->addWidget(subHeading(SimpleSidebar::tr("Im Dokument verwendet"), this));
        auto* colors = new QWidget(this);
        auto* flow = new FlowLayout(colors, 4);
        for (const Color& c : std::as_const(usedColors)) {
            auto* b = new QToolButton(colors);
            b->setObjectName(QStringLiteral("simpleDocumentColor"));
            b->setProperty("color", c.toHex());
            b->setFixedSize(24, 24);
            b->setCursor(Qt::PointingHandCursor);
            b->setAccessibleName(c.toHex());
            b->setToolTip(SimpleSidebar::tr("%1: klicken wählt eine neue Farbe, die diese im ganzen Dokument ersetzt").arg(c.toHex().toUpper()));
            b->setStyleSheet(QStringLiteral("QToolButton { background: %1; border: 1px solid rgba(0,0,0,0.25); border-radius: 6px; }"
                                            "QToolButton:hover { border: 2px solid palette(highlight); }")
                                 .arg(c.toQColor().name()));
            connect(b, &QToolButton::clicked, this, [this, c, b] { replaceDocumentColor(c, b); });
            flow->addWidget(b);
        }
        if (flow->count() == 0)
            flow->addWidget(hintLabel(SimpleSidebar::tr("Noch keine Farben im Dokument."), colors));
        m_box->addWidget(colors);
    }

    // Brandings
    m_box->addWidget(subHeading(SimpleSidebar::tr("Brandings"), this));
    m_box->addWidget(hintLabel(SimpleSidebar::tr("Ein Branding ist ein Satz aus Farben und Schriften. Darüberfahren zeigt eine Beispielseite."), this));
    // Hausfarben und Schriften des CI zuerst; verbietet das CI fremde Farben oder Schriften, bekommen die Brandings nur den erlaubten Teil
    QList<Branding> storage;
    QList<const Branding*> ciTiles;
    if (ci) {
        storage << *ci;
        ciTiles << &storage.first();
    }
    const bool brandingsShown = foreignColors || foreignFonts;
    if (!foreignColors && !foreignFonts)
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Das CI «%1» erlaubt nur seine Hausfarben und Schriften.").arg(ed.ciLink().name), this));
    else if (!foreignColors)
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Das CI «%1» erlaubt nur seine Hausfarben: Brandings ändern nur die Schriften.").arg(ed.ciLink().name), this));
    else if (!foreignFonts)
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Das CI «%1» erlaubt nur seine Schriften: Brandings ändern nur die Farben.").arg(ed.ciLink().name), this));

    // Welche Kacheln stehen da? (für den Hinweis auf fehlende Schriften)
    QList<const Branding*> visible;
    visible << ciTiles;
    if (brandingsShown) {
        if (m_category.isEmpty()) {
            for (const BrandingCategory& cat : brandingCategories())
                visible << brandingsIn(cat.id).mid(0, kTileOverview);
        } else {
            visible << brandingsIn(m_category);
        }
    }
    // Graue Kacheln: eine Schrift des Brandings fehlt auf diesem Computer (ROKA 18.12.2026: ohne Hinweis unverständlich); das
    // Setup installiert die mitgelieferten Schriften, Extras › Schriften installieren führt dorthin
    QHash<QString, bool> usable;
    for (const Branding* b : std::as_const(visible))
        usable.insert(b->id, foreignFonts || b->ci ? brandingAvailable(*b) : true);
    int missing = 0;
    for (auto it = usable.cbegin(); it != usable.cend(); ++it)
        missing += it.value() ? 0 : 1;
    if (missing > 0) {
        auto* note = hintLabel(missing == usable.size()
                                   ? SimpleSidebar::tr("Die Schriften der Brandings sind auf diesem Computer nicht installiert. "
                                                       "TANGENTA bringt sie mit, das Setup installiert sie.")
                                   : SimpleSidebar::tr("Grau: Eine Schrift des Brandings ist auf diesem Computer nicht installiert. "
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

    // Eine Kachel: Seite im Branding, darunter der Name
    auto makeTile = [&](const Branding& branding, QWidget* parent) {
        const bool available = usable.value(branding.id, true);
        QToolButton* b = tileButton(parent);
        b->setObjectName(QStringLiteral("simpleStyleBranding-") + branding.id);
        b->setProperty("branding", branding.id);
        b->setProperty("available", available);
        b->setIcon(QIcon(brandingPage(branding, kTileIcon, dpr, false, available)));
        b->setIconSize(kTileIcon);
        b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        b->setFixedWidth(kTileIcon.width() + 10);
        QFont tf = b->font();
        tf.setPixelSize(11);
        b->setFont(tf);
        b->setText(QFontMetrics(tf).elidedText(branding.name, Qt::ElideRight, kTileIcon.width() + 4));
        b->setAccessibleName(branding.name);
        b->setChecked(!style.own && !style.modified && style.brandingId == branding.id);
        QStringList lacking;
        for (const QString& family : {branding.fonts.heading, branding.fonts.body})
            if (!fontAvailable(family) && !lacking.contains(family))
                lacking << family;
        b->setToolTip(lacking.isEmpty() || !available
                          ? SimpleSidebar::tr("Branding «%1»: Titel in %2, Text in %3; aufs ganze Dokument").arg(branding.name, branding.fonts.heading, branding.fonts.body)
                          : SimpleSidebar::tr("Branding «%1»: es fehlt %2 (Extras › Schriften installieren)").arg(branding.name, lacking.join(QStringLiteral(", "))));
        if (!available)
            b->setToolTip(SimpleSidebar::tr("Branding «%1»: es fehlt eine Schrift (Extras › Schriften installieren)").arg(branding.name));
        b->installEventFilter(this);
        connect(b, &QToolButton::clicked, this, [this, id = branding.id, available, name = branding.name] {
            if (!available) {
                report(SimpleSidebar::tr("Branding «%1»: eine Schrift ist nicht installiert (Extras › Schriften installieren).").arg(name));
                return;
            }
            if (id == QLatin1String("ci")) {
                if (const std::optional<Branding> c = ciBranding(m_bar.editor()))
                    applyBrandingTile(*c);
            } else if (const Branding* br = findBranding(id)) {
                applyBrandingTile(*br);
            }
        });
        return b;
    };
    auto tileRow = [&](const QList<const Branding*>& list) {
        auto* holder = new QWidget(this);
        auto* flow = new FlowLayout(holder, 4);
        for (const Branding* br : list)
            flow->addWidget(makeTile(*br, holder));
        return holder;
    };

    if (!ciTiles.isEmpty()) {
        m_box->addWidget(subHeading(SimpleSidebar::tr("Aus dem CI-Paket"), this));
        m_box->addWidget(tileRow(ciTiles));
    }
    if (brandingsShown && m_category.isEmpty()) {
        // Übersicht: je Kategorie eine Zeile mit «Alle anzeigen ›» wie im Register «Elemente»
        for (const BrandingCategory& cat : brandingCategories()) {
            const QList<const Branding*> all = brandingsIn(cat.id);
            if (all.isEmpty())
                continue;
            auto* head = new QWidget(this);
            auto* headRow = new QHBoxLayout(head);
            headRow->setContentsMargins(0, 6, 0, 0);
            auto* label = new QLabel(cat.name, head);
            label->setObjectName(QStringLiteral("simpleBrandingCategory-") + cat.id);
            QFont lf = label->font();
            lf.setBold(true);
            label->setFont(lf);
            headRow->addWidget(label, 1);
            auto* more = new QToolButton(head);
            more->setObjectName(QStringLiteral("simpleBrandingShowAll"));
            more->setProperty("category", cat.id);
            more->setText(SimpleSidebar::tr("Alle anzeigen ›"));
            more->setToolTip(SimpleSidebar::tr("Alle %1 Brandings «%2» zeigen").arg(all.size()).arg(cat.name));
            more->setCursor(Qt::PointingHandCursor);
            more->setAutoRaise(true);
            more->setStyleSheet(theme::css(QStringLiteral("QToolButton { border: none; background: transparent; color: @accent; padding: 2px 2px; font-size: 11px; }"
                                                          "QToolButton:hover { text-decoration: underline; }")));
            connect(more, &QToolButton::clicked, this, [this, id = cat.id] { showCategory(id); });
            headRow->addWidget(more, 0, Qt::AlignBottom);
            m_box->addWidget(head);
            m_box->addWidget(tileRow(all.mid(0, kTileOverview)));
        }
    } else if (brandingsShown) {
        // «Alle anzeigen»: eine Kategorie ganz
        QString title;
        for (const BrandingCategory& cat : brandingCategories())
            if (cat.id == m_category)
                title = cat.name;
        auto* head = new QWidget(this);
        auto* headRow = new QHBoxLayout(head);
        headRow->setContentsMargins(0, 4, 0, 0);
        auto* back = new QToolButton(head);
        back->setObjectName(QStringLiteral("simpleBrandingBack"));
        back->setText(SimpleSidebar::tr("‹ Alle Brandings"));
        back->setToolTip(SimpleSidebar::tr("Zurück zur Übersicht der Brandings"));
        back->setCursor(Qt::PointingHandCursor);
        back->setAutoRaise(true);
        back->setStyleSheet(theme::css(QStringLiteral("QToolButton { border: none; background: transparent; color: @accent; padding: 3px 2px; font-weight: bold; }")));
        connect(back, &QToolButton::clicked, this, [this] { showCategory(QString()); });
        headRow->addWidget(back);
        headRow->addStretch(1);
        auto* label = new QLabel(title, head);
        QFont lf = label->font();
        lf.setBold(true);
        label->setFont(lf);
        headRow->addWidget(label);
        m_box->addWidget(head);
        m_box->addWidget(tileRow(brandingsIn(m_category)));
    }

    // Farben aus Fotos
    const QSize stripSize(74, 36);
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

    // Ohne CI: schlichte Zeile ganz unten (mit CI steht die CI-Karte im Register oben)
    if (!hasCi) {
        m_box->addWidget(hintLabel(SimpleSidebar::tr("Dieses Dokument ist mit keinem CI-Paket verknüpft. Ein CI-Paket bringt Hausfarben, Schriften, "
                                                     "Logos und Absatzstile mit."),
                                   this));
        auto* link = new QPushButton(icon(QStringLiteral("color-palettes")), SimpleSidebar::tr("CI-Paket verknüpfen …"), this);
        link->setObjectName(QStringLiteral("simpleLinkCi"));
        link->setToolTip(SimpleSidebar::tr("Farben, Schriften und Logos der Firma oder des Vereins"));
        link->setCursor(Qt::PointingHandCursor);
        connect(link, &QPushButton::clicked, &m_bar, [this] {
            if (m_bar.hooks().linkCi)
                m_bar.hooks().linkCi();
        });
        m_box->addWidget(link, 0, Qt::AlignLeft);
    }
}

// Klick auf eine Farbe unter «Im Dokument verwendet»: die gewählte Farbe ersetzt diese überall (wie «Farbe überall ändern»,
// ein Rückgängig-Schritt); eine Farbe, die nur in der Dokumentpalette steht, ändert nur dort
void StylesPane::replaceDocumentColor(const Color& from, QWidget* anchor)
{
    auto* popup = new SimpleColorPopup(m_bar.editor(), SimpleSidebar::tr("Neue Farbe für %1").arg(from.toHex().toUpper()), false, anchor);
    connect(popup, &SimpleColorPopup::colorChosen, this, [this, from](std::optional<Color> c, const QString&) {
        if (!c)
            return;
        Editor& ed = m_bar.editor();
        const Color source(from.r, from.g, from.b);
        int n = 0;
        if (colorUsage(ed, source).objects == 0)
            replaceColor(ed, source, *c);
        else if (!replaceColorAsking(ed, source, *c, window(), &n))
            return;
        report(SimpleSidebar::tr("Farbe %1 überall ersetzt: %n Objekt(e).", nullptr, n).arg(from.toHex().toUpper()));
    });
    popup->popup(anchor);
}

void StylesPane::chooseRole(int index, QToolButton* anchor)
{
    const Role role = Role(index);
    auto* popup = new SimpleColorPopup(m_bar.editor(), roleName(role), false, anchor);
    connect(popup, &SimpleColorPopup::colorChosen, this, [this, role](std::optional<Color> c, const QString&) {
        if (!c)
            return;
        const int n = applyRole(m_bar.editor(), role, *c);
        report(n > 0 ? SimpleSidebar::tr("%1: %n Objekt(e) umgefärbt.", nullptr, n).arg(roleName(role))
                     : SimpleSidebar::tr("%1 gewählt: neue Elemente kommen in dieser Farbe.").arg(roleName(role)));
        m_key.clear();
        rebuild();
    });
    popup->popup(anchor);
}

// Titel- oder Textschrift des Dokuments ändern: wie ein Schriftpaar, dessen andere Hälfte bleibt
void StylesPane::chooseFont(bool heading, QToolButton* anchor)
{
    const FontPair now = currentStyle(m_bar.editor()).fonts;
    const QString current = heading ? now.heading : now.body;
    auto* choice = new FontChoice(m_bar.editor().document(), current, [this, heading](const QString& family) {
        FontPair pair = currentStyle(m_bar.editor()).fonts;
        pair.id = QStringLiteral("custom");
        pair.name = family;
        (heading ? pair.heading : pair.body) = family;
        const int n = applyFontPair(m_bar.editor(), pair);
        FontBox::noteUsed(family);
        report(n > 0 ? (heading ? SimpleSidebar::tr("Titelschrift %1: %n Text(e) geändert.", nullptr, n) : SimpleSidebar::tr("Textschrift %1: %n Text(e) geändert.", nullptr, n)).arg(family)
                     : SimpleSidebar::tr("Schrift %1 gewählt.").arg(family));
        m_key.clear();
        rebuild();
    }, anchor);
    choice->popupAt(anchor);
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
