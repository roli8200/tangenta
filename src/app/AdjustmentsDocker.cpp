#include "AdjustmentsDocker.h"
#include "Theme.h"

#include "DrawObject.h"
#include "Editor.h"
#include "Icons.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSettings>
#include <QSignalBlocker>
#include <QSlider>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>

namespace vek {

namespace {

const char* const kPresetKey = "adjustments/presets";

struct SectionInfo {
    const char* id;
    const char* title;
    const char* icon;
};

const QList<SectionInfo>& sectionInfos()
{
    static const QList<SectionInfo> infos{
        {"panel.whitebalance", QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Weissabgleich"), "fx-adjust-lab"},
        {"panel.light", QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Licht"), "fx-adjust-bci"},
        {"adjust.hsl", QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Farbe"), "fx-adjust-hsl"},
        {"adjust.colorbalance", QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Farbbalance"), "fx-adjust-colorbalance"},
    };
    return infos;
}

// Farbverlauf hinter einem Regler, damit man sieht, wohin er schiebt
QString grooveFor(const QString& id, int slider)
{
    auto groove = [](const QString& stops) {
        return QStringLiteral("QSlider::groove:horizontal { height: 4px; border-radius: 2px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, %1); }"
                              "QSlider::handle:horizontal { width: 12px; height: 12px; margin: -5px 0; border-radius: 6px; background: white;"
                              " border: 1px solid #8a8a8a; }")
            .arg(stops);
    };
    if (id == QLatin1String("panel.whitebalance"))
        return slider == 0 ? groove(QStringLiteral("stop:0 #4f8fe6, stop:0.5 #e8e8e8, stop:1 #f0a040"))
                           : groove(QStringLiteral("stop:0 #58c058, stop:0.5 #e8e8e8, stop:1 #d060d0"));
    if (id == QLatin1String("adjust.hsl")) {
        if (slider == 0)
            return groove(QStringLiteral("stop:0 #00ffff, stop:0.17 #0000ff, stop:0.33 #ff00ff, stop:0.5 #ff0000, stop:0.67 #ffff00, "
                                         "stop:0.83 #00ff00, stop:1 #00ffff"));
        if (slider == 1)
            return groove(QStringLiteral("stop:0 #9a9a9a, stop:1 #e03030"));
        return groove(QStringLiteral("stop:0 #202020, stop:1 #ffffff"));
    }
    if (id == QLatin1String("adjust.colorbalance")) {
        static const QStringList pairs{QStringLiteral("stop:0 #30c8d0, stop:0.5 #e8e8e8, stop:1 #e04040"),
                                       QStringLiteral("stop:0 #d050c8, stop:0.5 #e8e8e8, stop:1 #40b040"),
                                       QStringLiteral("stop:0 #e0d030, stop:0.5 #e8e8e8, stop:1 #4060e0")};
        return groove(pairs.value(slider));
    }
    if (id == QLatin1String("panel.light"))
        return slider == 0 || slider == 2 || slider == 4 ? groove(QStringLiteral("stop:0 #303030, stop:1 #f4f4f4"))
                                                        : groove(QStringLiteral("stop:0 #8a8a8a, stop:1 #d8d8d8"));
    return {};
}

// Eingebaute Vorgaben: Abschnitt -> Reglerwerte
using Preset = QList<std::pair<QString, QList<int>>>;
const QList<std::pair<const char*, Preset>>& builtinPresets()
{
    static const QList<std::pair<const char*, Preset>> presets{
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Wärmer"), {{QStringLiteral("panel.whitebalance"), {35, 5}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Kühler"), {{QStringLiteral("panel.whitebalance"), {-35, 0}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Aufhellen"), {{QStringLiteral("panel.light"), {25, 5, 0, 30, 10}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Mehr Kontrast"), {{QStringLiteral("panel.light"), {0, 35, 15, -15, 0}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Schatten aufhellen"), {{QStringLiteral("panel.light"), {0, 0, -10, 55, 10}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Lebhafte Farben"),
         {{QStringLiteral("adjust.hsl"), {0, 35, 0}}, {QStringLiteral("panel.light"), {0, 15, 0, 0, 0}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Verblasst"),
         {{QStringLiteral("adjust.hsl"), {0, -45, 8}}, {QStringLiteral("panel.light"), {5, -25, -20, 25, 0}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Schwarzweiss"), {{QStringLiteral("adjust.hsl"), {0, -100, 0}}, {QStringLiteral("panel.light"), {0, 20, 0, 0, 0}}}},
        {QT_TRANSLATE_NOOP("vek::AdjustmentsDocker", "Abendstimmung"),
         {{QStringLiteral("panel.whitebalance"), {55, 15}}, {QStringLiteral("panel.light"), {-10, 15, -20, 0, -5}}}},
    };
    return presets;
}

QJsonObject userPresets()
{
    return QJsonDocument::fromJson(QSettings().value(QLatin1String(kPresetKey)).toByteArray()).object();
}

} // namespace

QStringList AdjustmentsDocker::sectionIds()
{
    QStringList ids;
    for (const SectionInfo& s : sectionInfos())
        ids << QString::fromLatin1(s.id);
    return ids;
}

AdjustmentsDocker::AdjustmentsDocker(Editor& editor, std::function<void()> applyEffects, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_applyEffects(std::move(applyEffects))
{
    setObjectName(QStringLiteral("adjustmentsDocker"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(6);

    // Vorgaben
    auto* top = new QHBoxLayout;
    m_presets = new QComboBox(this);
    m_presets->setToolTip(tr("Vorgabe anwenden: setzt die betroffenen Abschnitte"));
    top->addWidget(m_presets, 1);
    auto* add = new QToolButton(this);
    add->setIcon(icon(QStringLiteral("node-add")));
    add->setToolTip(tr("Aktuelle Einstellungen als eigene Vorgabe speichern"));
    add->setAutoRaise(true);
    top->addWidget(add);
    layout->addLayout(top);
    fillPresets();
    connect(m_presets, &QComboBox::activated, this, [this](int index) {
        if (index > 0)
            applyPreset(m_presets->itemData(index).toString());
        QSignalBlocker block(m_presets);
        m_presets->setCurrentIndex(0);
    });
    connect(add, &QToolButton::clicked, this, &AdjustmentsDocker::savePreset);

    m_info = new QLabel(tr("Ein Objekt auswählen (Bild oder Vektor). Die Anpassungen bleiben veränderbar."), this);
    m_info->setWordWrap(true);
    theme::bind(m_info, [this] { m_info->setStyleSheet(theme::hintStyle()); });
    layout->addWidget(m_info);

    m_sectionsArea = new QWidget(this);
    auto* sections = new QVBoxLayout(m_sectionsArea);
    sections->setContentsMargins(0, 0, 0, 0);
    sections->setSpacing(4);
    for (const SectionInfo& info : sectionInfos()) {
        const fx::Definition* def = fx::find(QString::fromLatin1(info.id));
        if (!def)
            continue;
        Section sec;
        sec.id = def->id;
        // Kopf: Pfeil, Symbol und Titel, Zurücksetzen, Ein/Aus
        auto* head = new QWidget(m_sectionsArea);
        head->setObjectName(QStringLiteral("adjustHead"));
        head->setStyleSheet(QStringLiteral("#adjustHead { border-top: 1px solid palette(mid); }"));
        auto* hl = new QHBoxLayout(head);
        hl->setContentsMargins(0, 6, 0, 2);
        hl->setSpacing(4);
        sec.expand = new QToolButton(head);
        sec.expand->setAutoRaise(true);
        sec.expand->setCheckable(true);
        sec.expand->setChecked(true);
        sec.expand->setArrowType(Qt::DownArrow);
        // schlichte Überschrift: keine blaue Füllung im Windows-11-Stil (ROKA 03.12.)
        sec.expand->setStyleSheet(QStringLiteral("QToolButton { border: none; background: transparent; padding: 2px; }"
                                                 "QToolButton:hover { color: palette(highlight); }"));
        sec.expand->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        sec.expand->setText(QStringLiteral(" ") + QCoreApplication::translate("vek::AdjustmentsDocker", info.title));
        QFont bold = sec.expand->font();
        bold.setBold(true);
        sec.expand->setFont(bold);
        hl->addWidget(sec.expand);
        hl->addStretch(1);
        sec.reset = new QToolButton(head);
        sec.reset->setIcon(icon(QStringLiteral("edit-undo")));
        sec.reset->setAutoRaise(true);
        sec.reset->setToolTip(tr("Abschnitt zurücksetzen"));
        hl->addWidget(sec.reset);
        sec.enabled = new QCheckBox(head);
        sec.enabled->setToolTip(tr("Abschnitt ein- oder ausschalten (zum Vergleichen)"));
        hl->addWidget(sec.enabled);
        sections->addWidget(head);

        sec.body = new QWidget(m_sectionsArea);
        auto* bl = new QVBoxLayout(sec.body);
        bl->setContentsMargins(4, 0, 0, 6);
        bl->setSpacing(2);
        for (int k = 0; k < def->sliders.size(); ++k) {
            const fx::Slider& sl = def->sliders[k];
            QString label = fx::translate(sl.label);
            if (label.endsWith(QLatin1Char(':')))
                label.chop(1);
            bl->addWidget(new QLabel(label, sec.body));
            auto* row = new QHBoxLayout;
            row->setSpacing(8);
            auto* slider = new QSlider(Qt::Horizontal, sec.body);
            slider->setRange(sl.minimum, sl.maximum);
            slider->setValue(sl.value);
            slider->setTracking(false); // erst beim Loslassen ein Rückgängig-Schritt; die Zahl folgt laufend
            slider->setAccessibleName(label);
            if (const QString g = grooveFor(sec.id, k); !g.isEmpty())
                slider->setStyleSheet(g);
            auto* spin = new QSpinBox(sec.body);
            spin->setRange(sl.minimum, sl.maximum);
            spin->setValue(sl.value);
            spin->setMinimumWidth(64);
            spin->setAccessibleName(label);
            row->addWidget(slider, 1);
            row->addWidget(spin);
            bl->addLayout(row);
            sec.sliders << slider;
            sec.spins << spin;
            sec.defaults << sl.value;
            connect(slider, &QSlider::sliderMoved, spin, [spin](int v) {
                QSignalBlocker block(spin);
                spin->setValue(v);
            });
            connect(slider, &QSlider::valueChanged, this, [this, spin](int v) {
                if (m_loading)
                    return;
                {
                    QSignalBlocker block(spin);
                    spin->setValue(v);
                }
                commit(tr("Anpassungen"));
            });
            connect(spin, &QSpinBox::valueChanged, this, [this, slider](int v) {
                if (m_loading)
                    return;
                {
                    QSignalBlocker block(slider);
                    slider->setValue(v);
                }
                commit(tr("Anpassungen"));
            });
        }
        sections->addWidget(sec.body);
        const QString id = sec.id;
        connect(sec.expand, &QToolButton::toggled, this, [this, id](bool open) {
            if (Section* s = section(id)) {
                s->body->setVisible(open);
                s->expand->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
            }
        });
        connect(sec.reset, &QToolButton::clicked, this, [this, id] { resetSection(id); });
        connect(sec.enabled, &QCheckBox::toggled, this, [this] {
            if (!m_loading)
                commit(tr("Anpassungen ein/aus"));
        });
        m_sections << sec;
    }
    layout->addWidget(m_sectionsArea);
    layout->addStretch(1);

    auto* bottom = new QHBoxLayout;
    m_resetAll = new QPushButton(icon(QStringLiteral("edit-undo")), tr("Alle zurücksetzen"), this);
    m_apply = new QPushButton(icon(QStringLiteral("docker-effects")), tr("Anwenden"), this);
    m_apply->setToolTip(tr("Objekt samt Effekten in ein Bild umwandeln (nicht mehr veränderbar)"));
    bottom->addWidget(m_resetAll);
    bottom->addStretch(1);
    bottom->addWidget(m_apply);
    layout->addLayout(bottom);
    connect(m_resetAll, &QPushButton::clicked, this, &AdjustmentsDocker::resetAll);
    connect(m_apply, &QPushButton::clicked, this, [this] {
        if (m_applyEffects)
            m_applyEffects();
    });

    connect(&m_editor, &Editor::selectionChanged, this, &AdjustmentsDocker::reload);
    connect(&m_editor, &Editor::documentChanged, this, &AdjustmentsDocker::reload);
    connect(&m_editor, &Editor::documentReplaced, this, &AdjustmentsDocker::reload);
    reload();
}

AdjustmentsDocker::Section* AdjustmentsDocker::section(const QString& id)
{
    for (Section& s : m_sections)
        if (s.id == id)
            return &s;
    return nullptr;
}

const AdjustmentsDocker::Section* AdjustmentsDocker::section(const QString& id) const
{
    for (const Section& s : m_sections)
        if (s.id == id)
            return &s;
    return nullptr;
}

const DrawObject* AdjustmentsDocker::target() const
{
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    return objects.isEmpty() ? nullptr : objects.first();
}

void AdjustmentsDocker::reload()
{
    const DrawObject* o = target();
    m_loading = true;
    const QList<BitmapEffect> effects = o ? o->bitmapEffects() : QList<BitmapEffect>();
    for (Section& s : m_sections) {
        const BitmapEffect* e = nullptr;
        for (const BitmapEffect& b : effects)
            if (b.id == s.id)
                e = &b;
        for (int k = 0; k < s.sliders.size(); ++k) {
            const int v = e && k < e->values.size() ? e->values[k] : s.defaults[k];
            s.sliders[k]->setValue(v);
            s.spins[k]->setValue(v);
        }
        s.enabled->setChecked(e ? e->enabled : true);
        s.reset->setEnabled(e != nullptr);
    }
    m_sectionsArea->setEnabled(o != nullptr);
    m_resetAll->setEnabled(o != nullptr);
    m_apply->setEnabled(o && !o->bitmapEffects().isEmpty());
    m_info->setVisible(o == nullptr);
    const int count = int(m_editor.selectedObjects().size());
    setToolTip(count > 1 ? tr("Die Regler wirken auf alle %1 ausgewählten Objekte; angezeigt sind die Werte des ersten.").arg(count)
                         : QString());
    m_loading = false;
}

QList<BitmapEffect> AdjustmentsDocker::stackWithSections(const DrawObject* o) const
{
    QList<BitmapEffect> effects = o ? o->bitmapEffects() : QList<BitmapEffect>();
    for (const Section& s : m_sections) {
        QList<int> values;
        for (const QSpinBox* spin : s.spins)
            values << spin->value();
        const bool neutral = values == s.defaults;
        const auto it = std::find_if(effects.begin(), effects.end(), [&](const BitmapEffect& b) { return b.id == s.id; });
        if (neutral) {
            // Ohne Wirkung: Abschnitt aus dem Stapel nehmen, damit nichts unnötig gerechnet wird
            if (it != effects.end())
                effects.erase(it);
            continue;
        }
        if (it != effects.end()) {
            it->values = values;
            it->enabled = s.enabled->isChecked();
        } else {
            BitmapEffect e;
            e.id = s.id;
            e.values = values;
            e.enabled = s.enabled->isChecked();
            // Anpassungen vor den übrigen Effekten (Korrektur zuerst, dann künstlerische Effekte), in fester Reihenfolge
            int at = 0;
            const QStringList order = sectionIds();
            while (at < effects.size() && order.contains(effects[at].id) && order.indexOf(effects[at].id) < order.indexOf(s.id))
                ++at;
            effects.insert(at, e);
        }
    }
    return effects;
}

void AdjustmentsDocker::commit(const QString& label)
{
    // Alle ausgewählten Objekte bekommen die Werte der Regler (Video 71: sonst nur das erste, ohne Hinweis)
    QList<std::pair<NodeId, QList<BitmapEffect>>> changes;
    for (const DrawObject* o : m_editor.selectedObjects())
        changes.append({o->id(), stackWithSections(o)});
    if (!changes.isEmpty())
        m_editor.setBitmapEffects(changes, label);
}

void AdjustmentsDocker::setValue(const QString& id, int slider, int value)
{
    if (Section* s = section(id); s && slider >= 0 && slider < s->spins.size())
        s->spins[slider]->setValue(value);
}

int AdjustmentsDocker::value(const QString& id, int slider) const
{
    const Section* s = section(id);
    return s && slider >= 0 && slider < s->spins.size() ? s->spins[slider]->value() : 0;
}

void AdjustmentsDocker::setSectionEnabled(const QString& id, bool on)
{
    if (Section* s = section(id))
        s->enabled->setChecked(on);
}

void AdjustmentsDocker::resetSection(const QString& id)
{
    Section* s = section(id);
    if (!s)
        return;
    m_loading = true;
    for (int k = 0; k < s->spins.size(); ++k) {
        s->spins[k]->setValue(s->defaults[k]);
        s->sliders[k]->setValue(s->defaults[k]);
    }
    s->enabled->setChecked(true);
    m_loading = false;
    commit(tr("Anpassung zurücksetzen"));
}

void AdjustmentsDocker::resetAll()
{
    m_loading = true;
    for (Section& s : m_sections) {
        for (int k = 0; k < s.spins.size(); ++k) {
            s.spins[k]->setValue(s.defaults[k]);
            s.sliders[k]->setValue(s.defaults[k]);
        }
        s.enabled->setChecked(true);
    }
    m_loading = false;
    commit(tr("Alle Anpassungen zurücksetzen"));
}

bool AdjustmentsDocker::applyPreset(const QString& name)
{
    QList<std::pair<QString, QList<int>>> values;
    for (const auto& [text, preset] : builtinPresets())
        if (QLatin1String(text) == name || tr(text) == name)
            values = preset;
    if (values.isEmpty()) {
        const QJsonObject own = userPresets().value(name).toObject();
        for (auto it = own.begin(); it != own.end(); ++it) {
            QList<int> v;
            for (const QJsonValue& x : it.value().toArray())
                v << x.toInt();
            values.append({it.key(), v});
        }
    }
    if (values.isEmpty() || !target())
        return false;
    m_loading = true;
    for (const auto& [id, v] : values)
        if (Section* s = section(id)) {
            for (int k = 0; k < s->spins.size(); ++k) {
                const int x = v.value(k, s->defaults[k]);
                s->spins[k]->setValue(x);
                s->sliders[k]->setValue(x);
            }
            s->enabled->setChecked(true);
        }
    m_loading = false;
    commit(tr("Vorgabe «%1»").arg(name));
    return true;
}

void AdjustmentsDocker::fillPresets()
{
    m_presets->clear();
    m_presets->addItem(icon(QStringLiteral("media-preset")), tr("Vorgaben"), QString());
    for (const auto& [text, preset] : builtinPresets()) {
        Q_UNUSED(preset);
        m_presets->addItem(tr(text), QString::fromLatin1(text));
    }
    const QJsonObject own = userPresets();
    if (!own.isEmpty())
        m_presets->insertSeparator(m_presets->count());
    for (auto it = own.begin(); it != own.end(); ++it)
        m_presets->addItem(it.key(), it.key());
}

void AdjustmentsDocker::savePreset()
{
    QInputDialog ask(this);
    ask.setWindowTitle(tr("Vorgabe speichern"));
    ask.setLabelText(tr("Name der Vorgabe:"));
    ask.setMinimumWidth(360); // sonst kürzt Windows den Titel («Vorg…ENTA», Video 71)
    if (ask.exec() != QDialog::Accepted)
        return;
    const QString name = ask.textValue().trimmed();
    if (name.isEmpty())
        return;
    QJsonObject preset;
    for (const Section& s : m_sections) {
        QJsonArray values;
        bool neutral = true;
        for (int k = 0; k < s.spins.size(); ++k) {
            values.append(s.spins[k]->value());
            neutral = neutral && s.spins[k]->value() == s.defaults[k];
        }
        if (!neutral)
            preset.insert(s.id, values);
    }
    QJsonObject all = userPresets();
    all.insert(name, preset);
    QSettings().setValue(QLatin1String(kPresetKey), QJsonDocument(all).toJson(QJsonDocument::Compact));
    fillPresets();
}

} // namespace vek
