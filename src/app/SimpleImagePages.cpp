#include "SimpleImagePages.h"

#include "BitmapFilters.h"
#include "ImageDialogs.h"
#include "Language.h"
#include "Matting.h"
#include "Theme.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QLocale>
#include <QPainter>
#include <QPointer>
#include <QPushButton>
#include <QSettings>
#include <QSlider>
#include <QTabBar>
#include <QThreadPool>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek {

namespace {

QString trTools(const char* text)
{
    return QCoreApplication::translate("vek::SimpleImageTools", text);
}

// Kacheln: Bild oben, Name darunter, grosszügige Klickfläche
QListWidget* makeTiles(QWidget* parent, const QSize& iconSize, const QSize& grid)
{
    auto* tiles = new QListWidget(parent);
    tiles->setViewMode(QListView::IconMode);
    tiles->setMovement(QListView::Static);
    tiles->setResizeMode(QListView::Adjust);
    tiles->setWrapping(true);
    tiles->setUniformItemSizes(true);
    tiles->setIconSize(iconSize);
    tiles->setGridSize(grid);
    tiles->setSpacing(6);
    tiles->setSelectionMode(QAbstractItemView::SingleSelection);
    tiles->setWordWrap(true);
    return tiles;
}

// Bild mittig in eine Kachel der Grösse size (Seitenverhältnis bleibt), Rest durchsichtig
QPixmap tilePixmap(const QImage& image, const QSize& size)
{
    QImage out(size, QImage::Format_ARGB32_Premultiplied);
    out.fill(Qt::transparent);
    if (!image.isNull()) {
        const QImage scaled = image.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QPainter p(&out);
        p.drawImage(QPoint((size.width() - scaled.width()) / 2, (size.height() - scaled.height()) / 2), scaled);
    }
    return QPixmap::fromImage(out);
}

QLabel* hintLabel(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setWordWrap(true);
    theme::bind(label, [label] { label->setStyleSheet(theme::hintStyle()); }); // Schemawechsel: Farbe nachführen
    return label;
}

} // namespace

// --- Effekte --------------------------------------------------------------------------------------------------------

SimpleEffectsPage::SimpleEffectsPage(const QImage& image, simpleimage::Group group, QWidget* parent)
    : QWidget(parent), m_original(image.size()), m_group(group), m_alive(std::make_shared<std::atomic_bool>(true))
{
    setObjectName(QStringLiteral("simpleEffectsPage"));
    m_thumbSource = simpleimage::scaledCopy(image, 128);
    m_previewSource = simpleimage::scaledCopy(image, 520);
    m_preview = m_previewSource;

    auto* main = new QHBoxLayout(this);
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(16);
    auto* left = new QVBoxLayout;
    main->addLayout(left, 5);
    m_tabs = new QTabBar(this);
    m_tabs->setObjectName(QStringLiteral("simpleEffectGroups"));
    m_tabs->setExpanding(false);
    m_tabs->setDrawBase(false);
    for (simpleimage::Group g : simpleimage::groups()) {
        m_tabs->addTab(simpleimage::groupName(g));
        m_tabs->setTabData(m_tabs->count() - 1, int(g));
    }
    left->addWidget(m_tabs);
    m_tiles = makeTiles(this, QSize(112, 84), QSize(128, 122));
    m_tiles->setObjectName(QStringLiteral("simpleEffectTiles"));
    m_tiles->setMinimumWidth(4 * 128 + 24);
    left->addWidget(m_tiles, 1);
    m_hint = hintLabel(QString(), this);
    m_hint->setObjectName(QStringLiteral("simpleEffectHint"));
    left->addWidget(m_hint);

    auto* right = new QVBoxLayout;
    main->addLayout(right, 4);
    m_name = new QLabel(tr("Wählen Sie links einen Effekt."), this);
    m_name->setObjectName(QStringLiteral("simpleEffectName"));
    QFont bold = m_name->font();
    bold.setPointSizeF(bold.pointSizeF() + 2);
    bold.setWeight(QFont::DemiBold);
    m_name->setFont(bold);
    right->addWidget(m_name);
    m_view = new PreviewView(this);
    m_view->setObjectName(QStringLiteral("simpleEffectPreview"));
    m_view->setMinimumSize(340, 260);
    right->addWidget(m_view, 1);
    m_compare = new QCheckBox(tr("Vorher und nachher vergleichen"), this);
    m_compare->setObjectName(QStringLiteral("simpleEffectCompare"));
    right->addWidget(m_compare);
    auto* strengthRow = new QHBoxLayout;
    auto* strengthLabel = new QLabel(tr("Stärke:"), this);
    m_strength = new QSlider(Qt::Horizontal, this);
    m_strength->setObjectName(QStringLiteral("simpleEffectStrength"));
    m_strength->setRange(0, 100);
    m_strength->setPageStep(10);
    m_strength->setMinimumHeight(28);
    strengthLabel->setBuddy(m_strength);
    m_strengthValue = new QLabel(this);
    m_strengthValue->setMinimumWidth(44);
    m_strengthValue->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    strengthRow->addWidget(strengthLabel);
    strengthRow->addWidget(m_strength, 1);
    strengthRow->addWidget(m_strengthValue);
    right->addLayout(strengthRow);

    m_previewTimer = new QTimer(this);
    m_previewTimer->setSingleShot(true);
    m_previewTimer->setInterval(60);
    connect(m_previewTimer, &QTimer::timeout, this, &SimpleEffectsPage::computePreview);
    connect(m_tabs, &QTabBar::currentChanged, this, [this](int index) {
        m_group = simpleimage::Group(m_tabs->tabData(index).toInt());
        QSettings().setValue(QStringLiteral("simpleImage/effectGroup"), int(m_group));
        fillTiles();
    });
    connect(m_tiles, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* item) {
        if (item)
            selectPreset(item->data(Qt::UserRole).toString());
    });
    connect(m_strength, &QSlider::valueChanged, this, [this](int v) {
        m_strengthValue->setText(QStringLiteral("%1 %").arg(v));
        if (!m_current.isEmpty())
            m_strengths[m_current] = v;
        schedulePreview();
    });
    connect(m_compare, &QCheckBox::toggled, this, &SimpleEffectsPage::showPreview);
    m_strength->setEnabled(false);
    m_strengthValue->setText(QStringLiteral("–"));
    {
        const QSignalBlocker block(m_tabs);
        m_tabs->setCurrentIndex(int(simpleimage::groups().indexOf(group)));
    }
    fillTiles();
    showPreview();
    startThumbnails();
}

SimpleEffectsPage::~SimpleEffectsPage()
{
    m_alive->store(false);
}

void SimpleEffectsPage::setGroup(simpleimage::Group group)
{
    m_tabs->setCurrentIndex(int(simpleimage::groups().indexOf(group)));
}

const simpleimage::Preset* SimpleEffectsPage::currentPreset() const
{
    return simpleimage::findPreset(m_current);
}

int SimpleEffectsPage::strength() const
{
    return m_strength->value();
}

void SimpleEffectsPage::setStrength(int strength)
{
    m_strength->setValue(strength);
}

void SimpleEffectsPage::fillTiles()
{
    const QSignalBlocker block(m_tiles);
    m_tiles->clear();
    for (const simpleimage::Preset* p : simpleimage::presets(m_group)) {
        auto* item = new QListWidgetItem(simpleimage::presetName(*p), m_tiles);
        item->setData(Qt::UserRole, p->key);
        item->setToolTip(simpleimage::presetName(*p));
        // bis das Vorschaubild da ist: das Original
        const QImage thumb = m_thumbs.value(p->key);
        item->setIcon(tilePixmap(thumb.isNull() ? m_thumbSource : thumb, m_tiles->iconSize()));
        if (p->key == m_current)
            m_tiles->setCurrentItem(item);
    }
    // Zeichenmodelle: ohne sie rechnen Bleistift und Kohle selbst; der volle Dialog bietet sie zum Laden an
    const bool offerModels = m_group == simpleimage::Group::Art && matting::runtimeAvailable(nullptr) && !matting::drawingModelsReady();
    m_hint->setText(offerModels ? tr("Mit den Zeichenmodellen zeichnen Bleistift und Kohle noch mehr wie von Hand. «Mehr …» bietet "
                                     "sie zum einmaligen Herunterladen an.")
                                : QString());
    m_hint->setVisible(offerModels);
}

void SimpleEffectsPage::startThumbnails()
{
    // Erst die sichtbare Gruppe, dann die übrigen; jede Vorgabe in ihrem eigenen Auftrag
    QList<const simpleimage::Preset*> order = simpleimage::presets(m_group);
    for (simpleimage::Group g : simpleimage::groups())
        if (g != m_group)
            order << simpleimage::presets(g);
    m_pendingThumbs = int(order.size());
    QPointer<SimpleEffectsPage> self(this);
    const QImage source = m_thumbSource;
    const QSize original = m_original;
    auto alive = m_alive;
    for (const simpleimage::Preset* p : std::as_const(order)) {
        QThreadPool::globalInstance()->start([self, source, original, alive, p] {
            QImage thumb;
            if (alive->load())
                thumb = simpleimage::apply(source, *p, p->strength, original);
            QMetaObject::invokeMethod(qApp, [self, key = p->key, thumb] {
                if (!self)
                    return;
                self->m_thumbs.insert(key, thumb);
                --self->m_pendingThumbs;
                for (int i = 0; i < self->m_tiles->count(); ++i)
                    if (QListWidgetItem* item = self->m_tiles->item(i); item->data(Qt::UserRole).toString() == key)
                        item->setIcon(tilePixmap(thumb, self->m_tiles->iconSize()));
            });
        });
    }
}

void SimpleEffectsPage::selectPreset(const QString& key)
{
    const simpleimage::Preset* p = simpleimage::findPreset(key);
    if (!p)
        return;
    if (p->group != m_group)
        setGroup(p->group);
    m_current = key;
    {
        const QSignalBlocker block(m_tiles);
        for (int i = 0; i < m_tiles->count(); ++i)
            if (m_tiles->item(i)->data(Qt::UserRole).toString() == key)
                m_tiles->setCurrentRow(i);
    }
    m_name->setText(simpleimage::presetName(*p));
    m_strength->setEnabled(true);
    {
        const QSignalBlocker block(m_strength);
        m_strength->setValue(m_strengths.value(key, p->strength));
    }
    m_strengthValue->setText(QStringLiteral("%1 %").arg(m_strength->value()));
    m_strength->setToolTip(p->mix ? tr("Wie stark der Effekt über dem Foto liegt") : tr("Wie stark der Effekt wirkt"));
    computePreview();
    emit presetChanged();
}

void SimpleEffectsPage::schedulePreview()
{
    m_previewPending = true;
    m_previewTimer->start();
}

void SimpleEffectsPage::computePreview()
{
    const simpleimage::Preset* p = currentPreset();
    const int generation = ++m_generation;
    if (!p) {
        m_previewPending = false;
        m_preview = m_previewSource;
        showPreview();
        return;
    }
    const int strength = m_strength->value();
    // Mischen: der Effekt ist schon gerechnet, nur neu mischen
    if (p->mix && m_mixKey == p->key && !m_mixEffect.isNull()) {
        m_preview = simpleimage::mixed(m_previewSource, m_mixEffect, strength / 100.0);
        m_previewPending = false;
        showPreview();
        return;
    }
    m_previewPending = true;
    QPointer<SimpleEffectsPage> self(this);
    const QImage source = m_previewSource;
    const QSize original = m_original;
    QThreadPool::globalInstance()->start([self, source, original, p, strength, generation] {
        const QImage effect = simpleimage::apply(source, *p, p->mix ? 100 : strength, original);
        QMetaObject::invokeMethod(qApp, [self, effect, p, generation] {
            if (!self || self->m_generation != generation)
                return;
            if (p->mix) {
                self->m_mixKey = p->key;
                self->m_mixEffect = effect;
                self->m_preview = simpleimage::mixed(self->m_previewSource, effect, self->m_strength->value() / 100.0);
            } else {
                self->m_preview = effect;
            }
            self->m_previewPending = false;
            self->showPreview();
        });
    });
}

void SimpleEffectsPage::showPreview()
{
    m_view->setImages(m_previewSource, m_preview, m_compare->isChecked() && !m_current.isEmpty());
}

// --- Geraderichten --------------------------------------------------------------------------------------------------

SimpleStraightenPage::SimpleStraightenPage(const QImage& image, QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("simpleStraightenPage"));
    m_source = simpleimage::scaledCopy(image, 560);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(hintLabel(tr("Ziehen Sie den Regler, bis Horizont oder Kanten parallel zu den Hilfslinien liegen. Der Rand wird "
                                   "danach so zugeschnitten, dass keine leeren Ecken bleiben."),
                                this));
    m_view = new PreviewView(this);
    m_view->setObjectName(QStringLiteral("simpleStraightenPreview"));
    m_view->setMinimumSize(420, 300);
    layout->addWidget(m_view, 1);
    auto* row = new QHBoxLayout;
    auto* label = new QLabel(tr("Drehen:"), this);
    m_slider = new QSlider(Qt::Horizontal, this);
    m_slider->setObjectName(QStringLiteral("simpleStraightenAngle"));
    m_slider->setRange(-450, 450); // Zehntelgrad wie der volle Dialog
    m_slider->setSingleStep(1);
    m_slider->setPageStep(10);
    m_slider->setMinimumHeight(28);
    label->setBuddy(m_slider);
    m_value = new QLabel(this);
    m_value->setMinimumWidth(56);
    m_value->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    auto* zero = new QPushButton(tr("0°"), this);
    zero->setToolTip(tr("Zurück auf 0°"));
    zero->setAutoDefault(false);
    row->addWidget(label);
    row->addWidget(m_slider, 1);
    row->addWidget(m_value);
    row->addWidget(zero);
    layout->addLayout(row);
    connect(m_slider, &QSlider::valueChanged, this, &SimpleStraightenPage::updatePreview);
    connect(zero, &QPushButton::clicked, this, [this] { m_slider->setValue(0); });
    updatePreview();
}

int SimpleStraightenPage::angle() const
{
    return m_slider->value();
}

void SimpleStraightenPage::setAngle(int tenths)
{
    m_slider->setValue(tenths);
}

void SimpleStraightenPage::updatePreview()
{
    const int tenths = m_slider->value();
    m_value->setText(uiLocale().toString(tenths / 10.0, 'f', 1) + QStringLiteral("°"));
    QImage out = (tenths == 0 ? m_source : filters::straighten(m_source, tenths / 10.0, true)).convertToFormat(QImage::Format_ARGB32_Premultiplied);
    // Hilfslinien: ein lockeres Gitter, an dem sich Horizont und Kanten messen lassen
    QPainter p(&out);
    QPen pen(QColor(255, 255, 255, 150), 1);
    p.setPen(pen);
    const int stepsX = 6, stepsY = 4;
    for (int i = 1; i < stepsX; ++i)
        p.drawLine(QPointF(out.width() * i / double(stepsX), 0), QPointF(out.width() * i / double(stepsX), out.height()));
    for (int i = 1; i < stepsY; ++i)
        p.drawLine(QPointF(0, out.height() * i / double(stepsY)), QPointF(out.width(), out.height() * i / double(stepsY)));
    p.end();
    m_shown = out;
    m_view->setImages(m_source, m_shown, false);
}

// --- Nachzeichnen ---------------------------------------------------------------------------------------------------

SimpleTracePage::SimpleTracePage(const QImage& image, QWidget* parent) : QWidget(parent), m_alive(std::make_shared<std::atomic_bool>(true))
{
    setObjectName(QStringLiteral("simpleTracePage"));
    m_source = simpleimage::scaledCopy(image, 320);
    auto* main = new QHBoxLayout(this);
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(16);
    auto* left = new QVBoxLayout;
    main->addLayout(left, 2);
    left->addWidget(hintLabel(tr("Nachzeichnen macht aus dem Bild Vektorflächen, die sich ohne Qualitätsverlust vergrössern und "
                                 "einfärben lassen. Das Bild bleibt darunter liegen."),
                              this));
    m_tiles = makeTiles(this, QSize(150, 112), QSize(176, 150));
    m_tiles->setObjectName(QStringLiteral("simpleTraceTiles"));
    m_tiles->setFlow(QListView::TopToBottom);
    m_tiles->setWrapping(false);
    m_tiles->setMinimumWidth(200);
    left->addWidget(m_tiles, 1);
    auto* right = new QVBoxLayout;
    main->addLayout(right, 3);
    m_view = new PreviewView(this);
    m_view->setObjectName(QStringLiteral("simpleTracePreview"));
    m_view->setMinimumSize(360, 300);
    right->addWidget(m_view, 1);
    m_description = hintLabel(QString(), this);
    right->addWidget(m_description);
    for (const simpleimage::TracePreset& t : simpleimage::tracePresets()) {
        auto* item = new QListWidgetItem(trTools(t.name), m_tiles);
        item->setData(Qt::UserRole, t.key);
        item->setToolTip(trTools(t.description));
        item->setIcon(tilePixmap(m_source, m_tiles->iconSize()));
    }
    connect(m_tiles, &QListWidget::currentItemChanged, this, [this] { showCurrent(); });
    // Vorschaubilder im Hintergrund: SuperTrace auf der verkleinerten Kopie
    m_pending = int(simpleimage::tracePresets().size());
    QPointer<SimpleTracePage> self(this);
    const QImage source = m_source;
    auto alive = m_alive;
    for (const simpleimage::TracePreset& t : simpleimage::tracePresets()) {
        QThreadPool::globalInstance()->start([self, source, alive, key = t.key, preset = t.preset] {
            QImage thumb;
            if (alive->load())
                thumb = simpleimage::renderTrace(trace::run(source, trace::presetSettings(preset)), source.size());
            QMetaObject::invokeMethod(qApp, [self, key, thumb] {
                if (!self)
                    return;
                self->m_thumbs.insert(key, thumb);
                --self->m_pending;
                for (int i = 0; i < self->m_tiles->count(); ++i)
                    if (QListWidgetItem* item = self->m_tiles->item(i); item->data(Qt::UserRole).toString() == key)
                        item->setIcon(tilePixmap(thumb, self->m_tiles->iconSize()));
                self->showCurrent();
            });
        });
    }
    const QString last = QSettings().value(QStringLiteral("simpleImage/tracePreset"), QStringLiteral("logo")).toString();
    selectPreset(last);
    if (!m_tiles->currentItem())
        m_tiles->setCurrentRow(0);
}

SimpleTracePage::~SimpleTracePage()
{
    m_alive->store(false);
}

const simpleimage::TracePreset& SimpleTracePage::currentPreset() const
{
    const int row = std::max(0, m_tiles->currentRow());
    return simpleimage::tracePresets().at(std::min(row, int(simpleimage::tracePresets().size()) - 1));
}

void SimpleTracePage::selectPreset(const QString& key)
{
    for (int i = 0; i < m_tiles->count(); ++i)
        if (m_tiles->item(i)->data(Qt::UserRole).toString() == key)
            m_tiles->setCurrentRow(i);
}

void SimpleTracePage::showCurrent()
{
    const simpleimage::TracePreset& t = currentPreset();
    QSettings().setValue(QStringLiteral("simpleImage/tracePreset"), t.key);
    const QImage thumb = m_thumbs.value(t.key);
    m_view->setImages(m_source, thumb.isNull() ? m_source : thumb, false);
    m_description->setText(QStringLiteral("<b>%1</b>: %2%3")
                               .arg(trTools(t.name).toHtmlEscaped(), trTools(t.description).toHtmlEscaped(),
                                    thumb.isNull() ? QStringLiteral(" – ") + tr("Vorschau wird berechnet …") : QString()));
}

// --- KI-Bildfunktionen ----------------------------------------------------------------------------------------------

SimpleAiPage::SimpleAiPage(const QImage& image, const QStringList& choices, const QString& wishHint, const QString& action,
                           Engine engine, QWidget* parent)
    : QWidget(parent), m_image(simpleimage::scaledCopy(image, 640)), m_engine(std::move(engine)), m_actionText(action)
{
    auto* main = new QHBoxLayout(this);
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(16);
    auto* left = new QVBoxLayout;
    main->addLayout(left, 3);
    m_preview = new QLabel(this);
    m_preview->setObjectName(QStringLiteral("simpleAiPreview"));
    m_preview->setMinimumSize(400, 300);
    m_preview->setAlignment(Qt::AlignCenter);
    m_preview->setFrameShape(QFrame::StyledPanel);
    left->addWidget(m_preview, 1);
    m_summary = hintLabel(QString(), this);
    m_summary->setObjectName(QStringLiteral("simpleAiSummary"));
    left->addWidget(m_summary);

    auto* right = new QVBoxLayout;
    main->addLayout(right, 2);
    auto* group = new QButtonGroup(this);
    group->setExclusive(true);
    for (int i = 0; i < choices.size(); ++i) {
        auto* chip = new QPushButton(choices[i], this);
        chip->setObjectName(QStringLiteral("simpleAiChoice%1").arg(i));
        chip->setCheckable(true);
        chip->setAutoDefault(false);
        chip->setMinimumHeight(32);
        chip->setStyleSheet(QStringLiteral("text-align: left; padding-left: 10px;"));
        group->addButton(chip, i);
        right->addWidget(chip);
        m_chips << chip;
    }
    connect(group, &QButtonGroup::idClicked, this, &SimpleAiPage::setChoice);
    if (!wishHint.isEmpty()) {
        m_wish = new QLineEdit(this);
        m_wish->setObjectName(QStringLiteral("simpleAiWish"));
        m_wish->setPlaceholderText(wishHint);
        m_wish->setClearButtonEnabled(true);
        m_wish->setMinimumHeight(30);
        right->addSpacing(4);
        right->addWidget(m_wish);
    }
    right->addSpacing(8);
    m_action = new QPushButton(action, this);
    m_action->setObjectName(QStringLiteral("simpleAiStart"));
    m_action->setAutoDefault(false);
    {
        QFont strong = m_action->font();
        strong.setBold(true);
        strong.setPointSizeF(strong.pointSizeF() * 1.1);
        m_action->setFont(strong);
        m_action->setMinimumHeight(40);
    }
    m_action->setToolTip(tr("Schickt das Bild an den eingerichteten KI-Anbieter; abgerechnet wird dort nach Verbrauch."));
    right->addWidget(m_action);
    m_status = hintLabel(tr("Die KI braucht meist eine halbe bis zwei Minuten. Jede Anfrage gibt eine Variante; «Anwenden» übernimmt "
                            "die gezeigte."),
                         this);
    m_status->setObjectName(QStringLiteral("simpleAiStatus"));
    right->addWidget(m_status);

    m_hint = new QFrame(this);
    m_hint->setObjectName(QStringLiteral("simpleAiAccessHint"));
    m_hint->setFrameShape(QFrame::StyledPanel);
    auto* hintRows = new QVBoxLayout(m_hint);
    auto* hintText = new QLabel(tr("Dafür braucht es einen KI-Zugang mit Bildmodell (OpenAI oder Google Gemini) und API-Schlüssel. "
                                   "Abgerechnet wird beim Anbieter."),
                                m_hint);
    hintText->setWordWrap(true);
    auto* setup = new QPushButton(tr("KI einrichten …"), m_hint);
    setup->setObjectName(QStringLiteral("simpleAiSetup"));
    setup->setAutoDefault(false);
    setup->setToolTip(tr("Öffnet Extras › Optionen › Global › KI"));
    hintRows->addWidget(hintText);
    hintRows->addWidget(setup);
    right->addWidget(m_hint);
    right->addStretch(1);
    connect(setup, &QPushButton::clicked, this, &SimpleAiPage::setupRequested);
    connect(m_action, &QPushButton::clicked, this, &SimpleAiPage::start);

    m_poll = new QTimer(this);
    m_poll->setInterval(150);
    connect(m_poll, &QTimer::timeout, this, &SimpleAiPage::poll);
    updateAccess();
    setChoice(0);
}

void SimpleAiPage::setChoice(int choice)
{
    if (choice < 0 || choice >= std::max<int>(1, int(m_chips.size())))
        return;
    m_choice = choice;
    if (choice < m_chips.size())
        m_chips[choice]->setChecked(true);
    if (!hasResult())
        showImage(m_engine.layout ? m_engine.layout(choice) : m_image);
    m_summary->setText(m_engine.summary ? m_engine.summary(choice) : QString());
    m_summary->setVisible(!m_summary->text().isEmpty());
    updateAccess();
}

QString SimpleAiPage::wish() const
{
    return m_wish ? m_wish->text().trimmed() : QString();
}

void SimpleAiPage::setWish(const QString& wish)
{
    if (m_wish)
        m_wish->setText(wish);
}

void SimpleAiPage::updateAccess()
{
    const bool access = simpleimage::hasImageAccess();
    m_hint->setVisible(!access);
    m_action->setEnabled(access && !m_running && (!m_engine.canStart || m_engine.canStart(m_choice)));
}

void SimpleAiPage::start()
{
    if (m_running || !m_engine.start)
        return;
    m_engine.start(m_choice, wish());
    m_running = m_engine.busy && m_engine.busy();
    if (!m_running) {
        poll(); // gleich fertig oder gar nicht gestartet
        return;
    }
    m_action->setEnabled(false);
    m_action->setText(tr("Die KI arbeitet …"));
    m_status->setText(tr("Die Anfrage läuft; den Fortschritt zeigt das eigene Fenster, dort lässt sie sich auch abbrechen."));
    m_poll->start();
}

void SimpleAiPage::poll()
{
    if (m_engine.busy && m_engine.busy())
        return;
    m_poll->stop();
    m_running = false;
    const int n = m_engine.variants ? m_engine.variants() : 0;
    if (n > m_variants) {
        m_variants = n;
        showImage(m_engine.result ? m_engine.result() : QImage());
        m_status->setText(tr("Variante %1 ist da. «Anwenden» übernimmt sie, «Weitere Variante» fragt die KI noch einmal.").arg(n));
        m_action->setText(tr("Weitere Variante"));
        emit resultChanged();
    } else {
        m_status->setText(tr("Keine neue Variante: abgebrochen oder fehlgeschlagen (Einzelheiten im Fortschrittsfenster)."));
        m_action->setText(hasResult() ? tr("Weitere Variante") : m_actionText);
    }
    updateAccess();
}

void SimpleAiPage::showImage(const QImage& image)
{
    m_shown = image;
    const QSize box = m_preview->size().expandedTo(QSize(400, 300)) - QSize(8, 8);
    m_preview->setPixmap(image.isNull() ? QPixmap()
                                        : QPixmap::fromImage(image.scaled(box, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
}

} // namespace vek
