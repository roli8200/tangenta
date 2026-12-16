#include "TextDockers.h"
#include "StyleDialog.h"

#include "Canvas.h"
#include "ColorDialog.h"
#include "Editor.h"
#include "ExpressionSpinBox.h"
#include "Icons.h"
#include "StyleSheet.h"
#include "TextTool.h"

#include <QCheckBox>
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

bool applyTextStyleAtCursor(Canvas& canvas, const StyleSheet& sheet, const QString& kind, const QString& name)
{
    TextTool* tool = activeTextTool(canvas);
    if (!tool || (kind != QLatin1String("paragraph") && kind != QLatin1String("character")))
        return false;
    if (kind == QLatin1String("character")) {
        tool->applyFormat([&](CharFormat& f) { sheet.applyCharacter(f, name); });
    } else {
        tool->applyParagraphFormat([&](TextParagraph& p) { sheet.applyParagraph(p, name); });
        if (const ParagraphStyle* s = sheet.paragraph(name))
            tool->applyFormatToParagraphs([s, &sheet](CharFormat& f) {
                if (f.style.isEmpty()) {
                    f = s->chars;
                    sheet.resolveColor(f);
                }
            });
    }
    return true;
}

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
    // Hurenkinder und Schusterjungen (ROKA 02.12.)
    m_keep = new QCheckBox(tr("Hurenkinder und Schusterjungen vermeiden"), para);
    m_keep->setObjectName(QStringLiteral("keepLines"));
    m_keep->setToolTip(tr("Bricht ein Absatz in die nächste Spalte oder den nächsten Rahmen um, bleiben am Anfang und am "
                          "Ende mindestens so viele Zeilen beisammen"));
    m_keepLines = new QSpinBox(para);
    m_keepLines->setRange(2, 5);
    m_keepLines->setValue(2);
    m_keepLines->setSuffix(tr(" Zeilen"));
    m_keepLines->setKeyboardTracking(false);
    paraForm->addRow(m_keep);
    paraForm->addRow(tr("Mindestens:"), m_keepLines);
    // Grundlinienraster des Dokuments je Absatz (ROKA 03.12.)
    m_gridAlign = new QComboBox(para);
    m_gridAlign->setObjectName(QStringLiteral("gridAlign"));
    m_gridAlign->addItem(tr("Alle Zeilen"), int(TextParagraph::GridAlign::AllLines));
    m_gridAlign->addItem(tr("Nur erste Zeile"), int(TextParagraph::GridAlign::FirstLine));
    m_gridAlign->addItem(tr("Nicht ausrichten"), int(TextParagraph::GridAlign::None));
    m_gridAlign->setToolTip(tr("Wie der Absatz dem Grundlinienraster des Dokuments folgt"));
    paraForm->addRow(tr("Grundlinienraster:"), m_gridAlign);
    // rechter Tabulator mit Füllzeichen (Inhaltsverzeichnis, Preislisten)
    m_rightTab = new QCheckBox(tr("Letzter Tabulator rechtsbündig am Rand"), para);
    m_rightTab->setObjectName(QStringLiteral("rightTab"));
    m_leader = new QComboBox(para);
    m_leader->setObjectName(QStringLiteral("tabLeader"));
    m_leader->addItem(tr("Keine"), QString());
    m_leader->addItem(tr("Punkte ……"), QStringLiteral("."));
    m_leader->addItem(tr("Linie ____"), QStringLiteral("_"));
    m_leader->addItem(tr("Striche – – –"), QStringLiteral("-"));
    paraForm->addRow(m_rightTab);
    paraForm->addRow(tr("Füllzeichen:"), m_leader);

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
    auto applyKeep = [this] {
        const int n = m_keep->isChecked() ? m_keepLines->value() : 1;
        m_keepLines->setEnabled(m_keep->isChecked());
        applyParagraph([n](TextParagraph& p) { p.keepFirst = p.keepLast = n; }, tr("Hurenkinder und Schusterjungen"));
    };
    connect(m_keep, &QCheckBox::toggled, this, applyKeep);
    connect(m_gridAlign, &QComboBox::activated, this, [this] {
        const auto mode = TextParagraph::GridAlign(m_gridAlign->currentData().toInt());
        applyParagraph([mode](TextParagraph& p) { p.gridAlign = mode; }, tr("Grundlinienraster"));
    });
    auto applyTab = [this] {
        const bool on = m_rightTab->isChecked();
        const QString leader = m_leader->currentData().toString();
        m_leader->setEnabled(on);
        applyParagraph([on, leader](TextParagraph& p) {
            p.rightTab = on;
            p.tabLeader = on ? leader : QString();
        }, tr("Rechter Tabulator"));
    };
    connect(m_rightTab, &QCheckBox::toggled, this, applyTab);
    connect(m_leader, &QComboBox::currentIndexChanged, this, applyTab);
    connect(m_keepLines, &QSpinBox::valueChanged, this, applyKeep);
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
    m_keep->setChecked(std::max(p.keepFirst, p.keepLast) > 1);
    m_keepLines->setValue(std::max(2, std::max(p.keepFirst, p.keepLast)));
    m_keepLines->setEnabled(m_keep->isChecked());
    m_rightTab->setChecked(p.rightTab);
    m_gridAlign->setCurrentIndex(std::max(0, m_gridAlign->findData(int(p.gridAlign))));
    m_leader->setCurrentIndex(std::max(0, m_leader->findData(p.tabLeader)));
    m_leader->setEnabled(p.rightTab);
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
    m_edit = new QPushButton(tr("Bearbeiten …"), this);
    m_edit->setObjectName(QStringLiteral("styleEdit"));
    m_delete = new QPushButton(tr("Löschen"), this);
    auto* grid = new QGridLayout;
    grid->addWidget(m_new, 0, 0);
    grid->addWidget(m_redefine, 0, 1);
    grid->addWidget(m_apply, 1, 0);
    grid->addWidget(m_applyStroke, 1, 1);
    grid->addWidget(m_rename, 2, 0);
    grid->addWidget(m_delete, 2, 1);
    grid->addWidget(m_edit, 3, 0, 1, 2);
    layout->addLayout(grid);

    connect(m_kind, &QComboBox::currentIndexChanged, this, &StylesDocker::refresh);
    connect(m_list, &QListWidget::itemDoubleClicked, this, [this] { applyCurrent(true); });
    connect(m_list, &QListWidget::currentRowChanged, this, [this] {
        const bool any = !currentName().isEmpty();
        // Durch das CI gesperrt (ROKA 07.12.2026): zuweisen und ansehen ja, ändern, umbenennen, löschen nein
        QString by;
        const bool locked = any && m_editor.isStyleCiLocked(kind(), currentName(), &by);
        const QString tip = locked ? Editor::ciLockedText(by) : QString();
        for (QPushButton* b : {m_redefine, m_rename, m_delete}) {
            b->setEnabled(any && !locked);
            b->setToolTip(tip);
        }
        m_apply->setEnabled(any);
        m_applyStroke->setEnabled(any);
        m_edit->setToolTip(locked ? tip + tr(" – nur ansehen") : QString());
    });
    connect(m_new, &QPushButton::clicked, this, &StylesDocker::create);
    connect(m_redefine, &QPushButton::clicked, this, &StylesDocker::redefine);
    connect(m_apply, &QPushButton::clicked, this, [this] { applyCurrent(true); });
    connect(m_applyStroke, &QPushButton::clicked, this, [this] { applyCurrent(false); });
    connect(m_rename, &QPushButton::clicked, this, &StylesDocker::rename);
    connect(m_edit, &QPushButton::clicked, this, &StylesDocker::edit);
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
    const ci::Link link = m_editor.ciLink();
    const std::optional<ci::Kind> ciKind = k == QLatin1String("paragraph") ? std::optional(ci::Kind::Paragraph)
                                           : k == QLatin1String("character") ? std::optional(ci::Kind::Character)
                                           : k == QLatin1String("color")     ? std::optional(ci::Kind::Color)
                                                                             : std::nullopt;
    auto add = [&](const QString& name, const QString& detail, const QIcon& swatchIcon = {}) {
        // Stile aus dem CI: Herkunft im Tooltip, gesperrte mit Schloss (ROKA 07.12.2026)
        const ci::ResolvedElement* fromCi = ciKind ? link.find(*ciKind, name) : nullptr;
        QIcon itemIcon = swatchIcon;
        if (fromCi && fromCi->element.locked) {
            QPixmap pm(swatchIcon.isNull() ? QPixmap(16, 16) : swatchIcon.pixmap(16, 16));
            if (swatchIcon.isNull())
                pm.fill(Qt::transparent);
            QPainter painter(&pm);
            painter.drawPixmap(swatchIcon.isNull() ? QRect(0, 0, 16, 16) : QRect(6, 6, 10, 10), icon(QStringLiteral("lock")).pixmap(16, 16));
            itemIcon = QIcon(pm);
        }
        QString text = detail.isEmpty() ? name : QStringLiteral("%1  (%2)").arg(name, detail);
        if (fromCi)
            text += QStringLiteral("  · ") + tr("aus CI");
        auto* item = new QListWidgetItem(itemIcon, text, m_list);
        item->setData(Qt::UserRole, name);
        if (fromCi)
            item->setToolTip(fromCi->originText());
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
    m_edit->setVisible(k == QLatin1String("paragraph") || k == QLatin1String("character"));
    m_applyStroke->setVisible(color);
    m_apply->setText(color ? tr("Als Füllung") : tr("Zuweisen"));
    m_redefine->setText(color ? tr("Farbe ändern …") : tr("Neu festlegen"));
    m_hint->setText(color ? tr("Ändern Sie die Farbe, ändern sich alle Objekte, die sie verwenden.")
                          : (k == QLatin1String("paragraph") || k == QLatin1String("character"))
                                ? tr("Neu … und Bearbeiten … öffnen den Stil mit allen Eigenschaften (Schrift, Grösse, Farbe, Abstände …). "
                                     "Doppelklick weist ihn zu; alle Texte mit diesem Stil folgen jeder Änderung.")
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
    if (applyTextStyleAtCursor(m_canvas, m_editor.styles(), k, name))
        return;
    m_editor.applyStyle(k, name, fill);
}

bool StylesDocker::editTextStyle(const QString& original)
{
    // Absatz-/Zeichenstil im Dialog (ROKA 03.12.): Werte aus dem Stil, sonst aus dem gewählten bzw. bearbeiteten Text
    const QString k = kind();
    const bool para = k == QLatin1String("paragraph");
    const StyleSheet sheet = m_editor.styles();
    CharFormat chars = m_editor.textDefaults(TextObject::Kind::Paragraph);
    TextParagraph paragraph;
    if (para && sheet.paragraph(original)) {
        chars = sheet.paragraph(original)->chars;
        paragraph = sheet.paragraph(original)->paragraph;
    } else if (!para && sheet.character(original)) {
        chars = sheet.character(original)->chars;
    } else if (TextTool* tool = activeTextTool(m_canvas)) {
        chars = tool->currentFormat();
        paragraph = tool->currentParagraph();
    } else if (const QList<const TextObject*> texts = m_editor.selectedTexts(); !texts.isEmpty() && !texts.first()->paragraphs().isEmpty()) {
        paragraph = texts.first()->paragraphs().first();
        if (!paragraph.runs.isEmpty())
            chars = paragraph.runs.first().format;
    }
    chars.style.clear();
    paragraph.style.clear();
    paragraph.anchor.clear();
    StyleDialog dialog(m_editor, k, original, chars, paragraph, this);
    if (dialog.exec() != QDialog::Accepted)
        return false;
    QString name = dialog.name();
    // umbenennen zuerst (Verweise in den Texten folgen)
    if (!original.isEmpty() && name != original)
        m_editor.renameStyle(k, original, name);
    StyleSheet updated = m_editor.styles();
    if (para) {
        ParagraphStyle s{name, dialog.chars(), dialog.paragraph(), dialog.nextStyle()};
        auto it = std::find_if(updated.paragraphs.begin(), updated.paragraphs.end(), [&](const ParagraphStyle& p) { return p.name == name; });
        if (it != updated.paragraphs.end())
            *it = s;
        else
            updated.paragraphs << s;
    } else {
        CharacterStyle s{name, dialog.chars()};
        auto it = std::find_if(updated.characters.begin(), updated.characters.end(), [&](const CharacterStyle& c) { return c.name == name; });
        if (it != updated.characters.end())
            *it = s;
        else
            updated.characters << s;
    }
    m_editor.setStyles(updated, original.isEmpty() ? tr("Neuer Stil") : tr("Stil ändern"));
    // neuer Stil mit gewähltem Text: gleich zuweisen
    if (original.isEmpty() && (activeTextTool(m_canvas) || !m_editor.selectedTexts().isEmpty())) {
        refresh();
        for (int i = 0; i < m_list->count(); ++i)
            if (m_list->item(i)->data(Qt::UserRole).toString() == name)
                m_list->setCurrentRow(i);
        applyCurrent(true);
    }
    refresh();
    return true;
}

void StylesDocker::edit()
{
    const QString name = currentName();
    if (!name.isEmpty())
        editTextStyle(name);
}

void StylesDocker::create()
{
    const QString k = kind();
    if (k == QLatin1String("paragraph") || k == QLatin1String("character")) {
        editTextStyle(QString());
        return;
    }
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
