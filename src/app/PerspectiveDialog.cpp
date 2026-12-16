#include "PerspectiveDialog.h"

#include "Icons.h"
#include "Theme.h"

#include <QCheckBox>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

// Grosser Wahlknopf: Symbol, Name und eine Zeile Beschreibung (die Beschriftungen lassen Klicks zum Knopf durch);
// compact = kleiner (Perspektiven für Umsteiger)
class ChoiceButton : public QPushButton {
public:
    ChoiceButton(Perspective p, QWidget* parent, bool compact = false)
        : QPushButton(parent)
        , m_compact(compact)
    {
        setObjectName(QStringLiteral("choose") + perspective::key(p)); // chooseSimple, chooseAdvanced, chooseIllustrator …
        setProperty("perspectiveChoice", true);
        setAccessibleName(perspective::displayName(p));
        setAccessibleDescription(perspective::description(p));
        setToolTip(perspective::description(p));
        setAutoDefault(true);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        auto* row = new QHBoxLayout(this);
        row->setContentsMargins(compact ? 12 : 14, compact ? 9 : 12, compact ? 12 : 14, compact ? 9 : 12);
        row->setSpacing(compact ? 10 : 12);
        auto* picture = new QLabel(this);
        const int side = compact ? 30 : 40;
        picture->setPixmap(vek::icon(perspective::iconName(p)).pixmap(side, side));
        picture->setAlignment(Qt::AlignTop);
        row->addWidget(picture);
        auto* column = new QVBoxLayout;
        column->setSpacing(3);
        m_title = new QLabel(perspective::displayName(p), this);
        m_title->setObjectName(QStringLiteral("choiceTitle"));
        QFont bold = m_title->font();
        bold.setPointSizeF(bold.pointSizeF() + (compact ? 1 : 2));
        bold.setWeight(QFont::DemiBold);
        m_title->setFont(bold);
        column->addWidget(m_title);
        m_text = new QLabel(perspective::description(p), this);
        m_text->setObjectName(QStringLiteral("choiceText"));
        m_text->setWordWrap(true);
        m_text->setMinimumWidth(170);
        column->addWidget(m_text);
        column->addStretch(1);
        row->addLayout(column, 1);
        for (QLabel* l : {picture, m_title, m_text})
            l->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    QSize sizeHint() const override
    {
        const QSize s = layout()->sizeHint();
        return {std::max(s.width(), 250), std::max(s.height(), m_compact ? 80 : 92)};
    }
    QSize minimumSizeHint() const override { return sizeHint(); }
    bool hasHeightForWidth() const override { return false; }

private:
    bool m_compact = false;
    QLabel* m_title = nullptr;
    QLabel* m_text = nullptr;
};

} // namespace

PerspectiveDialog::PerspectiveDialog(const QString& documentName, Perspective current, QWidget* parent)
    : QDialog(parent)
    , m_choice(current)
{
    setWindowTitle(tr("Perspektive wählen"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(22, 18, 22, 16);
    outer->setSpacing(14);

    // Frage; rechts bleibt Platz für den «?»-Knopf der Kontexthilfe
    auto* question = new QLabel(tr("Wie möchten Sie an «%1» arbeiten?").arg(documentName), this);
    question->setObjectName(QStringLiteral("perspectiveQuestion"));
    question->setWordWrap(true);
    question->setContentsMargins(0, 0, 30, 0);
    QFont big = question->font();
    big.setPointSizeF(big.pointSizeF() + 4);
    big.setWeight(QFont::DemiBold);
    question->setFont(big);
    outer->addWidget(question);

    auto choose = [this](Perspective p) {
        m_choice = p;
        accept();
    };
    auto* choices = new QHBoxLayout;
    choices->setSpacing(12);
    for (Perspective p : {Perspective::Simple, Perspective::Advanced}) {
        auto* b = new ChoiceButton(p, this);
        m_buttons[std::size_t(p)] = b;
        choices->addWidget(b, 1);
        connect(b, &QPushButton::clicked, this, [choose, p] { choose(p); });
    }
    outer->addLayout(choices);

    // Für Umsteiger: kleiner Verweis, klappt die beiden kleineren Knöpfe auf
    m_switchersLink = new QLabel(QStringLiteral("<a href=\"#switchers\">%1</a>")
                                     .arg(tr("Sie kommen von Adobe Illustrator oder InDesign? …").toHtmlEscaped()),
                                 this);
    m_switchersLink->setObjectName(QStringLiteral("perspectiveSwitchersLink"));
    m_switchersLink->setTextFormat(Qt::RichText);
    m_switchersLink->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
    m_switchersLink->setToolTip(tr("Perspektiven mit Aussehen und Tastenkürzeln wie in %1 bzw. %2")
                                    .arg(perspective::displayName(Perspective::Illustrator), perspective::displayName(Perspective::InDesign)));
    connect(m_switchersLink, &QLabel::linkActivated, this, [this] {
        showSwitchers();
        if (QPushButton* first = button(Perspective::Illustrator))
            first->setFocus();
    });
    outer->addWidget(m_switchersLink);
    m_switchers = new QWidget(this);
    m_switchers->setObjectName(QStringLiteral("perspectiveSwitchers"));
    auto* switchersColumn = new QVBoxLayout(m_switchers);
    switchersColumn->setContentsMargins(0, 0, 0, 0);
    switchersColumn->setSpacing(6);
    auto* caption = new QLabel(tr("Für Umsteiger"), m_switchers);
    caption->setObjectName(QStringLiteral("perspectiveSwitchersCaption"));
    switchersColumn->addWidget(caption);
    auto* switchers = new QHBoxLayout;
    switchers->setSpacing(12);
    switchersColumn->addLayout(switchers);
    for (Perspective p : {Perspective::Illustrator, Perspective::InDesign}) {
        auto* b = new ChoiceButton(p, m_switchers, true);
        m_buttons[std::size_t(p)] = b;
        switchers->addWidget(b, 1);
        connect(b, &QPushButton::clicked, this, [choose, p] { choose(p); });
    }
    m_switchers->hide();
    outer->addWidget(m_switchers);

    // Hinweis: wo man später wechselt
    auto* hintRow = new QHBoxLayout;
    hintRow->setSpacing(8);
    auto* hintIcon = new QLabel(this);
    hintIcon->setPixmap(icon(QStringLiteral("perspective")).pixmap(20, 20));
    hintIcon->setAlignment(Qt::AlignTop);
    hintRow->addWidget(hintIcon);
    auto* hint = new QLabel(tr("Sie können jederzeit wechseln: oben rechts neben den Menüs oder unter Fenster › Perspektive. "
                               "Das Dokument bleibt dabei, wie es ist."),
                            this);
    hint->setObjectName(QStringLiteral("perspectiveHint"));
    hint->setWordWrap(true);
    hintRow->addWidget(hint, 1);
    outer->addLayout(hintRow);

    m_dontAsk = new QCheckBox(tr("Nicht mehr fragen"), this);
    m_dontAsk->setObjectName(QStringLiteral("perspectiveDontAsk"));
    m_dontAsk->setToolTip(tr("Wieder einschalten unter Extras › Optionen › Arbeitsbereich › Allgemein"));
    outer->addWidget(m_dontAsk);

    static const QString kSheet = QStringLiteral(R"(
        QPushButton[perspectiveChoice="true"] { text-align: left; background: @panel; border: 1px solid @fieldBorder;
            border-radius: 8px; padding: 0px; }
        QPushButton[perspectiveChoice="true"]:hover { background: @panelHover; border-color: @accent; }
        QPushButton[perspectiveChoice="true"]:focus { border: 2px solid @accent; }
        QPushButton[perspectiveChoice="true"]:pressed { background: @panelPressed; }
        QLabel#choiceTitle { color: @text; background: transparent; }
        QLabel#choiceText { color: @mutedText; background: transparent; }
        QLabel#perspectiveHint { color: @mutedText; }
        QLabel#perspectiveSwitchersLink, QLabel#perspectiveSwitchersCaption { color: @mutedText; }
    )");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });

    // Vorgewählt: die aktuelle Perspektive (Eingabetaste bestätigt sie); eine für Umsteiger ist schon aufgeklappt
    if (perspective::forSwitchers(current))
        showSwitchers();
    QPushButton* preselected = button(current);
    preselected->setDefault(true);
    preselected->setFocus();
    setMinimumWidth(560);
}

void PerspectiveDialog::showSwitchers()
{
    if (!m_switchers->isHidden())
        return;
    m_switchers->show();
    m_switchersLink->hide();
    adjustSize();
}

bool PerspectiveDialog::switchersShown() const
{
    return !m_switchers->isHidden();
}

bool PerspectiveDialog::dontAskAgain() const
{
    return m_dontAsk->isChecked();
}

} // namespace vek
