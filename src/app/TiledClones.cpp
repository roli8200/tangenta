#include "TiledClones.h"

#include "DrawObject.h"
#include "ExpressionSpinBox.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPainter>
#include <QSpinBox>
#include <QVBoxLayout>

namespace vek {

namespace tiles {

QTransform tileTransform(const TileSettings& s, const QRectF& box, int r, int c)
{
    const double w = box.width(), h = box.height();
    // Versatz je Zeile wie beim Ziegelverband: jede zweite Zeile verschoben, nicht von Zeile zu Zeile mehr
    const QPointF offset(c * w * (1.0 + s.gapX / 100.0) + (r % 2) * w * s.rowShift / 100.0, r * h * (1.0 + s.gapY / 100.0));
    double angle = c * s.rotateColumn + r * s.rotateRow;
    double mx = 1.0, my = 1.0;
    switch (s.symmetry) {
    case TileSettings::Symmetry::Shift:
        break;
    case TileSettings::Symmetry::MirrorColumns:
        mx = c % 2 ? -1.0 : 1.0;
        break;
    case TileSettings::Symmetry::MirrorBoth:
        mx = c % 2 ? -1.0 : 1.0;
        my = r % 2 ? -1.0 : 1.0;
        break;
    case TileSettings::Symmetry::Rotate180:
        angle += (r + c) % 2 ? 180.0 : 0.0;
        break;
    case TileSettings::Symmetry::Rotate90:
        // 2x2-Zelle: 0°, 90°, 180°, 270° im Uhrzeigersinn
        angle += 90.0 * (r % 2 == 0 ? c % 2 : (c % 2 == 0 ? 3 : 2));
        break;
    }
    const double scale = std::max(0.01, (1.0 + c * s.scaleColumn / 100.0) * (1.0 + r * s.scaleRow / 100.0));
    const QPointF center = box.center();
    QTransform t;
    t.translate(center.x() + offset.x(), center.y() + offset.y());
    t.rotate(angle);
    t.scale(scale * mx, scale * my);
    t.translate(-center.x(), -center.y());
    return t;
}

} // namespace tiles

namespace {

class Preview final : public QWidget {
public:
    Preview(const DrawObject& o, std::function<TileSettings()> settings, QWidget* parent)
        : QWidget(parent), m_shape(o.path()), m_settings(std::move(settings))
    {
        // Vorschau in der Farbe des Objekts (Füllung, sonst Kontur, sonst Grau)
        if (const std::optional<Color> fill = o.style().fill.representativeColor())
            m_color = fill->toQColor();
        else if (o.style().stroke)
            m_color = o.style().stroke->toQColor();
        setMinimumSize(260, 220);
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.fillRect(rect(), palette().base());
        p.setRenderHint(QPainter::Antialiasing);
        const TileSettings s = m_settings();
        const QRectF box = m_shape.boundingRect();
        QPainterPath all;
        const int rows = std::min(s.rows, 30), cols = std::min(s.columns, 30);
        QList<std::pair<QPainterPath, QColor>> tiles;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) {
                const QPainterPath t = tiles::tileTransform(s, box, r, c).map(m_shape);
                QColor color = m_color;
                if (!s.linked) {
                    // wie beim Erzeugen: Farbton je Spalte/Zeile drehen
                    float h, sat, v, a;
                    color.getHsvF(&h, &sat, &v, &a);
                    color.setHsvF(std::fmod(std::max(0.0f, h) + float((c * s.hueColumn + r * s.hueRow) / 360.0) + 10.0f, 1.0f), sat, v, a);
                }
                tiles << std::pair{t, color};
                all.addPath(t);
            }
        const QRectF b = all.boundingRect();
        if (b.isEmpty())
            return;
        const double k = std::min((width() - 16) / b.width(), (height() - 16) / b.height());
        p.translate(width() / 2.0, height() / 2.0);
        p.scale(k, k);
        p.translate(-b.center());
        p.setPen(QPen(palette().text().color(), 0));
        for (const auto& [path, color] : tiles) {
            p.setBrush(color);
            p.drawPath(path);
        }
    }

private:
    QColor m_color = QColor(150, 150, 150);
    QPainterPath m_shape;
    std::function<TileSettings()> m_settings;
};

QDoubleSpinBox* spin(QWidget* parent, double min, double max, const QString& suffix)
{
    auto* s = new ExpressionSpinBox(parent);
    s->setRange(min, max);
    s->setDecimals(1);
    s->setSuffix(suffix);
    return s;
}

} // namespace

TiledClonesDialog::TiledClonesDialog(const DrawObject& original, QWidget* parent)
    : QDialog(parent), m_original(original)
{
    setWindowTitle(tr("Kachel-Klone"));
    setProperty("helpTopic", QStringLiteral("dlg-tiled-clones"));
    auto* main = new QHBoxLayout(this);
    auto* left = new QVBoxLayout;
    main->addLayout(left);

    auto* grid = new QGroupBox(tr("Raster"), this);
    auto* gf = new QFormLayout(grid);
    m_rows = new QSpinBox(grid);
    m_rows->setRange(1, 100);
    m_columns = new QSpinBox(grid);
    m_columns->setRange(1, 100);
    m_symmetry = new QComboBox(grid);
    m_symmetry->addItems({tr("Verschieben"), tr("Spalten spiegeln"), tr("Spalten und Zeilen spiegeln"), tr("Abwechselnd um 180° drehen"),
                          tr("Um 90° drehen (4er-Rosette)")});
    m_gapX = spin(grid, -90, 1000, QStringLiteral(" %"));
    m_gapY = spin(grid, -90, 1000, QStringLiteral(" %"));
    m_rowShift = spin(grid, -100, 100, QStringLiteral(" %"));
    gf->addRow(tr("Zeilen:"), m_rows);
    gf->addRow(tr("Spalten:"), m_columns);
    gf->addRow(tr("Symmetrie:"), m_symmetry);
    gf->addRow(tr("Abstand waagrecht:"), m_gapX);
    gf->addRow(tr("Abstand senkrecht:"), m_gapY);
    gf->addRow(tr("Versatz je Zeile:"), m_rowShift);
    left->addWidget(grid);

    auto* vary = new QGroupBox(tr("Veränderung je Spalte / Zeile"), this);
    auto* vf = new QFormLayout(vary);
    m_rotC = spin(vary, -360, 360, QStringLiteral(" °"));
    m_rotR = spin(vary, -360, 360, QStringLiteral(" °"));
    m_scaleC = spin(vary, -90, 500, QStringLiteral(" %"));
    m_scaleR = spin(vary, -90, 500, QStringLiteral(" %"));
    auto pair = [&](QWidget* a, QWidget* b) {
        auto* row = new QHBoxLayout;
        row->addWidget(a);
        row->addWidget(b);
        return row;
    };
    vf->addRow(tr("Drehen:"), pair(m_rotC, m_rotR));
    vf->addRow(tr("Skalieren:"), pair(m_scaleC, m_scaleR));
    m_linked = new QCheckBox(tr("Verknüpfte Klone (folgen dem Original)"), vary);
    vf->addRow(m_linked);
    m_hueC = spin(vary, -360, 360, QStringLiteral(" °"));
    m_hueR = spin(vary, -360, 360, QStringLiteral(" °"));
    vf->addRow(tr("Farbton (nur Kopien):"), pair(m_hueC, m_hueR));
    left->addWidget(vary);

    auto* right = new QVBoxLayout;
    main->addLayout(right, 1);
    m_preview = new Preview(original, [this] { return settings(); }, this);
    right->addWidget(m_preview, 1);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    right->addWidget(buttons);

    setSettings(TileSettings{});
    auto update = [this] {
        m_hueC->setEnabled(!m_linked->isChecked());
        m_hueR->setEnabled(!m_linked->isChecked());
        m_preview->update();
    };
    for (QSpinBox* s : {m_rows, m_columns})
        connect(s, &QSpinBox::valueChanged, this, update);
    for (QDoubleSpinBox* s : {m_gapX, m_gapY, m_rowShift, m_rotC, m_rotR, m_scaleC, m_scaleR, m_hueC, m_hueR})
        connect(s, &QDoubleSpinBox::valueChanged, this, update);
    connect(m_symmetry, &QComboBox::currentIndexChanged, this, update);
    connect(m_linked, &QCheckBox::toggled, this, update);
    update();
}

TileSettings TiledClonesDialog::settings() const
{
    TileSettings s;
    s.rows = m_rows->value();
    s.columns = m_columns->value();
    s.symmetry = TileSettings::Symmetry(m_symmetry->currentIndex());
    s.gapX = m_gapX->value();
    s.gapY = m_gapY->value();
    s.rowShift = m_rowShift->value();
    s.rotateColumn = m_rotC->value();
    s.rotateRow = m_rotR->value();
    s.scaleColumn = m_scaleC->value();
    s.scaleRow = m_scaleR->value();
    s.linked = m_linked->isChecked();
    s.hueColumn = m_hueC->value();
    s.hueRow = m_hueR->value();
    return s;
}

void TiledClonesDialog::setSettings(const TileSettings& s)
{
    m_rows->setValue(s.rows);
    m_columns->setValue(s.columns);
    m_symmetry->setCurrentIndex(int(s.symmetry));
    m_gapX->setValue(s.gapX);
    m_gapY->setValue(s.gapY);
    m_rowShift->setValue(s.rowShift);
    m_rotC->setValue(s.rotateColumn);
    m_rotR->setValue(s.rotateRow);
    m_scaleC->setValue(s.scaleColumn);
    m_scaleR->setValue(s.scaleRow);
    m_linked->setChecked(s.linked);
    m_hueC->setValue(s.hueColumn);
    m_hueR->setValue(s.hueRow);
}

} // namespace vek
