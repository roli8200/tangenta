// Diagramme (ROKA 15.12.2026): Datendialog «Diagrammdaten …», Vorschau und gemeinsame Bausteine
#include "ChartDialog.h"

#include "ColorDialog.h"
#include "Document.h"
#include "Editor.h"
#include "Icons.h"
#include "Language.h"
#include "Page.h"
#include "SpreadsheetImport.h"
#include "Theme.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QMimeData>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QSplitter>
#include <QTabWidget>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek {

namespace chartui {

QString kindIconName(chart::Kind kind)
{
    return QStringLiteral("chart-") + chart::kindId(kind);
}

QString kindCommandText(chart::Kind kind)
{
    switch (kind) {
    case chart::Kind::Column: return QObject::tr("Säulendiagramm");
    case chart::Kind::Bar: return QObject::tr("Balkendiagramm");
    case chart::Kind::Line: return QObject::tr("Liniendiagramm");
    case chart::Kind::Area: return QObject::tr("Flächendiagramm");
    case chart::Kind::Pie: return QObject::tr("Kreisdiagramm");
    case chart::Kind::Donut: return QObject::tr("Ringdiagramm");
    case chart::Kind::Progress: return QObject::tr("Fortschrittsanzeige");
    }
    return {};
}

QString kindActionName(chart::Kind kind)
{
    QString id = chart::kindId(kind);
    id[0] = id[0].toUpper();
    return QStringLiteral("insertChart") + id;
}

QList<SchemeChoice> colorSchemes(const Editor& editor)
{
    QList<SchemeChoice> out;
    const ci::Link link = editor.ciLink();
    if (const QList<Color> ci = link.colors(); !ci.isEmpty())
        out << SchemeChoice{QStringLiteral("ci"), QObject::tr("Hausfarben (CI «%1»)").arg(link.name), chart::seriesColorsFrom(ci, link.foreignColors)};
    if (const QList<Color> own = editor.document().paletteColors(); !own.isEmpty())
        out << SchemeChoice{QStringLiteral("document"), QObject::tr("Dokumentfarben"), chart::seriesColorsFrom(own, true)};
    for (const chart::Scheme& s : chart::schemes())
        out << SchemeChoice{s.id, s.label, s.colors};
    return out;
}

std::unique_ptr<ChartObject> newChart(const Editor& editor, chart::Kind kind)
{
    auto c = std::make_unique<ChartObject>();
    c->setKind(kind);
    c->setData(chart::sampleData(kind));
    const QSizeF page = editor.currentPage().size();
    // Grösse nach der Seite: etwa drei Fünftel der Breite, höchstens sieben Zehntel der Höhe
    QSizeF size;
    switch (kind) {
    case chart::Kind::Progress:
        size = QSizeF(1.0, 1.0) * std::min(page.width(), page.height()) * 0.34;
        break;
    case chart::Kind::Pie:
    case chart::Kind::Donut:
        size = QSizeF(page.width() * 0.56, page.width() * 0.56 * 0.6);
        break;
    default:
        size = QSizeF(page.width() * 0.62, page.width() * 0.62 * 0.62);
        break;
    }
    if (size.height() > page.height() * 0.7)
        size *= page.height() * 0.7 / size.height();
    size = size.expandedTo(QSizeF(20.0, 15.0));
    c->setSize(size);
    c->setFontSize(ChartObject::fontSizeFor(kind == chart::Kind::Progress ? size.width() * 1.6 : size.width()));
    c->setFontFamily(editor.textDefaults(TextObject::Kind::Paragraph).family);
    // Schriftfarbe: die des CI (Grundstil), sonst ein weiches Schwarz
    if (const std::optional<Color> ink = editor.newTextStyle().fill.representativeColor(); ink && !(ink->r == 0 && ink->g == 0 && ink->b == 0))
        c->setTextColor(*ink);
    // Farben: Hausfarben, sonst die eigenen Farben des Dokuments, sonst die geprüfte Standardreihe
    const QList<SchemeChoice> schemes = colorSchemes(editor);
    const SchemeChoice& first = schemes.first();
    if ((first.id == QLatin1String("ci") || first.id == QLatin1String("document")) && first.colors.size() >= 2) {
        c->setColors(first.colors);
        c->setColorScheme(first.id);
    }
    // Zahlen in der Sprache der Seite (mehrsprachige Dokumente), sonst der Oberfläche
    QString language = editor.document().languageOf(editor.currentPage());
    if (language.isEmpty())
        language = activeLanguage();
    c->setNumberLocaleName(language);
    switch (kind) {
    case chart::Kind::Column:
    case chart::Kind::Bar: c->setTitle(QObject::tr("Umsatz nach Quartal")); break;
    case chart::Kind::Line:
    case chart::Kind::Area: c->setTitle(QObject::tr("Besucher pro Monat")); break;
    case chart::Kind::Pie:
    case chart::Kind::Donut:
        c->setTitle(QObject::tr("Verkauf nach Kanal"));
        c->setLegend(ChartObject::Legend::Right);
        c->setValueLabels(true);
        break;
    case chart::Kind::Progress:
        c->setLegend(ChartObject::Legend::None);
        c->setHoleSize(80.0);
        break;
    }
    if (kind == chart::Kind::Area)
        c->setSmooth(true);
    return c;
}

QIcon kindIcon(chart::Kind kind, const QList<Color>& colors, const QSize& size)
{
    // Kleines Diagramm ohne Schrift: Schriftgrösse winzig und durchsichtig, so bleibt kein Platz für Beschriftungen
    ChartObject c;
    c.setKind(kind);
    chart::Data d = chart::sampleData(kind);
    if (kind == chart::Kind::Line || kind == chart::Kind::Area)
        for (chart::Series& s : d.series)
            s.values = s.values.mid(1, 4);
    if (kind == chart::Kind::Line || kind == chart::Kind::Area)
        d.categories = d.categories.mid(1, 4);
    c.setData(d);
    c.setColors(colors);
    c.setSize(QSizeF(size.width(), size.height()) / 4.0);
    c.setFontSize(2.0);
    c.setTextColor(Color(0, 0, 0, 0));
    c.setLegend(ChartObject::Legend::None);
    c.setValueLabels(false);
    c.setGrid(false);
    c.setCornerRadius(0.4);
    c.setLineWidth(0.5);
    c.setMarkers(false);
    c.setSmooth(kind == chart::Kind::Area);
    if (kind == chart::Kind::Progress)
        c.setHoleSize(70.0);
    if (kind == chart::Kind::Donut)
        c.setHoleSize(52.0);
    QIcon out;
    for (const qreal dpr : {1.0, 2.0}) {
        QPixmap pm(size * dpr);
        pm.setDevicePixelRatio(dpr);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        chart::paint(p, c, QTransform::fromScale(4.0, 4.0), false);
        p.end();
        out.addPixmap(pm);
    }
    return out;
}

QIcon colorsIcon(const QList<Color>& colors, const QSize& size)
{
    QPixmap pm(size);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const int n = std::max(1, int(std::min<qsizetype>(colors.size(), 6)));
    const double w = double(size.width()) / n;
    for (int i = 0; i < n; ++i) {
        QPainterPath cell;
        cell.addRoundedRect(QRectF(i * w + 0.5, 1.5, w - 1.0, size.height() - 3.0), 2.0, 2.0);
        p.fillPath(cell, colors.value(i).toQColor());
    }
    return QIcon(pm);
}

} // namespace chartui

// --- Vorschau ----------------------------------------------------------------------------------------------------------

ChartPreview::ChartPreview(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(300, 150);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setObjectName(QStringLiteral("chartPreview"));
}

void ChartPreview::setChart(const ChartObject* chart)
{
    m_chart = chart;
    update();
}

void ChartPreview::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), theme::color(theme::Ui::Panel));
    if (!m_chart)
        return;
    // Blatt mit Rand um das Diagramm, so gross wie möglich
    const QSizeF size = m_chart->size();
    const double margin = std::max(size.width(), size.height()) * 0.07;
    const QSizeF sheet = size + QSizeF(2 * margin, 2 * margin);
    const QRectF area = QRectF(rect()).adjusted(14, 14, -14, -14);
    const double scale = std::min(area.width() / sheet.width(), area.height() / sheet.height());
    const QRectF paper(area.center() - QPointF(sheet.width(), sheet.height()) * scale / 2.0, sheet * scale);
    for (int i = 4; i >= 1; --i) // weicher Schatten
        p.fillRect(paper.translated(0, i * 0.8).adjusted(-i * 0.5, -i * 0.3, i * 0.5, i * 0.6), QColor(0, 0, 0, 10));
    p.fillRect(paper, m_chart->background() ? m_chart->background()->toQColor() : QColor(Qt::white));
    const QTransform toDevice = QTransform::fromScale(scale, scale) * QTransform::fromTranslate(paper.left() + margin * scale, paper.top() + margin * scale);
    chart::paint(p, *m_chart, toDevice, false);
}

// --- Gitter ------------------------------------------------------------------------------------------------------------

ChartGrid::ChartGrid(QWidget* parent) : QTableWidget(parent)
{
    setObjectName(QStringLiteral("chartGrid"));
    horizontalHeader()->setDefaultSectionSize(92);
    horizontalHeader()->setMinimumSectionSize(48);
    verticalHeader()->setDefaultSectionSize(26);
    setSelectionMode(QAbstractItemView::ContiguousSelection);
    setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed | QAbstractItemView::AnyKeyPressed);
    setAlternatingRowColors(false);
}

void ChartGrid::keyPressEvent(QKeyEvent* event)
{
    if (event->matches(QKeySequence::Paste)) {
        if (onPaste)
            onPaste();
        return;
    }
    if (event->matches(QKeySequence::Copy)) {
        // Markierung als Text mit Tabulatoren (für Excel, Calc)
        const QList<QTableWidgetSelectionRange> ranges = selectedRanges();
        if (ranges.isEmpty())
            return;
        const QTableWidgetSelectionRange r = ranges.first();
        QStringList lines;
        for (int row = r.topRow(); row <= r.bottomRow(); ++row) {
            QStringList cells;
            for (int col = r.leftColumn(); col <= r.rightColumn(); ++col)
                cells << (item(row, col) ? item(row, col)->text() : QString());
            lines << cells.join(QLatin1Char('\t'));
        }
        QApplication::clipboard()->setText(lines.join(QLatin1Char('\n')));
        return;
    }
    if ((event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) && state() != QAbstractItemView::EditingState) {
        for (QTableWidgetItem* i : selectedItems())
            if (i->flags() & Qt::ItemIsEditable)
                i->setText(QString());
        if (onEdited)
            onEdited();
        return;
    }
    QTableWidget::keyPressEvent(event);
}

// --- Dialog ------------------------------------------------------------------------------------------------------------

namespace {

QWidget* sectionTitle(QWidget* parent, const QString& title)
{
    // Abschnittstitel wie in den übrigen Dialogen: fette Zeile mit feiner Linie
    auto* w = new QWidget(parent);
    auto* h = new QHBoxLayout(w);
    h->setContentsMargins(0, 2, 0, 0);
    h->setSpacing(8);
    auto* l = new QLabel(title, w);
    QFont f = l->font();
    f.setBold(true);
    l->setFont(f);
    auto* line = new QFrame(w);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Plain);
    line->setStyleSheet(QStringLiteral("color: palette(mid);"));
    h->addWidget(l);
    h->addWidget(line, 1);
    return w;
}

QDoubleSpinBox* numberBox(QWidget* parent, double lo, double hi, int decimals, const QString& suffix, const QString& name)
{
    auto* s = new QDoubleSpinBox(parent);
    s->setObjectName(name);
    s->setMinimumWidth(118); // Windows-11-Stil: Pfeile nebeneinander
    s->setRange(lo, hi);
    s->setDecimals(decimals);
    s->setSuffix(suffix);
    s->setLocale(uiLocale());
    s->setKeyboardTracking(false);
    return s;
}

QFormLayout* formIn(QWidget* w)
{
    auto* f = new QFormLayout(w);
    f->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    f->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    f->setHorizontalSpacing(12);
    f->setVerticalSpacing(9);
    f->setContentsMargins(12, 12, 12, 12);
    return f;
}

} // namespace

ChartDialog::ChartDialog(const Editor& editor, const ChartObject& initial, bool inserting, QWidget* parent)
    : QDialog(parent), m_editor(editor), m_chart(std::make_unique<ChartObject>()), m_inserting(inserting)
{
    setWindowTitle(inserting ? tr("Diagramm einfügen") : tr("Diagrammdaten bearbeiten"));
    m_chart->setSize(initial.size());
    m_chart->copyChartFrom(initial);
    m_sampleTitle = initial.title();
    resize(1040, 680);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    layout->setSpacing(12);

    // Art: Vorschaubilder nebeneinander
    auto* kindRow = new QHBoxLayout;
    kindRow->setSpacing(6);
    buildKinds(kindRow);
    kindRow->addStretch(1);
    layout->addLayout(kindRow);

    auto* split = new QSplitter(Qt::Horizontal, this);
    split->setChildrenCollapsible(false);
    split->addWidget(buildDataPanel());
    auto* right = new QWidget(split);
    auto* rightLayout = new QVBoxLayout(right);
    rightLayout->setContentsMargins(6, 0, 0, 0);
    rightLayout->setSpacing(10);
    rightLayout->addWidget(sectionTitle(right, tr("Vorschau")));
    m_preview = new ChartPreview(right);
    rightLayout->addWidget(m_preview, 3);
    auto* tabs = new QTabWidget(right);
    tabs->setObjectName(QStringLiteral("chartTabs"));
    // Seiten rollen, statt den Dialog zu strecken (er muss auf 1366 × 768 passen)
    auto scrolled = [tabs](QWidget* page) {
        auto* area = new QScrollArea(tabs);
        area->setFrameShape(QFrame::NoFrame);
        area->setWidgetResizable(true);
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->setWidget(page);
        return area;
    };
    tabs->addTab(scrolled(buildLookTab()), icon(QStringLiteral("chart-legend")), tr("Darstellung"));
    tabs->addTab(scrolled(buildColorTab()), icon(QStringLiteral("chart-colors")), tr("Farben und Schrift"));
    tabs->setMinimumHeight(230);
    tabs->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Ignored); // Höhe nach Anteil: die Vorschau bekommt mehr
    rightLayout->addWidget(tabs, 2);
    split->addWidget(right);
    split->setStretchFactor(0, 5);
    split->setStretchFactor(1, 6);
    layout->addWidget(split, 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(inserting ? tr("Einfügen") : tr("OK"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    loadGrid(m_chart->data());
    m_preview->setChart(m_chart.get());
    syncControls();
    refreshKindIcons();
    rebuildColorButtons();
    styleKindButtons();
    m_dataTouched = false;
}

void ChartDialog::styleKindButtons()
{
    // Kacheln der Arten: eigene Flächen für Maus und Auswahl in den Farben der Oberfläche, Schrift in der Textfarbe
    const QString sheet = QStringLiteral(
                              "QToolButton { border: 1px solid transparent; border-radius: 6px; padding: 4px 6px; color: palette(window-text); }"
                              "QToolButton:hover { background: %1; border-color: %2; }"
                              "QToolButton:checked { background: %3; border-color: %4; }")
                              .arg(theme::color(theme::Ui::Hover).name(), theme::color(theme::Ui::HoverBorder).name(),
                                   theme::color(theme::Ui::Checked).name(), theme::color(theme::Ui::CheckedBorder).name());
    for (QAbstractButton* b : m_kinds->buttons())
        b->setStyleSheet(sheet);
}

void ChartDialog::changeEvent(QEvent* event)
{
    QDialog::changeEvent(event);
    // Hell/dunkel umgeschaltet: Kopfzellen und Kacheln neu einfärben
    if (event->type() == QEvent::PaletteChange && m_grid && m_kinds) {
        const bool was = m_updating;
        m_updating = true;
        styleHeaderCells();
        m_updating = was;
        styleKindButtons();
    }
}

void ChartDialog::buildKinds(QLayout* into)
{
    m_kinds = new QButtonGroup(this);
    m_kinds->setExclusive(true);
    for (int k = 0; k < chart::kKindCount; ++k) {
        auto* b = new QToolButton(this);
        b->setObjectName(QStringLiteral("chartKind-") + chart::kindId(chart::Kind(k)));
        b->setText(chart::kindLabel(chart::Kind(k)));
        b->setToolTip(chartui::kindCommandText(chart::Kind(k)));
        b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        b->setIconSize(QSize(58, 40));
        b->setCheckable(true);
        b->setMinimumWidth(84);
        m_kinds->addButton(b, k);
        into->addWidget(b);
    }
    connect(m_kinds, &QButtonGroup::idClicked, this, [this](int k) { setKind(chart::Kind(k)); });
}

QWidget* ChartDialog::buildDataPanel()
{
    auto* panel = new QWidget(this);
    auto* v = new QVBoxLayout(panel);
    v->setContentsMargins(0, 0, 6, 0);
    v->setSpacing(8);
    v->addWidget(sectionTitle(panel, tr("Daten")));
    auto* bar = new QToolBar(panel);
    bar->setObjectName(QStringLiteral("chartDataBar"));
    bar->setIconSize(QSize(20, 20));
    bar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    auto add = [this, bar](const QString& iconName, const QString& text, const QString& name, auto fn) {
        QAction* a = bar->addAction(icon(iconName), text, this, fn);
        a->setObjectName(name);
        a->setToolTip(text);
        return a;
    };
    add(QStringLiteral("table-insert-row-below"), tr("Kategorie (Zeile) hinzufügen"), QStringLiteral("chartAddRow"), [this] { addRow(); });
    add(QStringLiteral("table-delete-row"), tr("Markierte Zeilen entfernen"), QStringLiteral("chartRemoveRows"), [this] { removeRows(); });
    bar->addSeparator();
    add(QStringLiteral("table-insert-col-right"), tr("Reihe (Spalte) hinzufügen"), QStringLiteral("chartAddSeries"), [this] { addSeries(); });
    add(QStringLiteral("table-delete-col"), tr("Markierte Reihen entfernen"), QStringLiteral("chartRemoveSeries"), [this] { removeSeries(); });
    bar->addSeparator();
    add(QStringLiteral("edit-paste"), tr("Tabelle aus der Zwischenablage übernehmen (Excel, LibreOffice Calc)"), QStringLiteral("chartPaste"),
        [this] { pasteFromClipboard(true); });
    add(QStringLiteral("doc-import"), tr("Tabelle importieren (CSV, Excel, Calc) …"), QStringLiteral("chartImport"), [this] {
        const QString path = QFileDialog::getOpenFileName(this, tr("Tabelle importieren"), QString(),
                                                          tr("Tabellen (*.csv *.tsv *.txt *.xlsx *.ods);;Alle Dateien (*)"));
        if (path.isEmpty())
            return;
        QString error;
        if (!importFile(path, &error))
            QMessageBox::warning(this, tr("Tabelle importieren"), error);
    });
    v->addWidget(bar);
    m_grid = new ChartGrid(panel);
    m_grid->onPaste = [this] { pasteFromClipboard(false); };
    m_grid->onEdited = [this] { gridEdited(); };
    connect(m_grid, &QTableWidget::itemChanged, this, [this] {
        if (!m_updating)
            gridEdited();
    });
    v->addWidget(m_grid, 1);
    m_gridInfo = new QLabel(panel);
    m_gridInfo->setObjectName(QStringLiteral("chartGridInfo"));
    m_gridInfo->setWordWrap(true);
    m_gridInfo->setEnabled(false);
    v->addWidget(m_gridInfo);
    return panel;
}

QWidget* ChartDialog::buildLookTab()
{
    auto* page = new QWidget(this);
    m_lookForm = formIn(page);
    m_title = new QLineEdit(page);
    m_title->setObjectName(QStringLiteral("chartTitle"));
    m_title->setMinimumWidth(340);
    m_title->setPlaceholderText(tr("ohne Titel"));
    m_lookForm->addRow(tr("Titel:"), m_title);
    connect(m_title, &QLineEdit::textEdited, this, [this](const QString& t) {
        m_chart->setTitle(t);
        changed();
    });
    m_legend = new QComboBox(page);
    m_legend->setObjectName(QStringLiteral("chartLegend"));
    m_legend->setMinimumWidth(150);
    m_legend->addItems({tr("Keine"), tr("Oben"), tr("Rechts"), tr("Unten")});
    m_lookForm->addRow(tr("Legende:"), m_legend);
    connect(m_legend, &QComboBox::activated, this, [this](int i) {
        m_chart->setLegend(ChartObject::Legend(i));
        changed();
    });

    auto* checks = new QWidget(page);
    auto* cg = new QGridLayout(checks);
    cg->setContentsMargins(0, 0, 0, 0);
    cg->setHorizontalSpacing(18);
    cg->setVerticalSpacing(6);
    auto check = [this, checks](const QString& text, const QString& name, auto setter) {
        auto* c = new QCheckBox(text, checks);
        c->setObjectName(name);
        connect(c, &QCheckBox::toggled, this, [this, setter](bool on) {
            if (m_updating)
                return;
            (m_chart.get()->*setter)(on);
            changed();
        });
        return c;
    };
    m_labels = check(tr("Werte anzeigen"), QStringLiteral("chartValueLabels"), &ChartObject::setValueLabels);
    m_gridLines = check(tr("Gitternetzlinien"), QStringLiteral("chartGridLines"), &ChartObject::setGrid);
    m_stacked = check(tr("Gestapelt"), QStringLiteral("chartStacked"), &ChartObject::setStacked);
    m_smooth = check(tr("Geglättet"), QStringLiteral("chartSmooth"), &ChartObject::setSmooth);
    m_markers = check(tr("Punkte zeigen"), QStringLiteral("chartMarkers"), &ChartObject::setMarkers);
    cg->addWidget(m_labels, 0, 0);
    cg->addWidget(m_gridLines, 0, 1);
    cg->addWidget(m_stacked, 1, 0);
    cg->addWidget(m_smooth, 1, 1);
    cg->addWidget(m_markers, 2, 0);
    m_lookForm->addRow(tr("Anzeigen:"), checks);

    // Zahlen: Einheit und Nachkommastellen
    auto* numbers = new QWidget(page);
    auto* nh = new QHBoxLayout(numbers);
    nh->setContentsMargins(0, 0, 0, 0);
    nh->setSpacing(8);
    m_unit = new QComboBox(numbers);
    m_unit->setObjectName(QStringLiteral("chartUnit"));
    m_unit->setEditable(true);
    m_unit->setInsertPolicy(QComboBox::NoInsert);
    m_unit->addItems({QString(), QStringLiteral("%"), QStringLiteral("CHF"), QStringLiteral("€"), QStringLiteral("$"), QStringLiteral("kg"),
                      QStringLiteral("km"), QStringLiteral("h")});
    m_unit->setMinimumContentsLength(5);
    m_unit->lineEdit()->setPlaceholderText(tr("keine"));
    m_unit->setToolTip(tr("Einheit der Werte, z. B. %, CHF oder kg"));
    nh->addWidget(m_unit);
    nh->addWidget(new QLabel(tr("Nachkommastellen:"), numbers));
    m_decimals = new QSpinBox(numbers);
    m_decimals->setObjectName(QStringLiteral("chartDecimals"));
    m_decimals->setRange(-1, 4);
    m_decimals->setSpecialValueText(tr("Automatisch"));
    m_decimals->setMinimumWidth(118);
    nh->addWidget(m_decimals);
    nh->addStretch(1);
    m_lookForm->addRow(tr("Einheit:"), numbers);
    connect(m_unit, &QComboBox::currentTextChanged, this, [this](const QString& t) {
        if (m_updating)
            return;
        m_chart->setUnit(t.trimmed());
        changed();
    });
    connect(m_decimals, &QSpinBox::valueChanged, this, [this](int v) {
        if (m_updating)
            return;
        m_chart->setDecimals(v);
        changed();
    });

    m_start = numberBox(page, 0.0, 359.0, 0, QStringLiteral(" °"), QStringLiteral("chartStartAngle"));
    m_lookForm->addRow(tr("Startwinkel:"), m_start);
    connect(m_start, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setStartAngle(v);
        changed();
    });
    m_hole = numberBox(page, 0.0, 95.0, 0, QStringLiteral(" %"), QStringLiteral("chartHoleSize"));
    m_lookForm->addRow(tr("Lochgrösse:"), m_hole);
    connect(m_hole, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setHoleSize(v);
        changed();
    });
    m_maximum = numberBox(page, 0.001, 1.0e12, 2, QString(), QStringLiteral("chartMaximum"));
    m_maximum->setToolTip(tr("Der Wert in der Tabelle ist so viel von diesem Maximum (100 = Prozent)"));
    m_lookForm->addRow(tr("Maximum:"), m_maximum);
    connect(m_maximum, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setMaximum(v);
        changed();
    });
    // 3D (ROKA 19.12.2026): Schalter mit Tiefe und Neigung in einer Zeile, darunter die Form der Säulen
    auto* d3 = new QWidget(page);
    auto* dh = new QHBoxLayout(d3);
    dh->setContentsMargins(0, 0, 0, 0);
    dh->setSpacing(8);
    m_threeD = new QCheckBox(tr("3D-Darstellung"), d3);
    m_threeD->setObjectName(QStringLiteral("chart3D"));
    dh->addWidget(m_threeD);
    dh->addSpacing(10);
    m_depthLabel = new QLabel(tr("Tiefe:"), d3);
    dh->addWidget(m_depthLabel);
    m_depth = numberBox(d3, 5.0, 100.0, 0, QStringLiteral(" %"), QStringLiteral("chartDepth"));
    m_depth->setToolTip(tr("50 % = Säulen so tief wie breit"));
    dh->addWidget(m_depth);
    m_tiltLabel = new QLabel(tr("Neigung:"), d3);
    dh->addWidget(m_tiltLabel);
    m_tilt = numberBox(d3, 10.0, 80.0, 0, QStringLiteral(" °"), QStringLiteral("chartTilt"));
    m_tilt->setToolTip(tr("Wie stark man von oben auf das Diagramm sieht"));
    dh->addWidget(m_tilt);
    dh->addStretch(1);
    m_lookForm->addRow(tr("3D:"), d3);
    connect(m_threeD, &QCheckBox::toggled, this, [this](bool on) {
        if (m_updating)
            return;
        m_chart->setThreeD(on);
        syncControls();
        changed();
    });
    connect(m_depth, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setDepth(v);
        changed();
    });
    connect(m_tilt, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setTilt(v);
        changed();
    });
    m_bodyShape = new QComboBox(page);
    m_bodyShape->setObjectName(QStringLiteral("chartBodyShape"));
    m_bodyShape->setMinimumWidth(150);
    m_bodyShape->addItems({tr("Quader"), tr("Zylinder"), tr("Kegel"), tr("Pyramide")});
    m_lookForm->addRow(tr("Körperform:"), m_bodyShape);
    connect(m_bodyShape, &QComboBox::activated, this, [this](int i) {
        m_chart->setBodyShape(ChartObject::BodyShape(i));
        changed();
    });
    // Kreis und Ring: Stücke herausziehen (alle oder eines)
    auto* ex = new QWidget(page);
    auto* eh = new QHBoxLayout(ex);
    eh->setContentsMargins(0, 0, 0, 0);
    eh->setSpacing(8);
    m_explode = numberBox(ex, 0.0, 40.0, 0, QStringLiteral(" %"), QStringLiteral("chartExplode"));
    m_explode->setToolTip(tr("Abstand der herausgezogenen Stücke in Prozent des Radius"));
    eh->addWidget(m_explode);
    m_explodeSlice = new QComboBox(ex);
    m_explodeSlice->setObjectName(QStringLiteral("chartExplodeSlice"));
    m_explodeSlice->setMinimumWidth(150);
    eh->addWidget(m_explodeSlice);
    eh->addStretch(1);
    m_lookForm->addRow(tr("Herausziehen:"), ex);
    connect(m_explode, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setExplode(v);
        syncControls();
        changed();
    });
    connect(m_explodeSlice, &QComboBox::activated, this, [this](int i) {
        m_chart->setExplodeSlice(i - 1);
        changed();
    });

    m_progressStyle = new QComboBox(page);
    m_progressStyle->setObjectName(QStringLiteral("chartProgressStyle"));
    m_progressStyle->setMinimumWidth(150);
    m_progressStyle->addItems({tr("Ring"), tr("Balken")});
    m_lookForm->addRow(tr("Darstellung:"), m_progressStyle);
    connect(m_progressStyle, &QComboBox::activated, this, [this](int i) {
        m_chart->setProgressStyle(i == 1 ? ChartObject::ProgressStyle::Bar : ChartObject::ProgressStyle::Ring);
        changed();
    });
    return page;
}

QWidget* ChartDialog::buildColorTab()
{
    auto* page = new QWidget(this);
    m_colorForm = formIn(page);
    m_scheme = new QComboBox(page);
    m_scheme->setObjectName(QStringLiteral("chartScheme"));
    m_scheme->setMinimumWidth(300);
    m_scheme->setIconSize(QSize(72, 14));
    for (const chartui::SchemeChoice& s : chartui::colorSchemes(m_editor))
        m_scheme->addItem(chartui::colorsIcon(s.colors, QSize(72, 14)), s.label, s.id);
    m_scheme->addItem(tr("Eigene Farben"), QString());
    m_colorForm->addRow(tr("Farbreihe:"), m_scheme);
    connect(m_scheme, &QComboBox::activated, this, [this](int i) {
        const QString id = m_scheme->itemData(i).toString();
        for (const chartui::SchemeChoice& s : chartui::colorSchemes(m_editor))
            if (s.id == id) {
                m_chart->setColors(s.colors);
                m_chart->setColorScheme(id);
            }
        rebuildColorButtons();
        refreshKindIcons();
        changed();
    });
    m_colorBox = new QWidget(page);
    m_colorGrid = new QGridLayout(m_colorBox);
    m_colorGrid->setContentsMargins(0, 0, 0, 0);
    m_colorGrid->setHorizontalSpacing(10);
    m_colorGrid->setVerticalSpacing(4);
    m_colorForm->addRow(tr("Je Reihe:"), m_colorBox);

    m_textColor = new ColorButton(tr("Schriftfarbe"), page);
    m_textColor->setObjectName(QStringLiteral("chartTextColor"));
    m_colorForm->addRow(tr("Schrift:"), m_textColor);
    connect(m_textColor, &ColorButton::colorChanged, this, [this](const Color& c) {
        m_chart->setTextColor(c);
        changed();
    });
    auto* bg = new QWidget(page);
    auto* bh = new QHBoxLayout(bg);
    bh->setContentsMargins(0, 0, 0, 0);
    m_backgroundOn = new QCheckBox(tr("Fläche hinter dem Diagramm"), bg);
    m_backgroundOn->setObjectName(QStringLiteral("chartBackgroundOn"));
    m_background = new ColorButton(tr("Hintergrund des Diagramms"), bg);
    m_background->setObjectName(QStringLiteral("chartBackground"));
    bh->addWidget(m_backgroundOn);
    bh->addWidget(m_background);
    bh->addStretch(1);
    m_colorForm->addRow(tr("Hintergrund:"), bg);
    connect(m_backgroundOn, &QCheckBox::toggled, this, [this](bool on) {
        if (m_updating)
            return;
        m_chart->setBackground(on ? std::optional<Color>(m_background->color()) : std::nullopt);
        changed();
    });
    connect(m_background, &ColorButton::colorChanged, this, [this](const Color& c) {
        m_chart->setBackground(c);
        changed();
    });
    m_fontSize = numberBox(page, 2.0, 400.0, 1, QStringLiteral(" pt"), QStringLiteral("chartFontSize"));
    m_colorForm->addRow(tr("Schriftgrösse:"), m_fontSize);
    connect(m_fontSize, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setFontSize(v);
        changed();
    });
    m_corner = numberBox(page, 0.0, 50.0, 1, QStringLiteral(" mm"), QStringLiteral("chartCornerRadius"));
    m_colorForm->addRow(tr("Ecken der Säulen:"), m_corner);
    connect(m_corner, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setCornerRadius(v);
        changed();
    });
    m_lineWidth = numberBox(page, 0.05, 10.0, 2, QStringLiteral(" mm"), QStringLiteral("chartLineWidth"));
    m_colorForm->addRow(tr("Linienstärke:"), m_lineWidth);
    connect(m_lineWidth, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        if (m_updating)
            return;
        m_chart->setLineWidth(v);
        changed();
    });
    return page;
}

void ChartDialog::styleHeaderCells()
{
    // Kopfzeile (Reihennamen) und Kopfspalte (Kategorien) abgesetzt wie in einer Tabellenkalkulation
    const QColor tint = theme::pick(QColor(0xee, 0xf2, 0xf7), QColor(0x34, 0x3a, 0x42));
    QFont bold = m_grid->font();
    bold.setBold(true);
    for (int r = 0; r < m_grid->rowCount(); ++r)
        for (int c = 0; c < m_grid->columnCount(); ++c) {
            QTableWidgetItem* i = m_grid->item(r, c);
            if (!i) {
                i = new QTableWidgetItem;
                m_grid->setItem(r, c, i);
            }
            const bool head = r == 0 || c == 0;
            i->setBackground(head ? QBrush(tint) : QBrush());
            i->setFont(head ? bold : m_grid->font());
            i->setTextAlignment(c == 0 || r == 0 ? (Qt::AlignLeft | Qt::AlignVCenter) : (Qt::AlignRight | Qt::AlignVCenter));
            if (r == 0 && c == 0) {
                i->setFlags(Qt::ItemIsEnabled);
                i->setText(QString());
                i->setToolTip(tr("Erste Zeile: Namen der Reihen; erste Spalte: Kategorien"));
            }
        }
    QStringList heads{tr("Kategorie")};
    for (int c = 1; c < m_grid->columnCount(); ++c)
        heads << tr("Reihe %1").arg(c);
    m_grid->setHorizontalHeaderLabels(heads);
    QStringList rows{tr("Name")};
    for (int r = 1; r < m_grid->rowCount(); ++r)
        rows << QString::number(r);
    m_grid->setVerticalHeaderLabels(rows);
}

void ChartDialog::loadGrid(const chart::Data& data)
{
    m_updating = true;
    const QList<QStringList> rows = chart::toRows(data, uiLocale());
    m_grid->clear();
    m_grid->setRowCount(int(rows.size()));
    m_grid->setColumnCount(std::max(2, int(rows.first().size())));
    for (int r = 0; r < rows.size(); ++r)
        for (int c = 0; c < m_grid->columnCount(); ++c)
            m_grid->setItem(r, c, new QTableWidgetItem(rows[r].value(c)));
    styleHeaderCells();
    m_grid->setColumnWidth(0, 120);
    m_grid->scrollToTop();
    m_grid->horizontalScrollBar()->setValue(0);
    m_grid->setCurrentCell(rows.size() > 1 ? 1 : 0, m_grid->columnCount() > 1 ? 1 : 0);
    m_updating = false;
    m_dataTouched = true;
    gridEdited();
}

chart::Data ChartDialog::gridData() const
{
    chart::Data d;
    const QLocale locale = uiLocale();
    auto text = [this](int r, int c) { return m_grid->item(r, c) ? m_grid->item(r, c)->text().trimmed() : QString(); };
    // Zeilen am Ende, die ganz leer sind, zählen nicht
    int rows = m_grid->rowCount();
    while (rows > 1) {
        bool empty = true;
        for (int c = 0; c < m_grid->columnCount() && empty; ++c)
            empty = text(rows - 1, c).isEmpty();
        if (!empty)
            break;
        --rows;
    }
    for (int r = 1; r < rows; ++r)
        d.categories << text(r, 0);
    for (int c = 1; c < m_grid->columnCount(); ++c) {
        chart::Series s;
        s.name = text(0, c);
        bool any = !s.name.isEmpty();
        for (int r = 1; r < rows; ++r) {
            const std::optional<double> v = chart::parseNumber(text(r, c), locale);
            s.values << v.value_or(chart::empty());
            any = any || !text(r, c).isEmpty();
        }
        if (any)
            d.series << s;
    }
    d.normalize();
    return d;
}

void ChartDialog::setGridData(const chart::Data& data)
{
    loadGrid(data);
}

void ChartDialog::gridEdited()
{
    if (m_updating)
        return;
    m_dataTouched = true;
    const chart::Data d = gridData();
    m_chart->setData(d);
    // Zellen, die keine Zahl sind, rot markieren
    m_updating = true;
    int invalid = 0;
    for (int r = 1; r < m_grid->rowCount(); ++r)
        for (int c = 1; c < m_grid->columnCount(); ++c)
            if (QTableWidgetItem* i = m_grid->item(r, c)) {
                const bool bad = !i->text().trimmed().isEmpty() && !chart::parseNumber(i->text(), uiLocale());
                i->setForeground(bad ? QBrush(QColor(0xc6, 0x28, 0x28)) : QBrush());
                invalid += bad ? 1 : 0;
            }
    m_updating = false;
    QString info = tr("%1 Kategorien, %2 Reihen").arg(d.categoryCount()).arg(d.seriesCount());
    if (invalid > 0)
        info += QStringLiteral(" · ") + tr("%n Zelle(n) ohne Zahl (rot) bleiben leer", nullptr, invalid);
    else
        info += QStringLiteral(" · ") + tr("Tabellen aus Excel oder LibreOffice Calc mit Strg+V einfügen");
    m_gridInfo->setText(info);
    rebuildColorButtons();
    changed();
}

void ChartDialog::addRow()
{
    if (m_grid->rowCount() > chart::kMaxCategories)
        return;
    m_updating = true;
    const int row = m_grid->rowCount();
    m_grid->insertRow(row);
    for (int c = 0; c < m_grid->columnCount(); ++c)
        m_grid->setItem(row, c, new QTableWidgetItem(c == 0 ? tr("Neu %1").arg(row) : QString()));
    styleHeaderCells();
    m_updating = false;
    m_grid->setCurrentCell(row, 0);
    gridEdited();
}

void ChartDialog::removeRows()
{
    QList<int> rows;
    for (const QTableWidgetSelectionRange& r : m_grid->selectedRanges())
        for (int i = r.topRow(); i <= r.bottomRow(); ++i)
            if (i > 0 && !rows.contains(i))
                rows << i;
    if (rows.isEmpty() && m_grid->currentRow() > 0)
        rows << m_grid->currentRow();
    std::sort(rows.begin(), rows.end(), std::greater<>());
    m_updating = true;
    for (int r : std::as_const(rows))
        if (m_grid->rowCount() > 2)
            m_grid->removeRow(r);
    styleHeaderCells();
    m_updating = false;
    gridEdited();
}

void ChartDialog::addSeries()
{
    if (m_grid->columnCount() > chart::kMaxSeries)
        return;
    m_updating = true;
    const int col = m_grid->columnCount();
    m_grid->insertColumn(col);
    for (int r = 0; r < m_grid->rowCount(); ++r)
        m_grid->setItem(r, col, new QTableWidgetItem(r == 0 ? tr("Reihe %1").arg(col) : QString()));
    styleHeaderCells();
    m_updating = false;
    m_grid->setCurrentCell(1, col);
    gridEdited();
}

void ChartDialog::removeSeries()
{
    QList<int> cols;
    for (const QTableWidgetSelectionRange& r : m_grid->selectedRanges())
        for (int i = r.leftColumn(); i <= r.rightColumn(); ++i)
            if (i > 0 && !cols.contains(i))
                cols << i;
    if (cols.isEmpty() && m_grid->currentColumn() > 0)
        cols << m_grid->currentColumn();
    std::sort(cols.begin(), cols.end(), std::greater<>());
    m_updating = true;
    for (int c : std::as_const(cols))
        if (m_grid->columnCount() > 2)
            m_grid->removeColumn(c);
    styleHeaderCells();
    m_updating = false;
    gridEdited();
}

void ChartDialog::pasteRows(const QList<QStringList>& rows, bool replace)
{
    if (rows.isEmpty())
        return;
    if (replace) {
        const chart::Data d = chart::fromRows(rows, uiLocale());
        if (d.seriesCount() == 0)
            return;
        loadGrid(d);
        return;
    }
    // Ab der aktuellen Zelle wie in einer Tabellenkalkulation, die Tabelle wächst mit (bis zu den Grenzen)
    const int top = std::max(0, m_grid->currentRow()), left = std::max(0, m_grid->currentColumn());
    m_updating = true;
    for (int r = 0; r < rows.size(); ++r) {
        const int row = top + r;
        if (row > chart::kMaxCategories)
            break;
        while (m_grid->rowCount() <= row)
            m_grid->insertRow(m_grid->rowCount());
        for (int c = 0; c < rows[r].size(); ++c) {
            const int col = left + c;
            if (col > chart::kMaxSeries)
                break;
            while (m_grid->columnCount() <= col)
                m_grid->insertColumn(m_grid->columnCount());
            if (row == 0 && col == 0)
                continue;
            if (!m_grid->item(row, col))
                m_grid->setItem(row, col, new QTableWidgetItem);
            m_grid->item(row, col)->setText(rows[r][c].trimmed());
        }
    }
    styleHeaderCells();
    m_updating = false;
    gridEdited();
}

void ChartDialog::pasteFromClipboard(bool replace)
{
    const QMimeData* mime = QApplication::clipboard()->mimeData();
    if (!mime || !mime->hasText())
        return;
    QString text = mime->text();
    // Eine einzelne Zeile ohne Tabulator, aber mit Semikolon oder Komma: wie CSV
    const sheet::Data d = text.contains(QLatin1Char('\t')) || !(text.contains(QLatin1Char(';'))) ? sheet::readTsv(text)
                                                                                                   : sheet::readCsv(text.toUtf8());
    pasteRows(d.rows, replace || (m_grid->currentRow() <= 0 && m_grid->currentColumn() <= 0));
}

bool ChartDialog::importFile(const QString& path, QString* error)
{
    const sheet::Data d = sheet::read(path);
    if (!d.error.isEmpty() || d.rows.isEmpty()) {
        if (error)
            *error = d.error.isEmpty() ? tr("In «%1» steht keine Tabelle.").arg(QFileInfo(path).fileName()) : d.error;
        return false;
    }
    const chart::Data data = chart::fromRows(d.rows, uiLocale());
    if (data.seriesCount() == 0) {
        if (error)
            *error = tr("In «%1» stehen keine Zahlen.").arg(QFileInfo(path).fileName());
        return false;
    }
    loadGrid(data);
    return true;
}

void ChartDialog::setKind(chart::Kind kind)
{
    const chart::Kind before = m_chart->kind();
    if (before == kind)
        return;
    m_chart->setPropertyValue(QStringLiteral("chartKind"), int(kind)); // mit den Vorgaben je Art (Werte am Kreis …)
    if (m_inserting && !m_dataTouched) {
        const std::unique_ptr<ChartObject> sample = chartui::newChart(m_editor, kind);
        m_chart->setData(sample->data());
        if (m_chart->title() == m_sampleTitle) {
            m_chart->setTitle(sample->title());
            m_sampleTitle = sample->title();
        }
        m_chart->setSmooth(sample->smooth());
        m_chart->setHoleSize(sample->holeSize());
        loadGrid(m_chart->data());
        m_dataTouched = false;
    }
    if (kind == chart::Kind::Pie || kind == chart::Kind::Donut) {
        if (m_chart->legend() == ChartObject::Legend::Top)
            m_chart->setLegend(ChartObject::Legend::Right);
    } else if (chart::isCartesian(kind) && !chart::isCartesian(before) && m_chart->legend() == ChartObject::Legend::Right) {
        m_chart->setLegend(ChartObject::Legend::Top);
    }
    if (QAbstractButton* b = m_kinds->button(int(kind)); b && !b->isChecked())
        b->setChecked(true);
    syncControls();
    rebuildColorButtons();
    changed();
}

void ChartDialog::syncControls()
{
    m_updating = true;
    const ChartObject& c = *m_chart;
    const chart::Kind kind = c.kind();
    if (QAbstractButton* b = m_kinds->button(int(kind)))
        b->setChecked(true);
    m_title->setText(c.title());
    m_legend->setCurrentIndex(int(c.legend()));
    m_labels->setChecked(c.valueLabels());
    m_gridLines->setChecked(c.grid());
    m_stacked->setChecked(c.stacked());
    m_smooth->setChecked(c.smooth());
    m_markers->setChecked(c.markers());
    m_unit->setCurrentText(c.unit());
    m_decimals->setValue(c.decimals());
    m_start->setValue(c.startAngle());
    m_hole->setValue(c.holeSize());
    m_maximum->setValue(c.maximum());
    m_progressStyle->setCurrentIndex(c.progressStyle() == ChartObject::ProgressStyle::Bar ? 1 : 0);
    m_threeD->setChecked(c.threeD());
    m_depth->setValue(c.depth());
    m_tilt->setValue(c.tilt());
    m_bodyShape->setCurrentIndex(int(c.bodyShape()));
    m_explode->setValue(c.explode());
    {
        QStringList slices{tr("Alle Stücke")};
        for (int i = 0; i < c.data().categoryCount(); ++i)
            slices << (c.data().categories[i].isEmpty() ? tr("Stück %1").arg(i + 1) : c.data().categories[i]);
        QStringList now;
        for (int i = 0; i < m_explodeSlice->count(); ++i)
            now << m_explodeSlice->itemText(i);
        if (now != slices) {
            m_explodeSlice->clear();
            m_explodeSlice->addItems(slices);
        }
        m_explodeSlice->setCurrentIndex(std::clamp(c.explodeSlice() + 1, 0, int(slices.size()) - 1));
    }
    m_textColor->setColor(c.textColor());
    m_backgroundOn->setChecked(c.background().has_value());
    m_background->setColor(c.background().value_or(Color(0xf4, 0xf6, 0xf8)));
    m_fontSize->setValue(c.fontSize());
    m_corner->setValue(c.cornerRadius());
    m_lineWidth->setValue(c.lineWidth());
    const int scheme = m_scheme->findData(c.colorScheme());
    m_scheme->setCurrentIndex(scheme >= 0 ? scheme : m_scheme->count() - 1);
    // Nur was zur Art passt
    const bool cartesian = chart::isCartesian(kind);
    const bool round = kind == chart::Kind::Pie || kind == chart::Kind::Donut;
    const bool progress = kind == chart::Kind::Progress;
    m_lookForm->setRowVisible(m_legend, !progress);
    m_labels->setVisible(!progress);
    m_gridLines->setVisible(cartesian);
    m_stacked->setVisible(chart::canStack(kind));
    m_smooth->setVisible(kind == chart::Kind::Line || kind == chart::Kind::Area);
    m_markers->setVisible(kind == chart::Kind::Line);
    m_lookForm->setRowVisible(m_start, round);
    m_lookForm->setRowVisible(m_hole, kind == chart::Kind::Donut || (progress && c.progressStyle() == ChartObject::ProgressStyle::Ring));
    m_lookForm->setRowVisible(m_maximum, progress);
    m_lookForm->setRowVisible(m_progressStyle, progress);
    m_lookForm->setRowVisible(m_threeD->parentWidget(), !progress);
    for (QWidget* w : {static_cast<QWidget*>(m_depthLabel), static_cast<QWidget*>(m_depth), static_cast<QWidget*>(m_tiltLabel),
                       static_cast<QWidget*>(m_tilt)})
        w->setEnabled(c.threeD());
    m_lookForm->setRowVisible(m_bodyShape, c.threeD() && (kind == chart::Kind::Column || kind == chart::Kind::Bar));
    m_lookForm->setRowVisible(m_explode->parentWidget(), round);
    m_explodeSlice->setEnabled(c.explode() > 0.0);
    m_colorForm->setRowVisible(m_corner, kind == chart::Kind::Column || kind == chart::Kind::Bar);
    m_colorForm->setRowVisible(m_lineWidth, kind == chart::Kind::Line || kind == chart::Kind::Area);
    m_updating = false;
}

void ChartDialog::refreshKindIcons()
{
    for (int k = 0; k < chart::kKindCount; ++k)
        if (QAbstractButton* b = m_kinds->button(k))
            b->setIcon(chartui::kindIcon(chart::Kind(k), m_chart->colors(), QSize(58, 40)));
}

void ChartDialog::rebuildColorButtons()
{
    if (!m_colorGrid)
        return;
    while (QLayoutItem* item = m_colorGrid->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide(); // bis deleteLater greift, läge der alte Knopf sonst sichtbar über den neuen
            w->deleteLater();
        }
        delete item;
    }
    const int slotCount = std::min(m_chart->colorSlots(), 12);
    const int columns = 2;
    for (int i = 0; i < slotCount; ++i) {
        auto* button = new ColorButton(tr("Farbe von «%1»").arg(m_chart->colorSlotName(i)), m_colorBox);
        button->setObjectName(QStringLiteral("chartColor%1").arg(i));
        button->setColor(m_chart->color(i));
        auto* name = new QLabel(m_chart->colorSlotName(i).isEmpty() ? tr("Reihe %1").arg(i + 1) : m_chart->colorSlotName(i), m_colorBox);
        name->setMinimumWidth(60);
        m_colorGrid->addWidget(button, i / columns, (i % columns) * 2);
        m_colorGrid->addWidget(name, i / columns, (i % columns) * 2 + 1);
        connect(button, &ColorButton::colorChanged, this, [this, i](const Color& c) {
            m_chart->setColor(i, c);
            const int custom = m_scheme->count() - 1;
            m_scheme->setCurrentIndex(custom);
            refreshKindIcons();
            changed();
        });
    }
    m_colorGrid->setColumnStretch(columns * 2 - 1, 1);
    if (QLabel* label = qobject_cast<QLabel*>(m_colorForm->labelForField(m_colorBox)))
        label->setText(m_chart->kind() == chart::Kind::Pie || m_chart->kind() == chart::Kind::Donut ? tr("Je Kategorie:") : tr("Je Reihe:"));
}

void ChartDialog::changed()
{
    m_preview->update();
}

void ChartDialog::applyTo(ChartObject& target) const
{
    target.copyChartFrom(*m_chart);
}

} // namespace vek
