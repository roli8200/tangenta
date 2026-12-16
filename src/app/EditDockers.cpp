#include "EditDockers.h"

#include "ColorDialog.h"
#include "EffectTool.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "Hyperlink.h"
#include "Icons.h"
#include "Outline.h"
#include "Theme.h"

#include <QAction>
#include <functional>

#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

namespace vek {

namespace {

QIcon swatch(const std::optional<Color>& c)
{
    QPixmap pix(28, 16);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setPen(QColor(0x70, 0x70, 0x70));
    if (c) {
        p.setBrush(c->toQColor());
        p.drawRect(pix.rect().adjusted(0, 0, -1, -1));
    } else {
        p.setBrush(Qt::white);
        p.drawRect(pix.rect().adjusted(0, 0, -1, -1));
        p.setPen(QPen(QColor(0xc0, 0x20, 0x20), 1.5));
        p.drawLine(pix.rect().topRight(), pix.rect().bottomLeft());
    }
    return QIcon(pix);
}

} // namespace

ObjectPropertiesDocker::ObjectPropertiesDocker(Editor& editor, QWidget* parent) : QWidget(parent), m_editor(editor)
{
    auto* form = new QFormLayout(this);
    m_kind = new QLabel(this);
    form->addRow(m_kind);
    m_name = new QLineEdit(this);
    form->addRow(tr("Name:"), m_name);
    m_fill = new QToolButton(this);
    m_fill->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    form->addRow(tr("Füllung:"), m_fill);
    m_stroke = new QToolButton(this);
    m_stroke->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    form->addRow(tr("Kontur:"), m_stroke);
    m_width = new ExpressionSpinBox(this);
    m_width->setRange(0, 1000);
    m_width->setDecimals(3);
    m_width->setSuffix(QStringLiteral(" mm"));
    m_width->setKeyboardTracking(false);
    form->addRow(tr("Konturbreite:"), m_width);
    m_dash = new QComboBox(this);
    m_dash->addItem(tr("Durchgehend"));
    for (int i = 1; i < outline::dashCount(); ++i)
        m_dash->addItem(tr("Linienstil %1").arg(i));
    form->addRow(tr("Linienstil:"), m_dash);
    m_transparency = new ExpressionSpinBox(this);
    m_transparency->setRange(0, 100);
    m_transparency->setSuffix(QStringLiteral(" %"));
    m_transparency->setKeyboardTracking(false);
    form->addRow(tr("Transparenz:"), m_transparency);
    m_blendMode = createBlendModeCombo(this, tr("Mischmodus"));
    form->addRow(tr("Mischmodus:"), m_blendMode);
    m_blur = new ExpressionSpinBox(this);
    m_blur->setRange(0, 500);
    m_blur->setDecimals(2);
    m_blur->setSuffix(QStringLiteral(" mm"));
    m_blur->setKeyboardTracking(false);
    form->addRow(tr("Unschärfe:"), m_blur);
    m_locked = new QCheckBox(tr("Gesperrt"), this);
    form->addRow(m_locked);
    // Link und Alternativtext: Feld und «…» für den Dialog (Befehle des Hauptfensters, über ihren objectName)
    auto withDialog = [this](QLineEdit* field, const QString& command, const QString& tip) {
        auto* row = new QHBoxLayout;
        row->setSpacing(4);
        row->addWidget(field, 1);
        auto* more = new QToolButton(this);
        more->setText(QStringLiteral("…"));
        more->setToolTip(tip);
        more->setObjectName(command + QStringLiteral("Button"));
        connect(more, &QToolButton::clicked, this, [this, command] {
            if (QAction* a = window()->findChild<QAction*>(command))
                a->trigger();
        });
        row->addWidget(more);
        return row;
    };
    m_link = new QLineEdit(this);
    m_link->setObjectName(QStringLiteral("propertiesLink"));
    m_link->setPlaceholderText(tr("keiner"));
    m_link->setToolTip(tr("Webadresse, Mailadresse oder Telefonnummer; im PDF anklickbar"));
    m_link->setClearButtonEnabled(true);
    form->addRow(tr("Link:"), withDialog(m_link, QStringLiteral("objectLink"), tr("Link bearbeiten …")));
    m_altText = new QLineEdit(this);
    m_altText->setObjectName(QStringLiteral("propertiesAltText"));
    m_altText->setPlaceholderText(tr("keiner"));
    m_altText->setToolTip(tr("Kurze Beschreibung für Bildschirmleser"));
    form->addRow(tr("Alternativtext:"), withDialog(m_altText, QStringLiteral("objectAltText"), tr("Alternativtext bearbeiten …")));
    connect(m_link, &QLineEdit::editingFinished, this, [this] {
        if (m_updating || m_editor.selection().isEmpty())
            return;
        const QString text = m_link->text().trimmed();
        const QString url = hyperlink::normalized(text);
        if (!text.isEmpty() && url.isEmpty()) {
            // ungültig: Feld rot umrandet lassen, nichts ändern
            m_link->setStyleSheet(QStringLiteral("QLineEdit { border: 1px solid %1; }").arg(theme::hex(theme::Ui::Error)));
            m_link->setToolTip(tr("Keine gültige Adresse"));
            return;
        }
        m_link->setStyleSheet(QString());
        m_editor.setObjectsHyperlink(m_editor.selection(), url);
    });
    connect(m_altText, &QLineEdit::editingFinished, this, [this] {
        if (!m_updating && !m_editor.selection().isEmpty())
            m_editor.setObjectsAltText(m_editor.selection(), m_altText->text());
    });

    connect(m_name, &QLineEdit::editingFinished, this, [this] {
        if (!m_updating && m_editor.selection().size() == 1)
            m_editor.renameObject(m_editor.selection().first(), m_name->text());
    });
    connect(m_fill, &QToolButton::clicked, this, [this] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        if (objects.isEmpty())
            return;
        const Color start = objects.first()->style().fill.representativeColor().value_or(Color(255, 255, 255));
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Füllung"), start))
            m_editor.setSelectionFill(Fill::solid(*c));
    });
    connect(m_stroke, &QToolButton::clicked, this, [this] {
        const QList<const DrawObject*> objects = m_editor.selectedObjects();
        if (objects.isEmpty())
            return;
        const Color start = objects.first()->style().stroke.value_or(Color(0, 0, 0));
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Konturfarbe"), start))
            m_editor.setSelectionStroke(*c);
    });
    connect(m_width, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (!m_updating)
            m_editor.setSelectionStrokeWidth(v);
    });
    connect(m_dash, &QComboBox::activated, this, [this](int i) { m_editor.setSelectionOutlineShape(i, std::nullopt, std::nullopt); });
    connect(m_transparency, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (!m_updating)
            m_editor.setSelectionEffect(Effect::Transparency, [v](Ramp& r) { r = Ramp::uniform(v); }, tr("Transparenz"));
    });
    connect(m_blendMode, &QComboBox::activated, this, [this](int i) {
        if (!m_updating)
            m_editor.setSelectionBlendMode(BlendMode(m_blendMode->itemData(i).toInt()));
    });
    connect(m_blur, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (!m_updating)
            m_editor.setSelectionBlur(v);
    });
    connect(m_locked, &QCheckBox::toggled, this, [this](bool on) {
        if (!m_updating)
            m_editor.setSelectionLocked(on);
    });
    connect(&m_editor, &Editor::selectionChanged, this, &ObjectPropertiesDocker::refresh);
    connect(&m_editor, &Editor::documentChanged, this, &ObjectPropertiesDocker::refresh);
    refresh();
}

void ObjectPropertiesDocker::refresh()
{
    m_updating = true;
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    const bool any = !objects.isEmpty();
    for (QWidget* w : std::initializer_list<QWidget*>{m_name, m_fill, m_stroke, m_width, m_dash, m_transparency, m_blendMode, m_blur, m_locked,
                                                      m_link, m_altText})
        w->setEnabled(any);
    m_link->setStyleSheet(QString());
    if (!any) {
        m_kind->setText(tr("Keine Auswahl"));
        m_updating = false;
        return;
    }
    const DrawObject* o = objects.first();
    m_kind->setText(objects.size() == 1 ? tr("Objekt: %1").arg(o->typeName()) : tr("%1 Objekte").arg(objects.size()));
    m_name->setText(objects.size() == 1 ? o->name() : QString());
    m_name->setEnabled(objects.size() == 1);
    const std::optional<Color> fill = o->style().fill.isNone() ? std::nullopt : o->style().fill.representativeColor();
    m_fill->setIcon(swatch(fill));
    m_fill->setText(o->style().fill.isMesh()       ? tr("Maschenfüllung")
                    : o->style().fill.isGradient() ? tr("Farbverlauf")
                    : fill                          ? fill->toHex()
                                                    : tr("Keine"));
    m_stroke->setIcon(swatch(o->style().stroke));
    m_stroke->setText(o->style().stroke ? o->style().stroke->toHex() : tr("Keine"));
    m_width->setValue(o->style().strokeWidth);
    m_dash->setCurrentIndex(std::clamp(o->style().dash, 0, m_dash->count() - 1));
    m_transparency->setValue(o->transparency().maximum());
    setBlendModeComboValue(m_blendMode, o->blendMode());
    m_blur->setValue(o->blur());
    m_locked->setChecked(o->locked());
    // Bei mehreren Objekten nur, was alle gemeinsam haben
    auto common = [&objects](const std::function<QString(const DrawObject&)>& get) {
        const QString first = get(*objects.first());
        for (const DrawObject* d : objects)
            if (get(*d) != first)
                return QString();
        return first;
    };
    const QString link = common([](const DrawObject& d) { return d.hyperlink(); });
    const hyperlink::Kind kind = hyperlink::kind(link);
    m_link->setText(kind == hyperlink::Kind::Mail || kind == hyperlink::Kind::Phone ? hyperlink::displayText(link) : link);
    m_link->setCursorPosition(0); // Anfang der Adresse zeigen
    m_link->setToolTip(link.isEmpty() ? tr("Webadresse, Mailadresse oder Telefonnummer; im PDF anklickbar") : link);
    m_altText->setText(common([](const DrawObject& d) { return d.altText(); }));
    m_altText->setCursorPosition(0);
    m_updating = false;
}

SymbolDocker::SymbolDocker(Editor& editor, QWidget* parent) : QWidget(parent), m_editor(editor)
{
    auto* layout = new QVBoxLayout(this);
    m_list = new QListWidget(this);
    layout->addWidget(m_list, 1);
    auto* row = new QHBoxLayout;
    auto* insert = new QPushButton(tr("Einfügen"), this);
    auto* rename = new QPushButton(tr("Umbenennen …"), this);
    auto* remove = new QPushButton(tr("Löschen"), this);
    row->addWidget(insert);
    row->addWidget(rename);
    row->addWidget(remove);
    layout->addLayout(row);
    auto current = [this]() -> NodeId { return m_list->currentItem() ? m_list->currentItem()->data(Qt::UserRole).toULongLong() : 0; };
    connect(insert, &QPushButton::clicked, this, [this, current] {
        if (const NodeId id = current())
            m_editor.placeSymbol(id, QRectF(QPointF(0, 0), m_editor.currentPage().size()).center());
    });
    connect(m_list, &QListWidget::itemDoubleClicked, insert, &QPushButton::click);
    connect(rename, &QPushButton::clicked, this, [this, current] {
        const NodeId id = current();
        if (!id)
            return;
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Symbol umbenennen"), tr("Name:"), QLineEdit::Normal,
                                                   m_list->currentItem()->text().section(QLatin1String("  ("), 0, 0), &ok);
        if (ok && !name.trimmed().isEmpty())
            m_editor.renameSymbol(id, name.trimmed());
    });
    connect(remove, &QPushButton::clicked, this, [this, current] {
        const NodeId id = current();
        if (id && !m_editor.deleteSymbol(id))
            m_list->currentItem()->setToolTip(tr("Wird noch verwendet: erst die Instanzen löschen oder in Objekte zurückwandeln"));
    });
    connect(&m_editor, &Editor::documentChanged, this, &SymbolDocker::refresh);
    connect(&m_editor, &Editor::documentReplaced, this, &SymbolDocker::refresh);
    refresh();
}

void SymbolDocker::refresh()
{
    const NodeId keep = m_list->currentItem() ? m_list->currentItem()->data(Qt::UserRole).toULongLong() : 0;
    m_list->clear();
    for (NodeId id : m_editor.symbols()) {
        const Node* n = m_editor.document().find(id);
        auto* item = new QListWidgetItem(tr("%1  (%2×)").arg(n->name().isEmpty() ? tr("Symbol") : n->name()).arg(m_editor.symbolUses(id)), m_list);
        item->setData(Qt::UserRole, QVariant::fromValue<qulonglong>(id));
        if (id == keep)
            m_list->setCurrentItem(item);
    }
}

} // namespace vek
