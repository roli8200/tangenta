#include "SimpleImageWidgets.h"

#include "AiGenerate.h"
#include "Icons.h"
#include "Matting.h"
#include "Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QScrollArea>
#include <QSettings>
#include <QShowEvent>
#include <QToolButton>
#include <QVBoxLayout>

namespace vek {

// --- Kontextleiste für Bilder ---------------------------------------------------------------------------------------

SimpleImageBar::SimpleImageBar(SimpleImageTools& tools, QWidget* parent) : QWidget(parent), m_tools(tools)
{
    setObjectName(QStringLiteral("simpleImageBar"));
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(2);
    using G = simpleimage::Group;
    connect(add(QStringLiteral("enhance"), QStringLiteral("bitmap-edit"), tr("Verbessern"),
                tr("Bild mit KI optimieren: Farben, Licht und Schärfe")),
            &QToolButton::clicked, &tools, &SimpleImageTools::enhance);
    connect(add(QStringLiteral("expand"), QStringLiteral("bitmap-expand"), tr("Erweitern"),
                tr("Bild mit KI erweitern, z.B. bis zum Seitenrand mit Anschnitt")),
            &QToolButton::clicked, &tools, &SimpleImageTools::expand);
    QToolButton* cut = add(QStringLiteral("cutout"), QStringLiteral("bitmap-cutout"), tr("Freistellen"),
                           tr("Hintergrund mit einem Klick entfernen; das KI-Modell rechnet auf diesem Rechner, kein Bild wird hochgeladen"));
    connect(cut, &QToolButton::clicked, &tools, &SimpleImageTools::cutout);
    // Pfeil daneben: «Mehr …» = der Freistellungs-Assistent (von Hand nachbessern)
    auto* cutMenu = new QMenu(cut);
    cutMenu->addAction(vek::icon(QStringLiteral("bitmap-cutout-lab")), tr("Freistellungs-Assistent …"), &tools, &SimpleImageTools::cutoutMore)
        ->setObjectName(QStringLiteral("simpleImage-cutoutMore"));
    cut->setMenu(cutMenu);
    cut->setPopupMode(QToolButton::MenuButtonPopup);
    connect(add(QStringLiteral("effects"), QStringLiteral("bitmap-art"), tr("Effekte"),
                tr("Künstlerische Striche, Fotofilter, Kreativ und 3D mit Vorschaubildern")),
            &QToolButton::clicked, &tools, [&tools] {
                tools.effects(G(QSettings().value(QStringLiteral("simpleImage/effectGroup"), int(G::Photo)).toInt()));
            });
    connect(add(QStringLiteral("crop"), QStringLiteral("bitmap-crop"), tr("Zuschneiden"), tr("Rahmen ums Bild ziehen und zuschneiden")),
            &QToolButton::clicked, &tools, &SimpleImageTools::crop);
    connect(add(QStringLiteral("straighten"), QStringLiteral("bitmap-straighten"), tr("Geraderichten"),
                tr("Schiefen Horizont mit einem Regler geraderichten")),
            &QToolButton::clicked, &tools, &SimpleImageTools::straighten);
    connect(add(QStringLiteral("trace"), QStringLiteral("bitmap-trace"), tr("Nachzeichnen"),
                tr("In Vektoren umwandeln (SuperTrace): Logo, Foto detailliert oder Strichzeichnung")),
            &QToolButton::clicked, &tools, &SimpleImageTools::traceImage);
    connect(add(QStringLiteral("upscale"), QStringLiteral("bitmap-resample"), tr("Auflösung erhöhen"),
                tr("Für den Druck schärfer: mehr Pixel mit KI, Grösse auf der Seite bleibt")),
            &QToolButton::clicked, &tools, &SimpleImageTools::upscale);
    QToolButton* more = add(QStringLiteral("more"), QString(), tr("Mehr …"), tr("Alle Bildbefehle aus «Fortgeschritten» (Menü Bitmaps)"));
    connect(more, &QToolButton::clicked, this, [this, more] { m_tools.showBitmapMenu(more->mapToGlobal(QPoint(0, more->height()))); });
    row->addStretch(1);
    connect(&tools, &SimpleImageTools::stateChanged, this, &SimpleImageBar::refresh);
    refresh();
}

QToolButton* SimpleImageBar::add(const QString& id, const QString& iconName, const QString& text, const QString& tip)
{
    auto* b = new QToolButton(this);
    b->setObjectName(QStringLiteral("simpleImage-") + id);
    b->setText(text);
    if (!iconName.isEmpty())
        b->setIcon(icon(iconName));
    b->setToolButtonStyle(iconName.isEmpty() ? Qt::ToolButtonTextOnly : Qt::ToolButtonTextBesideIcon);
    b->setIconSize(QSize(20, 20));
    b->setAutoRaise(true);
    b->setMinimumHeight(34);
    b->setAccessibleName(text);
    static_cast<QHBoxLayout*>(layout())->addWidget(b);
    m_buttons.insert(id, b);
    m_tips.insert(id, tip);
    m_order << id;
    return b;
}

QStringList SimpleImageBar::ids() const
{
    return m_order;
}

void SimpleImageBar::refresh()
{
    QString reason, upscaleReason;
    const bool image = m_tools.available(SimpleImageTools::Need::Image, &reason);
    const bool upscale = m_tools.available(SimpleImageTools::Need::Upscale, &upscaleReason);
    QString document;
    const bool open = m_tools.available(SimpleImageTools::Need::Document, &document);
    const bool access = simpleimage::hasImageAccess();
    const bool local = matting::runtimeAvailable(nullptr);
    for (const QString& id : std::as_const(m_order)) {
        QToolButton* b = m_buttons.value(id);
        const bool more = id == QLatin1String("more");
        const bool up = id == QLatin1String("upscale");
        const bool on = more ? open : up ? upscale : image;
        QString tip = m_tips.value(id);
        if (!on)
            tip += QStringLiteral("\n") + (more ? document : up ? upscaleReason : reason);
        else if (!access && (id == QLatin1String("enhance") || id == QLatin1String("expand")))
            tip += QStringLiteral("\n") + tr("Noch kein KI-Zugang mit Bildmodell: der Dialog zeigt, wie er eingerichtet wird.");
        else if (!local && id == QLatin1String("cutout"))
            tip += QStringLiteral("\n") + tr("Das KI-Modell ist auf diesem Rechner nicht verfügbar: öffnet den Freistellungs-Assistenten.");
        b->setEnabled(on);
        b->setToolTip(tip);
    }
}

void SimpleImageBar::showEvent(QShowEvent* event)
{
    refresh(); // KI-Zugänge können sich inzwischen geändert haben
    QWidget::showEvent(event);
}

// --- Register KI ----------------------------------------------------------------------------------------------------

namespace {

// Grosser Knopf: Symbol, Titel und eine Zeile Beschreibung (Beschriftungen lassen Klicks zum Knopf durch)
class KiButton : public QPushButton {
public:
    KiButton(const QString& iconName, const QString& title, QWidget* parent) : QPushButton(parent)
    {
        setProperty("kiCard", true); // Karte wie die grossen Knöpfe der übrigen Register (SimpleRegisters.cpp)
        setCursor(Qt::PointingHandCursor);
        setAccessibleName(title);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        auto* row = new QHBoxLayout(this);
        row->setContentsMargins(10, 8, 10, 8);
        row->setSpacing(10);
        m_picture = new QLabel(this);
        m_picture->setPixmap(vek::icon(iconName).pixmap(28, 28));
        m_picture->setAlignment(Qt::AlignTop);
        row->addWidget(m_picture);
        auto* column = new QVBoxLayout;
        column->setSpacing(2);
        m_title = new QLabel(title, this);
        QFont bold = m_title->font();
        bold.setWeight(QFont::DemiBold);
        m_title->setFont(bold);
        column->addWidget(m_title);
        m_text = new QLabel(this);
        m_text->setObjectName(QStringLiteral("kiText"));
        m_text->setWordWrap(true);
        column->addWidget(m_text);
        row->addLayout(column, 1);
        for (QLabel* l : {m_picture, m_title, m_text})
            l->setAttribute(Qt::WA_TransparentForMouseEvents);
        theme::bind(this, [this] { m_text->setStyleSheet(theme::hintStyle()); });
    }
    void setText(const QString& text) { m_text->setText(text); }
    QString text() const { return m_text->text(); }
    QSize sizeHint() const override
    {
        const QSize s = layout()->sizeHint();
        return {std::max(s.width(), 220), std::max(s.height(), 58)};
    }
    QSize minimumSizeHint() const override { return {160, layout()->minimumSize().height()}; }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int w) const override { return std::max(58, layout()->totalHeightForWidth(w)); }

private:
    QLabel* m_picture = nullptr;
    QLabel* m_title = nullptr;
    QLabel* m_text = nullptr;
};

} // namespace

SimpleKiPanel::SimpleKiPanel(SimpleImageTools& tools, QWidget* parent) : QWidget(parent), m_tools(tools)
{
    setObjectName(QStringLiteral("simpleKiPanel"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea(this);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    outer->addWidget(scroll);
    auto* inner = new QWidget(scroll);
    inner->setObjectName(QStringLiteral("simpleKiContent"));
    scroll->setWidget(inner);
    auto* column = new QVBoxLayout(inner);
    m_column = column;
    // Rand, Abstand und Karten wie in den übrigen Registern der Seitenleiste
    column->setContentsMargins(12, 4, 12, 12);
    column->setSpacing(8);
    static const QString kSheet = QStringLiteral(R"(
        QPushButton[kiCard="true"] { text-align: left; border: 1px solid @fieldBorder; border-radius: 8px; background: @field; }
        QPushButton[kiCard="true"]:hover { background: @hover; border-color: @hoverBorder; }
        QPushButton[kiCard="true"]:pressed { background: @checked; }
        QPushButton[kiCard="true"]:disabled { background: @bar; border-color: @barSeparator; }
        QFrame#simpleKiAccessHint { border: 1px solid @fieldBorder; border-radius: 8px; background: @bar; }
    )");
    theme::bind(inner, [inner] { inner->setStyleSheet(theme::css(kSheet)); });
    m_hint = new QFrame(inner);
    m_hint->setObjectName(QStringLiteral("simpleKiAccessHint"));
    m_hint->setFrameShape(QFrame::StyledPanel);
    auto* hintRows = new QVBoxLayout(m_hint);
    hintRows->setContentsMargins(10, 8, 10, 8);
    auto* hintText = new QLabel(m_hint);
    hintText->setObjectName(QStringLiteral("simpleKiAccessText"));
    hintText->setWordWrap(true);
    auto* setup = new QPushButton(icon(QStringLiteral("ai-assistant")), tr("KI einrichten …"), m_hint);
    setup->setObjectName(QStringLiteral("simpleKiSetup"));
    setup->setToolTip(tr("Öffnet Extras › Optionen › Global › KI"));
    setup->setMinimumHeight(32);
    hintRows->addWidget(hintText);
    hintRows->addWidget(setup);
    column->addWidget(m_hint);
    connect(setup, &QPushButton::clicked, &tools, &SimpleImageTools::setupAi);
    using N = SimpleImageTools::Need;
    // Neues Bild aus einer Beschreibung (AiGenerate.h), gleich wie Elemente › Bild mit KI erzeugen
    add(QStringLiteral("generate"), QStringLiteral("bitmap-ai"), tr("Bild mit KI erzeugen"),
        tr("Beschreiben, was das Bild zeigen soll: die KI malt 2 bis 4 Varianten"), N::AiGenerate,
        [&tools] { aigen::run(tools.window(), QString()); });
    add(QStringLiteral("draw"), QStringLiteral("bitmap-ai"), tr("Mit KI zeichnen lassen"),
        tr("Ein Bildmodell zeichnet das Foto als Bleistift-, Kohle- oder Aquarellbild"), N::AiImage, [&tools] { tools.drawWithAi(); });
    add(QStringLiteral("enhance"), QStringLiteral("bitmap-edit"), tr("Bild verbessern"), tr("Farben und Licht mit KI optimieren"),
        N::AiImage, [&tools] { tools.enhance(); });
    add(QStringLiteral("expand"), QStringLiteral("bitmap-expand"), tr("Bild erweitern"),
        tr("Fehlendes Bild bis an den Seitenrand mit Anschnitt ergänzen"), N::AiImage, [&tools] { tools.expand(); });
    add(QStringLiteral("upscale"), QStringLiteral("bitmap-resample"), tr("Auflösung erhöhen"),
        tr("Für den Druck schärfer: mehr Pixel mit KI, Grösse auf der Seite bleibt"), N::Upscale, [&tools] { tools.upscale(); });
    add(QStringLiteral("cutout"), QStringLiteral("bitmap-cutout"), tr("Freistellen"), tr("Hintergrund entfernen, auf diesem Rechner ohne Upload"),
        N::Image, [&tools] { tools.cutout(); });
    add(QStringLiteral("art"), QStringLiteral("bitmap-art"), tr("Künstlerische Striche"),
        tr("Bleistift, Kohle, Aquarell und Malstile wie Monet oder Van Gogh, ohne Cloud"), N::Image,
        [&tools] { tools.effects(simpleimage::Group::Art); });
    add(QStringLiteral("translate"), QStringLiteral("view-language"), tr("Text übersetzen"),
        tr("Mehrsprachiges Dokument: Seiten mit der KI übersetzen, je Sprache ein PDF"), N::AiText, [&tools] { tools.translateText(); });
    add(QStringLiteral("assistant"), QStringLiteral("ai-assistant"), tr("KI-Assistent"),
        tr("Mit der KI im Dokument arbeiten: fragen, ändern, gestalten"), N::Document, [&tools] { tools.showAssistant(); });
    column->addStretch(1);
    connect(&tools, &SimpleImageTools::stateChanged, this, &SimpleKiPanel::refresh);
    refresh();
}

void SimpleKiPanel::add(const QString& id, const QString& iconName, const QString& title, const QString& text, SimpleImageTools::Need need,
                        std::function<void()> run)
{
    auto* b = new KiButton(iconName, title, m_column->parentWidget());
    b->setObjectName(QStringLiteral("simpleKi-") + id);
    b->setText(text);
    m_column->addWidget(b);
    connect(b, &QPushButton::clicked, this, [run = std::move(run)] { run(); });
    m_buttons.insert(id, b);
    m_texts.insert(id, text);
    m_needs.insert(id, need);
    m_order << id;
}

QStringList SimpleKiPanel::ids() const
{
    return m_order;
}

void SimpleKiPanel::refresh()
{
    const bool any = simpleimage::hasAnyAccess();
    const bool images = simpleimage::hasImageAccess();
    for (const QString& id : std::as_const(m_order)) {
        QString reason;
        const SimpleImageTools::Need need = m_needs.value(id);
        const bool on = m_tools.available(need, &reason);
        auto* b = static_cast<KiButton*>(m_buttons.value(id));
        b->setEnabled(on);
        // ausgegraut: statt der Beschreibung steht der Grund da; fehlt nur der KI-Zugang, sagt das schon der Hinweis oben
        // (sonst stünde derselbe Satz auf jeder Karte)
        using N = SimpleImageTools::Need;
        const bool explainedAbove = !images && (need == N::AiImage || need == N::AiGenerate || (need == N::AiText && !any));
        b->setText(on || explainedAbove ? m_texts.value(id) : reason);
        b->setToolTip(on ? m_texts.value(id) : reason);
        m_reasons.insert(id, on ? QString() : reason);
    }
    m_hint->setVisible(!images);
    if (auto* text = m_hint->findChild<QLabel*>(QStringLiteral("simpleKiAccessText")))
        text->setText(any ? tr("Für die Bildfunktionen braucht es einen Zugang zu OpenAI oder Google Gemini mit API-Schlüssel.")
                          : tr("Noch kein KI-Zugang eingerichtet. Freistellen und Künstlerische Striche gehen auch ohne; für die "
                               "übrigen braucht es einen Zugang mit API-Schlüssel (abgerechnet wird beim Anbieter)."));
}

void SimpleKiPanel::showEvent(QShowEvent* event)
{
    refresh();
    QWidget::showEvent(event);
}

} // namespace vek
