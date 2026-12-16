#pragma once

#include <QList>
#include <QString>
#include <QStringList>

#include <optional>

namespace vek::qrbill {

// Schweizer QR-Rechnung nach den «Swiss Implementation Guidelines for the QR-bill» der SIX, Version 2.4
// (gültig ab 14.11.2026; seit 21.11.2025 nur strukturierte Adressen, Adresstyp «S») und dem «Style Guide QR-bill» 1.1:
// Daten, Prüfungen, Inhalt des Swiss QR Code und die vorgeschriebene Beschriftung in fünf Sprachen.

// Referenzart: NON ohne Referenz, QRR QR-Referenz (nur mit QR-IBAN, nur CHF), SCOR Creditor Reference ISO 11649
enum class Reference { None, Qr, Creditor };
QString referenceCode(Reference type); // «NON», «QRR», «SCOR»

// Strukturierte Adresse (Adresstyp «S»)
struct Address {
    QString name;
    QString street;
    QString building;
    QString postalCode;
    QString town;
    QString country; // ISO 3166-1, zwei Buchstaben
    // Ohne Name, Strasse, Nummer, PLZ und Ort (das Land allein zählt nicht)
    bool isEmpty() const;
    friend bool operator==(const Address&, const Address&) = default;
};

struct Bill {
    QString account; // IBAN oder QR-IBAN (Leerzeichen erlaubt)
    Address creditor;
    QString amount; // leer = der Zahler trägt den Betrag ein; sonst Zahl («1949.75», «1 949,75», «1'949.75»)
    QString currency = QStringLiteral("CHF");
    Address debtor; // leer = Feld zum Ausfüllen
    Reference referenceType = Reference::None;
    QString reference;
    QString message;          // unstrukturierte Mitteilung (Ustrd)
    QString billing;          // Rechnungsinformationen (StrdBkgInf), beginnt mit «//»
    QStringList alternatives; // alternative Verfahren (höchstens zwei)
    friend bool operator==(const Bill&, const Bill&) = default;
};

// Befund der Prüfung; field ist die Feld-Id wie in QrBillObject (account, creditorName, amount, …)
struct Problem {
    QString field;
    QString message;
};

// Zahlungsempfänger: Konto und Adresse (Extras › Optionen › Global › QR-Rechnung)
struct Creditor {
    QString account;
    Address address;
    // Weder Konto noch Name, Strasse, Nummer, PLZ oder Ort (das Land allein zählt nicht)
    bool isEmpty() const;
    friend bool operator==(const Creditor&, const Creditor&) = default;
};
// Konto und Adresse prüfen wie validate (Felder account, creditorName, …); leer = vollständig und gültig
QList<Problem> validateCreditor(const Creditor& creditor);
// Zahlungsempfänger aus den Optionen für alle QR-Rechnungen mit «Zahlungsempfänger aus den Optionen». Das Programm
// setzt ihn beim Start und nach jeder Änderung der Optionen; ohne Aufruf (Werkzeuge ohne Fenster) bleibt er leer.
void setOptionsCreditor(const Creditor& creditor);
Creditor optionsCreditor();
// Rechnet dieser Vorgang mit den Optionen des Benutzers? Das Programm mit Fenster sagt ja (beim Start); Werkzeuge ohne
// Fenster (--template-refresh) und jede Ausgabe ohne Benutzerdaten bleiben bei nein. Ohne Zugriff erscheint eine
// QR-Rechnung «aus den Optionen» ohne Angaben als neutrales Muster statt mit dem roten Hinweis.
void setOptionsAvailable(bool available);
bool optionsAvailable();
// Rechnung mit diesem Zahlungsempfänger (Konto und Adresse ersetzt)
Bill withCreditor(Bill bill, const Creditor& creditor);

// Ohne Leerzeichen, in Grossbuchstaben (IBAN, Referenzen)
QString compact(const QString& text);
// Zeilenumbrüche und Tabulatoren zu Leerzeichen, aussen gekürzt (jedes Feld ist eine Zeile)
QString singleLine(const QString& text);

// IBAN: CH oder LI, 21 Zeichen, Prüfziffern Modulo 97
bool isValidIban(const QString& iban);
// QR-IBAN: Instituts-Identifikation (Stellen 5–9) 30000–31999
bool isQrIban(const QString& iban);
// Prüfziffern einer IBAN aus Land und BBAN («CH» + «0000000000000000000»)
QString ibanWithCheckDigits(const QString& country, const QString& bban);

// QR-Referenz: 27 Ziffern, die letzte ist die Prüfziffer Modulo 10 rekursiv (Annex B)
int qrCheckDigit(const QString& digits); // -1, wenn nicht nur Ziffern
bool isValidQrReference(const QString& reference);
// 1–26 Ziffern mit führenden Nullen auf 26 Stellen und Prüfziffer ergänzen; leer bei anderen Zeichen
QString completeQrReference(const QString& digits);
// Creditor Reference (ISO 11649): «RF» + zwei Prüfziffern (Modulo 97-10) + 1–21 Zeichen
bool isValidCreditorReference(const QString& reference);
QString completeCreditorReference(const QString& body); // leer bei ungültigem Inhalt

// Betrag in Rappen bzw. Cent. Leerer Text: nullopt mit ok = true; nicht lesbar: nullopt mit ok = false.
// Versteht Tausendertrennzeichen (Leerzeichen, ' und ’), Dezimalpunkt oder -komma und «CHF»/«EUR» davor oder dahinter.
std::optional<qint64> parseAmount(const QString& text, bool* ok = nullptr, QString* error = nullptr);
QString amountText(qint64 cents);    // «1949.75» (Swiss QR Code)
QString amountDisplay(qint64 cents); // «1 949.75» (Zahlteil und Empfangsschein)

// Darstellung im Zahlteil: IBAN in Viererblöcken, QR-Referenz 2 + 5×5, Creditor Reference in Viererblöcken
QString ibanDisplay(const QString& iban);
QString referenceDisplay(Reference type, const QString& reference);

// Erlaubte Zeichen (Kapitel 4.1.1): Basic Latin, Latin-1 Supplement, Latin Extended A, Ș ș Ț ț, €.
// Liefert das erste unzulässige Zeichen
std::optional<QChar> forbiddenCharacter(const QString& text);

// «NICHT ZUR ZAHLUNG VERWENDEN» in einer der fünf Sprachen (Betrag 0.00 nur dann)
bool isNotForPayment(const QString& message);
QString notForPaymentText(const QString& language);

// Prüft alle Regeln der Implementation Guidelines; leer = gültig
QList<Problem> validate(const Bill& bill);
// Inhalt des Swiss QR Code (Kapitel 4.2.2); Zeilentrenner «\n» oder «\r\n». Prüft nicht.
QString payload(const Bill& bill, const QString& separator = QStringLiteral("\n"));
constexpr int kMaxPayload = 997; // Zeichen samt Trennern

// Beschriftung (Annex C), fest vorgeschrieben je Sprache
enum class Label {
    PaymentPart,
    Receipt,
    Account,
    Reference,
    AdditionalInformation,
    PayableBy,
    PayableByBlank,
    Currency,
    Amount,
    AcceptancePoint,
    SeparateBeforePaying,
};
// de, fr, it, en, rm
QStringList languages();
// Sprachcode («de-CH», «fr») auf eine der fünf Sprachen; leer = Deutsch, unbekannt = Englisch
QString labelLanguage(const QString& code);
QString label(Label which, const QString& language);

} // namespace vek::qrbill
