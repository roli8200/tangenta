#include "SimpleColumnsDialog.h"

#include "Document.h"
#include "Editor.h"
#include "Language.h"
#include "Options.h"
#include "Theme.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QVBoxLayout>

#include <algorithm>

namespace vek {

namespace {

// Vorschau: die Seite mit Rand und Spalten
class ColumnsPreview final : public QWidget {
public:
    ColumnsPreview(const SimpleColumnsDialog& dialog, const QSizeF& page, QWidget* parent)
        : QWidget(parent), m_dialog(dialog), m_page(page)
    {
        setObjectName(QStringLiteral("simpleColumnsPreview"));
        setMinimumSize(170, 200);
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        if (m_page.width() <= 0 || m_page.height() <= 0)
            return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF area = QRectF(rect()).adjusted(10, 10, -10, -10);
        const double scale = std::min(area.width() / m_page.width(), area.height() / m_page.height());
        const QSizeF size = m_page * scale;
        const QRectF paper(area.center().x() - size.width() / 2, area.center().y() - size.height() / 2, size.width(), size.height());
        p.fillRect(paper.translated(2, 2), theme::color(theme::Ui::PageShadow));
        p.fillRect(paper, Qt::white);
        p.setPen(QPen(theme::color(theme::Ui::PageBorder), 1));
        p.drawRect(paper);
        // Spalten als zarte Flächen, die Hilfslinien darüber
        const double margin = m_dialog.margin(), gutter = m_dialog.gutter();
        const int columns = m_dialog.columns();
        const double inner = m_page.width() - 2 * margin;
        const double column = (inner - (columns - 1) * gutter) / std::max(1, columns);
        if (column > 0 && m_page.height() > 2 * margin)
            for (int i = 0; i < columns; ++i) {
                const double x = margin + i * (column + gutter);
                p.fillRect(QRectF(paper.left() + x * scale, paper.top() + margin * scale, column * scale, (m_page.height() - 2 * margin) * scale),
                           QColor(0x3d, 0x9b, 0x5c, 36));
            }
        QPen pen(QColor(Options::instance().text(QStringLiteral("doc/guides/presetColor"))), 1, Qt::DashLine);
        p.setPen(pen);
        for (const Guide& g : m_dialog.guides()) {
            if (g.isVertical()) {
                const double x = paper.left() + g.anchor.x() * scale;
                p.drawLine(QPointF(x, paper.top()), QPointF(x, paper.bottom()));
            } else if (g.isHorizontal()) {
                const double y = paper.top() + g.anchor.y() * scale;
                p.drawLine(QPointF(paper.left(), y), QPointF(paper.right(), y));
            }
        }
    }

private:
    const SimpleColumnsDialog& m_dialog;
    QSizeF m_page;
};

QList<Guide> withoutPresets(const QList<Guide>& guides)
{
    QList<Guide> out;
    for (const Guide& g : guides)
        if (!g.preset)
            out << g;
    return out;
}

} // namespace

SimpleColumnsDialog::SimpleColumnsDialog(const QSizeF& pageSize, QWidget* parent)
    : QDialog(parent), m_page(pageSize)
{
    setWindowTitle(tr("Spalten und Ränder"));
    setLocale(uiLocale()); // Zahlen wie in den Anzeigen (Deutsch mit Komma)
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 14, 16, 14);
    auto* intro = new QLabel(tr("Hilfslinien für einen Rand rundum und gleich breite Spalten. Sie erscheinen nur am Bildschirm, nie im "
                                "Druck, und helfen, Text und Bilder sauber auszurichten."),
                             this);
    intro->setWordWrap(true);
    theme::bind(intro, [intro] { intro->setStyleSheet(theme::hintStyle()); });
    layout->addWidget(intro);
    layout->addSpacing(6);
    auto* row = new QHBoxLayout;
    row->setSpacing(24);
    auto* form = new QFormLayout;
    form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    form->setVerticalSpacing(10);
    m_margin = new QDoubleSpinBox(this);
    m_margin->setObjectName(QStringLiteral("simpleColumnsMargin"));
    m_margin->setRange(0, 200);
    m_margin->setDecimals(1);
    m_margin->setSingleStep(1);
    m_margin->setSuffix(QStringLiteral(" mm"));
    m_columns = new QSpinBox(this);
    m_columns->setObjectName(QStringLiteral("simpleColumnsCount"));
    m_columns->setRange(1, 12);
    m_gutter = new QDoubleSpinBox(this);
    m_gutter->setObjectName(QStringLiteral("simpleColumnsGutter"));
    m_gutter->setRange(0, 100);
    m_gutter->setDecimals(1);
    m_gutter->setSingleStep(0.5);
    m_gutter->setSuffix(QStringLiteral(" mm"));
    form->addRow(tr("Rand:"), m_margin);
    form->addRow(tr("Spalten:"), m_columns);
    form->addRow(tr("Abstand zwischen den Spalten:"), m_gutter);
    m_allPages = new QCheckBox(tr("Auf allen Seiten"), this);
    m_allPages->setObjectName(QStringLiteral("simpleColumnsAllPages"));
    form->addRow(QString(), m_allPages);
    auto* fields = new QVBoxLayout;
    fields->addLayout(form);
    fields->addStretch(1);
    row->addLayout(fields, 1);
    m_preview = new ColumnsPreview(*this, m_page, this);
    row->addWidget(m_preview);
    layout->addLayout(row, 1);
    layout->addSpacing(8);

    // Unten: links entfernen, rechts Abbrechen und setzen
    auto* buttons = new QHBoxLayout;
    auto* remove = new QPushButton(tr("Spalten und Ränder entfernen"), this);
    remove->setObjectName(QStringLiteral("simpleColumnsRemove"));
    remove->setAutoDefault(false);
    buttons->addWidget(remove);
    buttons->addStretch(1);
    auto* cancel = new QPushButton(tr("Abbrechen"), this);
    cancel->setAutoDefault(false);
    auto* ok = new QPushButton(tr("Hilfslinien setzen"), this);
    ok->setObjectName(QStringLiteral("simpleColumnsApply"));
    ok->setDefault(true);
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    layout->addLayout(buttons);
    connect(ok, &QPushButton::clicked, this, [this] {
        remember();
        accept();
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(remove, &QPushButton::clicked, this, [this] { done(Removed); });

    // Zuletzt gewählte Werte
    QSettings settings;
    m_margin->setValue(settings.value(QStringLiteral("simple/columns/margin"), 10.0).toDouble());
    m_columns->setValue(settings.value(QStringLiteral("simple/columns/count"), 2).toInt());
    m_gutter->setValue(settings.value(QStringLiteral("simple/columns/gutter"), 5.0).toDouble());
    m_allPages->setChecked(settings.value(QStringLiteral("simple/columns/allPages"), true).toBool());
    auto update = [this] {
        m_gutter->setEnabled(m_columns->value() > 1);
        m_preview->update();
    };
    connect(m_margin, &QDoubleSpinBox::valueChanged, this, update);
    connect(m_gutter, &QDoubleSpinBox::valueChanged, this, update);
    connect(m_columns, &QSpinBox::valueChanged, this, update);
    update();
}

double SimpleColumnsDialog::margin() const
{
    return m_margin->value();
}

void SimpleColumnsDialog::setMargin(double mm)
{
    m_margin->setValue(mm);
}

int SimpleColumnsDialog::columns() const
{
    return m_columns->value();
}

void SimpleColumnsDialog::setColumns(int count)
{
    m_columns->setValue(count);
}

double SimpleColumnsDialog::gutter() const
{
    return m_gutter->value();
}

void SimpleColumnsDialog::setGutter(double mm)
{
    m_gutter->setValue(mm);
}

bool SimpleColumnsDialog::allPages() const
{
    return m_allPages->isChecked();
}

void SimpleColumnsDialog::setAllPages(bool on)
{
    m_allPages->setChecked(on);
}

QList<Guide> SimpleColumnsDialog::guides() const
{
    // Dieselbe Rechnung wie Optionen › Hilfslinien › Voreinstellungen › Benutzerdefiniert, ohne die Werte dort zu ändern
    return Options::instance().presetGuides(m_page, {{QStringLiteral("doc/guides/presetMode"), 1},
                                                     {QStringLiteral("doc/guides/presets"), QString()},
                                                     {QStringLiteral("doc/guides/custom/margin"), margin()},
                                                     {QStringLiteral("doc/guides/custom/columns"), columns()},
                                                     {QStringLiteral("doc/guides/custom/gutter"), gutter()}});
}

void SimpleColumnsDialog::remember() const
{
    QSettings settings;
    settings.setValue(QStringLiteral("simple/columns/margin"), margin());
    settings.setValue(QStringLiteral("simple/columns/count"), columns());
    settings.setValue(QStringLiteral("simple/columns/gutter"), gutter());
    settings.setValue(QStringLiteral("simple/columns/allPages"), allPages());
}

void SimpleColumnsDialog::apply(Editor& editor, const QList<Guide>& guides, bool allPages)
{
    QList<Guide> global = withoutPresets(editor.document().masterPage().guides());
    QList<Guide> local = withoutPresets(editor.currentPage().guides());
    if (!allPages)
        global = editor.document().masterPage().guides(); // die der anderen Seiten bleiben
    (allPages ? global : local) << guides;
    editor.replaceGuides(global, local);
    if (!guides.isEmpty() && !Options::instance().flag(QStringLiteral("doc/guides/show")))
        Options::instance().set(QStringLiteral("doc/guides/show"), true);
}

void SimpleColumnsDialog::remove(Editor& editor)
{
    editor.replaceGuides(withoutPresets(editor.document().masterPage().guides()), withoutPresets(editor.currentPage().guides()));
}

} // namespace vek
