#include "TemplateFields.h"

#include "Document.h"
#include "Page.h"
#include "QrBillObject.h"
#include "TableObject.h"
#include "TextObject.h"
#include "Transaction.h"

#include <QRegularExpression>

#include <functional>

namespace vek::templatefields {

namespace {

const QRegularExpression& pattern()
{
    // längere Felder zuerst, damit [MMM] nicht als [MM] gelesen wird
    // [YYYY+1] / [YY-1]: Jahr mit Versatz (Neujahrskarten im Dezember, Teil D 03.12.)
    static const QRegularExpression re(QStringLiteral("\\[(YYYY|YY|MMM|MM|M|DDDD|DD|D|HH|H|mm|ss)([+-]\\d{1,2})?\\]"));
    return re;
}

QString g_fallback; // Oberflächensprache

QLocale localeFor(const QString& code)
{
    const QString use = code.isEmpty() ? g_fallback : code;
    return use.isEmpty() ? QLocale() : QLocale(QString(use).replace(QLatin1Char('-'), QLatin1Char('_')));
}

} // namespace

void setFallbackLanguage(const QString& code)
{
    g_fallback = code;
}

QString fallbackLanguage()
{
    return g_fallback;
}

bool contains(const QString& text)
{
    return text.contains(QLatin1Char('[')) && pattern().match(text).hasMatch();
}

QString fill(const QString& text, const QDateTime& now, const QLocale& locale)
{
    if (!contains(text))
        return text;
    const QDate d = now.date();
    const QTime t = now.time();
    auto two = [](int v) { return QStringLiteral("%1").arg(v, 2, 10, QLatin1Char('0')); };
    QString out;
    qsizetype last = 0;
    for (auto it = pattern().globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch m = it.next();
        const QString f = m.captured(1);
        const QString offset = m.captured(2);
        const int year = d.year() + (offset.isEmpty() ? 0 : offset.toInt());
        QString value;
        if (!offset.isEmpty() && f != QLatin1String("YYYY") && f != QLatin1String("YY"))
            value = m.captured(0); // Versatz nur bei Jahren
        else if (f == QLatin1String("YYYY"))
            value = QString::number(year);
        else if (f == QLatin1String("YY"))
            value = two(((year % 100) + 100) % 100);
        else if (f == QLatin1String("MMM"))
            value = locale.standaloneMonthName(d.month(), QLocale::LongFormat);
        else if (f == QLatin1String("MM"))
            value = two(d.month());
        else if (f == QLatin1String("M"))
            value = QString::number(d.month());
        else if (f == QLatin1String("DDDD"))
            value = locale.standaloneDayName(d.dayOfWeek(), QLocale::LongFormat);
        else if (f == QLatin1String("DD"))
            value = two(d.day());
        else if (f == QLatin1String("D"))
            value = QString::number(d.day());
        else if (f == QLatin1String("HH"))
            value = two(t.hour());
        else if (f == QLatin1String("H"))
            value = QString::number(t.hour());
        else if (f == QLatin1String("mm"))
            value = two(t.minute());
        else if (f == QLatin1String("ss"))
            value = two(t.second());
        out += text.mid(last, m.capturedStart() - last) + value;
        last = m.capturedEnd();
    }
    return out + text.mid(last);
}

int fillDocument(Document& doc, const QDateTime& now)
{
    // erst sammeln (Texte und Tabellen auf allen Seiten, auch in Gruppen, auch Masterseite), dann in einem Zug ändern
    struct Hit {
        NodeId id;
        QLocale locale;
    };
    QList<Hit> texts, tables, bills;
    std::function<void(const Node&, const QLocale&)> walk = [&](const Node& n, const QLocale& locale) {
        if (const auto* t = node_cast<TextObject>(&n)) {
            for (const TextParagraph& p : t->paragraphs())
                for (const TextRun& r : p.runs)
                    if (contains(r.text)) {
                        texts << Hit{t->id(), locale};
                        return;
                    }
        } else if (const auto* bill = node_cast<QrBillObject>(&n)) {
            // QR-Rechnung: z. B. Rechnungsinformationen «//S1/10/2026-0147/11/[YY][MM][DD]»
            for (const QString& value : bill->values())
                if (contains(value)) {
                    bills << Hit{bill->id(), locale};
                    return;
                }
        } else if (const auto* table = node_cast<TableObject>(&n)) {
            for (int r = 0; r < table->rows(); ++r)
                for (int c = 0; c < table->columns(); ++c)
                    if (contains(table->cell(r, c).text)) {
                        tables << Hit{table->id(), locale};
                        return;
                    }
        }
        for (int i = 0; i < n.childCount(); ++i)
            walk(*n.child(i), locale);
    };
    const Node& root = doc.root();
    for (int i = 0; i < root.childCount(); ++i)
        if (const auto* page = node_cast<Page>(root.child(i))) {
            // Seite ohne eigene Sprache: Sprache der Vorlage (manifest.json, ROKA 07.12.), sonst die Oberflächensprache
            const QString code = page->master() ? doc.originalLanguage() : doc.languageOf(*page);
            walk(*page, localeFor(code.isEmpty() ? doc.templateLanguage() : code));
        }
    if (texts.isEmpty() && tables.isEmpty() && bills.isEmpty())
        return 0;
    Transaction tx(doc, QStringLiteral("Datumsfelder"));
    for (const Hit& h : std::as_const(texts))
        tx.modify<TextObject>(h.id, [&](TextObject& t) {
            // Grafiktext zentriert/rechtsbündig: Mitte bzw. rechte Kante hält Transaction::modify fest
            QList<TextParagraph> paragraphs = t.paragraphs();
            for (TextParagraph& p : paragraphs)
                for (TextRun& r : p.runs)
                    r.text = fill(r.text, now, h.locale);
            t.setParagraphs(paragraphs);
        });
    for (const Hit& h : std::as_const(tables))
        tx.modify<TableObject>(h.id, [&](TableObject& table) {
            for (int r = 0; r < table.rows(); ++r)
                for (int c = 0; c < table.columns(); ++c)
                    if (const QString text = table.cell(r, c).text; contains(text))
                        table.setCellText(r, c, fill(text, now, h.locale));
        });
    for (const Hit& h : std::as_const(bills))
        tx.modify<QrBillObject>(h.id, [&](QrBillObject& bill) {
            const QMap<QString, QString> values = bill.values();
            for (auto it = values.cbegin(); it != values.cend(); ++it)
                bill.setValue(it.key(), fill(it.value(), now, h.locale));
        });
    tx.commitWithoutUndo();
    return int(texts.size() + tables.size() + bills.size());
}

} // namespace vek::templatefields
