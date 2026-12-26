#include "UpscaleDialog.h"

#include "Busy.h"
#include "Editor.h"
#include "ImageDialogs.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "Language.h"
#include "Matting.h"
#include "ModelDownload.h"

#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QPainter>
#include <QPointer>
#include <QProgressBar>
#include <QProgressDialog>
#include <QPushButton>
#include <QRadioButton>
#include <QScopeGuard>
#include <QSet>
#include <QSettings>
#include <QSpinBox>
#include <QThreadPool>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

QString megabytes(qint64 bytes)
{
    const double mb = bytes / 1e6;
    return uiLocale().toString(mb, 'f', mb < 10 ? 1 : 0); // Zahlen in der Sprache der Oberfläche (0,1 MB)
}

// Durchsichtiges in der Vorschau auf Weiss (sonst erschiene es schwarz)
QImage onWhite(const QImage& image)
{
    if (!image.hasAlphaChannel())
        return image.convertToFormat(QImage::Format_RGB32);
    QImage out(image.size(), QImage::Format_RGB32);
    out.fill(Qt::white);
    QPainter(&out).drawImage(0, 0, image);
    return out;
}

// Vorher und Nachher nebeneinander an der Teilung (für das Bild des Vorschaufelds)
QImage composite(const QImage& before, const QImage& after, double split)
{
    QImage out = before.convertToFormat(QImage::Format_RGB32);
    if (after.size() != before.size())
        return out;
    QPainter p(&out);
    const int half = int(std::lround(out.width() * split));
    p.drawImage(QRect(half, 0, out.width() - half, out.height()), after, QRect(half, 0, out.width() - half, out.height()));
    p.setPen(QPen(Qt::white, 1));
    p.drawLine(half, 0, half, out.height());
    return out;
}

} // namespace

QString speedSettingsKey(upscale::Quality quality, const QString& deviceKey)
{
    const QString q = quality == upscale::Quality::Fast ? QStringLiteral("fast") : QStringLiteral("best");
    // Prozessor wie bisher (die Messungen gelten weiter); Karten je Kennung und Rechenweg
    if (deviceKey.isEmpty() || deviceKey == QLatin1String("cpu"))
        return QStringLiteral("upscale/secondsPerMp/") + q;
    QString device = deviceKey;
    device.replace(QLatin1Char('/'), QLatin1Char('_')).replace(QLatin1Char(':'), QLatin1Char('-'));
    return QStringLiteral("upscale/secondsPerMpGpu/%1/%2").arg(device, q);
}

QString previewSpeedSettingsKey(upscale::Quality quality, const QString& deviceKey)
{
    QString key = speedSettingsKey(quality, deviceKey);
    return key.replace(QStringLiteral("upscale/secondsPerMp"), QStringLiteral("upscale/previewSecondsPerMp"));
}

double secondsPerMegapixel(upscale::Quality quality, const QString& deviceKey, upscale::DeviceKind kind)
{
    const QSettings settings;
    const double measured = settings.value(speedSettingsKey(quality, deviceKey)).toDouble();
    if (measured > 0)
        return measured;
    const double preview = settings.value(previewSpeedSettingsKey(quality, deviceKey)).toDouble();
    if (preview > 0)
        return kind == upscale::DeviceKind::Cpu ? preview * kPreviewToRunCpu : preview;
    return upscale::referenceSecondsPerMegapixel(quality, kind);
}

double secondsPerMegapixel(upscale::Quality quality)
{
    return secondsPerMegapixel(quality, upscale::deviceKey(quality), upscale::deviceKind(quality));
}

QString durationText(double seconds)
{
    if (seconds < 1)
        return QCoreApplication::translate("vek::UpscaleDialog", "unter einer Sekunde");
    if (seconds < 90)
        return QCoreApplication::translate("vek::UpscaleDialog", "etwa %n Sekunde(n)", nullptr, int(std::ceil(seconds / 5.0) * 5));
    if (seconds < 5400)
        return QCoreApplication::translate("vek::UpscaleDialog", "etwa %n Minute(n)", nullptr, int(std::lround(seconds / 60.0)));
    return QCoreApplication::translate("vek::UpscaleDialog", "etwa %1 Stunden").arg(uiLocale().toString(seconds / 3600.0, 'f', 1));
}

UpscaleDialog::UpscaleDialog(Editor& editor, QWidget* parent) : QDialog(parent), m_editor(editor)
{
    setWindowTitle(tr("Auflösung mit KI erhöhen"));
    if (const ImageObject* image = editor.selectedImage()) {
        m_id = image->id();
        m_key = image->key();
        m_pixels = imagepool::size(m_key);
        m_placed = upscale::placedSize(image->size(), image->transform());
        m_dpi = upscale::effectiveDpi(m_pixels, image->size(), image->transform());
        m_source = image->image();
        if (m_pixels.isEmpty())
            m_pixels = m_source.size();
    }

    // links die Vorschau: Bildmitte 1:1 in der Zielauflösung, links ohne, rechts mit KI
    auto* left = new QVBoxLayout;
    m_preview = new PreviewView(this);
    m_preview->setObjectName(QStringLiteral("livePreview"));
    m_preview->setAccessibleName(tr("Vorschau"));
    m_preview->setMinimumSize(480, 360);
    m_preview->changed = [this] { showPreviewImages(); };
    m_busy = new QLabel(tr("Vorschau wird berechnet …"), m_preview);
    m_busy->setObjectName(QStringLiteral("previewBusy"));
    m_busy->setStyleSheet(QStringLiteral("QLabel { background: rgba(0,0,0,160); color: white; padding: 3px 8px; border-radius: 3px; }"));
    m_busy->move(8, 8);
    m_busy->hide();
    left->addWidget(m_preview, 1);
    m_previewNote = new QLabel(tr("Vorschau: Bildmitte in Zielauflösung, links ohne KI, rechts mit KI"), this);
    m_previewNote->setObjectName(QStringLiteral("upscalePreviewNote"));
    m_previewNote->setWordWrap(true);
    left->addWidget(m_previewNote);

    // rechts die Einstellungen in fester Breite
    auto* rightPanel = new QWidget(this);
    rightPanel->setObjectName(QStringLiteral("settingsPanel"));
    auto* right = new QVBoxLayout(rightPanel);
    right->setContentsMargins(0, 0, 0, 0);
    auto* form = new QFormLayout;
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    right->addLayout(form);

    m_info = new QLabel(this);
    m_info->setObjectName(QStringLiteral("upscaleInfo"));
    m_info->setWordWrap(true);
    form->addRow(tr("Bild:"), m_info);
    m_dpiLabel = new QLabel(this);
    m_dpiLabel->setObjectName(QStringLiteral("upscaleDpi"));
    m_dpiLabel->setWordWrap(true);
    form->addRow(tr("Auflösung:"), m_dpiLabel);

    m_target = new QComboBox(this);
    m_target->setObjectName(QStringLiteral("upscaleTarget"));
    m_target->addItem(tr("Für den Druck: 300 dpi"), int(upscale::Target::Print300));
    m_target->addItem(tr("Für grosse Drucke: 400 dpi"), int(upscale::Target::Print400));
    m_target->addItem(tr("Doppelte Grösse (2 ×)"), int(upscale::Target::Double));
    m_target->addItem(tr("Vierfache Grösse (4 ×)"), int(upscale::Target::Quadruple));
    form->addRow(tr("Ziel:"), m_target);
    m_result = new QLabel(this);
    m_result->setObjectName(QStringLiteral("upscaleResult"));
    m_result->setWordWrap(true);
    form->addRow(QString(), m_result);

    m_quality = new QComboBox(this);
    m_quality->setObjectName(QStringLiteral("upscaleQuality"));
    m_quality->addItem(tr("Beste Qualität (Fotos)"), int(upscale::Quality::Best));
    m_quality->addItem(tr("Schnell"), int(upscale::Quality::Fast));
    m_quality->setToolTip(tr("Beste Qualität: Real-ESRGAN x4plus, für Fotos. Schnell: Real-ESRGAN General x4v3, etwa zehnmal "
                             "schneller, etwas weicher."));
    form->addRow(tr("Qualität:"), m_quality);
    // Rechenweg je Qualität; mit eigenständiger Grafikkarte ist «Beste Qualität» die Vorgabe, sonst «Schnell» (ROKA 15.12.2026)
    for (const upscale::Quality q : {upscale::Quality::Best, upscale::Quality::Fast}) {
        Device& d = m_device[q == upscale::Quality::Fast ? 1 : 0];
        const matting::DeviceUse use = matting::deviceFor(upscale::model(q));
        d.kind = use.provider == aidevice::Provider::Cpu ? upscale::DeviceKind::Cpu
                 : use.discrete                          ? upscale::DeviceKind::Discrete
                                                         : upscale::DeviceKind::Integrated;
        d.key = use.key;
        d.label = use.provider == aidevice::Provider::Cpu ? QString() : use.label;
    }
    setQuality(upscale::defaultQuality(m_device[0].kind));
    m_time = new QLabel(this);
    m_time->setObjectName(QStringLiteral("upscaleTime"));
    m_time->setWordWrap(true);
    form->addRow(QString(), m_time);

    // Umfang: nur dieses Bild oder alle zu kleinen Bilder des Dokuments
    auto* scope = new QVBoxLayout;
    m_selectedOnly = new QRadioButton(tr("Nur das ausgewählte Bild"), this);
    m_selectedOnly->setObjectName(QStringLiteral("upscaleSelectedOnly"));
    m_selectedOnly->setChecked(true);
    scope->addWidget(m_selectedOnly);
    auto* allRow = new QHBoxLayout;
    m_all = new QRadioButton(tr("Alle Bilder unter"), this);
    m_all->setObjectName(QStringLiteral("upscaleAll"));
    m_threshold = new QSpinBox(this);
    m_threshold->setObjectName(QStringLiteral("upscaleThreshold"));
    m_threshold->setRange(50, 1200);
    m_threshold->setSingleStep(25);
    m_threshold->setValue(300);
    m_threshold->setSuffix(tr(" dpi"));
    m_threshold->setAccessibleName(tr("Schwelle in dpi"));
    allRow->addWidget(m_all);
    allRow->addWidget(m_threshold);
    allRow->addStretch(1);
    scope->addLayout(allRow);
    m_batchLabel = new QLabel(this);
    m_batchLabel->setObjectName(QStringLiteral("upscaleBatchCount"));
    m_batchLabel->setWordWrap(true);
    m_batchLabel->setIndent(22);
    scope->addWidget(m_batchLabel);
    form->addRow(tr("Bilder:"), scope);

    auto* note = new QLabel(tr("Die Grösse auf der Seite bleibt, wie sie ist; nur die Pixel werden ersetzt. Die KI ergänzt feine "
                               "Einzelheiten, die im Original fehlen. Alles wird auf diesem Rechner gerechnet."),
                            this);
    note->setObjectName(QStringLiteral("upscaleNote"));
    note->setWordWrap(true);
    right->addWidget(note);

    // Modelle fehlen: Download anbieten (einmalig, mit Prüfsumme)
    m_offer = new QFrame(this);
    m_offer->setObjectName(QStringLiteral("upscaleModelOffer"));
    m_offer->setFrameShape(QFrame::StyledPanel);
    auto* offerRows = new QVBoxLayout(m_offer);
    m_offerText = new QLabel(m_offer);
    m_offerText->setWordWrap(true);
    m_offerText->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    m_download = new QPushButton(tr("Modelle herunterladen"), m_offer);
    m_download->setObjectName(QStringLiteral("upscaleModelDownload"));
    m_downloadBar = new QProgressBar(m_offer);
    m_downloadBar->setRange(0, 1000);
    m_downloadBar->setTextVisible(false);
    m_downloadBar->hide();
    offerRows->addWidget(m_offerText);
    offerRows->addWidget(m_download);
    offerRows->addWidget(m_downloadBar);
    right->addWidget(m_offer);
    right->addStretch(1);
    rightPanel->setFixedWidth(380);

    auto* columns = new QHBoxLayout;
    columns->addLayout(left, 1);
    columns->addWidget(rightPanel, 0);
    m_buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_buttons->button(QDialogButtonBox::Ok)->setText(tr("Auflösung erhöhen"));
    m_buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    connect(m_buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    auto* layout = new QVBoxLayout(this);
    layout->addLayout(columns, 1);
    layout->addWidget(m_buttons);

    m_downloader = new ModelDownload(this);
    connect(m_download, &QPushButton::clicked, this, [this] {
        QList<const matting::Model*> missing;
        for (const matting::Model* m : {&matting::upscaleModel(), &matting::upscaleFastModel()})
            if (!matting::modelPresent(*m))
                missing << m;
        if (missing.isEmpty())
            return;
        m_download->setEnabled(false);
        m_downloadBar->setValue(0);
        m_downloadBar->show();
        m_downloader->start(missing);
    });
    connect(m_downloader, &ModelDownload::progress, m_downloadBar, [this](qint64 done, qint64 total) {
        if (total > 0)
            m_downloadBar->setValue(int(done * 1000 / total));
    });
    connect(m_downloader, &ModelDownload::finished, this, [this] {
        updateModelOffer();
        updateNumbers();
        schedulePreview();
    });
    connect(m_downloader, &ModelDownload::failed, this, [this](const QString& message) {
        m_offerText->setText(message);
        m_download->setEnabled(true);
        m_downloadBar->hide();
    });

    m_previewTimer = new QTimer(this);
    m_previewTimer->setSingleShot(true);
    m_previewTimer->setInterval(250);
    connect(m_previewTimer, &QTimer::timeout, this, &UpscaleDialog::startPreview);
    connect(m_target, &QComboBox::currentIndexChanged, this, [this] {
        updateNumbers();
        schedulePreview();
    });
    connect(m_quality, &QComboBox::currentIndexChanged, this, [this] {
        updateModelOffer();
        updateNumbers();
        schedulePreview();
    });
    connect(m_all, &QRadioButton::toggled, this, &UpscaleDialog::updateNumbers);
    connect(m_threshold, &QSpinBox::valueChanged, this, [this] {
        updateBatch();
        updateNumbers();
    });

    updateBatch();
    updateModelOffer();
    updateNumbers();
}

void UpscaleDialog::showEvent(QShowEvent* event)
{
    QDialog::showEvent(event);
    // erste Vorschau, sobald das Feld seine Grösse hat (der Ausschnitt füllt es 1:1)
    if (!m_shown) {
        m_shown = true;
        QTimer::singleShot(0, this, &UpscaleDialog::startPreview);
    }
}

UpscaleDialog::~UpscaleDialog()
{
    if (m_previewCancel)
        *m_previewCancel = true; // die Vorschau im Hintergrund hört nach der laufenden Kachel auf
    if (m_downloader)
        m_downloader->cancel();
}

upscale::Target UpscaleDialog::target() const
{
    return upscale::Target(m_target->currentData().toInt());
}

void UpscaleDialog::setTarget(upscale::Target target)
{
    m_target->setCurrentIndex(std::max(0, m_target->findData(int(target))));
}

upscale::Quality UpscaleDialog::quality() const
{
    return upscale::Quality(m_quality->currentData().toInt());
}

void UpscaleDialog::setQuality(upscale::Quality quality)
{
    m_quality->setCurrentIndex(std::max(0, m_quality->findData(int(quality))));
}

bool UpscaleDialog::allImages() const
{
    return m_all->isChecked();
}

void UpscaleDialog::setAllImages(bool on)
{
    (on ? m_all : m_selectedOnly)->setChecked(true);
}

int UpscaleDialog::threshold() const
{
    return m_threshold->value();
}

void UpscaleDialog::setThreshold(int dpi)
{
    m_threshold->setValue(dpi);
}

QSize UpscaleDialog::targetPixels() const
{
    return upscale::targetSize(m_pixels, upscale::factorFor(target(), m_dpi));
}

QList<UpscaleJob> UpscaleDialog::jobs() const
{
    QList<UpscaleJob> out;
    auto add = [&](NodeId id, const QString& key, const QSize& pixels, double dpi) {
        const double f = upscale::factorFor(target(), dpi);
        if (f < upscale::kMinFactor || pixels.isEmpty())
            return;
        out << UpscaleJob{id, key, pixels, upscale::targetSize(pixels, f), dpi * f};
    };
    if (!allImages()) {
        if (m_id != InvalidNodeId)
            add(m_id, m_key, m_pixels, m_dpi);
        return out;
    }
    for (const upscale::Candidate& c : m_batch)
        add(c.id, c.key, c.pixels, c.dpi);
    return out;
}

double UpscaleDialog::estimatedSeconds() const
{
    QSet<QString> seen;
    qint64 work = 0;
    for (const UpscaleJob& job : jobs()) {
        const QString id = job.key + QLatin1Char('/') + QString::number(job.target.width()) + QLatin1Char('x') + QString::number(job.target.height());
        if (seen.contains(id))
            continue;
        seen.insert(id);
        work += upscale::workPixels(job.pixels, job.target);
    }
    const Device& d = m_device[quality() == upscale::Quality::Fast ? 1 : 0];
    return work / 1e6 * secondsPerMegapixel(quality(), d.key, d.kind);
}

void UpscaleDialog::updateBatch()
{
    m_batch.clear();
    for (const upscale::Candidate& c : upscale::lowResolutionImages(m_editor.document(), m_threshold->value()))
        if (!m_editor.isLocked(c.id))
            m_batch << c;
    m_batchLabel->setText(tr("im Dokument (%n Bild(er), alle Seiten, Masterseite und Sprachen)", nullptr, int(m_batch.size())));
}

void UpscaleDialog::updateModelOffer()
{
    QString error;
    if (!matting::runtimeAvailable(&error) && !upscale::hasTestModel()) {
        m_offerText->setText(error);
        m_download->hide();
        m_offer->show();
        return;
    }
    qint64 bytes = 0;
    QString host;
    for (const matting::Model* m : {&matting::upscaleModel(), &matting::upscaleFastModel()})
        if (!matting::modelPresent(*m)) {
            bytes += m->bytes;
            host = QUrl(m->url).host();
        }
    if (bytes == 0 || upscale::hasTestModel()) {
        m_offer->hide();
        return;
    }
    // Der lange Ordnerpfad darf nach jedem Trennzeichen umbrechen
    QString folder = QDir::toNativeSeparators(matting::modelDirectory());
    const QString breakAfter = QString(QChar(0x200B));
    folder.replace(QLatin1Char('\\'), QLatin1Char('\\') + breakAfter).replace(QLatin1Char('/'), QLatin1Char('/') + breakAfter);
    m_offerText->setText(tr("Zum Hochrechnen braucht TANGENTA einmalig die Modelle «Real-ESRGAN» (Lizenz BSD-3-Clause, zusammen %1 MB). "
                            "Sie werden von %2 geladen, geprüft und unter %3 gespeichert. Ihre Bilder verlassen den Rechner nicht.")
                             .arg(bytes / 1000000)
                             .arg(host, folder));
    m_offerText->setMinimumHeight(std::max(0, m_offerText->heightForWidth(340)));
    m_download->show();
    m_download->setEnabled(!m_downloader->running());
    m_offer->show();
}

void UpscaleDialog::updateNumbers()
{
    const QLocale locale = uiLocale(); // 61,0 × 45,7 mm, (3,00 ×) auf Deutsch
    m_info->setText(tr("%1 × %2 Pixel, auf der Seite %3 × %4 mm")
                        .arg(m_pixels.width())
                        .arg(m_pixels.height())
                        .arg(locale.toString(m_placed.width(), 'f', 1), locale.toString(m_placed.height(), 'f', 1)));
    m_dpiLabel->setText(tr("<b>%1 dpi</b> wirksam bei dieser Grösse").arg(qRound(m_dpi)));
    const upscale::Target t = target();
    const bool dpiTarget = t == upscale::Target::Print300 || t == upscale::Target::Print400;
    const double wanted = t == upscale::Target::Print300 ? 300.0 : 400.0;
    const QList<UpscaleJob> list = jobs();
    // Ergebnis des ausgewählten Bildes
    const double rawFactor = dpiTarget ? (m_dpi > 0 ? wanted / m_dpi : 1.0) : (t == upscale::Target::Double ? 2.0 : 4.0);
    const double f = upscale::factorFor(t, m_dpi);
    const QSize out = targetPixels();
    const QString suffix = upscale::outputSuffix(imagepool::suffix(m_key), false);
    auto bytesFor = [this](const QSize& pixels, const QString& sfx) {
        if (m_bytesPerPixel > 0 && sfx == QLatin1String("jpg"))
            return qint64(double(pixels.width()) * pixels.height() * m_bytesPerPixel);
        return upscale::estimatedBytes(pixels, sfx);
    };
    QString result;
    if (f < upscale::kMinFactor) {
        result = tr("Hat schon %1 dpi: hier gibt es nichts zu tun.").arg(qRound(m_dpi));
    } else {
        result = tr("Ergebnis: %1 × %2 Pixel (%3 ×), %4 dpi, Datei etwa %5 MB")
                     .arg(out.width())
                     .arg(out.height())
                     .arg(locale.toString(f, 'f', f < 10 ? 2 : 1))
                     .arg(qRound(m_dpi * f))
                     .arg(megabytes(bytesFor(out, suffix)));
        if (rawFactor > upscale::kMaxFactor + 1e-9)
            result += QLatin1Char(' ') + tr("(höchstens %1-fach)").arg(int(upscale::kMaxFactor));
    }
    if (allImages()) {
        qint64 bytes = 0;
        for (const UpscaleJob& job : list)
            bytes += bytesFor(job.target, upscale::outputSuffix(imagepool::suffix(job.key), false));
        result = tr("%n Bild(er) werden hochgerechnet, Dateien zusammen etwa %1 MB.", nullptr, int(list.size())).arg(megabytes(bytes));
        if (list.size() < m_batch.size())
            result += QLatin1Char(' ') + tr("%n Bild(er) haben das Ziel schon erreicht.", nullptr, int(m_batch.size() - list.size()));
    }
    m_result->setText(result);
    const double seconds = estimatedSeconds();
    const Device& device = m_device[quality() == upscale::Quality::Fast ? 1 : 0];
    m_time->setText(list.isEmpty()          ? QString()
                    : device.label.isEmpty() ? tr("Dauer: %1 auf dem Prozessor dieses Rechners").arg(durationText(seconds))
                                             : tr("Dauer: %1 auf der Grafikkarte %2").arg(durationText(seconds), device.label));
    QString why;
    const bool ready = upscale::ready(quality(), &why);
    m_buttons->button(QDialogButtonBox::Ok)->setEnabled(ready && !list.isEmpty());
}

void UpscaleDialog::schedulePreview()
{
    if (m_previewCancel)
        *m_previewCancel = true;
    m_previewTimer->start();
}

void UpscaleDialog::startPreview()
{
    m_previewTimer->stop();
    const int generation = ++m_generation;
    if (m_previewCancel)
        *m_previewCancel = true;
    m_previewDone = false;
    if (m_source.isNull())
        return;
    // Ausschnitt so gross wie das Vorschaufeld (1:1 in der Zielauflösung), aus der Bildmitte
    QSize view(480, 360);
    if (m_preview->isVisible()) {
        const QSize area = m_preview->contentsRect().adjusted(2, 2, -2, -2).size() * m_preview->devicePixelRatioF();
        view = QSize(std::clamp(area.width(), 160, 640), std::clamp(area.height(), 120, 480));
    }
    const double f = std::max(1.0, upscale::factorFor(target(), m_dpi));
    const QSize src = m_source.size();
    const QSize cropSize(std::min(src.width(), int(std::ceil(view.width() / f))), std::min(src.height(), int(std::ceil(view.height() / f))));
    const QRect crop(QPoint((src.width() - cropSize.width()) / 2, (src.height() - cropSize.height()) / 2), cropSize);
    const QSize shown = upscale::targetSize(crop.size(), f);
    m_before = onWhite(m_source.copy(crop).scaled(shown, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    m_after = m_before;
    showPreviewImages();
    const upscale::Quality q = quality();
    if (f < upscale::kMinFactor || !upscale::ready(q)) {
        m_busy->hide();
        return;
    }
    // etwas Umgebung mitrechnen, damit am Rand des Ausschnitts nichts fehlt
    const int context = 8;
    const QRect withContext = crop.adjusted(-context, -context, context, context) & QRect(QPoint(0, 0), src);
    const QSize outSize = upscale::targetSize(withContext.size(), f);
    const QRect inner(QPoint(int(std::lround((crop.left() - withContext.left()) * f)), int(std::lround((crop.top() - withContext.top()) * f))),
                      shown);
    struct Result {
        QImage after;
        double secondsPerMp = 0;
        double bytesPerPixel = 0;
        QString device; // Rechenweg, auf dem gemessen wurde
    };
    auto cancel = std::make_shared<std::atomic<bool>>(false);
    m_previewCancel = cancel;
    auto result = std::make_shared<Result>();
    const QImage part = m_source.copy(withContext);
    const QString suffix = upscale::outputSuffix(imagepool::suffix(m_key), false);
    QPointer<UpscaleDialog> self(this);
    QTimer::singleShot(150, m_busy, [this, generation] {
        if (generation == m_generation && !m_previewDone) {
            m_busy->adjustSize();
            m_busy->show();
            m_busy->raise();
        }
    });
    QThreadPool::globalInstance()->start([self, generation, cancel, result, part, outSize, inner, shown, q, suffix] {
        const bool real = !upscale::hasTestModel();
        if (real && !cancel->load()) {
            // Modell vorher laden und einmal in Kachelgrösse rechnen: die Zeitmessung gilt dem Rechnen, nicht dem Laden (die
            // Grafikkarte übersetzt beim ersten Lauf ihre Programme, das dauert einige Sekunden)
            const int tile = upscale::automaticTiling(q).tile;
            const int w = std::min(tile, part.width()), h = std::min(tile, part.height());
            std::vector<float> in(std::size_t(3) * w * h, 0.5f), out;
            int ow = 0, oh = 0;
            matting::runImageModel(upscale::model(q), in, w, h, out, ow, oh);
        }
        QElapsedTimer clock;
        clock.start();
        const QImage full = upscale::upscale(part, outSize, q, cancel.get());
        if (!full.isNull()) {
            const double seconds = clock.elapsed() / 1000.0;
            const qint64 work = upscale::workPixels(part.size(), outSize);
            if (real && work >= 10000) {
                result->secondsPerMp = seconds / (work / 1e6);
                result->device = upscale::deviceKey(q);
            }
            QImage after = full.copy(inner);
            if (after.size() != shown)
                after = after.scaled(shown, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            result->after = onWhite(after);
            const QByteArray bytes = upscale::encode(result->after, suffix, 0);
            if (!bytes.isEmpty())
                result->bytesPerPixel = double(bytes.size()) / (double(shown.width()) * shown.height());
        }
        QMetaObject::invokeMethod(
            qApp,
            [self, generation, result, q] {
                if (!self || generation != self->m_generation)
                    return;
                self->m_busy->hide();
                if (result->after.isNull())
                    return;
                self->m_after = result->after;
                self->m_previewDone = true;
                // eigener Schlüssel: die Vorschau überschreibt keine Messung eines ganzen Laufs
                if (result->secondsPerMp > 0)
                    QSettings().setValue(previewSpeedSettingsKey(q, result->device), result->secondsPerMp);
                if (result->bytesPerPixel > 0)
                    self->m_bytesPerPixel = result->bytesPerPixel;
                self->showPreviewImages();
                self->updateNumbers();
                emit self->previewFinished();
            },
            Qt::QueuedConnection);
    });
}

void UpscaleDialog::showPreviewImages()
{
    if (m_before.isNull())
        return;
    m_preview->setImages(m_before, m_after, true);
    // Das Bild des Felds (Prüfungen lesen es über pixmap()); gezeichnet wird mit der verschiebbaren Teilung
    m_preview->setPixmap(QPixmap::fromImage(composite(m_before, m_after, m_preview->split())));
}

QHash<NodeId, QString> runUpscaleJobs(QWidget* parent, const QList<UpscaleJob>& jobs, upscale::Quality quality, bool* cancelled, QString* error)
{
    if (cancelled)
        *cancelled = false;
    // gleiche Datei mit gleichem Ziel nur einmal rechnen
    struct Unique {
        UpscaleJob job;
        QList<NodeId> ids;
    };
    QList<Unique> unique;
    QHash<QString, int> index;
    for (const UpscaleJob& job : jobs) {
        const QString id = job.key + QLatin1Char('/') + QString::number(job.target.width()) + QLatin1Char('x') + QString::number(job.target.height());
        if (const auto it = index.constFind(id); it != index.constEnd()) {
            unique[*it].ids << job.id;
            continue;
        }
        index.insert(id, int(unique.size()));
        unique << Unique{job, {job.id}};
    }
    if (unique.isEmpty())
        return {};
    struct State {
        std::atomic<bool> cancel{false};
        std::atomic<bool> done{false};
        std::atomic<int> current{0};
        QHash<NodeId, QString> keys;
        QString error;
        double seconds = 0;
        qint64 work = 0;
    };
    auto state = std::make_shared<State>();
    auto permille = std::make_shared<std::atomic<int>>(0);
    qint64 total = 0;
    for (const Unique& u : unique)
        total += std::max<qint64>(1, upscale::workPixels(u.job.pixels, u.job.target));
    QThreadPool::globalInstance()->start([state, permille, unique, quality, total] {
        busy::ThreadProgress tracking(permille);
        QElapsedTimer clock;
        clock.start();
        qint64 before = 0;
        for (int i = 0; i < unique.size(); ++i) {
            if (state->cancel)
                break;
            state->current = i;
            const UpscaleJob& job = unique[i].job;
            const qint64 work = std::max<qint64>(1, upscale::workPixels(job.pixels, job.target));
            QString err;
            const QString key = upscale::process(job.key, job.target, job.dpi, quality, &state->cancel,
                                                 [&](double f) { busy::report((before + f * work) / double(total)); }, &err);
            if (key.isEmpty()) {
                if (!state->cancel)
                    state->error = err;
                break;
            }
            for (NodeId id : unique[i].ids)
                state->keys.insert(id, key);
            before += work;
        }
        state->seconds = clock.elapsed() / 1000.0;
        state->work = before;
        state->done = true;
    });
    QApplication::setOverrideCursor(Qt::WaitCursor);
    auto restore = qScopeGuard([] { QApplication::restoreOverrideCursor(); });
    auto text = [&](int i) {
        return unique.size() > 1 ? QCoreApplication::translate("vek::UpscaleDialog", "Auflösung wird mit KI erhöht: Bild %1 von %2 …")
                                       .arg(i + 1)
                                       .arg(unique.size())
                                 : QCoreApplication::translate("vek::UpscaleDialog", "Auflösung wird mit KI erhöht …");
    };
    QProgressDialog progress(text(0), QCoreApplication::translate("vek::UpscaleDialog", "Abbrechen"), 0, 1000, parent);
    progress.setObjectName(QStringLiteral("upscaleProgress"));
    progress.setWindowTitle(QCoreApplication::translate("vek::UpscaleDialog", "Auflösung mit KI erhöhen"));
    progress.setMinimumWidth(380); // der Titel passt ganz in die Titelleiste
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(400);
    progress.setAutoClose(false);
    progress.setAutoReset(false);
    progress.setValue(0);
    QEventLoop loop;
    QTimer poll;
    poll.setInterval(50);
    QElapsedTimer clock;
    clock.start();
    QString shown;
    int shownValue = 0;
    QObject::connect(&poll, &QTimer::timeout, &loop, [&] {
        if (state->done) {
            loop.quit();
            return;
        }
        // 1000 schlösse das Fenster; der Fortschritt springt nie zurück (zweiter Durchlauf, nächstes Bild)
        const int v = shownValue = std::max(shownValue, std::clamp(permille->load(), 0, 999));
        // Restzeit, sobald sich der Fortschritt abschätzen lässt (das beste Modell braucht für ein Foto Minuten)
        QString label = text(state->current);
        if (v >= 20 && clock.elapsed() > 5000) {
            const double rest = clock.elapsed() / 1000.0 * (1000 - v) / v;
            label += QLatin1Char('\n') + QCoreApplication::translate("vek::UpscaleDialog", "Noch %1").arg(durationText(rest));
        }
        if (label != shown) {
            shown = label;
            progress.setLabelText(label);
        }
        progress.setValue(v);
        busy::step(v, 1000); // auch unten rechts in der Statusleiste
    });
    QObject::connect(&progress, &QProgressDialog::canceled, &loop, &QEventLoop::quit);
    poll.start();
    if (!state->done)
        loop.exec();
    poll.stop();
    if (!state->done) {
        // abgebrochen: die Rechnung hört nach der laufenden Kachel auf und wird verworfen
        state->cancel = true;
        if (cancelled)
            *cancelled = true;
        return {};
    }
    if (!state->error.isEmpty()) {
        if (error)
            *error = state->error;
        return {};
    }
    // gemessen auf dem Rechenweg, den das Modell zuletzt hatte (nach einem Rückfall der Prozessor)
    if (!upscale::hasTestModel() && state->work >= 100000 && state->seconds > 0)
        QSettings().setValue(speedSettingsKey(quality, upscale::deviceKey(quality)), state->seconds / (state->work / 1e6));
    return state->keys;
}

} // namespace vek
