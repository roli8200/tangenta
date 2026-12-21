#include "LabelValues.h"

#include <QRegularExpression>

#include <algorithm>

namespace vek::labelfill {

namespace {

const QRegularExpression& fieldPattern()
{
    // wie TextObject (TextObject.cpp, mergePattern): {Feldname} und «Feldname» aus älteren Dokumenten
    static const QRegularExpression re(QStringLiteral("\\{([^{}\n]{1,64})\\}|«([^«»\n]{1,64})»"));
    return re;
}

int paragraphLength(const TextParagraph& p)
{
    int n = 0;
    for (const TextRun& r : p.runs)
        n += int(r.text.size());
    return n;
}

QString flat(const QList<TextParagraph>& paragraphs)
{
    QStringList parts;
    for (const TextParagraph& p : paragraphs) {
        QString t;
        for (const TextRun& r : p.runs)
            t += r.text;
        parts << t;
    }
    return parts.join(QLatin1Char('\n'));
}

// Benachbarte Läufe mit gleichem Format zusammenfassen (die Vorlage soll so aussehen wie vor dem Schreiben)
void normalize(TextParagraph& p)
{
    QList<TextRun> out;
    for (const TextRun& r : std::as_const(p.runs)) {
        if (!out.isEmpty() && out.last().format == r.format)
            out.last().text += r.text;
        else
            out.append(r);
    }
    if (out.isEmpty())
        out.append(TextRun{});
    p.runs = out;
}

// Zeichen [start, start + len) im Klartext durch text ersetzen; das Format des Ersatzes ist das des Laufs, in dem start liegt
// (bei einer Einfügestelle zwischen zwei Läufen das des vorigen). Reicht der Bereich über Absatzgrenzen, werden die Absätze
// zusammengefasst (der erste behält seine Eigenschaften).
void replaceRange(QList<TextParagraph>& paras, int start, int len, const QString& text)
{
    // Absatz und Lauf des Anfangs und des Endes suchen
    int pos = 0;
    int firstPara = -1, firstOffset = 0, lastPara = -1, lastOffset = 0;
    const int end = start + len;
    for (int i = 0; i < paras.size(); ++i) {
        const int n = paragraphLength(paras[i]);
        if (firstPara < 0 && start <= pos + n) {
            firstPara = i;
            firstOffset = start - pos;
        }
        if (lastPara < 0 && end <= pos + n) {
            lastPara = i;
            lastOffset = end - pos;
        }
        pos += n + 1;
    }
    if (firstPara < 0 || lastPara < 0)
        return;
    TextParagraph merged = paras[firstPara];
    QList<TextRun> head, tail;
    // Format des Ersatzes: bei einem Bereich der Lauf, in dem er beginnt; bei einer Einfügestelle der Lauf davor
    CharFormat format;
    {
        bool have = false;
        int p = 0;
        for (const TextRun& r : paras[firstPara].runs) {
            const int n = int(r.text.size());
            if (!have && (len > 0 ? (firstOffset >= p && firstOffset < p + n) : (firstOffset > p && firstOffset <= p + n))) {
                format = r.format;
                have = true;
            }
            p += n;
        }
        if (!have && !paras[firstPara].runs.isEmpty())
            format = len > 0 ? paras[firstPara].runs.last().format : paras[firstPara].runs.first().format;
    }
    // Kopf: Läufe des ersten Absatzes bis firstOffset
    {
        int p = 0;
        for (const TextRun& r : paras[firstPara].runs) {
            const int n = int(r.text.size());
            if (p + n <= firstOffset) {
                head.append(r);
            } else if (p < firstOffset) {
                TextRun a = r;
                a.text = r.text.left(firstOffset - p);
                head.append(a);
            }
            p += n;
        }
    }
    {
        int p = 0;
        for (const TextRun& r : paras[lastPara].runs) {
            const int n = int(r.text.size());
            if (p >= lastOffset) {
                tail.append(r);
            } else if (p + n > lastOffset) {
                TextRun b = r;
                b.text = r.text.mid(lastOffset - p);
                tail.append(b);
            }
            p += n;
        }
    }
    merged.runs = head;
    if (!text.isEmpty())
        merged.runs.append(TextRun{text, format});
    merged.runs += tail;
    normalize(merged);
    for (int i = lastPara; i > firstPara; --i)
        paras.removeAt(i);
    paras[firstPara] = merged;
}

} // namespace

ValueView valueView(const QList<TextParagraph>& paragraphs, const TextObject::MergeRecord& record)
{
    ValueView view;
    int pos = 0;
    for (const TextParagraph& p : paragraphs) {
        TextParagraph out = p;
        for (TextRun& run : out.runs) {
            QString text;
            int last = 0;
            const QString src = run.text;
            for (auto it = fieldPattern().globalMatch(src); it.hasNext();) {
                const QRegularExpressionMatch m = it.next();
                const QString name = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
                text += src.mid(last, m.capturedStart() - last);
                last = m.capturedEnd();
                if (!record.values.contains(name)) {
                    text += m.captured(0);
                    continue;
                }
                const QString value = record.values.value(name);
                ValuePiece piece;
                piece.pos = pos + int(text.size());
                piece.length = int(value.size());
                piece.field = name;
                piece.token = m.captured(0);
                piece.original = value;
                view.pieces.append(piece);
                text += value;
            }
            text += src.mid(last);
            pos += int(text.size());
            run.text = text;
        }
        pos += 1; // Absatzende
        view.paragraphs.append(out);
    }
    return view;
}

void trackChange(QList<ValuePiece>& pieces, int pos, int removed, int added, const QString& addedText)
{
    const int cend = pos + removed;
    bool wordChars = !addedText.isEmpty();
    for (const QChar c : addedText)
        if (!c.isLetterOrNumber())
            wordChars = false;
    for (ValuePiece& piece : pieces) {
        const int s = piece.pos, e = piece.pos + piece.length;
        if (cend <= s && !(removed == 0 && pos == s)) {
            piece.pos += added - removed; // ganz davor
        } else if (removed == 0 && pos == s) {
            // Einfügen am Anfang: gehört zum festen Text davor; nur ein leerer Wert nimmt es selbst auf
            if (piece.length == 0 && wordChars)
                piece.length += added;
            else
                piece.pos += added;
        } else if (pos >= e) {
            // dahinter; nur Buchstaben und Ziffern, die unmittelbar am Ende eingefügt werden, verlängern den Wert
            if (pos == e && removed == 0 && wordChars)
                piece.length += added;
        } else if (pos >= s && cend <= e) {
            piece.length += added - removed; // im Wert
        } else {
            const int lost = std::min(cend, e) - std::max(pos, s);
            if (pos <= s) {
                // beginnt vor dem Wert oder genau an seinem Anfang (Alles markieren und überschreiben, wenn der Text mit einem Wert beginnt):
                // der Rest des Werts bleibt, der neue Text ist fester Text davor; er wandert nie in den Wert
                piece.length = std::max(0, piece.length - lost);
                piece.pos = pos + added;
            } else {
                // beginnt im Wert, endet dahinter: der neue Text gehört zum Wert
                piece.length = (pos - s) + added;
            }
        }
    }
}

ValueResult valueBack(const QList<TextParagraph>& edited, const QList<ValuePiece>& pieces)
{
    ValueResult out;
    out.paragraphs = edited;
    const QString text = flat(edited);
    QList<ValuePiece> sorted = pieces;
    std::sort(sorted.begin(), sorted.end(), [](const ValuePiece& a, const ValuePiece& b) { return a.pos < b.pos; });
    // Werte lesen (vor dem Ersetzen, die Positionen gelten für den bearbeiteten Text)
    for (const ValuePiece& p : std::as_const(sorted)) {
        const QString value = text.mid(std::clamp(p.pos, 0, int(text.size())), std::max(0, p.length));
        if (value.isEmpty() && !p.original.isEmpty()) {
            if (!out.removed.contains(p.field))
                out.removed << p.field;
        } else if (value != p.original && !out.values.contains(p.field)) {
            out.values.insert(p.field, value);
        }
    }
    // Von hinten nach vorn durch die Platzhalter ersetzen, so bleiben die vorderen Positionen gültig
    for (int i = int(sorted.size()) - 1; i >= 0; --i) {
        const ValuePiece& p = sorted[i];
        if (p.pos < 0 || p.pos + p.length > text.size())
            continue;
        if (p.length == 0 && !p.original.isEmpty())
            continue; // ganz gelöscht: das Feld verlässt die Vorlage
        replaceRange(out.paragraphs, p.pos, p.length, p.token);
    }
    return out;
}

QStringList fieldNames(const QList<TextParagraph>& paragraphs)
{
    QStringList out;
    for (const TextParagraph& p : paragraphs)
        for (const TextRun& r : p.runs)
            for (auto it = fieldPattern().globalMatch(r.text); it.hasNext();) {
                const QRegularExpressionMatch m = it.next();
                const QString name = (m.capturedLength(1) > 0 ? m.captured(1) : m.captured(2)).trimmed();
                if (!out.contains(name))
                    out << name;
            }
    return out;
}

bool adoptFields(QList<TextParagraph>& paragraphs, const QStringList& columns, QStringList* unknown)
{
    bool changed = false;
    for (TextParagraph& p : paragraphs)
        for (TextRun& r : p.runs) {
            QString out;
            qsizetype last = 0;
            for (auto it = fieldPattern().globalMatch(r.text); it.hasNext();) {
                const QRegularExpressionMatch m = it.next();
                const bool curly = m.capturedLength(1) > 0;
                const QString name = (curly ? m.captured(1) : m.captured(2)).trimmed();
                out += r.text.mid(last, m.capturedStart() - last);
                last = m.capturedEnd();
                QString exact;
                for (const QString& c : columns)
                    if (c.compare(name, Qt::CaseInsensitive) == 0) {
                        exact = c;
                        if (c == name)
                            break;
                    }
                if (exact.isEmpty()) {
                    if (unknown && !unknown->contains(name))
                        *unknown << name;
                    out += m.captured(0);
                } else if (exact != name) {
                    out += curly ? QStringLiteral("{") + exact + QStringLiteral("}") : QStringLiteral("«") + exact + QStringLiteral("»");
                    changed = true;
                } else {
                    out += m.captured(0);
                }
            }
            out += r.text.mid(last);
            r.text = out;
        }
    return changed;
}

} // namespace vek::labelfill
