#include "PathEffectsDocker.h"

#include "Editor.h"
#include "ExpressionSpinBox.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QVBoxLayout>

namespace vek {

namespace {

QDoubleSpinBox* spin(QWidget* parent, double min, double max, double value, const QString& suffix, int decimals = 1)
{
    auto* s = new ExpressionSpinBox(parent);
    s->setRange(min, max);
    s->setDecimals(decimals);
    s->setValue(value);
    s->setSuffix(suffix);
    s->setKeyboardTracking(false);
    return s;
}

const QList<PathEffect::Type> kTypes{PathEffect::Type::Roughen, PathEffect::Type::RoundCorners, PathEffect::Type::Bend,
                                     PathEffect::Type::PatternAlongPath, PathEffect::Type::Mirror, PathEffect::Type::RotateCopies};

} // namespace

PathEffectsDocker::PathEffectsDocker(Editor& editor, QWidget* parent)
    : QWidget(parent), m_editor(editor)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);

    // --- Effekte des gewählten Objekts
    auto* effects = new QGroupBox(tr("Effekte des Objekts"), this);
    auto* el = new QVBoxLayout(effects);
    auto* addRow = new QHBoxLayout;
    m_addType = new QComboBox(effects);
    for (PathEffect::Type t : kTypes)
        m_addType->addItem(PathEffect::name(t), int(t));
    m_add = new QPushButton(tr("Hinzufügen"), effects);
    addRow->addWidget(m_addType, 1);
    addRow->addWidget(m_add);
    el->addLayout(addRow);
    m_list = new QListWidget(effects);
    m_list->setMinimumHeight(90);
    el->addWidget(m_list);
    auto* buttons = new QHBoxLayout;
    m_up = new QPushButton(tr("Nach oben"), effects);
    m_down = new QPushButton(tr("Nach unten"), effects);
    m_remove = new QPushButton(tr("Entfernen"), effects);
    buttons->addWidget(m_up);
    buttons->addWidget(m_down);
    buttons->addWidget(m_remove);
    el->addLayout(buttons);
    m_form = new QWidget(effects);
    m_formLayout = new QFormLayout(m_form);
    m_formLayout->setContentsMargins(0, 4, 0, 0);
    el->addWidget(m_form);
    m_hint = new QLabel(effects);
    m_hint->setWordWrap(true);
    el->addWidget(m_hint);
    layout->addWidget(effects);

    // --- Symmetrie-Zeichnen
    auto* sym = new QGroupBox(tr("Symmetrie-Zeichnen"), this);
    auto* sf = new QFormLayout(sym);
    m_symOn = new QCheckBox(tr("Neue Formen symmetrisch zeichnen"), sym);
    sf->addRow(m_symOn);
    m_symMode = new QComboBox(sym);
    m_symMode->addItem(tr("Spiegeln"), int(PathEffect::Type::Mirror));
    m_symMode->addItem(tr("Drehen"), int(PathEffect::Type::RotateCopies));
    sf->addRow(tr("Art:"), m_symMode);
    m_symCount = new QSpinBox(sym);
    m_symCount->setRange(2, 72);
    m_symCount->setValue(6);
    sf->addRow(tr("Anzahl:"), m_symCount);
    m_symAngle = spin(sym, -360, 360, 90, QStringLiteral(" °"));
    sf->addRow(tr("Achse:"), m_symAngle);
    m_symX = spin(sym, -10000, 10000, 105, QStringLiteral(" mm"));
    m_symY = spin(sym, -10000, 10000, 148.5, QStringLiteral(" mm"));
    sf->addRow(tr("Mitte X:"), m_symX);
    sf->addRow(tr("Mitte Y:"), m_symY);
    auto* centerRow = new QHBoxLayout;
    auto* pageCenter = new QPushButton(tr("Seitenmitte"), sym);
    auto* selCenter = new QPushButton(tr("Mitte der Auswahl"), sym);
    centerRow->addWidget(pageCenter);
    centerRow->addWidget(selCenter);
    sf->addRow(centerRow);
    layout->addWidget(sym);

    // --- Perspektivisch zeichnen
    auto* persp = new QGroupBox(tr("Perspektivisch zeichnen"), this);
    auto* pf = new QFormLayout(persp);
    m_perspOn = new QCheckBox(tr("Neue Formen auf die Ebene zeichnen"), persp);
    pf->addRow(m_perspOn);
    m_perspPlane = new QComboBox(persp);
    m_perspPlane->addItems({tr("Boden"), tr("Wand links"), tr("Wand rechts"), tr("Aus Auswahl")});
    pf->addRow(tr("Ebene:"), m_perspPlane);
    auto* fromSelection = new QPushButton(tr("Viereck der Auswahl übernehmen"), persp);
    pf->addRow(fromSelection);
    auto* perspHint = new QLabel(tr("Zeichnen Sie Rechtecke, Ellipsen und Kurven direkt auf die Ebene; sie bleiben flach bearbeitbar."), persp);
    perspHint->setWordWrap(true);
    pf->addRow(perspHint);
    layout->addWidget(persp);
    layout->addStretch(1);
    connect(m_perspOn, &QCheckBox::toggled, this, &PathEffectsDocker::updatePerspective);
    connect(m_perspPlane, &QComboBox::currentIndexChanged, this, &PathEffectsDocker::updatePerspective);
    connect(fromSelection, &QPushButton::clicked, this, [this] {
        m_selectionPlane = m_editor.perspectivePlaneFromSelection();
        if (!m_selectionPlane) {
            m_hint->setText(tr("Wählen Sie ein Viereck (z. B. eine Kurve mit vier Knoten) als Ebene."));
            return;
        }
        m_perspPlane->setCurrentIndex(3);
        m_perspOn->setChecked(true);
        updatePerspective();
    });
    {
        const QSizeF page = m_editor.currentPage().size();
        m_symX->setValue(page.width() / 2);
        m_symY->setValue(page.height() / 2);
    }

    connect(m_add, &QPushButton::clicked, this, [this] {
        PathEffect e;
        e.type = PathEffect::Type(m_addType->currentData().toInt());
        if (!m_editor.addPathEffect(e))
            m_hint->setText(e.type == PathEffect::Type::PatternAlongPath
                                ? tr("Wählen Sie die Linie und das Muster (oberstes Objekt) zusammen.")
                                : tr("Wählen Sie zuerst ein Objekt."));
        m_list->setCurrentRow(m_list->count() - 1);
    });
    connect(m_remove, &QPushButton::clicked, this, [this] {
        QList<PathEffect> list = current();
        const int row = m_list->currentRow();
        if (row >= 0 && row < list.size()) {
            list.removeAt(row);
            store(list);
        }
    });
    auto move = [this](int delta) {
        QList<PathEffect> list = current();
        const int row = m_list->currentRow();
        const int to = row + delta;
        if (row < 0 || to < 0 || to >= list.size())
            return;
        list.swapItemsAt(row, to);
        store(list);
        m_list->setCurrentRow(to);
    };
    connect(m_up, &QPushButton::clicked, this, [move] { move(-1); });
    connect(m_down, &QPushButton::clicked, this, [move] { move(1); });
    connect(m_list, &QListWidget::currentRowChanged, this, &PathEffectsDocker::rebuildForm);
    connect(m_list, &QListWidget::itemChanged, this, [this](QListWidgetItem* item) {
        if (m_updating)
            return;
        QList<PathEffect> list = current();
        const int row = m_list->row(item);
        if (row >= 0 && row < list.size()) {
            list[row].enabled = item->checkState() == Qt::Checked;
            store(list);
        }
    });
    for (QObject* w : QList<QObject*>{m_symOn, m_symMode, m_symCount, m_symAngle, m_symX, m_symY}) {
        if (auto* b = qobject_cast<QCheckBox*>(w))
            connect(b, &QCheckBox::toggled, this, &PathEffectsDocker::updateSymmetry);
        else if (auto* c = qobject_cast<QComboBox*>(w))
            connect(c, &QComboBox::currentIndexChanged, this, &PathEffectsDocker::updateSymmetry);
        else if (auto* s = qobject_cast<QSpinBox*>(w))
            connect(s, &QSpinBox::valueChanged, this, &PathEffectsDocker::updateSymmetry);
        else if (auto* d = qobject_cast<QDoubleSpinBox*>(w))
            connect(d, &QDoubleSpinBox::valueChanged, this, &PathEffectsDocker::updateSymmetry);
    }
    connect(pageCenter, &QPushButton::clicked, this, [this] {
        const QSizeF page = m_editor.currentPage().size();
        m_symX->setValue(page.width() / 2);
        m_symY->setValue(page.height() / 2);
    });
    connect(selCenter, &QPushButton::clicked, this, [this] {
        const QRectF b = m_editor.selectionBounds();
        if (!b.isNull()) {
            m_symX->setValue(b.center().x());
            m_symY->setValue(b.center().y());
        }
    });
    connect(&m_editor, &Editor::selectionChanged, this, &PathEffectsDocker::refresh);
    connect(&m_editor, &Editor::documentChanged, this, &PathEffectsDocker::refresh);
    connect(&m_editor, &Editor::documentReplaced, this, &PathEffectsDocker::refresh);
    // Symmetrie-Mitte: Seitenmitte des neuen Dokuments (blieb auf der Mitte von A4 hoch, Video 63)
    connect(&m_editor, &Editor::documentReplaced, this, [this] {
        const QSizeF page = m_editor.currentPage().size();
        m_symX->setValue(page.width() / 2);
        m_symY->setValue(page.height() / 2);
    });
    updateSymmetry();
    refresh();
}

NodeId PathEffectsDocker::target() const
{
    const QList<const DrawObject*> sel = m_editor.selectedObjects();
    return sel.isEmpty() ? InvalidNodeId : sel.first()->id();
}

QList<PathEffect> PathEffectsDocker::current() const
{
    const auto* o = m_editor.document().findAs<DrawObject>(target());
    return o ? o->pathEffects() : QList<PathEffect>();
}

void PathEffectsDocker::store(const QList<PathEffect>& effects)
{
    const int row = m_list->currentRow();
    m_editor.setPathEffects(target(), effects);
    m_list->setCurrentRow(std::min(row, m_list->count() - 1));
}

void PathEffectsDocker::refresh()
{
    m_updating = true;
    const int row = m_list->currentRow();
    // Liste still neu füllen: currentRowChanged(-1) beim Leeren baute sonst das Formular um, während eines seiner Felder
    // noch sein Signal schickte – Absturz bei jeder Wertänderung (Video 63)
    const QSignalBlocker quiet(m_list);
    m_list->clear();
    const QList<PathEffect> list = current();
    for (const PathEffect& e : list) {
        auto* item = new QListWidgetItem(PathEffect::name(e.type), m_list);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(e.enabled ? Qt::Checked : Qt::Unchecked);
    }
    const bool any = target() != InvalidNodeId;
    m_add->setEnabled(any);
    m_hint->setText(any ? QString() : tr("Wählen Sie ein Objekt, um Pfadeffekte hinzuzufügen."));
    m_updating = false;
    m_list->setCurrentRow(list.isEmpty() ? -1 : std::clamp(row, 0, int(list.size()) - 1));
    m_remove->setEnabled(!list.isEmpty());
    m_up->setEnabled(list.size() > 1);
    m_down->setEnabled(list.size() > 1);
    rebuildForm();
}

void PathEffectsDocker::rebuildForm()
{
    const QList<PathEffect> list = current();
    const int row = m_list->currentRow();
    const QString signature = row >= 0 && row < list.size()
                                  ? QStringLiteral("%1/%2/%3").arg(target()).arg(row).arg(int(list[row].type))
                                  : QString();
    if (signature == m_formSignature && !signature.isEmpty())
        return; // Werte stehen schon im Formular (es wird gerade darin geändert)
    m_formSignature = signature;
    // alte Felder erst später freigeben (eines davon kann gerade sein Signal schicken)
    while (m_formLayout->rowCount() > 0) {
        const QFormLayout::TakeRowResult taken = m_formLayout->takeRow(0);
        for (QLayoutItem* item : {taken.labelItem, taken.fieldItem}) {
            if (!item)
                continue;
            if (QWidget* w = item->widget()) {
                w->hide();
                w->deleteLater();
            }
            delete item;
        }
    }
    m_fields.clear();
    if (signature.isEmpty())
        return;
    const PathEffect e = list[row];
    auto field = [&](const QString& key, const QString& label, double min, double max, double value, const QString& suffix,
                     int decimals = 1) {
        QDoubleSpinBox* s = spin(m_form, min, max, value, suffix, decimals);
        m_formLayout->addRow(label, s);
        m_fields.insert(key, s);
        connect(s, &QDoubleSpinBox::valueChanged, this, [this, key](double v) { setValue(key, v); });
    };
    auto check = [&](const QString& key, const QString& label, bool value) {
        auto* c = new QCheckBox(label, m_form);
        c->setChecked(value);
        m_formLayout->addRow(c);
        connect(c, &QCheckBox::toggled, this, [this, key](bool on) { setValue(key, on ? 1.0 : 0.0); });
    };
    switch (e.type) {
    case PathEffect::Type::Roughen:
        field(QStringLiteral("segment"), tr("Abstand:"), 0.2, 100, e.segment, QStringLiteral(" mm"));
        field(QStringLiteral("amplitude"), tr("Stärke:"), 0, 100, e.amplitude, QStringLiteral(" mm"), 2);
        field(QStringLiteral("seed"), tr("Zufall:"), 1, 9999, e.seed, QString(), 0);
        check(QStringLiteral("smooth"), tr("Weich"), e.smooth);
        break;
    case PathEffect::Type::RoundCorners:
        field(QStringLiteral("radius"), tr("Radius:"), 0.01, 1000, e.radius, QStringLiteral(" mm"), 2);
        break;
    case PathEffect::Type::Bend:
        field(QStringLiteral("bend"), tr("Biegung:"), -100, 100, e.bend, QStringLiteral(" %"), 0);
        break;
    case PathEffect::Type::PatternAlongPath:
        check(QStringLiteral("repeat"), tr("Wiederholen"), e.repeat);
        field(QStringLiteral("spacing"), tr("Abstand:"), 0, 1000, e.spacing, QStringLiteral(" mm"));
        field(QStringLiteral("width"), tr("Breite:"), 1, 1000, e.width, QStringLiteral(" %"), 0);
        break;
    case PathEffect::Type::Perspective:
        m_formLayout->addRow(new QLabel(tr("Die Form liegt auf einer Perspektive-Ebene."), m_form));
        break;
    case PathEffect::Type::Mirror:
    case PathEffect::Type::RotateCopies:
        if (e.type == PathEffect::Type::Mirror)
            field(QStringLiteral("angle"), tr("Achse:"), -360, 360, e.angle, QStringLiteral(" °"));
        else
            field(QStringLiteral("count"), tr("Anzahl:"), 2, 360, e.count, QString(), 0);
        field(QStringLiteral("cx"), tr("Mitte X:"), -10000, 10000, e.center.x(), QStringLiteral(" mm"));
        field(QStringLiteral("cy"), tr("Mitte Y:"), -10000, 10000, e.center.y(), QStringLiteral(" mm"));
        check(QStringLiteral("keepOriginal"), tr("Original behalten"), e.keepOriginal);
        break;
    }
}

bool PathEffectsDocker::setValue(const QString& name, double v)
{
    QList<PathEffect> list = current();
    const int row = m_list->currentRow();
    if (row < 0 || row >= list.size())
        return false;
    PathEffect& e = list[row];
    if (name == QLatin1String("segment"))
        e.segment = v;
    else if (name == QLatin1String("amplitude"))
        e.amplitude = v;
    else if (name == QLatin1String("seed"))
        e.seed = int(v);
    else if (name == QLatin1String("smooth"))
        e.smooth = v != 0.0;
    else if (name == QLatin1String("radius"))
        e.radius = v;
    else if (name == QLatin1String("bend"))
        e.bend = v;
    else if (name == QLatin1String("repeat"))
        e.repeat = v != 0.0;
    else if (name == QLatin1String("spacing"))
        e.spacing = v;
    else if (name == QLatin1String("width"))
        e.width = v;
    else if (name == QLatin1String("angle"))
        e.angle = v;
    else if (name == QLatin1String("count"))
        e.count = int(v);
    else if (name == QLatin1String("cx"))
        e.center.setX(v);
    else if (name == QLatin1String("cy"))
        e.center.setY(v);
    else if (name == QLatin1String("keepOriginal"))
        e.keepOriginal = v != 0.0;
    else
        return false;
    store(list);
    return true;
}

void PathEffectsDocker::updatePerspective()
{
    if (!m_perspOn->isChecked()) {
        m_editor.setDrawingPerspective(std::nullopt);
        return;
    }
    const int which = m_perspPlane->currentIndex();
    if (which == 3) {
        if (!m_selectionPlane)
            m_selectionPlane = m_editor.perspectivePlaneFromSelection();
        if (!m_selectionPlane) {
            m_hint->setText(tr("Wählen Sie ein Viereck (z. B. eine Kurve mit vier Knoten) als Ebene."));
            m_editor.setDrawingPerspective(std::nullopt);
            return;
        }
        m_editor.setDrawingPerspective(m_selectionPlane);
        return;
    }
    m_editor.setDrawingPerspective(m_editor.perspectivePreset(which));
}

void PathEffectsDocker::updateSymmetry()
{
    const bool rotate = PathEffect::Type(m_symMode->currentData().toInt()) == PathEffect::Type::RotateCopies;
    m_symCount->setEnabled(rotate);
    m_symAngle->setEnabled(!rotate);
    if (!m_symOn->isChecked()) {
        m_editor.setDrawingSymmetry(std::nullopt);
        return;
    }
    PathEffect e;
    e.type = rotate ? PathEffect::Type::RotateCopies : PathEffect::Type::Mirror;
    e.count = m_symCount->value();
    e.angle = m_symAngle->value();
    e.center = QPointF(m_symX->value(), m_symY->value());
    m_editor.setDrawingSymmetry(e);
}

} // namespace vek
