#include "StartPanel.h"
#include "StartupTrace.h"

#include "Language.h"

#include "BusyStripe.h"
#include "DocumentIO.h"
#include "Icons.h"
#include "PageFormats.h"
#include "Season.h"
#include "SimpleUsage.h"
#include "TemplatePages.h"
#include "TemplatesEmptyState.h"
#include "Theme.h"

#include <QAbstractButton>
#include <QApplication>
#include <QButtonGroup>
#include <QDateTime>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileIconProvider>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QLocale>
#include <QMimeData>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QScrollArea>
#include <QScrollBar>
#include <QShowEvent>
#include <QSet>
#include <QSettings>
#include <QStackedWidget>
#include <QThreadPool>
#include <QTimer>
#include <QEnterEvent>
#include <QMouseEvent>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

// Farben der Startseite: folgen dem Farbschema (theme)
QColor textColor()
{
    return theme::color(theme::Ui::Text);
}
QColor mutedColor()
{
    return theme::color(theme::Ui::MutedText);
}
QColor faintColor()
{
    return theme::color(theme::Ui::FaintText);
}
QColor blueColor()
{
    return theme::color(theme::Ui::Blue);
}
// Schwacher Hinweis («Noch keine Dateien geöffnet», «hierher ziehen»), in beiden Schemen mindestens 4.5:1
QString hintHex()
{
    return theme::pick(QColor(0x62, 0x66, 0x6e), QColor(0x9b, 0xa0, 0xa8)).name();
}

QList<QString> localFiles(const QMimeData* mime)
{
    QList<QString> files;
    if (mime && mime->hasUrls())
        for (const QUrl& url : mime->urls())
            if (url.isLocalFile() && QFileInfo(url.toLocalFile()).isFile())
                files << url.toLocalFile();
    return files;
}

QFont scaled(const QFont& base, double factor, QFont::Weight weight = QFont::Normal)
{
    QFont f = base;
    f.setPointSizeF(base.pointSizeF() * factor);
    f.setWeight(weight);
    return f;
}

// Hintergrund unter der Maus bzw. mit dem Tastaturfokus (Zeilen, Formate, Vorlagen)
void paintHover(QPainter& p, const QAbstractButton* b, double radius)
{
    const QRectF box = QRectF(b->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    if (b->isEnabled() && (b->isDown() || b->underMouse() || b->hasFocus())) {
        QPainterPath shape;
        shape.addRoundedRect(box, radius, radius);
        p.fillPath(shape, theme::color(b->isDown() ? theme::Ui::PanelPressed : theme::Ui::PanelHover));
    }
    if (b->hasFocus()) {
        p.setPen(QPen(theme::color(theme::Ui::Accent), 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(box.adjusted(0.75, 0.75, -0.75, -0.75), radius, radius);
    }
}

// Zeile der Startseite: Symbol, Titel, darunter optional ein Hinweis, rechts Kürzel oder Datum; hell hinterlegt unter
// der Maus und mit der Tastatur erreichbar
class StartRow : public QAbstractButton {
public:
    StartRow(const QIcon& icon, const QString& title, const QString& subtitle, const QString& trailing, int iconSize, QWidget* parent)
        : QAbstractButton(parent), m_title(title), m_subtitle(subtitle), m_trailing(trailing), m_iconSize(iconSize)
    {
        setIcon(icon);
        setText(title);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::TabFocus);
        setAttribute(Qt::WA_Hover);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    QSize sizeHint() const override { return {260, m_subtitle.isEmpty() ? 38 : 54}; }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        if (isEnabled() && (isDown() || underMouse() || hasFocus())) {
            QPainterPath shape;
            shape.addRoundedRect(box, 5, 5);
            p.fillPath(shape, theme::color(isDown() ? theme::Ui::PanelPressed : theme::Ui::PanelHover));
        }
        const int pad = 10;
        const QRect iconRect(pad, (height() - m_iconSize) / 2, m_iconSize, m_iconSize);
        icon().paint(&p, iconRect, Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        int right = width() - pad;
        if (!m_trailing.isEmpty()) {
            p.setFont(scaled(font(), 0.92));
            p.setPen(mutedColor());
            const int w = p.fontMetrics().horizontalAdvance(m_trailing);
            p.drawText(QRect(right - w, 0, w, height()), Qt::AlignVCenter | Qt::AlignRight, m_trailing);
            right -= w + 16;
        }
        const int left = iconRect.right() + 12;
        const int textWidth = std::max(10, right - left);
        const QFont titleFont = scaled(font(), 1.0, m_subtitle.isEmpty() ? QFont::Normal : QFont::DemiBold);
        p.setFont(titleFont);
        p.setPen(isEnabled() ? textColor() : faintColor());
        const QFontMetrics tm(titleFont);
        if (m_subtitle.isEmpty()) {
            p.drawText(QRect(left, 0, textWidth, height()), Qt::AlignVCenter | Qt::AlignLeft,
                       tm.elidedText(m_title, Qt::ElideRight, textWidth));
            return;
        }
        const QFont subFont = scaled(font(), 0.92);
        const QFontMetrics sm(subFont);
        const int block = tm.height() + 2 + sm.height();
        const int top = (height() - block) / 2;
        p.drawText(QRect(left, top, textWidth, tm.height()), Qt::AlignVCenter | Qt::AlignLeft,
                   tm.elidedText(m_title, Qt::ElideRight, textWidth));
        p.setFont(subFont);
        p.setPen(isEnabled() ? mutedColor() : faintColor());
        p.drawText(QRect(left, top + tm.height() + 2, textWidth, sm.height()), Qt::AlignVCenter | Qt::AlignLeft,
                   sm.elidedText(m_subtitle, Qt::ElideMiddle, textWidth));
    }

private:
    QString m_title;
    QString m_subtitle;
    QString m_trailing;
    int m_iconSize = 20;
};

// Abschnittsüberschrift: klein, gesperrt, in Grossbuchstaben
QLabel* sectionLabel(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text.toUpper(), parent);
    QFont f = scaled(parent->font(), 0.85, QFont::DemiBold);
    f.setLetterSpacing(QFont::AbsoluteSpacing, 1.2);
    label->setFont(f);
    theme::bind(label, [label] { label->setStyleSheet(QStringLiteral("color: %1; padding-left: 10px;").arg(mutedColor().name())); });
    return label;
}

// Beim Ziehen von Dateien: gestrichelter Rahmen über der ganzen Fläche
class DropOverlay : public QWidget {
public:
    explicit DropOverlay(QWidget* parent) : QWidget(parent)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        hide();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(14, 14, -14, -14);
        QPainterPath shape;
        shape.addRoundedRect(box, 10, 10);
        QColor veil = blueColor();
        veil.setAlpha(theme::isDark() ? 40 : 22);
        p.fillPath(shape, veil);
        p.setPen(QPen(blueColor(), 2.0, Qt::DashLine));
        p.drawPath(shape);
        p.setPen(blueColor());
        p.setFont(scaled(font(), 1.3, QFont::DemiBold));
        p.drawText(box, Qt::AlignCenter, QCoreApplication::translate("vek::StartPanel", "Zum Öffnen loslassen"));
    }
};

QString shortcutText(QKeySequence::StandardKey key)
{
    return QKeySequence(key).toString(QKeySequence::NativeText);
}

// --- Suche (Perspektiven B3)

// Fliesslayout: Elemente nebeneinander, umgebrochen nach der Breite (Höhe aus der Breite); centered = Zeilen mittig
class FlowLayout : public QLayout {
public:
    FlowLayout(QWidget* parent, int hSpacing, int vSpacing, bool centered)
        : QLayout(parent), m_h(hSpacing), m_v(vSpacing), m_centered(centered)
    {
        setContentsMargins(0, 0, 0, 0);
    }
    ~FlowLayout() override
    {
        while (QLayoutItem* item = takeAt(0))
            delete item;
    }
    void addItem(QLayoutItem* item) override { m_items.append(item); }
    int count() const override { return int(m_items.size()); }
    QLayoutItem* itemAt(int i) const override { return m_items.value(i); }
    QLayoutItem* takeAt(int i) override { return i >= 0 && i < m_items.size() ? m_items.takeAt(i) : nullptr; }
    Qt::Orientations expandingDirections() const override { return {}; }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override { return arrange(QRect(0, 0, width, 0), true); }
    void setGeometry(const QRect& rect) override
    {
        QLayout::setGeometry(rect);
        arrange(rect, false);
    }
    QSize sizeHint() const override { return minimumSize(); }
    QSize minimumSize() const override
    {
        QSize size;
        for (const QLayoutItem* item : m_items)
            if (!item->isEmpty())
                size = size.expandedTo(item->sizeHint());
        const QMargins m = contentsMargins();
        return size + QSize(m.left() + m.right(), m.top() + m.bottom());
    }

private:
    int arrange(const QRect& rect, bool measureOnly) const
    {
        const QMargins m = contentsMargins();
        const QRect r = rect.marginsRemoved(m);
        int y = r.y();
        QList<QLayoutItem*> line;
        int lineWidth = 0, lineHeight = 0;
        bool any = false;
        auto place = [&] {
            if (line.isEmpty())
                return;
            int x = r.x() + (m_centered ? std::max(0, (r.width() - lineWidth) / 2) : 0);
            if (!measureOnly)
                for (QLayoutItem* item : std::as_const(line)) {
                    const QSize s = item->sizeHint();
                    item->setGeometry(QRect(QPoint(x, y + (lineHeight - s.height()) / 2), s));
                    x += s.width() + m_h;
                }
            y += lineHeight + m_v;
            any = true;
            line.clear();
            lineWidth = lineHeight = 0;
        };
        for (QLayoutItem* item : m_items) {
            if (item->isEmpty())
                continue;
            const QSize s = item->sizeHint();
            if (!line.isEmpty() && lineWidth + m_h + s.width() > r.width())
                place();
            lineWidth = line.isEmpty() ? s.width() : lineWidth + m_h + s.width();
            lineHeight = std::max(lineHeight, s.height());
            line << item;
        }
        place();
        return (y - r.y()) - (any ? m_v : 0) + m.top() + m.bottom();
    }

    QList<QLayoutItem*> m_items;
    int m_h;
    int m_v;
    bool m_centered;
};

// Format: Blatt im Seitenverhältnis, Name, Masse; blank = Reihe «Leere Seite» (kleiner, ruhiger, Hoch- oder Querformat)
class FormatTile : public QAbstractButton {
public:
    FormatTile(const StartPanel::Format& f, bool blank, QWidget* parent) : QAbstractButton(parent), m_format(f), m_blank(blank)
    {
        setText(f.name);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_Hover);
        setLandscape(false);
    }
    bool isLabels() const { return m_format.id == QLatin1String("etiketten"); }
    QSize sizeHint() const override { return m_blank ? QSize(104, 90) : QSize(136, 112); }
    // Leere Seite: gezeigtes und angelegtes Mass
    QSizeF pageSize() const { return m_landscape ? m_format.size.transposed() : m_format.size; }
    void setLandscape(bool landscape)
    {
        m_landscape = landscape && m_blank;
        if (m_format.size.isEmpty()) {
            setToolTip(QCoreApplication::translate("vek::StartPanel", "Neues Dokument in einer eigenen Grösse"));
        } else if (m_blank) {
            m_format.detail = pageformat::sizeText(pageSize(), false);
            setToolTip(QCoreApplication::translate("vek::StartPanel", "Neues leeres Dokument: %1").arg(pageformat::describe(pageSize())));
        } else {
            setToolTip(QCoreApplication::translate("vek::StartPanel", "Neues Dokument: %1, %2").arg(m_format.name, m_format.detail));
        }
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        paintHover(p, this, 8);
        // Blatt: längere Seite 50 px (Leere Seite: 36 px)
        const double side = m_blank ? 36 : 50;
        const QRectF area = m_blank ? QRectF(0, 7, width(), 40) : QRectF(0, 10, width(), 54);
        QSizeF sheet(side * 0.72, side * 0.72);
        if (!m_format.size.isEmpty())
            sheet = pageSize().scaled(side, side, Qt::KeepAspectRatio);
        const QRectF page(area.center().x() - sheet.width() / 2, area.center().y() - sheet.height() / 2, sheet.width(), sheet.height());
        if (m_format.size.isEmpty()) {
            p.setPen(QPen(mutedColor(), 1.3, Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(page, 2, 2);
            p.setPen(QPen(mutedColor(), 1.6));
            const QPointF c = page.center();
            const double arm = m_blank ? 5 : 7;
            p.drawLine(c - QPointF(arm, 0), c + QPointF(arm, 0));
            p.drawLine(c - QPointF(0, arm), c + QPointF(0, arm));
        } else {
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0, 0, 0, theme::isDark() ? 70 : 28));
            p.drawRoundedRect(page.translated(1.5, 2), 2, 2);
            p.setBrush(Qt::white);
            p.setPen(QPen(theme::pick(QColor(0xb8, 0xbd, 0xc4), QColor(0x5a, 0x5f, 0x67)), 1));
            p.drawRoundedRect(page, 2, 2);
        }
        if (isLabels()) {
            // Bogen mit 2 × 4 Etiketten
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0x2f, 0x6f, 0xcf, 150));
            const int cols = 2, rows = 4;
            const double gap = 2.5, cellW = (page.width() - 3 * gap) / cols, cellH = (page.height() - (rows + 1) * gap) / rows;
            for (int r = 0; r < rows; ++r)
                for (int c = 0; c < cols; ++c)
                    p.drawRoundedRect(QRectF(page.left() + gap + c * (cellW + gap), page.top() + gap + r * (cellH + gap), cellW, cellH), 1.5, 1.5);
        } else if (!m_format.size.isEmpty() && !m_blank) {
            // Andeutung von Inhalt: Titelbalken in Markenblau
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(0x2f, 0x6f, 0xcf, 150));
            p.drawRect(QRectF(page.left() + page.width() * 0.15, page.top() + page.height() * 0.18, page.width() * 0.7,
                              std::max(2.0, page.height() * 0.08)));
        }
        const QFont nameFont = m_blank ? scaled(font(), 0.92) : scaled(font(), 0.98, QFont::DemiBold);
        const QFont detailFont = scaled(font(), m_blank ? 0.8 : 0.86);
        const int nameTop = m_blank ? 50 : 68;
        p.setFont(nameFont);
        p.setPen(textColor());
        const int w = width() - 6;
        p.drawText(QRect(3, nameTop, w, QFontMetrics(nameFont).height()), Qt::AlignHCenter | Qt::AlignTop,
                   QFontMetrics(nameFont).elidedText(m_format.name, Qt::ElideRight, w));
        p.setFont(detailFont);
        p.setPen(mutedColor());
        p.drawText(QRect(3, nameTop + 2 + QFontMetrics(nameFont).height(), w, QFontMetrics(detailFont).height()),
                   Qt::AlignHCenter | Qt::AlignTop, QFontMetrics(detailFont).elidedText(m_format.detail, Qt::ElideRight, w));
    }

private:
    StartPanel::Format m_format;
    bool m_blank = false;
    bool m_landscape = false;
};

// Teil eines Umschalters aus zwei Knöpfen («Hochformat | Querformat»): aussen rund, innen ein Trennstrich
class Segment : public QAbstractButton {
public:
    Segment(const QString& text, bool first, QWidget* parent) : QAbstractButton(parent), m_first(first)
    {
        setText(text);
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_Hover);
    }
    QSize sizeHint() const override
    {
        const QFontMetrics bold(scaled(font(), 0.9, QFont::DemiBold));
        return {bold.horizontalAdvance(text()) + 22, bold.height() + 8};
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        const double radius = box.height() / 2;
        // Die andere Hälfte der Pille liegt ausserhalb und wird abgeschnitten
        const QRectF pill = m_first ? box.adjusted(0, 0, 2 * radius, 0) : box.adjusted(-2 * radius, 0, 0, 0);
        p.setClipRect(rect());
        const theme::Ui border = hasFocus() ? theme::Ui::Accent : isChecked() ? theme::Ui::CheckedBorder : theme::Ui::FieldBorder;
        p.setPen(QPen(theme::color(border), hasFocus() ? 1.5 : 1));
        p.setBrush(theme::color(isChecked() ? theme::Ui::Checked : underMouse() ? theme::Ui::PanelHover : theme::Ui::Field));
        p.drawRoundedRect(pill, radius, radius);
        if (m_first) {
            p.setPen(QPen(theme::color(theme::Ui::FieldBorder), 1));
            p.drawLine(QPointF(width() - 0.5, 0.5), QPointF(width() - 0.5, height() - 0.5));
        }
        p.setFont(scaled(font(), 0.9, isChecked() ? QFont::DemiBold : QFont::Normal));
        p.setPen(isChecked() ? textColor() : mutedColor());
        p.drawText(rect(), Qt::AlignCenter, text());
    }

private:
    bool m_first;
};

constexpr int kThumbW = 150; // Vorschau der Vorlagen-Kacheln
constexpr int kThumbH = 168;

// Vorlage: Vorschaubild auf weissem Blatt, Titel, Kategorie. Mehrseitige Vorlagen blättern beim Überfahren ihre Seiten
// durch («2 von 5»); der Stern oben rechts merkt die Vorlage als Favorit (ROKA 15.12.2026)
class TemplateTile : public QAbstractButton {
public:
    TemplateTile(const TemplateInfo& t, QWidget* parent) : QAbstractButton(parent), m_category(t.category), m_info(t)
    {
        setText(t.title);
        setToolTip(QStringLiteral("%1\n%2").arg(t.title, t.category));
        setProperty("documentPreview", true); // Vorschau der Zeichnung: echte Farben auch im dunklen Schema
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_Hover);
    }
    QSize sizeHint() const override { return {kThumbW + 16, kThumbH + 58}; }
    void setImage(const QImage& image)
    {
        m_image = m_first = image;
        m_page = 0;
        update();
    }
    bool hasImage() const { return !m_image.isNull(); }
    int shownPage() const { return m_page; }
    int pages() const { return m_pages; }
    // Nächste Seite (wie der Zeitgeber beim Überfahren)
    void stepPage()
    {
        if (m_pages < 0)
            m_pages = templates::pageCount(m_info.path);
        if (m_pages < 2)
            return;
        const int page = (m_page + 1) % m_pages;
        const QImage img = page == 0 ? m_first : templates::pagePreview(m_info, page, int(kThumbH * std::max(1.0, devicePixelRatioF())));
        if (img.isNull())
            return;
        m_image = img;
        m_page = page;
        update();
    }
    QRect starRect() const { return simple::favoriteStarRect(imageRect().toRect()); }

protected:
    QRectF imageRect() const
    {
        const QRectF area(8, 8, kThumbW, kThumbH);
        QSizeF sheet = m_image.isNull() ? QSizeF(kThumbW * 0.72, kThumbH * 0.95) : QSizeF(m_image.size()).scaled(area.size(), Qt::KeepAspectRatio);
        return QRectF(area.center().x() - sheet.width() / 2, area.bottom() - sheet.height(), sheet.width(), sheet.height());
    }
    void enterEvent(QEnterEvent* event) override
    {
        QAbstractButton::enterEvent(event);
        if (m_pages < 0)
            m_pages = templates::pageCount(m_info.path);
        if (m_pages > 1) {
            if (!m_timer) {
                m_timer = new QTimer(this);
                m_timer->setInterval(900);
                connect(m_timer, &QTimer::timeout, this, &TemplateTile::stepPage);
            }
            m_timer->start();
        }
        update();
    }
    void leaveEvent(QEvent* event) override
    {
        QAbstractButton::leaveEvent(event);
        if (m_timer)
            m_timer->stop();
        if (m_page != 0 && !m_first.isNull()) {
            m_image = m_first;
            m_page = 0;
        }
        update();
    }
    void mousePressEvent(QMouseEvent* event) override
    {
        // Stern: Favorit an/aus, ohne die Vorlage zu öffnen
        if (event->button() == Qt::LeftButton && starRect().adjusted(-2, -2, 2, 2).contains(event->position().toPoint())) {
            simple::Usage::instance().toggleFavorite(QStringLiteral("vorlagen"), m_info.path);
            update();
            event->accept();
            return;
        }
        QAbstractButton::mousePressEvent(event);
    }
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        paintHover(p, this, 8);
        const QRectF area(8, 8, kThumbW, kThumbH);
        const QRectF r = imageRect();
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, theme::isDark() ? 80 : 34));
        p.drawRect(r.translated(2, 3));
        if (m_image.isNull()) {
            p.setBrush(theme::pick(QColor(0xfa, 0xfa, 0xfb), QColor(0x3a, 0x3d, 0x42)));
            p.drawRect(r);
        } else {
            p.drawImage(r, m_image);
        }
        p.setPen(QPen(theme::pick(QColor(0xc8, 0xcc, 0xd2), QColor(0x50, 0x54, 0x5b)), 1));
        p.setBrush(Qt::NoBrush);
        p.drawRect(r.adjusted(0.5, 0.5, -0.5, -0.5));
        const bool hover = underMouse();
        if ((hover || m_page > 0) && m_pages > 1) {
            QFont small = font();
            small.setPixelSize(11);
            small.setBold(true);
            const QString badge = QCoreApplication::translate("vek::StartPanel", "%1 von %2").arg(m_page + 1).arg(m_pages);
            const QFontMetrics sm(small);
            const QRectF b(r.left() + 5, r.bottom() - sm.height() - 8, sm.horizontalAdvance(badge) + 12, sm.height() + 4);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(20, 22, 26, 190));
            p.drawRoundedRect(b, b.height() / 2, b.height() / 2);
            p.setFont(small);
            p.setPen(Qt::white);
            p.drawText(b, Qt::AlignCenter, badge);
        }
        if (const bool favorite = simple::Usage::instance().isFavorite(QStringLiteral("vorlagen"), m_info.path); favorite || hover)
            simple::paintFavoriteStar(p, starRect(), favorite);
        const QFont titleFont = scaled(font(), 0.95, QFont::DemiBold);
        const QFont catFont = scaled(font(), 0.85);
        const QFontMetrics tm(titleFont), cm(catFont);
        const int w = width() - 12;
        p.setFont(titleFont);
        p.setPen(textColor());
        p.drawText(QRect(6, int(area.bottom()) + 8, w, tm.height()), Qt::AlignHCenter | Qt::AlignTop, tm.elidedText(text(), Qt::ElideRight, w));
        p.setFont(catFont);
        p.setPen(mutedColor());
        p.drawText(QRect(6, int(area.bottom()) + 9 + tm.height(), w, cm.height()), Qt::AlignHCenter | Qt::AlignTop,
                   cm.elidedText(m_category, Qt::ElideRight, w));
    }

private:
    QString m_category;
    TemplateInfo m_info;
    QImage m_image;
    QImage m_first; // erste Seite (zurück nach dem Durchblättern)
    int m_page = 0;
    int m_pages = -1; // -1 = noch nicht gelesen
    QTimer* m_timer = nullptr;
};

// Kategorie-Chip: Pille, gewählt in Markenblau
class Chip : public QAbstractButton {
public:
    Chip(const QString& text, QWidget* parent) : QAbstractButton(parent)
    {
        setText(text);
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_Hover);
    }
    QSize sizeHint() const override
    {
        const QFontMetrics bold(scaled(font(), 1.0, QFont::DemiBold)); // gewählt halbfett: gleich breit wie gewählt
        return {bold.horizontalAdvance(text()) + 26, bold.height() + 14};
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        const double radius = box.height() / 2;
        // Gewählt wie eingeschaltete Knöpfe der Leisten (Kontrast in beiden Schemen), Fokus mit Akzentrahmen
        const theme::Ui border = hasFocus() ? theme::Ui::Accent : isChecked() ? theme::Ui::CheckedBorder : theme::Ui::FieldBorder;
        p.setPen(QPen(theme::color(border), hasFocus() || isChecked() ? 1.5 : 1));
        p.setBrush(theme::color(isChecked() ? theme::Ui::Checked : underMouse() ? theme::Ui::PanelHover : theme::Ui::Field));
        p.drawRoundedRect(box, radius, radius);
        p.setFont(scaled(font(), 1.0, isChecked() ? QFont::DemiBold : QFont::Normal));
        p.setPen(textColor());
        p.drawText(rect(), Qt::AlignCenter, text());
    }
};

// Farbfilter: runder Knopf in der Musterfarbe, gewählt mit Ring
class Swatch : public QAbstractButton {
public:
    Swatch(templates::ColorBucket bucket, QWidget* parent) : QAbstractButton(parent), m_bucket(bucket)
    {
        setText(templates::colorBucketName(bucket));
        setToolTip(QCoreApplication::translate("vek::StartPanel", "Vorlagen mit der Hauptfarbe %1").arg(text()));
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setAttribute(Qt::WA_Hover);
    }
    templates::ColorBucket bucket() const { return m_bucket; }
    QSize sizeHint() const override { return {30, 30}; }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF box = QRectF(rect()).adjusted(1.5, 1.5, -1.5, -1.5);
        if (isChecked() || hasFocus() || underMouse()) {
            p.setPen(QPen(theme::color(isChecked() || hasFocus() ? theme::Ui::Accent : theme::Ui::FieldBorder), 2));
            p.setBrush(Qt::NoBrush);
            p.drawEllipse(box);
        }
        const QColor c = templates::colorBucketSwatch(m_bucket);
        // Hell auf hellem und Dunkel auf dunklem Grund: sichtbarer Rand
        const bool blends = theme::isDark() ? c.lightness() < 80 : c.lightness() > 200;
        p.setPen(QPen(blends ? theme::color(theme::Ui::FieldBorder) : c.darker(130), blends ? 1.5 : 1.0));
        p.setBrush(c);
        p.drawEllipse(box.adjusted(4, 4, -4, -4));
    }

private:
    templates::ColorBucket m_bucket;
};

QString previewKey(const QString& path)
{
    const QFileInfo info(path);
    return info.absoluteFilePath() + QLatin1Char('|') + QString::number(info.lastModified().toMSecsSinceEpoch());
}

const QString kOwnCategory = QStringLiteral("\x01own"); // Chip «Eigene Vorlagen»
const QString kFavoriteCategory = QStringLiteral("\x01" "fav"); // Chip «Favoriten» (getrennt: «\x01fa» wäre ein Zeichen)

} // namespace

QList<StartPanel::Format> StartPanel::formats()
{
    const QLocale locale = uiLocale(); // Deutsch mit Komma
    auto mm = [&locale](double w, double h) {
        auto n = [&locale](double v) { return locale.toString(v, 'f', std::abs(v - std::round(v)) < 1e-9 ? 0 : 1); };
        return tr("%1 × %2 mm").arg(n(w), n(h));
    };
    const double px = 25.4 / 96.0; // Pixel bei 96 dpi wie die mitgelieferten Social-Media-Vorlagen
    return {
        {QStringLiteral("plakat-a3"), tr("Plakat A3"), mm(297, 420), {297, 420}, false, tr("Poster Aushang Anschlag Hochformat")},
        {QStringLiteral("flyer-a5"), tr("Flyer A5"), mm(148, 210), {148, 210}, false, tr("Flugblatt Handzettel Prospekt")},
        {QStringLiteral("visitenkarte"), tr("Visitenkarte"), mm(85, 55), {85, 55}, false, tr("Geschäftskarte Kontakt Karte")},
        {QStringLiteral("einladung-a6"), tr("Einladung A6"), mm(105, 148), {105, 148}, false, tr("Karte Fest Party Feier")},
        {QStringLiteral("kalender-a3-quer"), tr("Kalender A3 quer"), mm(420, 297), {420, 297}, false,
         tr("Jahreskalender Wandkalender Querformat")},
        {QStringLiteral("instagram"), tr("Instagram-Beitrag"), tr("%1 × %2 px").arg(1080).arg(1350), {1080 * px, 1350 * px}, true,
         tr("Social Media Post Facebook Beitrag")},
        // wie «Präsentation 16:9» in «Grösse ändern …» und der oberen Leiste (PageFormats)
        {QStringLiteral("praesentation"), tr("Präsentation 16:9"), tr("%1 × %2 px").arg(1920).arg(1080), {1920 * px, 1080 * px}, true,
         tr("Folien Vortrag Bildschirm Breitbild")},
        // Etikettenbogen: öffnet den Dialog «Etiketten» (Zweck, dann Bogen) (id «etiketten», Grösse nur für die Kachel)
        {QStringLiteral("etiketten"), tr("Etiketten"), tr("Adressen, Aufkleber, CD"), {210, 297}, false,
         tr("Etikett Etiketten Aufkleber Adressetikett Adressetiketten Label Labels Sticker Namensschild Versand Avery Zweckform Herma")},
    };
}

QList<StartPanel::Format> StartPanel::blankFormats(const QLocale& locale)
{
    // Letter und Legal nur, wo man sie braucht (USA, Kanada); sonst bleibt die Reihe ruhig
    const bool northAmerica = locale.territory() == QLocale::UnitedStates || locale.territory() == QLocale::Canada;
    const QStringList ids{QStringLiteral("a3"), QStringLiteral("a4"), QStringLiteral("a5"), QStringLiteral("a6")};
    QList<Format> out;
    for (const pageformat::Format& f : pageformat::formats()) {
        const bool letter = f.id == QLatin1String("letter") || f.id == QLatin1String("legal");
        if (ids.contains(f.id) || (letter && northAmerica))
            out.append({f.id, f.name, pageformat::sizeText(f.mm, false), f.mm, false,
                        tr("Leere Seite Blatt Papier Hochformat Querformat")});
    }
    out.append({QStringLiteral("custom"), tr("Eigene Grösse …"), tr("Breite × Höhe"), {}, false, tr("Format Breite Höhe leer neu")});
    return out;
}

void StartPanel::setBlankLandscape(bool landscape)
{
    m_blankLandscape = landscape;
    if (m_portrait) {
        m_portrait->setChecked(!landscape);
        m_landscape->setChecked(landscape);
    }
    for (const auto& [format, tile] : m_formatTiles)
        if (tile->parentWidget() == m_blankBox)
            static_cast<FormatTile*>(tile)->setLandscape(landscape);
    QSettings().setValue(QStringLiteral("startPanel/blankLandscape"), landscape);
}

bool StartPanel::isFormatTile(const QObject* object) const
{
    const QObject* parent = object ? object->parent() : nullptr;
    return parent && (parent == m_formatBox || parent == m_blankBox);
}

StartPanel::StartPanel(QWidget* parent) : QWidget(parent)
{
    startuptrace::Scope startupTrace("Startseite aufbauen");
    setObjectName(QStringLiteral("startPanel"));
    // Liegt im selben Stapel wie die Dokumentfenster: ihre Mindestgrösse darf das Hauptfenster nicht verbreitern
    // (in einem sehr kleinen Fenster wird die Startseite eben abgeschnitten)
    setMinimumSize(1, 1);
    setAcceptDrops(true);
    setAttribute(Qt::WA_StyledBackground, true);
    theme::bind(this, [this] {
        setStyleSheet(theme::css(QStringLiteral(
            "QWidget#startPanel, QScrollArea#startHome, QWidget#startContent { background: @panel; border: none; }"
            "QWidget#startHero { background: @bar; border-bottom: 1px solid @barBorder; }"
            "QLineEdit#startSearch { border: 1px solid @fieldBorder; border-radius: 8px; padding: 7px 10px; background: @field;"
            " color: @text; selection-background-color: @accent; }"
            "QLineEdit#startSearch:focus { border: 2px solid @accent; padding: 6px 9px; }")));
    });
    m_pool = new QThreadPool(this);
    m_pool->setMaxThreadCount(2);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    m_pages = new QStackedWidget(this);
    outer->addWidget(m_pages);

    // Startseite: Frage, Suche und Formate oben; links Start, zuletzt geöffnet und Hilfe, rechts die Vorlagen
    m_pages->addWidget(buildHome());

    // Laden: Kopf, Datei, Ordner, Balken, Stand (mittig, etwas über der Mitte)
    m_loading = new QWidget(m_pages);
    m_loading->setObjectName(QStringLiteral("startLoading"));
    auto* loadingOuter = new QVBoxLayout(m_loading);
    loadingOuter->setContentsMargins(32, 24, 32, 24);
    loadingOuter->addStretch(2);
    auto* loadingRow = new QHBoxLayout;
    loadingRow->addStretch(1);
    auto* column = new QWidget(m_loading);
    column->setMaximumWidth(920);
    column->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    loadingRow->addWidget(column, 8);
    loadingRow->addStretch(1);
    loadingOuter->addLayout(loadingRow);
    loadingOuter->addStretch(5);
    auto* loading = new QVBoxLayout(column);
    loading->setContentsMargins(0, 0, 0, 0);
    loading->setSpacing(6);
    {
        // Kopf: Zeichen, Name, Version
        auto* head = new QHBoxLayout;
        head->setSpacing(14);
        auto* mark = new QLabel(column);
        mark->setObjectName(QStringLiteral("startLoadingMark"));
        // in der Saison mit Mütze (Season.h)
        season::setBrandMark(mark, 44, m_loading);
        head->addWidget(mark);
        auto* names = new QVBoxLayout;
        names->setSpacing(0);
        auto* title = new QLabel(QStringLiteral("TANGENTA"), column);
        QFont titleFont = scaled(font(), 1.75, QFont::DemiBold);
        titleFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.5);
        title->setFont(titleFont);
        names->addWidget(title);
        const QString version = QApplication::applicationVersion();
        auto* versionLabel = new QLabel(version.isEmpty() ? QString() : tr("Version %1").arg(version), column);
        names->addWidget(versionLabel);
        head->addLayout(names, 1);
        loading->addLayout(head);
        loading->addSpacing(26);
        theme::bind(title, [title, versionLabel] {
            title->setStyleSheet(QStringLiteral("color: %1;").arg(textColor().name()));
            versionLabel->setStyleSheet(QStringLiteral("color: %1;").arg(mutedColor().name()));
        });
    }
    auto* fileRow = new QHBoxLayout;
    fileRow->setSpacing(14);
    m_loadingIcon = new QLabel(column);
    fileRow->addWidget(m_loadingIcon, 0, Qt::AlignTop);
    auto* fileText = new QVBoxLayout;
    fileText->setSpacing(2);
    m_loadingName = new QLabel(column);
    m_loadingName->setObjectName(QStringLiteral("startLoadingName"));
    m_loadingName->setFont(scaled(font(), 1.3, QFont::DemiBold));
    fileText->addWidget(m_loadingName);
    m_loadingFolder = new QLabel(column);
    // lange Pfade dürfen die Seite nicht verbreitern
    m_loadingFolder->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_loadingName->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    fileText->addWidget(m_loadingFolder);
    fileRow->addLayout(fileText, 1);
    loading->addLayout(fileRow);
    loading->addSpacing(14);
    m_stripe = new BusyStripe(column);
    m_stripe->setObjectName(QStringLiteral("startStripe"));
    m_stripe->setFixedHeight(8);
    loading->addWidget(m_stripe);
    m_loadingStatus = new QLabel(column);
    m_loadingStatus->setObjectName(QStringLiteral("startLoadingStatus"));
    loading->addWidget(m_loadingStatus);
    loading->addStretch(1);
    theme::bind(this, [this] {
        const QString text = QStringLiteral("color: %1;").arg(textColor().name());
        m_loadingName->setStyleSheet(text);
        m_loadingFolder->setStyleSheet(QStringLiteral("color: %1;").arg(mutedColor().name()));
        m_loadingStatus->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::BarText)));
    });
    m_pages->addWidget(m_loading);

    m_dropOverlay = new DropOverlay(this);
    m_pages->setCurrentWidget(m_home);
    // Tippen auf der Startseite sucht sofort
    setFocusProxy(m_search);
    setRecentFiles({});
}

StartPanel::~StartPanel()
{
    // Vorschaubilder im Hintergrund: keine Rückmeldung an ein halb abgebautes Fenster
    m_pool->clear();
    m_pool->waitForDone();
}

QWidget* StartPanel::buildHome()
{
    m_home = new QScrollArea(m_pages);
    m_home->setObjectName(QStringLiteral("startHome"));
    m_home->setFrameShape(QFrame::NoFrame);
    m_home->setWidgetResizable(true);
    m_home->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto* content = new QWidget;
    content->setObjectName(QStringLiteral("startContent"));
    content->setAttribute(Qt::WA_StyledBackground, true);
    auto* page = new QVBoxLayout(content);
    page->setContentsMargins(0, 0, 0, 0);
    page->setSpacing(0);

    // --- Kopf: Zeichen und Name, Frage, Suchfeld, Formate
    auto* hero = new QWidget(content);
    hero->setObjectName(QStringLiteral("startHero"));
    hero->setAttribute(Qt::WA_StyledBackground, true);
    auto* heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(32, 18, 32, 20);
    heroLayout->setSpacing(12);
    auto* brand = new QHBoxLayout;
    brand->setSpacing(10);
    brand->addStretch(1);
    auto* mark = new QLabel(hero);
    mark->setObjectName(QStringLiteral("startMark"));
    season::setBrandMark(mark, 30, hero);
    brand->addWidget(mark);
    auto* title = new QLabel(QStringLiteral("TANGENTA"), hero);
    title->setObjectName(QStringLiteral("startTitle"));
    QFont titleFont = scaled(font(), 1.2, QFont::DemiBold);
    titleFont.setLetterSpacing(QFont::AbsoluteSpacing, 2.0);
    title->setFont(titleFont);
    brand->addWidget(title);
    const QString version = QApplication::applicationVersion();
    auto* versionLabel = new QLabel(version.isEmpty() ? QString() : tr("Version %1").arg(version), hero);
    brand->addWidget(versionLabel, 0, Qt::AlignBottom);
    brand->addStretch(1);
    heroLayout->addLayout(brand);
    auto* question = new QLabel(tr("Was möchten Sie gestalten?"), hero);
    question->setObjectName(QStringLiteral("startQuestion"));
    question->setAlignment(Qt::AlignCenter);
    question->setFont(scaled(font(), 1.9, QFont::DemiBold));
    heroLayout->addWidget(question);
    auto* searchRow = new QHBoxLayout;
    searchRow->addStretch(1);
    m_search = new QLineEdit(hero);
    m_search->setObjectName(QStringLiteral("startSearch"));
    m_search->setPlaceholderText(tr("Zum Beispiel: Plakat Sommerfest, Gutschein, Visitenkarte"));
    m_search->setToolTip(tr("Formate und Vorlagen nach Name, Kategorie und Stichwort suchen. Enter öffnet den ersten Treffer, "
                            "Pfeil nach unten springt in die Treffer."));
    m_search->setClearButtonEnabled(true);
    m_search->setFont(scaled(font(), 1.15));
    m_search->setMinimumWidth(280);
    m_search->setMaximumWidth(620);
    m_search->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_search->installEventFilter(this);
    searchRow->addWidget(m_search, 10);
    searchRow->addStretch(1);
    heroLayout->addLayout(searchRow);
    heroLayout->addSpacing(4);
    m_formatBox = new QWidget(hero);
    m_formatBox->setObjectName(QStringLiteral("startFormats"));
    auto* formatFlow = new FlowLayout(m_formatBox, 6, 6, true);
    for (const Format& f : formats()) {
        auto* tile = new FormatTile(f, false, m_formatBox);
        tile->setObjectName(QStringLiteral("startFormat-") + f.id);
        tile->installEventFilter(this);
        formatFlow->addWidget(tile);
        m_formatTiles.append({f, tile});
        m_formatFields << templates::searchFields(f.name, f.detail, f.keywords);
        connect(tile, &QAbstractButton::clicked, this, [this, f] {
            if (f.id == QLatin1String("etiketten"))
                emit labelsRequested(); // Dialog «Etiketten»
            else if (f.size.isEmpty())
                emit newRequested(); // Eigene Grösse: Dialog «Neues Dokument erstellen»
            else
                emit formatRequested(f.name, f.size, f.pixels);
        });
    }
    heroLayout->addWidget(m_formatBox);

    // Leere Seite (ROKA 18.12.2026): ruhiger als die Zweck-Kacheln; Schalter Hoch-/Querformat für Vorschau und Seite
    m_blankLandscape = QSettings().value(QStringLiteral("startPanel/blankLandscape"), false).toBool();
    m_blankRow = new QWidget(hero);
    m_blankRow->setObjectName(QStringLiteral("startBlank"));
    auto* blankLayout = new QVBoxLayout(m_blankRow);
    blankLayout->setContentsMargins(0, 4, 0, 0);
    blankLayout->setSpacing(6);
    auto* blankHead = new QHBoxLayout;
    blankHead->setSpacing(0);
    blankHead->addStretch(1);
    blankHead->addWidget(sectionLabel(tr("Leere Seite"), m_blankRow));
    blankHead->addSpacing(14);
    auto* orientation = new QButtonGroup(m_blankRow);
    orientation->setExclusive(true);
    m_portrait = new Segment(tr("Hochformat"), true, m_blankRow);
    m_portrait->setObjectName(QStringLiteral("startBlankPortrait"));
    m_portrait->setToolTip(tr("Leere Seiten im Hochformat anlegen"));
    m_landscape = new Segment(tr("Querformat"), false, m_blankRow);
    m_landscape->setObjectName(QStringLiteral("startBlankLandscape"));
    m_landscape->setToolTip(tr("Leere Seiten im Querformat anlegen"));
    for (QAbstractButton* b : {m_portrait, m_landscape}) {
        orientation->addButton(b);
        blankHead->addWidget(b);
        b->installEventFilter(this);
    }
    connect(m_landscape, &QAbstractButton::toggled, this, [this](bool on) {
        if (on != m_blankLandscape)
            setBlankLandscape(on);
    });
    blankHead->addStretch(1);
    blankLayout->addLayout(blankHead);
    m_blankBox = new QWidget(m_blankRow);
    m_blankBox->setObjectName(QStringLiteral("startBlankFormats"));
    auto* blankFlow = new FlowLayout(m_blankBox, 4, 4, true);
    // Papier der Regionaleinstellung: QLocale() ist die des Systems, solange niemand QLocale::setDefault ruft (Tests)
    for (const Format& f : blankFormats(QLocale())) {
        auto* tile = new FormatTile(f, true, m_blankBox);
        tile->setObjectName(QStringLiteral("startFormat-") + f.id);
        tile->installEventFilter(this);
        blankFlow->addWidget(tile);
        m_formatTiles.append({f, tile});
        m_formatFields << templates::searchFields(f.name, f.detail, f.keywords);
        connect(tile, &QAbstractButton::clicked, this, [this, tile] {
            const QSizeF size = tile->pageSize();
            if (size.isEmpty())
                emit newRequested(); // Eigene Grösse: Dialog «Neues Dokument erstellen»
            else
                emit formatRequested(pageformat::name(size), size, false);
        });
    }
    blankLayout->addWidget(m_blankBox);
    heroLayout->addWidget(m_blankRow);
    setBlankLandscape(m_blankLandscape);
    page->addWidget(hero);

    // --- Rumpf
    auto* body = new QHBoxLayout;
    body->setContentsMargins(28, 20, 28, 28);
    body->setSpacing(32);
    body->addStretch(1);

    // links: Start, zuletzt geöffnet, Hilfe
    auto* leftBox = new QWidget(content);
    leftBox->setFixedWidth(290);
    auto* left = new QVBoxLayout(leftBox);
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(2);
    left->addWidget(sectionLabel(tr("Start"), leftBox));
    left->addSpacing(4);
    auto* newRow = new StartRow(icon(QStringLiteral("doc-new")), tr("Neues Dokument …"), {}, shortcutText(QKeySequence::New), 20, leftBox);
    newRow->setObjectName(QStringLiteral("startNew"));
    auto* openRow = new StartRow(icon(QStringLiteral("doc-open")), tr("Öffnen …"), {}, shortcutText(QKeySequence::Open), 20, leftBox);
    openRow->setObjectName(QStringLiteral("startOpen"));
    auto* templateRow = new StartRow(icon(QStringLiteral("doc-template")), tr("Neu aus Vorlage …"), {}, {}, 20, leftBox);
    templateRow->setObjectName(QStringLiteral("startTemplate"));
    left->addWidget(newRow);
    left->addWidget(templateRow);
    left->addWidget(openRow);
    left->addSpacing(22);
    left->addWidget(sectionLabel(tr("Zuletzt geöffnet"), leftBox));
    left->addSpacing(4);
    m_recentList = new QVBoxLayout;
    m_recentList->setSpacing(2);
    left->addLayout(m_recentList);
    m_recentEmpty = new QLabel(tr("Noch keine Dateien geöffnet."), leftBox);
    left->addWidget(m_recentEmpty);
    auto* hint = new QLabel(tr("Dateien lassen sich auch einfach hierher ziehen."), leftBox);
    hint->setWordWrap(true);
    left->addWidget(hint);
    left->addSpacing(22);
    left->addWidget(sectionLabel(tr("Hilfe"), leftBox));
    left->addSpacing(4);
    auto* helpRow = new StartRow(icon(QStringLiteral("help-contents")), tr("Erste Schritte"), {}, shortcutText(QKeySequence::HelpContents), 20, leftBox);
    helpRow->setObjectName(QStringLiteral("startHelp"));
    auto* videoRow = new StartRow(icon(QStringLiteral("help-video")), tr("Tutorial-Videos"), {}, {}, 20, leftBox);
    videoRow->setObjectName(QStringLiteral("startVideos"));
    left->addWidget(helpRow);
    left->addWidget(videoRow);
    left->addStretch(1);
    body->addWidget(leftBox, 0, Qt::AlignTop);
    connect(newRow, &QAbstractButton::clicked, this, &StartPanel::newRequested);
    connect(openRow, &QAbstractButton::clicked, this, &StartPanel::openRequested);
    connect(templateRow, &QAbstractButton::clicked, this, &StartPanel::templateRequested);
    connect(helpRow, &QAbstractButton::clicked, this, &StartPanel::helpRequested);
    connect(videoRow, &QAbstractButton::clicked, this, &StartPanel::videosRequested);

    // rechts: Vorlagen mit Kategorien und Farben
    auto* rightBox = new QWidget(content);
    rightBox->setMaximumWidth(1260);
    rightBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto* right = new QVBoxLayout(rightBox);
    right->setContentsMargins(0, 0, 0, 0);
    right->setSpacing(10);
    auto* head = new QHBoxLayout;
    head->setSpacing(4);
    head->addWidget(sectionLabel(tr("Vorlagen"), rightBox));
    m_templateCount = new QLabel(rightBox);
    m_templateCount->setObjectName(QStringLiteral("startTemplateCount"));
    head->addWidget(m_templateCount);
    head->addStretch(1);
    right->addLayout(head);
    m_chipBox = new QWidget(rightBox);
    m_chipBox->setObjectName(QStringLiteral("startCategories"));
    new FlowLayout(m_chipBox, 6, 6, false);
    m_chips = new QButtonGroup(this);
    m_chips->setExclusive(true);
    right->addWidget(m_chipBox);
    m_colorRow = new QWidget(rightBox);
    m_colorRow->setObjectName(QStringLiteral("startColors"));
    auto* colors = new QHBoxLayout(m_colorRow);
    colors->setContentsMargins(4, 0, 0, 0);
    colors->setSpacing(2);
    auto* colorLabel = new QLabel(tr("Farbe:"), m_colorRow);
    colors->addWidget(colorLabel);
    colors->addSpacing(4);
    for (int i = 0; i < templates::ColorBucketCount; ++i) {
        auto* swatch = new Swatch(templates::ColorBucket(i), m_colorRow);
        swatch->setObjectName(QStringLiteral("startColor%1").arg(i));
        swatch->installEventFilter(this);
        colors->addWidget(swatch);
        m_swatches << swatch;
        connect(swatch, &QAbstractButton::clicked, this, [this, swatch](bool on) {
            setColorFilter(on ? swatch->bucket() : templates::ColorBucket::Unknown);
        });
    }
    colors->addStretch(1);
    right->addWidget(m_colorRow);
    right->addSpacing(4);
    m_tileBox = new QWidget(rightBox);
    m_tileBox->setObjectName(QStringLiteral("startTemplates"));
    new FlowLayout(m_tileBox, 6, 10, false);
    right->addWidget(m_tileBox);
    m_templateEmpty = new QLabel(rightBox);
    m_templateEmpty->setObjectName(QStringLiteral("startTemplateEmpty"));
    m_templateEmpty->setWordWrap(true);
    m_templateEmpty->hide();
    right->addWidget(m_templateEmpty);
    // Keine Vorlagen gefunden: warum, Ordner wählen, Setup (ROKA 15.12.2026)
    m_templatesMissing = new TemplatesEmptyState(rightBox);
    m_templatesMissing->setObjectName(QStringLiteral("startTemplatesMissing"));
    m_templatesMissing->setMaximumWidth(480);
    m_templatesMissing->hide();
    right->addWidget(m_templatesMissing);
    connect(m_templatesMissing, &TemplatesEmptyState::folderChanged, this, &StartPanel::reloadTemplates);
    right->addStretch(1);
    body->addWidget(rightBox, 100); // bis zur Höchstbreite, erst dann wächst der Rand
    body->addStretch(1);
    page->addLayout(body);
    // Kurze Trefferliste: der Rest der Fläche bleibt unten frei (sonst dehnte sich der Kopf)
    page->addStretch(1);

    theme::bind(content, [this, title, versionLabel, question, hint, colorLabel] {
        const QString text = QStringLiteral("color: %1;").arg(textColor().name());
        const QString muted = QStringLiteral("color: %1;").arg(mutedColor().name());
        title->setStyleSheet(text);
        question->setStyleSheet(text);
        versionLabel->setStyleSheet(muted);
        colorLabel->setStyleSheet(muted);
        m_templateCount->setStyleSheet(muted);
        m_recentEmpty->setStyleSheet(QStringLiteral("color: %1; padding: 8px 10px;").arg(hintHex()));
        hint->setStyleSheet(QStringLiteral("color: %1; padding: 12px 10px 0px 10px;").arg(hintHex()));
        m_templateEmpty->setStyleSheet(QStringLiteral("color: %1; padding: 24px 10px;").arg(hintHex()));
    });

    connect(m_search, &QLineEdit::textChanged, this, &StartPanel::applyFilter);
    connect(m_search, &QLineEdit::returnPressed, this, [this] { openFirstHit(); });
    m_home->setWidget(content);
    return m_home;
}

void StartPanel::setRecentFiles(const QStringList& files)
{
    startuptrace::Scope startupTrace("Startseite: zuletzt verwendete Dateien");
    while (QLayoutItem* item = m_recentList->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    QWidget* owner = m_recentEmpty->parentWidget();
    int shown = 0;
    for (const QString& path : files) {
        if (shown == 8)
            break;
        // Beim Start kein Zugriff auf die Dateien (ROKA 17.12.2026): auf Netzlaufwerken kostete jede Prüfung Sekunden.
        // Nur Name und Ordner aus dem Pfad; fehlt die Datei, meldet das Öffnen es.
        const QFileInfo info(path);
        const QString folder = QDir::toNativeSeparators(info.absolutePath());
        auto* entry = new StartRow(icon(QStringLiteral("doc-new")), info.fileName(), folder, QString(), 32, owner);
        entry->setObjectName(QStringLiteral("startRecentEntry"));
        entry->setToolTip(QDir::toNativeSeparators(path));
        connect(entry, &QAbstractButton::clicked, this, [this, path] { emit fileRequested(path); });
        m_recentList->addWidget(entry);
        ++shown;
    }
    m_recentEmpty->setVisible(shown == 0);
}

// --- Suche über Formate und Vorlagen (B3)

void StartPanel::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    if (event->spontaneous()) // nur wiederhergestellt (Fenster war minimiert)
        return;
    // Jedes Mal frisch: leere Suche, Vorlagen neu eingelesen (neue eigene Vorlagen, andere Ordner), erst nach dem Zeichnen
    m_search->clear();
    QTimer::singleShot(0, this, [this] {
        if (isVisible() && !isLoading()) // beim Laden einer Datei nicht: die Vorlagen kämen erst danach (hideLoading)
            reloadTemplates();
    });
}

void StartPanel::reloadTemplates()
{
    startuptrace::Scope startupTrace("Startseite: Vorlagen einlesen");
    ++m_generation;
    m_pool->clear();
    m_pending = 0;
    m_renderQueue.clear();
    for (TemplateEntry& e : m_templates)
        delete e.tile;
    m_templates.clear();
    const QList<TemplateInfo> all = templates::scan();
    // Kategorie-Chips: «Alle», die Kategorien, «Eigene Vorlagen»
    for (QAbstractButton* chip : m_chips->buttons()) {
        m_chips->removeButton(chip);
        delete chip;
    }
    auto addChip = [this](const QString& text, const QString& key) {
        auto* chip = new Chip(text, m_chipBox);
        chip->setObjectName(QStringLiteral("startCategory"));
        chip->setProperty("category", key);
        chip->setChecked(key == m_category);
        m_chipBox->layout()->addWidget(chip);
        m_chips->addButton(chip);
        chip->installEventFilter(this);
        connect(chip, &QAbstractButton::clicked, this, [this, key] { setCategoryFilter(key); });
    };
    QStringList cats;
    bool own = false;
    for (const TemplateInfo& t : all) {
        if (!cats.contains(t.category))
            cats << t.category;
        own = own || t.own;
    }
    bool favorites = false;
    for (const TemplateInfo& t : all)
        favorites = favorites || simple::Usage::instance().isFavorite(QStringLiteral("vorlagen"), t.path);
    if (m_category == kFavoriteCategory && !favorites)
        m_category.clear();
    if (!m_category.isEmpty() && m_category != kOwnCategory && m_category != kFavoriteCategory && !cats.contains(m_category))
        m_category.clear();
    if (m_category == kOwnCategory && !own)
        m_category.clear();
    addChip(tr("Alle"), QString());
    if (favorites)
        addChip(tr("Favoriten"), kFavoriteCategory);
    for (const QString& c : std::as_const(cats))
        addChip(c, c);
    if (own)
        addChip(tr("Eigene Vorlagen"), kOwnCategory);
    // Ohne Vorlagen keine Chips (die Kästen mit Fliesslayout bleiben sichtbar: sonst rechnet die Höhe aus der Breite falsch)
    for (QAbstractButton* chip : m_chips->buttons())
        chip->setVisible(!all.isEmpty());

    for (const TemplateInfo& t : all) {
        TemplateEntry e;
        e.info = t;
        e.fields = templates::searchFields(t.title, t.category, templates::categoryKeywords(t.category));
        e.color = templates::cachedColor(t.path);
        auto* tile = new TemplateTile(t, m_tileBox);
        tile->setObjectName(QStringLiteral("startTemplateTile"));
        tile->setProperty("path", t.path);
        tile->installEventFilter(this);
        tile->hide();
        const QString path = t.path, title = t.title;
        connect(tile, &QAbstractButton::clicked, this, [this, path, title] {
            simple::Usage::instance().noteUsed(QStringLiteral("vorlagen"), path); // «Zuletzt verwendet» im Register
            emit templateOpenRequested(path, title);
        });
        if (const auto it = m_previewCache.constFind(previewKey(t.path)); it != m_previewCache.constEnd()) {
            tile->setImage(*it);
            e.previewDone = e.color != templates::ColorBucket::Unknown;
        }
        e.tile = tile;
        m_templates << e;
    }
    m_scanned = true;
    applyFilter();
    loadPreviews();
}

void StartPanel::loadPreviews()
{
    startuptrace::Scope startupTrace("Startseite: Vorschaubilder anstossen");
    const int generation = m_generation;
    const QSize box = (QSizeF(kThumbW, kThumbH) * std::max(1.0, devicePixelRatioF())).toSize();
    for (int i = 0; i < m_templates.size(); ++i) {
        if (m_templates[i].previewDone)
            continue;
        const QString path = m_templates[i].info.path;
        ++m_pending;
        m_pool->start([this, generation, i, path, box] {
            // Im Hintergrund nur das eingebettete Bild lesen; ohne eines rechnet der Hauptfaden (Zeichenfläche)
            QImage image = io::thumbnail(path);
            const templates::ColorBucket color = templates::colorBucket(image);
            if (!image.isNull())
                image = image.scaled(box, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QMetaObject::invokeMethod(this, [this, generation, i, image, color] { previewReady(generation, i, image, color); },
                                      Qt::QueuedConnection);
        });
    }
}

void StartPanel::previewReady(int generation, int index, const QImage& image, templates::ColorBucket color)
{
    if (generation != m_generation || index < 0 || index >= m_templates.size())
        return;
    --m_pending;
    if (image.isNull()) {
        m_renderQueue << index;
        if (m_renderQueue.size() == 1)
            QTimer::singleShot(0, this, &StartPanel::renderMissingPreview);
        return;
    }
    TemplateEntry& e = m_templates[index];
    static_cast<TemplateTile*>(e.tile)->setImage(image);
    m_previewCache.insert(previewKey(e.info.path), image);
    e.previewDone = true;
    const bool changed = color != e.color;
    if (color != templates::ColorBucket::Unknown) {
        e.color = color;
        templates::storeColor(e.info.path, color);
    }
    if (m_pending == 0 && m_renderQueue.isEmpty())
        templates::saveColorCache();
    // Mit Farbfilter: neu gerechnete Farben ändern die Treffer (gesammelt, nicht bei jedem Bild)
    if (changed && m_color != templates::ColorBucket::Unknown && !property("filterQueued").toBool()) {
        setProperty("filterQueued", true);
        QTimer::singleShot(60, this, [this] {
            setProperty("filterQueued", false);
            applyFilter();
        });
    }
}

void StartPanel::renderMissingPreview()
{
    startuptrace::Scope startupTrace("Startseite: fehlendes Vorschaubild rechnen");
    if (m_renderQueue.isEmpty())
        return;
    const int index = m_renderQueue.takeFirst();
    if (index >= 0 && index < m_templates.size()) {
        // Ohne eingebettetes Bild: erste Seite rechnen (bleibt im Zwischenspeicher der Vorlagen)
        const QImage full = templates::preview(m_templates[index].info, 480);
        const QImage small = full.isNull() ? full : full.scaled(QSize(kThumbW, kThumbH) * std::max(1.0, devicePixelRatioF()), Qt::KeepAspectRatio,
                                                                Qt::SmoothTransformation);
        ++m_pending;
        if (small.isNull()) {
            --m_pending;
            m_templates[index].previewDone = true;
        } else {
            previewReady(m_generation, index, small, templates::colorBucket(full));
        }
    }
    if (!m_renderQueue.isEmpty())
        QTimer::singleShot(0, this, &StartPanel::renderMissingPreview);
    else if (m_pending == 0)
        templates::saveColorCache();
}

void StartPanel::applyFilter()
{
    const QStringList words = templates::searchWords(m_search->text());
    // Formate: nur nach dem Suchtext
    for (int i = 0; i < m_formatTiles.size(); ++i)
        m_formatTiles[i].second->setVisible(words.isEmpty() || templates::matchScore(words, m_formatFields[i]) > 0);
    m_formatBox->layout()->invalidate();
    bool blankHit = false;
    for (const auto& [format, tile] : m_formatTiles)
        blankHit = blankHit || (tile->parentWidget() == m_blankBox && !tile->isHidden());
    m_blankRow->setVisible(blankHit);
    m_blankBox->layout()->invalidate();
    // Vorlagen: Kategorie, Farbe, Suchtext; mit Suchtext die besten zuerst
    struct Hit {
        int score;
        int index;
    };
    QList<Hit> hits;
    for (int i = 0; i < m_templates.size(); ++i) {
        const TemplateEntry& e = m_templates[i];
        if (m_category == kFavoriteCategory) {
            if (!simple::Usage::instance().isFavorite(QStringLiteral("vorlagen"), e.info.path))
                continue;
        } else if (!m_category.isEmpty() && (m_category == kOwnCategory ? !e.info.own : e.info.category != m_category))
            continue;
        if (m_color != templates::ColorBucket::Unknown && e.color != m_color)
            continue;
        if (const int score = templates::matchScore(words, e.fields); score > 0)
            hits.append({score, i});
    }
    if (!words.isEmpty())
        std::stable_sort(hits.begin(), hits.end(), [](const Hit& a, const Hit& b) { return a.score > b.score; });
    QLayout* flow = m_tileBox->layout();
    while (QLayoutItem* item = flow->takeAt(0))
        delete item;
    QSet<int> shown;
    for (const Hit& h : std::as_const(hits)) {
        flow->addWidget(m_templates[h.index].tile);
        shown.insert(h.index);
    }
    for (int i = 0; i < m_templates.size(); ++i)
        m_templates[i].tile->setVisible(shown.contains(i));
    flow->invalidate();
    const int count = int(hits.size());
    m_templateCount->setText(m_templates.isEmpty() ? QString()
                             : QStringLiteral("· %1").arg(count == 1 ? tr("1 Vorlage") : tr("%1 Vorlagen").arg(count)));
    m_templateEmpty->setText(tr("Keine Vorlage passt zur Suche. Anderen Begriff, eine andere Kategorie oder Farbe wählen."));
    m_templateEmpty->setVisible(hits.isEmpty() && !m_templates.isEmpty());
    // Gar keine Vorlagen: der leere Zustand mit Grund und Ausweg statt einer leeren Liste
    const bool none = m_templates.isEmpty() && m_scanned;
    if (none && !m_templatesMissing->isVisible())
        m_templatesMissing->refresh();
    m_templatesMissing->setVisible(none);
    m_colorRow->setVisible(!m_templates.isEmpty());
}

void StartPanel::setCategoryFilter(const QString& category)
{
    m_category = category;
    for (QAbstractButton* chip : m_chips->buttons())
        if (chip->property("category").toString() == category)
            chip->setChecked(true);
    applyFilter();
}

void StartPanel::setColorFilter(templates::ColorBucket bucket)
{
    m_color = bucket;
    for (QAbstractButton* swatch : std::as_const(m_swatches))
        swatch->setChecked(static_cast<Swatch*>(swatch)->bucket() == bucket);
    applyFilter();
}

templates::ColorBucket StartPanel::templateColor(const QString& path) const
{
    for (const TemplateEntry& e : m_templates)
        if (e.info.path == path)
            return e.color;
    return templates::ColorBucket::Unknown;
}

bool StartPanel::previewsPending() const
{
    return m_pending > 0 || !m_renderQueue.isEmpty();
}

QStringList StartPanel::categories() const
{
    QStringList out;
    for (QAbstractButton* chip : m_chips->buttons())
        if (const QString c = chip->property("category").toString(); !c.isEmpty())
            out << chip->text();
    return out;
}

QStringList StartPanel::visibleFormats() const
{
    QStringList out;
    for (const auto& [format, tile] : m_formatTiles)
        if (!tile->isHidden())
            out << format.id;
    return out;
}

QAbstractButton* StartPanel::templateTile(const QString& path) const
{
    for (const TemplateEntry& e : m_templates)
        if (e.info.path == path)
            return e.tile;
    return nullptr;
}

int StartPanel::stepTemplatePage(const QString& path)
{
    auto* tile = static_cast<TemplateTile*>(templateTile(path));
    if (!tile)
        return -1;
    tile->stepPage();
    return tile->shownPage();
}

QRect StartPanel::templateStarRect(const QString& path) const
{
    auto* tile = static_cast<TemplateTile*>(templateTile(path));
    return tile ? tile->starRect() : QRect();
}

QStringList StartPanel::visibleTemplates() const
{
    QStringList out;
    QLayout* flow = m_tileBox->layout();
    for (int i = 0; i < flow->count(); ++i)
        if (QWidget* w = flow->itemAt(i)->widget(); w && !w->isHidden())
            out << w->property("path").toString();
    return out;
}

QList<QAbstractButton*> StartPanel::visibleHits() const
{
    QList<QAbstractButton*> out;
    for (const auto& [format, tile] : m_formatTiles)
        if (!tile->isHidden())
            out << tile;
    QLayout* flow = m_tileBox->layout();
    for (int i = 0; i < flow->count(); ++i)
        if (auto* b = qobject_cast<QAbstractButton*>(flow->itemAt(i)->widget()); b && !b->isHidden())
            out << b;
    return out;
}

bool StartPanel::openFirstHit()
{
    // Ohne Suchtext und Filter ist nichts ein «Treffer»; nur mit Kategorie bzw. Farbe zählen die Vorlagen
    const bool query = !m_search->text().trimmed().isEmpty();
    if (!query && m_category.isEmpty() && m_color == templates::ColorBucket::Unknown)
        return false;
    QList<QAbstractButton*> hits = visibleHits();
    if (!query)
        hits.erase(std::remove_if(hits.begin(), hits.end(), [this](QAbstractButton* b) { return isFormatTile(b); }), hits.end());
    if (hits.isEmpty())
        return false;
    hits.first()->click();
    return true;
}

void StartPanel::moveFocus(QAbstractButton* from, int key)
{
    // Formate und Vorlagen als ein Raster: links/rechts der Reihe nach, oben/unten die nächste Zeile, nahe der Spalte
    const QList<QAbstractButton*> hits = visibleHits();
    const int at = int(hits.indexOf(from));
    if (at < 0)
        return;
    QAbstractButton* target = nullptr;
    if (key == Qt::Key_Left || key == Qt::Key_Right) {
        target = hits.value(at + (key == Qt::Key_Right ? 1 : -1));
    } else {
        QWidget* content = m_home->widget();
        const QPoint c = from->mapTo(content, from->rect().center());
        int bestRow = 0, bestCol = 0;
        for (QAbstractButton* b : hits) {
            const QPoint d = b->mapTo(content, b->rect().center()) - c;
            if ((key == Qt::Key_Down && d.y() <= 4) || (key == Qt::Key_Up && d.y() >= -4))
                continue;
            const int row = std::abs(d.y()), col = std::abs(d.x());
            if (!target || row < bestRow - 4 || (std::abs(row - bestRow) <= 4 && col < bestCol)) {
                target = b;
                bestRow = row;
                bestCol = col;
            }
        }
        if (!target && key == Qt::Key_Up) {
            m_search->setFocus(Qt::OtherFocusReason);
            m_home->ensureWidgetVisible(m_search);
            return;
        }
    }
    if (target) {
        target->setFocus(Qt::OtherFocusReason);
        m_home->ensureWidgetVisible(target, 16, 24);
    }
}

bool StartPanel::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::KeyPress)
        return QWidget::eventFilter(watched, event);
    const auto* key = static_cast<QKeyEvent*>(event);
    if (watched == m_search) {
        if (key->key() == Qt::Key_Down) {
            const QList<QAbstractButton*> hits = visibleHits();
            if (!hits.isEmpty()) {
                hits.first()->setFocus(Qt::OtherFocusReason);
                m_home->ensureWidgetVisible(hits.first(), 16, 24);
            }
            return true;
        }
        if (key->key() == Qt::Key_Escape && !m_search->text().isEmpty()) {
            m_search->clear();
            return true;
        }
        return QWidget::eventFilter(watched, event);
    }
    auto* button = qobject_cast<QAbstractButton*>(watched);
    if (!button || key->modifiers().testAnyFlags(Qt::ControlModifier | Qt::AltModifier))
        return QWidget::eventFilter(watched, event);
    switch (key->key()) {
    case Qt::Key_Return:
    case Qt::Key_Enter:
        button->click();
        return true;
    case Qt::Key_Left:
    case Qt::Key_Right:
    case Qt::Key_Up:
    case Qt::Key_Down:
        // Chips und Farben: nur links/rechts unter sich, sonst Formate und Vorlagen
        if (isFormatTile(button) || button->parentWidget() == m_tileBox) {
            moveFocus(button, key->key());
            return true;
        }
        return QWidget::eventFilter(watched, event);
    case Qt::Key_Escape:
        m_search->setFocus(Qt::OtherFocusReason);
        m_home->ensureWidgetVisible(m_search);
        return true;
    default:
        break;
    }
    // Tippen in den Treffern sucht weiter
    if (!key->text().isEmpty() && key->text().at(0).isPrint() && key->key() != Qt::Key_Space) {
        m_search->setFocus(Qt::OtherFocusReason);
        m_search->setText(m_search->text() + key->text());
        m_home->ensureWidgetVisible(m_search);
        return true;
    }
    return QWidget::eventFilter(watched, event);
}

void StartPanel::showLoading(const QString& what, const QString& detail)
{
    m_loadingWhat = what;
    const QFileInfo info(detail);
    if (!detail.isEmpty() && info.isAbsolute()) {
        m_loadingIcon->setPixmap(QFileIconProvider().icon(info).pixmap(QSize(48, 48)));
        m_loadingIcon->show();
        m_loadingName->setText(info.fileName());
        m_loadingFolder->setText(QDir::toNativeSeparators(info.absolutePath()));
        m_loadingFolder->show();
    } else {
        m_loadingIcon->hide();
        m_loadingName->setText(detail.isEmpty() ? what : detail);
        m_loadingFolder->hide();
    }
    setProgress(0, 0);
    m_pages->setCurrentWidget(m_loading);
}

void StartPanel::setProgress(int done, int total)
{
    m_stripe->setProgress(done, total);
    updateLoadingStatus();
}

void StartPanel::updateLoadingStatus()
{
    const int total = m_stripe->total();
    m_loadingStatus->setText(total > 0 ? QStringLiteral("%1  %2 %").arg(m_loadingWhat).arg(qRound(100.0 * m_stripe->done() / total))
                                       : m_loadingWhat);
}

void StartPanel::hideLoading()
{
    const bool wasLoading = isLoading();
    m_pages->setCurrentWidget(m_home);
    // Startseite nach dem Laden (z. B. Datei liess sich nicht öffnen): Vorlagen jetzt einlesen
    if (wasLoading && !m_scanned && isVisible())
        QTimer::singleShot(0, this, [this] {
            if (isVisible() && !isLoading() && !m_scanned)
                reloadTemplates();
        });
}

bool StartPanel::isLoading() const
{
    return m_pages->currentWidget() == m_loading;
}

void StartPanel::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    m_dropOverlay->setGeometry(rect());
}

void StartPanel::dragEnterEvent(QDragEnterEvent* event)
{
    if (isLoading() || localFiles(event->mimeData()).isEmpty())
        return;
    event->acceptProposedAction();
    m_dropOverlay->setGeometry(rect());
    m_dropOverlay->raise();
    m_dropOverlay->show();
}

void StartPanel::dragLeaveEvent(QDragLeaveEvent* event)
{
    QWidget::dragLeaveEvent(event);
    m_dropOverlay->hide();
}

void StartPanel::dropEvent(QDropEvent* event)
{
    m_dropOverlay->hide();
    const QList<QString> files = localFiles(event->mimeData());
    if (files.isEmpty() || isLoading())
        return;
    event->acceptProposedAction();
    // Erst nach dem Ablegen öffnen: Rückfragen und Fehlermeldungen nicht mitten im Ziehen des Systems
    QTimer::singleShot(0, this, [this, files] {
        for (const QString& path : files)
            emit fileRequested(path);
    });
}

} // namespace vek
