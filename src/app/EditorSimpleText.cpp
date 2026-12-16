// «Einfach»: Textfeld mit Umbruch, Griffe für Einsteiger, «An Seite ausrichten» und «Format übertragen»
// (ROKA 15.12.2026, Lücken zum Online-Gestaltungsprogramm, Teil A)
#include "Editor.h"

#include "ImageObject.h"
#include "Transaction.h"

#include <QJsonObject>

#include <cmath>

namespace vek {

void Editor::scaleTextContent(TextObject& text, double s)
{
    if (s <= 0.0 || std::abs(s - 1.0) < 1e-9)
        return;
    // Der Rahmen nimmt eine Skalierung auf, die Schrift nicht: Grösse, Abstände und Einzüge mitnehmen
    text.applyToAll([s](CharFormat& f) { f.sizePt *= s; });
    text.applyToParagraphs([s](TextParagraph& p) {
        p.spaceBefore *= s;
        p.spaceAfter *= s;
        p.indentLeft *= s;
        p.indentRight *= s;
        p.indentFirst *= s;
        for (double& t : p.tabs)
            t *= s;
    });
}

bool Editor::textWidthAdjustable(const TextObject& text)
{
    if (text.onPath() || text.hasEnvelope())
        return false;
    // Nur ungedreht, ungespiegelt und (Grafiktext) gleichmässig skaliert: dann ist die Breite eine Breite
    const QTransform& t = text.transform();
    if (std::abs(t.m12()) > 1e-9 || std::abs(t.m21()) > 1e-9 || t.m11() <= 0.0 || t.m22() <= 0.0)
        return false;
    return std::abs(t.m11() - t.m22()) <= 1e-6 * std::max(t.m11(), t.m22());
}

bool Editor::setTextFrameSpan(NodeId id, double left, double right, bool keepRight, const QString& label)
{
    const auto* text = m_doc->findAs<TextObject>(id);
    if (!text || isLocked(id) || !textWidthAdjustable(*text))
        return false;
    if (left > right)
        std::swap(left, right);
    const QTransform t = text->transform();
    const double scale = t.m11();
    // Mindestens ein Geviert der Schrift breit, sonst stünde jeder Buchstabe auf einer eigenen Zeile
    const CharFormat first = text->paragraphs().first().runs.first().format;
    const double minimum = std::max(2.0, first.sizePt * 25.4 / 72.0 * scale);
    const double width = std::max(minimum, right - left);
    if (keepRight)
        left = right - width; // linker Griff: die rechte Kante bleibt
    Transaction tx(*m_doc, label);
    tx.modify<TextObject>(id, [&](TextObject& o) {
        if (o.kind() == TextObject::Kind::Artistic) {
            // Grafiktext wird zum Textfeld: gleiche Schrift (die Skalierung der Matrix geht in die Schriftgrösse), Lage
            // oben links bleibt, die Höhe folgt dem Text
            QJsonObject json;
            o.writeProperties(json);
            json[QStringLiteral("kind")] = QStringLiteral("paragraph");
            json[QStringLiteral("width")] = width;
            json[QStringLiteral("height")] = 1.0;
            json[QStringLiteral("autoHeight")] = true;
            o.readProperties(json);
            scaleTextContent(o, scale);
            o.setTransform(QTransform::fromTranslate(left, t.dy()));
        } else {
            o.setFrameSize(QSizeF(width, o.frameSize().height()));
            o.setTransform(QTransform::fromTranslate(left, t.dy()));
        }
    });
    tx.commit();
    return true;
}

void Editor::scaleSelectionWithText(const QTransform& m, double s, const QString& label)
{
    const QList<NodeId> ids = topLevelSelection();
    if (ids.isEmpty() || m.isIdentity())
        return;
    s = std::abs(s);
    // Mengentext und Textfelder (auch in Gruppen): die Schrift wächst mit wie die Form
    std::function<void(Node&)> scaleTexts = [&](Node& n) {
        if (auto* t = dynamic_cast<TextObject*>(&n); t && t->kind() == TextObject::Kind::Paragraph)
            scaleTextContent(*t, s);
        for (int i = 0; i < n.childCount(); ++i)
            scaleTexts(*n.child(i));
    };
    Transaction tx(*m_doc, label);
    for (NodeId id : ids)
        tx.modifySubtree<DrawObject>(id, [&](DrawObject& o) {
            o.applyTransform(m);
            scaleTexts(o);
        });
    tx.commit();
}

void Editor::alignSelectionToPage(align::H h, align::V v)
{
    if (topLevelSelection().isEmpty() || (h == align::H::None && v == align::V::None))
        return;
    // Die Auswahl als Ganzes (mehrere Objekte behalten ihre Lage zueinander)
    const QPointF d = align::offset(selectionBounds(), QRectF(QPointF(0, 0), currentPage().size()), h, v);
    if (std::abs(d.x()) < 1e-9 && std::abs(d.y()) < 1e-9)
        return;
    transformSelection(QTransform::fromTranslate(d.x(), d.y()), tr("An Seite ausrichten"));
}

bool Editor::transferFormat(NodeId source, NodeId target)
{
    const auto* src = m_doc->findAs<DrawObject>(source);
    const auto* dst = m_doc->findAs<DrawObject>(target);
    if (!src || !dst || source == target || isLocked(target))
        return false;
    const auto* srcText = node_cast<TextObject>(src);
    const auto* dstText = node_cast<TextObject>(dst);
    const bool images = node_cast<ImageObject>(src) || node_cast<ImageObject>(dst);
    const std::size_t mark = m_doc->undoMark();
    const int outline = CopyOutlinePen | CopyOutlineColor;
    if (images) {
        copyPropertiesTo(source, target, outline); // Bild: Rand und Transparenz, keine Füllung
    } else if (bool(srcText) == bool(dstText)) {
        copyPropertiesTo(source, target, outline | CopyFill | (srcText ? CopyText : 0));
    } else {
        // Text und Form: die Farbe wandert (Textfarbe <-> Füllung), dazu die Kontur
        copyPropertiesTo(source, target, outline);
        std::optional<Color> color;
        if (srcText) {
            const CharFormat f = srcText->paragraphs().first().runs.first().format;
            color = f.color ? f.color : srcText->style().fill.representativeColor();
        } else {
            color = src->style().fill.representativeColor();
        }
        if (color) {
            if (dstText)
                modifyText(target, [color](TextObject& t) { t.applyToAll([color](CharFormat& f) {
                                                                 f.color = color;
                                                                 f.colorStyle.clear();
                                                             }); },
                           tr("Format übertragen"));
            else
                modifyObject(target, [color](DrawObject& o) { o.editStyle([color](Style& s) { s.fill = Fill::solid(*color); }); },
                             tr("Format übertragen"));
        }
    }
    // Transparenz gehört zum Format
    if (src->effect(Effect::Transparency) != m_doc->findAs<DrawObject>(target)->effect(Effect::Transparency)) {
        const Ramp ramp = src->effect(Effect::Transparency);
        modifyObject(target, [ramp](DrawObject& o) { o.setEffect(Effect::Transparency, ramp); }, tr("Format übertragen"));
    }
    if (m_doc->undoMark() == mark)
        return false;
    m_doc->mergeUndo(mark, tr("Format übertragen"));
    return true;
}

} // namespace vek
