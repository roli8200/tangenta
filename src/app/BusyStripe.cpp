#include "BusyStripe.h"

#include "Theme.h"

#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace vek {

namespace {

// Rinne und Balken; die Rinne folgt dem Farbschema, das Blau bleibt
QColor trackColor()
{
    return theme::pick(QColor(0xe2, 0xe7, 0xee), QColor(0x3a, 0x3e, 0x45));
}
QColor trackEdgeColor()
{
    return theme::pick(QColor(0xc6, 0xcf, 0xda), QColor(0x4d, 0x52, 0x5a));
}
const QColor kBlueLight(0x5b, 0x9b, 0xe8);
const QColor kBlue(0x2f, 0x6f, 0xcf);

} // namespace

BusyStripe::BusyStripe(QWidget* parent) : QWidget(parent)
{
    m_clock.start();
    m_timer.setInterval(30);
    connect(&m_timer, &QTimer::timeout, this, qOverload<>(&QWidget::update));
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
}

void BusyStripe::setProgress(int done, int total)
{
    total = std::max(0, total);
    done = total > 0 ? std::clamp(done, 0, total) : 0;
    if (done == m_done && total == m_total)
        return;
    m_done = done;
    m_total = total;
    updateTimer();
    update();
}

QSize BusyStripe::sizeHint() const
{
    return {220, 10};
}

QSize BusyStripe::minimumSizeHint() const
{
    return {60, 6};
}

void BusyStripe::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    updateTimer();
}

void BusyStripe::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    m_timer.stop();
}

void BusyStripe::updateTimer()
{
    // Das Lauflicht braucht den Takt; ein bestimmter Balken zeichnet nur bei neuen Werten
    if (m_total <= 0 && isVisible())
        m_timer.start();
    else
        m_timer.stop();
}

void BusyStripe::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF track = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    const double radius = track.height() / 2.0;
    QPainterPath shape;
    shape.addRoundedRect(track, radius, radius);
    p.fillPath(shape, trackColor());
    p.save();
    p.setClipPath(shape);
    QRectF fill;
    if (m_total > 0) {
        fill = QRectF(track.left(), track.top(), track.width() * m_done / m_total, track.height());
    } else {
        // Lauflicht: ein Drittel der Breite, hin und her mit weichem Umkehren
        const double band = track.width() * 0.34;
        const double t = std::fmod(m_clock.elapsed() / 1400.0, 2.0);
        const double phase = t < 1.0 ? t : 2.0 - t;
        const double eased = 0.5 - 0.5 * std::cos(phase * std::numbers::pi);
        fill = QRectF(track.left() - band + (track.width() + band) * eased, track.top(), band, track.height());
    }
    if (fill.width() > 0) {
        QLinearGradient gradient(fill.topLeft(), fill.topRight());
        gradient.setColorAt(0, kBlueLight);
        gradient.setColorAt(1, kBlue);
        p.fillRect(fill, gradient);
    }
    p.restore();
    p.setPen(QPen(trackEdgeColor(), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawPath(shape);
}

BusySpinner::BusySpinner(QWidget* parent) : QWidget(parent)
{
    m_clock.start();
    m_timer.setInterval(30);
    connect(&m_timer, &QTimer::timeout, this, qOverload<>(&QWidget::update));
    setFixedSize(sizeHint());
}

QSize BusySpinner::sizeHint() const
{
    return {16, 16};
}

void BusySpinner::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    m_timer.start();
}

void BusySpinner::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    m_timer.stop();
}

void BusySpinner::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF circle = QRectF(rect()).adjusted(2.0, 2.0, -2.0, -2.0);
    p.setPen(QPen(trackColor(), 2.4));
    p.drawEllipse(circle);
    // eine Umdrehung je 0.9 s
    const int start = -int(std::fmod(m_clock.elapsed() / 900.0, 1.0) * 360.0 * 16.0);
    p.setPen(QPen(kBlue, 2.4, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(circle, start, 100 * 16);
}

} // namespace vek
