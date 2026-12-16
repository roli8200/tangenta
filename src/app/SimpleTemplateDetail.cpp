// Detailansicht einer Vorlage im Register «Vorlagen» (ROKA 15.12.2026)
#include "SimpleTemplateDetail.h"

#include "DocumentIO.h"
#include "Icons.h"
#include "PageFormats.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleUsage.h"
#include "TemplatePages.h"
#include "Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollBar>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek::simple {

namespace {

constexpr int kPageRole = Qt::UserRole + 10;
constexpr int kSimilarRole = Qt::UserRole + 11;
constexpr QSize kPageIcon(64, 86);

// Seite als kleines Bild mit Rand (Seitenwahl)
QIcon pageIcon(const QImage& img, const QSize& box)
{
    QPixmap pm(box);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    const QSize fit = img.isNull() ? QSize(box.width() * 3 / 4, box.height() - 4) : img.size().scaled(box - QSize(4, 4), Qt::KeepAspectRatio);
    const QRect r((box.width() - fit.width()) / 2, (box.height() - fit.height()) / 2, fit.width(), fit.height());
    p.fillRect(r.translated(1, 2), QColor(0, 0, 0, 40));
    if (img.isNull())
        p.fillRect(r, QColor(248, 248, 248));
    else
        p.drawImage(r, img);
    p.setPen(QColor(200, 200, 200));
    p.drawRect(r.adjusted(0, 0, -1, -1));
    p.end();
    QIcon ic;
    ic.addPixmap(pm, QIcon::Normal);
    ic.addPixmap(pm, QIcon::Selected);
    return ic;
}

QPixmap starPixmap(bool on)
{
    QPixmap pm(QSize(26, 26) * 2);
    pm.setDevicePixelRatio(2.0);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    paintFavoriteStar(p, QRectF(1, 1, 24, 24), on);
    return pm;
}

} // namespace

TemplateDetail::TemplateDetail(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleTemplateDetail"));
    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(8);
    // Kopf: zurück, Stern
    auto* head = new QHBoxLayout;
    head->setContentsMargins(0, 0, 0, 0);
    m_back = new QToolButton(this);
    m_back->setObjectName(QStringLiteral("simpleTemplateDetailBack"));
    m_back->setText(SimpleSidebar::tr("‹ Vorlagen"));
    m_back->setToolTip(SimpleSidebar::tr("Zurück zur Liste der Vorlagen"));
    m_back->setCursor(Qt::PointingHandCursor);
    connect(m_back, &QToolButton::clicked, this, &TemplateDetail::backRequested);
    head->addWidget(m_back);
    head->addStretch(1);
    m_star = new QToolButton(this);
    m_star->setObjectName(QStringLiteral("simpleTemplateDetailStar"));
    m_star->setAutoRaise(true);
    m_star->setIconSize(QSize(24, 24));
    m_star->setCursor(Qt::PointingHandCursor);
    connect(m_star, &QToolButton::clicked, this, [this] {
        Usage::instance().toggleFavorite(QStringLiteral("vorlagen"), m_info.path);
        updateStar();
    });
    head->addWidget(m_star);
    box->addLayout(head);
    m_title = new QLabel(this);
    m_title->setObjectName(QStringLiteral("simpleTemplateDetailTitle"));
    m_title->setWordWrap(true);
    QFont f = m_title->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() * 1.15);
    m_title->setFont(f);
    box->addWidget(m_title);
    m_meta = new QLabel(this);
    m_meta->setWordWrap(true);
    theme::bind(m_meta, [this] { m_meta->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    box->addWidget(m_meta);
    m_preview = new QLabel(this);
    m_preview->setObjectName(QStringLiteral("simpleTemplateDetailPreview"));
    m_preview->setAlignment(Qt::AlignCenter);
    m_preview->setMinimumHeight(120);
    box->addWidget(m_preview);
    m_pagesLabel = sectionLabel(SimpleSidebar::tr("Seiten"), this);
    box->addWidget(m_pagesLabel);
    m_pageList = new QListWidget(this);
    m_pageList->setObjectName(QStringLiteral("simpleTemplateDetailPages"));
    m_pageList->setViewMode(QListView::IconMode);
    m_pageList->setIconSize(kPageIcon);
    m_pageList->setGridSize(QSize(kPageIcon.width() + 14, kPageIcon.height() + 26));
    m_pageList->setResizeMode(QListView::Adjust);
    m_pageList->setMovement(QListView::Static);
    m_pageList->setUniformItemSizes(true);
    // Eine Reihe, waagrecht zu blättern: die Befehle bleiben auch bei zwölf Seiten gleich nah
    m_pageList->setFlow(QListView::LeftToRight);
    m_pageList->setWrapping(false);
    m_pageList->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_pageList->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_pageList->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_pageList->setFrameShape(QFrame::NoFrame);
    m_pageList->setCursor(Qt::PointingHandCursor);
    m_pageList->setStyleSheet(QStringLiteral("QListWidget { background: transparent; }"));
    connect(m_pageList, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) { selectPage(item->data(kPageRole).toInt()); });
    box->addWidget(m_pageList);
    // Befehle (Reihenfolge wie Action)
    struct Spec {
        const char* object;
        const char* icon;
    };
    const Spec specs[] = {{"simpleTemplateDetailThisPage", "page-current"},
                          {"simpleTemplateDetailNewPage", "page-insert"},
                          {"simpleTemplateDetailNewPagesAll", "pages-multi"},
                          {"simpleTemplateDetailReplaceAll", "pages-all"},
                          {"simpleTemplateDetailNewDocument", "doc-new"}};
    for (int a = 0; a < int(std::size(specs)); ++a) {
        QPushButton* b = bigButton(QStringLiteral(" "), QString(), icon(QString::fromLatin1(specs[a].icon)), this);
        b->setObjectName(QString::fromLatin1(specs[a].object));
        connect(b, &QPushButton::clicked, this, [this, a] {
            emit actionRequested(m_info.path, Action(a), m_page);
        });
        box->addWidget(b);
        m_buttons << b;
    }
    m_similarLabel = sectionLabel(SimpleSidebar::tr("Ähnliche Vorlagen"), this);
    box->addWidget(m_similarLabel);
    m_similar = templateTileList(this, QStringLiteral("simpleTemplateDetailSimilar"));
    connect(m_similar, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        emit templateRequested(item->data(kSimilarRole).toString());
    });
    box->addWidget(m_similar);
    box->addStretch(1);
    m_previewTimer = new QTimer(this);
    m_previewTimer->setSingleShot(true);
    m_previewTimer->setInterval(0);
    connect(m_previewTimer, &QTimer::timeout, this, &TemplateDetail::loadNextPreview);
    theme::bind(this, [this] {
        setStyleSheet(registerStyleSheet() + theme::css(QStringLiteral(
                                                 "QToolButton#simpleTemplateDetailBack { border: none; background: transparent; color: @accent;"
                                                 " padding: 3px 0px; font-weight: bold; }"
                                                 "QToolButton#simpleTemplateDetailBack:hover { text-decoration: underline; }"
                                                 "QListWidget#simpleTemplateDetailPages::item:selected { background: @checked; color: @text; border-radius: 6px; }")));
        updateStar();
    });
}

QPushButton* TemplateDetail::actionButton(Action action) const
{
    return m_buttons.value(int(action));
}

void TemplateDetail::showTemplate(const TemplateInfo& t, int page, const QList<TemplateInfo>& all)
{
    m_info = t;
    m_pages = std::max(1, templates::pageCount(t.path));
    m_page = std::clamp(page, 0, m_pages - 1);
    m_pendingPages.clear();
    m_pendingSimilar.clear();
    m_title->setText(t.title);
    // Seiten zum Wählen (Vorschaubilder nach und nach)
    m_pageList->clear();
    for (int i = 0; i < m_pages; ++i) {
        auto* item = new QListWidgetItem(pageIcon(QImage(), kPageIcon), QString::number(i + 1), m_pageList);
        item->setData(kPageRole, i);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop);
        item->setToolTip(SimpleSidebar::tr("Seite %1 von %2").arg(i + 1).arg(m_pages));
        m_pendingPages << i;
    }
    m_pagesLabel->setVisible(m_pages > 1);
    m_pageList->setVisible(m_pages > 1);
    fitPageStrip();
    // Ähnliche Vorlagen
    m_similar->clear();
    m_similarInfos = templates::similar(t, all, 6);
    for (int i = 0; i < m_similarInfos.size(); ++i) {
        auto* item = new QListWidgetItem(templateTilePlaceholder(), m_similarInfos[i].title, m_similar);
        item->setData(kSimilarRole, m_similarInfos[i].path);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop);
        item->setToolTip(QStringLiteral("%1\n%2").arg(m_similarInfos[i].title, m_similarInfos[i].category));
        m_pendingSimilar << i;
    }
    m_similarLabel->setVisible(!m_similarInfos.isEmpty());
    m_similar->setVisible(!m_similarInfos.isEmpty());
    fitListHeight(m_similar);
    selectPage(m_page);
    updateStar();
    m_previewTimer->start();
}

void TemplateDetail::selectPage(int page)
{
    m_page = std::clamp(page, 0, m_pages - 1);
    if (QListWidgetItem* item = m_pageList->item(m_page)) {
        m_pageList->setCurrentItem(item);
        m_pageList->scrollToItem(item);
    }
    // Grosse Vorschau: so breit wie die Schublade, so hoch, dass bei 768 Pixeln Bildschirmhöhe Seiten und Befehle
    // darunter noch zu sehen sind (höchstens 300 Pixel)
    const qreal dpr = devicePixelRatioF();
    const int width = std::max(120, this->width() > 0 ? this->width() : 260);
    const int windowHeight = window() && window()->height() > 0 ? window()->height() : 900;
    const int maxHeight = std::clamp(windowHeight * 27 / 100, 160, 300);
    const QImage img = templates::pagePreview(m_info, m_page, int(std::max(width, maxHeight) * dpr));
    if (!img.isNull()) {
        QSize fit = img.size().scaled(QSize(width - 6, maxHeight) * dpr, Qt::KeepAspectRatio);
        QPixmap pm(fit + QSize(4, 5) * dpr);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.fillRect(QRect(QPoint(int(2 * dpr), int(3 * dpr)), fit), QColor(0, 0, 0, theme::isDark() ? 90 : 40));
        p.drawImage(QRect(QPoint(0, 0), fit), img);
        p.setPen(QColor(0, 0, 0, 50));
        p.drawRect(QRect(QPoint(0, 0), fit).adjusted(0, 0, -1, -1));
        p.end();
        pm.setDevicePixelRatio(dpr);
        m_preview->setPixmap(pm);
    }
    updateTexts();
}

void TemplateDetail::updateTexts()
{
    const QSizeF size = io::firstPageSize(m_info.path);
    QString meta = m_info.category;
    if (!size.isEmpty())
        meta += QStringLiteral(" · ") + pageformat::name(size);
    meta += QStringLiteral(" · ") + (m_pages == 1 ? SimpleSidebar::tr("1 Seite") : SimpleSidebar::tr("%1 Seiten").arg(m_pages));
    m_meta->setText(meta);
    // Befehle mit der gewählten Seite im Namen (bei einer Seite ohne Nummer)
    auto title = [this](Action a) -> QString {
        const QString n = QString::number(m_page + 1);
        switch (a) {
        case Action::ThisPage:
            return m_pages > 1 ? SimpleSidebar::tr("Seite %1 auf diese Seite anwenden").arg(n) : SimpleSidebar::tr("Auf diese Seite anwenden");
        case Action::NewPage:
            return m_pages > 1 ? SimpleSidebar::tr("Seite %1 als neue Seite einfügen").arg(n) : SimpleSidebar::tr("Als neue Seite einfügen");
        case Action::NewPagesAll: return SimpleSidebar::tr("Alle %1 Seiten einfügen").arg(m_pages);
        case Action::ReplaceAll: return SimpleSidebar::tr("Alle Seiten durch diese %1 ersetzen …").arg(m_pages);
        case Action::NewDocument: return SimpleSidebar::tr("Als neues Dokument öffnen");
        }
        return {};
    };
    for (int a = 0; a < m_buttons.size(); ++a) {
        QPushButton* b = m_buttons[a];
        if (auto* label = b->findChild<QLabel*>(QStringLiteral("simpleBigButtonTitle")))
            label->setText(title(Action(a)));
        b->setAccessibleName(title(Action(a)));
        const bool multi = Action(a) == Action::NewPagesAll || Action(a) == Action::ReplaceAll;
        b->setVisible(!multi || m_pages > 1);
    }
    m_buttons[int(Action::ThisPage)]->setToolTip(SimpleSidebar::tr("Ersetzt die Objekte der aktuellen Seite durch diese Seite der Vorlage"));
    m_buttons[int(Action::NewPage)]->setToolTip(SimpleSidebar::tr("Diese Seite der Vorlage nach der aktuellen Seite"));
    m_buttons[int(Action::ReplaceAll)]->setToolTip(SimpleSidebar::tr("Das Dokument bekommt alle Seiten der Vorlage; die bisherigen Seiten fallen weg"));
}

void TemplateDetail::updateStar()
{
    const bool on = Usage::instance().isFavorite(QStringLiteral("vorlagen"), m_info.path);
    m_star->setIcon(QIcon(starPixmap(on)));
    m_star->setToolTip(on ? SimpleSidebar::tr("Aus den Favoriten entfernen") : SimpleSidebar::tr("Zu den Favoriten"));
    m_star->setAccessibleName(m_star->toolTip());
}

void TemplateDetail::fitPageStrip()
{
    // Höhe: eine Reihe, dazu der Rollbalken, wenn nicht alle Seiten Platz haben
    const int grid = m_pageList->gridSize().width();
    const bool scroll = m_pageList->count() * grid > m_pageList->width() - 2;
    const int bar = scroll ? m_pageList->horizontalScrollBar()->sizeHint().height() : 0;
    m_pageList->setFixedHeight(m_pageList->gridSize().height() + bar + 4);
}

void TemplateDetail::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if (event->size().width() != event->oldSize().width())
        QTimer::singleShot(0, this, &TemplateDetail::fitPageStrip);
}

void TemplateDetail::loadNextPreview()
{
    if (!isVisible())
        return; // beim nächsten Zeigen
    if (!m_pendingPages.isEmpty()) {
        const int page = m_pendingPages.takeFirst();
        if (QListWidgetItem* item = m_pageList->item(page))
            item->setIcon(pageIcon(templates::pagePreview(m_info, page, 200), kPageIcon));
    } else if (!m_pendingSimilar.isEmpty()) {
        const int i = m_pendingSimilar.takeFirst();
        if (QListWidgetItem* item = m_similar->item(i)) {
            const QImage img = templates::preview(m_similarInfos.value(i), 240);
            if (!img.isNull())
                item->setIcon(templateTileIcon(img));
        }
    }
    if (!m_pendingPages.isEmpty() || !m_pendingSimilar.isEmpty())
        m_previewTimer->start();
}

void TemplateDetail::flushPreviews()
{
    while (!m_pendingPages.isEmpty() || !m_pendingSimilar.isEmpty()) {
        const int before = int(m_pendingPages.size() + m_pendingSimilar.size());
        loadNextPreview();
        if (int(m_pendingPages.size() + m_pendingSimilar.size()) == before)
            break; // unsichtbar
    }
    m_previewTimer->stop();
}

} // namespace vek::simple
