#include "TextTool.h"
#include "StyleSheet.h"
#include "Canvas.h"
#include "PickTool.h"
#include "TableTool.h"

#include "Hyperlink.h"
#include "Options.h"
#include "Serialization.h"

#include <QClipboard>
#include <QCursor>
#include <QMenu>
#include <QFontMetricsF>
#include <QGuiApplication>
#include <QTextBlock>

#include <QTextFragment>
#include <algorithm>
#include <functional>
#include <utility>
#include <cmath>

namespace vek {

namespace {
// Platzhalter (Textvariablen, Felder) sind keine Wörter: ihre Rechtschreibfehler fallen weg (ROKA 08.12.)
void dropPlaceholders(QList<SpellChecker::Range>& errors, const QTextDocument& doc)
{
    QList<std::pair<int, int>> spans;
    for (QTextBlock b = doc.begin(); b.isValid(); b = b.next())
        for (auto it = b.begin(); !it.atEnd(); ++it) {
            const QTextFragment f = it.fragment();
            if (f.isValid()
                && (f.charFormat().hasProperty(TextObject::kVariableFormatProperty) || f.charFormat().hasProperty(TextObject::kFieldFormatProperty)))
                spans << std::pair{f.position(), f.position() + f.length()};
        }
    if (spans.isEmpty())
        return;
    errors.removeIf([&spans](const SpellChecker::Range& r) {
        for (const auto& [start, end] : spans)
            if (r.start < end && r.start + r.length > start)
                return true;
        return false;
    });
}

// Neben einem Feld getippter Text darf dessen Feld-Eigenschaft nicht übernehmen
void plainAfterField(QTextCursor& cursor)
{
    QTextCharFormat cf = cursor.charFormat();
    if (cf.hasProperty(TextObject::kFieldFormatProperty) || cf.hasProperty(TextObject::kVariableFormatProperty)) {
        cf.clearProperty(TextObject::kFieldFormatProperty);
        cf.clearProperty(TextObject::kVariableFormatProperty);
        cursor.setCharFormat(cf);
    }
    // Am Ende eines Links weitertippen (wie in der Textverarbeitung): der neue Text gehört nicht mehr zum Link
    if (cf.isAnchor() && !cursor.hasSelection()) {
        QTextCursor next(cursor);
        next.clearSelection();
        // Am Absatzanfang liefert charFormat() das Zeichen danach: davor getippt gehört nie zum Link
        const bool inside = !cursor.atBlockStart() && next.movePosition(QTextCursor::Right) && next.charFormat().isAnchor()
                            && next.charFormat().anchorHref() == cf.anchorHref();
        if (!inside) {
            // Unterstreichung, die nur zum Link gehört (Dialog «Link»), endet mit ihm; durchgehend unterstrichener Text bleibt es
            QTextCursor start(cursor);
            start.clearSelection();
            while (!start.atBlockStart() && start.charFormat().isAnchor() && start.charFormat().anchorHref() == cf.anchorHref())
                start.movePosition(QTextCursor::Left);
            const bool underlinedBefore = !start.atBlockStart() && start.charFormat().fontUnderline();
            cf.setAnchor(false);
            cf.clearProperty(QTextFormat::AnchorHref);
            if (!underlinedBefore)
                cf.setFontUnderline(false);
            cursor.setCharFormat(cf);
        }
    }
}
} // namespace

TextTool::TextTool(Canvas& canvas) : Tool(canvas) {}

TextTool::~TextTool() = default;

void TextTool::activate()
{
    m_canvas.setCursor(linking() ? Qt::DragLinkCursor : Qt::IBeamCursor);
}

void TextTool::deactivate()
{
    finishEditing();
    endLinking();
    m_dragging = false;
    m_selecting = false;
}

const TextFlow& TextTool::flow() const
{
    if (!m_flow) {
        QList<QSizeF> sizes;
        QList<QList<double>> grids;
        QList<TextFlow::FrameOptions> options;
        // Textfeld mit automatischer Höhe (ein Rahmen): erst hoch setzen, dann wird der Rahmen so hoch wie der Text
        const bool grows = m_frames.size() == 1 && m_frames.first().autoHeight;
        for (const TextFrameGeometry& f : m_frames) {
            sizes << (grows ? QSizeF(f.size.width(), 100000.0) : f.size);
            grids << (m_proto->followsBaselineGrid() ? f.grid : QList<double>());
            options << f.options;
        }
        const bool paragraph = m_proto->kind() == TextObject::Kind::Paragraph;
        m_flow = std::make_unique<TextFlow>(*m_doc, paragraph ? sizes : QList<QSizeF>(), paragraph, grids, options);
        if (grows && paragraph)
            m_frames[0].size.setHeight(m_flow->extent().height());
        if (!paragraph && !m_frames.isEmpty()) {
            // Grafiktext zentriert/rechtsbündig wächst nach beiden Seiten bzw. nach links
            const QRectF extent = m_flow->extent();
            if (m_anchorExtent) {
                const double k = TextObject::anchorFactor(TextObject::fromQtAlignment(m_doc->begin().blockFormat().alignment()));
                const double dx = (m_anchorExtent->left() + k * m_anchorExtent->width()) - (extent.left() + k * extent.width());
                if (std::abs(dx) > 1e-9) {
                    m_frames[0].transform = QTransform::fromTranslate(dx, 0) * m_frames[0].transform;
                    m_anchorShift += dx;
                }
            }
            m_anchorExtent = extent;
        }
    }
    return *m_flow;
}

QRectF TextTool::frameRect(int frame) const
{
    if (m_proto->kind() == TextObject::Kind::Paragraph)
        return QRectF(QPointF(0, 0), m_frames[frame].size);
    return flow().extent();
}

int TextTool::frameAt(const QPointF& doc) const
{
    const double pad = m_canvas.pixelsToDoc(4.0);
    for (int i = 0; i < m_frames.size(); ++i) {
        if (!m_frames[i].visible)
            continue;
        const QPolygonF frame = m_frames[i].transform.map(QPolygonF(frameRect(i).adjusted(-pad, -pad, pad, pad)));
        if (frame.containsPoint(doc, Qt::OddEvenFill))
            return i;
    }
    return -1;
}

int TextTool::positionAt(const QPointF& doc) const
{
    int frame = frameAt(doc);
    if (frame < 0) // ausserhalb: im nächstgelegenen sichtbaren Rahmen
        frame = std::max(0, caretFrame());
    return flow().positionAt(frame, m_frames[frame].transform.inverted().map(doc));
}

int TextTool::caretFrame() const
{
    const int frame = flow().caret(m_cursor.position()).frame;
    return frame >= 0 && frame < m_frames.size() ? frame : 0;
}

void TextTool::changed()
{
    m_flow.reset();
    m_canvas.update();
    m_canvas.notifyToolState();
}

bool TextTool::releasesShortcut(const QKeyEvent* event) const
{
    return (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) && event->modifiers() == Qt::ControlModifier
           && m_canvas.editor().labelValueSink() && TextObject::mergeRecord().id != 0;
}

void TextTool::startEditing(std::unique_ptr<TextObject> proto, NodeId target, const QList<TextFrameGeometry>& frames)
{
    m_proto = std::move(proto);
    m_frames = frames;
    m_anchorExtent.reset();
    m_anchorShift = 0.0;
    m_doc = m_proto->toDocument();
    m_doc->setUndoRedoEnabled(true);
    m_pieces = std::exchange(m_pendingPieces, {});
    m_valueView = !m_pieces.isEmpty();
    if (m_valueView) {
        // contentsChange kommt nur bei einem Dokument mit Layout: das Standardlayout wird dazu angelegt
        m_doc->documentLayout();
        QObject::connect(m_doc.get(), &QTextDocument::contentsChange, m_doc.get(), [this](int pos, int removed, int added) {
            QString text;
            if (added > 0 && m_doc) {
                QTextCursor c(m_doc.get());
                c.setPosition(pos);
                c.setPosition(std::min(pos + added, m_doc->characterCount() - 1), QTextCursor::KeepAnchor);
                text = c.selectedText();
            }
            labelfill::trackChange(m_pieces, pos, removed, added, text);
        });
    }
    // Auch Änderungen von aussen (Eigenschaftsleiste über cursor()) setzen den Text neu
    QObject::connect(m_doc.get(), &QTextDocument::contentsChanged, m_doc.get(), [this] {
        m_flow.reset();
        // Grafiktext: Anker (Mitte bzw. rechte Kante) sofort nachführen, nicht erst beim Zeichnen; sonst stand der
        // neue Buchstabe einen Tastendruck lang rechts angehängt (ROKA 06.12.: zentriert wuchs scheinbar nach rechts)
        if (m_proto && m_proto->kind() == TextObject::Kind::Artistic)
            flow();
    });
    m_cursor = QTextCursor(m_doc.get());
    m_cursor.movePosition(QTextCursor::End);
    m_target = target;
    QList<NodeId> hidden;
    for (const TextFrameGeometry& f : m_frames)
        hidden << f.id;
    m_canvas.setHiddenObjects(hidden);
    changed();
}

void TextTool::stopEditing()
{
    m_cursor = QTextCursor();
    m_flow.reset();
    m_doc.reset();
    m_pieces.clear();
    m_valueView = false;
    m_proto.reset();
    m_frames.clear();
    m_anchorExtent.reset();
    m_anchorShift = 0.0;
    m_target = 0;
    m_makeGrowing = false;
    m_canvas.setHiddenObjects({});
    changed();
}

void TextTool::beginEditing(NodeId id, std::optional<QPointF> at)
{
    finishEditing();
    endLinking();
    Editor& ed = m_canvas.editor();
    const auto* clicked = ed.document().findAs<TextObject>(id);
    if (!clicked || ed.isLocked(id))
        return;
    // Bei einer Kette steht der Text im ersten Rahmen
    const NodeId headId = clicked->chainHead();
    const auto* original = ed.document().findAs<TextObject>(headId);
    if (!original || ed.isLocked(headId))
        return;
    std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*original), serial::Ids::Keep);
    auto* text = node_cast<TextObject>(copy.get());
    if (!text)
        return;
    copy.release();
    // Etikett für Etikett: auf dem Etikett steht der Wert der Zeile statt des Platzhalters; er lässt sich dort überschreiben
    m_pendingPieces.clear();
    if (ed.labelValueSink() && TextObject::mergeRecord().id != 0 && text->hasFields()) {
        labelfill::ValueView view = labelfill::valueView(text->paragraphs(), TextObject::mergeRecord());
        if (!view.pieces.isEmpty()) {
            text->setParagraphs(view.paragraphs);
            m_pendingPieces = view.pieces;
        }
    }
    m_selectAfter = id;
    QList<TextFrameGeometry> frames = m_canvas.textChainGeometry(headId);
    m_makeGrowing = m_canvas.beginnerHandles() && text->kind() == TextObject::Kind::Paragraph && !text->autoHeight()
                    && frames.size() == 1 && text->nextFrame() == 0 && text->columns() == 1;
    if (m_makeGrowing)
        frames[0].autoHeight = true;
    startEditing(std::unique_ptr<TextObject>(text), headId, frames);
    if (at) {
        m_cursor.setPosition(positionAt(*at));
        changed();
    }
    ed.setSelection({id});
}

void TextTool::finishEditing()
{
    if (!editing())
        return;
    Editor& ed = m_canvas.editor();
    flow(); // Lage des Grafiktexts nachführen (Anker)
    std::unique_ptr<TextObject> result = std::move(m_proto);
    result->setFromDocument(*m_doc);
    // Werte auf dem Etikett: zurück in die Vorlage mit den Platzhaltern, die neuen Werte gehen an die Zelle des Etiketts
    QHash<QString, QString> newValues;
    if (m_valueView) {
        labelfill::ValueResult back = labelfill::valueBack(result->paragraphs(), m_pieces);
        result->setParagraphs(back.paragraphs);
        newValues = back.values;
    }
    // Getippte {Name}: schreibt man sie wie die Spalte (ohne Rücksicht auf Gross-/Kleinschreibung); Namen ohne Spalte merken
    const bool fieldHooks = bool(ed.labelFieldHooks());
    const QStringList columns = fieldHooks ? ed.labelFieldHooks().columns() : QStringList();
    if (fieldHooks && !columns.isEmpty()) {
        QList<TextParagraph> paragraphs = result->paragraphs();
        if (labelfill::adoptFields(paragraphs, columns, nullptr))
            result->setParagraphs(paragraphs);
    }
    // Neuer Grafiktext: die beim Tippen nachgeführte Lage (bestehender Text: Transaction::modify hält den Anker)
    if (m_target == 0 && result->kind() == TextObject::Kind::Artistic && !m_frames.isEmpty())
        result->setTransform(m_frames[0].transform);
    const NodeId target = m_target;
    const NodeId select = m_selectAfter ? m_selectAfter : target;
    const bool chained = m_frames.size() > 1;
    const bool makeGrowing = m_makeGrowing;
    m_selectAfter = 0;
    m_makeGrowing = false;
    stopEditing();

    // Felder, die der Text vorher nicht hatte (typed) oder nicht mehr hat (removed): der Etikettenmodus legt Spalten an und meldet es
    auto reportFields = [&](const QList<TextParagraph>& before, const QList<TextParagraph>& after, std::size_t mark) {
        if (!fieldHooks)
            return;
        const QStringList had = labelfill::fieldNames(before), has = labelfill::fieldNames(after);
        QStringList added, gone;
        for (const QString& n : has)
            if (!had.contains(n))
                added << n;
        for (const QString& n : had)
            if (!has.contains(n))
                gone << n;
        if (added.isEmpty() && gone.isEmpty())
            return;
        ed.labelFieldHooks().changed(added, gone);
        if (ed.document().undoMark() > mark + 1)
            ed.document().mergeUndo(mark, QObject::tr("Text bearbeiten"));
    };
    if (target == 0) {
        if (!result->isEmpty()) {
            const QList<TextParagraph> paragraphs = result->paragraphs();
            const std::size_t mark = ed.document().undoMark();
            ed.addObject(std::move(result), QObject::tr("Text erstellen"));
            reportFields({}, paragraphs, mark);
        }
        return;
    }
    const auto* original = ed.document().findAs<TextObject>(target);
    if (!original)
        return;
    const QList<TextParagraph> originalParagraphs = original->paragraphs();
    if (result->isEmpty() && !chained) {
        // Leerer Text verschwindet (verkettete Rahmen bleiben stehen)
        const std::size_t mark = ed.document().undoMark();
        ed.setSelection({target});
        ed.deleteSelection();
        reportFields(originalParagraphs, {}, mark);
        return;
    }
    if (original->followsBaselineGrid() != result->followsBaselineGrid()) {
        QList<NodeId> members;
        for (const TextFrameGeometry& f : m_frames)
            members << f.id;
        ed.setTextBaselineGrid(members, result->followsBaselineGrid());
    }
    const std::size_t undoMark = ed.document().undoMark();
    if (original->paragraphs() != result->paragraphs() || original->hyphenate() != result->hyphenate()) {
        const QList<TextParagraph> paragraphs = result->paragraphs();
        const bool hyphenate = result->hyphenate();
        ed.modifyText(target, [&paragraphs, hyphenate, makeGrowing](TextObject& t) {
            t.setParagraphs(paragraphs);
            t.setHyphenate(hyphenate);
            if (makeGrowing)
                t.setAutoHeight(true); // «Einfach»: fester Rahmen wird zum Textfeld
        }, QObject::tr("Text bearbeiten"));
    }
    if (!newValues.isEmpty() && ed.labelValueSink()) {
        ed.labelValueSink()(newValues);
        // Vorlage und Zelle: ein Rückgängig-Schritt
        ed.document().mergeUndo(undoMark, QObject::tr("Text bearbeiten"));
    }
    reportFields(originalParagraphs, result->paragraphs(), undoMark);
    ed.setSelection({ed.document().find(select) ? select : target});
}

void TextTool::beginLinking(NodeId from, bool returnToPick)
{
    finishEditing();
    const auto* text = m_canvas.editor().document().findAs<TextObject>(from);
    if (!text || text->kind() != TextObject::Kind::Paragraph)
        return;
    m_linkFrom = from;
    m_linkReturnToPick = returnToPick;
    m_dragging = false;
    m_canvas.setCursor(Qt::DragLinkCursor);
    m_canvas.update();
}

void TextTool::endLinking()
{
    if (!linking())
        return;
    m_linkFrom = 0;
    m_dragging = false;
    m_canvas.setCursor(Qt::IBeamCursor);
    m_canvas.update();
}

void TextTool::finishLinking(const QPointF& doc)
{
    Editor& ed = m_canvas.editor();
    const NodeId from = m_linkFrom;
    const bool back = m_linkReturnToPick;
    const QRectF r = QRectF(m_start, doc).normalized();
    endLinking();
    bool done = false;
    if (r.width() >= m_canvas.pixelsToDoc(4.0) && r.height() >= m_canvas.pixelsToDoc(4.0)) {
        done = ed.linkNewTextFrame(from, r) != InvalidNodeId;
    } else if (const auto* hit = node_cast<TextObject>(ed.objectAt(doc, m_canvas.pixelsToDoc(3.0)))) {
        done = ed.linkTextFrame(from, hit->id());
        if (done)
            ed.setSelection({hit->id()});
    } else if (!ed.objectAt(doc, m_canvas.pixelsToDoc(3.0))) {
        // Klick ins Leere: neuer Rahmen in der Grösse des bisherigen
        if (const auto* source = ed.document().findAs<TextObject>(from))
            done = ed.linkNewTextFrame(from, QRectF(doc, source->frameSize())) != InvalidNodeId;
    }
    Q_UNUSED(done);
    if (back)
        m_canvas.setTool(ToolId::Pick);
}

CharFormat TextTool::currentFormat() const
{
    if (!editing())
        return {};
    QTextCursor c = m_cursor;
    if (c.hasSelection()) {
        // Format des ersten markierten Zeichens
        const int start = c.selectionStart();
        c.setPosition(start + 1);
    }
    return TextObject::fromQtFormat(c.charFormat());
}

TextParagraph::Align TextTool::currentAlignment() const
{
    return editing() ? TextObject::fromQtAlignment(m_cursor.blockFormat().alignment()) : TextParagraph::Align::Left;
}

void TextTool::applyFormat(const std::function<void(CharFormat&)>& fn)
{
    if (!editing())
        return;
    if (!m_cursor.hasSelection()) {
        CharFormat f = currentFormat();
        fn(f);
        m_cursor.setCharFormat(TextObject::toQtFormat(f));
        if (m_cursor.block().length() <= 1) // leerer Absatz: Zeilenhöhe folgt dem neuen Format
            m_cursor.setBlockCharFormat(TextObject::toQtFormat(f));
        changed();
        return;
    }
    // Jedes Fragment der Markierung für sich, damit nur die geänderte Eigenschaft wechselt
    struct Span {
        int from;
        int to;
        QTextCharFormat format;
    };
    QList<Span> spans;
    const int start = m_cursor.selectionStart();
    const int end = m_cursor.selectionEnd();
    for (QTextBlock block = m_doc->findBlock(start); block.isValid() && block.position() < end; block = block.next()) {
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fragment = it.fragment();
            const int from = std::max(start, fragment.position());
            const int to = std::min(end, fragment.position() + fragment.length());
            if (from < to)
                spans << Span{from, to, fragment.charFormat()};
        }
    }
    m_cursor.beginEditBlock();
    for (const Span& s : spans) {
        CharFormat f = TextObject::fromQtFormat(s.format);
        fn(f);
        QTextCursor c(m_doc.get());
        c.setPosition(s.from);
        c.setPosition(s.to, QTextCursor::KeepAnchor);
        QTextCharFormat format = TextObject::toQtFormat(f);
        // Felder (Seitenzahl …), Textvariablen (Datum, Kolumnentitel, Querverweis, Fussnote, ci: …) und Fussnoten bleiben
        // Platzhalter: ohne ihre Eigenschaft würde aus der Anzeige («‹Impressum›») fester Text (Video 72, ROKA 09.12.)
        for (int property : {TextObject::kFieldFormatProperty, TextObject::kVariableFormatProperty, TextObject::kFootnoteFormatProperty})
            if (s.format.hasProperty(property))
                format.setProperty(property, s.format.property(property));
        c.setCharFormat(format);
    }
    m_cursor.endEditBlock();
    changed();
}

void TextTool::setFollowsBaselineGrid(bool on)
{
    if (!editing())
        return;
    m_proto->setFollowsBaselineGrid(on);
    changed();
}

void TextTool::setHyphenate(bool on)
{
    if (!editing())
        return;
    m_proto->setHyphenate(on);
    changed();
}

bool TextTool::rulerFrame(double* left, double* right, QList<double>* tabs) const
{
    if (!editing() || m_proto->kind() != TextObject::Kind::Paragraph)
        return false;
    const TextFrameGeometry& f = m_frames[caretFrame()];
    const QTransform& t = f.transform;
    if (std::abs(t.m12()) > 1e-9 || std::abs(t.m21()) > 1e-9 || t.m11() <= 0.0)
        return false;
    const QRectF frame = t.mapRect(QRectF(QPointF(0, 0), f.size));
    *left = frame.left();
    *right = frame.right();
    tabs->clear();
    for (const QTextOption::Tab& tab : m_cursor.blockFormat().tabPositions())
        tabs->append(tab.position / TextObject::kUnitsPerMm * t.m11());
    return true;
}

void TextTool::setTabs(const QList<double>& tabs)
{
    if (!editing())
        return;
    QList<double> sorted = tabs;
    std::sort(sorted.begin(), sorted.end());
    QList<QTextOption::Tab> list;
    const QTransform& t = m_frames[caretFrame()].transform;
    const double scale = t.m11() > 0 ? t.m11() : 1.0;
    for (double mm : sorted)
        list << QTextOption::Tab(mm / scale * TextObject::kUnitsPerMm, QTextOption::LeftTab);
    QTextBlockFormat bf;
    bf.setTabPositions(list);
    m_cursor.mergeBlockFormat(bf);
    changed();
}

void TextTool::setAlignment(TextParagraph::Align align)
{
    if (!editing())
        return;
    QTextBlockFormat bf;
    bf.setAlignment(TextObject::toQtAlignment(align));
    m_cursor.mergeBlockFormat(bf);
    changed();
}

void TextTool::applyParagraphFormat(const std::function<void(TextParagraph&)>& fn)
{
    if (!editing())
        return;
    const int start = m_cursor.selectionStart();
    const int end = m_cursor.selectionEnd();
    QTextCursor c(m_doc.get());
    for (QTextBlock block = m_doc->findBlock(start); block.isValid() && block.position() <= end; block = block.next()) {
        TextParagraph p = TextObject::paragraphFormat(block.blockFormat());
        fn(p);
        c.setPosition(block.position());
        c.setBlockFormat(TextObject::blockFormatFor(p));
        if (block.position() + block.length() > end)
            break;
    }
    changed();
}

void TextTool::applyFormatToParagraphs(const std::function<void(CharFormat&)>& fn)
{
    if (!editing())
        return;
    const QTextCursor keep = m_cursor;
    const QTextBlock first = m_doc->findBlock(keep.selectionStart());
    const QTextBlock last = m_doc->findBlock(keep.selectionEnd());
    QTextCursor whole(m_doc.get());
    whole.setPosition(first.position());
    whole.setPosition(last.position() + last.length() - 1, QTextCursor::KeepAnchor);
    m_cursor = whole;
    applyFormat(fn);
    // Nur Formate geändert: Cursor und Markierung bleiben, wo sie waren
    m_cursor = keep;
    changed();
}

TextParagraph TextTool::currentParagraph() const
{
    return editing() ? TextObject::paragraphFormat(m_cursor.blockFormat()) : TextParagraph{};
}

void TextTool::setBullet(bool on)
{
    if (!editing())
        return;
    QTextBlockFormat bf;
    bf.setProperty(TextObject::kBulletProperty, on);
    m_cursor.mergeBlockFormat(bf);
    changed();
}

void TextTool::setDropCap(int lines)
{
    if (!editing())
        return;
    QTextBlockFormat bf;
    bf.setProperty(TextObject::kDropCapProperty, lines);
    m_cursor.mergeBlockFormat(bf);
    changed();
}

void TextTool::mousePress(QMouseEvent* event, const QPointF& doc)
{
    if (linking()) {
        if (event->button() == Qt::LeftButton) {
            m_dragging = true;
            m_start = m_current = doc;
        } else {
            endLinking();
        }
        return;
    }
    // «Einfach» hat kein Werkzeugfach, aus dem man zurück zum Auswahlwerkzeug käme: Ein Klick neben den bearbeiteten
    // Text beendet das Schreiben, schaltet zum Auswahlwerkzeug und wirkt dort (auswählen, Rahmen aufziehen,
    // Kontextmenü). Neue Textrahmen aufziehen gibt es nur in «Fortgeschritten» (ROKA 26.12.2026: man blieb sonst im
    // Textmodus gefangen, jeder Klick zog einen Textrahmen auf)
    if (m_canvas.beginnerHandles() && !(editing() && frameAt(doc) >= 0)) {
        finishEditing();
        m_canvas.setTool(ToolId::Pick);
        m_canvas.pickTool().mousePress(event, doc);
        return;
    }
    if (event->button() == Qt::RightButton && editing() && frameAt(doc) >= 0) {
        // Rechtschreibvorschläge, darunter «Einfügen» (Fussnote, Querverweis, Felder)
        QMenu menu;
        const int at = positionAt(doc);
        const bool spell = fillSpellMenu(menu, at);
        if (m_contextExtension) {
            m_cursor.setPosition(at); // eingefügt wird an der angeklickten Stelle
            if (spell)
                menu.addSeparator();
            m_contextExtension(menu);
        }
        if (!menu.isEmpty())
            menu.exec(QCursor::pos());
        return;
    }
    if (event->button() != Qt::LeftButton)
        return;
    // Klick mit dem Textwerkzeug in eine Tabellenzelle: dort schreiben
    if (!editing() || frameAt(doc) < 0) {
        if (const auto* table = node_cast<TableObject>(m_canvas.editor().objectAt(doc, m_canvas.pixelsToDoc(3.0)));
            table && !m_canvas.editor().isLocked(table->id())) {
            const auto [r, c] = table->cellAt(table->transform().inverted().map(doc));
            if (r >= 0) {
                finishEditing();
                const NodeId id = table->id();
                m_canvas.setTool(ToolId::Table);
                m_canvas.tableTool().beginEditing(id, r, c);
                return;
            }
        }
    }
    if (editing() && m_proto->kind() == TextObject::Kind::Paragraph && !m_canvas.beginnerHandles()) {
        // Untere Lasche eines Rahmens: verknüpfen («Einfach» zeigt keine Laschen, dort schreibt der Klick in den Text)
        const int tab = m_canvas.textLinkTabAt(event->position(), m_frames);
        if (tab >= 0) {
            NodeId from = m_frames[tab].id;
            if (from == 0) { // neuer Text: erst anlegen
                finishEditing();
                from = m_canvas.editor().selection().value(0);
            }
            if (from != 0)
                beginLinking(from, false);
            return;
        }
    }
    if (editing() && frameAt(doc) >= 0) {
        m_selecting = true;
        m_cursor.setPosition(positionAt(doc),
                             event->modifiers() & Qt::ShiftModifier ? QTextCursor::KeepAnchor : QTextCursor::MoveAnchor);
        changed();
        return;
    }
    finishEditing();
    Editor& ed = m_canvas.editor();
    if (const auto* hit = node_cast<TextObject>(ed.objectAt(doc, m_canvas.pixelsToDoc(3.0)))) {
        beginEditing(hit->id(), doc);
        m_selecting = editing();
        return;
    }
    m_dragging = true;
    m_start = m_current = doc;
}

void TextTool::mouseMove(QMouseEvent*, const QPointF& doc)
{
    if (m_selecting && editing()) {
        m_cursor.setPosition(positionAt(doc), QTextCursor::KeepAnchor);
        changed();
        return;
    }
    if (m_dragging) {
        m_current = doc;
        m_canvas.update();
    }
}

void TextTool::mouseRelease(QMouseEvent* event, const QPointF& doc)
{
    if (event->button() != Qt::LeftButton)
        return;
    if (m_selecting) {
        m_selecting = false;
        return;
    }
    if (!m_dragging)
        return;
    m_dragging = false;
    m_current = doc;
    if (linking()) {
        finishLinking(doc);
        return;
    }
    const QRectF r = QRectF(m_start, m_current).normalized();
    // Vorgaben: Eigenschaftsleiste, im CI-Dokument der Grund-Absatzstil des CI (ROKA 08.12.)
    const Editor& editor = m_canvas.editor();
    const CharFormat artistic = editor.textDefaults(TextObject::Kind::Artistic);
    const CharFormat paragraph = editor.textDefaults(TextObject::Kind::Paragraph);
    std::unique_ptr<TextObject> proto;
    if (r.width() < m_canvas.pixelsToDoc(4.0) || r.height() < m_canvas.pixelsToDoc(4.0)) {
        // Grafiktext: Grundlinie der ersten Zeile am Klickpunkt
        proto = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        proto->setPlainText(QString(), artistic);
        const QFontMetricsF metrics(TextObject::toQtFormat(artistic).font());
        proto->setTransform(QTransform::fromTranslate(m_start.x(), m_start.y() - metrics.ascent() / TextObject::kUnitsPerMm));
    } else {
        proto = std::make_unique<TextObject>(TextObject::Kind::Paragraph, r.size());
        proto->setPlainText(QString(), paragraph);
        if (const int keep = Options::instance().integer(QStringLiteral("ws/text/keepLines")); keep > 1) {
            QList<TextParagraph> ps = proto->paragraphs();
            for (TextParagraph& p : ps)
                p.keepFirst = p.keepLast = keep;
            proto->setParagraphs(ps);
        }
        proto->setTransform(QTransform::fromTranslate(r.left(), r.top()));
    }
    editor.prepareNewText(*proto);
    proto->setStyle(editor.newTextStyle());
    m_canvas.editor().clearSelection();
    const TextFrameGeometry frame{0, proto->transform(), proto->frameSize(), true};
    startEditing(std::move(proto), 0, {frame});
}

void TextTool::mouseDoubleClick(QMouseEvent*, const QPointF& doc)
{
    if (!editing() || frameAt(doc) < 0)
        return;
    m_cursor.setPosition(positionAt(doc));
    m_cursor.select(QTextCursor::WordUnderCursor);
    m_selecting = false;
    changed();
}

bool TextTool::keyPress(QKeyEvent* e)
{
    if (linking()) {
        if (e->key() == Qt::Key_Escape) {
            const bool back = m_linkReturnToPick;
            endLinking();
            if (back)
                m_canvas.setTool(ToolId::Pick);
        }
        return true;
    }
    if (!editing())
        return false;
    const bool ctrl = e->modifiers() & Qt::ControlModifier;
    const auto mode = e->modifiers() & Qt::ShiftModifier ? QTextCursor::KeepAnchor : QTextCursor::MoveAnchor;
    auto move = [&](QTextCursor::MoveOperation op) {
        m_cursor.movePosition(op, mode);
        changed();
        return true;
    };
    // Zeilenweise Bewegung nach dem eigenen Satz (über Rahmengrenzen hinweg)
    auto moveTo = [&](int position) {
        m_cursor.setPosition(position, mode);
        changed();
        return true;
    };

    if (e->matches(QKeySequence::Undo)) {
        m_doc->undo(&m_cursor);
        changed();
        return true;
    }
    if (e->matches(QKeySequence::Redo)) {
        m_doc->redo(&m_cursor);
        changed();
        return true;
    }
    if (e->matches(QKeySequence::SelectAll)) {
        m_cursor.select(QTextCursor::Document);
        changed();
        return true;
    }
    if (e->matches(QKeySequence::Copy) || e->matches(QKeySequence::Cut)) {
        if (m_cursor.hasSelection()) {
            QGuiApplication::clipboard()->setText(m_cursor.selectedText().replace(QChar::ParagraphSeparator, QLatin1Char('\n')));
            if (e->matches(QKeySequence::Cut))
                m_cursor.removeSelectedText();
            changed();
        }
        return true;
    }
    if (e->matches(QKeySequence::Paste)) {
        plainAfterField(m_cursor);
        m_cursor.insertText(QGuiApplication::clipboard()->text());
        changed();
        return true;
    }
    if (ctrl && e->key() == Qt::Key_H && !(e->modifiers() & Qt::AltModifier) && m_linkRequest) {
        m_linkRequest();
        return true;
    }
    if (ctrl && (e->key() == Qt::Key_B || e->key() == Qt::Key_I || e->key() == Qt::Key_U)) {
        const CharFormat now = currentFormat();
        const int key = e->key();
        applyFormat([&now, key](CharFormat& f) {
            if (key == Qt::Key_B)
                f.bold = !now.bold;
            else if (key == Qt::Key_I)
                f.italic = !now.italic;
            else
                f.underline = !now.underline;
        });
        return true;
    }

    switch (e->key()) {
    case Qt::Key_Escape:
        finishEditing();
        if (m_canvas.beginnerHandles()) // «Einfach»: zurück zum Auswahlwerkzeug, der Text bleibt ausgewählt
            m_canvas.setTool(ToolId::Pick);
        return true;
    case Qt::Key_Return:
    case Qt::Key_Enter: {
        // Stil für folgenden Absatz (Absatzstil «next»): nur am Absatzende, wie in der Textverarbeitung
        const QString style = currentParagraph().style;
        const bool atEnd = m_cursor.atBlockEnd() && !m_cursor.hasSelection();
        typeText(QStringLiteral("\n"));
        if (atEnd && !style.isEmpty()) {
            const StyleSheet sheet = m_canvas.editor().styles();
            const ParagraphStyle* s = sheet.paragraph(style);
            if (s && !s->next.isEmpty() && s->next != style)
                if (const ParagraphStyle* next = sheet.paragraph(s->next)) {
                    const QString name = next->name;
                    applyParagraphFormat([&sheet, name](TextParagraph& p) { sheet.applyParagraph(p, name); });
                    const CharFormat chars = next->chars;
                    applyFormatToParagraphs([chars](CharFormat& f) { f = chars; });
                    QTextCharFormat cf = m_cursor.charFormat();
                    cf.merge(TextObject::toQtFormat(chars));
                    m_cursor.setCharFormat(cf);
                }
        }
        return true;
    }
    case Qt::Key_Tab:
        plainAfterField(m_cursor);
        m_cursor.insertText(QStringLiteral("\t"));
        changed();
        return true;
    case Qt::Key_Backspace:
        if (!m_cursor.hasSelection() && ctrl)
            m_cursor.movePosition(QTextCursor::PreviousWord, QTextCursor::KeepAnchor);
        if (m_cursor.hasSelection())
            m_cursor.removeSelectedText();
        else
            m_cursor.deletePreviousChar();
        changed();
        return true;
    case Qt::Key_Delete:
        if (!m_cursor.hasSelection() && ctrl)
            m_cursor.movePosition(QTextCursor::NextWord, QTextCursor::KeepAnchor);
        if (m_cursor.hasSelection())
            m_cursor.removeSelectedText();
        else
            m_cursor.deleteChar();
        changed();
        return true;
    case Qt::Key_Left: return move(ctrl ? QTextCursor::PreviousWord : QTextCursor::Left);
    case Qt::Key_Right: return move(ctrl ? QTextCursor::NextWord : QTextCursor::Right);
    case Qt::Key_Up: return moveTo(flow().lineAbove(m_cursor.position()));
    case Qt::Key_Down: return moveTo(flow().lineBelow(m_cursor.position()));
    case Qt::Key_Home: return ctrl ? move(QTextCursor::Start) : moveTo(flow().lineStart(m_cursor.position()));
    case Qt::Key_End: return ctrl ? move(QTextCursor::End) : moveTo(flow().lineEnd(m_cursor.position()));
    default:
        break;
    }
    // Druckbare Zeichen; AltGr (Strg+Alt unter Windows) liefert z.B. @ und €
    const QString text = e->text();
    const bool altGr = (e->modifiers() & Qt::ControlModifier) && (e->modifiers() & Qt::AltModifier);
    if (!text.isEmpty() && text.at(0).isPrint() && (!ctrl || altGr))
        typeText(text);
    // Alle übrigen Tasten bleiben beim Text, damit z.B. Buchstaben-Kürzel kein Werkzeug wechseln
    return true;
}

QList<SpellChecker::Range> TextTool::spellingErrors() const
{
    if (!editing())
        return {};
    const Options& o = Options::instance();
    SpellChecker& sc = SpellChecker::instance();
    if (m_spellRevision != m_doc->revision() || m_spellLanguage != sc.language()) {
        m_spellErrors = sc.check(m_doc->toPlainText(), o.flag(QStringLiteral("ws/text/spell/showIgnored")));
        dropPlaceholders(m_spellErrors, *m_doc);
        m_spellRevision = m_doc->revision();
        m_spellLanguage = sc.language();
    }
    QList<SpellChecker::Range> result = m_spellErrors;
    // Das Wort direkt vor der Schreibmarke wird erst nach dem Weitertippen geprüft
    if (!m_cursor.hasSelection()) {
        const int pos = m_cursor.position();
        result.removeIf([pos](const SpellChecker::Range& r) { return pos >= r.start && pos <= r.start + r.length; });
    }
    return result;
}

void TextTool::replaceRange(int start, int length, const QString& text)
{
    if (!editing())
        return;
    QTextCursor c(m_doc.get());
    c.setPosition(start);
    c.setPosition(start + length, QTextCursor::KeepAnchor);
    c.insertText(text);
    m_cursor.setPosition(start + int(text.size()));
    changed();
}

bool TextTool::fillSpellMenu(QMenu& menu, int position)
{
    if (!editing())
        return false;
    const QString plain = m_doc->toPlainText();
    SpellChecker& sc = SpellChecker::instance();
    const SpellChecker::Range w = SpellChecker::wordAt(plain, position);
    if (w.length == 0)
        return false;
    const QString word = plain.mid(w.start, w.length);
    if (sc.isCorrect(word))
        return false;
    const Options& o = Options::instance();
    const QStringList suggestions = sc.suggestions(word, std::max(1, o.integer(QStringLiteral("ws/text/spell/suggestions"))));
    for (const QString& s : suggestions) {
        QAction* a = menu.addAction(s);
        QFont f = a->font();
        f.setBold(true);
        a->setFont(f);
        QObject::connect(a, &QAction::triggered, &menu, [this, w, s, word] {
            replaceRange(w.start, w.length, s);
            // "Korrekturen der Blitzkorrektur hinzufügen"
            Options& opt = Options::instance();
            if (opt.flag(QStringLiteral("ws/text/spell/addToAutocorrect"))) {
                QString list = opt.value(QStringLiteral("ws/text/autocorrect/replacements")).toString();
                if (!list.isEmpty())
                    list += QLatin1Char('\n');
                opt.set(QStringLiteral("ws/text/autocorrect/replacements"), list + word + QLatin1Char('=') + s);
            }
        });
    }
    if (suggestions.isEmpty())
        menu.addAction(QObject::tr("(Keine Vorschläge)"))->setEnabled(false);
    menu.addSeparator();
    QObject::connect(menu.addAction(QObject::tr("Alle ignorieren")), &QAction::triggered, &menu, [this, word] {
        SpellChecker::instance().ignore(word);
        m_spellRevision = -1;
        m_canvas.update();
    });
    QObject::connect(menu.addAction(QObject::tr("Zum Wörterbuch hinzufügen")), &QAction::triggered, &menu, [this, word] {
        SpellChecker::instance().addToUserDictionary(word);
        m_spellRevision = -1;
        m_canvas.update();
    });
    return true;
}

void TextTool::insertField(char16_t field)
{
    if (!editing())
        return;
    QTextCharFormat cf = m_cursor.charFormat();
    cf.setProperty(TextObject::kFieldFormatProperty, int(field));
    m_cursor.insertText(QStringLiteral("#"), cf);
    plainAfterField(m_cursor);
    changed();
}

void TextTool::insertVariable(const QString& spec)
{
    if (!editing() || spec.isEmpty())
        return;
    QTextCharFormat cf = m_cursor.charFormat();
    cf.clearProperty(TextObject::kFieldFormatProperty);
    cf.setProperty(TextObject::kVariableFormatProperty, spec);
    m_cursor.insertText(TextObject::variableLabel(spec), cf);
    plainAfterField(m_cursor);
    changed();
}

void TextTool::insertCrossReference(const QString& anchor, int form)
{
    if (!editing() || anchor.isEmpty())
        return;
    const QString page = QStringLiteral("ref:") + anchor + QStringLiteral(":page");
    const QString text = QStringLiteral("ref:") + anchor + QStringLiteral(":text");
    switch (form) {
    case 0: // Seitenzahl
        insertVariable(page);
        break;
    case 1: // Text
        insertVariable(text);
        break;
    case 2: // «Text», Seite n
        typeText(QStringLiteral("\u00AB"));
        insertVariable(text);
        typeText(QStringLiteral("\u00BB, ") + QObject::tr("Seite") + QLatin1Char(' '));
        insertVariable(page);
        break;
    default: // siehe Seite n
        typeText(QObject::tr("siehe Seite") + QLatin1Char(' '));
        insertVariable(page);
        break;
    }
}

void TextTool::typeText(const QString& text)
{
    if (!editing())
        return;
    if ((text == QLatin1String("\n") || (text.size() == 1 && text.at(0).isSpace())) && !m_cursor.hasSelection())
        autoLinkBeforeCursor();
    plainAfterField(m_cursor);
    m_cursor.beginEditBlock();
    if (text.size() == 1 && !m_cursor.hasSelection()) {
        const QString before = m_cursor.block().text().left(m_cursor.positionInBlock());
        const autocorrect::Edit fix = autocorrect::onType(before, text.at(0), Options::instance().autocorrectSettings());
        if (fix.remove > 0)
            m_cursor.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor, fix.remove);
        if (!fix.insert.isEmpty() || fix.remove > 0)
            m_cursor.insertText(fix.insert);
    } else if (text != QLatin1String("\n")) {
        m_cursor.insertText(text);
    }
    if (text == QLatin1String("\n"))
        m_cursor.insertBlock();
    m_cursor.endEditBlock();
    changed();
}

namespace {

void drawWave(QPainter& p, const QPointF& a, const QPointF& e)
{
    const QPointF along = e - a;
    const double len = std::hypot(along.x(), along.y());
    if (len < 2.0)
        return;
    const QPointF dir = along / len, normal(-dir.y(), dir.x());
    QPolygonF wave;
    for (double t = 0; t <= len; t += 2.0)
        wave << a + dir * t + normal * (int(t / 2.0) % 2 == 0 ? -1.2 : 1.2);
    p.drawPolyline(wave);
}

} // namespace

void TextTool::paintOtherSpelling(QPainter& p) const
{
    const Editor& ed = m_canvas.editor();
    SpellChecker& sc = SpellChecker::instance();
    QList<NodeId> editedChain;
    for (const TextFrameGeometry& f : m_frames)
        editedChain << f.id;
    std::function<void(const Node&)> visit = [&](const Node& n) {
        if (const auto* t = node_cast<TextObject>(&n)) {
            if (t->kind() != TextObject::Kind::Paragraph || !t->chain().isEmpty() || editedChain.contains(t->id()))
                return;
            const std::unique_ptr<QTextDocument> d = t->toDocument();
            const QString text = d->toPlainText();
            const QString key = text + QStringLiteral("|%1x%2|").arg(t->frameSize().width()).arg(t->frameSize().height()) + sc.language();
            OtherErrors& cache = m_otherErrors[t->id()];
            if (cache.key != key) {
                cache.key = key;
                cache.lines.clear();
                QList<SpellChecker::Range> errors = sc.check(text);
                dropPlaceholders(errors, *d);
                if (!errors.isEmpty()) {
                    const TextFlow f(*d, {t->frameSize()}, true, {t->baselineGridLines()}, {t->flowOptions().value(0)});
                    for (const SpellChecker::Range& r : errors)
                        for (const QPolygonF& poly : f.selection(0, r.start, r.start + r.length).toSubpathPolygons()) {
                            const QRectF b = poly.boundingRect();
                            cache.lines << QLineF(b.bottomLeft(), b.bottomRight());
                        }
                }
            }
            const QTransform toScreen = t->transform() * m_canvas.viewTransform();
            for (const QLineF& l : std::as_const(cache.lines))
                drawWave(p, toScreen.map(l.p1()), toScreen.map(l.p2()));
            return;
        }
        for (int i = 0; i < n.childCount(); ++i)
            visit(*n.child(i));
    };
    p.save();
    p.setPen(QPen(QColor(0xe0, 0x20, 0x20), 1.0));
    visit(ed.currentPage());
    p.restore();
}

void TextTool::syncFrames()
{
    if (!editing() || m_target == 0)
        return;
    QList<TextFrameGeometry> now = m_canvas.textChainGeometry(m_target);
    if (now.size() != m_frames.size())
        return;
    if (!now.isEmpty() && m_anchorShift != 0.0) // beim Tippen nachgeführter Anker des Grafiktexts
        now[0].transform = QTransform::fromTranslate(m_anchorShift, 0) * now[0].transform;
    if (!now.isEmpty() && m_makeGrowing)
        now[0].autoHeight = true; // wächst beim Tippen («Einfach»)
    bool moved = false, resized = false;
    for (int i = 0; i < now.size(); ++i) {
        moved = moved || now[i].transform != m_frames[i].transform || now[i].visible != m_frames[i].visible;
        // Mitwachsender Rahmen: die Höhe kommt beim Tippen aus der Arbeitskopie, nur die Breite zählt
        if (now[i].autoHeight && m_frames[i].autoHeight)
            resized = resized || std::abs(now[i].size.width() - m_frames[i].size.width()) > 1e-9;
        else
            resized = resized || now[i].size != m_frames[i].size || now[i].autoHeight != m_frames[i].autoHeight;
    }
    if (!moved && !resized)
        return;
    for (int i = 0; i < now.size(); ++i)
        if (!resized && now[i].autoHeight)
            now[i].size = m_frames[i].size;
    m_frames = now;
    if (resized)
        m_flow.reset();
}

void TextTool::paintOverlay(QPainter& p)
{
    syncFrames();
    p.save();
    const QTransform view = m_canvas.viewTransform();
    if (m_dragging) {
        QPen pen(Canvas::previewColor(), 1.0, Qt::DashLine);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawRect(view.mapRect(QRectF(m_start, m_current).normalized()));
    }
    if (linking())
        m_canvas.paintTextChain(p, m_canvas.textChainGeometry(m_linkFrom), std::nullopt);
    if (editing()) {
        const bool paragraph = m_proto->kind() == TextObject::Kind::Paragraph;
        const Style& s = m_proto->style();
        const TextFlow& f = flow();
        const TextFlow::Caret caret = f.caret(m_cursor.position());
        for (int i = 0; i < m_frames.size(); ++i) {
            if (!m_frames[i].visible)
                continue;
            const QTransform toScreen = m_frames[i].transform * view;
            // Mengentextrahmen gestrichelt
            if (paragraph) {
                p.setPen(QPen(QColor(0x50, 0x50, 0x50), 1.0, Qt::DashLine));
                p.setBrush(Qt::NoBrush);
                p.drawPolygon(toScreen.map(QPolygonF(frameRect(i))));
            }
            // Text der Arbeitskopie
            for (const TextObject::Piece& piece : f.pieces(i)) {
                if (piece.color) {
                    p.fillPath(toScreen.map(piece.path), piece.color->toQColor());
                } else if (!s.fill.isNone()) {
                    QBrush brush = s.fill.brush(piece.path.boundingRect());
                    brush.setTransform(brush.transform() * toScreen);
                    p.fillPath(toScreen.map(piece.path), brush);
                }
            }
            // Rechtschreibfehler: rote Wellenlinie unter dem Wort, ignorierte grau
            if (Options::instance().flag(QStringLiteral("ws/text/spell/auto"))) {
                for (const SpellChecker::Range& r : spellingErrors()) {
                    const QPainterPath area = f.selection(i, r.start, r.start + r.length);
                    if (area.isEmpty())
                        continue;
                    p.setPen(QPen(r.ignored ? QColor(0x90, 0x90, 0x90) : QColor(0xe0, 0x20, 0x20), 1.0));
                    p.setBrush(Qt::NoBrush);
                    for (const QPolygonF& poly : area.toSubpathPolygons()) {
                        const QRectF b = poly.boundingRect();
                        drawWave(p, toScreen.map(b.bottomLeft()), toScreen.map(b.bottomRight()));
                    }
                }
            }
            // Links: feine gepunktete Linie darunter (nur am Bildschirm, nicht im Druck)
            for (const auto& [from, to, url] : linkRanges()) {
                p.setPen(QPen(QColor(0x2f, 0x6f, 0xcf), 1.0, Qt::DotLine));
                for (const QPolygonF& poly : f.selection(i, from, to).toSubpathPolygons()) {
                    const QRectF b = poly.boundingRect();
                    p.drawLine(toScreen.map(QPointF(b.left(), b.bottom())), toScreen.map(QPointF(b.right(), b.bottom())));
                }
            }
            // Markierung
            if (m_cursor.hasSelection()) {
                p.setPen(Qt::NoPen);
                p.setBrush(QColor(0x3d, 0x7b, 0xd6, 90));
                p.drawPath(toScreen.map(f.selection(i, m_cursor.selectionStart(), m_cursor.selectionEnd())));
            }
            // Schreibmarke
            if (caret.frame == i) {
                p.setPen(QPen(Qt::black, 1.5));
                p.drawLine(toScreen.map(caret.top), toScreen.map(caret.top + QPointF(0, caret.height)));
            }
        }
        if (paragraph)
            m_canvas.paintTextChain(p, m_frames, f.overflows());
    }
    const Options& o = Options::instance();
    if (o.flag(QStringLiteral("ws/text/spell/auto")) && o.integer(QStringLiteral("ws/text/spell/visibility")) == 0)
        paintOtherSpelling(p);
    p.restore();
}

// --- Links im Text (ROKA 15.12.2026) -----------------------------------------------------------------------------

QList<std::tuple<int, int, QString>> TextTool::linkRanges() const
{
    QList<std::tuple<int, int, QString>> out;
    if (!editing())
        return out;
    for (QTextBlock block = m_doc->begin(); block.isValid(); block = block.next())
        for (auto it = block.begin(); !it.atEnd(); ++it) {
            const QTextFragment fr = it.fragment();
            if (!fr.isValid() || !fr.charFormat().isAnchor() || fr.charFormat().anchorHref().isEmpty())
                continue;
            const QString url = fr.charFormat().anchorHref();
            if (!out.isEmpty() && std::get<2>(out.last()) == url && std::get<1>(out.last()) == fr.position())
                std::get<1>(out.last()) = fr.position() + fr.length();
            else
                out << std::tuple{fr.position(), fr.position() + fr.length(), url};
        }
    return out;
}

bool TextTool::selectForLink()
{
    if (!editing())
        return false;
    if (m_cursor.hasSelection())
        return true;
    const int pos = m_cursor.position();
    // In einem Link (auch direkt dahinter): den ganzen Link
    for (const auto& [from, to, url] : linkRanges())
        if (pos >= from && pos <= to) {
            m_cursor.setPosition(from);
            m_cursor.setPosition(to, QTextCursor::KeepAnchor);
            changed();
            return true;
        }
    // Sonst das Wort bis zu den Leerzeichen (eine Webadresse ist ein Wort)
    const QTextBlock block = m_cursor.block();
    const QString line = block.text();
    int a = m_cursor.positionInBlock(), b = a;
    while (a > 0 && !line.at(a - 1).isSpace())
        --a;
    while (b < line.size() && !line.at(b).isSpace())
        ++b;
    if (a == b)
        return false;
    m_cursor.setPosition(block.position() + a);
    m_cursor.setPosition(block.position() + b, QTextCursor::KeepAnchor);
    changed();
    return true;
}

void TextTool::autoLinkBeforeCursor()
{
    if (!Options::instance().flag(QStringLiteral("ws/text/autocorrect/hyperlink")))
        return;
    const QString before = m_cursor.block().text().left(m_cursor.positionInBlock());
    const std::optional<hyperlink::Found> found = hyperlink::trailingAddress(before);
    if (!found)
        return;
    QTextCursor c(m_doc.get());
    c.setPosition(m_cursor.block().position() + found->start);
    c.setPosition(m_cursor.block().position() + found->start + found->length, QTextCursor::KeepAnchor);
    // Schon verlinkt (auch von Hand anders): so lassen
    QTextCursor probe(c);
    probe.setPosition(c.selectionStart() + 1);
    if (probe.charFormat().isAnchor())
        return;
    QTextCharFormat link;
    link.setAnchor(true);
    link.setAnchorHref(found->url);
    c.mergeCharFormat(link);
}

} // namespace vek
