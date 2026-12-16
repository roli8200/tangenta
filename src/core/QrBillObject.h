#pragma once

#include "DrawObject.h"
#include "QrBill.h"
#include "QrCodeObject.h"
#include "TextFlow.h"

#include <QHash>
#include <QMap>
#include <QStringList>

#include <functional>
#include <memory>
#include <optional>

namespace vek {

// Schweizer QR-Rechnung: Zahlteil mit Empfangsschein, 210 × 105 mm, aufgebaut nach dem Style Guide QR-bill
// (Empfangsschein 62 mm, Zahlteil 148 mm, Swiss QR Code 46 × 46 mm mit Schweizerkreuz 7 × 7 mm, Fehlerkorrektur M).
// Lokal von (0,0) bis 210 × 105 mm. Alles wird als Vektor gezeichnet: Module als Pfad, Beschriftung als Text.
//
// Jedes Feld ist fester Text, darf {Seriendruckfelder} enthalten oder verweist auf eine Zelle einer Tabelle im
// Dokument (Tabellen-Id und Zelladresse, z. B. das Total einer Rechnung). Das Dokument löst die Verweise nach jeder
// Änderung auf (resolve), so folgen Betrag und QR-Code der Tabelle. Eine ungültige Rechnung zeigt statt des
// QR-Codes eine Warnung.
class QrBillObject final : public DrawObject {
public:
    static constexpr double kWidth = 210.0;
    static constexpr double kHeight = 105.0;
    static constexpr double kReceiptWidth = 62.0;
    static constexpr double kPaymentWidth = 148.0;
    static constexpr double kQrSize = 46.0;
    static constexpr double kCrossSize = 7.0;

    // Trennlinien: keine (perforiertes Papier), Linien mit Schere oder mit dem Hinweis «Vor der Einzahlung abzutrennen»
    enum class Separator { None, Scissors, Hint };

    // Verweis eines Feldes auf eine Tabellenzelle
    struct CellLink {
        NodeId table = InvalidNodeId;
        int row = 0;
        int column = 0;
        QString address() const; // «F9»
        friend bool operator==(const CellLink&, const CellLink&) = default;
    };
    // «F9» → (8, 5); nullopt bei ungültiger Adresse
    static std::optional<std::pair<int, int>> parseCellAddress(const QString& address);
    static QString cellAddress(int row, int column);

    struct Field {
        QString id;
        const char* label; // deutsch, unübersetzt (QT_TRANSLATE_NOOP «QObject»)
    };
    // Alle Textfelder in Dialogreihenfolge
    static const QList<Field>& fields();
    // Übersetzte Bezeichnung für Meldungen
    static QString fieldLabel(const QString& id);
    // Konto und Adresse des Zahlungsempfängers (account, creditorName … creditorCountry)
    static bool isCreditorField(const QString& id);
    static const QStringList& creditorFields();

    // Herkunft von Konto und Adresse: eigene Felder; Optionen (Schalter an, Optionen ausgefüllt); die mitgespeicherte
    // Kopie in den eigenen Feldern (Schalter an, Optionen auf diesem Rechner leer); fehlt (Schalter an, beides leer)
    enum class CreditorSource { Own, Options, Copy, Missing };
    // Befund, wenn der Zahlungsempfänger fehlt: «Zahlungsempfänger fehlt – Extras › Optionen › Global › QR-Rechnung»
    static QString missingCreditorText();
    static QString missingCreditorField(); // Feld-Id dieses Befunds

    QrBillObject();

    QString typeName() const override { return QStringLiteral("qrbill"); }
    QPainterPath localPath() const override;
    QPainterPath snapPath() const override;
    QRectF boundingRect() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;

    // Eingegebener Text eines Feldes (mit {Seriendruckfeldern})
    QString value(const QString& field) const { return m_values.value(field); }
    void setValue(const QString& field, const QString& text);
    QMap<QString, QString> values() const { return m_values; }
    std::optional<CellLink> link(const QString& field) const;
    void setLink(const QString& field, const std::optional<CellLink>& link);
    QMap<QString, CellLink> links() const { return m_links; }

    QString currency() const { return m_currency; }
    void setCurrency(const QString& currency) { m_currency = currency; }
    qrbill::Reference referenceType() const { return m_referenceType; }
    void setReferenceType(qrbill::Reference type) { m_referenceType = type; }
    // Sprache der Beschriftung (de, fr, it, en, rm); leer = Sprache der Seite bzw. des Dokuments
    QString language() const { return m_language; }
    void setLanguage(const QString& language) { m_language = language; }
    Separator separator() const { return m_separator; }
    void setSeparator(Separator s) { m_separator = s; }
    // Erlaubt sind Arial, Helvetica, Frutiger und Liberation Sans
    static QStringList fontFamilies();
    QString fontFamily() const { return m_font; }
    void setFontFamily(const QString& family) { m_font = family; }
    bool whiteBackground() const { return m_background; }
    void setWhiteBackground(bool on) { m_background = on; }

    // «Zahlungsempfänger aus den Optionen»: Konto und Adresse kommen aus Extras › Optionen › Global › QR-Rechnung
    // (qrbill::optionsCreditor), auf jedem Rechner aus dessen Optionen. Die eigenen Felder sind dann die Kopie für
    // andere Rechner: Beim Speichern stehen dort die verwendeten Angaben; ein Rechner ohne eigene Angaben zeigt die Kopie.
    bool creditorFromOptions() const { return m_creditorFromOptions; }
    void setCreditorFromOptions(bool on) { m_creditorFromOptions = on; }
    CreditorSource creditorSource() const;
    bool creditorMissing() const { return creditorSource() == CreditorSource::Missing; }
    // Konto und Adresse, wie sie in die Rechnung kommen (je nach Herkunft)
    qrbill::Creditor creditor() const;
    // Konto und Adresse als eigene Felder übernehmen (Verknüpfungen dieser Felder gelöst)
    void keepCreditor(const qrbill::Creditor& creditor);

    // Vom Dokument nach jeder Änderung: Werte der verknüpften Zellen und die Sprache der Seite übernehmen
    void resolve(const std::function<const DrawObject*(NodeId)>& lookup, const QString& pageLanguage) const;
    // Wert eines Feldes, wie er in die Rechnung kommt: Tabellenzelle bzw. Text, Seriendruckfelder des aktuellen
    // Datensatzes eingesetzt
    QString resolvedValue(const QString& field) const;
    qrbill::Bill bill() const;
    // Sprache der Beschriftung, wie gezeichnet
    QString shownLanguage() const;
    // Befunde: fehlende Tabellen, Seriendruckfelder ohne Wert, Regeln der Implementation Guidelines
    QList<qrbill::Problem> problems() const;
    bool isValid() const { return problems().isEmpty(); }
    // Inhalt des Swiss QR Code (Zeilentrenner LF); leer, solange die Rechnung ungültig ist
    QString payload() const;
    const qr::Matrix& matrix() const;

    struct Drawing {
        QPainterPath background; // weisse Fläche des Zahlteils mit Empfangsschein
        QPainterPath qr;         // Module und Schweizerkreuz (schwarz, Löcher im Kreuz)
        QPainterPath ink;        // Eckmarken, Trennlinien, Schere (schwarz)
        QPainterPath alert;      // Warnrahmen statt des QR-Codes (rot)
        QPainterPath sample;     // Muster statt des QR-Codes (grau, sampleColor): ohne Zugriff auf die Optionen
        QList<TextPiece> texts;  // Beschriftung und Werte (schwarz), Warnung (rot), Muster (grau)
        QPainterPath all;        // alles als Umriss (localPath)
        QRectF receipt, payment, qrRect, crossRect;
    };
    const Drawing& drawing() const;
    // Farbe des Musters (Drawing::sample)
    static Color sampleColor();
    // Wird als Muster gezeichnet: «aus den Optionen», nirgends Angaben und kein Zugriff auf die Optionen
    // (qrbill::optionsAvailable), z. B. Vorschaubilder der mitgelieferten Vorlagen
    bool showsSample() const;

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    QMap<QString, QString> m_values;
    QMap<QString, CellLink> m_links;
    QString m_currency = QStringLiteral("CHF");
    qrbill::Reference m_referenceType = qrbill::Reference::None;
    QString m_language;
    Separator m_separator = Separator::Scissors;
    QString m_font = QStringLiteral("Arial");
    bool m_background = true;
    bool m_creditorFromOptions = false;

    // Eigene Felder des Zahlungsempfängers, aufgelöst (Tabellenzellen, Seriendruck)
    qrbill::Creditor ownCreditor() const;

    // Aufgelöst (nicht gespeichert): Zellwerte je verknüpftem Feld, fehlende Verweise, Sprache der Seite
    mutable QHash<QString, QString> m_linked;
    mutable QHash<QString, QString> m_linkErrors;
    mutable QString m_pageLanguage;

    struct Key {
        qrbill::Bill bill;
        QStringList extra; // Befunde ausserhalb der Regeln (Verweise, Seriendruck)
        QString language;
        Separator separator = Separator::Scissors;
        QString font;
        bool background = true;
        bool sample = false; // Muster statt Hinweis
        friend bool operator==(const Key&, const Key&) = default;
    };
    struct Cache {
        Key key;
        QList<qrbill::Problem> problems;
        QString payload;
        qr::Matrix matrix;
        Drawing drawing;
    };
    Key currentKey() const;
    std::shared_ptr<const Cache> cache() const;
    mutable std::shared_ptr<const Cache> m_cache;
};

} // namespace vek
