#include "LinkDialog.h"

#include "Icons.h"
#include "Theme.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

// Kopf der beiden Dialoge: Symbol, Titel und eine Zeile Erklärung; rechts Platz für den «?»-Knopf
QWidget* header(const QString& iconName, const QString& title, const QString& text, QWidget* parent)
{
    auto* w = new QWidget(parent);
    auto* row = new QHBoxLayout(w);
    row->setContentsMargins(0, 0, 30, 0);
    row->setSpacing(12);
    auto* picture = new QLabel(w);
    picture->setPixmap(icon(iconName).pixmap(36, 36));
    picture->setAlignment(Qt::AlignTop);
    row->addWidget(picture);
    auto* column = new QVBoxLayout;
    column->setSpacing(2);
    auto* heading = new QLabel(title, w);
    heading->setObjectName(QStringLiteral("dialogHeading"));
    QFont big = heading->font();
    big.setPointSizeF(big.pointSizeF() + 3);
    big.setWeight(QFont::DemiBold);
    heading->setFont(big);
    column->addWidget(heading);
    auto* note = new QLabel(text, w);
    note->setObjectName(QStringLiteral("dialogSubject"));
    note->setWordWrap(true);
    note->setStyleSheet(theme::hintStyle());
    column->addWidget(note);
    row->addLayout(column, 1);
    return w;
}

struct KindInfo {
    hyperlink::Kind kind;
    const char* iconName;
    const char* objectName;
};
const KindInfo kKinds[] = {
    {hyperlink::Kind::Web, "help-web", "linkKindWeb"},
    {hyperlink::Kind::Mail, "link-mail", "linkKindMail"},
    {hyperlink::Kind::Phone, "link-phone", "linkKindPhone"},
    {hyperlink::Kind::Page, "page-current", "linkKindPage"},
};

QString kindName(hyperlink::Kind k)
{
    switch (k) {
    case hyperlink::Kind::Web: return LinkDialog::tr("Webseite");
    case hyperlink::Kind::Mail: return LinkDialog::tr("E-Mail");
    case hyperlink::Kind::Phone: return LinkDialog::tr("Telefon");
    case hyperlink::Kind::Page: return LinkDialog::tr("Seite im Dokument");
    case hyperlink::Kind::Invalid: break;
    }
    return {};
}

} // namespace

LinkDialog::LinkDialog(const QString& current, const QStringList& pageNames, const QString& subject, bool forText, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Link"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(20, 16, 20, 14);
    outer->setSpacing(12);
    outer->addWidget(header(QStringLiteral("hyperlink"), current.isEmpty() ? tr("Link einfügen") : tr("Link ändern"), subject, this));

    // Art als Knopfreihe mit Symbolen
    auto* kindRow = new QHBoxLayout;
    kindRow->setSpacing(6);
    m_kinds = new QButtonGroup(this);
    m_kinds->setExclusive(true);
    for (const KindInfo& k : kKinds) {
        auto* b = new QToolButton(this);
        b->setObjectName(QLatin1String(k.objectName));
        b->setText(kindName(k.kind));
        b->setIcon(icon(QLatin1String(k.iconName)));
        b->setIconSize(QSize(20, 20));
        b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        b->setCheckable(true);
        b->setAutoRaise(false);
        b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        b->setMinimumHeight(32);
        if (k.kind == hyperlink::Kind::Page && pageNames.size() < 2) {
            b->setEnabled(false);
            b->setToolTip(tr("Das Dokument hat nur eine Seite."));
        }
        m_kinds->addButton(b, int(k.kind));
        kindRow->addWidget(b);
    }
    outer->addLayout(kindRow);
    // Gewählte Art deutlich sichtbar, hell und dunkel
    theme::bind(this, [this] {
        for (QAbstractButton* b : m_kinds->buttons())
            b->setStyleSheet(theme::css(QStringLiteral(
                "QToolButton { padding: 4px 10px; border: 1px solid @fieldBorder; border-radius: 4px; background: @field; color: @text; }"
                "QToolButton:hover { background: @hover; border-color: @hoverBorder; }"
                "QToolButton:checked { background: @checked; border-color: @accent; font-weight: 600; }"
                "QToolButton:disabled { color: @disabledText; }")));
    });

    auto* form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignLeft);
    m_stack = new QStackedWidget(this);
    m_address = new QLineEdit(this);
    m_address->setObjectName(QStringLiteral("linkAddress"));
    m_address->setClearButtonEnabled(true);
    m_address->setMinimumWidth(360);
    m_page = new QComboBox(this);
    m_page->setObjectName(QStringLiteral("linkPage"));
    for (int i = 0; i < pageNames.size(); ++i)
        m_page->addItem(pageNames[i].isEmpty() ? tr("Seite %1").arg(i + 1) : tr("Seite %1 – %2").arg(i + 1).arg(pageNames[i]), i);
    m_stack->addWidget(m_address);
    m_stack->addWidget(m_page);
    m_stack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_stack->setFixedHeight(std::max(m_address->sizeHint().height(), m_page->sizeHint().height()));
    // Feld und darunter gleich, was gespeichert wird
    auto* field = new QVBoxLayout;
    field->setSpacing(4);
    field->addWidget(m_stack);
    m_result = new QLabel(this);
    m_result->setObjectName(QStringLiteral("linkResult"));
    m_result->setMinimumWidth(1); // lange Adressen gekürzt (updateState), der Dialog wächst nicht mit
    m_result->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_result->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    field->addWidget(m_result);
    form->addRow(tr("Adresse:"), field);
    outer->addLayout(form);

    if (forText) {
        m_underline = new QCheckBox(tr("Verlinkten Text unterstreichen"), this);
        m_underline->setObjectName(QStringLiteral("linkUnderline"));
        m_underline->setChecked(current.isEmpty());
        m_underline->setToolTip(tr("So sieht man im PDF, wo man klicken kann."));
        outer->addWidget(m_underline);
    }

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_ok = buttons->button(QDialogButtonBox::Ok);
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    if (!current.isEmpty()) {
        QPushButton* remove = buttons->addButton(tr("Link entfernen"), QDialogButtonBox::DestructiveRole);
        remove->setObjectName(QStringLiteral("linkRemove"));
        remove->setIcon(icon(QStringLiteral("edit-delete")));
        connect(remove, &QPushButton::clicked, this, [this] {
            m_remove = true;
            accept();
        });
    }
    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        if (!url().isEmpty())
            accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    outer->addWidget(buttons);

    connect(m_kinds, &QButtonGroup::idClicked, this, [this](int id) { setKind(hyperlink::Kind(id)); });
    connect(m_address, &QLineEdit::textChanged, this, &LinkDialog::updateState);
    connect(m_page, &QComboBox::currentIndexChanged, this, &LinkDialog::updateState);

    // Vorbelegung: vorhandener Link, sonst Webseite
    const hyperlink::Kind kind = current.isEmpty() ? hyperlink::Kind::Web : hyperlink::kind(current);
    setKind(kind == hyperlink::Kind::Invalid ? hyperlink::Kind::Web : kind);
    if (kind == hyperlink::Kind::Page) {
        m_page->setCurrentIndex(std::clamp(hyperlink::pageIndex(current).value_or(0), 0, std::max(0, int(m_page->count()) - 1)));
    } else if (!current.isEmpty()) {
        m_address->setText(kind == hyperlink::Kind::Web ? current : hyperlink::displayText(current));
        m_address->selectAll();
    }
    updateState();
    m_address->setFocus();
    resize(std::max(sizeHint().width(), 520), sizeHint().height());
}

void LinkDialog::setKind(hyperlink::Kind kind)
{
    if (QAbstractButton* b = m_kinds->button(int(kind)))
        b->setChecked(true);
    m_stack->setCurrentWidget(kind == hyperlink::Kind::Page ? static_cast<QWidget*>(m_page) : m_address);
    switch (kind) {
    case hyperlink::Kind::Mail: m_address->setPlaceholderText(tr("name@beispiel.ch")); break;
    case hyperlink::Kind::Phone: m_address->setPlaceholderText(tr("+41 71 123 45 67")); break;
    default: m_address->setPlaceholderText(tr("www.beispiel.ch")); break;
    }
    // Schon Getipptes passt zu einer anderen Art: dann gleich jene (z. B. Mailadresse unter «Webseite»)
    updateState();
    if (kind == hyperlink::Kind::Page)
        m_page->setFocus();
    else
        m_address->setFocus();
}

hyperlink::Kind LinkDialog::currentKind() const
{
    return hyperlink::Kind(std::max(0, m_kinds->checkedId()));
}

QString LinkDialog::url() const
{
    if (m_remove)
        return {};
    const hyperlink::Kind kind = currentKind();
    if (kind == hyperlink::Kind::Page)
        return m_page->count() > 0 ? hyperlink::pageUrl(m_page->currentData().toInt()) : QString();
    QString found = hyperlink::normalized(m_address->text(), kind);
    // «info@x.ch» unter «Webseite» ist gemeint als Mail: die erkannte Art gewinnt, wenn die gewählte nicht passt
    if (const QString detected = hyperlink::normalized(m_address->text());
        !detected.isEmpty() && hyperlink::kind(detected) != kind && hyperlink::kind(detected) != hyperlink::Kind::Web)
        found = detected;
    return found;
}

bool LinkDialog::underline() const
{
    return m_underline && m_underline->isChecked();
}

void LinkDialog::updateState()
{
    const QString value = url();
    const bool empty = currentKind() != hyperlink::Kind::Page && m_address->text().trimmed().isEmpty();
    m_ok->setEnabled(!value.isEmpty());
    if (empty) {
        m_result->setText(tr("Geben Sie eine Adresse ein; «https://» ergänzt TANGENTA selbst."));
        m_result->setStyleSheet(theme::hintStyle());
    } else if (value.isEmpty()) {
        switch (currentKind()) {
        case hyperlink::Kind::Mail: m_result->setText(tr("Keine gültige Mailadresse.")); break;
        case hyperlink::Kind::Phone: m_result->setText(tr("Keine gültige Telefonnummer (Ziffern, Leerzeichen, + - / ( )).")); break;
        default: m_result->setText(tr("Keine gültige Webadresse.")); break;
        }
        m_result->setStyleSheet(QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Error)));
    } else {
        const hyperlink::Kind detected = hyperlink::kind(value);
        const QString what = detected == currentKind() ? QString() : QStringLiteral(" (%1)").arg(kindName(detected));
        const QString full = tr("Wird gespeichert als: %1").arg(value) + what;
        m_result->setText(m_result->fontMetrics().elidedText(full, Qt::ElideMiddle, std::max(m_stack->width(), 360)));
        m_result->setToolTip(full);
        m_result->setStyleSheet(QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Success)));
    }
}

// --- Alternativtext -------------------------------------------------------------------------------------------------

AltTextDialog::AltTextDialog(const QString& current, const QPixmap& preview, QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Alternativtext"));
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(20, 16, 20, 14);
    outer->setSpacing(12);
    outer->addWidget(header(QStringLiteral("alt-text"), tr("Alternativtext"),
                            tr("Beschreiben Sie in einem Satz, was das Bild zeigt. Bildschirmleser lesen ihn vor; in SVG und HTML "
                               "steht er beim Bild, im PDF als Beschreibung eines Links."),
                            this));
    auto* row = new QHBoxLayout;
    row->setSpacing(12);
    if (!preview.isNull()) {
        auto* picture = new QLabel(this);
        picture->setObjectName(QStringLiteral("altTextPreview"));
        picture->setPixmap(preview);
        picture->setAlignment(Qt::AlignCenter);
        picture->setFrameShape(QFrame::StyledPanel);
        picture->setMargin(6);
        picture->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);
        picture->setFixedWidth(std::max(preview.width() / std::max(1, int(preview.devicePixelRatio())), 120) + 14);
        row->addWidget(picture, 0, Qt::AlignTop);
    }
    auto* column = new QVBoxLayout;
    m_edit = new QPlainTextEdit(this);
    m_edit->setObjectName(QStringLiteral("altTextEdit"));
    m_edit->setPlaceholderText(tr("z. B. «Drei Kinder lachen auf einer Wiese vor dem Schulhaus»"));
    m_edit->setTabChangesFocus(true);
    m_edit->setPlainText(current);
    m_edit->setMinimumSize(340, 110);
    column->addWidget(m_edit, 1);
    m_count = new QLabel(this);
    m_count->setObjectName(QStringLiteral("altTextCount"));
    column->addWidget(m_count);
    auto* tip = new QLabel(tr("Reine Zierde (Linien, Hintergründe) braucht keinen Alternativtext."), this);
    tip->setWordWrap(true);
    tip->setStyleSheet(theme::hintStyle());
    column->addWidget(tip);
    row->addLayout(column, 1);
    outer->addLayout(row, 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    outer->addWidget(buttons);
    connect(m_edit, &QPlainTextEdit::textChanged, this, &AltTextDialog::updateCount);
    updateCount();
    m_edit->setFocus();
    m_edit->selectAll();
    resize(std::max(sizeHint().width(), 560), std::max(sizeHint().height(), 300));
}

QString AltTextDialog::text() const
{
    // Zeilenumbrüche werden Leerzeichen: Bildschirmleser und Attribute vertragen keine
    return m_edit->toPlainText().simplified();
}

void AltTextDialog::updateCount()
{
    const int n = int(text().size());
    m_count->setText(tr("%1 von etwa %2 Zeichen").arg(n).arg(kRecommended));
    m_count->setStyleSheet(n > kRecommended ? QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Warning)) : theme::hintStyle());
    if (n > kRecommended)
        m_count->setText(m_count->text() + QStringLiteral(" – ") + tr("kürzer ist besser"));
}

} // namespace vek
