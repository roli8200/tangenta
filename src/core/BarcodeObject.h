#pragma once

#include "DrawObject.h"

#include <QSizeF>
#include <QString>
#include <QStringList>

#include <vector>

namespace vek {

// Strichcodes (1D): EAN-13, EAN-8, UPC-A, Code 128, ITF (2 aus 5 verschachtelt)
namespace barcode {

enum class Type { Ean13, Ean8, UpcA, Code128, Itf };
constexpr int kTypeCount = 5;
QString typeLabel(Type type);
QString typeId(Type type);
Type typeFromId(const QString& id);

struct Encoded {
    std::vector<bool> modules; // true = Strich, je ein Modul breit
    QString text;              // Klarschrift (bei EAN mit Prüfziffer)
    QList<int> guards;         // Module der Randzeichen (EAN/UPC: länger gezogen)
    QString error;             // leer = gültig
    bool ok() const { return error.isEmpty() && !modules.empty(); }
};
// Prüfziffer nach EAN/UPC (Gewichte 3 und 1 von rechts)
int eanCheckDigit(const QString& digits);
Encoded encode(Type type, const QString& data);

} // namespace barcode

// Strichcode als Objekt: Typ, Inhalt und Klarschrift bleiben bearbeitbar. Lokal von (0,0) bis size;
// die Striche werden mit der Füllung des Objekts gezeichnet.
class BarcodeObject final : public DrawObject {
public:
    BarcodeObject();

    QString typeName() const override { return QStringLiteral("barcode"); }
    QPainterPath localPath() const override;
    QRectF boundingRect() const override;
    bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const override;
    void applyTransform(const QTransform& m) override;

    barcode::Type type() const { return m_type; }
    QString data() const { return m_data; }
    void setContent(barcode::Type type, const QString& data);
    bool showText() const { return m_showText; }
    void setShowText(bool on) { m_showText = on; }
    QSizeF size() const { return m_size; }
    void setSize(const QSizeF& size) { m_size = size; }
    // Übliche Grösse: Modul 0.33 mm, Höhe nach Norm bzw. 15 mm
    void setNaturalSize(double moduleMm = 0.33);
    const barcode::Encoded& encoded() const;

    QList<PropertyDescriptor> propertyDescriptors() const override;
    QVariant propertyValue(const QString& id) const override;
    bool setPropertyValue(const QString& id, const QVariant& value) override;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

private:
    barcode::Type m_type = barcode::Type::Ean13;
    QString m_data = QStringLiteral("400638133393");
    bool m_showText = true;
    QSizeF m_size{31.35, 22.85};
    mutable barcode::Encoded m_cache;
    mutable QString m_cacheKey;
};

} // namespace vek
