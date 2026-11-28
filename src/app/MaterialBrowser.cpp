#include "MaterialBrowser.h"

#include "MaterialLibrary.h"
#include "Render3DQueue.h"

#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QProgressBar>
#include <QPushButton>
#include <QStandardPaths>
#include <QVBoxLayout>

namespace vek {

namespace {

constexpr int kThumb = 64;
constexpr quint64 kThumbSlot = 1ULL << 63;

QString creditText()
{
    return QObject::tr("Fotomaterialien und HDRIs: <a href=\"https://ambientcg.com\">ambientCG</a> und "
                       "<a href=\"https://polyhaven.com\">Poly Haven</a>, frei verwendbar (CC0)");
}

// Symbol ohne Einfärbung im gewählten Zustand (sonst wird z. B. schwarzer Marmor blau)
QIcon plainIcon(const QPixmap& pm)
{
    QIcon icon;
    icon.addPixmap(pm, QIcon::Normal);
    icon.addPixmap(pm, QIcon::Selected);
    icon.addPixmap(pm, QIcon::Active);
    return icon;
}

QIcon squareIcon(const QImage& source)
{
    if (source.isNull())
        return {};
    const int side = std::min(source.width(), source.height());
    QImage square = source.copy((source.width() - side) / 2, (source.height() - side) / 2, side, side)
                        .scaled(kThumb, kThumb, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    return plainIcon(QPixmap::fromImage(square));
}

QIcon placeholderIcon()
{
    QImage img(kThumb, kThumb, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    QRadialGradient g(QPointF(kThumb * 0.38, kThumb * 0.35), kThumb * 0.6);
    g.setColorAt(0.0, QColor(235, 235, 235));
    g.setColorAt(1.0, QColor(150, 150, 150));
    p.setPen(Qt::NoPen);
    p.setBrush(g);
    p.drawEllipse(QRectF(4, 4, kThumb - 8, kThumb - 8));
    p.end();
    return plainIcon(QPixmap::fromImage(img));
}

} // namespace

MaterialBrowser::MaterialBrowser(bool environments, QWidget* parent)
    : QWidget(parent), m_environments(environments)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* filterRow = new QHBoxLayout;
    m_category = new QComboBox(this);
    m_category->setObjectName(QStringLiteral("material-category"));
    m_search = new QLineEdit(this);
    m_search->setObjectName(QStringLiteral("material-search"));
    m_search->setPlaceholderText(tr("Suchen"));
    m_search->setClearButtonEnabled(true);
    filterRow->addWidget(m_category, 1);
    filterRow->addWidget(m_search, 1);
    layout->addLayout(filterRow);
    m_list = new QListWidget(this);
    m_list->setObjectName(environments ? QStringLiteral("environment-list") : QStringLiteral("material-list"));
    m_list->setViewMode(QListView::IconMode);
    m_list->setIconSize(QSize(kThumb, kThumb));
    m_list->setGridSize(QSize(kThumb + 30, kThumb + 46)); // Platz für zwei Zeilen Namen
    m_list->setResizeMode(QListView::Adjust);
    m_list->setMovement(QListView::Static);
    m_list->setWordWrap(true);
    m_list->setUniformItemSizes(false); // sonst gilt die Höhe des ersten Eintrags und zweizeilige Namen werden gekürzt
    m_list->setMinimumHeight(environments ? 120 : 200);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    layout->addWidget(m_list, 1);
    auto* bottom = new QHBoxLayout;
    m_download = new QPushButton(environments ? tr("Weitere HDRIs …") : tr("Weitere Materialien …"), this);
    m_download->setObjectName(QStringLiteral("material-download"));
    m_download->setToolTip(tr("Weitere Fotomaterialien bzw. HDRI-Umgebungen von ambientCG und Poly Haven herunterladen"));
    bottom->addWidget(m_download);
    bottom->addStretch(1);
    layout->addLayout(bottom);
    auto* credit = new QLabel(creditText(), this);
    credit->setObjectName(QStringLiteral("material-credit"));
    credit->setWordWrap(true);
    credit->setOpenExternalLinks(true);
    QFont small = credit->font();
    small.setPointSizeF(small.pointSizeF() * 0.85);
    credit->setFont(small);
    layout->addWidget(credit);

    connect(m_category, &QComboBox::currentIndexChanged, this, &MaterialBrowser::filter);
    connect(m_search, &QLineEdit::textChanged, this, &MaterialBrowser::filter);
    connect(m_list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) { emit chosen(item->data(Qt::UserRole).toString()); });
    connect(m_list, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        QListWidgetItem* item = m_list->itemAt(pos);
        if (!item)
            return;
        const QString id = item->data(Qt::UserRole).toString();
        const auto entry = d3::library::find(id);
        QMenu menu(this);
        QAction* apply = menu.addAction(tr("Anwenden"));
        QAction* remove = nullptr;
        if (entry && entry->userInstalled)
            remove = menu.addAction(tr("Aus der Bibliothek entfernen"));
        QAction* source = entry && !entry->url.isEmpty() ? menu.addAction(tr("Quelle: %1").arg(entry->source)) : nullptr;
        if (source)
            source->setEnabled(false);
        QAction* a = menu.exec(m_list->viewport()->mapToGlobal(pos));
        if (a == apply)
            emit chosen(id);
        else if (a && a == remove) {
            d3::library::remove(id);
            reload();
        }
    });
    connect(m_download, &QPushButton::clicked, this, [this] {
        MaterialDownloadDialog dialog(m_environments, this);
        dialog.exec();
        if (!dialog.installedIds().isEmpty())
            reload();
    });
    connect(&Render3DQueue::instance(), &Render3DQueue::updated, this, [this](quint64 slot) {
        const auto it = m_pending.constFind(slot);
        if (it == m_pending.constEnd())
            return;
        const Render3DQueue::Shot shot = Render3DQueue::instance().shot(slot);
        if (shot.image.isNull())
            return;
        const QString id = *it;
        for (int i = 0; i < m_list->count(); ++i)
            if (m_list->item(i)->data(Qt::UserRole).toString() == id)
                m_list->item(i)->setIcon(squareIcon(shot.image));
        if (shot.finished) {
            const QString file = thumbnailCache(id);
            QDir().mkpath(QFileInfo(file).absolutePath());
            shot.image.save(file);
            m_pending.remove(slot);
            Render3DQueue::instance().forget(slot);
        }
    });
    reload();
}

QString MaterialBrowser::thumbnailCache(const QString& id)
{
    return QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QStringLiteral("/materials3d/")
           + d3::library::folderName(id) + QStringLiteral("-v1.png");
}

void MaterialBrowser::reload()
{
    const QString current = currentId();
    const QString category = m_category->currentData().toString();
    const QList<d3::library::Entry> entries = m_environments ? d3::library::environments() : d3::library::materials();
    {
        const QSignalBlocker block(m_category);
        m_category->clear();
        m_category->addItem(tr("Alle"), QString());
        QStringList seen;
        for (const auto& e : entries)
            if (!seen.contains(e.category)) {
                seen << e.category;
                m_category->addItem(d3::library::categoryName(e.category), e.category);
            }
        m_category->setCurrentIndex(std::max(0, m_category->findData(category)));
    }
    m_list->clear();
    for (const auto& e : entries) {
        auto* item = new QListWidgetItem(e.name, m_list);
        item->setData(Qt::UserRole, e.id);
        item->setData(Qt::UserRole + 1, e.category);
        item->setData(Qt::UserRole + 2, QString(e.name + QLatin1Char(' ') + e.id + QLatin1Char(' ') + e.source).toLower());
        QString tip = e.name;
        if (!e.procedural)
            tip += QStringLiteral("\n") + tr("Quelle: %1 (%2)").arg(e.source, e.license);
        else
            tip += QStringLiteral("\n") + tr("Gerechnetes Material, in jeder Grösse scharf");
        if (e.userInstalled)
            tip += QStringLiteral("\n") + tr("Heruntergeladen");
        item->setToolTip(tip);
        if (!e.preview.isEmpty() && QFileInfo::exists(e.preview)) {
            item->setIcon(squareIcon(QImage(e.preview)));
        } else if (const QString cached = thumbnailCache(e.id); QFileInfo::exists(cached)) {
            item->setIcon(plainIcon(QPixmap(cached)));
        } else {
            item->setIcon(placeholderIcon());
            requestThumbnail(item);
        }
    }
    filter();
    if (!current.isEmpty())
        select(current);
}

void MaterialBrowser::requestThumbnail(QListWidgetItem* item)
{
    const QString id = item->data(Qt::UserRole).toString();
    if (m_environments)
        return;
    // Kugel mit dem Material, kleines Studio
    const quint64 slot = kThumbSlot | (quint64(qHash(id)) & 0x7fffffffffffffffULL);
    m_pending.insert(slot, id);
    Render3DQueue::instance().request(slot, id.toUtf8(), [id] {
        d3::Scene scene;
        d3::Body body;
        body.geometry.shape = d3::Shape::Primitive;
        body.geometry.primitive = d3::Primitive::Sphere;
        body.geometry.size = {40.0, 40.0, 40.0};
        d3::Part part;
        part.material = d3::library::material(id, part.material, 20.0).value_or(d3::Material());
        body.parts << part;
        scene.bodies << body;
        scene.environment.groundShadow = false;
        d3::RenderRequest req;
        req.scene = scene;
        req.area = QRectF(-21.0, -21.0, 42.0, 42.0);
        req.size = QSize(kThumb * 2, kThumb * 2);
        req.samples = 16;
        return req;
    }, 10);
}

QIcon MaterialBrowser::iconFor(const QString& id) const
{
    for (int i = 0; i < m_list->count(); ++i)
        if (m_list->item(i)->data(Qt::UserRole).toString() == id)
            return m_list->item(i)->icon();
    return {};
}

void MaterialBrowser::filter()
{
    const QString category = m_category->currentData().toString();
    const QStringList words = m_search->text().toLower().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    for (int i = 0; i < m_list->count(); ++i) {
        QListWidgetItem* item = m_list->item(i);
        bool show = category.isEmpty() || item->data(Qt::UserRole + 1).toString() == category;
        const QString hay = item->data(Qt::UserRole + 2).toString();
        for (const QString& w : words)
            show = show && hay.contains(w);
        item->setHidden(!show);
    }
}

QString MaterialBrowser::currentId() const
{
    const QListWidgetItem* item = m_list->currentItem();
    return item ? item->data(Qt::UserRole).toString() : QString();
}

void MaterialBrowser::clearChoice()
{
    m_list->clearSelection();
    m_list->setCurrentRow(-1);
}

bool MaterialBrowser::select(const QString& id)
{
    for (int i = 0; i < m_list->count(); ++i)
        if (m_list->item(i)->data(Qt::UserRole).toString() == id) {
            m_list->setCurrentRow(i);
            return true;
        }
    return false;
}

// --- Herunterladen --------------------------------------------------------------------------

MaterialDownloadDialog::MaterialDownloadDialog(bool environments, QWidget* parent, bool fetchNow)
    : QDialog(parent), m_environments(environments)
{
    setWindowTitle(environments ? tr("HDRI-Umgebungen herunterladen") : tr("Materialien herunterladen"));
    resize(720, 560);
    m_downloader = new MaterialDownloader(this);
    m_net = new QNetworkAccessManager(this);
    auto* layout = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    m_source = new QComboBox(this);
    m_source->setObjectName(QStringLiteral("download-source"));
    if (!environments)
        m_source->addItem(QStringLiteral("ambientCG"), int(MaterialDownloader::Source::AmbientCg));
    m_source->addItem(QStringLiteral("Poly Haven"), int(MaterialDownloader::Source::PolyHaven));
    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(environments ? tr("Suchwort (englisch, z. B. studio, sunset, forest)")
                                              : tr("Suchwort (englisch, z. B. wood, marble, metal)"));
    m_search->setClearButtonEnabled(true);
    auto* go = new QPushButton(tr("Suchen"), this);
    top->addWidget(new QLabel(tr("Quelle:"), this));
    top->addWidget(m_source);
    top->addWidget(m_search, 1);
    top->addWidget(go);
    layout->addLayout(top);
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("download-list"));
    m_list->setViewMode(QListView::IconMode);
    m_list->setIconSize(QSize(96, 96));
    m_list->setGridSize(QSize(124, 140));
    m_list->setResizeMode(QListView::Adjust);
    m_list->setMovement(QListView::Static);
    m_list->setWordWrap(true);
    m_list->setSelectionMode(QAbstractItemView::ExtendedSelection);
    layout->addWidget(m_list, 1);
    auto* bottom = new QHBoxLayout;
    m_more = new QPushButton(tr("Mehr laden"), this);
    m_more->setAutoDefault(false);
    m_resolution = new QComboBox(this);
    m_resolution->addItems({QStringLiteral("1K"), QStringLiteral("2K"), QStringLiteral("4K")});
    m_resolution->setToolTip(tr("Auflösung der Bilder: 1K reicht für die meisten Objekte auf der Seite, 4K für grosse Flächen im Druck"));
    m_get = new QPushButton(tr("Herunterladen"), this);
    m_get->setObjectName(QStringLiteral("download-start"));
    // Kein Standardknopf: die Eingabetaste im Suchfeld soll nur suchen, nicht auch herunterladen
    m_get->setAutoDefault(false);
    go->setAutoDefault(false);
    auto* close = new QPushButton(tr("Schliessen"), this);
    close->setAutoDefault(false);
    bottom->addWidget(m_more);
    bottom->addStretch(1);
    bottom->addWidget(new QLabel(tr("Auflösung:"), this));
    bottom->addWidget(m_resolution);
    bottom->addWidget(m_get);
    bottom->addWidget(close);
    layout->addLayout(bottom);
    m_progress = new QProgressBar(this);
    m_progress->setVisible(false);
    layout->addWidget(m_progress);
    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    layout->addWidget(m_status);
    m_credit = new QLabel(this);
    m_credit->setObjectName(QStringLiteral("download-credit"));
    m_credit->setWordWrap(true);
    m_credit->setOpenExternalLinks(true);
    layout->addWidget(m_credit);

    auto updateCredit = [this] {
        const auto src = MaterialDownloader::Source(m_source->currentData().toInt());
        m_credit->setText(src == MaterialDownloader::Source::PolyHaven
                              ? tr("Quelle: <a href=\"https://polyhaven.com\">Poly Haven</a> (polyhaven.com). Alle Inhalte sind CC0 "
                                   "und dürfen frei verwendet werden; Poly Haven lebt von Spenden.")
                              : tr("Quelle: <a href=\"https://ambientcg.com\">ambientCG</a> (ambientcg.com). Alle Inhalte sind CC0 "
                                   "und dürfen frei verwendet werden."));
        m_more->setVisible(src == MaterialDownloader::Source::AmbientCg);
    };
    updateCredit();
    connect(m_source, &QComboBox::currentIndexChanged, this, [this, updateCredit] {
        updateCredit();
        m_polyHaven.clear();
        fetch(false);
    });
    connect(go, &QPushButton::clicked, this, [this] { fetch(false); });
    connect(m_search, &QLineEdit::returnPressed, this, [this] { fetch(false); });
    connect(m_more, &QPushButton::clicked, this, [this] { fetch(true); });
    connect(m_get, &QPushButton::clicked, this, &MaterialDownloadDialog::startDownload);
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this] { startDownload(); });
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_downloader, &MaterialDownloader::catalogReady, this,
            [this](const QList<MaterialDownloader::Remote>& items, int total) {
                const auto src = MaterialDownloader::Source(m_source->currentData().toInt());
                if (src == MaterialDownloader::Source::PolyHaven) {
                    m_polyHaven = items;
                    fetch(false);
                    return;
                }
                showCatalog(items, total, m_list->count() > 0 && m_more->property("appending").toBool());
            });
    connect(m_downloader, &MaterialDownloader::failed, this, [this](const QString& id, const QString& message) {
        if (id.isEmpty()) {
            m_status->setText(tr("Katalog nicht erreichbar: %1").arg(message));
            return;
        }
        m_errors << id + QStringLiteral(": ") + message;
        if (--m_running <= 0)
            m_progress->setVisible(false);
        m_status->setText(tr("Fehler: %1").arg(m_errors.join(QStringLiteral("; "))));
    });
    connect(m_downloader, &MaterialDownloader::installed, this, [this](const QString& id) {
        m_installed << id;
        for (int i = 0; i < m_list->count(); ++i)
            if (m_list->item(i)->data(Qt::UserRole).toString() == id)
                m_list->item(i)->setText(QStringLiteral("✓ ") + m_list->item(i)->data(Qt::UserRole + 1).toString());
        if (--m_running <= 0) {
            m_progress->setVisible(false);
            m_status->setText(m_installed.size() == 1 ? tr("1 Eintrag heruntergeladen und in der Bibliothek abgelegt.")
                                                      : tr("%1 Einträge heruntergeladen und in der Bibliothek abgelegt.").arg(m_installed.size()));
        }
    });
    connect(m_downloader, &MaterialDownloader::progress, this, [this](const QString&, qint64 received, qint64 total) {
        if (total > 0) {
            m_progress->setRange(0, 1000);
            m_progress->setValue(int(received * 1000 / total));
        } else {
            m_progress->setRange(0, 0);
        }
    });
    if (fetchNow)
        fetch(false);
}

void MaterialDownloadDialog::fetch(bool more)
{
    const auto src = MaterialDownloader::Source(m_source->currentData().toInt());
    if (src == MaterialDownloader::Source::PolyHaven) {
        if (m_polyHaven.isEmpty()) {
            m_status->setText(tr("Katalog wird geladen …"));
            m_downloader->fetchCatalog(src, m_environments);
            return;
        }
        // Ganzer Katalog liegt vor: hier filtern
        const QStringList words = m_search->text().toLower().split(QLatin1Char(' '), Qt::SkipEmptyParts);
        QList<MaterialDownloader::Remote> hits;
        for (const auto& r : std::as_const(m_polyHaven)) {
            const QString hay = (r.name + QLatin1Char(' ') + r.assetId + QLatin1Char(' ') + r.tags.join(QLatin1Char(' ')) + QLatin1Char(' ')
                                 + r.category)
                                    .toLower();
            bool ok = true;
            for (const QString& w : words)
                ok = ok && hay.contains(w);
            if (ok)
                hits << r;
        }
        showCatalog(hits.mid(0, 300), int(hits.size()), false);
        return;
    }
    m_more->setProperty("appending", more);
    m_status->setText(tr("Katalog wird geladen …"));
    m_downloader->fetchCatalog(src, m_environments, m_search->text().trimmed(), more ? int(m_items.size()) : 0, 60);
}

void MaterialDownloadDialog::showCatalog(const QList<MaterialDownloader::Remote>& items, int total, bool append)
{
    if (!append) {
        m_list->clear();
        m_items.clear();
    }
    m_total = total;
    for (const auto& r : items) {
        const bool have = d3::library::find(r.id).has_value();
        auto* item = new QListWidgetItem((have ? QStringLiteral("✓ ") : QString()) + r.name, m_list);
        item->setData(Qt::UserRole, r.id);
        item->setData(Qt::UserRole + 1, r.name);
        item->setData(Qt::UserRole + 3, int(m_items.size()));
        item->setToolTip(r.name + QStringLiteral("\n") + d3::library::categoryName(r.category)
                         + (have ? QStringLiteral("\n") + tr("Bereits in der Bibliothek") : QString()));
        item->setIcon(placeholderIcon());
        m_items << r;
        if (r.preview.isValid())
            loadPreview(item, r.preview);
    }
    m_more->setEnabled(m_items.size() < m_total);
    m_status->setText(tr("%1 von %2 Einträgen angezeigt. Mehrere auswählen mit Strg oder Umschalt.").arg(m_items.size()).arg(m_total));
}

void MaterialDownloadDialog::loadPreview(QListWidgetItem* item, const QUrl& url)
{
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("TANGENTA"));
    QNetworkReply* reply = m_net->get(req);
    const QString id = item->data(Qt::UserRole).toString();
    connect(reply, &QNetworkReply::finished, this, [this, reply, id] {
        reply->deleteLater();
        QImage img;
        if (reply->error() != QNetworkReply::NoError || !img.loadFromData(reply->readAll()))
            return;
        for (int i = 0; i < m_list->count(); ++i)
            if (m_list->item(i)->data(Qt::UserRole).toString() == id) {
                const int side = std::min(img.width(), img.height());
                m_list->item(i)->setIcon(plainIcon(QPixmap::fromImage(
                    img.copy((img.width() - side) / 2, (img.height() - side) / 2, side, side).scaled(96, 96, Qt::IgnoreAspectRatio, Qt::SmoothTransformation))));
            }
    });
}

void MaterialDownloadDialog::startDownload()
{
    const QList<QListWidgetItem*> selected = m_list->selectedItems();
    if (selected.isEmpty()) {
        m_status->setText(tr("Wählen Sie zuerst einen oder mehrere Einträge."));
        return;
    }
    m_errors.clear();
    for (QListWidgetItem* item : selected) {
        const int index = item->data(Qt::UserRole + 3).toInt();
        if (index < 0 || index >= m_items.size())
            continue;
        ++m_running;
        m_downloader->download(m_items[index], m_resolution->currentText());
    }
    m_progress->setRange(0, 0);
    m_progress->setVisible(m_running > 0);
    m_status->setText(m_running == 1 ? tr("Lade 1 Eintrag herunter …") : tr("Lade %1 Einträge herunter …").arg(m_running));
}

} // namespace vek
