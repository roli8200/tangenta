#include "TemplateDialog.h"
#include "Theme.h"

#include "DocumentIO.h"
#include "Icons.h"

#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QPainter>
#include <QPushButton>
#include <QSplitter>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

namespace vek {

namespace {
constexpr int kTile = 180;              // Kachelbreite (Vorschau)
constexpr int kPathRole = Qt::UserRole; // Pfad der Vorlage
constexpr int kIndexRole = Qt::UserRole + 1;

QString allLabel() { return QObject::tr("Alle Vorlagen"); }
QString ownLabel() { return QObject::tr("Eigene Vorlagen"); }

// Platzhalter, solange die Vorschau noch gerechnet wird: helles Blatt
QIcon placeholder()
{
    QPixmap pm(kTile, int(kTile * 1.2));
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setPen(QColor(210, 210, 210));
    p.setBrush(QColor(248, 248, 248));
    p.drawRect(QRect(int(kTile * 0.15), 4, int(kTile * 0.7), int(kTile * 1.2) - 9));
    return QIcon(pm);
}

// Vorschau auf weissem Blatt mit feinem Rand und Schatten, in die Kachel eingepasst
QIcon tileIcon(const QImage& img)
{
    const int h = int(kTile * 1.2);
    QPixmap pm(kTile, h);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    const QSize fit = img.size().scaled(kTile - 12, h - 12, Qt::KeepAspectRatio);
    const QRect r((kTile - fit.width()) / 2, (h - fit.height()) / 2, fit.width(), fit.height());
    p.fillRect(r.translated(3, 3), QColor(0, 0, 0, 40));
    p.drawImage(r, img);
    p.setPen(QColor(200, 200, 200));
    p.setBrush(Qt::NoBrush);
    p.drawRect(r.adjusted(0, 0, -1, -1));
    p.end();
    // Auch ausgewählt unverändert zeigen (sonst färbt Qt das Vorschaubild blau ein)
    QIcon ic;
    ic.addPixmap(pm, QIcon::Normal);
    ic.addPixmap(pm, QIcon::Selected);
    ic.addPixmap(pm, QIcon::Active);
    return ic;
}

} // namespace

TemplateDialog::TemplateDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Neu aus Vorlage"));
    setObjectName(QStringLiteral("templateDialog"));
    resize(980, 640);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 12);
    layout->setSpacing(10);

    auto* top = new QHBoxLayout;
    auto* title = new QLabel(tr("Vorlage wählen"), this);
    QFont f = title->font();
    f.setPointSizeF(f.pointSizeF() * 1.35);
    f.setBold(true);
    title->setFont(f);
    top->addWidget(title);
    top->addStretch(1);
    m_search = new QLineEdit(this);
    m_search->setPlaceholderText(tr("Suchen …"));
    m_search->setClearButtonEnabled(true);
    m_search->setMinimumWidth(240);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    top->addWidget(m_search);
    layout->addLayout(top);

    auto* split = new QSplitter(Qt::Horizontal, this);
    m_categories = new QListWidget(split);
    m_categories->setObjectName(QStringLiteral("templateCategories"));
    m_categories->setMaximumWidth(240);
    m_categories->setMinimumWidth(170);
    m_categories->setIconSize(QSize(18, 18));
    m_categories->setStyleSheet(theme::css(QStringLiteral("QListWidget { border: none; background: transparent; font-size: 14px; }"
                                                          "QListWidget::item { padding: 7px 8px; border-radius: 4px; }"
                                                          "QListWidget::item:selected { background: @{#d5e7f8|#2f4a70}; color: @{#000000|#ffffff}; }")));
    auto* right = new QWidget(split);
    auto* rl = new QVBoxLayout(right);
    rl->setContentsMargins(0, 0, 0, 0);
    m_tiles = new QListWidget(right);
    m_tiles->setObjectName(QStringLiteral("templateTiles"));
    m_tiles->setViewMode(QListView::IconMode);
    m_tiles->setIconSize(QSize(kTile, int(kTile * 1.2)));
    m_tiles->setGridSize(QSize(kTile + 24, int(kTile * 1.2) + 52));
    m_tiles->setResizeMode(QListView::Adjust);
    m_tiles->setMovement(QListView::Static);
    m_tiles->setWordWrap(true);
    m_tiles->setUniformItemSizes(true);
    m_tiles->setSpacing(6);
    m_tiles->setStyleSheet(theme::css(QStringLiteral("QListWidget { border: 1px solid palette(mid); background: palette(base); }"
                                                     "QListWidget::item { border-radius: 6px; padding: 4px; }"
                                                     "QListWidget::item:hover { background: @{#eef5fc|#2e3846}; }"
                                                     "QListWidget::item:selected { background: @{#d5e7f8|#2f4a70}; color: @{#000000|#ffffff}; }")));
    rl->addWidget(m_tiles, 1);
    m_empty = new QLabel(right);
    m_empty->setWordWrap(true);
    m_empty->setAlignment(Qt::AlignCenter);
    m_empty->setStyleSheet(theme::hintStyle() + QStringLiteral(" padding: 40px;"));
    m_empty->hide();
    rl->addWidget(m_empty, 1);
    split->addWidget(m_categories);
    split->addWidget(right);
    split->setStretchFactor(1, 1);
    layout->addWidget(split, 1);

    m_folders = new QLabel(this);
    m_folders->setWordWrap(true);
    m_folders->setStyleSheet(theme::hintStyle());
    m_folders->setTextInteractionFlags(Qt::TextBrowserInteraction);
    m_folders->setOpenExternalLinks(true);
    layout->addWidget(m_folders);

    auto* buttons = new QDialogButtonBox(this);
    m_open = buttons->addButton(tr("Neues Dokument"), QDialogButtonBox::AcceptRole);
    m_open->setIcon(icon(QStringLiteral("doc-new")));
    m_open->setEnabled(false);
    auto* browse = buttons->addButton(tr("Durchsuchen …"), QDialogButtonBox::ActionRole);
    browse->setIcon(icon(QStringLiteral("doc-open")));
    buttons->addButton(QDialogButtonBox::Cancel);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(browse, &QPushButton::clicked, this, [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Neu aus Vorlage"), templates::localFolder(),
                                                          tr("TANGENTA-Vorlagen und -Zeichnungen (*.vte *.vek)"));
        if (path.isEmpty())
            return;
        m_browsed = path;
        accept();
    });
    connect(m_categories, &QListWidget::currentRowChanged, this, &TemplateDialog::fillTiles);
    connect(m_search, &QLineEdit::textChanged, this, &TemplateDialog::fillTiles);
    connect(m_tiles, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* item) { m_open->setEnabled(item != nullptr); });
    connect(m_tiles, &QListWidget::itemActivated, this, [this] { accept(); });
    reload();
}

void TemplateDialog::reload()
{
    m_all = templates::scan();
    const QString current = m_categories->currentItem() ? m_categories->currentItem()->text() : allLabel();
    m_categories->blockSignals(true);
    m_categories->clear();
    QStringList cats;
    bool own = false;
    for (const TemplateInfo& t : std::as_const(m_all)) {
        if (!cats.contains(t.category))
            cats << t.category;
        own = own || t.own;
    }
    auto add = [this](const QString& text, const QString& iconName, int count) {
        auto* item = new QListWidgetItem(icon(iconName), QStringLiteral("%1").arg(text), m_categories);
        item->setData(kPathRole, text);
        item->setToolTip(tr("%n Vorlage(n)", nullptr, count));
    };
    add(allLabel(), QStringLiteral("doc-template"), int(m_all.size()));
    for (const QString& c : std::as_const(cats))
        add(c, QStringLiteral("doc-open"), int(std::count_if(m_all.begin(), m_all.end(), [&c](const TemplateInfo& t) { return t.category == c; })));
    if (own)
        add(ownLabel(), QStringLiteral("doc-save"), int(std::count_if(m_all.begin(), m_all.end(), [](const TemplateInfo& t) { return t.own; })));
    int row = 0;
    for (int i = 0; i < m_categories->count(); ++i)
        if (m_categories->item(i)->data(kPathRole).toString() == current)
            row = i;
    m_categories->setCurrentRow(row);
    m_categories->blockSignals(false);
    const QString g = templates::globalFolder(), l = templates::localFolder();
    m_folders->setText(tr("Vorlagen aus <a href=\"%1\">%2</a> (für alle Benutzer) und <a href=\"%3\">%4</a> (eigene). "
                          "Ordner einstellen: Extras › Optionen › Global › Vorlagen.")
                           .arg(QUrl::fromLocalFile(g).toString(), QDir::toNativeSeparators(g).toHtmlEscaped(),
                                QUrl::fromLocalFile(l).toString(), QDir::toNativeSeparators(l).toHtmlEscaped()));
    fillTiles();
}

void TemplateDialog::fillTiles()
{
    const QString cat = m_categories->currentItem() ? m_categories->currentItem()->data(kPathRole).toString() : allLabel();
    const QString q = m_search->text().trimmed();
    m_tiles->clear();
    for (int i = 0; i < m_all.size(); ++i) {
        const TemplateInfo& t = m_all[i];
        if (cat == ownLabel() ? !t.own : (cat != allLabel() && t.category != cat))
            continue;
        if (!q.isEmpty() && !t.title.contains(q, Qt::CaseInsensitive) && !t.category.contains(q, Qt::CaseInsensitive))
            continue;
        auto* item = new QListWidgetItem(placeholder(), t.title, m_tiles);
        item->setData(kPathRole, t.path);
        item->setData(kIndexRole, i);
        item->setToolTip(QStringLiteral("%1\n%2%3").arg(t.title, t.category, t.own ? tr(" · eigene Vorlage") : QString()));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop);
    }
    const bool none = m_tiles->count() == 0;
    m_tiles->setVisible(!none);
    m_empty->setVisible(none);
    m_empty->setText(m_all.isEmpty() ? tr("Noch keine Vorlagen vorhanden.\n\nMit Datei › Als Vorlage speichern … legen Sie eigene an.")
                                     : tr("Keine Vorlage passt zur Suche."));
    if (!none)
        m_tiles->setCurrentRow(0);
    // Vorschaubilder nach und nach laden: der Dialog erscheint sofort
    m_previewNext = 0;
    QTimer::singleShot(0, this, &TemplateDialog::loadPreviews);
}

void TemplateDialog::loadPreviews()
{
    if (m_previewNext >= m_tiles->count())
        return;
    QListWidgetItem* item = m_tiles->item(m_previewNext++);
    const int index = item->data(kIndexRole).toInt();
    if (index >= 0 && index < m_all.size()) {
        const QImage img = templates::preview(m_all[index], kTile * 2);
        if (!img.isNull())
            item->setIcon(tileIcon(img));
    }
    QTimer::singleShot(0, this, &TemplateDialog::loadPreviews);
}

QString TemplateDialog::selectedPath() const
{
    if (!m_browsed.isEmpty())
        return m_browsed;
    const QListWidgetItem* item = m_tiles->currentItem();
    return item ? item->data(kPathRole).toString() : QString();
}

} // namespace vek
