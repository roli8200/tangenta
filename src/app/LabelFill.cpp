#include "LabelFill.h"

#include "Options.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMutex>
#include <QMutexLocker>
#include <QRegularExpression>
#include <QTextDocument>

#include <algorithm>
#include <cmath>

namespace vek::labelfill {

namespace {

QString letters(const QString& text)
{
    QString out;
    for (QChar c : text.toLower())
        if (c.isLetterOrNumber())
            out += c;
    return out;
}

bool numericLike(const QString& s)
{
    static const QRegularExpression re(QStringLiteral("^[\\s+\\-]?[0-9][0-9\\s.,'’]*$"));
    return re.match(s.trimmed()).hasMatch();
}

QString columnLetter(int index)
{
    QString s;
    for (int n = index; n >= 0; n = n / 26 - 1)
        s.prepend(QChar(u'A' + n % 26));
    return s;
}

bool isWordChar(QChar c) { return c.isLetterOrNumber(); }

QRegularExpression valuePattern(const QString& value)
{
    QStringList words;
    for (const QString& w : value.trimmed().split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts))
        words << QRegularExpression::escape(w);
    return QRegularExpression(words.join(QStringLiteral("\\s+")),
                              QRegularExpression::CaseInsensitiveOption | QRegularExpression::UseUnicodePropertiesOption);
}

} // namespace

// --- Tabelle -------------------------------------------------------------------------------------

int Table::columnCount() const
{
    int n = 0;
    for (const QStringList& r : raw)
        n = std::max(n, int(r.size()));
    return n;
}

QStringList Table::columns() const
{
    const int n = columnCount();
    QStringList out;
    QSet<QString> used;
    for (int c = 0; c < n; ++c) {
        QString name = header && !raw.isEmpty() ? raw.first().value(c).trimmed() : QString();
        name.remove(QLatin1Char('{')).remove(QLatin1Char('}')).remove(QLatin1Char('\n'));
        if (name.isEmpty())
            name = QStringLiteral("Spalte %1").arg(columnLetter(c));
        QString unique = name;
        for (int k = 2; used.contains(unique.toLower()); ++k)
            unique = QStringLiteral("%1 %2").arg(name).arg(k);
        used.insert(unique.toLower());
        out << unique;
    }
    return out;
}

QString Table::cell(int r, int c) const
{
    return raw.value(r + (header ? 1 : 0)).value(c).trimmed();
}

QStringList Table::row(int r) const
{
    QStringList out;
    for (int c = 0; c < columnCount(); ++c)
        out << cell(r, c);
    return out;
}

QList<int> Table::activeRows(bool skipEmpty) const
{
    QList<int> out;
    for (int r = 0; r < rowCount(); ++r) {
        if (excluded.contains(r))
            continue;
        if (skipEmpty && rowIsEmpty(r))
            continue;
        out << r;
    }
    return out;
}

namespace {

// Kennung eines Datensatzes nach seinem Inhalt (gleicher Inhalt, gleiche Kennung): TextObject zwischenspeichert den Satz je
// Kennung, nach dem Ändern einer Zelle muss also eine neue gelten. Fortlaufend vergeben (keine Zusammenstösse), unter 2^29.
int recordId(const QString& content)
{
    static QMutex mutex;
    static QHash<QString, int> ids;
    const QMutexLocker lock(&mutex);
    auto it = ids.constFind(content);
    if (it != ids.cend())
        return *it;
    const int next = ids.size() < 0x1ffffff0 ? int(ids.size()) + 1 : 1; // nach 500 Mio. verschiedenen Sätzen wieder von vorn
    ids.insert(content, next);
    return next;
}

} // namespace

TextObject::MergeRecord Table::record(int r) const
{
    TextObject::MergeRecord rec;
    const QStringList names = columns();
    QString content;
    for (int c = 0; c < names.size(); ++c) {
        rec.values.insert(names[c], cell(r, c));
        content += names[c] + QLatin1Char('\x1f') + cell(r, c) + QLatin1Char('\x1e');
    }
    rec.id = recordId(content);
    rec.blankUnknown = true; // Etiketten: unbekannte Felder drucken leer
    return rec;
}

void Table::setCount(int r, int n)
{
    if (r < 0)
        return;
    while (counts.size() <= r)
        counts.append(1);
    counts[r] = std::max(0, n);
}

void Table::setDeviation(int r, const QJsonObject& d)
{
    if (r < 0)
        return;
    if (d.isEmpty() && r >= dev.size())
        return;
    while (dev.size() <= r)
        dev.append(QJsonObject());
    dev[r] = d;
}

bool Table::hasDeviation(int r) const
{
    const QJsonObject d = deviation(r);
    for (auto it = d.begin(); it != d.end(); ++it)
        if (it.key() != QLatin1String("keep"))
            return true;
    return false;
}

void Table::setDesign(int r, int d)
{
    if (r < 0)
        return;
    while (dsg.size() <= r)
        dsg.append(0);
    dsg[r] = std::max(0, d);
}

void Table::makeHeader()
{
    if (header && !raw.isEmpty())
        return;
    const QStringList names = columns();
    raw.prepend(names);
    header = true;
}

Table Table::withColumns(const QStringList& names)
{
    Table t;
    t.raw = {names};
    t.header = true;
    return t;
}

int Table::addRow(int at, const QStringList& values)
{
    makeHeader();
    QStringList row = values;
    while (row.size() < columnCount())
        row << QString();
    const int index = at < 0 || at > rowCount() ? rowCount() : at;
    raw.insert(index + 1, row);
    if (counts.size() > index)
        counts.insert(index, 1);
    if (dev.size() > index)
        dev.insert(index, QJsonObject());
    if (dsg.size() > index)
        dsg.insert(index, 0);
    QSet<int> moved;
    for (int e : std::as_const(excluded))
        moved.insert(e >= index ? e + 1 : e);
    excluded = moved;
    return index;
}

void Table::removeRows(const QList<int>& rows)
{
    QList<int> sorted = rows;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    const int offset = header ? 1 : 0;
    for (int i = int(sorted.size()) - 1; i >= 0; --i) {
        const int r = sorted[i];
        if (r < 0 || r >= rowCount())
            continue;
        raw.removeAt(r + offset);
        if (r < counts.size())
            counts.removeAt(r);
        if (r < dev.size())
            dev.removeAt(r);
        if (r < dsg.size())
            dsg.removeAt(r);
        QSet<int> shifted;
        for (int e : std::as_const(excluded))
            if (e != r)
                shifted.insert(e > r ? e - 1 : e);
        excluded = shifted;
    }
}

void Table::setCell(int r, int c, const QString& value)
{
    if (r < 0 || c < 0)
        return;
    makeHeader();
    while (raw.size() <= r + 1)
        raw.append(QStringList());
    QStringList& row = raw[r + 1];
    while (row.size() <= c)
        row << QString();
    row[c] = value;
}

namespace {
QString cleanName(QString name)
{
    name.remove(QLatin1Char('{')).remove(QLatin1Char('}')).remove(QLatin1Char('\n')).remove(QLatin1Char('\r'));
    return name.trimmed();
}
} // namespace

QString Table::addColumn(const QString& name)
{
    makeHeader();
    const int c = columnCount();
    for (QStringList& row : raw)
        while (row.size() <= c)
            row << QString();
    return renameColumn(c, name);
}

QString Table::renameColumn(int c, const QString& name)
{
    makeHeader();
    if (c < 0 || c >= columnCount())
        return {};
    QString wanted = cleanName(name);
    if (wanted.isEmpty())
        wanted = QStringLiteral("Spalte %1").arg(columnLetter(c));
    // eindeutig gegenüber den anderen Spalten
    QStringList others = columns();
    others.removeAt(c);
    QString unique = wanted;
    for (int k = 2; others.contains(unique, Qt::CaseInsensitive); ++k)
        unique = QStringLiteral("%1 %2").arg(wanted).arg(k);
    QStringList& head = raw.first();
    while (head.size() <= c)
        head << QString();
    if (head[c] != unique && bind.contains(head[c]))
        bind.insert(unique, bind.take(head[c]));
    head[c] = unique;
    return unique;
}

void Table::removeColumn(int c)
{
    if (c < 0 || c >= columnCount())
        return;
    bind.remove(columns().value(c));
    for (QStringList& row : raw)
        if (c < row.size())
            row.removeAt(c);
}

QString columnRole(const QString& heading)
{
    const QString h = letters(heading);
    auto in = [&h](std::initializer_list<const char*> words) {
        for (const char* w : words)
            if (h == QString::fromUtf8(w))
                return true;
        return false;
    };
    if (in({"anrede", "salutation", "titel", "title", "civilite", "civilité", "titolo", "herrfrau", "gender", "geschlecht"}))
        return QStringLiteral("salutation");
    if (in({"vorname", "firstname", "first", "givenname", "prenom", "prénom", "nome", "nomeproprio", "forename"}))
        return QStringLiteral("first");
    if (in({"name", "nachname", "lastname", "last", "surname", "familyname", "familienname", "nom", "nomdefamille", "cognome"}))
        return QStringLiteral("last");
    if (in({"vollername", "fullname", "namevorname", "vornamename", "nomprenom", "nomecognome"}))
        return QStringLiteral("name");
    if (in({"firma", "company", "unternehmen", "organisation", "organization", "société", "societe", "azienda", "ditta", "betrieb"}))
        return QStringLiteral("company");
    if (in({"strasse", "straße", "adresse", "street", "address", "rue", "via", "anschrift", "strasseundnr", "strassenr", "streetaddress", "indirizzo"}))
        return QStringLiteral("street");
    if (in({"plz", "postleitzahl", "zip", "zipcode", "postcode", "postalcode", "npa", "cap", "codepostal", "codicepostale"}))
        return QStringLiteral("zip");
    if (in({"ort", "stadt", "city", "wohnort", "localite", "localité", "località", "ville", "town", "citta", "città", "plzort"}))
        return QStringLiteral("city");
    if (in({"land", "country", "pays", "paese"}))
        return QStringLiteral("country");
    return {};
}

bool isCountColumn(const QString& heading)
{
    const QString h = letters(heading);
    for (const char* w : {"anzahl", "menge", "kopien", "count", "quantity", "copies", "nombre", "quantita", "quantité"})
        if (h == QString::fromUtf8(w))
            return true;
    return false;
}

QStringList columnRoleSet(const QString& heading)
{
    const QString h = letters(heading);
    for (const char* w : {"plzort", "plzundort", "zipcity", "postleitzahlort", "plzstadt", "npalocalite", "capcitta", "codepostalville"})
        if (h == QString::fromUtf8(w))
            return {QStringLiteral("zip"), QStringLiteral("city")};
    const QString role = columnRole(heading);
    if (role == QLatin1String("name"))
        return {QStringLiteral("name"), QStringLiteral("first"), QStringLiteral("last")};
    return role.isEmpty() ? QStringList() : QStringList{role};
}

QStringList columnRoles(const Table& table)
{
    QStringList out;
    for (const QString& c : table.columns())
        out << columnRole(c);
    return out;
}

bool guessHeader(const QList<QStringList>& raw)
{
    if (raw.size() < 2)
        return false;
    const QStringList& first = raw.first();
    if (first.isEmpty())
        return false;
    int roles = 0;
    for (const QString& c : first) {
        if (numericLike(c))
            return false;
        roles += !columnRole(c).isEmpty();
    }
    if (roles > 0)
        return true;
    // Überschriften ohne bekanntes Wort: Zellen darunter mit Ziffern, die erste Zeile ohne
    for (int c = 0; c < first.size(); ++c) {
        QRegularExpression digits(QStringLiteral("[0-9]"));
        if (!first[c].contains(digits) && raw[1].value(c).contains(digits))
            return true;
    }
    return false;
}

Table tableFromSheet(const sheet::Data& data, const QString& source)
{
    Table t;
    t.raw = data.rows;
    t.source = source;
    // Leere Zeilen am Ende fallen weg (der Leser lässt sie meist schon weg)
    while (!t.raw.isEmpty() && t.raw.last().join(QString()).trimmed().isEmpty())
        t.raw.removeLast();
    t.header = guessHeader(t.raw);
    return t;
}

// --- Erkennen ------------------------------------------------------------------------------------

Mapping matchByValues(const QString& plain, const Table& table)
{
    Mapping best;
    int bestHits = 0, bestChars = 0;
    const int cols = table.columnCount();
    // Muster je Zelle einmal bauen
    for (int r = 0; r < table.rowCount(); ++r) {
        struct Cell {
            int column;
            QString value;
        };
        QList<Cell> cells;
        for (int c = 0; c < cols; ++c) {
            const QString v = table.cell(r, c);
            if (v.size() >= 2)
                cells.append({c, v});
        }
        // lange Werte zuerst: «Zürich» vor «Zü», «8000 Zürich» ist ohnehin zwei Zellen
        std::stable_sort(cells.begin(), cells.end(), [](const Cell& a, const Cell& b) { return a.value.size() > b.value.size(); });
        QList<Piece> pieces;
        int chars = 0;
        for (const Cell& cell : std::as_const(cells)) {
            const QRegularExpression re = valuePattern(cell.value);
            for (auto it = re.globalMatch(plain); it.hasNext();) {
                const QRegularExpressionMatch m = it.next();
                const int a = int(m.capturedStart()), b = int(m.capturedEnd());
                if ((a > 0 && isWordChar(plain[a - 1]) && isWordChar(plain[a])) || (b < plain.size() && isWordChar(plain[b]) && isWordChar(plain[b - 1])))
                    continue;
                bool overlap = false;
                for (const Piece& p : std::as_const(pieces))
                    overlap = overlap || (a < p.pos + p.length && p.pos < b);
                if (overlap)
                    continue;
                pieces.append({a, b - a, cell.column});
                chars += b - a;
                break;
            }
        }
        const int hits = int(pieces.size());
        if (hits > bestHits || (hits == bestHits && hits > 0 && chars > bestChars)) {
            bestHits = hits;
            bestChars = chars;
            best.pieces = pieces;
            best.row = r;
        }
    }
    std::sort(best.pieces.begin(), best.pieces.end(), [](const Piece& a, const Piece& b) { return a.pos < b.pos; });
    best.byValues = bestHits > 0;
    if (!best.byValues)
        best = Mapping();
    return best;
}

Mapping matchByShape(const QString& plain, const Table& table)
{
    Mapping out;
    const QStringList roles = columnRoles(table);
    QHash<QString, int> idx;
    for (int c = 0; c < roles.size(); ++c)
        if (!roles[c].isEmpty() && !idx.contains(roles[c]))
            idx.insert(roles[c], c);
    const bool anyRole = !idx.isEmpty();
    QSet<int> used;
    auto use = [&](int column) {
        used.insert(column);
        return column;
    };
    auto add = [&](int pos, int len, int column) {
        if (column >= 0 && len > 0)
            out.pieces.append({pos, len, use(column)});
    };
    static const QRegularExpression zipCity(QStringLiteral("^((?:[A-Za-z]{1,2}[- ])?[0-9]{4,5})\\s+(\\S.*)$"));
    static const QRegularExpression street(QStringLiteral("^\\S.*[^0-9\\s]\\.?\\s+[0-9]+\\s*[A-Za-z]?(?:\\s*[-/]\\s*[0-9]+[A-Za-z]?)?$"));
    static const QRegularExpression streetFirst(QStringLiteral("^[0-9]+\\s*[A-Za-z]?\\s+\\S.*$")); // englisch: «12 Baker Street»
    static const QRegularExpression salutation(QStringLiteral("^(herr|frau|herrn|mr\\.?|mrs\\.?|ms\\.?|dr\\.?|prof\\.?|madame|monsieur|mme\\.?|m\\.|signor|signora|sig\\.?)\\s+(.+)$"),
                                               QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression onlySalutation(QStringLiteral("^(herr|frau|herrn|mr\\.?|mrs\\.?|ms\\.?|madame|monsieur|signor|signora|firma|familie)$"),
                                                   QRegularExpression::CaseInsensitiveOption);
    struct Line {
        int pos;
        QString text;
        bool done = false;
    };
    QList<Line> lines;
    int offset = 0;
    for (const QString& l : plain.split(QLatin1Char('\n'))) {
        const int lead = int(l.size() - QString(l).remove(QRegularExpression(QStringLiteral("^\\s+"))).size());
        const QString t = l.trimmed();
        if (!t.isEmpty())
            lines.append({offset + lead, t});
        offset += int(l.size()) + 1;
    }
    if (anyRole) {
        auto pass = [&](auto&& fn) {
            for (Line& line : lines)
                if (!line.done && fn(line))
                    line.done = true;
        };
        // PLZ und Ort
        pass([&](Line& l) {
            const auto m = zipCity.match(l.text);
            if (!m.hasMatch() || (!idx.contains(QStringLiteral("zip")) && !idx.contains(QStringLiteral("city"))))
                return false;
            if (idx.contains(QStringLiteral("zip")) && !used.contains(idx[QStringLiteral("zip")]))
                add(l.pos + int(m.capturedStart(1)), int(m.capturedLength(1)), idx[QStringLiteral("zip")]);
            if (idx.contains(QStringLiteral("city")) && !used.contains(idx[QStringLiteral("city")]))
                add(l.pos + int(m.capturedStart(2)), int(m.capturedLength(2)), idx[QStringLiteral("city")]);
            return true;
        });
        // Strasse mit Hausnummer
        pass([&](Line& l) {
            if (!idx.contains(QStringLiteral("street")) || used.contains(idx[QStringLiteral("street")]))
                return false;
            if (!street.match(l.text).hasMatch() && !streetFirst.match(l.text).hasMatch())
                return false;
            add(l.pos, int(l.text.size()), idx[QStringLiteral("street")]);
            return true;
        });
        // Anrede allein, dann Namen
        pass([&](Line& l) {
            if (!idx.contains(QStringLiteral("salutation")) || used.contains(idx[QStringLiteral("salutation")]) || !onlySalutation.match(l.text).hasMatch())
                return false;
            add(l.pos, int(l.text.size()), idx[QStringLiteral("salutation")]);
            return true;
        });
        pass([&](Line& l) {
            if (l.text.contains(QRegularExpression(QStringLiteral("[0-9]"))))
                return false;
            QString rest = l.text;
            int pos = l.pos;
            const auto sal = salutation.match(rest);
            const bool hasName = idx.contains(QStringLiteral("first")) || idx.contains(QStringLiteral("last")) || idx.contains(QStringLiteral("name"));
            if (!hasName)
                return false;
            if (sal.hasMatch() && idx.contains(QStringLiteral("salutation")) && !used.contains(idx[QStringLiteral("salutation")])) {
                add(pos, int(sal.capturedLength(1)), idx[QStringLiteral("salutation")]);
                pos += int(sal.capturedStart(2));
                rest = sal.captured(2);
            }
            const QStringList words = rest.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
            if (words.isEmpty() || words.size() > 4)
                return false;
            const bool first = idx.contains(QStringLiteral("first")) && !used.contains(idx[QStringLiteral("first")]);
            const bool last = idx.contains(QStringLiteral("last")) && !used.contains(idx[QStringLiteral("last")]);
            const bool full = idx.contains(QStringLiteral("name")) && !used.contains(idx[QStringLiteral("name")]);
            if (first && last && words.size() >= 2) {
                const int lastStart = int(rest.lastIndexOf(words.last()));
                add(pos, lastStart - 1 > 0 ? int(rest.left(lastStart).trimmed().size()) : 0, idx[QStringLiteral("first")]);
                add(pos + lastStart, int(words.last().size()), idx[QStringLiteral("last")]);
                return true;
            }
            if (full) {
                add(pos, int(rest.size()), idx[QStringLiteral("name")]);
                return true;
            }
            if (last && !first) {
                add(pos, int(rest.size()), idx[QStringLiteral("last")]);
                return true;
            }
            if (first && !last) {
                add(pos, int(rest.size()), idx[QStringLiteral("first")]);
                return true;
            }
            return false;
        });
        // Firma: eine übrige Zeile (vor den Namen steht sie meist zuoberst)
        pass([&](Line& l) {
            if (!idx.contains(QStringLiteral("company")) || used.contains(idx[QStringLiteral("company")]))
                return false;
            add(l.pos, int(l.text.size()), idx[QStringLiteral("company")]);
            return true;
        });
        pass([&](Line& l) {
            if (!idx.contains(QStringLiteral("country")) || used.contains(idx[QStringLiteral("country")]) || l.text.contains(QLatin1Char(' ')))
                return false;
            add(l.pos, int(l.text.size()), idx[QStringLiteral("country")]);
            return true;
        });
    }
    // Rest: übrige Zeilen der Reihe nach auf übrige Spalten in Tabellenfolge
    {
        QList<int> freeColumns;
        for (int c = 0; c < table.columnCount(); ++c)
            if (!used.contains(c) && (!anyRole || roles[c].isEmpty()))
                freeColumns << c;
        QSet<int> usedLines;
        for (const Piece& p : std::as_const(out.pieces))
            for (int i = 0; i < lines.size(); ++i)
                if (p.pos >= lines[i].pos && p.pos < lines[i].pos + lines[i].text.size())
                    usedLines.insert(i);
        for (int i = 0; i < lines.size() && !freeColumns.isEmpty(); ++i) {
            if (usedLines.contains(i))
                continue;
            add(lines[i].pos, int(lines[i].text.size()), freeColumns.takeFirst());
        }
    }
    std::sort(out.pieces.begin(), out.pieces.end(), [](const Piece& a, const Piece& b) { return a.pos < b.pos; });
    return out;
}

Mapping detect(const QString& plain, const Table& table)
{
    Mapping m = matchByValues(plain, table);
    if (m.byValues)
        return m;
    return matchByShape(plain, table);
}

QString withPlaceholders(const QString& plain, const Mapping& mapping, const Table& table)
{
    const QStringList names = table.columns();
    QString out = plain;
    QList<Piece> pieces = mapping.pieces;
    std::sort(pieces.begin(), pieces.end(), [](const Piece& a, const Piece& b) { return a.pos > b.pos; });
    for (const Piece& p : std::as_const(pieces))
        if (p.column >= 0 && p.column < names.size())
            out.replace(p.pos, p.length, QStringLiteral("{%1}").arg(names[p.column]));
    return out;
}

namespace {

void replaceRange(TextParagraph& para, int a, int len, const QString& with)
{
    QList<TextRun> out;
    int pos = 0;
    bool inserted = false;
    const int b = a + len;
    for (const TextRun& run : std::as_const(para.runs)) {
        const int s = pos, e = pos + int(run.text.size());
        pos = e;
        if (e <= a || s >= b) {
            out.append(run);
            continue;
        }
        if (s < a) {
            TextRun before = run;
            before.text = run.text.left(a - s);
            out.append(before);
        }
        if (!inserted) {
            TextRun mid = run;
            mid.text = with;
            out.append(mid);
            inserted = true;
        }
        if (e > b) {
            TextRun after = run;
            after.text = run.text.mid(b - s);
            out.append(after);
        }
    }
    if (!out.isEmpty())
        para.runs = out;
}

} // namespace

bool applyMapping(TextObject& text, const Mapping& mapping, const Table& table)
{
    const QStringList names = table.columns();
    QList<TextParagraph> paras = text.paragraphs();
    QList<int> starts;
    int offset = 0;
    for (const TextParagraph& p : std::as_const(paras)) {
        starts << offset;
        int len = 0;
        for (const TextRun& r : p.runs)
            len += int(r.text.size());
        offset += len + 1;
    }
    QList<Piece> pieces = mapping.pieces;
    std::sort(pieces.begin(), pieces.end(), [](const Piece& a, const Piece& b) { return a.pos > b.pos; });
    bool changed = false;
    for (const Piece& piece : std::as_const(pieces)) {
        if (piece.column < 0 || piece.column >= names.size())
            continue;
        int k = int(starts.size()) - 1;
        while (k > 0 && starts[k] > piece.pos)
            --k;
        if (k < 0)
            continue;
        int paraLen = 0;
        for (const TextRun& r : std::as_const(paras[k].runs))
            paraLen += int(r.text.size());
        const int local = piece.pos - starts[k];
        if (local < 0 || local + piece.length > paraLen)
            continue; // über einen Zeilenumbruch hinweg: auslassen
        replaceRange(paras[k], local, piece.length, QStringLiteral("{%1}").arg(names[piece.column]));
        changed = true;
    }
    if (changed)
        text.setParagraphs(paras);
    return changed;
}

std::pair<QString, Mapping> sampleFromPlaceholders(const QString& text, const Table& table, int row)
{
    const QStringList names = table.columns();
    static const QRegularExpression re(QStringLiteral("\\{([^{}\n]{1,64})\\}"));
    Mapping m;
    m.row = row;
    QString out;
    int last = 0;
    for (auto it = re.globalMatch(text); it.hasNext();) {
        const QRegularExpressionMatch mt = it.next();
        out += text.mid(last, mt.capturedStart() - last);
        const int column = int(names.indexOf(mt.captured(1).trimmed()));
        if (column >= 0) {
            const QString value = table.cell(row, column);
            m.pieces.append({int(out.size()), int(value.size()), column});
            out += value;
        } else {
            out += mt.captured(0);
        }
        last = int(mt.capturedEnd());
    }
    out += text.mid(last);
    m.byValues = true;
    return {out, m};
}

QList<TextParagraph> addressLayout(const Table& table, const CharFormat& base)
{
    const QStringList names = table.columns();
    const QStringList roles = columnRoles(table);
    QHash<QString, int> idx;
    for (int c = 0; c < roles.size(); ++c)
        if (!roles[c].isEmpty() && !idx.contains(roles[c]))
            idx.insert(roles[c], c);
    auto ph = [&](const QString& role) { return QStringLiteral("{%1}").arg(names[idx[role]]); };
    QStringList lines;
    if (idx.isEmpty()) {
        for (const QString& n : names)
            lines << QStringLiteral("{%1}").arg(n);
    } else {
        QSet<int> used;
        auto take = [&](const QString& role) {
            if (idx.contains(role)) {
                used.insert(idx[role]);
                return true;
            }
            return false;
        };
        if (take(QStringLiteral("company")))
            lines << ph(QStringLiteral("company"));
        if (take(QStringLiteral("salutation")))
            lines << ph(QStringLiteral("salutation"));
        QStringList name;
        if (take(QStringLiteral("name")))
            name << ph(QStringLiteral("name"));
        if (take(QStringLiteral("first")))
            name << ph(QStringLiteral("first"));
        if (take(QStringLiteral("last")))
            name << ph(QStringLiteral("last"));
        if (!name.isEmpty())
            lines << name.join(QLatin1Char(' '));
        if (take(QStringLiteral("street")))
            lines << ph(QStringLiteral("street"));
        QStringList place;
        if (take(QStringLiteral("zip")))
            place << ph(QStringLiteral("zip"));
        if (take(QStringLiteral("city")))
            place << ph(QStringLiteral("city"));
        if (!place.isEmpty())
            lines << place.join(QLatin1Char(' '));
        if (take(QStringLiteral("country")))
            lines << ph(QStringLiteral("country"));
        for (int c = 0; c < names.size(); ++c)
            if (!used.contains(c))
                lines << QStringLiteral("{%1}").arg(names[c]);
    }
    QList<TextParagraph> out;
    for (const QString& line : lines) {
        TextParagraph p;
        p.runs = {TextRun{line, base}};
        out << p;
    }
    return out;
}

QList<TextParagraph> listLayout(const Table& table, const TextParagraph& base)
{
    const QStringList names = table.columns();
    const QStringList roles = columnRoles(table);
    QStringList lines;
    int nameLine = -1, placeLine = -1;
    QList<std::pair<int, QString>> nameParts, placeParts; // Rang in der Zeile, Platzhalter
    for (int c = 0; c < names.size(); ++c) {
        if (isCountColumn(names[c]))
            continue;
        const QString ph = QStringLiteral("{%1}").arg(names[c]);
        const QString& role = roles[c];
        if (role == QLatin1String("first") || role == QLatin1String("last") || role == QLatin1String("name")) {
            if (nameLine < 0) {
                nameLine = int(lines.size());
                lines << QString();
            }
            nameParts.append({role == QLatin1String("first") ? 0 : 1, ph});
        } else if (role == QLatin1String("zip") || role == QLatin1String("city")) {
            if (placeLine < 0) {
                placeLine = int(lines.size());
                lines << QString();
            }
            placeParts.append({role == QLatin1String("zip") ? 0 : 1, ph});
        } else {
            lines << ph;
        }
    }
    auto join = [](QList<std::pair<int, QString>> parts) {
        std::stable_sort(parts.begin(), parts.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        QStringList out;
        for (const auto& part : std::as_const(parts))
            out << part.second;
        return out.join(QLatin1Char(' '));
    };
    if (nameLine >= 0)
        lines[nameLine] = join(nameParts);
    if (placeLine >= 0)
        lines[placeLine] = join(placeParts);
    QList<TextParagraph> out;
    for (const QString& line : lines) {
        TextParagraph p = base;
        const TextRun first = base.runs.isEmpty() ? TextRun() : base.runs.first();
        p.runs = {TextRun{line, first.format}};
        out << p;
    }
    return out;
}

QString toJson(const Table& table, const Settings& settings)
{
    QJsonObject o;
    QJsonArray rows;
    for (const QStringList& r : table.raw)
        rows.append(QJsonArray::fromStringList(r));
    o[QLatin1String("raw")] = rows;
    o[QLatin1String("h")] = table.header;
    o[QLatin1String("src")] = table.source;
    QJsonArray ex;
    for (int r : table.excluded)
        ex.append(r);
    o[QLatin1String("x")] = ex;
    bool anyCount = false;
    QJsonArray counts;
    for (int n : table.counts) {
        counts.append(n);
        anyCount = anyCount || n != 1;
    }
    if (anyCount)
        o[QLatin1String("cnt")] = counts;
    // Etikett für Etikett: nur schreiben, wenn es etwas gibt (sonst bleibt die Datei byte-gleich zu früher)
    bool anyDev = false, anyDsg = false;
    for (const QJsonObject& d : table.dev)
        anyDev = anyDev || !d.isEmpty();
    for (int d : table.dsg)
        anyDsg = anyDsg || d != 0;
    if (anyDev) {
        QJsonArray devs;
        for (const QJsonObject& d : table.dev)
            devs.append(d.isEmpty() ? QJsonValue(QJsonValue::Null) : QJsonValue(d));
        o[QLatin1String("dev")] = devs;
    }
    if (anyDsg) {
        QJsonArray dsgs;
        for (int d : table.dsg)
            dsgs.append(d);
        o[QLatin1String("dsg")] = dsgs;
    }
    if (!table.bind.isEmpty()) {
        QJsonObject b;
        for (auto it = table.bind.begin(); it != table.bind.end(); ++it)
            b[it.key()] = it.value();
        o[QLatin1String("bind")] = b;
    }
    o[QLatin1String("skip")] = settings.skipEmpty;
    o[QLatin1String("shrink")] = settings.shrink;
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

bool fromJson(const QString& json, Table* table, Settings* settings)
{
    if (json.isEmpty())
        return false;
    const QJsonObject o = QJsonDocument::fromJson(json.toUtf8()).object();
    if (!o.contains(QLatin1String("raw")))
        return false;
    Table t;
    for (const QJsonValue& r : o.value(QLatin1String("raw")).toArray()) {
        QStringList row;
        for (const QJsonValue& c : r.toArray())
            row << c.toString();
        t.raw.append(row);
    }
    t.header = o.value(QLatin1String("h")).toBool(true);
    t.source = o.value(QLatin1String("src")).toString();
    for (const QJsonValue& v : o.value(QLatin1String("x")).toArray())
        t.excluded.insert(v.toInt());
    for (const QJsonValue& v : o.value(QLatin1String("cnt")).toArray())
        t.counts.append(std::max(0, v.toInt(1)));
    for (const QJsonValue& v : o.value(QLatin1String("dev")).toArray())
        t.dev.append(v.toObject());
    for (const QJsonValue& v : o.value(QLatin1String("dsg")).toArray())
        t.dsg.append(std::max(0, v.toInt()));
    const QJsonObject binds = o.value(QLatin1String("bind")).toObject();
    for (auto it = binds.begin(); it != binds.end(); ++it)
        t.bind.insert(it.key(), it.value().toString());
    if (table)
        *table = t;
    if (settings) {
        settings->skipEmpty = o.value(QLatin1String("skip")).toBool(true);
        settings->shrink = o.value(QLatin1String("shrink")).toBool(true);
    }
    return !t.raw.isEmpty();
}

Table tableFromOptions(Settings* settings)
{
    Table t;
    fromJson(Options::instance().text(QStringLiteral("doc/label/table")), &t, settings);
    return t;
}

bool textFits(const TextObject& text, const TextObject::MergeRecord& record, const QSizeF& page, bool shrink)
{
    const TextObject::MergeScope scope(record);
    return text.fitsAt(page, shrink ? TextObject::kMinShrink : 1.0);
}

} // namespace vek::labelfill
