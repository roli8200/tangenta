#include "CrossRefDialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

namespace vek {

CrossRefDialog::CrossRefDialog(const Document& doc, NodeId exclude, QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Querverweis"));
    setObjectName(QStringLiteral("crossRefDialog"));
    auto* layout = new QVBoxLayout(this);
    auto* hint = new QLabel(tr("Ziel des Verweises: Absätze mit einem Absatzstil (z. B. Überschriften). Seite und Text "
                               "bleiben aktuell, auch wenn sich das Ziel verschiebt."),
                            this);
    hint->setWordWrap(true);
    layout->addWidget(hint);
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("crossRefTargets"));
    for (const Document::PlacedParagraph& p : doc.placedParagraphs()) {
        if (p.object == exclude || p.text.isEmpty() || (p.style.isEmpty() && p.anchor.isEmpty()))
            continue;
        m_targets << p;
        const QString label = p.style.isEmpty() ? tr("S. %1 · %2").arg(p.page + 1).arg(p.text)
                                                : tr("S. %1 · %2 · %3").arg(p.page + 1).arg(p.style, p.text);
        m_list->addItem(label.left(120));
    }
    if (m_list->count() > 0)
        m_list->setCurrentRow(0);
    m_list->setMinimumHeight(180);
    layout->addWidget(m_list, 1);
    auto* form = new QFormLayout;
    m_form = new QComboBox(this);
    m_form->setObjectName(QStringLiteral("crossRefForm"));
    m_form->addItem(tr("siehe Seite 12"), int(Form::SeePage));
    m_form->addItem(tr("Seitenzahl: 12"), int(Form::Page));
    m_form->addItem(tr("Text des Ziels"), int(Form::Text));
    m_form->addItem(tr("«Text», Seite 12"), int(Form::TextAndPage));
    form->addRow(tr("Form:"), m_form);
    layout->addLayout(form);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setEnabled(m_list->count() > 0);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_list, &QListWidget::itemDoubleClicked, this, &QDialog::accept);
    layout->addWidget(buttons);
    resize(480, 420);
}

std::optional<Document::PlacedParagraph> CrossRefDialog::target() const
{
    const int row = m_list->currentRow();
    if (row < 0 || row >= m_targets.size())
        return std::nullopt;
    return m_targets[row];
}

CrossRefDialog::Form CrossRefDialog::form() const
{
    return Form(m_form->currentData().toInt());
}

} // namespace vek
