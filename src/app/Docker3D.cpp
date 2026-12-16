#include "Docker3D.h"

#include "Canvas.h"
#include "ColorDialog.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "MaterialBrowser.h"
#include "MaterialLibrary.h"
#include "Object3D.h"
#include "Render3DQueue.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QTabWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

using Get = std::function<QVariant(const d3::Scene&)>;

bool isProfile(const d3::Body* b)
{
    return b && (b->geometry.shape == d3::Shape::Extrude || b->geometry.shape == d3::Shape::Inflate || b->geometry.shape == d3::Shape::Revolve);
}

QIcon swatch(const Color& c)
{
    QPixmap pm(28, 16);
    pm.fill(c.toQColor());
    QPainter p(&pm);
    p.setPen(QColor(90, 90, 90));
    p.drawRect(pm.rect().adjusted(0, 0, -1, -1));
    return QIcon(pm);
}

QGroupBox* group(QVBoxLayout* into, const QString& title, QFormLayout** form)
{
    auto* box = new QGroupBox(title);
    *form = new QFormLayout(box);
    (*form)->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    into->addWidget(box);
    return box;
}

} // namespace

Object3DDocker::Object3DDocker(Editor& editor, Canvas& canvas, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_canvas(canvas)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    m_title = new QLabel(this);
    m_title->setObjectName(QStringLiteral("d3-title"));
    m_title->setWordWrap(true);
    QFont bold = m_title->font();
    bold.setBold(true);
    m_title->setFont(bold);
    layout->addWidget(m_title);
    m_hint = new QLabel(this);
    m_hint->setWordWrap(true);
    layout->addWidget(m_hint);
    auto* buttons = new QHBoxLayout;
    m_convert = new QPushButton(tr("In 3D umwandeln"), this);
    m_convert->setObjectName(QStringLiteral("d3-convert"));
    m_convert->setToolTip(tr("Die Auswahl wird ein 3D-Objekt; jedes Objekt (eine Gruppe als Ganzes) wird ein Körper derselben Szene"));
    m_convertEach = new QPushButton(tr("Einzeln"), this);
    m_convertEach->setToolTip(tr("Jedes ausgewählte Objekt wird ein eigenes 3D-Objekt"));
    m_revert = new QPushButton(tr("3D aufheben"), this);
    m_revert->setObjectName(QStringLiteral("d3-revert"));
    m_revert->setToolTip(tr("Zurück zu den Objekten, aus denen das 3D-Objekt entstanden ist"));
    buttons->addWidget(m_convert);
    buttons->addWidget(m_convertEach);
    buttons->addWidget(m_revert);
    buttons->addStretch(1);
    layout->addLayout(buttons);
    auto* bodyRow = new QHBoxLayout;
    m_bodyLabel = new QLabel(tr("Körper:"), this);
    bodyRow->addWidget(m_bodyLabel);
    m_bodies = new QComboBox(this);
    m_bodies->setObjectName(QStringLiteral("d3-body"));
    bodyRow->addWidget(m_bodies, 1);
    layout->addLayout(bodyRow);
    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName(QStringLiteral("d3-tabs"));
    m_tabs->addTab(buildShapeTab(), tr("Form"));
    m_tabs->addTab(buildMaterialTab(), tr("Material"));
    m_tabs->addTab(buildLightTab(), tr("Licht"));
    m_tabs->addTab(buildSceneTab(), tr("Szene"));
    layout->addWidget(m_tabs, 1);
    m_status = new QLabel(this);
    m_status->setObjectName(QStringLiteral("d3-status"));
    m_status->setWordWrap(true);
    layout->addWidget(m_status);
    layout->addStretch(0); // ohne 3D-Objekt (Reiter ausgeblendet) bleiben Titel und Hinweis oben

    connect(m_convert, &QPushButton::clicked, this, [this] { m_editor.convertSelectionTo3D(true); });
    connect(m_convertEach, &QPushButton::clicked, this, [this] { m_editor.convertSelectionTo3D(false); });
    connect(m_revert, &QPushButton::clicked, this, [this] { m_editor.revertSelection3D(); });
    connect(m_bodies, &QComboBox::currentIndexChanged, this, [this](int i) {
        if (m_updating)
            return;
        m_body = i - 1;
        m_part = -1;
        refresh();
    });
    connect(&m_editor, &Editor::selectionChanged, this, [this] {
        m_body = -1;
        m_part = -1;
        refresh();
    });
    connect(&m_editor, &Editor::documentChanged, this, &Object3DDocker::refresh);
    connect(&m_editor, &Editor::documentReplaced, this, &Object3DDocker::refresh);
    connect(&Render3DQueue::instance(), &Render3DQueue::updated, this, [this](quint64 slot) {
        if (const Object3D* o = target(); o && slot == quint64(o->id()))
            updateStatus();
    });
    refresh();
}

const Object3D* Object3DDocker::target() const
{
    return m_editor.selected3D();
}

// --- Bereiche -------------------------------------------------------------------------------

void Object3DDocker::forBodies(d3::Scene& s, const std::function<void(d3::Body&)>& fn) const
{
    for (int i = 0; i < s.bodies.size(); ++i)
        if (m_body < 0 || i == m_body)
            fn(s.bodies[i]);
}

const d3::Body* Object3DDocker::firstBody(const d3::Scene& s) const
{
    if (s.bodies.isEmpty())
        return nullptr;
    return &s.bodies[std::clamp(m_body, 0, int(s.bodies.size()) - 1)];
}

void Object3DDocker::forParts(d3::Scene& s, const std::function<void(d3::Part&)>& fn) const
{
    forBodies(s, [&](d3::Body& b) {
        for (int i = 0; i < b.parts.size(); ++i)
            if (m_part < 0 || i == m_part)
                fn(b.parts[i]);
    });
}

const d3::Part* Object3DDocker::firstPart(const d3::Scene& s) const
{
    const d3::Body* b = firstBody(s);
    if (!b || b->parts.isEmpty())
        return nullptr;
    return &b->parts[std::clamp(m_part, 0, int(b->parts.size()) - 1)];
}

d3::Light* Object3DDocker::light(d3::Scene& s) const
{
    return m_light >= 0 && m_light < s.lights.size() ? &s.lights[m_light] : nullptr;
}

const d3::Light* Object3DDocker::light(const d3::Scene& s) const
{
    return m_light >= 0 && m_light < s.lights.size() ? &s.lights[m_light] : nullptr;
}

// --- Felder ---------------------------------------------------------------------------------

void Object3DDocker::change(const std::function<void(d3::Scene&)>& fn, const QString& label)
{
    if (m_updating)
        return;
    const Object3D* o = target();
    if (!o)
        return;
    d3::Scene s = o->scene();
    fn(s);
    m_editor.set3DScene(o->id(), s, label);
}

void Object3DDocker::store(const Field& f, const QVariant& value)
{
    change([&](d3::Scene& s) { f.set(s, value); }, f.label);
}

QWidget* Object3DDocker::addSpin(QFormLayout* form, const QString& name, const QString& label, double min, double max,
                                 const QString& suffix, int decimals, std::function<double(const d3::Scene&)> get,
                                 std::function<void(d3::Scene&, double)> set, std::function<bool(const d3::Scene&)> visible)
{
    auto* s = new ExpressionSpinBox(form->parentWidget());
    s->setObjectName(name);
    s->setRange(min, max);
    s->setDecimals(decimals);
    s->setSuffix(suffix);
    s->setKeyboardTracking(false);
    form->addRow(label, s);
    Field f;
    f.widget = s;
    f.form = form;
    f.get = [get](const d3::Scene& sc) { return QVariant(get(sc)); };
    f.set = [set](d3::Scene& sc, const QVariant& v) { set(sc, v.toDouble()); };
    f.visible = std::move(visible);
    f.label = QString(label).remove(QLatin1Char(':'));
    m_fields.push_back(f);
    const std::size_t index = m_fields.size() - 1;
    connect(s, &QDoubleSpinBox::valueChanged, this, [this, index](double v) { store(m_fields[index], v); });
    return s;
}

QWidget* Object3DDocker::addCheck(QFormLayout* form, const QString& name, const QString& label, std::function<bool(const d3::Scene&)> get,
                                  std::function<void(d3::Scene&, bool)> set, std::function<bool(const d3::Scene&)> visible)
{
    auto* c = new QCheckBox(label, form->parentWidget());
    c->setObjectName(name);
    form->addRow(c);
    Field f;
    f.widget = c;
    f.form = form;
    f.get = [get](const d3::Scene& sc) { return QVariant(get(sc)); };
    f.set = [set](d3::Scene& sc, const QVariant& v) { set(sc, v.toBool()); };
    f.visible = std::move(visible);
    f.label = label;
    m_fields.push_back(f);
    const std::size_t index = m_fields.size() - 1;
    connect(c, &QCheckBox::toggled, this, [this, index](bool v) { store(m_fields[index], v); });
    return c;
}

QWidget* Object3DDocker::addCombo(QFormLayout* form, const QString& name, const QString& label, const QStringList& items,
                                  std::function<int(const d3::Scene&)> get, std::function<void(d3::Scene&, int)> set,
                                  std::function<bool(const d3::Scene&)> visible)
{
    auto* c = new QComboBox(form->parentWidget());
    c->setObjectName(name);
    c->addItems(items);
    form->addRow(label, c);
    Field f;
    f.widget = c;
    f.form = form;
    f.get = [get](const d3::Scene& sc) { return QVariant(get(sc)); };
    f.set = [set](d3::Scene& sc, const QVariant& v) { set(sc, v.toInt()); };
    f.visible = std::move(visible);
    f.label = QString(label).remove(QLatin1Char(':'));
    m_fields.push_back(f);
    const std::size_t index = m_fields.size() - 1;
    connect(c, &QComboBox::currentIndexChanged, this, [this, index](int v) { store(m_fields[index], v); });
    return c;
}

QWidget* Object3DDocker::addColor(QFormLayout* form, const QString& name, const QString& label, std::function<Color(const d3::Scene&)> get,
                                  std::function<void(d3::Scene&, const Color&)> set, std::function<bool(const d3::Scene&)> visible)
{
    auto* b = new QToolButton(form->parentWidget());
    b->setObjectName(name);
    b->setIconSize(QSize(28, 16));
    b->setToolButtonStyle(Qt::ToolButtonIconOnly);
    form->addRow(label, b);
    Field f;
    f.widget = b;
    f.form = form;
    f.get = [get](const d3::Scene& sc) { return QVariant(get(sc).toQColor()); };
    f.set = [set](d3::Scene& sc, const QVariant& v) { set(sc, Color::fromQColor(v.value<QColor>())); };
    f.visible = std::move(visible);
    f.label = QString(label).remove(QLatin1Char(':'));
    m_fields.push_back(f);
    const std::size_t index = m_fields.size() - 1;
    connect(b, &QToolButton::clicked, this, [this, index, b, label] {
        const QColor current = b->property("color").value<QColor>();
        if (const std::optional<Color> c = ColorDialog::getColor(this, QString(label).remove(QLatin1Char(':')), Color::fromQColor(current)))
            store(m_fields[index], c->toQColor());
    });
    return b;
}

bool Object3DDocker::setField(const QString& name, const QVariant& value)
{
    for (const Field& f : m_fields)
        if (f.widget->objectName() == name) {
            if (qobject_cast<QToolButton*>(f.widget)) {
                store(f, value);
                return true;
            }
            if (auto* s = qobject_cast<QDoubleSpinBox*>(f.widget))
                s->setValue(value.toDouble());
            else if (auto* c = qobject_cast<QCheckBox*>(f.widget))
                c->setChecked(value.toBool());
            else if (auto* c = qobject_cast<QComboBox*>(f.widget))
                c->setCurrentIndex(value.toInt());
            return true;
        }
    return false;
}

QVariant Object3DDocker::field(const QString& name) const
{
    const Object3D* o = target();
    for (const Field& f : m_fields)
        if (f.widget->objectName() == name)
            return o ? f.get(o->scene()) : QVariant();
    return {};
}

void Object3DDocker::selectBody(int index)
{
    m_bodies->setCurrentIndex(index + 1);
}

void Object3DDocker::selectPart(int index)
{
    m_parts->setCurrentIndex(index + 1);
}

void Object3DDocker::selectLight(int index)
{
    m_lights->setCurrentRow(index);
}

// --- Reiter ---------------------------------------------------------------------------------

QWidget* Object3DDocker::buildShapeTab()
{
    auto* page = new QWidget;
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(4, 4, 4, 4);
    QFormLayout* f = nullptr;
    group(v, tr("Form"), &f);
    auto body = [this](const d3::Scene& s) { return firstBody(s); };
    auto profile = [body](const d3::Scene& s) { return isProfile(body(s)); };
    auto shapeIs = [body](d3::Shape shape) {
        return [body, shape](const d3::Scene& s) { const d3::Body* b = body(s); return b && b->geometry.shape == shape; };
    };
    addCombo(f, QStringLiteral("d3-shape"), tr("Art:"), {tr("Extrudieren"), tr("Aufblasen"), tr("Drehkörper")},
             [body](const d3::Scene& s) { const auto* b = body(s); return b ? std::min(int(b->geometry.shape), 2) : 0; },
             [this](d3::Scene& s, int i) {
                 forBodies(s, [i](d3::Body& b) {
                     if (isProfile(&b))
                         b.geometry.shape = d3::Shape(std::clamp(i, 0, 2));
                 });
             },
             profile);
    addCombo(f, QStringLiteral("d3-primitive"), tr("Grundkörper:"), {tr("Kugel"), tr("Würfel"), tr("Zylinder"), tr("Kegel"), tr("Torus"), tr("Kapsel")},
             [body](const d3::Scene& s) { const auto* b = body(s); return b ? int(b->geometry.primitive) : 0; },
             [this](d3::Scene& s, int i) {
                 forBodies(s, [i](d3::Body& b) {
                     if (b.geometry.shape == d3::Shape::Primitive)
                         b.geometry.primitive = d3::Primitive(std::clamp(i, 0, 5));
                 });
             },
             shapeIs(d3::Shape::Primitive));
    addSpin(f, QStringLiteral("d3-depth"), tr("Tiefe:"), 0.1, 2000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.depth : 10.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.depth = v; }); },
            [body](const d3::Scene& s) {
                const auto* b = body(s);
                return b && (b->geometry.shape == d3::Shape::Extrude || b->geometry.shape == d3::Shape::Inflate || d3::fireFromProfile(*b));
            });
    addSpin(f, QStringLiteral("d3-inflate"), tr("Wölbung reicht nach innen:"), 1.0, 100.0, QStringLiteral(" %"), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.inflate : 100.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.inflate = v; }); }, shapeIs(d3::Shape::Inflate));
    addCheck(f, QStringLiteral("d3-bothSides"), tr("Vorn und hinten gewölbt"),
             [body](const d3::Scene& s) { const auto* b = body(s); return b && b->geometry.bothSides; },
             [this](d3::Scene& s, bool v) { forBodies(s, [v](d3::Body& b) { b.geometry.bothSides = v; }); }, shapeIs(d3::Shape::Inflate));
    addSpin(f, QStringLiteral("d3-axis"), tr("Drehachse:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.axis * 100.0 : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.axis = v / 100.0; }); }, shapeIs(d3::Shape::Revolve));
    auto prim = shapeIs(d3::Shape::Primitive);
    addSpin(f, QStringLiteral("d3-sizeX"), tr("Breite:"), 0.1, 5000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.size.x : 40.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.size.x = v; }); }, prim);
    addSpin(f, QStringLiteral("d3-sizeY"), tr("Höhe:"), 0.1, 5000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.size.y : 40.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.size.y = v; }); },
            [body](const d3::Scene& s) {
                const auto* b = body(s);
                return b && b->geometry.shape == d3::Shape::Primitive && b->geometry.primitive != d3::Primitive::Sphere
                       && b->geometry.primitive != d3::Primitive::Torus;
            });
    addSpin(f, QStringLiteral("d3-sizeZ"), tr("Tiefe:"), 0.1, 5000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.size.z : 40.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.size.z = v; }); },
            [body](const d3::Scene& s) {
                const auto* b = body(s);
                return b && b->geometry.shape == d3::Shape::Primitive
                       && (b->geometry.primitive == d3::Primitive::Box || b->geometry.primitive == d3::Primitive::Torus);
            });
    addSpin(f, QStringLiteral("d3-rounding"), tr("Kanten runden:"), 0.0, 1000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.rounding : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.rounding = v; }); },
            [body](const d3::Scene& s) {
                const auto* b = body(s);
                return b && b->geometry.shape == d3::Shape::Primitive
                       && (b->geometry.primitive == d3::Primitive::Box || b->geometry.primitive == d3::Primitive::Cylinder);
            });
    addSpin(f, QStringLiteral("d3-topRadius"), tr("Radius oben:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.topRadius : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.topRadius = v; }); },
            [body](const d3::Scene& s) {
                const auto* b = body(s);
                return b && b->geometry.shape == d3::Shape::Primitive && b->geometry.primitive == d3::Primitive::Cone;
            });
    addSpin(f, QStringLiteral("d3-scale"), tr("Massstab:"), 1.0, 10000.0, QStringLiteral(" %"), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.scale * 100.0 : 100.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.scale = v / 100.0; }); }, shapeIs(d3::Shape::Mesh));

    // Feuer: Partikel steigen von der Quelle auf, wirbeln, kühlen ab und werden zu Rauch
    group(v, tr("Feuer"), &f);
    auto fire = shapeIs(d3::Shape::Fire);
    auto fireSpin = [&](const QString& name, const QString& label, double lo, double hi, const QString& suffix, int decimals,
                        double d3::FireParams::*member, std::function<bool(const d3::Scene&)> visible) {
        return addSpin(f, name, label, lo, hi, suffix, decimals,
                       [body, member](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.fire.*member : 0.0; },
                       [this, member](d3::Scene& s, double val) {
                           forBodies(s, [member, val](d3::Body& b) {
                               if (b.geometry.shape == d3::Shape::Fire)
                                   b.geometry.fire.*member = val;
                           });
                       },
                       std::move(visible));
    };
    fireSpin(QStringLiteral("d3-fireHeight"), tr("Höhe der Flammen:"), 0.5, 5000.0, QStringLiteral(" mm"), 1, &d3::FireParams::height, fire);
    fireSpin(QStringLiteral("d3-fireWidth"), tr("Breite der Quelle:"), 0.1, 5000.0, QStringLiteral(" mm"), 1, &d3::FireParams::width,
             [body](const d3::Scene& s) { const auto* b = body(s); return b && b->geometry.shape == d3::Shape::Fire && !d3::fireFromProfile(*b); });
    fireSpin(QStringLiteral("d3-fireTurbulence"), tr("Wirbel:"), 0.0, 100.0, QStringLiteral(" %"), 0, &d3::FireParams::turbulence, fire);
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(fireSpin(QStringLiteral("d3-fireTemperature"), tr("Temperatur:"), 800.0, 12000.0,
                                                           QStringLiteral(" K"), 0, &d3::FireParams::temperature, fire)))
        sb->setToolTip(tr("Glut 1000 K, Kerze 1900 K, Holzfeuer 1400 K, Gasflamme 2200 K; heisser = heller und weisser"));
    fireSpin(QStringLiteral("d3-fireIntensity"), tr("Helligkeit:"), 0.0, 1000.0, QStringLiteral(" %"), 0, &d3::FireParams::intensity, fire);
    fireSpin(QStringLiteral("d3-fireSmoke"), tr("Rauch:"), 0.0, 100.0, QStringLiteral(" %"), 0, &d3::FireParams::smoke, fire);
    addSpin(f, QStringLiteral("d3-fireSeed"), tr("Zufallswert:"), 1.0, 99999.0, QString(), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? double(b->geometry.fire.seed) : 1.0; },
            [this](d3::Scene& s, double val) {
                forBodies(s, [val](d3::Body& b) {
                    if (b.geometry.shape == d3::Shape::Fire)
                        b.geometry.fire.seed = int(std::lround(val));
                });
            },
            fire)
        ->setToolTip(tr("Ein anderer Wert ergibt eine andere Flamme"));

    // Verknüpfung mit den Körpern davor (Objekt > Formen auf 3D-Objekte angewandt)
    group(v, tr("Verknüpfung"), &f);
    auto linkable = [this](const d3::Scene& s) {
        return m_body > 0 && m_body < s.bodies.size() && s.bodies[m_body].geometry.shape != d3::Shape::Mesh
               && s.bodies[m_body].geometry.shape != d3::Shape::Fire;
    };
    auto linked = [this, linkable](const d3::Scene& s) { return linkable(s) && s.bodies[m_body].combine != d3::Combine::None; };
    addCombo(f, QStringLiteral("d3-combine"), tr("Mit den Körpern davor:"),
             {tr("Eigenständig"), tr("Verschmolzen"), tr("Schneidet aus"), tr("Schnittmenge")},
             [this, linkable](const d3::Scene& s) { return linkable(s) ? int(s.bodies[m_body].combine) : 0; },
             [this, linkable](d3::Scene& s, int i) {
                 if (linkable(s))
                     s.bodies[m_body].combine = d3::Combine(std::clamp(i, 0, 3));
             },
             linkable);
    addSpin(f, QStringLiteral("d3-blend"), tr("Weicher Übergang:"), 0.0, 1000.0, QStringLiteral(" mm"), 1,
            [this, linkable](const d3::Scene& s) { return linkable(s) ? s.bodies[m_body].blend : 0.0; },
            [this, linkable](d3::Scene& s, double v) {
                if (linkable(s))
                    s.bodies[m_body].blend = std::max(0.0, v);
            },
            linked);

    group(v, tr("In Scheiben schneiden"), &f);
    auto notMesh = [body](const d3::Scene& s) {
        const auto* b = body(s);
        return b && b->geometry.shape != d3::Shape::Mesh && b->geometry.shape != d3::Shape::Fire;
    };
    auto sliced = [body](const d3::Scene& s) { const auto* b = body(s); return b && b->geometry.shape != d3::Shape::Mesh && b->geometry.slices > 1; };
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-slices"), tr("Scheiben:"), 1.0, 64.0, QString(), 0,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? double(b->geometry.slices) : 1.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.slices = std::clamp(int(std::lround(v)), 1, 64); }); },
            notMesh)))
        sb->setSpecialValueText(tr("keine"));
    addSpin(f, QStringLiteral("d3-sliceGap"), tr("Fuge:"), 0.0, 1000.0, QStringLiteral(" mm"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.sliceGap : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.sliceGap = v; }); }, sliced);
    addSpin(f, QStringLiteral("d3-sliceTwist"), tr("Drehung je Scheibe:"), -180.0, 180.0, QStringLiteral(" °"), 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.sliceTwist : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.sliceTwist = v; }); }, sliced);
    addCombo(f, QStringLiteral("d3-sliceColors"), tr("Farben:"), {tr("Alle gleich"), tr("Regenbogen"), tr("Nach unten dunkler")},
             [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.sliceColors : 0; },
             [this](d3::Scene& s, int v) { forBodies(s, [v](d3::Body& b) { b.geometry.sliceColors = v; }); }, sliced);

    group(v, tr("Abschrägung"), &f);
    auto bevelable = [body](const d3::Scene& s) {
        const auto* b = body(s);
        return b && (b->geometry.shape == d3::Shape::Extrude);
    };
    auto bevelOn = [body](const d3::Scene& s) {
        const auto* b = body(s);
        return b && b->geometry.shape == d3::Shape::Extrude && b->geometry.bevel != d3::BevelShape::None;
    };
    addCombo(f, QStringLiteral("d3-bevel"), tr("Abschrägung:"), {tr("Keine"), tr("Flach"), tr("Rund"), tr("Hohlkehle")},
             [body](const d3::Scene& s) { const auto* b = body(s); return b ? int(b->geometry.bevel) : 0; },
             [this](d3::Scene& s, int i) { forBodies(s, [i](d3::Body& b) { b.geometry.bevel = d3::BevelShape(std::clamp(i, 0, 3)); }); }, bevelable);
    addSpin(f, QStringLiteral("d3-bevelWidth"), tr("Breite:"), 0.0, 500.0, QStringLiteral(" mm"), 2,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.bevelWidth : 1.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.bevelWidth = v; }); }, bevelOn);
    addSpin(f, QStringLiteral("d3-bevelDepth"), tr("Tiefe:"), 0.0, 500.0, QStringLiteral(" mm"), 2,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->geometry.bevelDepth : 1.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.geometry.bevelDepth = v; }); }, bevelOn);
    addCheck(f, QStringLiteral("d3-bevelBack"), tr("Hinten gleich abschrägen"),
             [body](const d3::Scene& s) { const auto* b = body(s); return b && b->geometry.bevelBack; },
             [this](d3::Scene& s, bool v) { forBodies(s, [v](d3::Body& b) { b.geometry.bevelBack = v; }); }, bevelOn);

    group(v, tr("Lage des Körpers"), &f);
    const QString deg = QStringLiteral(" °");
    addSpin(f, QStringLiteral("d3-bodyRotX"), tr("Drehung x:"), -360.0, 360.0, deg, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->rotation.x : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.rotation.x = v; }); });
    addSpin(f, QStringLiteral("d3-bodyRotY"), tr("Drehung y:"), -360.0, 360.0, deg, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->rotation.y : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.rotation.y = v; }); });
    addSpin(f, QStringLiteral("d3-bodyRotZ"), tr("Drehung z:"), -360.0, 360.0, deg, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->rotation.z : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.rotation.z = v; }); });
    const QString mm = QStringLiteral(" mm");
    addSpin(f, QStringLiteral("d3-offsetX"), tr("Verschiebung x:"), -10000.0, 10000.0, mm, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->offset.x : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.offset.x = v; }); });
    addSpin(f, QStringLiteral("d3-offsetY"), tr("Verschiebung y:"), -10000.0, 10000.0, mm, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->offset.y : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.offset.y = v; }); });
    addSpin(f, QStringLiteral("d3-offsetZ"), tr("Verschiebung z:"), -10000.0, 10000.0, mm, 1,
            [body](const d3::Scene& s) { const auto* b = body(s); return b ? b->offset.z : 0.0; },
            [this](d3::Scene& s, double v) { forBodies(s, [v](d3::Body& b) { b.offset.z = v; }); });
    addCheck(f, QStringLiteral("d3-castShadow"), tr("Wirft Schatten"),
             [body](const d3::Scene& s) { const auto* b = body(s); return !b || b->castShadow; },
             [this](d3::Scene& s, bool v) { forBodies(s, [v](d3::Body& b) { b.castShadow = v; }); });
    addCheck(f, QStringLiteral("d3-receiveShadow"), tr("Empfängt Schatten"),
             [body](const d3::Scene& s) { const auto* b = body(s); return !b || b->receiveShadow; },
             [this](d3::Scene& s, bool v) { forBodies(s, [v](d3::Body& b) { b.receiveShadow = v; }); });

    group(v, tr("Ganze Szene"), &f);
    addSpin(f, QStringLiteral("d3-rotX"), tr("Drehung x:"), -360.0, 360.0, deg, 1, [](const d3::Scene& s) { return s.rotation.x; },
            [](d3::Scene& s, double v) { s.rotation.x = v; });
    addSpin(f, QStringLiteral("d3-rotY"), tr("Drehung y:"), -360.0, 360.0, deg, 1, [](const d3::Scene& s) { return s.rotation.y; },
            [](d3::Scene& s, double v) { s.rotation.y = v; });
    addSpin(f, QStringLiteral("d3-rotZ"), tr("Drehung z:"), -360.0, 360.0, deg, 1, [](const d3::Scene& s) { return s.rotation.z; },
            [](d3::Scene& s, double v) { s.rotation.z = v; });
    addCheck(f, QStringLiteral("d3-mutualShadows"), tr("Körper werfen Schatten aufeinander"), [](const d3::Scene& s) { return s.mutualShadows; },
             [](d3::Scene& s, bool v) { s.mutualShadows = v; }, [](const d3::Scene& s) { return s.bodies.size() > 1; });
    auto* tip = new QLabel(tr("Mit dem Hilfsmittel „3D drehen“ dreht man Szene und Körper direkt mit der Maus."), page);
    tip->setWordWrap(true);
    v->addWidget(tip);
    v->addStretch(1);
    return page;
}

QWidget* Object3DDocker::buildMaterialTab()
{
    auto* page = new QWidget;
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(4, 4, 4, 4);
    auto* partRow = new QHBoxLayout;
    partRow->addWidget(new QLabel(tr("Teil:"), page));
    m_parts = new QComboBox(page);
    m_parts->setObjectName(QStringLiteral("d3-part"));
    partRow->addWidget(m_parts, 1);
    v->addLayout(partRow);
    connect(m_parts, &QComboBox::currentIndexChanged, this, [this](int i) {
        if (m_updating)
            return;
        m_part = i - 1;
        refresh();
    });
    auto* libBox = new QGroupBox(tr("Bibliothek"), page);
    auto* lib = new QVBoxLayout(libBox);
    m_materials = new MaterialBrowser(false, libBox);
    lib->addWidget(m_materials);
    v->addWidget(libBox);
    connect(m_materials, &MaterialBrowser::chosen, this, [this](const QString& id) { applyLibraryMaterial(id); });

    QFormLayout* f = nullptr;
    group(v, tr("Oberfläche"), &f);
    auto part = [this](const d3::Scene& s) { return firstPart(s); };
    auto matSpin = [&](const QString& name, const QString& label, double min, double max, const QString& suffix, int dec,
                       double d3::Material::*member, std::function<bool(const d3::Scene&)> vis = {}) {
        addSpin(f, name, label, min, max, suffix, dec,
                [part, member](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.*member : d3::Material().*member; },
                [this, member](d3::Scene& s, double x) { forParts(s, [x, member](d3::Part& p) { p.material.*member = x; }); }, std::move(vis));
    };
    addColor(f, QStringLiteral("d3-color"), tr("Farbe:"),
             [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.color : Color(200, 60, 40); },
             [this](d3::Scene& s, const Color& c) { forParts(s, [c](d3::Part& p) { p.material.color = c; }); });
    addCheck(f, QStringLiteral("d3-ownSide"), tr("Eigene Farbe für Seiten und Abschrägung"),
             [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.side.has_value(); },
             [this](d3::Scene& s, bool on) {
                 forParts(s, [on](d3::Part& p) {
                     if (on && !p.material.side)
                         p.material.side = p.material.color.toQColor().darker(130).isValid() ? Color::fromQColor(p.material.color.toQColor().darker(130))
                                                                                             : p.material.color;
                     else if (!on)
                         p.material.side.reset();
                 });
             });
    addColor(f, QStringLiteral("d3-sideColor"), tr("Seitenfarbe:"),
             [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.side ? *p->material.side : Color(128, 128, 128); },
             [this](d3::Scene& s, const Color& c) { forParts(s, [c](d3::Part& p) { p.material.side = c; }); },
             [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.side.has_value(); });
    const QString pct = QStringLiteral(" %");
    matSpin(QStringLiteral("d3-gloss"), tr("Glanzlichter:"), 0, 100, pct, 0, &d3::Material::gloss);
    matSpin(QStringLiteral("d3-roughness"), tr("Rauheit:"), 0, 100, pct, 0, &d3::Material::roughness);
    matSpin(QStringLiteral("d3-metal"), tr("Metall:"), 0, 100, pct, 0, &d3::Material::metal);
    matSpin(QStringLiteral("d3-reflection"), tr("Spiegelung:"), 0, 100, pct, 0, &d3::Material::reflection);
    matSpin(QStringLiteral("d3-transparency"), tr("Durchsichtigkeit (Glas):"), 0, 100, pct, 0, &d3::Material::transparency);
    matSpin(QStringLiteral("d3-ior"), tr("Brechzahl:"), 1.0, 3.0, QString(), 2, &d3::Material::ior,
            [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.transparency > 0.0; });
    matSpin(QStringLiteral("d3-translucency"), tr("Durchscheinen:"), 0, 100, pct, 0, &d3::Material::translucency);
    matSpin(QStringLiteral("d3-scatterDistance"), tr("Licht dringt ein:"), 0.05, 500.0, QStringLiteral(" mm"), 2, &d3::Material::scatterDistance,
            [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.translucency > 0.0; });
    matSpin(QStringLiteral("d3-glow"), tr("Leuchten:"), 0, 100, pct, 0, &d3::Material::glow);
    matSpin(QStringLiteral("d3-anisotropy"), tr("Gebürstet (gerichteter Glanz):"), 0, 100, pct, 0, &d3::Material::anisotropy);
    matSpin(QStringLiteral("d3-dispersion"), tr("Farbzerstreuung (Feuer):"), 0, 100, pct, 0, &d3::Material::dispersion,
            [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.transparency > 0.0; });

    group(v, tr("Muster"), &f);
    QStringList kinds;
    for (int k = 0; k < int(d3::Texture::Kind::Count); ++k)
        kinds << d3::Texture::kindName(d3::Texture::Kind(k));
    auto textured = [part](const d3::Scene& s) { const auto* p = part(s); return p && p->material.texture.kind != d3::Texture::Kind::None; };
    auto pattern = [part](const d3::Scene& s) {
        const auto* p = part(s);
        return p && p->material.texture.kind != d3::Texture::Kind::None && p->material.texture.kind != d3::Texture::Kind::Image;
    };
    addCombo(f, QStringLiteral("d3-texture"), tr("Muster:"), kinds,
             [part](const d3::Scene& s) { const auto* p = part(s); return p ? int(p->material.texture.kind) : 0; },
             [this](d3::Scene& s, int k) {
                 forParts(s, [k](d3::Part& p) {
                     p.material.texture.kind = d3::Texture::Kind(std::clamp(k, 0, int(d3::Texture::Kind::Count) - 1));
                     // Gerechnete Muster brauchen keine Bildprojektion
                     if (p.material.texture.kind != d3::Texture::Kind::Image && p.material.texture.mapping == d3::Texture::Mapping::Uv)
                         p.material.texture.mapping = d3::Texture::Mapping::Box;
                 });
             });
    addCombo(f, QStringLiteral("d3-mapping"), tr("Projektion:"), {tr("Eben"), tr("Würfel"), tr("Zylinder"), tr("Kugel"), tr("UV (Modell)")},
             [part](const d3::Scene& s) { const auto* p = part(s); return p ? int(p->material.texture.mapping) : 0; },
             [this](d3::Scene& s, int m) { forParts(s, [m](d3::Part& p) { p.material.texture.mapping = d3::Texture::Mapping(std::clamp(m, 0, 4)); }); },
             textured);
    addSpin(f, QStringLiteral("d3-textureScale"), tr("Grösse:"), 0.1, 10000.0, QStringLiteral(" mm"), 1,
            [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.texture.scale : 10.0; },
            [this](d3::Scene& s, double x) { forParts(s, [x](d3::Part& p) { p.material.texture.scale = x; }); }, textured);
    addColor(f, QStringLiteral("d3-color2"), tr("Farbe 2:"),
             [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.texture.color2 : Color(60, 60, 60); },
             [this](d3::Scene& s, const Color& c) { forParts(s, [c](d3::Part& p) { p.material.texture.color2 = c; }); }, pattern);
    addColor(f, QStringLiteral("d3-color3"), tr("Farbe 3:"),
             [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.texture.color3 : Color(20, 20, 20); },
             [this](d3::Scene& s, const Color& c) { forParts(s, [c](d3::Part& p) { p.material.texture.color3 = c; }); }, pattern);
    addSpin(f, QStringLiteral("d3-bump"), tr("Relief:"), 0.0, 100.0, pct, 0,
            [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.texture.bump : 0.0; },
            [this](d3::Scene& s, double x) { forParts(s, [x](d3::Part& p) { p.material.texture.bump = x; }); }, pattern);
    addSpin(f, QStringLiteral("d3-normalStrength"), tr("Tiefe der Struktur:"), 0.0, 400.0, pct, 0,
            [part](const d3::Scene& s) { const auto* p = part(s); return p ? p->material.texture.normalStrength : 100.0; },
            [this](d3::Scene& s, double x) { forParts(s, [x](d3::Part& p) { p.material.texture.normalStrength = x; }); },
            [part](const d3::Scene& s) { const auto* p = part(s); return p && !p->material.texture.normalMap.isEmpty(); });
    v->addStretch(1);
    return page;
}

QWidget* Object3DDocker::buildLightTab()
{
    auto* page = new QWidget;
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(4, 4, 4, 4);
    m_lights = new QListWidget(page);
    m_lights->setObjectName(QStringLiteral("d3-lights"));
    m_lights->setMaximumHeight(96);
    v->addWidget(m_lights);
    auto* row = new QHBoxLayout;
    m_addLight = new QPushButton(tr("Licht hinzufügen"), page);
    m_removeLight = new QPushButton(tr("Entfernen"), page);
    row->addWidget(m_addLight);
    row->addWidget(m_removeLight);
    row->addStretch(1);
    v->addLayout(row);
    connect(m_lights, &QListWidget::currentRowChanged, this, [this](int r) {
        if (m_updating || r < 0)
            return;
        m_light = r;
        refresh();
    });
    connect(m_addLight, &QPushButton::clicked, this, [this] {
        const Object3D* o = target();
        if (!o)
            return;
        change([](d3::Scene& s) {
            d3::Light l;
            l.azimuth = 45.0;
            l.elevation = 35.0;
            l.intensity = 50.0;
            s.lights << l;
        }, tr("Licht hinzufügen"));
        m_light = int(target() ? target()->scene().lights.size() - 1 : 0);
        refresh();
    });
    connect(m_removeLight, &QPushButton::clicked, this, [this] {
        const Object3D* o = target();
        if (!o || m_light < 0 || m_light >= o->scene().lights.size())
            return;
        const int index = m_light;
        change([index](d3::Scene& s) { s.lights.removeAt(index); }, tr("Licht entfernen"));
        m_light = std::max(0, index - 1);
        refresh();
    });
    QFormLayout* f = nullptr;
    group(v, tr("Gewähltes Licht"), &f);
    auto has = [this](const d3::Scene& s) { return light(s) != nullptr; };
    {
        QStringList presets{tr("Vorlage wählen …")};
        for (const char* n : d3::Light::presetNames())
            presets << QObject::tr(n);
        addCombo(f, QStringLiteral("d3-lightPreset"), tr("Lichtart:"), presets, [](const d3::Scene&) { return 0; },
                 [this](d3::Scene& s, int i) {
                     if (auto* l = light(s); l && i > 0)
                         d3::Light::applyPreset(i - 1, *l, s.environment);
                 },
                 has);
    }
    addSpin(f, QStringLiteral("d3-lightAzimuth"), tr("Richtung:"), -360.0, 360.0, QStringLiteral(" °"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->azimuth : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->azimuth = x; }, has);
    addSpin(f, QStringLiteral("d3-lightElevation"), tr("Höhe:"), 0.0, 90.0, QStringLiteral(" °"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->elevation : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->elevation = x; }, has);
    addCombo(f, QStringLiteral("d3-lightKind"), tr("Typ:"), {tr("Sonne oder Punktlicht"), tr("Röhre"), tr("Fläche")},
             [this](const d3::Scene& s) { const auto* l = light(s); return l ? int(l->kind) : 0; },
             [this](d3::Scene& s, int i) {
                 if (auto* l = light(s)) {
                     l->kind = d3::LightKind(std::clamp(i, 0, 2));
                     if (l->kind != d3::LightKind::Point && l->distance <= 0.0)
                         l->distance = 500.0;
                     if (l->kind == d3::LightKind::Tube && l->size2 > l->size * 0.5)
                         l->size = 600.0, l->size2 = 26.0;
                 }
             },
             has);
    auto isSun = [this](const d3::Scene& s) { const auto* l = light(s); return l && l->isSun(); };
    auto lightKind = [this](d3::LightKind k, bool local) {
        return [this, k, local](const d3::Scene& s) {
            const auto* l = light(s);
            return l && l->kind == k && (!local || !l->isSun());
        };
    };
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-lightDistance"), tr("Abstand:"), 0.0, 1000000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->distance : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->distance = l->kind == d3::LightKind::Point ? x : std::max(x, 10.0); }, has)))
        sb->setSpecialValueText(tr("unendlich (Sonne)"));
    addSpin(f, QStringLiteral("d3-lightDiameter"), tr("Durchmesser:"), 1.0, 100000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->size : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->size = x; }, lightKind(d3::LightKind::Point, true));
    addSpin(f, QStringLiteral("d3-lightLength"), tr("Länge:"), 1.0, 100000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->size : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->size = x; }, lightKind(d3::LightKind::Tube, false));
    addSpin(f, QStringLiteral("d3-lightTubeDiameter"), tr("Durchmesser:"), 1.0, 10000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->size2 : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->size2 = x; }, lightKind(d3::LightKind::Tube, false));
    addSpin(f, QStringLiteral("d3-lightWidth"), tr("Breite:"), 1.0, 100000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->size : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->size = x; }, lightKind(d3::LightKind::Panel, false));
    addSpin(f, QStringLiteral("d3-lightHeight"), tr("Höhe der Fläche:"), 1.0, 100000.0, QStringLiteral(" mm"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->size2 : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->size2 = x; }, lightKind(d3::LightKind::Panel, false));
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-spotAngle"), tr("Lichtkegel:"), 0.0, 179.0, QStringLiteral(" °"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->spotAngle : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->spotAngle = x; }, lightKind(d3::LightKind::Point, true))))
        sb->setSpecialValueText(tr("rundum"));
    addSpin(f, QStringLiteral("d3-spotSoftness"), tr("Rand des Kegels weich:"), 1.0, 100.0, QStringLiteral(" %"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->spotSoftness : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->spotSoftness = x; },
            [this](const d3::Scene& s) { const auto* l = light(s); return l && !l->isSun() && l->kind == d3::LightKind::Point && l->spotAngle > 0.0; });
    addColor(f, QStringLiteral("d3-lightColor"), tr("Farbe:"),
             [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->color : Color(255, 255, 255); },
             [this](d3::Scene& s, const Color& c) { if (auto* l = light(s)) l->color = c; }, has);
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-lightTemperature"), tr("Farbtemperatur:"), 0.0, 20000.0, QStringLiteral(" K"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->temperature : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->temperature = x > 0.0 ? std::max(x, 1000.0) : 0.0; }, has))) {
        sb->setSpecialValueText(tr("aus (nur Farbe)"));
        sb->setSingleStep(100.0);
        sb->setToolTip(tr("Kerzenlicht 1900 K, Glühbirne 2700 K, Halogen 3200 K, Neon 4000 K, Mittagssonne 5500 K, bedeckter Himmel 6500 K"));
    }
    addSpin(f, QStringLiteral("d3-lightIntensity"), tr("Stärke:"), 0.0, 400.0, QStringLiteral(" %"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->intensity : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->intensity = x; }, has);
    addCheck(f, QStringLiteral("d3-lightShadows"), tr("Wirft Schatten"),
             [this](const d3::Scene& s) { const auto* l = light(s); return l && l->shadows; },
             [this](d3::Scene& s, bool x) { if (auto* l = light(s)) l->shadows = x; }, has);
    addSpin(f, QStringLiteral("d3-lightSoftness"), tr("Grösse der Sonne:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [this](const d3::Scene& s) { const auto* l = light(s); return l ? l->softness : 0.0; },
            [this](d3::Scene& s, double x) { if (auto* l = light(s)) l->softness = x; }, isSun);
    group(v, tr("Umgebungslicht"), &f);
    addSpin(f, QStringLiteral("d3-ambient"), tr("Aufhellung:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.environment.ambient; }, [](d3::Scene& s, double x) { s.environment.ambient = x; });
    auto* tip = new QLabel(tr("Mit dem Hilfsmittel „3D drehen“ zieht man die Lichter als Sonnen über den Kreis; mit gedrückter Umschalttaste "
                              "ändert man ihren Abstand (ganz hinaus = unendlich weit, wie die Sonne)."), page);
    tip->setWordWrap(true);
    v->addWidget(tip);
    v->addStretch(1);
    return page;
}

QWidget* Object3DDocker::buildSceneTab()
{
    auto* page = new QWidget;
    auto* v = new QVBoxLayout(page);
    v->setContentsMargins(4, 4, 4, 4);
    QFormLayout* f = nullptr;
    group(v, tr("Kamera"), &f);
    addSpin(f, QStringLiteral("d3-camDistance"), tr("Abstand:"), 10.0, 100000.0, QStringLiteral(" mm"), 0,
            [](const d3::Scene& s) { return s.camera.distance; }, [](d3::Scene& s, double x) { s.camera.distance = x; },
            [](const d3::Scene& s) { return !s.camera.orthographic; });
    addSpin(f, QStringLiteral("d3-camYaw"), tr("Schwenken:"), -180.0, 180.0, QStringLiteral(" °"), 1,
            [](const d3::Scene& s) { return s.camera.yaw; }, [](d3::Scene& s, double x) { s.camera.yaw = x; });
    addSpin(f, QStringLiteral("d3-camPitch"), tr("Neigen:"), -89.0, 89.0, QStringLiteral(" °"), 1,
            [](const d3::Scene& s) { return s.camera.pitch; }, [](d3::Scene& s, double x) { s.camera.pitch = x; });
    addCheck(f, QStringLiteral("d3-orthographic"), tr("Parallelprojektion (ohne Fluchtpunkt)"),
             [](const d3::Scene& s) { return s.camera.orthographic; }, [](d3::Scene& s, bool x) { s.camera.orthographic = x; });
    addSpin(f, QStringLiteral("d3-aperture"), tr("Blende (Tiefenschärfe):"), 0.0, 200.0, QStringLiteral(" mm"), 1,
            [](const d3::Scene& s) { return s.camera.aperture; }, [](d3::Scene& s, double x) { s.camera.aperture = x; },
            [](const d3::Scene& s) { return !s.camera.orthographic; });
    addSpin(f, QStringLiteral("d3-focus"), tr("Schärfeebene:"), -5000.0, 5000.0, QStringLiteral(" mm"), 1,
            [](const d3::Scene& s) { return s.camera.focus; }, [](d3::Scene& s, double x) { s.camera.focus = x; },
            [](const d3::Scene& s) { return !s.camera.orthographic && s.camera.aperture > 0.0; });
    addSpin(f, QStringLiteral("d3-bloom"), tr("Überstrahlen:"), 0.0, 200.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.camera.bloom; }, [](d3::Scene& s, double x) { s.camera.bloom = x; });
    addSpin(f, QStringLiteral("d3-glare"), tr("Sternfilter:"), 0.0, 200.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.camera.glare; }, [](d3::Scene& s, double x) { s.camera.glare = x; });

    auto* envBox = new QGroupBox(tr("Umgebung"), page);
    auto* ev = new QVBoxLayout(envBox);
    auto* studio = new QPushButton(tr("Ohne HDRI (Fotostudio oder Himmel)"), envBox);
    studio->setObjectName(QStringLiteral("d3-studio"));
    studio->setToolTip(tr("Gerechnetes Fotostudio mit Softboxen oder ein Himmel zum Stand der Sonne statt eines Umgebungsfotos"));
    ev->addWidget(studio);
    m_environments = new MaterialBrowser(true, envBox);
    ev->addWidget(m_environments);
    auto* envForm = new QFormLayout;
    ev->addLayout(envForm);
    v->addWidget(envBox);
    connect(studio, &QPushButton::clicked, this, [this] { applyEnvironment(QString()); });
    connect(m_environments, &MaterialBrowser::chosen, this, [this](const QString& id) { applyEnvironment(id); });
    auto hdri = [](const d3::Scene& s) { return !s.environment.hdri.isEmpty(); };
    auto noHdri = [](const d3::Scene& s) { return s.environment.hdri.isEmpty(); };
    addSpin(envForm, QStringLiteral("d3-hdriRotation"), tr("Drehung:"), -360.0, 360.0, QStringLiteral(" °"), 0,
            [](const d3::Scene& s) { return s.environment.hdriRotation; }, [](d3::Scene& s, double x) { s.environment.hdriRotation = x; }, hdri);
    addSpin(envForm, QStringLiteral("d3-hdriIntensity"), tr("Stärke:"), 0.0, 1000.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.environment.hdriIntensity; }, [](d3::Scene& s, double x) { s.environment.hdriIntensity = x; }, hdri);
    addCombo(envForm, QStringLiteral("d3-envKind"), tr("Ohne HDRI:"), {tr("Fotostudio"), tr("Himmel (Stand der Sonne)")},
             [](const d3::Scene& s) { return int(s.environment.kind); },
             [](d3::Scene& s, int i) { s.environment.kind = i == 1 ? d3::Environment::Kind::Sky : d3::Environment::Kind::Studio; }, noHdri);
    auto studioEnv = [](const d3::Scene& s) { return s.environment.hdri.isEmpty() && s.environment.kind == d3::Environment::Kind::Studio; };
    auto skyEnv = [](const d3::Scene& s) { return s.environment.hdri.isEmpty() && s.environment.kind == d3::Environment::Kind::Sky; };
    addSpin(envForm, QStringLiteral("d3-turbidity"), tr("Dunst:"), 2.0, 10.0, QString(), 1,
            [](const d3::Scene& s) { return s.environment.turbidity; }, [](d3::Scene& s, double x) { s.environment.turbidity = x; }, skyEnv);
    addSpin(envForm, QStringLiteral("d3-overcast"), tr("Bewölkung:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.environment.overcast; }, [](d3::Scene& s, double x) { s.environment.overcast = x; }, skyEnv);
    addColor(envForm, QStringLiteral("d3-sky"), tr("Wände:"), [](const d3::Scene& s) { return s.environment.sky; },
             [](d3::Scene& s, const Color& c) { s.environment.sky = c; }, studioEnv);
    addColor(envForm, QStringLiteral("d3-horizon"), tr("Boden:"), [](const d3::Scene& s) { return s.environment.horizon; },
             [](d3::Scene& s, const Color& c) { s.environment.horizon = c; }, studioEnv);

    group(v, tr("Seite"), &f);
    addCheck(f, QStringLiteral("d3-groundShadow"), tr("Schatten auf die Seite werfen"), [](const d3::Scene& s) { return s.environment.groundShadow; },
             [](d3::Scene& s, bool x) { s.environment.groundShadow = x; });
    addSpin(f, QStringLiteral("d3-shadowOpacity"), tr("Deckkraft:"), 0.0, 100.0, QStringLiteral(" %"), 0,
            [](const d3::Scene& s) { return s.environment.shadowOpacity; }, [](d3::Scene& s, double x) { s.environment.shadowOpacity = x; },
            [](const d3::Scene& s) { return s.environment.groundShadow; });
    addSpin(f, QStringLiteral("d3-groundGap"), tr("Abstand zur Seite:"), 0.0, 1000.0, QStringLiteral(" mm"), 1,
            [](const d3::Scene& s) { return s.environment.groundGap; }, [](d3::Scene& s, double x) { s.environment.groundGap = x; },
            [](const d3::Scene& s) { return s.environment.groundShadow; });

    group(v, tr("Rechnen"), &f);
    addCombo(f, QStringLiteral("d3-quality"), tr("Qualität:"), {tr("Entwurf"), tr("Normal"), tr("Hoch")},
             [](const d3::Scene& s) { return int(s.quality); }, [](d3::Scene& s, int q) { s.quality = d3::Quality(std::clamp(q, 0, 2)); });

    // Druck und Export (Stufe 5): Raster hochauflösend (Auflösung, Abtastwerte, Kante als Vektorpfad) oder Vektor vereinfacht
    group(v, tr("Druck und Export"), &f);
    auto raster = [](const d3::Scene& s) { return s.output.mode == d3::PrintOutput::Mode::Raster; };
    if (auto* cb = qobject_cast<QComboBox*>(addCombo(f, QStringLiteral("d3-printMode"), tr("Ausgabe:"), {tr("Raster hochauflösend"), tr("Vektor vereinfacht")},
                                                     [](const d3::Scene& s) { return int(s.output.mode); },
                                                     [](d3::Scene& s, int i) { s.output.mode = i == 1 ? d3::PrintOutput::Mode::Vector : d3::PrintOutput::Mode::Raster; })))
        cb->setToolTip(tr("Vektor vereinfacht: flache, nach dem Licht schattierte Flächen statt eines Bildes, der Schatten in Stufen. "
                          "Nur für deckende, nicht spiegelnde Szenen ohne Glas, Feuer und Tiefenschärfe; sonst wird das Bild ausgegeben."));
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-printDpi"), tr("Auflösung höchstens:"), 72.0, 2400.0,
                                                         QStringLiteral(" dpi"), 0, [](const d3::Scene& s) { return s.output.dpi; },
                                                         [](d3::Scene& s, double x) { s.output.dpi = x; }, raster))) {
        sb->setSingleStep(100.0);
        sb->setToolTip(tr("PDF, SVG und EPS rechnen das 3D-Bild in dieser Auflösung; Drucker und Bilder mit weniger dpi in ihrer "
                          "eigenen. 600 dpi zeigen im Druck keine Bildpunkte mehr."));
    }
    if (auto* sb = qobject_cast<QDoubleSpinBox*>(addSpin(f, QStringLiteral("d3-printSamples"), tr("Abtastwerte:"), 0.0, 4096.0, QString(), 0,
                                                         [](const d3::Scene& s) { return double(s.output.samples); },
                                                         [](d3::Scene& s, double x) { s.output.samples = int(std::lround(x)); }, raster))) {
        sb->setSpecialValueText(tr("wie Qualität"));
        sb->setSingleStep(16.0);
        sb->setToolTip(tr("Abtastwerte je Bildpunkt für Druck und Export; mehr = ruhigere weiche Schatten und Glas, aber länger"));
    }
    if (auto* cb = addCheck(f, QStringLiteral("d3-printSharpEdges"), tr("Kanten als Vektorpfad (scharf in jeder Vergrösserung)"),
                            [](const d3::Scene& s) { return s.output.sharpEdges; }, [](d3::Scene& s, bool x) { s.output.sharpEdges = x; }, raster))
        cb->setToolTip(tr("Die Körper werden in PDF, SVG und im Druck mit ihrem Umriss als Vektorpfad beschnitten; Schatten auf der "
                          "Seite und Schein bleiben weich"));
    auto* tip = new QLabel(tr("Den Rechenweg (Grafikkarte oder CPU) wählt man unter Extras > Optionen > Global > 3D."), page);
    tip->setWordWrap(true);
    v->addWidget(tip);
    v->addStretch(1);
    return page;
}

// --- Anwenden -------------------------------------------------------------------------------

bool Object3DDocker::applyLibraryMaterial(const QString& id)
{
    const Object3D* o = target();
    if (!o)
        return false;
    d3::Scene s = o->scene();
    bool ok = true;
    forBodies(s, [&](d3::Body& b) {
        // Kachelgrösse nach der Grösse des Körpers: Objekte auf der Seite sind selten lebensgross
        d3::Vec3 mn, mx;
        d3::bodyExtent(b, &mn, &mx, nullptr, nullptr);
        const double extent = std::max({mx.x - mn.x, mx.y - mn.y, mx.z - mn.z});
        const double tile = std::clamp(extent * 0.6, 5.0, 2000.0);
        for (int i = 0; i < b.parts.size(); ++i) {
            if (m_part >= 0 && i != m_part)
                continue;
            const std::optional<d3::Material> m = d3::library::material(id, b.parts[i].material, tile);
            if (!m) {
                ok = false;
                continue;
            }
            // Bild eines Bildobjekts (eigene Textur) wird ersetzt, die Projektion bei Netzen mit UV bleibt
            d3::Material next = *m;
            if (b.geometry.shape == d3::Shape::Mesh && b.parts[i].material.texture.mapping == d3::Texture::Mapping::Uv
                && next.texture.kind == d3::Texture::Kind::Image)
                next.texture.mapping = d3::Texture::Mapping::Uv;
            b.parts[i].material = next;
        }
    });
    if (!ok)
        return false;
    const auto entry = d3::library::find(id);
    m_editor.set3DScene(o->id(), s, tr("Material: %1").arg(entry ? entry->name : id));
    return true;
}

bool Object3DDocker::applyEnvironment(const QString& id)
{
    const Object3D* o = target();
    if (!o)
        return false;
    QString key;
    if (!id.isEmpty()) {
        key = d3::library::environment(id);
        if (key.isEmpty())
            return false;
    }
    change([key](d3::Scene& s) { s.environment.hdri = key; }, id.isEmpty() ? tr("Studio-Umgebung") : tr("HDRI-Umgebung"));
    return true;
}

void Object3DDocker::refresh()
{
    m_updating = true;
    const Object3D* o = target();
    const QList<const DrawObject*> sel = m_editor.selectedObjects();
    bool convertible = false;
    for (const DrawObject* d : sel)
        if (!node_cast<Object3D>(d))
            convertible = true;
    m_convert->setVisible(convertible);
    m_convertEach->setVisible(convertible && sel.size() > 1);
    m_revert->setVisible(o && !o->sources().isEmpty());
    // Ohne 3D-Objekt nur der Hinweis: keine Felder mit Werten des zuletzt gewählten Objekts
    m_tabs->setVisible(o != nullptr);
    m_bodies->setVisible(o != nullptr);
    m_bodyLabel->setVisible(o != nullptr);
    if (o == nullptr || o->id() != m_lastTarget) {
        m_materials->clearChoice();
        m_environments->clearChoice();
    }
    m_lastTarget = o ? o->id() : InvalidNodeId;
    if (!o) {
        m_title->setText(tr("Kein 3D-Objekt gewählt"));
        m_hint->setText(convertible ? tr("Die Auswahl lässt sich in ein 3D-Objekt umwandeln.")
                                    : tr("Wählen Sie ein 3D-Objekt, oder fügen Sie über Effekte > 3D einen Grundkörper oder ein Modell ein."));
        m_hint->setVisible(true);
        m_bodies->clear();
        m_parts->clear();
        m_lights->clear();
        m_status->clear();
        m_updating = false;
        return;
    }
    const d3::Scene& scene = o->scene();
    m_hint->setVisible(false);
    m_title->setText(o->name().isEmpty() ? tr("3D-Objekt") : o->name());
    // Körper
    m_body = std::min(m_body, int(scene.bodies.size()) - 1);
    m_bodies->clear();
    m_bodies->addItem(scene.bodies.size() > 1 ? tr("Alle Körper") : tr("Ganzes Objekt"));
    for (int i = 0; i < scene.bodies.size(); ++i) {
        const d3::Body& b = scene.bodies[i];
        QString item = b.name.isEmpty() || b.name == QLatin1String("curve") || b.name == QLatin1String("group")
                           ? tr("Körper %1").arg(i + 1)
                           : tr("Körper %1: %2").arg(i + 1).arg(b.name);
        if (b.combine == d3::Combine::Trim)
            item += tr(" (schneidet aus)");
        else if (b.combine == d3::Combine::Intersect)
            item += tr(" (Schnittmenge)");
        else if (b.combine == d3::Combine::Weld)
            item += tr(" (verschmolzen)");
        m_bodies->addItem(item);
    }
    m_bodies->setCurrentIndex(m_body + 1);
    // Teile
    const d3::Body* body = firstBody(scene);
    m_parts->clear();
    m_parts->addItem(tr("Alle Teile"));
    if (m_body >= 0 && body)
        for (int i = 0; i < body->parts.size(); ++i)
            m_parts->addItem(body->parts[i].name.isEmpty() ? tr("Teil %1").arg(i + 1) : body->parts[i].name, i);
    m_part = m_body >= 0 && body ? std::min(m_part, int(body->parts.size()) - 1) : -1;
    m_parts->setCurrentIndex(m_part + 1);
    m_parts->setEnabled(m_body >= 0 && body && body->parts.size() > 1);
    // Lichter
    m_lights->clear();
    for (int i = 0; i < scene.lights.size(); ++i) {
        const d3::Light& l = scene.lights[i];
        const QString kind = l.isSun() ? tr("Sonne")
                             : l.kind == d3::LightKind::Tube ? tr("Röhre")
                             : l.kind == d3::LightKind::Panel ? tr("Fläche")
                             : (l.spotAngle > 0.0 ? tr("Scheinwerfer") : tr("Punktlicht"));
        auto* item = new QListWidgetItem(swatch(l.shownColor()),
                                         tr("Licht %1: %2, %3°, Höhe %4°, %5 %").arg(i + 1).arg(kind).arg(qRound(l.azimuth)).arg(qRound(l.elevation)).arg(qRound(l.intensity)),
                                         m_lights);
        Q_UNUSED(item);
    }
    m_light = scene.lights.isEmpty() ? -1 : std::clamp(m_light, 0, int(scene.lights.size()) - 1);
    m_lights->setCurrentRow(m_light);
    m_removeLight->setEnabled(!scene.lights.isEmpty());
    // Felder
    for (const Field& f : m_fields) {
        const QSignalBlocker block(f.widget);
        const QVariant v = f.get(scene);
        if (auto* s = qobject_cast<QDoubleSpinBox*>(f.widget))
            s->setValue(v.toDouble());
        else if (auto* c = qobject_cast<QCheckBox*>(f.widget))
            c->setChecked(v.toBool());
        else if (auto* c = qobject_cast<QComboBox*>(f.widget))
            c->setCurrentIndex(v.toInt());
        else if (auto* b = qobject_cast<QToolButton*>(f.widget)) {
            const QColor color = v.value<QColor>();
            b->setProperty("color", color);
            b->setIcon(swatch(Color::fromQColor(color)));
        }
        if (f.form)
            f.form->setRowVisible(f.widget, !f.visible || f.visible(scene));
    }
    // Gruppen ohne sichtbare Zeile ausblenden (z. B. «Abschrägung» bei Grundkörpern)
    QHash<QFormLayout*, bool> anyRow;
    for (const Field& f : m_fields)
        if (f.form)
            anyRow[f.form] = anyRow.value(f.form) || !f.visible || f.visible(scene);
    for (auto it = anyRow.cbegin(); it != anyRow.cend(); ++it)
        if (auto* box = qobject_cast<QGroupBox*>(it.key()->parentWidget()); box && box->layout() == it.key())
            box->setVisible(it.value());
    m_updating = false;
    updateStatus();
}

void Object3DDocker::updateStatus()
{
    const Object3D* o = target();
    if (!o) {
        m_status->clear();
        return;
    }
    const Render3DQueue::Shot shot = Render3DQueue::instance().shot(o->id());
    if (shot.image.isNull()) {
        m_status->setText(tr("Wird gerechnet …"));
    } else if (!shot.finished) {
        m_status->setText(tr("Wird gerechnet: %1 von %2 Abtastwerten").arg(shot.done).arg(shot.total));
    } else {
        QString text = tr("Gerechnet mit %1: %2 Abtastwerte, %3 s").arg(d3::backendName(shot.backend)).arg(shot.total).arg(QLocale().toString(shot.milliseconds / 1000.0, 'f', 2));
        if (!shot.error.isEmpty())
            text += QStringLiteral("\n") + shot.error;
        m_status->setText(text);
    }
}

} // namespace vek
