#pragma once

#include "BitmapEffect.h"
#include "Blend.h"
#include "Node.h"
#include "Property.h"
#include "Effects.h"
#include "PathEffects.h"
#include "Ramp.h"
#include "Style.h"

#include <QPainterPath>
#include <QRectF>
#include <QSizeF>
#include <QTransform>
#include <QVariant>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek {

// Basisklasse aller Objekte, die man im Zeichenbereich erstellen kann.
//
// Ein Objekt besteht aus einer Grundform in lokalen Koordinaten (localPath) und einer
// affinen Transformation in die Seitenkoordinaten. Skalieren, Drehen und Neigen verändern
// nur die Transformation; ein gedrehtes Rechteck bleibt ein Rechteck mit Breite und Höhe.
// Alle Grundfunktionen arbeiten in Seitenkoordinaten (mm, Ursprung oben links, y nach unten).
class DrawObject : public Node {
public:
    // Grundform ohne Transformation
    virtual QPainterPath localPath() const = 0;

    // Umriss in Seitenkoordinaten (samt Hülle)
    virtual QPainterPath path() const { return withPathEffects(m_transform.map(m_envelopes.isEmpty() ? localPath() : enveloped(localPath()))); }
    // Live-Pfadeffekte (Dokumentkoordinaten), der Reihe nach; zwischengespeichert
    const QList<PathEffect>& pathEffects() const { return m_pathEffects; }
    void setPathEffects(const QList<PathEffect>& effects) { m_pathEffects = effects; }
    bool hasPathEffects() const;
    QPainterPath withPathEffects(const QPainterPath& path) const;
    // Umriss zum Einrasten und für die Ziehvorschau (Seite). Objekte aus sehr vielen Knoten
    // (Text) liefern hier ihren Rahmen, sonst müsste jede Mausbewegung tausende Glyphenknoten
    // durchsuchen.
    virtual QPainterPath snapPath() const { return path(); }
    // Achsparalleles Begrenzungsrechteck in Seitenkoordinaten, ohne Konturbreite
    virtual QRectF boundingRect() const { return path().boundingRect(); }
    // tolerance in mm; treatAsFilled: auch ungefüllte Objekte im Inneren treffen
    virtual bool hitTest(const QPointF& point, double tolerance, bool treatAsFilled) const;

    bool canContain(const Node&) const override { return false; }

    const QTransform& transform() const { return m_transform; }
    void setTransform(const QTransform& t) { m_transform = t; }
    const Style& style() const { return m_style; }
    virtual void setStyle(const Style& s) { m_style = s; }
    // Stil ändern: fn bekommt den aktuellen Stil. Eine Gruppe führt fn an jedem Kind einzeln aus,
    // deren übrige Werte (z.B. die Füllung beim Ändern der Kontur) bleiben so erhalten.
    virtual void editStyle(const std::function<void(Style&)>& fn)
    {
        Style s = m_style;
        fn(s);
        setStyle(s);
    }
    // Unschärfe wie der Gausssche Weichzeichner in Inkscape: Standardabweichung in mm,
    // 0 = scharf. Gilt für jedes Objekt samt Füllung und Kontur, bei Gruppen für den Inhalt.
    // Nur am Bildschirm/beim Ausgeben; die Pfade bleiben unverändert. Kann verlaufen (blurRamp).
    // blur() = stärkste Stelle, setBlur = gleichmässig.
    double blur() const { return m_blur.maximum(); }
    void setBlur(double mm) { m_blur = Ramp::uniform(std::max(0.0, mm)); }
    const Ramp& blurRamp() const { return m_blur; }
    // Transparenz in Prozent, gleichmässig oder verlaufend (interaktive Transparenz)
    const Ramp& transparency() const { return m_transparency; }
    const Ramp& effect(Effect e) const { return e == Effect::Blur ? m_blur : m_transparency; }
    void setEffect(Effect e, const Ramp& ramp) { (e == Effect::Blur ? m_blur : m_transparency) = ramp; }
    // Mischmodus (Transparenzwerkzeug): wie das Objekt samt Transparenz mit dem Untergrund
    // verrechnet wird; Normal = einfach darüber
    BlendMode blendMode() const { return m_blendMode; }
    void setBlendMode(BlendMode mode) { m_blendMode = mode; }
    // Unschärfe und Transparenz von other übernehmen (Umwandeln, Kombinieren)
    void copyEffects(const DrawObject& other)
    {
        m_blur = other.m_blur;
        m_transparency = other.m_transparency;
        m_blendMode = other.m_blendMode;
        m_lens = other.m_lens;
        m_bevel = other.m_bevel;
        m_shadow = other.m_shadow;
        m_contour = other.m_contour;
        m_extrusion = other.m_extrusion;
        m_blockShadow = other.m_blockShadow;
        m_envelopes = other.m_envelopes;
        m_bitmapEffects = other.m_bitmapEffects;
        m_pathEffects = other.m_pathEffects;
    }
    // Hüllen (Effekte > Hülle), nacheinander auf die lokale Geometrie angewendet; die letzte ist
    // die, die man bearbeitet ("Neue Hülle" legt eine weitere darüber)
    const QList<Envelope>& envelopes() const { return m_envelopes; }
    void setEnvelopes(const QList<Envelope>& envelopes) { m_envelopes = envelopes; }
    bool hasEnvelope() const { return !m_envelopes.isEmpty(); }
    // Lokale Geometrie (Grundform, bei Text ein Glyphenstück) durch alle Hüllen; zwischengespeichert
    QPainterPath enveloped(const QPainterPath& local) const;
    const ContourEffect& contour() const { return m_contour; }
    void setContour(const ContourEffect& c) { m_contour = c; }
    const Extrusion& extrusion() const { return m_extrusion; }
    void setExtrusion(const Extrusion& e) { m_extrusion = e; }
    // Blockschatten (Hilfsmittel 'Blockschatten')
    const BlockShadow& blockShadow() const { return m_blockShadow; }
    void setBlockShadow(const BlockShadow& s) { m_blockShadow = s; }
    const DropShadow& shadow() const { return m_shadow; }
    void setShadow(const DropShadow& s) { m_shadow = s; }
    // Effekte > Linse und Effekte > Abschrägung
    const Lens& lens() const { return m_lens; }
    void setLens(const Lens& l) { m_lens = l; }
    const Bevel& bevel() const { return m_bevel; }
    void setBevel(const Bevel& b) { m_bevel = b; }
    // Effektstapel nicht-destruktiver Bitmap-Effekte (Weichzeichnen, Rahmen, …): beim Zeichnen
    // wird das Objekt gerastert und der Stapel der Reihe nach angewendet
    const QList<BitmapEffect>& bitmapEffects() const { return m_bitmapEffects; }
    void setBitmapEffects(const QList<BitmapEffect>& effects) { m_bitmapEffects = effects; }
    bool hasBitmapEffects() const { return fx::anyActive(m_bitmapEffects); }
    // Effekt löschen: Unschärfe, Transparenz, Linse, Abschrägung weg
    void clearEffects()
    {
        m_blur = Ramp();
        m_transparency = Ramp();
        m_blendMode = BlendMode::Normal;
        m_lens = Lens();
        m_bevel = Bevel();
        m_shadow = DropShadow();
        m_contour = ContourEffect();
        m_extrusion = Extrusion();
        m_blockShadow = BlockShadow();
        m_envelopes.clear();
        m_bitmapEffects.clear();
        m_pathEffects.clear();
    }
    bool hasEffects() const { return !m_bitmapEffects.isEmpty() || m_blur.isActive() || m_transparency.type != Ramp::Type::None || m_blendMode != BlendMode::Normal || m_lens.isActive() || m_bevel.isActive() || m_shadow.active || m_contour.active || m_extrusion.active || m_blockShadow.active || !m_envelopes.isEmpty() || !m_pathEffects.isEmpty(); }
    // Gesperrt: lässt sich auswählen, aber weder verschieben noch ändern
    bool locked() const { return m_locked; }
    void setLocked(bool locked) { m_locked = locked; }
    // Ausgeblendet («Einfach» › Ebenen, Auge): weder gezeichnet noch ausgegeben, nicht anklickbar
    bool hidden() const { return m_hidden; }
    void setHidden(bool hidden) { m_hidden = hidden; }
    // Textumfluss: Mengentext auf derselben Seite fliesst um dieses Objekt
    enum class TextWrap { None, Contour, Box };
    TextWrap textWrap() const { return m_textWrap; }
    double textWrapOffset() const { return m_textWrapOffset; }
    void setTextWrap(TextWrap wrap, double offsetMm)
    {
        m_textWrap = wrap;
        m_textWrapOffset = offsetMm;
    }
    // Fläche, um die der Text fliesst (Dokumentkoordinaten, mit Abstand), leer = keine
    QPainterPath textWrapArea() const;
    // Stile (StyleSheet): Name des Objektstils und der Farbstile für Füllung und Kontur, leer = keiner
    // Verknüpfte Effekte (Effekt klonen > Verknüpft): die Effekte folgen denen dieses Objekts
    NodeId effectSource() const { return m_effectSource; }
    void setEffectSource(NodeId id) { m_effectSource = id; }
    const QString& objectStyle() const { return m_objectStyle; }
    void setObjectStyle(const QString& name) { m_objectStyle = name; }
    const QString& fillColorStyle() const { return m_fillColorStyle; }
    void setFillColorStyle(const QString& name) { m_fillColorStyle = name; }
    const QString& strokeColorStyle() const { return m_strokeColorStyle; }
    void setStrokeColorStyle(const QString& name) { m_strokeColorStyle = name; }
    // Link (ROKA 15.12.2026): Webadresse, mailto:, tel: oder Seite im Dokument (#seite-N), leer = keiner. Im PDF eine
    // anklickbare Fläche über dem Objekt, in SVG und HTML ein <a>. Text kann zusätzlich einzelne Stellen verlinken
    // (CharFormat::hyperlink). Siehe hyperlink:: (Hyperlink.h)
    const QString& hyperlink() const { return m_hyperlink; }
    void setHyperlink(const QString& url) { m_hyperlink = url; }
    // Alternativtext für Bilder und Grafiken (Barrierefreiheit): kurze Beschreibung für Bildschirmleser, leer = keiner
    const QString& altText() const { return m_altText; }
    void setAltText(const QString& text) { m_altText = text; }

    // --- Grundfunktionen ---------------------------------------------------------------
    // m wird nach der bestehenden Transformation angewendet (also in Seitenkoordinaten).
    virtual void applyTransform(const QTransform& m)
    {
        m_transform = m_transform * m;
        // "Mit Objekt skalieren": Konturbreite mit der mittleren Skalierung
        if (m_style.scaleWithObject)
            m_style.strokeWidth *= std::sqrt(std::abs(m.m11() * m.m22() - m.m12() * m.m21()));
    }

    void move(const QPointF& delta);
    // Breiter/schmaler (sx), höher/flacher (sy); anchor bleibt stehen
    void scale(double sx, double sy, const QPointF& anchor);
    // Linear vergrössern/verkleinern, Seitenverhältnis bleibt
    void scaleUniform(double factor, const QPointF& anchor) { scale(factor, factor, anchor); }
    // Begrenzungsrechteck auf target ziehen
    void resizeTo(const QRectF& target);
    // Grad im Uhrzeigersinn auf dem Bildschirm (y zeigt nach unten)
    void rotate(double degrees, const QPointF& center);
    // Neigen um anchor; Winkel in Grad
    void skew(double degreesX, double degreesY, const QPointF& anchor);

    // --- typeigene Bearbeitungsmethoden für die Eigenschaftsleiste ----------------------
    virtual QList<PropertyDescriptor> propertyDescriptors() const { return {}; }
    virtual QVariant propertyValue(const QString& /*id*/) const { return {}; }
    // Liefert false, wenn die Eigenschaft unbekannt ist
    virtual bool setPropertyValue(const QString& /*id*/, const QVariant& /*value*/) { return false; }
    virtual bool invokeAction(const QString& /*id*/) { return false; }

    // Drehwinkel der Transformation in Grad (im Uhrzeigersinn, y nach unten)
    double rotationAngle() const;

    void writeProperties(QJsonObject& out) const override;
    void readProperties(const QJsonObject& in) override;

protected:
    // Für Grundformen mit eigener Breite und Höhe (Rechteck, Ellipse, Polygon): solange die
    // Transformation nicht neigt, wandert ihre Skalierung in size, damit die Form ihre echten
    // Masse behält (wie)
    void absorbScale(QSizeF& size);

private:
    QTransform m_transform;
    Style m_style;
    Ramp m_blur;
    Ramp m_transparency;
    BlendMode m_blendMode = BlendMode::Normal;
    Lens m_lens;
    Bevel m_bevel;
    DropShadow m_shadow;
    ContourEffect m_contour;
    Extrusion m_extrusion;
    BlockShadow m_blockShadow;
    QList<Envelope> m_envelopes;
    QList<BitmapEffect> m_bitmapEffects;
    struct EnvelopeCache {
        QList<Envelope> envelopes;
        QList<std::pair<QPainterPath, QPainterPath>> paths; // lokal -> verformt
    };
    mutable EnvelopeCache m_envelopeCache;
    QList<PathEffect> m_pathEffects;
    struct PathEffectCache {
        QList<PathEffect> effects;
        QPainterPath from, to;
    };
    mutable PathEffectCache m_pathEffectCache;
    bool m_locked = false;
    bool m_hidden = false;
    TextWrap m_textWrap = TextWrap::None;
    NodeId m_effectSource = InvalidNodeId;
    QString m_objectStyle;
    QString m_fillColorStyle;
    QString m_strokeColorStyle;
    QString m_hyperlink;
    QString m_altText;
    double m_textWrapOffset = 2.0;
};

// Matrizen für die Grundfunktionen, jeweils in Seitenkoordinaten
namespace xform {
QTransform translation(const QPointF& delta);
QTransform scaling(double sx, double sy, const QPointF& anchor);
QTransform rotation(double degrees, const QPointF& center);
QTransform skewing(double degreesX, double degreesY, const QPointF& anchor);
// Bildet Rechteck from auf to ab (Skalierung + Verschiebung)
QTransform rectToRect(const QRectF& from, const QRectF& to);
} // namespace xform

} // namespace vek
