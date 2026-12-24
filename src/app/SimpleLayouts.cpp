// Register «Layouts» der Perspektive «Einfach» (ROKA 15.12.2026): Grundlayouts mit Fotofeldern, Texten und Farbflächen
// für die aktuelle Seite, Vorschaubilder in den Proportionen der Seite, Suche wie im Register «Elemente»
#include "SimpleLayouts.h"
#include "ElementData.h"

#include "CiCascade.h"
#include "Editor.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "Icons.h"
#include "Options.h"
#include "QrBill.h"
#include "QrBillObject.h"
#include "RectangleObject.h"
#include "SimpleRegisters.h"
#include "SimpleSidebar.h"
#include "SimpleUsage.h"
#include "StyleSheet.h"
#include "SuperClipObject.h"
#include "TemplateSearch.h"
#include "TextObject.h"
#include "Theme.h"

#include <QCoreApplication>
#include <QFontMetricsF>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QStackedWidget>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace vek::simple {

using basiclayout::Field;
using basiclayout::Group;
using basiclayout::Kind;
using basiclayout::Placed;

namespace {

constexpr double kMmPerPt = 25.4 / 72.0;

double lightness(const Color& c)
{
    return c.toQColor().lightnessF();
}

// Grundschrift des Textes in pt nach der Seitengrösse (A4: gut 10 pt), mal dem Faktor des Layouts (Präsentation, Plakat)
double bodyPt(const LayoutPage& page, const basiclayout::Layout& layout)
{
    return std::clamp(std::min(page.size.width(), page.size.height()) * 0.05, 6.0, 40.0) * layout.textScale;
}

// Schriftgrösse (pt) von Titel, Untertitel und Zitat nach dem Feld
double titlePt(Kind kind, const QRectF& r)
{
    switch (kind) {
    case Kind::Title: return std::min(r.height() * 0.6, r.width() * 0.2) / kMmPerPt;
    case Kind::Subtitle: return std::min(r.height() * 0.55, r.width() * 0.1) / kMmPerPt;
    case Kind::Quote: return std::min(r.height() * 0.2, r.width() * 0.07) / kMmPerPt;
    default: return 12.0;
    }
}

QString levelOf(Kind kind)
{
    switch (kind) {
    case Kind::Title: return QStringLiteral("heading");
    case Kind::Subtitle:
    case Kind::Quote: return QStringLiteral("subtitle");
    default: return QStringLiteral("body");
    }
}

TextParagraph::Align alignOf(const Field& f)
{
    return f.align == 1 ? TextParagraph::Align::Center : f.align == 2 ? TextParagraph::Align::Right : TextParagraph::Align::Left;
}

QStringList bodySentences()
{
    return {SimpleSidebar::tr("Hier steht Ihr Text. Ein Doppelklick wählt ihn aus, dann einfach lostippen."),
            SimpleSidebar::tr("Schrift, Grösse und Farbe ändern Sie oben in der Kontextleiste."),
            SimpleSidebar::tr("Fotos ziehen Sie aus den Registern «Fotos» und «Bildersuche» auf die grauen Felder.")};
}

// Absatz n des Mustertexts: die Sätze, jedes Mal mit einem anderen beginnend (wirkt wie fortlaufender Text)
QString bodyParagraph(int n)
{
    const QStringList sentences = bodySentences();
    QStringList out;
    for (int i = 0; i < sentences.size(); ++i)
        out << sentences.at((n + i) % sentences.size());
    return out.join(QLatin1Char(' '));
}

QString titleText(const basiclayout::Layout& layout, const Field& f)
{
    if (f.text)
        return QCoreApplication::translate("vek::SimpleSidebar", f.text);
    if (f.kind == Kind::Subject)
        return SimpleSidebar::tr("Betreff");
    const bool agenda = layout.id == QLatin1String("text-agenda");
    if (f.kind == Kind::Title)
        return agenda ? SimpleSidebar::tr("Programm") : SimpleSidebar::tr("Titel");
    return agenda ? SimpleSidebar::tr("Datum und Ort") : SimpleSidebar::tr("Untertitel");
}

// Zeilen der Mustertexte in Zeilen (Angaben, Adresse, Positionen, Total, Gerichte); Spalten mit Tabulator
QStringList sampleLines(const Field& f)
{
    if (f.text)
        return QCoreApplication::translate("vek::SimpleSidebar", f.text).split(QLatin1Char('\n'));
    switch (f.kind) {
    case Kind::Address:
        return {SimpleSidebar::tr("Vorname Name"), SimpleSidebar::tr("Firma"), SimpleSidebar::tr("Strasse und Nr."), SimpleSidebar::tr("PLZ Ort")};
    case Kind::Table:
        return {SimpleSidebar::tr("Pos.\tBeschreibung\tMenge\tPreis\tBetrag"), SimpleSidebar::tr("1\tBeratung und Konzept\t4 Std.\t150.00\t600.00"),
                SimpleSidebar::tr("2\tGestaltung und Satz\t6 Std.\t120.00\t720.00"), SimpleSidebar::tr("3\tDruckvorbereitung\t1 Pauschale\t180.00\t180.00")};
    case Kind::Totals:
        return {SimpleSidebar::tr("Zwischensumme\t1’500.00"), SimpleSidebar::tr("MWST 8,1 %\t121.50"), SimpleSidebar::tr("Total CHF\t1’621.50")};
    default: return {};
    }
}

// Name des Objekts nach der Art des Felds
QString fieldLabel(const Field& f)
{
    if (f.label)
        return QCoreApplication::translate("vek::SimpleSidebar", f.label);
    switch (f.kind) {
    case Kind::Address: return SimpleSidebar::tr("Empfänger");
    case Kind::Subject: return SimpleSidebar::tr("Betreff");
    case Kind::Letter: return SimpleSidebar::tr("Brieftext");
    case Kind::Table: return SimpleSidebar::tr("Positionen");
    case Kind::Totals: return SimpleSidebar::tr("Total");
    case Kind::Menu: return SimpleSidebar::tr("Gerichte");
    default: return SimpleSidebar::tr("Angaben");
    }
}

// Grösste Schrift (pt), bei der das breiteste Wort in die Breite passt: sonst bräche der Umbruch mitten im Wort
double wordFitPt(const QString& text, const CharFormat& cf, double widthMm)
{
    QFont font(cf.family);
    font.setBold(cf.bold);
    font.setItalic(cf.italic);
    font.setPixelSize(400);
    const QFontMetricsF fm(font);
    double widest = 0.0;
    for (const QString& word : text.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts))
        widest = std::max(widest, fm.horizontalAdvance(word));
    if (widest <= 0.0)
        return cf.sizePt;
    return 0.94 * widthMm * 400.0 / widest / kMmPerPt;
}

// «1 Foto», «3 Fotos»
QString photosText(int n)
{
    return n == 1 ? SimpleSidebar::tr("1 Foto") : SimpleSidebar::tr("%1 Fotos").arg(n);
}

QString colorKey(const Color& c)
{
    return c.toHex();
}

Color toneColor(int tone, const LayoutLook& look)
{
    switch (tone) {
    case 1: return look.colors.second;
    case 2: return look.pale;
    case 3: return look.colors.dark;
    case 4: return look.colors.light;
    default: return look.colors.primary;
    }
}

// --- Objekte ------------------------------------------------------------------------------------------------------------

std::unique_ptr<TextObject> layoutText(const basiclayout::Layout& layout, const Placed& p, const Editor& ed, const LayoutLook& look,
                                       const LayoutPage& page)
{
    const Field& f = p.field;
    const QRectF r = p.rect;
    const double body = bodyPt(page, layout);
    const bool light = f.tone == 1;
    CharFormat cf = ed.textDefaults(TextObject::Kind::Paragraph);
    cf.style.clear();
    cf.colorStyle.clear();
    cf.color.reset();
    cf.family = look.bodyFamily;
    cf.bold = cf.italic = cf.underline = false;
    cf.tracking = 0.0;
    Color color = look.body;
    QString name;
    QList<TextParagraph> paragraphs;
    auto paragraph = [&cf](const QString& text) {
        TextParagraph tp;
        tp.runs << TextRun{text, cf};
        return tp;
    };
    switch (f.kind) {
    case Kind::Title:
    case Kind::Subtitle:
        cf.family = look.titleFamily;
        cf.bold = f.kind == Kind::Title;
        cf.sizePt = titlePt(f.kind, r);
        cf.sizePt = std::min(cf.sizePt, wordFitPt(titleText(layout, f), cf, r.width()));
        color = f.kind == Kind::Title ? look.title : look.subtitle;
        name = f.text ? (f.kind == Kind::Title ? SimpleSidebar::tr("Titel") : SimpleSidebar::tr("Untertitel")) : titleText(layout, f);
        paragraphs << paragraph(titleText(layout, f));
        break;
    case Kind::Subject:
        cf.sizePt = body * 1.1;
        cf.bold = true;
        color = look.title;
        name = fieldLabel(f);
        paragraphs << paragraph(titleText(layout, f));
        break;
    case Kind::Info:
    case Kind::Address:
    case Kind::Totals: {
        cf.sizePt = f.kind == Kind::Info ? body * 0.85 : body;
        name = fieldLabel(f);
        const QStringList lines = sampleLines(f);
        for (int i = 0; i < lines.size(); ++i) {
            CharFormat c = cf;
            c.bold = (f.strong && i == 0) || (f.kind == Kind::Totals && i == lines.size() - 1);
            TextParagraph tp;
            tp.runs << TextRun{lines.at(i), c};
            tp.rightTab = f.kind == Kind::Totals;
            paragraphs << tp;
        }
        break;
    }
    case Kind::Table: {
        // Kopfzeile fett, Spalten mit Tabulatoren, Betrag am rechten Rand
        cf.sizePt = body * 0.95;
        name = fieldLabel(f);
        const QStringList lines = sampleLines(f);
        for (int i = 0; i < lines.size(); ++i) {
            CharFormat c = cf;
            c.bold = i == 0;
            TextParagraph tp;
            tp.runs << TextRun{lines.at(i), c};
            tp.tabs = {r.width() * 0.08, r.width() * 0.58, r.width() * 0.74};
            tp.rightTab = true;
            tp.spaceAfter = cf.sizePt * (i == 0 ? 0.8 : 0.45);
            paragraphs << tp;
        }
        break;
    }
    case Kind::Menu: {
        // Gericht fett, Preis rechts mit Punkten dazwischen, Beschreibung darunter kursiv
        cf.sizePt = body * 1.05;
        name = fieldLabel(f);
        const QStringList lines = sampleLines(f);
        for (int i = 0; i < lines.size(); ++i) {
            const QStringList parts = lines.at(i).split(QLatin1Char('\t'));
            CharFormat dish = cf;
            dish.bold = true;
            TextParagraph tp;
            tp.runs << TextRun{parts.value(0), dish} << TextRun{QLatin1Char('\t') + parts.value(1), cf};
            tp.rightTab = true;
            tp.tabLeader = QStringLiteral(".");
            const bool described = parts.size() > 2 && !parts.at(2).isEmpty();
            tp.spaceAfter = described ? 0.0 : cf.sizePt * 0.55;
            paragraphs << tp;
            if (described) {
                CharFormat d = cf;
                d.italic = true;
                d.sizePt = cf.sizePt * 0.85;
                TextParagraph dp;
                dp.runs << TextRun{parts.at(2), d};
                dp.spaceAfter = cf.sizePt * 0.75;
                paragraphs << dp;
            }
        }
        break;
    }
    case Kind::Letter:
        // Anrede, Mustertext (unten mehr, solange Platz ist), Grussformel und Unterschrift
        cf.sizePt = body;
        name = fieldLabel(f);
        paragraphs << paragraph(SimpleSidebar::tr("Sehr geehrte Damen und Herren")) << paragraph(bodyParagraph(0))
                   << paragraph(SimpleSidebar::tr("Freundliche Grüsse")) << paragraph(QString()) << paragraph(SimpleSidebar::tr("Vorname Name"));
        break;
    case Kind::Quote: {
        cf.family = look.titleFamily;
        cf.italic = true;
        cf.sizePt = titlePt(f.kind, r);
        const QString quote = f.text ? titleText(layout, f) : SimpleSidebar::tr("„Ein guter Satz bleibt im Kopf. Hier steht Ihr Zitat.“");
        cf.sizePt = std::min(cf.sizePt, wordFitPt(quote, cf, r.width()));
        color = look.title;
        name = SimpleSidebar::tr("Zitat");
        paragraphs << paragraph(quote);
        break;
    }
    case Kind::Caption:
        cf.sizePt = body * 0.9;
        cf.italic = true;
        color = look.caption;
        if (layout.id.contains(QLatin1String("quote"))) {
            name = SimpleSidebar::tr("Quelle");
            paragraphs << paragraph(SimpleSidebar::tr("– Vorname Name"));
        } else {
            name = SimpleSidebar::tr("Bildunterschrift");
            paragraphs << paragraph(SimpleSidebar::tr("Bildunterschrift: was, wo und wann"));
        }
        break;
    case Kind::List:
        cf.sizePt = body * 1.15;
        name = SimpleSidebar::tr("Liste");
        // Eigene Punkte des Layouts (eine Zeile je Punkt), sonst die üblichen
        for (const QString& item : f.text ? sampleLines(f)
                                          : QStringList{SimpleSidebar::tr("Erster Punkt"), SimpleSidebar::tr("Zweiter Punkt"),
                                                        SimpleSidebar::tr("Dritter Punkt"), SimpleSidebar::tr("Vierter Punkt")}) {
            TextParagraph tp = paragraph(item);
            tp.bullet = true;
            tp.spaceAfter = cf.sizePt * 0.6;
            paragraphs << tp;
        }
        break;
    case Kind::Agenda: {
        cf.sizePt = body * 1.15;
        name = SimpleSidebar::tr("Programm");
        // Eigenes Programm des Layouts (Zeit, Tabulator, Programmpunkt je Zeile), sonst das übliche
        const QStringList lines = f.text ? sampleLines(f)
                                         : QStringList{SimpleSidebar::tr("09.00\tBegrüssung"), SimpleSidebar::tr("10.30\tVortrag"),
                                                       SimpleSidebar::tr("12.00\tMittagessen"), SimpleSidebar::tr("14.00\tWorkshop"),
                                                       SimpleSidebar::tr("17.00\tApéro")};
        for (const QString& line : lines) {
            TextParagraph tp;
            CharFormat time = cf;
            time.bold = true;
            tp.runs << TextRun{line.section(QLatin1Char('\t'), 0, 0), time} << TextRun{QLatin1Char('\t') + line.section(QLatin1Char('\t'), 1), cf};
            tp.tabs = {std::max(12.0, r.width() * 0.2)};
            tp.spaceAfter = cf.sizePt * 0.7;
            paragraphs << tp;
        }
        break;
    }
    default: // Mengentext: Sätze, bis der Rahmen voll ist
        cf.sizePt = body;
        name = SimpleSidebar::tr("Text");
        // eigener Mustertext des Felds (eine Zeile je Absatz), sonst Sätze bis der Rahmen voll ist
        if (f.text) {
            for (const QString& line : sampleLines(f))
                paragraphs << paragraph(line);
        } else {
            paragraphs << paragraph(bodyParagraph(0));
        }
        break;
    }
    auto text = std::make_unique<TextObject>(TextObject::Kind::Paragraph, r.size());
    for (TextParagraph& tp : paragraphs) {
        tp.align = alignOf(f);
        if (tp.spaceAfter == 0 && (f.kind == Kind::Body || f.kind == Kind::Letter))
            tp.spaceAfter = cf.sizePt * 0.5;
    }
    text->setParagraphs(paragraphs);
    if (f.columns > 1)
        text->setColumns(f.columns, page.gap);
    // Absatzstil des CI bzw. Dokuments: Schrift und Farbe von dort, Ausrichtung, Aufzählung und Tabulatoren vom Feld
    const StyleSheet sheet = ed.styles();
    const QString style = documentStyleFor(levelOf(f.kind), ed);
    if (!style.isEmpty() && sheet.paragraph(style)) {
        const QList<TextParagraph> before = text->paragraphs();
        text->applyToParagraphs([&sheet, &style](TextParagraph& tp) { sheet.applyParagraph(tp, style); });
        QList<TextParagraph> styled = text->paragraphs();
        for (int i = 0; i < styled.size() && i < before.size(); ++i) {
            styled[i].align = before[i].align;
            styled[i].bullet = before[i].bullet;
            styled[i].tabs = before[i].tabs;
            styled[i].rightTab = before[i].rightTab;
            styled[i].tabLeader = before[i].tabLeader;
            if (before[i].spaceAfter > 0)
                styled[i].spaceAfter = before[i].spaceAfter;
            for (int k = 0; k < styled[i].runs.size() && k < before[i].runs.size(); ++k) {
                styled[i].runs[k].format.italic = styled[i].runs[k].format.italic || before[i].runs[k].format.italic;
                styled[i].runs[k].format.bold = styled[i].runs[k].format.bold || before[i].runs[k].format.bold;
            }
        }
        text->setParagraphs(styled);
    } else {
        ed.prepareNewText(*text);
    }
    if (light) {
        color = look.colors.light;
        text->applyToAll([&color](CharFormat& c) {
            c.color = color;
            c.colorStyle.clear();
        });
    }
    Style s = ed.newTextStyle();
    s.fill = Fill::solid(color);
    s.stroke.reset();
    text->setStyle(s);
    text->setTransform(QTransform::fromTranslate(r.left(), r.top()));
    text->setName(name);
    // Passt es nicht, kleiner (Titel in schmalen Feldern, Stile mit grosser Schrift)
    auto shrink = [&text](double minPt) {
        for (int i = 0; i < 30 && text->overflows(); ++i) {
            bool smaller = false;
            text->applyToAll([&smaller, minPt](CharFormat& c) {
                if (c.sizePt * 0.9 >= minPt) {
                    c.sizePt *= 0.9;
                    smaller = true;
                }
            });
            if (!smaller)
                break;
        }
    };
    if (f.kind == Kind::Body) {
        // Weitere Absätze, solange sie Platz haben (Spalten füllen sich)
        shrink(5.0);
        TextParagraph pattern = text->paragraphs().first();
        const int most = f.columns > 1 ? 8 * f.columns : 8;
        for (int i = 1; i < most && !text->overflows(); ++i) {
            QList<TextParagraph> more = text->paragraphs();
            TextParagraph next = pattern;
            for (TextRun& run : next.runs)
                run.text.clear();
            next.runs.first().text = bodyParagraph(i);
            next.runs = next.runs.mid(0, 1);
            more << next;
            text->setParagraphs(more);
            if (text->overflows()) {
                more.removeLast();
                text->setParagraphs(more);
                break;
            }
        }
    } else if (f.kind == Kind::Letter) {
        // Mustertext vor der Grussformel ergänzen, solange er Platz hat
        shrink(5.0);
        for (int i = 1; i < 8 && !text->overflows(); ++i) {
            QList<TextParagraph> more = text->paragraphs();
            TextParagraph next = more.at(1);
            next.runs = next.runs.mid(0, 1);
            next.runs.first().text = bodyParagraph(i);
            more.insert(more.size() - 3, next);
            text->setParagraphs(more);
            if (text->overflows()) {
                more.removeAt(more.size() - 4);
                text->setParagraphs(more);
                break;
            }
        }
    } else {
        shrink(4.0);
    }
    // Mustertext, bis er geändert wird («Vor dem Druck prüfen» meldet ihn)
    text->setSampleText(text->plainText());
    return text;
}

std::unique_ptr<DrawObject> layoutBlock(const Placed& p, const LayoutLook& look)
{
    auto r = std::make_unique<RectangleObject>(p.rect.size());
    r->setTransform(QTransform::fromTranslate(p.rect.left(), p.rect.top()));
    Style s;
    s.fill = Fill::solid(toneColor(p.field.tone, look));
    s.stroke.reset();
    r->setStyle(s);
    r->setName(p.field.kind == Kind::Rule ? SimpleSidebar::tr("Linie") : SimpleSidebar::tr("Farbfläche"));
    return r;
}

// Zahlteil der QR-Rechnung wie «Einfügen › QR-Rechnung»: Zahlungsempfänger, Währung und Sprache aus den Optionen
std::unique_ptr<DrawObject> layoutBill(const Placed& p)
{
    auto bill = std::make_unique<QrBillObject>();
    const Options& o = Options::instance();
    const qrbill::Creditor creditor = qrbill::optionsCreditor();
    bill->setCreditorFromOptions(!creditor.isEmpty());
    bill->setCurrency(o.integer(QStringLiteral("global/qrbill/currency")) == 1 ? QStringLiteral("EUR") : QStringLiteral("CHF"));
    bill->setLanguage(qrbill::languages().value(o.integer(QStringLiteral("global/qrbill/language")) - 1));
    if (const QString iban = qrbill::compact(creditor.account); qrbill::isValidIban(iban) && qrbill::isQrIban(iban))
        bill->setReferenceType(qrbill::Reference::Qr);
    bill->setTransform(QTransform::fromTranslate(p.rect.left(), p.rect.top()));
    return bill;
}

std::unique_ptr<DrawObject> layoutPhoto(const Placed& p, int number, const Editor& ed, const LayoutLook& look)
{
    const QString name = SimpleSidebar::tr("Foto %1").arg(number);
    const QRectF r = p.rect;
    if (p.field.kind == Kind::Polaroid) {
        // Polaroid wie im Register «Elemente»: Karte mit Fotorahmen, gedreht um die Mitte
        std::unique_ptr<DrawObject> card = makeElement(QStringLiteral("frame-polaroid"), ed, r.width(), look.colors);
        if (!card)
            return {};
        for (int i = 0; i < card->childCount(); ++i)
            if (auto* clip = dynamic_cast<SuperClipObject*>(card->child(i)))
                clip->setName(name);
        const QPointF c = r.center();
        card->applyTransform(QTransform::fromTranslate(r.left(), r.top()) * QTransform::fromTranslate(-c.x(), -c.y())
                             * QTransform().rotate(-p.field.angle) * QTransform::fromTranslate(c.x(), c.y()));
        return card;
    }
    std::unique_ptr<DrawObject> shape;
    if (p.field.kind == Kind::PhotoCircle)
        shape = std::make_unique<EllipseObject>(r.size());
    else
        shape = std::make_unique<RectangleObject>(r.size());
    shape->setTransform(QTransform::fromTranslate(r.left(), r.top()));
    return makePhotoFrame(std::move(shape), name);
}

// --- Vorschaubilder ----------------------------------------------------------------------------------------------------

// Verläufe der Fotofelder (wie Fotos von Himmel, Wiese, Abendlicht)
void paintPhotoField(QPainter& p, const QPainterPath& area, int index)
{
    static const std::pair<QRgb, QRgb> palettes[] = {
        {0x6a9bb5, 0xd2b862}, {0x4f8a55, 0xd98a5f}, {0x5b8fc4, 0xe2c46e}, {0x7b6fb0, 0xeaa27c}, {0x3b8c86, 0xe9c86a}, {0xb0607a, 0xf0c27a},
    };
    const auto& [from, to] = palettes[index % int(std::size(palettes))];
    const QRectF r = area.boundingRect();
    QLinearGradient g(r.topLeft(), r.bottomRight());
    g.setColorAt(0, QColor::fromRgb(from));
    g.setColorAt(1, QColor::fromRgb(to));
    p.save();
    p.setClipPath(area, Qt::IntersectClip);
    p.fillPath(area, g);
    // Sonne am rechten Rand
    const double radius = std::min(r.width(), r.height()) * 0.17;
    if (radius >= 2.0) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 120));
        p.drawEllipse(QPointF(r.right() - radius * 0.3, r.top() + r.height() * 0.3), radius, radius);
    }
    p.restore();
}

// Text als Zeilen (Balken): lines Zeilen der Höhe pitch, die letzte jedes Absatzes kürzer
void paintTextLines(QPainter& p, const QRectF& r, double pitch, const QColor& ink, int align, int columns, double gutter, int perParagraph,
                    double firstIndent = 0.0)
{
    if (r.width() < 3 || r.height() < pitch)
        return;
    const double thick = std::max(1.0, pitch * 0.42);
    const double colWidth = (r.width() - (columns - 1) * gutter) / columns;
    p.setPen(Qt::NoPen);
    p.setBrush(ink);
    for (int c = 0; c < columns; ++c) {
        const double left = r.left() + c * (colWidth + gutter);
        int line = 0;
        for (double y = r.top() + (pitch - thick) / 2.0; y + thick <= r.bottom(); y += pitch, ++line) {
            const int inPara = line % (perParagraph + 1);
            if (inPara == perParagraph)
                continue; // Abstand zwischen Absätzen
            double w = colWidth * (inPara == perParagraph - 1 ? 0.58 : (line % 3 == 1 ? 0.92 : 1.0));
            double x = left + (inPara == 0 ? firstIndent : 0.0);
            w -= inPara == 0 ? firstIndent : 0.0;
            if (align == 1)
                x = left + (colWidth - w) / 2.0;
            p.drawRoundedRect(QRectF(x, y, w, thick), thick / 2.0, thick / 2.0);
        }
    }
}

void paintTitle(QPainter& p, const QRectF& r, const QString& text, const QString& family, bool bold, bool italic, double pixel,
                const QColor& ink, int align)
{
    if (pixel < 3.0) {
        // zu klein für Schrift: ein kräftiger Balken
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        const double h = std::max(1.5, pixel * 0.7), w = std::min(r.width(), pixel * text.size() * 0.55);
        const double x = align == 1 ? r.center().x() - w / 2.0 : r.left();
        p.drawRoundedRect(QRectF(x, r.top() + pixel * 0.2, w, h), h / 3.0, h / 3.0);
        return;
    }
    QFont font(family);
    font.setBold(bold);
    font.setItalic(italic);
    font.setPixelSize(std::max(1, int(std::lround(pixel))));
    QFontMetricsF fm(font);
    for (int i = 0; i < 12 && fm.horizontalAdvance(text) > r.width() && font.pixelSize() > 3; ++i) {
        font.setPixelSize(std::max(3, int(font.pixelSize() * 0.88)));
        fm = QFontMetricsF(font);
    }
    p.setFont(font);
    p.setPen(ink);
    p.drawText(r, (align == 1 ? Qt::AlignHCenter : align == 2 ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignTop | Qt::TextSingleLine, text);
}

// Zahlteil der QR-Rechnung im Vorschaubild: weiss, gestrichelte Trennlinien, Empfangsschein links, QR-Code-Feld
void paintBill(QPainter& p, const QRectF& r, double scale)
{
    p.fillRect(r, Qt::white);
    QPen dash(QColor(0, 0, 0, 120), 1.0, Qt::DashLine);
    p.setPen(dash);
    p.drawLine(r.topLeft(), r.topRight());
    const double receipt = r.left() + 62.0 * scale;
    p.drawLine(QPointF(receipt, r.top()), QPointF(receipt, r.bottom()));
    const double qr = 46.0 * scale;
    const QRectF code(receipt + 5.0 * scale, r.top() + 17.0 * scale, qr, qr);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 150));
    // Muster statt echter Module
    const int n = 9;
    for (int y = 0; y < n; ++y)
        for (int x = 0; x < n; ++x)
            if ((x * 7 + y * 3 + x * y) % 3 != 0 || ((x < 3 || x > 5) && (y < 3 || y > 5) && (x % 6 == 0 || y % 6 == 0)))
                p.drawRect(QRectF(code.left() + x * qr / n, code.top() + y * qr / n, qr / n * 0.9, qr / n * 0.9));
    const double bar = std::max(1.0, 1.6 * scale);
    auto bars = [&p, bar](double x, double y, double w, int count) {
        for (int i = 0; i < count; ++i)
            p.drawRect(QRectF(x, y + i * bar * 2.4, w * (i % 2 ? 0.7 : 1.0), bar));
    };
    p.setBrush(QColor(0, 0, 0, 90));
    bars(r.left() + 5.0 * scale, r.top() + 8.0 * scale, 45.0 * scale, 6);
    bars(code.right() + 6.0 * scale, r.top() + 8.0 * scale, 70.0 * scale, 8);
}

// Kleine Texte in Zeilen als Balken: je Zeile des Mustertexts ein Balken (fett = kräftiger), Spalten nach Tabulatoren,
// Preise und Beträge am rechten Rand
void paintLines(QPainter& p, const QRectF& r, const basiclayout::Layout& layout, const Field& f, double pitch, const QColor& ink, const QColor& soft)
{
    if (f.kind == Kind::Letter) {
        // Anrede, Absätze, Grussformel
        const double step = pitch * 0.95;
        paintTextLines(p, QRectF(r.left(), r.top(), r.width() * 0.4, step), step, ink, 0, 1, 0, 1);
        const double end = r.bottom() - step * 3.2;
        paintTextLines(p, QRectF(r.left(), r.top() + step * 1.6, r.width(), std::max(0.0, end - r.top() - step * 2.0)), step, soft, 0, 1, 0, 3);
        paintTextLines(p, QRectF(r.left(), end, r.width() * 0.3, step), step, soft, 0, 1, 0, 1);
        paintTextLines(p, QRectF(r.left(), end + step * 2.0, r.width() * 0.25, step), step, ink, 0, 1, 0, 1);
        return;
    }
    Q_UNUSED(layout);
    const QStringList lines = sampleLines(f);
    const double step = f.kind == Kind::Info ? pitch * 0.85 : f.kind == Kind::Table ? pitch * 1.25 : pitch;
    const double thick = std::max(1.0, step * 0.42);
    QFont font;
    font.setPixelSize(100);
    const QFontMetricsF fm(font);
    p.setPen(Qt::NoPen);
    double y = r.top();
    for (int i = 0; i < lines.size() && y + thick <= r.bottom() + 0.5; ++i) {
        const QStringList cells = lines.at(i).split(QLatin1Char('\t'));
        const bool strong = (f.strong && i == 0) || (f.kind == Kind::Table && i == 0) || (f.kind == Kind::Totals && i == lines.size() - 1)
                            || f.kind == Kind::Menu;
        p.setBrush(strong ? ink : soft);
        // Breite eines Balkens nach der Länge des Worts (Durchschnittszeichen gut eine halbe Zeilenhöhe)
        auto width = [&fm, step](const QString& t) { return std::max(step, fm.horizontalAdvance(t) / 100.0 * step * 0.62); };
        auto drawBar = [&p, &y, thick, step](double x, double w) { p.drawRoundedRect(QRectF(x, y + (step - thick) / 2.0, w, thick), thick / 2.0, thick / 2.0); };
        if (cells.size() == 1) {
            const double w = std::min(r.width(), width(cells.first()));
            const double x = f.align == 1 ? r.center().x() - w / 2.0 : f.align == 2 ? r.right() - w : r.left();
            drawBar(x, w);
        } else {
            QList<double> stops{0.0};
            if (f.kind == Kind::Table)
                stops << 0.08 << 0.58 << 0.74;
            for (int c = 0; c + 1 < cells.size() && c < stops.size(); ++c) {
                const double x = r.left() + stops.at(c) * r.width();
                const double room = (c + 1 < stops.size() ? stops.at(c + 1) * r.width() : r.width() * 0.7) - stops.at(c) * r.width() - step * 0.6;
                drawBar(x, std::min(room, width(cells.at(c))));
            }
            const double w = std::min(r.width() * 0.25, width(cells.last()));
            drawBar(r.right() - w, w);
            if (f.kind == Kind::Menu) {
                // Punkte zwischen Gericht und Preis
                QColor dots = soft;
                p.setBrush(dots);
                const double from = r.left() + std::min(r.width() * 0.7, width(cells.first())) + step * 0.5, to = r.right() - w - step * 0.5;
                for (double x = from; x < to; x += thick * 2.2)
                    p.drawEllipse(QPointF(x, y + step * 0.62), thick * 0.3, thick * 0.3);
            }
        }
        y += step;
        if (f.kind == Kind::Menu && cells.size() > 2) {
            p.setBrush(soft);
            drawBar(r.left(), std::min(r.width() * 0.8, width(cells.at(2)) * 0.85));
            y += step * 1.4;
        } else if (f.kind == Kind::Menu) {
            y += step * 0.4;
        }
    }
}

} // namespace

// --- Aussehen und Seite ---------------------------------------------------------------------------------------------------

LayoutLook layoutLook(const Editor& editor)
{
    LayoutLook look;
    look.colors = elementColors(editor);
    const ci::Link link = editor.ciLink();
    const StyleSheet sheet = editor.styles();
    look.titleStyle = documentStyleFor(QStringLiteral("heading"), editor);
    look.subtitleStyle = documentStyleFor(QStringLiteral("subtitle"), editor);
    look.bodyStyle = documentStyleFor(QStringLiteral("body"), editor);
    // Schriften: aus den Absatzstilen, sonst Titel in einer kräftigen Schrift und Text in der Vorgabe für Mengentext
    look.titleFamily = look.colors.ci ? look.colors.font : displayFontFamily();
    look.bodyFamily = editor.textDefaults(TextObject::Kind::Paragraph).family;
    if (const ParagraphStyle* s = sheet.paragraph(look.titleStyle))
        look.titleFamily = s->chars.family;
    if (const ParagraphStyle* s = sheet.paragraph(look.bodyStyle))
        look.bodyFamily = s->chars.family;
    // Farben: dunkle Schrift, Untertitel in der Hauptfarbe; zart = aufgehellte Hauptfarbe (im CI ohne fremde Farben die
    // hellste CI-Farbe)
    const ElementColors& c = look.colors;
    look.title = c.dark;
    look.subtitle = c.primary;
    if (c.ci) {
        look.body = look.caption = c.dark;
        look.pale = c.light;
        double best = 2.0;
        if (link.foreignColors) {
            look.pale = mixColor(c.primary, Color(255, 255, 255), 0.88);
        } else {
            for (const Color& col : link.colors())
                if (lightness(col) > 0.8 && lightness(col) < 0.985 && 1.0 - lightness(col) < best) {
                    best = 1.0 - lightness(col);
                    look.pale = col;
                }
        }
    } else {
        look.body = mixColor(c.dark, Color(255, 255, 255), 0.12);
        look.caption = mixColor(c.dark, Color(255, 255, 255), 0.35);
        look.pale = mixColor(c.primary, Color(255, 255, 255), 0.88);
    }
    return look;
}

LayoutPage layoutPage(const Editor& editor)
{
    LayoutPage page;
    page.size = editor.currentPage().size();
    page.margins = marginArea(editor);
    page.bleed = -backgroundArea(editor).left();
    page.gap = gridGap(page.margins);
    return page;
}

QList<Guide> layoutGuides(const std::vector<std::unique_ptr<DrawObject>>& objects, const QSizeF& page)
{
    constexpr double kEdge = 0.5;   // so nah am Seitenrand: keine eigene Linie
    constexpr double kSame = 0.3;   // gleiche Kante
    constexpr double kThin = 3.0;   // dünner: nur die Querkanten
    QList<double> xs, ys;
    auto add = [](QList<double>& list, double v, double limit) {
        if (v < kEdge || v > limit - kEdge)
            return;
        for (double o : std::as_const(list))
            if (std::abs(o - v) < kSame)
                return;
        list << v;
    };
    for (const std::unique_ptr<DrawObject>& o : objects) {
        if (!o)
            continue;
        const QRectF r = o->boundingRect();
        if (r.isEmpty() && r.width() <= 0 && r.height() <= 0)
            continue;
        if (r.height() >= kThin) {
            add(xs, r.left(), page.width());
            add(xs, r.right(), page.width());
        }
        if (r.width() >= kThin) {
            add(ys, r.top(), page.height());
            add(ys, r.bottom(), page.height());
        }
    }
    std::sort(xs.begin(), xs.end());
    std::sort(ys.begin(), ys.end());
    QList<Guide> guides;
    for (double x : std::as_const(xs))
        guides << Guide::vertical(x, 0.0);
    for (double y : std::as_const(ys))
        guides << Guide::horizontal(y, 0.0);
    for (Guide& g : guides)
        g.layout = true;
    return guides;
}

std::vector<std::unique_ptr<DrawObject>> makeLayout(const QString& id, const Editor& editor)
{
    std::vector<std::unique_ptr<DrawObject>> out;
    const basiclayout::Layout* layout = basiclayout::find(id);
    if (!layout)
        return out;
    const LayoutLook look = layoutLook(editor);
    const LayoutPage page = layoutPage(editor);
    int photo = 0;
    for (const Placed& p : basiclayout::place(*layout, page.size, page.margins, page.bleed, page.gap)) {
        std::unique_ptr<DrawObject> o;
        if (p.field.kind == Kind::Block || p.field.kind == Kind::Rule)
            o = layoutBlock(p, look);
        else if (p.field.kind == Kind::QrBill)
            o = layoutBill(p);
        else if (p.field.isPhoto())
            o = layoutPhoto(p, ++photo, editor, look);
        else
            o = layoutText(*layout, p, editor, look, page);
        if (o)
            out.push_back(std::move(o));
    }
    return out;
}

QImage layoutThumbnail(const basiclayout::Layout& layout, const LayoutPage& page, const LayoutLook& look, const QSize& px)
{
    QImage img(px, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    if (page.size.isEmpty() || px.isEmpty())
        return img;
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    const double s = std::min((px.width() - 2.0) / page.size.width(), (px.height() - 2.0) / page.size.height());
    const QRectF sheet((px.width() - page.size.width() * s) / 2.0, (px.height() - page.size.height() * s) / 2.0, page.size.width() * s,
                       page.size.height() * s);
    const QTransform map = QTransform::fromScale(s, s) * QTransform::fromTranslate(sheet.left(), sheet.top());
    p.fillRect(sheet, Qt::white);
    p.save();
    p.setClipRect(sheet);
    const double bodyPixel = bodyPt(page, layout) * kMmPerPt * s;
    const double pitch = std::max(2.4, bodyPixel * 1.45);
    int photo = 0;
    for (const Placed& pl : basiclayout::place(layout, page.size, page.margins, page.bleed, page.gap)) {
        const Field& f = pl.field;
        const QRectF r = map.mapRect(pl.rect);
        const QColor ink = (f.tone == 1 && f.isText() ? look.colors.light : f.kind == Kind::Title || f.kind == Kind::Quote ? look.title
                                                                            : f.kind == Kind::Subtitle                       ? look.subtitle
                                                                            : f.kind == Kind::Caption                        ? look.caption
                                                                                                                             : look.body)
                              .toQColor();
        QColor lines = ink;
        lines.setAlphaF(f.tone == 1 ? 0.75 : 0.42);
        switch (f.kind) {
        case Kind::Block:
            p.fillRect(r, toneColor(f.tone, look).toQColor());
            break;
        case Kind::Rule:
            p.fillRect(QRectF(r.left(), r.top(), r.width(), std::max(1.0, r.height())), toneColor(f.tone, look).toQColor());
            break;
        case Kind::QrBill:
            paintBill(p, r, s);
            break;
        case Kind::Subject:
            paintTitle(p, r, titleText(layout, f), look.bodyFamily, true, false, bodyPixel * 1.1, look.title.toQColor(), f.align);
            break;
        case Kind::Info:
        case Kind::Address:
        case Kind::Totals:
        case Kind::Table:
        case Kind::Menu:
        case Kind::Letter:
            paintLines(p, r, layout, f, pitch, ink, lines);
            break;
        case Kind::Photo: {
            QPainterPath path;
            path.addRect(r);
            paintPhotoField(p, path, photo++);
            break;
        }
        case Kind::PhotoCircle: {
            QPainterPath path;
            path.addEllipse(r);
            paintPhotoField(p, path, photo++);
            break;
        }
        case Kind::Polaroid: {
            p.save();
            p.translate(r.center());
            p.rotate(-f.angle);
            const QRectF card(-r.width() / 2.0, -r.height() / 2.0, r.width(), r.height());
            p.setPen(QPen(QColor(0, 0, 0, 40), 1.0));
            p.setBrush(Qt::white);
            p.drawRect(card);
            QPainterPath inner;
            inner.addRect(QRectF(card.left() + card.width() * 0.07, card.top() + card.width() * 0.07, card.width() * 0.86, card.width() * 0.86));
            paintPhotoField(p, inner, photo++);
            p.restore();
            break;
        }
        case Kind::Title:
        case Kind::Subtitle:
            paintTitle(p, r, titleText(layout, f), look.titleFamily, f.kind == Kind::Title, false, titlePt(f.kind, pl.rect) * kMmPerPt * s, ink,
                       f.align);
            break;
        case Kind::Quote: {
            // Grosses Anführungszeichen, darunter zwei Zeilen in der Zitatgrösse
            const double size = titlePt(f.kind, pl.rect) * kMmPerPt * s;
            QFont font(look.titleFamily);
            font.setPixelSize(std::max(4, int(std::lround(size * 2.4))));
            font.setBold(true);
            p.setFont(font);
            p.setPen(f.tone == 1 ? ink : look.colors.primary.toQColor());
            const QFontMetricsF fm(font);
            p.drawText(QRectF(r.left(), r.top() - fm.ascent() * 0.25, r.width(), fm.height()), (f.align == 1 ? Qt::AlignHCenter : Qt::AlignLeft) | Qt::AlignTop,
                       QStringLiteral("“"));
            const double quotePitch = std::max(3.0, size * 1.5);
            QColor bars = ink;
            bars.setAlphaF(f.tone == 1 ? 0.85 : 0.6);
            paintTextLines(p, QRectF(r.left() + r.width() * 0.08, r.top() + fm.height() * 0.55, r.width() * 0.84, quotePitch * 2.2), quotePitch, bars,
                           f.align, 1, 0, 2);
            break;
        }
        case Kind::Caption:
            paintTextLines(p, QRectF(r.left(), r.top(), r.width(), std::min(r.height(), pitch * 1.05)), pitch, lines, f.align, 1, 0, 1);
            break;
        case Kind::List:
        case Kind::Agenda: {
            const double step = pitch * 1.7;
            p.setPen(Qt::NoPen);
            int i = 0;
            for (double y = r.top(); y + pitch <= r.bottom() && i < 5; y += step, ++i) {
                const double thick = std::max(1.0, pitch * 0.42);
                const double mid = y + pitch / 2.0;
                if (f.kind == Kind::List) {
                    p.setBrush(ink);
                    p.drawEllipse(QPointF(r.left() + thick, mid), thick * 0.9, thick * 0.9);
                    p.setBrush(lines);
                    const double w = r.width() * (i % 2 ? 0.45 : 0.62);
                    p.drawRoundedRect(QRectF(r.left() + thick * 4, mid - thick / 2, w, thick), thick / 2, thick / 2);
                } else {
                    p.setBrush(ink);
                    p.drawRoundedRect(QRectF(r.left(), mid - thick / 2, r.width() * 0.12, thick), thick / 2, thick / 2);
                    p.setBrush(lines);
                    p.drawRoundedRect(QRectF(r.left() + r.width() * 0.2, mid - thick / 2, r.width() * (i % 2 ? 0.36 : 0.5), thick), thick / 2,
                                      thick / 2);
                }
            }
            break;
        }
        default:
            paintTextLines(p, r, pitch, lines, f.align, f.columns, page.gap * s, f.columns > 1 ? 4 : 3);
            break;
        }
    }
    p.restore();
    // Seitenrand
    p.setPen(QPen(QColor(0, 0, 0, 55), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRect(sheet.adjusted(0.5, 0.5, -0.5, -0.5));
    p.end();
    return img;
}

// --- Frage beim Anwenden ------------------------------------------------------------------------------------------------

LayoutMode layoutMode()
{
    const QString v = QSettings().value(QStringLiteral("simple/layoutMode")).toString();
    return v == QLatin1String("add") ? LayoutMode::Add : v == QLatin1String("replace") ? LayoutMode::Replace : LayoutMode::Ask;
}

void setLayoutMode(LayoutMode mode)
{
    if (mode == LayoutMode::Ask)
        QSettings().remove(QStringLiteral("simple/layoutMode"));
    else
        QSettings().setValue(QStringLiteral("simple/layoutMode"), mode == LayoutMode::Add ? QStringLiteral("add") : QStringLiteral("replace"));
}

// --- Register -----------------------------------------------------------------------------------------------------------

LayoutsRegister::LayoutsRegister(SimpleSidebar& bar, QWidget* parent)
    : QWidget(parent)
    , m_bar(bar)
{
    setObjectName(QStringLiteral("simpleLayouts"));
    // Suchfelder je Layout: Name, Gruppe mit ihren Stichwörtern, englische Wörter, Zahl der Fotos, «randlos»
    for (const basiclayout::Layout& l : basiclayout::all()) {
        QString category = basiclayout::groupName(l.group) + QLatin1Char(' ');
        switch (l.group) {
        case Group::Photos: category += SimpleSidebar::tr("Fotos Bilder Collage Raster"); break;
        case Group::PhotoText: category += SimpleSidebar::tr("Foto Bild Text Titel Artikel"); break;
        case Group::Text: category += SimpleSidebar::tr("Titel Schrift Spalten"); break;
        case Group::ColorBlock: category += SimpleSidebar::tr("Farbe Fläche Band Hintergrund"); break;
        case Group::Flyer: category += SimpleSidebar::tr("Handzettel Prospekt Werbung Angebot"); break;
        case Group::Poster: category += SimpleSidebar::tr("Poster Aushang Anschlag Veranstaltung"); break;
        case Group::Invitation: category += SimpleSidebar::tr("Fest Feier Anlass Party Hochzeit"); break;
        case Group::Greeting: category += SimpleSidebar::tr("Karte Geburtstag Gratulation Dank Weihnachten"); break;
        case Group::BusinessCard: category += SimpleSidebar::tr("Karte Kontakt Adresse Geschäftskarte"); break;
        case Group::Letter: category += SimpleSidebar::tr("Geschäftsbrief Briefpapier Fenstercouvert Adresse"); break;
        case Group::Invoice: category += SimpleSidebar::tr("Rechnung Offerte Angebot QR-Rechnung Einzahlungsschein Zahlteil"); break;
        case Group::Menu: category += SimpleSidebar::tr("Speisekarte Getränkekarte Restaurant Menü"); break;
        case Group::Social: category += SimpleSidebar::tr("Beitrag Post Instagram Story quadratisch"); break;
        case Group::Presentation: category += SimpleSidebar::tr("Folie Vortrag Titelfolie Bildschirm"); break;
        }
        // Zahl der Fotos wie ein Teil des Namens: «2 Fotos» findet alle Layouts mit zwei Fotos gleich gut
        QString title = basiclayout::name(l);
        if (const int n = basiclayout::photoCount(l); n > 0)
            title += QLatin1Char(' ') + photosText(n);
        QString keywords = QString::fromLatin1(l.keywords);
        if (basiclayout::isBorderless(l))
            keywords += QLatin1Char(' ') + SimpleSidebar::tr("randlos Anschnitt");
        if (l.format)
            keywords += QLatin1Char(' ') + basiclayout::formatHint(l);
        m_fields << templates::searchFields(title, category, keywords);
    }

    auto* box = new QVBoxLayout(this);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(0);
    auto* searchRow = new QWidget(this);
    auto* searchBox = new QVBoxLayout(searchRow);
    searchBox->setContentsMargins(12, 4, 12, 6);
    m_search = new QLineEdit(searchRow);
    m_search->setObjectName(QStringLiteral("simpleLayoutSearch"));
    m_search->setPlaceholderText(SimpleSidebar::tr("Layouts durchsuchen, z.B. «3 Fotos»"));
    m_search->setClearButtonEnabled(true);
    m_search->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_search->setMinimumHeight(30);
    searchBox->addWidget(m_search);
    box->addWidget(searchRow);
    m_pages = new QStackedWidget(this);
    box->addWidget(m_pages, 1);
    m_searchTimer = new QTimer(this);
    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(160);
    connect(m_searchTimer, &QTimer::timeout, this, &LayoutsRegister::runSearch);
    connect(m_search, &QLineEdit::textChanged, this, [this] { m_searchTimer->start(); });
    connect(m_search, &QLineEdit::returnPressed, this, [this] {
        runSearch();
        if (!m_resultViews.isEmpty() && !m_resultViews.first()->items().isEmpty())
            m_bar.applyLayout(m_resultViews.first()->idAt(0));
    });

    auto scrollPage = [this](const QString& name) {
        auto* area = new QScrollArea(m_pages);
        area->setObjectName(name);
        area->setWidgetResizable(true);
        area->setFrameShape(QFrame::NoFrame);
        area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        area->viewport()->setAutoFillBackground(false);
        m_pages->addWidget(area);
        return area;
    };
    m_context = QStringLiteral("-");
    m_look = layoutLook(m_bar.editor());
    m_page = layoutPage(m_bar.editor());
    m_orientation = basiclayout::orientation(m_page.size);

    // Übersicht: je Gruppe eine Zeile und «Alle anzeigen ›»
    m_overviewPage = scrollPage(QStringLiteral("simpleLayoutsOverview"));
    auto* body = new QWidget(m_overviewPage);
    body->setAutoFillBackground(false);
    auto* overview = new QVBoxLayout(body);
    overview->setContentsMargins(12, 0, 12, 12);
    overview->setSpacing(4);
    // Favoriten und «Zuletzt verwendet» zuoberst (nur wenn es welche gibt)
    m_usage = new UsageSections(*this, QStringLiteral("layouts"), [](const QString& id) {
        for (int i = 0; i < basiclayout::all().size(); ++i)
            if (basiclayout::all()[i].id == id)
                return i;
        return -1;
    }, aspect() < 0.95 ? 2 : 3, body);
    m_usage->setAspect(aspect());
    connect(m_usage, &UsageSections::activated, this, [this](const QString& id) { m_bar.applyLayout(id); });
    overview->addWidget(m_usage);
    if (basiclayout::all().isEmpty()) {
        // Datenpaket fehlt (data/elements-layouts.rcc): Hinweis statt leerer Gruppen
        auto* missing = new QLabel(simple::elementdata::missingHint(SimpleSidebar::tr("Layouts"), QStringLiteral("layouts")), body);
        missing->setObjectName(QStringLiteral("simpleDataMissing-layouts"));
        missing->setWordWrap(true);
        theme::bind(missing, [missing] { missing->setStyleSheet(theme::hintStyle()); });
        overview->addWidget(missing);
    }
    for (int g = 0; g < basiclayout::GroupCount && !basiclayout::all().isEmpty(); ++g) {
        const Group group = Group(g);
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, g == 0 ? 0 : 8, 0, 0);
        QLabel* label = sectionLabel(basiclayout::groupName(group), body);
        label->setObjectName(QStringLiteral("simpleLayoutGroup-") + basiclayout::groupKey(group));
        head->addWidget(label, 1);
        auto* all = new QToolButton(body);
        all->setObjectName(QStringLiteral("simpleShowAll"));
        all->setProperty("group", basiclayout::groupKey(group));
        all->setText(SimpleSidebar::tr("Alle anzeigen ›"));
        all->setToolTip(SimpleSidebar::tr("Alle %1 Layouts «%2» zeigen").arg(basiclayout::inGroup(group).size()).arg(basiclayout::groupName(group)));
        all->setCursor(Qt::PointingHandCursor);
        connect(all, &QToolButton::clicked, this, [this, group] { openGroup(group); });
        head->addWidget(all, 0, Qt::AlignBottom);
        m_showAll.insert(g, all);
        overview->addLayout(head);
        TileView* view = addTiles(overview, body, 1);
        view->setObjectName(QStringLiteral("simpleLayoutsOverview-") + basiclayout::groupKey(group));
        view->setItems(groupItems(group));
        m_overview.insert(g, view);
    }
    auto* hint = new QLabel(SimpleSidebar::tr("Ein Klick richtet die aktuelle Seite ein, Ziehen auf die Seite ebenso. Danach Fotos auf die "
                                              "grauen Felder ziehen und die Texte mit einem Doppelklick ändern."),
                            body);
    hint->setWordWrap(true);
    theme::bind(hint, [hint] { hint->setStyleSheet(theme::hintStyle() + QStringLiteral(" font-size: 11px;")); });
    overview->addSpacing(6);
    overview->addWidget(hint);
    m_mode = new QLabel(body);
    m_mode->setObjectName(QStringLiteral("simpleLayoutMode"));
    m_mode->setWordWrap(true);
    m_mode->setTextFormat(Qt::RichText);
    connect(m_mode, &QLabel::linkActivated, this, [this] {
        setLayoutMode(LayoutMode::Ask);
        updateModeLabel();
    });
    overview->addWidget(m_mode);
    overview->addStretch(1);
    m_overviewPage->setWidget(body);

    // Suchergebnisse
    m_resultsPage = scrollPage(QStringLiteral("simpleLayoutsResults"));
    m_resultsBody = new QWidget(m_resultsPage);
    m_resultsBody->setAutoFillBackground(false);
    m_resultsBox = new QVBoxLayout(m_resultsBody);
    m_resultsBox->setContentsMargins(12, 2, 12, 12);
    m_resultsBox->setSpacing(4);
    m_resultsPage->setWidget(m_resultsBody);

    // «Alle anzeigen»: eine Gruppe
    m_groupPage = new QWidget(m_pages);
    m_groupPage->setObjectName(QStringLiteral("simpleLayoutsGroup"));
    auto* page = new QVBoxLayout(m_groupPage);
    page->setContentsMargins(0, 0, 0, 0);
    page->setSpacing(4);
    auto* head = new QHBoxLayout;
    head->setContentsMargins(8, 0, 12, 0);
    m_back = new QToolButton(m_groupPage);
    m_back->setObjectName(QStringLiteral("simpleLayoutsBack"));
    m_back->setText(SimpleSidebar::tr("‹ Layouts"));
    m_back->setToolTip(SimpleSidebar::tr("Zurück zur Übersicht der Layouts"));
    m_back->setCursor(Qt::PointingHandCursor);
    connect(m_back, &QToolButton::clicked, this, [this] {
        if (m_search->text().trimmed().isEmpty()) {
            showOverview();
        } else {
            m_pages->setCurrentWidget(m_resultsPage);
            setProperty("helpTopic", QVariant());
        }
    });
    head->addWidget(m_back);
    head->addStretch(1);
    m_groupTitle = new QLabel(m_groupPage);
    QFont tf = m_groupTitle->font();
    tf.setBold(true);
    m_groupTitle->setFont(tf);
    head->addWidget(m_groupTitle);
    page->addLayout(head);
    auto* scoped = new QHBoxLayout;
    scoped->setContentsMargins(12, 0, 12, 0);
    m_groupSearch = new QLineEdit(m_groupPage);
    m_groupSearch->setObjectName(QStringLiteral("simpleLayoutGroupSearch"));
    m_groupSearch->setClearButtonEnabled(true);
    m_groupSearch->addAction(icon(QStringLiteral("zoom-in")), QLineEdit::LeadingPosition);
    m_groupSearch->setMinimumHeight(28);
    scoped->addWidget(m_groupSearch);
    page->addLayout(scoped);
    auto* groupTimer = new QTimer(this);
    groupTimer->setSingleShot(true);
    groupTimer->setInterval(160);
    connect(groupTimer, &QTimer::timeout, this, &LayoutsRegister::fillGroup);
    connect(m_groupSearch, &QLineEdit::textChanged, groupTimer, qOverload<>(&QTimer::start));
    m_groupScroll = new QScrollArea(m_groupPage);
    m_groupScroll->setWidgetResizable(true);
    m_groupScroll->setFrameShape(QFrame::NoFrame);
    m_groupScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_groupScroll->viewport()->setAutoFillBackground(false);
    auto* groupBody = new QWidget(m_groupScroll);
    groupBody->setAutoFillBackground(false);
    auto* groupBox = new QVBoxLayout(groupBody);
    groupBox->setContentsMargins(12, 4, 12, 12);
    groupBox->setSpacing(4);
    m_groupView = addTiles(groupBox, groupBody, 0);
    m_groupView->setObjectName(QStringLiteral("simpleLayoutsGroupTiles"));
    m_groupEmpty = new QLabel(groupBody);
    m_groupEmpty->setWordWrap(true);
    theme::bind(m_groupEmpty, [this] { m_groupEmpty->setStyleSheet(theme::hintStyle()); });
    groupBox->addWidget(m_groupEmpty);
    groupBox->addStretch(1);
    m_groupScroll->setWidget(groupBody);
    page->addWidget(m_groupScroll, 1);
    m_pages->addWidget(m_groupPage);
    m_pages->setCurrentWidget(m_overviewPage);

    // Seite, Farben und Schriften des Dokuments: Vorschaubilder neu (nur sichtbar, kurz verzögert)
    m_contextTimer = new QTimer(this);
    m_contextTimer->setSingleShot(true);
    m_contextTimer->setInterval(250);
    connect(m_contextTimer, &QTimer::timeout, this, [this] { updateContext(); });
    auto later = [this] {
        if (isVisible())
            m_contextTimer->start();
        else
            m_context.clear(); // beim nächsten Zeigen
    };
    // Anderes Dokument, andere Seite: gleich danach (Seitenformat der Vorschaubilder; nicht mitten im Wechsel des
    // Dokuments); Änderungen am Dokument gesammelt
    auto now = [this] {
        if (isVisible())
            QTimer::singleShot(0, this, [this] { updateContext(); });
        else
            m_context.clear();
    };
    connect(&m_bar.editor(), &Editor::documentChanged, this, later);
    connect(&m_bar.editor(), &Editor::documentReplaced, this, now);
    connect(&m_bar.editor(), &Editor::currentPageChanged, this, now);
    theme::bind(this, [this] {
        setStyleSheet(registerStyleSheet() + theme::css(QStringLiteral(
                                                 "QToolButton#simpleShowAll { border: none; background: transparent; color: @accent; padding: 2px 2px;"
                                                 " font-size: 11px; }"
                                                 "QToolButton#simpleShowAll:hover { text-decoration: underline; }"
                                                 "QToolButton#simpleLayoutsBack { border: none; background: transparent; color: @accent; padding: 3px 2px;"
                                                 " font-weight: bold; }"
                                                 "QToolButton#simpleLayoutsBack:hover { text-decoration: underline; }")));
        updateModeLabel();
        updateContext(true);
    });
}

LayoutsRegister::~LayoutsRegister() = default;

void LayoutsRegister::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    updateModeLabel();
    updateContext();
}

double LayoutsRegister::aspect() const
{
    return std::clamp(m_page.size.height() / std::max(1.0, m_page.size.width()), 0.62, 1.5);
}

TileView* LayoutsRegister::addTiles(QVBoxLayout* box, QWidget* parent, int maxRows)
{
    auto* view = new TileView(*this, aspect() < 0.95 ? 2 : 3, false, parent);
    view->setMaxRows(maxRows);
    view->setAspect(aspect());
    connect(view, &TileView::elementActivated, this, [this](const QString& id) { m_bar.applyLayout(id); });
    box->addWidget(view);
    return view;
}

void LayoutsRegister::allViews(const std::function<void(TileView*)>& fn) const
{
    for (TileView* v : m_overview)
        fn(v);
    for (TileView* v : m_resultViews)
        fn(v);
    if (m_groupView)
        fn(m_groupView);
    if (m_usage) {
        fn(m_usage->favoritesView());
        fn(m_usage->recentView());
    }
}

void LayoutsRegister::updateContext(bool force)
{
    const Editor& ed = m_bar.editor();
    m_look = layoutLook(ed);
    m_page = layoutPage(ed);
    const ElementColors& c = m_look.colors;
    const QString key = QStringList{colorKey(c.primary), colorKey(c.second), colorKey(c.light), colorKey(c.dark), colorKey(m_look.pale),
                                    m_look.titleFamily, m_look.bodyFamily,
                                    QStringLiteral("%1x%2").arg(m_page.size.width()).arg(m_page.size.height()),
                                    QStringLiteral("%1,%2,%3,%4").arg(m_page.margins.left()).arg(m_page.margins.top()).arg(m_page.margins.width()).arg(m_page.margins.height()),
                                    QString::number(theme::isDark())}
                            .join(QLatin1Char('|'));
    if (key == m_context && !force)
        return;
    const bool turned = m_orientation != basiclayout::orientation(m_page.size);
    m_orientation = basiclayout::orientation(m_page.size);
    m_context = key;
    m_thumbs.clear();
    // Andere Ausrichtung der Seite: die dafür gedachten Layouts nach vorn
    if (turned) {
        for (auto it = m_overview.constBegin(); it != m_overview.constEnd(); ++it)
            it.value()->setItems(groupItems(Group(it.key())));
        if (m_groupView && m_groupSearch && m_groupSearch->text().trimmed().isEmpty())
            m_groupView->setItems(groupItems(m_group));
    }
    const int columns = aspect() < 0.95 ? 2 : 3;
    allViews([this, columns](TileView* v) {
        v->setColumns(columns);
        v->setAspect(aspect());
        v->refresh();
    });
}

void LayoutsRegister::refreshThumbnails()
{
    updateContext(true);
    allViews([](TileView* v) { v->viewport()->repaint(); });
}

void LayoutsRegister::updateModeLabel()
{
    const LayoutMode mode = layoutMode();
    m_mode->setVisible(mode != LayoutMode::Ask);
    if (mode == LayoutMode::Ask)
        return;
    const QString what = mode == LayoutMode::Add ? SimpleSidebar::tr("Layouts kommen zum Inhalt dazu.") : SimpleSidebar::tr("Layouts ersetzen den Inhalt der Seite.");
    m_mode->setText(QStringLiteral("<span style=\"color:%1\">%2</span> <a href=\"ask\" style=\"color:%3\">%4</a>")
                        .arg(theme::hex(theme::Ui::MutedText), what.toHtmlEscaped(), theme::hex(theme::Ui::Accent),
                             SimpleSidebar::tr("Wieder fragen").toHtmlEscaped()));
}

QList<int> LayoutsRegister::search(const QString& query, std::optional<Group> within) const
{
    const QStringList words = templates::searchWords(query);
    QList<std::pair<int, int>> hits;
    for (int i = 0; i < basiclayout::all().size(); ++i) {
        if (within && basiclayout::all()[i].group != *within)
            continue;
        if (const int score = templates::matchScore(words, m_fields.value(i)); score > 0)
            hits.append({score, i});
    }
    std::stable_sort(hits.begin(), hits.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    QList<int> out;
    for (const auto& [score, i] : std::as_const(hits))
        out << i;
    return out;
}

void LayoutsRegister::setSearchText(const QString& text)
{
    {
        const QSignalBlocker block(m_search);
        m_search->setText(text);
    }
    m_searchTimer->stop();
    runSearch();
}

void LayoutsRegister::showOverview()
{
    m_pages->setCurrentWidget(m_overviewPage);
    setProperty("helpTopic", QVariant());
}

QString LayoutsRegister::currentPage() const
{
    if (m_pages->currentWidget() == m_resultsPage)
        return QStringLiteral("results");
    if (m_pages->currentWidget() == m_groupPage)
        return QStringLiteral("group:") + basiclayout::groupKey(m_group);
    return QStringLiteral("overview");
}

void LayoutsRegister::runSearch()
{
    const QString query = m_search->text().trimmed();
    if (query.isEmpty()) {
        showOverview();
        return;
    }
    // Alte Ergebnisse weg (später gelöscht: die Liste könnte gerade ein Ereignis bearbeiten)
    while (QLayoutItem* item = m_resultsBox->takeAt(0)) {
        if (QWidget* w = item->widget()) {
            w->hide();
            w->setObjectName(QString());
            w->deleteLater();
        } else if (QLayout* l = item->layout()) {
            while (QLayoutItem* inner = l->takeAt(0)) {
                if (QWidget* w = inner->widget()) {
                    w->hide();
                    w->deleteLater();
                }
                delete inner;
            }
        }
        delete item;
    }
    m_resultViews.clear();
    m_resultGroups.clear();
    // Treffer je Gruppe, die Gruppe mit dem besten Treffer zuerst
    const QList<int> hits = search(query);
    for (int i : hits) {
        const Group g = basiclayout::all()[i].group;
        if (!m_resultGroups.contains(g))
            m_resultGroups << g;
    }
    for (const Group g : std::as_const(m_resultGroups)) {
        QList<int> items;
        for (int i : hits)
            if (basiclayout::all()[i].group == g)
                items << i;
        auto* head = new QHBoxLayout;
        head->setContentsMargins(0, m_resultViews.isEmpty() ? 0 : 8, 0, 0);
        head->addWidget(sectionLabel(QStringLiteral("%1 · %2").arg(basiclayout::groupName(g)).arg(items.size()), m_resultsBody), 1);
        m_resultsBox->addLayout(head);
        TileView* view = addTiles(m_resultsBox, m_resultsBody, 0);
        view->setItems(items);
        m_resultViews << view;
    }
    if (hits.isEmpty()) {
        auto* none = new QLabel(SimpleSidebar::tr("Kein Layout gefunden. Versuchen Sie zum Beispiel «Foto», «Titel», «Spalten» oder «randlos»."), m_resultsBody);
        none->setObjectName(QStringLiteral("simpleLayoutsNothing"));
        none->setWordWrap(true);
        theme::bind(none, [none] { none->setStyleSheet(theme::hintStyle()); });
        m_resultsBox->addWidget(none);
    }
    m_resultsBox->addStretch(1);
    m_pages->setCurrentWidget(m_resultsPage);
    setProperty("helpTopic", QVariant());
    m_resultsPage->verticalScrollBar()->setValue(0);
}

void LayoutsRegister::openGroup(Group group, const QString& query)
{
    m_group = group;
    m_groupTitle->setText(basiclayout::groupName(group));
    m_groupSearch->setPlaceholderText(SimpleSidebar::tr("In «%1» suchen").arg(basiclayout::groupName(group)));
    {
        const QSignalBlocker block(m_groupSearch);
        m_groupSearch->setText(query);
    }
    m_pages->setCurrentWidget(m_groupPage);
    // «?» der Seitenleiste: Abschnitt der Hilfe zu dieser Gruppe, sobald es ihn gibt (simple-layouts-<Gruppe>)
    // Kategorien nach Anlass: ein gemeinsamer Abschnitt
    setProperty("helpTopic", int(group) >= int(Group::Flyer) ? QStringLiteral("simple-layouts-occasions")
                                                             : QStringLiteral("simple-layouts-") + basiclayout::groupKey(group));
    fillGroup();
}

void LayoutsRegister::fillGroup()
{
    const QString query = m_groupSearch->text().trimmed();
    QList<int> items;
    if (query.isEmpty()) {
        items = groupItems(m_group);
    } else {
        items = search(query, m_group);
    }
    m_groupView->setItems(items);
    m_groupEmpty->setVisible(items.isEmpty());
    m_groupEmpty->setText(SimpleSidebar::tr("Kein Layout in «%1» passt zu «%2».").arg(basiclayout::groupName(m_group), query));
    m_groupScroll->verticalScrollBar()->setValue(0);
}

QString LayoutsRegister::tileId(int item) const
{
    return item >= 0 && item < basiclayout::all().size() ? basiclayout::all()[item].id : QString();
}

QString LayoutsRegister::tileName(int item) const
{
    return item >= 0 && item < basiclayout::all().size() ? basiclayout::name(basiclayout::all()[item]) : QString();
}

QString LayoutsRegister::tileToolTip(int item) const
{
    if (item < 0 || item >= basiclayout::all().size())
        return {};
    const basiclayout::Layout& l = basiclayout::all()[item];
    QString text = basiclayout::name(l);
    if (const int n = basiclayout::photoCount(l); n > 0)
        text += QLatin1Char('\n') + photosText(n) + (basiclayout::isBorderless(l) ? SimpleSidebar::tr(", randlos") : QString());
    if (l.format)
        text += QLatin1Char('\n') + SimpleSidebar::tr("Gedacht für: %1").arg(basiclayout::formatHint(l));
    return text + QLatin1Char('\n') + SimpleSidebar::tr("Klick richtet die Seite damit ein");
}

QList<int> LayoutsRegister::groupItems(Group group) const
{
    // Reihenfolge des Katalogs; Layouts für die Ausrichtung der Seite zuerst
    QList<int> fitting, other;
    for (int i = 0; i < basiclayout::all().size(); ++i) {
        const basiclayout::Layout& l = basiclayout::all()[i];
        if (l.group == group)
            (basiclayout::suits(l, m_page.size) ? fitting : other) << i;
    }
    return fitting + other;
}

QPixmap LayoutsRegister::tileThumbnail(int item, const QSize& size, qreal dpr)
{
    if (item < 0 || item >= basiclayout::all().size() || size.isEmpty())
        return {};
    const QString key = QStringLiteral("%1|%2x%3|%4").arg(item).arg(size.width()).arg(size.height()).arg(dpr);
    if (const auto it = m_thumbs.constFind(key); it != m_thumbs.constEnd())
        return *it;
    const QSize px(std::max(1, int(std::lround(size.width() * dpr))), std::max(1, int(std::lround(size.height() * dpr))));
    QImage img = layoutThumbnail(basiclayout::all()[item], m_page, m_look, px);
    img.setDevicePixelRatio(dpr);
    const QPixmap pm = QPixmap::fromImage(img);
    m_thumbs.insert(key, pm);
    return pm;
}

QString LayoutsRegister::tileDragData(int item) const
{
    return QStringLiteral("layout:") + tileId(item);
}

} // namespace vek::simple
