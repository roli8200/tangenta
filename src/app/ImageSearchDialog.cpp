#include "ImageSearchDialog.h"
#include "AiGenerate.h"
#include "Theme.h"

#include "Options.h"
#include "SimpleWidgets.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QMimeData>
#include <QTimer>
#include <QToolButton>
#include <QListWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPointer>
#include <QDesktopServices>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QPushButton>
#include <QShortcut>
#include <QStyledItemDelegate>
#include <QToolTip>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QTextLayout>
#include <QThread>
#include <QThreadPool>
#include <QVBoxLayout>

namespace vek {

using namespace imagesearch;

namespace {

constexpr int kTile = 140;

bool licensed(const QString& source)
{
    return source == QLatin1String("adobe") || source == QLatin1String("getty") || source == QLatin1String("istock");
}

constexpr int kPageRole = Qt::UserRole + 1;    // Seite beim Anbieter
constexpr int kTitleRole = Qt::UserRole + 2;   // Titel über dem Bild
constexpr int kLicenseRole = Qt::UserRole + 3; // Lizenz unter dem Bild
constexpr int kSourceRole = Qt::UserRole + 4;  // Archiv
constexpr int kStateRole = Qt::UserRole + 5;   // 0 frei, 1 Premium mit Abo, 2 lizenzpflichtig

// Kachel: Karte mit Titel oben, Bild, Lizenz und Archiv unten
constexpr int kPad = 8;

// Titel ohne Dateiendung (Commons-Titel sind Dateinamen)
QString displayTitle(const QString& title)
{
    static const QRegularExpression extension(QStringLiteral("\\.(jpe?g|png|tiff?|gif|webp|svg)$"),
                                              QRegularExpression::CaseInsensitiveOption);
    return title.simplified().remove(extension);
}

// Titel im Eintragstext (Tastatursuche, Barrierefreiheit): am Wortende gekürzt
QString shortTitle(const QString& title)
{
    QString t = displayTitle(title);
    constexpr int kMax = 46;
    if (t.length() <= kMax)
        return t;
    t.truncate(kMax);
    const int space = t.lastIndexOf(QLatin1Char(' '));
    if (space > kMax / 2)
        t.truncate(space);
    return t + QStringLiteral(" …");
}

// Globus: blaue Kugel mit hellem Gradnetz und weissem Rand (wie ein "Im Web öffnen"-Symbol)
void paintGlobe(QPainter& p, const QRectF& r, bool hover)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    // weicher Schatten und weisser Rand, damit er auf jedem Bild lesbar bleibt
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 50));
    p.drawEllipse(r.translated(0, 0.8));
    p.setBrush(Qt::white);
    p.drawEllipse(r);
    const QRectF g = r.adjusted(1.6, 1.6, -1.6, -1.6);
    QRadialGradient fill(g.topLeft() + QPointF(g.width() * 0.35, g.height() * 0.3), g.width() * 0.75);
    fill.setColorAt(0, hover ? QColor(0x6c, 0xb4, 0xff) : QColor(0x5a, 0xa6, 0xf0));
    fill.setColorAt(1, hover ? QColor(0x1d, 0x5f, 0xc4) : QColor(0x1a, 0x56, 0xa8));
    p.setBrush(fill);
    p.drawEllipse(g);
    p.setClipRegion(QRegion(g.toAlignedRect(), QRegion::Ellipse));
    p.setPen(QPen(QColor(255, 255, 255, 215), 0.9));
    p.setBrush(Qt::NoBrush);
    const QPointF c = g.center();
    p.drawEllipse(QRectF(c.x() - g.width() * 0.22, g.top(), g.width() * 0.44, g.height()));
    p.drawLine(QPointF(c.x(), g.top()), QPointF(c.x(), g.bottom()));
    p.drawLine(QPointF(g.left(), c.y()), QPointF(g.right(), c.y()));
    p.drawLine(QPointF(g.left(), g.top() + g.height() * 0.27), QPointF(g.right(), g.top() + g.height() * 0.27));
    p.drawLine(QPointF(g.left(), g.bottom() - g.height() * 0.27), QPointF(g.right(), g.bottom() - g.height() * 0.27));
    p.restore();
}

// Text auf höchstens zwei Zeilen umbrechen, die zweite bei Bedarf mit "…" gekürzt
QStringList twoLines(const QString& text, const QFont& font, int width)
{
    QStringList lines;
    const QFontMetrics fm(font);
    QTextLayout layout(text, font);
    layout.beginLayout();
    while (lines.size() < 2) {
        QTextLine line = layout.createLine();
        if (!line.isValid())
            break;
        line.setLineWidth(width);
        QString part = text.mid(line.textStart(), line.textLength());
        if (lines.size() == 1 && line.textStart() + line.textLength() < text.length())
            part = fm.elidedText(text.mid(line.textStart()), Qt::ElideRight, width);
        else if (fm.horizontalAdvance(part.trimmed()) > width) // ein einzelnes überlanges Wort
            part = fm.elidedText(part, Qt::ElideRight, width);
        lines << part.trimmed();
    }
    layout.endLayout();
    return lines;
}

// Einfacher Bildbetrachter: Bild passt sich dem Fenster an
class ImageViewer : public QDialog {
public:
    explicit ImageViewer(QWidget* parent)
        : QDialog(parent)
    {
        setObjectName(QStringLiteral("imageViewer")); // Hilfe: ohne Meta-Objekt heisst die Klasse zur Laufzeit QDialog
        auto* layout = new QVBoxLayout(this);
        picture = new QLabel(this);
        picture->setAlignment(Qt::AlignCenter);
        picture->setMinimumSize(200, 150);
        picture->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
        picture->setStyleSheet(QStringLiteral("background: #202020;"));
        layout->addWidget(picture, 1);
        info = new QLabel(this);
        info->setWordWrap(true);
        info->setTextInteractionFlags(Qt::TextSelectableByMouse);
        layout->addWidget(info);
        auto* row = new QHBoxLayout;
        previous = new QPushButton(QStringLiteral("◀"), this);
        previous->setToolTip(QCoreApplication::translate("vek::ImageSearchDialog", "Voriges Bild (Pfeil links)"));
        next = new QPushButton(QStringLiteral("▶"), this);
        next->setToolTip(QCoreApplication::translate("vek::ImageSearchDialog", "Nächstes Bild (Pfeil rechts)"));
        row->addWidget(previous);
        row->addWidget(next);
        row->addStretch(1);
        browser = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Im Browser öffnen"), this);
        insert = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Einfügen"), this);
        auto* close = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Schliessen"), this);
        row->addWidget(browser);
        row->addWidget(insert);
        row->addWidget(close);
        layout->addLayout(row);
        connect(close, &QPushButton::clicked, this, &QDialog::hide);
        resize(1000, 760);
    }

    void setImage(const QImage& image)
    {
        m_image = image;
        rescale();
    }
    const QImage& image() const { return m_image; }

    QLabel* picture = nullptr;
    QLabel* info = nullptr;
    QPushButton* previous = nullptr;
    QPushButton* next = nullptr;
    QPushButton* browser = nullptr;
    QPushButton* insert = nullptr;

protected:
    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key() == Qt::Key_Left)
            previous->click();
        else if (event->key() == Qt::Key_Right)
            next->click();
        else
            QDialog::keyPressEvent(event);
    }

    void resizeEvent(QResizeEvent* event) override
    {
        QDialog::resizeEvent(event);
        rescale();
    }

private:
    void rescale()
    {
        if (m_image.isNull()) {
            picture->setPixmap(QPixmap());
            return;
        }
        const qreal dpr = devicePixelRatioF();
        // Kleine Bilder (Symbole) nicht über das Doppelte aufblasen
        const QSize room = picture->size().boundedTo(m_image.size() * 2.0 / dpr) * dpr;
        QPixmap pm = QPixmap::fromImage(m_image.scaled(room, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        pm.setDevicePixelRatio(dpr);
        picture->setPixmap(pm);
    }

    QImage m_image;
};

} // namespace

// Kachel mit Globus oben rechts: Klick öffnet die Seite des Bildes beim Anbieter
class TileDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    std::function<void(const QUrl&)> open;
    mutable QHash<int, QRect> painted; // zuletzt gezeichnete Globen je Zeile (für Tests)
    int tile = 140;                    // Kachelgrösse (Bild)
    bool globeReleased = false;        // letzter Klick ging auf den Globus (kein Einfügen in «Einfach»)

    int cardWidth() const { return tile + 2 * kPad + 4; }
    int cardHeight() const { return tile + 112; }
    QRect card(const QStyleOptionViewItem& option) const { return option.rect.adjusted(2, 2, -2, -2); }

    QRect image(const QStyleOptionViewItem& option) const
    {
        const QRect c = card(option);
        const int titleHeight = 2 * QFontMetrics(titleFont(option)).lineSpacing();
        return QRect(c.center().x() - tile / 2 + 1, c.top() + kPad + titleHeight + 6, tile, tile);
    }

    QRect globe(const QStyleOptionViewItem& option, const QModelIndex&) const
    {
        const QRect img = image(option);
        return QRect(img.right() - 21, img.top() + 5, 16, 16);
    }

    static QFont titleFont(const QStyleOptionViewItem& option)
    {
        QFont f = option.font;
        f.setBold(true);
        return f;
    }

    QSize sizeHint(const QStyleOptionViewItem&, const QModelIndex&) const override { return {cardWidth(), cardHeight()}; }

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        const QPalette& pal = option.palette;
        const bool selected = option.state & QStyle::State_Selected;
        const bool hover = option.state & QStyle::State_MouseOver;
        const QRect c = card(option);
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        // Karte
        QColor background = pal.color(QPalette::Base);
        // Gewählt: zart getönt (im dunklen Schema dunkel getönt, sonst verschwänden Lizenz und Archiv auf hellem Blau)
        const QColor tint = theme::isDark() ? pal.color(QPalette::Highlight).darker(170) : pal.color(QPalette::Highlight).lighter(170);
        if (selected)
            background = QColor::fromRgbF(0.5 * background.redF() + 0.5 * tint.redF(), 0.5 * background.greenF() + 0.5 * tint.greenF(),
                                          0.5 * background.blueF() + 0.5 * tint.blueF());
        const QColor border = selected ? pal.color(QPalette::Highlight) : hover ? pal.color(QPalette::Mid) : pal.color(QPalette::Midlight).darker(112);
        painter->setPen(QPen(border, selected ? 2.0 : 1.0));
        painter->setBrush(background);
        painter->drawRoundedRect(QRectF(c).adjusted(0.5, 0.5, -0.5, -0.5), 7, 7);
        // Titel oben, zweizeilig
        const QFont bold = titleFont(option);
        const int textWidth = c.width() - 2 * kPad;
        painter->setFont(bold);
        painter->setPen(pal.color(QPalette::Text));
        const QStringList title = twoLines(index.data(kTitleRole).toString(), bold, textWidth);
        const int lineHeight = QFontMetrics(bold).lineSpacing();
        for (int i = 0; i < title.size(); ++i)
            painter->drawText(QRect(c.left() + kPad, c.top() + kPad + i * lineHeight, textWidth, lineHeight),
                              Qt::AlignHCenter | Qt::AlignVCenter, title.at(i));
        // Bild auf ruhigem Grund
        const QRect img = image(option);
        QPainterPath frame;
        frame.addRoundedRect(QRectF(img), 4, 4);
        painter->fillPath(frame, pal.color(QPalette::AlternateBase).darker(103));
        painter->save();
        painter->setClipPath(frame);
        const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
        icon.paint(painter, img, Qt::AlignCenter);
        painter->restore();
        // Lizenz und Archiv darunter
        QFont small = option.font;
        small.setPointSizeF(std::max(7.0, small.pointSizeF() - 1.0));
        const QFontMetrics fm(small);
        painter->setFont(small);
        const int state = index.data(kStateRole).toInt();
        const QColor licenseColor = theme::adapt(state == 2 ? QColor(0xb3, 0x26, 0x1e) : state == 1 ? QColor(0xa8, 0x62, 0x00) : QColor(0x2e, 0x7d, 0x32));
        int y = img.bottom() + 7;
        painter->setPen(licenseColor);
        painter->drawText(QRect(c.left() + kPad, y, textWidth, fm.lineSpacing()), Qt::AlignHCenter,
                          fm.elidedText(index.data(kLicenseRole).toString(), Qt::ElideRight, textWidth));
        y += fm.lineSpacing();
        painter->setPen(pal.color(QPalette::PlaceholderText));
        painter->drawText(QRect(c.left() + kPad, y, textWidth, fm.lineSpacing()), Qt::AlignHCenter,
                          fm.elidedText(index.data(kSourceRole).toString(), Qt::ElideRight, textWidth));
        painter->restore();
        if (index.data(kPageRole).toUrl().isValid()) {
            const QRect r = globe(option, index);
            painted.insert(index.row(), r);
            const QPoint mouse = option.widget ? option.widget->mapFromGlobal(QCursor::pos()) : QPoint(-1, -1);
            paintGlobe(*painter, r, hover && r.adjusted(-2, -2, 2, 2).contains(mouse));
        }
    }

    bool editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index) override
    {
        const QUrl page = index.data(kPageRole).toUrl();
        if (page.isValid() && (event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::MouseButtonDblClick ||
                               event->type() == QEvent::MouseButtonPress)) {
            const auto* mouse = static_cast<QMouseEvent*>(event);
            if (globe(option, index).adjusted(-2, -2, 2, 2).contains(mouse->position().toPoint())) {
                if (event->type() == QEvent::MouseButtonRelease && mouse->button() == Qt::LeftButton && open) {
                    globeReleased = true;
                    open(page);
                }
                return true; // weder auswählen noch Betrachter öffnen
            }
        }
        return QStyledItemDelegate::editorEvent(event, model, option, index);
    }

    bool helpEvent(QHelpEvent* event, QAbstractItemView* view, const QStyleOptionViewItem& option, const QModelIndex& index) override
    {
        if (index.data(kPageRole).toUrl().isValid() && globe(option, index).adjusted(-2, -2, 2, 2).contains(event->pos())) {
            QToolTip::showText(event->globalPos(), QCoreApplication::translate("vek::ImageSearchDialog", "Seite des Bildes im Browser öffnen"), view);
            return true;
        }
        return QStyledItemDelegate::helpEvent(event, view, option, index);
    }
};

namespace {

// Trefferliste; in der Seitenleiste lassen sich die Kacheln auf die Seite ziehen (dragFormat gesetzt)
class HitList : public QListWidget {
public:
    using QListWidget::QListWidget;
    QString dragFormat;

protected:
    void startDrag(Qt::DropActions supported) override
    {
        if (dragFormat.isEmpty()) {
            QListWidget::startDrag(supported);
            return;
        }
        QListWidgetItem* item = currentItem();
        if (!item)
            return;
        auto* mime = new QMimeData;
        mime->setData(dragFormat, QStringLiteral("photo:%1").arg(row(item)).toUtf8());
        simpledrag::start(this, mime, item->icon().pixmap(QSize(64, 64)));
    }
};

} // namespace

// --- ImageSearchPanel -----------------------------------------------------------------------------------------------

ImageSearchPanel::ImageSearchPanel(Layout layout, QWidget* parent)
    : QWidget(parent)
    , m_layoutKind(layout)
    , m_tile(layout == Layout::Compact ? 88 : kTile)
    , m_search(new ImageSearch(this))
    , m_decoder(new QThreadPool(this))
{
    const bool compact = layout == Layout::Compact;
    setObjectName(compact ? QStringLiteral("imageSearchCompact") : QStringLiteral("imageSearchPanel"));
    m_decoder->setMaxThreadCount(std::max(2, QThread::idealThreadCount() - 1));
    m_search->setKeys(keysFromOptions());

    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    if (compact)
        box->setSpacing(6);

    auto* top = new QHBoxLayout;
    m_term = new QLineEdit(this);
    m_term->setPlaceholderText(compact ? QCoreApplication::translate("vek::ImageSearchDialog", "Motiv, z.B. „See bei Nacht“") : QCoreApplication::translate("vek::ImageSearchDialog", "Motiv beschreiben, z.B. „Serverschrank“ oder „monitor“"));
    m_term->setClearButtonEnabled(true);
    top->addWidget(m_term, 1);
    m_kind = new QComboBox(this);
    m_kind->addItems({QCoreApplication::translate("vek::ImageSearchDialog", "Fotos und Symbole"), QCoreApplication::translate("vek::ImageSearchDialog", "Nur Fotos"), QCoreApplication::translate("vek::ImageSearchDialog", "Nur Symbole")});
    m_kind->setCurrentIndex(std::clamp(Options::instance().integer(QStringLiteral("global/imageSearch/kind")), 0, 2));
    if (!compact)
        top->addWidget(m_kind);
    auto* go = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Suchen"), this);
    go->setDefault(!compact);
    top->addWidget(go);
    box->addLayout(top);
    if (compact)
        box->addWidget(m_kind);

    // Quellen: ohne Schlüssel ausgegraut, der Hinweis sagt, woher er kommt. Kompakt: einklappbar unter «Quellen»
    QWidget* sourcesHost = this;
    QVBoxLayout* sourcesBox = box;
    if (compact) {
        auto* toggle = new QToolButton(this);
        toggle->setObjectName(QStringLiteral("imageSearchSourcesToggle"));
        toggle->setText(QCoreApplication::translate("vek::ImageSearchDialog", "Quellen und Lizenzen"));
        toggle->setCheckable(true);
        toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        toggle->setArrowType(Qt::RightArrow);
        toggle->setAutoRaise(true);
        box->addWidget(toggle);
        sourcesHost = new QWidget(this);
        sourcesHost->setObjectName(QStringLiteral("imageSearchSources"));
        sourcesBox = new QVBoxLayout(sourcesHost);
        sourcesBox->setContentsMargins(8, 0, 0, 0);
        sourcesHost->hide();
        box->addWidget(sourcesHost);
        connect(toggle, &QToolButton::toggled, this, [toggle, sourcesHost](bool on) {
            toggle->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
            sourcesHost->setVisible(on);
        });
    }
    auto* sourcesRow = new QGridLayout;
    int column = 0, line = 0;
    const int columns = compact ? 2 : 6;
    const QStringList ready = available(m_search->keys());
    for (const Source& s : sources()) {
        auto* sourceBox = new QCheckBox(s.name, sourcesHost);
        sourceBox->setChecked(ready.contains(s.key) && !licensed(s.key));
        sourceBox->setProperty("ready", ready.contains(s.key));
        sourceBox->setToolTip(s.hint + (ready.contains(s.key) ? QString() : QStringLiteral("\n") + QCoreApplication::translate("vek::ImageSearchDialog", "Kein Schlüssel hinterlegt: Optionen > Global > Bildersuche.")));
        m_sourceBoxes.insert(s.key, sourceBox);
        sourcesRow->addWidget(sourceBox, line, column);
        if (++column == columns) {
            column = 0;
            ++line;
        }
    }
    sourcesBox->addLayout(sourcesRow);

    auto* options = new QHBoxLayout;
    m_onlyFree = new QCheckBox(QCoreApplication::translate("vek::ImageSearchDialog", "nur frei verwendbare"), sourcesHost);
    m_onlyFree->setChecked(Options::instance().flag(QStringLiteral("global/imageSearch/onlyFree")));
    m_onlyFree->setToolTip(QCoreApplication::translate("vek::ImageSearchDialog", "Ohne Häkchen erscheinen auch Vorschauen von Getty, iStock, Adobe Stock und Premium-Treffer: "
                              "zum Finden eines Motivs, einfügen lassen sie sich nicht."));
    options->addWidget(m_onlyFree);
    options->addStretch(1);
    auto* keys = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Schlüssel …"), sourcesHost);
    keys->setToolTip(QCoreApplication::translate("vek::ImageSearchDialog", "API-Schlüssel der Archive (Optionen > Global > Bildersuche)"));
    options->addWidget(keys);
    sourcesBox->addLayout(options);

    m_complaints = new QLabel(this);
    m_complaints->setWordWrap(true);
    m_complaints->setStyleSheet(QStringLiteral("color: %1;").arg(theme::hex(theme::Ui::Warning)));
    m_complaints->hide();
    box->addWidget(m_complaints);

    // Anzeige eingrenzen: nur Treffer bestimmter Archive zeigen (ändert die Suche nicht)
    m_viewRow = new QWidget(this);
    if (compact)
        m_viewLayout = new FlowLayout(m_viewRow, 4);
    else
        m_viewLayout = new QHBoxLayout(m_viewRow);
    m_viewLayout->setContentsMargins(0, 0, 0, 0);
    m_viewLayout->addWidget(new QLabel(QCoreApplication::translate("vek::ImageSearchDialog", "Anzeigen:"), m_viewRow));
    m_viewAll = new QCheckBox(QCoreApplication::translate("vek::ImageSearchDialog", "Alle"), m_viewRow);
    m_viewAll->setChecked(true);
    m_viewLayout->addWidget(m_viewAll);
    if (auto* row = qobject_cast<QHBoxLayout*>(m_viewLayout))
        row->addStretch(1);
    m_viewRow->hide();
    box->addWidget(m_viewRow);
    connect(m_viewAll, &QCheckBox::clicked, this, [this](bool on) {
        // Teilweise gewählt + Klick = alle
        if (m_viewAll->checkState() == Qt::PartiallyChecked)
            on = true;
        for (QCheckBox* view : std::as_const(m_viewBoxes)) {
            const QSignalBlocker block(view);
            view->setChecked(on);
        }
        updateViewAll();
        filter();
    });

    m_list = new HitList(this);
    m_list->setViewMode(QListView::IconMode);
    m_list->setIconSize(QSize(m_tile, m_tile));
    m_delegate = new TileDelegate(m_list);
    m_delegate->tile = m_tile;
    m_list->setGridSize(QSize(m_delegate->cardWidth() + (compact ? 4 : 8), m_delegate->cardHeight() + (compact ? 4 : 8)));
    m_list->setSpacing(compact ? 2 : 4);
    m_list->viewport()->setAttribute(Qt::WA_Hover);
    m_list->setMouseTracking(true);
    m_delegate->open = [this](const QUrl& url) { m_openUrl(url); };
    m_list->setItemDelegate(m_delegate);
    m_openUrl = [](const QUrl& url) { QDesktopServices::openUrl(url); };
    m_list->setResizeMode(QListView::Adjust);
    m_list->setMovement(QListView::Static);
    m_list->setWordWrap(true);
    m_list->setUniformItemSizes(true);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    if (compact) {
        m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        // darf auf eine halbe Kachel schrumpfen (Register «Bildersuche» bei 768 Pixel Höhe: sonst überlappen sich die Teile)
        m_list->setMinimumHeight(m_delegate->cardHeight() / 2);
    }
    box->addWidget(m_list, 1);

    m_details = new QLabel(this);
    m_details->setWordWrap(true);
    m_details->setTextFormat(Qt::RichText);
    m_details->setOpenExternalLinks(true);
    m_details->setMinimumHeight(compact ? 0 : 48);
    if (compact)
        m_details->setStyleSheet(QStringLiteral("font-size: 11px;"));
    box->addWidget(m_details);

    m_bottom = new QHBoxLayout;
    m_more = new QPushButton(QCoreApplication::translate("vek::ImageSearchDialog", "Mehr laden"), this);
    m_more->setEnabled(false);
    m_bottom->addWidget(m_more);
    m_bottom->addStretch(1);
    // Welche Fassung eingefügt wird: Original, kleinere Stufen, SVG/PNG bei Symbolen
    m_sizeLabel = new QLabel(QCoreApplication::translate("vek::ImageSearchDialog", "Auflösung:"), this);
    m_size = new QComboBox(this);
    m_size->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_size->setToolTip(QCoreApplication::translate("vek::ImageSearchDialog", "Welche Fassung eingefügt wird. Das Original ist die beste, aber auch die grösste Datei."));
    m_sizeLabel->setBuddy(m_size);
    if (compact) {
        // eine Zeile: Mehr laden, Auflösung
        m_size->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        m_size->setMinimumContentsLength(8);
        m_bottom->addWidget(m_sizeLabel);
        m_bottom->addWidget(m_size, 2);
        box->addLayout(m_bottom);
    } else {
        m_bottom->addWidget(m_sizeLabel);
        m_bottom->addWidget(m_size);
        box->addLayout(m_bottom);
    }

    connect(go, &QPushButton::clicked, this, [this] { search(false); });
    connect(m_term, &QLineEdit::returnPressed, this, [this] { search(false); });
    connect(m_more, &QPushButton::clicked, this, [this] { search(true); });
    connect(m_kind, &QComboBox::currentIndexChanged, this, [this](int kind) {
        Options::instance().set(QStringLiteral("global/imageSearch/kind"), kind);
        updateSources();
        filter();
    });
    connect(m_onlyFree, &QCheckBox::toggled, this, [this](bool on) {
        Options::instance().set(QStringLiteral("global/imageSearch/onlyFree"), on);
        updateSources();
        filter();
    });
    connect(keys, &QPushButton::clicked, this, [this] {
        emit optionsRequested();
        // Neue Schlüssel gleich benutzen
        m_search->setKeys(keysFromOptions());
        const QStringList now = available(m_search->keys());
        for (auto it = m_sourceBoxes.begin(); it != m_sourceBoxes.end(); ++it) {
            const bool isReady = now.contains(it.key());
            if (isReady && !it.value()->property("ready").toBool())
                it.value()->setChecked(!licensed(it.key()));
            it.value()->setProperty("ready", isReady);
        }
        updateSources();
    });
    connect(m_list, &QListWidget::currentRowChanged, this, &ImageSearchPanel::updateDetails);
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        if (std::exchange(m_delegate->globeReleased, false))
            return; // Globus: Seite beim Anbieter, nicht einfügen
        emit hitClicked(m_list->row(item));
    });
    // Unten angekommen: nächste Seite aller Quellen nachladen (wie auf den Plattformen)
    connect(m_list->verticalScrollBar(), &QScrollBar::valueChanged, this, [this](int value) {
        if (value > 0 && value >= m_list->verticalScrollBar()->maximum() && m_more->isEnabled() && !m_busy)
            search(true);
    });
    // Doppelklick oder Leertaste: Bild gross ansehen (Einfügen dort oder mit dem Knopf)
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) { showViewer(m_list->row(item)); });
    auto* space = new QShortcut(QKeySequence(Qt::Key_Space), m_list, [this] { showViewer(m_list->currentRow()); });
    space->setContext(Qt::WidgetShortcut);
    connect(m_search, &ImageSearch::arrived, this, [this](const QList<Hit>& hits) {
        showResults(hits, {}, !m_fresh);
        m_fresh = false;
    });
    connect(m_search, &ImageSearch::finished, this, [this](const QList<Hit>& hits, const QStringList& complaints) {
        m_list->viewport()->unsetCursor();
        m_busy = false;
        if (m_fresh) // keine Quelle hat geantwortet
            showResults({}, complaints);
        m_fresh = false;
        m_complaints->setText(complaints.join(QLatin1Char('\n')));
        m_complaints->setVisible(!complaints.isEmpty());
        m_more->setEnabled(!hits.isEmpty());
        if (visibleCount() == 0)
            showNoHits();
    });

    updateSources();
    updateDetails();
}

ImageSearchPanel::~ImageSearchPanel()
{
    // Sauber beenden: keine Abrufe und keine Rückmeldungen mehr, Hintergrundarbeit abwarten
    ++m_generation;
    m_search->cancel();
    m_decoder->clear();
    m_decoder->waitForDone();
}

QIcon ImageSearchPanel::placeholder(const QString& text) const
{
    QPixmap pm(m_tile, m_tile);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setPen(theme::pick(QColor(0x90, 0x90, 0x90), QColor(0x9b, 0xa0, 0xa8)));
    p.drawText(pm.rect(), Qt::AlignCenter | Qt::TextWordWrap, text);
    return QIcon(pm);
}

void ImageSearchPanel::updateSources()
{
    const int kind = m_kind->currentIndex();
    for (auto it = m_sourceBoxes.begin(); it != m_sourceBoxes.end(); ++it) {
        const Source* s = source(it.key());
        const bool kindOk = kind == 0 || (kind == 1) == (s->kind == Kind::Photo);
        const bool freeOk = !m_onlyFree->isChecked() || !licensed(it.key());
        it.value()->setEnabled(it.value()->property("ready").toBool() && kindOk && freeOk);
    }
}

QStringList ImageSearchPanel::checkedSources() const
{
    QStringList out;
    for (const Source& s : sources()) {
        const QCheckBox* sourceBox = m_sourceBoxes.value(s.key);
        if (sourceBox && sourceBox->isEnabled() && sourceBox->isChecked())
            out << s.key;
    }
    return out;
}

void ImageSearchPanel::setTerm(const QString& term)
{
    m_term->setText(term);
}

QString ImageSearchPanel::term() const
{
    return m_term->text();
}

void ImageSearchPanel::search(bool more)
{
    const QString term = more ? m_lastTerm : m_term->text().trimmed();
    if (term.isEmpty())
        return;
    const QStringList wanted = checkedSources();
    if (wanted.isEmpty()) {
        showResults({}, {QCoreApplication::translate("vek::ImageSearchDialog", "Keine Quelle gewählt.")});
        return;
    }
    m_lastTerm = term;
    m_page = more ? m_page + 1 : 1;
    m_fresh = !more;
    // Nur im Dialog: eine abgelöste Suche oder ein geschlossener Dialog kann sie nicht stehen lassen
    m_list->viewport()->setCursor(Qt::BusyCursor);
    m_more->setEnabled(false);
    m_busy = true;
    m_search->search(term, wanted, m_page);
}

void ImageSearchPanel::showResults(const QList<Hit>& hits, const QStringList& complaints, bool append)
{
    delete findChild<QWidget*>(QStringLiteral("simpleAiSuggestion")); // Vorschlag ohne Treffer (showNoHits)
    if (!append) {
        m_hits.clear();
        m_list->clear();
        ++m_generation; // Vorschaubilder der alten Suche verwerfen
        m_delegate->painted.clear();
        qDeleteAll(m_viewBoxes);
        m_viewBoxes.clear();
        m_viewAll->setChecked(true);
    }
    m_complaints->setText(complaints.join(QLatin1Char('\n')));
    m_complaints->setVisible(!complaints.isEmpty());
    for (const Hit& h : hits) {
        const int index = int(m_hits.size());
        m_hits << h;
        const Source* s = source(h.source);
        const QString title = shortTitle(h.title);
        const QString label = (title.isEmpty() ? QString() : title + QLatin1Char('\n')) + (s ? s->name : h.source) + QLatin1Char('\n') +
                              (h.freeToUse ? h.license : h.subscription ? QCoreApplication::translate("vek::ImageSearchDialog", "Premium (Abo)") : QCoreApplication::translate("vek::ImageSearchDialog", "kostenpflichtig"));
        auto* item = new QListWidgetItem(placeholder(QCoreApplication::translate("vek::ImageSearchDialog", "lädt …")), label, m_list);
        item->setData(Qt::UserRole, index);
        item->setData(kTitleRole, displayTitle(h.title));
        item->setData(kLicenseRole, h.freeToUse ? h.license : h.subscription ? QCoreApplication::translate("vek::ImageSearchDialog", "Premium (Abo)") : QCoreApplication::translate("vek::ImageSearchDialog", "kostenpflichtig"));
        item->setData(kSourceRole, s ? s->name : h.source);
        item->setData(kStateRole, h.freeToUse ? 0 : h.subscription ? 1 : 2);
        if (h.page.isValid() && !h.page.isEmpty())
            item->setData(kPageRole, h.page);
        item->setToolTip(QStringLiteral("%1\n%2: %3\n%4: %5\n%6").arg(h.title, QCoreApplication::translate("vek::ImageSearchDialog", "Urheber"), h.author, QCoreApplication::translate("vek::ImageSearchDialog", "Lizenz"), h.license, h.condition));
        loadPreview(index);
    }
    updateViewBoxes();
    m_more->setEnabled(!hits.isEmpty() && !m_busy);
    filter();
    if (visibleCount() == 0 && !m_lastTerm.isEmpty())
        showNoHits();
}

void ImageSearchPanel::showNoHits()
{
    m_details->setText(QCoreApplication::translate("vek::ImageSearchDialog", "Keine Treffer.") +
                           (m_onlyFree->isChecked() ? QLatin1Char(' ') + QCoreApplication::translate("vek::ImageSearchDialog", "Vielleicht hilft es, „nur frei verwendbare“ abzuschalten.") : QString()) +
                           QLatin1Char(' ') + QCoreApplication::translate("vek::ImageSearchDialog", "Englische Begriffe bringen oft mehr Treffer."));
    // Im Hauptfenster (Register «Bildersuche» in «Einfach»): das Motiv von der KI malen lassen (AiGenerate.h)
    delete findChild<QWidget*>(QStringLiteral("simpleAiSuggestion"));
    auto* box = qobject_cast<QBoxLayout*>(layout());
    if (box && box->indexOf(m_details) >= 0 && window()->findChild<QAction*>(QLatin1String(aigen::kActionName)))
        box->insertWidget(box->indexOf(m_details) + 1, aigen::searchSuggestion(m_lastTerm, this));
}

void ImageSearchPanel::showComplaint(const QString& text)
{
    m_complaints->setText(text);
    m_complaints->setVisible(!text.isEmpty());
}

void ImageSearchPanel::loadPreview(int index, bool fallback)
{
    const QUrl url = fallback ? m_hits.at(index).fallbackPreview : m_hits.at(index).preview;
    if (!url.isValid() || url.isEmpty())
        return;
    const int generation = m_generation;
    const int side = m_tile;
    m_search->fetch(url, [this, index, generation, fallback, side](const QByteArray& data) {
        if (generation != m_generation)
            return;
        const QUrl second = m_hits.at(index).fallbackPreview;
        if (data.isEmpty() && !fallback && second.isValid() && !second.isEmpty()) {
            loadPreview(index, true);
            return;
        }
        // Dekodieren und Verkleinern (Fotos bis 1600 Pixel) in einem Hintergrund-Thread
        QPointer<ImageSearchPanel> self(this);
        m_decoder->start([self, index, generation, data, side] {
            const QImage image = QImage::fromData(data);
            QImage tile;
            if (!image.isNull()) {
                tile = QImage(side, side, QImage::Format_ARGB32_Premultiplied);
                tile.fill(Qt::transparent);
                QPainter p(&tile);
                const QImage scaled = image.scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                p.drawImage((side - scaled.width()) / 2, (side - scaled.height()) / 2, scaled);
            }
            if (!self)
                return;
            QMetaObject::invokeMethod(self.data(), [self, index, generation, tile] {
                if (self && generation == self->m_generation)
                    self->setPreview(index, tile);
            }, Qt::QueuedConnection);
        });
    });
}

void ImageSearchPanel::setPreview(int index, const QImage& tile)
{
    for (int row = 0; row < m_list->count(); ++row) {
        QListWidgetItem* item = m_list->item(row);
        if (item->data(Qt::UserRole).toInt() == index)
            item->setIcon(tile.isNull() ? placeholder(QCoreApplication::translate("vek::ImageSearchDialog", "keine Vorschau")) : QIcon(QPixmap::fromImage(tile)));
    }
}

void ImageSearchPanel::updateViewBoxes()
{
    QHash<QString, int> counts;
    for (const Hit& h : std::as_const(m_hits))
        ++counts[h.source];
    for (const Source& s : sources()) {
        if (!counts.contains(s.key))
            continue;
        QCheckBox* view = m_viewBoxes.value(s.key);
        if (!view) {
            view = new QCheckBox(m_viewRow);
            view->setChecked(m_viewAll->checkState() != Qt::Unchecked);
            connect(view, &QCheckBox::toggled, this, [this] {
                updateViewAll();
                filter();
            });
            // In der Reihenfolge der Quellen, nach "Anzeigen:" und "Alle"
            int position = 2;
            for (const Source& o : sources()) {
                if (o.key == s.key)
                    break;
                if (m_viewBoxes.contains(o.key))
                    ++position;
            }
            m_viewBoxes.insert(s.key, view);
            if (auto* row = qobject_cast<QHBoxLayout*>(m_viewLayout))
                row->insertWidget(position, view);
            else
                static_cast<FlowLayout*>(m_viewLayout)->insertWidget(position, view);
        }
        view->setText(QStringLiteral("%1 (%2)").arg(s.name).arg(counts.value(s.key)));
    }
    m_viewRow->setVisible(!m_viewBoxes.isEmpty());
    updateViewAll();
}

void ImageSearchPanel::updateViewAll()
{
    int on = 0;
    for (const QCheckBox* view : std::as_const(m_viewBoxes))
        on += view->isChecked() ? 1 : 0;
    const int all = int(m_viewBoxes.size());
    const QSignalBlocker block(m_viewAll);
    m_viewAll->setTristate(on > 0 && on < all);
    m_viewAll->setCheckState(on == all ? Qt::Checked : on == 0 ? Qt::Unchecked : Qt::PartiallyChecked);
}

void ImageSearchPanel::showSources(const QStringList& shown)
{
    for (auto it = m_viewBoxes.begin(); it != m_viewBoxes.end(); ++it) {
        const QSignalBlocker block(it.value());
        it.value()->setChecked(shown.contains(it.key()));
    }
    updateViewAll();
    filter();
}

void ImageSearchPanel::filter()
{
    const int kind = m_kind->currentIndex();
    for (int row = 0; row < m_list->count(); ++row) {
        QListWidgetItem* item = m_list->item(row);
        const Hit& h = m_hits.at(item->data(Qt::UserRole).toInt());
        const Source* s = source(h.source);
        const bool kindOk = kind == 0 || (kind == 1) == (s && s->kind == Kind::Photo);
        const QCheckBox* view = m_viewBoxes.value(h.source);
        const bool shown = !view || view->isChecked();
        item->setHidden(!kindOk || !shown || (m_onlyFree->isChecked() && !h.freeToUse));
    }
    updateDetails();
}

int ImageSearchPanel::visibleCount() const
{
    int n = 0;
    for (int row = 0; row < m_list->count(); ++row)
        n += m_list->item(row)->isHidden() ? 0 : 1;
    return n;
}

const Hit* ImageSearchPanel::hitAt(int row) const
{
    if (row < 0 || row >= m_list->count())
        return nullptr;
    return &m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt());
}

bool ImageSearchPanel::canInsert(int row) const
{
    if (row < 0 || row >= m_list->count() || m_list->item(row)->isHidden())
        return false;
    return insertable(m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt()));
}

void ImageSearchPanel::updateDetails()
{
    const int row = m_list->currentRow();
    emit insertableChanged(canInsert(row));
    m_size->clear();
    m_size->setEnabled(canInsert(row));
    m_sizeLabel->setEnabled(canInsert(row));
    if (canInsert(row))
        for (const Size& s : choices(m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt())))
            m_size->addItem(sizeLabel(s));
    if (row < 0 || m_list->item(row)->isHidden()) {
        m_details->setText(m_hits.isEmpty() ? QCoreApplication::translate("vek::ImageSearchDialog", "Beschreiben Sie das Motiv, nicht den Zweck. Zwei bis drei Wörter genügen.") : QString());
        return;
    }
    const Hit& h = m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt());
    const Source* s = source(h.source);
    QString text = QStringLiteral("<b>%1</b><br>").arg(h.title.toHtmlEscaped());
    text += QCoreApplication::translate("vek::ImageSearchDialog", "%1 · Urheber: %2 · Lizenz: %3").arg((s ? s->name : h.source).toHtmlEscaped(), h.author.toHtmlEscaped(), h.license.toHtmlEscaped());
    if (h.width > 0)
        text += QStringLiteral(" · %1 × %2").arg(h.width).arg(h.height);
    if (h.vector)
        text += QStringLiteral(" · ") + QCoreApplication::translate("vek::ImageSearchDialog", "als Vektor (SVG)");
    text += QStringLiteral("<br>") + h.condition.toHtmlEscaped();
    if (!h.sizeNote.isEmpty())
        text += QLatin1Char(' ') + h.sizeNote.toHtmlEscaped();
    if (h.page.isValid() && !h.page.isEmpty())
        text += QStringLiteral(" <a href=\"%1\">%2</a>").arg(h.page.toString(QUrl::FullyEncoded).toHtmlEscaped(), QCoreApplication::translate("vek::ImageSearchDialog", "Seite beim Anbieter"));
    m_details->setText(text);
}

void ImageSearchPanel::setUrlOpener(std::function<void(const QUrl&)> open)
{
    m_openUrl = std::move(open);
}

QRect ImageSearchPanel::globeRect(int row) const
{
    return m_delegate->painted.value(row);
}

void ImageSearchPanel::setDragFormat(const QString& mimeFormat)
{
    static_cast<HitList*>(m_list)->dragFormat = mimeFormat;
    m_list->setDragEnabled(!mimeFormat.isEmpty());
    m_list->setDragDropMode(mimeFormat.isEmpty() ? QAbstractItemView::NoDragDrop : QAbstractItemView::DragOnly);
}

QDialog* ImageSearchPanel::showViewer(int row)
{
    if (row < 0 || row >= m_list->count() || m_list->item(row)->isHidden())
        return nullptr;
    auto* viewer = static_cast<ImageViewer*>(m_viewer);
    if (!viewer) {
        viewer = new ImageViewer(this);
        m_viewer = viewer;
        // Nächstes/voriges sichtbares Bild
        auto step = [this](int direction) {
            for (int r = m_viewerRow + direction; r >= 0 && r < m_list->count(); r += direction)
                if (!m_list->item(r)->isHidden()) {
                    m_list->setCurrentRow(r);
                    showViewer(r);
                    return;
                }
        };
        connect(viewer->previous, &QPushButton::clicked, this, [step] { step(-1); });
        connect(viewer->next, &QPushButton::clicked, this, [step] { step(1); });
        connect(viewer->browser, &QPushButton::clicked, this, [this] {
            const QUrl page = m_hits.at(m_list->item(m_viewerRow)->data(Qt::UserRole).toInt()).page;
            if (page.isValid())
                m_openUrl(page);
        });
        connect(viewer->insert, &QPushButton::clicked, this, [this, viewer] {
            viewer->hide();
            m_list->setCurrentRow(m_viewerRow);
            insertCurrent();
        });
    }
    m_viewerRow = row;
    QListWidgetItem* item = m_list->item(row);
    const Hit& h = m_hits.at(item->data(Qt::UserRole).toInt());
    const Source* s = source(h.source);
    viewer->setWindowTitle(h.title.isEmpty() ? QCoreApplication::translate("vek::ImageSearchDialog", "Bild") : h.title.left(120));
    QString info = QStringLiteral("<b>%1</b><br>").arg(h.title.toHtmlEscaped());
    info += QCoreApplication::translate("vek::ImageSearchDialog", "%1 · Urheber: %2 · Lizenz: %3").arg((s ? s->name : h.source).toHtmlEscaped(), h.author.toHtmlEscaped(), h.license.toHtmlEscaped());
    if (h.width > 0)
        info += QStringLiteral(" · %1 × %2").arg(h.width).arg(h.height);
    viewer->info->setText(info);
    viewer->browser->setEnabled(h.page.isValid() && !h.page.isEmpty());
    viewer->insert->setEnabled(canInsert(row));
    // Sofort die Kachel zeigen, dann das grössere Bild nachladen
    viewer->setImage(item->icon().pixmap(m_tile, m_tile).toImage());
    const int token = ++m_viewerToken;
    QPointer<ImageViewer> target(viewer);
    m_search->fetch(viewUrl(h), [this, target, token](const QByteArray& data) {
        if (!target || token != m_viewerToken)
            return;
        const QImage image = QImage::fromData(data);
        if (!image.isNull())
            target->setImage(image);
    });
    viewer->show();
    viewer->raise();
    viewer->activateWindow();
    return viewer;
}

void ImageSearchPanel::download(int row, std::function<void(const Hit&, const QByteArray&)> done)
{
    if (!canInsert(row))
        return;
    const Hit hit = m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt());
    const int size = row == m_list->currentRow() ? std::max(0, m_size->currentIndex()) : 0;
    setCursor(Qt::WaitCursor);
    QPointer<ImageSearchPanel> self(this);
    m_search->download(hit, [self, hit, done](const QByteArray& data, const QString& error) {
        if (!self)
            return;
        self->unsetCursor();
        if (data.isEmpty()) {
            self->showComplaint(error.isEmpty() ? QCoreApplication::translate("vek::ImageSearchDialog", "Das Bild liess sich nicht herunterladen.") : error);
            return;
        }
        done(hit, data);
    }, size);
}

void ImageSearchPanel::insertCurrent()
{
    const int row = m_list->currentRow();
    if (!canInsert(row))
        return;
    const Hit hit = m_hits.at(m_list->item(row)->data(Qt::UserRole).toInt());
    setCursor(Qt::WaitCursor);
    emit insertableChanged(false);
    const int size = std::max(0, m_size->currentIndex());
    QPointer<ImageSearchPanel> self(this);
    m_search->download(hit, [self, hit](const QByteArray& data, const QString& error) {
        if (!self)
            return;
        self->unsetCursor();
        emit self->insertableChanged(true);
        if (data.isEmpty()) {
            self->showComplaint(error.isEmpty() ? QCoreApplication::translate("vek::ImageSearchDialog", "Das Bild liess sich nicht herunterladen.") : error);
            return;
        }
        emit self->downloaded(hit, data);
    }, size);
}

// --- ImageSearchDialog ----------------------------------------------------------------------------------------------

ImageSearchDialog::ImageSearchDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Bildersuche"));
    auto* layout = new QVBoxLayout(this);
    m_panel = new ImageSearchPanel(ImageSearchPanel::Layout::Dialog, this);
    layout->addWidget(m_panel);
    auto* buttons = new QDialogButtonBox(this);
    m_insert = buttons->addButton(tr("Einfügen"), QDialogButtonBox::AcceptRole);
    m_insert->setEnabled(false);
    buttons->addButton(QDialogButtonBox::Cancel);
    m_panel->bottomRow()->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, m_panel, &ImageSearchPanel::insertCurrent);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_panel, &ImageSearchPanel::insertableChanged, m_insert, &QPushButton::setEnabled);
    connect(m_panel, &ImageSearchPanel::optionsRequested, this, &ImageSearchDialog::optionsRequested);
    connect(m_panel, &ImageSearchPanel::downloaded, this, [this](const imagesearch::Hit& hit, const QByteArray& data) {
        m_hit = hit;
        m_data = data;
        accept();
    });
    resize(1000, 720);
}

ImageSearchDialog::~ImageSearchDialog() = default;

void ImageSearchDialog::keyPressEvent(QKeyEvent* event)
{
    // Ohne Fenstermanager oder nach einem Klick in die Liste hat die Vorschau keinen Fokus: Escape kommt hier an
    if (event->key() == Qt::Key_Escape && viewer() && viewer()->isVisible()) {
        viewer()->hide();
        event->accept();
        return;
    }
    QDialog::keyPressEvent(event);
}

} // namespace vek
