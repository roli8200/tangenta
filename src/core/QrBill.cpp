#include "QrBill.h"

#include <QObject>
#include <QRegularExpression>

#include <array>

namespace vek::qrbill {

QString referenceCode(Reference type)
{
    switch (type) {
    case Reference::Qr: return QStringLiteral("QRR");
    case Reference::Creditor: return QStringLiteral("SCOR");
    case Reference::None: break;
    }
    return QStringLiteral("NON");
}

bool Address::isEmpty() const
{
    // Das Land allein zählt nicht (vorbelegt mit CH)
    return name.trimmed().isEmpty() && street.trimmed().isEmpty() && building.trimmed().isEmpty() && postalCode.trimmed().isEmpty()
           && town.trimmed().isEmpty();
}

QString compact(const QString& text)
{
    QString out;
    out.reserve(text.size());
    for (const QChar c : text)
        if (!c.isSpace())
            out += c.toUpper();
    return out;
}

QString singleLine(const QString& text)
{
    QString out = text;
    out.replace(QLatin1String("\r\n"), QLatin1String(" "));
    for (QChar& c : out)
        if (c == u'\n' || c == u'\r' || c == u'\t')
            c = u' ';
    return out.trimmed();
}

namespace {

// Modulo 97 einer Zeichenkette aus Ziffern und Buchstaben (A = 10 … Z = 35), schrittweise
int mod97(const QString& text)
{
    int rest = 0;
    for (const QChar c : text) {
        int value = -1;
        if (c >= u'0' && c <= u'9')
            value = c.unicode() - u'0';
        else if (c >= u'A' && c <= u'Z')
            value = c.unicode() - u'A' + 10;
        else
            return -1;
        rest = value >= 10 ? (rest * 100 + value) % 97 : (rest * 10 + value) % 97;
    }
    return rest;
}

bool alnum(const QString& text)
{
    for (const QChar c : text)
        if (!((c >= u'0' && c <= u'9') || (c >= u'A' && c <= u'Z') || (c >= u'a' && c <= u'z')))
            return false;
    return !text.isEmpty();
}

bool digitsOnly(const QString& text)
{
    for (const QChar c : text)
        if (c < u'0' || c > u'9')
            return false;
    return !text.isEmpty();
}

} // namespace

bool isValidIban(const QString& iban)
{
    const QString s = compact(iban);
    if (s.size() != 21 || !(s.startsWith(QLatin1String("CH")) || s.startsWith(QLatin1String("LI"))) || !alnum(s))
        return false;
    if (!digitsOnly(s.mid(2, 2)))
        return false;
    return mod97(s.mid(4) + s.left(4)) == 1;
}

bool isQrIban(const QString& iban)
{
    const QString s = compact(iban);
    if (s.size() < 9 || !digitsOnly(s.mid(4, 5)))
        return false;
    const int iid = s.mid(4, 5).toInt();
    return iid >= 30000 && iid <= 31999;
}

QString ibanWithCheckDigits(const QString& country, const QString& bban)
{
    const QString c = compact(country), b = compact(bban);
    const int rest = mod97(b + c + QStringLiteral("00"));
    if (rest < 0 || c.size() != 2)
        return {};
    return c + QStringLiteral("%1").arg(98 - rest, 2, 10, QLatin1Char('0')) + b;
}

int qrCheckDigit(const QString& digits)
{
    static constexpr std::array<int, 10> table{0, 9, 4, 6, 8, 2, 7, 1, 3, 5};
    if (!digitsOnly(digits))
        return -1;
    int carry = 0;
    for (const QChar c : digits)
        carry = table[std::size_t((carry + (c.unicode() - u'0')) % 10)];
    return (10 - carry) % 10;
}

bool isValidQrReference(const QString& reference)
{
    const QString s = compact(reference);
    if (s.size() != 27 || !digitsOnly(s) || s.count(QLatin1Char('0')) == 27)
        return false;
    return qrCheckDigit(s.left(26)) == s.at(26).unicode() - u'0';
}

QString completeQrReference(const QString& digits)
{
    const QString s = compact(digits);
    if (!digitsOnly(s) || s.size() > 26)
        return {};
    const QString padded = QString(26 - s.size(), QLatin1Char('0')) + s;
    return padded + QString::number(qrCheckDigit(padded));
}

bool isValidCreditorReference(const QString& reference)
{
    const QString s = compact(reference);
    if (s.size() < 5 || s.size() > 25 || !s.startsWith(QLatin1String("RF")) || !alnum(s) || !digitsOnly(s.mid(2, 2)))
        return false;
    return mod97(s.mid(4) + s.left(4)) == 1;
}

QString completeCreditorReference(const QString& body)
{
    QString s = compact(body);
    if (s.startsWith(QLatin1String("RF")) && s.size() >= 4 && digitsOnly(s.mid(2, 2)))
        s = s.mid(4); // vorhandene (vielleicht falsche) Prüfziffern ersetzen
    if (!alnum(s) || s.size() > 21)
        return {};
    const int rest = mod97(s + QStringLiteral("RF00"));
    return QStringLiteral("RF%1").arg(98 - rest, 2, 10, QLatin1Char('0')) + s;
}

std::optional<qint64> parseAmount(const QString& text, bool* ok, QString* error)
{
    auto fail = [&](const QString& why) -> std::optional<qint64> {
        if (ok)
            *ok = false;
        if (error)
            *error = why;
        return std::nullopt;
    };
    if (ok)
        *ok = true;
    QString s = text.trimmed();
    // Währung davor oder dahinter
    for (const QString& unit : {QStringLiteral("CHF"), QStringLiteral("EUR"), QStringLiteral("SFr."), QStringLiteral("Fr."), QStringLiteral("€")}) {
        if (s.startsWith(unit, Qt::CaseInsensitive))
            s = s.mid(unit.size()).trimmed();
        if (s.endsWith(unit, Qt::CaseInsensitive))
            s = s.left(s.size() - unit.size()).trimmed();
    }
    if (s.isEmpty())
        return std::nullopt;
    if (s.startsWith(u'-') || s.startsWith(QChar(0x2212)))
        return fail(QObject::tr("Der Betrag darf nicht negativ sein."));
    if (s.startsWith(u'+'))
        s = s.mid(1);
    // «50.–» (Franken ohne Rappen)
    for (const QString& tail : {QStringLiteral(".-"), QStringLiteral(".–"), QStringLiteral(",-"), QStringLiteral(",–")})
        if (s.endsWith(tail))
            s = s.left(s.size() - tail.size());
    // Tausendertrennzeichen
    for (const QChar c : {QChar(u'\''), QChar(0x2019), QChar(u' '), QChar(0x00A0), QChar(0x202F), QChar(0x2009)})
        s.remove(c);
    const qsizetype dots = s.count(u'.'), commas = s.count(u',');
    QChar decimal;
    if (dots > 0 && commas > 0) {
        decimal = s.lastIndexOf(u'.') > s.lastIndexOf(u',') ? u'.' : u',';
        s.remove(decimal == u'.' ? u',' : u'.');
    } else if (dots == 1) {
        decimal = u'.';
    } else if (commas == 1) {
        decimal = u',';
    } else if (dots > 1 || commas > 1) {
        s.remove(u'.');
        s.remove(u',');
    }
    QString whole = s, fraction;
    if (!decimal.isNull()) {
        if (s.count(decimal) != 1)
            return fail(QObject::tr("«%1» ist kein Betrag.").arg(text.trimmed()));
        whole = s.section(decimal, 0, 0);
        fraction = s.section(decimal, 1, 1);
    }
    if (whole.isEmpty())
        whole = QStringLiteral("0");
    if (!digitsOnly(whole) || (!fraction.isEmpty() && !digitsOnly(fraction)))
        return fail(QObject::tr("«%1» ist kein Betrag.").arg(text.trimmed()));
    if (fraction.size() > 2)
        return fail(QObject::tr("Der Betrag hat mehr als zwei Nachkommastellen."));
    while (whole.size() > 1 && whole.startsWith(u'0'))
        whole.remove(0, 1);
    if (whole.size() > 9)
        return fail(QObject::tr("Der Betrag ist zu gross (höchstens 999 999 999.99)."));
    fraction = fraction.leftJustified(2, QLatin1Char('0'));
    return whole.toLongLong() * 100 + fraction.toLongLong();
}

QString amountText(qint64 cents)
{
    return QStringLiteral("%1.%2").arg(cents / 100).arg(cents % 100, 2, 10, QLatin1Char('0'));
}

QString amountDisplay(qint64 cents)
{
    const QString whole = QString::number(cents / 100);
    QString grouped;
    for (qsizetype i = 0; i < whole.size(); ++i) {
        if (i > 0 && (whole.size() - i) % 3 == 0)
            grouped += u' ';
        grouped += whole.at(i);
    }
    return grouped + QStringLiteral(".%1").arg(cents % 100, 2, 10, QLatin1Char('0'));
}

namespace {

QString blocks(const QString& text, int first, int size)
{
    QString out = text.left(first);
    for (qsizetype i = first; i < text.size(); i += size) {
        if (!out.isEmpty())
            out += u' ';
        out += text.mid(i, size);
    }
    return out;
}

} // namespace

QString ibanDisplay(const QString& iban)
{
    return blocks(compact(iban), 0, 4);
}

QString referenceDisplay(Reference type, const QString& reference)
{
    const QString s = compact(reference);
    switch (type) {
    case Reference::Qr: return blocks(s, s.size() > 25 ? int(s.size() - 25) : 0, 5); // 2 Ziffern, dann 5 × 5
    case Reference::Creditor: return blocks(s, 0, 4);
    case Reference::None: break;
    }
    return {};
}

std::optional<QChar> forbiddenCharacter(const QString& text)
{
    for (const QChar c : text) {
        const char16_t u = c.unicode();
        const bool ok = (u >= 0x20 && u <= 0x7E) || (u >= 0xA0 && u <= 0x17F) || (u >= 0x218 && u <= 0x21B) || u == 0x20AC;
        if (!ok)
            return c;
    }
    return std::nullopt;
}

namespace {

// Annex C, in der Reihenfolge von Label; je Sprache de, fr, it, en, rm
struct Texts {
    const char* de;
    const char* fr;
    const char* it;
    const char* en;
    const char* rm;
};

const Texts kLabels[] = {
    {"Zahlteil", "Section paiement", "Sezione pagamento", "Payment part", "Part da pajament"},
    {"Empfangsschein", "Récépissé", "Ricevuta", "Receipt", "Quittanza"},
    {"Konto / Zahlbar an", "Compte / Payable à", "Conto / Pagabile a", "Account / Payable to", "Conto / Da pajar a"},
    {"Referenz", "Référence", "Riferimento", "Reference", "Referenza"},
    {"Zusätzliche Informationen", "Informations supplémentaires", "Informazioni supplementari", "Additional information",
     "Infurmaziuns supplementaras"},
    {"Zahlbar durch", "Payable par", "Pagabile da", "Payable by", "Da pajar da"},
    {"Zahlbar durch (Name/Adresse)", "Payable par (nom/adresse)", "Pagabile da (nome/indirizzo)", "Payable by (name/address)",
     "Da pajar da (num/adressa)"},
    {"Währung", "Monnaie", "Valuta", "Currency", "Valuta"},
    {"Betrag", "Montant", "Importo", "Amount", "Import"},
    {"Annahmestelle", "Point de dépôt", "Punto di accettazione", "Acceptance point", "Post da recepziun"},
    {"Vor der Einzahlung abzutrennen", "A détacher avant le versement", "Da staccare prima del versamento", "Separate before paying in",
     "Da distatgar avant che pajar"},
};

const Texts kNotForPayment{"NICHT ZUR ZAHLUNG VERWENDEN", "NE PAS UTILISER POUR LE PAIEMENT", "NON UTILIZZARE PER IL PAGAMENTO",
                           "DO NOT USE FOR PAYMENT", "BETG DUVRAR PER IL PAJAMENT"};

QString pick(const Texts& t, const QString& language)
{
    const QString l = labelLanguage(language);
    const char* s = l == QLatin1String("fr") ? t.fr : l == QLatin1String("it") ? t.it : l == QLatin1String("en") ? t.en : l == QLatin1String("rm") ? t.rm : t.de;
    return QString::fromUtf8(s);
}

} // namespace

QStringList languages()
{
    return {QStringLiteral("de"), QStringLiteral("fr"), QStringLiteral("it"), QStringLiteral("en"), QStringLiteral("rm")};
}

QString labelLanguage(const QString& code)
{
    const QString c = code.trimmed().toLower().section(QRegularExpression(QStringLiteral("[-_]")), 0, 0);
    if (c.isEmpty())
        return QStringLiteral("de");
    return languages().contains(c) ? c : QStringLiteral("en");
}

QString label(Label which, const QString& language)
{
    return pick(kLabels[static_cast<int>(which)], language);
}

bool isNotForPayment(const QString& message)
{
    const QString m = message.simplified();
    for (const QString& l : languages())
        if (m == pick(kNotForPayment, l))
            return true;
    return false;
}

QString notForPaymentText(const QString& language)
{
    return pick(kNotForPayment, language);
}

namespace {

void checkAddress(QList<Problem>& out, const Address& a, const QString& prefix, const QString& who)
{
    auto add = [&](const char* field, const QString& message) { out << Problem{prefix + QLatin1String(field), who + QStringLiteral(": ") + message}; };
    const QString name = singleLine(a.name), street = singleLine(a.street), building = singleLine(a.building),
                  postal = singleLine(a.postalCode), town = singleLine(a.town), country = compact(a.country);
    if (name.isEmpty())
        add("Name", QObject::tr("Der Name fehlt."));
    else if (name.size() > 70)
        add("Name", QObject::tr("Der Name darf höchstens 70 Zeichen haben (jetzt %1).").arg(name.size()));
    if (street.size() > 70)
        add("Street", QObject::tr("Die Strasse darf höchstens 70 Zeichen haben."));
    if (building.size() > 16)
        add("Building", QObject::tr("Die Hausnummer darf höchstens 16 Zeichen haben."));
    if (postal.isEmpty())
        add("PostalCode", QObject::tr("Die Postleitzahl fehlt."));
    else if (postal.size() > 16)
        add("PostalCode", QObject::tr("Die Postleitzahl darf höchstens 16 Zeichen haben."));
    else if (QRegularExpression(QStringLiteral("^[A-Za-z]{1,3}-\\d")).match(postal).hasMatch())
        add("PostalCode", QObject::tr("Die Postleitzahl ohne Landeskennzeichen eingeben (z. B. 8000 statt CH-8000)."));
    if (town.isEmpty())
        add("Town", QObject::tr("Der Ort fehlt."));
    else if (town.size() > 35)
        add("Town", QObject::tr("Der Ort darf höchstens 35 Zeichen haben (jetzt %1).").arg(town.size()));
    if (country.isEmpty())
        add("Country", QObject::tr("Das Land fehlt (zweistelliger Code, z. B. CH)."));
    else if (country.size() != 2 || !country.at(0).isLetter() || !country.at(1).isLetter() || country.at(0).unicode() > 'Z'
             || country.at(1).unicode() > 'Z')
        add("Country", QObject::tr("Das Land muss ein zweistelliger Code sein (z. B. CH, LI, DE)."));
    const std::pair<const char*, QString> parts[] = {{"Name", name}, {"Street", street}, {"Building", building},
                                                     {"PostalCode", postal}, {"Town", town}};
    for (const auto& [field, value] : parts)
        if (const std::optional<QChar> bad = forbiddenCharacter(value))
            add(field, QObject::tr("Das Zeichen «%1» ist in der QR-Rechnung nicht erlaubt.").arg(*bad));
}

} // namespace

// --- Zahlungsempfänger aus den Optionen --------------------------------------------------

namespace {

Creditor& sharedCreditor()
{
    static Creditor creditor;
    return creditor;
}

bool& sharedAvailable()
{
    static bool available = false;
    return available;
}

} // namespace

bool Creditor::isEmpty() const
{
    return compact(account).isEmpty() && address.isEmpty();
}

QList<Problem> validateCreditor(const Creditor& creditor)
{
    // Wie eine Rechnung ohne Betrag und Zahler prüfen; nur die Befunde zu Konto und Adresse zählen
    Bill b;
    b.account = creditor.account;
    b.creditor = creditor.address;
    QList<Problem> out;
    for (const Problem& p : validate(b))
        if (p.field == QLatin1String("account") || p.field.startsWith(QLatin1String("creditor")))
            out << p;
    return out;
}

void setOptionsCreditor(const Creditor& creditor)
{
    sharedCreditor() = creditor;
}

Creditor optionsCreditor()
{
    return sharedCreditor();
}

void setOptionsAvailable(bool available)
{
    sharedAvailable() = available;
}

bool optionsAvailable()
{
    return sharedAvailable();
}

Bill withCreditor(Bill bill, const Creditor& creditor)
{
    bill.account = singleLine(creditor.account);
    const Address& a = creditor.address;
    bill.creditor = {singleLine(a.name), singleLine(a.street), singleLine(a.building), singleLine(a.postalCode), singleLine(a.town),
                     singleLine(a.country)};
    return bill;
}

QList<Problem> validate(const Bill& b)
{
    QList<Problem> out;
    auto add = [&](const char* field, const QString& message) { out << Problem{QLatin1String(field), message}; };

    // Konto
    const QString iban = compact(b.account);
    bool ibanOk = false;
    if (iban.isEmpty())
        add("account", QObject::tr("Das Konto (IBAN) fehlt."));
    else if (!iban.startsWith(QLatin1String("CH")) && !iban.startsWith(QLatin1String("LI")))
        add("account", QObject::tr("Die IBAN muss mit CH oder LI beginnen."));
    else if (iban.size() != 21)
        add("account", QObject::tr("Die IBAN muss 21 Zeichen lang sein (ohne Leerzeichen), sie hat %1.").arg(iban.size()));
    else if (!alnum(iban))
        add("account", QObject::tr("Die IBAN darf nur Buchstaben und Ziffern enthalten."));
    else if (!isValidIban(iban))
        add("account", QObject::tr("Die Prüfziffer der IBAN stimmt nicht – bitte die IBAN kontrollieren."));
    else
        ibanOk = true;
    const bool qrIban = ibanOk && isQrIban(iban);

    checkAddress(out, b.creditor, QStringLiteral("creditor"), QObject::tr("Zahlbar an"));

    // Betrag und Währung
    const QString currency = compact(b.currency);
    if (currency != QLatin1String("CHF") && currency != QLatin1String("EUR"))
        add("currency", QObject::tr("Als Währung sind nur CHF und EUR erlaubt."));
    bool amountOk = true;
    QString amountError;
    const std::optional<qint64> cents = parseAmount(b.amount, &amountOk, &amountError);
    if (!amountOk)
        add("amount", amountError);
    else if (cents && *cents == 0 && !isNotForPayment(b.message))
        add("amount", QObject::tr("Der Betrag muss mindestens 0.01 sein (0.00 nur mit der Mitteilung «NICHT ZUR ZAHLUNG VERWENDEN»)."));

    if (!b.debtor.isEmpty())
        checkAddress(out, b.debtor, QStringLiteral("debtor"), QObject::tr("Zahlbar durch"));

    // Referenz: QR-IBAN nur mit QRR, IBAN nur mit SCOR oder NON (Kapitel 4.3.2, Version 2.4: QRR nur in CHF)
    const QString reference = compact(b.reference);
    switch (b.referenceType) {
    case Reference::Qr:
        if (ibanOk && !qrIban)
            add("referenceType", QObject::tr("Die QR-Referenz (QRR) ist nur mit einer QR-IBAN erlaubt (Institut 30000–31999); "
                                             "mit dieser IBAN eine Creditor Reference (SCOR) oder keine Referenz wählen."));
        if (currency == QLatin1String("EUR"))
            add("currency", QObject::tr("QR-IBAN und QR-Referenz sind nur für Rechnungen in CHF erlaubt; "
                                        "für EUR eine IBAN mit Creditor Reference oder ohne Referenz verwenden."));
        if (reference.isEmpty())
            add("reference", QObject::tr("Die QR-Referenz fehlt."));
        else if (reference.size() != 27 || !digitsOnly(reference))
            add("reference", QObject::tr("Die QR-Referenz muss aus 27 Ziffern bestehen (jetzt %1 Zeichen).").arg(reference.size()));
        else if (reference.count(QLatin1Char('0')) == 27)
            add("reference", QObject::tr("Die QR-Referenz darf nicht nur aus Nullen bestehen."));
        else if (!isValidQrReference(reference))
            add("reference", QObject::tr("Die Prüfziffer der QR-Referenz stimmt nicht (richtig wäre %1).").arg(qrCheckDigit(reference.left(26))));
        break;
    case Reference::Creditor:
        if (qrIban)
            add("referenceType", QObject::tr("Mit einer QR-IBAN ist nur die QR-Referenz (QRR) erlaubt."));
        if (reference.isEmpty())
            add("reference", QObject::tr("Die Creditor Reference fehlt."));
        else if (!reference.startsWith(QLatin1String("RF")) || reference.size() < 5 || reference.size() > 25 || !alnum(reference))
            add("reference", QObject::tr("Die Creditor Reference muss mit RF beginnen und 5 bis 25 Buchstaben und Ziffern haben."));
        else if (!isValidCreditorReference(reference))
            add("reference", QObject::tr("Die Prüfziffern der Creditor Reference stimmen nicht."));
        break;
    case Reference::None:
        if (qrIban)
            add("referenceType", QObject::tr("Mit einer QR-IBAN ist eine QR-Referenz (QRR) nötig."));
        if (!reference.isEmpty())
            add("reference", QObject::tr("Ohne Referenz (NON) muss das Feld Referenz leer bleiben."));
        break;
    }

    // Zusätzliche Informationen
    const QString message = singleLine(b.message), billing = singleLine(b.billing);
    if (message.size() > 140)
        add("message", QObject::tr("Die Mitteilung darf höchstens 140 Zeichen haben (jetzt %1).").arg(message.size()));
    if (!billing.isEmpty() && !billing.startsWith(QLatin1String("//")))
        add("billing", QObject::tr("Rechnungsinformationen beginnen mit «//» (z. B. //S1/10/2026-0147/11/261207)."));
    if (message.size() <= 140 && message.size() + billing.size() > 140)
        add("billing", QObject::tr("Mitteilung und Rechnungsinformationen zusammen dürfen höchstens 140 Zeichen haben (jetzt %1).")
                           .arg(message.size() + billing.size()));
    QStringList alternatives;
    for (const QString& a : b.alternatives)
        if (!singleLine(a).isEmpty())
            alternatives << singleLine(a);
    if (alternatives.size() > 2)
        add("alternative1", QObject::tr("Höchstens zwei alternative Verfahren sind erlaubt."));
    for (int i = 0; i < alternatives.size() && i < 2; ++i)
        if (alternatives[i].size() > 100)
            add(i == 0 ? "alternative1" : "alternative2", QObject::tr("Ein alternatives Verfahren darf höchstens 100 Zeichen haben."));
    const std::pair<const char*, QString> texts[] = {{"reference", b.reference}, {"message", message}, {"billing", billing}};
    for (const auto& [field, value] : texts)
        if (const std::optional<QChar> bad = forbiddenCharacter(value))
            add(field, QObject::tr("Das Zeichen «%1» ist in der QR-Rechnung nicht erlaubt.").arg(*bad));
    for (int i = 0; i < alternatives.size() && i < 2; ++i)
        if (const std::optional<QChar> bad = forbiddenCharacter(alternatives[i]))
            add(i == 0 ? "alternative1" : "alternative2", QObject::tr("Das Zeichen «%1» ist in der QR-Rechnung nicht erlaubt.").arg(*bad));

    if (out.isEmpty() && payload(b).size() > kMaxPayload)
        add("message", QObject::tr("Die QR-Rechnung hat zu viele Daten für den Swiss QR Code (höchstens %1 Zeichen).").arg(kMaxPayload));
    return out;
}

QString payload(const Bill& b, const QString& separator)
{
    QStringList lines{QStringLiteral("SPC"), QStringLiteral("0200"), QStringLiteral("1"), compact(b.account)};
    auto address = [&lines](const Address& a) {
        lines << QStringLiteral("S") << singleLine(a.name) << singleLine(a.street) << singleLine(a.building) << singleLine(a.postalCode)
              << singleLine(a.town) << compact(a.country);
    };
    address(b.creditor);
    for (int i = 0; i < 7; ++i) // Endgültiger Zahlungsempfänger: nicht ausfüllen
        lines << QString();
    bool ok = true;
    const std::optional<qint64> cents = parseAmount(b.amount, &ok);
    lines << (cents ? amountText(*cents) : ok ? QString() : singleLine(b.amount)) << compact(b.currency);
    if (b.debtor.isEmpty()) {
        for (int i = 0; i < 7; ++i)
            lines << QString();
    } else {
        address(b.debtor);
    }
    lines << referenceCode(b.referenceType) << (b.referenceType == Reference::None ? QString() : compact(b.reference)) << singleLine(b.message)
          << QStringLiteral("EPD");
    // Zeilen mit Status A: nur, wenn benutzt (Rechnungsinformationen vor den alternativen Verfahren)
    QStringList alternatives;
    for (const QString& a : b.alternatives)
        if (!singleLine(a).isEmpty() && alternatives.size() < 2)
            alternatives << singleLine(a);
    const QString billing = singleLine(b.billing);
    if (!alternatives.isEmpty())
        lines << billing << alternatives;
    else if (!billing.isEmpty())
        lines << billing;
    return lines.join(separator);
}

} // namespace vek::qrbill
