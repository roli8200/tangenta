#include "TocDialog.h"

#include "TableOfContents.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>

namespace vek {

TocDialog::TocDialog(const QStringList& paragraphStyles, const QJsonObject& current, QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("Inhaltsverzeichnis"));
    setObjectName(QStringLiteral("tocDialog"));
    const toc::Settings now = current.isEmpty() ? toc::Settings{} : toc::Settings::fromJson(current);
    auto* layout = new QVBoxLayout(this);
    auto* hint = new QLabel(tr("Absätze mit den angehakten Absatzstilen werden Einträge, in der Reihenfolge der Seiten. Die "
                               "Seitenzahlen bleiben aktuell; nach Änderungen an den Überschriften «Layout > "
                               "Inhaltsverzeichnisse aktualisieren»."),
                            this);
    hint->setWordWrap(true);
    layout->addWidget(hint);
    m_styles = new QTableWidget(int(paragraphStyles.size()), 2, this);
    m_styles->setObjectName(QStringLiteral("tocStyles"));
    m_styles->setHorizontalHeaderLabels({tr("Absatzstil"), tr("Ebene", "Gliederungsebene im Inhaltsverzeichnis, nicht Zeichenebene")});
    m_styles->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_styles->verticalHeader()->hide();
    for (int i = 0; i < paragraphStyles.size(); ++i) {
        auto* item = new QTableWidgetItem(paragraphStyles[i]);
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
        const int level = now.levelOf(paragraphStyles[i]);
        // ohne gespeicherte Auswahl: Stile, die nach Überschrift klingen, vorschlagen (Stilnamen in allen Sprachen der
        // Oberfläche: de, en, fr, it, es, pt, zh)
        static const QStringList headingWords{QStringLiteral("berschrift"), QStringLiteral("Heading"), QStringLiteral("Kapitel"),
                                              QStringLiteral("Titel"),      QStringLiteral("Chapter"), QStringLiteral("Title"),
                                              QStringLiteral("Titre"),      QStringLiteral("Chapitre"), QStringLiteral("Titolo"),
                                              QStringLiteral("Capitolo"),   QStringLiteral("Título"), QStringLiteral("Titulo"),
                                              QStringLiteral("Capítulo"),   QStringLiteral("Encabezado"), QStringLiteral("标题"),
                                              QStringLiteral("章")};
        bool sounds = false;
        for (const QString& w : headingWords)
            sounds = sounds || paragraphStyles[i].contains(w, Qt::CaseInsensitive);
        const bool suggest = current.isEmpty() && sounds;
        item->setCheckState(level > 0 || suggest ? Qt::Checked : Qt::Unchecked);
        m_styles->setItem(i, 0, item);
        auto* spin = new QSpinBox(m_styles);
        spin->setRange(1, 4);
        int guess = 1;
        for (QChar c : paragraphStyles[i])
            if (c.isDigit())
                guess = std::clamp(c.digitValue(), 1, 4);
        spin->setValue(level > 0 ? level : guess);
        m_styles->setCellWidget(i, 1, spin);
    }
    m_styles->setMinimumHeight(160);
    layout->addWidget(m_styles, 1);
    auto* form = new QFormLayout;
    m_title = new QLineEdit(current.isEmpty() ? tr("Inhalt") : now.title, this);
    m_title->setObjectName(QStringLiteral("tocTitle"));
    form->addRow(tr("Titel:", "Überschrift über dem Inhaltsverzeichnis"), m_title);
    m_leader = new QComboBox(this);
    m_leader->setObjectName(QStringLiteral("tocLeader"));
    m_leader->addItem(tr("Punkte ……"), QStringLiteral("."));
    m_leader->addItem(tr("Linie ____"), QStringLiteral("_"));
    m_leader->addItem(tr("Striche – – –"), QStringLiteral("-"));
    m_leader->addItem(tr("Keine"), QString());
    m_leader->setCurrentIndex(std::max(0, m_leader->findData(now.leader)));
    form->addRow(tr("Füllzeichen:"), m_leader);
    m_pages = new QCheckBox(tr("Seitenzahlen rechtsbündig"), this);
    m_pages->setChecked(now.pageNumbers);
    form->addRow(m_pages);
    layout->addLayout(form);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
    resize(460, 440);
}

QJsonObject TocDialog::settings() const
{
    toc::Settings s;
    for (int i = 0; i < m_styles->rowCount(); ++i) {
        const QTableWidgetItem* item = m_styles->item(i, 0);
        const auto* spin = qobject_cast<QSpinBox*>(m_styles->cellWidget(i, 1));
        if (item && item->checkState() == Qt::Checked)
            s.levels << toc::Level{item->text(), spin ? spin->value() : 1};
    }
    s.title = m_title->text().trimmed();
    s.leader = m_leader->currentData().toString();
    s.pageNumbers = m_pages->isChecked();
    return s.toJson();
}

} // namespace vek
