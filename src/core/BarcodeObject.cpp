#include "BarcodeObject.h"

#include <QCoreApplication>
#include <QFont>
#include <QJsonObject>

#include <array>

namespace vek {

namespace barcode {

namespace {

const char* kIds[kTypeCount] = {"ean13", "ean8", "upca", "code128", "itf"};

// EAN/UPC: L-Code je Ziffer (R = Komplement, G = R rückwärts)
const std::array<const char*, 10> kEanL{"0001101", "0011001", "0010011", "0111101", "0100011",
                                        "0110001", "0101111", "0111011", "0110111", "0001011"};
// Parität der linken sechs Ziffern nach der ersten Ziffer (EAN-13)
const std::array<const char*, 10> kEanParity{"LLLLLL", "LLGLGG", "LLGGLG", "LLGGGL", "LGLLGG",
                                             "LGGLLG", "LGGGLL", "LGLGLG", "LGLGGL", "LGGLGL"};

QString eanCode(int digit, char set)
{
    QString l = QString::fromLatin1(kEanL[std::size_t(digit)]);
    if (set == 'L')
        return l;
    QString r;
    for (QChar c : l)
        r += c == QLatin1Char('0') ? QLatin1Char('1') : QLatin1Char('0');
    if (set == 'R')
        return r;
    std::reverse(r.begin(), r.end()); // G
    return r;
}

// Code 128: Breiten der Striche und Lücken je Wert 0 … 105, dazu Stopp
const std::array<const char*, 107> kCode128{
    "212222", "222122", "222221", "121223", "121322", "131222", "122213", "122312", "132212", "221213",
    "221312", "231212", "112232", "122132", "122231", "113222", "123122", "123221", "223211", "221132",
    "221231", "213212", "223112", "312131", "311222", "321122", "321221", "312212", "322112", "322211",
    "212123", "212321", "232121", "111323", "131123", "131321", "112313", "132113", "132311", "211313",
    "231113", "231311", "112133", "112331", "132131", "113123", "113321", "133121", "313121", "211331",
    "231131", "213113", "213311", "213131", "311123", "311321", "331121", "312113", "312311", "332111",
    "314111", "221411", "431111", "111224", "111422", "121124", "121421", "141122", "141221", "112214",
    "112412", "122114", "122411", "142112", "142211", "241211", "221114", "413111", "241112", "134111",
    "111242", "121142", "121241", "114212", "124112", "124211", "411212", "421112", "421211", "212141",
    "214121", "412121", "111143", "111341", "131141", "114113", "114311", "411113", "411311", "113141",
    "114131", "311141", "411131", "211412", "211214", "211232", "2331112"};

// ITF: N/W je Ziffer
const std::array<const char*, 10> kItf{"NNWWN", "WNNNW", "NWNNW", "WWNNN", "NNWNW",
                                       "WNWNN", "NWWNN", "NNNWW", "WNNWN", "NWNWN"};

void addBits(Encoded& e, const QString& bits)
{
    for (QChar c : bits)
        e.modules.push_back(c == QLatin1Char('1'));
}

// Breitenfolge Strich, Lücke, Strich … in Module
void addWidths(Encoded& e, const char* widths)
{
    bool bar = true;
    for (const char* w = widths; *w; ++w) {
        for (int i = 0; i < *w - '0'; ++i)
            e.modules.push_back(bar);
        bar = !bar;
    }
}

bool allDigits(const QString& s)
{
    for (QChar c : s)
        if (!c.isDigit() || c.unicode() > '9')
            return false;
    return !s.isEmpty();
}

Encoded encodeEan(const QString& raw, int length) // length 13 oder 8 (mit Prüfziffer)
{
    Encoded e;
    QString digits = raw.trimmed();
    if (!allDigits(digits)) {
        e.error = QCoreApplication::translate("vek::barcode", "Nur Ziffern erlaubt.");
        return e;
    }
    if (digits.size() == length - 1)
        digits += QString::number(eanCheckDigit(digits));
    if (digits.size() != length) {
        e.error = QCoreApplication::translate("vek::barcode", "%1 oder %2 Ziffern nötig.").arg(length - 1).arg(length);
        return e;
    }
    if (eanCheckDigit(digits.left(length - 1)) != digits.back().digitValue()) {
        e.error = QCoreApplication::translate("vek::barcode", "Die Prüfziffer stimmt nicht (richtig wäre %1).").arg(eanCheckDigit(digits.left(length - 1)));
        return e;
    }
    auto guard = [&](const QString& bits) {
        for (int i = 0; i < bits.size(); ++i)
            e.guards << int(e.modules.size()) + i;
        addBits(e, bits);
    };
    guard(QStringLiteral("101"));
    if (length == 13) {
        const char* parity = kEanParity[std::size_t(digits[0].digitValue())];
        for (int i = 1; i <= 6; ++i)
            addBits(e, eanCode(digits[i].digitValue(), parity[i - 1]));
        guard(QStringLiteral("01010"));
        for (int i = 7; i <= 12; ++i)
            addBits(e, eanCode(digits[i].digitValue(), 'R'));
    } else {
        for (int i = 0; i < 4; ++i)
            addBits(e, eanCode(digits[i].digitValue(), 'L'));
        guard(QStringLiteral("01010"));
        for (int i = 4; i < 8; ++i)
            addBits(e, eanCode(digits[i].digitValue(), 'R'));
    }
    guard(QStringLiteral("101"));
    e.text = digits;
    return e;
}

Encoded encodeCode128(const QString& data)
{
    Encoded e;
    if (data.isEmpty()) {
        e.error = QCoreApplication::translate("vek::barcode", "Kein Inhalt.");
        return e;
    }
    QList<int> values;
    // Nur Ziffern in gerader Anzahl: Zeichensatz C (zwei Ziffern je Zeichen), sonst B
    if (allDigits(data) && data.size() % 2 == 0) {
        values << 105;
        for (int i = 0; i < data.size(); i += 2)
            values << data.mid(i, 2).toInt();
    } else {
        values << 104;
        for (QChar c : data) {
            const int u = c.unicode();
            if (u < 32 || u > 127) {
                e.error = QCoreApplication::translate("vek::barcode", "Zeichen «%1» ist in Code 128 nicht möglich.").arg(c);
                return e;
            }
            values << u - 32;
        }
    }
    int sum = values.first();
    for (int i = 1; i < values.size(); ++i)
        sum += i * values[i];
    values << sum % 103;
    for (int v : values)
        addWidths(e, kCode128[std::size_t(v)]);
    addWidths(e, kCode128[106]);
    e.text = data;
    return e;
}

Encoded encodeItf(const QString& raw)
{
    Encoded e;
    QString digits = raw.trimmed();
    if (!allDigits(digits)) {
        e.error = QCoreApplication::translate("vek::barcode", "Nur Ziffern erlaubt.");
        return e;
    }
    if (digits.size() % 2)
        digits.prepend(QLatin1Char('0'));
    constexpr int wide = 3;
    auto run = [&](bool bar, bool isWide) {
        for (int i = 0; i < (isWide ? wide : 1); ++i)
            e.modules.push_back(bar);
    };
    // Start: schmal Strich, Lücke, Strich, Lücke
    for (int i = 0; i < 4; ++i)
        run(i % 2 == 0, false);
    for (int i = 0; i < digits.size(); i += 2) {
        const char* a = kItf[std::size_t(digits[i].digitValue())];
        const char* b = kItf[std::size_t(digits[i + 1].digitValue())];
        for (int k = 0; k < 5; ++k) {
            run(true, a[k] == 'W');
            run(false, b[k] == 'W');
        }
    }
    // Stopp: breiter Strich, schmale Lücke, schmaler Strich
    run(true, true);
    run(false, false);
    run(true, false);
    e.text = digits;
    return e;
}

} // namespace

QString typeLabel(Type type)
{
    switch (type) {
    case Type::Ean13: return QStringLiteral("EAN-13");
    case Type::Ean8: return QStringLiteral("EAN-8");
    case Type::UpcA: return QStringLiteral("UPC-A");
    case Type::Code128: return QStringLiteral("Code 128");
    case Type::Itf: return QCoreApplication::translate("vek::barcode", "ITF (2 aus 5 verschachtelt)");
    }
    return {};
}

QString typeId(Type type)
{
    return QString::fromLatin1(kIds[int(type)]);
}

Type typeFromId(const QString& id)
{
    for (int i = 0; i < kTypeCount; ++i)
        if (id == QLatin1String(kIds[i]))
            return Type(i);
    return Type::Ean13;
}

int eanCheckDigit(const QString& digits)
{
    int sum = 0;
    // von rechts: 3, 1, 3, …
    for (int i = 0; i < digits.size(); ++i) {
        const int d = digits[digits.size() - 1 - i].digitValue();
        sum += d * (i % 2 == 0 ? 3 : 1);
    }
    return (10 - sum % 10) % 10;
}

Encoded encode(Type type, const QString& data)
{
    switch (type) {
    case Type::Ean13:
        return encodeEan(data, 13);
    case Type::Ean8:
        return encodeEan(data, 8);
    case Type::UpcA: {
        // UPC-A = EAN-13 mit führender 0; Klarschrift ohne sie
        Encoded e = encodeEan(QLatin1Char('0') + data.trimmed(), 13);
        if (e.ok())
            e.text = e.text.mid(1);
        else if (data.trimmed().size() != 11 && data.trimmed().size() != 12)
            e.error = QCoreApplication::translate("vek::barcode", "%1 oder %2 Ziffern nötig.").arg(11).arg(12);
        return e;
    }
    case Type::Code128:
        return encodeCode128(data);
    case Type::Itf:
        return encodeItf(data);
    }
    return {};
}

} // namespace barcode

namespace {
const QString kType = QStringLiteral("barcodeType");
const QString kData = QStringLiteral("barcodeData");
const QString kText = QStringLiteral("barcodeText");
} // namespace

BarcodeObject::BarcodeObject()
{
    Style s;
    s.fill = Fill::solid(Color(0, 0, 0));
    s.stroke.reset();
    setStyle(s);
}

void BarcodeObject::setContent(barcode::Type type, const QString& data)
{
    m_type = type;
    m_data = data;
}

const barcode::Encoded& BarcodeObject::encoded() const
{
    const QString key = barcode::typeId(m_type) + QLatin1Char('|') + m_data;
    if (key != m_cacheKey) {
        m_cacheKey = key;
        m_cache = barcode::encode(m_type, m_data);
    }
    return m_cache;
}

void BarcodeObject::setNaturalSize(double moduleMm)
{
    const barcode::Encoded& e = encoded();
    const int modules = std::max<int>(1, int(e.modules.size()));
    const bool ean = m_type == barcode::Type::Ean13 || m_type == barcode::Type::Ean8 || m_type == barcode::Type::UpcA;
    // Ruhezonen: EAN 11/7 Module links und rechts, sonst 10
    const int quiet = ean ? (m_type == barcode::Type::Ean8 ? 7 : 11) : 10;
    m_size = QSizeF((modules + 2 * quiet) * moduleMm, ean ? 69.24 * moduleMm : 15.0 + (m_showText ? 3.5 : 0.0));
}

QPainterPath BarcodeObject::localPath() const
{
    QPainterPath out;
    out.setFillRule(Qt::WindingFill);
    const barcode::Encoded& e = encoded();
    if (!e.ok()) {
        // Ungültiger Inhalt: leerer Rahmen statt Strichen. Der innere Rand gegenläufig, sonst füllte WindingFill
        // beide Rechtecke zu einem schwarzen Block (Video 67)
        const QRectF outer(QPointF(0, 0), m_size);
        const QRectF inner = outer.adjusted(0.3, 0.3, -0.3, -0.3);
        out.addRect(outer);
        out.moveTo(inner.topLeft());
        out.lineTo(inner.bottomLeft());
        out.lineTo(inner.bottomRight());
        out.lineTo(inner.topRight());
        out.closeSubpath();
        return out;
    }
    const bool ean = m_type == barcode::Type::Ean13 || m_type == barcode::Type::Ean8 || m_type == barcode::Type::UpcA;
    const int quiet = ean ? (m_type == barcode::Type::Ean8 ? 7 : 11) : 10;
    const int total = int(e.modules.size()) + 2 * quiet;
    const double module = m_size.width() / total;
    const double textHeight = m_showText ? std::max(1.5, module * 9.0) : 0.0;
    const double barHeight = std::max(1.0, m_size.height() - (ean ? textHeight * 0.5 : textHeight));
    const double shortHeight = ean && m_showText ? barHeight - textHeight * 0.5 : barHeight;
    for (int i = 0; i < int(e.modules.size());) {
        if (!e.modules[std::size_t(i)]) {
            ++i;
            continue;
        }
        int j = i;
        while (j < int(e.modules.size()) && e.modules[std::size_t(j)])
            ++j;
        const bool guard = e.guards.contains(i);
        out.addRect(QRectF((quiet + i) * module, 0, (j - i) * module, guard ? barHeight : shortHeight));
        i = j;
    }
    if (m_showText && !e.text.isEmpty()) {
        QFont font(QStringLiteral("Arial"));
        font.setPixelSize(100);
        const double scale = textHeight * 0.9 / 100.0;
        auto addText = [&](const QString& text, double centerX) {
            QPainterPath t;
            t.addText(0, 0, font, text);
            const QRectF b = t.boundingRect();
            QTransform m;
            m.translate(centerX - b.center().x() * scale, m_size.height() - 0.15 * textHeight);
            m.scale(scale, scale);
            out.addPath(m.map(t));
        };
        if (m_type == barcode::Type::Ean13) {
            addText(e.text.left(1), quiet * module / 2.0);
            addText(e.text.mid(1, 6), (quiet + 3 + 21) * module);
            addText(e.text.mid(7, 6), (quiet + 50 + 21) * module);
        } else if (m_type == barcode::Type::UpcA) {
            addText(e.text.left(6), (quiet + 3 + 21) * module);
            addText(e.text.mid(6), (quiet + 50 + 21) * module);
        } else if (m_type == barcode::Type::Ean8) {
            addText(e.text.left(4), (quiet + 3 + 14) * module);
            addText(e.text.mid(4), (quiet + 36 + 14) * module);
        } else {
            addText(e.text, m_size.width() / 2.0);
        }
    }
    return out;
}

QRectF BarcodeObject::boundingRect() const
{
    return transform().mapRect(QRectF(QPointF(0, 0), m_size));
}

bool BarcodeObject::hitTest(const QPointF& point, double tolerance, bool) const
{
    QPainterPath area;
    area.addRect(QRectF(QPointF(0, 0), m_size));
    return transform().map(area).intersects(QRectF(point - QPointF(tolerance, tolerance), QSizeF(2 * tolerance, 2 * tolerance)));
}

void BarcodeObject::applyTransform(const QTransform& m)
{
    DrawObject::applyTransform(m);
    absorbScale(m_size);
}

QList<PropertyDescriptor> BarcodeObject::propertyDescriptors() const
{
    using K = PropertyDescriptor::Kind;
    QList<PropertyDescriptor> list;
    PropertyDescriptor type;
    type.id = kType;
    type.label = QObject::tr("Strichcode-Art");
    type.kind = K::List;
    for (int i = 0; i < barcode::kTypeCount; ++i)
        type.choiceLabels << barcode::typeLabel(barcode::Type(i));
    type.separatorBefore = true;
    list << type;
    PropertyDescriptor data;
    data.id = kData;
    data.label = QObject::tr("Inhalt des Strichcodes");
    data.kind = K::Text;
    data.textWidth = 130;
    list << data;
    PropertyDescriptor text;
    text.id = kText;
    text.label = QObject::tr("Klarschrift unter den Strichen");
    text.icon = QStringLiteral("barcode-text");
    text.kind = K::Toggle;
    list << text;
    return list;
}

QVariant BarcodeObject::propertyValue(const QString& id) const
{
    if (id == kType)
        return int(m_type);
    if (id == kData)
        return m_data;
    if (id == kText)
        return m_showText;
    if (id == kData + QStringLiteral(":problem"))
        return encoded().error;
    return {};
}

bool BarcodeObject::setPropertyValue(const QString& id, const QVariant& value)
{
    if (id == kType) {
        m_type = barcode::Type(std::clamp(value.toInt(), 0, barcode::kTypeCount - 1));
        return true;
    }
    if (id == kData) {
        m_data = value.toString();
        return true;
    }
    if (id == kText) {
        m_showText = value.toBool();
        return true;
    }
    return false;
}

void BarcodeObject::writeProperties(QJsonObject& out) const
{
    DrawObject::writeProperties(out);
    out[QStringLiteral("barcode")] = barcode::typeId(m_type);
    out[QStringLiteral("data")] = m_data;
    out[QStringLiteral("showText")] = m_showText;
    out[QStringLiteral("width")] = m_size.width();
    out[QStringLiteral("height")] = m_size.height();
}

void BarcodeObject::readProperties(const QJsonObject& in)
{
    DrawObject::readProperties(in);
    m_type = barcode::typeFromId(in.value(QStringLiteral("barcode")).toString());
    m_data = in.value(QStringLiteral("data")).toString();
    m_showText = in.value(QStringLiteral("showText")).toBool(true);
    m_size = QSizeF(in.value(QStringLiteral("width")).toDouble(31.35), in.value(QStringLiteral("height")).toDouble(22.85));
}

} // namespace vek
