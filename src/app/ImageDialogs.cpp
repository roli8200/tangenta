#include "ImageDialogs.h"
#include "Theme.h"
#include "ColorDialog.h"
#include "CorrectionDialogs.h"
#include <QSettings>
#include "Options.h"
#include "BitmapFrame.h"
#include "Busy.h"
#include "Matting.h"
#include "ModelDownload.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFrame>
#include <QUrl>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QCoreApplication>
#include <QApplication>
#include <QEventLoop>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QProgressBar>
#include <QProgressDialog>
#include <QScopeGuard>
#include <QPushButton>
#include <QScrollArea>
#include <QThreadPool>
#include <QSlider>
#include <QSpinBox>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWheelEvent>

#include <atomic>
#include <cmath>

#include <algorithm>

namespace vek {

namespace {

constexpr QSize kPreview(520, 380);
// Schärfere Vorschau: höchstens so viele Pixel (aus dem Original, im Hintergrund gerechnet)
constexpr double kSharpPixels = 4.0e6;

// Regler und Zahlenfeld nebeneinander, beide gekoppelt
QSlider* addSlider(QFormLayout* form, const SliderSpec& spec, QWidget* parent)
{
    if (!spec.choices.isEmpty()) {
        // Auswahl: ein unsichtbarer Regler hält den Wert (gleich wie bei den übrigen Reglern gespeichert)
        auto* combo = new QComboBox(parent);
        combo->addItems(spec.choices);
        auto* slider = new QSlider(Qt::Horizontal, parent);
        slider->setRange(0, int(spec.choices.size()) - 1);
        slider->setValue(spec.value);
        slider->hide();
        combo->setCurrentIndex(std::clamp(spec.value, 0, int(spec.choices.size()) - 1));
        QString name = spec.label;
        name.remove(QLatin1Char('&'));
        while (name.endsWith(QLatin1Char(':')) || name.endsWith(QLatin1Char(' ')))
            name.chop(1);
        combo->setAccessibleName(name);
        slider->setAccessibleName(name);
        QObject::connect(combo, &QComboBox::currentIndexChanged, slider, &QSlider::setValue);
        QObject::connect(slider, &QSlider::valueChanged, combo, &QComboBox::setCurrentIndex);
        // Auswahllisten (Stil) stehen oben, auch wenn sie in der Definition später kommen (ältere Dateien)
        const int row = form->property("vekChoiceRows").toInt();
        form->insertRow(row, spec.label, combo);
        form->setProperty("vekChoiceRows", row + 1);
        return slider;
    }
    auto* slider = new QSlider(Qt::Horizontal, parent);
    slider->setRange(spec.minimum, spec.maximum);
    slider->setValue(spec.value);
    slider->setMinimumWidth(170);
    auto* spin = new QSpinBox(parent);
    spin->setRange(spec.minimum, spec.maximum);
    spin->setValue(spec.value);
    QObject::connect(slider, &QSlider::valueChanged, spin, &QSpinBox::setValue);
    QObject::connect(spin, &QSpinBox::valueChanged, slider, &QSlider::setValue);
    // Die Beschriftung gehört zur Zeile, nicht zu Regler und Zahlenfeld: Namen für Bildschirmleser und Prüfstand
    QString name = spec.label;
    name.remove(QLatin1Char('&'));
    while (name.endsWith(QLatin1Char(':')) || name.endsWith(QLatin1Char(' ')))
        name.chop(1);
    slider->setAccessibleName(name);
    spin->setAccessibleName(name);
    auto* row = new QHBoxLayout;
    row->addWidget(slider, 1);
    row->addWidget(spin);
    form->addRow(spec.label, row);
    return slider;
}

} // namespace

QSlider* addEffectSlider(QFormLayout* form, const SliderSpec& spec, QWidget* parent)
{
    return addSlider(form, spec, parent);
}

// --- Histogramm ----------------------------------------------------------------------------

HistogramWidget::HistogramWidget(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(200, 64);
    // zeigt die Farben des Bildes (Kanäle addiert, Weiss = alle drei): in beiden Farbschemen gleich
    setObjectName(QStringLiteral("histogram"));
    setProperty("documentPreview", true);
}

void HistogramWidget::setImage(const QImage& image)
{
    m_counts = adjust::histogram(image);
    update();
}

void HistogramWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(0x50, 0x50, 0x50));
    int peak = 1;
    for (const auto& channel : m_counts)
        for (int i = 1; i < 255; ++i) // die Ränder (reines Schwarz/Weiss) bestimmen den Massstab nicht
            peak = std::max(peak, channel[std::size_t(i)]);
    const QColor colors[3] = {QColor(255, 60, 60, 160), QColor(60, 230, 60, 160), QColor(70, 110, 255, 160)};
    p.setRenderHint(QPainter::Antialiasing);
    p.setCompositionMode(QPainter::CompositionMode_Plus);
    for (int c = 0; c < 3; ++c) {
        QPainterPath path(QPointF(0, height()));
        for (int i = 0; i < 256; ++i) {
            const double h = std::min(1.0, double(m_counts[std::size_t(c)][std::size_t(i)]) / peak) * (height() - 2);
            path.lineTo(i * (width() - 1) / 255.0, height() - h);
        }
        path.lineTo(width(), height());
        p.fillPath(path, colors[c]);
    }
}

// --- Vorschaufeld --------------------------------------------------------------------------

namespace {

void drawChecker(QPainter& p, const QRectF& area)
{
    p.save();
    p.setClipRect(area);
    const int step = 8;
    for (int y = int(area.top()); y < area.bottom(); y += step)
        for (int x = int(area.left()); x < area.right(); x += step)
            p.fillRect(x, y, step, step, (((x - int(area.left())) + (y - int(area.top()))) / step) % 2 ? QColor(204, 204, 204)
                                                                                                     : QColor(255, 255, 255));
    p.restore();
}

} // namespace

PreviewView::PreviewView(QWidget* parent) : QLabel(parent)
{
    setFrameShape(QFrame::StyledPanel);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMouseTracking(true);
    // Bedienhinweis nicht als Tooltip über dem Bild (Video 60: blitzte beim Warten mitten in der Vorschau auf), sondern
    // beim Knopf «Ganzes Bild» unter der Vorschau
}

QSize PreviewView::sizeHint() const
{
    return QSize(528, 388);
}

QSize PreviewView::minimumSizeHint() const
{
    return QSize(320, 240);
}

void PreviewView::setImages(const QImage& before, const QImage& after, bool split)
{
    const bool sizeChanged = after.size() != m_after.size();
    m_before = before;
    m_after = after;
    m_split = split;
    if (sizeChanged)
        m_center = QPointF(after.width() / 2.0, after.height() / 2.0);
    update();
}

void PreviewView::setSplit(double at)
{
    m_splitAt = std::clamp(at, 0.0, 1.0);
    update();
    if (changed)
        changed();
}

QRectF PreviewView::imageRect() const
{
    const QRectF area = contentsRect().adjusted(2, 2, -2, -2);
    if (m_after.isNull() || area.isEmpty())
        return {};
    const double fit = std::min(area.width() / m_after.width(), area.height() / m_after.height());
    const double scale = fit * m_zoom;
    const QSizeF size(m_after.width() * scale, m_after.height() * scale);
    if (m_zoom <= 1.0)
        return QRectF(area.center() - QPointF(size.width() / 2, size.height() / 2), size);
    return QRectF(area.center() - m_center * scale, size);
}

void PreviewView::clampCenter()
{
    const QRectF area = contentsRect().adjusted(2, 2, -2, -2);
    if (m_after.isNull() || area.isEmpty())
        return;
    const double fit = std::min(area.width() / m_after.width(), area.height() / m_after.height());
    const double scale = fit * m_zoom;
    // die Mitte so begrenzen, dass kein unnötiger Rand entsteht
    const double halfW = area.width() / 2 / scale, halfH = area.height() / 2 / scale;
    const double w = m_after.width(), h = m_after.height();
    m_center.setX(halfW * 2 >= w ? w / 2 : std::clamp(m_center.x(), halfW, w - halfW));
    m_center.setY(halfH * 2 >= h ? h / 2 : std::clamp(m_center.y(), halfH, h - halfH));
}

void PreviewView::setZoom(double zoom, const QPointF& anchor)
{
    zoom = std::clamp(zoom, 1.0, 16.0);
    if (m_after.isNull()) {
        m_zoom = zoom;
        return;
    }
    // der Bildpunkt unter dem Anker (sonst unter der Mitte) bleibt stehen
    const QRectF area = contentsRect().adjusted(2, 2, -2, -2);
    const QPointF at = anchor.x() < 0 ? area.center() : anchor;
    const QPointF image = toImage(at);
    m_zoom = zoom;
    const double fit = std::min(area.width() / m_after.width(), area.height() / m_after.height());
    const double scale = fit * m_zoom;
    m_center = image - (at - area.center()) / scale;
    clampCenter();
    update();
    if (changed)
        changed();
}

QPointF PreviewView::toImage(const QPointF& widget) const
{
    const QRectF r = imageRect();
    if (r.isEmpty())
        return {-1, -1};
    return QPointF((widget.x() - r.left()) / r.width() * m_after.width(), (widget.y() - r.top()) / r.height() * m_after.height());
}

double PreviewView::splitX() const
{
    const QRectF r = imageRect();
    return r.left() + m_splitAt * r.width();
}

void PreviewView::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    drawFrame(&p);
    const QRectF area = contentsRect();
    // Fläche um das Bild: im dunklen Schema wie die Ablage um die Seite
    p.fillRect(area, theme::isDark() ? theme::color(theme::Ui::Desk) : palette().color(QPalette::Mid).lighter(150));
    const QRectF r = imageRect();
    if (r.isEmpty())
        return;
    p.setClipRect(area.adjusted(1, 1, -1, -1));
    if (m_after.hasAlphaChannel() || (m_split && m_before.hasAlphaChannel()))
        drawChecker(p, r);
    p.setRenderHint(QPainter::SmoothPixmapTransform, m_zoom < 3.0);
    p.drawImage(r, m_after);
    if (!m_split || m_before.isNull())
        return;
    const double x = splitX();
    p.save();
    p.setClipRect(QRectF(r.left(), r.top(), std::max(0.0, x - r.left()), r.height()).intersected(area));
    p.drawImage(r, m_before);
    p.restore();
    // Teilungslinie mit Griff (mittig im sichtbaren Teil)
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF visible = r.intersected(area);
    p.setPen(QPen(QColor(0, 0, 0, 120), 3));
    p.drawLine(QPointF(x, visible.top()), QPointF(x, visible.bottom()));
    p.setPen(QPen(Qt::white, 1.5));
    p.drawLine(QPointF(x, visible.top()), QPointF(x, visible.bottom()));
    const QPointF c(x, visible.center().y());
    p.setBrush(Qt::white);
    p.setPen(QPen(QColor(0, 0, 0, 150), 1));
    p.drawEllipse(c, 11, 11);
    p.setBrush(QColor(60, 60, 60));
    p.setPen(Qt::NoPen);
    p.drawPolygon(QPolygonF({c + QPointF(-8, 0), c + QPointF(-3, -4.5), c + QPointF(-3, 4.5)}));
    p.drawPolygon(QPolygonF({c + QPointF(8, 0), c + QPointF(3, -4.5), c + QPointF(3, 4.5)}));
    // Beschriftung oben
    QFont f = font();
    f.setPointSizeF(f.pointSizeF() * 0.9);
    p.setFont(f);
    const QString before = QCoreApplication::translate("vek::ImagePreviewDialog", "Vorher");
    const QString after = QCoreApplication::translate("vek::ImagePreviewDialog", "Nachher");
    const QFontMetrics fm(f);
    auto tag = [&](const QString& text, double left) {
        const QRectF box(left, visible.top() + 6, fm.horizontalAdvance(text) + 10, fm.height() + 4);
        p.setBrush(QColor(0, 0, 0, 140));
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(box, 3, 3);
        p.setPen(Qt::white);
        p.drawText(box, Qt::AlignCenter, text);
    };
    if (x - visible.left() > fm.horizontalAdvance(before) + 24)
        tag(before, std::max(visible.left() + 6, x - fm.horizontalAdvance(before) - 22));
    if (visible.right() - x > fm.horizontalAdvance(after) + 24)
        tag(after, x + 8);
}

void PreviewView::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton)
        return QLabel::mousePressEvent(event);
    const QPointF pos = event->position();
    if (m_split && std::abs(pos.x() - splitX()) <= 12) {
        m_drag = Drag::Split;
    } else if (m_zoom > 1.0) {
        m_drag = Drag::Pan;
        setCursor(Qt::ClosedHandCursor);
    } else {
        // Klick ins Bild bei Vorher/Nachher: Teilung dorthin
        if (m_split) {
            const QRectF r = imageRect();
            setSplit((pos.x() - r.left()) / r.width());
            m_drag = Drag::Split;
        }
        return;
    }
    m_dragStart = pos;
    m_centerStart = m_center;
}

void PreviewView::mouseMoveEvent(QMouseEvent* event)
{
    const QPointF pos = event->position();
    if (m_drag == Drag::Split) {
        const QRectF r = imageRect();
        setSplit((pos.x() - r.left()) / r.width());
        return;
    }
    if (m_drag == Drag::Pan) {
        const QRectF r = imageRect();
        const double scale = r.width() / m_after.width();
        m_center = m_centerStart - (pos - m_dragStart) / scale;
        clampCenter();
        update();
        return;
    }
    // Sanduhr bleibt, solange gerechnet wird; Pipette (Kreuz) bleibt
    const Qt::CursorShape shape = cursor().shape();
    if ((shape != Qt::CrossCursor && shape != Qt::WaitCursor) || !testAttribute(Qt::WA_SetCursor))
        setCursor(m_split && std::abs(pos.x() - splitX()) <= 12 ? Qt::SplitHCursor
                  : m_zoom > 1.0                                 ? Qt::OpenHandCursor
                                                                 : Qt::ArrowCursor);
}

void PreviewView::mouseReleaseEvent(QMouseEvent* event)
{
    if (m_drag == Drag::Pan)
        setCursor(Qt::OpenHandCursor);
    m_drag = Drag::None;
    QLabel::mouseReleaseEvent(event);
}

void PreviewView::mouseDoubleClickEvent(QMouseEvent*)
{
    setZoom(m_zoom > 1.0 ? 1.0 : 3.0);
}

void PreviewView::wheelEvent(QWheelEvent* event)
{
    const double steps = event->angleDelta().y() / 120.0;
    if (steps == 0)
        return;
    setZoom(m_zoom * std::pow(1.25, steps), event->position());
    event->accept();
}

// --- Grundlage mit Vorschau ----------------------------------------------------------------

ImagePreviewDialog::ImagePreviewDialog(const QString& title, const QImage& image, QWidget* parent)
    : QDialog(parent), m_original(image.convertToFormat(QImage::Format_RGBA64))
{
    setWindowTitle(title);
    // Vorschau auf einer verkleinerten Kopie, damit die Regler flüssig bleiben
    setPreviewResolution(kPreview);
    m_preview = new PreviewView(this);
    m_preview->setObjectName(QStringLiteral("livePreview"));
    m_preview->setAccessibleName(tr("Vorschau"));
    m_preview->installEventFilter(this);
    // Vorschau gebündelt kurz nach der letzten Änderung rechnen: ein Klick auf OK direkt nach einer
    // Eingabe wird so nicht von der Rechnung aufgehalten (und geht nicht verloren)
    m_previewTimer = new QTimer(this);
    m_previewTimer->setSingleShot(true);
    m_previewTimer->setInterval(60);
    connect(m_previewTimer, &QTimer::timeout, this, &ImagePreviewDialog::renderPreview);
    m_settings = new QWidget(this);
    m_histogram = new HistogramWidget(this);
    // Hinweis oben links in der Vorschau, solange im Hintergrund gerechnet wird
    m_busy = new QLabel(tr("Vorschau wird berechnet …"), m_preview);
    m_busy->setObjectName(QStringLiteral("previewBusy"));
    m_busy->setStyleSheet(QStringLiteral("QLabel { background: rgba(0,0,0,160); color: white; padding: 3px 8px; border-radius: 3px; }"));
    m_busy->move(8, 8);
    m_busy->hide();
    // Fortschritt unter der Vorschau (Effekte melden ihren Anteil; sonst läuft der Balken unbestimmt)
    m_bar = new QProgressBar(this);
    m_bar->setObjectName(QStringLiteral("previewProgress"));
    m_bar->setMaximumWidth(220);
    m_bar->setMaximumHeight(16);
    m_bar->setTextVisible(true);
    m_bar->hide();
    m_poll = new QTimer(this);
    m_poll->setInterval(120);
    connect(m_poll, &QTimer::timeout, this, &ImagePreviewDialog::showProgress);
}

void ImagePreviewDialog::setPreviewResolution(const QSize& limit)
{
    m_small = m_original.width() > limit.width() || m_original.height() > limit.height()
                  ? m_original.scaled(limit, Qt::KeepAspectRatio, Qt::SmoothTransformation)
                  : m_original;
    if (m_previewTimer)
        refreshPreview();
}

void ImagePreviewDialog::finishLayout()
{
    // Optionen > Global > Bitmap Effects: Vorschaumethode beim Öffnen
    m_mode = new QComboBox(this);
    m_mode->addItems({tr("Nur Ergebnis"), tr("Vorher/Nachher")});
    QSettings settings;
    const Options& o = Options::instance();
    switch (o.integer(QStringLiteral("global/bitmapfx/preview"))) {
    case 1: m_mode->setCurrentIndex(1); break;
    case 3: m_mode->setCurrentIndex(std::clamp(settings.value(QStringLiteral("bitmapfx/previewMode")).toInt(), 0, 1)); break;
    default: m_mode->setCurrentIndex(0); break;
    }
    connect(m_mode, &QComboBox::currentIndexChanged, this, [this](int i) {
        QSettings().setValue(QStringLiteral("bitmapfx/previewMode"), i);
        refreshPreview();
    });
    // Zuletzt verwendete Werte je Dialog
    const QList<QSlider*> sliders = m_settings->findChildren<QSlider*>();
    const QString key = QStringLiteral("bitmapfx/values/") + windowTitle();
    if (o.flag(QStringLiteral("global/bitmapfx/lastValues"))) {
        const QVariantList last = settings.value(key).toList();
        for (int i = 0; i < sliders.size() && i < last.size(); ++i)
            sliders[i]->setValue(last[i].toInt());
    }
    connect(this, &QDialog::accepted, this, [sliders, key] {
        QVariantList values;
        for (const QSlider* s : sliders)
            values << s->value();
        QSettings().setValue(key, values);
    });

    // links die Vorschau (wächst mit dem Fenster), darunter Vorschauart und Zoom
    auto* left = new QVBoxLayout;
    left->addWidget(m_preview, 1);
    auto* under = new QHBoxLayout;
    under->addWidget(m_mode);
    under->addWidget(m_bar);
    under->addStretch(1);
    auto zoomButton = [this, under](const QString& text, const QString& tip, std::function<void()> fn) {
        auto* b = new QToolButton(this);
        b->setText(text);
        b->setToolTip(tip);
        b->setAccessibleName(tip);
        b->setAutoRaise(true);
        connect(b, &QToolButton::clicked, this, fn);
        under->addWidget(b);
        return b;
    };
    zoomButton(QStringLiteral("−"), tr("Verkleinern"), [this] { m_preview->setZoom(m_preview->zoom() / 1.5); });
    zoomButton(QStringLiteral("+"), tr("Vergrössern"), [this] { m_preview->setZoom(m_preview->zoom() * 1.5); });
    zoomButton(tr("Ganzes Bild"), tr("Ganzes Bild zeigen") + QLatin1Char('\n')
                                      + QCoreApplication::translate("vek::ImagePreviewDialog",
                                                                    "Mausrad: zoomen · Ziehen: verschieben · Doppelklick: ganzes Bild"),
               [this] { m_preview->setZoom(1.0); });
    left->addLayout(under);
    // rechts die Einstellungen in fester Breite: beim Verbreitern wächst nur das Bild
    auto* rightPanel = new QWidget(this);
    rightPanel->setObjectName(QStringLiteral("settingsPanel"));
    auto* right = new QVBoxLayout(rightPanel);
    right->setContentsMargins(0, 0, 0, 0);
    right->addWidget(m_settings);
    right->addWidget(m_histogram);
    right->addStretch(1);
    rightPanel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    auto* columns = new QHBoxLayout;
    columns->addLayout(left, 1);
    columns->addWidget(rightPanel, 0);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    auto* layout = new QVBoxLayout(this);
    layout->addLayout(columns);
    layout->addWidget(buttons);
    refreshPreview();
}

int ImagePreviewDialog::previewMode() const
{
    return m_mode ? m_mode->currentIndex() : 0;
}

void ImagePreviewDialog::setPreviewMode(int mode)
{
    if (m_mode)
        m_mode->setCurrentIndex(std::clamp(mode, 0, 1));
}

QImage ImagePreviewDialog::previewImage() const
{
    // Ausstehende Vorschau zuerst rechnen
    auto* self = const_cast<ImagePreviewDialog*>(this);
    if (m_previewTimer->isActive())
        self->renderPreview();
    if (m_smallPending) {
        // Läuft noch im Hintergrund: hier gleich rechnen (die Hintergrundrechnung wird verworfen)
        const int generation = ++self->m_generation;
        self->m_smallPending = false;
        self->setBusy(false);
        self->showPreview(process(m_small));
        self->renderSharp(generation);
    }
    return m_shown;
}

void ImagePreviewDialog::beginPick(std::function<void(const Color&)> done)
{
    m_pick = std::move(done);
    m_preview->setCursor(Qt::CrossCursor);
}

bool ImagePreviewDialog::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_preview && m_pick && event->type() == QEvent::MouseButtonPress) {
        if (m_previewTimer->isActive())
            renderPreview();
        const auto* e = static_cast<QMouseEvent*>(event);
        // gemessen wird immer im Original (auch bei Vorher/Nachher und gezoomt)
        const QPoint at = (m_preview->toImage(e->position()) / m_viewScale).toPoint();
        if (e->button() != Qt::LeftButton || !QRect(QPoint(0, 0), m_small.size()).contains(at))
            return true;
        const QColor c = m_small.pixelColor(at);
        auto done = std::move(m_pick);
        m_pick = nullptr;
        m_preview->unsetCursor();
        done(Color(quint8(c.red()), quint8(c.green()), quint8(c.blue())));
        return true;
    }
    return QDialog::eventFilter(watched, event);
}

void ImagePreviewDialog::refreshPreview()
{
    m_previewTimer->start();
}

void ImagePreviewDialog::setBusy(bool busy)
{
    if (!busy && !m_smallPending && !m_sharpPending) {
        m_busy->hide();
        m_bar->hide();
        m_poll->stop();
        unsetCursor();
        if (m_pick)
            m_preview->setCursor(Qt::CrossCursor);
        else
            m_preview->unsetCursor();
        return;
    }
    if (!busy)
        return;
    // Sanduhr sofort (ROKA: man muss sehen, dass TANGENTA rechnet); Hinweis und Balken nach einem Augenblick, schnelle
    // Effekte flackern sonst
    setCursor(Qt::BusyCursor);
    if (!m_pick)
        m_preview->setCursor(Qt::WaitCursor);
    const int generation = m_generation;
    QTimer::singleShot(150, m_busy, [this, generation] {
        if (generation != m_generation || (!m_smallPending && !m_sharpPending))
            return;
        m_busy->setText(m_smallPending ? tr("Vorschau wird berechnet …") : tr("Vorschau wird verfeinert …"));
        m_busy->adjustSize();
        m_busy->show();
        m_busy->raise();
        showProgress();
        m_bar->show();
        m_poll->start();
    });
}

void ImagePreviewDialog::showProgress()
{
    const int v = m_jobProgress ? m_jobProgress->load() : -1;
    if (v < 0) {
        m_bar->setRange(0, 0); // unbestimmt: läuft hin und her
        return;
    }
    m_bar->setRange(0, 1000);
    m_bar->setValue(v);
    m_bar->setFormat(QStringLiteral("%1 %").arg(v / 10));
}

void ImagePreviewDialog::renderPreview()
{
    m_previewTimer->stop();
    const int generation = ++m_generation;
    const auto job = processor();
    if (!job) {
        showPreview(process(m_small));
        return;
    }
    // Im Hintergrund: die Regler bleiben flüssig, auch wenn ein Effekt Sekunden braucht. Bis das erste Ergebnis
    // da ist, zeigt die Vorschau das Bild ohne Effekt statt eines leeren Felds
    if (m_shown.isNull())
        showPreview(m_small);
    m_smallPending = true;
    m_sharpPending = false;
    auto progress = std::make_shared<std::atomic<int>>(-1);
    m_jobProgress = progress;
    setBusy(true);
    QPointer<ImagePreviewDialog> self(this);
    QThreadPool::globalInstance()->start([self, job, small = m_small, generation, progress] {
        busy::ThreadProgress tracking(progress);
        const QImage result = job(small);
        QMetaObject::invokeMethod(
            qApp,
            [self, result, generation] {
                if (!self || generation != self->m_generation || !self->m_smallPending)
                    return; // Dialog zu oder schon neuer gerechnet
                self->m_smallPending = false;
                self->setBusy(false);
                self->showPreview(result);
                self->renderSharp(generation);
            },
            Qt::QueuedConnection);
    });
}

void ImagePreviewDialog::renderSharp(int generation)
{
    const auto job = processor();
    if (!job || m_original.width() <= m_small.width())
        return;
    // So scharf, wie das Feld (mit Reserve für das Hineinzoomen) es zeigen kann
    const QSizeF view = QSizeF(m_preview->size()) * m_preview->devicePixelRatioF() * 2.0;
    QSizeF want = QSizeF(m_original.size()).scaled(view, Qt::KeepAspectRatio);
    if (want.width() * want.height() > kSharpPixels)
        want *= std::sqrt(kSharpPixels / (want.width() * want.height()));
    if (want.width() >= m_original.width())
        want = m_original.size();
    if (want.width() < m_small.width() * 1.25)
        return; // kaum schärfer: nicht der Mühe wert
    const QSize size = want.toSize();
    m_sharpPending = true;
    auto progress = std::make_shared<std::atomic<int>>(-1);
    m_jobProgress = progress;
    setBusy(true);
    QPointer<ImagePreviewDialog> self(this);
    QThreadPool::globalInstance()->start([self, job, original = m_original, size, generation, progress] {
        busy::ThreadProgress tracking(progress);
        const QImage before =
            size == original.size() ? original : original.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        const QImage after = job(before);
        QMetaObject::invokeMethod(
            qApp,
            [self, before, after, generation] {
                if (!self || generation != self->m_generation)
                    return;
                self->m_sharpPending = false;
                self->setBusy(false);
                if (after.isNull())
                    return;
                self->m_viewScale = double(before.width()) / std::max(1, self->m_small.width());
                self->m_preview->setImages(before, after, self->previewMode() == 1);
            },
            Qt::QueuedConnection);
    });
}

void ImagePreviewDialog::showPreview(const QImage& result)
{
    m_histogram->setImage(result);
    m_shown = result;
    m_result = result;
    m_viewScale = 1.0;
    m_preview->setImages(m_small, result, previewMode() == 1);
    if (previewMode() == 1) {
        // Vorher/Nachher: links das Original, rechts das Ergebnis, an der Teilung des Vorschaufelds
        QImage split = m_small.convertToFormat(QImage::Format_ARGB32_Premultiplied);
        QPainter p(&split);
        const int half = int(std::lround(split.width() * m_preview->split()));
        p.drawImage(QRect(half, 0, split.width() - half, split.height()), result,
                    QRect(half, 0, split.width() - half, split.height()));
        p.setPen(QPen(Qt::white, 1));
        p.drawLine(half, 0, half, split.height());
        p.end();
        m_shown = split;
    }
    if (m_shown.hasAlphaChannel()) {
        // Durchsichtiges (z.B. freigestellt) wie üblich auf Schachbrett zeigen
        QImage board(m_shown.size(), QImage::Format_RGB32);
        QPainter p(&board);
        for (int y = 0; y < board.height(); y += 8)
            for (int x = 0; x < board.width(); x += 8)
                p.fillRect(x, y, 8, 8, ((x + y) / 8) % 2 ? QColor(204, 204, 204) : QColor(255, 255, 255));
        p.drawImage(0, 0, m_shown);
        p.end();
        m_preview->setPixmap(QPixmap::fromImage(board));
        return;
    }
    m_preview->setPixmap(QPixmap::fromImage(m_shown));
}

// --- Bildanpassungseditor -----------------------------------------------------------------

ImageAdjustDialog::ImageAdjustDialog(const QImage& image, QWidget* parent)
    : ImagePreviewDialog(tr("Bildanpassungseditor"), image, parent)
{
    auto* layout = new QVBoxLayout(settingsArea());
    layout->setContentsMargins(0, 0, 0, 0);
    auto* autoButton = new QPushButton(tr("Automatische Anpassung"), this);
    autoButton->setCheckable(true);
    m_autoButton = autoButton;
    layout->addWidget(autoButton);
    auto* form = new QFormLayout;
    for (const QString& name : {tr("Temperatur:"), tr("Tönung:"), tr("Sättigung:"), tr("Helligkeit:"), tr("Kontrast:"),
                                tr("Glanzlichter:"), tr("Schatten:"), tr("Mitteltöne:")})
        m_sliders << addSlider(form, SliderSpec{name}, this);
    layout->addLayout(form);
    auto* reset = new QPushButton(tr("Auf Original zurücksetzen"), this);
    layout->addWidget(reset);
    for (QSlider* s : std::as_const(m_sliders))
        connect(s, &QSlider::valueChanged, this, &ImageAdjustDialog::refreshPreview);
    connect(autoButton, &QPushButton::toggled, this, [this](bool on) {
        m_auto = on;
        refreshPreview();
    });
    connect(reset, &QPushButton::clicked, this, [this, autoButton] {
        autoButton->setChecked(false);
        setBasic(adjust::Basic());
    });
    finishLayout();
}

adjust::Basic ImageAdjustDialog::basic() const
{
    adjust::Basic b;
    int* fields[] = {&b.temperature, &b.tint, &b.saturation, &b.brightness, &b.contrast, &b.highlights, &b.shadows, &b.midtones};
    for (int i = 0; i < m_sliders.size(); ++i)
        *fields[i] = m_sliders[i]->value();
    return b;
}

void ImageAdjustDialog::setBasic(const adjust::Basic& b)
{
    const int values[] = {b.temperature, b.tint, b.saturation, b.brightness, b.contrast, b.highlights, b.shadows, b.midtones};
    // Ohne Signalsperre, damit die Zahlenfelder mitlaufen; jede Änderung frischt die Vorschau auf
    for (int i = 0; i < m_sliders.size(); ++i)
        m_sliders[i]->setValue(values[i]);
    refreshPreview();
}

void ImageAdjustDialog::setAutoAdjust(bool on)
{
    m_autoButton->setChecked(on);
}

QImage ImageAdjustDialog::process(const QImage& image) const
{
    return adjust::apply(m_auto ? adjust::autoAdjust(image) : image, basic());
}

// --- Effekt mit Reglern --------------------------------------------------------------------

EffectDialog::EffectDialog(const QString& title, const QImage& image, const QList<SliderSpec>& sliders, Function fn,
                           QWidget* parent)
    : ImagePreviewDialog(title, image, parent),
      m_fn([fn = std::move(fn)](const QImage& i, const QList<int>& v, const QList<Color>&) { return fn(i, v); })
{
    build({}, sliders);
}

EffectDialog::EffectDialog(const QString& title, const QImage& image, const QList<ColorSpec>& colors,
                           const QList<SliderSpec>& sliders, ColorFunction fn, QWidget* parent)
    : ImagePreviewDialog(title, image, parent), m_fn(std::move(fn))
{
    build(colors, sliders);
}

void EffectDialog::build(const QList<ColorSpec>& colors, const QList<SliderSpec>& sliders)
{
    auto* layout = new QVBoxLayout(settingsArea());
    layout->setContentsMargins(0, 0, 0, 0);
    auto* form = new QFormLayout;
    for (const ColorSpec& spec : colors) {
        const int index = int(m_colors.size());
        m_colors << spec.value;
        auto* button = new QPushButton(this);
        button->setMinimumWidth(120);
        m_colorButtons << button;
        form->addRow(spec.label, button);
        showColor(index);
        connect(button, &QPushButton::clicked, this, [this, index, label = spec.label] {
            if (const std::optional<Color> c = ColorDialog::getColor(this, label, m_colors[index])) {
                m_colors[index] = *c;
                showColor(index);
                refreshPreview();
            }
        });
    }
    for (const SliderSpec& spec : sliders)
        m_sliders << addSlider(form, spec, this);
    if (sliders.size() > 7) {
        // viele Regler (Künstlerische Striche): im Rollbereich, damit der Dialog auf jeden Bildschirm passt
        auto* holder = new QWidget(this);
        holder->setLayout(form);
        auto* scroll = new QScrollArea(this);
        scroll->setObjectName(QStringLiteral("effectSettingsScroll"));
        scroll->setWidget(holder);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setMinimumWidth(holder->sizeHint().width() + 24);
        scroll->setMinimumHeight(std::min(420, holder->sizeHint().height() + 8));
        layout->addWidget(scroll, 1);
    } else {
        layout->addLayout(form);
    }
    auto* reset = new QPushButton(tr("Zurücksetzen"), this);
    layout->addWidget(reset);
    for (QSlider* s : std::as_const(m_sliders))
        connect(s, &QSlider::valueChanged, this, &EffectDialog::refreshPreview);
    connect(reset, &QPushButton::clicked, this, [this, sliders, colors] {
        QList<Color> defaultColors;
        for (const ColorSpec& spec : colors)
            defaultColors << spec.value;
        setColors(defaultColors);
        QList<int> defaults;
        for (const SliderSpec& spec : sliders)
            defaults << spec.value;
        setValues(defaults);
    });
    finishLayout();
}

void EffectDialog::offerDrawingModels()
{
    QList<const matting::Model*> missing;
    for (const matting::Model* m : {&matting::lineArtModel(), &matting::sketchModel(), &matting::depthModel()})
        if (!matting::modelPresent(*m))
            missing << m;
    auto* layout = qobject_cast<QVBoxLayout*>(settingsArea()->layout());
    if (missing.isEmpty() || !layout || !matting::runtimeAvailable(nullptr))
        return;
    qint64 bytes = 0;
    for (const matting::Model* m : std::as_const(missing))
        bytes += m->bytes;
    auto* box = new QFrame(this);
    box->setObjectName(QStringLiteral("drawingModelOffer"));
    box->setFrameShape(QFrame::StyledPanel);
    auto* rows = new QVBoxLayout(box);
    // Der lange Ordnerpfad darf nach jedem Trennzeichen umbrechen (sonst ragte er über das Feld hinaus)
    QString folder = QDir::toNativeSeparators(matting::modelDirectory());
    const QString breakAfter = QString(QChar(0x200B)); // unsichtbare Umbruchstelle
    folder.replace(QLatin1Char('\\'), QLatin1Char('\\') + breakAfter).replace(QLatin1Char('/'), QLatin1Char('/') + breakAfter);
    auto* text = new QLabel(tr("Mit den Zeichenmodellen «Informative Drawings» (Lizenz MIT) zieht TANGENTA die Linien wie von Hand, "
                               "mit dem Tiefenmodell «Depth Anything V2» (Apache-2.0) sieht es, was vorne liegt und was in der Ferne "
                               "nur angedeutet wird (zusammen %1 MB). Sie werden einmalig von %2 geladen, geprüft und unter %3 "
                               "gespeichert. Ohne sie rechnet TANGENTA selbst.")
                                .arg(bytes / 1000000)
                                .arg(QUrl(missing.first()->url).host(), folder),
                            box);
    text->setWordWrap(true);
    text->setMaximumWidth(360);
    // so hoch wie der umbrochene Text braucht (Video 60: erste und letzte Zeile halb abgeschnitten)
    text->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    text->setMinimumHeight(text->heightForWidth(360));
    auto* button = new QPushButton(tr("Zeichenmodelle herunterladen"), box);
    button->setObjectName(QStringLiteral("drawingModelDownload"));
    auto* bar = new QProgressBar(box);
    bar->setRange(0, 1000);
    bar->setTextVisible(false);
    bar->hide();
    rows->addWidget(text);
    rows->addWidget(button);
    rows->addWidget(bar);
    layout->insertWidget(0, box);
    // Den Platz für den Hinweis gibt das Histogramm her, solange er steht: sonst passte der Dialog mit 13 Reglern nicht mehr
    // auf 1366 x 768 (Prüfstand mit ONNX Runtime, aber ohne Zeichenmodelle: 781 px hoch)
    if (histogram())
        histogram()->hide();
    auto* download = new ModelDownload(this);
    connect(button, &QPushButton::clicked, download, [download, button, bar, missing] {
        button->setEnabled(false);
        bar->setValue(0);
        bar->show();
        download->start(missing);
    });
    connect(download, &ModelDownload::progress, bar, [bar](qint64 done, qint64 total) {
        if (total > 0)
            bar->setValue(int(done * 1000 / total));
    });
    connect(download, &ModelDownload::finished, this, [this, box] {
        box->hide();
        if (histogram())
            histogram()->show();
        refreshPreview(); // jetzt mit den Modell-Linien
    });
    connect(download, &ModelDownload::failed, this, [text, button, bar](const QString& message) {
        text->setText(message);
        button->setEnabled(true);
        bar->hide();
    });
}

void EffectDialog::showColor(int index)
{
    const Color& c = m_colors[index];
    QPushButton* button = m_colorButtons[index];
    button->setText(c.toHex());
    // Schrift hell auf dunklem Grund
    const bool dark = 0.299 * c.r + 0.587 * c.g + 0.114 * c.b < 128;
    button->setStyleSheet(QStringLiteral("background:%1; color:%2").arg(c.toQColor().name(), dark ? QStringLiteral("white") : QStringLiteral("black")));
}

void EffectDialog::setColors(const QList<Color>& colors)
{
    for (int i = 0; i < m_colors.size() && i < colors.size(); ++i) {
        m_colors[i] = colors[i];
        showColor(i);
    }
    refreshPreview();
}

QList<int> EffectDialog::values() const
{
    QList<int> v;
    for (const QSlider* s : m_sliders)
        v << s->value();
    return v;
}

void EffectDialog::setValues(const QList<int>& values)
{
    for (int i = 0; i < m_sliders.size() && i < values.size(); ++i)
        m_sliders[i]->setValue(values[i]);
    refreshPreview();
}

QImage EffectDialog::process(const QImage& image) const
{
    return m_fn(image, values(), m_colors);
}

std::function<QImage(const QImage&)> EffectDialog::processor() const
{
    // Die Effektfunktion ist rein (Werte als Kopie): darf in jedem Faden laufen
    return [fn = m_fn, values = values(), colors = m_colors](const QImage& image) { return fn(image, values, colors); };
}

// --- Rahmen --------------------------------------------------------------------------------

FrameDialog::FrameDialog(const QString& title, const QImage& image, const QList<ColorSpec>& colors, const QList<SliderSpec>& sliders,
                         ColorFunction fn, QWidget* parent)
    : EffectDialog(title, image, colors, sliders, std::move(fn), parent)
{
    const QList<QSlider*> all = settingsArea()->findChildren<QSlider*>();
    auto* layout = qobject_cast<QVBoxLayout*>(settingsArea()->layout());
    // die Regler stehen bei vielen Einstellungen in einem Rollbereich: Formular dort suchen
    auto* form = settingsArea()->findChild<QFormLayout*>();
    if (all.size() < 7 || !form || !layout)
        return;
    QSlider* shape = all[0];
    QSlider* border = all[6];
    // Regler für Vorlage und Modus verstecken, dafür Bilderliste und Auswahl
    for (int row = 0; row < form->rowCount(); ++row) {
        QLayoutItem* item = form->itemAt(row, QFormLayout::FieldRole);
        if (item && item->layout() && (item->layout()->indexOf(shape) >= 0 || item->layout()->indexOf(border) >= 0))
            form->setRowVisible(row, false);
    }
    m_templates = new QListWidget(this);
    m_templates->setObjectName(QStringLiteral("frameTemplates"));
    m_templates->setViewMode(QListView::IconMode);
    m_templates->setIconSize(QSize(64, 48));
    m_templates->setMovement(QListView::Static);
    m_templates->setResizeMode(QListView::Adjust);
    m_templates->setGridSize(QSize(96, 78));
    m_templates->setFixedHeight(2 * 78 + 8);
    for (int i = 0; i < filters::frameShapeCount(); ++i)
        m_templates->addItem(new QListWidgetItem(QIcon(QPixmap::fromImage(filters::frameThumbnail(i, QSize(64, 48)))),
                                                 QCoreApplication::translate("vek::fx", filters::frameShapeName(i))));
    m_templates->setCurrentRow(shape->value());
    m_mode = new QComboBox(this);
    m_mode->setObjectName(QStringLiteral("frameMode"));
    m_mode->addItems({tr("Maske (Rand durchsichtig)"), tr("Farbrand")});
    m_mode->setCurrentIndex(border->value());
    form->insertRow(0, tr("Modus:"), m_mode);
    layout->insertWidget(0, m_templates);
    layout->insertWidget(0, new QLabel(tr("Rahmenvorlage:"), this));
    connect(m_templates, &QListWidget::currentRowChanged, shape, [shape](int row) {
        if (row >= 0)
            shape->setValue(row);
    });
    connect(shape, &QSlider::valueChanged, m_templates, [this](int v) {
        const QSignalBlocker block(m_templates);
        m_templates->setCurrentRow(v);
    });
    connect(m_mode, &QComboBox::currentIndexChanged, border, &QSlider::setValue);
    connect(border, &QSlider::valueChanged, m_mode, [this](int v) {
        const QSignalBlocker block(m_mode);
        m_mode->setCurrentIndex(v);
    });
}

// --- Dialoge der Bitmap-Effekte ------------------------------------------------------------

namespace {
std::unique_ptr<ImagePreviewDialog> createEffectDialog(const fx::Definition& def, const QImage& image, double referenceWidth,
                                                       QWidget* parent);
} // namespace

QString effectHelpTopic(const fx::Definition& def)
{
    if (def.group == QLatin1String("panel"))
        return QStringLiteral("docker-adjustments");
    if (def.dialog == fx::Dialog::ImageAdjust)
        return QStringLiteral("dlg-image-adjust");
    if (def.id.startsWith(QLatin1String("mode.duotone")))
        return QStringLiteral("fx-mode-duotone"); // ein Dialog für 8 und 16 Bit
    return QStringLiteral("fx-") + QString(def.id).replace(QLatin1Char('.'), QLatin1Char('-'));
}

std::unique_ptr<ImagePreviewDialog> createBitmapEffectDialog(const fx::Definition& def, const QImage& image, double referenceWidth,
                                                             QWidget* parent)
{
    std::unique_ptr<ImagePreviewDialog> dialog = createEffectDialog(def, image, referenceWidth, parent);
    if (dialog)
        dialog->setProperty("helpTopic", effectHelpTopic(def)); // F1 und «?» zum Abschnitt dieses Effekts
    return dialog;
}

namespace {

std::unique_ptr<ImagePreviewDialog> createEffectDialog(const fx::Definition& def, const QImage& image, double referenceWidth,
                                                       QWidget* parent)
{
    if (def.dialog == fx::Dialog::None)
        return nullptr;
    if (def.dialog == fx::Dialog::ImageAdjust)
        return std::make_unique<ImageAdjustDialog>(image, parent);
    if (def.dialog == fx::Dialog::Custom) {
        if (def.id == QLatin1String("3d.cylinder"))
            return std::make_unique<CylinderDialog>(image, parent);
        if (def.id == QLatin1String("3d.pagecurl"))
            return std::make_unique<PageCurlDialog>(image, parent);
        if (def.id == QLatin1String("adjust.sampletarget"))
            return std::make_unique<SampleTargetDialog>(image, parent);
        if (def.id == QLatin1String("adjust.selectivecolor"))
            return std::make_unique<SelectiveColorDialog>(image, parent);
        if (def.id == QLatin1String("adjust.replacecolors"))
            return std::make_unique<ReplaceColorsDialog>(image, parent);
        if (def.id == QLatin1String("adjust.channelmixer"))
            return std::make_unique<ChannelMixerDialog>(image, parent);
        Q_ASSERT(false);
        return nullptr;
    }
    QList<SliderSpec> sliders;
    for (const fx::Slider& s : def.sliders)
    {
        QStringList choices;
        for (const char* c : s.choices)
            choices << fx::translate(c);
        sliders << SliderSpec{fx::translate(s.label), s.minimum, s.maximum, s.value, choices};
    }
    QList<ColorSpec> colors;
    for (const fx::ColorField& c : def.colors)
        colors << ColorSpec{fx::translate(c.label), c.value};
    // Pixelwerte auf die Grösse des bearbeiteten Bildes (Vorschau oder Original) umrechnen
    const double width = std::max(1.0, referenceWidth);
    EffectDialog::ColorFunction fn = [&def, width](const QImage& i, const QList<int>& v, const QList<Color>& c) {
        return def.apply(i, fx::scaledValues(def, v, i.width() / width), c);
    };
    if (def.dialog == fx::Dialog::Frame)
        return std::make_unique<FrameDialog>(fx::translate(def.name), image, colors, sliders, fn, parent);
    auto dialog = std::make_unique<EffectDialog>(fx::translate(def.name), image, colors, sliders, fn, parent);
    // Linien wie von Hand mit den Zeichenmodellen (Skizzenblock, Kohle, Vorzeichnung der Wasserfarben)
    if (def.id == QLatin1String("art.sketch") || def.id == QLatin1String("art.charcoal") || def.id == QLatin1String("art.watercolor"))
        dialog->offerDrawingModels();
    return dialog;
}

} // namespace

QImage computeInBackground(QWidget* parent, const QString& text, std::function<QImage()> job)
{
    struct State {
        QImage result;
        std::atomic<bool> done{false};
    };
    auto state = std::make_shared<State>();
    auto permille = std::make_shared<std::atomic<int>>(-1);
    QThreadPool::globalInstance()->start([state, permille, job = std::move(job)] {
        busy::ThreadProgress tracking(permille);
        state->result = job();
        state->done = true;
    });
    QApplication::setOverrideCursor(Qt::WaitCursor);
    auto restore = qScopeGuard([] { QApplication::restoreOverrideCursor(); });
    QProgressDialog progress(text, QCoreApplication::translate("vek::ImagePreviewDialog", "Abbrechen"), 0, 0, parent);
    progress.setWindowTitle(QCoreApplication::translate("vek::ImagePreviewDialog", "Effekt wird berechnet"));
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(400);
    progress.setAutoClose(false);
    progress.setAutoReset(false);
    QEventLoop loop;
    QTimer poll;
    poll.setInterval(30);
    QObject::connect(&poll, &QTimer::timeout, &loop, [&] {
        if (state->done) {
            loop.quit();
            return;
        }
        if (const int v = permille->load(); v >= 0) {
            progress.setRange(0, 1000);
            progress.setValue(std::min(999, v)); // 1000 schlösse das Fenster
            busy::step(v, 1000);                 // auch unten rechts in der Statusleiste
        }
    });
    QObject::connect(&progress, &QProgressDialog::canceled, &loop, &QEventLoop::quit);
    poll.start();
    if (!state->done)
        loop.exec();
    poll.stop();
    if (!state->done)
        return {}; // abgebrochen: die Rechnung läuft zu Ende und wird verworfen
    return state->result;
}

void setBitmapEffectValues(ImagePreviewDialog& dialog, const BitmapEffect& effect)
{
    const BitmapEffect e = fx::normalized(effect);
    if (auto* adjustDialog = qobject_cast<ImageAdjustDialog*>(&dialog)) {
        const QList<int>& v = e.values;
        if (v.size() >= 9) {
            adjustDialog->setBasic(adjust::Basic{v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]});
            adjustDialog->setAutoAdjust(v[8] != 0);
        }
    } else if (auto* effectDialog = qobject_cast<EffectDialog*>(&dialog)) {
        effectDialog->setColors(e.colors);
        effectDialog->setValues(e.values);
    } else {
        dialog.setEffectValues(e.values, e.colors);
    }
}

BitmapEffect bitmapEffectValues(const ImagePreviewDialog& dialog, const fx::Definition& def)
{
    BitmapEffect e = fx::defaults(def);
    if (const auto* adjustDialog = qobject_cast<const ImageAdjustDialog*>(&dialog)) {
        const adjust::Basic b = adjustDialog->basic();
        e.values = {b.temperature, b.tint, b.saturation, b.brightness, b.contrast, b.highlights, b.shadows, b.midtones,
                    adjustDialog->autoAdjust() ? 1 : 0};
    } else if (const auto* effectDialog = qobject_cast<const EffectDialog*>(&dialog)) {
        e.values = effectDialog->values();
        e.colors = effectDialog->colors();
    } else {
        dialog.effectValues(e.values, e.colors);
    }
    return fx::normalized(e);
}

bool editBitmapEffect(QWidget* parent, const QImage& image, double referenceWidth, BitmapEffect& effect)
{
    const fx::Definition* def = fx::find(effect.id);
    if (!def)
        return false;
    std::unique_ptr<ImagePreviewDialog> dialog = createBitmapEffectDialog(*def, image, referenceWidth, parent);
    if (!dialog)
        return true;
    setBitmapEffectValues(*dialog, effect);
    if (dialog->exec() != QDialog::Accepted)
        return false;
    const bool enabled = effect.enabled;
    effect = bitmapEffectValues(*dialog, *def);
    effect.enabled = enabled;
    return true;
}

// --- Tonkurve ------------------------------------------------------------------------------

CurveWidget::CurveWidget(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(220, 220);
    setPoints({});
}

void CurveWidget::setPoints(const QList<QPointF>& points)
{
    m_points = points.isEmpty() ? QList<QPointF>{QPointF(0, 0), QPointF(255, 255)} : points;
    update();
    emit changed();
}

QRectF CurveWidget::plot() const
{
    return QRectF(rect()).adjusted(6, 6, -6, -6);
}

QPointF CurveWidget::toValue(const QPointF& pos) const
{
    const QRectF r = plot();
    return QPointF(std::clamp((pos.x() - r.left()) / r.width() * 255.0, 0.0, 255.0),
                   std::clamp((r.bottom() - pos.y()) / r.height() * 255.0, 0.0, 255.0));
}

QPointF CurveWidget::toPos(const QPointF& value) const
{
    const QRectF r = plot();
    return QPointF(r.left() + value.x() / 255.0 * r.width(), r.bottom() - value.y() / 255.0 * r.height());
}

void CurveWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    // Diagramm der Oberfläche: folgt dem Farbschema
    const bool dark = theme::isDark();
    p.fillRect(rect(), dark ? palette().color(QPalette::Base) : QColor(Qt::white));
    const QRectF r = plot();
    p.setPen(dark ? QColor(0x3e, 0x42, 0x48) : QColor(0xdd, 0xdd, 0xdd));
    for (int i = 1; i < 8; ++i) {
        p.drawLine(QPointF(r.left() + r.width() * i / 8, r.top()), QPointF(r.left() + r.width() * i / 8, r.bottom()));
        p.drawLine(QPointF(r.left(), r.top() + r.height() * i / 8), QPointF(r.right(), r.top() + r.height() * i / 8));
    }
    p.setPen(dark ? QColor(0x6c, 0x71, 0x79) : QColor(0x99, 0x99, 0x99));
    p.drawRect(r);
    p.drawLine(r.bottomLeft(), r.topRight());
    const std::array<int, 256> table = adjust::curveTable(m_points);
    QPainterPath curve;
    for (int x = 0; x < 256; ++x) {
        const QPointF pos = toPos(QPointF(x, table[std::size_t(x)]));
        if (x == 0)
            curve.moveTo(pos);
        else
            curve.lineTo(pos);
    }
    p.setRenderHint(QPainter::Antialiasing);
    const QColor ink = dark ? QColor(0xe3, 0xe5, 0xe8) : QColor(Qt::black);
    p.setPen(QPen(ink, 1.6));
    p.drawPath(curve);
    p.setBrush(dark ? palette().color(QPalette::Base) : QColor(Qt::white));
    p.setPen(QPen(ink, 1.0));
    for (const QPointF& pt : m_points)
        p.drawRect(QRectF(toPos(pt) - QPointF(3.5, 3.5), QSizeF(7, 7)));
}

void CurveWidget::mousePressEvent(QMouseEvent* e)
{
    m_dragged = -1;
    for (int i = 0; i < m_points.size(); ++i) {
        if (QLineF(toPos(m_points[i]), e->position()).length() <= 6)
            m_dragged = i;
    }
    if (m_dragged < 0) {
        m_points.append(toValue(e->position()));
        m_dragged = int(m_points.size()) - 1;
    }
    update();
    emit changed();
}

void CurveWidget::mouseMoveEvent(QMouseEvent* e)
{
    if (m_dragged < 0)
        return;
    m_points[m_dragged] = toValue(e->position());
    update();
    emit changed();
}

void CurveWidget::mouseReleaseEvent(QMouseEvent* e)
{
    // Weit aus dem Feld gezogen: Punkt entfernen (mindestens zwei bleiben)
    if (m_dragged >= 0 && m_points.size() > 2 && !rect().adjusted(-20, -20, 20, 20).contains(e->position().toPoint())) {
        m_points.removeAt(m_dragged);
        update();
        emit changed();
    }
    m_dragged = -1;
}

ToneCurveDialog::ToneCurveDialog(const QImage& image, QWidget* parent)
    : ImagePreviewDialog(tr("Tonkurve"), image, parent)
{
    auto* layout = new QVBoxLayout(settingsArea());
    layout->setContentsMargins(0, 0, 0, 0);
    auto* form = new QFormLayout;
    m_channel = new QComboBox(this);
    m_channel->addItems({tr("RGB"), tr("Rot"), tr("Grün"), tr("Blau")});
    form->addRow(tr("Aktiver Kanal:"), m_channel);
    layout->addLayout(form);
    m_curve = new CurveWidget(this);
    layout->addWidget(m_curve);
    auto* reset = new QPushButton(tr("Aktiven Kanal zurücksetzen"), this);
    layout->addWidget(reset);
    connect(m_curve, &CurveWidget::changed, this, [this] {
        m_curves[std::size_t(m_channel->currentIndex())] = m_curve->points();
        refreshPreview();
    });
    connect(m_channel, &QComboBox::currentIndexChanged, this,
            [this](int index) { m_curve->setPoints(m_curves[std::size_t(index)]); });
    connect(reset, &QPushButton::clicked, this, [this] { m_curve->setPoints({}); });
    finishLayout();
}

QImage ToneCurveDialog::process(const QImage& image) const
{
    QImage out = image;
    for (int c = 0; c < 4; ++c) {
        if (!m_curves[std::size_t(c)].isEmpty())
            out = adjust::toneCurve(out, m_curves[std::size_t(c)], c - 1);
    }
    return out;
}

} // namespace vek
