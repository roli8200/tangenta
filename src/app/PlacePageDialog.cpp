#include "PlacePageDialog.h"

#include "Canvas.h"
#include "DocumentIO.h"
#include "Editor.h"
#include "Icons.h"
#include "ObjectManager.h"
#include "PlacedPageObject.h"

#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QSettings>
#include <QVBoxLayout>

namespace vek {

namespace {
constexpr int kThumb = 128;
}

PlacePageDialog::PlacePageDialog(Editor& editor, QWidget* parent)
    : QDialog(parent), m_editor(editor)
{
    setWindowTitle(tr("Seite platzieren"));
    setWindowIcon(icon(QStringLiteral("page-place")));
    setMinimumSize(560, 460);
    auto* layout = new QVBoxLayout(this);
    auto* intro = new QLabel(tr("Die Seite erscheint als verknüpftes Objekt: Ändert sich die Quelle, folgt es von selbst."), this);
    intro->setWordWrap(true);
    layout->addWidget(intro);

    auto* source = new QGridLayout;
    m_thisDocument = new QRadioButton(tr("&Dieses Dokument"), this);
    m_otherFile = new QRadioButton(tr("&Andere Datei:"), this);
    m_path = new QLineEdit(this);
    m_path->setReadOnly(true);
    m_path->setPlaceholderText(tr("TANGENTA-Dokument (.vek) wählen …"));
    m_browse = new QPushButton(icon(QStringLiteral("doc-open")), tr("&Durchsuchen …"), this);
    source->addWidget(m_thisDocument, 0, 0, 1, 3);
    source->addWidget(m_otherFile, 1, 0);
    source->addWidget(m_path, 1, 1);
    source->addWidget(m_browse, 1, 2);
    source->setColumnStretch(1, 1);
    layout->addLayout(source);

    m_pages = new QListWidget(this);
    m_pages->setObjectName(QStringLiteral("placePages"));
    m_pages->setViewMode(QListView::IconMode);
    m_pages->setIconSize(QSize(kThumb, kThumb));
    m_pages->setGridSize(QSize(kThumb + 24, kThumb + 34));
    m_pages->setResizeMode(QListView::Adjust);
    m_pages->setMovement(QListView::Static);
    m_pages->setUniformItemSizes(true);
    m_pages->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(m_pages, 1);
    m_info = new QLabel(this);
    m_info->setWordWrap(true);
    layout->addWidget(m_info);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    m_ok->setText(tr("&Platzieren"));
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    connect(m_thisDocument, &QRadioButton::toggled, this, [this](bool on) {
        if (on)
            setSourceFile(QString());
    });
    connect(m_otherFile, &QRadioButton::clicked, this, [this] {
        if (m_file.isEmpty())
            browse();
    });
    connect(m_browse, &QPushButton::clicked, this, &PlacePageDialog::browse);
    connect(m_pages, &QListWidget::currentRowChanged, this, &PlacePageDialog::updateButtons);
    connect(m_pages, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        if (item && (item->flags() & Qt::ItemIsEnabled))
            accept();
    });
    m_thisDocument->setChecked(true);
    setSourceFile(QString());
}

PlacePageDialog::~PlacePageDialog() = default;

void PlacePageDialog::browse()
{
    QSettings settings;
    const QString start = !m_file.isEmpty() ? QFileInfo(m_file).absolutePath()
                          : !m_editor.filePath().isEmpty() ? QFileInfo(m_editor.filePath()).absolutePath()
                                                           : settings.value(QStringLiteral("files/importDir")).toString();
    const QString path = QFileDialog::getOpenFileName(this, tr("Seite platzieren: Dokument wählen"), start,
                                                      tr("TANGENTA-Dokumente (*.vek *.vte)"));
    if (path.isEmpty()) {
        if (m_file.isEmpty())
            m_thisDocument->setChecked(true);
        return;
    }
    settings.setValue(QStringLiteral("files/importDir"), QFileInfo(path).absolutePath());
    setSourceFile(path);
}

void PlacePageDialog::setSourceFile(const QString& path)
{
    m_file = path.isEmpty() ? QString() : QFileInfo(path).absoluteFilePath();
    // Die eigene Datei: «Dieses Dokument» (der Stand im Fenster, nicht der gespeicherte)
    if (!m_file.isEmpty() && placed::sameFile(m_file, m_editor.filePath()))
        m_file.clear();
    {
        const QSignalBlocker a(m_thisDocument), b(m_otherFile);
        m_thisDocument->setChecked(m_file.isEmpty());
        m_otherFile->setChecked(!m_file.isEmpty());
    }
    m_path->setText(QDir::toNativeSeparators(m_file));
    fillPages();
}

QString PlacePageDialog::sourceFile() const
{
    return m_file;
}

NodeId PlacePageDialog::pageId() const
{
    const QListWidgetItem* item = m_pages->currentItem();
    return item && (item->flags() & Qt::ItemIsEnabled) ? item->data(Qt::UserRole).toULongLong() : InvalidNodeId;
}

void PlacePageDialog::selectPage(int index)
{
    m_pages->setCurrentRow(index);
}

void PlacePageDialog::updateButtons()
{
    m_ok->setEnabled(pageId() != InvalidNodeId);
}

void PlacePageDialog::fillPages()
{
    m_pages->clear();
    m_problem.clear();
    // Eigene, unsichtbare Zeichenfläche auf eine Kopie der Quelle: die offene Ansicht bleibt unberührt
    std::unique_ptr<Document> copy;
    QString hostFile;
    if (m_file.isEmpty()) {
        copy = io::loadFromBytes(io::saveToBytes(m_editor.document()));
        hostFile = m_editor.filePath();
    } else {
        QString error;
        if (!placed::load(m_file, false, &error)) {
            m_problem = error.isEmpty() ? tr("%1 lässt sich nicht lesen.").arg(QDir::toNativeSeparators(m_file)) : error;
        } else {
            copy = io::load(m_file, &error);
            hostFile = m_file;
        }
    }
    if (!copy) {
        if (m_problem.isEmpty())
            m_problem = tr("Die Quelle lässt sich nicht lesen.");
        m_info->setText(m_problem);
        updateButtons();
        return;
    }
    // Vorschau in der Sprache, die das Dokument gerade zeigt
    copy->setActiveLanguage(m_editor.document().activeLanguage());
    Editor preview;
    preview.setDocument(std::move(copy), hostFile);
    Canvas canvas(preview);
    const Document& doc = preview.document();
    const placed::Context ctx = m_editor.placedContext();
    const QString language = m_editor.document().activeLanguage();
    const Page* host = m_editor.document().pageOf(m_editor.activeLayer());
    int firstFree = -1, blocked = 0;
    for (int i = 0; i < doc.originalPageCount(); ++i) {
        const Page& page = doc.page(i);
        const QSizeF size = page.size();
        const double pxPerMm = kThumb / std::max(1.0, std::max(size.width(), size.height()));
        QImage image(QSize(std::max(1, int(std::ceil(size.width() * pxPerMm))), std::max(1, int(std::ceil(size.height() * pxPerMm)))),
                     QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::white);
        {
            QPainter p(&image);
            p.setRenderHint(QPainter::Antialiasing);
            canvas.renderPage(p, i, pxPerMm, QPointF(0, 0), true);
            p.setPen(QColor(0x9a, 0x9a, 0x9a));
            p.drawRect(QRectF(0, 0, image.width() - 1, image.height() - 1));
        }
        QPixmap square(kThumb, kThumb);
        square.fill(Qt::transparent);
        {
            QPainter p(&square);
            p.drawImage(QPointF((kThumb - image.width()) / 2.0, (kThumb - image.height()) / 2.0), image);
        }
        const NodeId original = doc.originalPage(i).id();
        auto* item = new QListWidgetItem(QIcon(square), displayName(doc.originalPage(i)), m_pages);
        item->setData(Qt::UserRole, QVariant::fromValue<qulonglong>(original));
        item->setToolTip(tr("%1 – %2 × %3 mm").arg(displayName(doc.originalPage(i))).arg(size.width(), 0, 'f', 1).arg(size.height(), 0, 'f', 1));
        // Würde die Seite sich selbst zeigen (diese Seite, oder über die Datei zurück hierher)?
        PlacedPageObject probe;
        if (!m_file.isEmpty())
            probe.setFile(placed::relativePath(m_file, ctx.file), m_file);
        probe.setSourcePage(original);
        if (placed::createsCycle(probe, host, ctx, language)) {
            item->setFlags(item->flags() & ~Qt::ItemIsEnabled);
            item->setToolTip(tr("Diese Seite würde sich selbst zeigen."));
            ++blocked;
        } else if (firstFree < 0) {
            firstFree = i;
        }
    }
    m_info->setText(blocked > 0 ? tr("Gesperrt: Seiten, die sich selbst zeigen würden (die aktuelle Seite und Seiten, die sie schon zeigen).")
                                : QString());
    if (firstFree >= 0)
        m_pages->setCurrentRow(firstFree);
    updateButtons();
}

} // namespace vek
