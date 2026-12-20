#include "LabelWidgets.h"

#include "ExpressionSpinBox.h"
#include "Options.h"
#include "Theme.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <cmath>

namespace vek {

namespace {

constexpr int kStockRole = Qt::UserRole;

QColor accent() { return QColor(0x2b, 0x5c, 0xd6); }

} // namespace

// --- Vorschau -------------------------------------------------------------------------------------

LabelSheetPreview::LabelSheetPreview(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(120, 160);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

void LabelSheetPreview::setStock(const LabelStock& stock)
{
    m_stock = stock;
    update();
}

void LabelSheetPreview::setUsedSlots(int count)
{
    m_used = count;
    update();
}

void LabelSheetPreview::setHighlight(int slot)
{
    m_highlight = slot;
    update();
}

QImage LabelSheetPreview::render(const LabelStock& stock, const QSize& size, int usedSlots, int highlight)
{
    QImage image(size, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QSizeF sheet = stock.sheet.isEmpty() ? QSizeF(210, 297) : stock.sheet;
    const double margin = 6;
    const double s = std::min((size.width() - 2 * margin - 4) / sheet.width(), (size.height() - 2 * margin - 4) / sheet.height());
    const QRectF paper(QPointF((size.width() - sheet.width() * s) / 2 - 1, (size.height() - sheet.height() * s) / 2 - 1), sheet * s);
    // Schatten und Papier (das Papier bleibt in beiden Farbschemata weiss, die Etiketten tragen die Farbe)
    p.fillRect(paper.translated(3, 3), theme::pick(QColor(0, 0, 0, 40), QColor(0, 0, 0, 120)));
    p.fillRect(paper, Qt::white);
    p.setPen(QPen(theme::pick(QColor(0x60, 0x60, 0x60), QColor(0x90, 0x90, 0x90)), 1));
    p.setBrush(Qt::NoBrush);
    p.drawRect(paper);
    if (stock.label.isEmpty())
        return image;
    const QPainterPath shape = stock.outline();
    const QTransform toPaper = QTransform().translate(paper.left(), paper.top()).scale(s, s);
    for (int i = 0; i < stock.perSheet(); ++i) {
        QPainterPath path = shape;
        path.translate(stock.labelOrigin(i));
        path = toPaper.map(path);
        const bool used = i < usedSlots;
        const bool lit = i == highlight;
        QColor fill = accent();
        fill.setAlpha(lit ? 150 : used ? 0 : 55);
        p.setPen(QPen(used ? QColor(0xb0, 0xb0, 0xb0) : accent(), lit ? 2 : 1, used ? Qt::DashLine : Qt::SolidLine));
        p.setBrush(used ? QBrush(QColor(0xe4, 0xe4, 0xe4)) : QBrush(fill));
        p.drawPath(path);
    }
    return image;
}

void LabelSheetPreview::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    const qreal dpr = devicePixelRatioF();
    QImage image = render(m_stock, size() * dpr, m_used, m_highlight);
    image.setDevicePixelRatio(dpr);
    p.drawImage(0, 0, image);
    if (!isEnabled())
        p.fillRect(rect(), theme::pick(QColor(255, 255, 255, 140), QColor(40, 40, 40, 140)));
}

// --- Katalog --------------------------------------------------------------------------------------

LabelCatalogWidget::LabelCatalogWidget(QWidget* parent, bool withSearch) : QWidget(parent)
{
    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(0, 0, 0, 0);
    if (withSearch) {
        m_search = new QLineEdit(this);
        m_search->setObjectName(QStringLiteral("labelSearch"));
        m_search->setClearButtonEnabled(true);
        m_search->setPlaceholderText(tr("Suchen: Hersteller, Nummer oder Grösse (L7160, 70 x 37, rund)"));
        l->addWidget(m_search);
        connect(m_search, &QLineEdit::textChanged, this, &LabelCatalogWidget::setFilter);
    }
    m_tree = new QTreeWidget(this);
    m_tree->setObjectName(QStringLiteral("labelTree"));
    m_tree->setHeaderLabel(tr("Etikettenarten"));
    m_tree->setMinimumHeight(200);
    m_tree->setUniformRowHeights(true);
    l->addWidget(m_tree, 1);
    connect(m_tree, &QTreeWidget::currentItemChanged, this, [this](QTreeWidgetItem* item) {
        if (m_quiet || !item || !item->data(0, kStockRole).isValid())
            return;
        m_currentName = stockOf(item).fullName();
        emit stockChosen(stockOf(item));
    });
    connect(m_tree, &QTreeWidget::itemActivated, this, [this](QTreeWidgetItem* item) {
        if (item && item->data(0, kStockRole).isValid())
            emit stockActivated(stockOf(item));
    });
    reload();
}

LabelStock LabelCatalogWidget::stockOf(QTreeWidgetItem* item) const
{
    return m_stocks.value(item->data(0, kStockRole).toInt());
}

void LabelCatalogWidget::reload()
{
    const QSignalBlocker block(m_tree);
    m_tree->clear();
    m_makers.clear();
    m_items.clear();
    m_stocks = customLabelStocks();
    m_stocks += labelStocks();
    QHash<QString, QTreeWidgetItem*> makers;
    m_tree->setUpdatesEnabled(false);
    for (int i = 0; i < m_stocks.size(); ++i) {
        const LabelStock& s = m_stocks[i];
        QTreeWidgetItem*& maker = makers[s.maker];
        if (!maker) {
            maker = new QTreeWidgetItem(m_tree, {s.maker});
            QFont f = maker->font(0);
            f.setBold(s.custom);
            maker->setFont(0, f);
            m_makers << maker;
        }
        auto* item = new QTreeWidgetItem(maker, {s.custom ? s.name : s.treeText()});
        item->setData(0, kStockRole, i);
        item->setToolTip(0, s.description.isEmpty() ? s.summary() : s.description + QStringLiteral("\n") + s.summary());
        m_items << item;
    }
    m_tree->setUpdatesEnabled(true);
    applyFilter();
    if (!m_currentName.isEmpty())
        setCurrent(m_currentName);
}

void LabelCatalogWidget::setFilter(const QString& query)
{
    m_query = query;
    applyFilter();
}

void LabelCatalogWidget::applyFilter()
{
    m_tree->setUpdatesEnabled(false);
    m_visible = 0;
    QHash<QTreeWidgetItem*, int> perMaker;
    for (QTreeWidgetItem* item : std::as_const(m_items)) {
        const bool match = labelMatchesQuery(m_stocks[item->data(0, kStockRole).toInt()], m_query);
        item->setHidden(!match);
        if (match) {
            ++m_visible;
            ++perMaker[item->parent()];
        }
    }
    const bool searching = !m_query.trimmed().isEmpty();
    const bool openAll = searching && m_visible <= 150;
    for (QTreeWidgetItem* maker : std::as_const(m_makers)) {
        const int n = perMaker.value(maker);
        maker->setHidden(n == 0);
        maker->setExpanded(openAll && n > 0);
    }
    if (!searching) {
        for (QTreeWidgetItem* maker : std::as_const(m_makers))
            maker->setExpanded(false);
        if (!m_currentName.isEmpty())
            setCurrent(m_currentName);
    }
    m_tree->setUpdatesEnabled(true);
}

void LabelCatalogWidget::setCurrent(const QString& fullName)
{
    m_currentName = fullName;
    for (QTreeWidgetItem* item : std::as_const(m_items)) {
        if (m_stocks[item->data(0, kStockRole).toInt()].fullName() != fullName)
            continue;
        const QSignalBlocker quiet(m_tree);
        if (item->isHidden()) {
            // Der gewählte Eintrag bleibt sichtbar, auch wenn er nicht zur Suche passt
            item->setHidden(false);
            item->parent()->setHidden(false);
        }
        item->parent()->setExpanded(true);
        m_tree->setCurrentItem(item);
        m_tree->scrollToItem(item, QAbstractItemView::PositionAtCenter);
        return;
    }
}

// --- Etikett anpassen -----------------------------------------------------------------------------

ExpressionSpinBox* LabelStockDialog::spin(double value, double max, int decimals, const QString& name)
{
    auto* sp = new ExpressionSpinBox(this);
    sp->setObjectName(name);
    sp->setRange(0, max);
    sp->setDecimals(decimals);
    sp->setSuffix(QStringLiteral(" mm"));
    sp->setValue(value);
    connect(sp, &QDoubleSpinBox::valueChanged, this, [this] { recalc(); });
    return sp;
}

LabelStockDialog::LabelStockDialog(const LabelStock& stock, QWidget* parent) : QDialog(parent), m_s(stock)
{
    setObjectName(QStringLiteral("labelDialog"));
    setWindowTitle(tr("Etikett anpassen"));
    setProperty("helpTopic", QStringLiteral("dlg-label-custom"));
    if (m_s.label.isEmpty())
        m_s.label = QSizeF(70, 37);
    auto* outer = new QVBoxLayout(this);
    auto* top = new QHBoxLayout;
    outer->addLayout(top, 1);
    m_form = new QFormLayout;
    top->addLayout(m_form, 1);

    // Bogen
    m_sheet = new QComboBox(this);
    m_sheet->setObjectName(QStringLiteral("labelSheet"));
    struct Named {
        const char* name;
        double w, h;
    };
    static const Named sheets[] = {{"A4", 210, 297}, {"Letter", 215.9, 279.4}, {"Legal", 215.9, 355.6}, {"A5", 148, 210}, {"A6", 105, 148}, {"A3", 297, 420}};
    int sheetIndex = -1;
    for (int i = 0; i < int(std::size(sheets)); ++i) {
        m_sheet->addItem(QString::fromLatin1(sheets[i].name) + QStringLiteral(" (%1 × %2 mm)").arg(labelNumber(sheets[i].w, 1), labelNumber(sheets[i].h, 1)), i);
        if (std::abs(sheets[i].w - m_s.sheet.width()) < 0.6 && std::abs(sheets[i].h - m_s.sheet.height()) < 0.6)
            sheetIndex = i;
    }
    m_sheet->addItem(tr("Eigene Grösse …"), -1);
    m_sheet->setCurrentIndex(sheetIndex >= 0 ? sheetIndex : m_sheet->count() - 1);
    m_form->addRow(tr("Bogen:"), m_sheet);
    m_sheetW = spin(m_s.sheet.width(), 2000, 1, QStringLiteral("labelSheetW"));
    m_sheetH = spin(m_s.sheet.height(), 2000, 1, QStringLiteral("labelSheetH"));
    m_form->addRow(tr("Bogenbreite:"), m_sheetW);
    m_form->addRow(tr("Bogenhöhe:"), m_sheetH);
    connect(m_sheet, &QComboBox::currentIndexChanged, this, [this](int) {
        const int i = m_sheet->currentData().toInt();
        if (i >= 0 && !m_busy) {
            m_busy = true;
            m_sheetW->setValue(sheets[i].w);
            m_sheetH->setValue(sheets[i].h);
            m_busy = false;
        }
        recalc();
    });

    // Form und Grösse
    m_shape = new QComboBox(this);
    m_shape->setObjectName(QStringLiteral("labelShape"));
    m_shape->addItems({tr("Rechteck"), tr("Rund"), tr("Oval"), tr("CD/DVD")});
    m_shape->setCurrentIndex(int(m_s.shape));
    m_form->addRow(tr("Form:"), m_shape);
    connect(m_shape, &QComboBox::currentIndexChanged, this, [this] { recalc(); });
    m_w = spin(m_s.label.width(), 1000, 3, QStringLiteral("labelW"));
    m_h = spin(m_s.label.height(), 1000, 3, QStringLiteral("labelH"));
    m_diameter = spin(m_s.shape == LabelShape::Disc && m_s.outer > 0 ? m_s.outer * 2 : m_s.label.width(), 1000, 3, QStringLiteral("labelDiameter"));
    m_hole = spin(m_s.hole * 2, 500, 3, QStringLiteral("labelHole"));
    m_corner = spin(m_s.corner, 100, 3, QStringLiteral("labelCorner"));
    m_form->addRow(tr("Etikettbreite:"), m_w);
    m_form->addRow(tr("Etiketthöhe:"), m_h);
    m_form->addRow(tr("Durchmesser:"), m_diameter);
    m_form->addRow(tr("Lochdurchmesser:"), m_hole);
    m_form->addRow(tr("Eckenradius:"), m_corner);

    // Raster
    m_cols = new QSpinBox(this);
    m_cols->setObjectName(QStringLiteral("labelCols"));
    m_rows = new QSpinBox(this);
    m_rows->setObjectName(QStringLiteral("labelRows"));
    m_cols->setRange(1, 50);
    m_rows->setRange(1, 100);
    m_cols->setValue(m_s.columns);
    m_rows->setValue(m_s.rows);
    m_form->addRow(tr("Spalten:"), m_cols);
    m_form->addRow(tr("Zeilen:"), m_rows);
    connect(m_cols, &QSpinBox::valueChanged, this, [this] { recalc(); });
    connect(m_rows, &QSpinBox::valueChanged, this, [this] { recalc(); });

    // Ränder und Abstände
    m_autoMargins = new QCheckBox(tr("Automatische Ränder (Raster zentriert)"), this);
    m_autoMargins->setObjectName(QStringLiteral("labelAutoMargins"));
    m_autoGap = new QCheckBox(tr("Automatischer Abstand"), this);
    m_autoGap->setObjectName(QStringLiteral("labelAutoGap"));
    m_equal = new QCheckBox(tr("Gleiche Ränder"), this);
    m_equal->setObjectName(QStringLiteral("labelEqual"));
    m_form->addRow(m_autoMargins);
    m_form->addRow(m_autoGap);
    m_form->addRow(m_equal);
    m_left = spin(m_s.left, 500, 3, QStringLiteral("labelLeft"));
    m_right = spin(0, 500, 3, QStringLiteral("labelRight"));
    m_top = spin(m_s.top, 500, 3, QStringLiteral("labelTop"));
    m_bottom = spin(0, 500, 3, QStringLiteral("labelBottom"));
    m_hGap = spin(m_s.hGap, 500, 3, QStringLiteral("labelHGap"));
    m_vGap = spin(m_s.vGap, 500, 3, QStringLiteral("labelVGap"));
    m_form->addRow(tr("Rand links:"), m_left);
    m_form->addRow(tr("Rand rechts:"), m_right);
    m_form->addRow(tr("Rand oben:"), m_top);
    m_form->addRow(tr("Rand unten:"), m_bottom);
    m_form->addRow(tr("Abstand waagrecht:"), m_hGap);
    m_form->addRow(tr("Abstand senkrecht:"), m_vGap);
    // Die drei Betriebsarten: von Hand (Ränder links/oben und Abstände), Abstand aus den Rändern, Ränder aus dem Abstand
    connect(m_autoMargins, &QCheckBox::toggled, this, [this](bool on) {
        if (on && !m_busy) {
            m_busy = true;
            m_autoGap->setChecked(false);
            m_equal->setChecked(false);
            m_busy = false;
        }
        recalc();
    });
    connect(m_autoGap, &QCheckBox::toggled, this, [this](bool on) {
        if (on && !m_busy) {
            m_busy = true;
            m_autoMargins->setChecked(false);
            m_busy = false;
        }
        if (!on && !m_busy) {
            m_busy = true;
            m_equal->setChecked(false);
            m_busy = false;
        }
        recalc();
    });
    connect(m_equal, &QCheckBox::toggled, this, [this](bool on) {
        if (on && !m_busy) {
            m_busy = true;
            m_autoGap->setChecked(true);
            m_autoMargins->setChecked(false);
            m_busy = false;
        }
        recalc();
    });
    if (!m_s.extra.isEmpty()) {
        auto* note = new QLabel(tr("Dieses Etikett hat %n weitere(n) Platz/Plätze ausserhalb des Rasters; sie bleiben erhalten.", nullptr, int(m_s.extra.size())), this);
        note->setWordWrap(true);
        m_form->addRow(note);
    }

    // Vorschau rechts
    auto* side = new QVBoxLayout;
    top->addLayout(side);
    m_preview = new LabelSheetPreview(this);
    m_preview->setObjectName(QStringLiteral("labelDialogPreview"));
    m_preview->setMinimumSize(210, 290);
    side->addWidget(m_preview, 1);

    m_problem = new QLabel(this);
    m_problem->setObjectName(QStringLiteral("labelProblem"));
    m_problem->setWordWrap(true);
    m_problem->setStyleSheet(QStringLiteral("color:#c0392b;"));
    outer->addWidget(m_problem);

    m_box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_box->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    m_save = m_box->addButton(tr("Als eigenes Etikett speichern …"), QDialogButtonBox::ActionRole);
    m_save->setObjectName(QStringLiteral("labelSaveCustom"));
    m_remove = m_box->addButton(tr("Löschen"), QDialogButtonBox::ActionRole);
    m_remove->setObjectName(QStringLiteral("labelRemoveCustom"));
    connect(m_box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_save, &QPushButton::clicked, this, &LabelStockDialog::saveCustom);
    connect(m_remove, &QPushButton::clicked, this, &LabelStockDialog::removeCustom);
    outer->addWidget(m_box);
    // Ränder: bei einem Etikett aus dem Katalog zeigt das Raster die Werte, die Anzeige rechnet rechts und unten aus
    m_autoGap->setChecked(false);
    recalc();
}

void LabelStockDialog::updateModeFields()
{
    const bool autoMargins = m_autoMargins->isChecked();
    const bool autoGap = m_autoGap->isChecked();
    const bool equal = m_equal->isChecked();
    m_left->setEnabled(!autoMargins);
    m_top->setEnabled(!autoMargins);
    m_right->setEnabled(autoGap && !equal && m_s.columns > 1);
    m_bottom->setEnabled(autoGap && !equal && m_s.rows > 1);
    m_hGap->setEnabled(!autoGap && m_s.columns > 1);
    m_vGap->setEnabled(!autoGap && m_s.rows > 1);
    m_equal->setEnabled(autoGap);
}

void LabelStockDialog::recalc()
{
    if (m_busy)
        return;
    m_busy = true;
    const QSizeF sheet(m_sheetW->value(), m_sheetH->value());
    m_sheetW->setEnabled(m_sheet->currentData().toInt() < 0);
    m_sheetH->setEnabled(m_sheet->currentData().toInt() < 0);
    m_s.sheet = sheet;
    m_s.shape = LabelShape(m_shape->currentIndex());
    const bool rect = m_s.shape == LabelShape::Rectangle, ellipse = m_s.shape == LabelShape::Ellipse;
    const bool circle = m_s.shape == LabelShape::Round || m_s.shape == LabelShape::Disc;
    m_form->setRowVisible(m_w, rect || ellipse);
    m_form->setRowVisible(m_h, rect || ellipse);
    m_form->setRowVisible(m_diameter, circle);
    m_form->setRowVisible(m_hole, m_s.shape == LabelShape::Disc);
    m_form->setRowVisible(m_corner, rect);
    if (circle) {
        const double d = m_diameter->value();
        // Ein seitlich beschnittenes CD-Etikett (Visitenkarten-CD) behält seine Rechteckmasse, bis der Durchmesser geändert wird
        const bool clipped = m_s.shape == LabelShape::Disc && m_s.outer > 0 && std::abs(m_s.outer * 2 - d) < 0.005
            && (m_s.label.width() < d - 0.01 || m_s.label.height() < d - 0.01);
        if (!clipped) {
            m_s.label = QSizeF(d, d);
            m_s.outer = m_s.shape == LabelShape::Disc ? d / 2 : 0;
        }
        m_s.hole = m_s.shape == LabelShape::Disc ? m_hole->value() / 2 : 0;
        m_s.corner = 0;
    } else {
        m_s.label = QSizeF(m_w->value(), m_h->value());
        m_s.corner = rect ? m_corner->value() : 0;
        m_s.outer = 0;
        m_s.hole = 0;
    }
    m_s.columns = m_cols->value();
    m_s.rows = m_rows->value();
    const double gridW = m_s.columns * m_s.label.width(), gridH = m_s.rows * m_s.label.height();
    const bool autoMargins = m_autoMargins->isChecked();
    const bool autoGap = m_autoGap->isChecked();
    const bool equal = m_equal->isChecked();
    auto axis = [&](double total, double cell, int count, ExpressionSpinBox* from, ExpressionSpinBox* to, ExpressionSpinBox* gap, double& start,
                    double& space) {
        double end = to->value();
        if (autoMargins) {
            space = count > 1 ? gap->value() : 0;
            start = (total - count * cell - (count - 1) * space) / 2;
            end = start;
        } else if (autoGap) {
            start = from->value();
            if (equal)
                end = start;
            space = count > 1 ? (total - start - end - count * cell) / (count - 1) : 0;
        } else {
            start = from->value();
            space = count > 1 ? gap->value() : 0;
            end = total - start - count * cell - (count - 1) * space;
        }
        if (count == 1 && !autoMargins)
            end = total - start - cell;
        from->setValue(std::max(0.0, start));
        to->setValue(std::max(0.0, end));
        gap->setValue(std::max(0.0, space));
        if (space < 0 || start < 0 || end < 0) {
            // Negative Werte meldet die Prüfung; hier bleiben sie im Modell
        }
    };
    double left = 0, top = 0, hGap = 0, vGap = 0;
    axis(sheet.width(), m_s.label.width(), m_s.columns, m_left, m_right, m_hGap, left, hGap);
    axis(sheet.height(), m_s.label.height(), m_s.rows, m_top, m_bottom, m_vGap, top, vGap);
    m_s.left = left;
    m_s.top = top;
    m_s.hGap = hGap;
    m_s.vGap = vGap;
    (void)gridW;
    (void)gridH;
    updateModeFields();
    m_preview->setStock(m_s);
    QString problem = m_s.problem();
    if (problem.isEmpty() && m_s.perSheet() < 1)
        problem = tr("Der Bogen braucht mindestens ein Etikett.");
    m_problem->setText(problem);
    m_box->button(QDialogButtonBox::Ok)->setEnabled(problem.isEmpty());
    m_save->setEnabled(problem.isEmpty());
    bool saved = false;
    for (const LabelStock& c : customLabelStocks())
        saved = saved || (m_s.custom && c.name == m_s.name);
    m_remove->setEnabled(saved);
    m_busy = false;
}

void LabelStockDialog::saveCustom()
{
    bool ok = false;
    const QString suggestion = m_s.custom ? m_s.name : tr("Mein Etikett");
    QString name = QInputDialog::getText(this, tr("Als eigenes Etikett speichern"), tr("Name des Etiketts:"), QLineEdit::Normal, suggestion, &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    m_s.custom = true;
    m_s.maker = customLabelMaker();
    m_s.name = name;
    m_s.description = tr("Eigenes Etikett");
    saveCustomLabelStock(m_s);
    m_customChanged = true;
    recalc();
}

void LabelStockDialog::removeCustom()
{
    removeCustomLabelStock(m_s.name);
    m_customChanged = true;
    m_s.custom = false;
    m_s.maker.clear();
    m_s.name = tr("Benutzerdefiniert");
    recalc();
}

// --- Seite in den Optionen ------------------------------------------------------------------------

LabelOptionsPanel::LabelOptionsPanel(const Getter& get, const Setter& set, QWidget* parent) : QWidget(parent), m_get(get), m_set(set)
{
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    m_body = new QWidget(this);
    outer->addWidget(m_body);
    auto* body = new QVBoxLayout(m_body);
    body->setContentsMargins(0, 0, 0, 0);

    m_stock = labelStockFromValues(m_get);
    m_catalog = new LabelCatalogWidget(m_body);
    auto* mid = new QHBoxLayout;
    mid->addWidget(m_catalog, 1);
    auto* side = new QVBoxLayout;
    m_preview = new LabelSheetPreview(m_body);
    m_preview->setObjectName(QStringLiteral("labelPreview"));
    m_preview->setFixedSize(190, 260);
    side->addWidget(m_preview);
    side->addStretch(1);
    mid->addLayout(side);
    body->addLayout(mid, 1);
    m_summary = new QLabel(m_body);
    m_summary->setObjectName(QStringLiteral("labelSummary"));
    m_summary->setWordWrap(true);
    body->addWidget(m_summary);
    auto* row = new QHBoxLayout;
    m_customize = new QPushButton(tr("Etikett anpassen …"), m_body);
    m_customize->setObjectName(QStringLiteral("labelCustomize"));
    row->addWidget(m_customize);
    row->addStretch(1);
    body->addLayout(row);

    auto* print = new QGroupBox(tr("Beim Drucken"), m_body);
    auto* form = new QFormLayout(print);
    m_start = new QSpinBox(print);
    m_start->setObjectName(QStringLiteral("labelStart"));
    m_start->setRange(1, std::max(1, m_stock.perSheet()));
    m_start->setValue(std::clamp(m_get(QStringLiteral("doc/label/start")).toInt(), 1, m_start->maximum()));
    m_start->setToolTip(tr("Für angebrochene Bögen: das erste Etikett, das bedruckt wird. Frühere Plätze bleiben leer."));
    form->addRow(tr("Beginnen bei Etikett Nr.:"), m_start);
    auto* fillRow = new QHBoxLayout;
    m_fill = new QComboBox(print);
    m_fill->setObjectName(QStringLiteral("labelFill"));
    m_fill->addItems({tr("belegt ein Etikett"), tr("füllt den ganzen Bogen"), tr("wird mehrfach gedruckt")});
    m_fill->setCurrentIndex(std::clamp(m_get(QStringLiteral("doc/label/fill")).toInt(), 0, 2));
    m_repeat = new QSpinBox(print);
    m_repeat->setObjectName(QStringLiteral("labelRepeat"));
    m_repeat->setRange(2, 999);
    m_repeat->setSuffix(tr(" mal"));
    m_repeat->setValue(std::clamp(m_get(QStringLiteral("doc/label/repeat")).toInt(), 2, 999));
    m_repeat->setVisible(m_fill->currentIndex() == 2);
    fillRow->addWidget(m_fill);
    fillRow->addWidget(m_repeat);
    fillRow->addStretch(1);
    form->addRow(tr("Jede Seite:"), fillRow);
    m_marks = new QCheckBox(tr("Etikettenränder mitdrucken (Probedruck auf Papier)"), print);
    m_marks->setObjectName(QStringLiteral("labelMarks"));
    m_marks->setChecked(m_get(QStringLiteral("doc/label/marks")).toBool());
    form->addRow(m_marks);
    body->addWidget(print);
    auto* credit = new QLabel(tr("Etikettendaten: gLabels-Vorlagendatenbank (MIT-Lizenz)"), m_body);
    QFont small = credit->font();
    small.setPointSizeF(small.pointSizeF() * 0.85);
    credit->setFont(small);
    credit->setEnabled(false);
    body->addWidget(credit);

    connect(m_start, &QSpinBox::valueChanged, this, [this](int v) {
        m_set(QStringLiteral("doc/label/start"), v);
        m_preview->setUsedSlots(v - 1);
    });
    connect(m_fill, &QComboBox::currentIndexChanged, this, [this](int i) {
        m_set(QStringLiteral("doc/label/fill"), i);
        m_repeat->setVisible(i == 2);
    });
    connect(m_repeat, &QSpinBox::valueChanged, this, [this](int v) { m_set(QStringLiteral("doc/label/repeat"), v); });
    connect(m_marks, &QCheckBox::toggled, this, [this](bool on) { m_set(QStringLiteral("doc/label/marks"), on); });
    connect(m_catalog, &LabelCatalogWidget::stockChosen, this, [this](const LabelStock& s) { choose(s, true); });
    connect(m_customize, &QPushButton::clicked, this, [this] {
        LabelStockDialog d(m_stock, this);
        if (d.exec() != QDialog::Accepted)
            return;
        if (d.customChanged())
            m_catalog->reload();
        LabelStock s = d.stock();
        if (s.name.isEmpty())
            s.name = tr("Benutzerdefiniert");
        choose(s, false);
        m_catalog->setCurrent(s.fullName());
    });
    m_catalog->setCurrent(m_stock.fullName());
    showStock();
}

void LabelOptionsPanel::setLabelMode(bool on)
{
    m_body->setEnabled(on);
}

void LabelOptionsPanel::choose(const LabelStock& stock, bool fromTree)
{
    Q_UNUSED(fromTree)
    m_stock = stock;
    store();
    showStock();
}

void LabelOptionsPanel::store()
{
    const QVariantMap map = labelStockToOptions(m_stock);
    for (auto it = map.constBegin(); it != map.constEnd(); ++it)
        m_set(it.key(), it.value());
}

void LabelOptionsPanel::showStock()
{
    m_preview->setStock(m_stock);
    m_start->setMaximum(std::max(1, m_stock.perSheet()));
    m_preview->setUsedSlots(m_start->value() - 1);
    QString text = m_stock.label.isEmpty() ? tr("Kein Etikett gewählt.") : m_stock.summary();
    if (const auto known = findLabelStock(m_stock.fullName()); known && !known->sameGeometry(m_stock))
        text += tr(" (angepasst)");
    if (!m_stock.description.isEmpty() && !m_stock.label.isEmpty())
        text = m_stock.description + QStringLiteral(" · ") + text;
    m_summary->setText(text);
}

} // namespace vek
