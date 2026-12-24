#include "PrintCheck.h"
#include "TrFallback.h"

#include "BarcodeObject.h"
#include "Canvas.h"
#include "ChartObject.h"
#include "CiCascade.h"
#include "Document.h"
#include "Editor.h"
#include "GroupObject.h"
#include "ImageObject.h"
#include "ImagePool.h"
#include "ImageShrink.h"
#include "Options.h"
#include "Page.h"
#include "PageFormats.h"
#include "PdfExport.h"
#include "QrBillObject.h"
#include "QrCodeObject.h"
#include "SimpleDownload.h"
#include "SimpleSidebar.h"
#include "SimpleTables.h"
#include "SuperClipObject.h"
#include "TableObject.h"
#include "TemplateSearch.h"
#include "TextObject.h"
#include "Theme.h"
#include "Transaction.h"

#include <QCoreApplication>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <functional>

namespace vek::printcheck {

namespace {

QString tr(const char* text, const char* comment = nullptr, int n = -1)
{
    return translateIn({"vek::PrintCheck", "vek::printcheck::Checker", "vek::printcheck"}, text, comment, n);
}

QString mm(double value)
{
    return pageformat::number(std::round(value * 10.0) / 10.0);
}

constexpr double kEps = 0.05; // mm: was so nah liegt, gilt als «am Rand»

// Wird Text oder etwas, das nicht angeschnitten werden darf (Codes, Tabellen, Diagramme); Gruppen mit Text zählen dazu
bool important(const DrawObject& o)
{
    if (node_cast<TextObject>(&o) || node_cast<QrCodeObject>(&o) || node_cast<BarcodeObject>(&o) || node_cast<TableObject>(&o)
        || node_cast<ChartObject>(&o))
        return true;
    if (node_cast<GroupObject>(&o))
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)); child && !child->hidden() && important(*child))
                return true;
    return false;
}

// Was gedruckt wird: bei Text die Glyphen (ein breiter Textrahmen ist kein Problem), sonst der Umriss samt halber Kontur
QRectF inkBounds(const DrawObject& o)
{
    if (const auto* text = node_cast<TextObject>(&o)) {
        if (text->plainText().trimmed().isEmpty())
            return {};
        const QRectF glyphs = text->path().boundingRect();
        return glyphs.isEmpty() ? text->boundingRect() : glyphs;
    }
    QRectF r = o.boundingRect();
    if (o.style().stroke && o.style().strokeWidth > 0 && !node_cast<SuperClipObject>(&o) && !node_cast<GroupObject>(&o))
        r.adjust(-o.style().strokeWidth / 2, -o.style().strokeWidth / 2, o.style().strokeWidth / 2, o.style().strokeWidth / 2);
    return r;
}

bool axisAligned(const QTransform& m)
{
    return (std::abs(m.m12()) < 1e-9 && std::abs(m.m21()) < 1e-9) || (std::abs(m.m11()) < 1e-9 && std::abs(m.m22()) < 1e-9);
}

// Einfarbige Fläche ohne Bild, Verlauf oder Effekt: der gespiegelte Anschnitt ist von echtem nicht zu unterscheiden
bool plainColored(const DrawObject& o)
{
    if (node_cast<ImageObject>(&o) || node_cast<GroupObject>(&o) || node_cast<SuperClipObject>(&o) || node_cast<TextObject>(&o))
        return false;
    const Style& s = o.style();
    return (s.fill.isNone() || s.fill.type == Fill::Type::Solid) && !o.hasEffects();
}

// Lässt sich ohne Verzerren von Inhalt strecken (Flächen und Linien; Bilder, Rahmen, Gruppen und Text nur gleichmässig)
bool stretchable(const DrawObject& o)
{
    return !node_cast<ImageObject>(&o) && !node_cast<GroupObject>(&o) && !node_cast<SuperClipObject>(&o) && !node_cast<TextObject>(&o)
           && !node_cast<ChartObject>(&o) && !node_cast<TableObject>(&o) && o.childCount() == 0;
}

// Transformation, die from auf to bringt: gestreckt bzw. gleichmässig (dann an den gezogenen Kanten ausgerichtet)
QTransform fitTransform(const QRectF& from, const QRectF& to, Qt::Edges edges, bool stretch)
{
    if (from.width() <= 0 || from.height() <= 0)
        return {};
    if (stretch)
        return QTransform::fromTranslate(-from.left(), -from.top()) * QTransform::fromScale(to.width() / from.width(), to.height() / from.height())
               * QTransform::fromTranslate(to.left(), to.top());
    const double s = std::max(to.width() / from.width(), to.height() / from.height());
    const QSizeF size = from.size() * s;
    auto place = [](double fromStart, double fromLength, double toStart, double toLength, double length, bool lowEdge, bool highEdge) {
        if (lowEdge && highEdge)
            return toStart + (toLength - length) / 2;
        if (lowEdge)
            return toStart;
        if (highEdge)
            return toStart + toLength - length;
        return fromStart + (fromLength - length) / 2;
    };
    const double x = place(from.left(), from.width(), to.left(), to.width(), size.width(), edges.testFlag(Qt::LeftEdge),
                           edges.testFlag(Qt::RightEdge));
    const double y = place(from.top(), from.height(), to.top(), to.height(), size.height(), edges.testFlag(Qt::TopEdge),
                           edges.testFlag(Qt::BottomEdge));
    return QTransform::fromTranslate(-from.left(), -from.top()) * QTransform::fromScale(s, s) * QTransform::fromTranslate(x, y);
}

QString objectKind(const DrawObject& o)
{
    if (node_cast<TextObject>(&o))
        return tr("Text");
    if (node_cast<ImageObject>(&o))
        return tr("Bild");
    if (const auto* clip = node_cast<SuperClipObject>(&o))
        return SimpleSidebar::isPhotoFrame(*clip) ? tr("Foto") : tr("Rahmen");
    if (node_cast<QrCodeObject>(&o))
        return tr("QR-Code");
    if (node_cast<BarcodeObject>(&o))
        return tr("Strichcode");
    if (node_cast<TableObject>(&o))
        return tr("Tabelle");
    if (node_cast<ChartObject>(&o))
        return tr("Diagramm");
    if (node_cast<GroupObject>(&o))
        return important(o) ? tr("Gruppe mit Text") : tr("Gruppe");
    return tr("Fläche");
}

// Kurzer Name für die Liste: «Text «Sommerfest»», sonst die Art
QString label(const DrawObject& o)
{
    if (const auto* text = node_cast<TextObject>(&o)) {
        QString plain = text->plainText().simplified();
        if (plain.size() > 28)
            plain = plain.left(26) + QStringLiteral(" …");
        if (!plain.isEmpty())
            return tr("Text «%1»").arg(plain);
    }
    return objectKind(o);
}

// Farbe der Schrift: die des ersten nicht leeren Laufs bzw. die Füllung des Objekts
std::optional<QColor> textColor(const TextObject& text)
{
    for (const TextParagraph& p : text.paragraphs())
        for (const TextRun& run : p.runs) {
            if (run.text.trimmed().isEmpty())
                continue;
            if (run.format.color)
                return run.format.color->toQColor();
            if (text.style().fill.type == Fill::Type::Solid)
                return text.style().fill.color.toQColor();
            return std::nullopt;
        }
    return std::nullopt;
}

double textScale(const DrawObject& o)
{
    return std::sqrt(std::abs(o.transform().determinant()));
}

// Wirksame Auflösung eines Bildes in dpi (die kleinere Richtung), 0 = unbekannt; dieselbe Rechnung wie beim
// Verkleinern der Vorlagenbilder
double imageDpi(const ImageObject& image)
{
    return imageshrink::effectiveDpi(image);
}

// Mittlere Farbe unter rect, gezeichnet ohne den Text selbst und alles darüber (below: Objekte darunter)
QColor backgroundUnder(const Canvas& canvas, int page, const QRectF& rect, const QList<NodeId>& below)
{
    const double side = std::max(rect.width(), rect.height());
    if (side <= 0)
        return Qt::white;
    const double pxPerMm = std::clamp(64.0 / side, 0.25, 4.0);
    const QSize size(std::max(1, int(std::ceil(rect.width() * pxPerMm))), std::max(1, int(std::ceil(rect.height() * pxPerMm))));
    QImage image(size, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white); // Papier
    {
        QPainter p(&image);
        auto& c = const_cast<Canvas&>(canvas);
        // Ohne Objekte darunter nur der Seitenhintergrund (eine Kennung, die es nicht gibt)
        c.setRenderFilter(below.isEmpty() ? QList<NodeId>{InvalidNodeId} : below);
        canvas.renderPage(p, page, pxPerMm, -rect.topLeft() * pxPerMm, true);
        c.setRenderFilter({});
    }
    double r = 0, g = 0, b = 0;
    const qsizetype n = qsizetype(image.width()) * image.height();
    for (int y = 0; y < image.height(); ++y) {
        const auto* line = reinterpret_cast<const QRgb*>(image.constScanLine(y));
        for (int x = 0; x < image.width(); ++x) {
            r += qRed(line[x]);
            g += qGreen(line[x]);
            b += qBlue(line[x]);
        }
    }
    return n > 0 ? QColor(int(r / n), int(g / n), int(b / n)) : QColor(Qt::white);
}

class Checker {
public:
    Checker(const Canvas& canvas, const Settings& s)
        : m_canvas(canvas), m_editor(canvas.editor()), m_doc(m_editor.document()), m_s(s)
    {
    }

    QList<Finding> run()
    {
        QList<int> pages = m_s.pages;
        if (pages.isEmpty())
            for (int i = 0; i < m_doc.pageCount(); ++i)
                pages << i;
        for (int page : std::as_const(pages))
            if (page >= 0 && page < m_doc.pageCount())
                checkPage(page);
        if (m_s.ci)
            checkCi(pages);
        if (m_s.preflight)
            checkPreflight(pages);
        std::stable_sort(m_out.begin(), m_out.end(), [](const Finding& a, const Finding& b) {
            if (a.severity != b.severity)
                return int(a.severity) > int(b.severity);
            return a.page < b.page;
        });
        return m_out;
    }

private:
    void add(Finding f) { m_out << std::move(f); }
    // Gesperrt? Der Seitenhintergrund nicht: er ist nur gegen Verschieben gesperrt, «Beheben» darf ihn anpassen
    bool lockedHere(NodeId id) const { return m_editor.isLocked(id) && !m_editor.isPageBackground(id); }

    void checkPage(int page)
    {
        const Page& p = m_doc.page(page);
        const TextObject::FieldScope fields(page + 1, m_doc.pageCount());
        m_trim = QRectF(QPointF(0, 0), p.size());
        m_bleedRect = m_trim.adjusted(-m_s.bleed, -m_s.bleed, m_s.bleed, m_s.bleed);
        m_safe = m_trim.adjusted(m_s.safety, m_s.safety, -m_s.safety, -m_s.safety);
        // Objekte der Masterseite gehören zum Hintergrund jeder Seite (Kontrast)
        QList<NodeId> below;
        for (int l = 0; l < m_doc.masterPage().childCount(); ++l)
            if (const auto* layer = node_cast<Layer>(m_doc.masterPage().child(l)); layer && layer->visible() && layer->printable())
                for (int i = 0; i < layer->childCount(); ++i)
                    if (const auto* d = node_cast<DrawObject>(layer->child(i)); d && !d->hidden())
                        below << d->id();
        for (int l = 0; l < p.childCount(); ++l) {
            const auto* layer = node_cast<Layer>(p.child(l));
            if (!layer || !layer->visible() || !layer->printable())
                continue;
            for (int i = 0; i < layer->childCount(); ++i) {
                const auto* o = node_cast<DrawObject>(layer->child(i));
                if (!o || o->hidden())
                    continue;
                checkPlacement(page, *o);
                checkContents(page, *o, true, below);
                for (const simple::tables::PictureCell& cell : simple::tables::emptyPictureCells(*o))
                    m_cells[cell.table] += 1;
                for (auto it = m_cells.cbegin(); it != m_cells.cend(); ++it) {
                    Finding f;
                    f.kind = Kind::EmptyPictureCell;
                    f.severity = Severity::Warning;
                    f.title = it.value() == 1 ? tr("Leere Bildzelle in einer Tabelle") : tr("%1 leere Bildzellen in einer Tabelle").arg(it.value());
                    f.detail = tr("Ziehen Sie ein Foto auf jede Zelle mit dem Bildsymbol; leer bleibt sie im Druck weiss.");
                    f.page = page;
                    f.object = it.key();
                    add(f);
                }
                m_cells.clear();
                below << o->id();
            }
        }
    }

    // Lage zum Schnitt: Sicherheitsabstand, angeschnitten, Anschnitt
    void checkPlacement(int page, const DrawObject& o)
    {
        if (node_cast<QrBillObject>(&o))
            return; // gehört an den unteren Rand (die Vorabkontrolle prüft Grösse und Inhalt)
        const QRectF r = inkBounds(o);
        if (r.isEmpty() || !r.intersects(m_bleedRect))
            return; // nicht auf diesem Blatt
        const double left = r.left() - m_trim.left(), top = r.top() - m_trim.top();
        const double right = m_trim.right() - r.right(), bottom = m_trim.bottom() - r.bottom();
        const double nearest = std::min({left, top, right, bottom});
        if (nearest >= m_s.safety - kEps)
            return;
        const bool locked = lockedHere(o.id());
        Finding f;
        f.page = page;
        f.object = o.id();
        if (important(o)) {
            if (nearest < -kEps) {
                f.kind = Kind::CutOff;
                f.severity = Severity::Error;
                f.title = tr("%1 wird angeschnitten").arg(label(o));
                f.detail = tr("Ein Teil ragt über den Seitenrand und fällt beim Schneiden weg.");
            } else {
                f.kind = Kind::SafetyMargin;
                f.severity = Severity::Warning;
                f.title = tr("%1 zu nah am Rand").arg(label(o));
                f.detail = tr("Nur %1 mm vom Schnitt. Die Druckerei schneidet auf etwa 1 mm genau; halten Sie mindestens %2 mm Abstand.")
                               .arg(mm(nearest), mm(m_s.safety));
            }
            moveInside(f, r, locked);
            add(f);
            return;
        }
        // Flächen, Bilder, Rahmen: randabfallend (Kante am oder über dem Rand, lange Kanten auch knapp davor) oder zu nah
        Qt::Edges bleedEdges;
        double worstGap = 0.0;   // knapp vor dem Rand (weisser Streifen)
        double worstShort = 0.0; // über den Rand, aber nicht ganz in den Anschnitt
        bool touches = false;
        bool fullBleed = false;    // eine Kante reicht ganz in den Anschnitt
        double closeInside = -1.0; // kleinster Abstand einer Kante innen im Sicherheitsabstand, -1 = keine
        auto edge = [&](double distance, Qt::Edge e, bool spanning) {
            if (distance <= -m_s.bleed + kEps) {
                fullBleed = true;
                return; // ganz im Anschnitt
            }
            if (distance >= m_s.safety - kEps)
                return; // weit genug innen
            if (distance < -kEps) {
                bleedEdges |= e;
                worstShort = std::max(worstShort, m_s.bleed + distance);
            } else if (distance <= kEps) {
                bleedEdges |= e;
                touches = true;
            } else if (spanning && distance < 2.0) {
                bleedEdges |= e;
                worstGap = std::max(worstGap, distance);
            } else {
                closeInside = closeInside < 0 ? distance : std::min(closeInside, distance);
            }
        };
        edge(left, Qt::LeftEdge, r.height() >= m_trim.height() * 0.5);
        edge(right, Qt::RightEdge, r.height() >= m_trim.height() * 0.5);
        edge(top, Qt::TopEdge, r.width() >= m_trim.width() * 0.5);
        edge(bottom, Qt::BottomEdge, r.width() >= m_trim.width() * 0.5);
        if (bleedEdges) {
            f.kind = Kind::MissingBleed;
            if (worstGap > 0) {
                f.severity = Severity::Warning;
                f.title = tr("%1 endet knapp vor dem Rand").arg(objectKind(o));
                f.detail = tr("Zwischen der Kante und dem Schnitt bleiben %1 mm; nach dem Schneiden sieht man dort einen weissen Streifen. "
                              "Lassen Sie randabfallende Objekte %2 mm über den Rand in den Anschnitt reichen.")
                               .arg(mm(worstGap), mm(m_s.bleed));
            } else if (worstShort > 0 && !touches) {
                f.severity = Severity::Warning;
                f.title = tr("%1 reicht nicht ganz in den Anschnitt").arg(objectKind(o));
                f.detail = tr("Es ragt nur %1 mm über den Rand; die Druckerei braucht %2 mm Anschnitt.")
                               .arg(mm(m_s.bleed - worstShort), mm(m_s.bleed));
            } else if (plainColored(o)) {
                f.severity = Severity::Info;
                f.title = tr("%1 ohne Anschnitt").arg(objectKind(o));
                f.detail = tr("Die Fläche reicht bis an den Rand, aber nicht darüber. TANGENTA ergänzt den Anschnitt beim Herunterladen "
                              "gespiegelt; bei einer einfarbigen Fläche sieht man keinen Unterschied.");
            } else {
                f.severity = Severity::Warning;
                f.title = tr("%1 ohne Anschnitt").arg(objectKind(o));
                f.detail = tr("Es reicht bis an den Rand, aber nicht %1 mm darüber. Beim Herunterladen wird der Anschnitt gespiegelt "
                              "ergänzt; bei Fotos und Verläufen fällt das oft auf.")
                               .arg(mm(m_s.bleed));
            }
            if (!locked && axisAligned(o.transform()) && !r.isEmpty()) {
                QRectF target = r;
                if (bleedEdges & Qt::LeftEdge)
                    target.setLeft(m_bleedRect.left());
                if (bleedEdges & Qt::RightEdge)
                    target.setRight(m_bleedRect.right());
                if (bleedEdges & Qt::TopEdge)
                    target.setTop(m_bleedRect.top());
                if (bleedEdges & Qt::BottomEdge)
                    target.setBottom(m_bleedRect.bottom());
                f.fix = Fix::ExtendToBleed;
                f.transform = fitTransform(r, target, bleedEdges, stretchable(o));
                f.fixText = tr("«Beheben» zieht es bis an den Rand des Anschnitts.");
            } else if (locked) {
                f.fixText = tr("Das Objekt ist gesperrt.");
            }
            add(f);
            return;
        }
        if (closeInside < 0)
            return; // reicht nur in den Anschnitt, sonst weit genug innen
        // Kleine Objekte innen, aber im Sicherheitsabstand
        f.kind = Kind::SafetyMargin;
        f.severity = Severity::Warning;
        f.title = tr("%1 zu nah am Rand").arg(objectKind(o));
        f.detail = tr("Nur %1 mm vom Schnitt. Die Druckerei schneidet auf etwa 1 mm genau; halten Sie mindestens %2 mm Abstand "
                      "oder lassen Sie es über den Rand in den Anschnitt reichen.")
                       .arg(mm(closeInside), mm(m_s.safety));
        if (!fullBleed) // was in den Anschnitt reicht, bleibt dort
            moveInside(f, r, locked);
        add(f);
    }

    void moveInside(Finding& f, const QRectF& r, bool locked)
    {
        if (locked) {
            f.fixText = tr("Das Objekt ist gesperrt.");
            return;
        }
        if (r.width() > m_safe.width() + kEps || r.height() > m_safe.height() + kEps) {
            f.fixText = tr("Es ist breiter oder höher als der sichere Bereich: verkleinern Sie es.");
            return;
        }
        double dx = 0, dy = 0;
        if (r.left() < m_safe.left())
            dx = m_safe.left() - r.left();
        else if (r.right() > m_safe.right())
            dx = m_safe.right() - r.right();
        if (r.top() < m_safe.top())
            dy = m_safe.top() - r.top();
        else if (r.bottom() > m_safe.bottom())
            dy = m_safe.bottom() - r.bottom();
        f.fix = Fix::MoveInside;
        f.transform = QTransform::fromTranslate(dx, dy);
        f.fixText = tr("«Beheben» rückt es %1 mm nach innen.").arg(mm(std::hypot(dx, dy)));
    }

    // Inhalt (auch in Gruppen und Rahmen): Bilder, leere Fotorahmen, Mustertext, kleine Schrift, Kontrast
    void checkContents(int page, const DrawObject& o, bool topLevel, const QList<NodeId>& below)
    {
        if (o.hidden())
            return;
        const bool locked = lockedHere(o.id());
        if (const auto* image = node_cast<ImageObject>(&o)) {
            const double dpi = imageDpi(*image);
            if (dpi > 0 && dpi < m_s.printDpi - 0.5 && image->boundingRect().intersects(m_bleedRect)) {
                Finding f;
                f.kind = Kind::LowResolution;
                f.severity = Severity::Warning;
                f.page = page;
                f.object = o.id();
                f.value = dpi;
                f.title = dpi < m_s.blurryDpi ? tr("Bild wird unscharf (%1 dpi)").arg(int(std::round(dpi)))
                                              : tr("Bild unter 300 dpi (%1 dpi)").arg(int(std::round(dpi)));
                f.detail = tr("Für den Druck braucht ein Foto rund 300 dpi in der gedruckten Grösse; dieses hat %1 × %2 Pixel.")
                               .arg(imagepool::size(image->key()).width())
                               .arg(imagepool::size(image->key()).height());
                if (!locked) {
                    f.fix = Fix::Upscale;
                    f.fixText = tr("«Beheben» öffnet «Auflösung mit KI erhöhen».");
                }
                add(f);
            }
        }
        if (const auto* clip = node_cast<SuperClipObject>(&o); clip && clip->contents().isEmpty() && clip->frame() && SimpleSidebar::isPhotoFrame(*clip)) {
            Finding f;
            f.kind = Kind::EmptyFrame;
            f.severity = Severity::Warning;
            f.page = page;
            f.object = o.id();
            f.title = tr("Leerer Fotorahmen");
            f.detail = tr("Am Bildschirm steht «Foto hierher ziehen», im Druck bleibt der Rahmen leer. Ziehen Sie ein Foto hinein.");
            if (!locked) {
                f.fix = Fix::Remove;
                f.fixText = tr("«Beheben» entfernt den leeren Rahmen.");
            }
            add(f);
            return;
        }
        if (const auto* text = node_cast<TextObject>(&o))
            checkText(page, *text, topLevel, below, locked);
        for (int i = 0; i < o.childCount(); ++i)
            if (const auto* child = node_cast<DrawObject>(o.child(i)))
                checkContents(page, *child, false, below);
    }

    void checkText(int page, const TextObject& text, bool topLevel, const QList<NodeId>& below, bool locked)
    {
        const QString plain = text.plainText();
        if (plain.trimmed().isEmpty())
            return;
        if (text.isUnchangedSample() || isSampleText(plain)) { // Marke der Schriftkombinationen oder bekannter Platzhalter
            Finding f;
            f.kind = Kind::SampleText;
            f.severity = Severity::Warning;
            f.page = page;
            f.object = text.id();
            f.title = tr("Mustertext: %1").arg(label(text));
            f.detail = tr("Dieser Text stammt aus einem Layout oder einer Vorlage. Doppelklicken Sie ihn und schreiben Sie Ihren eigenen.");
            if (!locked) {
                f.fix = Fix::Remove;
                f.fixText = tr("«Beheben» löscht den Mustertext.");
            }
            add(f);
        }
        // Kleinste Schrift (wie gedruckt, samt Skalierung des Objekts)
        const double scale = textScale(text);
        double smallest = 1e9;
        for (const TextParagraph& p : text.paragraphs())
            for (const TextRun& run : p.runs)
                if (!run.text.trimmed().isEmpty())
                    smallest = std::min(smallest, run.format.sizePt * scale);
        if (smallest < m_s.minTextPt - 0.05) {
            Finding f;
            f.kind = Kind::SmallText;
            f.severity = Severity::Warning;
            f.page = page;
            f.object = text.id();
            f.value = m_s.minTextPt;
            f.title = tr("Sehr kleine Schrift (%1 pt): %2").arg(pageformat::number(std::round(smallest * 10) / 10), label(text));
            f.detail = tr("Gedruckt ist Schrift unter %1 pt kaum lesbar.").arg(pageformat::number(m_s.minTextPt));
            if (!locked) {
                f.fix = Fix::EnlargeText;
                f.fixText = tr("«Beheben» vergrössert die kleinen Stellen auf %1 pt.").arg(pageformat::number(m_s.minTextPt));
            }
            add(f);
        }
        // Kontrast zum Hintergrund (nur Texte direkt auf der Seite: in Gruppen gehört der Grund zur Gruppe)
        if (!topLevel || text.transparency().isActive() || text.blendMode() != BlendMode::Normal)
            return;
        const std::optional<QColor> ink = textColor(text);
        const QRectF r = inkBounds(text).intersected(m_trim);
        if (!ink || r.isEmpty())
            return;
        const QColor ground = backgroundUnder(m_canvas, page, r, below);
        const double ratio = theme::contrast(*ink, ground);
        if (ratio >= m_s.minContrast)
            return;
        const double toBlack = theme::contrast(Qt::black, ground), toWhite = theme::contrast(Qt::white, ground);
        Finding f;
        f.kind = Kind::WeakContrast;
        f.severity = Severity::Warning;
        f.page = page;
        f.object = text.id();
        f.value = ratio;
        f.title = tr("Schwacher Kontrast (%1 : 1): %2").arg(QString::number(ratio, 'f', 1), label(text));
        f.detail = tr("Die Schrift hebt sich kaum vom Hintergrund ab; gedruckt wirkt das noch blasser. Gut lesbar ist ab etwa %1 : 1.")
                       .arg(QString::number(m_s.minContrast, 'f', 1));
        if (!locked) {
            f.fix = Fix::TextColor;
            f.color = toBlack >= toWhite ? QColor(Qt::black) : QColor(Qt::white);
            f.fixText = toBlack >= toWhite ? tr("«Beheben» setzt die Schrift auf Schwarz.") : tr("«Beheben» setzt die Schrift auf Weiss.");
        }
        add(f);
    }

    void checkCi(const QList<int>& pages)
    {
        if (!m_editor.hasCi())
            return;
        const QString name = m_editor.ciLink().name;
        for (const ci::Violation& v : m_editor.checkCi()) {
            if (v.page >= 0 && !pages.contains(v.page))
                continue;
            Finding f;
            f.kind = Kind::Ci;
            f.severity = Severity::Warning;
            f.page = v.page;
            f.object = v.object;
            f.title = v.text();
            f.detail = tr("Das Dokument folgt dem CI «%1»; diese Farbe bzw. Schrift gehört nicht dazu. Wählen Sie eine Hausfarbe oder "
                          "eine Schrift aus dem Register «Marke».")
                           .arg(name);
            add(f);
        }
    }

    void checkPreflight(const QList<int>& pages)
    {
        // Übrige Befunde der PDF-Vorabkontrolle mit den Einstellungen von «PDF für die Druckerei»; Auflösung und Seitenrand
        // prüft diese Liste je Objekt genauer, Ghostscript meldet das Herunterladen selbst
        const PdfSettings settings = download::pdfSettings(download::Purpose::PrintPdf, pages, m_doc.pageCount());
        static const QSet<QString> covered{QStringLiteral("lowres"), QStringLiteral("overhang"), QStringLiteral("ghostscript")};
        for (const pdfexport::Issue& issue : pdfexport::preflight(m_canvas, settings)) {
            if (covered.contains(issue.id))
                continue;
            Finding f;
            f.kind = Kind::General;
            f.severity = issue.severity == pdfexport::Issue::Severity::Error     ? Severity::Error
                         : issue.severity == pdfexport::Issue::Severity::Warning ? Severity::Warning
                                                                                 : Severity::Info;
            f.title = issue.title;
            f.detail = issue.detail;
            add(f);
        }
    }

    const Canvas& m_canvas;
    const Editor& m_editor;
    const Document& m_doc;
    const Settings m_s;
    QRectF m_trim;
    QRectF m_bleedRect;
    QRectF m_safe;
    QHash<NodeId, int> m_cells;
    QList<Finding> m_out;
};

} // namespace

double safetyDistance()
{
    const double value = Options::instance().number(QStringLiteral("ws/display/safetyDistance"));
    return value > 0.0 ? value : 4.0;
}

Settings settingsFor(const QList<int>& pages)
{
    Settings s;
    s.pages = pages;
    s.bleed = download::printBleed();
    s.safety = safetyDistance();
    return s;
}

QList<Finding> run(const Canvas& canvas, const Settings& settings)
{
    return Checker(canvas, settings).run();
}

int problemCount(const QList<Finding>& findings)
{
    return int(std::count_if(findings.begin(), findings.end(), [](const Finding& f) { return f.severity != Severity::Info; }));
}

bool apply(Editor& editor, const Finding& f)
{
    Document& doc = editor.document();
    const auto* object = doc.findAs<DrawObject>(f.object);
    if (!object || (editor.isLocked(f.object) && !editor.isPageBackground(f.object))) // Hintergrund: «Beheben» zieht ihn
        return false;
    switch (f.fix) {
    case Fix::MoveInside:
    case Fix::ExtendToBleed: {
        Transaction tx(doc, f.fix == Fix::MoveInside ? tr("Nach innen rücken") : tr("Bis in den Anschnitt ziehen"));
        tx.modifySubtree<DrawObject>(f.object, [&f](DrawObject& o) { o.applyTransform(f.transform); });
        tx.commit();
        return true;
    }
    case Fix::Remove: {
        if (editor.selection().contains(f.object))
            editor.clearSelection();
        Transaction tx(doc, f.kind == Kind::SampleText ? tr("Mustertext löschen") : tr("Leeren Rahmen entfernen"));
        tx.remove(f.object);
        tx.commit();
        return true;
    }
    case Fix::EnlargeText: {
        if (!node_cast<TextObject>(object))
            return false;
        Transaction tx(doc, tr("Schrift vergrössern"));
        tx.modify<TextObject>(f.object, [&f](TextObject& t) {
            const double scale = std::max(1e-6, textScale(t));
            t.applyToParagraphs([&](TextParagraph& p) {
                for (TextRun& run : p.runs)
                    if (run.format.sizePt * scale < f.value)
                        run.format.sizePt = f.value / scale;
            });
        });
        tx.commit();
        return true;
    }
    case Fix::TextColor: {
        if (!node_cast<TextObject>(object) || !f.color.isValid())
            return false;
        Transaction tx(doc, tr("Schriftfarbe"));
        tx.modify<TextObject>(f.object, [&f](TextObject& t) {
            t.applyToParagraphs([&](TextParagraph& p) {
                for (TextRun& run : p.runs) {
                    run.format.color = Color::fromQColor(f.color);
                    run.format.colorStyle.clear();
                }
            });
        });
        tx.commit();
        return true;
    }
    case Fix::Upscale:
    case Fix::None: break;
    }
    return false;
}

bool isSampleText(const QString& plainText)
{
    static QString language;
    static QSet<QString> samples;
    static QStringList sentences;
    const QString current = QCoreApplication::translate("vek::SimpleSidebar", "Titel");
    if (samples.isEmpty() || language != current) {
        language = current;
        samples.clear();
        sentences.clear();
        // Einzelne Platzhalter (Layouts, Register «Text»), wie sie dort stehen
        static const char* const kWhole[] = {
            "Titel", "Untertitel", "Überschrift", "Text", "Fliesstext für weitere Angaben", "Datum und Ort", "Bildunterschrift: was, wo und wann",
            "„Ein guter Satz bleibt im Kopf. Hier steht Ihr Zitat.“", "– Vorname Name", "Erster Punkt", "Zweiter Punkt", "Dritter Punkt",
            "Vierter Punkt",
        };
        // Sätze des Mustertexts: kommt einer davon vor, ist es Mustertext
        static const char* const kSentences[] = {
            "Hier steht Ihr Text. Ein Doppelklick wählt ihn aus, dann einfach lostippen.",
            "Schrift, Grösse und Farbe ändern Sie oben in der Kontextleiste.",
            "Fotos ziehen Sie aus den Registern «Fotos» und «Bildersuche» auf die grauen Felder.",
        };
        for (const char* s : kWhole) {
            samples.insert(templates::foldForSearch(QString::fromUtf8(s)));
            samples.insert(templates::foldForSearch(QCoreApplication::translate("vek::SimpleSidebar", s)));
        }
        for (const char* s : kSentences) {
            sentences << templates::foldForSearch(QString::fromUtf8(s));
            const QString translated = templates::foldForSearch(QCoreApplication::translate("vek::SimpleSidebar", s));
            if (!sentences.contains(translated))
                sentences << translated;
        }
        sentences << QStringLiteral("lorem ipsum");
    }
    const QString folded = templates::foldForSearch(plainText);
    if (folded.isEmpty())
        return false;
    for (const QString& s : std::as_const(sentences))
        if (folded.contains(s))
            return true;
    // Alle Zeilen Platzhalter (Liste aus vier Punkten, Titel)
    const QStringList lines = plainText.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    return !lines.isEmpty() && std::all_of(lines.begin(), lines.end(), [](const QString& line) {
        const QString f = templates::foldForSearch(line);
        return f.isEmpty() || samples.contains(f);
    });
}

} // namespace vek::printcheck
