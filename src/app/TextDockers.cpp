#include "TextDockers.h"

#include "Canvas.h"
#include "ColorDialog.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "StyleSheet.h"
#include "TextTool.h"

#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace vek {

namespace {

QDoubleSpinBox* spin(QWidget* parent, double min, double max, double value, const QString& suffix, int decimals = 1)
{
    auto* s = new ExpressionSpinBox(parent);
    s->setRange(min, max);
    s->setDecimals(decimals);
    s->setValue(value);
    s->setSuffix(suffix);
    s->setKeyboardTracking(false);
    return s;
}

TextTool* activeTextTool(Canvas& canvas)
{
    auto* tool = dynamic_cast<TextTool*>(canvas.currentTool());
    return tool && tool->editing() ? tool : nullptr;
}

} // namespace

// --- Texteigenschaften ----------------------------------------------------------------------------

TextPropertiesDocker::TextPropertiesDocker(Editor& editor, Canvas& canvas, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_canvas(canvas)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);

    auto* chars = new QGroupBox(tr("Zeichen"), this);
    auto* charForm = new QFormLayout(chars);
    m_tracking = spin(chars, -500, 2000, 0, tr(" ‰ Geviert"), 0);
    m_tracking->setToolTip(tr("Zeichenabstand in Tausendstel der Schriftgrösse"));
    charForm->addRow(tr("Zeichenabstand:"), m_tracking);

    auto* para = new QGroupBox(tr("Absatz"), this);
    auto* paraForm = new QFormLayout(para);
    m_lineSpacing = spin(para, 50, 500, 100, QStringLiteral(" %"), 0);
    m_before = spin(para, 0, 500, 0, QStringLiteral(" pt"));
    m_after = spin(para, 0, 500, 0, QStringLiteral(" pt"));
    m_left = spin(para, 0, 1000, 0, QStringLiteral(" mm"));
    m_right = spin(para, 0, 1000, 0, QStringLiteral(" mm"));
    m_first = spin(para, -1000, 1000, 0, QStringLiteral(" mm"));
    paraForm->addRow(tr("Zeilenabstand:"), m_lineSpacing);
    paraForm->addRow(tr("Abstand vor:"), m_before);
    paraForm->addRow(tr("Abstand nach:"), m_after);
    paraForm->addRow(tr("Einzug links:"), m_left);
    paraForm->addRow(tr("Einzug rechts:"), m_right);
    paraForm->addRow(tr("Erste Zeile:"), m_first);

    auto* frame = new QGroupBox(tr("Rahmen"), this);
    auto* frameForm = new QFormLayout(frame);
    m_columns = new QSpinBox(frame);
    m_columns->setRange(1, 20);
    m_columns->setKeyboardTracking(false);
    m_gutter = spin(frame, 0, 200, 5, QStringLiteral(" mm"));
    frameForm->addRow(tr("Spalten:"), m_columns);
    frameForm->addRow(tr("Spaltenabstand:"), m_gutter);

    auto* wrap = new QGroupBox(tr("Textumfluss"), this);
    auto* wrapForm = new QFormLayout(wrap);
    m_wrap = new QComboBox(wrap);
    m_wrap->addItem(tr("Kein"), int(DrawObject::TextWrap::None));
    m_wrap->addItem(tr("Kontur"), int(DrawObject::TextWrap::Contour));
    m_wrap->addItem(tr("Rechteck"), int(DrawObject::TextWrap::Box));
    m_wrapOffset = spin(wrap, 0, 200, 2, QStringLiteral(" mm"));
    wrapForm->addRow(tr("Umfluss:"), m_wrap);
    wrapForm->addRow(tr("Abstand:"), m_wrapOffset);
    auto* hint = new QLabel(tr("Mengentext auf derselben Seite fliesst um die gewählten Objekte."), wrap);
    hint->setWordWrap(true);
    wrapForm->addRow(hint);

    layout->addWidget(chars);
    layout->addWidget(para);
    layout->addWidget(frame);
    layout->addWidget(wrap);
    layout->addStretch(1);
    m_textGroup = para;
    m_frameGroup = frame;

    connect(m_tracking, &QDoubleSpinBox::valueChanged, this, [this] { applyTracking(); });
    connect(m_lineSpacing, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.lineSpacing = v; }, tr("Zeilenabstand"));
    });
    connect(m_before, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.spaceBefore = v; }, tr("Abstand vor Absatz"));
    });
    connect(m_after, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.spaceAfter = v; }, tr("Abstand nach Absatz"));
    });
    connect(m_left, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.indentLeft = v; }, tr("Einzug"));
    });
    connect(m_right, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.indentRight = v; }, tr("Einzug"));
    });
    connect(m_first, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        applyParagraph([v](TextParagraph& p) { p.indentFirst = v; }, tr("Einzug"));
    });
    connect(m_columns, &QSpinBox::valueChanged, this, [this] { applyColumns(); });
    connect(m_gutter, &QDoubleSpinBox::valueChanged, this, [this] { applyColumns(); });
    connect(m_wrap, &QComboBox::currentIndexChanged, this, [this] { applyWrap(); });
    connect(m_wrapOffset, &QDoubleSpinBox::valueChanged, this, [this] { applyWrap(); });
    connect(&m_editor, &Editor::selectionChanged, this, &TextPropertiesDocker::refresh);
    connect(&m_editor, &Editor::documentChanged, this, &TextPropertiesDocker::refresh);
    connect(&m_canvas, &Canvas::toolStateChanged, this, &TextPropertiesDocker::refresh);
    connect(&m_canvas, &Canvas::toolChanged, this, &TextPropertiesDocker::refresh);
    refresh();
}

void TextPropertiesDocker::refresh()
{
    if (m_updating)
        return;
    m_updating = true;
    TextParagraph p;
    CharFormat f;
    const TextObject* text = nullptr;
    if (TextTool* tool = activeTextTool(m_canvas)) {
        p = tool->currentParagraph();
        f = tool->currentFormat();
    } else {
        const QList<const TextObject*> texts = m_editor.selectedTexts();
        if (!texts.isEmpty() && !texts.first()->paragraphs().isEmpty()) {
            text = texts.first();
            p = text->paragraphs().first();
            if (!p.runs.isEmpty())
                f = p.runs.first().format;
        }
    }
    if (!text && !m_editor.selectedTexts().isEmpty())
        text = m_editor.selectedTexts().first();
    m_tracking->setValue(f.tracking);
    m_lineSpacing->setValue(p.lineSpacing);
    m_before->setValue(p.spaceBefore);
    m_after->setValue(p.spaceAfter);
    m_left->setValue(p.indentLeft);
    m_right->setValue(p.indentRight);
    m_first->setValue(p.indentFirst);
    const bool paragraph = text && text->kind() == TextObject::Kind::Paragraph;
    m_frameGroup->setEnabled(paragraph);
    m_columns->setValue(paragraph ? text->columns() : 1);
    m_gutter->setValue(paragraph ? text->columnGutter() : 5.0);
    const QList<const DrawObject*> objects = m_editor.selectedObjects();
    if (!objects.isEmpty()) {
        m_wrap->setCurrentIndex(m_wrap->findData(int(objects.first()->textWrap())));
        m_wrapOffset->setValue(objects.first()->textWrapOffset());
    }
    m_wrap->parentWidget()->setEnabled(!objects.isEmpty());
    m_updating = false;
}

void TextPropertiesDocker::applyParagraph(const std::function<void(TextParagraph&)>& fn, const QString& label)
{
    if (m_updating)
        return;
    m_updating = true;
    if (TextTool* tool = activeTextTool(m_canvas))
        tool->applyParagraphFormat(fn);
    else
        m_editor.applyParagraphFormat(fn, label);
    m_updating = false;
}

void TextPropertiesDocker::applyTracking()
{
    if (m_updating)
        return;
    m_updating = true;
    const double v = m_tracking->value();
    if (TextTool* tool = activeTextTool(m_canvas))
        tool->applyFormat([v](CharFormat& f) { f.tracking = v; });
    else
        m_editor.applyTextFormat([v](CharFormat& f) { f.tracking = v; }, tr("Zeichenabstand"));
    m_updating = false;
}

void TextPropertiesDocker::applyColumns()
{
    if (m_updating)
        return;
    m_updating = true;
    m_editor.setTextColumns(m_columns->value(), m_gutter->value());
    m_updating = false;
}

void TextPropertiesDocker::applyWrap()
{
    if (m_updating)
        return;
    m_updating = true;
    m_editor.setTextWrap(DrawObject::TextWrap(m_wrap->currentData().toInt()), m_wrapOffset->value());
    m_updating = false;
}

// --- Stile ----------------------------------------------------------------------------------------

StylesDocker::StylesDocker(Editor& editor, Canvas& canvas, QWidget* parent)
    : QWidget(parent), m_editor(editor), m_canvas(canvas)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    m_kind = new QComboBox(this);
    m_kind->addItem(tr("Absatzstile"), QStringLiteral("paragraph"));
    m_kind->addItem(tr("Zeichenstile"), QStringLiteral("character"));
    m_kind->addItem(tr("Objektstile"), QStringLiteral("object"));
    m_kind->addItem(tr("Farbstile"), QStringLiteral("color"));
    layout->addWidget(m_kind);
    m_list = new QListWidget(this);
    m_list->setMinimumHeight(120);
    layout->addWidget(m_list, 1);
    m_hint = new QLabel(this);
    m_hint->setWordWrap(true);
    layout->addWidget(m_hint);

    m_new = new QPushButton(tr("Neu …"), this);
    m_redefine = new QPushButton(tr("Neu festlegen"), this);
    m_apply = new QPushButton(tr("Zuweisen"), this);
    m_applyStroke = new QPushButton(tr("Als Kontur"), this);
    m_rename = new QPushButton(tr("Umbenennen …"), this);
    m_delete = new QPushButton(tr("Löschen"), this);
    auto* grid = new QGridLayout;
    grid->addWidget(m_new, 0, 0);
    grid->addWidget(m_redefine, 0, 1);
    grid->addWidget(m_apply, 1, 0);
    grid->addWidget(m_applyStroke, 1, 1);
    grid->addWidget(m_rename, 2, 0);
    grid->addWidget(m_delete, 2, 1);
    layout->addLayout(grid);

    connect(m_kind, &QComboBox::currentIndexChanged, this, &StylesDocker::refresh);
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this] { applyCurrent(true); });
    connect(m_list, &QListWidget::currentRowChanged, this, [this] {
        const bool any = !currentName().isEmpty();
        m_redefine->setEnabled(any);
        m_apply->setEnabled(any);
        m_applyStroke->setEnabled(any);
        m_rename->setEnabled(any);
        m_delete->setEnabled(any);
    });
    connect(m_new, &QPushButton::clicked, this, &StylesDocker::create);
    connect(m_redefine, &QPushButton::clicked, this, &StylesDocker::redefine);
    connect(m_apply, &QPushButton::clicked, this, [this] { applyCurrent(true); });
    connect(m_applyStroke, &QPushButton::clicked, this, [this] { applyCurrent(false); });
    connect(m_rename, &QPushButton::clicked, this, &StylesDocker::rename);
    connect(m_delete, &QPushButton::clicked, this, &StylesDocker::remove);
    connect(&m_editor, &Editor::documentChanged, this, &StylesDocker::refresh);
    connect(&m_editor, &Editor::documentReplaced, this, &StylesDocker::refresh);
    refresh();
}

QString StylesDocker::kind() const
{
    return m_kind->currentData().toString();
}

void StylesDocker::setKind(const QString& kind)
{
    m_kind->setCurrentIndex(std::max(0, m_kind->findData(kind)));
}

QString StylesDocker::currentName() const
{
    const QListWidgetItem* item = m_list->currentItem();
    return item ? item->data(Qt::UserRole).toString() : QString();
}

void StylesDocker::refresh()
{
    const QString keep = currentName();
    const StyleSheet sheet = m_editor.styles();
    const QString k = kind();
    QSignalBlocker block(m_list);
    m_list->clear();
    auto add = [&](const QString& name, const QString& detail, const QIcon& icon = {}) {
        auto* item = new QListWidgetItem(icon, detail.isEmpty() ? name : QStringLiteral("%1  (%2)").arg(name, detail), m_list);
        item->setData(Qt::UserRole, name);
        if (name == keep)
            m_list->setCurrentItem(item);
    };
    auto swatch = [](const Color& c) {
        QPixmap pm(16, 16);
        pm.fill(Qt::transparent);
        QPainter painter(&pm);
        painter.setPen(QColor(90, 90, 90));
        painter.setBrush(c.toQColor());
        painter.drawRect(0, 0, 15, 15);
        return QIcon(pm);
    };
    if (k == QLatin1String("paragraph")) {
        for (const ParagraphStyle& s : sheet.paragraphs)
            add(s.name, QStringLiteral("%1 %2 pt").arg(s.chars.family).arg(s.chars.sizePt));
    } else if (k == QLatin1String("character")) {
        for (const CharacterStyle& s : sheet.characters)
            add(s.name, QStringLiteral("%1 %2 pt").arg(s.chars.family).arg(s.chars.sizePt));
    } else if (k == QLatin1String("object")) {
        for (const ObjectStyle& s : sheet.objects)
            add(s.name, {}, s.style.fill.type == Fill::Type::Solid ? swatch(s.style.fill.color) : QIcon());
    } else {
        for (const ColorStyle& s : sheet.colors)
            add(s.name, s.color.toHex(), swatch(s.color));
    }
    const bool color = k == QLatin1String("color");
    m_applyStroke->setVisible(color);
    m_apply->setText(color ? tr("Als Füllung") : tr("Zuweisen"));
    m_redefine->setText(color ? tr("Farbe ändern …") : tr("Neu festlegen"));
    m_hint->setText(color ? tr("Ändern Sie die Farbe, ändern sich alle Objekte, die sie verwenden.")
                          : tr("Neu legt einen Stil aus dem gewählten Objekt an. Doppelklick weist ihn zu. Neu festlegen übernimmt "
                               "das gewählte Objekt in den Stil, alle Objekte mit diesem Stil folgen."));
    emit m_list->currentRowChanged(m_list->currentRow());
}

bool StylesDocker::createFromSelection(const QString& name)
{
    const bool ok = m_editor.defineStyleFromSelection(kind(), name);
    refresh();
    return ok;
}

void StylesDocker::applyCurrent(bool fill)
{
    const QString name = currentName();
    if (name.isEmpty())
        return;
    const QString k = kind();
    // Im Textwerkzeug: nur auf die markierten Zeichen bzw. Absätze
    if (TextTool* tool = activeTextTool(m_canvas); tool && (k == QLatin1String("paragraph") || k == QLatin1String("character"))) {
        const StyleSheet sheet = m_editor.styles();
        if (k == QLatin1String("character")) {
            tool->applyFormat([&](CharFormat& f) { sheet.applyCharacter(f, name); });
        } else {
            tool->applyParagraphFormat([&](TextParagraph& p) { sheet.applyParagraph(p, name); });
            if (const ParagraphStyle* s = sheet.paragraph(name))
                tool->applyFormatToParagraphs([s](CharFormat& f) {
                    if (f.style.isEmpty())
                        f = s->chars;
                });
        }
        return;
    }
    m_editor.applyStyle(k, name, fill);
}

void StylesDocker::create()
{
    const QString k = kind();
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Neuer Stil"), tr("Name:"), QLineEdit::Normal, QString(), &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    if (k == QLatin1String("color")) {
        const QList<const DrawObject*> sel = m_editor.selectedObjects();
        const Color initial = !sel.isEmpty() && sel.first()->style().fill.type == Fill::Type::Solid ? sel.first()->style().fill.color : Color(0, 0, 0);
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Farbstil"), initial))
            m_editor.defineColorStyle(name, *c);
    } else if (!m_editor.defineStyleFromSelection(k, name)) {
        m_hint->setText(k == QLatin1String("object") ? tr("Wählen Sie zuerst ein Objekt.") : tr("Wählen Sie zuerst einen Text."));
        return;
    }
    refresh();
}

void StylesDocker::redefine()
{
    const QString name = currentName();
    if (name.isEmpty())
        return;
    if (kind() == QLatin1String("color")) {
        const ColorStyle* current = nullptr;
        const StyleSheet sheet = m_editor.styles();
        current = sheet.color(name);
        if (const std::optional<Color> c = ColorDialog::getColor(this, tr("Farbstil"), current ? current->color : Color(0, 0, 0)))
            m_editor.defineColorStyle(name, *c);
        return;
    }
    m_editor.defineStyleFromSelection(kind(), name);
}

void StylesDocker::rename()
{
    const QString name = currentName();
    if (name.isEmpty())
        return;
    bool ok = false;
    const QString to = QInputDialog::getText(this, tr("Stil umbenennen"), tr("Name:"), QLineEdit::Normal, name, &ok).trimmed();
    if (ok && !to.isEmpty())
        m_editor.renameStyle(kind(), name, to);
}

void StylesDocker::remove()
{
    const QString name = currentName();
    if (!name.isEmpty())
        m_editor.deleteStyle(kind(), name);
}

} // namespace vek
