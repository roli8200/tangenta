#pragma once

#include "Property.h"
#include "Ramp.h"

#include <QHash>
#include <QPointer>
#include <QToolBar>

#include <functional>

class QBoxLayout;
class QComboBox;
class QMenu;
class QDoubleSpinBox;
class QSlider;
class QToolButton;

namespace vek {

class Canvas;
class Editor;
struct CharFormat;
struct TextParagraph;

// Eigenschaftsleiste. Der Inhalt richtet sich nach der Auswahl:
//  - nichts ausgewählt: Seitengrösse und Ausrichtung
//  - Hilfslinie: Ankerpunkt und Winkel
//  - Beschneiden, Radierer, künstlerische Medien: die Einstellungen des Werkzeugs
//  - interaktives Füllwerkzeug: Füllart, Verlaufsfarben, Winkel, Randauffüllung
//  - Objekte: Lage, Grösse, Skalierung, Drehwinkel, Spiegeln, dann die typeigenen
//    Eigenschaften (DrawObject::propertyDescriptors), zuletzt die Konturbreite
class PropertyBar : public QToolBar {
    Q_OBJECT

public:
    PropertyBar(Editor& editor, Canvas& canvas, QWidget* parent = nullptr);

    // --- Kurze Stufe der Perspektive «Einfach» (ROKA 14.12.2026, PropertyBarCompact.cpp) ---------------------------
    // Grössere Knöpfe, nur das Nötigste je Auswahl: Text (Schrift, Grösse − / +, Farbe, Fett, Kursiv, Ausrichtung),
    // Formen (Füllfarbe, Kontur, Ecken beim Rechteck, Transparenz), Linien (Farbe, Kontur), Bitmaps (Bildabschnitt),
    // immer Nach vorne, Nach hinten, Duplizieren, Löschen, Sperren und «Mehr …»; ohne Auswahl die Seite (Format,
    // Breite × Höhe, Hoch/Quer, Hintergrundfarbe, Anschnitt; «Grösse ändern …» steht in der oberen Leiste). Werkzeuge
    // mit eigener Leiste (Beschneiden, Knoten, interaktive Werkzeuge …) zeigen weiter die volle Leiste. Aus = wie bisher.
    void setCompact(bool on);
    bool isCompact() const { return m_compact; }
    // Art der Auswahl in der kurzen Stufe: "page", "text", "rectangle", "shape", "line", "image", "chart", "table", "mockup",
    // "background" (gewählter Seitenhintergrund, PropertyBarBackground.cpp)
    QString compactKind() const;
    // Abschnitt für eine ausgewählte Bitmap in der kurzen Stufe (das Hauptfenster setzt SimpleImageBar). Die Leiste
    // übernimmt das Widget; nullptr = nur Transparenz und die gemeinsamen Knöpfe
    void setImageSection(QWidget* section);
    QWidget* imageSection() const { return m_imageSection; }
    // «Mehr …» der kurzen Stufe: das Hauptfenster füllt das Menü mit den passenden vollen Dialogen (kind wie compactKind)
    void setMoreMenu(std::function<void(QMenu* menu, const QString& kind)> fill) { m_moreMenu = std::move(fill); }

protected:
    void resizeEvent(QResizeEvent* event) override;

signals:
    // Bitmap-Befehle; das Hauptfenster öffnet die Dialoge
    void editBitmapRequested();
    void traceRequested(int preset, bool quick);
    void alignDialogRequested();
    // Befehlsknopf eines Objekttyps (PropertyDescriptor::Kind::Action), z.B. "qrEdit"
    void objectActionRequested(const QString& id);
    // Ungültiger Wert in einem Textfeld eines Objekts (z.B. falsche Prüfziffer im Strichcode); leer = wieder gültig
    void problemReported(const QString& problem);
    // Kontextleiste «Hintergrund» › «Ändern …»: das Hauptfenster öffnet Elemente › Hintergründe
    void backgroundCatalogRequested();

private:
    void rebuild();
    void sync(); // neu aufbauen oder nur auffrischen
    void refresh();
    void buildSections();
    QString layoutSignature() const;
    // Kurze Stufe (PropertyBarCompact.cpp)
    QString compactSignature(const QString& full) const;
    void buildCompactSections();
    void buildCompactPage();
    void buildCompactText();
    void buildCompactShape(bool line, bool rectangle);
    void buildCompactLineEnds(); // Linien: Anfang und Ende einzeln im Menü «Linienenden» (PropertyBarLineEnds.cpp)
    void buildCompactImage();
    // Diagramm (PropertyBarChart.cpp): kurz Typ, Farben, Legende, Werte, Gestapelt, «Daten bearbeiten …»; voll der
    // Knopf «Farben» nach den typeigenen Feldern
    void buildCompactChart();
    void buildChartSection();
    QToolButton* addChartColorsButton(bool simple);
    // Mockup (PropertyBarMockup.cpp): was die Flächen zeigen, Einpassen, Foto wechseln, In Bild umwandeln
    void buildMockupSection(bool compact);
    void fillChartColorMenu(QMenu* menu, QWidget* anchor, bool simple);
    // Tabelle (PropertyBarTable.cpp): kurz Stil, Farbe, Linien; voll der Knopf «Tabellenstil» nach den typeigenen Feldern
    void buildCompactTable();
    void buildTableSection();
    QToolButton* addTableStyleButton(bool simple);
    void fillTableStyleMenu(QMenu* menu, QWidget* anchor, bool simple);
    void buildCompactTransparency();
    void buildCompactCommon(const QString& kind);
    // Gewählter Seitenhintergrund (ROKA 19.12.2026, PropertyBarBackground.cpp): je nach Art Farbe, Verlauf (zwei Farben,
    // Richtung) oder Muster (Farben, Grösse), Transparenz, «Ändern …», «Lösen», «Entfernen»
    void buildCompactBackground();
    QToolButton* addCompactButton(const QString& iconName, const QString& text, const QString& tooltip, std::function<void()> onClick);
    QToolButton* addCompactColorButton(const QString& label, const QString& tooltip, bool stroke, bool forText);
    QToolButton* addCompactSlider(const QString& iconName, const QString& text, const QString& tooltip, int maximum,
                                  const QString& suffix, std::function<double()> get, std::function<void(double)> preview,
                                  std::function<void(double)> commit);
    // Kurze Stufe, weitere Knöpfe (ROKA 15.12.2026, PropertyBarCompactExtras.cpp): Text (Unterstrichen, Durchgestrichen,
    // Gross/Klein, Liste, Abstände), Linien (Strichart, Linienenden), Kontur bzw. Rand, Spiegeln, «Position» (Ebene, An
    // Seite ausrichten) und «Format übertragen». Textformat beim Schreiben für die Markierung, sonst für die gewählten
    // Texte bzw. als Vorgabe für neuen Text
    CharFormat compactTextFormat() const;
    TextParagraph compactParagraph() const;
    void applyCompactText(const std::function<void(CharFormat&)>& fn, const QString& label);
    void applyCompactParagraph(const std::function<void(TextParagraph&)>& fn, const QString& label);
    void buildCompactTextExtras();
    void buildCompactLineStyle();
    QToolButton* addCompactOutline(bool line, bool image);
    void buildCompactFlip();
    void buildCompactPosition();
    void buildCompactFormatPainter();
    void showCompactMessage(const QString& text);
    // Bildabschnitt vor dem Abbau einer aufbewahrten Leiste herauslösen (gehört der Leiste, nicht der Zusammensetzung)
    void releaseImageSection(QWidget* host);
    // Kurze Stufe: passt die Zeile nicht in die Breite, zeigen die Knöpfe mit Symbol nur das Symbol (Name im Tooltip),
    // statt dass die Leiste seitlich rollt
    void fitCompact();
    bool m_fitPending = false;

    void buildPageSection();
    void buildGuideSection();
    void buildFillSection();
    void buildNodeSection();
    void buildCropSection();
    void buildEraserSection();
    void buildMediaSection();
    // Ellipsen- und Polygonwerkzeug ohne Auswahl: Vorgaben für neue Objekte
    void buildShapeDefaultsSection();
    void buildMeshSection();
    void buildShadowSection();
    void buildInteractiveSection();
    void buildGeometrySection();
    void buildTypeSection(const QList<PropertyDescriptor>& descriptors);
    void buildOutlineSection();
    // Schrift, Grösse, Fett/Kursiv/Unterstrichen, Ausrichtung: beim Bearbeiten für die
    // Markierung, sonst für ausgewählten Text als Ganzes bzw. als Vorgabe für neuen Text
    void buildTextSection();
    // Bitmap: Bitmap bearbeiten, vektorisieren, Rahmen zurücksetzen
    void buildImageSection();
    // Platzierte Seite: Quelle (Datei), Seite, Rahmen und Masterseite, Quelle bearbeiten, Aktualisieren, Verknüpfung lösen
    void buildPlacedPageSection();
    // Interaktive Transparenz/Unschärfe: Art und Werte am Anfang und Ende
    void buildEffectSection(Effect effect);
    // Unschärfe-Schieberegler für jede Objektleiste
    void buildBlurSlider();
    // Formen-Knöpfe bei mehreren ausgewählten Objekten
    void buildShapingSection();
    void buildShapingMargin();
    // Schieberegler mit Zahlenfeld für einen Effekt der Auswahl; beim Ziehen nur Vorschau,
    // beim Loslassen ein Undo-Schritt
    std::pair<QSlider*, QDoubleSpinBox*> addEffectSlider(Effect effect, const QString& iconName, const QString& tooltip,
                                                         double maximum, double step, const QString& suffix,
                                                         int decimals, std::function<double(const Ramp&)> get,
                                                         std::function<void(Ramp&, double)> modify, const QString& label);

    // Bausteine
    QDoubleSpinBox* addField(QBoxLayout* into, const QString& iconName, const QString& tooltip, const QString& suffix,
                             int decimals, std::function<double()> get, std::function<void(double)> set);
    // Feld mit Pfeilknöpfen (Seitengrösse, Abstände)
    void addSpinButtons(QDoubleSpinBox* spin, double step);
    QComboBox* addArrowCombo(bool atStart);
    QIcon arrowIcon(int index, bool atStart, const QSize& size) const;
    QIcon dashIcon(int index, const QSize& size) const;
    QBoxLayout* addStack();
    QToolButton* addButton(const QString& iconName, const QString& tooltip, std::function<void()> onClick);
    void addSeparator();

    Editor& m_editor;
    Canvas& m_canvas;
    // Aufbewahrte Zusammensetzungen der Leiste, je Signatur eine
    struct Section {
        QWidget* host = nullptr;
        QBoxLayout* row = nullptr;
        QList<std::function<void()>> refreshers;
    };
    QHash<QString, Section> m_sections;
    QWidget* m_frame = nullptr;
    QWidget* m_scroller = nullptr; // rollt m_frame, wenn die Felder breiter sind als das Fenster
    QWidget* m_host = nullptr; // die gerade sichtbare Leiste
    QBoxLayout* m_row = nullptr;
    QString m_signature;
    QList<std::function<void()>> m_refreshers;
    bool m_lockRatio = true;
    // Kurze Stufe
    bool m_compact = false;
    QPointer<QWidget> m_imageSection;
    std::function<void(QMenu*, const QString&)> m_moreMenu;
};

} // namespace vek
