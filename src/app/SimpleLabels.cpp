#include "SimpleLabels.h"

#include "LabelModel.h"

#include "LabelFill.h"
#include "LabelWidgets.h"
#include "Options.h"
#include "Theme.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

QString fmt(double v) { return labelNumber(v, 1); }

// Eine Zeile unter dem Namen des Bogens: wie viele Etiketten und wofür
QString perSheetText(const LabelStock& s) { return SimpleLabelDialog::tr("%1 je Bogen").arg(s.perSheet()); }

} // namespace

QVariantMap labelStockChangeOptions(const LabelStock& stock)
{
    QVariantMap map = labelStockToOptions(stock);
    map.insert(QStringLiteral("doc/label/labels"), 1);
    return map;
}

QVariantMap labelChoiceOptions(const LabelChoice& choice)
{
    QVariantMap map = labelStockChangeOptions(choice.stock);
    const LabelPurposeInfo& info = labelPurposeInfo(choice.purpose);
    map.insert(QStringLiteral("doc/label/purpose"), info.key);
    // Etikett für Etikett: «Nur dieses» bei Beschriftungen, Ordnerrücken, Gläser und Geschenke, Rund, Eigene; sonst «Alle»
    map.insert(QStringLiteral("doc/label/scope"), labelmodel::defaultScope(info.key));
    map.insert(QStringLiteral("doc/label/cur"), 0);
    // Absender: ein Etikett füllt den ganzen Bogen; sonst gehört zu jedem Zeile der Liste ein Etikett
    map.insert(QStringLiteral("doc/label/fill"), info.columns.isEmpty() && choice.purpose == LabelPurpose::Sender ? 1 : 0);
    map.insert(QStringLiteral("doc/label/start"), 1);
    map.insert(QStringLiteral("doc/label/used"), QString());
    if (!info.columns.isEmpty()) {
        labelfill::Table table = labelfill::Table::withColumns(info.columns);
        table.addRow(); // eine leere Zeile zum Anfangen
        map.insert(QStringLiteral("doc/label/table"), labelfill::toJson(table, labelfill::Settings()));
    } else {
        map.insert(QStringLiteral("doc/label/table"), QString());
    }
    return map;
}

LabelChoice labelChoiceFromOptions()
{
    const Options& o = Options::instance();
    LabelChoice c;
    if (o.integer(QStringLiteral("doc/label/labels")) != 1)
        return c;
    c.stock = labelStockFromOptions(o);
    c.purpose = labelPurposeFromKey(o.text(QStringLiteral("doc/label/purpose")));
    return c;
}

// --- Dialog ---------------------------------------------------------------------------------------------------------------

SimpleLabelDialog::SimpleLabelDialog(Mode mode, const LabelChoice& initial, QWidget* parent)
    : QDialog(parent), m_mode(mode), m_purpose(initial.purpose)
{
    setObjectName(QStringLiteral("simpleLabelDialog"));
    setWindowTitle(mode == Mode::Create ? tr("Etiketten") : tr("Etikettenbogen"));
    setProperty("helpTopic", QStringLiteral("simple-labels"));
    resize(940, 700);
    auto* outer = new QVBoxLayout(this);
    outer->setSpacing(10);
    QFont bold = font();
    bold.setBold(true);
    QFont big = font();
    big.setPointSizeF(big.pointSizeF() * 1.25);
    big.setBold(true);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName(QStringLiteral("simpleLabelPages"));
    outer->addWidget(m_pages, 1);

    // --- Schritt 1: wofür
    auto* purposePage = new QWidget(m_pages);
    auto* pv = new QVBoxLayout(purposePage);
    pv->setContentsMargins(0, 0, 0, 0);
    auto* question = new QLabel(tr("Wofür brauchen Sie Etiketten?"), purposePage);
    question->setObjectName(QStringLiteral("simpleLabelQuestion"));
    question->setFont(big);
    pv->addWidget(question);
    auto* grid = new QGridLayout;
    grid->setSpacing(12);
    pv->addLayout(grid);
    int index = 0;
    for (const LabelPurposeInfo& info : labelPurposes()) {
        auto* tile = new QToolButton(purposePage);
        tile->setObjectName(QStringLiteral("simpleLabelPurpose-%1").arg(info.key));
        tile->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        tile->setIconSize(QSize(150, 90));
        tile->setIcon(QIcon(labelPurposeIcon(info.id, QSize(150, 90), devicePixelRatioF())));
        tile->setText(info.title + QLatin1Char('\n') + info.text);
        tile->setToolTip(info.text);
        tile->setFixedSize(280, 150);
        tile->setCursor(Qt::PointingHandCursor);
        theme::bind(tile, [tile] {
            tile->setStyleSheet(theme::css(QStringLiteral(
                "QToolButton { font-size: 10pt; padding: 6px; color: @text; background: @panel; border: 1px solid @fieldBorder; border-radius: 6px; }"
                "QToolButton:hover { background: @hover; border-color: @hoverBorder; }")));
        });
        grid->addWidget(tile, index / 3, index % 3);
        m_purposeTiles << tile;
        const LabelPurpose id = info.id;
        connect(tile, &QToolButton::clicked, this, [this, id] { setPurpose(id); });
        ++index;
    }
    pv->addStretch(1);
    m_pages->addWidget(purposePage);

    // --- Schritt 2: welcher Bogen
    auto* sheetPage = new QWidget(m_pages);
    auto* sv = new QVBoxLayout(sheetPage);
    sv->setContentsMargins(0, 0, 0, 0);
    sv->setSpacing(8);
    m_stepTitle = new QLabel(sheetPage);
    m_stepTitle->setObjectName(QStringLiteral("simpleLabelStepTitle"));
    m_stepTitle->setFont(big);
    sv->addWidget(m_stepTitle);
    m_search = new QLineEdit(sheetPage);
    m_search->setObjectName(QStringLiteral("simpleLabelSearch"));
    m_search->setClearButtonEnabled(true);
    m_search->setPlaceholderText(tr("Nummer auf der Packung, z. B. 3474 oder L7160"));
    QFont searchFont = m_search->font();
    searchFont.setPointSizeF(searchFont.pointSizeF() * 1.15);
    m_search->setFont(searchFont);
    sv->addWidget(m_search);

    auto* middle = new QHBoxLayout;
    middle->setSpacing(18);
    sv->addLayout(middle, 1);
    auto* left = new QVBoxLayout;
    middle->addLayout(left, 3);
    m_tileHost = new QWidget(sheetPage);
    m_tileHost->setObjectName(QStringLiteral("simpleLabelTiles"));
    new QVBoxLayout(m_tileHost);
    m_tileHost->layout()->setContentsMargins(0, 0, 0, 0);
    left->addWidget(m_tileHost);
    m_all = new QToolButton(sheetPage);
    m_all->setObjectName(QStringLiteral("simpleLabelAll"));
    m_all->setCheckable(true);
    m_all->setArrowType(Qt::RightArrow);
    m_all->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_all->setAutoRaise(true);
    m_all->setText(tr("Alle Hersteller (%1 Bögen)").arg(labelStocks().size()));
    left->addWidget(m_all);
    m_catalog = new LabelCatalogWidget(sheetPage, false);
    m_catalog->setObjectName(QStringLiteral("simpleLabelCatalog"));
    m_catalog->tree()->setMinimumHeight(120);
    m_catalog->setVisible(false);
    left->addWidget(m_catalog, 1);
    left->addStretch(0);
    connect(m_all, &QToolButton::toggled, this, [this](bool on) {
        m_all->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
        m_catalog->setVisible(on);
    });
    connect(m_catalog, &LabelCatalogWidget::stockChosen, this, [this](const LabelStock& s) {
        for (const QList<QAbstractButton*>& tiles : {m_recentTiles, m_stockTiles})
            for (QAbstractButton* t : tiles) {
                const QSignalBlocker b(t);
                t->setAutoExclusive(false);
                t->setChecked(false);
                t->setAutoExclusive(true);
            }
        setStock(s);
    });
    connect(m_search, &QLineEdit::textChanged, this, &SimpleLabelDialog::applyFilter);

    auto* right = new QVBoxLayout;
    middle->addLayout(right, 2);
    m_preview = new LabelSheetPreview(sheetPage);
    m_preview->setObjectName(QStringLiteral("simpleLabelPreview"));
    m_preview->setMinimumSize(250, 340);
    right->addWidget(m_preview, 1);
    m_name = new QLabel(sheetPage);
    m_name->setObjectName(QStringLiteral("simpleLabelName"));
    m_name->setFont(bold);
    m_name->setWordWrap(true);
    m_name->setAlignment(Qt::AlignHCenter);
    right->addWidget(m_name);
    m_info = new QLabel(sheetPage);
    m_info->setObjectName(QStringLiteral("simpleLabelInfo"));
    m_info->setWordWrap(true);
    m_info->setAlignment(Qt::AlignHCenter);
    right->addWidget(m_info);
    m_pages->addWidget(sheetPage);

    // --- unten
    auto* bottom = new QHBoxLayout;
    m_back = new QPushButton(tr("‹ Zurück"), this);
    m_back->setObjectName(QStringLiteral("simpleLabelBack"));
    connect(m_back, &QPushButton::clicked, this, [this] { goToStep(0); });
    bottom->addWidget(m_back);
    bottom->addStretch(1);
    auto* box = new QDialogButtonBox(this);
    m_accept = box->addButton(mode == Mode::Create ? tr("Erstellen") : tr("Übernehmen"), QDialogButtonBox::AcceptRole);
    m_accept->setObjectName(QStringLiteral("simpleLabelAccept"));
    m_accept->setDefault(true);
    box->addButton(tr("Abbrechen"), QDialogButtonBox::RejectRole);
    connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    bottom->addWidget(box);
    outer->addLayout(bottom);

    if (mode == Mode::Edit || !initial.stock.label.isEmpty()) {
        m_purpose = initial.purpose;
        buildStockTiles();
        goToStep(1);
        if (!initial.stock.label.isEmpty()) {
            setStock(initial.stock);
            m_catalog->setCurrent(initial.stock.fullName());
        }
    } else {
        goToStep(0);
    }
}

int SimpleLabelDialog::step() const
{
    return m_pages->currentIndex();
}

void SimpleLabelDialog::goToStep(int step)
{
    m_pages->setCurrentIndex(step);
    m_back->setVisible(step == 1 && m_mode == Mode::Create);
    m_accept->setVisible(step == 1);
    if (step == 1) {
        const QString what = m_mode == Mode::Create ? labelPurposeInfo(m_purpose).title : QString();
        m_stepTitle->setText(what.isEmpty() ? tr("Welcher Bogen?") : tr("Welcher Bogen? (%1)").arg(what));
        showStock();
        m_search->setFocus();
    }
}

void SimpleLabelDialog::setPurpose(LabelPurpose purpose)
{
    m_purpose = purpose;
    buildStockTiles();
    goToStep(1);
}

QToolButton* SimpleLabelDialog::makeStockTile(const LabelStock& stock, const QString& title)
{
    auto* tile = new QToolButton(m_tileHost);
    tile->setCheckable(true);
    tile->setAutoRaise(false);
    tile->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    tile->setIcon(QIcon(QPixmap::fromImage(LabelSheetPreview::render(stock, QSize(60, 84)))));
    tile->setIconSize(QSize(60, 84));
    tile->setText(title + QLatin1Char('\n') + perSheetText(stock));
    tile->setToolTip(stock.fullName() + QLatin1Char('\n') + stock.summary());
    tile->setFixedSize(180, 142);
    tile->setCursor(Qt::PointingHandCursor);
    connect(tile, &QToolButton::clicked, this, [this, stock] { setStock(stock); });
    return tile;
}

void SimpleLabelDialog::buildStockTiles()
{
    // Die Kacheln neu aufbauen: zuletzt benutzte oben, darunter die passenden für den Zweck
    qDeleteAll(m_tileHost->findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly));
    delete m_tileHost->layout();
    m_recentTiles.clear();
    m_stockTiles.clear();
    m_tileStocks.clear();
    auto* column = new QVBoxLayout(m_tileHost);
    column->setContentsMargins(0, 0, 0, 0);
    column->setSpacing(6);
    QFont bold = font();
    bold.setBold(true);
    auto section = [&](const QString& title, const QList<LabelStock>& stocks, QList<QAbstractButton*>& into, const QString& name) {
        if (stocks.isEmpty())
            return;
        auto* head = new QLabel(title, m_tileHost);
        head->setFont(bold);
        head->setObjectName(name);
        column->addWidget(head);
        auto* grid = new QGridLayout;
        grid->setSpacing(8);
        column->addLayout(grid);
        int i = 0;
        for (const LabelStock& s : stocks) {
            QString label = s.name.section(QLatin1String(" ("), 0, 0);
            label = QStringLiteral("%1 × %2").arg(fmt(s.label.width()), fmt(s.label.height()));
            auto* tile = makeStockTile(s, label);
            tile->setObjectName(QStringLiteral("%1-%2").arg(name).arg(i));
            grid->addWidget(tile, i / 3, i % 3);
            grid->setColumnStretch(3, 1);
            into << tile;
            m_tileStocks << s;
            ++i;
        }
    };
    section(tr("Zuletzt benutzt"), m_mode == Mode::Create ? recentLabelStocks() : QList<LabelStock>(), m_recentTiles, QStringLiteral("simpleLabelRecent"));
    QList<LabelStock> fit = m_mode == Mode::Create ? labelStocksFor(m_purpose) : QList<LabelStock>();
    if (m_mode == Mode::Edit)
        fit = labelStocksFor(m_purpose == LabelPurpose::Custom ? LabelPurpose::Addresses : m_purpose);
    // Zweck ohne passenden Katalogbogen (oder «Eigene»): gängige Adressbögen als Anfang
    if (fit.size() < 3)
        for (const LabelStock& s : labelStocksFor(LabelPurpose::Addresses))
            if (fit.size() < 6)
                fit << s;
    const QString heading = m_mode == Mode::Edit ? tr("Häufige Bögen") : tr("Passend für «%1»").arg(labelPurposeInfo(m_purpose).title);
    section(heading, fit, m_stockTiles, QStringLiteral("simpleLabelFit"));
    column->addStretch(0);
}

void SimpleLabelDialog::setStock(const LabelStock& stock)
{
    m_stock = stock;
    m_hasStock = !stock.label.isEmpty();
    // Kachel hervorheben, wenn der Bogen eine der gezeigten ist
    for (int i = 0; i < m_tileStocks.size(); ++i) {
        const QList<QAbstractButton*> all = m_recentTiles + m_stockTiles;
        if (m_tileStocks[i].fullName() == stock.fullName() && i < all.size())
            all[i]->setChecked(true);
    }
    showStock();
}

void SimpleLabelDialog::showStock()
{
    m_preview->setStock(m_stock);
    m_name->setText(m_hasStock ? m_stock.fullName() : tr("Wählen Sie einen Bogen"));
    m_info->setText(m_hasStock ? (m_stock.description.isEmpty() ? QString() : m_stock.description + QLatin1Char('\n')) + m_stock.summary() : QString());
    m_accept->setEnabled(m_hasStock);
}

void SimpleLabelDialog::applyFilter(const QString& query)
{
    // Kacheln: nur die passenden; die Liste «Alle Hersteller» klappt bei einer Suche auf
    const QList<QAbstractButton*> all = m_recentTiles + m_stockTiles;
    for (int i = 0; i < all.size() && i < m_tileStocks.size(); ++i)
        all[i]->setVisible(query.trimmed().isEmpty() || labelMatchesQuery(m_tileStocks[i], query));
    m_catalog->setFilter(query);
    if (!query.trimmed().isEmpty() && !m_all->isChecked())
        m_all->setChecked(true);
}

LabelChoice SimpleLabelDialog::choice() const
{
    LabelChoice c;
    c.purpose = m_purpose;
    c.stock = m_stock;
    return c;
}

// --- Meine Adresse ----------------------------------------------------------------------------------------------------------

LabelMyAddressDialog::LabelMyAddressDialog(QWidget* parent) : QDialog(parent)
{
    setObjectName(QStringLiteral("labelMyAddressDialog"));
    setWindowTitle(tr("Meine Adresse"));
    auto* outer = new QVBoxLayout(this);
    auto* intro = new QLabel(tr("Wie lautet Ihre Absenderadresse? Sie steht dann auf allen Absenderetiketten."), this);
    intro->setWordWrap(true);
    outer->addWidget(intro);
    auto* form = new QFormLayout;
    m_name = new QLineEdit(this);
    m_name->setObjectName(QStringLiteral("labelMyAddressName"));
    m_name->setPlaceholderText(tr("Name oder Firma"));
    m_street = new QLineEdit(this);
    m_street->setObjectName(QStringLiteral("labelMyAddressStreet"));
    m_street->setPlaceholderText(tr("Strasse und Nummer"));
    m_zip = new QLineEdit(this);
    m_zip->setObjectName(QStringLiteral("labelMyAddressZip"));
    m_zip->setMaximumWidth(90);
    m_zip->setPlaceholderText(tr("PLZ"));
    m_town = new QLineEdit(this);
    m_town->setObjectName(QStringLiteral("labelMyAddressTown"));
    m_town->setPlaceholderText(tr("Ort"));
    form->addRow(tr("Name:"), m_name);
    form->addRow(tr("Strasse:"), m_street);
    auto* place = new QHBoxLayout;
    place->addWidget(m_zip);
    place->addWidget(m_town, 1);
    form->addRow(tr("PLZ und Ort:"), place);
    outer->addLayout(form);
    auto* keep = new QCheckBox(tr("Merken (zu ändern unter Optionen › Global › Meine Adresse)"), this);
    keep->setObjectName(QStringLiteral("labelMyAddressRemember"));
    keep->setChecked(true);
    m_remember = keep;
    outer->addWidget(keep);
    auto* box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    box->button(QDialogButtonBox::Ok)->setText(tr("Weiter"));
    box->button(QDialogButtonBox::Cancel)->setText(tr("Später"));
    connect(box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    outer->addWidget(box);
}

QStringList LabelMyAddressDialog::lines() const
{
    QStringList out;
    for (const QString& l : {m_name->text().trimmed(), m_street->text().trimmed(), (m_zip->text().trimmed() + QLatin1Char(' ') + m_town->text().trimmed()).trimmed()})
        if (!l.isEmpty())
            out << l;
    return out;
}

void LabelMyAddressDialog::remember() const
{
    if (m_remember->isChecked() && !lines().isEmpty())
        saveLabelMyAddress(m_name->text(), m_street->text(), m_zip->text(), m_town->text());
}

} // namespace vek
