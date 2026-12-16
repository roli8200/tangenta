#include "LanguageBar.h"
#include "Theme.h"

#include "BusyStripe.h"
#include "Document.h"
#include "Icons.h"
#include "Languages.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPainter>
#include <QPixmap>
#include <QTabBar>
#include <QToolButton>

namespace vek {

namespace {

const QColor kTranslated(0x2e, 0x9d, 0x55);
const QColor kCopy(0xa5, 0xaa, 0xb2);
const QColor kOutdated(0xe0, 0x8a, 0x1e);
const QColor kMissing(0xc8, 0x3a, 0x32);

QIcon dot(const QColor& color)
{
    QPixmap pixmap(QSize(12, 12) * 2);
    pixmap.setDevicePixelRatio(2);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawEllipse(QRectF(2.5, 2.5, 7, 7));
    return QIcon(pixmap);
}

QString stateText(Document::VariantState state)
{
    switch (state) {
    case Document::VariantState::Original:
        return LanguageBar::tr("Originalsprache");
    case Document::VariantState::Copy:
        return LanguageBar::tr("Noch nicht übersetzt (Kopie des Originals)");
    case Document::VariantState::Translated:
        return LanguageBar::tr("Übersetzt");
    case Document::VariantState::Outdated:
        return LanguageBar::tr("Original geändert: Übersetzung veraltet");
    case Document::VariantState::Missing:
        return LanguageBar::tr("Keine Fassung in dieser Sprache");
    }
    return {};
}

QColor stateColor(Document::VariantState state)
{
    switch (state) {
    case Document::VariantState::Translated:
        return kTranslated;
    case Document::VariantState::Outdated:
        return kOutdated;
    case Document::VariantState::Missing:
        return kMissing;
    default:
        return kCopy;
    }
}

} // namespace

QIcon LanguageBar::stateIcon(int state)
{
    return dot(stateColor(Document::VariantState(state)));
}

LanguageBar::LanguageBar(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("languageBar"));
    setAttribute(Qt::WA_StyledBackground, true);
    // Gewählter Reiter in der Farbe der Ablage darunter; der blaue Aktionsknopf bleibt in beiden Farbschemen gleich
    static const QString kSheet = QStringLiteral(
        "QWidget#languageBar { background: @panel; border-bottom: 1px solid @barBorder; }"
        "QWidget#languageBar QTabBar::tab { padding: 3px 12px 3px 8px; margin: 3px 1px 0px 1px; border: 1px solid transparent;"
        "  border-top-left-radius: 4px; border-top-right-radius: 4px; color: @barText; }"
        "QWidget#languageBar QTabBar::tab:selected { background: @desk; border-color: @{#c9ced6|#50545b}; border-bottom-color: @desk;"
        "  color: @darkBlue; font-weight: 600; }"
        "QWidget#languageBar QTabBar::tab:hover:!selected { background: @panelHover; }"
        "QWidget#languageBar QToolButton { border: 1px solid transparent; border-radius: 4px; padding: 2px 8px; color: @text; }"
        "QWidget#languageBar QToolButton:hover { background: @panelHover; border-color: @hoverBorder; }"
        "QWidget#languageBar QToolButton:checked { background: @panelPressed; border-color: @checkedBorder; }"
        "QWidget#languageBar QToolButton#languageAction { background: #2f6fcf; color: #ffffff; border-color: #2f6fcf; font-weight: 600; }"
        "QWidget#languageBar QToolButton#languageAction:hover { background: #3b7ddb; }"
        "QWidget#languageBar QLabel#languageState { color: @{#4a4f57|#b4b9c0}; }");
    theme::bind(this, [this] { setStyleSheet(theme::css(kSheet)); });
    auto* row = new QHBoxLayout(this);
    row->setContentsMargins(6, 0, 6, 0);
    row->setSpacing(4);

    m_tabs = new QTabBar(this);
    m_tabs->setObjectName(QStringLiteral("languageTabs"));
    m_tabs->setDrawBase(false);
    m_tabs->setExpanding(false);
    m_tabs->setDocumentMode(true);
    m_tabs->setIconSize(QSize(12, 12));
    row->addWidget(m_tabs);
    connect(m_tabs, &QTabBar::currentChanged, this, [this](int index) {
        if (!m_syncing && index >= 0 && index < m_codes.size())
            emit languageRequested(m_codes[index]);
    });

    m_add = new QToolButton(this);
    m_add->setObjectName(QStringLiteral("languageAdd"));
    m_add->setText(QStringLiteral("+"));
    m_add->setToolTip(tr("Neue Sprache hinzufügen …"));
    row->addWidget(m_add);
    connect(m_add, &QToolButton::clicked, this, &LanguageBar::addRequested);
    row->addStretch(1);

    m_spinner = new BusySpinner(this);
    m_spinner->hide();
    row->addWidget(m_spinner);
    m_state = new QLabel(this);
    m_state->setObjectName(QStringLiteral("languageState"));
    row->addWidget(m_state);
    row->addSpacing(6);
    m_action = new QToolButton(this);
    m_action->setObjectName(QStringLiteral("languageAction"));
    row->addWidget(m_action);
    connect(m_action, &QToolButton::clicked, this, [this] {
        switch (m_actionKind) {
        case Action::Translate:
        case Action::Create:
            emit translatePageRequested();
            break;
        case Action::Retranslate:
            emit translatePageRequested();
            break;
        case Action::Abort:
            emit abortRequested();
            break;
        case Action::None:
            break;
        }
    });
    row->addSpacing(10);

    // Nebeneinander (Vorschlag D): Klick schaltet, der Pfeil wählt die zweite Sprache
    m_compare = new QToolButton(this);
    m_compare->setObjectName(QStringLiteral("languageCompare"));
    m_compare->setText(tr("Nebeneinander"));
    m_compare->setToolTip(tr("Dieselbe Seite in einer zweiten Sprache daneben zeigen (bei Doppelseiten darunter)"));
    m_compare->setCheckable(true);
    m_compareMenu = new QMenu(m_compare);
    m_compare->setMenu(m_compareMenu);
    m_compare->setPopupMode(QToolButton::MenuButtonPopup);
    row->addWidget(m_compare);
    connect(m_compare, &QToolButton::clicked, this, [this](bool on) {
        if (!on) {
            emit compareRequested(QString());
            return;
        }
        // Vorgabe: das Original, in der Originalsprache die nächste Sprache
        QString code = m_compareCode;
        if (code.isEmpty() || code == m_active || !m_codes.contains(code))
            code = m_active == m_codes.value(0) ? m_codes.value(1) : m_codes.value(0);
        emit compareRequested(code);
    });

    m_more = new QToolButton(this);
    m_more->setObjectName(QStringLiteral("languageMore"));
    m_more->setText(QStringLiteral("⋯"));
    m_more->setToolTip(tr("Weitere Befehle für Sprachen"));
    m_moreMenu = new QMenu(m_more);
    m_more->setMenu(m_moreMenu);
    m_more->setPopupMode(QToolButton::InstantPopup);
    row->addWidget(m_more);
    m_moreMenu->addAction(tr("Alle Seiten übersetzen"), this, &LanguageBar::translateAllRequested);
    m_moreMenu->addAction(tr("Ganze Seite neu übersetzen"), this, &LanguageBar::translateWholeRequested);
    m_moreMenu->addAction(tr("Seite neu aus dem Original kopieren"), this, &LanguageBar::refreshRequested);
    m_moreMenu->addSeparator();
    QAction* remove = m_moreMenu->addAction(tr("Sprache entfernen …"));
    connect(remove, &QAction::triggered, this, [this] { emit removeRequested(m_active); });
    connect(m_moreMenu, &QMenu::aboutToShow, this, [this, remove] {
        const bool original = m_active == m_codes.value(0);
        for (QAction* a : m_moreMenu->actions())
            if (!a->isSeparator())
                a->setEnabled(!original && m_working.isEmpty());
        remove->setText(original ? tr("Sprache entfernen …") : tr("Sprache «%1» entfernen …").arg(doclang::displayName(m_active)));
    });
}

void LanguageBar::sync(const Document& doc, int pageIndex)
{
    m_syncing = true;
    const QStringList codes = doc.languages();
    m_active = doc.activeLanguage();
    if (codes != m_codes) {
        while (m_tabs->count() > 0)
            m_tabs->removeTab(0);
        for (const QString& code : codes)
            m_tabs->addTab(QStringLiteral("%1  %2").arg(doclang::shortName(code), doclang::displayName(code)));
        m_codes = codes;
    }
    for (int i = 0; i < m_codes.size(); ++i) {
        const Document::VariantState state = doc.variantState(pageIndex, m_codes[i]);
        m_tabs->setTabIcon(i, i == 0 ? QIcon() : dot(stateColor(state)));
        m_tabs->setTabToolTip(i, QStringLiteral("%1 – %2").arg(doclang::displayName(m_codes[i]), stateText(state)));
    }
    m_tabs->setCurrentIndex(std::max(0, int(m_codes.indexOf(m_active))));

    m_compareMenu->clear();
    for (const QString& code : std::as_const(m_codes)) {
        if (code == m_active)
            continue;
        QAction* a = m_compareMenu->addAction(doclang::displayName(code), this, [this, code] { emit compareRequested(code); });
        a->setCheckable(true);
        a->setChecked(code == m_compareCode && m_compare->isChecked());
    }

    const Document::VariantState state = doc.variantState(pageIndex, m_active);
    if (m_working.isEmpty()) {
        m_spinner->hide();
        m_state->setText(m_active == m_codes.value(0) ? stateText(state)
                                                      : tr("Seite %1: %2").arg(pageIndex + 1).arg(stateText(state)));
        switch (state) {
        case Document::VariantState::Copy:
            m_actionKind = Action::Translate;
            m_action->setText(tr("Seite übersetzen"));
            break;
        case Document::VariantState::Outdated: {
            m_actionKind = Action::Retranslate;
            // Mit Schnappschuss: zeigen, wie viel sich geändert hat, und nur das übersetzen
            const Page* variant = pageIndex >= 0 && pageIndex < doc.originalPageCount()
                                      ? doc.variant(doc.originalPage(pageIndex).id(), m_active) : nullptr;
            const int changes = variant ? int(doclang::sourceChanges(doc, *variant).size()) : 0;
            if (changes > 0) {
                m_state->setText(tr("Seite %1: Original geändert (%n Stelle(n), orange umrahmt)", nullptr, changes).arg(pageIndex + 1));
                m_action->setText(tr("Geändertes übersetzen"));
            } else {
                m_action->setText(tr("Neu übersetzen"));
            }
            break;
        }
        case Document::VariantState::Missing:
            m_actionKind = Action::Create;
            m_action->setText(tr("Fassung anlegen und übersetzen"));
            break;
        default:
            m_actionKind = Action::None;
            break;
        }
    }
    m_action->setVisible(m_actionKind != Action::None);
    m_syncing = false;
}

void LanguageBar::setWorking(const QString& text)
{
    m_working = text;
    if (text.isEmpty()) {
        m_spinner->hide();
        return;
    }
    m_spinner->show();
    m_state->setText(text);
    m_actionKind = Action::Abort;
    m_action->setText(tr("Abbrechen"));
    m_action->setVisible(true);
}

void LanguageBar::setCompare(const QString& code)
{
    m_compareCode = code.isEmpty() ? m_compareCode : code;
    m_compare->setChecked(!code.isEmpty());
}

} // namespace vek
