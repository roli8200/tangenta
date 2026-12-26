#include "QrBillObject.h"
#include "ResourcePacks.h"
#include "BasicLayouts.h"
#include "CiCascade.h"
#include "CiPackage.h"
#include "Ed25519.h"
#include "Project.h"
#include "QrBill.h"
#include "BundledFonts.h"
#include <QFontDatabase>
#include <QRawFont>
#include <QSettings>
#include "TableFormula.h"
#include "SpreadsheetImport.h"
#include "TableObject.h"
#ifndef Q_MOC_RUN
#include <miniz.h> // nur für Testdateien (xlsx, ods)
#endif
#include "Matting.h"
#include "ZipRange.h"
#include "Cutout.h"
#include "ImageCorrect.h"
#include "Blend.h"
#include "BlendObject.h"
#include "CurveObject.h"
#include "BarcodeObject.h"
#include "Chart.h"
#include "Chart3D.h"
#include "ChartObject.h"
#include "Effects.h"
#include "DocumentIO.h"
#include "EllipseObject.h"
#include "GroupObject.h"
#include "BlurBake.h"
#include "Hyphenator.h"
#include "ImageAdjust.h"
#include "ImageObject.h"
#include "ImageExpand.h"
#include "ImageShrink.h"
#include "ImagePool.h"
#include <QScopeGuard>
#include <QThreadPool>
#include "Outline.h"
#include "PathOps.h"
#include "MediaLibrary.h"
#include "Arrangement.h"
#include "PolygonObject.h"
#include "PlacedPageObject.h"
#include "MockupLibrary.h"
#include "MockupObject.h"
#include "RawImage.h"
#include "RectangleObject.h"
#include "AutoCorrect.h"
#include "Align.h"
#include "BitmapFilters.h"
#include "BitmapArt.h"
#include "BitmapEffect.h"
#include "BitmapFrame.h"
#include "Imposition.h"
#include "PdfImport.h"
#include <QPainter>
#include <QTemporaryDir>
#include "SpellChecker.h"
#include "Serialization.h"
#include "SuperClipObject.h"
#include "TextFlow.h"
#include "TextObject.h"
#include "Hyperlink.h"
#include "StyleSheet.h"
#include "Transaction.h"
#include "Languages.h"
#include "TemplateFields.h"
#include "SceneSight.h"
#include "Vectorizer.h"
#include "Upscale.h"
#include <QScopeGuard>

#include <QPainter>
#include <QImageWriter>
#include <QBuffer>
#include <QImageReader>
#include <QCryptographicHash>
#include <QFile>
#include <QElapsedTimer>
#include <QSignalSpy>
#include <QTextBlock>
#include <QFontDatabase>
#include <QTextDocument>
#include <QtTest>
#include <QtMath>
#include <QSet>
#include "PageLayout.h"
#include "EqualSpacing.h"
#include "QrCodeObject.h"
#include "Mosaic.h"
#include <QFileInfo>
#include <numbers>
#include "ColorTransfer.h"

using namespace vek;

namespace {

NodeId firstLayer(const Document& doc, int pageIndex)
{
    return doc.page(pageIndex).child(0)->id();
}

std::unique_ptr<RectangleObject> makeRect(double x, double y, double w, double h)
{
    auto r = std::make_unique<RectangleObject>(QSizeF(w, h));
    r->setTransform(QTransform::fromTranslate(x, y));
    return r;
}

QJsonObject snapshot(const Document& doc)
{
    return serial::toJson(doc.root());
}

bool fuzzyRect(const QRectF& a, const QRectF& b)
{
    return qAbs(a.left() - b.left()) < 1e-9 && qAbs(a.top() - b.top()) < 1e-9 && qAbs(a.width() - b.width()) < 1e-9
           && qAbs(a.height() - b.height()) < 1e-9;
}

} // namespace

// Messreihe mit echten Bildern: VEK_CUTOUT_BENCH = Ordner mit fg_*.png (mit Alpha) und bg_*.png
static void benchCutout()
{
    const QString dir = qEnvironmentVariable("VEK_CUTOUT_BENCH");
    if (dir.isEmpty())
        return;
    const QStringList fgs = QDir(dir).entryList({QStringLiteral("fg_*.png")});
    const QStringList bgs = QDir(dir).entryList({QStringLiteral("bg_*.png")});
    const int bandOut = qEnvironmentVariableIntValue("VEK_CUTOUT_BAND") > 0 ? qEnvironmentVariableIntValue("VEK_CUTOUT_BAND") : 18;
    for (int k = 0; k < fgs.size(); ++k) {
        const QImage fg = QImage(dir + QLatin1Char('/') + fgs[k]).convertToFormat(QImage::Format_ARGB32);
        QImage bg = QImage(dir + QLatin1Char('/') + bgs[k % bgs.size()]).convertToFormat(QImage::Format_RGB32);
        bg = bg.scaled(fg.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation).copy(QRect(QPoint(0, 0), fg.size()));
        const int W = fg.width(), H = fg.height();
        QImage photo(W, H, QImage::Format_RGB32), gt(W, H, QImage::Format_Grayscale8), solid(W, H, QImage::Format_Grayscale8);
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                const QRgb f = fg.pixel(x, y), b = bg.pixel(x, y);
                const double a = qAlpha(f) / 255.0;
                photo.setPixel(x, y, qRgb(int(a * qRed(f) + (1 - a) * qRed(b) + 0.5), int(a * qGreen(f) + (1 - a) * qGreen(b) + 0.5),
                                          int(a * qBlue(f) + (1 - a) * qBlue(b) + 0.5)));
                gt.scanLine(y)[x] = uchar(qAlpha(f));
                solid.scanLine(y)[x] = qAlpha(f) >= 128 ? 255 : 0;
            }
        }
        const QImage outer = cutout::refineAlpha(solid, bandOut, 0, 0), inner = cutout::refineAlpha(solid, -bandOut, 0, 0);
        QImage band(W, H, QImage::Format_Grayscale8), fill(W, H, QImage::Format_Grayscale8);
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x) {
                band.scanLine(y)[x] = outer.scanLine(y)[x] > 0 && inner.scanLine(y)[x] == 0 ? 255 : 0;
                fill.scanLine(y)[x] = inner.scanLine(y)[x] > 0 ? 255 : 0;
            }
        const QImage tri = cutout::trimap(band, fill);
        auto score = [&](const QImage& a, double* mseOut = nullptr) {
            double s = 0, mse = 0;
            for (int y = 0; y < H; ++y)
                for (int x = 0; x < W; ++x) {
                    const double e = (a.constScanLine(y)[x] - gt.constScanLine(y)[x]) / 255.0;
                    s += std::abs(e);
                    mse += e * e;
                }
            if (mseOut)
                *mseOut = mse / (W * H) * 1000;
            return s / 1000;
        };
        QImage prior;
        QString error;
        if (matting::runtimeAvailable(&error) && matting::modelPresent(matting::defaultModel()))
            prior = matting::subjectMask(photo, matting::defaultModel(), &error);
        if (!prior.isNull())
            qInfo("%s: nur Modell SAD %.2f", qPrintable(fgs[k]), score(prior));
        qInfo("%s: Trimap allein SAD %.2f", qPrintable(fgs[k]), score(tri));
        {
            QElapsedTimer t;
            t.start();
            const QImage a = cutout::solveAlpha(photo, tri);
            qInfo("  Standard       SAD %7.2f  %5lld ms", score(a), t.elapsed());
            QImage shown(W, H, QImage::Format_RGB32);
            shown.fill(qRgb(0, 170, 0));
            QPainter(&shown).drawImage(0, 0, cutout::compose(photo, a));
            shown.save(QDir::tempPath() + QStringLiteral("/cutout-") + fgs[k].chopped(4) + QStringLiteral(".jpg"));
            photo.save(QDir::tempPath() + QStringLiteral("/cutout-") + fgs[k].chopped(4) + QStringLiteral("-photo.jpg"));
        }
        if (qEnvironmentVariableIsSet("VEK_CUTOUT_QUICK"))
            continue;
        struct Variant {
            const char* name;
            int radius;
            double eps;
            qint64 work;
            double prior;
        };
        const Variant variants[] = {{"r1 e-6", 1, 1e-6, 4'000'000, 0},   {"r1 e-7", 1, 1e-7, 4'000'000, 0},
                                    {"r1 e-5", 1, 1e-5, 4'000'000, 0},   {"r2 e-6", 2, 1e-6, 4'000'000, 0},
                                    {"r1 e-6 0.5MP", 1, 1e-6, 500'000, 0}, {"r1 e-6 p.01", 1, 1e-6, 4'000'000, 0.01},
                                    {"r1 e-6 p.05", 1, 1e-6, 4'000'000, 0.05}, {"r1 e-6 p.2", 1, 1e-6, 4'000'000, 0.2}};
        for (const Variant& v : variants) {
            if (v.prior > 0 && prior.isNull())
                continue;
            cutout::Settings s;
            s.radius = v.radius;
            s.epsilon = v.eps;
            s.workPixels = v.work;
            s.priorWeight = v.prior;
            QElapsedTimer t;
            t.start();
            const QImage a = cutout::solveAlpha(photo, tri, v.prior > 0 ? prior : QImage(), s);
            double mse = 0;
            const double sad = score(a, &mse);
            qInfo("  %-14s SAD %7.2f  MSE %6.3f  %5lld ms", v.name, sad, mse, t.elapsed());
        }
    }
}


class TestCore : public QObject {
    Q_OBJECT

private slots:
    void newDocumentHasMasterAndOnePage()
    {
        Document doc;
        QVERIFY(doc.masterPage().master());
        QCOMPARE(doc.pageCount(), 1);
        QCOMPARE(doc.page(0).childCount(), 1);
        QVERIFY(node_cast<Layer>(doc.page(0).child(0)));
        QVERIFY(node_cast<Layer>(doc.masterPage().child(0)));
        QCOMPARE(doc.page(0).size(), Page::A4);
        QVERIFY(!doc.isModified());
        QVERIFY(!doc.canUndo());
    }

    void insertUndoRedoKeepsId()
    {
        Document doc;
        const QJsonObject empty = snapshot(doc);
        NodeId id;
        {
            Transaction tx(doc, QStringLiteral("Rechteck"));
            id = tx.insert(firstLayer(doc, 0), -1, makeRect(10, 20, 30, 40));
            tx.commit();
        }
        QVERIFY(doc.findAs<RectangleObject>(id));
        QVERIFY(doc.isModified());
        QCOMPARE(doc.undoText(), QStringLiteral("Rechteck"));

        doc.undo();
        QVERIFY(!doc.find(id));
        QCOMPARE(snapshot(doc), empty);
        QVERIFY(!doc.isModified());

        doc.redo();
        const auto* r = doc.findAs<RectangleObject>(id);
        QVERIFY(r);
        QCOMPARE(r->boundingRect(), QRectF(10, 20, 30, 40));
    }

    void modifyIsUndoable()
    {
        Document doc;
        NodeId id;
        {
            Transaction tx(doc, QStringLiteral("Rechteck"));
            id = tx.insert(firstLayer(doc, 0), -1, makeRect(0, 0, 10, 10));
            tx.commit();
        }
        const QJsonObject before = snapshot(doc);
        {
            Transaction tx(doc, QStringLiteral("Farbe"));
            tx.modify<DrawObject>(id, [](DrawObject& o) {
                Style s = o.style();
                s.fill = Fill::solid(Color(255, 0, 0));
                o.setStyle(s);
            });
            tx.modify<DrawObject>(id, [](DrawObject& o) { o.rotate(45, QPointF(5, 5)); });
            tx.commit();
        }
        const QJsonObject after = snapshot(doc);
        QVERIFY(before != after);
        doc.undo();
        QCOMPARE(snapshot(doc), before);
        doc.redo();
        QCOMPARE(snapshot(doc), after);
    }

    void unchangedModifyRecordsNothing()
    {
        Document doc;
        Transaction tx(doc, QStringLiteral("nichts"));
        tx.modify(firstLayer(doc, 0), [](Node&) {});
        QVERIFY(tx.isEmpty());
        tx.commit();
        QVERIFY(!doc.canUndo());
    }

    void destructorRollsBack()
    {
        Document doc;
        const QJsonObject before = snapshot(doc);
        {
            Transaction tx(doc, QStringLiteral("abgebrochen"));
            tx.insert(firstLayer(doc, 0), -1, makeRect(0, 0, 1, 1));
            tx.remove(firstLayer(doc, 0));
        }
        QCOMPARE(snapshot(doc), before);
        QVERIFY(!doc.canUndo());
    }

    void structureRulesAreEnforced()
    {
        Document doc;
        Transaction tx(doc, QStringLiteral("falsch"));
        // Zeichenobjekt direkt in eine Seite: nicht erlaubt
        QCOMPARE(tx.insert(doc.page(0).id(), -1, makeRect(0, 0, 1, 1)), InvalidNodeId);
        // Seite in eine Ebene: nicht erlaubt
        QCOMPARE(tx.insert(firstLayer(doc, 0), -1, createPage(Page::A4, QStringLiteral("x"))), InvalidNodeId);
        tx.commit();
    }

    void pagesAndMasterTree()
    {
        Document doc;
        NodeId masterObj;
        {
            Transaction tx(doc, QStringLiteral("Seiten"));
            tx.insert(doc.root().id(), -1, createPage(QSizeF(100, 50), QStringLiteral("Ebene 1")));
            masterObj = tx.insert(doc.masterPage().child(0)->id(), -1, makeRect(1, 1, 5, 5));
            tx.commit();
        }
        QCOMPARE(doc.pageCount(), 2);
        QCOMPARE(doc.page(1).size(), QSizeF(100, 50));
        QCOMPARE(doc.pageOf(masterObj), &doc.masterPage());
        QCOMPARE(doc.pageIndex(doc.page(1).id()), 1);
        QCOMPARE(doc.pageIndex(doc.masterPage().id()), -1);

        // Objekt von der Masterseite auf Seite 2 verschieben und zurück per Undo
        {
            Transaction tx(doc, QStringLiteral("Verschieben"));
            tx.move(masterObj, firstLayer(doc, 1), -1);
            tx.commit();
        }
        QCOMPARE(doc.pageOf(masterObj), &doc.page(1));
        doc.undo();
        QCOMPARE(doc.pageOf(masterObj), &doc.masterPage());
        doc.undo();
        QCOMPARE(doc.pageCount(), 1);
    }

    void scaleKeepsAnchor()
    {
        RectangleObject r(QSizeF(20, 10));
        r.setTransform(QTransform::fromTranslate(10, 10));
        // breiter ziehen am rechten Rand: linker Rand bleibt
        r.scale(1.5, 1.0, QPointF(10, 15));
        QVERIFY(fuzzyRect(r.boundingRect(), QRectF(10, 10, 30, 10)));
        // proportional verkleinern um die obere linke Ecke
        r.scaleUniform(0.5, QPointF(10, 10));
        QVERIFY(fuzzyRect(r.boundingRect(), QRectF(10, 10, 15, 5)));
        // Die Skalierung wandert in Breite und Höhe, die Matrix bleibt ohne Skalierung
        QVERIFY(qAbs(r.size().width() - 15) < 1e-9 && qAbs(r.size().height() - 5) < 1e-9);
        QVERIFY(qFuzzyCompare(r.transform().m11(), 1.0) && qFuzzyCompare(r.transform().m22(), 1.0));
    }

    void rotatedRectangleStaysRectangle()
    {
        RectangleObject r(QSizeF(20, 10));
        r.setCornerRadius(RectangleObject::TopLeft, 2.0);
        r.rotate(30, QPointF(10, 5));
        r.scale(2.0, 1.0, QPointF(10, 5)); // achsparallel strecken: wird geneigt, bleibt in der Matrix
        const QTransform skewed = r.transform();
        QVERIFY(qAbs(QPointF::dotProduct(QPointF(skewed.m11(), skewed.m12()), QPointF(skewed.m21(), skewed.m22())))
                > 1e-6);
        QCOMPARE(r.size(), QSizeF(20, 10));

        RectangleObject s(QSizeF(20, 10));
        s.rotate(30, QPointF(10, 5));
        s.scaleUniform(2.0, QPointF(10, 5)); // proportional: bleibt rechtwinklig, Grösse übernimmt
        QVERIFY(qAbs(s.size().width() - 40) < 1e-9 && qAbs(s.size().height() - 20) < 1e-9);
        QVERIFY(qAbs(s.rotationAngle() - 30) < 1e-9);
    }

    void cornerRadii()
    {
        RectangleObject r(QSizeF(20, 10));
        QVERIFY(r.cornersLinked());
        QVERIFY(r.setPropertyValue(QStringLiteral("radiusTopLeft"), 3.0));
        for (int c = 0; c < 4; ++c)
            QCOMPARE(r.cornerRadius(static_cast<RectangleObject::Corner>(c)), 3.0);
        // Ecke abgerundet: Eckpunkt liegt nicht mehr in der Fläche
        QVERIFY(!r.localPath().contains(QPointF(0.2, 0.2)));
        QVERIFY(r.localPath().contains(QPointF(3, 3)));
        // begrenzt auf die halbe kürzere Seite
        r.setPropertyValue(QStringLiteral("radiusTopLeft"), 99.0);
        QCOMPARE(r.cornerRadius(RectangleObject::TopLeft), 5.0);

        r.setPropertyValue(QStringLiteral("cornersLinked"), false);
        r.setPropertyValue(QStringLiteral("radiusBottomRight"), 1.0);
        QCOMPARE(r.cornerRadius(RectangleObject::TopLeft), 5.0);
        QCOMPARE(r.cornerRadius(RectangleObject::BottomRight), 1.0);

        for (int type = 0; type < 3; ++type) {
            r.setPropertyValue(QStringLiteral("cornerType"), type);
            const QRectF b = r.localPath().boundingRect();
            QVERIFY2(qAbs(b.width() - 20) < 1e-6 && qAbs(b.height() - 10) < 1e-6, qPrintable(QString::number(type)));
        }

        // Rundreise über Eigenschaften
        RectangleObject copy;
        copy.readProperties(serial::properties(r));
        QCOMPARE(serial::properties(copy), serial::properties(r));
    }

    void guidesAreUndoableAndSaved()
    {
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("Hilfslinie"));
            tx.modify<Page>(doc.masterPage().id(), [](Page& p) { p.guides().append(Guide::vertical(42.5, 148.5)); });
            tx.commit();
        }
        QCOMPARE(doc.masterPage().guides().size(), 1);
        auto loaded = io::loadFromBytes(io::saveToBytes(doc));
        QCOMPARE(loaded->masterPage().guides().value(0), Guide::vertical(42.5, 148.5));
        doc.undo();
        QVERIFY(doc.masterPage().guides().isEmpty());
    }

    // Hilfslinien eines Layouts (Guide::layout) bleiben beim Speichern Layout-Linien
    void layoutGuidesAreSaved()
    {
        Document doc;
        Guide g = Guide::horizontal(70.0, 0.0);
        g.layout = true;
        {
            Transaction tx(doc, QStringLiteral("Layout"));
            tx.modify<Page>(doc.page(0).id(), [&g](Page& p) { p.guides().append(g); });
            tx.commit();
        }
        auto loaded = io::loadFromBytes(io::saveToBytes(doc));
        QCOMPARE(loaded->page(0).guides().value(0), g);
        QVERIFY(loaded->page(0).guides().value(0).layout);
    }

    // Rückgängig-Schritte zusammenfassen, auch verschachtelt (Palette innen, Branding aussen; ROKA 24.12.2026): der
    // Schritt vor der äusseren Marke bleibt eigener Schritt, ebenso nach einem verworfenen Redo-Zweig
    void undoMergeNested()
    {
        Document doc;
        auto step = [&doc](double x) {
            Transaction tx(doc, QStringLiteral("Rechteck"));
            tx.insert(firstLayer(doc, 0), -1, makeRect(x, 0, 10, 10));
            tx.commit();
        };
        step(0); // davor: bleibt eigener Schritt
        const int before = doc.undoCount();
        const std::size_t outer = doc.undoMark();
        const std::size_t inner = doc.undoMark();
        step(20);
        step(40);
        QVERIFY(doc.mergeUndo(inner, QStringLiteral("Palette")));
        QCOMPARE(doc.undoCount(), before + 1);
        step(60);
        step(80);
        QVERIFY(doc.mergeUndo(outer, QStringLiteral("Branding")));
        QCOMPARE(doc.undoCount(), before + 1);
        doc.undo();
        QCOMPARE(doc.undoCount(), before);
        QCOMPARE(firstLayer(doc, 0) != InvalidNodeId ? doc.findAs<Layer>(firstLayer(doc, 0))->childCount() : -1, 1);
        // Redo-Zweig verworfen: nur der neue Schritt nach der Marke zählt
        const std::size_t mark = doc.undoMark();
        step(100);
        doc.undo();
        step(120);
        QVERIFY(doc.mergeUndo(mark, QStringLiteral("Neu")));
        QCOMPARE(doc.undoCount(), before + 1);
        doc.undo();
        QCOMPARE(doc.findAs<Layer>(firstLayer(doc, 0))->childCount(), 1);
    }

    void resizeToTarget()
    {
        RectangleObject r(QSizeF(20, 10));
        r.resizeTo(QRectF(5, 5, 40, 40));
        QVERIFY(fuzzyRect(r.boundingRect(), QRectF(5, 5, 40, 40)));
    }

    void rotateAroundCenter()
    {
        RectangleObject r(QSizeF(20, 10));
        r.rotate(90, QPointF(10, 5));
        QVERIFY(fuzzyRect(r.boundingRect(), QRectF(5, -5, 10, 20)));
        r.rotate(-90, QPointF(10, 5));
        QVERIFY(fuzzyRect(r.boundingRect(), QRectF(0, 0, 20, 10)));
    }

    void skewMovesOppositeEdge()
    {
        RectangleObject r(QSizeF(10, 10));
        // horizontal neigen um die Unterkante: Unterkante bleibt, Oberkante wandert
        r.skew(45, 0, QPointF(5, 10));
        const QPolygonF poly = r.path().toFillPolygon();
        QVERIFY(poly.contains(QPointF(0, 10)));
        QVERIFY(poly.contains(QPointF(-10, 0)));
    }

    void groupUngroupAndTransform()
    {
        Document doc;
        const NodeId layer = firstLayer(doc, 0);
        NodeId a, b, group;
        {
            Transaction tx(doc, QStringLiteral("Rechtecke"));
            a = tx.insert(layer, -1, makeRect(0, 0, 10, 10));
            b = tx.insert(layer, -1, makeRect(20, 0, 10, 10));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Gruppieren"));
            group = tx.insert(layer, -1, std::make_unique<GroupObject>());
            tx.move(a, group, -1);
            tx.move(b, group, -1);
            tx.commit();
        }
        const auto* g = doc.findAs<GroupObject>(group);
        QCOMPARE(g->childCount(), 2);
        QCOMPARE(g->boundingRect(), QRectF(0, 0, 30, 10));
        {
            Transaction tx(doc, QStringLiteral("Verschieben"));
            tx.modifySubtree<DrawObject>(group, [](DrawObject& o) { o.move(QPointF(5, 5)); });
            tx.commit();
        }
        QCOMPARE(doc.findAs<DrawObject>(a)->boundingRect(), QRectF(5, 5, 10, 10));
        doc.undo();
        QCOMPARE(doc.findAs<DrawObject>(a)->boundingRect(), QRectF(0, 0, 10, 10));
        doc.undo();
        QVERIFY(!doc.find(group));
        QCOMPARE(doc.find(a)->parent()->id(), layer);
    }

    void gradientFillRoundTripAndGeometry()
    {
        Fill f = Fill::gradient(Fill::Type::Linear, Color(255, 0, 0), Color(0, 0, 255));
        f.stops.insert(1, GradientStop{0.3, Color(0, 255, 0)});
        const QSizeF size(40, 20);
        GradientGeometry g;
        g.angle = 30;
        g.edgePad = 10;
        f.setGeometry(g, size);
        const GradientGeometry back = f.geometry(size);
        QVERIFY(qAbs(back.angle - 30) < 1e-9 && qAbs(back.edgePad - 10) < 1e-9);

        Fill radial = Fill::gradient(Fill::Type::Radial, Color(0, 0, 0), Color(255, 255, 255));
        GradientGeometry rg;
        rg.offsetX = 20;
        rg.offsetY = -40;
        rg.edgePad = 5;
        radial.setGeometry(rg, size);
        const GradientGeometry rback = radial.geometry(size);
        QVERIFY(qAbs(rback.offsetX - 20) < 1e-9 && qAbs(rback.offsetY + 40) < 1e-9 && qAbs(rback.edgePad - 5) < 1e-9);

        // Speichern und Laden über den Stil
        Style s;
        s.fill = f;
        QCOMPARE(Style::fromJson(s.toJson()).fill, f);
        // alte Kurzform: Farbe als Text
        QCOMPARE(Fill::fromJson(QJsonValue(QStringLiteral("#ff0000"))), Fill::solid(Color(255, 0, 0)));
        QVERIFY(Fill::fromJson(QJsonValue(QJsonValue::Null)).isNone());
        // Pinsel: Verlauf liegt in lokalen Koordinaten des Begrenzungsrechtecks
        const QBrush b = f.brush(QRectF(10, 10, 40, 20));
        QVERIFY(b.gradient() && b.gradient()->type() == QGradient::LinearGradient);
        QCOMPARE(b.gradient()->stops().size(), 3);
    }

    void guideGeometry()
    {
        const Guide v = Guide::vertical(30, 100);
        QVERIFY(v.isVertical() && !v.isHorizontal());
        QVERIFY(qAbs(qAbs(v.distance(QPointF(35, 0))) - 5) < 1e-9);
        Guide d{QPointF(0, 0), 45};
        // 45° gegen den Uhrzeigersinn: Linie steigt nach rechts oben (y nach unten negativ)
        QVERIFY(qAbs(d.distance(QPointF(10, -10))) < 1e-9);
        const QPointF p = d.project(QPointF(10, 0));
        QVERIFY(qAbs(p.x() - 5) < 1e-9 && qAbs(p.y() + 5) < 1e-9);
    }

    void colorHexRoundTrip()
    {
        QCOMPARE(Color(255, 128, 0).toHex(), QStringLiteral("#ff8000"));
        QCOMPARE(Color(1, 2, 3, 4).toHex(), QStringLiteral("#01020304"));
        QCOMPARE(Color::fromHex(QStringLiteral("#ff8000")), std::optional<Color>(Color(255, 128, 0)));
        QCOMPARE(Color::fromHex(QStringLiteral("#01020304")), std::optional<Color>(Color(1, 2, 3, 4)));
        QVERIFY(!Color::fromHex(QStringLiteral("#zz0000")));
        QVERIFY(!Color::fromHex(QStringLiteral("ff0000")));
    }

    void fileRoundTrip()
    {
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("Inhalt"));
            auto r = makeRect(10, 10, 30, 20);
            Style s;
            s.fill = Fill::solid(Color(10, 20, 30, 128));
            s.stroke.reset();
            r->setStyle(s);
            r->rotate(30, QPointF(25, 20));
            tx.insert(firstLayer(doc, 0), -1, std::move(r));
            tx.insert(doc.masterPage().child(0)->id(), -1, makeRect(0, 0, 210, 5));
            tx.insert(doc.root().id(), -1, createPage(QSizeF(148, 210), QStringLiteral("Ebene 1")));
            tx.commit();
        }
        QString error;
        const QByteArray bytes = io::saveToBytes(doc, &error);
        QVERIFY2(!bytes.isEmpty(), qPrintable(error));
        auto loaded = io::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(snapshot(*loaded), snapshot(doc));
        QVERIFY(!loaded->isModified());

        // Ids laufen nach dem Laden weiter, ohne Kollision
        Transaction tx(*loaded, QStringLiteral("neu"));
        const NodeId fresh = tx.insert(firstLayer(*loaded, 0), -1, makeRect(0, 0, 1, 1));
        tx.commit();
        QVERIFY(!doc.find(fresh));
    }

    void fileRoundTripOnDisk()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath(QStringLiteral("test.vek"));
        Document doc;
        QString error;
        QVERIFY2(io::save(doc, path, &error), qPrintable(error));
        auto loaded = io::load(path, &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(snapshot(*loaded), snapshot(doc));
    }

    void rejectsForeignAndBrokenFiles()
    {
        QString error;
        QVERIFY(!io::loadFromBytes(QByteArray("kein zip"), &error));
        QVERIFY(!error.isEmpty());
    }

    // --- Kurven -------------------------------------------------------------------------------

    void curveFromRectangleIsClosed()
    {
        RectangleObject r(QSizeF(40, 20));
        auto c = CurveObject::fromPath(r.localPath());
        QCOMPARE(c->subPaths().size(), 1);
        QVERIFY(c->subPaths().first().closed);
        QCOMPARE(c->nodeCount(), 4);
        QCOMPARE(c->localPath().boundingRect(), QRectF(0, 0, 40, 20));
        // abgerundete Ecken werden zu Kurvensegmenten
        r.setCornerRadius(RectangleObject::TopLeft, 5);
        auto rounded = CurveObject::fromPath(r.localPath());
        QVERIFY(rounded->nodeCount() > 4);
        QVERIFY(std::any_of(rounded->subPaths().first().nodes.begin(), rounded->subPaths().first().nodes.end(),
                            [](const CurveNode& n) { return n.curveIn; }));
    }

    void curveInsertKeepsShape()
    {
        CurveObject c({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(30, 0), true, QPointF(10, 20), QPointF(20, 20)}}, false}});
        const QPainterPath before = c.localPath();
        const NodeRef added = c.insertNode(NodeRef{0, 1}, 0.3);
        QCOMPARE(added, (NodeRef{0, 1}));
        QCOMPARE(c.nodeCount(), 3);
        // Beide Hälften ergeben dieselbe Kurve
        for (double t : {0.1, 0.25, 0.5, 0.8}) {
            const QPointF a = before.pointAtPercent(t);
            double d1 = 0;
            double d2 = 0;
            c.nearestOnSegment(NodeRef{0, 1}, a, &d1);
            c.nearestOnSegment(NodeRef{0, 2}, a, &d2);
            QVERIFY2(std::min(d1, d2) < 1e-3, qPrintable(QString::number(std::min(d1, d2))));
        }
        // Linie: neuer Knoten liegt auf der Strecke
        CurveObject line({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(10, 0)}}, false}});
        line.insertNode(NodeRef{0, 1}, 0.5);
        QCOMPARE(line.node(NodeRef{0, 1}).point, QPointF(5, 0));
    }

    void curveDeleteAndClose()
    {
        CurveObject c({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(10, 0)}, CurveNode{QPointF(10, 10)},
                                CurveNode{QPointF(0, 10)}}, false}});
        c.setClosed(0, true);
        QVERIFY(c.hasSegmentInto(NodeRef{0, 0}));
        c.deleteNodes({NodeRef{0, 1}, NodeRef{0, 2}});
        QCOMPARE(c.nodeCount(), 2);
        QCOMPARE(c.node(NodeRef{0, 1}).point, QPointF(0, 10));
        c.deleteNodes({NodeRef{0, 0}});
        QVERIFY(c.subPaths().isEmpty()); // ein einzelner Knoten ist kein Linienzug
    }

    void curveToCurveAndKinds()
    {
        CurveObject c({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(30, 0)}, CurveNode{QPointF(30, 30)}}, false}});
        c.setSegmentCurve(NodeRef{0, 1}, true);
        QCOMPARE(c.node(NodeRef{0, 1}).c1, QPointF(10, 0));
        QCOMPARE(c.node(NodeRef{0, 1}).c2, QPointF(20, 0));
        c.setSegmentCurve(NodeRef{0, 2}, true);
        // Glatt: beide Steuerpunkte am mittleren Knoten auf einer Geraden durch ihn
        c.moveControl(NodeRef{0, 1}, true, QPointF(20, -5));
        c.setKind(NodeRef{0, 1}, NodeKind::Smooth);
        const QPointF p = c.node(NodeRef{0, 1}).point;
        const QPointF in = c.node(NodeRef{0, 1}).c2 - p;
        const QPointF out = c.node(NodeRef{0, 2}).c1 - p;
        QVERIFY(qAbs(in.x() * out.y() - in.y() * out.x()) < 1e-9);
        QVERIFY(QPointF::dotProduct(in, out) < 0);
        // Symmetrisch: Ziehen eines Steuerpunkts spiegelt den anderen
        c.setKind(NodeRef{0, 1}, NodeKind::Symmetric);
        c.moveControl(NodeRef{0, 1}, false, QPointF(36, 8));
        QCOMPARE(c.node(NodeRef{0, 1}).c2, QPointF(24, -8));
        // In Linie
        c.setSegmentCurve(NodeRef{0, 2}, false);
        QVERIFY(!c.node(NodeRef{0, 2}).curveIn);
    }

    void curveBendMovesPointExactly()
    {
        CurveObject c({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(30, 0), true, QPointF(10, 0), QPointF(20, 0)}}, false}});
        for (double t : {0.3, 0.5, 0.7}) {
            CurveObject k(c.subPaths());
            const QPointF before = k.pointOnSegment(NodeRef{0, 1}, t);
            k.bendSegment(NodeRef{0, 1}, t, QPointF(0, 10));
            const QPointF after = k.pointOnSegment(NodeRef{0, 1}, t);
            QVERIFY2(QLineF(after, before + QPointF(0, 10)).length() < 1e-9, qPrintable(QString::number(t)));
        }
    }

    void curveReverseTwiceIsIdentity()
    {
        CurveObject c({SubPath{{CurveNode{QPointF(0, 0)}, CurveNode{QPointF(30, 0), true, QPointF(10, 5), QPointF(20, 5)},
                                CurveNode{QPointF(30, 30)}}, true}});
        const QList<SubPath> original = c.subPaths();
        c.reverse(0);
        QVERIFY(c.subPaths() != original);
        QCOMPARE(c.localPath().boundingRect(), CurveObject(original).localPath().boundingRect());
        c.reverse(0);
        QCOMPARE(c.subPaths(), original);
    }

    void curveSerializesWithBlur()
    {
        Document doc;
        Transaction tx(doc, QStringLiteral("x"));
        auto c = std::make_unique<CurveObject>(QList<SubPath>{
            SubPath{{CurveNode{QPointF(1, 2)}, CurveNode{QPointF(5, 6), true, QPointF(2, 3), QPointF(4, 5), NodeKind::Smooth}}, true}});
        c->setBlur(1.5);
        const NodeId id = tx.insert(firstLayer(doc, 0), -1, std::move(c));
        tx.commit();
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        const auto* back = loaded->findAs<CurveObject>(id);
        QVERIFY(back);
        QCOMPARE(back->subPaths(), doc.findAs<CurveObject>(id)->subPaths());
        QCOMPARE(back->blur(), 1.5);
    }

    void fitKeepsCornersAndSmoothsArcs()
    {
        // Rechteck aus vielen Punkten: vier Ecken, vier gerade Segmente
        QList<QPointF> rect;
        for (int i = 0; i < 40; ++i)
            rect << QPointF(i, 0);
        for (int i = 0; i < 20; ++i)
            rect << QPointF(40, i);
        for (int i = 40; i > 0; --i)
            rect << QPointF(i, 20);
        for (int i = 20; i > 0; --i)
            rect << QPointF(0, i);
        const SubPath r = pathops::fitPolyline(rect, true, 0.05);
        QVERIFY(r.closed);
        QCOMPARE(r.nodes.size(), 4);
        for (const CurveNode& n : r.nodes)
            QVERIFY(!n.curveIn);

        // Kreis aus 200 Punkten: wenige glatte Kurvenknoten, eng an der Form
        QList<QPointF> circle;
        for (int i = 0; i < 200; ++i)
            circle << QPointF(50 + 10 * std::cos(2 * M_PI * i / 200), 50 + 10 * std::sin(2 * M_PI * i / 200));
        const SubPath c = pathops::fitPolyline(circle, true, 0.02);
        QVERIFY2(c.nodes.size() >= 2 && c.nodes.size() <= 12, qPrintable(QString::number(c.nodes.size())));
        const QPainterPath p = CurveObject(QList<SubPath>{c}).localPath();
        for (int i = 0; i < 100; ++i) {
            const QPointF q = p.pointAtPercent(i / 100.0);
            QVERIFY(std::abs(std::hypot(q.x() - 50, q.y() - 50) - 10) < 0.05);
        }
    }

    void cutOperationsWorkInMillimetres()
    {
        // Kreis (Kurven) mit einem Rechteck schneiden: das Ergebnis folgt dem Bogen genau
        QPainterPath disc;
        disc.addEllipse(QPointF(0, 0), 5, 5);
        QPainterPath half;
        half.addRect(QRectF(-10, -10, 20, 10));
        const QPainterPath top = pathops::intersected(disc, half);
        QVERIFY(std::abs(top.boundingRect().height() - 5.0) < 0.01);
        QVERIFY(std::abs(top.boundingRect().width() - 10.0) < 0.01);
        // Linie an einer Fläche teilen
        const QList<QPolygonF> pieces = pathops::clipLines({QPolygonF{QPointF(-10, 0), QPointF(10, 0)}}, disc, false);
        QCOMPARE(pieces.size(), 2);
        QVERIFY(std::abs(pieces[0].last().x() + 5.0) < 0.01);
        QVERIFY(std::abs(pieces[1].first().x() - 5.0) < 0.01);
    }

    void artisticMediaFollowsSpineAndSaves()
    {
        Document doc;
        Transaction tx(doc, QStringLiteral("x"));
        auto c = std::make_unique<CurveObject>(QList<SubPath>{SubPath{{CurveNode{QPointF(10, 50)}, CurveNode{QPointF(110, 50)}}, false}});
        ArtisticMedia media;
        media.kind = ArtisticMedia::Kind::Preset;
        media.preset = 1; // gleichmässig mit runden Enden
        media.width = 8.0;
        c->setMedia(media);
        // Der Umriss ist der Strich: 8 mm hoch, mit runden Enden 108 mm lang
        const QRectF b = c->localPath().boundingRect();
        QVERIFY2(std::abs(b.height() - 8.0) < 0.1 && std::abs(b.width() - 100.0) < 0.1, qPrintable(QStringLiteral("%1 x %2").arg(b.width()).arg(b.height())));
        QCOMPARE(c->spinePath().boundingRect().height(), 0.0);
        const NodeId id = tx.insert(firstLayer(doc, 0), -1, std::move(c));
        tx.commit();
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->findAs<CurveObject>(id)->media(), media);
    }

    void arrowheadsSitOnOpenEnds()
    {
        Style s;
        s.strokeWidth = 1.0;
        s.endArrow = 2; // Dreieck: 5 Einheiten lang
        QPainterPath line;
        line.moveTo(0, 0);
        line.lineTo(50, 0);
        const outline::Stroke stroke = outline::withArrows(line, s);
        // Spitze genau am Ende, Linie unter der Spitze gekürzt, Anfang unverändert
        QVERIFY(std::abs(stroke.heads.boundingRect().right() - 50.0) < 1e-6);
        QVERIFY(std::abs(stroke.heads.boundingRect().width() - 5.0) < 1e-6);
        QVERIFY(std::abs(stroke.line.elementAt(1).x - 45.5) < 1e-6);
        QCOMPARE(stroke.line.elementAt(0).x, 0.0);
        // Geschlossene Pfade bekommen keine Pfeile
        QPainterPath box;
        box.addRect(0, 0, 10, 10);
        QVERIFY(outline::withArrows(box, s).heads.isEmpty());
        // Speichern und Laden
        s.dash = 3;
        s.startArrow = 6;
        QCOMPARE(Style::fromJson(s.toJson()), s);
    }

    void ellipsesStayEllipses()
    {
        EllipseObject e(QSizeF(40, 20));
        QVERIFY(std::abs(e.localPath().boundingRect().width() - 40) < 1e-6);
        // Skalieren ändert Breite und Höhe, die Form bleibt eine Ellipse
        e.applyTransform(xform::scaling(0.5, 2.0, QPointF(0, 0)));
        QVERIFY(std::abs(e.size().width() - 20) < 1e-9 && std::abs(e.size().height() - 40) < 1e-9);
        QVERIFY(e.transform().isIdentity());
        // Kreissegment 0..90° gegen den Uhrzeigersinn: das Viertel oben rechts
        e.setKind(EllipseObject::Kind::Pie);
        e.setAngles(0, 90);
        const QRectF pie = e.localPath().boundingRect();
        QVERIFY2(std::abs(pie.left() - 10) < 1e-6 && std::abs(pie.top()) < 1e-6 && std::abs(pie.bottom() - 20) < 1e-6,
                 qPrintable(QStringLiteral("%1 %2 %3").arg(pie.left()).arg(pie.top()).arg(pie.bottom())));
        // Richtung ändern: die anderen drei Viertel
        e.setClockwise(true);
        QVERIFY(std::abs(e.localPath().boundingRect().left()) < 1e-6);
        // Bogen ist offen
        e.setKind(EllipseObject::Kind::Arc);
        QVERIFY(!CurveObject::fromPath(e.localPath())->subPaths().first().closed);
        // Speichern und Laden
        auto json = serial::toJson(e);
        auto back = serial::fromJson(json, serial::Ids::Keep);
        const auto* loaded = node_cast<EllipseObject>(back.get());
        QVERIFY(loaded && loaded->kind() == EllipseObject::Kind::Arc && loaded->clockwise());
    }

    void polygonsAndStars()
    {
        using K = PolygonObject::Kind;
        auto corners = [](const PolygonObject& p) {
            int n = 0;
            const auto curve = CurveObject::fromPath(p.localPath());
            for (const SubPath& s : curve->subPaths())
                n += int(s.nodes.size());
            return n;
        };
        QCOMPARE(corners(PolygonObject(QSizeF(50, 50), K::Polygon, 6, 0)), 6);
        QCOMPARE(corners(PolygonObject(QSizeF(50, 50), K::Star, 5, 53)), 10);
        // Erste Ecke zeigt nach oben
        const QRectF b = PolygonObject(QSizeF(50, 50), K::Polygon, 5, 0).localPath().boundingRect();
        QVERIFY(std::abs(b.top()) < 1e-9);
        // Komplexer Stern {9/3}: neun Ecken, ein Linienzug
        const PolygonObject complex(QSizeF(50, 50), K::ComplexStar, 9, 2);
        QCOMPARE(corners(complex), 9);
        // {6/2}: zwei Dreiecke (Davidstern)
        QCOMPARE(CurveObject::fromPath(PolygonObject(QSizeF(50, 50), K::ComplexStar, 6, 1).localPath())->subPaths().size(), 2);
        // Schärfe bleibt im gültigen Bereich
        QCOMPARE(PolygonObject(QSizeF(50, 50), K::ComplexStar, 9, 10).sharpness(), 3);
        QCOMPARE(PolygonObject(QSizeF(50, 50), K::Polygon, 1, 0).points(), 3);
        auto back = serial::fromJson(serial::toJson(complex), serial::Ids::Keep);
        const auto* loaded = node_cast<PolygonObject>(back.get());
        QVERIFY(loaded && loaded->kind() == K::ComplexStar && loaded->points() == 9 && loaded->sharpness() == 2);
    }

    void overlappingGlyphContoursFillLikeNonzero()
    {
        // Variable Schriften: Konturen eines Zeichens überlappen (Nonzero). Kurven füllen gerade-ungerade;
        // ohne Vereinigung entstanden Löcher an den Überlappungen
        QPainterPath glyphs;
        glyphs.setFillRule(Qt::WindingFill);
        glyphs.addEllipse(QPointF(0, 0), 20, 20);
        glyphs.addEllipse(QPointF(25, 0), 20, 20);          // überlappt den ersten Kreis
        QPainterPath ring;
        ring.addEllipse(QPointF(100, 0), 20, 20);
        QPainterPath inner;
        inner.addEllipse(QPointF(100, 0), 10, 10);
        glyphs.addPath(ring);
        glyphs.addPath(inner.toReversed());                  // Loch: andersherum, ganz innen
        const QPainterPath before = glyphs;
        QPainterPath odd = before;
        odd.setFillRule(Qt::OddEvenFill);
        QVERIFY(!odd.contains(QPointF(12, 0)));              // vorher: Loch in der Überlappung

        QPainterPath fixed = pathops::withoutOverlaps(glyphs, 0.05);
        fixed.setFillRule(Qt::OddEvenFill);
        QVERIFY(fixed.contains(QPointF(12, 0)));             // Überlappung gefüllt
        QVERIFY(fixed.contains(QPointF(-15, 0)));
        QVERIFY(fixed.contains(QPointF(40, 0)));
        QVERIFY(!fixed.contains(QPointF(12, 25)));
        QVERIFY(fixed.contains(QPointF(115, 0)));            // Ring bleibt Ring
        QVERIFY(!fixed.contains(QPointF(100, 0)));
        QVERIFY(std::abs(fixed.boundingRect().left() + 20) < 0.2);
        QVERIFY(std::abs(fixed.boundingRect().right() - 120) < 0.2);
        // Ohne Überlappung bleibt der Pfad unverändert (gleiche Kurvenpunkte)
        QPainterPath plain;
        plain.addPath(ring);
        plain.addPath(inner.toReversed());
        QCOMPARE(pathops::withoutOverlaps(plain, 0.05).elementCount(), plain.elementCount());
    }

    // Löcher schliessen (Begrenzung, Schneidelinien): alle oder nur schmale
    void holesClosed()
    {
        QPainterPath shape;
        shape.addRect(0, 0, 100, 100);
        shape.addEllipse(QPointF(30, 50), 20, 20);          // breites Loch (Radius 20)
        shape.addRect(70, 20, 0.4, 30);                      // Schlitz 0,4 mm breit
        QPainterPath inner;                                  // Insel im breiten Loch bleibt (gerade Tiefe)
        inner.addEllipse(QPointF(30, 50), 5, 5);
        shape.addPath(inner);
        shape.setFillRule(Qt::OddEvenFill);
        const QPainterPath all = pathops::withoutHoles(shape);
        QVERIFY(all.contains(QPointF(30, 40)));
        QVERIFY(all.contains(QPointF(70.2, 30)));
        QVERIFY(all.contains(QPointF(30, 50)));
        const QPainterPath narrow = pathops::withoutHoles(shape, 1.0);
        QVERIFY(!narrow.contains(QPointF(30, 40)));          // breites Loch bleibt
        QVERIFY(narrow.contains(QPointF(70.2, 30)));         // Schlitz zu
        QVERIFY(narrow.contains(QPointF(30, 50)));           // Insel bleibt
        // Ohne Löcher unverändert
        QPainterPath plain;
        plain.addRect(0, 0, 10, 10);
        QCOMPARE(pathops::withoutHoles(plain).elementCount(), plain.elementCount());
    }

    void overlapMergeKeepsStraightEdges()
    {
        // Wie ein A der variablen Cinzel in mm (30 mm hoch): zwei schräge Beine mit geraden Kanten und
        // Serifenbogen, die sich oben überlappen. Nach dem Vereinigen bleiben Kanten gerade und Ecken an Ort
        auto leg = [](QPointF top, QPointF footL, QPointF footR, double bulge) {
            QPainterPath p;
            p.moveTo(top);
            p.lineTo(footR);
            p.cubicTo(footR + QPointF(bulge, 0), footR + QPointF(bulge, 40), footR + QPointF(bulge * 2, 40));
            p.lineTo(footL + QPointF(-bulge * 2, 40));
            p.cubicTo(footL + QPointF(-bulge, 40), footL + QPointF(-bulge, 0), footL);
            p.closeSubpath();
            return p;
        };
        QPainterPath units;
        units.addPath(leg(QPointF(1000, 0), QPointF(300, 2400), QPointF(700, 2400), 120));
        units.addPath(leg(QPointF(1000, 0), QPointF(1500, 2400), QPointF(1900, 2400), 120).translated(-60, 0));
        QPainterPath glyph = QTransform::fromScale(0.0125, 0.0125).map(units);
        glyph.setFillRule(Qt::WindingFill);
        const QPainterPath fixed = pathops::withoutOverlaps(glyph, 0.002);
        // Abstand in beide Richtungen, gemessen fein abgeflacht (x1000)
        const QTransform fine = QTransform::fromScale(1000, 1000);
        const QList<QPolygonF> original = fine.map(glyph).simplified().toSubpathPolygons();
        const QList<QPolygonF> merged = fine.map(fixed).toSubpathPolygons();
        auto distance = [](const QPointF& a, const QList<QPolygonF>& polys) {
            double best = 1e18;
            for (const QPolygonF& o : polys)
                for (int k = 0; k < o.size(); ++k) {
                    const QPointF u = o[k], v = o[(k + 1) % o.size()], d = v - u;
                    const double len2 = QPointF::dotProduct(d, d);
                    const double t = len2 > 0 ? std::clamp(QPointF::dotProduct(a - u, d) / len2, 0.0, 1.0) : 0.0;
                    best = std::min(best, QLineF(a, u + t * d).length());
                }
            return best / 1000.0; // mm
        };
        double worst = 0;
        for (const QPolygonF& poly : merged)
            for (const QPointF& pt : poly)
                worst = std::max(worst, distance(pt, original));
        for (const QPolygonF& poly : original)
            for (const QPointF& pt : poly)
                worst = std::max(worst, distance(pt, merged));
        QVERIFY2(worst < 0.01, qPrintable(QString::number(worst)));
        // Mitte der geraden Aussenkante des linken Beins liegt exakt auf dem neuen Rand (nicht gebogen)
        const QPointF mid = (QPointF(1000, 0) + QPointF(300, 2400)) * 0.0125 / 2.0;
        QVERIFY2(distance(fine.map(mid), merged) < 0.005, qPrintable(QString::number(distance(fine.map(mid), merged))));
        QPainterPath odd = fixed;
        odd.setFillRule(Qt::OddEvenFill);
        QVERIFY(odd.contains(QPointF(975, 120) * 0.0125)); // Überlappung oben gefüllt
        QPainterPath before = glyph;
        before.setFillRule(Qt::OddEvenFill);
        QVERIFY(!before.contains(QPointF(975, 120) * 0.0125));
    }

    void weldNearTangentShapesStaysClean()
    {
        // Tropfen: Kreis plus Dreieck, dessen Seiten den Kreis (fast) berühren. Qt-Boolesche
        // Operationen lieferten hier Haarspalten oder lange Sporne entlang einer Seite.
        auto coverage = [](const QPainterPath& path, const QRectF& box) {
            QImage img(400, 400, QImage::Format_Grayscale8);
            img.fill(0);
            QPainter p(&img);
            p.setRenderHint(QPainter::Antialiasing);
            p.setTransform(QTransform::fromScale(400 / box.width(), 400 / box.height()) * QTransform::fromTranslate(0, 0));
            p.translate(-box.topLeft());
            p.fillPath(path, Qt::white);
            p.end();
            return img;
        };
        int bad = 0;
        QStringList report;
        for (double radius : {17.0, 40.0}) {
            for (double angle = 50.0; angle <= 64.0; angle += 1.0) {
                for (double inset : {1.0, 0.99, 0.97, 0.95}) {
                    QPainterPath circle;
                    circle.addEllipse(QPointF(0, 0), radius, radius);
                    // Berührpunkte bei ±angle vom Scheitel; Spitze auf der Tangente durch diese Punkte
                    const double a = qDegreesToRadians(angle);
                    const QPointF left(-radius * std::sin(a) * inset, -radius * std::cos(a) * inset);
                    const QPointF right(radius * std::sin(a) * inset, -radius * std::cos(a) * inset);
                    const double apexY = -radius / std::cos(a);
                    QPainterPath tri;
                    tri.moveTo(0, apexY);
                    tri.lineTo(right);
                    tri.lineTo(left);
                    tri.closeSubpath();
                    // Wie Anordnen > Formen > Verschmelzen: Vereinigung, dann Kurven anpassen
                    pathops::Geometry g;
                    g.area = pathops::united(circle, tri);
                    const auto curve = pathops::rebuild(RectangleObject(QSizeF(1, 1)), g, 0.02);
                    QVERIFY(curve);
                    const QPainterPath result = curve->path();
                    QPainterPath both = circle;
                    both.addPath(tri);
                    const QRectF box = both.boundingRect().adjusted(-2, -2, 2, 2);
                    QImage want = coverage(circle, box);
                    {
                        const QImage t = coverage(tri, box);
                        for (int y = 0; y < want.height(); ++y)
                            for (int x = 0; x < want.width(); ++x)
                                want.scanLine(y)[x] = std::max(want.scanLine(y)[x], t.constScanLine(y)[x]);
                    }
                    const QImage got = coverage(result, box);
                    int diff = 0;
                    for (int y = 0; y < want.height(); ++y)
                        for (int x = 0; x < want.width(); ++x)
                            diff += std::abs(int(want.constScanLine(y)[x]) - int(got.constScanLine(y)[x])) > 96;
                    const bool spur = !both.boundingRect().adjusted(-0.05, -0.05, 0.05, 0.05).contains(result.boundingRect());
                    if (diff > 6 || spur) {
                        ++bad;
                        report << QStringLiteral("R%1 %2° %3: diff %4%5").arg(radius).arg(angle).arg(inset).arg(diff).arg(spur ? " Sporn" : "");
                    }
                }
            }
        }
        QVERIFY2(bad == 0, qPrintable(report.join(QStringLiteral("; "))));
    }

    void qrCodeEncodesPayloadsAndRoundTrips()
    {
        // Inhalte, wie Telefone sie lesen
        QCOMPARE(qr::payload(qr::Kind::Url, {{QStringLiteral("url"), QStringLiteral("tangenta.ch")}}),
                 QStringLiteral("https://tangenta.ch"));
        QCOMPARE(qr::payload(qr::Kind::Url, {{QStringLiteral("url"), QStringLiteral("http://a.b/c")}}), QStringLiteral("http://a.b/c"));
        QCOMPARE(qr::payload(qr::Kind::Phone, {{QStringLiteral("number"), QStringLiteral("+41 52 123 45 67")}}),
                 QStringLiteral("tel:+41521234567"));
        QCOMPARE(qr::payload(qr::Kind::Email, {{QStringLiteral("to"), QStringLiteral("info@example.ch")},
                                               {QStringLiteral("subject"), QStringLiteral("Grüsse & mehr")}}),
                 QStringLiteral("mailto:info@example.ch?subject=Gr%C3%BCsse%20%26%20mehr"));
        QCOMPARE(qr::payload(qr::Kind::Wifi, {{QStringLiteral("ssid"), QStringLiteral("Café;Gast")},
                                              {QStringLiteral("password"), QStringLiteral("a:b\\c")},
                                              {QStringLiteral("security"), QStringLiteral("WPA")},
                                              {QStringLiteral("hidden"), QStringLiteral("1")}}),
                 QStringLiteral("WIFI:T:WPA;S:Café\\;Gast;P:a\\:b\\\\c;H:true;;"));
        QCOMPARE(qr::payload(qr::Kind::Wifi, {{QStringLiteral("ssid"), QStringLiteral("Offen")},
                                              {QStringLiteral("password"), QStringLiteral("x")},
                                              {QStringLiteral("security"), QStringLiteral("nopass")}}),
                 QStringLiteral("WIFI:T:nopass;S:Offen;;"));
        const QString card = qr::payload(qr::Kind::Contact, {{QStringLiteral("first"), QStringLiteral("Anna")},
                                                             {QStringLiteral("last"), QStringLiteral("Muster")},
                                                             {QStringLiteral("org"), QStringLiteral("Beispiel AG, Zürich")},
                                                             {QStringLiteral("city"), QStringLiteral("Zürich")}});
        QVERIFY(card.startsWith(QStringLiteral("BEGIN:VCARD\r\nVERSION:3.0\r\nN:Muster;Anna;;;\r\nFN:Anna Muster\r\n")));
        QVERIFY(card.contains(QStringLiteral("ORG:Beispiel AG\\, Zürich\r\n")));
        QVERIFY(card.contains(QStringLiteral("ADR;TYPE=WORK:;;;Zürich;;;")));
        QVERIFY(card.endsWith(QStringLiteral("END:VCARD")));

        // Kodieren: Version 1 = 21 Module; Suchmuster oben links (Ring, heller Ring, Kern)
        const qr::Matrix m = qr::encode(QStringLiteral("HELLO WORLD"), 1);
        QCOMPARE(m.size, 21);
        QCOMPARE(m.version, 1);
        QVERIFY(m.at(0, 0) && m.at(6, 0) && m.at(0, 6) && !m.at(1, 1) && m.at(3, 3) && !m.at(7, 7));
        QVERIFY(m.at(20, 0) && m.at(0, 20) && !m.at(19, 1));
        // Höhere Fehlerkorrektur braucht bei langem Text mehr Module
        const QString longText = QStringLiteral("https://tangenta.ch/de/download/windows?quelle=flyer-2026");
        QVERIFY(qr::encode(longText, 3).size > qr::encode(longText, 0).size);
        QString error;
        QCOMPARE(qr::encode(QString(5000, u'x'), 3, &error).size, 0);
        QVERIFY(!error.isEmpty());

        // Objekt: Fläche samt Ruhezone, Module mit der Füllung
        QrCodeObject code;
        code.setContent(qr::Kind::Url, {{QStringLiteral("url"), QStringLiteral("tangenta.ch")}});
        code.setSize(QSizeF(30, 30));
        code.setQuietZone(4);
        code.setTransform(QTransform::fromTranslate(10, 20));
        QCOMPARE(code.boundingRect(), QRectF(10, 20, 30, 30));
        const QPainterPath modules = code.localPath();
        QVERIFY(!modules.isEmpty());
        const int n = code.matrix().size;
        const double mw = 30.0 / (n + 8);
        // Erstes Modul oben links dunkel, Ruhezone frei
        QVERIFY(modules.contains(QPointF(4.5 * mw, 4.5 * mw)));
        QVERIFY(!modules.contains(QPointF(2 * mw, 2 * mw)));
        QVERIFY(!modules.contains(QPointF(5.5 * mw, 5.5 * mw))); // heller Ring des Suchmusters
        QVERIFY(modules.contains(QPointF(7.5 * mw, 7.5 * mw)));  // Kern
        QVERIFY(code.hitTest(QPointF(11, 21), 0.1, false));       // auch in der Ruhezone
        // Skalieren ändert die Grösse, nicht die Matrix
        code.applyTransform(QTransform::fromScale(2, 2));
        QCOMPARE(code.size(), QSizeF(60, 60));
        QCOMPARE(code.transform().m11(), 1.0);
        // Punkte: gleiche Matrix, andere Form
        code.setShape(QrCodeObject::Shape::Dots);
        const QPainterPath dots = code.localPath();
        const double mw2 = 60.0 / (n + 8);
        QVERIFY(dots.contains(QPointF(4.5 * mw2, 7.5 * mw2)));   // Ring des Suchmusters
        QVERIFY(!dots.contains(QPointF(5.5 * mw2, 7.5 * mw2)));  // heller Ring bleibt frei
        QVERIFY(dots.contains(QPointF(7.5 * mw2, 7.5 * mw2)));   // Kern

        // Speichern und Laden
        code.setContent(qr::Kind::Wifi, {{QStringLiteral("ssid"), QStringLiteral("Gast")}, {QStringLiteral("password"), QStringLiteral("geheim")}});
        code.setErrorCorrection(3);
        code.setBackground(Color(255, 240, 200));
        auto back = serial::fromJson(serial::toJson(code), serial::Ids::Keep);
        const auto* copy = node_cast<QrCodeObject>(back.get());
        QVERIFY(copy);
        QCOMPARE(copy->kind(), qr::Kind::Wifi);
        QCOMPARE(copy->payload(), code.payload());
        QCOMPARE(copy->errorCorrection(), 3);
        QVERIFY(copy->shape() == QrCodeObject::Shape::Dots);
        QCOMPARE(copy->quietZone(), 4);
        QVERIFY(copy->background() == std::optional<Color>(Color(255, 240, 200)));
        QCOMPARE(copy->size(), QSizeF(60, 60));
        // Eigenschaftsleiste: Hintergrund aus, Inhalt
        QrCodeObject bar;
        QVERIFY(bar.setPropertyValue(QStringLiteral("qrBackground"), false));
        QVERIFY(!bar.background());
        QVERIFY(bar.setPropertyValue(QStringLiteral("qrData"), QStringLiteral("example.org")));
        QCOMPARE(bar.payload(), QStringLiteral("https://example.org"));

        // Bilder zum Prüfen mit einem Leser (VEK_QR_DIR)
        const QString dir = qEnvironmentVariable("VEK_QR_DIR");
        if (!dir.isEmpty()) {
            for (int shape = 0; shape < 2; ++shape) {
                QrCodeObject sample;
                sample.setContent(qr::Kind::Url, {{QStringLiteral("url"), QStringLiteral("https://tangenta.ch/?quelle=qr")}});
                sample.setShape(QrCodeObject::Shape(shape));
                sample.setQuietZone(4);
                sample.setSize(QSizeF(400, 400));
                QImage img(400, 400, QImage::Format_RGB32);
                img.fill(Qt::white);
                QPainter p(&img);
                p.setRenderHint(QPainter::Antialiasing);
                p.fillPath(sample.localPath(), Qt::black);
                p.end();
                img.save(dir + QStringLiteral("/qr-%1.png").arg(shape));
            }
        }
    }

    void superClipReadsOldTypeName()
    {
        // Neu gespeichert als "superclip"; Dateien aus 0.85 und älter heissen noch "powerclip"
        QJsonObject json = serial::toJson(SuperClipObject());
        QCOMPARE(json.value(QStringLiteral("type")).toString(), QStringLiteral("superclip"));
        json.insert(QStringLiteral("type"), QStringLiteral("powerclip"));
        auto back = serial::fromJson(json, serial::Ids::Keep);
        QVERIFY(node_cast<SuperClipObject>(back.get()));
    }

    void textObjectsLayOutAndRoundTrip()
    {
        // Grafiktext: kein Umbruch, Ausdehnung wächst mit dem Text
        TextObject title(TextObject::Kind::Artistic);
        title.setPlainText(QStringLiteral("Hier kommt mein Titeltext"), CharFormat{QStringLiteral("Arial"), 24.0});
        const QRectF one = title.frameRect();
        QVERIFY2(one.width() > 60 && one.height() > 6 && one.height() < 15, qPrintable(QStringLiteral("%1 x %2").arg(one.width()).arg(one.height())));
        QVERIFY(!title.localPath().isEmpty());
        QVERIFY(one.contains(title.localPath().boundingRect().adjusted(1, 1, -1, -1)));
        // Skalieren verzerrt den Grafiktext (bleibt in der Matrix)
        title.applyTransform(xform::scaling(2.0, 1.0, QPointF()));
        QVERIFY(std::abs(title.boundingRect().width() - 2 * one.width()) < 1e-6);
        QCOMPARE(title.frameRect(), one);

        // Mengentext bricht an der Rahmenbreite um; breiterer Rahmen = weniger Zeilen
        TextObject para(TextObject::Kind::Paragraph, QSizeF(40, 60));
        para.setPlainText(QStringLiteral("Stand 21.10.2026 abends, nach dem Löschen der 24 Snapshots und der "
                                         "53 internen Snapshots älter als 30 Tage."),
                          CharFormat{QStringLiteral("Arial"), 12.0});
        const double narrowHeight = para.localPath().boundingRect().height();
        para.applyTransform(xform::scaling(3.0, 1.0, QPointF()));
        QVERIFY(std::abs(para.frameSize().width() - 120) < 1e-6); // Skalierung wandert in den Rahmen
        QVERIFY(para.transform().isIdentity());
        QVERIFY(para.localPath().boundingRect().height() < narrowHeight * 0.7);
        QCOMPARE(para.boundingRect(), QRectF(0, 0, 120, 60));

        // Bereich mit eigener Farbe und fett, Speichern und Laden
        TextParagraph p;
        p.runs << TextRun{QStringLiteral("rot "), CharFormat{QStringLiteral("Arial"), 12.0, true, false, false, Color(255, 0, 0)}}
               << TextRun{QStringLiteral("schwarz"), CharFormat{QStringLiteral("Arial"), 12.0}};
        p.align = TextParagraph::Align::Center;
        p.tabs = {20.0, 45.5};
        para.setParagraphs({p, TextParagraph{}});
        QCOMPARE(para.pieces().size(), 2);
        auto back = serial::fromJson(serial::toJson(para), serial::Ids::Keep);
        const auto* loaded = node_cast<TextObject>(back.get());
        QVERIFY(loaded && loaded->kind() == TextObject::Kind::Paragraph);
        QCOMPARE(loaded->paragraphs(), para.paragraphs());
        QCOMPARE(loaded->frameSize(), para.frameSize());

        // Tabulator: Text nach dem Tab beginnt an der Tabulatorposition
        TextObject tabbed(TextObject::Kind::Paragraph, QSizeF(150, 30));
        TextParagraph tp;
        tp.runs << TextRun{QStringLiteral("Name	Wert"), CharFormat{QStringLiteral("Arial"), 12.0}};
        tp.tabs = {60.0};
        tabbed.setParagraphs({tp});
        QVERIFY2(tabbed.localPath().boundingRect().right() > 60.0,
                 qPrintable(QString::number(tabbed.localPath().boundingRect().right())));

        // Silbentrennung nach den deutschen Trennmustern
        const Hyphenator& de = Hyphenator::german();
        QCOMPARE(de.hyphenated(QStringLiteral("Silbentrennung")), QStringLiteral("Sil-ben-tren-nung"));
        QCOMPARE(de.hyphenated(QStringLiteral("Zeichenprogramm")), QStringLiteral("Zei-chen-pro-gramm"));
        QCOMPARE(de.hyphenated(QStringLiteral("ab")), QStringLiteral("ab"));
        // Im schmalen Rahmen trennt der Mengentext lange Wörter; gespeichert wird ohne Trennstriche
        TextObject narrow(TextObject::Kind::Paragraph, QSizeF(30, 60));
        narrow.setPlainText(QStringLiteral("Die Silbentrennung im Zeichenprogramm funktioniert"), CharFormat{QStringLiteral("Arial"), 12.0});
        const QRectF plain = narrow.localPath().boundingRect();
        narrow.setHyphenate(true);
        const QRectF hyphenated = narrow.localPath().boundingRect();
        QVERIFY2(hyphenated != plain, "Silbentrennung ändert den Umbruch");
        QVERIFY(!narrow.plainText().contains(QChar(QChar::SoftHyphen)));
        auto again = serial::fromJson(serial::toJson(narrow), serial::Ids::Keep);
        QVERIFY(node_cast<TextObject>(again.get())->hyphenate());

        // Arbeitskopie (QTextDocument) und zurück verliert nichts
        TextObject copy(TextObject::Kind::Paragraph, QSizeF(120, 60));
        copy.setFromDocument(*para.toDocument());
        QCOMPARE(copy.paragraphs(), para.paragraphs());
        QCOMPARE(copy.plainText(), QStringLiteral("rot schwarz\n"));
    }

    void rampsInterpolate()
    {
        const QRectF b(0, 0, 100, 50);
        Ramp r;
        QVERIFY(!r.isActive());
        QCOMPARE(Ramp::uniform(30).valueAt(QPointF(80, 10), b), 30.0);
        r.type = Ramp::Type::Linear;
        r.from = 10;
        r.to = 90;
        QCOMPARE(r.valueAt(QPointF(0, 25), b), 10.0);
        QCOMPARE(r.valueAt(QPointF(50, 0), b), 50.0);
        QCOMPARE(r.valueAt(QPointF(150, 25), b), 90.0); // ausserhalb: Endwert
        r.type = Ramp::Type::Radial;
        r.start = QPointF(0.5, 0.5);
        QCOMPARE(r.valueAt(QPointF(50, 25), b), 10.0);
        QCOMPARE(r.valueAt(QPointF(75, 25), b), 50.0);
        r.type = Ramp::Type::Conical;
        QCOMPARE(r.valueAt(QPointF(50, 50), b), 30.0); // Viertelkreis im Uhrzeigersinn
        QCOMPARE(Ramp::fromJson(r.toJson()), r);
        QCOMPARE(r.minimum(), 10.0);
        QCOMPARE(r.maximum(), 90.0);

        // Randabfallend: innen der Anfangswert, an allen vier Rändern der Endwert, dazwischen gleichmässig
        Ramp e;
        e.type = Ramp::Type::Edge;
        e.from = 0;
        e.to = 100;
        e.start = QPointF(0.8, 0.8); // innere Ecke: x 80, y 40 -> Auslauf 20 bzw. 10 breit
        e.end = QPointF(1.0, 1.0);
        QCOMPARE(e.valueAt(QPointF(50, 25), b), 0.0);  // Mitte
        QCOMPARE(e.valueAt(QPointF(25, 10), b), 0.0);  // innen, nahe der Ecke
        for (const QPointF& edge : {QPointF(0, 25), QPointF(100, 25), QPointF(50, 0), QPointF(50, 50)})
            QCOMPARE(e.valueAt(edge, b), 100.0);         // jeder der vier Ränder
        QCOMPARE(e.valueAt(QPointF(90, 25), b), 50.0); // halb im Auslauf rechts
        QCOMPARE(e.valueAt(QPointF(50, 5), b), 50.0);  // halb im Auslauf oben
        QCOMPARE(e.valueAt(QPointF(-20, 25), b), 100.0); // ausserhalb: Endwert
        // Ecke rund: diagonal halb hinein ist mehr als halb, aber nicht ganz
        const double corner = e.valueAt(QPointF(90, 45), b);
        QVERIFY2(corner > 60 && corner < 80, qPrintable(QString::number(corner)));
        QVERIFY(e.isGradient());
        QCOMPARE(Ramp::fromJson(e.toJson()), e);
        // In Kurven umwandeln mit randabfallender Unschärfe: innen scharf, Bänder zum Rand hin
        QPainterPath area;
        area.addRect(b);
        Ramp eb = e;
        eb.to = 2.0;
        auto baked = bake::blurToContours({bake::Part{area, Fill::solid(Color(0, 0, 0))}}, eb, QTransform(), b);
        QVERIFY(baked);
        QVERIFY2(baked->childCount() > 4, qPrintable(QString::number(baked->childCount())));
    }

    void blurBakesToContours()
    {
        // Gausskante: halb am Rand, fast nichts weit aussen, fast alles weit innen
        QVERIFY(std::abs(bake::edgeAlpha(0, 2) - 0.5) < 1e-9);
        QVERIFY(bake::edgeAlpha(5, 2) < 0.01 && bake::edgeAlpha(-5, 2) > 0.99);

        QPainterPath rect;
        rect.addRect(QRectF(0, 0, 40, 20));
        const QList<bake::Part> parts{bake::Part{rect, Fill::solid(Color(0, 0, 0))}};
        auto group = bake::blurToContours(parts, Ramp::uniform(2.0), QTransform(), QRectF(0, 0, 40, 20));
        QVERIFY(group);
        QCOMPARE(group->childCount(), bake::kDefaultSteps);
        // Aussen gross und fast durchsichtig, innen klein und deckend
        const auto* outer = node_cast<DrawObject>(group->child(0));
        const auto* inner = node_cast<DrawObject>(group->child(group->childCount() - 1));
        QVERIFY2(std::abs(outer->boundingRect().left() + 5.0) < 0.1, qPrintable(QString::number(outer->boundingRect().left())));
        QVERIFY(outer->transparency().maximum() > 95);
        QVERIFY(!inner->transparency().isActive());
        QVERIFY(std::abs(inner->boundingRect().left() - 5.0) < 0.1);
        // Zusammen ergibt die Schichtung die Gausskante (Mitte jedes Rings)
        double covered = 0.0;
        for (int k = 0; k < group->childCount(); ++k)
            covered = 1.0 - (1.0 - covered) * (1.0 - (100.0 - node_cast<DrawObject>(group->child(k))->transparency().maximum()) / 100.0);
        QVERIFY(std::abs(covered - 1.0) < 1e-9);

        // Verlauf: Bänder, links scharf (eine Kontur), rechts weich (viele)
        Ramp ramp;
        ramp.type = Ramp::Type::Linear;
        ramp.from = 0.0;
        ramp.to = 3.0;
        auto banded = bake::blurToContours(parts, ramp, QTransform(), QRectF(0, 0, 40, 20));
        QVERIFY(banded && banded->childCount() > bake::kDefaultSteps * 2);
        double left = 1e9;
        double right = -1e9;
        for (int k = 0; k < banded->childCount(); ++k) {
            const QRectF b = node_cast<DrawObject>(banded->child(k))->boundingRect();
            left = std::min(left, b.left());
            right = std::max(right, b.right());
        }
        QVERIFY2(left > -1.0 && right > 45.0, qPrintable(QStringLiteral("%1 %2").arg(left).arg(right)));
    }

    // Textlayout: Zeichen- und Zeilenabstand, Abstand vor Absätzen, Einzüge, Spalten, Textumfluss; Speichern
    // Live-Pfadeffekte: jeder Effekt verändert die Form wie erwartet, bleibt nicht-destruktiv und
    // übersteht Speichern/Laden
    // Variable Konturbreite: Breite folgt dem Profil, Spitzen laufen aus, geschlossene Formen als Ring
    // Strichcodes: Prüfziffer, Modulzahl und Aufbau je Art, ungültige Eingaben, Speichern
    void barcodes()
    {
        using namespace barcode;
        QCOMPARE(eanCheckDigit(QStringLiteral("400638133393")), 1);
        QCOMPARE(eanCheckDigit(QStringLiteral("9638507")), 4); // EAN-8 96385074
        Encoded ean = encode(Type::Ean13, QStringLiteral("400638133393"));
        QVERIFY2(ean.ok(), qPrintable(ean.error));
        QCOMPARE(ean.text, QStringLiteral("4006381333931"));
        QCOMPARE(int(ean.modules.size()), 95);
        // Randzeichen 101, Mitte 01010
        QVERIFY(ean.modules[0] && !ean.modules[1] && ean.modules[2]);
        QVERIFY(!ean.modules[45] && ean.modules[46] && !ean.modules[47] && ean.modules[48] && !ean.modules[49]);
        // Erste Ziffer 4 -> Parität LGLLGG: zweite Ziffer 0 mit L-Code 0001101
        const QString first = [&] { QString b; for (int i = 3; i < 10; ++i) b += ean.modules[std::size_t(i)] ? QLatin1Char('1') : QLatin1Char('0'); return b; }();
        QCOMPARE(first, QStringLiteral("0001101"));
        QVERIFY(!encode(Type::Ean13, QStringLiteral("4006381333932")).ok()); // falsche Prüfziffer
        QVERIFY(!encode(Type::Ean13, QStringLiteral("40063A")).ok());
        QCOMPARE(int(encode(Type::Ean8, QStringLiteral("9638507")).modules.size()), 67);
        QCOMPARE(encode(Type::Ean8, QStringLiteral("9638507")).text, QStringLiteral("96385074"));
        QCOMPARE(encode(Type::UpcA, QStringLiteral("03600029145")).text, QStringLiteral("036000291452"));
        // Code 128: 11 Module je Zeichen (Start, Daten, Prüfzeichen) + 13 Stopp
        const Encoded c128 = encode(Type::Code128, QStringLiteral("TANGENTA 1"));
        QVERIFY(c128.ok());
        QCOMPARE(int(c128.modules.size()), 11 * (10 + 2) + 13);
        const Encoded digits = encode(Type::Code128, QStringLiteral("123456"));
        QCOMPARE(int(digits.modules.size()), 11 * (3 + 2) + 13); // Zeichensatz C: zwei Ziffern je Zeichen
        QVERIFY(!encode(Type::Code128, QStringLiteral("Grüsse")).ok());
        // ITF: Start 4 + je Ziffernpaar 2*(3*1+2*3) + Stopp 5
        QCOMPARE(int(encode(Type::Itf, QStringLiteral("1234")).modules.size()), 4 + 2 * 18 + 5);
        // Objekt: Form, Speichern, ungültiger Inhalt zeichnet einen Rahmen
        BarcodeObject code;
        code.setNaturalSize();
        QVERIFY(std::abs(code.size().width() - (95 + 22) * 0.33) < 0.01);
        QVERIFY(code.localPath().toSubpathPolygons().size() > 30);
        code.setContent(Type::Code128, QStringLiteral("ABC-123"));
        QJsonObject json;
        code.writeProperties(json);
        BarcodeObject loaded;
        loaded.readProperties(json);
        QCOMPARE(loaded.type(), Type::Code128);
        QCOMPARE(loaded.data(), QStringLiteral("ABC-123"));
        loaded.setContent(Type::Ean8, QStringLiteral("12"));
        QCOMPARE(loaded.localPath().toSubpathPolygons().size(), 2);
        // Leerer Rahmen, kein schwarzer Block (Video 67); der Grund steht als "barcodeData:problem" bereit
        QVERIFY(!loaded.localPath().contains(QRectF(QPointF(0, 0), loaded.size()).center()));
        loaded.setContent(Type::Ean13, QStringLiteral("4006381333932"));
        QVERIFY(!loaded.localPath().contains(QRectF(QPointF(0, 0), loaded.size()).center()));
        QVERIFY(!loaded.propertyValue(QStringLiteral("barcodeData:problem")).toString().isEmpty());
        loaded.setContent(Type::Ean13, QStringLiteral("4006381333931"));
        QVERIFY(loaded.propertyValue(QStringLiteral("barcodeData:problem")).toString().isEmpty());
    }

    // Mittellinienvektorisierung: dicke Striche werden zu Linien in ihrer Mitte mit passender Breite
    void centerlineTrace()
    {
        QImage img(400, 300, QImage::Format_RGB32);
        img.fill(Qt::white);
        {
            QPainter p(&img);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(QPen(Qt::black, 9, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(40, 150, 200, 150);   // waagrecht
            p.drawLine(120, 60, 120, 240);   // senkrecht, kreuzt
            p.drawEllipse(QPointF(300, 150), 60, 60);
        }
        trace::CenterlineSettings s;
        const trace::Result r = trace::centerline(img, s);
        QCOMPARE(r.shapes.size(), 1);
        const trace::Shape& shape = r.shapes.first();
        QVERIFY2(std::abs(shape.strokeWidth - 9.0) < 2.5, qPrintable(QString::number(shape.strokeWidth)));
        const QPainterPath path = CurveObject::toPainterPath(shape.paths);
        // Linien liegen in der Mitte der Striche
        auto near = [&](const QPointF& p) {
            double best = 1e9;
            for (const QPolygonF& poly : path.toSubpathPolygons())
                for (int i = 1; i < poly.size(); ++i) {
                    const QPointF a = poly[i - 1], d = poly[i] - a;
                    const double len2 = QPointF::dotProduct(d, d);
                    const double t = len2 > 0 ? std::clamp(QPointF::dotProduct(p - a, d) / len2, 0.0, 1.0) : 0.0;
                    best = std::min(best, QLineF(p, a + d * t).length());
                }
            return best;
        };
        QVERIFY(near(QPointF(70, 150)) < 2.0);
        QVERIFY(near(QPointF(120, 200)) < 2.0);
        QVERIFY(near(QPointF(360, 150)) < 2.0);
        QVERIFY(near(QPointF(300, 150)) > 50); // Kreismitte bleibt leer
        // Wenige Teilpfade (Kreuz in Ästen, Kreis als Ring), keine Fransen
        QCOMPARE(shape.paths.size(), 5); // vier Arme des Kreuzes, ein geschlossener Kreis
        QCOMPARE(int(std::count_if(shape.paths.begin(), shape.paths.end(), [](const SubPath& sp) { return sp.closed; })), 1);
        // Ohne Tinte: nichts
        QImage blank(50, 50, QImage::Format_RGB32);
        blank.fill(Qt::white);
        QVERIFY(trace::centerline(blank, s).shapes.isEmpty());
        // Je Linie eigene Breite
        s.uniformWidth = false;
        QVERIFY(trace::centerline(img, s).shapes.size() >= 3);
    }

    void variableOutline()
    {
        QPainterPath line;
        line.moveTo(0, 0);
        line.lineTo(100, 0);
        const QList<QPointF> taper = outline::widthPreset(1); // 0 -> 1.5 -> 0
        const QPainterPath shape = outline::variableStroke(line, taper, 10, false);
        auto thickness = [&](double x) {
            QPainterPath probe;
            probe.addRect(QRectF(x - 0.25, -50, 0.5, 100));
            return shape.intersected(probe).boundingRect().height();
        };
        QVERIFY2(std::abs(thickness(50) - 15) < 0.8, qPrintable(QString::number(thickness(50))));
        QVERIFY(thickness(3) < 2);
        QVERIFY(thickness(97) < 2);
        QVERIFY(thickness(25) > 4 && thickness(25) < 12);
        QCOMPARE(outline::profileAt(taper, 0.5), 1.5);
        // Geschlossener Kreis: Ring, Mitte frei
        QPainterPath circle;
        circle.addEllipse(QPointF(0, 0), 30, 30);
        const QPainterPath ring = outline::variableStroke(circle, outline::widthPreset(4), 4, false);
        QVERIFY(!ring.contains(QPointF(0, 0)));
        QVERIFY(ring.contains(QPointF(30, 0.5)) || ring.contains(QPointF(-30, 0.5)) || ring.contains(QPointF(0, 30)));
        // Stil speichert das Profil
        Style st;
        st.widthProfile = taper;
        QCOMPARE(Style::fromJson(st.toJson()).widthProfile, taper);
        QCOMPARE(outline::widthPresetIndex(taper), 1);
        QCOMPARE(outline::widthPresetIndex({QPointF(0, 1), QPointF(0.3, 2), QPointF(1, 1)}), -1);
    }

    void pathEffects()
    {
        QPainterPath star;
        star.addPolygon(QPolygonF{QPointF(30, 0), QPointF(37, 22), QPointF(60, 22), QPointF(42, 36), QPointF(49, 58), QPointF(30, 45),
                                  QPointF(11, 58), QPointF(18, 36), QPointF(0, 22), QPointF(23, 22), QPointF(30, 0)});
        star.closeSubpath();
        QPainterPath line;
        line.moveTo(0, 30);
        line.cubicTo(20, 0, 40, 60, 60, 30);
        QPainterPath leaf;
        leaf.addEllipse(QRectF(0, 0, 10, 4));
        auto make = [](PathEffect::Type t) {
            PathEffect e;
            e.type = t;
            return e;
        };
        PathEffect rough = make(PathEffect::Type::Roughen);
        rough.amplitude = 1.5;
        PathEffect round = make(PathEffect::Type::RoundCorners);
        round.radius = 4;
        PathEffect bend = make(PathEffect::Type::Bend);
        bend.bend = 60;
        PathEffect pattern = make(PathEffect::Type::PatternAlongPath);
        pattern.pattern = leaf;
        pattern.spacing = 1;
        PathEffect mirror = make(PathEffect::Type::Mirror);
        mirror.center = QPointF(70, 30);
        PathEffect rotate = make(PathEffect::Type::RotateCopies);
        rotate.center = QPointF(30, 70);
        rotate.count = 5;
        const QList<std::pair<PathEffect, QPainterPath>> cases{{rough, star}, {round, star}, {bend, star}, {pattern, line}, {mirror, star}, {rotate, star}};
        if (const QString out = qEnvironmentVariable("VEK_LPE_SHOT"); !out.isEmpty()) {
            QImage img(1500, 1000, QImage::Format_RGB32);
            img.fill(Qt::white);
            QPainter pt(&img);
            pt.setRenderHint(QPainter::Antialiasing);
            for (int i = 0; i < cases.size(); ++i) {
                pt.save();
                pt.translate(30 + (i % 3) * 490, 40 + (i / 3) * 480);
                pt.scale(4.5, 4.5);
                pt.setPen(QPen(QColor(180, 180, 180), 0.3, Qt::DashLine));
                pt.drawPath(cases[i].second);
                pt.setPen(QPen(QColor(20, 60, 160), 0.5));
                pt.setBrush(cases[i].first.type == PathEffect::Type::PatternAlongPath ? QColor(60, 160, 60) : QColor(255, 180, 80, 160));
                pt.drawPath(cases[i].first.apply(cases[i].second));
                pt.restore();
            }
            pt.end();
            img.save(out);
        }
        // Aufrauen: Punkte weichen ab, Rahmen etwa gleich
        const QPainterPath r = rough.apply(star);
        QVERIFY(r != star);
        QVERIFY(std::abs(r.boundingRect().width() - star.boundingRect().width()) < 4);
        QCOMPARE(rough.apply(star), r); // gleicher Startwert: gleiches Ergebnis
        // Abrunden: Spitzen fallen weg, Fläche kleiner
        const QRectF rb = round.apply(star).boundingRect();
        QVERIFY(rb.top() > 0.5 && rb.width() < 60);
        // Biegen: Mitte oben, Enden tiefer (Bogen)
        QPainterPath bar;
        bar.addRect(QRectF(0, 0, 60, 6));
        const QPainterPath bent = bend.apply(bar);
        QVERIFY2(bent.boundingRect().height() > 15, qPrintable(QString::number(bent.boundingRect().height())));
        // Muster entlang Pfad: viele Blätter über die ganze Linie
        const QPainterPath leaves = pattern.apply(line);
        QVERIFY(leaves.toSubpathPolygons().size() >= 6);
        QVERIFY(std::abs(leaves.boundingRect().left() - 0) < 3 && std::abs(leaves.boundingRect().right() - 60) < 3);
        // Spiegeln an x = 70: Kopie rechts bis 140
        QVERIFY(std::abs(mirror.apply(star).boundingRect().right() - 140) < 0.1);
        // Rotationskopien: 5 Teilpfade
        QCOMPARE(rotate.apply(star).toSubpathPolygons().size(), 5);
        // Am Objekt: Pfad mit Effekt, Speichern/Laden, Abschalten
        CurveObject curve(CurveObject::fromPath(star)->subPaths());
        curve.setPathEffects({round, mirror});
        QVERIFY(curve.path().boundingRect().right() > 130 && curve.path().boundingRect().right() <= 140);
        QJsonObject json;
        curve.writeProperties(json);
        CurveObject loaded;
        loaded.readProperties(json);
        QCOMPARE(loaded.pathEffects().size(), 2);
        QCOMPARE(loaded.pathEffects()[1].center, QPointF(70, 30));
        PathEffect patternBack = PathEffect::fromJson(pattern.toJson());
        QCOMPARE(patternBack.pattern.elementCount(), leaf.elementCount());
        QList<PathEffect> off = loaded.pathEffects();
        off[1].enabled = false;
        loaded.setPathEffects(off);
        QVERIFY(loaded.path().boundingRect().right() < 61);
    }

    void textSpacingColumnsWrap()
    {
        const QString words = QStringLiteral("Lorem ipsum dolor sit amet consectetur adipiscing elit sed do eiusmod tempor ");
        auto make = [&](int repeat) {
            auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(80, 60));
            t->setPlainText(words.repeated(repeat), CharFormat(QStringLiteral("Arial"), 10));
            return t;
        };
        auto lineGap = [](const TextObject& t) {
            const QList<QLineF> b = t.baselines();
            return b.size() >= 2 ? b[1].y1() - b[0].y1() : 0.0;
        };
        auto plain = make(2);
        const double gap = lineGap(*plain);
        QVERIFY(gap > 3.0);
        auto spaced = make(2);
        spaced->applyToParagraphs([](TextParagraph& p) { p.lineSpacing = 200; });
        QVERIFY2(std::abs(lineGap(*spaced) - 2 * gap) < 0.2, qPrintable(QStringLiteral("%1 / %2").arg(lineGap(*spaced)).arg(gap)));
        // Einzug links: kein Zeichen links von 10 mm
        auto indented = make(2);
        indented->applyToParagraphs([](TextParagraph& p) { p.indentLeft = 10; });
        QVERIFY(indented->localPath().boundingRect().left() >= 9.9);
        // Zeichenabstand macht die Zeile breiter
        TextObject artistic(TextObject::Kind::Artistic);
        artistic.setPlainText(QStringLiteral("Abstand"), CharFormat(QStringLiteral("Arial"), 20));
        const double narrow = artistic.localPath().boundingRect().width();
        artistic.applyToAll([](CharFormat& f) { f.tracking = 200; });
        QVERIFY(artistic.localPath().boundingRect().width() > narrow * 1.15);
        // Abstand vor dem zweiten Absatz (12 pt = 4,23 mm)
        TextObject two(TextObject::Kind::Paragraph, QSizeF(80, 60));
        two.setPlainText(QStringLiteral("Erster\nZweiter"), CharFormat(QStringLiteral("Arial"), 10));
        const double before = two.baselines()[1].y1();
        two.applyToParagraphs([](TextParagraph& p) { p.spaceBefore = 12; });
        QVERIFY(std::abs(two.baselines()[1].y1() - before - 12 * 25.4 / 72) < 0.1);
        // Zwei Spalten: Text auch in der rechten Hälfte, und beide fangen oben an
        auto columns = make(6);
        columns->setColumns(2, 5);
        const QRectF box = columns->localPath().boundingRect();
        QVERIFY(box.right() > 50 && box.right() <= 80.5);
        bool rightTop = false;
        for (const QPolygonF& poly : columns->localPath().toSubpathPolygons())
            rightTop = rightTop || (poly.boundingRect().left() > 42 && poly.boundingRect().top() < 6);
        QVERIFY(rightTop);
        // Umfluss: kein Zeichen in der Fläche des Hindernisses
        auto wrapped = make(6);
        QPainterPath obstacle;
        obstacle.addRect(QRectF(25, 15, 30, 20));
        wrapped->setWrapObstacles(obstacle);
        QVERIFY(!wrapped->localPath().intersects(QRectF(26, 16, 28, 18)));
        QVERIFY(plain->localPath().boundingRect().height() > 0);
        // Speichern und Laden
        auto saved = make(2);
        saved->setColumns(3, 4);
        saved->applyToParagraphs([](TextParagraph& p) {
            p.lineSpacing = 120;
            p.spaceAfter = 6;
            p.indentFirst = -3;
            p.style = QStringLiteral("Fliesstext");
        });
        saved->applyToAll([](CharFormat& f) {
            f.tracking = 50;
            f.style = QStringLiteral("Betont");
        });
        QJsonObject json;
        saved->writeProperties(json);
        TextObject loaded;
        loaded.readProperties(json);
        QCOMPARE(loaded.columns(), 3);
        QCOMPARE(loaded.columnGutter(), 4.0);
        QCOMPARE(loaded.paragraphs().first().lineSpacing, 120.0);
        QCOMPARE(loaded.paragraphs().first().indentFirst, -3.0);
        QCOMPARE(loaded.paragraphs().first().style, QStringLiteral("Fliesstext"));
        QCOMPARE(loaded.paragraphs().first().runs.first().format.tracking, 50.0);
        QCOMPARE(loaded.paragraphs().first().runs.first().format.style, QStringLiteral("Betont"));
        // Über das QTextDocument (Textwerkzeug) bleibt alles erhalten
        const std::unique_ptr<QTextDocument> doc = saved->toDocument();
        TextObject back(TextObject::Kind::Paragraph, QSizeF(80, 60));
        back.setFromDocument(*doc);
        QCOMPARE(back.paragraphs().first().lineSpacing, 120.0);
        QCOMPARE(back.paragraphs().first().spaceAfter, 6.0);
        QCOMPARE(back.paragraphs().first().runs.first().format.tracking, 50.0);
        QCOMPARE(back.paragraphs().first().runs.first().format.style, QStringLiteral("Betont"));
    }

    // Farbübertragung KI -> Original: bekannte Farbabbildung wird aus einer kleineren Fassung gelernt,
    // Grösse, Transparenz und Farbtiefe bleiben; lokaler Rest übernimmt grossflächige Aufhellung
    void colorTransfer()
    {
        QImage original(300, 200, QImage::Format_ARGB32);
        for (int y = 0; y < 200; ++y)
            for (int x = 0; x < 300; ++x) {
                const int ring = int(std::hypot(x - 150, y - 100)) % 40 < 20 ? 40 : 0;
                original.setPixel(x, y, qRgba(std::min(255, x * 255 / 300 / 2 + 60 + ring), std::min(255, y + 30), 160 - ring, x < 10 ? 128 : 255));
            }
        auto mapped = [](const QImage& in, double lift) {
            QImage out = in.convertToFormat(QImage::Format_ARGB32);
            for (int y = 0; y < out.height(); ++y)
                for (int x = 0; x < out.width(); ++x) {
                    const QRgb c = out.pixel(x, y);
                    const double l = lift * (x < out.width() / 2 ? 1.0 : 0.0);
                    auto f = [l](double v, double gain, double off) { return std::clamp(int(std::lround(255 * std::clamp(v / 255 * gain + off + l, 0.0, 1.0))), 0, 255); };
                    out.setPixel(x, y, qRgba(f(qRed(c), 0.8, 0.12), f(qGreen(c), 1.1, -0.02), f(qBlue(c), 0.7, 0.05), qAlpha(c)));
                }
            return out;
        };
        auto error = [](const QImage& a, const QImage& b, int x0, int x1) {
            double sum = 0;
            int n = 0;
            for (int y = 10; y < a.height() - 10; ++y)
                for (int x = x0; x < x1; ++x) {
                    const QRgb p = a.pixel(x, y), q = b.pixel(x, y);
                    sum += std::abs(qRed(p) - qRed(q)) + std::abs(qGreen(p) - qGreen(q)) + std::abs(qBlue(p) - qBlue(q));
                    n += 3;
                }
            return sum / n;
        };
        const QImage expected = mapped(original, 0.0);
        const QImage small = expected.scaled(150, 100, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        const colortransfer::Result plain = colortransfer::transfer(original, small, 0.0);
        QCOMPARE(plain.image.size(), original.size());
        QCOMPARE(qAlpha(plain.image.pixel(5, 50)), 128);
        QVERIFY2(error(plain.image, expected, 20, 280) < 4.0, qPrintable(QString::number(error(plain.image, expected, 20, 280))));
        QVERIFY(plain.alignment > 0.8);
        // Lokal: linke Hälfte von der KI aufgehellt
        const QImage lifted = mapped(original, 0.15);
        const QImage liftedSmall = lifted.scaled(150, 100, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        const double globalOnly = error(colortransfer::transfer(original, liftedSmall, 0.0).image, lifted, 30, 120);
        const colortransfer::Result local = colortransfer::transfer(original, liftedSmall, 1.0);
        const double withLocal = error(local.image, lifted, 30, 120);
        QVERIFY2(withLocal < globalOnly * 0.6, qPrintable(QStringLiteral("%1 / %2").arg(withLocal).arg(globalOnly)));
        qInfo("Farbübertragung: Übereinstimmung %.2f (lokal aufgehellt %.2f), Abweichung global %.1f, lokal %.1f", plain.alignment, local.alignment, globalOnly, withLocal);
        QVERIFY(local.localUsed > 0.9);
        // Fremdes Bild: keine Übereinstimmung, kein lokaler Rest
        QImage noise(300, 200, QImage::Format_RGB32);
        quint32 seed = 7;
        for (int y = 0; y < 200; ++y)
            for (int x = 0; x < 300; ++x) {
                seed = seed * 1664525u + 1013904223u;
                noise.setPixel(x, y, qRgb(int(seed >> 24), int((seed >> 16) & 255), int((seed >> 8) & 255)));
            }
        const colortransfer::Result foreign = colortransfer::transfer(original, noise, 1.0);
        QVERIFY(foreign.alignment < 0.3);
        QCOMPARE(foreign.localUsed, 0.0);
        // 16 Bit bleiben 16 Bit
        const QImage deep = original.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(colortransfer::transfer(deep, small, 0.5).image.format(), QImage::Format_RGBA64);
        // Probe mit echten Bildern: VEK_TRANSFER=original;ki;ausgabe
        if (const QStringList f = qEnvironmentVariable("VEK_TRANSFER").split(QLatin1Char(';')); f.size() == 3) {
            QElapsedTimer timer;
            timer.start();
            const colortransfer::Result r = colortransfer::transfer(QImage(f[0]), QImage(f[1]), 0.8);
            qInfo("Probe: Übereinstimmung %.2f, lokal %.2f, %lld ms", r.alignment, r.localUsed, timer.elapsed());
            r.image.save(f[2]);
        }
    }

    // Freistellen: Maske anwenden (Kantenhärte, 16 Bit bleibt 16 Bit); mit ONNX Runtime und Modell
    // (VEK_ONNXRUNTIME, VEK_MATTING_MODEL_DIR) auch die echte Maske eines Motivs
    void cutoutSolveUsesAllCores()
    {
        // ROKA 27.11.: Ränder neu zeichnen war langsam. Das Lösungsverfahren lief wegen maxUnknown (100 000) immer auf
        // einem Kern. Gleiches Band einmal auf einem Kern, einmal auf allen: gleiches Ergebnis, schneller.
        QImage photo(1600, 1200, QImage::Format_RGB32);
        quint32 seed = 3;
        for (int y = 0; y < photo.height(); ++y)
            for (int x = 0; x < photo.width(); ++x) {
                seed = seed * 1664525u + 1013904223u;
                const bool inside = std::hypot(x - 800.0, y - 600.0) < 420 + 25 * std::sin(x * 0.05);
                const int n = int(seed >> 27);
                photo.setPixel(x, y, inside ? qRgb(200 + n, 60 + n, 40) : qRgb(40, 90 + n, 180 + n));
            }
        QImage tri(photo.size(), QImage::Format_Grayscale8);
        for (int y = 0; y < tri.height(); ++y) {
            uchar* row = tri.scanLine(y);
            for (int x = 0; x < tri.width(); ++x) {
                const double d = std::hypot(x - 800.0, y - 600.0) - 420;
                row[x] = d < -45 ? uchar(cutout::Foreground) : d > 45 ? uchar(cutout::Background) : uchar(cutout::Unknown);
            }
        }
        cutout::Settings serial;
        serial.parallelFrom = std::numeric_limits<qint64>::max();
        cutout::Settings parallel;
        QElapsedTimer timer;
        timer.start();
        const QImage a = cutout::solveAlpha(photo, tri, QImage(), serial, {});
        const qint64 serialMs = timer.restart();
        const QImage b = cutout::solveAlpha(photo, tri, QImage(), parallel, {});
        const qint64 parallelMs = timer.elapsed();
        qInfo("Kanten: ein Kern %lld ms, alle Kerne (%d) %lld ms", serialMs, QThread::idealThreadCount(), parallelMs);
        int diff = 0;
        for (int y = 0; y < a.height(); ++y)
            for (int x = 0; x < a.width(); ++x)
                diff = std::max(diff, std::abs(int(a.constScanLine(y)[x]) - int(b.constScanLine(y)[x])));
        QVERIFY2(diff <= 2, qPrintable(QString::number(diff)));
        if (QThread::idealThreadCount() >= 4)
            if (!qEnvironmentVariableIsSet("VEK_NO_TIMING")) // Paketbau auf ausgelasteten Maschinen: keine Zeitvergleiche
                QVERIFY2(parallelMs * 3 < serialMs * 2, qPrintable(QStringLiteral("%1 / %2 ms").arg(parallelMs).arg(serialMs)));
    }

    void cutoutAssistant()
    {
        // Füllen: innerhalb des Rings, nicht darüber hinaus; der Bildrand schliesst ab
        QImage marker(100, 80, QImage::Format_Grayscale8);
        marker.fill(0);
        {
            QPainter p(&marker);
            p.setPen(QPen(Qt::white, 6));
            p.drawEllipse(QPointF(50, 40), 25, 25);
            p.drawLine(0, 75, 99, 75); // Linie über die ganze Breite: unten abgeschlossen
        }
        const QImage inside = cutout::floodFill(marker, QPoint(50, 40));
        QCOMPARE(inside.size(), marker.size());
        QCOMPARE(qGray(inside.pixel(50, 40)), 255);
        QCOMPARE(qGray(inside.pixel(5, 5)), 0);
        QVERIFY(cutout::floodFill(marker, QPoint(50, 15)).isNull()); // auf dem Marker
        const QImage below = cutout::floodFill(marker, QPoint(50, 78));
        QCOMPARE(qGray(below.pixel(2, 79)), 255);
        QCOMPARE(qGray(below.pixel(2, 60)), 0);

        // Trimap: Füllung = Motiv, Marker = unbekannt, Pinsel haben Vorrang
        QImage keep(100, 80, QImage::Format_Grayscale8), remove(100, 80, QImage::Format_Grayscale8);
        keep.fill(0);
        remove.fill(0);
        keep.setPixel(5, 5, 255);
        remove.setPixel(50, 40, 255);
        const QImage tri = cutout::trimap(marker, inside, keep, remove);
        QCOMPARE(qGray(tri.pixel(45, 40)), int(cutout::Foreground));
        QCOMPARE(qGray(tri.pixel(25, 40)), int(cutout::Unknown));
        QCOMPARE(qGray(tri.pixel(90, 10)), int(cutout::Background));
        QCOMPARE(qGray(tri.pixel(5, 5)), int(cutout::Foreground));
        QCOMPARE(qGray(tri.pixel(50, 40)), int(cutout::Background));

        // Kanten: Scheibe mit feinen, halbdurchsichtigen "Haaren" vor strukturiertem Hintergrund
        const int W = 360, H = 260;
        QImage gt(W, H, QImage::Format_ARGB32_Premultiplied);
        gt.fill(Qt::transparent);
        {
            QPainter p(&gt);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(Qt::white);
            p.drawEllipse(QPointF(180, 130), 70, 70);
            for (int i = 0; i < 40; ++i) {
                const double t = i * 2 * M_PI / 40;
                p.setPen(QPen(QColor(255, 255, 255, 150), 1.2));
                p.drawLine(QPointF(180 + 66 * std::cos(t), 130 + 66 * std::sin(t)),
                           QPointF(180 + 88 * std::cos(t + 0.08), 130 + 88 * std::sin(t + 0.08)));
            }
        }
        QImage alphaGt(W, H, QImage::Format_Grayscale8);
        QImage photo(W, H, QImage::Format_RGB32);
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                const double a = qAlpha(gt.pixel(x, y)) / 255.0;
                alphaGt.scanLine(y)[x] = uchar(qAlpha(gt.pixel(x, y)));
                // Hintergrund: Blauverlauf mit Wolkenstreifen; Motiv: Orange mit Schattierung
                const double cloud = 0.5 + 0.5 * std::sin(x * 0.07 + std::sin(y * 0.05) * 2.0);
                const QColor bg(int(60 + 120 * cloud), int(120 + 80 * cloud), int(220 + 30 * cloud));
                const QColor fg(int(230 - (y - 60) * 0.3), int(130 - (x - 110) * 0.2), 40);
                photo.setPixel(x, y, qRgb(int(a * fg.red() + (1 - a) * bg.red()), int(a * fg.green() + (1 - a) * bg.green()),
                                          int(a * fg.blue() + (1 - a) * bg.blue())));
            }
        }
        // Benutzer-Trimap: Band ±12 px um die Kante (Haare liegen darin), innen gefüllt
        QImage solid = alphaGt.copy();
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x)
                solid.scanLine(y)[x] = solid.scanLine(y)[x] >= 250 ? 255 : 0;
        const QImage outer = cutout::refineAlpha(solid, 26, 0, 0), inner = cutout::refineAlpha(solid, -8, 0, 0);
        QImage band(W, H, QImage::Format_Grayscale8);
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x)
                band.scanLine(y)[x] = outer.scanLine(y)[x] > 0 && inner.scanLine(y)[x] == 0 ? 255 : 0;
        const QImage filled = cutout::floodFill(band, QPoint(180, 130));
        QVERIFY(!filled.isNull());
        const QImage userTri = cutout::trimap(band, filled);
        auto sad = [&](const QImage& a) {
            double s = 0;
            for (int y = 0; y < H; ++y)
                for (int x = 0; x < W; ++x)
                    s += std::abs(a.constScanLine(y)[x] - alphaGt.constScanLine(y)[x]) / 255.0;
            return s;
        };
        QImage naive = userTri.copy(); // Band halb durchsichtig
        const double base = sad(naive);
        QElapsedTimer t;
        t.start();
        const QImage alpha = cutout::solveAlpha(photo, userTri);
        QVERIFY(!alpha.isNull());
        const double err = sad(alpha);
        qInfo("Freistellungs-Assistent: SAD %.1f (Trimap allein %.1f), %lld ms", err, base, t.elapsed());
        QVERIFY2(err < base * 0.15, qPrintable(QStringLiteral("%1 vs %2").arg(err).arg(base)));
        // verkleinert gerechnet und geführt hochskaliert: kaum schlechter
        cutout::Settings small;
        small.maxUnknown = 8000;
        const double errSmall = sad(cutout::solveAlpha(photo, userTri, {}, small));
        qInfo("  verkleinert: SAD %.1f", errSmall);
        QVERIFY2(errSmall < base * 0.3, qPrintable(QString::number(errSmall)));
        // Pinselstrich: nur der Bereich wird neu gerechnet, der Rest bleibt
        {
            QImage removeLayer(W, H, QImage::Format_Grayscale8);
            removeLayer.fill(0);
            QPainter(&removeLayer).fillRect(QRect(100, 60, 30, 30), Qt::white);
            const QImage tri2 = cutout::trimap(band, filled, {}, removeLayer);
            const QRect changed = cutout::changedBounds(userTri, tri2);
            QVERIFY(QRect(100, 60, 30, 30).contains(changed));
            QElapsedTimer tl;
            tl.start();
            const QImage local = cutout::updateAlpha(photo, tri2, alpha, changed);
            const qint64 localMs = tl.elapsed();
            const QImage full = cutout::solveAlpha(photo, tri2);
            double diff = 0;
            for (int y = 0; y < H; ++y)
                for (int x = 0; x < W; ++x)
                    diff += std::abs(local.constScanLine(y)[x] - full.constScanLine(y)[x]) / 255.0;
            qInfo("  Bereich neu: %lld ms, Abweichung zur ganzen Rechnung %.1f", localMs, diff);
            QCOMPARE(qGray(local.pixel(115, 75)), 0);
            QVERIFY2(diff < 15, qPrintable(QString::number(diff)));
            QVERIFY(cutout::changedBounds(tri2, tri2).isEmpty());
        }
        // Abbruch
        std::atomic_bool cancel{true};
        QVERIFY(cutout::solveAlpha(photo, userTri, {}, {}, {{}, &cancel}).isNull());

        // Farbsaum: Haarpixel bekommen die Motivfarbe statt des Himmelsblaus
        const QImage plain = cutout::compose(photo, alpha, false);
        const QImage clean = cutout::compose(photo, alpha, true);
        QCOMPARE(clean.format(), QImage::Format_ARGB32);
        double bluePlain = 0, blueClean = 0;
        int count = 0;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                const int a = alphaGt.constScanLine(y)[x];
                if (a < 60 || a > 200)
                    continue;
                bluePlain += qBlue(plain.pixel(x, y));
                blueClean += qBlue(clean.pixel(x, y));
                ++count;
            }
        }
        QVERIFY(count > 50);
        qInfo("  Blauanteil an Kanten: %.0f -> %.0f", bluePlain / count, blueClean / count);
        QVERIFY(blueClean < bluePlain * 0.6);
        QCOMPARE(cutout::compose(photo.convertToFormat(QImage::Format_RGBA64), alpha).format(), QImage::Format_RGBA64);

        // Nachbearbeitung: verschieben, weich, hart
        QImage disc(41, 41, QImage::Format_Grayscale8);
        disc.fill(0);
        for (int y = 15; y <= 25; ++y)
            for (int x = 15; x <= 25; ++x)
                disc.scanLine(y)[x] = 255;
        QCOMPARE(qGray(cutout::refineAlpha(disc, 3, 0, 0).pixel(13, 20)), 255);
        QCOMPARE(qGray(cutout::refineAlpha(disc, -3, 0, 0).pixel(16, 20)), 0);
        const int soft = qGray(cutout::refineAlpha(disc, 0, 4, 0).pixel(15, 20));
        QVERIFY(soft > 60 && soft < 230);

        benchCutout();
    }

    void mattingMasksSubject()
    {
        QImage image(64, 32, QImage::Format_RGB32);
        image.fill(qRgb(200, 100, 50));
        QImage mask(64, 32, QImage::Format_Grayscale8);
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 64; ++x)
                mask.setPixel(x, y, qRgb(x * 4, x * 4, x * 4)); // Verlauf 0..252
        const QImage soft = matting::applyMask(image, mask, 0);
        QCOMPARE(qAlpha(soft.pixel(0, 5)), 0);
        QVERIFY(qAbs(qAlpha(soft.pixel(32, 5)) - 128) <= 1);
        QCOMPARE(QColor(soft.pixel(63, 5)).red(), 200); // Farbe bleibt
        const QImage hard = matting::applyMask(image, mask, 100);
        QCOMPARE(qAlpha(hard.pixel(20, 5)), 0);
        QCOMPARE(qAlpha(hard.pixel(44, 5)), 255);
        QImage deep = image.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(matting::applyMask(deep, mask.scaled(16, 8), 0).format(), QImage::Format_RGBA64); // Maske wird skaliert

        QString error;
        if (!matting::runtimeAvailable(&error) || !matting::modelPresent(matting::defaultModel()))
            QSKIP(qPrintable(QStringLiteral("ONNX Runtime oder Modell fehlt: ") + error));
        // Rote Scheibe auf grauem Grund: Mitte Motiv, Ecken Hintergrund
        QImage photo(400, 300, QImage::Format_RGB32);
        photo.fill(qRgb(150, 150, 150));
        {
            QPainter p(&photo);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(220, 30, 30));
            p.drawEllipse(QPointF(200, 150), 90, 90);
        }
        QElapsedTimer t;
        t.start();
        const QImage m = matting::subjectMask(photo, matting::defaultModel(), &error);
        QVERIFY2(!m.isNull(), qPrintable(error));
        qInfo("Freistellen %s: %lld ms", qPrintable(matting::runtimeVersion()), t.elapsed());
        QCOMPARE(m.size(), photo.size());
        QVERIFY2(qGray(m.pixel(200, 150)) > 200, qPrintable(QString::number(qGray(m.pixel(200, 150)))));
        QVERIFY2(qGray(m.pixel(10, 10)) < 40, qPrintable(QString::number(qGray(m.pixel(10, 10)))));
        QVERIFY(qGray(m.pixel(390, 290)) < 40);
    }

    void paragraphTextFollowsBaselineGrid()
    {
        Document doc;
        auto setGrid = [&doc](bool show) {
            Transaction tx(doc, QStringLiteral("Raster"));
            QJsonObject o = doc.masterPage().options();
            o[QStringLiteral("doc/grid/baseline/show")] = show;
            o[QStringLiteral("doc/grid/baseline/top")] = 15.0;
            o[QStringLiteral("doc/grid/baseline/step")] = 5.0;
            o[QStringLiteral("doc/grid/baseline/bottom")] = 15.0;
            tx.modify<Page>(doc.masterPage().id(), [&o](Page& p) { p.setOptions(o); });
            tx.commit();
        };
        auto make = [&doc](double y, double pt, const QSizeF& size) {
            auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, size);
            t->setPlainText(QStringLiteral("Erste Zeile\nZweite Zeile\nDritte Zeile\nVierte Zeile"), CharFormat{QStringLiteral("Arial"), pt});
            t->setTransform(QTransform::fromTranslate(20, y));
            Transaction tx(doc, QStringLiteral("Text"));
            const NodeId id = tx.insert(firstLayer(doc, 0), -1, std::move(t));
            tx.commit();
            return id;
        };
        auto onGrid = [](const QList<QLineF>& lines, double step) {
            QStringList bad;
            for (const QLineF& l : lines) {
                const double k = (l.y1() - 15.0) / step;
                if (std::abs(k - std::round(k)) > 0.002)
                    bad << QString::number(l.y1(), 'f', 3);
            }
            return bad;
        };
        const NodeId small = make(31.3, 10.0, QSizeF(80, 60));  // Zeile ~4 mm < 5 mm: jede Zeile eine Linie
        const NodeId large = make(120.7, 16.0, QSizeF(80, 60)); // Zeile > 5 mm: jede zweite Linie
        QVERIFY(onGrid(doc.findAs<TextObject>(small)->baselines(), 5.0).size() == 4); // ohne Raster: frei

        setGrid(true);
        const QList<QLineF> s = doc.findAs<TextObject>(small)->baselines();
        QCOMPARE(s.size(), 4);
        QVERIFY2(onGrid(s, 5.0).isEmpty(), qPrintable(onGrid(s, 5.0).join(QLatin1Char(' '))));
        for (int i = 1; i < s.size(); ++i)
            QVERIFY(std::abs(s[i].y1() - s[i - 1].y1() - 5.0) < 0.01);
        QVERIFY(s.first().y1() > 31.3 && s.first().y1() < 31.3 + 5.0 + 4.0);
        const QList<QLineF> l = doc.findAs<TextObject>(large)->baselines();
        QVERIFY2(onGrid(l, 5.0).isEmpty(), qPrintable(onGrid(l, 5.0).join(QLatin1Char(' '))));
        for (int i = 1; i < l.size(); ++i)
            QVERIFY(std::abs(l[i].y1() - l[i - 1].y1() - 10.0) < 0.01);

        // Rahmen verschieben: Zeilen rasten neu ein
        {
            Transaction tx(doc, QStringLiteral("Schieben"));
            tx.modify<TextObject>(small, [](TextObject& o) { o.setTransform(QTransform::fromTranslate(20, 33.9)); });
            tx.commit();
        }
        QVERIFY(onGrid(doc.findAs<TextObject>(small)->baselines(), 5.0).isEmpty());

        // Je Rahmen abschaltbar (bleibt beim Speichern erhalten)
        {
            Transaction tx(doc, QStringLiteral("Aus"));
            tx.modify<TextObject>(small, [](TextObject& o) { o.setFollowsBaselineGrid(false); });
            tx.commit();
        }
        const auto* off = doc.findAs<TextObject>(small);
        QVERIFY(!off->followsBaselineGrid() && off->baselineGridLines().isEmpty());
        QVERIFY(!onGrid(off->baselines(), 5.0).isEmpty());
        QJsonObject json;
        off->writeProperties(json);
        QCOMPARE(json.value(QStringLiteral("baselineGrid")).toBool(true), false);

        // Raster ausgeblendet: natürlicher Abstand
        setGrid(false);
        QVERIFY(!onGrid(doc.findAs<TextObject>(large)->baselines(), 5.0).isEmpty());
        QVERIFY(doc.findAs<TextObject>(large)->baselineGridLines().isEmpty());

        // Ausdrücklich eingeschaltet: gilt auch bei ausgeblendetem Raster
        {
            Transaction tx(doc, QStringLiteral("Text am Raster"));
            QJsonObject o = doc.masterPage().options();
            o[QStringLiteral("doc/grid/baseline/text")] = true;
            tx.modify<Page>(doc.masterPage().id(), [&o](Page& p) { p.setOptions(o); });
            tx.commit();
        }
        QVERIFY(onGrid(doc.findAs<TextObject>(large)->baselines(), 5.0).isEmpty());
    }

    void textChainsFlowThroughFrames()
    {
        const QString story = QStringLiteral(
            "Vorgaben vom 26.10.2026, umgesetzt im neuen Rechner. Der alte Rechner bleibt unberuehrt, damit "
            "er reproduzierbar bleibt. Zahlintervalle hoechstens 1, 3, 6, 12 und 24 Monate; 36 Monate "
            "entfallen. Laufzeitrabatt 2, 4, 15 und 20 Prozent, Gesamtdeckel 20 Prozent.");
        Document doc;
        auto a = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(50, 20));
        a->setPlainText(story, CharFormat{QStringLiteral("Arial"), 12.0});
        auto b = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(80, 40));
        b->setTransform(QTransform::fromTranslate(100, 0));
        NodeId ia = 0;
        NodeId ib = 0;
        {
            Transaction tx(doc, QStringLiteral("Text"));
            ia = tx.insert(firstLayer(doc, 0), -1, std::move(a));
            ib = tx.insert(firstLayer(doc, 0), -1, std::move(b));
            tx.commit();
        }
        // Allein: Text läuft über, sichtbar ist nur, was in den Rahmen passt
        const auto* ta = doc.findAs<TextObject>(ia);
        const auto* tb = doc.findAs<TextObject>(ib);
        QVERIFY(ta->overflows());
        QVERIFY2(ta->localPath().boundingRect().bottom() <= 20.5, qPrintable(QString::number(ta->localPath().boundingRect().bottom())));
        QVERIFY(tb->pieces().isEmpty());

        // Verknüpft: der Rest fliesst oben im zweiten, breiteren Rahmen weiter
        {
            Transaction tx(doc, QStringLiteral("Verknüpfen"));
            tx.modify<TextObject>(ia, [ib](TextObject& o) { o.setNextFrame(ib); });
            tx.commit();
        }
        ta = doc.findAs<TextObject>(ia);
        tb = doc.findAs<TextObject>(ib);
        QCOMPARE(ta->chain(), (QList<NodeId>{ia, ib}));
        QVERIFY(tb->isFollower() && tb->chainHead() == ia && !ta->isFollower());
        QVERIFY(!ta->overflows() && !tb->overflows());
        const QRectF inB = tb->localPath().boundingRect();
        QVERIFY2(inB.top() < 4 && inB.bottom() <= 40.5 && inB.right() > 50.5, qPrintable(QStringLiteral("%1 %2 %3").arg(inB.top()).arg(inB.bottom()).arg(inB.right())));

        // Jeder Rahmen hat seinen Teil, zusammen ergibt das den ganzen Text
        auto plain = [](const QList<TextParagraph>& paragraphs) {
            QStringList lines;
            for (const TextParagraph& p : paragraphs) {
                QString line;
                for (const TextRun& r : p.runs)
                    line += r.text;
                lines << line;
            }
            return lines.join(QLatin1Char('\n'));
        };
        const QList<QList<TextParagraph>> parts = ta->paragraphsByFrame();
        QCOMPARE(parts.size(), 2);
        QVERIFY(!plain(parts[0]).isEmpty() && !plain(parts[1]).isEmpty());
        QCOMPARE(plain(parts[0]) + plain(parts[1]), story);

        // Kleinerer Folgerahmen: wieder Überlauf; Rückgängig fliesst zurück
        {
            Transaction tx(doc, QStringLiteral("Grösse"));
            tx.modify<TextObject>(ib, [](TextObject& o) { o.setFrameSize(QSizeF(30, 8)); });
            tx.commit();
        }
        QVERIFY(doc.findAs<TextObject>(ia)->overflows());
        QVERIFY(doc.findAs<TextObject>(ib)->overflows());
        doc.undo();
        QVERIFY(!doc.findAs<TextObject>(ia)->overflows());

        // Speichern behält den Verweis, eine Kopie mit neuen Ids nicht
        ta = doc.findAs<TextObject>(ia);
        auto kept = serial::fromJson(serial::toJson(*ta), serial::Ids::Keep);
        QCOMPARE(node_cast<TextObject>(kept.get())->nextFrame(), ib);
        auto copy = serial::fromJson(serial::toJson(*ta, serial::Ids::Drop), serial::Ids::Drop);
        QCOMPARE(node_cast<TextObject>(copy.get())->nextFrame(), NodeId(0));

        // Verweis aufgehoben: beide wieder einzeln
        doc.undo();
        QVERIFY(doc.findAs<TextObject>(ia)->chain().isEmpty());
        QVERIFY(!doc.findAs<TextObject>(ib)->isFollower());
        QVERIFY(doc.findAs<TextObject>(ib)->pieces().isEmpty());
    }

    void editedPhotoIsStoredQuickly()
    {
        // Ein bearbeitetes Kamerafoto (6000 x 4000, 16 Bit, verrauscht) kommt nach jedem Bildeffekt in den Pool.
        // Vorher stand die Oberfläche dabei rund 17 s (PNG mit voller Kompression, dann wieder gelesen).
        QImage photo(6000, 4000, QImage::Format_RGBA64);
        quint32 seed = 7;
        for (int y = 0; y < photo.height(); ++y) {
            auto* line = reinterpret_cast<QRgba64*>(photo.scanLine(y));
            for (int x = 0; x < photo.width(); ++x) {
                seed = seed * 1664525u + 1013904223u;
                const int n = int(seed >> 24) - 128;
                line[x] = QRgba64::fromRgba64(quint16(std::clamp(x * 10 + n * 40, 0, 65535)),
                                              quint16(std::clamp(y * 15 + n * 40, 0, 65535)), quint16(30000 + n * 40), 65535);
            }
        }
        QElapsedTimer timer;
        timer.start();
        const QString key = imagepool::addImage(photo);
        const qint64 ms = timer.elapsed();
        qInfo("Bearbeitetes Foto 6000 x 4000 in den Bildpool: %lld ms, %lld MB", ms, imagepool::encoded(key).size() / 1000000);
        QVERIFY(!key.isEmpty());
        QCOMPARE(imagepool::image(key), photo);
        QCOMPARE(imagepool::sourceBits(key), 16);
        if (!qEnvironmentVariableIsSet("VEK_NO_TIMING")) // Paketbau auf ausgelasteten Maschinen: keine Zeitgrenzen
            QVERIFY2(ms < 8000, qPrintable(QStringLiteral("%1 ms").arg(ms)));
    }

    void traceDetectsGradients()
    {
        // ROKA 28.11. (wie VectorCraft «Gradients»): ein Farbverlauf wird eine Fläche mit Verlaufsfüllung statt
        // vieler Farbstufen; eine flache Fläche daneben bleibt flach
        // links ein waagrechter Verlauf rot -> blau (leicht verrauscht), rechts eine flache grüne Fläche
        QImage photo(300, 200, QImage::Format_RGB32);
        quint32 seed = 11;
        for (int y = 0; y < photo.height(); ++y)
            for (int x = 0; x < photo.width(); ++x) {
                seed = seed * 1664525u + 1013904223u;
                const int n = int(seed >> 24) % 7 - 3;
                if (x < 200) {
                    const double t = x / 199.0;
                    photo.setPixel(x, y, qRgb(std::clamp(int(220 - 180 * t) + n, 0, 255), std::clamp(40 + n, 0, 255),
                                              std::clamp(int(40 + 180 * t) + n, 0, 255)));
                } else {
                    photo.setPixel(x, y, qRgb(std::clamp(40 + n, 0, 255), std::clamp(170 + n, 0, 255), std::clamp(60 + n, 0, 255)));
                }
            }
        trace::Settings settings = trace::presetSettings(trace::Preset::Clipart);
        settings.colors = 8;
        const trace::Result stepped = trace::run(photo, settings);
        settings.gradients = true;
        const trace::Result smooth = trace::run(photo, settings);
        const trace::Shape* gradient = nullptr;
        int flatGreen = 0;
        for (const trace::Shape& s : smooth.shapes) {
            if (s.gradient && (!gradient || s.area > gradient->area))
                gradient = &s;
            if (!s.gradient && s.color.green() > 140 && s.color.red() < 90)
                ++flatGreen;
        }
        QVERIFY2(gradient, qPrintable(QStringLiteral("%1 Formen, keine mit Verlauf").arg(smooth.shapes.size())));
        // rot links, blau rechts (oder umgekehrt), Richtung waagrecht
        const trace::LinearGradient& g = *gradient->gradient;
        const QColor left = g.start.x() < g.end.x() ? g.from : g.to, right = g.start.x() < g.end.x() ? g.to : g.from;
        const QString info = QStringLiteral("links %1, rechts %2, %3,%4 -> %5,%6").arg(left.name(), right.name())
                                 .arg(g.start.x()).arg(g.start.y()).arg(g.end.x()).arg(g.end.y());
        QVERIFY2(left.red() > 170 && left.blue() < 100 && right.blue() > 170 && right.red() < 100, qPrintable(info));
        QVERIFY2(std::abs(g.end.x() - g.start.x()) > 4 * std::abs(g.end.y() - g.start.y()), qPrintable(info));
        QVERIFY2(gradient->area > 0.8 * 200 * 200, qPrintable(QString::number(gradient->area)));
        QCOMPARE(flatGreen, 1);
        // Ohne «Verläufe erkennen» viele Stufen, mit deutlich weniger Formen
        QVERIFY2(smooth.shapes.size() < stepped.shapes.size(),
                 qPrintable(QStringLiteral("%1 mit, %2 ohne").arg(smooth.shapes.size()).arg(stepped.shapes.size())));
        for (const trace::Shape& s : stepped.shapes)
            QVERIFY(!s.gradient);

        // Weisse Schrift auf einem Verlaufsband bleibt Schrift (Video 65: der Verlauf kroch über die Kantenpixel in die
        // Buchstaben, bis nur noch «RU» übrig war)
        QImage band(320, 120, QImage::Format_RGB32);
        {
            QPainter p(&band);
            QLinearGradient blue(0, 0, 320, 0);
            blue.setColorAt(0, QColor(90, 150, 230));
            blue.setColorAt(1, QColor(20, 50, 140));
            p.fillRect(band.rect(), blue);
            p.setRenderHint(QPainter::Antialiasing);
            p.setBrush(Qt::white);
            p.setPen(Qt::NoPen);
            for (int i = 0; i < 4; ++i)
                p.drawRoundedRect(QRectF(30 + i * 70, 35, 34, 50), 6, 6);
        }
        trace::Settings logo = trace::presetSettings(trace::Preset::Logo);
        logo.gradients = true;
        const trace::Result letters = trace::run(band, logo);
        double whiteArea = 0;
        bool bandGradient = false;
        for (const trace::Shape& s : letters.shapes) {
            if (!s.gradient && s.color.red() > 220 && s.color.green() > 220 && s.color.blue() > 220)
                whiteArea += s.area;
            bandGradient = bandGradient || (s.gradient && s.area > 0.5 * 320 * 120);
        }
        QVERIFY2(whiteArea > 0.8 * 4 * 34 * 50, qPrintable(QStringLiteral("weiss %1 von %2").arg(whiteArea).arg(4 * 34 * 50)));
        QVERIFY(bandGradient);
    }

    // Punkte (Video 65): der Punkt im «!» bleibt bei Umriss (Strichgrafik, Hintergrund entfernt) und bei der
    // Mittellinie erhalten; ein kleinerer Staubkrümel nicht
    void traceKeepsDots()
    {
        QImage img(1000, 667, QImage::Format_RGB32);
        img.fill(QColor(232, 230, 226));
        {
            QPainter p(&img);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(QPen(QColor(60, 60, 60), 4, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(100, 600, 300, 560); // Schreibschrift-Striche
            p.drawLine(320, 640, 420, 570);
            p.drawEllipse(QPointF(550, 600), 30, 40);
            p.drawLine(800, 560, 800, 640); // «!»
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(60, 60, 60));
            p.drawEllipse(QPointF(800, 660), 3.2, 3.2); // Punkt, etwas dicker als der Strich
            p.drawRect(QRectF(300, 300, 2, 2));       // Staub
        }
        auto covers = [](const trace::Result& r, const QPointF& at, double tolerance) {
            for (const trace::Shape& shape : r.shapes) {
                const QPainterPath path = CurveObject::toPainterPath(shape.paths);
                if (shape.strokeWidth <= 0 && path.contains(at))
                    return true;
                if (shape.strokeWidth > 0)
                    for (const QPolygonF& poly : path.toSubpathPolygons())
                        if (QLineF(poly.boundingRect().center(), at).length() < tolerance)
                            return true;
            }
            return false;
        };
        trace::Settings outline = trace::presetSettings(trace::Preset::LineArt);
        outline.removeBackground = true;
        outline.detail = 69;
        const trace::Result filled = trace::traceImage(img, outline);
        QVERIFY(covers(filled, QPointF(800, 600), 0)); // Strich
        QVERIFY2(covers(filled, QPointF(800, 660), 0), qPrintable(QStringLiteral("%1 Formen").arg(filled.shapes.size())));
        QVERIFY(!covers(filled, QPointF(301, 301), 0));
        trace::Settings centre = outline;
        centre.kind = trace::Kind::Centerline;
        centre.detail = 100;
        const trace::Result lines = trace::traceImage(img, centre);
        QVERIFY2(covers(lines, QPointF(800, 660), 2.5), qPrintable(QStringLiteral("%1 Formen").arg(lines.shapes.size())));
        QVERIFY(!covers(lines, QPointF(301, 301), 2.5));
    }

    // Kleine Schrift (F2, Video 65): dünne dunkelblaue Buchstaben unter einem Kreis mit Türkis-Blau-Verlauf bekommen
    // die Farbe ihres Kerns, nicht die des Kreises. Mit VEK_TRACE_LOGO ein eigenes Logo (Video-65-Logo)
    void traceSmallTextColor()
    {
        QImage logo;
        QRect textArea;
        if (const QString file = qEnvironmentVariable("VEK_TRACE_LOGO"); !file.isEmpty()) {
            logo = QImage(file);
            textArea = QRect(40, int(logo.height() * 0.88), logo.width() - 80, int(logo.height() * 0.1));
        } else {
            logo = QImage(300, 350, QImage::Format_RGB32);
            logo.fill(Qt::white);
            QPainter p(&logo);
            p.setRenderHint(QPainter::Antialiasing);
            QLinearGradient g(60, 20, 240, 220);
            g.setColorAt(0, QColor(60, 190, 160));
            g.setColorAt(1, QColor(40, 80, 170));
            p.setBrush(g);
            p.setPen(Qt::NoPen);
            p.drawEllipse(QRectF(55, 15, 190, 190));
            p.setRenderHint(QPainter::TextAntialiasing);
            QFont f(QStringLiteral("Arial"));
            f.setPixelSize(11);
            f.setLetterSpacing(QFont::AbsoluteSpacing, 3);
            p.setFont(f);
            p.setPen(QColor(25, 40, 80));
            p.drawText(QRect(0, 300, 300, 30), Qt::AlignCenter, QStringLiteral("VELOWERKSTATT"));
            textArea = QRect(20, 300, 260, 30);
        }
        trace::Settings settings = trace::presetSettings(trace::Preset::Logo);
        settings.colors = std::max(settings.colors, 6);
        const trace::Result result = trace::traceImage(logo, settings);
        int letters = 0, wrong = 0;
        QStringList colors;
        for (const trace::Shape& shape : result.shapes)
            for (const SubPath& sp : shape.paths) {
            QRectF box;
            for (const CurveNode& node : sp.nodes)
                box = box.isNull() ? QRectF(node.point, QSizeF(0.01, 0.01)) : box.united(QRectF(node.point, QSizeF(0.01, 0.01)));
            if (!textArea.contains(box.center().toPoint()) || box.width() > 40 || shape.color.lightness() > 230)
                continue;
            ++letters;
            colors << shape.color.name();
            // dunkel und eher grau-blau, nicht Türkis oder helles Blau
            if (shape.color.lightness() > 110 || shape.color.green() > shape.color.red() + 60)
                ++wrong;
        }
        QVERIFY2(letters >= 5, qPrintable(QString::number(letters)));
        QVERIFY2(wrong == 0, qPrintable(colors.join(QLatin1Char(' '))));
    }

    void traceKinds()
    {
        // Mittellinie und Konturlinien in SuperTrace: Striche statt Flächen
        QImage drawing(240, 160, QImage::Format_RGB32);
        drawing.fill(Qt::white);
        {
            QPainter p(&drawing);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(QPen(Qt::black, 4));
            p.drawLine(20, 30, 220, 30);
            p.drawLine(20, 30, 120, 140);
            p.drawEllipse(QPointF(170, 100), 35, 35);
        }
        trace::Settings settings = trace::presetSettings(trace::Preset::LineArt);
        settings.kind = trace::Kind::Centerline;
        const trace::Result lines = trace::traceImage(drawing, settings);
        QVERIFY(!lines.shapes.isEmpty());
        for (const trace::Shape& s : lines.shapes)
            QVERIFY2(s.strokeWidth > 1.0 && s.strokeWidth < 10.0, qPrintable(QString::number(s.strokeWidth)));
        settings.kind = trace::Kind::Contours;
        const trace::Result contours = trace::traceImage(drawing, settings);
        QVERIFY(!contours.shapes.isEmpty());
        for (const trace::Shape& s : contours.shapes) {
            QVERIFY(s.strokeWidth > 0.0);
            QVERIFY(!s.gradient);
        }
        settings.kind = trace::Kind::Outline;
        for (const trace::Shape& s : trace::traceImage(drawing, settings).shapes)
            QCOMPARE(s.strokeWidth, 0.0);
        // Konturlinien mit «Verläufe erkennen»: keine Linien an den Farbstufen eines Verlaufs (Video 65)
        QImage band(300, 120, QImage::Format_RGB32);
        {
            QPainter p(&band);
            QLinearGradient blue(0, 0, 300, 0);
            blue.setColorAt(0, QColor(90, 150, 230));
            blue.setColorAt(1, QColor(20, 50, 140));
            p.fillRect(band.rect(), blue);
        }
        trace::Settings contour = trace::presetSettings(trace::Preset::Logo);
        contour.kind = trace::Kind::Contours;
        const qsizetype stepped = trace::traceImage(band, contour).shapes.size();
        contour.gradients = true;
        const trace::Result smooth = trace::traceImage(band, contour);
        QVERIFY2(smooth.shapes.size() == 1 && stepped > 1, qPrintable(QStringLiteral("%1 mit, %2 ohne").arg(smooth.shapes.size()).arg(stepped)));
        QVERIFY(!smooth.shapes.first().gradient);
    }

    void traceOfNoisyPhotoIsQuick()
    {
        // Prüffoto des Prüfstands (600 x 450, Farbverläufe, Graukeil, Rauschen +-12): SuperTrace «Bild hoher
        // Qualität» stand beim Verstellen von «Detail» über 25 s (Prüfstand 27.11., Stapel in removeSpecklesOnce)
        QImage photo(600, 450, QImage::Format_RGB32);
        quint32 seed = 7;
        for (int y = 0; y < photo.height(); ++y) {
            for (int x = 0; x < photo.width(); ++x) {
                QColor c = y > photo.height() - 60
                               ? QColor::fromRgb(30 + 195 * x / photo.width(), 30 + 195 * x / photo.width(), 30 + 195 * x / photo.width())
                               : QColor::fromHsvF(float(x) / photo.width(), .35f + .3f * y / photo.height(), .3f + .55f * (1.f - float(y) / photo.height()));
                seed = seed * 1664525u + 1013904223u;
                const int n = int(seed >> 24) % 25 - 12;
                photo.setPixel(x, y, qRgb(std::clamp(c.red() + n, 0, 255), std::clamp(c.green() + n, 0, 255), std::clamp(c.blue() + n, 0, 255)));
            }
        }
        trace::Settings settings = trace::presetSettings(trace::Preset::HighQuality);
        qint64 worst = 0;
        for (int detail : {0, 20, 40, 55, 70, 85, 100}) {
            settings.detail = detail;
            QElapsedTimer timer;
            timer.start();
            const trace::Result r = trace::run(photo, settings);
            const qint64 ms = timer.elapsed();
            qInfo("Bild hoher Qualität, Detail %d: %lld ms, %lld Formen", detail, ms, qint64(r.shapes.size()));
            worst = std::max(worst, ms);
        }
        if (!qEnvironmentVariableIsSet("VEK_NO_TIMING")) // Paketbau auf ausgelasteten Maschinen: keine Zeitgrenzen
            QVERIFY2(worst < 5000, qPrintable(QStringLiteral("%1 ms").arg(worst)));
    }

    void imagePoolEvictsAndSpills()
    {
        // ROKA 27.11.: über 2 GB mit einem Foto. Dekodierte Bilder sind jetzt ein begrenzter Zwischenspeicher, Dateien
        // alter Stände liegen auf der Platte. Mit winzigen Grenzen muss trotzdem jedes Bild genau zurückkommen.
        imagepool::setLimits(1, 1, 0);
        auto restore = qScopeGuard([] { imagepool::setLimits(-1, -1, -1); });
        QList<QString> keys;
        QList<QImage> expected;
        for (int i = 0; i < 3; ++i) {
            QImage deep(300, 200, QImage::Format_RGBA64); // 16 Bit, wie nach einem Effekt auf einem Rohfoto
            for (int y = 0; y < deep.height(); ++y) {
                auto* line = reinterpret_cast<QRgba64*>(deep.scanLine(y));
                for (int x = 0; x < deep.width(); ++x)
                    line[x] = QRgba64::fromRgba64(quint16(x * 211 + i * 977), quint16(y * 317), quint16((x * y + i) % 65536), 65535);
            }
            keys << imagepool::addImage(deep);
            expected << deep;
            QCOMPARE(imagepool::sourceBits(keys.last()), 16);
        }
        QImage opaque(300, 200, QImage::Format_RGB32); // JPEG-artig
        for (int y = 0; y < opaque.height(); ++y)
            for (int x = 0; x < opaque.width(); ++x)
                opaque.setPixel(x, y, qRgb(x % 256, y % 256, (x + y) % 256));
        keys << imagepool::addImage(opaque);
        expected << opaque.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(imagepool::sourceBits(keys.last()), 8);
        QImage alpha(300, 200, QImage::Format_ARGB32); // freigestellt, weiche Kante
        for (int y = 0; y < alpha.height(); ++y)
            for (int x = 0; x < alpha.width(); ++x)
                alpha.setPixel(x, y, qRgba(200, x % 256, 40, (x * 255) / 299));
        keys << imagepool::addImage(alpha);
        expected << alpha.convertToFormat(QImage::Format_RGBA64);
        // Effekt auf einem 8-Bit-Foto (Ergebnis in 16 Bit gerechnet) bleibt 8 Bit
        const QString effect = imagepool::addImage(opaque.convertToFormat(QImage::Format_RGBA64), 8);
        QCOMPARE(imagepool::sourceBits(effect), 8);
        QCOMPARE(effect, keys[3]); // gleiche Pixel, gleiche Datei

        const imagepool::Stats stats = imagepool::stats();
        qInfo("Pool: %d Einträge, %d ausgelagert, %lld KB dekodiert, %lld KB Dateien im Speicher", stats.entries, stats.spilled,
              stats.decodedBytes / 1024, stats.encodedBytes / 1024);
        QVERIFY(stats.spilled >= 4);
        QVERIFY2(stats.decodedBytes <= 300 * 200 * 8 * 2, qPrintable(QString::number(stats.decodedBytes)));
        for (int i = 0; i < keys.size(); ++i) {
            QCOMPARE(imagepool::image(keys[i]), expected[i]); // aus der ausgelagerten Datei
            QCOMPARE(imagepool::size(keys[i]), QSize(300, 200));
            QVERIFY(!imagepool::displayImage(keys[i]).isNull());
            QVERIFY(!imagepool::encoded(keys[i]).isEmpty());
        }
        // Deckendes 8-Bit-Bild: Anzeige und Bild teilen sich den Speicher
        imagepool::setLimits(-1, -1, -1);
        const QImage shown = imagepool::displayImage(keys[3]);
        QCOMPARE(shown.format(), QImage::Format_ARGB32_Premultiplied);
        QCOMPARE(shown.pixel(17, 23), opaque.pixel(17, 23));

        // Am Bildschirm nur so gross wie nötig (ROKA 27.11.): Halbierungsstufen, mindestens die gezeigte Grösse
        QCOMPARE(imagepool::displayImage(keys[3], QSize(75, 50)).size(), QSize(75, 50));
        QCOMPARE(imagepool::displayImage(keys[3], QSize(76, 50)).size(), QSize(150, 100));
        QCOMPARE(imagepool::displayImage(keys[3], QSize(300, 200)).size(), QSize(300, 200));
        QCOMPARE(imagepool::displayImage(keys[0], QSize(150, 100)).size(), QSize(150, 100)); // 16 Bit, gerastert
        QCOMPARE(imagepool::displayImage(keys[4], QSize(150, 100)).format(), QImage::Format_ARGB32_Premultiplied);
        // Volles Bild ungebraucht (Ruhezeit 0): verworfen, kommt beim nächsten Gebrauch genau zurück
        imagepool::setLimits(-1, -1, -1, 0);
        QCOMPARE(imagepool::displayImage(keys[3], QSize(75, 50)).size(), QSize(75, 50));
        for (int i = 0; i < keys.size(); ++i)
            QCOMPARE(imagepool::image(keys[i]), expected[i]);
        imagepool::setLimits(-1, -1, -1, -1);
    }

    void imagePoolReadsHugeImagesAgain()
    {
        // Prüfstand 27.11.: nach «Bitmap neu aufbauen» auf 1533 dpi (9600 x 7200, 276 MB) wirkte kein Effekt mehr: das
        // verworfene Bild liess sich wegen Qts Lesegrenze (256 MB) nicht wieder lesen
        QImage huge(9600, 7200, QImage::Format_RGB32);
        huge.fill(qRgb(90, 160, 140));
        huge.setPixel(9599, 7199, qRgb(1, 2, 3));
        const QString key = imagepool::addImage(huge);
        imagepool::setLimits(0, 0, 0, 0); // alles im Speicher verwerfen
        imagepool::setLimits(-1, -1, -1, -1);
        const QImage again = imagepool::image(key);
        QVERIFY2(!again.isNull(), "grosses Bild nicht wieder gelesen");
        QCOMPARE(again.size(), QSize(9600, 7200));
        QCOMPARE(QColor(again.pixel(9599, 7199)), QColor(1, 2, 3));
        // Gegenprobe: mit Qts Vorgabe (256 MB) scheitert genau dieses Lesen
        QImageReader::setAllocationLimit(256);
        imagepool::setLimits(0, 0, 0, 0);
        imagepool::setLimits(-1, -1, -1, -1);
        QVERIFY(imagepool::image(key).isNull());
        QImageReader::setAllocationLimit(4096);
        QVERIFY(!imagepool::image(key).isNull());
    }

    void imagePoolOpensLazily()
    {
        // ROKA 27.11.: Kalender mit 52 Seiten. Beim Öffnen nur den Dateikopf lesen, dekodiert wird beim ersten Gebrauch
        QImage photo(640, 480, QImage::Format_RGB32);
        for (int y = 0; y < photo.height(); ++y)
            for (int x = 0; x < photo.width(); ++x)
                photo.setPixel(x, y, qRgb(x % 256, (y * 3) % 256, 90));
        QByteArray jpg;
        QBuffer buffer(&jpg);
        buffer.open(QIODevice::WriteOnly);
        QVERIFY(photo.save(&buffer, "JPG", 90));
        const qint64 before = imagepool::stats().decodedBytes;
        const QString key = imagepool::add(jpg, false);
        QVERIFY(!key.isEmpty());
        QVERIFY(imagepool::stats().decodedBytes <= before); // nichts dekodiert
        QCOMPARE(imagepool::size(key), QSize(640, 480));
        QCOMPARE(imagepool::sourceBits(key), 8);
        QCOMPARE(imagepool::suffix(key), QStringLiteral("jpg"));
        QCOMPARE(imagepool::displayImage(key, QSize(160, 120)).size(), QSize(160, 120));
        const QImage decoded = imagepool::image(key);
        QCOMPARE(decoded.size(), QSize(640, 480));
        QCOMPARE(decoded.format(), QImage::Format_RGBA64);
        QCOMPARE(imagepool::add(jpg), key);
        QVERIFY(imagepool::dotsPerMeterX(key) > 0); // nach dem Dekodieren bekannt
    }

    void imagePoolTilesAndDiskCache()
    {
        // ROKA 27.11.: grosse Stufen in Kacheln wie Online-Karten; Stufen und Kacheln auch auf der Platte, damit eine
        // Seite beim Zurückblättern (oder am nächsten Tag) ohne neues Dekodieren kommt
        QImage big(3000, 1100, QImage::Format_RGB32);
        for (int y = 0; y < big.height(); ++y)
            for (int x = 0; x < big.width(); ++x)
                big.setPixel(x, y, qRgb((x * 7) % 256, (y * 13) % 256, (x + y) % 256));
        const QString key = imagepool::addImage(big);
        QCOMPARE(imagepool::levelFor(key, QSize(700, 250)), 2);
        QCOMPARE(imagepool::levelSize(key, 2), QSize(750, 275));
        QCOMPARE(imagepool::levelFor(key, QSize(3000, 1100)), 0);

        const imagepool::Tile t = imagepool::tile(key, 0, 1, 0);
        QCOMPARE(t.area, QRect(512, 0, 512, 512));
        QCOMPARE(t.image.size(), QSize(514, 513)); // ringsum ein Nachbarpunkt, oben am Rand keiner
        QCOMPARE(t.source, QRect(1, 0, 512, 512));
        QCOMPARE(t.image.pixel(t.source.topLeft()), big.pixel(512, 0));
        QCOMPARE(t.image.pixel(0, 0), big.pixel(511, 0)); // Nachbar links
        const imagepool::Tile last = imagepool::tile(key, 0, 5, 2);
        QCOMPARE(last.area, QRect(2560, 1024, 440, 76));
        QCOMPARE(last.image.size(), QSize(441, 77));
        QCOMPARE(last.image.pixel(last.source.bottomRight()), big.pixel(2999, 1099));
        QVERIFY(imagepool::tile(key, 0, 6, 0).image.isNull());
        const QImage level2 = imagepool::displayImage(key, QSize(700, 250));
        QCOMPARE(level2.size(), QSize(750, 275));

        // Hintergrund fertig schreiben lassen, alles im Speicher verwerfen: Kachel und Stufe kommen von der Platte
        QThreadPool::globalInstance()->waitForDone();
        imagepool::setLimits(0, 0, 0, 0);
        auto restore = qScopeGuard([] { imagepool::setLimits(-1, -1, -1, -1); });
        const imagepool::Stats before = imagepool::stats();
        QCOMPARE(before.tileBytes, qint64(0));
        const imagepool::Tile again = imagepool::tile(key, 0, 1, 0);
        QCOMPARE(again.image, t.image);
        QCOMPARE(imagepool::displayImage(key, QSize(700, 250)), level2);
        const imagepool::Stats after = imagepool::stats();
        qInfo("Platte: %d Treffer, %d Mal dekodiert", after.diskHits - before.diskHits, after.decodes - before.decodes);
        QCOMPARE(after.decodes, before.decodes);
        QVERIFY(after.diskHits >= before.diskHits + 2);
    }

    void correctionsChangeTheTestPhoto()
    {
        // Prüfstand 27.11.: «Selektive Farbe», «Farben ersetzen», «Abstufen» sahen auf dem Prüffoto unverändert aus.
        // Wie stark ändern sie es mit den Werten, die der Prüfstand einstellt? (Anteil der Bildpunkte, die sich in
        // einem Kanal um mehr als 12 Stufen ändern, wie farbe_veraendert im Prüfstand)
        using namespace adjust;
        QImage photo(600, 450, QImage::Format_RGB32);
        quint32 seed = 7;
        for (int y = 0; y < photo.height(); ++y) {
            for (int x = 0; x < photo.width(); ++x) {
                QColor c = y > photo.height() - 60
                               ? QColor::fromRgb(30 + 195 * x / photo.width(), 30 + 195 * x / photo.width(), 30 + 195 * x / photo.width())
                               : QColor::fromHsvF(float(x) / photo.width(), .35f + .3f * y / photo.height(), .3f + .55f * (1.f - float(y) / photo.height()));
                seed = seed * 1664525u + 1013904223u;
                const int n = int(seed >> 24) % 25 - 12;
                photo.setPixel(x, y, qRgb(std::clamp(c.red() + n, 0, 255), std::clamp(c.green() + n, 0, 255), std::clamp(c.blue() + n, 0, 255)));
            }
        }
        const QImage source = photo.convertToFormat(QImage::Format_RGBA64);
        auto changed = [&](const QImage& out) {
            const QImage a = photo, b = out.convertToFormat(QImage::Format_RGB32);
            int n = 0;
            for (int y = 0; y < a.height(); ++y)
                for (int x = 0; x < a.width(); ++x) {
                    const QRgb p = a.pixel(x, y), q = b.pixel(x, y);
                    if (std::max({std::abs(qRed(p) - qRed(q)), std::abs(qGreen(p) - qGreen(q)), std::abs(qBlue(p) - qBlue(q))}) > 12)
                        ++n;
                }
            return 100.0 * n / (a.width() * a.height());
        };
        for (int cyan : {40, -40}) {
            SelectiveColor sc;
            sc.cmyk[std::size_t(ColorRange::Reds)][0] = cyan;
            qInfo("Selektive Farbe Rottöne Cyan %+d (relativ): %.1f %%", cyan, changed(selectiveColor(source, sc)));
            sc.relative = false;
            qInfo("Selektive Farbe Rottöne Cyan %+d (absolut): %.1f %%", cyan, changed(selectiveColor(source, sc)));
        }
        for (int range : {30, 70, 0, 100}) {
            ReplaceColors rc;
            rc.range = range;
            qInfo("Farben ersetzen Rot -> Blau, Bereich %d: %.1f %%", range, changed(replaceColors(source, rc)));
        }
        for (int levels : {4, 32, 2})
            qInfo("Abstufen %d Stufen: %.1f %%", levels, changed(adjust::posterize(source, levels)));
    }

    void imagesLiveInThePoolAndTheFile()
    {
        // Testbild 200 x 100 px mit 100 dpi, links rot, rechts blau
        QImage source(200, 100, QImage::Format_RGB32);
        source.fill(Qt::blue);
        for (int y = 0; y < 100; ++y)
            for (int x = 0; x < 100; ++x)
                source.setPixel(x, y, qRgb(255, 0, 0));
        source.setDotsPerMeterX(int(100 / 0.0254));
        source.setDotsPerMeterY(int(100 / 0.0254));
        const QString key = imagepool::addImage(source);
        QVERIFY(!key.isEmpty());
        QCOMPARE(imagepool::addImage(source), key); // gleicher Inhalt, gleicher Schlüssel
        QCOMPARE(imagepool::image(key).size(), QSize(200, 100));
        QVERIFY(imagepool::add(QByteArray("kein Bild")).isEmpty());

        // Rahmen anfangs = Bildrechteck; ein verschobener Knoten beschneidet
        ImageObject image(key, QSizeF(50.8, 25.4));
        QVERIFY(!image.isCropped());
        QCOMPARE(image.localPath().boundingRect(), QRectF(0, 0, 50.8, 25.4));
        QList<SubPath> frame = image.frame();
        frame[0].nodes[1].point = QPointF(30, 10);
        image.setFrame(frame);
        QVERIFY(image.isCropped());
        QVERIFY(!image.hitTest(QPointF(45, 3), 0.1, false)); // weggeschnittene Ecke
        QVERIFY(image.hitTest(QPointF(10, 20), 0.1, false));

        // Speichern und Laden: Bild liegt im Container unter images/
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("Bild"));
            auto copy = std::make_unique<ImageObject>(key, image.size());
            copy->setFrame(image.frame());
            tx.insert(doc.page(0).child(0)->id(), -1, std::move(copy));
            tx.commit();
        }
        const QByteArray bytes = io::saveToBytes(doc);
        QVERIFY(bytes.contains("images/" + key.toLatin1() + ".png"));
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        const auto* back = node_cast<ImageObject>(loaded->page(0).child(0)->child(0));
        QVERIFY(back && back->key() == key && back->isCropped());
        QCOMPARE(back->image().pixelColor(10, 10), QColor(255, 0, 0));
    }

    void vectorizerTracesShapes()
    {
        // Weisser Grund, roter Kreis, blauer Ring (mit Loch zum Hintergrund)
        QImage source(240, 160, QImage::Format_RGB32);
        source.fill(Qt::white);
        {
            QPainter p(&source);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(220, 30, 30));
            p.drawEllipse(QPointF(60, 80), 45, 45);
            QPainterPath ring;
            ring.addRect(130, 30, 90, 100);
            ring.addRect(155, 55, 40, 50);
            p.setBrush(QColor(30, 60, 200));
            p.drawPath(ring);
        }
        trace::Settings settings = trace::presetSettings(trace::Preset::Logo);
        settings.colors = 3;
        settings.removeBackground = true;
        // Ohne "Farbe aus ganzem Bild entfernen" bleibt das weisse Loch im Ring
        const trace::Result partial = trace::run(source, settings);
        QCOMPARE(partial.colors, 3);
        settings.removeColorEverywhere = true;
        const trace::Result result = trace::run(source, settings);
        QCOMPARE(result.colors, 2);
        QCOMPARE(result.shapes.size(), 2);
        QVERIFY(result.nodes < 60); // wenige Knoten statt Pixeltreppen

        // Wieder rastern und mit dem Original vergleichen
        QImage back(source.size(), QImage::Format_RGB32);
        back.fill(Qt::white);
        {
            QPainter p(&back);
            p.setRenderHint(QPainter::Antialiasing);
            for (const trace::Shape& shape : result.shapes)
                p.fillPath(CurveObject::toPainterPath(shape.paths), shape.color);
        }
        int same = 0;
        for (int y = 0; y < source.height(); ++y)
            for (int x = 0; x < source.width(); ++x) {
                const QColor a = source.pixelColor(x, y), b = back.pixelColor(x, y);
                same += std::abs(a.red() - b.red()) + std::abs(a.green() - b.green()) + std::abs(a.blue() - b.blue()) < 90;
            }
        const double ratio = double(same) / (source.width() * source.height());
        QVERIFY2(ratio > 0.98, qPrintable(QString::number(ratio)));
        // Das Loch im Ring bleibt offen
        QCOMPARE(back.pixelColor(175, 80), QColor(Qt::white));

        // Strichgrafik: zwei Farben, Hintergrund weg
        const trace::Result lineArt = trace::run(source, trace::presetSettings(trace::Preset::LineArt));
        QCOMPARE(lineArt.colors, 1);
    }

    // Wie das Monitor-Symbol im SuperTrace-Video: schwarz auf weiss, geglättete Kanten
    // Schrift auf einem Farbverlauf (wie ein Plakat in kleiner Auflösung): Titel, Untertitel und
    // Kleingedrucktes müssen als Flächen in Textfarbe erhalten bleiben
    void vectorizerKeepsSmallText()
    {
        const QSize size(520, 360);
        QImage source(size, QImage::Format_RGB32);
        QImage mask(size, QImage::Format_Grayscale8);
        mask.fill(0);
        {
            QPainter p(&source);
            QLinearGradient sky(0, 0, 0, size.height());
            sky.setColorAt(0, QColor(0x2a, 0x1f, 0x55));
            sky.setColorAt(0.6, QColor(0x8a, 0x3f, 0x7a));
            sky.setColorAt(1, QColor(0xf0, 0x8a, 0x4b));
            p.fillRect(source.rect(), sky);
        }
        auto write = [&](const QString& text, int px, bool bold, int y) {
            QFont f(QStringLiteral("Arial"));
            f.setPixelSize(px);
            f.setBold(bold);
            QPainter p(&source);
            p.setRenderHint(QPainter::TextAntialiasing);
            p.setFont(f);
            p.setPen(QColor(0xff, 0xf3, 0xe0));
            p.drawText(QPoint(24, y), text);
            QPainter m(&mask);
            QFont plain = f;
            plain.setStyleStrategy(QFont::NoAntialias);
            m.setFont(plain);
            m.setPen(Qt::white);
            m.drawText(QPoint(24, y), text);
        };
        write(QStringLiteral("SOMMERNACHT"), 44, true, 80);
        write(QStringLiteral("Open Air am See · 21. Juni 2027"), 16, false, 120);
        write(QStringLiteral("Tickets ab 29 CHF, Vorverkauf ab 1. Mai"), 12, false, 300);

        auto score = [&](trace::Preset preset) {
            const trace::Result r = trace::run(source, trace::presetSettings(preset));
            QImage out(size, QImage::Format_RGB32);
            out.fill(Qt::black);
            QPainter p(&out);
            p.setRenderHint(QPainter::Antialiasing, false);
            for (const trace::Shape& s : r.shapes)
                p.fillPath(CurveObject::toPainterPath(s.paths), s.color);
            p.end();
            if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty()) {
                source.save(dir + QStringLiteral("/trace-text-original.png"));
                out.save(dir + QStringLiteral("/trace-text-%1.png").arg(int(preset)));
            }
            const auto cream = [](QRgb c) { return qRed(c) > 200 && qGreen(c) > 185 && qBlue(c) > 160; };
            int hit = 0, total = 0, wrong = 0, background = 0;
            int lineHit[3] = {0, 0, 0}, lineTotal[3] = {0, 0, 0};
            for (int y = 0; y < size.height(); ++y) {
                const int line = y < 90 ? 0 : y < 200 ? 1 : 2;
                for (int x = 0; x < size.width(); ++x) {
                    const bool text = qGray(mask.pixel(x, y)) > 128;
                    const bool shown = cream(out.pixel(x, y));
                    (text ? total : background)++;
                    if (text) {
                        ++lineTotal[line];
                        if (shown)
                            ++lineHit[line];
                    }
                    if (text && shown)
                        ++hit;
                    if (!text && shown)
                        ++wrong;
                }
            }
            qInfo().noquote() << "  Titel" << double(lineHit[0]) / lineTotal[0] << "Untertitel" << double(lineHit[1]) / lineTotal[1]
                              << "Kleingedrucktes" << double(lineHit[2]) / lineTotal[2] << "Knoten" << r.nodes;
            return std::pair{double(hit) / total, double(wrong) / std::max(1, total)};
        };
        QList<std::tuple<trace::Preset, double, double>> results;
        for (const trace::Preset preset : {trace::Preset::Clipart, trace::Preset::Logo, trace::Preset::DetailedLogo, trace::Preset::HighQuality}) {
            const auto [recall, extra] = score(preset);
            qInfo().noquote() << trace::presetName(preset) << "Text erhalten" << recall << "zu viel" << extra;
            results << std::tuple{preset, recall, extra};
        }
        for (const auto& [preset, recall, extra] : std::as_const(results)) {
            QVERIFY2(recall > 0.85, qPrintable(trace::presetName(preset) + QStringLiteral(": nur %1 der Schrift erhalten").arg(recall)));
            QVERIFY2(extra < 0.45, qPrintable(trace::presetName(preset) + QStringLiteral(": %1 zu viel Schriftfarbe").arg(extra)));
        }
    }

    void vectorizerClassicOnLineArt()
    {
        QImage source(640, 640, QImage::Format_RGB32);
        source.fill(Qt::white);
        {
            QPainter p(&source);
            p.setRenderHint(QPainter::Antialiasing);
            QPainterPath monitor;
            monitor.addRoundedRect(QRectF(20.5, 40.3, 600, 460), 40, 40);
            monitor.addRect(QRectF(65.5, 90.3, 510, 305));
            monitor.addEllipse(QPointF(320.5, 440.3), 25, 25);
            monitor.addPolygon(QPolygonF({QPointF(270.5, 500.3), QPointF(370.5, 500.3), QPointF(385.5, 570.3), QPointF(255.5, 570.3)}));
            monitor.addRoundedRect(QRectF(170.5, 570.3, 300, 30), 15, 15);
            p.fillPath(monitor.simplified(), Qt::black);
        }
        // Strichgrafik: eine Kurve mit zwei Löchern, wenige Knoten, gerade Kanten
        const trace::Result lineArt = trace::run(source, trace::presetSettings(trace::Preset::LineArt));
        QCOMPARE(lineArt.colors, 1);
        QCOMPARE(lineArt.shapes.size(), 1);
        QCOMPARE(lineArt.shapes.first().paths.size(), 3);
        QVERIFY2(lineArt.nodes < 50, qPrintable(QString::number(lineArt.nodes)));
        // Bildschirm: Rechteck aus vier Ecken
        const SubPath* screen = nullptr;
        for (const SubPath& path : lineArt.shapes.first().paths) {
            const QRectF b = CurveObject::toPainterPath({path}).boundingRect();
            if (std::abs(b.width() - 510) < 3 && std::abs(b.height() - 305) < 3)
                screen = &path;
        }
        QVERIFY(screen);
        QCOMPARE(screen->nodes.size(), 4);
        for (const CurveNode& n : screen->nodes)
            QVERIFY(!n.curveIn);

        // Freigestellt (durchsichtiger Hintergrund) und am Bildrand: Schwarz ist nicht der Hintergrund
        {
            QImage cut(640, 600, QImage::Format_ARGB32);
            cut.fill(Qt::transparent);
            QPainter p(&cut);
            p.setRenderHint(QPainter::Antialiasing);
            QPainterPath monitor;
            monitor.addRoundedRect(QRectF(0, 0, 640, 460), 40, 40);
            monitor.addRect(QRectF(45.5, 50.3, 550, 305));
            monitor.addEllipse(QPointF(320.5, 400.3), 25, 25);
            monitor.addRect(QRectF(270.5, 460, 100, 140));
            p.fillPath(monitor.simplified(), Qt::black);
            p.end();
            const trace::Result r = trace::run(cut, trace::presetSettings(trace::Preset::LineArt));
            QCOMPARE(r.colors, 1);
            QCOMPARE(r.shapes.size(), 1);
            QCOMPARE(r.shapes.first().paths.size(), 3);
        }

        // Logo: die Graustufen der Kantenglättung werden keine eigenen Farben
        for (trace::Preset preset : {trace::Preset::Logo, trace::Preset::Clipart, trace::Preset::HighQuality}) {
            const trace::Result r = trace::run(source, trace::presetSettings(preset));
            QVERIFY2(r.colors == 2, qPrintable(trace::presetName(preset) + QStringLiteral(": ") + QString::number(r.colors)));
            QVERIFY2(r.shapes.size() <= 4, qPrintable(QString::number(r.shapes.size())));
        }

        // Eigenständige dünne Linie in einer dritten Farbe bleibt
        QImage lines = source.copy();
        {
            QPainter p(&lines);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(QPen(QColor(220, 20, 20), 1.5));
            p.drawLine(QPointF(100, 620), QPointF(560, 620));
        }
        trace::Settings three = trace::presetSettings(trace::Preset::Logo);
        bool red = false;
        for (const trace::PaletteEntry& e : trace::run(lines, three).palette)
            red = red || (e.color.red() > 150 && e.color.green() < 100);
        QVERIFY(red);

        // Register Farben: Weiss in Grau umfärben, beide Farben zusammenführen
        trace::Settings logo = trace::presetSettings(trace::Preset::Logo);
        const trace::Result base = trace::run(source, logo);
        QCOMPARE(base.palette.size(), 2);
        logo.recolor.insert(base.palette[0].source, qRgb(128, 128, 128));
        const trace::Result gray = trace::run(source, logo);
        QVERIFY(std::any_of(gray.palette.begin(), gray.palette.end(),
                            [](const trace::PaletteEntry& e) { return e.color == QColor(128, 128, 128); }));
        logo.recolor.insert(base.palette[1].source, qRgb(128, 128, 128));
        const trace::Result one = trace::run(source, logo);
        QCOMPARE(one.colors, 1);
        QCOMPARE(one.shapes.size(), 1);

        // Hintergrund mit angegebener Farbe: Weiss weg, aber nur am Rand -> Bildschirm bleibt weiss
        trace::Settings given = trace::presetSettings(trace::Preset::Logo);
        given.removeBackground = true;
        given.background = QColor(Qt::white);
        const trace::Result keepScreen = trace::run(source, given);
        QCOMPARE(keepScreen.colors, 2);
        given.removeColorEverywhere = true;
        QCOMPARE(trace::run(source, given).colors, 1);

        // Blaue Insel im roten Feld auf blauem Grund: zusammengelegt würde sie zum Loch
        QImage island(200, 200, QImage::Format_RGB32);
        island.fill(QColor(30, 40, 160));
        {
            QPainter p(&island);
            p.fillRect(QRect(40, 40, 120, 120), QColor(200, 30, 30));
            p.fillRect(QRect(80, 80, 40, 40), QColor(30, 40, 160));
        }
        const trace::Result stacked = trace::run(island, trace::presetSettings(trace::Preset::Logo));
        QImage back(island.size(), QImage::Format_RGB32);
        back.fill(Qt::white);
        {
            QPainter p(&back);
            for (const trace::Shape& shape : stacked.shapes)
                p.fillPath(CurveObject::toPainterPath(shape.paths), shape.color);
        }
        QCOMPARE(back.pixelColor(100, 100), QColor(30, 40, 160));
        QCOMPARE(back.pixelColor(60, 60), QColor(200, 30, 30));
        QCOMPARE(back.pixelColor(10, 10), QColor(30, 40, 160));
    }

    void imageAdjustments()
    {
        QImage img(64, 32, QImage::Format_ARGB32);
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 64; ++x)
                img.setPixel(x, y, qRgba(60 + x, 100 + y, 140, 255));
        // Invertieren zweimal = Original
        const QImage img16 = img.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(adjust::invert(adjust::invert(img)), img16);
        // Sättigung reduzieren: Grau
        const QColor gray = adjust::desaturate(img).pixelColor(5, 5);
        QVERIFY(gray.red() == gray.green() && gray.green() == gray.blue());
        // Diagonale Tonkurve ändert nichts, eine steile hellt auf
        QCOMPARE(adjust::toneCurve(img, {QPointF(0, 0), QPointF(255, 255)}), img16);
        QVERIFY(adjust::toneCurve(img, {QPointF(0, 0), QPointF(128, 200), QPointF(255, 255)}).pixelColor(5, 5).blue() > 140);
        const auto table = adjust::curveTable({QPointF(0, 0), QPointF(64, 120), QPointF(255, 255)});
        for (int i = 1; i < 256; ++i)
            QVERIFY(table[std::size_t(i)] >= table[std::size_t(i - 1)]); // monoton, keine Überschwinger
        // Automatische Anpassung streckt den Umfang
        const auto h = adjust::histogram(adjust::autoAdjust(img));
        QVERIFY(h[0][0] > 0 && h[0][255] > 0);
        // Wärmer: mehr Rot, weniger Blau; Gamma > 1 hellt auf
        adjust::Basic warm;
        warm.temperature = 50;
        const QColor w = adjust::apply(img, warm).pixelColor(5, 5);
        QVERIFY(w.red() > 65 && w.blue() < 140);
        QVERIFY(adjust::gamma(img, 2.0).pixelColor(5, 5).red() > 65);
        QCOMPARE(adjust::posterize(img, 2).pixelColor(5, 5), QColor(0, 0, 255));
    }

    void imagesKeepSixteenBits()
    {
        // Verlauf mit 1024 Stufen je Kanal, wie ein 14-Bit-Foto zwischen den 8-Bit-Stufen
        QImage ramp(1024, 4, QImage::Format_RGBA64);
        for (int y = 0; y < ramp.height(); ++y) {
            auto* line = reinterpret_cast<QRgba64*>(ramp.scanLine(y));
            for (int x = 0; x < ramp.width(); ++x)
                line[x] = QRgba64::fromRgba64(quint16(x * 64), quint16(x * 32), quint16(65535 - x * 64), 65535);
        }
        auto distinctRed = [](const QImage& image) {
            QSet<quint16> values;
            const QImage img = image.convertToFormat(QImage::Format_RGBA64);
            const auto* line = reinterpret_cast<const QRgba64*>(img.constScanLine(0));
            for (int x = 0; x < img.width(); ++x)
                values.insert(line[x].red());
            return values.size();
        };
        QCOMPARE(distinctRed(ramp), 1024);
        // Anpassungen behalten die Zwischenstufen (8 Bit hätte höchstens 256)
        QVERIFY(distinctRed(adjust::gamma(ramp, 1.4)) > 900);
        adjust::Basic warm;
        warm.temperature = 20;
        warm.contrast = 15;
        QVERIFY(distinctRed(adjust::apply(ramp, warm)) > 700);
        QVERIFY(distinctRed(adjust::toneCurve(ramp, {QPointF(0, 0), QPointF(128, 150), QPointF(255, 255)})) > 900);
        QCOMPARE(adjust::invert(adjust::invert(ramp)), ramp);

        // Bildpool: 16-Bit-PNG hin und zurück ohne Verlust
        const QString key = imagepool::addImage(ramp);
        QCOMPARE(imagepool::sourceBits(key), 16);
        QCOMPARE(imagepool::image(key), ramp);
        // die Datei im Pool ergibt beim Laden (imagepool::add) dasselbe Bild unter demselben Schlüssel
        const QByteArray file = imagepool::encoded(key);
        QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(file, QCryptographicHash::Sha1).toHex()), key);
        QCOMPARE(QImage::fromData(file).convertToFormat(QImage::Format_RGBA64), ramp);
        QCOMPARE(imagepool::displayImage(key).format(), QImage::Format_ARGB32_Premultiplied);
        // 16-Bit-TIFF (Qt-Modul imageformats) ebenso
        if (QImageWriter::supportedImageFormats().contains("tiff")) {
            QByteArray tiff;
            QBuffer buffer(&tiff);
            buffer.open(QIODevice::WriteOnly);
            QVERIFY(QImageWriter(&buffer, "tiff").write(ramp));
            const QString tiffKey = imagepool::add(tiff);
            QCOMPARE(imagepool::suffix(tiffKey), QStringLiteral("tiff"));
            QCOMPARE(imagepool::sourceBits(tiffKey), 16);
            QCOMPARE(distinctRed(imagepool::image(tiffKey)), 1024);
        } else {
            qWarning("Kein TIFF-Modul (Qt imageformats) installiert");
        }
        // Anzeige: ein Grau genau zwischen 128 und 129 wird gerastert, im Mittel 128,5
        QImage between(16, 16, QImage::Format_RGBA64);
        between.fill(QColor::fromRgba64(QRgba64::fromRgba64(quint16(128.5 * 257), quint16(128.5 * 257), quint16(128.5 * 257), 65535)));
        const QImage shown = imagepool::ditherTo8Bit(between);
        double sum = 0;
        QSet<int> levels;
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                sum += qRed(shown.pixel(x, y));
                levels.insert(qRed(shown.pixel(x, y)));
            }
        QCOMPARE(levels, (QSet<int>{128, 129}));
        QVERIFY(std::abs(sum / 256 - 128.5) < 0.05);
        // 8-Bit-Werte bleiben beim Rastern exakt
        QImage exact(4, 4, QImage::Format_ARGB32_Premultiplied);
        exact.fill(QColor(10, 200, 30, 180));
        QCOMPARE(imagepool::ditherTo8Bit(exact.convertToFormat(QImage::Format_RGBA64)), exact);
        // 8-Bit-Quellen werden verlustfrei auf 16 Bit gehoben
        QImage small(4, 4, QImage::Format_RGB32);
        small.fill(QColor(10, 200, 30));
        const QString key8 = imagepool::addImage(small);
        QCOMPARE(imagepool::sourceBits(key8), 8);
        QCOMPARE(imagepool::image(key8).format(), QImage::Format_RGBA64);
        QCOMPARE(imagepool::image(key8).pixelColor(1, 1).rgb(), QColor(10, 200, 30).rgb());
    }

    void rawFilesAreRecognised()
    {
        // Kein Bild: LibRaw lehnt ab, ohne abzustürzen
        QVERIFY(raw::decode(QByteArray("kein Rohbild")).isNull());
        QVERIFY(raw::decode(QByteArray()).isNull());
        QVERIFY(imagepool::importSuffixes().contains(QStringLiteral("nef")));
        QVERIFY(imagepool::importSuffixes().contains(QStringLiteral("png")));
    }

    // Echte Rohdatei (z.B. Nikon D500, 14 Bit), nur mit VEK_RAW_FILE
    void rawImportFromFile()
    {
        const QString path = qEnvironmentVariable("VEK_RAW_FILE");
        if (path.isEmpty())
            QSKIP("nur mit VEK_RAW_FILE");
        QFile file(path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray bytes = file.readAll();
        QElapsedTimer timer;
        timer.start();
        const QString key = imagepool::add(bytes);
        qInfo("Rohdatei entwickelt in %lld ms", timer.elapsed());
        QVERIFY(!key.isEmpty());
        const QImage image = imagepool::image(key);
        qInfo("%d x %d, Quelle %d Bit, Endung %s", image.width(), image.height(), imagepool::sourceBits(key),
              qPrintable(imagepool::suffix(key)));
        // Nicht das eingebettete Vorschaubild (160 x 120), sondern das ganze Foto
        QVERIFY(image.width() > 2000 && image.height() > 1000);
        QCOMPARE(imagepool::sourceBits(key), 16);
        QCOMPARE(image.format(), QImage::Format_RGBA64);
        // Feine Abstufungen: in einer Bildzeile viel mehr verschiedene Werte, als 8 Bit hergeben
        QSet<quint16> values;
        for (int y = image.height() / 2; y < image.height() / 2 + 8; ++y) {
            const auto* line = reinterpret_cast<const QRgba64*>(image.constScanLine(y));
            for (int x = 0; x < image.width(); ++x)
                values.insert(line[x].green());
        }
        qInfo("verschiedene Grünwerte in 8 Zeilen: %lld", qsizetype(values.size()));
        QVERIFY(values.size() > 256);
        if (path.endsWith(QLatin1String(".nef"), Qt::CaseInsensitive))
            QCOMPARE(imagepool::suffix(key), QStringLiteral("nef"));
        // Im Dokument bleibt die Rohdatei unverändert (verlustfrei) und wird beim Laden neu entwickelt
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("Bild"));
            tx.insert(firstLayer(doc, 0), -1, std::make_unique<ImageObject>(key, QSizeF(100, 66)));
            tx.commit();
        }
        const QByteArray saved = io::saveToBytes(doc);
        QVERIFY(saved.size() > bytes.size() * 9 / 10);
        QVERIFY(io::loadFromBytes(saved));
        QCOMPARE(imagepool::encoded(key), bytes);
        const QString shots = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        if (!shots.isEmpty())
            imagepool::displayImage(key).scaledToWidth(1200, Qt::SmoothTransformation).save(shots + QStringLiteral("/60-nef.png"));
    }

    void pageSettingsLiveOnMaster()
    {
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("x"));
            tx.modify<Page>(doc.masterPage().id(), [](Page& p) {
                p.setNudge(0.5);
                p.setDuplicateOffset(QPointF(2, -3));
            });
            tx.commit();
        }
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->masterPage().nudge(), 0.5);
        QCOMPARE(loaded->masterPage().duplicateOffset(), QPointF(2, -3));
        doc.undo();
        QCOMPARE(doc.masterPage().nudge(), 0.1);
    }

    void modifiedFlagFollowsHistory()
    {
        Document doc;
        QSignalSpy spy(&doc, &Document::modifiedChanged);
        {
            Transaction tx(doc, QStringLiteral("a"));
            tx.insert(firstLayer(doc, 0), -1, makeRect(0, 0, 1, 1));
            tx.commit();
        }
        doc.setClean();
        QVERIFY(!doc.isModified());
        doc.undo();
        QVERIFY(doc.isModified());
        doc.redo();
        QVERIFY(!doc.isModified());
        QCOMPARE(spy.count(), 4);
    }

    void rectangleCornersScaleWithOption()
    {
        RectangleObject r(QSizeF(40, 20));
        r.setCornerRadius(RectangleObject::TopLeft, 4.0);
        r.applyTransform(QTransform::fromScale(2.0, 3.0));
        QCOMPARE(r.size(), QSizeF(80, 60));
        QCOMPARE(r.cornerRadius(RectangleObject::TopLeft), 8.0);
        RectangleObject::setScaleCorners(false);
        r.applyTransform(QTransform::fromScale(0.5, 0.5));
        RectangleObject::setScaleCorners(true);
        QCOMPARE(r.cornerRadius(RectangleObject::TopLeft), 8.0);
    }


    void autocorrectWhileTyping()
    {
        using namespace autocorrect;
        Settings s;
        s.capitalizeSentences = true;
        s.replacements = Settings::parseReplacements(QStringLiteral("zb=z. B.;mfg = Mit freundlichen Grüssen"));
        auto type = [&s](const QString& text) {
            QString out;
            for (QChar c : text) {
                const Edit e = onType(out, c, s);
                out.chop(e.remove);
                out += e.insert;
            }
            return out;
        };
        QCOMPARE(type(QStringLiteral("am montag kommt ZWei. das geht ")), QStringLiteral("Am Montag kommt Zwei. Das geht "));
        QCOMPARE(type(QStringLiteral("er sagt \"hallo\" und 'du' ")), QStringLiteral("Er sagt «hallo» und ‹du› "));
        QCOMPARE(type(QStringLiteral("5' 10\" gross ")), QStringLiteral("5' 10\" gross "));
        QCOMPARE(type(QStringLiteral("geht's ")), QStringLiteral("Geht’s "));
        QCOMPARE(type(QStringLiteral("x zb mfg,")), QStringLiteral("X z. B. Mit freundlichen Grüssen,"));
        s.capitalizeSentences = false;
        s.typographicQuotes = false;
        QCOMPARE(type(QStringLiteral("a \"b\" ")), QStringLiteral("a \"b\" "));
        s.language = Settings::Language::French;
        QCOMPARE(type(QStringLiteral("lundi montag ")), QStringLiteral("lundi montag "));
    }


    void spellCheckerFindsErrors()
    {
        SpellChecker& sc = SpellChecker::instance();
        sc.setSearchPaths({QStringLiteral(VEK_DICTIONARY_SOURCE)});
        QTemporaryDir dir;
        sc.setUserDictionary(dir.filePath(QStringLiteral("eigene.txt")));
        QVERIFY(sc.availableLanguages().contains(QStringLiteral("de_CH")));
        sc.setLanguage(QStringLiteral("de_CH"));
        QVERIFY(sc.available());
        QVERIFY(sc.isCorrect(QStringLiteral("Strasse")));
        QVERIFY(sc.isCorrect(QStringLiteral("Grüsse")));
        QVERIFY(sc.isCorrect(QStringLiteral("Kaffeemaschine")));
        QVERIFY(!sc.isCorrect(QStringLiteral("Kafeemaschine")));
        QVERIFY(sc.isCorrect(QStringLiteral("A4")));
        QVERIFY(sc.suggestions(QStringLiteral("Kafeemaschine")).contains(QStringLiteral("Kaffeemaschine")));
        const QString text = QStringLiteral("Das ist ein Tesst mit Feler, aber TANGENTAX ist neu.");
        QList<SpellChecker::Range> errors = sc.check(text);
        QStringList words;
        for (const auto& r : errors)
            words << text.mid(r.start, r.length);
        QCOMPARE(words, (QStringList{QStringLiteral("Tesst"), QStringLiteral("Feler"), QStringLiteral("TANGENTAX")}));
        sc.addToUserDictionary(QStringLiteral("TANGENTAX"));
        sc.ignore(QStringLiteral("Feler"));
        QCOMPARE(sc.check(text).size(), 1);
        QCOMPARE(sc.check(text, true).size(), 2);
        QVERIFY(sc.check(text, true).last().ignored);
        // Benutzerwörterbuch bleibt über einen Neustart
        sc.setUserDictionary(dir.filePath(QStringLiteral("eigene.txt")));
        QVERIFY(sc.isCorrect(QStringLiteral("TANGENTAX")));
        const SpellChecker::Range w = SpellChecker::wordAt(text, 14);
        QCOMPARE(text.mid(w.start, w.length), QStringLiteral("Tesst"));
        // Englisch und Französisch (UTF-8-Wörterbücher)
        sc.setLanguage(QStringLiteral("en_US"));
        QVERIFY(sc.isCorrect(QStringLiteral("color")) && !sc.isCorrect(QStringLiteral("colr")));
        sc.setLanguage(QStringLiteral("fr_FR"));
        QVERIFY(sc.isCorrect(QStringLiteral("été")) && !sc.isCorrect(QStringLiteral("étè")));
        sc.setLanguage(QStringLiteral("de_CH"));
        sc.setUserDictionary(QString());
    }


    void alignAndDistribute()
    {
        using namespace align;
        const QRectF ref(10, 10, 20, 20), r(50, 60, 10, 4);
        QCOMPARE(offset(r, ref, H::Left, V::None), QPointF(-40, 0));
        QCOMPARE(offset(r, ref, H::Right, V::Top), QPointF(-30, -50));
        QCOMPARE(offset(r, ref, H::Center, V::Center), QPointF(-35, -42));
        QCOMPARE(offset(r, ref, H::None, V::Bottom), QPointF(0, -34));
        QCOMPARE(toGrid(QRectF(4.2, 7.9, 3, 3), QSizeF(5, 5), H::Left, V::Bottom), QPointF(0.8, -0.9));
        // Drei Objekte in falscher Reihenfolge: Linke Kanten gleichmässig zwischen erstem und letztem
        const QList<QRectF> rects{QRectF(100, 0, 10, 10), QRectF(0, 0, 20, 10), QRectF(30, 0, 5, 10)};
        QList<QPointF> d = distribute(rects, QRectF(0, 0, 110, 10), Spread::Start, Spread::None);
        QCOMPARE(d[1], QPointF(0, 0));
        QCOMPARE(d[0], QPointF(0, 0));
        QCOMPARE(d[2].x(), 50.0 - 30.0);
        // Abstand: gleiche Lücken (110 - 35) / 2 = 37.5
        d = distribute(rects, QRectF(0, 0, 110, 10), Spread::Spacing, Spread::None);
        QCOMPARE(rects[2].left() + d[2].x(), 57.5);
        QCOMPARE(rects[0].left() + d[0].x(), 100.0);
        // Mitten senkrecht über einen grösseren Umfang (Seitenumfang)
        const QList<QRectF> col{QRectF(0, 0, 5, 10), QRectF(0, 20, 5, 10)};
        d = distribute(col, QRectF(0, 0, 100, 200), Spread::None, Spread::Center);
        QCOMPARE(d[0].y(), 0.0);
        QCOMPARE(col[1].center().y() + d[1].y(), 195.0);
    }


    void bitmapFilters()
    {
        using namespace filters;
        QImage img(40, 30, QImage::Format_RGBA64);
        img.fill(Qt::white);
        {
            QPainter p(&img);
            p.fillRect(QRect(10, 10, 20, 10), Qt::black);
        }
        // Jeder Filter läuft, behält die Grösse und liefert 16 Bit
        const QList<std::pair<const char*, QImage>> all{
            {"gaussian", gaussian(img, 4)}, {"motion", motion(img, 6, 30)}, {"radial", radialBlur(img, 30)}, {"zoom", zoomBlur(img, 30)},
            {"smooth", smooth(img, 40)}, {"usm", unsharpMask(img, 100, 2, 0)}, {"noise", addNoise(img, 30, false)}, {"median", median(img, 1)},
            {"find", findEdges(img, 50)}, {"detect", detectEdges(img, 50)}, {"trace", traceContour(img, 128)}, {"solarize", solarize(img, 128)},
            {"psy", psychedelic(img, 60)}, {"halftone", halftone(img, 6)}, {"pixelate", pixelate(img, 5)}, {"ripple", ripple(img, 3, 10)},
            {"swirl", swirl(img, 90)}, {"wind", wind(img, 10)}, {"tiles", tiles(img, 4, 10)}, {"crystal", crystallize(img, 6)},
            {"vignette", vignette(img, 60, 50, Color(0, 0, 0))}, {"mosaic", mosaic(img, 6)}, {"emboss", emboss(img, 20, 135)},
            {"pinch", pinch(img, 50)}, {"sphere", sphere(img, 60)}, {"charcoal", charcoal(img, 2, 50)}, {"pencil", pencil(img, 6)},
            {"oil", oilPaint(img, 2, 10)}, {"diffuse", diffuse(img, 2)}, {"bw", toBlackWhite(img, 128)}, {"gray", toGrayscale(img)},
            {"palette", toPalette(img, 256)}, {"mask", colorMask(img, {Color(255, 255, 255)}, 5)}};
        for (const auto& [name, out] : all)
            QVERIFY2(out.size() == img.size(), name);
        // Stichproben
        QCOMPARE(QColor(findEdges(img, 50).pixel(5, 5)), QColor(Qt::white));   // ohne Kante weiss
        QVERIFY(QColor(detectEdges(img, 50).pixel(10, 15)).red() > 100);        // Kante hell
        QCOMPARE(qAlpha(colorMask(img, {Color(255, 255, 255)}, 5).pixel(2, 2)), 0);
        QCOMPARE(qAlpha(colorMask(img, {Color(255, 255, 255)}, 5).pixel(15, 15)), 255);
        QCOMPARE(QColor(solarize(img, 128).pixel(2, 2)), QColor(Qt::black)); // Weiss über der Schwelle kippt
        const QImage blur = gaussian(img, 6);
        QVERIFY(QColor(blur.pixel(10, 15)).red() > 20 && QColor(blur.pixel(10, 15)).red() < 235); // Kante weich
        QCOMPARE(pixelate(img, 40).pixel(0, 0), pixelate(img, 40).pixel(39, 29));
    }

    void bitmapArt()
    {
        using namespace filters;
        // Verlauf mit Formen, ein Pixel ganz durchsichtig
        QImage img(64, 48, QImage::Format_ARGB32);
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x)
                img.setPixel(x, y, qRgb(x * 4, y * 5, 255 - x * 2));
        {
            QPainter p(&img);
            p.fillRect(QRect(10, 10, 20, 12), Qt::black);
            p.setBrush(Qt::yellow);
            p.drawEllipse(QRect(36, 20, 20, 20));
        }
        img.setPixel(3, 3, qRgba(0, 0, 0, 0));
        using Fn = std::function<QImage(const QImage&)>;
        const QList<std::pair<const char*, Fn>> all{
            {"posterize", [](const QImage& i) { return posterize(i, 4); }},
            {"soften", [](const QImage& i) { return soften(i, 60); }},
            {"impressionism", [](const QImage& i) { return impressionism(i, 4, 30, 0, 7); }},
            {"watercolor", [](const QImage& i) { return watercolor(i, 2, 50, 50, 0, 7); }},
            {"scraperboard", [](const QImage& i) { return scraperboard(i, 60, 50, false); }},
            {"scraperboardColor", [](const QImage& i) { return scraperboard(i, 60, 50, true); }},
            {"wavyPaper", [](const QImage& i) { return wavyPaper(i, 50, true); }},
            {"fabric", [](const QImage& i) { return fabric(i, 6, 50, 0, 15); }},
            {"glassBlock", [](const QImage& i) { return glassBlock(i, 12, 10); }},
            {"smokedGlass", [](const QImage& i) { return smokedGlass(i, Color(32, 32, 32), 50, 20); }}};
        const QImage ref = img.convertToFormat(QImage::Format_RGBA64);
        for (const auto& [name, fn] : all) {
            const QImage out = fn(img);
            QVERIFY2(out.size() == img.size(), name);
            QVERIFY2(out.format() == QImage::Format_RGBA64, name);
            QVERIFY2(qAlpha(out.pixel(3, 3)) == 0, name); // Transparenz bleibt
            QVERIFY2(qAlpha(out.pixel(20, 30)) == 255, name);
            QVERIFY2(out == fn(img), name); // reproduzierbar
            QVERIFY2(out != ref, name);     // wirkt
        }
        // Zufall hängt am Startwert
        QVERIFY(impressionism(img, 4, 30, 0, 1) != impressionism(img, 4, 30, 0, 2));
        QVERIFY(watercolor(img, 2, 50, 50, 0, 1) != watercolor(img, 2, 50, 50, 0, 2));

        // Tontrennung: zwei Stufen ergeben je Kanal nur 0 oder 255
        const QImage post = posterize(img, 2);
        for (int y = 0; y < post.height(); ++y)
            for (int x = 0; x < post.width(); ++x) {
                const QRgb c = post.pixel(x, y);
                if (qAlpha(c) == 255)
                    for (int v : {qRed(c), qGreen(c), qBlue(c)})
                        QVERIFY(v == 0 || v == 255);
            }
        // Weichzeichnen: 0 % lässt das Bild unverändert, 100 % bleibt milder als Gauss
        QCOMPARE(soften(img, 0).convertToFormat(QImage::Format_ARGB32), img);
        auto diff = [](const QImage& a, const QImage& b) {
            double sum = 0;
            for (int y = 0; y < a.height(); ++y)
                for (int x = 0; x < a.width(); ++x)
                    sum += std::abs(qRed(a.pixel(x, y)) - qRed(b.pixel(x, y))) + std::abs(qGreen(a.pixel(x, y)) - qGreen(b.pixel(x, y)));
            return sum / (a.width() * a.height());
        };
        QVERIFY(diff(soften(img, 100), ref) > 0.5);
        QVERIFY(diff(soften(img, 100), ref) < diff(gaussian(img, 6), ref));
        // Rauchglas: schwarz zu 100 % ist fast schwarz, ohne Tönung und Unschärfe fast unverändert
        const QImage dark = smokedGlass(img, Color(0, 0, 0), 100, 20);
        QVERIFY(QColor(dark.pixel(50, 10)).value() < 20);
        QVERIFY(diff(smokedGlass(img, Color(0, 0, 0), 0, 0), ref) < 2);
        // Getönt: rote Scheibe macht Weiss rötlich, halb dunkle dunkelt ab
        QImage white(32, 32, QImage::Format_RGB32);
        white.fill(Qt::white);
        const QColor red(smokedGlass(white, Color(220, 30, 30), 80, 20).pixel(16, 16));
        QVERIFY(red.red() > red.green() + 80 && red.red() > red.blue() + 80);
        QVERIFY(QColor(smokedGlass(white, Color(32, 32, 32), 50, 20).pixel(16, 16)).value() < 160);
        // Schabkarton: dunkle Fläche bleibt schwarz, weisse Fläche wird überwiegend hell
        QImage half(64, 32, QImage::Format_RGB32);
        half.fill(Qt::black);
        QPainter(&half).fillRect(QRect(32, 0, 32, 32), Qt::white);
        const QImage sb = scraperboard(half, 60, 50, false);
        QCOMPARE(QColor(sb.pixel(5, 16)).value(), 0);
        double bright = 0;
        for (int y = 0; y < 32; ++y)
            for (int x = 44; x < 64; ++x)
                bright += QColor(sb.pixel(x, y)).valueF();
        QVERIFY(bright / (20 * 32) > 0.6);
        // Farbige Linien übernehmen die Bildfarbe
        QImage blue(48, 48, QImage::Format_RGB32);
        blue.fill(QColor(80, 120, 255));
        double hueSum = 0;
        const QImage sbc = scraperboard(blue, 60, 80, true);
        for (int y = 0; y < 48; ++y)
            for (int x = 0; x < 48; ++x)
                hueSum += qBlue(sbc.pixel(x, y)) - qRed(sbc.pixel(x, y));
        QVERIFY(hueSum > 0);
        // Wellenpapier ohne Farbe ist grau, mit Farbe nicht
        const QRgb g = wavyPaper(img, 50, false).pixel(50, 40);
        QVERIFY(std::abs(qRed(g) - qGreen(g)) <= 1 && std::abs(qGreen(g) - qBlue(g)) <= 1);
        const QRgb wc = wavyPaper(img, 50, true).pixel(50, 5);
        QVERIFY(std::abs(qRed(wc) - qBlue(wc)) > 30);
        // Gewebe: in der einfarbigen Fläche wechseln Faden und Lücke (hell und dunkel)
        QImage flat(60, 60, QImage::Format_RGB32);
        flat.fill(QColor(180, 140, 100));
        const QImage fab = fabric(flat, 12, 50, 0, 0);
        int lo = 255, hi = 0;
        for (int x = 0; x < 60; ++x) {
            const int v = QColor(fab.pixel(x, 30)).value();
            lo = std::min(lo, v);
            hi = std::max(hi, v);
        }
        QVERIFY(hi - lo > 60);
        // Glasblock: einfarbige Fläche bleibt in der Blockmitte gleich, Fugen setzen sich ab
        const QImage gb = glassBlock(flat, 20, 20);
        QVERIFY(std::abs(QColor(gb.pixel(10, 10)).red() - 180) < 8);
        QVERIFY(std::abs(QColor(gb.pixel(20, 10)).red() - 180) > 15);
        // Aquarell und Impressionismus behalten die Grundfarbe grob bei
        for (const QImage& o : {watercolor(flat, 3, 30, 30, 0, 1), impressionism(flat, 6, 0, 0, 1)}) {
            const QColor m(o.pixel(30, 30));
            QVERIFY(std::abs(m.red() - 180) < 40 && std::abs(m.blue() - 100) < 40 && m.red() > m.blue());
        }
    }

    // Tabelle als kleine Tabellenkalkulation (ROKA 28.11.)
    void tableFormulas()
    {
        using namespace tablecalc;
        // Zahlen folgen der Region: hier fest de-CH, unabhängig vom Rechner
        const QLocale system;
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        const auto restore = qScopeGuard([&system] { QLocale::setDefault(system); });
        QCOMPARE(columnName(0), QStringLiteral("A"));
        QCOMPARE(columnName(25), QStringLiteral("Z"));
        QCOMPARE(columnName(26), QStringLiteral("AA"));
        QCOMPARE(rangeName(2, 1, 0, 0), QStringLiteral("A1:B3"));
        QCOMPARE(rangeName(4, 2, 4, 2), QStringLiteral("C5"));
        int r = 0, c = 0;
        QVERIFY(parseCellName(QStringLiteral("$B$12"), &r, &c) && r == 11 && c == 1);
        QVERIFY(!parseCellName(QStringLiteral("12B"), &r, &c));
        QCOMPARE(*parseNumber(QStringLiteral("1'234.50")), 1234.5);
        QCOMPARE(*parseNumber(QStringLiteral("1’234,50")), 1234.5);
        QCOMPARE(*parseNumber(QStringLiteral("12,5")), 12.5);
        QCOMPARE(*parseNumber(QStringLiteral("15%")), 0.15);
        QVERIFY(!parseNumber(QStringLiteral("Hallo")));

        TableObject t(QSizeF(90, 40), 5, 3);
        t.setCellText(0, 0, QStringLiteral("10"));
        t.setCellText(1, 0, QStringLiteral("20"));
        t.setCellText(2, 0, QStringLiteral("=SUMME(A1:A2)"));
        t.setCellText(3, 0, QStringLiteral("Text"));
        t.setCellText(0, 1, QStringLiteral("=A1*2+A2/4"));
        t.setCellText(1, 1, QStringLiteral("=MITTELWERT(A1:A2)"));
        t.setCellText(2, 1, QStringLiteral("=MIN(A1:A2)+MAX(A1:A2)"));
        t.setCellText(3, 1, QStringLiteral("=SUMME(A1:A4)"));          // Text im Bereich zählt nicht
        t.setCellText(4, 1, QStringLiteral("=ANZAHL(A1:A4)"));
        t.setCellText(0, 2, QStringLiteral("=A1/0"));
        t.setCellText(1, 2, QStringLiteral("=C3"));
        t.setCellText(2, 2, QStringLiteral("=C2"));
        t.setCellText(3, 2, QStringLiteral("=SUM(A1:A2;5)*(1+1)"));    // englisch, Klammern
        t.setCellText(4, 2, QStringLiteral("=RUNDEN(10/3;2)"));
        t.setCellText(4, 0, QStringLiteral("=A4+1"));                   // Text in Rechnung
        QCOMPARE(t.displayText(2, 0), QStringLiteral("30"));
        QCOMPARE(t.displayText(0, 1), QStringLiteral("25"));
        QCOMPARE(t.displayText(1, 1), QStringLiteral("15"));
        QCOMPARE(t.displayText(2, 1), QStringLiteral("30"));
        QCOMPARE(t.displayText(3, 1), QStringLiteral("60"));
        QCOMPARE(t.displayText(4, 1), QStringLiteral("3"));
        QCOMPARE(t.displayText(0, 2), QStringLiteral("#DIV/0!"));
        QCOMPARE(t.displayText(1, 2), QStringLiteral("#ZIRKEL!"));
        QCOMPARE(t.displayText(3, 2), QStringLiteral("70"));
        QCOMPARE(t.displayText(4, 2), formatNumber(3.33));
        QCOMPARE(t.displayText(4, 0), QStringLiteral("#WERT!"));
        QCOMPARE(t.displayText(3, 0), QStringLiteral("Text"));
        // Bezüge rechnen mit: A1 ändern, Summe folgt
        t.setCellText(0, 0, QStringLiteral("12,5"));
        QCOMPARE(t.displayText(2, 0), formatNumber(32.5));
        // in Bearbeitung zeigt die Zelle ihre Formel
        t.setRawCell(2, 0);
        QCOMPARE(t.displayText(2, 0), QStringLiteral("=SUMME(A1:A2)"));
        t.setRawCell(-1, -1);
        // Schriftfarbe je Zelle; gespeichert samt Verknüpfung
        t.setCellTextColor(3, 0, Color(200, 0, 0));
        bool red = false;
        for (const TextObject::Piece& p : t.textPieces())
            red = red || (p.color && *p.color == Color(200, 0, 0));
        QVERIFY(red);
        t.setLink(QStringLiteral("C:/daten/preise.xlsx"));
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        const auto* loaded = node_cast<TableObject>(back.get());
        QVERIFY(loaded);
        QCOMPARE(loaded->cell(3, 0).textColor, std::optional<Color>(Color(200, 0, 0)));
        QCOMPARE(loaded->link(), QStringLiteral("C:/daten/preise.xlsx"));
        QCOMPARE(loaded->displayText(2, 0), formatNumber(32.5));
        // Daten übernehmen: Tabelle wächst und schrumpft am Ende
        TableObject g(QSizeF(40, 20), 2, 2);
        g.setData({{QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")}, {QStringLiteral("1")}, {QStringLiteral("2")}});
        QCOMPARE(g.rows(), 3);
        QCOMPARE(g.columns(), 3);
        QCOMPARE(g.cell(0, 2).text, QStringLiteral("c"));
        g.setData({{QStringLiteral("x")}});
        QCOMPARE(g.rows(), 1);
        QCOMPARE(g.columns(), 1);
    }

    // Arbeitszeittabelle (ROKA 28.11., tabelle.jpg): Zeiten rechnen, Zellformat, Ausschnitt, Spaltenbreiten
    void tableTimesFormatsViewport()
    {
        using namespace tablecalc;
        QCOMPARE(*parseTime(QStringLiteral("8:45")), 8.75 / 24.0);
        QCOMPARE(*parseTime(QStringLiteral("-2:09")), -(2 + 9 / 60.0) / 24.0);
        QVERIFY(!parseTime(QStringLiteral("8:7")));
        QVERIFY(!parseTime(QStringLiteral("12.5")));
        QCOMPARE(formatTime(299.0 / 24.0 + 55.0 / 1440.0), QStringLiteral("299:55"));
        QCOMPARE(formatTime(-(2 + 9 / 60.0) / 24.0), QStringLiteral("-2:09"));
        TableObject t(QSizeF(100, 40), 6, 4);
        // Kommt, Geht, Ist = Geht - Kommt, Soll, +/- = Ist - Soll
        t.setCellText(0, 0, QStringLiteral("7:35"));
        t.setCellText(0, 1, QStringLiteral("13:15"));
        t.setCellText(0, 2, QStringLiteral("=B1-A1"));
        t.setCellText(0, 3, QStringLiteral("=C1-8:24"));
        t.setCellText(1, 0, QStringLiteral("8:45"));
        t.setCellText(1, 1, QStringLiteral("15:00"));
        t.setCellText(1, 2, QStringLiteral("=B2-A2"));
        t.setCellText(1, 3, QStringLiteral("=C2-8:24"));
        t.setCellText(2, 2, QStringLiteral("=SUMME(C1:C2)"));
        t.setCellText(3, 2, QStringLiteral("=C3*2"));
        t.setCellText(4, 2, QStringLiteral("=C3/C1"));
        QCOMPARE(t.displayText(0, 2), QStringLiteral("5:40"));
        QCOMPARE(t.displayText(0, 3), QStringLiteral("-2:44"));
        QCOMPARE(t.displayText(1, 2), QStringLiteral("6:15"));
        QCOMPARE(t.displayText(2, 2), QStringLiteral("11:55"));
        QCOMPARE(t.displayText(3, 2), QStringLiteral("23:50"));
        QCOMPARE(t.displayText(4, 2), formatNumber((11 + 55 / 60.0) / (5 + 40 / 60.0))); // Zeit durch Zeit = Zahl
        QVERIFY(looksNumeric(QStringLiteral("8:45")) && looksNumeric(QStringLiteral("12.50")) && !looksNumeric(QStringLiteral("Montag")));

        // Format: fett, zentriert, unten; gespeichert
        t.setCellFormat(5, 0, true, 2, 2);
        t.setCellText(5, 0, QStringLiteral("Total"));
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        const auto* loaded = node_cast<TableObject>(back.get());
        QCOMPARE(loaded->cell(5, 0).bold, true);
        QCOMPARE(loaded->cell(5, 0).align, 2);
        QCOMPARE(loaded->cell(5, 0).valign, 2);

        // Spaltenbreite/Zeilenhöhe von Hand: die Tabelle wächst
        const double width = t.size().width();
        t.setColumnWidth(1, t.columnWidths()[1] + 10);
        QVERIFY(std::abs(t.size().width() - (width + 10)) < 1e-9);
        t.setRowHeight(0, 12);
        QCOMPARE(t.rowHeights()[0], 12.0);

        // Ausschnitt: Kopfzeile + 2 Zeilen ab Zeile 3 (Index 2)
        const double full = t.size().height();
        t.setViewport(2, 2, true);
        QCOMPARE(t.viewFirst(), 2);
        QCOMPARE(t.viewCount(), 2);
        QVERIFY(t.rowVisible(0) && !t.rowVisible(1) && t.rowVisible(2) && t.rowVisible(3) && !t.rowVisible(4));
        QVERIFY(std::abs(t.size().height() - (t.rowHeights()[0] + t.rowHeights()[2] + t.rowHeights()[3])) < 1e-9);
        QVERIFY(t.size().height() < full);
        // Zelle unter der Kopfzeile ist die erste Zeile des Ausschnitts
        QCOMPARE(t.cellAt(QPointF(1, t.rowHeights()[0] + 0.5)).first, 2);
        // Formeln rechnen weiter mit allen Zeilen
        QCOMPARE(t.displayText(2, 2), QStringLiteral("11:55"));
        // zu weit geblättert: bleibt am Ende
        t.setViewport(99, 2, true);
        QCOMPARE(t.viewFirst(), 4);
        // alles sichtbar = kein Ausschnitt
        t.setViewport(1, 10, true);
        QCOMPARE(t.viewCount(), 0);
        QVERIFY(std::abs(t.size().height() - full) < 1e-9);
        t.setViewport(1, 3, false);
        back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        loaded = node_cast<TableObject>(back.get());
        QCOMPARE(loaded->viewFirst(), 1);
        QCOMPARE(loaded->viewCount(), 3);
        QCOMPARE(loaded->viewHeader(), false);
    }

    // Grosse Excel-Datei (1200 x 100) lesen: schnell und vollständig
    void bigSpreadsheetReadsFast()
    {
        QByteArray sheetXml = "<?xml version='1.0'?><worksheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><sheetData>";
        for (int r = 0; r < 1200; ++r) {
            sheetXml += "<row r='" + QByteArray::number(r + 1) + "'>";
            for (int c = 0; c < 100; ++c)
                sheetXml += "<c r='" + tablecalc::columnName(c).toLatin1() + QByteArray::number(r + 1) + "'><v>" + QByteArray::number(r * 1000 + c) + "</v></c>";
            sheetXml += "</row>";
        }
        sheetXml += "</sheetData><mergeCells count='1'><mergeCell ref='B2:D2'/></mergeCells></worksheet>";
        mz_zip_archive z;
        mz_zip_zero_struct(&z);
        mz_zip_writer_init_heap(&z, 0, 4096);
        mz_zip_writer_add_mem(&z, "xl/worksheets/sheet1.xml", sheetXml.constData(), size_t(sheetXml.size()), MZ_DEFAULT_COMPRESSION);
        void* buf = nullptr;
        size_t size = 0;
        mz_zip_writer_finalize_heap_archive(&z, &buf, &size);
        const QByteArray xlsx(static_cast<const char*>(buf), qsizetype(size));
        mz_zip_writer_end(&z);
        QElapsedTimer timer;
        timer.start();
        const sheet::Data d = sheet::readXlsx(xlsx);
        const qint64 readMs = timer.restart();
        QCOMPARE(d.rows.size(), 1200);
        QCOMPARE(d.columns(), 100);
        QCOMPARE(d.rows[1199][99], QStringLiteral("1199099"));
        TableObject t(QSizeF(10, 10), 1, 1);
        t.applySheet(d);
        const qint64 applyMs = timer.restart();
        QCOMPARE(t.cell(1, 1).colSpan, 3);
        // verbundene Zellen nachschlagen: überall schnell (früher Suche über alle Zellen links oben)
        int covered = 0;
        for (int r = 0; r < t.rows(); ++r)
            for (int c = 0; c < t.columns(); ++c)
                covered += t.isCovered(r, c) ? 1 : 0;
        const qint64 coverMs = timer.restart();
        QCOMPARE(covered, 2);
        qInfo("1200 x 100 lesen %lld ms, übernehmen %lld ms, 120000 x isCovered %lld ms", readMs, applyMs, coverMs);
        if (!qEnvironmentVariableIsSet("VEK_NO_TIMING"))
            QVERIFY2(readMs < 3000 && applyMs < 3000 && coverMs < 500, qPrintable(QStringLiteral("%1 %2 %3").arg(readMs).arg(applyMs).arg(coverMs)));
    }

    // Ausschnitt mit Anfang und Ende für Zeilen und Spalten, mehrere feste Kopfzeilen/-spalten (ROKA 28.11.:
    // 1000 Zeilen verknüpft -> Griff unter dem Seitenrand; Anfang des Ausschnitts angeben können)
    void tableRowAndColumnWindow()
    {
        TableObject t(QSizeF(100, 100), 20, 10); // 10 x 5 mm
        for (int r = 0; r < 20; ++r)
            for (int c = 0; c < 10; ++c)
                t.setCellText(r, c, tablecalc::columnName(c) + QString::number(r + 1));
        TableObject::Window w;
        w.headRows = 3;
        w.firstRow = 10;
        w.rowCount = 4;
        w.headCols = 1;
        w.firstCol = 5;
        w.colCount = 2;
        t.setWindow(w);
        QCOMPARE(t.window(), w);
        QVERIFY(t.rowVisible(0) && t.rowVisible(2) && !t.rowVisible(3) && t.rowVisible(10) && t.rowVisible(13) && !t.rowVisible(14));
        QVERIFY(t.columnVisible(0) && !t.columnVisible(1) && t.columnVisible(5) && t.columnVisible(6) && !t.columnVisible(7));
        QVERIFY(std::abs(t.size().width() - 30) < 1e-9);  // Spalten A, F, G
        QVERIFY(std::abs(t.size().height() - 35) < 1e-9); // Zeilen 1-3 und 11-14
        QVERIFY(std::abs(t.headerHeight() - 15) < 1e-9 && std::abs(t.headerWidth() - 10) < 1e-9);
        // Zelle rechts neben der festen Spalte ist F, unter den Kopfzeilen Zeile 11
        QCOMPARE(t.cellAt(QPointF(12, 16)), (std::pair<int, int>{10, 5}));
        QVERIFY(std::abs(t.cellRect(10, 5).left() - 10) < 1e-9);
        // Linien nur für sichtbare Spalten: keine Linie rechts von der Tabelle
        QRectF lines;
        for (const QPainterPath& path : t.borderPaths())
            lines = lines.united(path.boundingRect());
        QVERIFY2(lines.right() <= 30 + 1e-9, qPrintable(QString::number(lines.right())));
        // Text nur aus dem Ausschnitt
        QRectF ink;
        for (const TextObject::Piece& piece : t.textPieces())
            ink = ink.united(piece.path.boundingRect());
        QVERIFY(ink.right() <= 30 && ink.bottom() <= 35);
        // Anfang des Fensters liegt hinter den festen Köpfen; zu weit -> am Ende; ganz = kein Ausschnitt
        w.firstRow = 1;
        t.setWindow(w);
        QCOMPARE(t.viewFirst(), 3);
        w.firstCol = 99;
        t.setWindow(w);
        QCOMPARE(t.viewFirstColumn(), 8);
        w.firstCol = 1;
        w.colCount = 9;
        t.setWindow(w);
        QCOMPARE(t.viewColumnCount(), 0);
        QVERIFY(std::abs(t.size().width() - 100) < 1e-9);
        // knappe Zeile mit einer Schrift mit grossem Zeilenabstand (Calibri aus Excel): der Text bleibt sichtbar
        {
            TableObject tight(QSizeF(30, 3.28), 1, 2);
            CharFormat f = tight.textFormat();
            f.family = QStringLiteral("Calibri");
            f.sizePt = 6.2;
            tight.setTextFormat(f);
            tight.setCellText(0, 0, QStringLiteral("Kopf A"));
            tight.setCellText(0, 1, QStringLiteral("1001"));
            QCOMPARE(tight.textPieces().size(), 2);
        }
        // gespeichert und alte Dateien (nur «viewHeader»)
        w.colCount = 3;
        t.setWindow(w);
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(back.get())->window(), t.window());
        QJsonObject old = serial::toJson(t);
        old.remove(QStringLiteral("headRows"));
        old[QStringLiteral("viewHeader")] = false;
        auto legacy = serial::fromJson(old, serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(legacy.get())->headerRows(), 0);
    }

    // Rahmen je Zelle und senkrechter Text (Arbeitszeitblatt, ROKA 28.11.)
    void tableBordersAndVerticalText()
    {
        TableObject t(QSizeF(30, 20), 2, 3); // Spalten 10 mm, Zeilen 10 mm
        // ohne eigene Rahmen: alles Gitter (Code 0)
        QHash<int, QPainterPath> b = t.borderPaths();
        QCOMPARE(b.keys(), QList<int>{0});
        auto length = [](const QPainterPath& p) {
            double l = 0;
            for (int i = 1; i < p.elementCount(); ++i)
                if (p.elementAt(i).isLineTo())
                    l += QLineF(p.elementAt(i - 1), p.elementAt(i)).length();
            return l;
        };
        QCOMPARE(length(b[0]), 4 * 20.0 + 3 * 30.0); // senkrecht 4x20, waagrecht 3x30
        // B1 unten kräftig, B2 oben dünn: dazwischen gilt die kräftigere Linie
        t.setCellBorder(0, 1, 2, 4);
        t.setCellBorder(1, 1, 0, 2);
        // Zelle A2 links keine Linie
        t.setCellBorder(1, 0, 3, 1);
        b = t.borderPaths();
        QVERIFY(b.contains(4) && !b.contains(2));
        QCOMPARE(length(b[4]), 10.0);
        QCOMPARE(length(b[0]), 4 * 20.0 + 3 * 30.0 - 10.0 - 10.0);
        QVERIFY(TableObject::borderWidth(4) > TableObject::borderWidth(3) && TableObject::borderWidth(3) > TableObject::borderWidth(2));
        // senkrechter Text: höher als breit, bleibt in der Zelle
        TableObject v(QSizeF(10, 30), 1, 1);
        v.setCellText(0, 0, QStringLiteral("Code"));
        QRectF flat;
        for (const TextObject::Piece& p : v.textPieces())
            flat = flat.united(p.path.boundingRect());
        v.setCellRotation(0, 0, 90);
        QRectF up;
        for (const TextObject::Piece& p : v.textPieces())
            up = up.united(p.path.boundingRect());
        QVERIFY2(up.height() > 2 * up.width() && up.height() > flat.height(), // waagrecht bricht das Wort in der schmalen Zelle um
                 qPrintable(QStringLiteral("waagrecht %1x%2, senkrecht %3x%4").arg(flat.width()).arg(flat.height()).arg(up.width()).arg(up.height())));
        QVERIFY(QRectF(0, 0, 10, 30).adjusted(-0.5, -0.5, 0.5, 0.5).contains(up));
        // gespeichert
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(back.get())->cell(0, 1).borders, (std::array<int, 4>{0, 0, 4, 0}));
        back = serial::fromJson(serial::toJson(v), serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(back.get())->cell(0, 0).rotate, 90);
    }

    // Weitere Funktionen (ROKA 28.11.): WENN, ZÄHLENWENN, SUMMEWENN, MITTELWERTWENN, AUF-/ABRUNDEN, MEDIAN,
    // PERZENTIL und P95, STABW, SORTIEREN (fliesst in die Zellen darunter), Text verbinden
    void tableFunctions()
    {
        using namespace tablecalc;
        const QLocale system;
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        const auto restore = qScopeGuard([&system] { QLocale::setDefault(system); });
        // A: Tag, B: Stunden
        TableObject t(QSizeF(80, 80), 12, 6);
        const QStringList days{QStringLiteral("Montag"), QStringLiteral("Dienstag"), QStringLiteral("Montag"), QStringLiteral("Freitag"), QStringLiteral("Montag")};
        const QStringList hours{QStringLiteral("8"), QStringLiteral("6,5"), QStringLiteral("9"), QStringLiteral("4"), QStringLiteral("7")};
        for (int i = 0; i < 5; ++i) {
            t.setCellText(i, 0, days[i]);
            t.setCellText(i, 1, hours[i]);
        }
        auto put = [&t](int r, const QString& f) { t.setCellText(r, 2, f); return t.displayText(r, 2); };
        QCOMPARE(put(0, QStringLiteral("=ZÄHLENWENN(A1:A5;\"Montag\")")), QStringLiteral("3"));
        QCOMPARE(put(1, QStringLiteral("=ZÄHLENWENN(B1:B5;\">6\")")), QStringLiteral("4"));
        QCOMPARE(put(2, QStringLiteral("=SUMMEWENN(A1:A5;\"Montag\";B1:B5)")), QStringLiteral("24"));
        QCOMPARE(put(3, QStringLiteral("=MITTELWERTWENN(A1:A5;\"Mo*\";B1:B5)")), QStringLiteral("8"));
        QCOMPARE(put(4, QStringLiteral("=COUNTIF(A1:A5;\"<>Montag\")")), QStringLiteral("2"));
        QCOMPARE(put(5, QStringLiteral("=WENN(B1>7;\"lang\";\"kurz\")")), QStringLiteral("lang"));
        QCOMPARE(put(6, QStringLiteral("=WENN(B4>7;\"lang\";\"kurz\")")), QStringLiteral("kurz"));
        QCOMPARE(put(7, QStringLiteral("=AUFRUNDEN(2,341;1)+ABRUNDEN(2,349;2)")), formatNumber(2.4 + 2.34));
        QCOMPARE(put(8, QStringLiteral("=MEDIAN(B1:B5)")), QStringLiteral("7"));
        QCOMPARE(put(9, QStringLiteral("=P95(B1:B5)")), formatNumber(8.8)); // Perzentil wie Excel (inklusiv)
        QCOMPARE(put(10, QStringLiteral("=PERZENTIL(B1:B5;0,5)")), QStringLiteral("7"));
        QCOMPARE(put(11, QStringLiteral("=\"Total: \"&SUMME(B1:B5)&\" h\"")), QStringLiteral("Total: ") + formatNumber(34.5) + QStringLiteral(" h"));
        t.setCellText(11, 3, QStringLiteral("=RUNDEN(STABW(B1:B5);3)"));
        QCOMPARE(t.displayText(11, 3), formatNumber(1.884));
        t.setCellText(10, 3, QStringLiteral("=MITTELWERT(B1:B5)-MIN(B1:B5)+MAX(B1:B5)*0"));
        QCOMPARE(t.displayText(10, 3), formatNumber(6.9 - 4));
        // SORTIEREN nach Spalte 2 absteigend: fliesst in die leeren Zellen D1:E5
        t.setCellText(0, 3, QStringLiteral("=SORTIEREN(A1:B5;2;-1)"));
        QCOMPARE(t.displayText(0, 3), QStringLiteral("Montag"));   // 9 Std.
        QCOMPARE(t.displayText(0, 4), QStringLiteral("9"));
        QCOMPARE(t.displayText(1, 4), QStringLiteral("8"));
        QCOMPARE(t.displayText(4, 3), QStringLiteral("Freitag"));  // 4 Std. zuletzt
        QCOMPARE(t.displayText(4, 4), QStringLiteral("4"));
        QCOMPARE(t.displayText(5, 4), QString());                  // ausserhalb
        // eine Formel kann das Ergebnis des Sortierens weiterverwenden
        t.setCellText(6, 5, QStringLiteral("=E1+E2"));
        QCOMPARE(t.displayText(6, 5), QStringLiteral("17"));
        // Text, der wie eine Zahl aussieht, rechnet mit; unbekannte Funktion
        t.setCellText(7, 5, QStringLiteral("=STABW.S(B1:B5)>1"));
        QCOMPARE(t.displayText(7, 5), QStringLiteral("1"));
        t.setCellText(8, 5, QStringLiteral("=GIBTSNICHT(1)"));
        QCOMPARE(t.displayText(8, 5), QStringLiteral("#NAME?"));

        // Mittelwert ohne Ausreisser: P0595 = Mittel der Werte zwischen 5. und 95. Perzentil; GESTUTZTMITTEL wie Excel
        TableObject u(QSizeF(40, 120), 22, 2);
        for (int i = 0; i < 20; ++i)
            u.setCellText(i, 0, QString::number(i + 1));
        u.setCellText(20, 1, QStringLiteral("=P0595(A1:A20)"));
        QCOMPARE(u.displayText(20, 1), formatNumber(10.5)); // 2..19
        u.setCellText(21, 1, QStringLiteral("=GESTUTZTMITTEL(A1:A20;0,2)"));
        QCOMPARE(u.displayText(21, 1), formatNumber(10.5)); // 3..18
        u.setCellText(19, 0, QStringLiteral("1000"));       // Ausreisser oben
        u.setCellText(0, 0, QStringLiteral("-500"));        // und unten
        u.setCellText(0, 1, QStringLiteral("=MITTELWERT(A1:A20)"));
        u.setCellText(1, 1, QStringLiteral("=P0595(A1:A20)"));
        QCOMPARE(u.displayText(1, 1), formatNumber(10.5)); // 2..19: Ausreisser fallen weg
        QVERIFY(u.displayText(0, 1) != u.displayText(1, 1));
    }

    // Zahlenformate wie in Excel und Datumsrechnung (ROKA 28.11.)
    // Excel-Import wie in Excel (ROKA 28.11.: «nicht wirklich ähnlich»): Spaltenbreiten, Zeilenhöhen, verbundene
    // Zellen, Schrift/Hintergrund/Rahmen, senkrechter Text, Excel-Zahlenformate, bedingte Formatierung und
    // gespeicherte Ergebnisse für Formeln, die TANGENTA nicht rechnen kann
    void spreadsheetLooksLikeExcel()
    {
        // Zahlen folgen der Region (16.12.2026): dieser Test erwartet die Schweizer Schreibweise, unabhängig vom Rechner
        struct LocaleBack {
            QLocale before;
            ~LocaleBack() { QLocale::setDefault(before); }
        } localeBack{QLocale()};
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        auto zip =[](const QList<std::pair<const char*, QByteArray>>& files) {
            mz_zip_archive z;
            mz_zip_zero_struct(&z);
            mz_zip_writer_init_heap(&z, 0, 4096);
            for (const auto& [name, data] : files)
                mz_zip_writer_add_mem(&z, name, data.constData(), size_t(data.size()), MZ_DEFAULT_COMPRESSION);
            void* buf = nullptr;
            size_t size = 0;
            mz_zip_writer_finalize_heap_archive(&z, &buf, &size);
            const QByteArray out(static_cast<const char*>(buf), qsizetype(size));
            mz_zip_writer_end(&z);
            return out;
        };
        const QByteArray styles =
            "<?xml version='1.0'?><styleSheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'>"
            "<numFmts count='3'><numFmt numFmtId='164' formatCode='[h]:mm;[RED]\\-[h]:mm'/><numFmt numFmtId='165' formatCode='dddd'/>"
            "<numFmt numFmtId='166' formatCode='dd/mm/yyyy'/></numFmts>"
            "<fonts count='2'><font><sz val='9'/><name val='Arial'/></font><font><b val='true'/><sz val='9'/><color rgb='FF0000FF'/><name val='Arial'/></font></fonts>"
            "<fills count='3'><fill><patternFill patternType='none'/></fill><fill><patternFill patternType='gray125'/></fill>"
            "<fill><patternFill patternType='solid'><fgColor rgb='FFCCCCCC'/><bgColor indexed='64'/></patternFill></fill></fills>"
            "<borders count='2'><border><left/><right/><top/><bottom/><diagonal/></border>"
            "<border><left style='thin'><color indexed='64'/></left><right style='medium'/><top/><bottom style='thick'/><diagonal/></border></borders>"
            "<cellStyleXfs count='1'><xf numFmtId='0' fontId='0' fillId='0' borderId='0'/></cellStyleXfs>"
            "<cellXfs count='5'><xf numFmtId='0' fontId='0' fillId='0' borderId='0' xfId='0'/>"
            "<xf numFmtId='164' fontId='0' fillId='0' borderId='0' xfId='0'/>"
            "<xf numFmtId='165' fontId='1' fillId='2' borderId='1' xfId='0'><alignment horizontal='center' vertical='center' textRotation='90'/></xf>"
            "<xf numFmtId='14' fontId='0' fillId='0' borderId='0' xfId='0'/>"
            "<xf numFmtId='166' fontId='0' fillId='0' borderId='0' xfId='0'/></cellXfs>"
            "<dxfs count='1'><dxf><fill><patternFill><bgColor rgb='FFFFFF00'/></patternFill></fill></dxf></dxfs></styleSheet>";
        const int serial = int(QDate(1899, 12, 30).daysTo(QDate(2026, 11, 28)));
        const QByteArray sheet = QByteArray(
            "<?xml version='1.0'?><worksheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'>"
            "<sheetViews><sheetView workbookViewId='0'><pane xSplit='1' ySplit='3' topLeftCell='B4' activePane='bottomRight' state='frozen'/>"
            "</sheetView></sheetViews><sheetFormatPr defaultRowHeight='12.75'/><cols><col min='1' max='1' width='10.66' customWidth='1'/>"
            "<col min='2' max='2' width='5.66' customWidth='1'/></cols><sheetData>"
            "<row r='1' ht='36' customHeight='1'><c r='A1' s='2' t='s'><v>0</v></c><c r='B1' s='2'/></row>"
            "<row r='2'><c r='A2' s='1'><v>0.5</v></c><c r='B2' s='1'><v>-0.25</v></c></row>"
            "<row r='3'><c r='A3' s='4'><f>DATE(2026,11,28)</f><v>") + QByteArray::number(serial) + QByteArray("</v></c>"
            "<c r='B3' t='str'><f>VLOOKUP(A3,Feiertage,2,FALSE())</f><v>Feiertag</v></c></row>"
            "<row r='4'><c r='A4' t='str'><f>IF(ISERROR(VLOOKUP(A3,Feiertage,2,FALSE())),&quot;leer&quot;,VLOOKUP(A3,Feiertage,2,FALSE()))</f><v>Feiertag</v></c>"
            "<c r='B4' s='1'><f>A2*2</f><v>1</v></c></row>"
            "<row r='5'><c r='A5' s='3'><v>") + QByteArray::number(serial) + QByteArray("</v></c><c r='C5' s='2'/></row>"
            "</sheetData><mergeCells count='1'><mergeCell ref='A1:B1'/></mergeCells>"
            "<conditionalFormatting sqref='A2:B2'><cfRule type='expression' priority='1' dxfId='0'><formula>A2&gt;0.3</formula></cfRule></conditionalFormatting>"
            "</worksheet>");
        const QByteArray xlsx = zip({{"xl/sharedStrings.xml", "<?xml version='1.0'?><sst xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><si><t>Titel</t></si></sst>"},
                                     {"xl/styles.xml", styles},
                                     {"xl/worksheets/sheet1.xml", sheet}});
        const sheet::Data d = sheet::readXlsx(xlsx);
        QVERIFY2(d.error.isEmpty(), qPrintable(d.error));
        // gestaltete leere Zelle C5 gehört dazu
        QCOMPARE(d.rows.size(), 5);
        QCOMPARE(d.columns(), 3);
        QCOMPARE(d.merges, (QList<QRect>{QRect(0, 0, 2, 1)}));
        // Excel-Breite 10.66 Zeichen = 79 Pixel = 20.9 mm; Höhe 36 pt = 12.7 mm
        QVERIFY2(std::abs(d.columnWidths.value(0) - 79 * 25.4 / 96) < 0.01, qPrintable(QString::number(d.columnWidths.value(0))));
        QVERIFY(std::abs(d.columnWidths.value(1) - 44 * 25.4 / 96) < 0.01);
        QVERIFY(std::abs(d.columnWidths.value(2) - 64 * 25.4 / 96) < 0.01);
        QVERIFY(std::abs(d.rowHeights.value(0) - 12.7) < 0.01);
        QVERIFY(std::abs(d.rowHeights.value(1) - 12.75 * 25.4 / 72) < 0.01);
        QCOMPARE(d.fontFamily, QStringLiteral("Arial"));
        QCOMPARE(d.fontSize, 9.0);
        QCOMPARE(d.frozenRows, 3); // «Fenster fixieren»: Vorgabe für feste Kopfzeilen
        QCOMPARE(d.frozenCols, 1);
        QCOMPARE(d.cached.value(sheet::Data::key(2, 1)), QStringLiteral("Feiertag"));
        const sheet::CellStyle head = d.styles.value(sheet::Data::key(0, 0));
        QVERIFY(head.bold && head.color && head.color->rgb() == qRgb(0, 0, 255));
        QVERIFY(head.fill && head.fill->rgb() == qRgb(0xcc, 0xcc, 0xcc));
        QCOMPARE(head.rotate, 90);
        QCOMPARE(head.align, 2);
        QCOMPARE(head.valign, 1);
        QCOMPARE(head.borders, (std::array<int, 4>{1, 3, 4, 2})); // oben keine, rechts mittel, unten kräftig, links dünn
        QCOMPARE(d.rules.size(), 1);

        TableObject t(QSizeF(60, 40), 1, 1);
        t.applySheet(d);
        QCOMPARE(t.rows(), 5);
        QCOMPARE(t.columns(), 3);
        QCOMPARE(t.cell(0, 0).colSpan, 2);
        QVERIFY(t.isCovered(0, 1));
        QVERIFY(std::abs(t.columnWidths()[0] - 79 * 25.4 / 96) < 0.01);
        QVERIFY(std::abs(t.rowHeights()[0] - 12.7) < 0.01);
        QCOMPARE(t.textFormat().sizePt, 9.0);
        QCOMPARE(t.cell(0, 0).rotate, 90);
        QVERIFY(t.cell(0, 0).bold);
        // ohne eigenen Rahmen in Excel: keine Linie (kein Gitter)
        QCOMPARE(t.cell(1, 0).borders, (std::array<int, 4>{1, 1, 1, 1}));
        // Zahlenformate: [h]:mm mit rotem negativem Abschnitt, Datum, Tagesname bleibt Text
        QCOMPARE(t.displayText(1, 0), QStringLiteral("12:00"));
        QCOMPARE(t.displayText(1, 1), QStringLiteral("-6:00"));
        QCOMPARE(t.displayText(3, 1), QStringLiteral("24:00")); // [h] zählt über 24 Stunden
        QCOMPARE(t.displayText(2, 0), QStringLiteral("28.11.2026"));
        QCOMPARE(t.displayText(4, 0), QStringLiteral("28.11.2026"));
        QCOMPARE(t.displayText(0, 0), QStringLiteral("Titel"));
        // SVERWEIS mit fremdem Bereich: Ergebnis aus der Datei, auch hinter ISTFEHLER
        QCOMPARE(t.displayText(2, 1), QStringLiteral("Feiertag"));
        QCOMPARE(t.displayText(3, 0), QStringLiteral("Feiertag"));
        // bedingte Formatierung: A2 (0.5 > 0.3) gelb, B2 nicht; Farbe des Zahlenformats: B2 rot
        QVERIFY(t.shownFill(1, 0) && t.shownFill(1, 0)->toQColor().rgb() == qRgb(255, 255, 0));
        QVERIFY(!t.shownFill(1, 1));
        bool red = false;
        for (const TextObject::Piece& p : t.textPieces())
            red = red || (p.color && p.color->toQColor().rgb() == qRgb(255, 0, 0)); // nur «-6:00» ist rot
        QVERIFY(red);
        // gespeichert mit Regeln und Ergebnissen
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        const auto* b = node_cast<TableObject>(back.get());
        QVERIFY(b->sameContent(t));
        QCOMPARE(b->displayText(3, 0), QStringLiteral("Feiertag"));
        QVERIFY(b->shownFill(1, 0).has_value());

        // Datumssystem 1904 (die Arbeitszeit-Datei), Designfarbe mit Tönung, eigene Schriftgrösse, Überlauf
        const QByteArray styles1904 =
            "<?xml version='1.0'?><styleSheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'>"
            "<fonts count='2'><font><sz val='10'/><name val='Arial'/></font><font><b val='true'/><sz val='12'/><name val='Arial'/></font></fonts>"
            "<fills count='3'><fill><patternFill patternType='none'/></fill><fill><patternFill patternType='gray125'/></fill>"
            "<fill><patternFill patternType='solid'><fgColor theme='0' tint='-0.05'/></patternFill></fill></fills>"
            "<borders count='2'><border/><border><left style='thin'><color rgb='FF808080'/></left><right/>"
            "<top style='hair'><color theme='0' tint='-0.25'/></top><bottom style='thick'/></border></borders>"
            "<cellXfs count='3'><xf numFmtId='0' fontId='0' fillId='0' borderId='0'/><xf numFmtId='14' fontId='1' fillId='0' borderId='0'/>"
            "<xf numFmtId='0' fontId='0' fillId='2' borderId='1'/></cellXfs></styleSheet>";
        const QByteArray theme =
            "<?xml version='1.0'?><a:theme xmlns:a='http://schemas.openxmlformats.org/drawingml/2006/main'><a:themeElements><a:clrScheme name='Office'>"
            "<a:dk1><a:sysClr val='windowText' lastClr='000000'/></a:dk1><a:lt1><a:sysClr val='window' lastClr='FFFFFF'/></a:lt1>"
            "<a:dk2><a:srgbClr val='1F497D'/></a:dk2><a:lt2><a:srgbClr val='EEECE1'/></a:lt2><a:accent1><a:srgbClr val='4F81BD'/></a:accent1>"
            "</a:clrScheme></a:themeElements></a:theme>";
        const QByteArray old = zip(
            {{"xl/workbook.xml", "<?xml version='1.0'?><workbook xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><workbookPr date1904='true'/></workbook>"},
             {"xl/theme/theme1.xml", theme},
             {"xl/styles.xml", styles1904},
             {"xl/worksheets/sheet1.xml",
              "<?xml version='1.0'?><worksheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><sheetData>"
              "<row r='1'><c r='A1' s='1'><f>DATE(Jahr,11,1)</f><v>44865</v></c><c r='B1' t='inlineStr'><is><t>Nettoarbeitstage: 20</t></is></c></row>"
              "<row r='2'><c r='A2' s='2'><v>44866</v></c></row></sheetData></worksheet>"}});
        const sheet::Data o = sheet::readXlsx(old);
        QVERIFY2(o.error.isEmpty(), qPrintable(o.error));
        QCOMPARE(o.cached.value(sheet::Data::key(0, 0)), QString::number(44865 + 1462));
        QCOMPARE(o.rows[1][0], QStringLiteral("44866")); // kein Datumsformat: bleibt
        const sheet::CellStyle grey = o.styles.value(sheet::Data::key(1, 0));
        QVERIFY2(grey.fill && grey.fill->rgb() == qRgb(0xf2, 0xf2, 0xf2), qPrintable(grey.fill ? grey.fill->name() : QStringLiteral("-")));
        // Linien: Haarlinie hellgrau (Design 0 -25 %), dünn grau, kräftig ohne Farbe (schwarz)
        QCOMPARE(TableObject::borderStyle(grey.borders[0]), 5);
        QVERIFY(TableObject::borderColor(grey.borders[0]) && TableObject::borderColor(grey.borders[0])->toQColor().rgb() == qRgb(0xbf, 0xbf, 0xbf));
        QCOMPARE(TableObject::borderStyle(grey.borders[3]), 2);
        QVERIFY(TableObject::borderColor(grey.borders[3])->toQColor().rgb() == qRgb(0x80, 0x80, 0x80));
        QCOMPARE(grey.borders[1], 1);
        QCOMPARE(grey.borders[2], 4);
        QVERIFY(TableObject::borderRank(grey.borders[0]) < TableObject::borderRank(grey.borders[3]));
        QVERIFY(TableObject::borderWidth(grey.borders[0]) < TableObject::borderWidth(2));
        TableObject ot(QSizeF(60, 20), 1, 1);
        ot.applySheet(o);
        bool hair = false;
        const QHash<int, QPainterPath> lines = ot.borderPaths();
        for (auto it = lines.cbegin(); it != lines.cend(); ++it)
            hair = hair || TableObject::borderStyle(it.key()) == 5;
        QVERIFY(hair);
        // Speichern und Öffnen behält Haarlinie und Farbe (vorher auf 0-4 geklemmt), auch beim Setzen von Hand
        {
            auto copy = serial::fromJson(serial::toJson(ot), serial::Ids::Keep);
            const auto* back = node_cast<TableObject>(copy.get());
            QVERIFY(back);
            QCOMPARE(back->cell(1, 0).borders, ot.cell(1, 0).borders);
            QCOMPARE(TableObject::borderStyle(back->cell(1, 0).borders[0]), 5);
            QVERIFY(TableObject::borderColor(back->cell(1, 0).borders[0]).has_value());
            TableObject manual(QSizeF(20, 10), 1, 1);
            const int red = TableObject::borderCode(3, Color(200, 30, 30));
            manual.setCellBorder(0, 0, 2, red);
            QCOMPARE(manual.cell(0, 0).borders[2], red);
            manual.setCellBorder(0, 0, 1, 9); // Stil 9 gibt es nicht: keine Linie
            QCOMPARE(manual.cell(0, 0).borders[1], 0);
        }
        QCOMPARE(ot.displayText(0, 0), QStringLiteral("01.11.2026"));
        QCOMPARE(ot.cell(0, 0).sizePt, 12.0);   // Titel grösser als die Tabellenschrift
        QCOMPARE(ot.cell(0, 1).sizePt, 0.0);    // wie die Tabelle
        QVERIFY(!ot.cell(0, 1).wrap);
        QVERIFY(ot.cellMargin() < TableObject::kCellMargin);
        // «Nettoarbeitstage: 20» ragt in die leere Zelle daneben statt umzubrechen
        ot.insertColumn(2);
        QRectF ink;
        for (const TextObject::Piece& piece : ot.textPieces())
            ink = ink.united(piece.path.boundingRect());
        QVERIFY2(ink.right() > ot.cellRect(0, 1).right(), qPrintable(QStringLiteral("%1 / %2").arg(ink.right()).arg(ot.cellRect(0, 1).right())));
        QVERIFY(ink.bottom() < ot.cellRect(1, 0).bottom() + 1); // eine Zeile, kein Umbruch nach unten

        // Formeln: Excel-Funktionen und Zahlenformate einzeln
        using namespace tablecalc;
        auto number = [](double x) { Value v; v.kind = Value::Kind::Number; v.number = x; return v; };
        QCOMPARE(formatExcel(number(0.427083333333333), QStringLiteral("h:mm")), QStringLiteral("10:15"));
        QCOMPARE(formatExcel(number(1.5), QStringLiteral("[h]:mm")), QStringLiteral("36:00"));
        QCOMPARE(formatExcel(number(0), QStringLiteral("[h]:mm;;;")), QString());
        QCOMPARE(formatExcel(number(0.25), QStringLiteral("[BLUE]\\+[h]:mm;[RED]\\-[h]:mm;;")), QStringLiteral("+6:00"));
        std::optional<QColor> color;
        formatExcel(number(-0.25), QStringLiteral("[BLUE]\\+[h]:mm;[RED]\\-[h]:mm;;"), &color);
        QVERIFY(color && color->rgb() == qRgb(255, 0, 0));
        QCOMPARE(formatExcel(number(25), QStringLiteral("0\" km\"")), QStringLiteral("25 km"));
        QCOMPARE(formatExcel(number(serial), QStringLiteral("dd")), QStringLiteral("28"));
        QCOMPARE(formatExcel(number(serial), QStringLiteral("dddd")), QLocale().dayName(6, QLocale::LongFormat));
        QCOMPARE(formatExcel(number(serial), QStringLiteral("mmmm\\ yyyy")), QLocale().monthName(11, QLocale::LongFormat) + QStringLiteral(" 2026"));
        QCOMPARE(formatExcel(number(2.5), QStringLiteral("0.00")), QStringLiteral("2.50"));
        QCOMPARE(formatExcel(number(1234.5), QStringLiteral("#,##0.00")), QStringLiteral("1’234.50"));
        // Tausendertrennung nach der Region des Systems (vorher nach der Oberflächensprache, Video 61)
        QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
        QCOMPARE(formatExcel(number(1234.5), QStringLiteral("#,##0.00")), QStringLiteral("1,234.50"));
        QCOMPARE(*parseNumber(QStringLiteral("1,234.50")), 1234.5);
        QLocale::setDefault(QLocale(QLocale::French, QLocale::Switzerland));
        QCOMPARE(formatExcel(number(1234.5), QStringLiteral("#,##0.00")), QString(QStringLiteral("1") + QChar(0x202f) + QStringLiteral("234,50")));
        QCOMPARE(*parseNumber(QString(QStringLiteral("1") + QChar(0x202f) + QStringLiteral("234,50"))), 1234.5);
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        QCOMPARE(shiftFormula(QStringLiteral("WEEKDAY($A4,2)=6"), 2, 3), QStringLiteral("WEEKDAY($A6,2)=6"));
        QCOMPARE(shiftFormula(QStringLiteral("OR(B4<>\"B4\",C$1)"), 1, 1), QStringLiteral("OR(C5<>\"B4\",D$1)"));
        TableObject f(QSizeF(60, 30), 3, 3);
        f.setCellText(0, 0, QStringLiteral("=DATE(2026,11,28)"));
        f.setCellText(0, 1, QStringLiteral("=WEEKDAY(A1,2)"));
        f.setCellText(0, 2, QStringLiteral("=WOCHENTAG(A1)"));
        f.setCellText(1, 0, QStringLiteral("=YEAR(A1)&\"-\"&MONTH(A1)&\"-\"&DAY(A1)"));
        f.setCellText(1, 1, QStringLiteral("=AND(1,OR(0,1),NOT(0))"));
        f.setCellText(1, 2, QStringLiteral("=IF(ISBLANK(C3),UPPER(\"ja\"),\"nein\")"));
        f.setCellText(2, 0, QStringLiteral("=ISERROR(1/0)"));
        f.setCellText(2, 1, QStringLiteral("=IFERROR(1/0,7)"));
        QCOMPARE(f.displayText(0, 0), QStringLiteral("28.11.2026"));
        QCOMPARE(f.displayText(0, 1), QStringLiteral("6"));  // Samstag
        QCOMPARE(f.displayText(0, 2), QStringLiteral("7"));  // So=1 … Sa=7
        QCOMPARE(f.displayText(1, 0), QStringLiteral("2026-11-28"));
        QCOMPARE(f.displayText(1, 1), QStringLiteral("1"));
        QCOMPARE(f.displayText(1, 2), QStringLiteral("JA"));
        QCOMPARE(f.displayText(2, 0), QStringLiteral("1"));
        QCOMPARE(f.displayText(2, 1), QStringLiteral("7"));
        // ohne gespeichertes Ergebnis bleibt der Fehler sichtbar
        f.setCellText(2, 2, QStringLiteral("=VLOOKUP(A1,Feiertage,2,FALSE())"));
        QCOMPARE(f.displayText(2, 2), QStringLiteral("#NAME?"));
    }

    void tableNumberFormats()
    {
        using namespace tablecalc;
        const QLocale system;
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        const auto restore = qScopeGuard([&system] { QLocale::setDefault(system); });
        QCOMPARE(*parseDate(QStringLiteral("28.11.2026")), double(QDate(1899, 12, 30).daysTo(QDate(2026, 11, 28))));
        QCOMPARE(*parseDate(QStringLiteral("1.2.26")), double(QDate(1899, 12, 30).daysTo(QDate(2026, 2, 1))));
        QVERIFY(!parseDate(QStringLiteral("31.02.2026")));
        // Schrägstrich: eindeutig, wenn ein Teil grösser als 12 ist (Video 61: englisches Calc)
        QCOMPARE(*parseDate(QStringLiteral("11/25/2026")), double(QDate(1899, 12, 30).daysTo(QDate(2026, 11, 25))));
        QCOMPARE(*parseDate(QStringLiteral("25/11/2026")), double(QDate(1899, 12, 30).daysTo(QDate(2026, 11, 25))));
        QCOMPARE(*parseDate(QStringLiteral("25/11/26")), double(QDate(1899, 12, 30).daysTo(QDate(2026, 11, 25))));
        QVERIFY(parseDate(QStringLiteral("11/02/2026")).has_value()); // je nach Gebietsschema 2. Nov. oder 11. Feb.
        QVERIFY(!parseDate(QStringLiteral("13/13/2026")));
        QVERIFY(!parseDate(QStringLiteral("12.5")));
        // Region de-CH: Schweizer Schreibweise mit typografischem Apostroph
        const QLocale locale(QLocale::German, QLocale::Switzerland);
        auto grouped = [&locale](double x, int d) {
            QLocale l = locale;
            l.setNumberOptions(QLocale::DefaultNumberOptions);
            return l.toString(x, 'f', d).replace(QChar(u'\''), QChar(0x2019)); // typografischer Apostroph wie im Menü
        };
        auto plain = [&locale](double x, int d) {
            QLocale l = locale;
            l.setNumberOptions(QLocale::OmitGroupSeparator);
            return l.toString(x, 'f', d);
        };
        TableObject t(QSizeF(80, 60), 8, 3);
        t.setCellText(0, 0, QStringLiteral("1234,5"));
        t.setCellNumberFormat(0, 0, QStringLiteral("n:2:1"));
        QCOMPARE(t.displayText(0, 0), grouped(1234.5, 2));
        t.setCellNumberFormat(0, 0, QStringLiteral("n:0:0"));
        QCOMPARE(t.displayText(0, 0), plain(1235, 0)); // kaufmännisch gerundet: 1234.5 -> 1235 (Qt rundet halbe auf gerade? geprüft)
        t.setCellText(1, 0, QStringLiteral("0,155"));
        t.setCellNumberFormat(1, 0, QStringLiteral("p:1"));
        QCOMPARE(t.displayText(1, 0), plain(15.5, 1) + QStringLiteral(" %"));
        t.setCellText(2, 0, QStringLiteral("=A1*2"));
        t.setCellNumberFormat(2, 0, QStringLiteral("c:2:CHF"));
        QCOMPARE(t.displayText(2, 0), QStringLiteral("CHF ") + grouped(2469, 2));
        QCOMPARE(t.displayText(2, 0), QStringLiteral("CHF 2’469.00"));
        {
            // Region Deutschland: deutsche Schreibweise, die fremde Währung CHF vorne (ROKA 16.12.2026; vorher fest
            // Schweizer Schreibweise, Video 54)
            QLocale::setDefault(QLocale(QLocale::German, QLocale::Germany));
            t.setCellText(7, 0, QStringLiteral("67.5"));
            t.setCellNumberFormat(7, 0, QStringLiteral("c:2:CHF"));
            const QString shown = t.displayText(7, 0);
            QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
            QCOMPARE(shown, QStringLiteral("CHF 67,50"));
            t.setCellText(7, 0, QString());
            t.setCellNumberFormat(7, 0, QString());
        }
        t.setCellNumberFormat(2, 0, QStringLiteral("c:2:EUR"));
        QCOMPARE(t.displayText(2, 0), grouped(2469, 2) + QStringLiteral(" €"));
        t.setCellText(3, 0, QStringLiteral("8:45"));
        t.setCellNumberFormat(3, 0, QStringLiteral("t:hms"));
        QCOMPARE(t.displayText(3, 0), QStringLiteral("8:45:00"));
        // Datum: Eingabe erkannt, Formate, Rechnen
        t.setCellText(4, 0, QStringLiteral("28.11.2026"));
        t.setCellText(5, 0, QStringLiteral("24.12.2026"));
        t.setCellText(4, 1, QStringLiteral("=A6-A5"));            // Tage dazwischen
        QCOMPARE(t.displayText(4, 1), QStringLiteral("26"));
        t.setCellText(5, 1, QStringLiteral("=A5+30"));            // Datum + Tage = Datum
        QCOMPARE(t.displayText(5, 1), QStringLiteral("28.12.2026"));
        t.setCellNumberFormat(5, 1, QStringLiteral("d:long"));
        // Monats- und Tagesnamen in der Systemsprache (wie die Oberfläche), nicht fest Deutsch
        QCOMPARE(t.displayText(5, 1), QLocale().toString(QDate(2026, 12, 28), QStringLiteral("d. MMMM yyyy")));
        t.setCellNumberFormat(4, 0, QStringLiteral("d:wd"));
        QCOMPARE(t.displayText(4, 0), QLocale().toString(QDate(2026, 11, 28), QStringLiteral("dddd, dd.MM.yyyy")));
        t.setCellNumberFormat(4, 0, QStringLiteral("d:dmyy"));
        QCOMPARE(t.displayText(4, 0), QStringLiteral("28.11.26"));
        t.setCellText(6, 1, QStringLiteral("=MAX(A5:A6)"));
        QCOMPARE(t.displayText(6, 1), QStringLiteral("24.12.2026"));
        // Text: bleibt, wie eingegeben (auch eine Formel)
        t.setCellText(7, 0, QStringLiteral("=1+1"));
        t.setCellNumberFormat(7, 0, QStringLiteral("x"));
        QCOMPARE(t.displayText(7, 0), QStringLiteral("=1+1"));
        QVERIFY(!t.isNumericCell(7, 0));
        QVERIFY(t.isNumericCell(2, 0) && t.isNumericCell(4, 0));
        // gespeichert
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(back.get())->cell(2, 0).numberFormat, QStringLiteral("c:2:EUR"));
    }

    void spreadsheetImport()
    {
        // CSV: Trennzeichen erkannt, Anführungszeichen, Umlaute
        const sheet::Data semi = sheet::readCsv(QStringLiteral("Name;Betrag\nÄpfel;12,5\n\"x;y\";3\n").toUtf8());
        QCOMPARE(semi.rows.size(), 3);
        QCOMPARE(semi.rows[1][0], QStringLiteral("Äpfel"));
        QCOMPARE(semi.rows[2][0], QStringLiteral("x;y"));
        const sheet::Data comma = sheet::readCsv("a,b\r\n1,2\r\n");
        QCOMPARE(comma.rows, (QList<QStringList>{{QStringLiteral("a"), QStringLiteral("b")}, {QStringLiteral("1"), QStringLiteral("2")}}));
        auto zip = [](const QList<std::pair<const char*, QByteArray>>& files) {
            mz_zip_archive z;
            mz_zip_zero_struct(&z);
            mz_zip_writer_init_heap(&z, 0, 4096);
            for (const auto& [name, data] : files)
                mz_zip_writer_add_mem(&z, name, data.constData(), size_t(data.size()), MZ_DEFAULT_COMPRESSION);
            void* buf = nullptr;
            size_t size = 0;
            mz_zip_writer_finalize_heap_archive(&z, &buf, &size);
            const QByteArray out(static_cast<const char*>(buf), qsizetype(size));
            mz_zip_writer_end(&z);
            return out;
        };
        // Excel: geteilte Texte (auch mit Formatläufen), Zahl, Formel
        const QByteArray xlsx = zip(
            {{"xl/sharedStrings.xml", "<?xml version='1.0'?><sst xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><si><t>Name</t></si><si><r><t>Bet</t></r><r><t>rag</t></r></si></sst>"},
             {"xl/worksheets/sheet1.xml",
              "<?xml version='1.0'?><worksheet xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'><sheetData>"
              "<row r='1'><c r='A1' t='s'><v>0</v></c><c r='B1' t='s'><v>1</v></c></row>"
              "<row r='2'><c r='A2'><v>12.5</v></c><c r='B2'><f>SUM(A2:A3)</f><v>20</v></c></row>"
              "<row r='3'><c r='A3'><v>7.5</v></c></row></sheetData></worksheet>"}});
        const sheet::Data x = sheet::readXlsx(xlsx);
        QVERIFY2(x.error.isEmpty(), qPrintable(x.error));
        QCOMPARE(x.rows, (QList<QStringList>{{QStringLiteral("Name"), QStringLiteral("Betrag")},
                                             {QStringLiteral("12.5"), QStringLiteral("=SUM(A2:A3)")},
                                             {QStringLiteral("7.5"), QString()}}));
        TableObject t(QSizeF(40, 20), 1, 1);
        t.setData(x.rows);
        QCOMPARE(t.displayText(1, 1), QStringLiteral("20"));
        // Calc: Formel in eigener Schreibweise, wiederholte Zellen und leere Zeilen
        const QByteArray ods = zip(
            {{"content.xml",
              "<?xml version='1.0'?><office:document-content xmlns:office='urn:oasis:names:tc:opendocument:xmlns:office:1.0' "
              "xmlns:table='urn:oasis:names:tc:opendocument:xmlns:table:1.0' xmlns:text='urn:oasis:names:tc:opendocument:xmlns:text:1.0'>"
              "<office:body><office:spreadsheet><table:table table:name='Blatt1'>"
              "<table:table-row><table:table-cell office:value-type='string'><text:p>Menge</text:p></table:table-cell>"
              "<table:table-cell table:number-columns-repeated='2' office:value-type='float' office:value='4'><text:p>4</text:p></table:table-cell></table:table-row>"
              "<table:table-row table:number-rows-repeated='2'><table:table-cell table:number-columns-repeated='1024'/></table:table-row>"
              "<table:table-row><table:table-cell table:formula='of:=SUM([.B1:.C1])' office:value-type='float' office:value='8'><text:p>8</text:p></table:table-cell></table:table-row>"
              "<table:table-row table:number-rows-repeated='1048570'><table:table-cell table:number-columns-repeated='1024'/></table:table-row>"
              "</table:table></office:spreadsheet></office:body></office:document-content>"}});
        const sheet::Data o = sheet::readOds(ods);
        QVERIFY2(o.error.isEmpty(), qPrintable(o.error));
        QCOMPARE(o.rows.size(), 4);
        QCOMPARE(o.columns(), 3);
        QCOMPARE(o.rows[0], (QStringList{QStringLiteral("Menge"), QStringLiteral("4"), QStringLiteral("4")}));
        QCOMPARE(o.rows[3][0], QStringLiteral("=SUM(B1:C1)"));
        t.setData(o.rows);
        QCOMPARE(t.displayText(3, 0), QStringLiteral("8"));

        // Mehrere Blätter (ROKA 28.11.): Namen lesen, ein bestimmtes Blatt wählen
        const QByteArray two = zip(
            {{"xl/workbook.xml", "<?xml version='1.0'?><workbook xmlns='http://schemas.openxmlformats.org/spreadsheetml/2006/main' "
                                 "xmlns:r='http://schemas.openxmlformats.org/officeDocument/2006/relationships'><sheets>"
                                 "<sheet name='Januar' sheetId='1' r:id='rId1'/><sheet name='Februar' sheetId='2' r:id='rId7'/></sheets></workbook>"},
             {"xl/_rels/workbook.xml.rels", "<?xml version='1.0'?><Relationships xmlns='http://schemas.openxmlformats.org/package/2006/relationships'>"
                                            "<Relationship Id='rId1' Target='worksheets/sheet1.xml'/><Relationship Id='rId7' Target='worksheets/feb.xml'/></Relationships>"},
             {"xl/worksheets/sheet1.xml", "<?xml version='1.0'?><worksheet><sheetData><row r='1'><c r='A1'><v>1</v></c></row></sheetData></worksheet>"},
             {"xl/worksheets/feb.xml", "<?xml version='1.0'?><worksheet><sheetData><row r='1'><c r='A1'><v>2</v></c><c r='B1'><v>3</v></c></row></sheetData></worksheet>"}});
        QCOMPARE(sheet::xlsxSheetNames(two), (QStringList{QStringLiteral("Januar"), QStringLiteral("Februar")}));
        QCOMPARE(sheet::readXlsx(two).rows, (QList<QStringList>{{QStringLiteral("1")}}));
        QCOMPARE(sheet::readXlsx(two, QStringLiteral("Februar")).rows, (QList<QStringList>{{QStringLiteral("2"), QStringLiteral("3")}}));
        QVERIFY(!sheet::readXlsx(two, QStringLiteral("März")).error.isEmpty());
        const QByteArray twoOds = zip(
            {{"content.xml",
              "<?xml version='1.0'?><office:document-content xmlns:office='urn:oasis:names:tc:opendocument:xmlns:office:1.0' "
              "xmlns:table='urn:oasis:names:tc:opendocument:xmlns:table:1.0' xmlns:text='urn:oasis:names:tc:opendocument:xmlns:text:1.0'>"
              "<office:body><office:spreadsheet>"
              "<table:table table:name='Januar'><table:table-row><table:table-cell office:value-type='float' office:value='1'/></table:table-row></table:table>"
              "<table:table table:name='Februar'><table:table-row><table:table-cell office:value-type='string'><text:p>Feb</text:p></table:table-cell>"
              "<table:table-cell office:value-type='float' office:value='5'/></table:table-row></table:table>"
              "</office:spreadsheet></office:body></office:document-content>"}});
        QCOMPARE(sheet::odsSheetNames(twoOds), (QStringList{QStringLiteral("Januar"), QStringLiteral("Februar")}));
        QCOMPARE(sheet::readOds(twoOds).rows, (QList<QStringList>{{QStringLiteral("1")}}));
        QCOMPARE(sheet::readOds(twoOds, QStringLiteral("Februar")).rows, (QList<QStringList>{{QStringLiteral("Feb"), QStringLiteral("5")}}));
        // Tabelle merkt sich das Blatt
        TableObject linked(QSizeF(20, 10), 1, 1);
        linked.setLink(QStringLiteral("C:/daten/zeiten.ods"), QStringLiteral("Februar"));
        auto back = serial::fromJson(serial::toJson(linked), serial::Ids::Keep);
        QCOMPARE(node_cast<TableObject>(back.get())->linkSheet(), QStringLiteral("Februar"));
    }

    // Künstlerische Striche als Zeichnung (ROKA 28.11.): Papier bleibt hell, Dunkles wird aus einzelnen Strichen
    // aufgebaut (Struktur statt glatter Fläche), Umrisse an den Kanten, Transparenz bleibt
    // Prüfstand für die Zeichnungen an einem echten Foto (nur mit VEK_ART_IN; Bilder nach VEK_SCREENSHOT_DIR)
    void artOnPhoto()
    {
        const QString path = qEnvironmentVariable("VEK_ART_IN");
        if (path.isEmpty())
            QSKIP("nur mit VEK_ART_IN");
        QImage photo(path);
        QVERIFY(!photo.isNull());
        const int width = qEnvironmentVariableIntValue("VEK_ART_WIDTH");
        if (width > 0)
            photo = photo.scaledToWidth(width, Qt::SmoothTransformation);
        const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        QString runtimeError;
        const bool runtime = matting::runtimeAvailable(&runtimeError);
        qInfo("Zeichenmodelle: %d (Laufzeit %d %s, Ordner %s, Line-Art %d, OpenSketch %d)", int(matting::drawingModelsReady()), int(runtime),
              qPrintable(runtimeError), qPrintable(matting::modelDirectory()), int(matting::modelPresent(matting::lineArtModel())),
              int(matting::modelPresent(matting::sketchModel())));
        const double k = photo.width() / 1536.0; // Regler beziehen sich auf die volle Breite
        // VEK_ART_ONLY=skizze,kohle,aquarell,impression: nur diese rechnen
        const QStringList only = qEnvironmentVariable("VEK_ART_ONLY").split(QLatin1Char(','), Qt::SkipEmptyParts);
        auto want = [&](const char* name) { return only.isEmpty() || only.contains(QLatin1String(name)); };
        auto keep = [&](const QImage& image, const QString& name) {
            QVERIFY(!image.isNull());
            if (!dir.isEmpty())
                image.save(dir + QStringLiteral("/foto-%1.png").arg(name));
        };
        QElapsedTimer t;
        t.start();
        if (want("skizze")) {
            keep(filters::pencilSketch(photo, 3 * k, 1), QStringLiteral("skizze"));
            qInfo("Skizzenblock %d x %d: %lld ms", photo.width(), photo.height(), t.restart());
        }
        if (want("kohle")) {
            keep(filters::charcoalDrawing(photo, 3 * k, 50, 1), QStringLiteral("kohle"));
            qInfo("Kohle: %lld ms", t.restart());
        }
        if (want("aquarell")) {
            filters::WatercolorSettings s;
            s.brushSize = 5 * k;
            keep(filters::watercolorStrokes(photo, s, 1), QStringLiteral("aquarell"));
            qInfo("Wasserfarben: %lld ms", t.restart());
        }
        if (only.contains(QLatin1String("varianten"))) {
            // was die Regler bewirken (nur auf Wunsch, dauert)
            const QList<std::pair<QString, filters::PencilSettings>> pencil = [&] {
                QList<std::pair<QString, filters::PencilSettings>> list;
                filters::PencilSettings s;
                s.strokeWidth = 3 * k;
                auto add = [&](const QString& name, auto change) {
                    filters::PencilSettings c = s;
                    change(c);
                    list.append({name, c});
                };
                add(QStringLiteral("skizze-details-10"), [](filters::PencilSettings& c) { c.details = 10; });
                add(QStringLiteral("skizze-details-90"), [](filters::PencilSettings& c) { c.details = 90; });
                add(QStringLiteral("skizze-locker-90-6B"), [](filters::PencilSettings& c) { c.looseness = 90; c.hardness = 95; });
                add(QStringLiteral("skizze-nur-linien"), [](filters::PencilSettings& c) { c.shading = 0; });
                add(QStringLiteral("skizze-hand-offen"), [](filters::PencilSettings& c) { c.direction = 100; c.openEdge = 70; c.lights = 80; });
                return list;
            }();
            for (const auto& [name, s] : pencil) {
                keep(filters::pencilSketch(photo, s, 1), name);
                qInfo("%s: %lld ms", qPrintable(name), t.restart());
            }
            filters::CharcoalSettings c;
            c.size = 3 * k;
            c.details = 15;
            c.smudge = 100;
            keep(filters::charcoalDrawing(photo, c, 1), QStringLiteral("kohle-sparsam-verwischt"));
            filters::WatercolorSettings w;
            w.brushSize = 5 * k;
            w.underdrawing = 0;
            w.openEdge = 70;
            w.lights = 70;
            keep(filters::watercolorStrokes(photo, w, 1), QStringLiteral("aquarell-offen-ohne-vorzeichnung"));
            qInfo("Kohle/Aquarell-Varianten: %lld ms", t.restart());
        }
        if (only.contains(QLatin1String("sicht"))) { // was das Bild «sieht»: Nähe, Motiv, Wichtigkeit
            const sight::View view = sight::look(photo);
            qInfo("Sicht: Tiefe aus Modell %d, Motiv aus Modell %d: %lld ms", int(view.depthFromModel), int(view.subjectFromModel), t.restart());
            if (!dir.isEmpty()) {
                view.nearness.save(dir + QStringLiteral("/sicht-naehe.png"));
                view.importance.save(dir + QStringLiteral("/sicht-wichtig.png"));
                if (!view.subject.isNull())
                    view.subject.save(dir + QStringLiteral("/sicht-motiv.png"));
            }
        }
        if (only.contains(QLatin1String("monetrand"))) { // wie im Effektdialog: Objektraster mit durchsichtigem Rand
            const int pad = photo.width() / 10;
            QImage framed(photo.width() + 2 * pad, photo.height() + 2 * pad, QImage::Format_ARGB32_Premultiplied);
            framed.fill(Qt::transparent);
            QPainter(&framed).drawImage(pad, pad, photo);
            filters::ImpressionismSettings s;
            s.strokeSize = 16 * k;
            s.style = 1;
            keep(filters::impressionismStrokes(framed, s, 1), QStringLiteral("monet-rand"));
            qInfo("Monet mit Rand: %lld ms", t.restart());
        }
        if (only.contains(QLatin1String("monet"))) { // nur Monet (Malweise «Impression, soleil levant»)
            filters::ImpressionismSettings s;
            s.strokeSize = 16 * k;
            s.style = 1;
            if (qEnvironmentVariableIsSet("VEK_ART_STROKE"))
                s.strokeSize = qEnvironmentVariable("VEK_ART_STROKE").toDouble() * k;
            if (qEnvironmentVariableIsSet("VEK_ART_LOOSE"))
                s.looseness = qEnvironmentVariable("VEK_ART_LOOSE").toDouble();
            if (qEnvironmentVariableIsSet("VEK_ART_TEXTURE"))
                s.paintTexture = qEnvironmentVariable("VEK_ART_TEXTURE").toDouble();
            keep(filters::impressionismStrokes(photo, s, 1), QStringLiteral("monet"));
            qInfo("Monet: %lld ms", t.restart());
        }
        if (want("impression")) {
            for (int style = 0; style <= 7; ++style) {
                filters::ImpressionismSettings s;
                s.strokeSize = 16 * k;
                s.style = style;
                keep(filters::impressionismStrokes(photo, s, 1), QStringLiteral("impression-%1").arg(style));
                qInfo("Impressionismus Stil %d: %lld ms", style, t.restart());
            }
        }
    }

    void drawnArtStrokes()
    {
        using namespace filters;
        // weisses Papier, dunkles Quadrat, mittelgrauer Kreis
        QImage img(240, 180, QImage::Format_ARGB32);
        img.fill(Qt::white);
        {
            QPainter p(&img);
            p.fillRect(QRect(30, 40, 80, 80), QColor(40, 40, 40));
            p.setBrush(QColor(150, 150, 150));
            p.setPen(Qt::NoPen);
            p.drawEllipse(QPointF(175, 90), 40, 40);
        }
        auto stats = [](const QImage& o, const QRect& r) {
            double sum = 0, sum2 = 0;
            int n = 0;
            for (int y = r.top(); y <= r.bottom(); ++y)
                for (int x = r.left(); x <= r.right(); ++x) {
                    const double v = qGray(o.pixel(x, y)) / 255.0;
                    sum += v;
                    sum2 += v * v;
                    ++n;
                }
            const double mean = sum / n;
            return std::pair<double, double>{mean, std::sqrt(std::max(0.0, sum2 / n - mean * mean))};
        };
        const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        const QList<std::pair<const char*, QImage>> drawn{{"skizze", pencilSketch(img, 2, 1)}, {"kohle", charcoalDrawing(img, 2, 50, 1)}};
        for (const auto& [name, o] : drawn) {
            if (!dir.isEmpty())
                o.save(dir + QStringLiteral("/strich-%1.png").arg(QLatin1String(name)));
            const auto [paperMean, paperDev] = stats(o, QRect(150, 10, 80, 20)); // leeres Papier oben rechts
            const auto [darkMean, darkDev] = stats(o, QRect(45, 55, 50, 50));   // im dunklen Quadrat
            const QString info = QStringLiteral("%1: Papier %2/%3, dunkel %4/%5").arg(QLatin1String(name)).arg(paperMean, 0, 'f', 2)
                                     .arg(paperDev, 0, 'f', 3).arg(darkMean, 0, 'f', 2).arg(darkDev, 0, 'f', 3);
            qInfo("%s", qPrintable(info));
            QVERIFY2(paperMean > 0.85, qPrintable(info));
            QVERIFY2(darkMean < 0.6, qPrintable(info));
            QVERIFY2(darkDev > 0.04, qPrintable(info)); // Striche und Korn, keine glatte Fläche
            QVERIFY2(darkMean < paperMean - 0.3, qPrintable(info));
        }
        // Skizze: Umriss an der linken Kante des Quadrats dunkler als die Schraffur daneben im Papier
        const QImage sketch = drawn[0].second;
        const auto [edgeMean, edgeDev] = stats(sketch, QRect(27, 60, 6, 40));
        const auto [besideMean, besideDev] = stats(sketch, QRect(8, 60, 10, 40));
        QVERIFY2(edgeMean < besideMean - 0.1, qPrintable(QStringLiteral("Kante %1, daneben %2").arg(edgeMean).arg(besideMean)));
        // Impressionismus: Farbe bleibt, aber aus Strichen (Struktur in der flachen Fläche)
        QImage flat(160, 120, QImage::Format_ARGB32);
        flat.fill(QColor(180, 120, 60));
        {
            QPainter p(&flat);
            p.fillRect(QRect(80, 0, 80, 120), QColor(60, 110, 180));
        }
        const QImage paint = impressionismStrokes(flat, 8, 50, 0, 40, 1);
        if (!dir.isEmpty())
            paint.save(dir + QStringLiteral("/strich-impressionismus.png"));
        const QColor left(paint.pixel(30, 60)), right(paint.pixel(130, 60));
        QVERIFY2(left.red() > left.blue() && right.blue() > right.red(), qPrintable(left.name() + QLatin1Char(' ') + right.name()));
        int lo = 255, hi = 0;
        for (int x = 5; x < 70; ++x) {
            const int v = QColor(paint.pixel(x, 60)).value();
            lo = std::min(lo, v);
            hi = std::max(hi, v);
        }
        QVERIFY2(hi - lo > 12, qPrintable(QStringLiteral("%1..%2").arg(lo).arg(hi)));
        // Transparenz bleibt
        QImage clear(60, 40, QImage::Format_ARGB32);
        clear.fill(Qt::transparent);
        for (const QImage& o : {pencilSketch(clear, 2), charcoalDrawing(clear, 2, 50), impressionismStrokes(clear, 6, 30, 0, 40)})
            QCOMPARE(qAlpha(o.pixel(30, 20)), 0);
        // gleich für gleichen seed, anders für einen anderen
        QCOMPARE(pencilSketch(img, 2, 5), pencilSketch(img, 2, 5));
        QVERIFY(pencilSketch(img, 2, 5) != pencilSketch(img, 2, 6));
    }

    // Vorschaubilder der künstlerischen Effekte (nur mit VEK_ART_PREVIEW_DIR und VEK_ART_PREVIEW_SRC)
    void bitmapArtPreview()
    {
        const QString dir = qEnvironmentVariable("VEK_ART_PREVIEW_DIR");
        const QString srcPath = qEnvironmentVariable("VEK_ART_PREVIEW_SRC");
        if (dir.isEmpty() || srcPath.isEmpty())
            QSKIP("nur für Sichtprüfung");
        using namespace filters;
        QImage src(srcPath);
        QVERIFY(!src.isNull());
        if (src.width() > 2000)
            src = src.scaledToWidth(2000, Qt::SmoothTransformation);
        using Fn = std::function<QImage(const QImage&)>;
        const QList<std::pair<const char*, Fn>> all{
            {"posterize", [](const QImage& i) { return posterize(i, 6); }},
            {"soften", [](const QImage& i) { return soften(i, 50); }},
            {"impressionism", [](const QImage& i) { return impressionism(i, 16, 30, 0); }},
            {"impressionism_renoir", [](const QImage& i) { return impressionismStrokes(i, 12, 30, 0, 0); }},
            {"impressionism_drawn", [](const QImage& i) { return impressionismStrokes(i, 16, 30, 0, 40); }},
            {"impressionism_monet", [](const QImage& i) { return impressionismStrokes(i, 16, 40, 0, 100); }},
            {"watercolor_detail", [](const QImage& i) { return watercolorStrokes(i, 5, 50, 50, 0, 0); }},
            {"watercolor_drawn", [](const QImage& i) { return watercolorStrokes(i, 5, 50, 50, 0, 40); }},
            {"watercolor_loose", [](const QImage& i) { return watercolorStrokes(i, 5, 50, 70, 0, 100); }},
            {"sketch_drawn", [](const QImage& i) { return pencilSketch(i, 3); }},
            {"charcoal_drawn", [](const QImage& i) { return charcoalDrawing(i, 3, 50); }},
            {"watercolor", [](const QImage& i) { return watercolor(i, 5, 50, 50, 0); }},
            {"scraperboard", [](const QImage& i) { return scraperboard(i, 50, 50, false); }},
            {"scraperboard_color", [](const QImage& i) { return scraperboard(i, 50, 50, true); }},
            {"wavypaper", [](const QImage& i) { return wavyPaper(i, 50, true); }},
            {"wavypaper_gray", [](const QImage& i) { return wavyPaper(i, 50, false); }},
            {"fabric", [](const QImage& i) { return fabric(i, 16, 50, 0, 0); }},
            {"glassblock", [](const QImage& i) { return glassBlock(i, 60, 60); }},
            {"smokedglass", [](const QImage& i) { return smokedGlass(i, Color(32, 32, 32), 50, 20); }},
            {"smokedglass_blue", [](const QImage& i) { return smokedGlass(i, Color(40, 80, 160), 60, 30); }},
            {"duotone", [](const QImage& i) { return duotone(i, Color(0, 0, 0), Color(150, 95, 40), 50, 16); }},
            {"straighten", [](const QImage& i) { return straighten(i, 6, true); }},
            {"rotate3d", [](const QImage& i) { return rotate3d(i, 20, 20); }},
            {"perspective", [](const QImage& i) { return perspective(i, 40, 0); }}};
        const QString only = qEnvironmentVariable("VEK_ART_PREVIEW_ONLY");
        for (const auto& [name, fn] : all) {
            if (!only.isEmpty() && !only.split(',').contains(QLatin1String(name)))
                continue;
            QElapsedTimer t;
            t.start();
            const QImage out = fn(src);
            qInfo("%s: %lld ms (%dx%d)", name, t.elapsed(), src.width(), src.height());
            QVERIFY(out.convertToFormat(QImage::Format_ARGB32).save(dir + "/" + name + ".png"));
        }
    }

    void impositionLayouts()
    {
        using namespace impose;
        const QSizeF a5(148, 210);
        // Seiten nach ihrer Lage auf dem Bogen: Zeile für Zeile von oben links
        auto pagesOf = [](const Side& side) {
            QList<Placement> sorted = side.pages;
            std::sort(sorted.begin(), sorted.end(), [](const Placement& a, const Placement& b) {
                return std::abs(a.trim.top() - b.trim.top()) > 0.1 ? a.trim.top() < b.trim.top() : a.trim.left() < b.trim.left();
            });
            QList<int> out;
            for (const Placement& p : sorted)
                out << p.page;
            return out;
        };
        // 16 A5-Seiten als Heft auf A4 quer, Drucker wendet an der kurzen Kante
        Settings s;
        s.layout = Layout::Booklet;
        s.paper = QSizeF(210, 297);
        s.flip = Flip::ShortEdge;
        Result r = arrange(s, 16, a5);
        QVERIFY2(r.ok(), qPrintable(r.error));
        QCOMPARE(r.sheet, QSizeF(297, 210));
        QVERIFY(!r.warning.isEmpty()); // 296 mm auf 297 mm: randlos
        QCOMPARE(r.sheets.size(), 4);
        QVERIFY(r.duplex);
        QCOMPARE(pagesOf(r.sheets[0].front), (QList<int>{15, 0}));  // Seite 16 | Seite 1
        QCOMPARE(pagesOf(r.sheets[0].back), (QList<int>{1, 14}));   // Seite 2 | Seite 15
        QCOMPARE(pagesOf(r.sheets[3].front), (QList<int>{9, 6}));
        QCOMPARE(pagesOf(r.sheets[3].back), (QList<int>{7, 8}));    // Heftmitte: 8 | 9
        // Beide Seiten im Block mittig, Bund ohne Abstand
        QCOMPARE(r.sheets[0].front.pages[0].trim.right(), r.sheets[0].front.pages[1].trim.left());
        QCOMPARE(r.sheets[0].front.pages[0].trim.left(), (297 - 296) / 2.0);
        // Jede Seite genau einmal
        QList<int> all;
        for (const Sheet& sh : r.sheets)
            all << pagesOf(sh.front) << pagesOf(sh.back);
        std::sort(all.begin(), all.end());
        for (int i = 0; i < 16; ++i)
            QCOMPARE(all[i], i);
        // Schnittmarken nur aussen, keine im Bund; Falzmarke im Bund
        const double spine = r.sheets[0].front.pages[0].trim.right();
        for (const QLineF& l : r.sheets[0].front.cropMarks)
            QVERIFY(!(qFuzzyCompare(l.x1(), spine) && qFuzzyCompare(l.x2(), spine)));
        QCOMPARE(r.sheets[0].front.foldMarks.size(), 2);
        QCOMPARE(r.sheets[0].front.foldMarks[0].x1(), spine);
        // Lange Kante: Rückseite steht auf dem Kopf
        s.flip = Flip::LongEdge;
        r = arrange(s, 16, a5);
        QCOMPARE(pagesOf(r.sheets[0].back), (QList<int>{14, 1}));
        QCOMPARE(r.sheets[0].back.pages[0].rotation, 180);
        QCOMPARE(r.sheets[0].back.pages[1].rotation, 180);
        // 10 Seiten: auf 12 ergänzt, Leerseiten am Ende
        s.flip = Flip::ShortEdge;
        r = arrange(s, 10, a5);
        QCOMPARE(r.pageCount, 12);
        QCOMPARE(r.blankPages, 2);
        QCOMPARE(pagesOf(r.sheets[0].front), (QList<int>{-1, 0}));
        // Bundzuwachs: innerster Bogen ganz verschoben, äusserster nicht
        s.creep = 1.0;
        r = arrange(s, 16, a5);
        QCOMPARE(r.sheets[0].front.pages[1].shift, 0.0);
        QCOMPARE(r.sheets[3].front.pages[0].shift, 1.0);   // linke Seite nach rechts zum Bund
        QCOMPARE(r.sheets[3].front.pages[1].shift, -1.0);
        s.creep = 0.0;
        // A4-Seiten passen als Heft nicht auf A4, wohl aber auf A3 (mit Rand)
        r = arrange(s, 8, QSizeF(210, 297));
        QVERIFY(!r.ok());
        s.paper = QSizeF(297, 420);
        r = arrange(s, 8, QSizeF(140, 200));
        QVERIFY(r.ok() && r.warning.isEmpty());
        s.paper = QSizeF(210, 297);

        // Falzbogen 8 Seiten: 16 A5 auf A3 geht nur bündig (ohne Kopfbeschnitt und Anschnitt)
        s.layout = Layout::Signature8;
        s.paper = QSizeF(297, 420);
        s.flip = Flip::LongEdge; // Bogen hoch: lange Kante = senkrechte Achse, Rückseite nicht gedreht
        r = arrange(s, 16, a5);
        QVERIFY2(r.ok() && !r.warning.isEmpty(), qPrintable(r.error));
        s.gap = 6;
        s.bleed = 3;
        QVERIFY(!arrange(s, 16, a5).ok());
        // ... mit Kopfbeschnitt 6 mm und 3 mm Anschnitt auf SRA3
        s.paper = QSizeF(320, 450);
        r = arrange(s, 16, a5);
        QVERIFY2(r.ok() && r.warning.isEmpty(), qPrintable(r.error));
        QCOMPARE(r.sheet, QSizeF(320, 450));
        QCOMPARE(r.sheets.size(), 2);
        // Bogen 1 (aussen): Seiten 1-4 und 13-16; vorn 13↓ 4↓ / 16 1, hinten 3↓ 14↓ / 2 15
        QCOMPARE(pagesOf(r.sheets[0].front), (QList<int>{12, 3, 15, 0}));
        QCOMPARE(pagesOf(r.sheets[0].back), (QList<int>{2, 13, 1, 14}));
        QCOMPARE(r.sheets[0].front.pages[0].rotation, 180);
        QCOMPARE(r.sheets[0].front.pages[2].rotation, 0);
        QCOMPARE(pagesOf(r.sheets[1].front), (QList<int>{8, 7, 11, 4}));
        // Kopf: obere Reihe endet 6 mm über der unteren, Anschnitt dort höchstens 3 mm
        QCOMPARE(r.sheets[0].front.pages[2].trim.top() - r.sheets[0].front.pages[0].trim.bottom(), 6.0);
        QCOMPARE(r.sheets[0].front.pages[0].bleed.bottom(), 3.0);
        QCOMPARE(r.sheets[0].front.pages[0].bleed.right(), 0.0); // Bund
        // Hintereinander (Klebebindung): Bogen 1 = Seiten 1-8
        s.nested = false;
        r = arrange(s, 16, a5);
        QCOMPARE(pagesOf(r.sheets[0].front), (QList<int>{4, 3, 7, 0}));
        QCOMPARE(pagesOf(r.sheets[1].front), (QList<int>{12, 11, 15, 8}));

        // Visitenkarten 85 x 55 auf A4: hoch 2 x 5 = 10 Nutzen
        s = Settings();
        s.layout = Layout::StepRepeat;
        s.paper = QSizeF(210, 297);
        s.gap = 0;
        r = arrange(s, 2, QSizeF(85, 55));
        QVERIFY(r.ok());
        QCOMPARE(r.sheets.size(), 2);
        QCOMPARE(r.sheets[0].front.pages.size(), 10);
        QCOMPARE(r.sheets[1].front.pages[7].page, 1);
        QVERIFY(!r.sheets[0].hasBack);
        // Mehrfachnutzen der Reihe nach, 2 x 2 fest
        s.layout = Layout::NUp;
        s.columns = 2;
        s.rows = 2;
        r = arrange(s, 5, QSizeF(90, 120));
        QCOMPARE(r.sheets.size(), 2);
        QCOMPARE(pagesOf(r.sheets[1].front), (QList<int>{4}));
    }


    // Kombination aufheben bei Grafiktext: Zeilen, dann Wörter, dann Zeichen; Lage bleibt
    void textBreakApart()
    {
        TextObject text(TextObject::Kind::Artistic);
        text.setPlainText(QStringLiteral("Erste Zeile\n\nZweite"), CharFormat(QStringLiteral("Arial"), 20));
        text.setTransform(QTransform().translate(10, 20).rotate(-30));
        auto lines = text.breakApart();
        QCOMPARE(int(lines.size()), 2); // leere Zeile fällt weg
        QCOMPARE(lines[0]->plainText(), QStringLiteral("Erste Zeile"));
        QCOMPARE(lines[1]->plainText(), QStringLiteral("Zweite"));
        QPainterPath all;
        for (const auto& l : lines)
            all.addPath(l->path());
        const QRectF a = all.boundingRect();
        const QRectF b = text.path().boundingRect();
        QVERIFY(std::abs(a.left() - b.left()) < 0.02 && std::abs(a.top() - b.top()) < 0.02
                && std::abs(a.right() - b.right()) < 0.02 && std::abs(a.bottom() - b.bottom()) < 0.02);
        auto words = lines[0]->breakApart();
        QCOMPARE(int(words.size()), 2);
        QCOMPARE(words[1]->plainText(), QStringLiteral("Zeile"));
        auto chars = words[1]->breakApart();
        QCOMPARE(int(chars.size()), 5);
        QVERIFY(chars[4]->breakApart().empty());
        // Mengentext bleibt ganz
        TextObject frame(TextObject::Kind::Paragraph, QSizeF(50, 50));
        frame.setPlainText(QStringLiteral("a\nb"));
        QVERIFY(frame.breakApart().empty());
    }
    // --- Ecken: Abrunden, Ausbuchten, Abschrägen ----------------------------------------------
private:
    static SubPath polyPath(const QList<QPointF>& pts, bool closed = true)
    {
        SubPath sp;
        sp.closed = closed;
        for (const QPointF& p : pts)
            sp.nodes.append(CurveNode{p});
        return sp;
    }

    // Grösste Abweichung der Kurve vom Kreis (center, r) im Bereich der Ecke (Abstand < near zur Ecke)
    static double circleDeviation(const QList<SubPath>& paths, const QPointF& corner, double nearDist,
                                  const QPointF& center, double r)
    {
        const QPainterPath path = CurveObject::toPainterPath(paths);
        double worst = 0.0;
        for (int i = 0; i <= 2000; ++i) {
            const QPointF p = path.pointAtPercent(i / 2000.0);
            if (QLineF(p, corner).length() < nearDist)
                worst = std::max(worst, std::abs(QLineF(p, center).length() - r));
        }
        return worst;
    }

private slots:

    void cornersFilletTriangle()
    {
        // Gleichseitiges Dreieck, Seite 100; Abrunden mit 10 mm
        const double h = 100.0 * std::sqrt(3.0) / 2.0;
        const QList<SubPath> tri{polyPath({QPointF(0, h), QPointF(100, h), QPointF(50, 0)})};
        const QList<SubPath> r = pathops::applyCorners(tri, pathops::CornerOp::Fillet, 10.0);
        QCOMPARE(r.size(), 1);
        QVERIFY(r[0].closed);
        // je Ecke zwei Tangentenpunkte + ein Zwischenknoten (Bogen 120° in zwei Stücken)
        QCOMPARE(r[0].nodes.size(), 9);
        // Tangentenpunkte 10/tan(30°) = 17,32 mm von der Ecke entfernt, auf den Kanten
        const double d = 10.0 / std::tan(std::numbers::pi / 6.0);
        bool found = false;
        for (const CurveNode& n : r[0].nodes)
            found = found || QLineF(n.point, QPointF(d, h)).length() < 1e-6;
        QVERIFY(found);
        // Mittelpunkt der Rundung auf der Winkelhalbierenden, 20 mm von der Ecke
        const QPointF center(d, h - 10.0);
        const double dev = circleDeviation(r, QPointF(0, h), d * 0.95, center, 10.0);
        QVERIFY2(dev < 0.02, qPrintable(QString::number(dev)));
        // Fläche: Dreieck minus drei Zwickel (r²·(√3 − π/3) je Ecke)
        const QRectF b = CurveObject::toPainterPath(r).boundingRect();
        QVERIFY(std::abs(b.left() - (center.x() - 10.0)) < 0.01);
        QVERIFY(std::abs(b.bottom() - h) < 1e-6);
        // Die Tangentenpunkte sind glatte Knoten
        for (const CurveNode& n : r[0].nodes)
            QCOMPARE(n.kind, NodeKind::Smooth);
    }

    void cornersChamferAndScallopSquare()
    {
        const QList<SubPath> sq{polyPath({QPointF(0, 0), QPointF(40, 0), QPointF(40, 40), QPointF(0, 40)})};
        const QList<SubPath> ch = pathops::applyCorners(sq, pathops::CornerOp::Chamfer, 5.0);
        QCOMPARE(ch[0].nodes.size(), 8);
        for (const CurveNode& n : ch[0].nodes)
            QVERIFY(!n.curveIn);
        QVERIFY(!CurveObject::toPainterPath(ch).contains(QPointF(1, 1)));
        QVERIFY(CurveObject::toPainterPath(ch).contains(QPointF(3, 3)));
        bool cut = false;
        for (const CurveNode& n : ch[0].nodes)
            cut = cut || QLineF(n.point, QPointF(5, 0)).length() < 1e-9;
        QVERIFY(cut);

        // Ausbuchten: Viertelkreis um die Ecke, nach innen gewölbt
        const QList<SubPath> sc = pathops::applyCorners(sq, pathops::CornerOp::Scallop, 8.0);
        QCOMPARE(sc[0].nodes.size(), 8);
        const double dev = circleDeviation(sc, QPointF(0, 0), 7.9, QPointF(0, 0), 8.0);
        QVERIFY2(dev < 0.02, qPrintable(QString::number(dev)));
        const QPainterPath sp = CurveObject::toPainterPath(sc);
        QVERIFY(!sp.contains(QPointF(5, 5)));  // innerhalb des Ausschnitts
        QVERIFY(sp.contains(QPointF(7, 7)));   // ausserhalb des Kreises
        QVERIFY(sp.contains(QPointF(20, 20)));
    }

    void cornersClampAndSkip()
    {
        // Riesiger Radius: auf die halbe Seite begrenzt, aus dem Quadrat wird ein Kreis
        const QList<SubPath> sq{polyPath({QPointF(0, 0), QPointF(40, 0), QPointF(40, 40), QPointF(0, 40)})};
        const QList<SubPath> big = pathops::applyCorners(sq, pathops::CornerOp::Fillet, 500.0);
        const double dev = circleDeviation(big, QPointF(20, 20), 100.0, QPointF(20, 20), 20.0);
        QVERIFY2(dev < 0.05, qPrintable(QString::number(dev)));

        // Nur gewählte Knoten; offene Enden bleiben; glatte Knoten bleiben
        const QList<SubPath> one = pathops::applyCorners(sq, pathops::CornerOp::Fillet, 5.0, {NodeRef{0, 2}});
        QCOMPARE(one[0].nodes.size(), 5); // 3 unveränderte Ecken + 2 Tangentenpunkte (90° = ein Bogenstück)
        const QList<SubPath> open{polyPath({QPointF(0, 0), QPointF(40, 0), QPointF(40, 40)}, false)};
        const QList<SubPath> o = pathops::applyCorners(open, pathops::CornerOp::Chamfer, 5.0);
        QCOMPARE(o[0].nodes.size(), 4);
        QCOMPARE(o[0].nodes.first().point, QPointF(0, 0));
        QCOMPARE(o[0].nodes.last().point, QPointF(40, 40));
        SubPath smooth = sq[0];
        for (CurveNode& n : smooth.nodes)
            n.kind = NodeKind::Smooth;
        QCOMPARE(pathops::applyCorners({smooth}, pathops::CornerOp::Fillet, 5.0), QList<SubPath>{smooth});
        // Gerade Fortsetzung (kein Knick) bleibt unverändert
        const QList<SubPath> straight{polyPath({QPointF(0, 0), QPointF(10, 0), QPointF(20, 0)}, false)};
        QCOMPARE(pathops::applyCorners(straight, pathops::CornerOp::Fillet, 5.0), straight);
    }

    void cornersLineCurveCorner()
    {
        // Ecke zwischen einer Linie und einem Kurvensegment: Ergebnis glatt an beiden Übergängen
        SubPath sp = polyPath({QPointF(0, 0), QPointF(50, 0)}, false);
        CurveNode end{QPointF(50, 50)};
        end.curveIn = true;
        end.c1 = QPointF(60, 15);
        end.c2 = QPointF(60, 35);
        sp.nodes.append(end);
        const QList<SubPath> r = pathops::applyCorners({sp}, pathops::CornerOp::Fillet, 6.0);
        QVERIFY(r[0].nodes.size() >= 4);
        QCOMPARE(r[0].nodes.first().point, QPointF(0, 0));
        QVERIFY(QLineF(r[0].nodes.last().point, QPointF(50, 50)).length() < 1e-6);
        // Der Knick ist weg: an jedem neuen Knoten stimmen die Richtungen überein
        const QPainterPath path = CurveObject::toPainterPath(r);
        for (int i = 1; i < 200; ++i) {
            const double a = path.angleAtPercent((i - 1) / 200.0), b = path.angleAtPercent(i / 200.0);
            double diff = std::abs(a - b);
            diff = std::min(diff, 360.0 - diff);
            QVERIFY2(diff < 10.0, qPrintable(QStringLiteral("%1: %2").arg(i).arg(diff)));
        }
    }

    void polygonNodeShapeRoundTrip()
    {
        PolygonObject p(QSizeF(100, 100), PolygonObject::Kind::Polygon, 6, 0);
        QCOMPARE(p.shapeNodes().size(), 12);
        const QPainterPath plain = p.localPath();
        PolygonObject::NodeShape s;
        s.outerScale = 1.0;
        s.innerScale = 0.5;
        p.setNodeShape(s);
        // Seitenmitten nach innen: geschwungenes Polygon, Ecken bleiben
        QVERIFY(p.localPath() != plain);
        QVERIFY(!p.localPath().contains(QPointF(50 + 40, 50))); // vorher innen
        QVERIFY(plain.contains(QPointF(50 + 40, 50)));
        QVERIFY(std::abs(p.shapeNodes()[0].y() - 0.0) < 1e-9);
        const std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(p));
        const auto* q = node_cast<PolygonObject>(copy.get());
        QVERIFY(q);
        QCOMPARE(q->nodeShape(), s);
        QCOMPARE(q->localPath(), p.localPath());
        // Ohne Bearbeitung wird nichts geschrieben
        QVERIFY(!serial::properties(PolygonObject(QSizeF(10, 10), PolygonObject::Kind::Star, 5, 50)).contains(QStringLiteral("nodeShape")));
    }

    void curveTransformNodes()
    {
        CurveObject c({polyPath({QPointF(0, 0), QPointF(10, 0), QPointF(10, 10)}, false)});
        c.setSegmentCurve(NodeRef{0, 2}, true);
        const QPointF c1 = c.node(NodeRef{0, 2}).c1;
        QTransform rot;
        rot.rotate(90);
        c.transformNodes({NodeRef{0, 1}, NodeRef{0, 2}}, rot);
        QVERIFY(QLineF(c.node(NodeRef{0, 1}).point, QPointF(0, 10)).length() < 1e-9);
        QVERIFY(QLineF(c.node(NodeRef{0, 2}).point, QPointF(-10, 10)).length() < 1e-9);
        QVERIFY(QLineF(c.node(NodeRef{0, 2}).c1, rot.map(c1)).length() < 1e-9);
        QCOMPARE(c.node(NodeRef{0, 0}).point, QPointF(0, 0)); // nicht gewählt

        // Ein Eckknoten allein: auch die Steuerpunkte am Nachbarknoten drehen mit (Schlaufe wie beim Vorbild)
        CurveObject sq({polyPath({QPointF(0, 0), QPointF(3, 0), QPointF(3, 3), QPointF(0, 3)}, true)});
        sq.setSegmentCurve(NodeRef{0, 2}, true); // (3,0) -> (3,3)
        sq.setSegmentCurve(NodeRef{0, 3}, true); // (3,3) -> (0,3)
        const QPointF far1 = sq.node(NodeRef{0, 2}).c1, far2 = sq.node(NodeRef{0, 3}).c2;
        QTransform half;
        half.translate(1.5, 1.5);
        half.rotate(180);
        half.translate(-1.5, -1.5);
        sq.transformNodes({NodeRef{0, 2}}, half);
        QVERIFY(QLineF(sq.node(NodeRef{0, 2}).point, QPointF(0, 0)).length() < 1e-9);
        QVERIFY(QLineF(sq.node(NodeRef{0, 2}).c1, half.map(far1)).length() < 1e-9);
        QVERIFY(QLineF(sq.node(NodeRef{0, 3}).c2, half.map(far2)).length() < 1e-9);
        QCOMPARE(sq.node(NodeRef{0, 1}).point, QPointF(3, 0));
    }

    // --- Smart-Füllung: planares Netz aus offenen und geschlossenen Linien -----------------
private:
    static QList<SubPath> pathsOf(const QPainterPath& p) { return CurveObject::fromPath(p)->subPaths(); }
    static QList<SubPath> circlePaths(const QPointF& c, double r)
    {
        QPainterPath p;
        p.addEllipse(c, r, r);
        return pathsOf(p);
    }
    static QList<SubPath> rectPaths(const QRectF& r)
    {
        QPainterPath p;
        p.addRect(r);
        return pathsOf(p);
    }
    static SubPath linePath(const QPointF& a, const QPointF& b) { return SubPath{{CurveNode{a}, CurveNode{b}}, false}; }
    // Fläche (Löcher gegenläufig) fein abgetastet
    static double areaOf(const QList<SubPath>& face)
    {
        double sum = 0;
        for (const QPolygonF& poly : vek::pathops::flattenFine(CurveObject::toPainterPath(face), 0.05)) {
            double a = 0;
            for (int i = 0; i < poly.size(); ++i)
                a += poly[i].x() * poly[(i + 1) % poly.size()].y() - poly[(i + 1) % poly.size()].x() * poly[i].y();
            sum += a / 2;
        }
        return std::abs(sum);
    }

private slots:
    void arrangementPieSlicesFromOpenLines()
    {
        using vek::pathops::Arrangement;
        // Kreis, von zwei offenen Linien (über den Rand hinaus) geviertelt: die Stummel draussen zählen nicht
        QList<SubPath> paths = circlePaths(QPointF(50, 50), 20);
        paths << linePath(QPointF(20, 50), QPointF(80, 50)) << linePath(QPointF(50, 20), QPointF(50, 80));
        const Arrangement arr(paths);
        QCOMPARE(arr.faceCount(), 4);
        const QList<SubPath> slice = arr.faceAt(QPointF(60, 40));
        QCOMPARE(slice.size(), 1);
        QVERIFY(slice.first().closed);
        QVERIFY2(std::abs(areaOf(slice) - M_PI * 400 / 4) < 0.5, qPrintable(QString::number(areaOf(slice))));
        // Der Bogen bleibt eine Bézierkurve
        QVERIFY(std::any_of(slice.first().nodes.begin(), slice.first().nodes.end(), [](const CurveNode& n) { return n.curveIn; }));
        QVERIFY(slice.first().nodes.size() <= 6);
        QVERIFY(CurveObject::toPainterPath(slice).boundingRect().adjusted(-0.01, -0.01, 0.01, 0.01).contains(QRectF(50, 30, 20, 20)));
        // Ausserhalb aller Maschen: nichts
        QVERIFY(arr.faceAt(QPointF(5, 5)).isEmpty());
        QVERIFY(arr.faceAt(QPointF(75, 50.5)).isEmpty()); // neben dem Stummel ausserhalb

        // Windrad: drei Linien durch die Mitte -> sechs Stücke
        QList<SubPath> wheel = circlePaths(QPointF(0, 0), 10);
        for (int k = 0; k < 3; ++k) {
            const double a = k * M_PI / 3;
            wheel << linePath(QPointF(-12 * std::cos(a), -12 * std::sin(a)), QPointF(12 * std::cos(a), 12 * std::sin(a)));
        }
        const Arrangement w(wheel);
        QCOMPARE(w.faceCount(), 6);
        QVERIFY(std::abs(areaOf(w.faceAt(QPointF(5 * std::cos(0.5), 5 * std::sin(0.5)))) - M_PI * 100 / 6) < 0.3);
    }

    void arrangementDanglingAndGaps()
    {
        using vek::pathops::Arrangement;
        // Linie, die im Rechteck endet, teilt nichts
        QList<SubPath> paths = rectPaths(QRectF(0, 0, 100, 50));
        paths << linePath(QPointF(20, 25), QPointF(50, 25));
        const Arrangement a(paths);
        QCOMPARE(a.faceCount(), 1);
        QVERIFY(std::abs(areaOf(a.faceAt(QPointF(30, 10))) - 5000) < 0.5);
        // Diagonale teilt in zwei Dreiecke
        paths << linePath(QPointF(0, 0), QPointF(100, 50));
        const Arrangement b(paths);
        QCOMPARE(b.faceCount(), 2);
        QVERIFY(std::abs(areaOf(b.faceAt(QPointF(80, 10))) - 2500) < 0.5);
        QVERIFY(std::abs(areaOf(b.faceAt(QPointF(10, 40))) - 2500) < 0.5);
        // Kleine Lücke an beiden Enden: innerhalb der Toleranz geschlossen, sonst nicht
        QList<SubPath> gap = rectPaths(QRectF(0, 0, 100, 50));
        gap << linePath(QPointF(50, 0.1), QPointF(50, 49.85));
        QVERIFY(std::abs(areaOf(Arrangement(gap, 0.25).faceAt(QPointF(25, 25))) - 2500) < 0.5);
        QVERIFY(std::abs(areaOf(Arrangement(gap, 0.0).faceAt(QPointF(25, 25))) - 5000) < 0.5);
        // Ecke aus zwei offenen Linien mit Lücke zwischen den Enden plus Rahmen
        QList<SubPath> corner = rectPaths(QRectF(0, 0, 100, 100));
        corner << linePath(QPointF(0, 60), QPointF(39.9, 60)) << linePath(QPointF(40, 60.1), QPointF(40, 100));
        QVERIFY(std::abs(areaOf(Arrangement(corner, 0.25).faceAt(QPointF(20, 80))) - 1600) < 1.0);
        // Gleiche Linie doppelt und zwei Rechtecke mit gemeinsamer Kante
        QList<SubPath> dup = rectPaths(QRectF(0, 0, 50, 50));
        dup << rectPaths(QRectF(50, 0, 50, 50)) << rectPaths(QRectF(0, 0, 50, 50)) << linePath(QPointF(0, 25), QPointF(50, 25))
            << linePath(QPointF(0, 25), QPointF(50, 25));
        const Arrangement d(dup);
        QVERIFY(std::abs(areaOf(d.faceAt(QPointF(75, 25))) - 2500) < 0.5);
        QVERIFY(std::abs(areaOf(d.faceAt(QPointF(25, 10))) - 1250) < 0.5);
    }

    void arrangementHolesAndRings()
    {
        using vek::pathops::Arrangement;
        // Quadrat mit zwei Kreisen darin (berühren nichts): Klick daneben -> Quadrat mit Loch
        QList<SubPath> paths = rectPaths(QRectF(0, 0, 100, 100));
        paths << circlePaths(QPointF(50, 50), 30) << circlePaths(QPointF(50, 50), 10);
        const Arrangement a(paths);
        const QList<SubPath> outer = a.faceAt(QPointF(5, 5));
        QCOMPARE(outer.size(), 2); // Rand + ein Loch (der innere Kreis liegt im äusseren)
        QVERIFY2(std::abs(areaOf(outer) - (10000 - M_PI * 900)) < 1.0, qPrintable(QString::number(areaOf(outer))));
        QVERIFY(!CurveObject::toPainterPath(outer).contains(QPointF(50, 50)));
        // Ring zwischen den Kreisen
        const QList<SubPath> ring = a.faceAt(QPointF(50, 25));
        QCOMPARE(ring.size(), 2);
        QVERIFY(std::abs(areaOf(ring) - M_PI * 800) < 1.0);
        QVERIFY(CurveObject::toPainterPath(ring).contains(QPointF(50, 25)));
        QVERIFY(!CurveObject::toPainterPath(ring).contains(QPointF(50, 50)));
        QVERIFY(std::abs(areaOf(a.faceAt(QPointF(50, 50))) - M_PI * 100) < 0.5);

        // Ring, von einer Linie in zwei Hälften geteilt (Buchstabe "G")
        QList<SubPath> g = circlePaths(QPointF(50, 50), 30);
        g << circlePaths(QPointF(50, 50), 15) << linePath(QPointF(10, 50), QPointF(90, 50));
        const Arrangement ga(g);
        const QList<SubPath> half = ga.faceAt(QPointF(50, 27));
        QCOMPARE(half.size(), 1);
        QVERIFY2(std::abs(areaOf(half) - M_PI * (900 - 225) / 2) < 1.0, qPrintable(QString::number(areaOf(half))));

        // Steg: ein Kreis im Quadrat, durch eine Linie mit dem Rand verbunden -> Loch trotzdem frei
        QList<SubPath> bridge = rectPaths(QRectF(0, 0, 100, 100));
        bridge << circlePaths(QPointF(50, 50), 10) << linePath(QPointF(0, 50), QPointF(40, 50));
        const QList<SubPath> around = Arrangement(bridge).faceAt(QPointF(80, 80));
        QVERIFY2(std::abs(areaOf(around) - (10000 - M_PI * 100)) < 1.0, qPrintable(QString::number(areaOf(around))));
        QVERIFY(!CurveObject::toPainterPath(around).contains(QPointF(50, 50)));
    }

    void arrangementCurvedBoundaries()
    {
        using vek::pathops::Arrangement;
        // Rechteck, von einer S-Kurve (offen, Bézier) in zwei gleiche Hälften geteilt
        QList<SubPath> paths = rectPaths(QRectF(0, 0, 100, 60));
        SubPath wave;
        wave.nodes << CurveNode{QPointF(-10, 30)} << CurveNode{QPointF(110, 30), true, QPointF(40, -20), QPointF(60, 80)};
        paths << wave;
        const Arrangement a(paths);
        QCOMPARE(a.faceCount(), 2);
        const QList<SubPath> top = a.faceAt(QPointF(90, 5));
        QVERIFY2(std::abs(areaOf(top) - 3000) < 1.0, qPrintable(QString::number(areaOf(top))));
        QVERIFY(std::any_of(top.first().nodes.begin(), top.first().nodes.end(), [](const CurveNode& n) { return n.curveIn; }));
        QVERIFY(top.first().nodes.size() <= 8);
        // Zwei sich kreuzende Wellen und ein Kreis darüber: jeder Punkt liegt in einer Masche,
        // die Flächen aller Maschen ergeben zusammen das Rechteck
        QList<SubPath> mix = rectPaths(QRectF(0, 0, 100, 60));
        SubPath wave2;
        wave2.nodes << CurveNode{QPointF(-10, 20)} << CurveNode{QPointF(110, 40), true, QPointF(30, 90), QPointF(70, -30)};
        mix << wave << wave2 << circlePaths(QPointF(50, 30), 12);
        const Arrangement m(mix);
        QVERIFY(m.faceCount() >= 8);
        double total = 0;
        QList<QPainterPath> seen;
        for (int y = 1; y < 60; y += 2)
            for (int x = 1; x < 100; x += 2) {
                const QPointF p(x + 0.37, y + 0.21);
                if (std::any_of(seen.begin(), seen.end(), [&p](const QPainterPath& s) { return s.contains(p); }))
                    continue;
                const QList<SubPath> f = m.faceAt(p);
                QVERIFY2(!f.isEmpty(), qPrintable(QStringLiteral("%1,%2").arg(x).arg(y)));
                seen << CurveObject::toPainterPath(f);
                total += areaOf(f);
            }
        QVERIFY2(std::abs(total - 6000) < 3.0, qPrintable(QString::number(total)));
        // Viele Linien und Kreise (die Linien laufen alle durch einen Punkt): schnell genug
        QList<SubPath> many = rectPaths(QRectF(0, 0, 200, 200));
        for (int k = 0; k < 150; ++k) {
            many << linePath(QPointF(0, k * 1.3 + 2), QPointF(200, 200 - k * 1.1));
            many << circlePaths(QPointF(10 + k, 100 + (k % 7) * 10), 8);
        }
        QElapsedTimer timer;
        timer.start();
        const Arrangement big(many);
        QVERIFY(!big.faceAt(QPointF(150, 30)).isEmpty());
        QVERIFY2(timer.elapsed() < 2000, qPrintable(QString::number(timer.elapsed())));
    }

    // --- Mischmodi, Innenschatten, gedrehte Extrusion -----------------------------------------
    void blendModeMath()
    {
        using blending::composite;
        auto near = [](QRgb a, QRgb b) {
            return std::abs(qRed(a) - qRed(b)) <= 1 && std::abs(qGreen(a) - qGreen(b)) <= 1 && std::abs(qBlue(a) - qBlue(b)) <= 1
                   && std::abs(qAlpha(a) - qAlpha(b)) <= 1;
        };
        auto text = [](QRgb c) { return QStringLiteral("(%1,%2,%3,%4)").arg(qRed(c)).arg(qGreen(c)).arg(qBlue(c)).arg(qAlpha(c)); };
        const QRgb back = qRgb(200, 100, 50);
        struct Case {
            BlendMode mode;
            QRgb source;
            QRgb expected;
        };
        const Case cases[] = {
            {BlendMode::Normal, qRgb(10, 20, 30), qRgb(10, 20, 30)},
            {BlendMode::Multiply, qRgb(128, 255, 0), qRgb(100, 100, 0)},
            {BlendMode::Screen, qRgb(100, 100, 100), qRgb(222, 161, 130)},
            {BlendMode::Darken, qRgb(100, 150, 25), qRgb(100, 100, 25)},
            {BlendMode::Lighten, qRgb(100, 150, 25), qRgb(200, 150, 50)},
            {BlendMode::Difference, qRgb(50, 150, 25), qRgb(150, 50, 25)},
            {BlendMode::Exclusion, qRgb(255, 0, 255), qRgb(55, 100, 205)},
            {BlendMode::Add, qRgb(100, 100, 100), qRgb(255, 200, 150)},
            {BlendMode::Subtract, qRgb(50, 150, 25), qRgb(150, 0, 25)},
            {BlendMode::Divide, qRgb(255, 200, 100), qRgb(200, 128, 128)},
            {BlendMode::Red, qRgb(7, 8, 9), qRgb(7, 100, 50)},
            {BlendMode::Blue, qRgb(7, 8, 9), qRgb(200, 100, 9)},
            {BlendMode::And, qRgb(0xf0, 0x0f, 0xff), qRgb(200 & 0xf0, 100 & 0x0f, 50)},
            {BlendMode::Xor, qRgb(0xff, 0, 0), qRgb(200 ^ 0xff, 100, 50)},
            {BlendMode::Invert, qRgb(1, 2, 3), qRgb(55, 155, 205)},
            {BlendMode::Overlay, qRgb(128, 128, 128), qRgb(200, 100, 50)},
            {BlendMode::HardLight, qRgb(0, 255, 128), qRgb(0, 255, 50)},
        };
        for (const Case& c : cases) {
            const QRgb got = composite(c.mode, back, c.source);
            QVERIFY2(near(got, c.expected), qPrintable(blending::id(c.mode) + QLatin1Char(' ') + text(got) + QStringLiteral(" != ") + text(c.expected)));
        }
        // Nicht trennbar: Farbe/Helligkeit tauschen Farbton und Helligkeit (W3C)
        const QRgb gray = qRgb(128, 128, 128), red = qRgb(255, 0, 0);
        QVERIFY2(near(composite(BlendMode::Color, gray, red), qRgb(255, 74, 74)), qPrintable(text(composite(BlendMode::Color, gray, red))));
        QVERIFY2(near(composite(BlendMode::Luminosity, red, gray), qRgb(255, 74, 74)), qPrintable(text(composite(BlendMode::Luminosity, red, gray))));
        // Farbton von Rot auf grünem Untergrund: Rot mit Sättigung und Helligkeit des Grüns
        const QRgb hue = composite(BlendMode::Hue, qRgb(0, 128, 0), red);
        QVERIFY2(qRed(hue) > 100 && qGreen(hue) < 40 && qBlue(hue) < 40, qPrintable(text(hue)));
        // Sättigung von Grau: Untergrund wird grau
        const QRgb sat = composite(BlendMode::Saturation, qRgb(200, 50, 50), gray);
        QVERIFY2(qRed(sat) == qGreen(sat) && qGreen(sat) == qBlue(sat), qPrintable(text(sat)));
        // Halbdurchsichtige Quelle (vormultipliziert): Multiplizieren zur Hälfte
        const QRgb half = composite(BlendMode::Multiply, qRgb(255, 255, 255), qRgba(64, 0, 0, 128));
        QVERIFY2(near(half, qRgb(191, 127, 127)), qPrintable(text(half)));
        // Dahinter: Objekt nur, wo der Untergrund durchsichtig ist
        QCOMPARE(composite(BlendMode::Behind, back, qRgb(0, 0, 255)), back);
        QVERIFY(near(composite(BlendMode::Behind, 0u, qRgb(0, 0, 255)), qRgb(0, 0, 255)));
        // layerPixel normal darübergelegt ergibt dasselbe wie composite, für alle Modi
        auto over = [](QRgb dst, QRgb src) {
            const double k = 1.0 - qAlpha(src) / 255.0;
            return qRgba(int(std::lround(qRed(src) + qRed(dst) * k)), int(std::lround(qGreen(src) + qGreen(dst) * k)),
                         int(std::lround(qBlue(src) + qBlue(dst) * k)), int(std::lround(qAlpha(src) + qAlpha(dst) * k)));
        };
        for (BlendMode m : blending::all())
            for (QRgb src : {qRgb(30, 200, 90), qRgba(20, 60, 10, 128), qRgba(0, 0, 0, 0)})
                for (QRgb dst : {back, qRgba(50, 50, 0, 100), qRgb(255, 255, 255)}) {
                    const QRgb a = over(dst, blending::layerPixel(m, dst, src)), b = composite(m, dst, src);
                    QVERIFY2(std::abs(qRed(a) - qRed(b)) <= 2 && std::abs(qGreen(a) - qGreen(b)) <= 2 && std::abs(qBlue(a) - qBlue(b)) <= 2
                                 && std::abs(qAlpha(a) - qAlpha(b)) <= 2,
                             qPrintable(blending::id(m) + QLatin1Char(' ') + text(a) + QStringLiteral(" != ") + text(b)));
                }
        // Kennungen eindeutig, Hin und zurück
        QSet<QString> ids;
        for (BlendMode m : blending::all()) {
            QCOMPARE(blending::fromId(blending::id(m)), std::optional<BlendMode>(m));
            ids.insert(blending::id(m));
            QVERIFY(!blending::label(m).isEmpty());
        }
        QCOMPARE(ids.size(), int(blending::all().size()));
        QVERIFY(blending::all().size() >= 27);
        QCOMPARE(blending::cssName(BlendMode::Multiply), QStringLiteral("multiply"));
        // Ganzes Bild
        QImage src(2, 1, QImage::Format_ARGB32_Premultiplied), dst(2, 1, QImage::Format_ARGB32_Premultiplied);
        src.setPixel(0, 0, qRgb(128, 255, 0));
        src.setPixel(1, 0, 0);
        dst.fill(back);
        const QImage l = blending::layer(BlendMode::Multiply, src, dst);
        QVERIFY(near(l.pixel(0, 0), qRgb(100, 100, 0)));
        QCOMPARE(qAlpha(l.pixel(1, 0)), 0);
    }

    void blendAlongPath()
    {
        // Zwei Kreise mit radialem Verlauf, überblendet entlang eines Bogens
        auto circle = [](const QPointF& at, const Color& inner) {
            auto e = std::make_unique<EllipseObject>(QSizeF(10, 10));
            e->setTransform(QTransform::fromTranslate(at.x() - 5, at.y() - 5));
            Style s;
            s.fill = Fill::gradient(Fill::Type::Radial, inner, Color(0, 40, 60));
            s.stroke.reset();
            e->setStyle(s);
            return e;
        };
        BlendObject blend;
        blend.setSteps(9);
        attachDetachedChild(blend, circle(QPointF(0, 0), Color(255, 255, 255)));
        attachDetachedChild(blend, circle(QPointF(100, 0), Color(0, 200, 220)));
        QPainterPath arc(QPointF(0, 0));
        arc.cubicTo(QPointF(0, 80), QPointF(100, 80), QPointF(100, 0));
        // Ohne Pfad: Stufen auf der Geraden, Verlauf bleibt Verlauf
        QList<std::shared_ptr<CurveObject>> steps = blend.intermediates();
        QCOMPARE(steps.size(), 9);
        QVERIFY(std::abs(steps[4]->boundingRect().center().y()) < 0.5);
        QCOMPARE(steps[4]->style().fill.type, Fill::Type::Radial);
        QCOMPARE(steps[4]->style().fill.stops.first().color, Color(128, 228, 238));
        QCOMPARE(steps[4]->style().fill.stops.last().color, Color(0, 40, 60));
        // Mit Pfad: Mittelpunkte liegen auf dem Bogen
        attachDetachedChild(blend, CurveObject::fromPath(arc));
        QVERIFY(blend.pathObject());
        steps = blend.intermediates();
        for (const auto& s : std::as_const(steps)) {
            const QPointF c = s->boundingRect().center();
            double best = 1e9;
            for (int i = 0; i <= 400; ++i)
                best = std::min(best, QLineF(arc.pointAtPercent(i / 400.0), c).length());
            QVERIFY2(best < 0.6, qPrintable(QStringLiteral("%1, %2: %3").arg(c.x()).arg(c.y()).arg(best)));
        }
        QVERIFY(steps[4]->boundingRect().center().y() > 50);
        // Alle Objekte drehen: Stufe in der Mitte (Tangente waagrecht, am Anfang senkrecht) um 90° gedreht
        blend.setRotateAlongPath(true);
        QVERIFY(blend.intermediates()[4]->style().fill.isGradient());
        // Über den ganzen Pfad: Start und Ende springen an die Pfadenden
        blend.setPropertyValue(QStringLiteral("fullPath"), true);
        QVERIFY(QLineF(blend.start()->boundingRect().center(), arc.pointAtPercent(0)).length() < 1e-6);
        QVERIFY(QLineF(blend.end()->boundingRect().center(), arc.pointAtPercent(1)).length() < 1e-6);
        // Reihenfolge umkehren: Ende zuunterst
        QCOMPARE(blend.paintOrder().first(), blend.start());
        blend.setReversed(true);
        QCOMPARE(blend.paintOrder().first(), blend.end());
        QCOMPARE(blend.paintOrder().size(), 11);
        // Speichern und Laden
        auto back = serial::fromJson(serial::toJson(blend), serial::Ids::Drop);
        const auto* b = node_cast<BlendObject>(back.get());
        QVERIFY(b && b->pathObject());
        QVERIFY(b->fullPath() && b->rotateAlongPath() && b->reversed());
        QCOMPARE(b->intermediates().size(), 9);
        // Verlauf gegen gleichmässige Farbe: Verlauf mit überblendeten Stopps
        const Fill mixed = BlendObject::mixFill(Fill::gradient(Fill::Type::Linear, Color(0, 0, 0), Color(255, 255, 255)), Fill::solid(Color(255, 0, 0)), 0.5);
        QCOMPARE(mixed.type, Fill::Type::Linear);
        QCOMPARE(mixed.stops.first().color, Color(128, 0, 0));
        QCOMPARE(mixed.stops.last().color, Color(255, 128, 128));
    }

    void embossKeepsTransparency()
    {
        QImage img(40, 40, QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        QPainter(&img).fillRect(QRect(10, 10, 20, 20), QColor(200, 30, 30));
        for (int mode = 0; mode < 4; ++mode) {
            const QImage out = filters::embossColored(img, 20, 135, mode, Color(0, 0, 255)).convertToFormat(QImage::Format_ARGB32);
            QCOMPARE(qAlpha(out.pixel(2, 2)), 0);
            QCOMPARE(qAlpha(out.pixel(20, 20)), 255);
            // Kanten oben links und unten rechts unterschiedlich hell
            QVERIFY(qGray(out.pixel(10, 20)) != qGray(out.pixel(29, 20)));
        }
        // Originalfarben: Mitte bleibt rot
        const QImage original = filters::embossColored(img, 20, 135, 0, Color()).convertToFormat(QImage::Format_ARGB32);
        QCOMPARE(QColor(original.pixel(20, 20)), QColor(200, 30, 30));
        // Alle Effekte der Menügruppen haben eine Definition und laufen auf einem kleinen Bild
        for (const fx::Definition& def : fx::definitions())
            if (QStringList{QStringLiteral("color"), QStringLiteral("contour"), QStringLiteral("distort"), QStringLiteral("noise"), QStringLiteral("sharpen")}.contains(def.group)
                || def.id == QLatin1String("3d.emboss") || def.id == QLatin1String("3d.pinch") || def.id.startsWith(QLatin1String("blur.")))
                QVERIFY2(!fx::apply(img, fx::defaults(def), 1.0).isNull(), qPrintable(def.id));
    }

    void blendShadowExtrusionRoundTrip()
    {
        RectangleObject r(QSizeF(20, 10));
        r.setBlendMode(BlendMode::Overlay);
        DropShadow s;
        QCOMPARE(s.blend, BlendMode::Multiply); // neue Schatten multiplizieren
        s.active = true;
        s.inner = true;
        s.offset = QPointF(1.5, -1.5);
        s.blend = BlendMode::Screen;
        r.setShadow(s);
        Extrusion e;
        e.active = true;
        e.rotX = 20;
        e.rotY = -35;
        e.rotZ = 10;
        r.setExtrusion(e);
        auto back = serial::fromJson(serial::toJson(r), serial::Ids::Keep);
        const auto* o = node_cast<DrawObject>(back.get());
        QVERIFY(o);
        QCOMPARE(o->blendMode(), BlendMode::Overlay);
        QCOMPARE(o->shadow(), s);
        QCOMPARE(o->extrusion(), e);
        QVERIFY(o->hasEffects());
        // Ältere Dateien: ohne Angabe Normal, auch der Schatten; keine Drehung
        QJsonObject json = serial::toJson(r);
        json.remove(QStringLiteral("blend"));
        QJsonObject sj = json.value(QStringLiteral("shadow")).toObject();
        sj.remove(QStringLiteral("blend"));
        sj.remove(QStringLiteral("inner"));
        json[QStringLiteral("shadow")] = sj;
        QJsonObject ej = json.value(QStringLiteral("extrusion")).toObject();
        for (const char* k : {"rx", "ry", "rz"})
            ej.remove(QLatin1String(k));
        json[QStringLiteral("extrusion")] = ej;
        auto old = serial::fromJson(json, serial::Ids::Keep);
        const auto* oo = node_cast<DrawObject>(old.get());
        QCOMPARE(oo->blendMode(), BlendMode::Normal);
        QCOMPARE(oo->shadow().blend, BlendMode::Normal);
        QVERIFY(!oo->shadow().inner);
        QVERIFY(!oo->extrusion().isRotated());
        // Normal wird nicht geschrieben
        RectangleObject plain(QSizeF(5, 5));
        QVERIFY(!serial::toJson(plain).contains(QStringLiteral("blend")));
        // Effekt löschen setzt den Mischmodus zurück
        r.clearEffects();
        QCOMPARE(r.blendMode(), BlendMode::Normal);
    }

    void extrusionRotationGeometry()
    {
        const QPointF c(50, 50);
        Extrusion e;
        e.active = true;
        e.vanish = QPointF(30, -40); // 50 mm entfernt
        e.depth = 40;
        // Ohne Drehung wie bisher: Rückseite 40 % des Wegs zum Fluchtpunkt, Vorderfläche unverändert
        const QPointF p(60, 45);
        const QPointF vp = c + e.vanish;
        QVERIFY(QLineF(e.project(c, p, 1.0), p + (vp - p) * 0.4).length() < 1e-9);
        QVERIFY(QLineF(e.project(c, p, 0.0), p).length() < 1e-9);
        QVERIFY(e.faceTransform(c).isIdentity());
        e.parallel = true;
        QVERIFY(QLineF(e.project(c, p, 1.0), p + e.vanish * 0.4).length() < 1e-9);
        e.parallel = false;
        // z: 90° im Uhrzeigersinn um die Mitte
        e.rotZ = 90;
        QVERIFY(QLineF(e.project(c, QPointF(60, 50), 0.0), QPointF(50, 60)).length() < 1e-9);
        QVERIFY(QLineF(e.faceTransform(c).map(QPointF(60, 50)), QPointF(50, 60)).length() < 1e-9);
        // x: Oberkante kippt nach hinten (Tiefe positiv), Unterkante nach vorn
        e.rotZ = 0;
        e.rotX = 40;
        double zTop = 0, zBottom = 0;
        e.project(c, QPointF(50, 40), 0.0, &zTop);
        e.project(c, QPointF(50, 60), 0.0, &zBottom);
        QVERIFY(zTop > 0 && zBottom < 0);
        // Die projektive Abbildung der Vorderfläche stimmt mit der Projektion überein
        e.rotY = -25;
        const QTransform face = e.faceTransform(c);
        QVERIFY(!face.isAffine());
        for (const QPointF& q : {QPointF(40, 40), QPointF(62, 41), QPointF(55, 58)})
            QVERIFY2(QLineF(face.map(q), e.project(c, q, 0.0)).length() < 1e-6, qPrintable(QStringLiteral("%1 %2").arg(q.x()).arg(q.y())));
        // Parallel: affin, ebenso gleich
        e.parallel = true;
        const QTransform pf = e.faceTransform(c);
        QVERIFY(pf.isAffine());
        for (const QPointF& q : {QPointF(40, 40), QPointF(62, 41)})
            QVERIFY(QLineF(pf.map(q), e.project(c, q, 0.0)).length() < 1e-6);
        // y um 90°: die Fläche steht hochkant, ihre Breite verschwindet (parallel)
        e.rotX = 0;
        e.rotY = 90;
        const QRectF edgeOn = e.faceTransform(c).mapRect(QRectF(40, 40, 20, 20));
        const QPointF dir = e.vanish * 0.4 / e.bodyDepth();
        QVERIFY2(edgeOn.width() <= std::abs(dir.x()) * 20 + 1e-6, qPrintable(QString::number(edgeOn.width())));
    }
    // Mehrseitenansicht: Raster, Zeile, Spalte und Doppelseiten
    void multiPageLayout()
    {
        using namespace pagelayout;
        const QList<QSizeF> a4(8, QSizeF(210, 297));
        Settings s; // Raster, 4 Spalten, 40 mm
        QList<QRectF> r = arrange(a4, s);
        QCOMPARE(r.size(), 8);
        QCOMPARE(r[0], QRectF(0, 0, 210, 297));
        QCOMPARE(r[3].topLeft(), QPointF(3 * 250, 0));
        QCOMPARE(r[4].topLeft(), QPointF(0, 337));
        s.columns = 3;
        s.spacing = 5;
        r = arrange(a4, s);
        QCOMPARE(r[3].topLeft(), QPointF(0, 302));
        QCOMPARE(r[7].topLeft(), QPointF(215, 604));
        s.arrangement = Arrangement::Horizontal;
        r = arrange(a4, s);
        QCOMPARE(r[7].topLeft(), QPointF(7 * 215, 0));
        s.arrangement = Arrangement::Vertical;
        r = arrange(a4, s);
        QCOMPARE(r[7].topLeft(), QPointF(0, 7 * 302));
        // Verschiedene Grössen: Zelle so gross wie der grösste Inhalt, Seite waagrecht mittig
        const QList<QSizeF> mixed{QSizeF(420, 594), QSizeF(85, 55), QSizeF(148, 210)};
        s.arrangement = Arrangement::Grid;
        s.columns = 2;
        s.spacing = 10;
        r = arrange(mixed, s);
        QCOMPARE(r[1].topLeft(), QPointF(430, 0));
        QCOMPARE(r[2].topLeft(), QPointF(136, 604));
        // Doppelseiten, Beginn rechts: Seite 1 allein rechts, dann Bögen (2,3), (4,5) ohne Abstand
        s = Settings{};
        s.spacing = 10;
        s.facing = true;
        s.arrangement = Arrangement::Vertical;
        r = arrange(QList<QSizeF>(5, QSizeF(100, 200)), s);
        QCOMPARE(r[0].topLeft(), QPointF(100, 0));
        QCOMPARE(r[1].topLeft(), QPointF(0, 210));
        QCOMPARE(r[2].topLeft(), QPointF(100, 210));
        QCOMPARE(r[4].topLeft(), QPointF(100, 420));
        QCOMPARE(spreads(5, true, false), (QList<QList<int>>{{0, 1}, {2, 3}, {4}}));
        // Raster mit Doppelseiten: Spaltenzahl zählt Seiten, also zwei Bögen je Zeile
        s.arrangement = Arrangement::Grid;
        s.startRight = false;
        r = arrange(QList<QSizeF>(6, QSizeF(100, 200)), s);
        QCOMPARE(r[1].topLeft(), QPointF(100, 0));
        QCOMPARE(r[2].topLeft(), QPointF(210, 0));
        QCOMPARE(r[4].topLeft(), QPointF(0, 210));
    }

    // Reihenfolge und Namen der Seiten überstehen Speichern und Laden
    void pageOrderAndNamesRoundTrip()
    {
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("Seiten"));
            tx.insert(doc.root().id(), -1, createPage(QSizeF(100, 50), QStringLiteral("Ebene 1")));
            tx.insert(doc.root().id(), -1, createPage(QSizeF(80, 80), QStringLiteral("Ebene 1")));
            tx.commit();
        }
        const NodeId first = doc.page(0).id();
        const NodeId last = doc.page(2).id();
        {
            Transaction tx(doc, QStringLiteral("Umbenennen und verschieben"));
            tx.modify<Page>(first, [](Page& p) { p.setName(QStringLiteral("Titel")); });
            tx.modify<Page>(last, [](Page& p) { p.setName(QStringLiteral("Rückseite")); });
            tx.move(last, doc.root().id(), 1); // nach vorn (nach der Masterseite)
            tx.commit();
        }
        QCOMPARE(doc.page(0).id(), last);
        QString error;
        const QByteArray bytes = io::saveToBytes(doc, &error);
        QVERIFY2(!bytes.isEmpty(), qPrintable(error));
        auto loaded = io::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->pageCount(), 3);
        QCOMPARE(loaded->page(0).name(), QStringLiteral("Rückseite"));
        QCOMPARE(loaded->page(0).size(), QSizeF(80, 80));
        QCOMPARE(loaded->page(1).name(), QStringLiteral("Titel"));
        QCOMPARE(loaded->page(2).size(), QSizeF(100, 50));
        doc.undo();
        QCOMPARE(doc.page(0).id(), first);
        QVERIFY(doc.page(0).name().isEmpty());
    }

    // --- Bitmap-Effekte: Seite aufrollen, Zylinder, weitere Korrekturen ---------------------

    void bitmapCorrectionsMath()
    {
        // Testbild: Verlauf mit Farbflächen, halbtransparente Ecke
        QImage img(64, 48, QImage::Format_RGBA64);
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x)
                img.setPixelColor(x, y, QColor((x * 4) % 256, (y * 5) % 256, ((x / 8 + y / 8) % 2) * 180 + 30, x < 4 && y < 4 ? 128 : 255));
        const QImage img16 = img.convertToFormat(QImage::Format_RGBA64);

        // Kanalmixer: Grundeinstellung = unverändert, Rot und Blau tauschen
        QCOMPARE(adjust::channelMixer(img, adjust::ChannelMixer()), img16);
        adjust::ChannelMixer swap;
        swap.rows = {{{0, 0, 100, 0}, {0, 100, 0, 0}, {100, 0, 0, 0}}};
        const QImage swapped = adjust::channelMixer(img, swap);
        QCOMPARE(swapped.format(), QImage::Format_RGBA64);
        for (const QPoint& p : {QPoint(10, 10), QPoint(40, 30), QPoint(2, 2)}) {
            const QRgba64 a = reinterpret_cast<const QRgba64*>(img16.constScanLine(p.y()))[p.x()];
            const QRgba64 b = reinterpret_cast<const QRgba64*>(swapped.constScanLine(p.y()))[p.x()];
            QCOMPARE(b.red(), a.blue());
            QCOMPARE(b.blue(), a.red());
            QCOMPARE(b.green(), a.green());
            QCOMPARE(b.alpha(), a.alpha()); // Deckkraft bleibt
        }
        adjust::ChannelMixer constant;
        constant.rows[1] = {0, 0, 0, 50};
        QCOMPARE(adjust::channelMixer(img, constant).pixelColor(30, 30).green(), 128);

        // Selektive Farbe: alles 0 = unverändert; Rottöne mit +Cyan dämpfen nur Rot
        QCOMPARE(adjust::selectiveColor(img, adjust::SelectiveColor()), img16);
        QImage swatches(3, 1, QImage::Format_RGBA64);
        swatches.setPixelColor(0, 0, QColor(220, 40, 30));
        swatches.setPixelColor(1, 0, QColor(30, 60, 220));
        swatches.setPixelColor(2, 0, QColor(128, 128, 128));
        adjust::SelectiveColor reds;
        reds.cmyk[int(adjust::ColorRange::Reds)] = {60, 0, 0, 0};
        const QImage sel = adjust::selectiveColor(swatches, reds);
        QVERIFY(sel.pixelColor(0, 0).red() < 180);
        QCOMPARE(sel.pixelColor(1, 0), swatches.pixelColor(1, 0));
        QCOMPARE(sel.pixelColor(2, 0), swatches.pixelColor(2, 0));
        QCOMPARE(adjust::colorRangeWeight(1, 1, 0, adjust::ColorRange::Yellows), 1.0);
        QCOMPARE(adjust::colorRangeWeight(1, 1, 0, adjust::ColorRange::Reds), 0.0);
        adjust::SelectiveColor whites;
        whites.relative = false;
        whites.cmyk[int(adjust::ColorRange::Whites)] = {0, 0, 40, 0};
        QImage white(1, 1, QImage::Format_RGBA64);
        white.fill(Qt::white);
        QVERIFY(adjust::selectiveColor(white, whites).pixelColor(0, 0).blue() < 180);

        // Farben ersetzen: nur der Bereich um die alte Farbe ändert sich
        QImage two(20, 10, QImage::Format_RGBA64);
        two.fill(QColor(200, 30, 30));
        for (int y = 0; y < 10; ++y)
            for (int x = 10; x < 20; ++x)
                two.setPixelColor(x, y, QColor(40, 180, 60));
        adjust::ReplaceColors rc;
        rc.oldColor = Color(200, 30, 30);
        rc.newColor = Color(30, 30, 200);
        rc.range = 20;
        const QImage replaced = adjust::replaceColors(two, rc);
        QVERIFY(replaced.pixelColor(3, 3).blue() > 150);
        QVERIFY(replaced.pixelColor(3, 3).red() < 80);
        QCOMPARE(replaced.pixelColor(15, 5), two.pixelColor(15, 5));
        // Farbton zusätzlich drehen: neue Farbe Blau + 120 Grad = Rot
        rc.hue = 120;
        QVERIFY(adjust::replaceColors(two, rc).pixelColor(3, 3).red() > 150);

        // Lokaler Ausgleich: zwei flaue Hälften (dunkel/hell mit schwacher Struktur) werden kontrastreicher
        QImage flat(80, 40, QImage::Format_RGBA64);
        for (int y = 0; y < flat.height(); ++y)
            for (int x = 0; x < flat.width(); ++x) {
                const int base = x < 40 ? 40 : 200;
                const int bump = (x + y) % 25; // schwache, gleichmässig verteilte Struktur
                flat.setPixelColor(x, y, QColor(base + bump, base + bump, base));
            }
        auto spread = [](const QImage& i, int x0) {
            double lo = 1e9, hi = -1e9;
            for (int y = 10; y < 30; ++y)
                for (int x = x0; x < x0 + 20; ++x) {
                    const double v = i.pixelColor(x, y).greenF();
                    lo = std::min(lo, v);
                    hi = std::max(hi, v);
                }
            return hi - lo;
        };
        const QImage eq = adjust::localEqualize(flat, 20, 20);
        QCOMPARE(eq.size(), flat.size());
        QVERIFY2(spread(eq, 10) > spread(flat, 10) * 2, qPrintable(QString::number(spread(eq, 10))));
        QVERIFY(spread(eq, 50) > spread(flat, 50) * 2);
        QCOMPARE(adjust::localEqualize(img, 16, 16).pixelColor(1, 1).alpha(), 128);

        // Proben-/Zielabgleich: Ziel = Probe ist unverändert; ein Farbstich in den Mitteltönen verschwindet
        const std::array<Color, 3> plain{Color(0, 0, 0), Color(128, 128, 128), Color(255, 255, 255)};
        QCOMPARE(adjust::sampleTargetBalance(img, plain, plain), img16);
        QImage cast(4, 1, QImage::Format_RGBA64);
        cast.fill(QColor(150, 128, 110));
        const QImage balanced = adjust::sampleTargetBalance(
            cast, {Color(0, 0, 0), Color(150, 128, 110), Color(255, 255, 255)}, {Color(0, 0, 0), Color(130, 130, 130), Color(255, 255, 255)});
        const QColor bc = balanced.pixelColor(1, 0);
        QVERIFY(std::abs(bc.red() - 130) <= 1 && std::abs(bc.green() - 130) <= 1 && std::abs(bc.blue() - 130) <= 1);
    }

    void bitmapPageCurlAndCylinder()
    {
        QImage img(120, 90, QImage::Format_RGBA64);
        for (int y = 0; y < img.height(); ++y)
            for (int x = 0; x < img.width(); ++x)
                img.setPixelColor(x, y, QColor((x * 2) % 256, (y * 3) % 256, ((x / 10 + y / 10) % 2) * 200));
        const QImage img16 = img.convertToFormat(QImage::Format_RGBA64);

        // Zylinder 0 % = unverändert; sonst verschoben, aber nur in der gewählten Richtung
        QCOMPARE(filters::cylinder(img, 0, false), img16);
        QCOMPARE(filters::cylinder(img, 0, true), img16);
        const QImage convex = filters::cylinder(img, 80, false);
        QCOMPARE(convex.size(), img.size());
        QVERIFY(convex.pixelColor(30, 40) != img.pixelColor(30, 40));
        QCOMPARE(convex.pixelColor(50, 40).green(), img.pixelColor(50, 40).green());
        const QImage concave = filters::cylinder(img, -80, true);
        QVERIFY(concave.pixelColor(60, 20) != img.pixelColor(60, 20));
        QCOMPARE(concave.pixelColor(60, 20).red(), img.pixelColor(60, 20).red());

        // Seite aufrollen unten rechts: Gegenecke oben links unberührt, Ecke zeigt den Hintergrund
        filters::PageCurl curl;
        curl.corner = filters::PageCurl::BottomRight;
        curl.background = Color(10, 200, 20);
        curl.curlColor = Color(250, 240, 200);
        const QImage curled = filters::pageCurl(img, curl);
        QCOMPARE(curled.size(), img.size());
        for (const QPoint& p : {QPoint(0, 0), QPoint(5, 5), QPoint(40, 30), QPoint(119, 0), QPoint(0, 89)})
            QCOMPARE(curled.pixelColor(p), img16.pixelColor(p));
        QCOMPARE(curled.pixelColor(119, 89).rgb(), QColor(10, 200, 20).rgb());
        // Rolle in Rollenfarbe (schattiert) zwischen Ecke und Falz
        bool rollSeen = false;
        for (int i = 0; i < 60 && !rollSeen; ++i) {
            const QColor c = curled.pixelColor(119 - i, 89 - i * 90 / 120);
            rollSeen = c.red() > 120 && std::abs(c.red() - c.green()) < 40 && c.blue() < c.green() && c.green() > 100 && c.red() > c.blue();
        }
        QVERIFY(rollSeen);
        // Durchsichtiger Hintergrund, andere Ecke und Richtung
        curl.corner = filters::PageCurl::TopLeft;
        curl.vertical = false;
        curl.transparentBackground = true;
        curl.opaque = false;
        const QImage clear = filters::pageCurl(img, curl);
        QCOMPARE(clear.pixelColor(0, 0).alpha(), 0);
        QCOMPARE(clear.pixelColor(119, 89), img16.pixelColor(119, 89));

        // Sichtprüfung am Foto
        const QString shots = qEnvironmentVariable("VEK_SCREENSHOT_DIR");
        const QString photo = QStringLiteral("C:/Windows/Web/Wallpaper/ThemeC/img29.jpg");
        if (!shots.isEmpty() && QFile::exists(photo)) {
            const QImage p = QImage(photo).scaledToWidth(900, Qt::SmoothTransformation);
            filters::PageCurl pc;
            pc.curlColor = Color(245, 240, 225);
            pc.background = Color(40, 40, 48);
            filters::pageCurl(p, pc).save(shots + QStringLiteral("/fx-pagecurl-br.png"));
            pc.corner = filters::PageCurl::TopLeft;
            pc.vertical = false;
            pc.opaque = false;
            pc.width = 40;
            pc.height = 70;
            filters::pageCurl(p, pc).save(shots + QStringLiteral("/fx-pagecurl-tl-transparent.png"));
            filters::cylinder(p, 70, false).save(shots + QStringLiteral("/fx-cylinder-plus70.png"));
            filters::cylinder(p, -70, true).save(shots + QStringLiteral("/fx-cylinder-minus70-vertical.png"));
            adjust::localEqualize(p, 100, 100).save(shots + QStringLiteral("/fx-local-equalize.png"));
            adjust::SelectiveColor sc;
            sc.cmyk[int(adjust::ColorRange::Blues)] = {0, 60, 0, 0};
            sc.cmyk[int(adjust::ColorRange::Cyans)] = {0, 60, 0, 0};
            adjust::selectiveColor(p, sc).save(shots + QStringLiteral("/fx-selective-color.png"));
            adjust::ReplaceColors rc2;
            const QColor sample = p.pixelColor(p.width() / 2, p.height() / 3);
            rc2.oldColor = Color(quint8(sample.red()), quint8(sample.green()), quint8(sample.blue()));
            rc2.newColor = Color(200, 60, 160);
            rc2.range = 40;
            adjust::replaceColors(p, rc2).save(shots + QStringLiteral("/fx-replace-colors.png"));
            adjust::ChannelMixer cm;
            cm.rows = {{{0, 0, 100, 0}, {0, 100, 0, 0}, {100, 0, 0, 0}}};
            adjust::channelMixer(p, cm).save(shots + QStringLiteral("/fx-channel-mixer.png"));
            adjust::sampleTargetBalance(p, {Color(20, 20, 30), Color(110, 120, 140), Color(230, 235, 245)},
                                        {Color(0, 0, 0), Color(140, 120, 100), Color(255, 255, 255)})
                .save(shots + QStringLiteral("/fx-sample-target.png"));
            p.save(shots + QStringLiteral("/fx-original.png"));
        }
    }

    // --- Effektstapel (nicht-destruktive Bitmap-Effekte) ------------------------------------

    void bitmapEffectStackRoundTrip()
    {
        RectangleObject rect(QSizeF(40, 30));
        QVERIFY(rect.bitmapEffects().isEmpty());
        QVERIFY(!rect.hasBitmapEffects());
        BitmapEffect soften = fx::defaults(*fx::find(QStringLiteral("blur.soften")));
        soften.values = {70};
        BitmapEffect frame = fx::defaults(*fx::find(QStringLiteral("creative.frame")));
        frame.values[0] = 3;
        frame.colors = {Color(200, 10, 20)};
        frame.enabled = false;
        rect.setBitmapEffects({soften, frame});
        QVERIFY(rect.hasBitmapEffects());
        QVERIFY(rect.hasEffects());

        const QJsonObject json = serial::toJson(rect);
        QVERIFY(json.contains(QStringLiteral("bitmapEffects")));
        auto copy = serial::fromJson(json, serial::Ids::Drop);
        auto* back = dynamic_cast<RectangleObject*>(copy.get());
        QVERIFY(back);
        QCOMPARE(back->bitmapEffects().size(), 2);
        QCOMPARE(back->bitmapEffects(), rect.bitmapEffects());
        QCOMPARE(back->bitmapEffects()[1].colors.value(0), Color(200, 10, 20));
        QVERIFY(!back->bitmapEffects()[1].enabled);

        // Ältere Dateien ohne Effektstapel: leer; Objekte ohne Stapel schreiben nichts
        QJsonObject old = json;
        old.remove(QStringLiteral("bitmapEffects"));
        auto plain = serial::fromJson(old, serial::Ids::Drop);
        QVERIFY(dynamic_cast<DrawObject*>(plain.get())->bitmapEffects().isEmpty());
        QVERIFY(!serial::toJson(*plain).contains(QStringLiteral("bitmapEffects")));

        // Effekte kopieren (Effekt kopieren von …, Umwandeln) nimmt den Stapel mit, Effekt löschen leert ihn
        EllipseObject other(QSizeF(10, 10));
        other.copyEffects(rect);
        QCOMPARE(other.bitmapEffects(), rect.bitmapEffects());
        other.clearEffects();
        QVERIFY(other.bitmapEffects().isEmpty());

        // Ganzes Dokument speichern/laden und Rückgängig
        Document doc;
        const NodeId layer = firstLayer(doc, 0);
        NodeId id;
        {
            Transaction tx(doc, QStringLiteral("Rechteck"));
            id = tx.insert(layer, -1, std::make_unique<RectangleObject>(QSizeF(20, 20)));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Weichzeichnen"));
            tx.modify<DrawObject>(id, [&](DrawObject& o) { o.setBitmapEffects({soften}); });
            tx.commit();
        }
        QString error;
        auto loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->findAs<DrawObject>(id)->bitmapEffects(), QList<BitmapEffect>{soften});
        doc.undo();
        QVERIFY(doc.findAs<DrawObject>(id)->bitmapEffects().isEmpty());
        doc.redo();
        QCOMPARE(doc.findAs<DrawObject>(id)->bitmapEffects().size(), 1);

        // Unbekannte bzw. unvollständige Werte: Vorgaben, Bereich begrenzt
        const BitmapEffect partial = fx::normalized(BitmapEffect{QStringLiteral("creative.frame"), {99}, {}, true});
        QCOMPARE(partial.values.size(), fx::find(QStringLiteral("creative.frame"))->sliders.size());
        QCOMPARE(partial.values[0], filters::frameShapeCount() - 1);
        QCOMPARE(partial.colors.size(), 1);
        QVERIFY(!fx::anyActive({BitmapEffect{QStringLiteral("gibt.es.nicht"), {}, {}, true}}));
    }

    void bitmapEffectChainDeterministic()
    {
        // Muster mit Farbe
        QImage img(80, 60, QImage::Format_ARGB32_Premultiplied);
        img.fill(Qt::transparent);
        {
            QPainter p(&img);
            for (int y = 0; y < 6; ++y)
                for (int x = 0; x < 8; ++x)
                    p.fillRect(QRect(x * 10, y * 10, 10, 10), (x + y) % 2 ? QColor(220, 30, 30) : QColor(20, 40, 200));
        }
        BitmapEffect soften = fx::defaults(*fx::find(QStringLiteral("blur.soften")));
        BitmapEffect frame = fx::defaults(*fx::find(QStringLiteral("creative.frame")));
        BitmapEffect posterize = fx::defaults(*fx::find(QStringLiteral("art.posterize")));
        posterize.values = {2};
        const QList<BitmapEffect> stack{soften, frame, posterize};
        const QImage a = fx::applyStack(img, stack, 1.0);
        const QImage b = fx::applyStack(img, stack, 1.0);
        QCOMPARE(a.size(), img.size());
        QCOMPARE(a.format(), QImage::Format_ARGB32_Premultiplied);
        QVERIFY(a == b); // gleiche Eingabe, gleiches Ergebnis

        // Ausgeschalteter Effekt zählt nicht
        QList<BitmapEffect> off = stack;
        off[2].enabled = false;
        QVERIFY(fx::applyStack(img, off, 1.0) == fx::applyStack(img, {soften, frame}, 1.0));
        QVERIFY(fx::applyStack(img, off, 1.0) != a);
        // Reihenfolge zählt
        QVERIFY(fx::applyStack(img, {frame, soften}, 1.0) != fx::applyStack(img, {soften, frame}, 1.0));

        // Rahmen als Maske: Ecke durchsichtig, Mitte deckend; als Farbrand: Ecke in Rahmenfarbe
        QCOMPARE(qAlpha(a.pixel(0, 0)), 0);
        QCOMPARE(qAlpha(a.pixel(40, 30)), 255);
        BitmapEffect border = frame;
        border.values[6] = 1; // Farbrand
        border.colors = {Color(0, 255, 0)};
        const QImage bordered = fx::applyStack(img, {border}, 1.0);
        QCOMPARE(qAlpha(bordered.pixel(1, 1)), 255);
        QVERIFY(qGreen(bordered.pixel(1, 1)) > 240 && qRed(bordered.pixel(1, 1)) < 15);
        QCOMPARE(bordered.pixel(40, 30), img.pixel(40, 30));
        // Alle Vorlagen: Ecke offen, Mitte unverändert; Vorschaubilder vorhanden
        for (int shape = 0; shape < filters::frameShapeCount(); ++shape) {
            filters::FrameSettings s;
            s.shape = shape;
            QVERIFY2(filters::frameCoverage(s, 0.5, 0.5, 400, 300) < 0.05, filters::frameShapeName(shape));
            QVERIFY2(filters::frameCoverage(s, 200, 150, 400, 300) > 0.99, filters::frameShapeName(shape));
            QVERIFY(!filters::frameThumbnail(shape, QSize(64, 48)).isNull());
        }
        // Skalierung 50 %: aussen alles durchsichtig
        filters::FrameSettings small;
        small.scale = 50;
        QCOMPARE(filters::frameCoverage(small, 50, 150, 400, 300), 0.0);

        // Pixelregler skalieren mit der Auflösung, andere nicht
        const fx::Definition& glass = *fx::find(QStringLiteral("creative.glassblock"));
        QCOMPARE(fx::scaledValues(glass, {60, 40}, 0.5), (QList<int>{30, 20}));
        const fx::Definition& charcoal = *fx::find(QStringLiteral("art.charcoal"));
        QCOMPARE(fx::scaledValues(charcoal, {4, 50}, 2.0), (QList<int>{8, 50}));
        // Rand über das Objekt hinaus nur bei Effekten, die ihn brauchen
        QVERIFY(fx::margin({fx::defaults(*fx::find(QStringLiteral("blur.smooth")))}) > 0.0);
        QCOMPARE(fx::margin({frame}), 0.0);
        // Gauss: Reichweite wächst mit dem Radius (etwa 3 Sigma), sonst harte Kante
        BitmapEffect gauss = fx::defaults(*fx::find(QStringLiteral("blur.gaussian")));
        gauss.values = {100};
        QVERIFY(fx::margin({gauss}) >= 150.0);
        gauss.values = {4};
        QVERIFY(fx::margin({gauss}) < 40.0);
    }

    // Zylinder, Seite aufrollen und die Korrekturen stehen im Effektverzeichnis (auch als Live-Effekt)
    void bitmapCorrectionRegistry()
    {
        QImage img(80, 60, QImage::Format_ARGB32_Premultiplied);
        img.fill(QColor(200, 60, 40));
        for (const char* id : {"3d.cylinder", "3d.pagecurl", "adjust.localequalize", "adjust.sampletarget", "adjust.selectivecolor",
                               "adjust.replacecolors", "adjust.channelmixer"}) {
            const fx::Definition* def = fx::find(QString::fromLatin1(id));
            QVERIFY2(def && def->apply, id);
            const BitmapEffect e = fx::defaults(*def);
            QCOMPARE(fx::normalized(e), e);
            QCOMPARE(fx::apply(img, e, 1.0).size(), img.size());
            // Rundreise über JSON
            QCOMPARE(BitmapEffect::fromJson(e.toJson()), e);
        }
        QCOMPARE(fx::find(QStringLiteral("3d.pagecurl"))->group, QStringLiteral("3d"));
        QCOMPARE(fx::find(QStringLiteral("adjust.channelmixer"))->group, QStringLiteral("effects-adjust"));
        // Seite aufrollen (Vorgabe: Ecke unten rechts, weisser Hintergrund) als Stapeleffekt
        const QImage curled = fx::apply(img, fx::defaults(*fx::find(QStringLiteral("3d.pagecurl"))), 1.0);
        QCOMPARE(curled.pixelColor(79, 59).rgb(), QColor(Qt::white).rgb());
        QCOMPARE(curled.pixelColor(0, 0).rgb(), QColor(200, 60, 40).rgb());
        // Kanalmixer mit Rot <-> Blau über die Effektwerte
        BitmapEffect mix = fx::defaults(*fx::find(QStringLiteral("adjust.channelmixer")));
        mix.values = fx::channelMixerValues(adjust::ChannelMixer{{{{0, 0, 100, 0}, {0, 100, 0, 0}, {100, 0, 0, 0}}}});
        const QColor swapped = fx::apply(img, mix, 1.0).pixelColor(10, 10);
        QCOMPARE(swapped.red(), 40);
        QCOMPARE(swapped.blue(), 200);
        // Einstellungen <-> Werte
        filters::PageCurl pc;
        pc.corner = filters::PageCurl::TopLeft;
        pc.width = 30;
        const filters::PageCurl back = fx::pageCurlSettings(fx::pageCurlValues(pc), {pc.curlColor, pc.background});
        QCOMPARE(back.corner, filters::PageCurl::TopLeft);
        QCOMPARE(back.width, 30);
        adjust::SelectiveColor sc;
        sc.cmyk[3][2] = -40;
        sc.relative = false;
        const adjust::SelectiveColor sc2 = fx::selectiveColorSettings(fx::selectiveColorValues(sc));
        QCOMPARE(sc2.cmyk[3][2], -40);
        QVERIFY(!sc2.relative);
    }

    // --- Künstlerische Medien: Pinsel und Sprühdose -----------------------------------------
    // Drei Farbstreifen nebeneinander (rot, grün, blau), je 10 x 2 mm
    static ArtItem stripes()
    {
        ArtItem art;
        const Color colors[] = {Color(255, 0, 0), Color(0, 255, 0), Color(0, 0, 255)};
        for (int i = 0; i < 3; ++i) {
            QPainterPath p;
            p.addRect(QRectF(i * 10.0, 0, 10, 2));
            art.append(ArtPiece{p, colors[i]});
        }
        return art;
    }

    void mediaBrushMapsAlongPath()
    {
        ArtisticMedia brush;
        brush.kind = ArtisticMedia::Kind::Brush;
        double height = 0;
        brush.art = {media::normalizedBrush(stripes(), &brush.artAspect, &height)};
        QCOMPARE(brush.artAspect, 15.0);
        QCOMPARE(height, 2.0);
        brush.width = 4.0;
        // Gerade: die Streifen teilen die Länge in Drittel, quer 4 mm, Reihenfolge und Farben bleiben
        QPainterPath straight(QPointF(10, 50));
        straight.lineTo(110, 50);
        const ArtItem pieces = media::brushPieces(straight, brush);
        QCOMPARE(pieces.size(), 3);
        for (int i = 0; i < 3; ++i) {
            QCOMPARE(pieces[i].color, stripes()[i].color);
            const QRectF b = pieces[i].path.boundingRect();
            QVERIFY2(std::abs(b.left() - (10 + i * 100.0 / 3)) < 0.05 && std::abs(b.width() - 100.0 / 3) < 0.05, qPrintable(QString::number(b.left())));
            QVERIFY2(std::abs(b.top() - 48) < 0.01 && std::abs(b.bottom() - 52) < 0.01, qPrintable(QString::number(b.top())));
        }
        QVERIFY(pieces[1].path.contains(QPointF(60, 51)));
        // Gebogen: jeder Streifen liegt um "seinen" Drittelpunkt des Bogens
        QPainterPath arc(QPointF(10, 80));
        arc.cubicTo(QPointF(10, 20), QPointF(110, 20), QPointF(110, 80));
        const ArtItem bent = media::brushPieces(arc, brush);
        QCOMPARE(bent.size(), 3);
        for (int i = 0; i < 3; ++i) {
            QCOMPARE(bent[i].color, stripes()[i].color);
            const QPointF expected = arc.pointAtPercent(arc.percentAtLength(arc.length() * (i + 0.5) / 3));
            QVERIFY2(bent[i].path.contains(expected), qPrintable(QStringLiteral("%1 %2").arg(expected.x()).arg(expected.y())));
            for (int k = 0; k < 3; ++k)
                if (k != i)
                    QVERIFY(!bent[k].path.contains(expected));
        }
        // Breite quer zum Bogen: am Scheitel 4 mm hoch
        const QPointF top = arc.pointAtPercent(arc.percentAtLength(arc.length() / 2));
        QVERIFY(bent[1].path.contains(top + QPointF(0, 1.8)) && bent[1].path.contains(top - QPointF(0, 1.8)));
        QVERIFY(!bent[1].path.contains(top + QPointF(0, 2.3)));
        // Wiederholen: Kachel 4 mm x 15 = 60 mm, auf 100 mm also zweimal (je 50 mm)
        brush.brushRepeat = true;
        const ArtItem repeated = media::brushPieces(straight, brush);
        QCOMPARE(repeated.size(), 6);
        QCOMPARE(repeated[3].color, Color(255, 0, 0));
        QVERIFY(std::abs(repeated[3].path.boundingRect().left() - 60) < 0.05); // 10 + 50
        // Ohne eigene Vorlage: eingebauter Pinsel
        ArtisticMedia builtIn;
        builtIn.kind = ArtisticMedia::Kind::Brush;
        QVERIFY(!media::brushPieces(straight, builtIn).isEmpty());
        QVERIFY(media::builtInBrushCount() >= 4);
    }

    void mediaSprayerIsDeterministic()
    {
        QPainterPath line(QPointF(0, 50));
        line.lineTo(100, 50);
        ArtisticMedia spray;
        spray.kind = ArtisticMedia::Kind::Sprayer;
        spray.sprayList = 3; // Herzen
        spray.width = 5.0;
        spray.spacing = 10.0;
        spray.seed = 42;
        const QList<pathops::SprayPiece> a = pathops::sprayPieces(line, spray);
        QCOMPARE(a.size(), 11);
        QCOMPARE(pathops::sprayPieces(line, spray), a); // gleiche Zufallszahl, gleiches Ergebnis
        spray.seed = 43;
        QVERIFY(pathops::sprayPieces(line, spray) != a);
        // Mehrere Objekte je Tupfer
        spray.dabCount = 3;
        QCOMPARE(pathops::sprayPieces(line, spray).size(), 33);
        // Eigene Sprühliste der Reihe nach, ohne Grössenvariation, entlang des Pfads, abwechselnd versetzt
        ArtItem red, blue;
        QPainterPath square;
        square.addRect(QRectF(-0.5, -0.5, 1, 1));
        red << ArtPiece{square, Color(255, 0, 0)};
        blue << ArtPiece{square, Color(0, 0, 255)};
        spray.art = {red, blue};
        spray.dabCount = 1;
        spray.order = ArtisticMedia::Order::Sequential;
        spray.sizeVariation = 0;
        spray.randomRotate = false;
        spray.offsetMode = ArtisticMedia::Offset::Alternate;
        spray.offset = 100; // eine Grösse
        const QList<pathops::SprayPiece> seq = pathops::sprayPieces(line, spray);
        QCOMPARE(seq.size(), 11);
        for (int i = 0; i < seq.size(); ++i) {
            QCOMPARE(seq[i].color, i % 2 ? Color(0, 0, 255) : Color(255, 0, 0));
            const QRectF b = seq[i].path.boundingRect();
            QVERIFY2(std::abs(b.width() - 5) < 1e-6, qPrintable(QString::number(b.width())));
            QVERIFY(std::abs(b.center().x() - 10 * i) < 1e-6);
            QVERIFY(std::abs(b.center().y() - (i % 2 ? 45.0 : 55.0)) < 1e-6);
        }
        // Nach Richtung: von links nach rechts der erste Eintrag, zurück der zweite
        spray.order = ArtisticMedia::Order::Direction;
        spray.offsetMode = ArtisticMedia::Offset::None;
        for (const pathops::SprayPiece& p : pathops::sprayPieces(line, spray))
            QCOMPARE(p.color, Color(255, 0, 0));
        for (const pathops::SprayPiece& p : pathops::sprayPieces(line.toReversed(), spray))
            QCOMPARE(p.color, Color(0, 0, 255));
    }

    void mediaBrushAndSprayerRoundTrip()
    {
        Document doc;
        Transaction tx(doc, QStringLiteral("x"));
        SubPath sp{{CurveNode{QPointF(10, 50)}, CurveNode{QPointF(110, 50)}}, false};
        auto brushCurve = std::make_unique<CurveObject>(QList<SubPath>{sp});
        ArtisticMedia brush;
        brush.kind = ArtisticMedia::Kind::Brush;
        brush.art = {media::normalizedBrush(stripes(), &brush.artAspect, nullptr)};
        brush.artName = QStringLiteral("Streifen");
        brush.brushRepeat = true;
        brush.width = 3.0;
        brushCurve->setMedia(brush);
        const ArtItem before = brushCurve->mediaPieces();
        const NodeId brushId = tx.insert(firstLayer(doc, 0), -1, std::move(brushCurve));
        auto sprayCurve = std::make_unique<CurveObject>(QList<SubPath>{sp});
        ArtisticMedia spray;
        spray.kind = ArtisticMedia::Kind::Sprayer;
        spray.art = {stripes().mid(0, 1), stripes().mid(1, 2)};
        spray.artName = QStringLiteral("Eigene");
        spray.dabCount = 2;
        spray.sizeVariation = 10;
        spray.order = ArtisticMedia::Order::Direction;
        spray.offsetMode = ArtisticMedia::Offset::Alternate;
        spray.offset = 55;
        spray.randomRotate = false;
        spray.seed = 99;
        sprayCurve->setMedia(spray);
        const NodeId sprayId = tx.insert(firstLayer(doc, 0), -1, std::move(sprayCurve));
        tx.commit();
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->findAs<CurveObject>(brushId)->media(), brush);
        QCOMPARE(loaded->findAs<CurveObject>(brushId)->mediaPieces(), before);
        QCOMPARE(loaded->findAs<CurveObject>(sprayId)->media(), spray);
        // Ältere Dateien ohne die neuen Felder: Standardwerte, "randomOrder" wird übernommen
        const ArtisticMedia old = media::fromJson(QJsonObject{{QStringLiteral("kind"), QStringLiteral("sprayer")},
                                                              {QStringLiteral("randomOrder"), false}});
        QCOMPARE(old.order, ArtisticMedia::Order::Sequential);
        QCOMPARE(old.dabCount, 1);
        QCOMPARE(old.sizeVariation, 40.0);
        QVERIFY(old.art.isEmpty());
    }

    void mediaArtFromObjects()
    {
        // Rechteck mit Füllung und Kontur: zwei Flächen; Gruppe wird aufgelöst
        auto rect = std::make_unique<RectangleObject>(QSizeF(20, 10));
        rect->setTransform(QTransform::fromTranslate(10, 10));
        Style s;
        s.fill = Fill::solid(Color(255, 0, 0));
        s.stroke = Color(0, 0, 255);
        s.strokeWidth = 1.0;
        rect->setStyle(s);
        const ArtItem pieces = media::piecesOf(*rect);
        QCOMPARE(pieces.size(), 2);
        QCOMPARE(pieces[0].color, Color(255, 0, 0));
        QCOMPARE(pieces[1].color, Color(0, 0, 255));
        QVERIFY(std::abs(pieces[1].path.boundingRect().width() - 21) < 0.01);
        const ArtItem item = media::normalizedSprayItem(pieces);
        QRectF b;
        for (const ArtPiece& p : item)
            b = b.united(p.path.boundingRect());
        QVERIFY(std::abs(b.width() - 1.0) < 1e-9 && std::abs(b.center().x()) < 1e-9 && std::abs(b.center().y()) < 1e-9);
        GroupObject group;
        attachDetachedChild(group, std::move(rect));
        QCOMPARE(media::piecesOf(group).size(), 2);
    }

    void mediaLibraryStoresUserStrokes()
    {
        QTemporaryDir dir;
        MediaLibrary& lib = MediaLibrary::instance();
        lib.setFilePath(dir.filePath(QStringLiteral("medien.json")));
        QVERIFY(lib.user().isEmpty());
        const int builtInBrushes = int(lib.brushes().size());
        const MediaStroke brush = lib.addUserBrush(QString(), stripes());
        QCOMPARE(brush.name, QStringLiteral("Eigener Pinsel 1"));
        QCOMPARE(brush.media.width, 2.0); // natürliche Höhe
        const MediaStroke spray = lib.addUserSprayer(QStringLiteral("Quadrate"), {stripes().mid(0, 1), stripes().mid(2, 1)});
        QCOMPARE(spray.media.art.size(), 2);
        QCOMPARE(int(lib.brushes().size()), builtInBrushes + 1);
        lib.noteUsed(lib.presets().at(2));
        lib.noteUsed(spray);
        lib.noteUsed(lib.presets().at(2));
        QCOMPARE(lib.recent().size(), 2);
        QCOMPARE(lib.recent().first().media.preset, 2);
        QCOMPARE(lib.strokeFor(spray.media).name, QStringLiteral("Quadrate"));
        // Neu laden: alles aus der Datei
        lib.setFilePath(dir.filePath(QStringLiteral("medien.json")));
        QCOMPARE(lib.user().size(), 2);
        QCOMPARE(lib.user().at(0).media, brush.media);
        QCOMPARE(lib.user().at(1).media, spray.media);
        QCOMPARE(lib.recent().size(), 2);
        QVERIFY(lib.removeUser(QStringLiteral("Quadrate")));
        QCOMPARE(lib.user().size(), 1);
        lib.setFilePath(dir.filePath(QStringLiteral("leer.json")));
    }

    // --- Effekte: Blockschatten, Punktraster, Fotomosaik, Hüllenzuordnung, Abschrägung bis Mitte,
    // Linse Bitmap-Effekt -------------------------------------------------------------------------

    void blockShadowIsSweptUnion()
    {
        // Referenz: p liegt im Schatten, wenn p - t * v für ein t in [0, 1] in der Fläche liegt
        auto check = [](const QPainterPath& area, const QPointF& v) {
            const QPainterPath swept = sweepArea(area, v);
            const QRectF box = area.boundingRect().united(area.boundingRect().translated(v)).adjusted(-1, -1, 1, 1);
            int samples = 0, wrong = 0;
            for (double y = box.top(); y < box.bottom(); y += 0.37)
                for (double x = box.left(); x < box.right(); x += 0.37) {
                    const QPointF p(x, y);
                    bool inside = false;
                    for (int k = 0; k <= 400 && !inside; ++k)
                        inside = area.contains(p - v * (k / 400.0));
                    ++samples;
                    if (inside != swept.contains(p))
                        ++wrong;
                }
            return double(wrong) / samples;
        };
        // Quadrat: Sechseck mit Fläche 100 + 2 * 50
        QPainterPath square;
        square.addRect(QRectF(0, 0, 10, 10));
        const QPainterPath hex = sweepArea(square, QPointF(5, 5));
        QVERIFY(hex.contains(QPointF(12, 12)) && hex.contains(QPointF(11, 2)));
        QVERIFY(!hex.contains(QPointF(12, 1)) && !hex.contains(QPointF(1, 12)));
        double area = 0;
        for (const QPolygonF& poly : hex.toFillPolygons()) {
            double a = 0;
            for (int i = 0; i < poly.size(); ++i)
                a += poly[i].x() * poly[(i + 1) % poly.size()].y() - poly[(i + 1) % poly.size()].x() * poly[i].y();
            area += std::abs(a) / 2.0;
        }
        QVERIFY2(std::abs(area - 200.0) < 0.5, qPrintable(QString::number(area)));
        // Grosser Kreis, sehr tiefer Schatten (Video 49: ab ~180 mm fehlte das Band)
        for (const double depth : {150.0, 185.0, 200.0, 400.0}) {
            QPainterPath disc;
            disc.addEllipse(QPointF(0, 0), 65, 65);
            const QPointF v = QPointF(-1, 1) / std::sqrt(2.0) * depth;
            const QPainterPath swept = sweepArea(disc, v);
            // Referenz: Abstand zur Strecke 0..v höchstens 65
            int samples = 0, wrong = 0;
            const QRectF box = swept.boundingRect().adjusted(-5, -5, 5, 5);
            for (double y = box.top(); y < box.bottom(); y += 1.7)
                for (double x = box.left(); x < box.right(); x += 1.7) {
                    const QPointF p(x, y);
                    const double t = std::clamp(QPointF::dotProduct(p, v) / QPointF::dotProduct(v, v), 0.0, 1.0);
                    const QPointF d = p - v * t;
                    const double dist = std::hypot(d.x(), d.y());
                    if (std::abs(dist - 65) < 0.3)
                        continue;
                    ++samples;
                    if ((dist < 65) != swept.contains(p))
                        ++wrong;
                }
            QVERIFY2(wrong * 1000 < samples, qPrintable(QStringLiteral("Tiefe %1: %2 von %3 falsch").arg(depth).arg(wrong).arg(samples)));
            QVERIFY(swept.contains(v / 2.0));
        }
        // Ellipse, Stern (nicht konvex) und Ring (mit Loch) in verschiedene Richtungen
        QPainterPath ellipse;
        ellipse.addEllipse(QRectF(0, 0, 20, 12));
        QPainterPath star;
        for (int i = 0; i < 10; ++i) {
            const double a = i * M_PI / 5.0, r = i % 2 ? 4.0 : 10.0;
            const QPointF p(10 + r * std::cos(a), 10 + r * std::sin(a));
            if (i == 0)
                star.moveTo(p);
            else
                star.lineTo(p);
        }
        star.closeSubpath();
        QPainterPath ring;
        ring.addEllipse(QRectF(0, 0, 20, 20));
        ring.addEllipse(QRectF(5, 5, 10, 10));
        for (const auto& [shape, v] : {std::pair{ellipse, QPointF(8, -3)}, std::pair{star, QPointF(-6, 9)}, std::pair{ring, QPointF(2, 1)}}) {
            const double err = check(shape, v);
            QVERIFY2(err < 0.01, qPrintable(QString::number(err)));
        }
        // Kurzer Zug: das Loch des Rings bleibt, "Löcher entfernen" füllt es; Vereinfachen lässt das
        // Objekt selbst aus; Vergrössern wächst nach allen Seiten
        BlockShadow s;
        s.active = true;
        s.offset = QPointF(2, 1);
        QVERIFY(!blockShadowPath(ring, s).contains(QPointF(10, 10.5)));
        s.removeHoles = true;
        QVERIFY(blockShadowPath(ring, s).contains(QPointF(10, 10.5)));
        s.removeHoles = false;
        s.simplify = true;
        QVERIFY(!blockShadowPath(ring, s).contains(QPointF(2, 10)));
        QVERIFY(blockShadowPath(ring, s).contains(QPointF(21, 11)));
        s.simplify = false;
        s.expand = 1.5;
        const QRectF grown = blockShadowPath(square, s).boundingRect();
        QVERIFY2(std::abs(grown.left() + 1.5) < 0.05 && std::abs(grown.right() - 13.5) < 0.05, qPrintable(QString::number(grown.right())));
        // Polar: Tiefe und Richtung
        s.setPolar(10, 90);
        QVERIFY(std::abs(s.offset.x()) < 1e-9 && std::abs(s.offset.y() + 10) < 1e-9);
        QCOMPARE(std::lround(s.angle()), 90L);
        // Gespeichert am Objekt, alte Dateien ohne Angabe: kein Schatten
        RectangleObject r(QSizeF(10, 10));
        s.color = Color(200, 10, 10);
        r.setBlockShadow(s);
        auto back = serial::fromJson(serial::toJson(r), serial::Ids::Keep);
        QCOMPARE(static_cast<DrawObject*>(back.get())->blockShadow(), s);
        RectangleObject plain(QSizeF(10, 10));
        QVERIFY(!static_cast<DrawObject*>(serial::fromJson(serial::toJson(plain), serial::Ids::Keep).get())->blockShadow().active);
        QVERIFY(r.hasEffects());
    }

    void pointillizeCellsAndColors()
    {
        // 100 x 50 Pixel: links rot, rechts blau, als 20 x 10 mm
        QImage img(100, 50, QImage::Format_ARGB32_Premultiplied);
        img.fill(QColor(255, 0, 0));
        {
            QPainter p(&img);
            p.fillRect(QRect(50, 0, 50, 50), QColor(0, 0, 255));
        }
        mosaics::PointSettings s;
        s.cell = 2.0;
        s.scale = 80;
        QList<mosaics::Dot> dots = mosaics::pointillize(img, QSizeF(20, 10), s);
        QCOMPARE(dots.size(), 50); // 10 x 5 Zellen
        for (const mosaics::Dot& d : dots) {
            QVERIFY(std::abs(d.size - 1.6) < 1e-9);
            QCOMPARE(d.color, d.center.x() < 10 ? Color(255, 0, 0) : Color(0, 0, 255));
        }
        // Formen: Kreis, Quadrat, eigene Form in die Zelle eingepasst
        const QRectF c = mosaics::dotPath(dots.first(), mosaics::PointSettings::Shape::Circle).boundingRect();
        QVERIFY(std::abs(c.width() - 1.6) < 1e-6 && std::abs(c.center().x() - 1.0) < 1e-6);
        QPainterPath heart;
        heart.addRect(QRectF(0, 0, 40, 20));
        const QRectF h = mosaics::dotPath(dots.first(), mosaics::PointSettings::Shape::Custom, heart).boundingRect();
        QVERIFY(std::abs(h.width() - 1.6) < 1e-6 && std::abs(h.height() - 0.8) < 1e-6);
        // Durchsichtige Hälfte: keine Punkte dort
        QImage half = img;
        {
            QPainter p(&half);
            p.setCompositionMode(QPainter::CompositionMode_Clear);
            p.fillRect(QRect(50, 0, 50, 50), Qt::transparent);
        }
        QCOMPARE(mosaics::pointillize(half, QSizeF(20, 10), s).size(), 25);
        // Grösse nach Helligkeit: Verlauf schwarz -> weiss, Punkte werden kleiner, Farbe fest
        QImage ramp(100, 10, QImage::Format_ARGB32_Premultiplied);
        for (int x = 0; x < 100; ++x)
            for (int y = 0; y < 10; ++y)
                ramp.setPixelColor(x, y, QColor(x * 255 / 99, x * 255 / 99, x * 255 / 99));
        s.mode = mosaics::PointSettings::Mode::Size;
        s.color = Color(0, 128, 0);
        s.minSize = 0;
        dots = mosaics::pointillize(ramp, QSizeF(20, 2), s);
        QCOMPARE(dots.size(), 10);
        for (int i = 1; i < dots.size(); ++i)
            QVERIFY(dots[i].size < dots[i - 1].size);
        QCOMPARE(dots.first().color, Color(0, 128, 0));
        // Farbe begrenzen: aus dem Verlauf genau zwei Farben
        s.mode = mosaics::PointSettings::Mode::Color;
        s.limitColors = 2;
        dots = mosaics::pointillize(ramp, QSizeF(20, 2), s);
        QSet<QString> colors;
        for (const mosaics::Dot& d : dots)
            colors << d.color.toHex();
        QCOMPARE(colors.size(), 2);
        // Rasterwinkel: gedrehtes Raster deckt das Bild ebenfalls ab (etwa gleich viele Zellen)
        s.limitColors = 0;
        s.angle = 30;
        const int rotated = int(mosaics::pointillize(img, QSizeF(20, 10), s).size());
        QVERIFY2(rotated > 40 && rotated < 62, qPrintable(QString::number(rotated)));
    }

    void photoMosaicMatchesMeanColors()
    {
        // Kachelordner: fünf einfarbige Bilder und eine Datei, die kein Bild ist
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QList<std::pair<QString, QColor>> tiles{{QStringLiteral("rot.png"), QColor(250, 10, 10)},
                                                       {QStringLiteral("gruen.png"), QColor(10, 240, 10)},
                                                       {QStringLiteral("blau.png"), QColor(10, 10, 250)},
                                                       {QStringLiteral("weiss.png"), QColor(255, 255, 255)},
                                                       {QStringLiteral("schwarz.png"), QColor(0, 0, 0)}};
        for (const auto& [name, color] : tiles) {
            QImage t(40, 30, QImage::Format_RGB32);
            t.fill(color);
            QVERIFY(t.save(dir.filePath(name)));
        }
        QFile junk(dir.filePath(QStringLiteral("liesmich.txt")));
        QVERIFY(junk.open(QIODevice::WriteOnly));
        junk.write("kein Bild");
        junk.close();
        const QList<mosaics::Tile> lib = mosaics::loadTiles(dir.path(), 16);
        QCOMPARE(lib.size(), 5);
        auto tileName = [&](int i) { return i >= 0 ? QFileInfo(lib[i].path).fileName() : QString(); };
        // Vorlage 4 x 2 Zellen in bekannten Farben
        QImage target(80, 40, QImage::Format_ARGB32_Premultiplied);
        const QColor cellColors[2][4] = {{QColor(255, 0, 0), QColor(0, 255, 0), QColor(0, 0, 255), QColor(240, 240, 240)},
                                         {QColor(20, 20, 20), QColor(200, 30, 40), QColor(40, 200, 60), QColor(30, 50, 220)}};
        const QString expected[2][4] = {{QStringLiteral("rot.png"), QStringLiteral("gruen.png"), QStringLiteral("blau.png"), QStringLiteral("weiss.png")},
                                        {QStringLiteral("schwarz.png"), QStringLiteral("rot.png"), QStringLiteral("gruen.png"), QStringLiteral("blau.png")}};
        {
            QPainter p(&target);
            for (int r = 0; r < 2; ++r)
                for (int c = 0; c < 4; ++c)
                    p.fillRect(QRect(c * 20, r * 20, 20, 20), cellColors[r][c]);
        }
        mosaics::PhotoSettings s;
        s.columns = 4;
        s.avoidNeighbors = false;
        QCOMPARE(mosaics::autoRows(target.size(), 4), 2);
        const QList<mosaics::Cell> cells = mosaics::matchTiles(target, lib, s);
        QCOMPARE(cells.size(), 8);
        for (const mosaics::Cell& c : cells)
            QCOMPARE(tileName(c.tile), expected[c.row][c.column]);
        // Wiederholungen begrenzt: ganz rote Vorlage, jede Kachel höchstens einmal
        QImage red(80, 20, QImage::Format_ARGB32_Premultiplied);
        red.fill(QColor(255, 0, 0));
        s.rows = 1;
        s.maxRepeats = 1;
        QSet<int> used;
        const QList<mosaics::Cell> limited = mosaics::matchTiles(red, lib, s);
        for (const mosaics::Cell& c : limited)
            used << c.tile;
        QCOMPARE(used.size(), 4);
        QCOMPARE(tileName(limited.first().tile), QStringLiteral("rot.png"));
        // Ohne Grenze: überall die rote Kachel
        s.maxRepeats = 0;
        for (const mosaics::Cell& c : mosaics::matchTiles(red, lib, s))
            QCOMPARE(tileName(c.tile), QStringLiteral("rot.png"));
        // Nachbarn vermeiden: nie zweimal dasselbe nebeneinander
        s.avoidNeighbors = true;
        const QList<mosaics::Cell> spread = mosaics::matchTiles(red, lib, s);
        for (int i = 1; i < spread.size(); ++i)
            QVERIFY(spread[i].tile != spread[i - 1].tile);
        // Farbangleichung 100 %: blaue Kachel wird zur Zellfarbe hin verschoben
        int blue = 0;
        while (tileName(blue) != QStringLiteral("blau.png"))
            ++blue;
        const QColor shifted = mosaics::meanColor(mosaics::tileImage(lib[blue], QSize(10, 10), QColor(250, 10, 10), 100));
        QVERIFY2(shifted.red() > 240 && shifted.blue() < 20, qPrintable(shifted.name()));
        const QColor kept = mosaics::meanColor(mosaics::tileImage(lib[blue], QSize(10, 10), QColor(250, 10, 10), 0));
        QVERIFY(kept.blue() > 240);
        // Ganzes Mosaik als ein Bild
        s.avoidNeighbors = false;
        s.rows = 0;
        s.tint = 0;
        const QImage whole = mosaics::renderMosaic(target, lib, cells, s, 8);
        QCOMPARE(whole.size(), QSize(32, 16));
        QCOMPARE(whole.pixelColor(4, 4).red(), 250);
        QCOMPARE(whole.pixelColor(28, 12).blue(), 250);
    }

    void envelopeMappingModesDiffer()
    {
        // Hülle mit hochgezogener oberer Mitte und nach rechts gezogener rechter Mitte
        Envelope e = Envelope::rectangle(QRectF(0, 0, 100, 100));
        e.moveHandle(1, QPointF(60, -30));
        e.moveHandle(3, QPointF(130, 50));
        QSet<QString> results;
        using M = Envelope::Mapping;
        for (M m : {M::Standard, M::Original, M::Putty, M::Horizontal, M::Vertical}) {
            Envelope k = e;
            k.mapping = m;
            // Ecken bleiben bei allen Zuordnungen, wo sie sind
            QVERIFY(QLineF(k.map(QPointF(0, 0)), QPointF(0, 0)).length() < 1e-9);
            QVERIFY(QLineF(k.map(QPointF(100, 100)), QPointF(100, 100)).length() < 1e-9);
            const QPointF a = k.map(QPointF(25, 30)), b = k.map(QPointF(70, 60));
            results << QStringLiteral("%1,%2,%3,%4").arg(a.x(), 0, 'f', 3).arg(a.y(), 0, 'f', 3).arg(b.x(), 0, 'f', 3).arg(b.y(), 0, 'f', 3);
            QPainterPath sq;
            sq.addRect(QRectF(10, 10, 80, 80));
            QVERIFY(!k.map(sq).isEmpty());
            // Speichern und laden
            QCOMPARE(Envelope::fromJson(k.toJson()).mapping, m);
        }
        QCOMPARE(results.size(), 5);
        // Kitt folgt dem oberen Rand genau; Horizontal hält Zeilen gerade, Vertikal Spalten
        Envelope k = e;
        k.mapping = M::Putty;
        QVERIFY(QLineF(k.map(QPointF(50, 0)), QPointF(60, -30)).length() < 1e-6);
        k.mapping = M::Horizontal;
        QVERIFY(std::abs(k.map(QPointF(50, 0)).y()) < 1e-9);
        QVERIFY(std::abs(k.map(QPointF(100, 50)).x() - 130) < 1e-6);
        k.mapping = M::Vertical;
        QVERIFY(std::abs(k.map(QPointF(50, 0)).y() + 30) < 1e-6);
        QVERIFY(std::abs(k.map(QPointF(100, 50)).x() - 100) < 1e-9);
        // Alte Dateien ohne Angabe: Standard
        QJsonObject old = e.toJson();
        old.remove(QStringLiteral("mapping"));
        QCOMPARE(Envelope::fromJson(old).mapping, M::Standard);
    }

    void bevelToCenterHeightField()
    {
        // Quadrat 21 x 21 Pixel ganz gefüllt: Abstand zum Rand wächst bis zur Mitte (Pyramide)
        QImage mask(21, 21, QImage::Format_Grayscale8);
        mask.fill(255);
        float maxD = 0;
        const QList<float> d = distanceToEdge(mask, &maxD);
        QCOMPARE(d.size(), 21 * 21);
        QCOMPARE(maxD, 11.0f);
        QCOMPARE(d[10 * 21 + 10], 11.0f);
        QCOMPARE(d[10 * 21 + 0], 1.0f);
        QCOMPARE(d[10 * 21 + 5], 6.0f);
        QCOMPARE(d[0], 1.0f);
        // Ein Loch in der Mitte: dort 0, daneben 1
        mask.setPixel(10, 10, 0);
        const QList<float> h = distanceToEdge(mask, &maxD);
        QCOMPARE(h[10 * 21 + 10], 0.0f);
        QCOMPARE(h[10 * 21 + 11], 1.0f);
        // Gespeichert: bis zur Mitte; alte Dateien: fester Abstand
        Bevel b;
        b.style = Bevel::Style::Soft;
        b.toCenter = true;
        QCOMPARE(Bevel::fromJson(b.toJson()), b);
        QJsonObject old = b.toJson();
        old.remove(QStringLiteral("toCenter"));
        QVERIFY(!Bevel::fromJson(old).toCenter);
    }

    // Mehrsprachige Dokumente (ROKA 30.11.): jede Seite in jeder Sprache, Textketten je Sprache, «veraltet»
    // Bild mit KI erweitern (ROKA 30.11.): Ränder je Ziel, Anfrage mit Maske, Zusammensetzen mit weicher Naht
    // Prüfhilfe: importierte Texte eines PDFs ausgeben (nur mit VEK_PDF_PROBE)
    void pdfProbeTexts()
    {
        const QString path = qEnvironmentVariable("VEK_PDF_PROBE");
        if (path.isEmpty())
            QSKIP("VEK_PDF_PROBE nicht gesetzt");
        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly));
        QString error;
        const std::vector<svg::Import> pages = pdf::read(f.readAll(), &error);
        QVERIFY2(!pages.empty(), qPrintable(error));
        std::function<void(const Node*)> walk = [&](const Node* n) {
            if (const auto* t = node_cast<TextObject>(n)) {
                const QString text = t->plainText();
                QStringList codes;
                for (const QChar c : text.left(30))
                    codes << QString::number(c.unicode(), 16);
                qInfo("TEXT [%s] %s | %s", qPrintable(text.left(60)), qPrintable(t->paragraphs().first().runs.first().format.family),
                      qPrintable(codes.join(QLatin1Char(' '))));
            }
            for (int i = 0; i < n->childCount(); ++i)
                walk(n->child(i));
        };
        walk(pages.front().group.get());
    }

    // Ränder einzeln (ROKA 01.12., Restnaht Video 58): schmale Ränder nacheinander, jeder mit Ausschnitt an seiner Kante
    void imageExpandStrips()
    {
        QImage photo(400, 300, QImage::Format_ARGB32);
        for (int y = 0; y < 300; ++y)
            for (int x = 0; x < 400; ++x)
                photo.setPixelColor(x, y, QColor(x * 255 / 399, y * 255 / 299, 90));
        const QMargins m(10, 0, 20, 6);
        QVERIFY(expand::preferStrips(photo.size(), m));
        QVERIFY(!expand::preferStrips(photo.size(), QMargins(0, 0, 200, 0))); // breit: als Ganzes
        const QList<expand::Strip> list = expand::strips(m);
        QCOMPARE(list.size(), 3);
        QCOMPARE(int(list[0].side), int(expand::Side::Right));
        QImage current = photo;
        for (const expand::Strip& s : list) {
            const QRect crop = expand::stripCrop(current.size(), s);
            QVERIFY(crop.width() < current.width() || crop.height() < current.height()); // nur ein Ausschnitt
            const QMargins sm = expand::stripMargins(s);
            const QSize area(crop.width() + sm.left() + sm.right(), crop.height() + sm.top() + sm.bottom());
            const expand::Request r = expand::prepare(current.copy(crop), sm, QSize(1024, 1024).scaled(area, Qt::KeepAspectRatioByExpanding));
            // «Antwort» des Modells: das Gesendete, neue Bereiche grün
            QImage answer = r.image.convertToFormat(QImage::Format_ARGB32);
            for (int y = 0; y < answer.height(); ++y)
                for (int x = 0; x < answer.width(); ++x)
                    if (qAlpha(answer.pixel(x, y)) < 128)
                        answer.setPixelColor(x, y, QColor(20, 200, 40));
            current = expand::applyStrip(current, s, answer, r);
            QVERIFY(!current.isNull());
        }
        QCOMPARE(current.size(), QSize(430, 306));
        // Original an seinem Platz (Inneres unverändert), neuer Rand grünlich
        const QColor inner = current.pixelColor(10 + 200, 150);
        QVERIFY(std::abs(inner.red() - photo.pixelColor(200, 150).red()) <= 2);
        QVERIFY(current.pixelColor(428, 150).green() > 150);
        QVERIFY(current.pixelColor(2, 150).green() > 150);
        QVERIFY(current.pixelColor(200, 304).green() > 150);
        // gleich neben der alten Kante schon die Antwort des Modells, kein Spiegelbild des Originals (Video 58: Kaleidoskop)
        QVERIFY(current.pixelColor(10 + 400 + 1, 150).green() > 150);
        QVERIFY(current.pixelColor(8, 150).green() > 150);
        QVERIFY(current.pixelColor(200, 6 + 300).green() > 150 || current.pixelColor(200, 300 + 0).green() > 150);
    }

    // Modell malt den Ausschnitt verkleinert und verschoben (Video 58: Massstab 0,83): Massstab und Verschiebung erkennen
    void imageExpandScaledAnswer()
    {
        QImage photo(600, 900, QImage::Format_RGB32);
        for (int y = 0; y < 900; ++y)
            for (int x = 0; x < 600; ++x) {
                const double v = 0.5 + 0.25 * std::sin(x * 0.031 + std::sin(y * 0.013) * 3) + 0.25 * std::cos(y * 0.027 - x * 0.007);
                photo.setPixel(x, y, qRgb(int(255 * v), int(200 * (1 - v)) + 30, int(120 + 100 * std::sin(x * 0.011 + y * 0.017))));
            }
        const expand::Strip strip{expand::Side::Right, 40};
        const QRect crop = expand::stripCrop(photo.size(), strip);
        const expand::Request r = expand::prepare(photo.copy(crop), expand::stripMargins(strip), QSize(1024, 1536));
        // Antwort(u) = Gesendetes(x) mit u = 0,85 x + (60, 40)
        QImage answer(r.image.size(), QImage::Format_ARGB32);
        answer.fill(QColor(90, 90, 90));
        {
            QPainter p(&answer);
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            p.setTransform(QTransform(0.85, 0, 0, 0.85, 60, 40));
            p.drawImage(0, 0, r.image);
        }
        const expand::Placement pl = expand::answerPlacement(answer, r);
        QVERIFY2(std::abs(pl.sx - 0.85) < 0.01 && std::abs(pl.tx - 60) < 6 && std::abs(pl.ty - 40) < 6,
                 qPrintable(QStringLiteral("%1 %2 %3").arg(pl.sx).arg(pl.tx).arg(pl.ty)));
    }

    // Gespeicherte Antwort eines Randstreifens erneut einsetzen (VEK_STRIP_REPLAY=<Ordner> mit foto.png, streifen-2-antwort.png,
    // VEK_STRIP_RIGHT=<Pixel>): Ausrichtung prüfen ohne neue KI-Anfrage
    void imageExpandStripReplay()
    {
        const QString dir = qEnvironmentVariable("VEK_STRIP_REPLAY");
        if (dir.isEmpty())
            QSKIP("VEK_STRIP_REPLAY nicht gesetzt");
        const QImage photo = QImage(dir + QStringLiteral("/foto.png")).convertToFormat(QImage::Format_RGB32);
        const QImage answer(dir + QStringLiteral("/streifen-2-antwort.png"));
        QVERIFY(!photo.isNull() && !answer.isNull());
        const expand::Strip strip{expand::Side::Right, qEnvironmentVariable("VEK_STRIP_RIGHT").toInt()};
        const QRect crop = expand::stripCrop(photo.size(), strip);
        const QMargins sm = expand::stripMargins(strip);
        const QSize area(crop.width() + sm.left() + sm.right(), crop.height() + sm.top() + sm.bottom());
        const expand::Request r = expand::prepare(photo.copy(crop), sm, answer.size());
        const expand::Placement pl = expand::answerPlacement(answer.convertToFormat(QImage::Format_ARGB32), r);
        qInfo("Placement s %.3f/%.3f t %.1f/%.1f (Fläche %dx%d)", pl.sx, pl.sy, pl.tx, pl.ty, area.width(), area.height());
        const QImage out = expand::applyStrip(photo, strip, answer, r);
        QVERIFY(!out.isNull());
        out.save(dir + QStringLiteral("/replay.png"));
    }

    void imageExpandCore()
    {
        using namespace vek::expand;
        // Seitenverhältnis: 100 x 100 mm auf 16:9 -> links und rechts je 38,9 mm
        const QMarginsF wide = toAspect(QSizeF(100, 100), 16.0 / 9.0);
        QVERIFY(std::abs(wide.left() - 38.8889) < 1e-3 && std::abs(wide.right() - 38.8889) < 1e-3 && wide.top() == 0);
        const QMarginsF tall = toAspect(QSizeF(160, 90), 1.0);
        QVERIFY(std::abs(tall.top() - 35) < 1e-9 && tall.left() == 0);
        // Bedecken mit Skalierung 2: 10 mm im Dokument = 5 mm lokal
        const QTransform t = QTransform::fromScale(2, 2) * QTransform::fromTranslate(20, 30);
        const QMarginsF cover = toCover(QSizeF(50, 40), t, QRectF(10, 30, 120, 80));
        QVERIFY2(std::abs(cover.left() - 5) < 1e-9 && cover.top() == 0 && std::abs(cover.right() - 5) < 1e-9 && cover.bottom() == 0,
                 qPrintable(QStringLiteral("%1 %2 %3 %4").arg(cover.left()).arg(cover.top()).arg(cover.right()).arg(cover.bottom())));
        QCOMPARE(toDocument(cover, t), QMarginsF(10, 0, 10, 0));
        QCOMPARE(fromDocument(QMarginsF(10, 0, 10, 0), t), cover);
        // Seitenrand: Bild oben links 5 mm vom Rand, unten weit weg -> nur links und oben bis -2 mm
        const QMarginsF edge = toPageEdge(QSizeF(100, 80), QTransform::fromTranslate(5, 5), QSizeF(297, 420), 2.0);
        QVERIFY(std::abs(edge.left() - 7) < 1e-9 && std::abs(edge.top() - 7) < 1e-9 && edge.right() == 0 && edge.bottom() == 0);
        // Pixel: 1000 x 800 Pixel auf 100 x 80 mm -> 10 px/mm
        const QMargins px = pixelMargins(QSize(1000, 800), QSizeF(100, 80), QMarginsF(7, 7, 0, 0.04));
        QCOMPARE(px, QMargins(70, 70, 0, 0));
        QCOMPARE(exactMargins(QSize(1000, 800), QSizeF(100, 80), QMargins(70, 70, 0, 5)), QMarginsF(7, 7, 0, 0.5));

        // Anfrage: Original rot 400 x 300, rechts 200 px Rand -> 600 x 300 = 2:1, Modellformat 1536 x 1024
        QImage original(400, 300, QImage::Format_ARGB32);
        original.fill(QColor(200, 40, 40));
        const QMargins right(0, 0, 200, 0);
        const Request request = prepare(original, right, QSize(1536, 1024));
        QCOMPARE(request.image.size(), QSize(1536, 1024));
        QCOMPARE(request.content.size(), QSize(1536, 768)); // 2:1 eingepasst
        QCOMPARE(request.original, QRect(0, 128, 1024, 768));
        QCOMPARE(qAlpha(request.image.pixel(1300, 500)), 0);          // neuer Rand durchsichtig
        QCOMPARE(request.image.pixelColor(500, 500), QColor(200, 40, 40));
        QCOMPARE(qAlpha(request.mask.pixel(500, 500)), 255);           // Original bleibt
        QCOMPARE(qAlpha(request.mask.pixel(1023, 500)), 0);            // Kante zum Rand wird mitgemalt
        QCOMPARE(qAlpha(request.mask.pixel(1300, 500)), 0);
        QCOMPARE(qAlpha(request.mask.pixel(500, 50)), 0);              // Auffüllung oben ebenfalls malen
        QVERIFY(prompt(QString()).contains(QLatin1String("Do not change")));
        QVERIFY(prompt(QStringLiteral("more sky")).endsWith(QLatin1String("more sky")));
        QCOMPARE(withGreyBorder(request).pixelColor(1300, 500), QColor(128, 128, 128));

        // Antwort des Modells: alles grün -> neuer Rand grün, Original innen unverändert rot, an der Naht gemischt
        QImage answer(1536, 1024, QImage::Format_RGB32);
        answer.fill(QColor(30, 160, 60));
        const QImage done = compose(original, right, answer, request, 10);
        QCOMPARE(done.size(), QSize(600, 300));
        QCOMPARE(done.pixelColor(550, 150), QColor(30, 160, 60));
        QCOMPARE(done.pixelColor(200, 150), QColor(200, 40, 40));
        QCOMPARE(done.pixelColor(0, 0), QColor(200, 40, 40));          // links nicht erweitert: keine Naht
        QCOMPARE(done.pixelColor(389, 150), QColor(200, 40, 40));      // knapp vor der Naht
        const QColor seam = done.pixelColor(397, 150);
        QVERIFY2(seam.red() < 200 && seam.red() > 30 && seam.green() > 40, qPrintable(seam.name()));
        // 16 Bit bleibt 16 Bit
        QImage deep = original.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(compose(deep, right, answer, request, 10).format(), QImage::Format_RGBA64);
        QVERIFY(!describe(QSizeF(100, 75), QMarginsF(0, 0, 50, 0), QSize(400, 300), right).isEmpty());

        // Ausrichten: Das Modell hat alles um (7, -5) Pixel verrückt und etwas aufgehellt -> zurückgeschoben und angeglichen
        QImage scene(400, 300, QImage::Format_RGB32);
        {
            QPainter p(&scene);
            QLinearGradient sky(0, 0, 0, 300);
            sky.setColorAt(0, QColor(60, 110, 190));
            sky.setColorAt(1, QColor(200, 210, 190));
            p.fillRect(scene.rect(), sky);
            p.setRenderHint(QPainter::Antialiasing);
            for (int i = 0; i < 25; ++i) {
                p.setBrush(QColor(40 + i * 7 % 180, 120 + i * 13 % 100, 60 + i * 29 % 150));
                p.setPen(Qt::NoPen);
                p.drawEllipse(QPointF(20 + i * 37 % 360, 30 + i * 53 % 240), 8 + i % 5 * 4, 6 + i % 3 * 5);
            }
        }
        const Request sceneRequest = prepare(scene, right, QSize(1536, 1024));
        QImage moved(sceneRequest.image.size(), QImage::Format_RGB32);
        moved.fill(QColor(120, 140, 160));
        {
            QPainter p(&moved);
            p.drawImage(QPoint(7, -5), sceneRequest.image);
            p.fillRect(moved.rect(), QColor(255, 255, 255, 18)); // aufgehellt
        }
        QCOMPARE(answerOffset(moved, sceneRequest), QPoint(7, -5));
        // Leicht vergrössert (Video 58: Naht nur rechts): Massstab und Verschiebung je Achse
        QImage zoomed(sceneRequest.image.size(), QImage::Format_RGB32);
        zoomed.fill(QColor(120, 140, 160));
        {
            QPainter p(&zoomed);
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            p.setTransform(QTransform(1.015, 0, 0, 1.015, -6, 4)); // gesendet x -> Antwort 1,015 x - 6
            p.drawImage(0, 0, sceneRequest.image);
        }
        const Placement zoomPlace = answerPlacement(zoomed, sceneRequest);
        QVERIFY2(std::abs(zoomPlace.sx - 1.015) < 0.004 && std::abs(zoomPlace.sy - 1.015) < 0.004,
                 qPrintable(QStringLiteral("%1 %2 %3 %4").arg(zoomPlace.sx).arg(zoomPlace.sy).arg(zoomPlace.tx).arg(zoomPlace.ty)));
        const QImage zoomAligned = alignAnswer(zoomed, sceneRequest);
        for (const QPoint& probe : {QPoint(sceneRequest.original.left() + 40, sceneRequest.original.center().y()),
                                    QPoint(sceneRequest.original.right() - 40, sceneRequest.original.center().y())}) {
            const QColor want = sceneRequest.image.pixelColor(probe), got = zoomAligned.pixelColor(probe);
            QVERIFY2(std::abs(want.red() - got.red()) + std::abs(want.green() - got.green()) + std::abs(want.blue() - got.blue()) <= 30,
                     qPrintable(QStringLiteral("%1,%2: %3 statt %4").arg(probe.x()).arg(probe.y()).arg(got.name(), want.name())));
        }
        const QImage aligned = alignAnswer(moved, sceneRequest);
        const QPoint probe = sceneRequest.original.center();
        const QColor want = sceneRequest.image.pixelColor(probe), got = aligned.pixelColor(probe);
        QVERIFY2(std::abs(want.red() - got.red()) <= 4 && std::abs(want.green() - got.green()) <= 4 && std::abs(want.blue() - got.blue()) <= 4,
                 qPrintable(want.name() + QLatin1Char(' ') + got.name()));
    }

    // Was hat sich am Original geändert (ROKA 01.12.): Schnappschuss je Fassung, Änderungsarten, Wortvergleich und
    // «Geändertes übernehmen», das eigene Korrekturen in unveränderten Texten stehen lässt
    // Datumsfelder in Vorlagen (ROKA 01.12.): [YYYY] [MM] [MMM] … beim Öffnen, Monatsname in der Sprache der Seite
    // Stiltransfer (ROKA 01.12.): AdaIN-Modelle neben dem Programm; Ergebnis in Bildgrösse, Monets Malstruktur verändert das Bild
    void styleTransferModel()
    {
        if (!matting::styleTransferReady())
            QSKIP("Stiltransfer-Modelle oder ONNX Runtime fehlen");
        QImage photo(320, 200, QImage::Format_ARGB32);
        photo.fill(QColor(200, 120, 60));
        QPainter(&photo).fillRect(QRect(40, 40, 120, 80), QColor(30, 60, 140));
        const QImage monet(QStringLiteral(":/styles/monet-impression-soleil-levant.jpg"));
        QVERIFY(!monet.isNull());
        QString error;
        const QImage styled = matting::styleTransfer(photo, monet, 0.8, 256, &error);
        QVERIFY2(!styled.isNull(), qPrintable(error));
        QCOMPARE(styled.size(), photo.size());
        QVERIFY(styled.pixelColor(100, 80) != photo.pixelColor(100, 80));
    }

    // Rechter Tabulator mit Füllzeichen (Inhaltsverzeichnis): Seitenzahl bündig am rechten Rand, Punkte dazwischen
    void rightTabVariableFont()
    {
        // Vorlagen Teil A (03.12.): rechter Tabulator mit Füllpunkten brach bei variabler Schrift (Source Sans 3) um
        const int id = QFontDatabase::addApplicationFont(QStringLiteral(VEK_SOURCE_DIR "/tests/data/SourceSans3-VF.ttf"));
        QVERIFY(id >= 0);
        const QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        QVERIFY(!family.isEmpty());
        const QStringList rows{QStringLiteral("Präsidentin\tAndrea Bachmann"), QStringLiteral("Vizepräsident\tLukas Gerber"),
                               QStringLiteral("Kassier\tMarco Steiner"), QStringLiteral("Aktuarin\tSabine Huber-Keller")};
        for (const QString& text : rows) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(170, 30));
            t.setPlainText(text, CharFormat(family, 10.5));
            QList<TextParagraph> ps = t.paragraphs();
            ps[0].rightTab = true;
            ps[0].tabLeader = QStringLiteral(".");
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(170, 30)}, true);
            const int last = int(text.size()) - 1;
            QVERIFY2(std::abs(flow.caret(last).top.y() - flow.caret(0).top.y()) < 0.01, qPrintable(text + QStringLiteral(": umgebrochen")));
            QRectF r;
            for (const TextPiece& piece : flow.pieces(0))
                r = r.united(piece.path.boundingRect());
            QVERIFY2(std::abs(r.right() - 170.0) < 1.0, qPrintable(text + QStringLiteral(": rechts bei ") + QString::number(r.right())));
        }
        // Fett über die Gewichtsachse: breiter als normal (Vorlagen Teil E: «fett» blieb bei variablen Schriften normal)
        auto widthOf = [&](bool bold) {
            TextObject t(TextObject::Kind::Artistic, QSizeF());
            CharFormat cf(family, 20);
            cf.bold = bold;
            t.setPlainText(QStringLiteral("Mustermann Bold"), cf);
            std::unique_ptr<QTextDocument> doc = t.toDocument(false);
            TextFlow flow(*doc, {QSizeF(500, 100)}, false);
            QRectF r;
            for (const TextPiece& piece : flow.pieces(0))
                r = r.united(piece.path.boundingRect());
            return r.width();
        };
        // Teil C: Bodoni Moda kursiv (variabel, Achsen wght+opsz), 7,5 pt, Rahmen 75 mm – Preis brach in die nächste Zeile
        {
            const int bid = QFontDatabase::addApplicationFont(QStringLiteral(VEK_SOURCE_DIR "/tests/data/BodoniModa-Italic-VF.ttf"));
            QVERIFY(bid >= 0);
            const QString bodoni = QFontDatabase::applicationFontFamilies(bid).value(0);
            const QString text = QStringLiteral("Chasselas · Rebhang · 26\t6.50");
            TextObject t(TextObject::Kind::Paragraph, QSizeF(75, 20));
            CharFormat cf(bodoni, 7.5);
            cf.italic = true;
            t.setPlainText(text, cf);
            QList<TextParagraph> ps = t.paragraphs();
            ps[0].rightTab = true;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(75, 20)}, true);
            QVERIFY2(std::abs(flow.caret(int(text.size()) - 1).top.y() - flow.caret(0).top.y()) < 0.01, "Bodoni kursiv: umgebrochen");
            QRectF r;
            for (const TextPiece& piece : flow.pieces(0))
                r = r.united(piece.path.boundingRect());
            QVERIFY2(std::abs(r.right() - 75.0) < 1.0, qPrintable(QStringLiteral("Bodoni kursiv: rechts bei %1").arg(r.right())));
            QFontDatabase::removeApplicationFont(bid);
        }
        const double regular = widthOf(false), bold = widthOf(true);
        // Qt trägt die Gewichtsachse nicht durch QTextCharFormat; fett kommt dann nur über die benannten Schnitte.
        // Ältere fontconfig (Debian 13) meldet bei nachgeladenen variablen Schriften nur einen Schnitt.
        if (QFontDatabase::styles(family).size() < 2)
            QEXPECT_FAIL("", "variable Schrift ohne benannte Schnitte (fontconfig): Gewichtsachse geht im Textformat verloren", Continue);
        QVERIFY2(bold > regular * 1.03, qPrintable(QStringLiteral("normal %1, fett %2").arg(regular).arg(bold)));
        // «Familie Schnitt» (Teil M: «Sniglet ExtraBold»): Schnitt im Namen wird zur Stärke
        {
            TextObject t(TextObject::Kind::Artistic, QSizeF());
            t.setPlainText(QStringLiteral("Mustermann Bold"), CharFormat(family + QStringLiteral(" Black"), 20));
            std::unique_ptr<QTextDocument> doc = t.toDocument(false);
            TextFlow flow(*doc, {QSizeF(500, 100)}, false);
            QRectF r;
            for (const TextPiece& piece : flow.pieces(0))
                r = r.united(piece.path.boundingRect());
            // Dieselbe fontconfig-Grenze: ohne benannte Schnitte gibt es auch kein Black. Betrifft im Programm nur Schriften,
            // die bei laufendem TANGENTA nachinstalliert werden (fontmatch::reloadInstalledFonts); nach dem Neustart kommen sie
            // über fontconfig mit allen Schnitten.
            if (QFontDatabase::styles(family).size() < 2)
                QEXPECT_FAIL("", "variable Schrift ohne benannte Schnitte (fontconfig): kein Black", Continue);
            QVERIFY2(r.width() > bold, qPrintable(QStringLiteral("Black %1, fett %2").arg(r.width()).arg(bold)));
        }
        QFontDatabase::removeApplicationFont(id);
    }

    void rightTabWithLeader()
    {
        auto flowOf = [](bool right, const QString& leader, QRectF* extent, int* dots) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(80, 30));
            t.setPlainText(QStringLiteral("Kapitel eins	12"), CharFormat(QStringLiteral("Arial"), 11));
            QList<TextParagraph> ps = t.paragraphs();
            ps[0].rightTab = right;
            ps[0].tabLeader = leader;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(80, 30)}, true);
            QRectF r;
            int n = 0;
            for (const TextPiece& piece : flow.pieces(0)) {
                r = r.united(piece.path.boundingRect());
                n += int(piece.extras.toSubpathPolygons().size());
            }
            *extent = r;
            *dots = n;
        };
        QRectF plain, right;
        int plainDots = 0, rightDots = 0;
        flowOf(false, QString(), &plain, &plainDots);
        flowOf(true, QStringLiteral("."), &right, &rightDots);
        QVERIFY2(std::abs(right.right() - 80.0) < 1.0, qPrintable(QString::number(right.right())));
        QVERIFY(plain.right() < 60.0);
        QCOMPARE(plainDots, 0);
        QVERIFY2(rightDots > 20, qPrintable(QString::number(rightDots)));
        // eingerückter Absatz (Inhaltsverzeichnis Ebene 2): Punkte beginnen gleich nach dem Text, nicht um den Einzug versetzt
        {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(80, 30));
            t.setPlainText(QStringLiteral("Kapitel eins	12"), CharFormat(QStringLiteral("Arial"), 11));
            QList<TextParagraph> ps = t.paragraphs();
            ps[0].rightTab = true;
            ps[0].tabLeader = QStringLiteral(".");
            ps[0].indentLeft = 10.0;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(80, 30)}, true);
            QRectF dots, all;
            for (const TextPiece& piece : flow.pieces(0)) {
                dots = dots.united(piece.extras.boundingRect());
                all = all.united(piece.path.boundingRect());
            }
            // Text «Kapitel eins» (11 pt) ist rund 22 mm breit, ab 10 mm Einzug -> Punkte ab etwa 33 mm, nicht ab 43 mm
            QVERIFY2(dots.left() < 38.0 && dots.left() > 28.0, qPrintable(QString::number(dots.left())));
            QVERIFY2(dots.right() < all.right() - 3.0, qPrintable(QStringLiteral("%1 %2").arg(dots.right()).arg(all.right())));
        }
        // Speichern und Laden
        TextObject t(TextObject::Kind::Paragraph, QSizeF(80, 30));
        t.setPlainText(QStringLiteral("a	b"), CharFormat(QStringLiteral("Arial"), 11));
        QList<TextParagraph> ps = t.paragraphs();
        ps[0].rightTab = true;
        ps[0].tabLeader = QStringLiteral(".");
        ps[0].anchor = QStringLiteral("k1");
        t.setParagraphs(ps);
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(t));
        const TextParagraph& b = node_cast<TextObject>(back.get())->paragraphs()[0];
        QVERIFY(b.rightTab);
        QCOMPARE(b.tabLeader, QStringLiteral("."));
        QCOMPARE(b.anchor, QStringLiteral("k1"));
    }

    // Hurenkinder und Schusterjungen (ROKA 02.12.): zwei verkettete Rahmen, Absatz 2 mit vier Zeilen
    void baselineGridPerParagraph()
    {
        // ROKA 03.12. (wie InDesign): Absatz folgt dem Dokumentraster mit allen Zeilen, nur der ersten oder gar nicht
        const QString heading = QStringLiteral("Jahresbericht des Naturschutzvereins Erlenmoos");
        const QString body = QStringLiteral("eins zwei drei vier fünf sechs sieben acht neun zehn elf zwölf dreizehn vierzehn");
        QList<double> lines;
        for (int i = 0; i < 60; ++i)
            lines << 5.0 + 5.0 * i;
        auto measure = [&](TextParagraph::GridAlign mode) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(60, 300));
            t.setPlainText(heading + QLatin1Char('\n') + body, CharFormat(QStringLiteral("Arial"), 10));
            QList<TextParagraph> ps = t.paragraphs();
            for (TextRun& r : ps[0].runs)
                r.format.sizePt = 20;
            ps[0].gridAlign = mode;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(60, 300)}, true, {lines});
            // Zeilenanfänge über die Caret-Höhen: erste und zweite Zeile der Überschrift, zwei Zeilen des Fliesstexts
            QList<double> tops;
            double last = -1;
            for (int i = 0; i < doc->characterCount() - 1; ++i) {
                const double y = flow.caret(i).top.y();
                if (y > last + 0.01) {
                    tops << y;
                    last = y;
                }
            }
            return tops;
        };
        const QList<double> all = measure(TextParagraph::GridAlign::AllLines);
        const QList<double> first = measure(TextParagraph::GridAlign::FirstLine);
        const QList<double> none = measure(TextParagraph::GridAlign::None);
        QVERIFY2(all.size() >= 4 && first.size() >= 4 && none.size() >= 4, qPrintable(QString::number(all.size())));
        auto onGrid = [](double d) { return std::abs(d / 5.0 - std::round(d / 5.0)) < 0.002; };
        // Alle Zeilen: Abstand der Überschriftzeilen ein Vielfaches des Rasters (grosse Schrift -> 2 Schritte)
        QVERIFY2(onGrid(all[1] - all[0]) && all[1] - all[0] >= 9.99, qPrintable(QString::number(all[1] - all[0])));
        // Nur erste Zeile: eigener, engerer Zeilenabstand
        QVERIFY2(first[1] - first[0] < all[1] - all[0] - 0.5, qPrintable(QStringLiteral("%1 %2").arg(first[1] - first[0]).arg(all[1] - all[0])));
        QCOMPARE(first[0], all[0]); // erste Zeile auf derselben Rasterlinie
        // Nicht ausrichten: erste Zeile ganz oben, nicht auf die Rasterlinie geschoben
        QVERIFY2(none[0] < all[0] - 0.01 || !onGrid(none[1] - none[0]), qPrintable(QStringLiteral("%1 %2").arg(none[0]).arg(all[0])));
        // Der Fliesstext danach rastet in allen Fällen wieder ein: seine Zeilen liegen 5 mm auseinander
        for (const QList<double>& t : {all, first, none})
            QVERIFY2(std::abs((t[t.size() - 1] - t[t.size() - 2]) - 5.0) < 0.01, qPrintable(QString::number(t[t.size() - 1] - t[t.size() - 2])));
        // Speichern und Laden, Stil überträgt die Einstellung
        TextParagraph p;
        p.gridAlign = TextParagraph::GridAlign::FirstLine;
        StyleSheet sheet;
        ParagraphStyle h;
        h.name = QStringLiteral("Überschrift 1");
        h.paragraph = p;
        sheet.paragraphs << h;
        const StyleSheet back = StyleSheet::fromJson(sheet.toJson());
        TextParagraph target;
        back.applyParagraph(target, QStringLiteral("Überschrift 1"));
        QCOMPARE(target.gridAlign, TextParagraph::GridAlign::FirstLine);
    }

    void tabJumpsToHangingIndent()
    {
        // Vorlagen Teil L (03.12.): Tabulator nach der Nummer bei hängendem Einzug sprang auf den Standard-Tabstopp
        // (12,5 mm) statt wie in Word auf den linken Einzug
        TextObject t(TextObject::Kind::Paragraph, QSizeF(100, 30));
        t.setPlainText(QStringLiteral("1	Marktplatz"), CharFormat(QStringLiteral("Arial"), 10));
        QList<TextParagraph> ps = t.paragraphs();
        ps[0].indentLeft = 8.0; // erste Zeile beginnt bei 3 mm, Text danach bei 8 mm
        ps[0].indentFirst = -5.0;
        t.setParagraphs(ps);
        std::unique_ptr<QTextDocument> doc = t.toDocument(true);
        TextFlow flow(*doc, {QSizeF(100, 30)}, true);
        QList<double> lefts;
        for (const TextPiece& piece : flow.pieces(0))
            for (const QPolygonF& poly : piece.path.toSubpathPolygons())
                lefts << poly.boundingRect().left();
        std::sort(lefts.begin(), lefts.end());
        QVERIFY(!lefts.isEmpty());
        // erste Glyphe «1» am Rand, «M» beim Einzug 5 mm
        double text = 1e9;
        for (double l : lefts)
            if (l > lefts.first() + 2.0)
                text = std::min(text, l);
        QVERIFY2(std::abs(text - lefts.first() - 5.0) < 0.8, qPrintable(QStringLiteral("Rand %1, Text %2").arg(lefts.first()).arg(text)));
    }

    void bulletFollowsIndent()
    {
        // Vorlagen Teil G (03.12.): der Aufzählungspunkt blieb bei Absatzeinzug am Rahmenrand stehen
        auto gap = [](double indent) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(100, 30));
            t.setPlainText(QStringLiteral("Aufgabe"), CharFormat(QStringLiteral("Arial"), 10));
            QList<TextParagraph> ps = t.paragraphs();
            ps[0].bullet = true;
            ps[0].indentLeft = indent;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(100, 30)}, true);
            double bulletLeft = 1e9, textLeft = 1e9;
            for (const TextPiece& piece : flow.pieces(0)) {
                const QRectF all = piece.path.boundingRect();
                const QRectF extras = piece.extras.boundingRect();
                bulletLeft = std::min(bulletLeft, extras.left());
                // Text = Glyphen ohne den Punkt: rechts vom Punkt
                for (const QPolygonF& poly : piece.path.toSubpathPolygons())
                    if (poly.boundingRect().left() > extras.right() + 0.01)
                        textLeft = std::min(textLeft, poly.boundingRect().left());
                Q_UNUSED(all);
            }
            return std::pair{bulletLeft, textLeft - bulletLeft};
        };
        const auto [b0, g0] = gap(0.0);
        const auto [b3, g3] = gap(3.0);
        QVERIFY2(std::abs((b3 - b0) - 3.0) < 0.05, qPrintable(QStringLiteral("Punkt %1 -> %2").arg(b0).arg(b3)));
        QVERIFY2(std::abs(g3 - g0) < 0.05, qPrintable(QStringLiteral("Abstand %1 -> %2").arg(g0).arg(g3)));
    }

    void keepLinesTogetherSingleWord()
    {
        // ROKA 03.12. (Video 70): ein einzelnes Wort allein auf der letzten Zeile ist ebenfalls ein Hurenkind
        const CharFormat font(QStringLiteral("Arial"), 10);
        const QString text = QStringLiteral("Am ersten Samstag des Monats zeigen wir dort, wie eine Röstung abläuft und Sie dürfen "
                                            "die frischen Bohnen gleich probieren.");
        auto lastLineWords = [&](int keep, double width) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(width, 500));
            t.setPlainText(text, font);
            QList<TextParagraph> ps = t.paragraphs();
            for (TextParagraph& para : ps)
                para.keepFirst = para.keepLast = keep;
            t.setParagraphs(ps);
            std::unique_ptr<QTextDocument> doc = t.toDocument(true);
            TextFlow flow(*doc, {QSizeF(width, 500)}, true);
            const double lastTop = flow.caret(int(text.size())).top.y();
            int words = 0;
            for (int i = 0; i < text.size(); ++i)
                if ((i == 0 || text.at(i - 1) == QLatin1Char(' ')) && text.at(i) != QLatin1Char(' ')
                    && std::abs(flow.caret(i).top.y() - lastTop) < 0.01)
                    ++words;
            return words;
        };
        // Breite suchen, bei der ohne Regel nur «probieren.» auf der letzten Zeile steht
        double width = 0;
        for (double w = 30; w <= 120 && width == 0; w += 0.5)
            if (lastLineWords(1, w) == 1)
                width = w;
        QVERIFY2(width > 0, "keine Breite mit einzelnem Wort gefunden");
        QCOMPARE(lastLineWords(1, width), 1);
        QVERIFY2(lastLineWords(2, width) >= 2, qPrintable(QString::number(width)));
    }

    void keepLinesTogether()
    {
        const CharFormat font(QStringLiteral("Arial"), 10);
        const QString second = QStringLiteral("eins zwei drei vier fünf sechs sieben acht neun zehn elf zwölf dreizehn vierzehn "
                                              "fünfzehn sechzehn siebzehn achtzehn neunzehn zwanzig einundzwanzig");
        auto makeDoc = [&](int keep) {
            TextObject t(TextObject::Kind::Paragraph, QSizeF(40, 500));
            t.setPlainText(QStringLiteral("Erster\n") + second, font);
            QList<TextParagraph> ps = t.paragraphs();
            for (TextParagraph& para : ps)
                para.keepFirst = para.keepLast = keep;
            t.setParagraphs(ps);
            return t.toDocument(true);
        };
        // Zeilenhöhe und Zeilenzahl von Absatz 2 messen (ein hoher Rahmen)
        std::unique_ptr<QTextDocument> probe = makeDoc(1);
        const int secondStart = probe->findBlockByNumber(1).position();
        double lineH = 0;
        int secondLines = 0;
        {
            TextFlow tall(*probe, {QSizeF(40, 500)}, true);
            lineH = tall.caret(0).height;
            const double top2 = tall.caret(secondStart).top.y();
            const double bottom = tall.caret(probe->characterCount() - 1).top.y();
            secondLines = int(std::lround((bottom - top2) / lineH)) + 1;
        }
        QVERIFY2(lineH > 1 && secondLines >= 4, qPrintable(QStringLiteral("%1 %2").arg(lineH).arg(secondLines)));
        auto firstInSecondFrame = [&](int keep, double frameLines) {
            std::unique_ptr<QTextDocument> doc = makeDoc(keep);
            TextFlow flow(*doc, {QSizeF(40, lineH * frameLines), QSizeF(40, 500)}, true);
            return flow.frameRange(1).first;
        };
        // Schusterjunge: Platz für Absatz 1 und eine Zeile von Absatz 2
        const int orphanOff = firstInSecondFrame(1, 2.5);
        const int orphanOn = firstInSecondFrame(2, 2.5);
        QVERIFY2(orphanOff > secondStart, qPrintable(QString::number(orphanOff))); // ohne: eine Zeile bleibt zurück
        QCOMPARE(orphanOn, secondStart);                                            // mit: ganzer Absatz hinüber
        // Hurenkind: Platz für alles ausser der letzten Zeile von Absatz 2
        const double room = 1 + secondLines - 1 + 0.5;
        const int widowOff = firstInSecondFrame(1, room);
        const int widowOn = firstInSecondFrame(2, room);
        QVERIFY2(widowOn < widowOff && widowOn > secondStart, qPrintable(QStringLiteral("%1 %2 %3").arg(widowOn).arg(widowOff).arg(secondStart)));
        // genau zwei Zeilen im zweiten Rahmen
        {
            std::unique_ptr<QTextDocument> doc = makeDoc(2);
            TextFlow flow(*doc, {QSizeF(40, lineH * room), QSizeF(40, 500)}, true);
            const double a = flow.caret(flow.frameRange(1).first).top.y(), b = flow.caret(doc->characterCount() - 1).top.y();
            QCOMPARE(int(std::lround((b - a) / lineH)) + 1, 2);
        }
        // Speichern/Laden und Absatzstil
        TextObject t(TextObject::Kind::Paragraph, QSizeF(40, 50));
        t.setPlainText(QStringLiteral("x"), font);
        QList<TextParagraph> ps = t.paragraphs();
        ps[0].keepFirst = 3;
        ps[0].keepLast = 2;
        t.setParagraphs(ps);
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(t));
        QCOMPARE(node_cast<TextObject>(back.get())->paragraphs()[0].keepFirst, 3);
        QCOMPARE(node_cast<TextObject>(back.get())->paragraphs()[0].keepLast, 2);
    }

    void duplicateIdsOnLoadAndCopy()
    {
        // Fehlerbericht 05.12. (Kalender 2027): doppelte Ids in der Datei. Die Linie auf Seite 2 hatte dieselbe Id wie
        // eine Linie auf Seite 1; der Text am Pfad auf Seite 2 hing danach an der Linie von Seite 1.
        QString error;
        std::unique_ptr<Document> doc = io::load(QStringLiteral(VEK_SOURCE_DIR "/tests/data/doppelte-ids.vek"), &error);
        QVERIFY2(doc, qPrintable(error));
        QVERIFY(doc->loadNotice().contains(QStringLiteral("doppelte")));
        QCOMPARE(doc->pageOf(500), &doc->page(0)); // erstes Vorkommen behält seine Id
        const TextObject* text = nullptr;
        std::function<void(const Node&)> findText = [&](const Node& n) {
            if (const auto* t = node_cast<TextObject>(&n); t && t->onPath())
                text = t;
            for (int i = 0; i < n.childCount(); ++i)
                findText(*n.child(i));
        };
        findText(doc->page(1));
        QVERIFY(text);
        QVERIFY(text->pathObject() != 500);
        QCOMPARE(doc->pageOf(text->pathObject()), &doc->page(1));
        QVERIFY2(text->path().boundingRect().center().y() > 250,
                 qPrintable(QString::number(text->path().boundingRect().center().y())));

        // Keine Kaskade: neue Ids liegen über der grössten; eindeutige Knoten (auch 13, das ein Zähler ab 13 träfe) bleiben
        {
            auto node = [](const QString& id, const QJsonArray& children = {}) {
                QJsonObject o{{QStringLiteral("id"), id}};
                if (!children.isEmpty())
                    o[QStringLiteral("children")] = children;
                return o;
            };
            QJsonObject root = node(QStringLiteral("1"), {node(QStringLiteral("2"), {node(QStringLiteral("10")), node(QStringLiteral("12"))}),
                                                          node(QStringLiteral("3"), {node(QStringLiteral("12")), node(QStringLiteral("13"))})});
            const serial::IdRepair r = serial::repairDuplicateIds(root);
            QCOMPARE(r.renumbered, 1);
            const QJsonArray second = root[QStringLiteral("children")].toArray()[1].toObject()[QStringLiteral("children")].toArray();
            QCOMPARE(second[0].toObject()[QStringLiteral("id")].toString(), QStringLiteral("14"));
            QCOMPARE(second[1].toObject()[QStringLiteral("id")].toString(), QStringLiteral("13"));
        }

        // Kopieren (Ids::Drop): kopierter Text am Pfad folgt der kopierten Linie, nicht dem Original
        Document d;
        NodeId curve = InvalidNodeId, onPath = InvalidNodeId;
        const NodeId layer = d.page(0).child(0)->id();
        {
            Transaction tx(d, QStringLiteral("Aufbau"));
            auto c = std::make_unique<CurveObject>();
            c->setSubPaths({SubPath{{CurveNode{QPointF(20, 100)}, CurveNode{QPointF(180, 100)}}, false}});
            curve = tx.insert(layer, -1, std::move(c));
            auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t->setPlainText(QStringLiteral("Am Pfad"), CharFormat(QStringLiteral("Arial"), 20));
            t->setPathFit(curve, 0, 0, false);
            onPath = tx.insert(layer, -1, std::move(t));
            tx.commit();
        }
        {
            Transaction tx(d, QStringLiteral("Duplizieren"));
            tx.insert(layer, -1, serial::fromJson(serial::toJson(*d.find(onPath)), serial::Ids::Drop)); // Text zuerst
            tx.insert(layer, -1, serial::fromJson(serial::toJson(*d.find(curve)), serial::Ids::Drop));
            tx.commit();
        }
        const Node& lay = *d.page(0).child(0);
        const auto* copyText = node_cast<TextObject>(lay.child(2));
        const auto* copyCurve = node_cast<CurveObject>(lay.child(3));
        QVERIFY(copyText && copyCurve);
        QCOMPARE(copyText->pathObject(), copyCurve->id());
        QCOMPARE(d.findAs<TextObject>(onPath)->pathObject(), curve);
        d.undo();
        QCOMPARE(lay.childCount(), 2);
        d.redo();
        QCOMPARE(node_cast<TextObject>(d.page(0).child(0)->child(2))->pathObject(), d.page(0).child(0)->child(3)->id());
    }

    void templateDateFields()
    {
        const QDateTime when(QDate(2027, 3, 6), QTime(9, 5, 4));
        const QLocale de(QStringLiteral("de_CH")), fr(QStringLiteral("fr_FR"));
        QCOMPARE(templatefields::fill(QStringLiteral("Bern, [DD].[MM].[YYYY] um [HH]:[mm]"), when, de), QStringLiteral("Bern, 06.03.2027 um 09:05"));
        QCOMPARE(templatefields::fill(QStringLiteral("[D]. [MMM] [YY], [DDDD], [H]:[mm]:[ss]"), when, de), QStringLiteral("6. März 27, Samstag, 9:05:04"));
        QCOMPARE(templatefields::fill(QStringLiteral("[MMM] [M]"), when, fr), QStringLiteral("mars 3"));
        // Jahr mit Versatz (Neujahrskarte im Dezember); bei anderen Feldern bleibt der Versatz stehen
        QCOMPARE(templatefields::fill(QStringLiteral("Prosit [YYYY+1]! Rückblick [YYYY-1], [YY+1]"), when, de),
                 QStringLiteral("Prosit 2028! Rückblick 2026, 28"));
        QCOMPARE(templatefields::fill(QStringLiteral("[MM+1]"), when, de), QStringLiteral("[MM+1]"));
        // Zentrierter Grafiktext: Mitte bleibt stehen, wenn das Datum kürzer ist als das Feld (Vorlagen Teil I)
        {
            Document d;
            NodeId id = InvalidNodeId;
            {
                Transaction tx(d, QStringLiteral("Aufbau"));
                auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
                t->setPlainText(QStringLiteral("Bezug [YYYY+1] im Frühling"), CharFormat(QStringLiteral("Arial"), 20));
                QList<TextParagraph> ps = t->paragraphs();
                ps[0].align = TextParagraph::Align::Center;
                t->setParagraphs(ps);
                t->setTransform(QTransform::fromTranslate(50, 50));
                id = tx.insert(d.page(0).child(0)->id(), -1, std::move(t));
                tx.commit();
            }
            const double centerBefore = d.findAs<TextObject>(id)->path().boundingRect().center().x();
            QCOMPARE(templatefields::fillDocument(d, when), 1);
            const auto* filled = d.findAs<TextObject>(id);
            QVERIFY(filled && filled->paragraphs().first().runs.first().text.contains(QStringLiteral("2028")));
            QVERIFY2(std::abs(filled->path().boundingRect().center().x() - centerBefore) < 0.05,
                     qPrintable(QStringLiteral("%1 -> %2").arg(centerBefore).arg(filled->path().boundingRect().center().x())));
        }
        QCOMPARE(templatefields::fill(QStringLiteral("[XX] [mm] [Mm]"), when, de), QStringLiteral("[XX] 05 [Mm]")); // nur bekannte Felder
        QVERIFY(!templatefields::contains(QStringLiteral("Preis [CHF]")));
        Document doc;
        NodeId text = InvalidNodeId, table = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Aufbau"));
            auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t->setPlainText(QStringLiteral("Rechnung vom [DD].[MM].[YYYY]"));
            text = tx.insert(doc.page(0).child(0)->id(), -1, std::move(t));
            auto tb = std::make_unique<TableObject>(QSizeF(60, 20), 2, 2);
            tb->setCellText(1, 1, QStringLiteral("[MMM] [YYYY]"));
            table = tx.insert(doc.page(0).child(0)->id(), -1, std::move(tb));
            tx.commit();
        }
        doc.setClean();
        const int steps = doc.undoCount();
        QCOMPARE(templatefields::fillDocument(doc, when), 2);
        QCOMPARE(doc.findAs<TextObject>(text)->plainText(), QStringLiteral("Rechnung vom 06.03.2027"));
        QVERIFY(doc.findAs<TableObject>(table)->cell(1, 1).text.endsWith(QStringLiteral(" 2027")));
        QCOMPARE(doc.undoCount(), steps);
        QCOMPARE(templatefields::fillDocument(doc, when), 0);
        // Seite ohne eigene Sprache: Oberflächensprache (Video 61: englische Oberfläche, deutsches System -> «Dezember»)
        templatefields::setFallbackLanguage(QStringLiteral("en"));
        {
            Transaction tx(doc, QStringLiteral("Feld"));
            tx.modify<TableObject>(table, [](TableObject& t) { t.setCellText(0, 0, QStringLiteral("[MMM]")); });
            tx.commit();
        }
        templatefields::fillDocument(doc, when);
        templatefields::setFallbackLanguage(QString());
        QCOMPARE(doc.findAs<TableObject>(table)->cell(0, 0).text, QStringLiteral("March"));
    }

    void multilingualSourceChanges()
    {
        Document doc;
        NodeId title = InvalidNodeId, body = InvalidNodeId, box = InvalidNodeId, gone = InvalidNodeId;
        const NodeId layer = doc.page(0).child(0)->id();
        {
            Transaction tx(doc, QStringLiteral("Aufbau"));
            auto t1 = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t1->setPlainText(QStringLiteral("Schaukäserei Bergwies"));
            title = tx.insert(layer, -1, std::move(t1));
            auto t2 = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(80, 30));
            t2->setPlainText(QStringLiteral("Führungen jeden Samstag um 10 Uhr."));
            body = tx.insert(layer, -1, std::move(t2));
            box = tx.insert(layer, -1, std::make_unique<RectangleObject>(QSizeF(20, 10)));
            auto t3 = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t3->setPlainText(QStringLiteral("Nur im Sommer"));
            gone = tx.insert(layer, -1, std::move(t3));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Sprache"));
            QVERIFY(doclang::addLanguage(tx, doc, QStringLiteral("en"), QStringLiteral("de")));
            tx.commit();
        }
        doc.setActiveLanguage(QStringLiteral("en"));
        const Page* en = &doc.page(0);
        QVERIFY(!en->sourceSnapshot().isEmpty());
        QCOMPARE(en->sourceSnapshot().size(), 4);
        QVERIFY(doclang::sourceChanges(doc, *en).isEmpty());
        // «Übersetzung» von Hand inkl. eigener Korrektur im Titel
        auto counterpart = [&doc](NodeId original) {
            NodeId found = InvalidNodeId;
            std::function<void(const Node&)> walk = [&](const Node& n) {
                if (n.sourceId() == original)
                    found = n.id();
                for (int c = 0; c < n.childCount(); ++c)
                    walk(*n.child(c));
            };
            walk(doc.page(0));
            return found;
        };
        {
            Transaction tx(doc, QStringLiteral("Übersetzt"));
            tx.modify<TextObject>(counterpart(title), [](TextObject& t) { t.setPlainText(QStringLiteral("Bergwies Show Dairy")); });
            tx.modify<TextObject>(counterpart(body), [](TextObject& t) { t.setPlainText(QStringLiteral("Guided tours every Saturday at 10 am.")); });
            tx.commit();
        }
        // Original ändern: Text, Lage, neu, gelöscht
        doc.setActiveLanguage(QStringLiteral("de"));
        {
            Transaction tx(doc, QStringLiteral("Original"));
            tx.modify<TextObject>(body, [](TextObject& t) { t.setPlainText(QStringLiteral("Führungen jeden Sonntag um 11 Uhr.")); });
            tx.modifySubtree<DrawObject>(box, [](DrawObject& o) { o.applyTransform(QTransform::fromTranslate(30, 5)); });
            auto t4 = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t4->setPlainText(QStringLiteral("Eintritt frei"));
            tx.insert(layer, -1, std::move(t4));
            tx.remove(gone);
            tx.commit();
        }
        doc.setActiveLanguage(QStringLiteral("en"));
        en = &doc.page(0);
        QCOMPARE(doc.variantState(0, QStringLiteral("en")), Document::VariantState::Outdated);
        const QList<doclang::SourceChange> changes = doclang::sourceChanges(doc, *en);
        QCOMPARE(changes.size(), 4);
        QHash<int, doclang::SourceChange> byKind;
        for (const doclang::SourceChange& c : changes)
            byKind.insert(int(c.kind), c);
        const doclang::SourceChange text = byKind.value(int(doclang::SourceChange::Kind::Text));
        QCOMPARE(text.originalId, body);
        QCOMPARE(text.before, QStringLiteral("Führungen jeden Samstag um 10 Uhr."));
        QCOMPARE(text.after, QStringLiteral("Führungen jeden Sonntag um 11 Uhr."));
        QCOMPARE(text.variantId, counterpart(body));
        QCOMPARE(byKind.value(int(doclang::SourceChange::Kind::Changed)).originalId, box);
        QCOMPARE(byKind.value(int(doclang::SourceChange::Kind::Added)).after, QStringLiteral("Eintritt frei"));
        QCOMPARE(byKind.value(int(doclang::SourceChange::Kind::Removed)).before, QStringLiteral("Nur im Sommer"));
        // Wortvergleich: nur die geänderten Wörter markiert
        const QString diff = doclang::wordDiffHtml(text.before, text.after);
        QVERIFY2(diff.contains(QStringLiteral("line-through\">Samstag</span>")), qPrintable(diff));
        QVERIFY2(diff.contains(QStringLiteral("font-weight:600\">Sonntag</span>")), qPrintable(diff));
        QVERIFY(diff.startsWith(QStringLiteral("Führungen jeden ")));
        QVERIFY(diff.contains(QStringLiteral(" um ")));
        QVERIFY2(diff.contains(QStringLiteral("Samstag</span>&#8201;→&#8201;<span")), qPrintable(diff)); // nicht aneinander
        // Nur Geändertes übernehmen
        QList<NodeId> retranslate;
        {
            Transaction tx(doc, QStringLiteral("Übernehmen"));
            retranslate = doclang::applySourceChanges(tx, doc, doc.page(0));
            tx.commit();
        }
        en = &doc.page(0);
        QCOMPARE(retranslate.size(), 2); // geänderter Text und neuer Text
        QVERIFY(retranslate.contains(counterpart(body)));
        QCOMPARE(doc.findAs<TextObject>(counterpart(body))->plainText(), QStringLiteral("Führungen jeden Sonntag um 11 Uhr."));
        QCOMPARE(doc.findAs<TextObject>(counterpart(title))->plainText(), QStringLiteral("Bergwies Show Dairy")); // Korrektur bleibt
        QCOMPARE(counterpart(gone), InvalidNodeId);
        QVERIFY(qAbs(doc.findAs<DrawObject>(counterpart(box))->boundingRect().left()
                     - doc.findAs<DrawObject>(box)->boundingRect().left()) < 1e-6);
        QVERIFY(doc.variantState(0, QStringLiteral("en")) != Document::VariantState::Outdated);
        QVERIFY(doclang::sourceChanges(doc, *en).isEmpty());
        // Speichern und Laden behalten den Schnappschuss
        const QJsonObject json = serial::toJson(*en, serial::Ids::Keep);
        QVERIFY(json.contains(QStringLiteral("sourceSnapshot")));
        std::unique_ptr<Node> back = serial::fromJson(json, serial::Ids::Keep);
        QCOMPARE(node_cast<Page>(back.get())->sourceSnapshot(), en->sourceSnapshot());
    }

    void multilingualDocument()
    {
        Document doc;
        NodeId p1 = doc.page(0).id();
        NodeId first = InvalidNodeId, second = InvalidNodeId, p2 = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Aufbau"));
            p2 = tx.insert(doc.root().id(), 2, createPage(Page::A4, QStringLiteral("Ebene 1")));
            auto a = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(60, 20));
            a->setPlainText(QStringLiteral("Guten Tag, dies ist ein langer Text, der auf die nächste Seite weiterläuft."));
            first = tx.insert(doc.page(0).child(0)->id(), -1, std::move(a));
            second = tx.insert(doc.find(p2)->child(0)->id(), -1, std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(60, 20)));
            tx.modify<TextObject>(first, [second](TextObject& t) { t.setNextFrame(second); });
            tx.commit();
        }
        QVERIFY(!doc.isMultilingual());
        QCOMPARE(doc.pageCount(), 2);

        // Neue Sprache: Kopie jeder Seite, Kette zeigt auf die Kopien
        {
            Transaction tx(doc, QStringLiteral("Sprache"));
            QVERIFY(doclang::addLanguage(tx, doc, QStringLiteral("en"), QStringLiteral("de")));
            tx.commit();
        }
        QCOMPARE(doc.languages(), (QStringList{QStringLiteral("de"), QStringLiteral("en")}));
        QVERIFY(doc.isMultilingual());
        QCOMPARE(doc.originalPageCount(), 2);
        QCOMPARE(doc.root().childCount(), 5);
        QCOMPARE(doc.activeLanguage(), QStringLiteral("de"));
        QCOMPARE(doc.page(0).id(), p1);
        doc.setActiveLanguage(QStringLiteral("en"));
        QCOMPARE(doc.pageCount(), 2);
        const Page& en1 = doc.page(0);
        const Page& en2 = doc.page(1);
        QVERIFY(en1.isVariant() && en2.isVariant());
        QCOMPARE(en1.language(), QStringLiteral("en"));
        QCOMPARE(en1.variantOf(), p1);
        QCOMPARE(en2.variantOf(), p2);
        QCOMPARE(doc.pageIndex(en2.id()), 1);
        QCOMPARE(doc.pageIndex(p1), -1); // Original gehört nicht zur englischen Seitenfolge
        const auto* enFirst = node_cast<TextObject>(en1.child(0)->child(0));
        const auto* enSecond = node_cast<TextObject>(en2.child(0)->child(0));
        QVERIFY(enFirst && enSecond);
        QVERIFY(enFirst->id() != first);
        QCOMPARE(enFirst->sourceId(), first);
        QCOMPARE(enFirst->nextFrame(), enSecond->id());
        QCOMPARE(enFirst->chain(), (QList<NodeId>{enFirst->id(), enSecond->id()}));
        QCOMPARE(doc.findAs<TextObject>(first)->chain(), (QList<NodeId>{first, second}));
        // Silbentrennung in der Sprache der Seite
        QCOMPARE(enFirst->hyphenationLanguage(), QStringLiteral("en"));
        QCOMPARE(doc.findAs<TextObject>(first)->hyphenationLanguage(), QStringLiteral("de"));
        QCOMPARE(Hyphenator::forLanguage(QString()), &Hyphenator::german());
        QCOMPARE(Hyphenator::forLanguage(QStringLiteral("zh-CN")), nullptr);
        QCOMPARE(Hyphenator::forLanguage(QStringLiteral("en-US"))->hyphenated(QStringLiteral("hyphenation")), QStringLiteral("hy-phen-ation"));
        for (const auto& [code, word] : {std::pair{"fr", "ordinateur"}, std::pair{"it", "calcolatore"}, std::pair{"es", "computadora"},
                                         std::pair{"pt", "computador"}, std::pair{"en-GB", "information"}}) {
            const Hyphenator* h = Hyphenator::forLanguage(QString::fromLatin1(code));
            QVERIFY2(h, code);
            QVERIFY2(h->hyphenated(QString::fromLatin1(word)).count(QLatin1Char('-')) >= 2, qPrintable(h->hyphenated(QString::fromLatin1(word))));
        }
        QCOMPARE(doc.variantState(0, QStringLiteral("en")), Document::VariantState::Copy);
        QCOMPARE(doc.variantState(0, QStringLiteral("de")), Document::VariantState::Original);

        // Original ändern: Fassung veraltet; neu aus dem Original: übersetzt, Kette wieder auf die englische Seite 2
        {
            Transaction tx(doc, QStringLiteral("Text"));
            tx.modify<TextObject>(first, [](TextObject& t) { t.setPlainText(QStringLiteral("Neuer Text")); });
            tx.commit();
        }
        QCOMPARE(doc.variantState(0, QStringLiteral("en")), Document::VariantState::Outdated);
        QCOMPARE(doc.variantState(1, QStringLiteral("en")), Document::VariantState::Copy);
        {
            Transaction tx(doc, QStringLiteral("Neu übersetzen"));
            QVERIFY(doclang::refreshVariant(tx, doc, p1, QStringLiteral("en"), true) != InvalidNodeId);
            tx.commit();
        }
        QCOMPARE(doc.variantState(0, QStringLiteral("en")), Document::VariantState::Translated);
        const auto* renewed = node_cast<TextObject>(doc.page(0).child(0)->child(0));
        QVERIFY(renewed);
        QCOMPARE(renewed->plainText(), QStringLiteral("Neuer Text"));
        QCOMPARE(renewed->nextFrame(), node_cast<TextObject>(doc.page(1).child(0)->child(0))->id());

        // Speichern und Laden: Sprachen, Fassungen und Zustand bleiben
        const QByteArray bytes = io::saveToBytes(doc);
        QVERIFY(!bytes.isEmpty());
        std::unique_ptr<Document> loaded = io::loadFromBytes(bytes);
        QVERIFY(loaded);
        QCOMPARE(loaded->languages(), doc.languages());
        QCOMPARE(loaded->originalPageCount(), 2);
        QCOMPARE(loaded->variantState(0, QStringLiteral("en")), Document::VariantState::Translated);
        QCOMPARE(loaded->variantState(1, QStringLiteral("en")), Document::VariantState::Copy);
        loaded->setActiveLanguage(QStringLiteral("en"));
        QCOMPARE(node_cast<TextObject>(loaded->page(0).child(0)->child(0))->plainText(), QStringLiteral("Neuer Text"));

        // Neue Seite: Fassung in jeder Sprache, leer gilt als übersetzt
        {
            Transaction tx(doc, QStringLiteral("Seite"));
            const NodeId p3 = tx.insert(doc.root().id(), 3, createPage(Page::A4, QStringLiteral("Ebene 1")));
            doclang::addVariantsFor(tx, doc, {p3});
            tx.commit();
        }
        QCOMPARE(doc.originalPageCount(), 3);
        QCOMPARE(doc.pageCount(), 3);
        QVERIFY(doc.page(2).isVariant());
        QCOMPARE(doc.variantState(2, QStringLiteral("en")), Document::VariantState::Translated);

        // Rückgängig nimmt die Seite in allen Sprachen zurück; Sprache entfernen macht das Dokument einsprachig
        doc.undo();
        QCOMPARE(doc.originalPageCount(), 2);
        QCOMPARE(doc.pageCount(), 2);
        {
            Transaction tx(doc, QStringLiteral("Sprache entfernen"));
            QVERIFY(!doclang::removeLanguage(tx, doc, QStringLiteral("de")));
            QVERIFY(doclang::removeLanguage(tx, doc, QStringLiteral("en")));
            tx.commit();
        }
        QVERIFY(!doc.isMultilingual());
        QCOMPARE(doc.root().childCount(), 3);
        QCOMPARE(doc.page(0).id(), p1);
        doc.undo();
        QVERIFY(doc.isMultilingual());
        QCOMPARE(doc.root().childCount(), 5);

        QCOMPARE(doclang::primary(QStringLiteral("de-CH")), QStringLiteral("de"));
        QCOMPARE(doclang::shortName(QStringLiteral("pt-BR")), QStringLiteral("PT-BR"));
        QCOMPARE(doclang::shortName(QStringLiteral("en-US")), QStringLiteral("EN"));
        QCOMPARE(doclang::displayName(QStringLiteral("fr")), QStringLiteral("Français"));
    }

    void lensBitmapEffectFiltersBelow()
    {
        Lens l;
        l.type = Lens::Type::BitmapEffect;
        l.bitmapEffect = QStringLiteral("pixelate");
        l.amount = 100;
        QVERIFY(!l.changesColor());
        QCOMPARE(Lens::fromJson(l.toJson()), l);
        QVERIFY(Lens::bitmapEffects().size() >= 10);
        // Verlauf: Verpixeln macht benachbarte Punkte gleich
        QImage img(64, 64, QImage::Format_ARGB32_Premultiplied);
        for (int y = 0; y < 64; ++y)
            for (int x = 0; x < 64; ++x)
                img.setPixelColor(x, y, QColor(x * 4, y * 4, 128));
        const QImage out = l.applyBitmapEffect(img, 1.0);
        QCOMPARE(out.size(), img.size());
        QCOMPARE(out.format(), img.format());
        QVERIFY(out != img);
        QCOMPARE(out.pixel(1, 1), out.pixel(2, 2));
        for (const auto& [id, name] : Lens::bitmapEffects()) {
            Lens k = l;
            k.bitmapEffect = id;
            k.amount = 60;
            QVERIFY2(k.applyBitmapEffect(img, 2.0) != img, qPrintable(id));
        }
    }


    // Mitgelieferte Schriften (ROKA 06.12.2026): Testordner mit zwei Familien, Registry als Ini-Dateien
    static void makeBundledFonts(const QString& fonts, const QString& root)
    {
        QDir().mkpath(fonts + QStringLiteral("/SourceSans"));
        QDir().mkpath(fonts + QStringLiteral("/Bodoni"));
        QDir().mkpath(root);
        QFile::copy(QStringLiteral(VEK_SOURCE_DIR "/tests/data/SourceSans3-VF.ttf"), fonts + QStringLiteral("/SourceSans/SourceSans3-VF.ttf"));
        QFile::copy(QStringLiteral(VEK_SOURCE_DIR "/tests/data/BodoniModa-Italic-VF.ttf"), fonts + QStringLiteral("/Bodoni/BodoniModa-Italic-VF.ttf"));
        QFile index(fonts + QStringLiteral("/fonts-index.json"));
        QVERIFY(index.open(QIODevice::WriteOnly));
        index.write(R"([
 {"family": "Source Sans 3", "style": "Regular", "fullname": "Source Sans 3 Regular", "kind": "TrueType",
  "file": "SourceSans/SourceSans3-VF.ttf", "license": "OFL", "category": "san"},
 {"family": "Source Sans 3 Black", "style": "Regular", "fullname": "Source Sans 3 Black", "kind": "TrueType",
  "file": "SourceSans/SourceSans3-VF.ttf", "license": "OFL", "category": "san"},
 {"family": "Bodoni Moda", "style": "Italic", "fullname": "Bodoni Moda Italic", "kind": "TrueType",
  "file": "Bodoni/BodoniModa-Italic-VF.ttf", "license": "OFL", "category": "ser"},
 {"family": "Fehlt", "style": "Regular", "fullname": "Fehlt Regular", "kind": "TrueType",
  "file": "Fehlt/Fehlt.ttf", "license": "OFL", "category": "dek"}
])");
        index.close();
        QFile approved(fonts + QStringLiteral("/fonts-approved.json"));
        QVERIFY(approved.open(QIODevice::WriteOnly));
        approved.write(R"([{"family": "Source Sans 3", "category": "san"}, {"family": "Bodoni Moda", "category": "ser"}])");
        approved.close();
        qputenv("TANGENTA_FONTS_DIR", fonts.toUtf8());
        qputenv("TANGENTA_FONTS_TEST_ROOT", root.toUtf8());
        vek::bundledfonts::refresh();
    }

    void bundledFontsInstallAndRemove()
    {
        using namespace vek::bundledfonts;
        QTemporaryDir tmp;
        const QString fonts = tmp.filePath(QStringLiteral("fonts")), root = tmp.filePath(QStringLiteral("reg"));
        makeBundledFonts(fonts, root);
        const auto cleanup = qScopeGuard([] {
            qunsetenv("TANGENTA_FONTS_DIR");
            qunsetenv("TANGENTA_FONTS_TEST_ROOT");
            refresh();
        });
        QCOMPARE(folder(), fonts);
        const QList<Family> all = families(fonts);
        // Fehlende Datei wird nicht angeboten; Reihenfolge nach Kategorie (san vor ser)
        QCOMPARE(all.size(), 2);
        QCOMPARE(all.at(0).name, QStringLiteral("Source Sans 3"));
        // «Source Sans 3 Black» (Windows-Familie) gehört zur freigegebenen Familie, Schnitt «Black»
        QCOMPARE(all.at(0).faces.size(), 2);
        QCOMPARE(all.at(0).faces.at(1).label, QStringLiteral("Black"));
        QCOMPARE(all.at(1).name, QStringLiteral("Bodoni Moda"));
        QVERIFY(all.at(0).bytes > 0);
        QCOMPARE(select(all, QStringLiteral("Serif"), Scope::Machine).size(), 1);
        QCOMPARE(select(all, QStringLiteral("None"), Scope::Machine).size(), 0);
        QCOMPARE(select(all, QStringLiteral("Default"), Scope::Machine).size(), 3); // noch nie gewählt: alle

        // Bodoni ist schon im System (fremd): wird weder installiert noch entfernt
        {
            QSettings reg(root + QStringLiteral("/hklm-fonts.ini"), QSettings::IniFormat);
            reg.setValue(QStringLiteral("Bodoni Moda Italic (TrueType)"), QStringLiteral("fremd.ttf"));
        }
        refresh();
        QCOMPARE(state(all.at(1).faces.at(0)).state, State::Present);

        Result r = apply(select(all, QStringLiteral("All"), Scope::Machine), {}, Scope::Machine, fonts);
        QVERIFY2(r.errors.isEmpty(), qPrintable(r.errors.join(QLatin1Char('\n'))));
        // «Black» liegt hier in derselben Datei wie «Regular»: schon installiert (eigener Eintrag über den Dateinamen)
        QCOMPARE(r.installed, 1);
        QCOMPARE(r.skipped, 2);
        QCOMPARE(state(all.at(0).faces.at(1)).state, State::Installed);
        QVERIFY(QFileInfo::exists(root + QStringLiteral("/machine-fonts/SourceSans3-VF.ttf")));
        {
            QSettings reg(root + QStringLiteral("/hklm-fonts.ini"), QSettings::IniFormat);
            QCOMPARE(reg.value(QStringLiteral("Source Sans 3 Regular (TrueType)")).toString(), QStringLiteral("SourceSans3-VF.ttf"));
        }
        const FaceState installed = state(all.at(0).faces.at(0));
        QCOMPARE(installed.state, State::Installed);
        QCOMPARE(installed.scope, Scope::Machine);
        QVERIFY(chosen(Scope::Machine));
        QCOMPARE(select(all, QStringLiteral("Default"), Scope::Machine).size(), 0); // gewählt: Default lässt alles, wie es ist

        // Deinstallation: nur das Eigene geht weg, der fremde Eintrag bleibt
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--remove-fonts")}), 0);
        refresh();
        QVERIFY(!QFileInfo::exists(root + QStringLiteral("/machine-fonts/SourceSans3-VF.ttf")));
        QCOMPARE(state(all.at(0).faces.at(0)).state, State::Missing);
        QCOMPARE(state(all.at(1).faces.at(0)).state, State::Present);
        QVERIFY(!chosen(Scope::Machine));

        // Gleichnamige fremde Datei im Zielordner wird nie überschrieben
        QDir().mkpath(root + QStringLiteral("/user-fonts"));
        {
            QFile other(root + QStringLiteral("/user-fonts/SourceSans3-VF.ttf"));
            QVERIFY(other.open(QIODevice::WriteOnly));
            other.write("fremde Datei");
        }
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--install-fonts"), QStringLiteral("Sans"), QStringLiteral("--user")}), 0);
        refresh();
        QVERIFY(QFileInfo::exists(root + QStringLiteral("/user-fonts/SourceSans3-VF-tangenta.ttf")));
        {
            QFile other(root + QStringLiteral("/user-fonts/SourceSans3-VF.ttf"));
            QVERIFY(other.open(QIODevice::ReadOnly));
            QCOMPARE(other.readAll(), QByteArray("fremde Datei"));
        }
        QCOMPARE(state(all.at(0).faces.at(0)).scope, Scope::User);
        // Entfernen über die Auswahl aus dem Dialog (JSON wie beim erhöhten Hilfsprozess)
        const QString job = tmp.filePath(QStringLiteral("job.json"));
        {
            QFile f(job);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(R"({"scope": "user", "install": [], "remove": ["Source Sans 3 Regular", "nicht im Index"]})");
        }
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--apply-fonts"), job}), 0);
        refresh();
        QVERIFY(!QFileInfo::exists(root + QStringLiteral("/user-fonts/SourceSans3-VF-tangenta.ttf")));
        QVERIFY(QFileInfo::exists(root + QStringLiteral("/user-fonts/SourceSans3-VF.ttf")));
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--mcp")}), -1);

        // Dokument mit mitgelieferter, nicht installierter Schrift: TANGENTA lädt sie für sich
        loadForDocument({QStringLiteral("Source Sans 3")});
        QVERIFY(QFontDatabase::families().contains(QStringLiteral("Source Sans 3")));
    }


    // --- Platzierte Seiten (ROKA 02.12.) ---------------------------------------------------------------------------

    // Seite desselben Dokuments: Rahmen, Nummer und Inhalt folgen der Quelle; Speichern und Laden behalten alles;
    // Selbstbezug (direkt, über eine zweite Seite, über die Masterseite) wird erkannt, auch wenn er schon im Dokument steht
    void placedPageSameDocument()
    {
        auto close = [](const QRectF& a, const QRectF& b) {
            return std::abs(a.left() - b.left()) < 1e-6 && std::abs(a.top() - b.top()) < 1e-6 && std::abs(a.width() - b.width()) < 1e-6
                   && std::abs(a.height() - b.height()) < 1e-6;
        };
        Document doc;
        NodeId page2 = InvalidNodeId, rect = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Seite"));
            page2 = tx.insert(doc.root().id(), -1, createPage(QSizeF(148, 210), QStringLiteral("Ebene 1")));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Inhalt"));
            auto r = std::make_unique<RectangleObject>(QSizeF(40, 20));
            r->setTransform(QTransform::fromTranslate(10, 30));
            rect = tx.insert(doc.findAs<Page>(page2)->child(0)->id(), -1, std::move(r));
            tx.commit();
        }
        NodeId id = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Platzieren"));
            auto p = std::make_unique<PlacedPageObject>();
            p->setSourcePage(page2);
            p->setTransform(QTransform::fromScale(0.5, 0.5) * QTransform::fromTranslate(20, 20));
            id = tx.insert(doc.page(0).child(0)->id(), -1, std::move(p));
            tx.commit();
        }
        auto placedPage = [&doc, &id] { return doc.findAs<PlacedPageObject>(id); };
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Ok);
        QCOMPARE(placedPage()->pageNumber(), 2);
        QCOMPARE(placedPage()->pageSize(), QSizeF(148, 210));
        QVERIFY(!placedPage()->style().stroke && placedPage()->style().fill.isNone());
        QVERIFY(close(placedPage()->boundingRect(), QRectF(20, 20, 74, 105)));
        QVERIFY(placedPage()->hitTest(QPointF(50, 60), 0.1, false)); // überall im Rahmen, wie ein Bild
        // Rahmen = Inhalt: folgt dem Rechteck, auch wenn es sich bewegt
        {
            Transaction tx(doc, QStringLiteral("Rahmen"));
            tx.modify<PlacedPageObject>(id, [](PlacedPageObject& p) { p.setClipToPage(false); });
            tx.commit();
        }
        QVERIFY2(close(placedPage()->boundingRect(), QRectF(25, 35, 20, 10)), qPrintable(QStringLiteral("%1 %2").arg(placedPage()->boundingRect().x()).arg(placedPage()->boundingRect().width())));
        {
            Transaction tx(doc, QStringLiteral("Verschieben"));
            tx.modifySubtree<DrawObject>(rect, [](DrawObject& o) { o.applyTransform(QTransform::fromTranslate(10, 0)); });
            tx.commit();
        }
        QVERIFY(close(placedPage()->boundingRect(), QRectF(30, 35, 20, 10)));
        doc.undo();
        QVERIFY(close(placedPage()->boundingRect(), QRectF(25, 35, 20, 10)));

        // Speichern und Laden: alle Angaben bleiben (auch die Abweichungen von den Vorgaben)
        {
            Transaction tx(doc, QStringLiteral("Master"));
            tx.modify<PlacedPageObject>(id, [](PlacedPageObject& p) { p.setIncludeMaster(false); });
            tx.commit();
        }
        std::unique_ptr<Document> back = io::loadFromBytes(io::saveToBytes(doc));
        QVERIFY(back);
        const auto* loaded = back->findAs<PlacedPageObject>(id);
        QVERIFY(loaded);
        QCOMPARE(loaded->sourcePage(), page2);
        QVERIFY(!loaded->clipToPage());
        QVERIFY(!loaded->includeMaster());
        QVERIFY(!loaded->isExternal());
        QCOMPARE(loaded->transform(), placedPage()->transform());
        QCOMPARE(loaded->pageNumber(), 2);
        QCOMPARE(loaded->status(), PlacedPageObject::Status::Ok);
        QVERIFY(close(loaded->boundingRect(), placedPage()->boundingRect()));
        QCOMPARE(serial::properties(*loaded), serial::properties(*placedPage()));
        // Ältere Angaben fehlen: Vorgaben (Seite, Masterseite, A4)
        QJsonObject bare;
        bare[QStringLiteral("type")] = QStringLiteral("placedpage");
        std::unique_ptr<Node> fresh = serial::fromJson(bare);
        const auto* defaults = node_cast<PlacedPageObject>(fresh.get());
        QVERIFY(defaults && defaults->clipToPage() && defaults->includeMaster() && defaults->pageSize() == QSizeF(210, 297));
        // Kopie (Duplizieren, andere Seite): zeigt weiter dieselbe Quellseite
        std::unique_ptr<Node> copy = serial::fromJson(serial::toJson(*placedPage(), serial::Ids::Drop), serial::Ids::Drop);
        QCOMPARE(node_cast<PlacedPageObject>(copy.get())->sourcePage(), page2);

        // Selbstbezug
        const placed::Context ctx{&doc, QString(), &doc, QString()};
        PlacedPageObject self;
        self.setSourcePage(doc.page(0).id());
        QVERIFY(placed::createsCycle(self, &doc.page(0), ctx, QString()));                 // Seite 1 auf Seite 1
        QVERIFY(placed::createsCycle(self, doc.findAs<Page>(page2), ctx, QString()));      // Seite 1 zeigt schon Seite 2
        PlacedPageObject second;
        second.setSourcePage(page2);
        QVERIFY(!placed::createsCycle(second, &doc.page(0), ctx, QString()));              // Seite 2 ein zweites Mal: geht
        QVERIFY(placed::createsCycle(second, &doc.masterPage(), ctx, QString()));          // auf der Masterseite: Seite 2 zeigt die Masterseite
        second.setIncludeMaster(false);
        QVERIFY(!placed::createsCycle(second, &doc.masterPage(), ctx, QString()));
        // Steht der Selbstbezug schon im Dokument (alte Datei): Zustand «Selbstbezug» bei beiden, kein Hängen
        {
            Transaction tx(doc, QStringLiteral("Zurück"));
            auto back2 = std::make_unique<PlacedPageObject>();
            back2->setSourcePage(doc.page(0).id());
            tx.insert(doc.findAs<Page>(page2)->child(0)->id(), -1, std::move(back2));
            tx.commit();
        }
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Cycle);
        doc.undo();
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Ok);
        // Quellseite gelöscht: «Seite fehlt»
        {
            Transaction tx(doc, QStringLiteral("Löschen"));
            tx.remove(page2);
            tx.commit();
        }
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::PageMissing);
        doc.undo();
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Ok);
    }

    // Andere Datei: Zwischenspeicher je Datei, Schnappschuss folgt der geänderten Datei, fehlt sie, bleibt der
    // Schnappschuss (auch nach Speichern und Laden); A zeigt B, B zeigt A wird über die Dateien hinweg erkannt
    void placedPageOtherFiles()
    {
        placed::clearCache();
        const auto cleanup = qScopeGuard([] { placed::clearCache(); });
        QTemporaryDir dir;
        const QString aPath = dir.filePath(QStringLiteral("a.vek")), bPath = dir.filePath(QStringLiteral("quelle/b.vek"));
        QDir(dir.path()).mkpath(QStringLiteral("quelle"));
        auto writeB = [&bPath](double width) {
            Document b;
            Transaction tx(b, QStringLiteral("B"));
            auto r = std::make_unique<RectangleObject>(QSizeF(width, 20));
            r->setTransform(QTransform::fromTranslate(10, 10));
            tx.insert(b.page(0).child(0)->id(), -1, std::move(r));
            tx.commit();
            return io::save(b, bPath) ? b.page(0).id() : InvalidNodeId;
        };
        const NodeId bPage = writeB(40);
        QVERIFY(bPage != InvalidNodeId);
        Document a;
        a.setFileName(aPath);
        const placed::Context ctx{&a, aPath, &a, aPath};
        QCOMPARE(placed::relativePath(bPath, aPath), QStringLiteral("quelle/b.vek"));
        QVERIFY(placed::relativePath(bPath, QString()).isEmpty());
        QVERIFY(placed::load(bPath));
        NodeId id = InvalidNodeId;
        {
            Transaction tx(a, QStringLiteral("Platzieren"));
            auto p = std::make_unique<PlacedPageObject>();
            p->setFile(QStringLiteral("quelle/b.vek"), bPath);
            p->setSourcePage(bPage);
            id = tx.insert(a.page(0).child(0)->id(), -1, std::move(p));
            tx.commit();
        }
        auto placedPage = [&a, &id] { return a.findAs<PlacedPageObject>(id); };
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Ok);
        QVERIFY(!placedPage()->snapshot().isEmpty());
        const QString firstHash = placedPage()->sourceHash();
        // Die Datei ändert sich: neu laden, der Schnappschuss folgt
        QTest::qSleep(50); // Änderungszeit der Datei: grobe Zeitgeber (Linux, Docker) unterscheiden zwei Schreibvorgänge sonst nicht
        QVERIFY(writeB(80) == bPage);
        const QStringList reloaded = placed::refresh(ctx);
        QVERIFY(reloaded.size() == 1 && placed::sameFile(reloaded.first(), bPath));
        QVERIFY(placed::refresh(ctx).isEmpty()); // unverändert: nicht noch einmal
        a.refreshDerived();
        QVERIFY(placedPage()->sourceHash() != firstHash);
        auto snapshotWidth = [&] {
            const std::shared_ptr<const Document> snap = placedPage()->snapshotDocument();
            const Page* page = snap ? snap->findAs<Page>(bPage) : nullptr;
            const auto* r = page && page->childCount() > 0 && page->child(0)->childCount() > 0
                                ? node_cast<RectangleObject>(page->child(0)->child(0)) : nullptr;
            return r ? r->boundingRect().width() : -1.0;
        };
        QCOMPARE(snapshotWidth(), 80.0);
        // Datei fehlt: Schnappschuss mit Zustand «fehlt»
        QVERIFY(QFile::remove(bPath));
        placed::refresh(ctx);
        a.refreshDerived();
        QCOMPARE(placedPage()->status(), PlacedPageObject::Status::Missing);
        placed::Source src = placed::resolve(*placedPage(), ctx, QString());
        QVERIFY(src.fromSnapshot && src.page);
        QCOMPARE(src.page->size(), QSizeF(210, 297));
        // Gespeichert und ohne Datei geöffnet: sieht gleich aus
        QVERIFY(io::save(a, aPath));
        placed::clearCache();
        std::unique_ptr<Document> reopened = io::load(aPath);
        QVERIFY(reopened);
        reopened->setFileName(aPath);
        const placed::Context ctx2{reopened.get(), aPath, reopened.get(), aPath};
        placed::refresh(ctx2);
        reopened->refreshDerived();
        const auto* again = reopened->findAs<PlacedPageObject>(id);
        QCOMPARE(again->status(), PlacedPageObject::Status::Missing);
        src = placed::resolve(*again, ctx2, QString());
        QVERIFY(src.fromSnapshot && src.page && src.page->childCount() > 0 && src.page->child(0)->childCount() == 1);

        // A→B→A: B zeigt Seite 1 von A; A kann Seite 1 von B nicht auf Seite 1 zeigen, wohl aber auf einer neuen Seite
        placed::clearCache();
        Document a2;
        a2.setFileName(aPath);
        QVERIFY(io::save(a2, aPath));
        {
            Document b2;
            Transaction tx(b2, QStringLiteral("B zeigt A"));
            auto p = std::make_unique<PlacedPageObject>();
            p->setFile(QStringLiteral("../a.vek"), aPath);
            p->setSourcePage(a2.page(0).id());
            tx.insert(b2.page(0).child(0)->id(), -1, std::move(p));
            tx.commit();
            QVERIFY(io::save(b2, bPath));
        }
        const placed::Context ctx3{&a2, aPath, &a2, aPath};
        PlacedPageObject probe;
        probe.setFile(QStringLiteral("quelle/b.vek"), bPath);
        probe.setSourcePage(bPage);
        QVERIFY(placed::refresh(ctx3).isEmpty()); // A hat noch nichts platziert
        QVERIFY(placed::load(bPath));
        QVERIFY(placed::createsCycle(probe, &a2.page(0), ctx3, QString()));
        {
            Transaction tx(a2, QStringLiteral("Seite 2"));
            tx.insert(a2.root().id(), -1, createPage(Page::A4, QStringLiteral("Ebene 1")));
            tx.commit();
        }
        QVERIFY(!placed::createsCycle(probe, &a2.page(1), ctx3, QString()));
        // Steht der Verweis trotzdem im Dokument (alte Datei): Zustand «Selbstbezug»
        {
            Transaction tx(a2, QStringLiteral("Platzieren"));
            auto p = std::make_unique<PlacedPageObject>();
            p->readProperties(serial::properties(probe));
            tx.insert(a2.page(0).child(0)->id(), -1, std::move(p));
            tx.commit();
        }
        const PlacedPageObject* forced = nullptr;
        for (const DrawObject* o : a2.allObjects())
            if (const auto* p = node_cast<PlacedPageObject>(o))
                forced = p;
        QVERIFY(forced);
        QCOMPARE(forced->status(), PlacedPageObject::Status::Cycle);
        QStringList files = placed::linkedFiles(ctx3);
        QCOMPARE(files.size(), 1);
        QVERIFY(placed::sameFile(files.first(), bPath));
    }

    // Sprachfassungen: die platzierte Seite zeigt die Fassung in der aktiven Sprache (Rückfall: Original)
    void placedPageFollowsLanguage()
    {
        Document doc;
        NodeId page2 = InvalidNodeId, id = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Aufbau"));
            page2 = tx.insert(doc.root().id(), -1, createPage(Page::A4, QStringLiteral("Ebene 1")));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Text"));
            auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t->setPlainText(QStringLiteral("Willkommen"));
            tx.insert(doc.findAs<Page>(page2)->child(0)->id(), -1, std::move(t));
            auto p = std::make_unique<PlacedPageObject>();
            p->setSourcePage(page2);
            id = tx.insert(doc.page(0).child(0)->id(), -1, std::move(p));
            tx.commit();
        }
        {
            Transaction tx(doc, QStringLiteral("Sprache"));
            QVERIFY(doclang::addLanguage(tx, doc, QStringLiteral("en"), QStringLiteral("de")));
            tx.commit();
        }
        const placed::Context ctx{&doc, QString(), &doc, QString()};
        const auto* placedPage = doc.findAs<PlacedPageObject>(id);
        placed::Source src = placed::resolve(*placedPage, ctx, QStringLiteral("de"));
        QCOMPARE(src.page->id(), page2);
        src = placed::resolve(*placedPage, ctx, QStringLiteral("en"));
        QVERIFY(src.page && src.page->isVariant());
        QCOMPARE(src.page->language(), QStringLiteral("en"));
        QCOMPARE(src.pageIndex, 1);
        // Sprache ohne Fassung: Original
        src = placed::resolve(*placedPage, ctx, QStringLiteral("fr"));
        QCOMPARE(src.page->id(), page2);
        // Der Schnappschuss nimmt die Fassungen mit
        const QJsonObject snap = placed::snapshotOf(doc, page2, true);
        QCOMPARE(snap.value(QStringLiteral("children")).toArray().size(), 3); // Masterseite, Original, Englisch
    }
    // --- Schweizer QR-Rechnung (Implementation Guidelines 2.4, Style Guide 1.1) -----------------------------------------

    // Inhalt des Swiss QR Code genau wie die Beispiele in Anhang A (¶ = CR + LF)
    void qrBillPayloadMatchesGuidelineExamples()
    {
        using namespace qrbill;
        const QString crlf = QStringLiteral("\r\n");
        auto lines = [&](const QStringList& l) { return l.join(crlf); };
        const QStringList empty7(7, QString());
        const Address maxMuster{QStringLiteral("Max Muster & Söhne (sample company)"), QStringLiteral("Musterstrasse"), QStringLiteral("123"),
                                QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const QStringList maxLines{QStringLiteral("S"), maxMuster.name, QStringLiteral("Musterstrasse"), QStringLiteral("123"),
                                   QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const Address simon{QStringLiteral("Simon Muster"), QStringLiteral("Musterstrasse"), QStringLiteral("1"), QStringLiteral("8000"),
                            QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const QStringList simonLines{QStringLiteral("S"), QStringLiteral("Simon Muster"), QStringLiteral("Musterstrasse"), QStringLiteral("1"),
                                     QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const Address sarah{QStringLiteral("Sarah Beispiel"), QStringLiteral("Musterstrasse"), QStringLiteral("1"), QStringLiteral("8000"),
                            QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const QStringList sarahLines{QStringLiteral("S"), QStringLiteral("Sarah Beispiel"), QStringLiteral("Musterstrasse"), QStringLiteral("1"),
                                     QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        const QStringList head{QStringLiteral("SPC"), QStringLiteral("0200"), QStringLiteral("1")};

        // Beispiel 1: QR-IBAN, QR-Referenz, Mitteilung
        Bill b1;
        b1.account = QStringLiteral("CH64 3196 1000 0044 2155 7");
        b1.creditor = maxMuster;
        b1.amount = QStringLiteral("50.00");
        b1.debtor = simon;
        b1.referenceType = Reference::Qr;
        b1.reference = QStringLiteral("00 00082 07791 22585 74212 86694");
        b1.message = QStringLiteral("Payment of travel");
        const QString e1 = lines(head + QStringList{QStringLiteral("CH6431961000004421557")} + maxLines + empty7
                                 + QStringList{QStringLiteral("50.00"), QStringLiteral("CHF")} + simonLines
                                 + QStringList{QStringLiteral("QRR"), QStringLiteral("000008207791225857421286694"), QStringLiteral("Payment of travel"),
                                               QStringLiteral("EPD")});
        QCOMPARE(payload(b1, crlf), e1);
        QVERIFY2(validate(b1).isEmpty(), qPrintable(validate(b1).value(0).message));
        // nur LF ist ebenso erlaubt
        QCOMPARE(payload(b1), QString(e1).replace(crlf, QStringLiteral("\n")));

        // Beispiel 2: mit Rechnungsinformationen und alternativem Verfahren
        Bill b2 = b1;
        b2.account = QStringLiteral("CH4431999123000889012");
        b2.amount = QStringLiteral("1949.75");
        b2.reference = QStringLiteral("210000000003139471430009017");
        b2.message = QStringLiteral("Order from 15.10.2020");
        b2.billing = QStringLiteral("//S1/10/1234/11/201021/30/102673386/32/7.7/40/0:30");
        b2.alternatives = {QStringLiteral("eBill/B/simon.muster@example.com")};
        const QString e2 = lines(head + QStringList{QStringLiteral("CH4431999123000889012")} + maxLines + empty7
                                 + QStringList{QStringLiteral("1949.75"), QStringLiteral("CHF")} + simonLines
                                 + QStringList{QStringLiteral("QRR"), QStringLiteral("210000000003139471430009017"), QStringLiteral("Order from 15.10.2020"),
                                               QStringLiteral("EPD"), QStringLiteral("//S1/10/1234/11/201021/30/102673386/32/7.7/40/0:30"),
                                               QStringLiteral("eBill/B/simon.muster@example.com")});
        QCOMPARE(payload(b2, crlf), e2);
        QVERIFY(validate(b2).isEmpty());

        // Beispiel 3: Spende ohne Betrag und ohne Zahlungspflichtigen
        Bill b3;
        b3.account = QStringLiteral("CH52 0483 5012 3456 7100 0");
        b3.creditor = {QStringLiteral("Muster Stiftung (sample foundation)"), QStringLiteral("P.O. box"), QString(), QStringLiteral("3001"),
                       QStringLiteral("Bern"), QStringLiteral("CH")};
        const QString e3 = lines(head + QStringList{QStringLiteral("CH5204835012345671000"), QStringLiteral("S"),
                                                    QStringLiteral("Muster Stiftung (sample foundation)"), QStringLiteral("P.O. box"), QString(),
                                                    QStringLiteral("3001"), QStringLiteral("Bern"), QStringLiteral("CH")}
                                 + empty7 + QStringList{QString(), QStringLiteral("CHF")} + empty7
                                 + QStringList{QStringLiteral("NON"), QString(), QString(), QStringLiteral("EPD")});
        QCOMPARE(payload(b3, crlf), e3);
        QVERIFY(validate(b3).isEmpty());

        // Beispiel 4: Creditor Reference. Die Prüfziffern im Beispiel der SIX stimmen nicht (Modulo 97-10 ergibt 24, nicht 72);
        // der Inhalt entsteht trotzdem genau so, die Prüfung meldet es
        Bill b4;
        b4.account = QStringLiteral("CH5800791123000889012");
        b4.creditor = {QStringLiteral("Muster Krankenkasse (sample health insurer)"), QStringLiteral("Musterstrasse"), QStringLiteral("12"),
                       QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")};
        b4.amount = QStringLiteral("211.00");
        b4.debtor = sarah;
        b4.referenceType = Reference::Creditor;
        b4.reference = QStringLiteral("RF72 0191 2301 0040 5JSH 0438");
        const QString e4 = lines(head + QStringList{QStringLiteral("CH5800791123000889012"), QStringLiteral("S"),
                                                    QStringLiteral("Muster Krankenkasse (sample health insurer)"), QStringLiteral("Musterstrasse"),
                                                    QStringLiteral("12"), QStringLiteral("8000"), QStringLiteral("Seldwyla"), QStringLiteral("CH")}
                                 + empty7 + QStringList{QStringLiteral("211.00"), QStringLiteral("CHF")} + sarahLines
                                 + QStringList{QStringLiteral("SCOR"), QStringLiteral("RF720191230100405JSH0438"), QString(), QStringLiteral("EPD")});
        QCOMPARE(payload(b4, crlf), e4);
        QCOMPARE(validate(b4).size(), 1);
        QCOMPARE(validate(b4).first().field, QStringLiteral("reference"));
        QCOMPARE(completeCreditorReference(QStringLiteral("0191230100405JSH0438")), QStringLiteral("RF240191230100405JSH0438"));

        // Beispiel 5: Zahlungsempfänger in Liechtenstein
        Bill b5;
        b5.account = QStringLiteral("CH5800791123000889012");
        b5.creditor = {maxMuster.name, QStringLiteral("Musterstrasse"), QStringLiteral("123"), QStringLiteral("9490"), QStringLiteral("Vaduz"),
                       QStringLiteral("LI")};
        b5.amount = QStringLiteral("199.95");
        b5.debtor = sarah;
        b5.referenceType = Reference::Creditor;
        b5.reference = QStringLiteral("RF18 5390 0754 7034");
        const QString e5 = lines(head + QStringList{QStringLiteral("CH5800791123000889012"), QStringLiteral("S"), maxMuster.name,
                                                    QStringLiteral("Musterstrasse"), QStringLiteral("123"), QStringLiteral("9490"),
                                                    QStringLiteral("Vaduz"), QStringLiteral("LI")}
                                 + empty7 + QStringList{QStringLiteral("199.95"), QStringLiteral("CHF")} + sarahLines
                                 + QStringList{QStringLiteral("SCOR"), QStringLiteral("RF18539007547034"), QString(), QStringLiteral("EPD")});
        QCOMPARE(payload(b5, crlf), e5);
        QVERIFY(validate(b5).isEmpty());

        // Beispiel 6: Zahlungspflichtiger in Deutschland
        Bill b6 = b5;
        b6.creditor = maxMuster;
        b6.debtor = {QStringLiteral("Sarah Beispiel"), QStringLiteral("Musterstrasse"), QStringLiteral("1"), QStringLiteral("78462"),
                     QStringLiteral("Konstanz"), QStringLiteral("DE")};
        const QString e6 = lines(head + QStringList{QStringLiteral("CH5800791123000889012")} + maxLines + empty7
                                 + QStringList{QStringLiteral("199.95"), QStringLiteral("CHF"), QStringLiteral("S"), QStringLiteral("Sarah Beispiel"),
                                               QStringLiteral("Musterstrasse"), QStringLiteral("1"), QStringLiteral("78462"), QStringLiteral("Konstanz"),
                                               QStringLiteral("DE"), QStringLiteral("SCOR"), QStringLiteral("RF18539007547034"), QString(),
                                               QStringLiteral("EPD")});
        QCOMPARE(payload(b6, crlf), e6);
        QVERIFY(validate(b6).isEmpty());

        // Rechnungsinformationen ohne alternatives Verfahren: letzte Zeile; alternatives Verfahren ohne
        // Rechnungsinformationen: leere Zeile davor
        Bill onlyBilling = b2;
        onlyBilling.alternatives.clear();
        QVERIFY(payload(onlyBilling).endsWith(QStringLiteral("\nEPD\n//S1/10/1234/11/201021/30/102673386/32/7.7/40/0:30")));
        Bill onlyAlternative = b2;
        onlyAlternative.billing.clear();
        QVERIFY(payload(onlyAlternative).endsWith(QStringLiteral("\nEPD\n\neBill/B/simon.muster@example.com")));
        QCOMPARE(payload(b1).count(QLatin1Char('\n')), 30); // 31 Zeilen, kein Trenner nach der letzten
    }

    void qrBillIbanValidation()
    {
        using namespace qrbill;
        QVERIFY(isValidIban(QStringLiteral("CH44 3199 9123 0008 8901 2")));
        QVERIFY(isValidIban(QStringLiteral("ch5800791123000889012")));
        QVERIFY(isValidIban(QStringLiteral("CH9300762011623852957")));
        QVERIFY(isValidIban(ibanWithCheckDigits(QStringLiteral("LI"), QStringLiteral("0880000002324013A"))));
        QVERIFY(!isValidIban(QStringLiteral("CH4431999123000889013"))); // Prüfziffer
        QVERIFY(!isValidIban(QStringLiteral("CH0012345678901234567"))); // die alte Vorlage: CH00
        QVERIFY(!isValidIban(QStringLiteral("DE89370400440532013000"))); // nur CH und LI
        QVERIFY(!isValidIban(QStringLiteral("CH443199912300088901")));  // zu kurz
        QCOMPARE(ibanWithCheckDigits(QStringLiteral("CH"), QStringLiteral("12345678901234567")), QStringLiteral("CH6812345678901234567"));
        // QR-IBAN: Instituts-Identifikation 30000–31999
        QVERIFY(isQrIban(QStringLiteral("CH4431999123000889012")));
        QVERIFY(isQrIban(QStringLiteral("CH64 3196 1000 0044 2155 7")));
        QVERIFY(!isQrIban(QStringLiteral("CH5800791123000889012")));
        QVERIFY(isQrIban(ibanWithCheckDigits(QStringLiteral("CH"), QStringLiteral("30000123456789012"))));
        QVERIFY(!isQrIban(ibanWithCheckDigits(QStringLiteral("CH"), QStringLiteral("29999123456789012"))));
        QVERIFY(!isQrIban(ibanWithCheckDigits(QStringLiteral("CH"), QStringLiteral("32000123456789012"))));
        QCOMPARE(ibanDisplay(QStringLiteral("CH4431999123000889012")), QStringLiteral("CH44 3199 9123 0008 8901 2"));
        // Meldungen
        Bill b;
        b.creditor = {QStringLiteral("Muster AG"), {}, {}, QStringLiteral("8000"), QStringLiteral("Zürich"), QStringLiteral("CH")};
        auto messageFor = [&](const QString& iban) {
            b.account = iban;
            for (const Problem& p : validate(b))
                if (p.field == QLatin1String("account"))
                    return p.message;
            return QString();
        };
        QVERIFY(messageFor(QString()).contains(QStringLiteral("fehlt")));
        QVERIFY(messageFor(QStringLiteral("DE89370400440532013000")).contains(QStringLiteral("CH oder LI")));
        QVERIFY(messageFor(QStringLiteral("CH443199912300088901")).contains(QStringLiteral("21 Zeichen")));
        QVERIFY(messageFor(QStringLiteral("CH4431999123000889013")).contains(QStringLiteral("Prüfziffer")));
        QVERIFY(messageFor(QStringLiteral("CH5800791123000889012")).isEmpty());
    }

    void qrBillReferenceCheckDigits()
    {
        using namespace qrbill;
        // Anhang B: 21 00000 00003 13947 14300 0901 → Prüfziffer 7
        QCOMPARE(qrCheckDigit(QStringLiteral("21000000000313947143000901")), 7);
        QVERIFY(isValidQrReference(QStringLiteral("21 00000 00003 13947 14300 09017")));
        QVERIFY(!isValidQrReference(QStringLiteral("210000000003139471430009018")));
        QVERIFY(!isValidQrReference(QString(27, QLatin1Char('0')))); // nur Nullen
        QVERIFY(!isValidQrReference(QStringLiteral("21000000000313947143000901"))); // 26 Stellen
        QCOMPARE(completeQrReference(QStringLiteral("21000000000313947143000901")), QStringLiteral("210000000003139471430009017"));
        QCOMPARE(completeQrReference(QStringLiteral("20260147")).size(), 27);
        QVERIFY(isValidQrReference(completeQrReference(QStringLiteral("20260147"))));
        QVERIFY(completeQrReference(QStringLiteral("2026-0147")).isEmpty());
        QCOMPARE(referenceDisplay(Reference::Qr, QStringLiteral("210000000003139471430009017")), QStringLiteral("21 00000 00003 13947 14300 09017"));
        // ISO 11649, Modulo 97-10
        QVERIFY(isValidCreditorReference(QStringLiteral("RF18 5390 0754 7034")));
        QVERIFY(isValidCreditorReference(QStringLiteral("rf18539007547034")));
        QVERIFY(!isValidCreditorReference(QStringLiteral("RF19539007547034")));
        QVERIFY(!isValidCreditorReference(QStringLiteral("RF18")));
        QVERIFY(!isValidCreditorReference(QStringLiteral("RF18539007547034539007547034"))); // über 25 Zeichen
        QCOMPARE(completeCreditorReference(QStringLiteral("539007547034")), QStringLiteral("RF18539007547034"));
        QCOMPARE(completeCreditorReference(QStringLiteral("RF99539007547034")), QStringLiteral("RF18539007547034"));
        QVERIFY(isValidCreditorReference(completeCreditorReference(QStringLiteral("2026A0147"))));
        QCOMPARE(referenceDisplay(Reference::Creditor, QStringLiteral("RF18539007547034")), QStringLiteral("RF18 5390 0754 7034"));
    }

    void qrBillRejectsInvalidCombinations()
    {
        using namespace qrbill;
        Bill good;
        good.account = QStringLiteral("CH4431999123000889012"); // QR-IBAN
        good.creditor = {QStringLiteral("Muster AG"), QStringLiteral("Bahnhofstrasse"), QStringLiteral("1"), QStringLiteral("8000"),
                         QStringLiteral("Zürich"), QStringLiteral("CH")};
        good.amount = QStringLiteral("100");
        good.referenceType = Reference::Qr;
        good.reference = QStringLiteral("210000000003139471430009017");
        QVERIFY(validate(good).isEmpty());
        auto fields = [](const Bill& b) {
            QStringList out;
            for (const Problem& p : validate(b))
                out << p.field;
            return out;
        };
        // QR-IBAN nur mit QRR
        Bill b = good;
        b.referenceType = Reference::None;
        b.reference.clear();
        QVERIFY(fields(b).contains(QStringLiteral("referenceType")));
        b.referenceType = Reference::Creditor;
        b.reference = QStringLiteral("RF18539007547034");
        QVERIFY(fields(b).contains(QStringLiteral("referenceType")));
        // QRR nur mit QR-IBAN
        b = good;
        b.account = QStringLiteral("CH5800791123000889012");
        QVERIFY(fields(b).contains(QStringLiteral("referenceType")));
        // Version 2.4: QR-IBAN mit QR-Referenz nur in CHF
        b = good;
        b.currency = QStringLiteral("EUR");
        QVERIFY(fields(b).contains(QStringLiteral("currency")));
        b = good;
        b.account = QStringLiteral("CH5800791123000889012");
        b.referenceType = Reference::Creditor;
        b.reference = QStringLiteral("RF18539007547034");
        b.currency = QStringLiteral("EUR");
        QVERIFY(validate(b).isEmpty()); // IBAN mit SCOR in EUR
        b.currency = QStringLiteral("USD");
        QVERIFY(fields(b).contains(QStringLiteral("currency")));
        // NON: Referenz leer
        b = good;
        b.account = QStringLiteral("CH5800791123000889012");
        b.referenceType = Reference::None;
        QVERIFY(fields(b).contains(QStringLiteral("reference")));
        b.reference.clear();
        QVERIFY(validate(b).isEmpty());
        // Prüfziffer der QR-Referenz, mit der richtigen in der Meldung
        b = good;
        b.reference = QStringLiteral("210000000003139471430009018");
        QVERIFY(validate(b).first().message.contains(QStringLiteral("7")));
        // Adresse: strukturiert, Pflichtfelder, Längen, Land
        b = good;
        b.creditor.town.clear();
        b.creditor.postalCode = QStringLiteral("CH-8000");
        QVERIFY(fields(b).contains(QStringLiteral("creditorTown")));
        QVERIFY(fields(b).contains(QStringLiteral("creditorPostalCode")));
        b = good;
        b.creditor.name = QString(71, QLatin1Char('x'));
        b.creditor.country = QStringLiteral("Schweiz");
        QVERIFY(fields(b).contains(QStringLiteral("creditorName")));
        QVERIFY(fields(b).contains(QStringLiteral("creditorCountry")));
        b = good;
        b.debtor.name = QStringLiteral("Nur ein Name");
        QVERIFY(fields(b).contains(QStringLiteral("debtorPostalCode")));
        QVERIFY(fields(b).contains(QStringLiteral("debtorCountry")));
        // Zusätzliche Informationen: zusammen höchstens 140 Zeichen, Rechnungsinformationen mit «//»
        b = good;
        b.message = QString(100, QLatin1Char('m'));
        b.billing = QStringLiteral("//S1/") + QString(40, QLatin1Char('1'));
        QVERIFY(fields(b).contains(QStringLiteral("billing")));
        b.billing = QStringLiteral("S1/10/1234");
        b.message = QStringLiteral("kurz");
        QVERIFY(fields(b).contains(QStringLiteral("billing")));
        b = good;
        b.alternatives = {QString(101, QLatin1Char('a'))};
        QVERIFY(fields(b).contains(QStringLiteral("alternative1")));
        // Zeichensatz: Latin-1, Latin Extended A, Ș ș Ț ț, €; keine typografischen Striche und Anführungszeichen
        b = good;
        b.message = QStringLiteral("Grüsse aus Łódź – Ștefan, 10 €");
        QVERIFY(fields(b).contains(QStringLiteral("message")));
        b.message = QStringLiteral("Grüsse aus Łódź, Ștefan, 10 €");
        QVERIFY(validate(b).isEmpty());
        QCOMPARE(forbiddenCharacter(QStringLiteral("„Zitat“")), std::optional<QChar>(QChar(0x201E)));
        // Betrag 0.00 nur als Benachrichtigung
        b = good;
        b.amount = QStringLiteral("0.00");
        QVERIFY(fields(b).contains(QStringLiteral("amount")));
        b.message = QStringLiteral("NICHT ZUR ZAHLUNG VERWENDEN");
        QVERIFY(validate(b).isEmpty());
        QVERIFY(isNotForPayment(notForPaymentText(QStringLiteral("rm"))));
    }

    void qrBillAmountFormatting()
    {
        using namespace qrbill;
        auto cents = [](const QString& text) { return parseAmount(text).value_or(-1); };
        QCOMPARE(cents(QStringLiteral("1949.75")), qint64(194975));
        QCOMPARE(cents(QStringLiteral("1 949.75")), qint64(194975));
        QCOMPARE(cents(QStringLiteral("1'949.75")), qint64(194975));
        QCOMPARE(cents(QStringLiteral("1’949,75")), qint64(194975));
        QCOMPARE(cents(QStringLiteral("CHF 2'202.55")), qint64(220255));
        QCOMPARE(cents(QStringLiteral("1.949,75 EUR")), qint64(194975));
        QCOMPARE(cents(QStringLiteral("50.–")), qint64(5000));
        QCOMPARE(cents(QStringLiteral("0.1")), qint64(10));
        QCOMPARE(cents(QStringLiteral("1,000,000")), qint64(100000000));
        QCOMPARE(cents(QStringLiteral("999999999.99")), qint64(99999999999));
        bool ok = true;
        QVERIFY(!parseAmount(QString(), &ok) && ok); // leer: der Zahler trägt ein
        QVERIFY(!parseAmount(QStringLiteral("12.345"), &ok) && !ok);
        QVERIFY(!parseAmount(QStringLiteral("-5"), &ok) && !ok);
        QVERIFY(!parseAmount(QStringLiteral("1000000000"), &ok) && !ok);
        QVERIFY(!parseAmount(QStringLiteral("zwölf"), &ok) && !ok);
        QCOMPARE(amountText(194975), QStringLiteral("1949.75"));
        QCOMPARE(amountText(10), QStringLiteral("0.10"));
        QCOMPARE(amountText(5000), QStringLiteral("50.00"));
        QCOMPARE(amountDisplay(194975), QStringLiteral("1 949.75"));
        QCOMPARE(amountDisplay(99999999999), QStringLiteral("999 999 999.99"));
        QCOMPARE(amountDisplay(10), QStringLiteral("0.10"));
        // im Swiss QR Code ohne Tausendertrennzeichen, immer zwei Nachkommastellen
        Bill b;
        b.account = QStringLiteral("CH5800791123000889012");
        b.amount = QStringLiteral("1'234,5");
        QCOMPARE(payload(b).split(QLatin1Char('\n')).value(18), QStringLiteral("1234.50"));
        QCOMPARE(payload(b).split(QLatin1Char('\n')).value(19), QStringLiteral("CHF"));
    }

    // Masse nach dem Style Guide: Empfangsschein 62 mm, Zahlteil 148 mm, QR-Code 46 × 46 mm mit Kreuz 7 × 7 mm,
    // Fehlerkorrektur M; Beschriftung in der gewählten Sprache
    void qrBillLayoutDimensions()
    {
        QrBillObject bill;
        bill.setValue(QStringLiteral("account"), QStringLiteral("CH44 3199 9123 0008 8901 2"));
        bill.setValue(QStringLiteral("creditorName"), QStringLiteral("Max Muster & Söhne"));
        bill.setValue(QStringLiteral("creditorStreet"), QStringLiteral("Musterstrasse"));
        bill.setValue(QStringLiteral("creditorBuilding"), QStringLiteral("123"));
        bill.setValue(QStringLiteral("creditorPostalCode"), QStringLiteral("8000"));
        bill.setValue(QStringLiteral("creditorTown"), QStringLiteral("Seldwyla"));
        bill.setValue(QStringLiteral("amount"), QStringLiteral("2500.25"));
        bill.setReferenceType(qrbill::Reference::Qr);
        bill.setValue(QStringLiteral("reference"), QStringLiteral("210000000003139471430009017"));
        QVERIFY2(bill.isValid(), qPrintable(bill.problems().value(0).message));
        const QrBillObject::Drawing& d = bill.drawing();
        QCOMPARE(d.receipt, QRectF(0, 0, 62, 105));
        QCOMPARE(d.payment, QRectF(62, 0, 148, 105));
        QCOMPARE(d.receipt.width() + d.payment.width(), 210.0);
        QCOMPARE(d.qrRect, QRectF(67, 17, 46, 46));
        QCOMPARE(d.crossRect, QRectF(86.5, 36.5, 7, 7));
        const QRectF modules = d.qr.boundingRect();
        QVERIFY2(std::abs(modules.width() - 46.0) < 1e-6 && std::abs(modules.height() - 46.0) < 1e-6, qPrintable(QString::number(modules.width())));
        QVERIFY(std::abs(modules.left() - 67.0) < 1e-6 && std::abs(modules.top() - 17.0) < 1e-6);
        // Fehlerkorrektur M, kleinste Version, nicht angehoben
        const qr::Matrix& m = bill.matrix();
        QCOMPARE(m.errorCorrection, 1);
        QVERIFY2(m.version >= 5 && m.version <= 25, qPrintable(QString::number(m.version)));
        QCOMPARE(qr::encode(bill.payload(), 1, nullptr, false).version, m.version);
        // Schweizerkreuz: Quadrat schwarz, Kreuzbalken weiss, Rand des 7-mm-Felds weiss
        QVERIFY(d.qr.contains(QPointF(87.5, 37.5)));
        QVERIFY(!d.qr.contains(QPointF(90.0, 40.0)));
        QVERIFY(!d.qr.contains(QPointF(90.0, 38.6)));
        QVERIFY(!d.qr.contains(QPointF(86.7, 40.0)));
        // ohne Trennlinien bleibt alles innerhalb von 210 × 105 mm
        bill.setSeparator(QrBillObject::Separator::None);
        const QRectF all = bill.drawing().all.boundingRect();
        QVERIFY2(QRectF(0, 0, 210, 105).contains(all), qPrintable(QStringLiteral("%1 %2 %3 %4").arg(all.left()).arg(all.top()).arg(all.right()).arg(all.bottom())));
        // Texte des Empfangsscheins links von 57 mm, Angaben des Zahlteils ab 118 mm
        auto textsIn = [&](const QRectF& area) {
            int n = 0;
            for (const TextPiece& piece : bill.drawing().texts)
                if (area.contains(piece.path.boundingRect()))
                    ++n;
            return n;
        };
        QVERIFY(textsIn(QRectF(5, 5, 52, 95)) >= 10);
        QVERIFY(textsIn(QRectF(118, 5, 87, 85)) >= 8);
        QCOMPARE(bill.boundingRect(), QRectF(0, 0, 210, 105));
        // Sprache: leer = Sprache der Seite, sonst die gewählte
        QCOMPARE(bill.shownLanguage(), QStringLiteral("de"));
        bill.resolve({}, QStringLiteral("fr-CH"));
        QCOMPARE(bill.shownLanguage(), QStringLiteral("fr"));
        bill.setLanguage(QStringLiteral("it"));
        QCOMPARE(bill.shownLanguage(), QStringLiteral("it"));
        QCOMPARE(qrbill::label(qrbill::Label::PaymentPart, QStringLiteral("it")), QStringLiteral("Sezione pagamento"));
        QCOMPARE(qrbill::label(qrbill::Label::Account, QStringLiteral("fr")), QStringLiteral("Compte / Payable à"));
        QCOMPARE(qrbill::label(qrbill::Label::Receipt, QStringLiteral("rm")), QStringLiteral("Quittanza"));
        QCOMPARE(qrbill::label(qrbill::Label::AcceptancePoint, QStringLiteral("es")), QStringLiteral("Acceptance point"));
        // Knoten lassen sich nicht kopieren: über die Datei
        auto copyOf = [](const QrBillObject& b) {
            std::unique_ptr<Node> n = serial::fromJson(serial::toJson(b, serial::Ids::Drop), serial::Ids::Drop);
            return std::unique_ptr<QrBillObject>(static_cast<QrBillObject*>(n.release()));
        };
        // ohne Betrag und Zahlungspflichtigen: Felder mit Eckmarken (Empfangsschein und Zahlteil)
        const std::unique_ptr<QrBillObject> blank = copyOf(bill);
        blank->setValue(QStringLiteral("amount"), QString());
        QVERIFY(blank->isValid());
        const QRectF marks = blank->drawing().ink.boundingRect();
        QVERIFY2(marks.left() < 6.0 && marks.right() > 180.0, qPrintable(QStringLiteral("%1 %2").arg(marks.left()).arg(marks.right())));
        // ungültig: Warnung statt QR-Code
        const std::unique_ptr<QrBillObject> broken = copyOf(bill);
        broken->setValue(QStringLiteral("account"), QStringLiteral("CH4431999123000889013"));
        QVERIFY(!broken->isValid());
        QVERIFY(broken->payload().isEmpty());
        QVERIFY(broken->drawing().qr.isEmpty());
        QVERIFY(!broken->drawing().alert.isEmpty());
        bool red = false;
        for (const TextPiece& piece : broken->drawing().texts)
            red = red || (piece.color && *piece.color == Color(0xC0, 0x39, 0x2B));
        QVERIFY(red);
    }

    void qrBillSerializationRoundTrip()
    {
        QrBillObject bill;
        bill.setValue(QStringLiteral("account"), QStringLiteral("CH58 0079 1123 0008 8901 2"));
        bill.setValue(QStringLiteral("creditorName"), QStringLiteral("Muster AG"));
        bill.setValue(QStringLiteral("debtorName"), QStringLiteral("{Name}"));
        bill.setValue(QStringLiteral("message"), QStringLiteral("Rechnung [YYYY]-17"));
        bill.setLink(QStringLiteral("amount"), QrBillObject::CellLink{4711, 8, 5});
        bill.setCurrency(QStringLiteral("EUR"));
        bill.setReferenceType(qrbill::Reference::Creditor);
        bill.setLanguage(QStringLiteral("en"));
        bill.setSeparator(QrBillObject::Separator::Hint);
        bill.setFontFamily(QStringLiteral("Liberation Sans"));
        bill.setWhiteBackground(false);
        bill.setTransform(QTransform::fromTranslate(0, 192));
        const QJsonObject json = serial::toJson(bill, serial::Ids::Keep);
        QCOMPARE(json.value(QStringLiteral("type")).toString(), QStringLiteral("qrbill"));
        QCOMPARE(json.value(QStringLiteral("links")).toObject().value(QStringLiteral("amount")).toObject().value(QStringLiteral("cell")).toString(),
                 QStringLiteral("F9"));
        QString error;
        const std::unique_ptr<Node> back = serial::fromJson(json, serial::Ids::Keep, &error);
        const auto* copy = node_cast<QrBillObject>(back.get());
        QVERIFY2(copy, qPrintable(error));
        QCOMPARE(copy->values(), bill.values());
        QCOMPARE(copy->links(), bill.links());
        QCOMPARE(copy->currency(), QStringLiteral("EUR"));
        QVERIFY(copy->referenceType() == qrbill::Reference::Creditor);
        QCOMPARE(copy->language(), QStringLiteral("en"));
        QVERIFY(copy->separator() == QrBillObject::Separator::Hint);
        QCOMPARE(copy->fontFamily(), QStringLiteral("Liberation Sans"));
        QVERIFY(!copy->whiteBackground());
        QCOMPARE(copy->transform(), bill.transform());
        QCOMPARE(serial::toJson(*copy, serial::Ids::Keep), json);
        // ohne Angaben: Vorgaben
        QrBillObject plain;
        plain.readProperties(QJsonObject{});
        QCOMPARE(plain.currency(), QStringLiteral("CHF"));
        QVERIFY(plain.referenceType() == qrbill::Reference::None);
        QVERIFY(plain.separator() == QrBillObject::Separator::Scissors);
        QCOMPARE(plain.fontFamily(), QStringLiteral("Arial"));
        QVERIFY(plain.whiteBackground());
        QVERIFY(plain.language().isEmpty());
        // Die Tabelle ist ein Verweis: Kopien zeigen auf die mitkopierte Tabelle
        QVERIFY(serial::referenceKeys().contains(QStringLiteral("linkTable")));
        const QJsonObject moved =
            serial::rewriteReferences(json, [](const QString&, const QString& id) { return id == QLatin1String("4711") ? QStringLiteral("815") : id; })
                .toObject();
        QrBillObject relinked;
        relinked.readProperties(moved);
        QCOMPARE(relinked.link(QStringLiteral("amount"))->table, NodeId(815));
        QCOMPARE(QrBillObject::parseCellAddress(QStringLiteral("AA10")), (std::optional<std::pair<int, int>>{{9, 26}}));
        QCOMPARE(QrBillObject::cellAddress(9, 26), QStringLiteral("AA10"));
    }

    // Kernpunkt: Der Betrag kommt aus einer Tabellenzelle (Total) und folgt jeder Änderung der Tabelle
    void qrBillFollowsTableTotal()
    {
        Document doc;
        NodeId tableId = InvalidNodeId, billId = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Rechnung"));
            auto table = std::make_unique<TableObject>(QSizeF(120, 30), 4, 3);
            table->setCellText(0, 0, QStringLiteral("Arbeit"));
            table->setCellText(0, 1, QStringLiteral("2"));
            table->setCellText(0, 2, QStringLiteral("=B1*90"));
            table->setCellText(1, 0, QStringLiteral("Material"));
            table->setCellText(1, 1, QStringLiteral("1"));
            table->setCellText(1, 2, QStringLiteral("=B2*45.5"));
            table->setCellText(2, 0, QStringLiteral("MWST 8.1 %"));
            table->setCellText(2, 2, QStringLiteral("=RUNDEN((C1+C2)*0.081;2)"));
            table->setCellText(3, 0, QStringLiteral("Total CHF"));
            table->setCellText(3, 2, QStringLiteral("=RUNDEN((C1+C2+C3)*20;0)/20"));
            table->setCellNumberFormat(3, 2, QStringLiteral("n:2:1"));
            tableId = tx.insert(firstLayer(doc, 0), -1, std::move(table));
            auto bill = std::make_unique<QrBillObject>();
            bill->setValue(QStringLiteral("account"), QStringLiteral("CH5800791123000889012"));
            bill->setValue(QStringLiteral("creditorName"), QStringLiteral("Sanitär Huber GmbH"));
            bill->setValue(QStringLiteral("creditorPostalCode"), QStringLiteral("8998"));
            bill->setValue(QStringLiteral("creditorTown"), QStringLiteral("Lindenegg"));
            bill->setLink(QStringLiteral("amount"), QrBillObject::CellLink{tableId, 3, 2});
            bill->setTransform(QTransform::fromTranslate(0, 192));
            billId = tx.insert(firstLayer(doc, 0), -1, std::move(bill));
            tx.commit();
        }
        const auto* bill = doc.findAs<QrBillObject>(billId);
        QVERIFY(bill);
        // (180 + 45.50) * 1.081 = 243.77 → auf 5 Rappen gerundet 243.75
        QVERIFY2(bill->isValid(), qPrintable(bill->problems().value(0).message));
        QCOMPARE(bill->resolvedValue(QStringLiteral("amount")), QStringLiteral("243.75"));
        QVERIFY(bill->payload().contains(QStringLiteral("\n243.75\nCHF\n")));
        const QString before = bill->payload();
        // Menge ändern: Total, Betrag und QR-Code folgen
        {
            Transaction tx(doc, QStringLiteral("Menge"));
            tx.modify<TableObject>(tableId, [](TableObject& t) { t.setCellText(0, 1, QStringLiteral("10")); });
            tx.commit();
        }
        // (900 + 45.50) * 1.081 = 1022.09 → 1022.10
        QCOMPARE(bill->resolvedValue(QStringLiteral("amount")), QStringLiteral("1022.10"));
        QVERIFY(bill->payload().contains(QStringLiteral("\n1022.10\nCHF\n")));
        QVERIFY(bill->payload() != before);
        doc.undo();
        QCOMPARE(bill->payload(), before);
        // Tabelle gelöscht: deutliche Meldung statt eines falschen QR-Codes
        {
            Transaction tx(doc, QStringLiteral("Löschen"));
            tx.remove(tableId);
            tx.commit();
        }
        QVERIFY(!bill->isValid());
        QVERIFY(bill->problems().first().message.contains(QStringLiteral("Tabelle")));
        QVERIFY(bill->drawing().qr.isEmpty());
        doc.undo();
        QVERIFY(bill->isValid());
        QCOMPARE(bill->payload(), before);
    }

    void qrBillMergeFields()
    {
        QrBillObject bill;
        bill.setValue(QStringLiteral("account"), QStringLiteral("CH5800791123000889012"));
        bill.setValue(QStringLiteral("creditorName"), QStringLiteral("Turnverein Talwil"));
        bill.setValue(QStringLiteral("creditorPostalCode"), QStringLiteral("8999"));
        bill.setValue(QStringLiteral("creditorTown"), QStringLiteral("Talwil"));
        bill.setValue(QStringLiteral("amount"), QStringLiteral("{Beitrag}"));
        bill.setValue(QStringLiteral("debtorName"), QStringLiteral("{Vorname} {Name}"));
        bill.setValue(QStringLiteral("debtorStreet"), QStringLiteral("{Strasse}"));
        bill.setValue(QStringLiteral("debtorPostalCode"), QStringLiteral("{PLZ}"));
        bill.setValue(QStringLiteral("debtorTown"), QStringLiteral("{Ort}"));
        bill.setValue(QStringLiteral("debtorCountry"), QStringLiteral("CH"));
        bill.setValue(QStringLiteral("message"), QStringLiteral("Jahresbeitrag {Jahr}"));
        // ohne Datensatz: Meldung je Feld, kein QR-Code
        QVERIFY(!bill.isValid());
        QCOMPARE(bill.problems().first().field, QStringLiteral("amount"));
        QVERIFY(bill.problems().first().message.contains(QStringLiteral("{Beitrag}")));
        TextObject::MergeRecord record;
        record.id = 1;
        record.values = {{QStringLiteral("Beitrag"), QStringLiteral("120.00")}, {QStringLiteral("Vorname"), QStringLiteral("Anna")},
                         {QStringLiteral("Name"), QStringLiteral("Keller")},    {QStringLiteral("Strasse"), QStringLiteral("Hauptgasse 3")},
                         {QStringLiteral("PLZ"), QStringLiteral("8999")},       {QStringLiteral("Ort"), QStringLiteral("Talwil")},
                         {QStringLiteral("Jahr"), QStringLiteral("2027")}};
        {
            const TextObject::MergeScope scope(record);
            QVERIFY2(bill.isValid(), qPrintable(bill.problems().value(0).message));
            QVERIFY2(bill.payload().contains(QStringLiteral("\n120.00\nCHF\nS\nAnna Keller\nHauptgasse 3\n\n8999\nTalwil\nCH\nNON\n\nJahresbeitrag 2027\nEPD")),
                     qPrintable(bill.payload()));
        }
        TextObject::MergeRecord second = record;
        second.id = 2;
        second.values.insert(QStringLiteral("Beitrag"), QStringLiteral("60"));
        second.values.insert(QStringLiteral("Vorname"), QStringLiteral("Ben"));
        {
            const TextObject::MergeScope scope(second);
            QVERIFY(bill.payload().contains(QStringLiteral("\n60.00\nCHF\nS\nBen Keller\n")));
        }
        QVERIFY(!bill.isValid());
        // Vorlagen: Datumsfelder auch in der QR-Rechnung
        Document doc;
        NodeId id = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("QR"));
            auto b = std::make_unique<QrBillObject>();
            b->setValue(QStringLiteral("billing"), QStringLiteral("//S1/10/17/11/[YY][MM][DD]"));
            id = tx.insert(firstLayer(doc, 0), -1, std::move(b));
            tx.commit();
        }
        QCOMPARE(templatefields::fillDocument(doc, QDateTime(QDate(2026, 12, 7), QTime(9, 0))), 1);
        QCOMPARE(doc.findAs<QrBillObject>(id)->value(QStringLiteral("billing")), QStringLiteral("//S1/10/17/11/261207"));
    }

    // Einsprachiges Dokument aus einer englischen/italienischen Vorlage: Silbentrennung in der Sprache der Vorlage, nicht
    // Deutsch (Übersetzung der Vorlagen 08.12.: «pie-ce», «smalti-amo»)
    void hyphenationFollowsTemplateLanguage()
    {
        Document doc;
        NodeId id = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Text"));
            auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(80, 60));
            t->setPlainText(QStringLiteral("Every piece is unique"), CharFormat(QStringLiteral("Arial"), 10));
            id = tx.insert(firstLayer(doc, 0), -1, std::move(t));
            tx.commit();
        }
        QCOMPARE(doc.findAs<TextObject>(id)->hyphenationLanguage(), QString()); // ohne Angabe: Deutsch wie bisher
        doc.setTemplateLanguage(QStringLiteral("en"));
        QCOMPARE(doc.findAs<TextObject>(id)->hyphenationLanguage(), QStringLiteral("en"));
        doc.setTemplateLanguage(QStringLiteral("it"));
        QCOMPARE(doc.findAs<TextObject>(id)->hyphenationLanguage(), QStringLiteral("it"));
        const Hyphenator* italian = Hyphenator::forLanguage(QStringLiteral("it"));
        QVERIFY(italian && italian != &Hyphenator::german());
        QVERIFY(!italian->hyphenated(QStringLiteral("smaltiamo")).contains(QStringLiteral("smalti-amo")));
    }

    // Schmales geschütztes Leerzeichen (U+202F) in einer Schrift ohne dieses Zeichen: Mengentext setzt es wie ein
    // geschütztes Leerzeichen, ohne Ersatzschrift (sonst höhere Zeile oder Ersatzkästchen; Vorlagen fr 08.12.)
    void narrowNoBreakSpaceWithoutGlyph()
    {
        QString family;
        for (const QString& f : QFontDatabase::families()) {
            QFont font(f);
            font.setPixelSize(40);
            const QRawFont raw = QRawFont::fromFont(font);
            if (raw.isValid() && raw.familyName() == f && raw.supportsCharacter(QChar(0x00A0)) && raw.supportsCharacter(QLatin1Char('B'))
                && !raw.supportsCharacter(QChar(0x202F))) {
                family = f;
                break;
            }
        }
        if (family.isEmpty())
            QSKIP("keine Schrift ohne U+202F installiert");
        auto make = [&](QChar space) {
            auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(120, 40));
            t->setPlainText(QStringLiteral("Bonjour") + space + QStringLiteral("!\nBonjour") + space + QStringLiteral("?"),
                            CharFormat(family, 10));
            return t;
        };
        const auto narrow = make(QChar(0x202F));
        const auto plain = make(QChar(0x00A0));
        QCOMPARE(narrow->baselines().size(), 2);
        QCOMPARE(narrow->baselines(), plain->baselines());
        QCOMPARE(narrow->path().boundingRect(), plain->path().boundingRect());
        QVERIFY(narrow->plainText().contains(QChar(0x202F))); // das Dokument behält das Zeichen
    }


    // --- QR-Rechnung: Zahlungsempfänger aus den Optionen (qr-daten) ----------------------------------------------------

    // Konto und Adresse aus den Optionen zusammenführen: Prüfung nur des Zahlungsempfängers, Rechnung mit diesen Angaben;
    // Herkunft eigene Felder, Optionen, Kopie, fehlt
    void qrBillOptionsCreditorMerge()
    {
        using namespace qrbill;
        const auto restore = qScopeGuard([] {
            setOptionsCreditor({});
            setOptionsAvailable(false);
        });
        Creditor c;
        QVERIFY(c.isEmpty());
        c.address.country = QStringLiteral("CH");
        QVERIFY(c.isEmpty()); // das Land allein zählt nicht
        QStringList fields;
        for (const Problem& p : validateCreditor(c))
            fields << p.field;
        QCOMPARE(fields, (QStringList{QStringLiteral("account"), QStringLiteral("creditorName"), QStringLiteral("creditorPostalCode"),
                                      QStringLiteral("creditorTown")}));
        // Musterdaten der Implementation Guidelines (Robert Schneider AG, Biel)
        c.account = QStringLiteral("CH58 0079 1123 0008 8901 2");
        c.address = {QStringLiteral("Robert Schneider AG"), QStringLiteral("Rue du Lac"), QStringLiteral("1268"), QStringLiteral("2501"),
                     QStringLiteral("Biel"), QStringLiteral("CH")};
        QVERIFY(!c.isEmpty());
        QVERIFY(validateCreditor(c).isEmpty());
        Creditor qrIban = c;
        qrIban.account = QStringLiteral("CH44 3199 9123 0008 8901 2");
        QVERIFY(validateCreditor(qrIban).isEmpty()); // QR-IBAN: die Referenz zählt erst in der Rechnung
        Creditor wrong = c;
        wrong.account = QStringLiteral("CH58 0079 1123 0008 8901 3");
        QCOMPARE(validateCreditor(wrong).size(), 1);
        QCOMPARE(validateCreditor(wrong).first().field, QStringLiteral("account"));
        Bill b;
        b.account = QStringLiteral("CH4431999123000889012");
        b.creditor.name = QStringLiteral("Alt");
        b.amount = QStringLiteral("10");
        const Bill merged = withCreditor(b, c);
        QCOMPARE(merged.account, c.account);
        QCOMPARE(merged.creditor, c.address);
        QCOMPARE(merged.amount, QStringLiteral("10"));

        using Source = QrBillObject::CreditorSource;
        QrBillObject bill;
        QVERIFY(!bill.creditorFromOptions());
        bill.setValue(QStringLiteral("account"), QStringLiteral("CH44 3199 9123 0008 8901 2"));
        bill.setValue(QStringLiteral("creditorName"), QStringLiteral("Eigene GmbH"));
        bill.setValue(QStringLiteral("creditorPostalCode"), QStringLiteral("3000"));
        bill.setValue(QStringLiteral("creditorTown"), QStringLiteral("Bern"));
        bill.setValue(QStringLiteral("amount"), QStringLiteral("199.95"));
        QVERIFY(bill.creditorSource() == Source::Own);
        setOptionsCreditor(c);
        QVERIFY(bill.creditorSource() == Source::Own); // Schalter aus: die Optionen zählen nicht
        QCOMPARE(bill.bill().creditor.name, QStringLiteral("Eigene GmbH"));
        bill.setCreditorFromOptions(true);
        QVERIFY(bill.creditorSource() == Source::Options);
        QCOMPARE(bill.bill().account, c.account);
        QCOMPARE(bill.bill().creditor, c.address);
        QVERIFY2(bill.isValid(), qPrintable(bill.problems().value(0).message));
        QVERIFY(bill.payload().contains(QStringLiteral("\nCH5800791123000889012\nS\nRobert Schneider AG\nRue du Lac\n1268\n2501\nBiel\nCH\n")));
        // Optionen geändert: die Rechnung folgt sofort
        Creditor other = c;
        other.address.name = QStringLiteral("Robert Schneider SA");
        setOptionsCreditor(other);
        QVERIFY(bill.payload().contains(QStringLiteral("\nRobert Schneider SA\n")));
        // Optionen leer: die eigenen Felder als Kopie (hier eine QR-IBAN ohne QR-Referenz: ungültig, aber nicht «fehlt»)
        setOptionsCreditor({});
        QVERIFY(bill.creditorSource() == Source::Copy);
        QCOMPARE(bill.bill().creditor.name, QStringLiteral("Eigene GmbH"));
        QVERIFY(!bill.creditorMissing());
        // ohne Kopie: ein deutlicher Befund statt «IBAN fehlt», «Name fehlt» …, auch in der Zeichnung
        QrBillObject empty;
        empty.setCreditorFromOptions(true);
        empty.setValue(QStringLiteral("amount"), QStringLiteral("10"));
        QVERIFY(empty.creditorSource() == Source::Missing);
        QVERIFY(empty.creditorMissing());
        const QList<Problem> problems = empty.problems();
        QCOMPARE(problems.size(), 1);
        QCOMPARE(problems.first().field, QrBillObject::missingCreditorField());
        QCOMPARE(problems.first().message, QrBillObject::missingCreditorText());
        QVERIFY(problems.first().message.contains(QStringLiteral("Extras › Optionen › Global › QR-Rechnung")));
        QVERIFY(empty.payload().isEmpty());
        // Ohne Zugriff auf die Optionen (Werkzeug ohne Fenster, Vorschaubild): neutrales graues Muster, kein Rot
        QVERIFY(!optionsAvailable());
        QVERIFY(empty.showsSample());
        QVERIFY(empty.drawing().alert.isEmpty());
        QVERIFY(empty.drawing().qr.isEmpty());
        QVERIFY(!empty.drawing().sample.isEmpty());
        QVERIFY(empty.drawing().sample.boundingRect().intersects(empty.drawing().qrRect));
        for (const TextPiece& piece : empty.drawing().texts)
            QVERIFY(!piece.color || *piece.color != Color(0xC0, 0x39, 0x2B));
        // Im Programm (Optionen erreichbar): roter Hinweis statt Muster
        setOptionsAvailable(true);
        QVERIFY(!empty.showsSample());
        QVERIFY(!empty.drawing().alert.isEmpty());
        QVERIFY(empty.drawing().sample.isEmpty());
        QCOMPARE(empty.problems().first().message, QrBillObject::missingCreditorText());
        // Optionen nachträglich ausgefüllt: gültig, ohne Änderung am Objekt
        setOptionsCreditor(c);
        QVERIFY(!empty.creditorMissing());
        QVERIFY2(empty.isValid(), qPrintable(empty.problems().value(0).message));
        QVERIFY(!empty.drawing().qr.isEmpty());
        // Eigenschaftsleiste: Schalter aus übernimmt die angezeigten Angaben, wenn die eigenen Felder leer sind
        QVERIFY(empty.setPropertyValue(QStringLiteral("qrbillCreditorFromOptions"), false));
        QVERIFY(!empty.creditorFromOptions());
        QCOMPARE(empty.value(QStringLiteral("creditorName")), QStringLiteral("Robert Schneider AG"));
        QCOMPARE(empty.value(QStringLiteral("account")), c.account);
        QVERIFY(empty.isValid());
        QVERIFY(empty.setPropertyValue(QStringLiteral("qrbillCreditorFromOptions"), true));
        QCOMPARE(empty.propertyValue(QStringLiteral("qrbillCreditorFromOptions")).toBool(), true);
    }

    // In der Datei: Schalter «creditorFromOptions» und die Kopie der verwendeten Angaben (ein anderer Rechner ohne eigene
    // Angaben zeigt dieselbe Rechnung, einer mit eigenen Angaben seine); ältere Dateien haben den Schalter aus
    void qrBillCreditorFromOptionsRoundTrip()
    {
        using namespace qrbill;
        const auto restore = qScopeGuard([] { setOptionsCreditor({}); });
        auto copyOf = [](const QJsonObject& json) {
            std::unique_ptr<Node> n = serial::fromJson(json, serial::Ids::Keep);
            return std::unique_ptr<QrBillObject>(static_cast<QrBillObject*>(n.release()));
        };
        QrBillObject bill;
        bill.setCreditorFromOptions(true);
        bill.setValue(QStringLiteral("amount"), QStringLiteral("2202.55"));
        bill.setValue(QStringLiteral("debtorName"), QStringLiteral("Pia-Maria Rutschmann-Schnyder"));
        bill.setValue(QStringLiteral("debtorStreet"), QStringLiteral("Grosse Marktgasse"));
        bill.setValue(QStringLiteral("debtorBuilding"), QStringLiteral("28"));
        bill.setValue(QStringLiteral("debtorPostalCode"), QStringLiteral("9400"));
        bill.setValue(QStringLiteral("debtorTown"), QStringLiteral("Rorschach"));
        // Zahlungsempfänger fehlt: nichts kopiert
        QJsonObject json = serial::toJson(bill, serial::Ids::Keep);
        QVERIFY(json.value(QStringLiteral("creditorFromOptions")).toBool());
        QVERIFY(!json.value(QStringLiteral("values")).toObject().contains(QStringLiteral("account")));
        // Angaben aus den Optionen: als Kopie in der Datei, eigene Verknüpfungen des Zahlungsempfängers nicht
        Creditor c;
        c.account = QStringLiteral("CH58 0079 1123 0008 8901 2");
        c.address = {QStringLiteral("Robert Schneider AG"), QStringLiteral("Rue du Lac"), QStringLiteral("1268"), QStringLiteral("2501"),
                     QStringLiteral("Biel"), QStringLiteral("CH")};
        setOptionsCreditor(c);
        bill.setLink(QStringLiteral("creditorName"), QrBillObject::CellLink{4711, 0, 0});
        const QString payload = bill.payload();
        QVERIFY2(!payload.isEmpty(), qPrintable(bill.problems().value(0).message));
        json = serial::toJson(bill, serial::Ids::Keep);
        const QJsonObject values = json.value(QStringLiteral("values")).toObject();
        QCOMPARE(values.value(QStringLiteral("account")).toString(), c.account);
        QCOMPARE(values.value(QStringLiteral("creditorName")).toString(), QStringLiteral("Robert Schneider AG"));
        QCOMPARE(values.value(QStringLiteral("creditorStreet")).toString(), QStringLiteral("Rue du Lac"));
        QCOMPARE(values.value(QStringLiteral("creditorTown")).toString(), QStringLiteral("Biel"));
        QVERIFY(!json.value(QStringLiteral("links")).toObject().contains(QStringLiteral("creditorName")));
        // Dasselbe Dokument auf einem Rechner ohne Angaben in den Optionen: die Kopie, dieselbe Rechnung
        setOptionsCreditor({});
        const std::unique_ptr<QrBillObject> elsewhere = copyOf(json);
        QVERIFY(elsewhere);
        QVERIFY(elsewhere->creditorFromOptions());
        QVERIFY(elsewhere->creditorSource() == QrBillObject::CreditorSource::Copy);
        QCOMPARE(elsewhere->payload(), payload);
        // … und auf einem Rechner mit eigenen Angaben: dessen Optionen haben Vorrang
        Creditor mine = c;
        mine.address.name = QStringLiteral("Andere Firma AG");
        setOptionsCreditor(mine);
        QVERIFY(elsewhere->creditorSource() == QrBillObject::CreditorSource::Options);
        QVERIFY(elsewhere->payload().contains(QStringLiteral("\nAndere Firma AG\n")));
        // Schalter aus: die eigenen Felder, die Optionen zählen nicht
        elsewhere->setCreditorFromOptions(false);
        QCOMPARE(elsewhere->payload(), payload);
        // Rundlauf ohne Optionen: unverändert; ältere Dateien ohne den Schalter
        setOptionsCreditor({});
        const QJsonObject again = serial::toJson(*copyOf(json), serial::Ids::Keep);
        QCOMPARE(again, json);
        QJsonObject old = json;
        old.remove(QStringLiteral("creditorFromOptions"));
        QVERIFY(!copyOf(old)->creditorFromOptions());
        QrBillObject plain;
        plain.readProperties(QJsonObject{});
        QVERIFY(!plain.creditorFromOptions());
        QVERIFY(!serial::toJson(plain, serial::Ids::Keep).contains(QStringLiteral("creditorFromOptions")));
    }

    // --- CI-Pakete, Kaskade, Signatur, Dokumentverweis, Projekte (ROKA 07.12.2026) ----------------------------------
private:
    static QMap<QString, QByteArray> ciZipEntries(const QByteArray& zip)
    {
        QMap<QString, QByteArray> out;
        mz_zip_archive a;
        mz_zip_zero_struct(&a);
        if (!mz_zip_reader_init_mem(&a, zip.constData(), size_t(zip.size()), 0))
            return out;
        for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&a); ++i) {
            char name[512];
            mz_zip_reader_get_filename(&a, i, name, sizeof(name));
            size_t size = 0;
            void* p = mz_zip_reader_extract_to_heap(&a, i, &size, 0);
            out.insert(QString::fromUtf8(name), QByteArray(static_cast<const char*>(p), qsizetype(size)));
            mz_free(p);
        }
        mz_zip_reader_end(&a);
        return out;
    }
    static QByteArray ciZip(const QMap<QString, QByteArray>& entries)
    {
        mz_zip_archive a;
        mz_zip_zero_struct(&a);
        mz_zip_writer_init_heap(&a, 0, 4096);
        const QByteArray mime = entries.value(QStringLiteral("mimetype"));
        mz_zip_writer_add_mem(&a, "mimetype", mime.constData(), size_t(mime.size()), MZ_NO_COMPRESSION);
        for (auto it = entries.cbegin(); it != entries.cend(); ++it)
            if (it.key() != QLatin1String("mimetype"))
                mz_zip_writer_add_mem(&a, it.key().toUtf8().constData(), it.value().constData(), size_t(it.value().size()), MZ_DEFAULT_COMPRESSION);
        void* buf = nullptr;
        size_t size = 0;
        mz_zip_writer_finalize_heap_archive(&a, &buf, &size);
        const QByteArray out(static_cast<const char*>(buf), qsizetype(size));
        mz_zip_writer_end(&a);
        mz_free(buf);
        return out;
    }
    // Kunden-CI wie im Video: erfundene Firma, Schriftnamen nur als Text (keine installierte Schrift nötig)
    static ci::Package ciCustomer()
    {
        ci::Package p = ci::Package::create(QStringLiteral("Rösterei Talwind"), ci::Level::Customer);
        p.elements << ci::Element::makeColor(QStringLiteral("Hausrot"), Color(0xc8, 0x10, 0x2e), true)
                   << ci::Element::makeColor(QStringLiteral("Hausblau"), Color(0x1f, 0x5f, 0xae))
                   << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Titel"), CharFormat(QStringLiteral("Testschrift Sans"), 28, true), {}, {}}, true)
                   << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Grundtext"), CharFormat(QStringLiteral("Testschrift Serif"), 10), {}, {}})
                   << ci::Element::makeCharacter(CharacterStyle{QStringLiteral("Betont"), CharFormat(QStringLiteral("Testschrift Sans"), 10, true)})
                   << ci::Element::makeFont(QStringLiteral("Hausschrift"), QStringLiteral("Testschrift Sans"), true)
                   << ci::Element::makeVariable(QStringLiteral("Impressum"), QStringLiteral("Rösterei Talwind, Musterweg 1, 9999 Beispielhausen"), true);
        ci::PageSetup page;
        page.top = 20;
        page.bottom = 25;
        page.inner = 18;
        page.outer = 15;
        page.columns = 2;
        page.gutter = 6;
        page.baseline = 4.5;
        p.elements << ci::Element{ci::Kind::Page, QStringLiteral("Seite"), true, page.toJson()};
        return p;
    }

private slots:
    void ciEd25519Vectors()
    {
        // RFC 8032, Abschnitt 7.1, Test 1 und 2
        const ed25519::KeyPair k1 = ed25519::fromSeed(QByteArray::fromHex("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60"));
        QCOMPARE(k1.publicKey.toHex(), QByteArray("d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a"));
        const QByteArray s1 = ed25519::sign(QByteArray(), k1.secretKey);
        QCOMPARE(s1.toHex(), QByteArray("e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b"));
        QVERIFY(ed25519::verify(QByteArray(), s1, k1.publicKey));
        const ed25519::KeyPair k2 = ed25519::fromSeed(QByteArray::fromHex("4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb"));
        QCOMPARE(k2.publicKey.toHex(), QByteArray("3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af4660c"));
        const QByteArray s2 = ed25519::sign(QByteArray::fromHex("72"), k2.secretKey);
        QCOMPARE(s2.toHex(), QByteArray("92a009a9f0d4cab8720e820b5f642540a2b27b5416503f8fb3762223ebdb69da085ac1e43e15996e458f3613d0f11d8c387b2eaeb4302aeeb00d291612bb0c00"));
        // Andere Nachricht bzw. anderer Schlüssel: ungültig
        QVERIFY(!ed25519::verify(QByteArray::fromHex("73"), s2, k2.publicKey));
        QVERIFY(!ed25519::verify(QByteArray::fromHex("72"), s2, k1.publicKey));
        // Zufällige Schlüssel sind verschieden und passen zu sich
        const ed25519::KeyPair a = ed25519::generate(), b = ed25519::generate();
        QVERIFY(a.isValid() && b.isValid() && a.publicKey != b.publicKey);
        QVERIFY(ed25519::verify("CI", ed25519::sign("CI", a.secretKey), a.publicKey));
        QCOMPARE(ed25519::fingerprint(k1.publicKey).size(), 19);
    }

    void ciPackageRoundTrip()
    {
        ci::Package p = ciCustomer();
        p.description = QStringLiteral("Erfundenes Beispiel");
        p.foreignColors = false;
        p.trustedKeys << ed25519::fromSeed(QByteArray(32, 'a')).publicKey;
        p.parent = ci::ParentRef{QStringLiteral("1234"), QStringLiteral("Dach"), QStringLiteral("../dach.vci")};
        // Logo mit einem Bild und einer Fläche, Masterseite, Vorlage
        QImage img(8, 4, QImage::Format_ARGB32);
        img.fill(QColor(200, 16, 46));
        QByteArray png;
        QBuffer buffer(&png);
        buffer.open(QIODevice::WriteOnly);
        img.save(&buffer, "PNG");
        const QString key = imagepool::add(png);
        ImageObject image(key, QSizeF(20, 10));
        auto rect = makeRect(0, 12, 20, 4);
        QJsonArray logo{serial::toJson(image, serial::Ids::Drop), serial::toJson(*rect, serial::Ids::Drop)};
        p.elements << ci::Element{ci::Kind::Logo, QStringLiteral("Hauptlogo farbig"), true, QJsonObject{{QStringLiteral("objects"), logo}}};
        p.elements << ci::Element{ci::Kind::Master, QStringLiteral("Masterseite"), false,
                                  QJsonObject{{QStringLiteral("layers"), QJsonArray{QJsonObject{{QStringLiteral("name"), QStringLiteral("Fuss")},
                                                                                              {QStringLiteral("objects"), QJsonArray{logo.at(1)}}}}}}};
        p.elements << ci::Element{ci::Kind::Template, QStringLiteral("Flyer A5"), false,
                                  QJsonObject{{QStringLiteral("path"), QStringLiteral("Vorlagen/Flyer.vte")}, {QStringLiteral("title"), QStringLiteral("Flyer")}}};
        QCOMPARE(p.version, 0);
        const QByteArray bytes = ci::saveToBytes(p);
        QVERIFY(!bytes.isEmpty());
        QCOMPARE(p.version, 1); // jedes Speichern zählt hoch
        QCOMPARE(ci::saveToBytes(p).isEmpty(), false);
        QCOMPARE(p.version, 2);
        const QMap<QString, QByteArray> entries = ciZipEntries(bytes);
        QCOMPARE(entries.value(QStringLiteral("mimetype")), QByteArray(ci::MimeType));
        QVERIFY(entries.contains(QStringLiteral("manifest.json")) && entries.contains(QStringLiteral("ci.json")));
        QVERIFY(entries.contains(QStringLiteral("images/") + key + QStringLiteral(".png")));
        QVERIFY(!entries.contains(QStringLiteral("signature.json")));
        QString error;
        const std::optional<ci::Package> loaded = ci::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->version, 1);
        QCOMPARE(loaded->signatureState, ci::SignatureState::Unsigned);
        ci::Package expected = p;
        expected.version = 1;
        QCOMPARE(loaded->toJson(), expected.toJson());
        QCOMPARE(loaded->elements.size(), p.elements.size());
        QCOMPARE(loaded->find(ci::Kind::Color, QStringLiteral("Hausrot"))->color(), Color(0xc8, 0x10, 0x2e));
        QVERIFY(loaded->find(ci::Kind::Color, QStringLiteral("Hausrot"))->locked);
        QCOMPARE(loaded->find(ci::Kind::Paragraph, QStringLiteral("Titel"))->paragraphStyle().chars.sizePt, 28.0);
        QCOMPARE(loaded->find(ci::Kind::Font, QStringLiteral("Hausschrift"))->family(), QStringLiteral("Testschrift Sans"));
        QCOMPARE(ci::PageSetup::fromJson(loaded->find(ci::Kind::Page, QStringLiteral("Seite"))->value).columns, 2);
        QCOMPARE(loaded->parent, p.parent);
        QCOMPARE(loaded->trustedKeys, p.trustedKeys);
        QVERIFY(!loaded->foreignColors && loaded->foreignFonts);
        QCOMPARE(imagepool::encoded(key), png);
        // Datei: Manifest ohne das ganze Paket
        QTemporaryDir dir;
        const QString file = dir.filePath(QStringLiteral("talwind.vci"));
        QVERIFY(ci::save(p, file, {}, {}, &error));
        const QJsonObject manifest = ci::manifest(file);
        QCOMPARE(manifest.value(QStringLiteral("id")).toString(), p.id);
        QCOMPARE(manifest.value(QStringLiteral("ciVersion")).toInt(), 3);
        QCOMPARE(manifest.value(QStringLiteral("level")).toString(), QStringLiteral("customer"));
        QVERIFY(ci::manifest(dir.filePath(QStringLiteral("fehlt.vci"))).isEmpty());
        QVERIFY(!ci::loadFromBytes("kein zip", &error) && !error.isEmpty());
    }

    void ciCascadeMerge()
    {
        ci::Package customer = ciCustomer();
        customer.foreignColors = false;
        ci::Package project = ci::Package::create(QStringLiteral("Herbstkampagne"), ci::Level::Project);
        project.parent = ci::ParentRef{customer.id, customer.name, QString()};
        project.elements << ci::Element::makeColor(QStringLiteral("Hausblau"), Color(0x10, 0x40, 0x90)) // übersteuert (frei)
                         << ci::Element::makeColor(QStringLiteral("Herbstorange"), Color(0xe2, 0x74, 0x0c)) // ergänzt
                         << ci::Element::makeColor(QStringLiteral("Hausrot"), Color(0xff, 0, 0)); // gesperrt: verboten
        ci::Package publication = ci::Package::create(QStringLiteral("Flyer"), ci::Level::Publication);
        publication.parent = ci::ParentRef{project.id, project.name, QString()};
        publication.elements << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Titel"), CharFormat(QStringLiteral("Andere"), 40), {}, {}})
                             << ci::Element::makeColor(QStringLiteral("Herbstorange"), Color(0xf0, 0x80, 0x10), true);
        const ci::Resolved r = ci::merge({customer, project, publication});
        QVERIFY(r.ok());
        QVERIFY(!r.foreignColors); // ein Verbot oben gilt für alle darunter
        QVERIFY(r.foreignFonts);
        // Ergänzen und Übersteuern mit Herkunft
        const ci::ResolvedElement* blau = r.find(ci::Kind::Color, QStringLiteral("Hausblau"));
        QVERIFY(blau);
        QCOMPARE(blau->element.color(), Color(0x10, 0x40, 0x90));
        QCOMPARE(blau->origin.name, QStringLiteral("Herbstkampagne"));
        QCOMPARE(blau->overridden.size(), 1);
        QCOMPARE(blau->overridden.first().level, ci::Level::Customer);
        QVERIFY(blau->originText().contains(QStringLiteral("übersteuert Kunde")));
        const ci::ResolvedElement* orange = r.find(ci::Kind::Color, QStringLiteral("Herbstorange"));
        QCOMPARE(orange->element.color(), Color(0xf0, 0x80, 0x10));
        QCOMPARE(orange->origin.level, ci::Level::Publication);
        QVERIFY(orange->element.locked);
        // Sperre oben gewinnt immer, die Übersteuerung wird als Konflikt gemeldet
        const ci::ResolvedElement* rot = r.find(ci::Kind::Color, QStringLiteral("Hausrot"));
        QCOMPARE(rot->element.color(), Color(0xc8, 0x10, 0x2e));
        QCOMPARE(rot->origin.level, ci::Level::Customer);
        QCOMPARE(rot->originText(), QStringLiteral("Kunde Rösterei Talwind, gesperrt"));
        const ci::ResolvedElement* titel = r.find(ci::Kind::Paragraph, QStringLiteral("Titel"));
        QCOMPARE(titel->element.paragraphStyle().chars.family, QStringLiteral("Testschrift Sans"));
        QCOMPARE(r.conflicts.size(), 2);
        QCOMPARE(r.conflicts[0].name, QStringLiteral("Hausrot"));
        QCOMPARE(r.conflicts[0].refused.name, QStringLiteral("Herbstkampagne"));
        QCOMPARE(r.conflicts[1].name, QStringLiteral("Titel"));
        QCOMPARE(r.conflicts[1].lockedAt.level, ci::Level::Customer);
        // Kette über einen Lader
        const QHash<QString, ci::Package> byId{{customer.id, customer}, {project.id, project}};
        const ci::Resolved chain = ci::resolve(publication, [&](const ci::ParentRef& ref, const ci::Package&, QString*) -> std::optional<ci::Package> {
            if (byId.contains(ref.id))
                return byId.value(ref.id);
            return std::nullopt;
        });
        QVERIFY2(chain.ok(), qPrintable(chain.error));
        QCOMPARE(chain.chain.size(), 3);
        QCOMPARE(chain.chain.first().name, QStringLiteral("Rösterei Talwind"));
        QCOMPARE(chain.elements.size(), r.elements.size());
        // Änderungen zwischen zwei Ständen
        ci::Package customer2 = customer;
        customer2.put(ci::Element::makeColor(QStringLiteral("Hausgrün"), Color(0, 0x80, 0x40)));
        customer2.remove(ci::Kind::Variable, QStringLiteral("Impressum"));
        customer2.find(ci::Kind::Color, QStringLiteral("Hausrot"))->value[QStringLiteral("color")] = QStringLiteral("#b00020");
        const QList<ci::Change> changes = ci::diff(ci::merge({customer}).elements, ci::merge({customer2}).elements);
        QCOMPARE(changes.size(), 3);
        QCOMPARE(changes[0].type, ci::Change::Type::Changed);
        QCOMPARE(changes[0].name, QStringLiteral("Hausrot"));
        QVERIFY(changes[0].text().contains(QStringLiteral("#c8102e")) && changes[0].text().contains(QStringLiteral("#b00020")));
        QCOMPARE(changes[1].type, ci::Change::Type::Added);
        QCOMPARE(changes[2].type, ci::Change::Type::Removed);
        QCOMPARE(changes[2].text(), QStringLiteral("Entfernt: Textvariable «Impressum»"));
    }

    void ciCascadeCycleAndMissingParent()
    {
        ci::Package a = ci::Package::create(QStringLiteral("A"), ci::Level::Project);
        ci::Package b = ci::Package::create(QStringLiteral("B"), ci::Level::Customer);
        a.parent = ci::ParentRef{b.id, b.name, QString()};
        b.parent = ci::ParentRef{a.id, a.name, QString()};
        a.elements << ci::Element::makeColor(QStringLiteral("Rot"), Color(255, 0, 0));
        b.elements << ci::Element::makeColor(QStringLiteral("Blau"), Color(0, 0, 255));
        const QHash<QString, ci::Package> byId{{a.id, a}, {b.id, b}};
        auto loader = [&](const ci::ParentRef& ref, const ci::Package&, QString* error) -> std::optional<ci::Package> {
            if (byId.contains(ref.id))
                return byId.value(ref.id);
            *error = QStringLiteral("gibt es nicht");
            return std::nullopt;
        };
        const ci::Resolved cycle = ci::resolve(a, loader);
        QVERIFY(!cycle.ok());
        QVERIFY2(cycle.error.contains(QStringLiteral("Zyklus")), qPrintable(cycle.error));
        QVERIFY(cycle.error.contains(QStringLiteral("A")) && cycle.error.contains(QStringLiteral("B")));
        QCOMPARE(cycle.chain.size(), 2); // bis zum Zyklus geladen
        // Fehlender Elter: sauber gemeldet, das eigene Paket bleibt verwendbar
        ci::Package orphan = ci::Package::create(QStringLiteral("Waise"), ci::Level::Publication);
        orphan.parent = ci::ParentRef{QStringLiteral("unbekannt"), QStringLiteral("Verschollen"), QStringLiteral("weg/verschollen.vci")};
        orphan.elements << ci::Element::makeColor(QStringLiteral("Grün"), Color(0, 255, 0));
        const ci::Resolved missing = ci::resolve(orphan, loader);
        QVERIFY(!missing.ok());
        QVERIFY2(missing.error.contains(QStringLiteral("«Verschollen»")) && missing.error.contains(QStringLiteral("nicht gefunden")),
                 qPrintable(missing.error));
        QCOMPARE(missing.chain.size(), 1);
        QVERIFY(missing.find(ci::Kind::Color, QStringLiteral("Grün")));
        // Über Dateien: relativer Pfad, sonst der Dateiname im globalen Ordner
        QTemporaryDir dir;
        QDir().mkpath(dir.filePath(QStringLiteral("global")));
        ci::Package customer = ciCustomer();
        QVERIFY(ci::save(customer, dir.filePath(QStringLiteral("global/talwind.vci"))));
        ci::Package project = ci::Package::create(QStringLiteral("Projekt"), ci::Level::Project);
        project.parent = ci::ParentRef{customer.id, customer.name, QStringLiteral("../anderswo/talwind.vci")};
        QVERIFY(ci::save(project, dir.filePath(QStringLiteral("projekt/projekt.vci"))) == false); // Ordner fehlt
        QDir().mkpath(dir.filePath(QStringLiteral("projekt")));
        QVERIFY(ci::save(project, dir.filePath(QStringLiteral("projekt/projekt.vci"))));
        const ci::Resolved viaGlobal = ci::resolveFile(dir.filePath(QStringLiteral("projekt/projekt.vci")), {dir.filePath(QStringLiteral("global"))}, {});
        QVERIFY2(viaGlobal.ok(), qPrintable(viaGlobal.error));
        QCOMPARE(viaGlobal.chain.size(), 2);
        const ci::Resolved without = ci::resolveFile(dir.filePath(QStringLiteral("projekt/projekt.vci")), {}, {});
        QVERIFY(!without.ok());
        // Nach Kennung, wenn der Name im globalen Ordner ein anderer ist
        QVERIFY(QFile::rename(dir.filePath(QStringLiteral("global/talwind.vci")), dir.filePath(QStringLiteral("global/umbenannt.vci"))));
        QVERIFY(ci::resolveFile(dir.filePath(QStringLiteral("projekt/projekt.vci")), {dir.filePath(QStringLiteral("global"))}, {}).ok());
    }

    void ciSignatureVerification()
    {
        const ed25519::KeyPair intake = ed25519::fromSeed(QByteArray(32, 'i'));
        const ed25519::KeyPair stranger = ed25519::fromSeed(QByteArray(32, 's'));
        ci::Package p = ciCustomer();
        const QByteArray signedBytes = ci::saveToBytes(p, intake.secretKey, QStringLiteral("Intake Talwind"));
        QVERIFY(ciZipEntries(signedBytes).contains(QStringLiteral("signature.json")));
        // Der private Schlüssel kommt nie ins Paket
        for (const QByteArray& entry : ciZipEntries(signedBytes))
            QVERIFY(!entry.contains(intake.secretKey.left(32).toBase64()) && !entry.contains(intake.secretKey.toBase64()));
        QString error;
        std::optional<ci::Package> ok = ci::loadFromBytes(signedBytes, &error);
        QVERIFY(ok);
        QCOMPARE(ok->signatureState, ci::SignatureState::Valid);
        QCOMPARE(ok->signature.publicKey, intake.publicKey);
        QCOMPARE(ok->signature.signer, QStringLiteral("Intake Talwind"));
        // Gültig: mit bekanntem Schlüssel vertrauenswürdig, sonst «unbekannt»
        ci::Trust trust;
        QVERIFY(ci::accept(*ok, ci::TrustPolicy{{intake.publicKey}, true}, {}, &trust));
        QCOMPARE(trust, ci::Trust::Trusted);
        QVERIFY(ci::accept(*ok, ci::TrustPolicy{}, {}, &trust)); // ohne Richtlinie erlaubt
        QCOMPARE(trust, ci::Trust::UnknownKey);
        QVERIFY(!ci::accept(*ok, ci::TrustPolicy{{stranger.publicKey}, true}, {}, &trust, &error));
        QVERIFY2(error.contains(QStringLiteral("unbekannten Schlüssel")), qPrintable(error));
        // Verändert: immer abgelehnt (auch ohne Richtlinie), ob Farbwert oder Bild
        QMap<QString, QByteArray> entries = ciZipEntries(signedBytes);
        QByteArray json = entries.value(QStringLiteral("ci.json"));
        QVERIFY(json.contains("#c8102e"));
        json.replace("#c8102e", "#00ff00");
        entries.insert(QStringLiteral("ci.json"), json);
        std::optional<ci::Package> tampered = ci::loadFromBytes(ciZip(entries), &error);
        QVERIFY(tampered);
        QCOMPARE(tampered->signatureState, ci::SignatureState::Tampered);
        QVERIFY(!ci::accept(*tampered, ci::TrustPolicy{}, {}, &trust, &error));
        QCOMPARE(trust, ci::Trust::Tampered);
        QVERIFY2(error.contains(QStringLiteral("verändert")), qPrintable(error));
        QVERIFY(!ci::accept(*tampered, ci::TrustPolicy{{intake.publicKey}, false}, {}, nullptr, nullptr));
        QMap<QString, QByteArray> extra = ciZipEntries(signedBytes);
        extra.insert(QStringLiteral("images/zusatz.png"), QByteArray("x"));
        QCOMPARE(ci::loadFromBytes(ciZip(extra))->signatureState, ci::SignatureState::Tampered);
        // Unsigniert: erlaubt, ausser die Richtlinie verlangt Signaturen
        ci::Package plain = ciCustomer();
        const std::optional<ci::Package> unsignedPkg = ci::loadFromBytes(ci::saveToBytes(plain));
        QCOMPARE(unsignedPkg->signatureState, ci::SignatureState::Unsigned);
        QVERIFY(ci::accept(*unsignedPkg, ci::TrustPolicy{{intake.publicKey}, false}, {}));
        QVERIFY(!ci::accept(*unsignedPkg, ci::TrustPolicy{{intake.publicKey}, true}, {}, nullptr, &error));
        QVERIFY2(error.contains(QStringLiteral("nicht signiert")), qPrintable(error));
        // Schlüsseldatei
        QTemporaryDir dir;
        const QString keyFile = dir.filePath(QStringLiteral("intake.vcikey"));
        QVERIFY(ci::saveKeyFile(ci::KeyFile{intake.publicKey, intake.secretKey, QStringLiteral("Intake")}, keyFile));
        const std::optional<ci::KeyFile> key = ci::loadKeyFile(keyFile);
        QVERIFY(key && key->secretKey == intake.secretKey && key->signer == QStringLiteral("Intake"));
        QCOMPARE(ci::keysFromText(ci::keyToText(intake.publicKey) + QStringLiteral(" ; ") + ci::keyToText(stranger.publicKey) + QStringLiteral(",kaputt")).size(), 2);
    }

    void ciSignedChainTrust()
    {
        // Intake signiert das Kunden-CI (Schlüssel bei der IT bekannt) und vertraut darin der Agentur, die das
        // Projekt-CI signiert. Mit RequireSignedCi gilt die Kette nur so.
        const ed25519::KeyPair intake = ed25519::fromSeed(QByteArray(32, 'i'));
        const ed25519::KeyPair agency = ed25519::fromSeed(QByteArray(32, 'g'));
        const ed25519::KeyPair other = ed25519::fromSeed(QByteArray(32, 'o'));
        QTemporaryDir dir;
        ci::Package customer = ciCustomer();
        customer.trustedKeys << agency.publicKey;
        QVERIFY(ci::save(customer, dir.filePath(QStringLiteral("kunde.vci")), intake.secretKey, QStringLiteral("Intake")));
        ci::Package project = ci::Package::create(QStringLiteral("Projekt"), ci::Level::Project);
        project.parent = ci::ParentRef{customer.id, customer.name, QStringLiteral("kunde.vci")};
        QVERIFY(ci::save(project, dir.filePath(QStringLiteral("projekt.vci")), agency.secretKey, QStringLiteral("Agentur")));
        const ci::TrustPolicy strict{{intake.publicKey}, true};
        const ci::Resolved r = ci::resolveFile(dir.filePath(QStringLiteral("projekt.vci")), {}, strict);
        QVERIFY2(r.ok(), qPrintable(r.error));
        QCOMPARE(r.trust, (QList<ci::Trust>{ci::Trust::Trusted, ci::Trust::Trusted}));
        // Mit einem fremden Schlüssel signiert: abgelehnt
        QVERIFY(ci::save(project, dir.filePath(QStringLiteral("projekt.vci")), other.secretKey, QStringLiteral("Fremd")));
        const ci::Resolved refused = ci::resolveFile(dir.filePath(QStringLiteral("projekt.vci")), {}, strict);
        QVERIFY(!refused.ok());
        QVERIFY2(refused.error.contains(QStringLiteral("unbekannten Schlüssel")), qPrintable(refused.error));
        // Ohne Richtlinie: erlaubt, aber als «unbekannt» ausgewiesen
        const ci::Resolved loose = ci::resolveFile(dir.filePath(QStringLiteral("projekt.vci")), {}, ci::TrustPolicy{{intake.publicKey}, false});
        QVERIFY(loose.ok());
        QCOMPARE(loose.trust.last(), ci::Trust::UnknownKey);
    }

    void ciDocumentLinkRoundTrip()
    {
        ci::Package customer = ciCustomer();
        customer.foreignColors = false;
        customer.foreignFonts = false;
        ci::saveToBytes(customer); // Version 1 und Prüfsumme
        const ci::Resolved r = ci::merge({customer});
        const ci::Link link = ci::makeLink(r, QStringLiteral("../CI/talwind.vci"));
        QCOMPARE(link.version, 1);
        QCOMPARE(link.hash.size(), 64);
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("CI"));
            tx.modify<Page>(doc.masterPage().id(), [&link](Page& p) {
                QJsonObject o = p.options();
                o[QLatin1String(ci::DocumentKey)] = link.toJson();
                p.setOptions(o);
            });
            tx.commit();
        }
        QString error;
        const std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc), &error);
        QVERIFY2(loaded, qPrintable(error));
        const ci::Link back = ci::linkOf(*loaded);
        QCOMPARE(back.toJson(), link.toJson());
        QCOMPARE(back.path, QStringLiteral("../CI/talwind.vci"));
        QCOMPARE(back.chain.size(), 1);
        QCOMPARE(back.chain.first().version, 1);
        QString by;
        QVERIFY(back.isLocked(ci::Kind::Color, QStringLiteral("Hausrot"), &by));
        QCOMPARE(by, QStringLiteral("Rösterei Talwind"));
        QVERIFY(!back.isLocked(ci::Kind::Color, QStringLiteral("Hausblau")));
        QVERIFY(back.allowsColor(Color(0xc8, 0x10, 0x2e, 128))); // Deckkraft zählt nicht
        QVERIFY(!back.allowsColor(Color(0, 255, 0)));
        QCOMPARE(back.fonts(), (QStringList{QStringLiteral("Testschrift Sans"), QStringLiteral("Testschrift Serif")}));
        QVERIFY(back.allowsFont(QStringLiteral("Testschrift Sans")));
        QVERIFY(!back.allowsFont(QStringLiteral("Fremdschrift")));
        QCOMPARE(back.pageSetup()->element.name, QStringLiteral("Seite"));
        QVERIFY(!back.differsFrom(r));
        // Textvariable aus dem CI im Text
        QCOMPARE(loaded->variableValue(1, QStringLiteral("ci:Impressum")), QStringLiteral("Rösterei Talwind, Musterweg 1, 9999 Beispielhausen"));
        QCOMPARE(loaded->variableValue(1, QStringLiteral("ci:Gibtsnicht")), QString());
        // Ohne CI: leer und alles erlaubt
        QVERIFY(ci::linkOf(Document()).isEmpty());
        QVERIFY(ci::linkOf(Document()).allowsColor(Color(1, 2, 3)));
    }

    void ciCheckFindsForeignValues()
    {
        ci::Package customer = ciCustomer();
        customer.foreignColors = false;
        customer.foreignFonts = false;
        const ci::Link link = ci::makeLink(ci::merge({customer}), {});
        Document doc;
        NodeId foreignRect = InvalidNodeId, okRect = InvalidNodeId, text = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Objekte"));
            auto a = makeRect(10, 10, 20, 20);
            Style s;
            s.fill = Fill::solid(Color(0, 255, 0));
            s.stroke = std::nullopt;
            a->setStyle(s);
            foreignRect = tx.insert(firstLayer(doc, 0), -1, std::move(a));
            auto b = makeRect(40, 10, 20, 20);
            s.fill = Fill::solid(Color(0x1f, 0x5f, 0xae));
            s.stroke = Color(0xc8, 0x10, 0x2e);
            b->setStyle(s);
            okRect = tx.insert(firstLayer(doc, 0), -1, std::move(b));
            auto t = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            t->setPlainText(QStringLiteral("Hallo"), CharFormat(QStringLiteral("Fremdschrift"), 12, false, false, false, Color(0xc8, 0x10, 0x2e)));
            Style ts = t->style();
            ts.fill = Fill::solid(Color(0xc8, 0x10, 0x2e));
            ts.stroke = std::nullopt;
            t->setStyle(ts);
            text = tx.insert(firstLayer(doc, 0), -1, std::move(t));
            tx.commit();
        }
        const QList<ci::Violation> found = ci::check(doc, link);
        QCOMPARE(found.size(), 2);
        QCOMPARE(found[0].object, foreignRect);
        QCOMPARE(found[0].what, ci::Violation::What::Fill);
        QCOMPARE(found[0].value, QStringLiteral("#00ff00"));
        QCOMPARE(found[0].page, 0);
        QCOMPARE(found[1].object, text);
        QCOMPARE(found[1].what, ci::Violation::What::Font);
        QCOMPARE(found[1].text(), QStringLiteral("Schrift «Fremdschrift» gehört nicht zum CI"));
        Q_UNUSED(okRect);
        // Fremde Werte erlaubt: nichts zu melden
        ci::Link open = link;
        open.foreignColors = open.foreignFonts = true;
        QVERIFY(ci::check(doc, open).isEmpty());
    }

    void ciProjectCreateAndLoad()
    {
        QTemporaryDir dir;
        ci::Package customer = ciCustomer();
        const QString customerFile = dir.filePath(QStringLiteral("global/talwind.vci"));
        QDir().mkpath(dir.filePath(QStringLiteral("global")));
        QVERIFY(ci::save(customer, customerFile));
        QString error;
        const std::optional<project::Project> p = project::create(dir.filePath(QStringLiteral("Projekte")), QStringLiteral("Herbst: 2027?"), customerFile, &error);
        QVERIFY2(p, qPrintable(error));
        QCOMPARE(p->name, QStringLiteral("Herbst: 2027?"));
        QCOMPARE(QFileInfo(p->folder).fileName(), QStringLiteral("Herbst- 2027-"));
        for (const QString& sub : {p->documentsPath(), p->imagesPath(), p->outputPath()})
            QVERIFY2(QFileInfo(sub).isDir(), qPrintable(sub));
        QVERIFY(QFileInfo::exists(p->file()));
        QCOMPARE(p->ci, QStringLiteral("CI/Herbst- 2027-.vci"));
        // project.json lesen (Datei oder Ordner)
        const std::optional<project::Project> loaded = project::load(p->folder, &error);
        QVERIFY2(loaded, qPrintable(error));
        QCOMPARE(loaded->toJson(), p->toJson());
        QCOMPARE(project::load(p->file())->name, p->name);
        // Das Projekt-CI erbt vom Kunden-CI (relativer Pfad)
        const std::optional<ci::Package> projectCi = ci::load(p->ciPath());
        QVERIFY(projectCi);
        QCOMPARE(projectCi->level, ci::Level::Project);
        QCOMPARE(projectCi->parent.id, customer.id);
        QVERIFY(QDir::isRelativePath(projectCi->parent.path));
        const ci::Resolved r = ci::resolveFile(p->ciPath(), {}, {});
        QVERIFY2(r.ok(), qPrintable(r.error));
        QCOMPARE(r.chain.size(), 2);
        QVERIFY(r.find(ci::Kind::Color, QStringLiteral("Hausrot")));
        // Dokumente im Dokumentordner
        QVERIFY(io::save(Document(), QDir(p->documentsPath()).filePath(QStringLiteral("Flyer.vek"))));
        QDir().mkpath(QDir(p->documentsPath()).filePath(QStringLiteral("Druck")));
        QVERIFY(io::save(Document(), QDir(p->documentsPath()).filePath(QStringLiteral("Druck/Karte.vek"))));
        QCOMPARE(p->documentFiles().size(), 2);
        QVERIFY(p->contains(QDir(p->documentsPath()).filePath(QStringLiteral("Flyer.vek"))));
        QVERIFY(!p->contains(customerFile));
        // Ein zweites Mal am selben Ort: abgelehnt, nichts überschrieben
        QVERIFY(!project::create(dir.filePath(QStringLiteral("Projekte")), QStringLiteral("Herbst: 2027?"), {}, &error));
        QVERIFY(!project::load(dir.filePath(QStringLiteral("global")), &error));
    }


private slots:
    // Fehler aus der Hilfe-Durchsicht (ROKA 08.12.) ---------------------------------------------------------------

    void tilesEffectOffsetInPercent()
    {
        // Kacheln: «Versatz (%)» 20 verschiebt die Kacheln um bis zu 20 % (vorher zusätzlich durch 100 geteilt: 0,2 %)
        QImage img(160, 160, QImage::Format_ARGB32);
        for (int y = 0; y < 160; ++y)
            for (int x = 0; x < 160; ++x)
                img.setPixelColor(x, y, QColor::fromHsv((x * 2 + y) % 360, 200, 220));
        const fx::Definition* def = fx::find(QStringLiteral("distort.tiles"));
        QVERIFY(def);
        const QImage still = def->apply(img, {8, 0}, {}).convertToFormat(QImage::Format_ARGB32);
        const QImage moved = def->apply(img, {8, 20}, {}).convertToFormat(QImage::Format_ARGB32);
        int differ = 0;
        for (int y = 0; y < 160; ++y)
            for (int x = 0; x < 160; ++x)
                differ += still.pixel(x, y) != moved.pixel(x, y) ? 1 : 0;
        QVERIFY2(differ > 160 * 160 / 4, qPrintable(QString::number(differ)));
    }

    void halftoneKeepsTransparency()
    {
        // Farbraster: durchsichtige Stellen bleiben durchsichtig (vorher deckend schwarze Punkte)
        QImage img(64, 64, QImage::Format_ARGB32);
        img.fill(Qt::transparent);
        for (int y = 0; y < 64; ++y)
            for (int x = 0; x < 32; ++x)
                img.setPixel(x, y, qRgb(0, 0, 0));
        const QImage h = filters::halftone(img, 8).convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < 64; y += 3)
            for (int x = 32; x < 64; x += 3)
                QVERIFY2(qAlpha(h.pixel(x, y)) == 0, qPrintable(QStringLiteral("%1,%2").arg(x).arg(y)));
        // links: Punkte in den Zellmitten, deckend und dunkel
        QCOMPARE(qAlpha(h.pixel(4, 4)), 255);
        QVERIFY(qGray(h.pixel(4, 4)) < 60);
    }

    // --- CI-Nachauftrag (ROKA 08.12.2026): Farbverweise, Kette, Prüfung nur sichtbarer Werte, Textvariable -------------
    void ciColorReferencesFollowChanges()
    {
        // Stil und Logo verweisen auf «Talwind-Rot»; der gespeicherte Wert ist veraltet, das Zusammenführen setzt ihn
        ci::Package customer = ci::Package::create(QStringLiteral("Rösterei Talwind"), ci::Level::Customer);
        customer.elements << ci::Element::makeColor(QStringLiteral("Talwind-Rot"), Color(0xb2, 0x2a, 0x2e), true);
        CharFormat titleChars(QStringLiteral("Testschrift Serif"), 36, true, false, false, Color(0, 0, 0));
        titleChars.colorStyle = QStringLiteral("Talwind-Rot");
        customer.elements << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Titel"), titleChars, {}, {}}, true);
        auto mark = makeRect(0, 0, 20, 8);
        Style s;
        s.fill = Fill::solid(Color(0, 0, 0));
        s.stroke = std::nullopt;
        mark->setStyle(s);
        mark->setFillColorStyle(QStringLiteral("Talwind-Rot"));
        customer.elements << ci::Element{ci::Kind::Logo, QStringLiteral("Hauptlogo farbig"), true,
                                         QJsonObject{{QStringLiteral("objects"), QJsonArray{serial::toJson(*mark, serial::Ids::Drop)}}}};
        auto logoFill = [](const ci::Resolved& r) {
            const QJsonObject o = r.find(ci::Kind::Logo, QStringLiteral("Hauptlogo farbig"))->element.value.value(QStringLiteral("objects")).toArray().first().toObject();
            std::unique_ptr<Node> node = serial::fromJson(o, serial::Ids::Drop);
            return node_cast<DrawObject>(node.get())->style().fill.color;
        };
        const ci::Resolved v1 = ci::merge({customer});
        QCOMPARE(v1.find(ci::Kind::Paragraph, QStringLiteral("Titel"))->element.paragraphStyle().chars.color, Color(0xb2, 0x2a, 0x2e));
        QCOMPARE(v1.find(ci::Kind::Paragraph, QStringLiteral("Titel"))->element.paragraphStyle().chars.colorStyle, QStringLiteral("Talwind-Rot"));
        QCOMPARE(logoFill(v1), Color(0xb2, 0x2a, 0x2e));
        // Version 2: nur die Farbe ändert sich, Stil und Wortmarke folgen
        customer.find(ci::Kind::Color, QStringLiteral("Talwind-Rot"))->value[QStringLiteral("color")] = QStringLiteral("#9a2226");
        const ci::Resolved v2 = ci::merge({customer});
        QCOMPARE(v2.find(ci::Kind::Paragraph, QStringLiteral("Titel"))->element.paragraphStyle().chars.color, Color(0x9a, 0x22, 0x26));
        QCOMPARE(logoFill(v2), Color(0x9a, 0x22, 0x26));
        QStringList changed;
        for (const ci::Change& c : ci::diff(v1.elements, v2.elements))
            changed << c.name;
        QCOMPARE(changed, (QStringList{QStringLiteral("Talwind-Rot"), QStringLiteral("Titel"), QStringLiteral("Hauptlogo farbig")}));
        // Im Dokument: Absatzstil mit Farbstil, Text folgt; der Verweis übersteht Speichern und den Texteditor
        StyleSheet sheet;
        sheet.colors << ColorStyle{QStringLiteral("Talwind-Rot"), Color(0xb2, 0x2a, 0x2e)};
        sheet.paragraphs << ParagraphStyle{QStringLiteral("Titel"), titleChars, {}, {}};
        QVERIFY(sheet.syncColors());
        QCOMPARE(sheet.paragraph(QStringLiteral("Titel"))->chars.color, Color(0xb2, 0x2a, 0x2e));
        QCOMPARE(StyleSheet::fromJson(sheet.toJson()).paragraph(QStringLiteral("Titel"))->chars.colorStyle, QStringLiteral("Talwind-Rot"));
        TextObject text(TextObject::Kind::Artistic);
        text.setPlainText(QStringLiteral("Herbst"), CharFormat(QStringLiteral("Testschrift Serif"), 12));
        text.applyToParagraphs([&](TextParagraph& p) { sheet.applyParagraph(p, QStringLiteral("Titel")); });
        QCOMPARE(text.paragraphs().first().runs.first().format.color, Color(0xb2, 0x2a, 0x2e));
        sheet.colors.first().color = Color(0x9a, 0x22, 0x26);
        QVERIFY(sheet.restyle(text));
        QCOMPARE(text.paragraphs().first().runs.first().format.color, Color(0x9a, 0x22, 0x26));
        QJsonObject json;
        text.writeProperties(json);
        TextObject back;
        back.readProperties(json);
        QCOMPARE(back.paragraphs().first().runs.first().format.colorStyle, QStringLiteral("Talwind-Rot"));
        CharFormat linked = back.paragraphs().first().runs.first().format;
        QCOMPARE(TextObject::fromQtFormat(TextObject::toQtFormat(linked)).colorStyle, QStringLiteral("Talwind-Rot"));
        QTextCharFormat recolored = TextObject::toQtFormat(linked);
        recolored.setForeground(QColor(0, 128, 0)); // im Text umgefärbt: der Verweis gilt nicht mehr
        QVERIFY(TextObject::fromQtFormat(recolored).colorStyle.isEmpty());
        // Umbenennen und Löschen des Farbstils führen die Verweise der Stile nach
        sheet.renameColorReferences(QStringLiteral("Talwind-Rot"), QStringLiteral("Hausrot"));
        QCOMPARE(sheet.paragraph(QStringLiteral("Titel"))->chars.colorStyle, QStringLiteral("Hausrot"));
        QVERIFY(StyleSheet::renameReferences(back, QStringLiteral("color"), QStringLiteral("Talwind-Rot"), QStringLiteral("Hausrot")));
        QCOMPARE(back.paragraphs().first().runs.first().format.colorStyle, QStringLiteral("Hausrot"));
        // Werte in Verweise: Logo aus einer Auswahl, Stil aus einem Dokument
        QJsonArray objects{serial::toJson(*makeRect(0, 0, 5, 5), serial::Ids::Drop)};
        {
            std::unique_ptr<Node> node = serial::fromJson(objects.first().toObject(), serial::Ids::Drop);
            Style red;
            red.fill = Fill::solid(Color(0xb2, 0x2a, 0x2e));
            red.stroke = Color(1, 2, 3);
            node_cast<DrawObject>(node.get())->setStyle(red);
            objects[0] = serial::toJson(*node, serial::Ids::Drop);
        }
        const QList<std::pair<QString, Color>> colors{{QStringLiteral("Talwind-Rot"), Color(0xb2, 0x2a, 0x2e)}};
        QVERIFY(ci::linkColors(objects, colors));
        QCOMPARE(objects.first().toObject().value(QStringLiteral("fillColorStyle")).toString(), QStringLiteral("Talwind-Rot"));
        QVERIFY(!objects.first().toObject().contains(QStringLiteral("strokeColorStyle")));
        CharFormat plain(QStringLiteral("X"), 10, false, false, false, Color(0xb2, 0x2a, 0x2e));
        QVERIFY(ci::linkColor(plain, colors));
        QCOMPARE(plain.colorStyle, QStringLiteral("Talwind-Rot"));
    }

    void ciChainChangesAndBaseStyle()
    {
        // Übersicht: das geänderte CI der Kette mit seiner Version, nicht nur das verknüpfte
        const QList<ci::ChainEntry> before{{QStringLiteral("k"), QStringLiteral("Rösterei Talwind"), ci::Level::Customer, 1, QStringLiteral("a")},
                                           {QStringLiteral("p"), QStringLiteral("Herbstaktion 2027"), ci::Level::Project, 2, QStringLiteral("b")}};
        QList<ci::ChainEntry> after = before;
        after[0].version = 2;
        after[0].hash = QStringLiteral("c");
        const QList<ci::ChainChange> changes = ci::chainChanges(before, after);
        QCOMPARE(changes.size(), 1);
        QCOMPARE(changes.first().text(), QStringLiteral("Rösterei Talwind (Kunde), Version 1 → 2"));
        QVERIFY(ci::chainChanges(before, before).isEmpty());
        after.removeLast();
        QCOMPARE(ci::chainChanges(before, after).size(), 2);
        // Grundstil für neuen Text: angegeben, sonst «Grundtext», sonst der erste Absatzstil
        ci::Package p = ci::Package::create(QStringLiteral("CI"), ci::Level::Customer);
        p.elements << ci::Element::makeColor(QStringLiteral("Hell"), Color(240, 240, 240))
                   << ci::Element::makeColor(QStringLiteral("Dunkel"), Color(30, 40, 50))
                   << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Titel"), CharFormat(QStringLiteral("A"), 30), {}, {}})
                   << ci::Element::makeParagraph(ParagraphStyle{QStringLiteral("Grundtext"), CharFormat(QStringLiteral("B"), 10), {}, {}});
        ci::Link link = ci::makeLink(ci::merge({p}), {});
        QCOMPARE(link.baseParagraphStyle(), QStringLiteral("Grundtext"));
        QCOMPARE(link.darkestColor(), Color(30, 40, 50));
        QCOMPARE(link.textColor(), Color(30, 40, 50)); // Grundtext ohne eigene Farbe
        p.baseStyle = QStringLiteral("Titel");
        ci::Package child = ci::Package::create(QStringLiteral("Projekt"), ci::Level::Project);
        link = ci::makeLink(ci::merge({p, child}), {});
        QCOMPARE(link.baseStyle, QStringLiteral("Titel")); // von oben geerbt
        QCOMPARE(link.baseParagraphStyle(), QStringLiteral("Titel"));
        QCOMPARE(ci::Link::fromJson(link.toJson()).baseStyle, QStringLiteral("Titel"));
        // Textvariable aus dem CI: im Text als «‹Impressum›»
        QCOMPARE(TextObject::variableLabel(QStringLiteral("ci:Impressum")), QStringLiteral("‹Impressum›"));
    }

    void ciCheckIgnoresInvisibleValues()
    {
        ci::Package customer = ci::Package::create(QStringLiteral("CI"), ci::Level::Customer);
        customer.foreignColors = false;
        customer.elements << ci::Element::makeColor(QStringLiteral("Grau"), Color(0x33, 0x33, 0x33));
        const ci::Link link = ci::makeLink(ci::merge({customer}), {});
        Document doc;
        NodeId visible = InvalidNodeId, ownColor = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Objekte"));
            Style black;
            black.fill = Fill::solid(Color(0, 0, 0));
            black.stroke = std::nullopt;
            // Text mit eigener Zeichenfarbe: die schwarze Objektfüllung sieht man nicht
            auto own = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            own->setPlainText(QStringLiteral("Grau"), CharFormat(QStringLiteral("X"), 12, false, false, false, Color(0x33, 0x33, 0x33)));
            own->setStyle(black);
            ownColor = tx.insert(firstLayer(doc, 0), -1, std::move(own));
            // Leerer Text: nichts zu sehen
            auto empty = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(50, 20));
            empty->setPlainText(QString(), CharFormat(QStringLiteral("X"), 12));
            empty->setStyle(black);
            tx.insert(firstLayer(doc, 0), -1, std::move(empty));
            // Kontur der Breite 0
            auto thin = makeRect(0, 0, 10, 10);
            Style t;
            t.fill = Fill::solid(Color(0x33, 0x33, 0x33));
            t.stroke = Color(0, 0, 0);
            t.strokeWidth = 0;
            thin->setStyle(t);
            tx.insert(firstLayer(doc, 0), -1, std::move(thin));
            // Text ohne eigene Farbe: die Füllung ist die Textfarbe
            auto plain = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            plain->setPlainText(QStringLiteral("Schwarz"), CharFormat(QStringLiteral("X"), 12));
            plain->setStyle(black);
            visible = tx.insert(firstLayer(doc, 0), -1, std::move(plain));
            tx.commit();
        }
        const QList<ci::Violation> found = ci::check(doc, link);
        QCOMPARE(found.size(), 1);
        QCOMPARE(found.first().object, visible);
        QCOMPARE(found.first().what, ci::Violation::What::Fill);
        QVERIFY(!ci::fillVisible(*doc.findAs<DrawObject>(ownColor)));
        QVERIFY(ci::fillVisible(*doc.findAs<DrawObject>(visible)));
    }

    // --- «Einfach»: Seitenleiste (ROKA 14.12.2026, Etappe B1) ---------------------------------------------------------

    // Ausgeblendet («Einfach» › Ebenen, Auge): gespeichert und geladen; ohne Angabe sichtbar (ältere Dateien)
    void hiddenObjectRoundTrip()
    {
        Document doc;
        NodeId hidden = InvalidNodeId, shown = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Objekte"));
            auto a = makeRect(0, 0, 10, 10);
            a->setHidden(true);
            hidden = tx.insert(firstLayer(doc, 0), -1, std::move(a));
            shown = tx.insert(firstLayer(doc, 0), -1, makeRect(20, 0, 10, 10));
            tx.commit();
        }
        QVERIFY(serial::toJson(*doc.find(hidden)).value(QStringLiteral("hidden")).toBool());
        QVERIFY(!serial::toJson(*doc.find(shown)).contains(QStringLiteral("hidden")));
        const std::unique_ptr<Document> back = io::loadFromBytes(io::saveToBytes(doc));
        QVERIFY(back);
        QVERIFY(back->findAs<DrawObject>(hidden)->hidden());
        QVERIFY(!back->findAs<DrawObject>(shown)->hidden());
        // Rückgängig über die Transaktion
        {
            Transaction tx(doc, QStringLiteral("Einblenden"));
            tx.modify<DrawObject>(hidden, [](DrawObject& o) { o.setHidden(false); });
            tx.commit();
        }
        QVERIFY(!doc.findAs<DrawObject>(hidden)->hidden());
        doc.undo();
        QVERIFY(doc.findAs<DrawObject>(hidden)->hidden());
    }

    // Seitengrösse einer Vorlage ohne das Dokument zu laden («Einfach» › Vorlagen: passende zuerst)
    void firstPageSizeWithoutLoading()
    {
        QTemporaryDir dir;
        Document doc(QSizeF(148, 210));
        const QString path = dir.filePath(QStringLiteral("flyer.vte"));
        QVERIFY(io::save(doc, path));
        QCOMPARE(io::firstPageSize(path), QSizeF(148, 210));
        QVERIFY(!io::firstPageSize(dir.filePath(QStringLiteral("fehlt.vte"))).isValid());
    }


    // --- Perspektiven B3: gleiche Abstände und Seitenmitte beim Ziehen (reine Geometrie)
    void equalSpacingGeometry()
    {
        using namespace vek::spacing;
        // Reihe A, B mit 20 mm Abstand; C rechts davon, 20,6 mm von B: rastet auf 20 mm ein
        const QRectF a(20, 100, 20, 20), b(60, 100, 20, 20);
        const QList<QRectF> others{a, b, QRectF(20, 200, 10, 10)}; // das untere liegt nicht in der Reihe
        Result r = snapMove(QRectF(100.6, 101, 20, 20), others, QSizeF(), 1.0);
        QVERIFY(r.snappedX);
        QVERIFY(!r.centerX);
        QVERIFY(std::abs(r.correction.x() + 0.6) < 1e-9);
        QCOMPARE(r.gaps.size(), 2); // C–B und B–A
        for (const Gap& g : r.gaps) {
            QVERIFY(std::abs(g.length - 20.0) < 1e-9);
            QVERIFY(std::abs(g.line.dy()) < 1e-12); // waagrecht
        }
        // Ausserhalb der Fangweite: nichts
        r = snapMove(QRectF(102.5, 101, 20, 20), others, QSizeF(), 1.0);
        QVERIFY(!r.snappedX && r.gaps.isEmpty());
        // Zwischen zwei Nachbarn: links und rechts gleich (A bei 20, D bei 100, C 20 breit: je 20 mm)
        const QList<QRectF> pair{a, QRectF(100, 100, 20, 20)};
        r = snapMove(QRectF(60.7, 95, 20, 20), pair, QSizeF(), 1.0);
        QVERIFY(r.snappedX);
        QVERIFY(std::abs(r.correction.x() + 0.7) < 1e-9);
        QCOMPARE(r.gaps.size(), 2);
        // Links an die Reihe anschliessen
        r = snapMove(QRectF(-20.4, 100, 20, 20), others, QSizeF(), 1.0);
        QVERIFY(r.snappedX);
        QVERIFY(std::abs(r.correction.x() - 0.4) < 1e-9);
        // Senkrecht: Spalte mit 15 mm Abstand
        const QList<QRectF> column{QRectF(50, 10, 30, 10), QRectF(50, 35, 30, 10)};
        r = snapMove(QRectF(52, 60.5, 30, 10), column, QSizeF(), 1.0);
        QVERIFY(r.snappedY && !r.snappedX);
        QVERIFY(std::abs(r.correction.y() + 0.5) < 1e-9);
        QCOMPARE(r.gaps.size(), 2);
        QVERIFY(std::abs(r.gaps.first().line.dx()) < 1e-12); // senkrecht
        // Gesperrte Richtung: kein Einrasten, aber gleiche Abstände werden gezeigt, wenn sie genau stimmen
        r = snapMove(QRectF(100, 100, 20, 20), others, QSizeF(), 1.0, false, true);
        QVERIFY(!r.snappedX);
        QCOMPARE(r.gaps.size(), 2);
        // Seitenmitte (A4): Mitte 0,8 mm daneben rastet ein, die Linie wird gezeigt
        r = snapMove(QRectF(99.2, 20, 10, 10), {}, QSizeF(210, 297), 1.0);
        QVERIFY(r.snappedX && r.centerX && !r.snappedY);
        QVERIFY(std::abs(r.correction.x() - 0.8) < 1e-9);
        QCOMPARE(r.centerLines.size(), 1);
        QCOMPARE(r.centerLines.first(), QLineF(105, 0, 105, 297));
        // Beide Mitten
        r = snapMove(QRectF(99.5, 143.9, 10, 10), {}, QSizeF(210, 297), 1.0);
        QCOMPARE(r.centerLines.size(), 2);
        // Berührende Objekte zählen nicht als Abstand
        r = snapMove(QRectF(80.3, 100, 20, 20), {a, QRectF(40, 100, 20, 20)}, QSizeF(), 1.0);
        QVERIFY(r.gaps.isEmpty());
        // Grösse ändern: rechte Kante von B auf gleichen Abstand zu C wie links zu A
        const QList<QRectF> ends{a, QRectF(110, 100, 20, 20)};
        r = snapEdges(QRectF(60, 100, 29.6, 20), Qt::RightEdge, ends, 1.0);
        QVERIFY(r.snappedX);
        QVERIFY(std::abs(r.correction.x() - 0.4) < 1e-9); // rechte Kante 90: links 20, rechts 20
        QCOMPARE(r.gaps.size(), 2);
        // Messen ohne Einrasten
        QCOMPARE(measure(QRectF(100, 100, 20, 20), others, QSizeF()).gaps.size(), 2);
        QVERIFY(measure(QRectF(100.5, 100, 20, 20), others, QSizeF()).gaps.isEmpty());
    }


private:
    // --- Auflösung mit KI erhöhen (ROKA 14.12.2026) ---------------------------------------------------------------------------

    // Vierfach «ohne KI» für die Prüfungen: jeder Eingabepunkt wird ein 4x4-Block. blur = vorher 3x3 mitteln (Umgebung wie ein
    // echtes Netz, am Kachelrand abgeschnitten); edge = Punkte am Kachelrand weiss (Randfehler wie bei einem Netz ohne Umgebung)
    static upscale::TileFunction fakeUpscaler(bool blur, bool edge = false)
    {
        return [blur, edge](const std::vector<float>& in, int w, int h, std::vector<float>& out, int& ow, int& oh, QString*) {
            ow = 4 * w;
            oh = 4 * h;
            out.assign(std::size_t(3) * ow * oh, 0.f);
            for (int c = 0; c < 3; ++c)
                for (int y = 0; y < h; ++y)
                    for (int x = 0; x < w; ++x) {
                        float v = in[std::size_t(c) * w * h + std::size_t(y) * w + x];
                        if (blur) {
                            float sum = 0;
                            int n = 0;
                            for (int dy = -1; dy <= 1; ++dy)
                                for (int dx = -1; dx <= 1; ++dx) {
                                    const int xx = x + dx, yy = y + dy;
                                    if (xx < 0 || yy < 0 || xx >= w || yy >= h)
                                        continue;
                                    sum += in[std::size_t(c) * w * h + std::size_t(yy) * w + xx];
                                    ++n;
                                }
                            v = sum / n;
                        }
                        if (edge && (x == 0 || y == 0 || x == w - 1 || y == h - 1))
                            v = 1.f;
                        for (int sy = 0; sy < 4; ++sy)
                            for (int sx = 0; sx < 4; ++sx)
                                out[std::size_t(c) * ow * oh + std::size_t(4 * y + sy) * ow + 4 * x + sx] = v;
                    }
            return true;
        };
    }

    static QImage upscaleTestPhoto(int w, int h)
    {
        QImage img(w, h, QImage::Format_RGB32);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
                img.setPixel(x, y, qRgb((x * 37 + y * 11) % 256, (x * x + 3 * y) % 256, (128 + int(100 * std::sin(x * 0.3) * std::cos(y * 0.2))) % 256));
        QPainter p(&img);
        p.setPen(QPen(Qt::black, 3));
        p.drawLine(0, h / 3, w, 2 * h / 3);
        return img;
    }

    static int maxDifference(const QImage& a, const QImage& b)
    {
        if (a.size() != b.size())
            return 999;
        const QImage x = a.convertToFormat(QImage::Format_RGB32), y = b.convertToFormat(QImage::Format_RGB32);
        int worst = 0;
        for (int r = 0; r < x.height(); ++r)
            for (int c = 0; c < x.width(); ++c) {
                const QRgb p = x.pixel(c, r), q = y.pixel(c, r);
                worst = std::max({worst, std::abs(qRed(p) - qRed(q)), std::abs(qGreen(p) - qGreen(q)), std::abs(qBlue(p) - qBlue(q))});
            }
        return worst;
    }

private slots:
    // Zahlen: wirksame Auflösung bei Grösse auf der Seite (Drehen ändert sie nicht, Strecken schon), Ziele, Zielpixel, Durchläufe
    void upscaleNumbers()
    {
        const QSize px(2000, 3008);
        const QSizeF local(100, 150);
        // auf 303 x 456 mm gezogen (Kalenderblatt)
        const QTransform scaled = QTransform::fromScale(3.03, 3.04);
        QCOMPARE(upscale::placedSize(local, scaled), QSizeF(303, 456));
        const double dpi = upscale::effectiveDpi(px, local, scaled);
        QVERIFY(qAbs(dpi - std::min(2000 / (303 / 25.4), 3008 / (456 / 25.4))) < 1e-9);
        QCOMPARE(qRound(dpi), 168);
        // gedreht: gleich; Rahmen (beschnitten) zählt nicht, nur die Grösse des ganzen Bildes
        QTransform rotated = scaled * QTransform().rotate(33) * QTransform::fromTranslate(40, 70);
        QVERIFY(qAbs(upscale::effectiveDpi(px, local, rotated) - dpi) < 1e-6);
        // ungleich gestreckt: die schlechtere Richtung
        QVERIFY(qAbs(upscale::effectiveDpi(QSize(100, 100), QSizeF(25.4, 25.4), QTransform::fromScale(1, 2)) - 50) < 1e-9);
        QCOMPARE(upscale::effectiveDpi(QSize(), local, scaled), 0.0);

        // Ziele
        QVERIFY(qAbs(upscale::factorFor(upscale::Target::Print300, dpi) - 300 / dpi) < 1e-12);
        QVERIFY(qAbs(upscale::factorFor(upscale::Target::Print400, 100) - 4.0) < 1e-12);
        QCOMPARE(upscale::factorFor(upscale::Target::Double, 1000), 2.0);
        QCOMPARE(upscale::factorFor(upscale::Target::Quadruple, 1000), 4.0);
        QCOMPARE(upscale::factorFor(upscale::Target::Print300, 20), upscale::kMaxFactor); // höchstens achtfach
        QVERIFY(upscale::factorFor(upscale::Target::Print300, 450) < 1.0);              // nichts zu tun
        const QSize target = upscale::targetSize(px, upscale::factorFor(upscale::Target::Print300, dpi));
        QCOMPARE(target, QSize(qRound(2000 * 300 / dpi), qRound(3008 * 300 / dpi)));
        QVERIFY(qAbs(upscale::effectiveDpi(target, local, scaled) - 300) < 0.2); // danach wirklich 300 dpi
        QCOMPARE(upscale::targetSize(QSize(10, 7), 2.5), QSize(25, 18));

        // Durchläufe des Modells
        QCOMPARE(upscale::passes(px, px), 0);
        QCOMPARE(upscale::passes(px, QSize(1000, 1504)), 0);
        QCOMPARE(upscale::passes(px, target), 1);
        QCOMPARE(upscale::passes(QSize(10, 10), QSize(40, 40)), 1);
        QCOMPARE(upscale::passes(QSize(10, 10), QSize(41, 40)), 2);
        QCOMPARE(upscale::workPixels(px, target), qint64(2000) * 3008);
        QCOMPARE(upscale::workPixels(QSize(10, 10), QSize(80, 80)), qint64(100 + 400));
        QCOMPARE(upscale::workPixels(px, px), qint64(0));

        // Kacheln: decken jede Seite lückenlos, die letzte endet am Rand
        for (const int length : {1, 100, 256, 257, 480, 1000, 3008}) {
            const QList<int> starts = upscale::tileStarts(length, 256, 32);
            const int tile = std::min(256, length);
            QCOMPARE(starts.first(), 0);
            QCOMPARE(starts.last() + tile, length);
            for (int i = 1; i < starts.size(); ++i) {
                QVERIFY(starts[i] > starts[i - 1]);
                QVERIFY2(starts[i - 1] + tile - starts[i] >= 32, qPrintable(QString::number(length))); // Überlappung
            }
        }
    }

    // Kacheln geben dasselbe wie ein Durchgang am Stück (Modell mit Umgebung) und zeigen keine Nähte, auch wenn das Modell am
    // Kachelrand Fehler macht; Flächenmittelung stimmt bei 1x und 4x genau
    void upscaleTilingMatchesSinglePass()
    {
        const QImage photo = upscaleTestPhoto(150, 97);
        const upscale::Tiling whole{4096, 0, 0};
        const upscale::Tiling tiles{40, 14, 3};
        for (const QSize& target : {QSize(600, 388), QSize(371, 240), QSize(150, 97), QSize(599, 301)}) {
            QString error;
            const QImage single = upscale::upscaleTiled(photo, target, fakeUpscaler(true), whole, nullptr, {}, &error);
            QVERIFY2(!single.isNull(), qPrintable(error));
            QCOMPARE(single.size(), target);
            const QImage tiled = upscale::upscaleTiled(photo, target, fakeUpscaler(true), tiles);
            QCOMPARE(tiled.size(), target);
            QVERIFY2(maxDifference(single, tiled) <= 1, qPrintable(QString::number(maxDifference(single, tiled))));
            // Randfehler des Modells: im Ganzen nur am Bildrand, in Kacheln wegen des verworfenen Rands ebenso
            const QImage singleEdge = upscale::upscaleTiled(photo, target, fakeUpscaler(false, true), whole);
            const QImage tiledEdge = upscale::upscaleTiled(photo, target, fakeUpscaler(false, true), tiles);
            QVERIFY2(maxDifference(singleEdge, tiledEdge) <= 1, qPrintable(QString::number(maxDifference(singleEdge, tiledEdge))));
        }
        // genau vierfach: jeder Punkt ein 4x4-Block; einfach: wieder das Original (Mittel gleicher Blöcke)
        const QImage four = upscale::upscaleTiled(photo, QSize(600, 388), fakeUpscaler(false), tiles);
        QCOMPARE(four.pixel(4 * 17 + 3, 4 * 9 + 1), photo.pixel(17, 9));
        QCOMPARE(four.pixel(599, 387), photo.pixel(149, 96));
        QCOMPARE(maxDifference(upscale::upscaleTiled(photo, photo.size(), fakeUpscaler(false), tiles), photo), 0);
        // zu gross für einen Durchgang, Abbruch
        QString error;
        QVERIFY(upscale::upscaleTiled(photo, QSize(601, 388), fakeUpscaler(false), tiles, nullptr, {}, &error).isNull());
        std::atomic<bool> cancel{true};
        QVERIFY(upscale::upscaleTiled(photo, QSize(300, 194), fakeUpscaler(false), tiles, &cancel, {}, &error).isNull());
        QCOMPARE(error, QStringLiteral("Abgebrochen."));
        // Fortschritt steigt bis 1
        double last = 0;
        bool rising = true;
        upscale::upscaleTiled(photo, QSize(300, 194), fakeUpscaler(false), tiles, nullptr, [&](double f) {
            rising = rising && f >= last;
            last = f;
        });
        QVERIFY(rising);
        QCOMPARE(last, 1.0);
    }

    // Genau die Zielgrösse, auch über vierfach (zwei Durchläufe); Alpha getrennt weich skaliert; 16 Bit gehen auch
    void upscaleExactTargetAndAlpha()
    {
        upscale::setTestModel(fakeUpscaler(true));
        auto reset = qScopeGuard([] { upscale::setTestModel({}); });
        QVERIFY(upscale::ready(upscale::Quality::Best));
        const QImage photo = upscaleTestPhoto(37, 23);
        for (const QSize& target : {QSize(100, 62), QSize(148, 92), QSize(290, 180), QSize(37, 23), QSize(20, 12)}) {
            QString error;
            const QImage out = upscale::upscale(photo, target, upscale::Quality::Fast, nullptr, {}, &error);
            QVERIFY2(!out.isNull(), qPrintable(error));
            QCOMPARE(out.size(), target);
            QVERIFY(!out.hasAlphaChannel());
        }
        QVERIFY(upscale::upscale(photo, QSize(37 * 17, 23 * 17), upscale::Quality::Fast).isNull()); // über sechzehnfach geht nicht
        // 16 Bit je Kanal
        const QImage deep = photo.convertToFormat(QImage::Format_RGBA64);
        QCOMPARE(upscale::upscale(deep, QSize(111, 69), upscale::Quality::Best).size(), QSize(111, 69));
        // Alpha: durchsichtiger Rand bleibt durchsichtig, die Mitte deckend; kein dunkler Saum aus dem verborgenen Schwarz
        QImage logo(40, 40, QImage::Format_ARGB32);
        logo.fill(Qt::transparent);
        {
            QPainter p(&logo);
            p.fillRect(QRect(10, 10, 20, 20), QColor(240, 200, 40));
        }
        const QImage out = upscale::upscale(logo, QSize(120, 120), upscale::Quality::Best);
        QCOMPARE(out.size(), QSize(120, 120));
        QVERIFY(out.hasAlphaChannel());
        QCOMPARE(qAlpha(out.pixel(2, 2)), 0);
        QCOMPARE(qAlpha(out.pixel(60, 60)), 255);
        QCOMPARE(QColor(out.pixel(60, 60)), QColor(240, 200, 40));
        // am Rand des Motivs (halb durchsichtig) bleibt die Farbe gelb statt nach Schwarz zu kippen
        const QRgb edge = out.pixel(30, 60);
        QVERIFY2(qAlpha(edge) > 0 && qAlpha(edge) < 255, qPrintable(QString::number(qAlpha(edge))));
        QVERIFY2(qRed(edge) > 200 && qGreen(edge) > 160, qPrintable(QColor(edge).name()));
    }

    // Alle Bilder unter einer Auflösung: wirksame Auflösung je Bild mit Transformation (gestreckt, gedreht), Rahmen ändert sie
    // nicht; Gruppen, SuperClip, Masterseite und Sprachfassungen zählen mit
    void upscaleLowResolutionImages()
    {
        Document doc;
        QImage pixels(240, 160, QImage::Format_RGB32);
        pixels.fill(QColor(90, 140, 200));
        const QString key = imagepool::addImage(pixels);
        QVERIFY(!key.isEmpty());
        // 240 px auf 25.4 mm = 240 dpi; die Transformation bestimmt die Grösse auf der Seite
        auto image = [&](const QTransform& t, bool cropped = false) {
            auto img = std::make_unique<ImageObject>(key, QSizeF(25.4, 25.4 * 160 / 240));
            img->setTransform(t);
            if (cropped) {
                QList<SubPath> frame = img->frame();
                for (SubPath& sp : frame)
                    for (CurveNode& n : sp.nodes)
                        n.point *= 0.5;
                img->setFrame(frame);
                Q_ASSERT(img->isCropped());
            }
            return img;
        };
        NodeId small = InvalidNodeId, big = InvalidNodeId, rotated = InvalidNodeId, croppedBig = InvalidNodeId, stretched = InvalidNodeId,
               inGroup = InvalidNodeId, inClip = InvalidNodeId, onMaster = InvalidNodeId, fine = InvalidNodeId;
        {
            Transaction tx(doc, QStringLiteral("Bilder"));
            const NodeId layer = firstLayer(doc, 0);
            small = tx.insert(layer, -1, image(QTransform::fromScale(0.5, 0.5)));                  // 480 dpi
            big = tx.insert(layer, -1, image(QTransform::fromScale(2, 2)));                        // 120 dpi
            rotated = tx.insert(layer, -1, image(QTransform().rotate(30).scale(1.5, 1.5)));       // 160 dpi
            croppedBig = tx.insert(layer, -1, image(QTransform::fromScale(1.2, 1.2), true));      // 200 dpi, beschnitten
            stretched = tx.insert(layer, -1, image(QTransform::fromScale(0.5, 1.0)));             // 480 / 240 -> 240 dpi
            fine = tx.insert(layer, -1, image(QTransform::fromScale(0.8, 0.8)));                  // 300 dpi: nicht darunter
            const NodeId group = tx.insert(layer, -1, std::make_unique<GroupObject>());
            inGroup = tx.insert(group, -1, image(QTransform::fromScale(3, 3)));                    // 80 dpi
            const NodeId clip = tx.insert(layer, -1, std::make_unique<SuperClipObject>());
            tx.insert(clip, -1, makeRect(0, 0, 20, 20));
            inClip = tx.insert(clip, -1, image(QTransform::fromScale(2.4, 2.4)));                 // 100 dpi
            onMaster = tx.insert(doc.masterPage().child(0)->id(), -1, image(QTransform::fromScale(4, 4))); // 60 dpi
            tx.commit();
        }
        auto ids = [](const QList<upscale::Candidate>& list) {
            QSet<NodeId> out;
            for (const upscale::Candidate& c : list)
                out.insert(c.id);
            return out;
        };
        const QList<upscale::Candidate> below300 = upscale::lowResolutionImages(doc, 300);
        QCOMPARE(ids(below300), (QSet<NodeId>{big, rotated, croppedBig, stretched, inGroup, inClip, onMaster}));
        for (const upscale::Candidate& c : below300) {
            QCOMPARE(c.key, key);
            QCOMPARE(c.pixels, QSize(240, 160));
            if (c.id == croppedBig)
                QCOMPARE(qRound(c.dpi), 200);
            if (c.id == stretched)
                QCOMPARE(qRound(c.dpi), 240);
            if (c.id == rotated)
                QCOMPARE(qRound(c.dpi), 160);
        }
        QCOMPARE(ids(upscale::lowResolutionImages(doc, 150)), (QSet<NodeId>{big, inGroup, inClip, onMaster}));
        QCOMPARE(ids(upscale::lowResolutionImages(doc, 301)).size(), 8); // jetzt auch das mit genau 300 dpi
        QVERIFY(ids(upscale::lowResolutionImages(doc, 301)).contains(fine));
        // Sprachfassung: eigene Kopien der Bilder, mit eigener Grösse
        {
            Transaction tx(doc, QStringLiteral("Sprache"));
            QVERIFY(doclang::addLanguage(tx, doc, QStringLiteral("en"), QStringLiteral("de")));
            tx.commit();
        }
        const QList<upscale::Candidate> withVariant = upscale::lowResolutionImages(doc, 300);
        QCOMPARE(withVariant.size(), 7 + 6); // Masterseite gilt für beide Sprachen und zählt einmal
        doc.setActiveLanguage(QStringLiteral("en"));
        NodeId copyOfSmall = InvalidNodeId;
        std::function<void(const Node&)> walk = [&](const Node& n) {
            if (n.sourceId() == small)
                copyOfSmall = n.id();
            for (int i = 0; i < n.childCount(); ++i)
                walk(*n.child(i));
        };
        walk(doc.page(0));
        QVERIFY(copyOfSmall != InvalidNodeId && copyOfSmall != small);
        {
            Transaction tx(doc, QStringLiteral("Grösser"));
            tx.modify<ImageObject>(copyOfSmall, [](ImageObject& o) { o.setTransform(QTransform::fromScale(3, 3)); });
            tx.commit();
        }
        QVERIFY(ids(upscale::lowResolutionImages(doc, 300)).contains(copyOfSmall));
        QVERIFY(!ids(upscale::lowResolutionImages(doc, 300)).contains(small));
    }

    // Dateiformat: JPEG bleibt JPEG (Qualität 95, mit dpi in der Datei), Alpha und verlustfreie Quellen als PNG
    void upscaleOutputFormat()
    {
        QCOMPARE(upscale::outputSuffix(QStringLiteral("jpg"), false), QStringLiteral("jpg"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("JPEG"), false), QStringLiteral("jpg"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("jpg"), true), QStringLiteral("png"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("png"), false), QStringLiteral("png"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("gif"), false), QStringLiteral("png"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("tif"), false), QStringLiteral("jpg"));
        QCOMPARE(upscale::outputSuffix(QStringLiteral("nef"), false), QStringLiteral("jpg"));
        const QImage photo = upscaleTestPhoto(300, 200);
        const QByteArray jpeg = upscale::encode(photo, QStringLiteral("jpg"), 300);
        QVERIFY(jpeg.startsWith("\xFF\xD8"));
        QImage back;
        QVERIFY(back.loadFromData(jpeg));
        QCOMPARE(qRound(back.dotsPerMeterX() * 0.0254), 300);
        QVERIFY(maxDifference(back, photo) < 60); // Qualität 95: nah am Original (scharfe Linie lässt etwas Saum)
        const QByteArray png = upscale::encode(photo, QStringLiteral("png"), 0);
        QVERIFY(png.startsWith("\x89PNG"));
        // über den Bildpool: neue Datei mit dem passenden Format
        upscale::setTestModel(fakeUpscaler(false));
        auto reset = qScopeGuard([] { upscale::setTestModel({}); });
        const QString jpegKey = imagepool::add(upscale::encode(photo, QStringLiteral("jpg"), 72));
        QCOMPARE(imagepool::suffix(jpegKey), QStringLiteral("jpg"));
        const QString bigger = upscale::process(jpegKey, QSize(600, 400), 300, upscale::Quality::Fast);
        QVERIFY(!bigger.isEmpty());
        QCOMPARE(imagepool::suffix(bigger), QStringLiteral("jpg"));
        QCOMPARE(imagepool::size(bigger), QSize(600, 400));
        QImage logo(30, 20, QImage::Format_ARGB32);
        logo.fill(QColor(200, 0, 0, 128));
        const QString pngKey = imagepool::addImage(logo);
        const QString biggerPng = upscale::process(pngKey, QSize(90, 60), 300, upscale::Quality::Fast);
        QCOMPARE(imagepool::suffix(biggerPng), QStringLiteral("png"));
        QVERIFY(imagepool::image(biggerPng).hasAlphaChannel());
        QCOMPARE(qAlpha(imagepool::image(biggerPng).pixel(45, 30)), 128);
    }

    // Mit dem echten Modell (nur wenn es im Modellordner liegt): Kacheln geben dasselbe wie ein Durchgang, ohne sichtbare Nähte.
    // VEK_UPSCALE_BENCH=1 misst zusätzlich beide Modelle (Sekunden je Megapixel).
    void upscaleRealModelTiling()
    {
        QString why;
        if (!upscale::ready(upscale::Quality::Fast, &why))
            QSKIP(qPrintable(QStringLiteral("Modell fehlt: ") + why));
        const QImage photo = upscaleTestPhoto(120, 88);
        auto real = [](upscale::Quality q) {
            const matting::Model* m = &upscale::model(q);
            return upscale::TileFunction([m](const std::vector<float>& in, int w, int h, std::vector<float>& out, int& ow, int& oh, QString* e) {
                return matting::runImageModel(*m, in, w, h, out, ow, oh, e);
            });
        };
        const QSize target(480, 352);
        QString error;
        const QImage single = upscale::upscaleTiled(photo, target, real(upscale::Quality::Fast), {4096, 0, 0}, nullptr, {}, &error);
        QVERIFY2(!single.isNull(), qPrintable(error));
        const upscale::Tiling tiling{56, 24, 6};
        const QImage tiled = upscale::upscaleTiled(photo, target, real(upscale::Quality::Fast), tiling);
        QCOMPARE(tiled.size(), target);
        // im Mittel fast gleich
        double sum = 0;
        for (int y = 0; y < target.height(); ++y)
            for (int x = 0; x < target.width(); ++x) {
                const QRgb a = single.pixel(x, y), b = tiled.pixel(x, y);
                sum += std::abs(qRed(a) - qRed(b)) + std::abs(qGreen(a) - qGreen(b)) + std::abs(qBlue(a) - qBlue(b));
            }
        const double mean = sum / (3.0 * target.width() * target.height());
        qInfo("Kacheln gegen Durchgang am Stück: mittlere Abweichung %.3f, grösste %d", mean, maxDifference(single, tiled));
        QVERIFY2(mean < 1.0, qPrintable(QString::number(mean)));
        // Nähte: an den Kachelgrenzen weicht das Bild nicht mehr ab als im Mittel
        const QList<int> xs = upscale::tileStarts(photo.width(), tiling.tile, tiling.overlap);
        for (int i = 1; i < xs.size(); ++i) {
            for (const int seam : {4 * xs[i], 4 * (xs[i - 1] + tiling.tile)}) { // Anfang und Ende der Überblendung
                double near = 0;
                int n = 0;
                for (int y = 0; y < target.height(); ++y)
                    for (int x = std::max(0, seam - 6); x < std::min(target.width(), seam + 6); ++x, ++n) {
                        const QRgb a = single.pixel(x, y), b = tiled.pixel(x, y);
                        near += (std::abs(qRed(a) - qRed(b)) + std::abs(qGreen(a) - qGreen(b)) + std::abs(qBlue(a) - qBlue(b))) / 3.0;
                    }
                QVERIFY2(near / n < 2.0, qPrintable(QStringLiteral("Naht bei %1: %2").arg(seam).arg(near / n)));
            }
        }
        // Das Modell erfindet Einzelheiten: schärfer als weiches Vergrössern
        const QImage soft = photo.scaled(target, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        QVERIFY(maxDifference(single, soft) > 10);

        // Messung (VEK_UPSCALE_BENCH=Kachelgrössen, z.B. 192,256,384; VEK_UPSCALE_FULL=fast,best: Kalenderfoto 2000 x 3008 auf
        // 303 x 456 mm mit 300 dpi)
        const auto name = [](upscale::Quality q) { return q == upscale::Quality::Fast ? "Schnell" : "Beste"; };
        for (const QString& t : qEnvironmentVariable("VEK_UPSCALE_BENCH").split(QLatin1Char(','), Qt::SkipEmptyParts))
            for (const upscale::Quality q : {upscale::Quality::Fast, upscale::Quality::Best}) {
                if (qEnvironmentVariable("VEK_UPSCALE_BENCH_ONLY") == QLatin1String(q == upscale::Quality::Fast ? "best" : "fast"))
                    continue;
                const QImage big = upscaleTestPhoto(768, 768);
                QElapsedTimer clock;
                clock.start();
                const QImage out = upscale::upscale(big, QSize(1536, 1536), q, nullptr, {}, nullptr, upscale::Tiling{t.toInt(), 32, 8});
                QVERIFY(!out.isNull());
                const double seconds = clock.elapsed() / 1000.0;
                qInfo("%s, 768 x 768, Kachel %d: %.1f s = %.2f s je Megapixel", name(q), t.toInt(), seconds, seconds / (768 * 768 / 1e6));
            }
        for (const QString& which : qEnvironmentVariable("VEK_UPSCALE_FULL").split(QLatin1Char(','), Qt::SkipEmptyParts)) {
            const upscale::Quality q = which == QLatin1String("best") ? upscale::Quality::Best : upscale::Quality::Fast;
            const QImage calendar = upscaleTestPhoto(2000, 3008);
            const double dpi = upscale::effectiveDpi(calendar.size(), QSizeF(303, 456), QTransform());
            const QSize target = upscale::targetSize(calendar.size(), upscale::factorFor(upscale::Target::Print300, dpi));
            QElapsedTimer clock;
            clock.start();
            const QImage out = upscale::upscale(calendar, target, q);
            QCOMPARE(out.size(), target);
            const double seconds = clock.elapsed() / 1000.0;
            qInfo("%s, Kalenderfoto 2000 x 3008 (%.0f dpi) -> %d x %d: %.1f s = %.2f s je Megapixel Eingabe", name(q), dpi, target.width(),
                  target.height(), seconds, seconds / 6.016);
        }
    }

    // --- KI auf der Grafikkarte (AiDevice.h, ROKA 14.12.2026) ---

    // Wahl des Rechenwegs (rein): «Automatisch» nimmt die eigenständige Karte mit dem meisten Speicher, eine genannte Karte
    // sich selbst; die Bedürfnisse des Modells (Speicher, Grafik im Prozessor) entscheiden, ob sie überhaupt darf; gescheiterte
    // Versuche fallen weg; der Prozessor kommt immer zuletzt
    void aiDevicePlan()
    {
        using aidevice::Attempt;
        using aidevice::Provider;
        aidevice::Adapter nvidia{QStringLiteral("NVIDIA Quadro P620"), 0x10de, 0x1cb6, 1962, true, 0, {Provider::DirectML, Provider::WebGpu}};
        aidevice::Adapter intel{QStringLiteral("Intel(R) UHD Graphics 630"), 0x8086, 0x9bc5, 128, false, 1, {Provider::DirectML, Provider::WebGpu}};
        aidevice::Adapter amd{QStringLiteral("AMD Radeon RX 7600"), 0x1002, 0x7480, 8176, true, 2, {Provider::WebGpu}};
        QCOMPARE(nvidia.key(), QStringLiteral("10de:1cb6:0"));
        QCOMPARE(nvidia.label(), QStringLiteral("NVIDIA Quadro P620 (2 GB)"));
        QCOMPARE(intel.label(), QStringLiteral("Intel(R) UHD Graphics 630 (im Prozessor)"));
        const QList<aidevice::Adapter> all{nvidia, intel, amd};
        const Attempt cpu;
        // Automatisch: eigenständig vor integriert, dann der grössere Speicher
        QCOMPARE(aidevice::automaticAdapter(all), 2);
        QCOMPARE(aidevice::automaticAdapter({nvidia, intel}), 0);
        QCOMPARE(aidevice::automaticAdapter({intel}), 0);
        QCOMPARE(aidevice::automaticAdapter({}), -1);
        const aidevice::Needs any;
        QCOMPARE(aidevice::plan(all, QStringLiteral("auto"), any), (QList<Attempt>{{Provider::WebGpu, 2}, cpu}));
        QCOMPARE(aidevice::plan({nvidia, intel}, QStringLiteral("auto"), any),
                 (QList<Attempt>{{Provider::DirectML, 0}, {Provider::WebGpu, 0}, cpu}));
        // Aus: nur der Prozessor; ohne Karte ebenso
        QCOMPARE(aidevice::plan(all, QStringLiteral("cpu"), any), (QList<Attempt>{cpu}));
        QCOMPARE(aidevice::plan({}, QStringLiteral("auto"), any), (QList<Attempt>{cpu}));
        // genannte Karte; fehlt sie (anderer Rechner, Karte ausgebaut), wie Automatisch
        QCOMPARE(aidevice::plan(all, nvidia.key(), any), (QList<Attempt>{{Provider::DirectML, 0}, {Provider::WebGpu, 0}, cpu}));
        QCOMPARE(aidevice::plan(all, QStringLiteral("10de:2484:7"), any), (QList<Attempt>{{Provider::WebGpu, 2}, cpu}));
        // Bedürfnisse: zu wenig Speicher (BiRefNet ab 4 GB) -> gleich der Prozessor; Grafik im Prozessor nur, wenn das Modell
        // dafür taugt (Hochrechnen); quantisierte Modelle nie
        aidevice::Needs big;
        big.minMemoryMB = 4096;
        QCOMPARE(aidevice::plan(all, nvidia.key(), big), (QList<Attempt>{cpu}));
        QCOMPARE(aidevice::plan(all, QStringLiteral("auto"), big), (QList<Attempt>{{Provider::WebGpu, 2}, cpu}));
        aidevice::Needs tiles;
        tiles.integrated = true;
        QCOMPARE(aidevice::plan(all, intel.key(), any), (QList<Attempt>{cpu}));
        QCOMPARE(aidevice::plan(all, intel.key(), tiles), (QList<Attempt>{{Provider::DirectML, 1}, {Provider::WebGpu, 1}, cpu}));
        QCOMPARE(aidevice::plan({intel}, QStringLiteral("auto"), tiles), (QList<Attempt>{{Provider::DirectML, 0}, {Provider::WebGpu, 0}, cpu}));
        aidevice::Needs never;
        never.gpu = false;
        QCOMPARE(aidevice::plan(all, nvidia.key(), never), (QList<Attempt>{cpu}));
        // unbekannter Speicher (manche Rechenwege melden ihn nicht): versuchen, der Rückfall fängt es auf
        aidevice::Adapter unknown = amd;
        unknown.memoryMB = 0;
        QCOMPARE(aidevice::plan({unknown}, QStringLiteral("auto"), big), (QList<Attempt>{{Provider::WebGpu, 0}, cpu}));
        // Rückfall: gescheiterte Versuche fallen weg, der nächste Rechenweg derselben Karte kommt dran
        const auto dmlFailed = [](const Attempt& a) { return a.provider == Provider::DirectML; };
        QCOMPARE(aidevice::plan(all, nvidia.key(), any, dmlFailed), (QList<Attempt>{{Provider::WebGpu, 0}, cpu}));
        QCOMPARE(aidevice::plan(all, nvidia.key(), any, [](const Attempt&) { return true; }), (QList<Attempt>{cpu}));
        // Kennungen und Namen der Versuche
        QCOMPARE(aidevice::attemptKey(all, {Provider::DirectML, 0}), QStringLiteral("10de:1cb6:0/dml"));
        QCOMPARE(aidevice::attemptKey(all, {Provider::WebGpu, 2}), QStringLiteral("1002:7480:2/webgpu"));
        QCOMPARE(aidevice::attemptKey(all, cpu), QStringLiteral("cpu"));
        QCOMPARE(aidevice::attemptLabel(all, {Provider::DirectML, 0}), QStringLiteral("NVIDIA Quadro P620 (DirectML)"));
        QCOMPARE(aidevice::attemptLabel(all, cpu), QStringLiteral("Prozessor"));
        // Rechenwege je System, der Prozessor nie in der Liste
#if defined(Q_OS_WIN)
        QCOMPARE(aidevice::platformProviders(), (QList<Provider>{Provider::DirectML, Provider::WebGpu}));
#elif defined(Q_OS_MACOS)
        QVERIFY(aidevice::platformProviders().isEmpty());
#else
        QCOMPARE(aidevice::platformProviders(), (QList<Provider>{Provider::WebGpu, Provider::Cuda}));
#endif
        // Bedürfnisse der Modelle (gemessen): Tiefenmodell nie, Freistellen erst ab 4 GB, Hochrechnen auch im Prozessor
        QVERIFY(!matting::depthModel().needs.gpu);
        QCOMPARE(matting::defaultModel().needs.minMemoryMB, qint64(4096));
        QVERIFY(matting::upscaleModel().needs.integrated && matting::upscaleFastModel().needs.integrated);
        QVERIFY(!matting::styleEncoderModel().needs.integrated);
    }

    // Einstellung und Gedächtnis der Rückfälle: die erste Einstellung beim Start lässt Gemerktes stehen, eine neue Wahl vergisst
    // es (die Karte darf es wieder versuchen) und verwirft die geladenen Sitzungen; das Gedächtnis gilt je Fassung von ONNX Runtime
    void aiDeviceFailureMemory()
    {
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorTest")); // sonst kein QSettings
        const QByteArray env = qgetenv("VEK_AI_DEVICE");
        qunsetenv("VEK_AI_DEVICE");
        auto restore = qScopeGuard([env] {
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::forgetFailures();
            if (!env.isEmpty())
                qputenv("VEK_AI_DEVICE", env);
        });
        aidevice::setPreference(QStringLiteral("auto"));
        aidevice::forgetFailures();
        QVERIFY(!aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4")));
        aidevice::markFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4"), QStringLiteral("OOM"));
        QVERIFY(aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4")));
        QVERIFY(!aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/webgpu"), QStringLiteral("1.24.4")));
        QVERIFY(!aidevice::hasFailed(QStringLiteral("other.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4")));
        // neue Fassung von ONNX Runtime: wieder versuchen
        QVERIFY(!aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.25.0")));
        // gleiche Wahl: nichts passiert; andere Wahl: neue Generation, Gedächtnis leer
        const int before = aidevice::generation();
        aidevice::setPreference(QStringLiteral("auto"));
        QCOMPARE(aidevice::generation(), before);
        QVERIFY(aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4")));
        aidevice::setPreference(QStringLiteral("cpu"));
        QCOMPARE(aidevice::preference(), QStringLiteral("cpu"));
        QCOMPARE(aidevice::generation(), before + 1);
        QVERIFY(!aidevice::hasFailed(QStringLiteral("model.onnx"), QStringLiteral("10de:1cb6:0/dml"), QStringLiteral("1.24.4")));
        // leer = Automatisch; die Umgebungsvariable hat Vorrang (Tests, Messungen)
        aidevice::setPreference(QString());
        QCOMPARE(aidevice::preference(), QStringLiteral("auto"));
        qputenv("VEK_AI_DEVICE", "cpu");
        QCOMPARE(aidevice::preference(), QStringLiteral("cpu"));
        qunsetenv("VEK_AI_DEVICE");
        // Meldung: an den Empfänger, ohne Empfänger ins Protokoll
        QStringList messages;
        aidevice::setNoticeHandler([&messages](const QString& m) { messages << m; });
        aidevice::notice(QStringLiteral("Test"));
        aidevice::setNoticeHandler({});
        QCOMPARE(messages, QStringList{QStringLiteral("Test")});
    }

    // Erste Zeitschätzung auf dem Prozessor (Aufnahme-Box ohne Grafikkarte, 25.12.2026): die Referenz stammt von 8 Kernen, ein
    // Rechner mit weniger Fäden braucht entsprechend länger; mehr Fäden machen die Schätzung nicht kürzer; Karten bleiben
    void upscaleCpuEstimateScalesWithThreads()
    {
        QCOMPARE(upscale::cpuThreadFactor(8), 1.0);
        QCOMPARE(upscale::cpuThreadFactor(16), 1.0);
        QCOMPARE(upscale::cpuThreadFactor(4), 2.0);
        QCOMPARE(upscale::cpuThreadFactor(2), 4.0);
        for (const upscale::Quality q : {upscale::Quality::Fast, upscale::Quality::Best}) {
            const double eight = upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Cpu, 8);
            QCOMPARE(upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Cpu, 2), eight * 4.0);
            QCOMPARE(upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Cpu, 32), eight);
            QCOMPARE(upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Discrete, 2),
                     upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Discrete, 16));
        }
    }

    // Hochrechnen je Rechenweg: Vorgabe der Qualität (mit Grafikkarte «Beste Qualität», ohne «Schnell»), Kacheln nach
    // Grafikspeicher, Richtwerte der Zeit; Kachelgrösse 0 heisst automatisch (wie 256 auf dem Prozessor)
    void upscaleDeviceDefaults()
    {
        QCOMPARE(upscale::defaultQuality(upscale::DeviceKind::Cpu), upscale::Quality::Fast);
        QCOMPARE(upscale::defaultQuality(upscale::DeviceKind::Discrete), upscale::Quality::Best);
        QCOMPARE(upscale::defaultQuality(upscale::DeviceKind::Integrated), upscale::Quality::Fast);
        QCOMPARE(upscale::automaticTiling(upscale::DeviceKind::Cpu, 0).tile, 256);
        QCOMPARE(upscale::automaticTiling(upscale::DeviceKind::Discrete, 2048).tile, 256); // Quadro P620: 384 ist schon langsamer
        QCOMPARE(upscale::automaticTiling(upscale::DeviceKind::Discrete, 6144).tile, 384);
        QCOMPARE(upscale::automaticTiling(upscale::DeviceKind::Discrete, 12288).tile, 512);
        QCOMPARE(upscale::automaticTiling(upscale::DeviceKind::Integrated, 128).tile, 256);
        for (const upscale::Quality q : {upscale::Quality::Fast, upscale::Quality::Best}) {
            const double cpu = upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Cpu);
            QVERIFY(upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Discrete) < cpu);
            QVERIFY(upscale::referenceSecondsPerMegapixel(q, upscale::DeviceKind::Integrated) < cpu);
            QCOMPARE(upscale::referenceSecondsPerMegapixel(q), cpu);
        }
        QCOMPARE(upscale::Tiling().tile, 0);
        const QImage photo = upscaleTestPhoto(300, 280);
        const QImage automatic = upscale::upscaleTiled(photo, QSize(900, 840), fakeUpscaler(true), upscale::Tiling{});
        const QImage explicitTiles = upscale::upscaleTiled(photo, QSize(900, 840), fakeUpscaler(true), upscale::Tiling{256, 32, 8});
        QCOMPARE(maxDifference(automatic, explicitTiles), 0);
        // mit Prüfmodell und ohne Grafikkarte: Prozessor
        upscale::setTestModel(fakeUpscaler(false));
        auto reset = qScopeGuard([] { upscale::setTestModel({}); });
        QCOMPARE(upscale::deviceKind(upscale::Quality::Best), upscale::DeviceKind::Cpu);
        QCOMPARE(upscale::deviceKey(upscale::Quality::Best), QStringLiteral("cpu"));
        qputenv("VEK_AI_DEVICE", "cpu");
        QCOMPARE(upscale::defaultQuality(), upscale::Quality::Fast);
        QCOMPARE(matting::deviceFor(matting::upscaleModel()).provider, aidevice::Provider::Cpu);
        qunsetenv("VEK_AI_DEVICE");
    }

private:
    // Karte, die «Automatisch» nimmt; leer ohne
    static QString firstGpuKey()
    {
        const QList<aidevice::Adapter> cards = matting::adapters();
        const int best = aidevice::automaticAdapter(cards);
        return best >= 0 ? cards[best].key() : QString();
    }

    // Ein Bild mit beiden Rechenwegen: dieselbe Rechnung auf der Karte (key) und auf dem Prozessor
    static std::pair<QImage, QImage> gpuAndCpu(const QString& key, const std::function<QImage()>& compute)
    {
        aidevice::setPreference(key);
        const QImage gpu = compute();
        aidevice::setPreference(QStringLiteral("cpu"));
        const QImage cpu = compute();
        return {gpu, cpu};
    }

    static double meanDifference(const QImage& a, const QImage& b)
    {
        if (a.size() != b.size() || a.isNull())
            return 999;
        const QImage x = a.convertToFormat(QImage::Format_RGB32), y = b.convertToFormat(QImage::Format_RGB32);
        double sum = 0;
        for (int r = 0; r < x.height(); ++r)
            for (int c = 0; c < x.width(); ++c) {
                const QRgb p = x.pixel(c, r), q = y.pixel(c, r);
                sum += std::abs(qRed(p) - qRed(q)) + std::abs(qGreen(p) - qGreen(q)) + std::abs(qBlue(p) - qBlue(q));
            }
        return sum / (3.0 * x.width() * x.height());
    }

private slots:
    // Mit Grafikkarte und Modell: die Karte rechnet dasselbe wie der Prozessor (Hochrechnen mit Kacheln: keine Nähte, kaum
    // Abweichung). Ohne Karte oder Modell übersprungen.
    void aiGpuMatchesCpu()
    {
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorTest"));
        if (!qgetenv("VEK_AI_DEVICE").isEmpty())
            QSKIP("VEK_AI_DEVICE gesetzt");
        if (!upscale::ready(upscale::Quality::Fast))
            QSKIP("Modell zum Hochrechnen fehlt");
        const QString key = firstGpuKey();
        if (key.isEmpty())
            QSKIP("keine Grafikkarte für die KI-Modelle (DirectML/WebGPU/CUDA)");
        aidevice::forgetFailures();
        auto restore = qScopeGuard([] {
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::forgetFailures();
        });
        for (const upscale::Quality q : {upscale::Quality::Fast, upscale::Quality::Best}) {
            if (!upscale::ready(q))
                continue;
            // x4plus kleiner (Software-Vulkan unter Linux braucht dafür Minuten); mehrere Kacheln auch beim kleinen Bild
            const QImage photo = q == upscale::Quality::Fast ? upscaleTestPhoto(200, 150) : upscaleTestPhoto(120, 72);
            QString device;
            const auto [gpu, cpu] = gpuAndCpu(key, [&] {
                const upscale::Tiling small{q == upscale::Quality::Fast ? 96 : 72, 24, 6};
                QString error;
                const QImage out = upscale::upscale(photo, photo.size() * 3.5, q, nullptr, {}, &error, small);
                if (device.isEmpty())
                    device = matting::deviceFor(upscale::model(q)).label;
                return out;
            });
            QVERIFY(!gpu.isNull() && !cpu.isNull());
            const double mean = meanDifference(gpu, cpu);
            const int worst = maxDifference(gpu, cpu);
            qInfo("%s auf %s gegen Prozessor: mittlere Abweichung %.3f, grösste %d", qPrintable(upscale::model(q).name), qPrintable(device), mean, worst);
            QVERIFY2(mean < 0.5 && worst <= 4, qPrintable(QStringLiteral("%1 / %2").arg(mean).arg(worst)));
        }
    }

    // Scheitert die Karte (vorgetäuscht beim ersten Rechnen bzw. beim Laden), rechnet das Modell auf dem Prozessor weiter: gleiches
    // Ergebnis, einmal gemeldet, gemerkt (danach gleich der Prozessor, ohne neue Meldung). Ohne Karte oder Modell übersprungen.
    void aiGpuFallback()
    {
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorTest"));
        if (!qgetenv("VEK_AI_DEVICE").isEmpty())
            QSKIP("VEK_AI_DEVICE gesetzt");
        if (!upscale::ready(upscale::Quality::Fast))
            QSKIP("Modell zum Hochrechnen fehlt");
        const QString key = firstGpuKey();
        if (key.isEmpty())
            QSKIP("keine Grafikkarte für die KI-Modelle (DirectML/WebGPU/CUDA)");
        QStringList messages;
        aidevice::setNoticeHandler([&messages](const QString& m) { messages << m; });
        auto restore = qScopeGuard([] {
            matting::simulateGpuFailure(matting::SimulatedFailure::None);
            aidevice::setNoticeHandler({});
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::forgetFailures();
        });
        const matting::Model& model = matting::upscaleFastModel();
        std::vector<float> in(std::size_t(3) * 32 * 24);
        for (std::size_t i = 0; i < in.size(); ++i)
            in[i] = float((i * 37) % 255) / 255.f;
        auto run = [&](std::vector<float>& out) {
            int ow = 0, oh = 0;
            QString error;
            const bool ok = matting::runImageModel(model, in, 32, 24, out, ow, oh, &error);
            return ok && ow == 128 && oh == 96;
        };
        std::vector<float> reference;
        aidevice::setPreference(QStringLiteral("cpu"));
        QVERIFY(run(reference));
        for (const matting::SimulatedFailure failure : {matting::SimulatedFailure::Run, matting::SimulatedFailure::Session}) {
            messages.clear();
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::setPreference(key); // neue Wahl: Gedächtnis leer, Sitzungen neu
            QVERIFY(matting::deviceFor(model).provider != aidevice::Provider::Cpu);
            matting::simulateGpuFailure(failure);
            std::vector<float> out;
            QVERIFY(run(out));
            QCOMPARE(out, reference); // auf dem Prozessor gerechnet, wie die Vorlage
            QCOMPARE(matting::deviceFor(model).provider, aidevice::Provider::Cpu);
            // je gescheitertem Rechenweg eine Meldung, die letzte nennt den Prozessor
            QVERIFY(!messages.isEmpty());
            QVERIFY2(messages.last().contains(QStringLiteral("Prozessor")) && messages.last().contains(model.name), qPrintable(messages.last()));
            const qsizetype told = messages.size();
            // gemerkt: nach dem Verwerfen der Sitzungen gleich der Prozessor, ohne neue Meldung
            matting::simulateGpuFailure(matting::SimulatedFailure::None);
            matting::releaseSessions();
            QVERIFY(run(out));
            QCOMPARE(matting::deviceFor(model).provider, aidevice::Provider::Cpu);
            QCOMPARE(messages.size(), told);
        }
        // eine neue Wahl versucht es wieder: die Karte rechnet
        aidevice::setPreference(QStringLiteral("auto"));
        aidevice::setPreference(key);
        std::vector<float> out;
        QVERIFY(run(out));
        QVERIFY(matting::deviceFor(model).provider != aidevice::Provider::Cpu);
    }

    // Grafikspeicher: auf Karten unter 8 GB bleibt nur eine Gruppe von Modellen zugleich auf der Karte (Quadro P620: x4plus nach
    // anderen Modellen sonst fünfmal langsamer); der Prozessor behält seine Sitzungen. Ohne Karte übersprungen.
    void aiGpuOneGroupOnSmallCard()
    {
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorTest"));
        if (!qgetenv("VEK_AI_DEVICE").isEmpty())
            QSKIP("VEK_AI_DEVICE gesetzt");
        if (!upscale::ready(upscale::Quality::Fast) || !upscale::ready(upscale::Quality::Best))
            QSKIP("Modelle zum Hochrechnen fehlen");
        const QString key = firstGpuKey();
        if (key.isEmpty())
            QSKIP("keine Grafikkarte für die KI-Modelle (DirectML/WebGPU/CUDA)");
        auto restore = qScopeGuard([] {
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::forgetFailures();
            matting::releaseSessions();
        });
        aidevice::setPreference(QStringLiteral("cpu"));
        aidevice::setPreference(key);
        matting::releaseSessions();
        std::vector<float> in(std::size_t(3) * 24 * 16, 0.5f), out;
        int ow = 0, oh = 0;
        QVERIFY(matting::runImageModel(matting::upscaleFastModel(), in, 24, 16, out, ow, oh));
        QVERIFY(matting::runImageModel(matting::upscaleModel(), in, 24, 16, out, ow, oh));
        const QStringList loaded = matting::loadedModels();
        const bool small = matting::deviceFor(matting::upscaleModel()).memoryMB < 8192;
        QVERIFY2(loaded.size() == (small ? 1 : 2), qPrintable(loaded.join(QStringLiteral(", "))));
        const QString x4plus = matting::upscaleModel().file + QLatin1Char('@') + key;
        QVERIFY2(std::any_of(loaded.begin(), loaded.end(), [&](const QString& l) { return l.startsWith(x4plus); }),
                 qPrintable(loaded.join(QStringLiteral(", "))));
    }

    // Messung (nur mit VEK_AI_BENCH=1): je Rechenweg (Prozessor und jede Karte) die Zeit der Modelle und die Abweichung vom
    // Prozessor. Modelle aus VEK_MATTING_MODEL_DIR bzw. dem Programmordner; VEK_AI_IGNORE_NEEDS=1 lässt jedes Modell auf jede
    // Karte. VEK_AI_BENCH_UPSCALE=fast,best: Hochrechnen eines Fotoausschnitts (VEK_AI_BENCH_MP Megapixel, Vorgabe 0.5).
    // VEK_AI_BENCH_DEVICES=cpu,<kennung>: nur diese Rechenwege; VEK_AI_BENCH_SKIP=Freistellen,…: Modelle auslassen.
    // Lange Messungen brauchen QTEST_FUNCTION_TIMEOUT (ms).
    void aiDeviceBenchmark()
    {
        if (!qEnvironmentVariableIsSet("VEK_AI_BENCH"))
            QSKIP("nur mit VEK_AI_BENCH");
        QCoreApplication::setOrganizationName(QStringLiteral("VektoreditorTest"));
        auto restore = qScopeGuard([] {
            aidevice::setPreference(QStringLiteral("auto"));
            aidevice::forgetFailures();
        });
        QStringList devices{QStringLiteral("cpu")};
        for (const aidevice::Adapter& a : matting::adapters()) {
            qInfo("Karte %s: %s, %lld MB, %s", qPrintable(a.key()), qPrintable(a.name), a.memoryMB, a.discrete ? "eigenständig" : "im Prozessor");
            devices << a.key();
        }
        if (const QString only = qEnvironmentVariable("VEK_AI_BENCH_DEVICES"); !only.isEmpty())
            devices = only.split(QLatin1Char(','));
        // Foto 2000 x 3000 (Freistellen) und Ausschnitte
        QImage photo(2000, 3000, QImage::Format_RGB32);
        for (int y = 0; y < photo.height(); ++y) {
            auto* line = reinterpret_cast<QRgb*>(photo.scanLine(y));
            for (int x = 0; x < photo.width(); ++x) {
                const bool inside = std::hypot(x - 1000.0, y - 1500.0) < 700 + 60 * std::sin(x * 0.01);
                const int n = (x * 7 + y * 13) % 23;
                line[x] = inside ? qRgb(200 + n, 120 + n, 60) : qRgb(40 + n, 90 + (x / 10) % 60, 170);
            }
        }
        const double mp = qEnvironmentVariable("VEK_AI_BENCH_MP").toDouble() > 0 ? qEnvironmentVariable("VEK_AI_BENCH_MP").toDouble() : 0.5;
        const int side = int(std::sqrt(mp * 1e6));
        const QImage crop = upscaleTestPhoto(side, side);
        QHash<QString, QImage> reference;
        for (const QString& device : std::as_const(devices)) {
            aidevice::forgetFailures();
            aidevice::setPreference(device == QLatin1String("cpu") ? QStringLiteral("auto") : QStringLiteral("cpu"));
            aidevice::setPreference(device);
            auto measure = [&](const QString& name, const matting::Model& model, const std::function<QImage()>& compute) {
                if (!matting::modelPresent(model))
                    return;
                for (const QString& skip : qEnvironmentVariable("VEK_AI_BENCH_SKIP").split(QLatin1Char(','), Qt::SkipEmptyParts))
                    if (name.startsWith(skip))
                        return;
                QElapsedTimer clock;
                clock.start();
                const QImage first = compute(); // mit Laden und erstem Lauf
                const double firstSeconds = clock.restart() / 1000.0;
                const QImage out = compute();
                const double seconds = clock.elapsed() / 1000.0;
                const matting::DeviceUse use = matting::deviceFor(model);
                QString diff;
                if (device == QLatin1String("cpu"))
                    reference.insert(name, out);
                else if (reference.contains(name))
                    diff = QStringLiteral(", Abweichung mittel %1 / grösste %2")
                               .arg(meanDifference(out, reference.value(name)), 0, 'f', 3)
                               .arg(maxDifference(out, reference.value(name)));
                qInfo("BENCH %-26s %-40s erster Lauf %6.1f s, danach %6.2f s%s", qPrintable(name), qPrintable(use.label), firstSeconds, seconds,
                      qPrintable(diff));
            };
            measure(QStringLiteral("Freistellen 2000x3000"), matting::defaultModel(),
                    [&] { return matting::subjectMask(photo, matting::defaultModel()); });
            measure(QStringLiteral("Line-Art 1600"), matting::lineArtModel(),
                    [&] { return matting::lineDrawing(photo, matting::lineArtModel(), 1600); });
            measure(QStringLiteral("Tiefe 518"), matting::depthModel(), [&] { return matting::depthMap(photo, matting::depthModel()); });
            if (matting::styleTransferReady())
                measure(QStringLiteral("AdaIN 1280"), matting::styleEncoderModel(),
                        [&] { return matting::styleTransfer(photo, crop, 1.0, 1280); });
            for (const QString& which : qEnvironmentVariable("VEK_AI_BENCH_UPSCALE").split(QLatin1Char(','), Qt::SkipEmptyParts)) {
                const upscale::Quality q = which == QLatin1String("best") ? upscale::Quality::Best : upscale::Quality::Fast;
                if (!upscale::ready(q))
                    continue;
                // Anlauf (Laden, Übersetzen) mit einer Kachel, dann der Ausschnitt wie im Dialog (Kacheln nach Rechenweg)
                upscale::upscale(upscaleTestPhoto(64, 64), QSize(256, 256), q);
                QElapsedTimer clock;
                clock.start();
                const QImage out = upscale::upscale(crop, crop.size() * 3, q);
                const double seconds = clock.elapsed() / 1000.0;
                const QString name = QStringLiteral("Hochrechnen %1").arg(which);
                QString diff;
                if (device == QLatin1String("cpu"))
                    reference.insert(name, out);
                else if (reference.contains(name))
                    diff = QStringLiteral(", Abweichung mittel %1 / grösste %2")
                               .arg(meanDifference(out, reference.value(name)), 0, 'f', 3)
                               .arg(maxDifference(out, reference.value(name)));
                qInfo("BENCH %-26s %-40s Kachel %d: %.1f s = %.2f s je Megapixel Eingabe%s", qPrintable(name),
                      qPrintable(matting::deviceFor(upscale::model(q)).label), upscale::automaticTiling(q).tile, seconds,
                      seconds / (double(side) * side / 1e6), qPrintable(diff));
            }
            matting::releaseSessions();
        }
    }
    // --- Windows-Setup (ROKA 14.12.2026): FONTS mit Familiennamen und «Recommended», --install-fonts wie im MSI ---
    void bundledFontsSpecWithFamilies()
    {
        using namespace vek::bundledfonts;
        QTemporaryDir tmp;
        const QString fonts = tmp.filePath(QStringLiteral("fonts")), root = tmp.filePath(QStringLiteral("reg"));
        makeBundledFonts(fonts, root);
        const auto cleanup = qScopeGuard([] {
            qunsetenv("TANGENTA_FONTS_DIR");
            qunsetenv("TANGENTA_FONTS_TEST_ROOT");
            refresh();
        });
        const QList<Family> all = families(folder());
        QCOMPARE(all.size(), 2);
        QCOMPARE(select(all, QStringLiteral("Bodoni Moda"), Scope::Machine).size(), 1);
        // Windows-Familie eines Schnitts meint die ganze Familie; Gruppen und Namen gemischt
        QCOMPARE(select(all, QStringLiteral("source sans 3 black"), Scope::Machine).size(), 2);
        QCOMPARE(select(all, QStringLiteral("Serif;Source Sans 3"), Scope::Machine).size(), 3);
        // Empfohlen: eine Liste für Setup, MSI und Dialog (Source Sans 3 gehört dazu, Bodoni nicht)
        QVERIFY(recommended().contains(QStringLiteral("Source Sans 3")));
        QCOMPARE(select(all, QStringLiteral("Recommended"), Scope::Machine).size(), 2);
        QCOMPARE(specFor(all, {QStringLiteral("Bodoni Moda")}), QStringLiteral("Serif"));
        QCOMPARE(specFor(all, {QStringLiteral("Bodoni Moda"), QStringLiteral("Source Sans 3")}), QStringLiteral("All"));
        // Still mit Familienname (wie FONTS=… beim Setup)
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--install-fonts"), QStringLiteral("Bodoni Moda"), QStringLiteral("--user")}), 0);
        refresh();
        QVERIFY(QFileInfo::exists(root + QStringLiteral("/user-fonts/BodoniModa-Italic-VF.ttf")));
        QVERIFY(!QFileInfo::exists(root + QStringLiteral("/user-fonts/SourceSans3-VF.ttf")));
        QCOMPARE(runCommandLine({QStringLiteral("tangenta"), QStringLiteral("--remove-fonts"), QStringLiteral("--user")}), 0);
        refresh();
        QVERIFY(!QFileInfo::exists(root + QStringLiteral("/user-fonts/BodoniModa-Italic-VF.ttf")));
    }

    // Sticker aus «Einfach» (ROKA 15.12.2026): die Hauptfarbe einer Gruppe bleibt beim Speichern; eine neue Hauptfarbe färbt
    // nur die Teile in dieser Farbe (Fläche, Kontur, Schriftfarbe), auch in verschachtelten Gruppen; andere Farben bleiben
    void groupAccentColor()
    {
        const Color accent(10, 20, 30), white(255, 255, 255), red(200, 0, 0);
        auto group = std::make_unique<GroupObject>();
        group->setAccent(accent);
        auto shape = std::make_unique<RectangleObject>(QSizeF(10, 10));
        Style s;
        s.fill = Fill::solid(accent);
        s.stroke = accent;
        shape->setStyle(s);
        auto other = std::make_unique<RectangleObject>(QSizeF(5, 5));
        Style o;
        o.fill = Fill::solid(white);
        o.stroke = Color(1, 2, 3);
        other->setStyle(o);
        auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
        CharFormat f;
        f.color = accent;
        text->setPlainText(QStringLiteral("A"), f);
        Style ts;
        ts.fill = Fill::solid(white);
        ts.stroke.reset();
        text->setStyle(ts);
        auto inner = std::make_unique<GroupObject>();
        auto deep = std::make_unique<RectangleObject>(QSizeF(2, 2));
        deep->setStyle(s);
        attachDetachedChild(*inner, std::move(deep));
        attachDetachedChild(*group, std::move(shape));
        attachDetachedChild(*group, std::move(other));
        attachDetachedChild(*group, std::move(text));
        attachDetachedChild(*group, std::move(inner));
        // Speichern und Laden (Rückgängig arbeitet genauso)
        const QJsonObject json = serial::toJson(*group, serial::Ids::Drop);
        QVERIFY(json.contains(QStringLiteral("accent")));
        QVERIFY(!serial::toJson(GroupObject(), serial::Ids::Drop).contains(QStringLiteral("accent"))); // gewöhnliche Gruppe: wie bisher
        std::unique_ptr<Node> copy = serial::fromJson(json, serial::Ids::Drop);
        auto* g = dynamic_cast<GroupObject*>(copy.get());
        QVERIFY(g && g->accent() == accent);
        QVERIFY(g->recolorAccent(red));
        QCOMPARE(g->accent(), std::optional<Color>(red));
        const auto* a = static_cast<const DrawObject*>(g->child(0));
        QCOMPARE(a->style().fill, Fill::solid(red));
        QCOMPARE(a->style().stroke, std::optional<Color>(red));
        const auto* b = static_cast<const DrawObject*>(g->child(1));
        QCOMPARE(b->style().fill, Fill::solid(white));
        QCOMPARE(b->style().stroke, std::optional<Color>(Color(1, 2, 3)));
        const auto* t = node_cast<TextObject>(g->child(2));
        QCOMPARE(t->style().fill, Fill::solid(white));
        QCOMPARE(t->paragraphs().first().runs.first().format.color, std::optional<Color>(red));
        QCOMPARE(static_cast<const DrawObject*>(g->child(3)->child(0))->style().fill, Fill::solid(red));
        GroupObject plain;
        QVERIFY(!plain.recolorAccent(red));
    }

    // --- Diagramme (ROKA 15.12.2026): reine Rechenschritte ---------------------------------------------------------
    void chartNiceTicks()
    {
        using namespace vek::chart;
        QCOMPARE(niceNumber(87, false), 100.0);
        QCOMPARE(niceNumber(12.5, true), 10.0);
        QCOMPARE(niceNumber(0.27, true), 0.25);
        Ticks t = niceTicks(0, 87, 5);
        QCOMPARE(t.min, 0.0);
        QCOMPARE(t.max, 100.0);
        QCOMPARE(t.step, 25.0);
        QCOMPARE(t.values, (QList<double>{0, 25, 50, 75, 100}));
        QCOMPARE(t.decimals, 0);
        t = niceTicks(0, 46.3, 5);
        QCOMPARE(t.step, 10.0);
        QCOMPARE(t.max, 50.0);
        // Negative Werte: die Null liegt auf einem Teilstrich
        t = niceTicks(-12, 30, 5);
        QCOMPARE(t.min, -20.0);
        QCOMPARE(t.max, 30.0);
        QVERIFY(t.values.contains(0.0));
        // Kleine Zahlen: Nachkommastellen aus der Schrittweite
        t = niceTicks(0.02, 0.37, 5);
        QCOMPARE(t.step, 0.1);
        QCOMPARE(t.decimals, 1);
        QCOMPARE(t.values.size(), 5);
        // Gleiche Werte und nichts: trotzdem eine Achse
        t = niceTicks(5, 5, 5);
        QCOMPARE(t.min, 0.0);
        QCOMPARE(t.max, 5.0);
        t = niceTicks(0, 0, 5);
        QVERIFY(t.max > t.min);
        // Ohne Null
        t = niceTicks(1200, 1450, 5, false);
        QCOMPARE(t.min, 1200.0);
        QCOMPARE(t.max, 1450.0);
        QCOMPARE(t.step, 50.0);
        // Immer: steigend, deckt den Bereich, ganze Vielfache der Schrittweite
        for (const auto& [lo, hi] : {std::pair{0.0, 1.0}, std::pair{-3.3, 7.7}, std::pair{13.0, 987654.0}, std::pair{-0.004, 0.0},
                                     std::pair{99.0, 101.0}}) {
            for (int target = 2; target <= 10; ++target) {
                t = niceTicks(lo, hi, target);
                QVERIFY(t.min <= std::min(lo, 0.0) + 1e-12 && t.max >= std::max(hi, 0.0) - 1e-12);
                QVERIFY2(t.values.size() >= 2 && t.values.size() <= 2 * target + 2, qPrintable(QString::number(t.values.size())));
                for (qsizetype i = 1; i < t.values.size(); ++i)
                    QVERIFY(qAbs(t.values[i] - t.values[i - 1] - t.step) < t.step * 1e-6);
            }
        }
    }

    void chartStacking()
    {
        using namespace vek::chart;
        Data d;
        d.categories = {QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")};
        d.series << Series{QStringLiteral("x"), {1, -2, 3}} << Series{QStringLiteral("y"), {4, 5, empty()}} << Series{QStringLiteral("z"), {-1, -1, 2}};
        QCOMPARE(stackTotals(d, true), (QList<double>{5, 5, 5}));
        QCOMPARE(stackTotals(d, false), (QList<double>{-1, -3, 0}));
        const auto r = stackRanges(d);
        QCOMPARE(r[0][0], (std::pair<double, double>{0, 1}));
        QCOMPARE(r[1][0], (std::pair<double, double>{1, 5}));
        QCOMPARE(r[2][0], (std::pair<double, double>{0, -1}));
        QCOMPARE(r[0][1], (std::pair<double, double>{0, -2}));
        QCOMPARE(r[2][1], (std::pair<double, double>{-2, -3}));
        QCOMPARE(r[1][2].first, r[1][2].second); // leer: kein Teil
        QCOMPARE(r[2][2], (std::pair<double, double>{3, 5}));
        QCOMPARE(valueRange(d, true), (std::pair<double, double>{-3, 5}));
        QCOMPARE(valueRange(d, false), (std::pair<double, double>{-2, 5}));
        // Gleich viele Werte wie Kategorien, Grenzen 100 × 12
        Data big;
        for (int i = 0; i < 130; ++i)
            big.categories << QString::number(i);
        for (int s = 0; s < 15; ++s)
            big.series << Series{QString::number(s), {1, 2}};
        big.normalize();
        QCOMPARE(big.categoryCount(), kMaxCategories);
        QCOMPARE(big.seriesCount(), kMaxSeries);
        QCOMPARE(big.series.first().values.size(), qsizetype(kMaxCategories));
        QVERIFY(isEmpty(big.value(0, 99)));
    }

    void chartNumberFormat()
    {
        using namespace vek::chart;
        const QLocale de(QStringLiteral("de")), en(QStringLiteral("en"));
        QCOMPARE(formatNumber(1.5, de), QStringLiteral("1,5"));
        QCOMPARE(formatNumber(1.5, en), QStringLiteral("1.5"));
        QCOMPARE(formatNumber(1234, de), QStringLiteral("1234"));
        QCOMPARE(formatNumber(12500, de), QStringLiteral("12.500"));
        QCOMPARE(formatNumber(3, de, 2), QStringLiteral("3,00"));
        QCOMPARE(formatNumber(2.0 / 3.0, de), QStringLiteral("0,67"));
        QCOMPARE(formatNumber(-0.001, de, 1), QStringLiteral("0,0"));
        QCOMPARE(formatNumber(25, de, -1, QStringLiteral("%")), QStringLiteral("25 %"));
        QCOMPARE(formatNumber(25, en, -1, QStringLiteral("%")), QStringLiteral("25%"));
        QCOMPARE(formatNumber(12, de, -1, QStringLiteral("CHF")), QStringLiteral("CHF 12"));
        QCOMPARE(formatNumber(12, en, -1, QStringLiteral("$")), QStringLiteral("$12"));
        QCOMPARE(formatNumber(7.5, de, -1, QStringLiteral("€")), QStringLiteral("7,5 €"));
        QCOMPARE(formatNumber(empty(), de), QString());
        QCOMPARE(formatCompact(12000, de), QStringLiteral("12 Tsd."));
        QCOMPARE(formatCompact(1500000, de), QStringLiteral("1,5 Mio."));
        QCOMPARE(formatCompact(800, de), QStringLiteral("800"));
        // Lesen: Komma oder Punkt, Tausendertrenner, Einheiten
        auto parse = [](const QString& text, const QLocale& l) { return parseNumber(text, l).value_or(-999.0); };
        QCOMPARE(parse(QStringLiteral("1,5"), de), 1.5);
        QCOMPARE(parse(QStringLiteral("0.5"), de), 0.5);
        QCOMPARE(parse(QStringLiteral("1.234"), de), 1234.0);
        QCOMPARE(parse(QStringLiteral("1.234,5"), de), 1234.5);
        QCOMPARE(parse(QStringLiteral("1,234.5"), en), 1234.5);
        QCOMPARE(parse(QStringLiteral("1,250"), en), 1250.0);
        QCOMPARE(parse(QStringLiteral("1'234.50"), de), 1234.5);
        QCOMPARE(parse(QStringLiteral("12 %"), de), 12.0);
        QCOMPARE(parse(QStringLiteral("CHF 1 200"), de), 1200.0);
        QCOMPARE(parse(QStringLiteral("-3,5"), de), -3.5);
        QCOMPARE(parse(QStringLiteral("\u22123,5"), de), -3.5);
        QCOMPARE(parse(QStringLiteral("(4)"), de), -4.0);
        QCOMPARE(parse(QStringLiteral("1.5E+3"), de), 1500.0);
        QVERIFY(!parseNumber(QStringLiteral("abc"), de));
        QVERIFY(!parseNumber(QString(), de));
        QVERIFY(!parseNumber(QStringLiteral("1-2"), de));
        QVERIFY(!parseNumber(QStringLiteral("Q1"), de)); // Bezeichnungen mit Ziffern sind keine Zahlen
        QVERIFY(!parseNumber(QStringLiteral("Jan 2025"), de));
        QCOMPARE(parse(QStringLiteral("12,5 kg"), de), 12.5);
        QCOMPARE(parse(QStringLiteral("€ 3"), de), 3.0);
        QVERIFY(!parseNumber(QStringLiteral("1,2,3.4.5"), de));
        // Formatiert und wieder gelesen: derselbe Wert
        for (double v : {0.0, 1.25, -17.5, 12345.0, 98765.4})
            for (const QLocale& l : {de, en})
                QCOMPARE(parse(formatNumber(v, l), l), v);
    }

    void chartPieAngles()
    {
        using namespace vek::chart;
        auto a = pieAngles({1, 1, 2});
        QCOMPARE(a.size(), 3);
        QCOMPARE(a[0], (std::pair<double, double>{0, 90}));
        QCOMPARE(a[1], (std::pair<double, double>{90, 90}));
        QCOMPARE(a[2], (std::pair<double, double>{180, 180}));
        a = pieAngles({3, empty(), -1, 1}, 30);
        QCOMPARE(a[0], (std::pair<double, double>{30, 270}));
        QCOMPARE(a[1].second, 0.0);
        QCOMPARE(a[2].second, 0.0);
        QCOMPARE(a[3], (std::pair<double, double>{300, 90}));
        QCOMPARE(pieShares({1, 3}), (QList<double>{25, 75}));
        QCOMPARE(pieAngles({0, 0}).last().second, 0.0); // nichts zu verteilen
    }

    void chartDataFromRows()
    {
        using namespace vek::chart;
        const QLocale de(QStringLiteral("de"));
        // Kopfzeile und Kopfspalte (wie aus Excel kopiert)
        Data d = fromRows({{QString(), QStringLiteral("2025"), QStringLiteral("2026")},
                           {QStringLiteral("Q1"), QStringLiteral("12,5"), QStringLiteral("14")},
                           {QStringLiteral("Q2"), QStringLiteral("16"), QString()},
                           {QString(), QString(), QString()}},
                          de);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("Q1"), QStringLiteral("Q2")}));
        QCOMPARE(d.seriesCount(), 2);
        QCOMPARE(d.series[0].name, QStringLiteral("2025"));
        QCOMPARE(d.value(0, 0), 12.5);
        QVERIFY(isEmpty(d.value(1, 1)));
        // Nur Zahlen: keine Kopfzeile und keine Kopfspalte
        d = fromRows({{QStringLiteral("1"), QStringLiteral("2")}, {QStringLiteral("3"), QStringLiteral("4")}}, de);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("1"), QStringLiteral("2")}));
        QCOMPARE(d.seriesCount(), 2);
        QCOMPARE(d.series[1].name, QStringLiteral("Reihe 2"));
        QCOMPARE(d.value(1, 1), 4.0);
        // Nur eine Spalte mit Kopf
        d = fromRows({{QStringLiteral("Besucher")}, {QStringLiteral("10")}, {QStringLiteral("12")}}, de);
        QCOMPARE(d.seriesCount(), 1);
        QCOMPARE(d.series[0].name, QStringLiteral("Besucher"));
        QCOMPARE(d.categoryCount(), 2);
        // Kopfspalte ohne Kopfzeile; ganz leere Spalte fällt weg
        d = fromRows({{QStringLiteral("Bern"), QString(), QStringLiteral("3")}, {QStringLiteral("Basel"), QString(), QStringLiteral("5")}}, de);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("Bern"), QStringLiteral("Basel")}));
        QCOMPARE(d.seriesCount(), 1);
        QCOMPARE(d.value(0, 1), 5.0);
        // Jahreszahlen in der ersten Spalte unter «Jahr» (aus Calc kopiert) sind Kategorien, keine Reihe
        d = fromRows({{QStringLiteral("Jahr"), QStringLiteral("Mitglieder")},
                      {QStringLiteral("2020"), QStringLiteral("112")},
                      {QStringLiteral("2021"), QStringLiteral("118")},
                      {QStringLiteral("2022"), QStringLiteral("131")}},
                     de);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("2020"), QStringLiteral("2021"), QStringLiteral("2022")}));
        QCOMPARE(d.seriesCount(), 1);
        QCOMPARE(d.series[0].name, QStringLiteral("Mitglieder"));
        QCOMPARE(d.value(0, 2), 131.0);
        // auch mit leerer Ecke; Zahlen ausserhalb der Jahre bleiben eine Reihe
        d = fromRows({{QString(), QStringLiteral("Mitglieder")}, {QStringLiteral("2025"), QStringLiteral("171")}, {QStringLiteral("2026"), QStringLiteral("186")}}, de);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("2025"), QStringLiteral("2026")}));
        d = fromRows({{QStringLiteral("Nr"), QStringLiteral("Wert")}, {QStringLiteral("1"), QStringLiteral("5")}, {QStringLiteral("2"), QStringLiteral("6")}}, de);
        QCOMPARE(d.seriesCount(), 2);
        QCOMPARE(d.categories, (QStringList{QStringLiteral("1"), QStringLiteral("2")}));
        // Grenzen
        QList<QStringList> many{{QString(), QStringLiteral("A")}};
        for (int i = 0; i < 150; ++i)
            many << QStringList{QStringLiteral("K%1").arg(i), QString::number(i)};
        QCOMPARE(fromRows(many, de).categoryCount(), kMaxCategories);
        QVERIFY(fromRows({}, de).series.isEmpty());
        // Hin und zurück über das Gitter
        Data sample = sampleData(Kind::Column);
        sample.series[0].values[1] = 2.75;
        sample.series[1].values[2] = empty();
        for (const QLocale& l : {de, QLocale(QStringLiteral("en"))}) {
            const QList<QStringList> rows = toRows(sample, l);
            QCOMPARE(rows.size(), qsizetype(sample.categoryCount() + 1));
            QCOMPARE(fromRows(rows, l), sample);
        }
        QCOMPARE(toRows(sample, de)[2][1], QStringLiteral("2,75"));
    }

    void chartSmoothPath()
    {
        // Monoton kubisch: zwischen zwei Punkten bleibt die Kurve zwischen deren Höhen (kein Überschwingen)
        const QList<QPointF> pts{{0, 0}, {1, 1}, {2, 1}, {3, 5}, {4, 4.8}, {5, 0}};
        const QPainterPath path = vek::chart::smoothPath(pts);
        QCOMPARE(path.currentPosition(), pts.last());
        for (int i = 0; i <= 500; ++i) {
            const QPointF p = path.pointAtPercent(i / 500.0);
            for (qsizetype k = 0; k + 1 < pts.size(); ++k)
                if (p.x() >= pts[k].x() && p.x() <= pts[k + 1].x()) {
                    const double lo = std::min(pts[k].y(), pts[k + 1].y()), hi = std::max(pts[k].y(), pts[k + 1].y());
                    QVERIFY2(p.y() >= lo - 1e-6 && p.y() <= hi + 1e-6, qPrintable(QStringLiteral("%1 %2").arg(p.x()).arg(p.y())));
                }
        }
        QCOMPARE(vek::chart::smoothPath({{0, 0}, {1, 2}}).elementCount(), 2);
    }

    void chartObjectModel()
    {
        using namespace vek::chart;
        // Speichern und Laden samt Daten; ein älterer Stand ohne die späteren Schlüssel lädt mit Vorgaben
        ChartObject c;
        c.setKind(Kind::Donut);
        Data d = sampleData(Kind::Pie);
        d.series[0].values[2] = empty();
        c.setData(d);
        c.setTitle(QStringLiteral("Anteile"));
        c.setUnit(QStringLiteral("%"));
        c.setLegend(ChartObject::Legend::Bottom);
        c.setHoleSize(40);
        c.setStartAngle(-90);
        c.setColor(5, Color(1, 2, 3));
        c.setBackground(Color(250, 250, 240));
        c.setSize(QSizeF(90, 60));
        c.setTransform(QTransform::fromTranslate(10, 20));
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(c));
        auto* r = node_cast<ChartObject>(back.get());
        QVERIFY(r);
        QCOMPARE(r->kind(), Kind::Donut);
        QCOMPARE(r->data(), d);
        QCOMPARE(r->title(), QStringLiteral("Anteile"));
        QCOMPARE(r->unit(), QStringLiteral("%"));
        QCOMPARE(r->legend(), ChartObject::Legend::Bottom);
        QCOMPARE(r->holeSize(), 40.0);
        QCOMPARE(r->startAngle(), 270.0);
        QCOMPARE(r->color(5), Color(1, 2, 3));
        QCOMPARE(r->colors(), c.colors());
        QCOMPARE(r->background(), c.background());
        QCOMPARE(r->size(), QSizeF(90, 60));
        QCOMPARE(r->boundingRect(), QRectF(10, 20, 90, 60));
        QJsonObject minimal{{QStringLiteral("type"), QStringLiteral("chart")}, {QStringLiteral("chartKind"), QStringLiteral("line")},
                            {QStringLiteral("categories"), QJsonArray{QStringLiteral("a")}},
                            {QStringLiteral("series"), QJsonArray{QJsonObject{{QStringLiteral("name"), QStringLiteral("s")},
                                                                              {QStringLiteral("values"), QJsonArray{7}}}}}};
        back = serial::fromJson(minimal);
        r = node_cast<ChartObject>(back.get());
        QVERIFY(r);
        QCOMPARE(r->kind(), Kind::Line);
        QCOMPARE(r->data().value(0, 0), 7.0);
        QCOMPARE(r->legend(), ChartObject::Legend::Top);
        QCOMPARE(r->colors(), defaultColors());
        QVERIFY(r->grid());
        // Skalieren ändert die Grösse, nicht die Schrift; der Zwischenspeicher folgt
        const double fontSize = c.fontSize();
        const QRectF plotBefore = c.drawing().plot;
        c.applyTransform(xform::scaling(2, 1.5, QPointF(10, 20)));
        QCOMPARE(c.size(), QSizeF(180, 90));
        QCOMPARE(c.fontSize(), fontSize);
        QVERIFY(c.drawing().plot.width() > plotBefore.width() * 1.5);
        // Treffer auch zwischen den Teilen, Begrenzung = Rahmen
        QVERIFY(c.hitTest(QPointF(11, 21), 0.1, false));
        QVERIFY(!c.hitTest(QPointF(5, 5), 0.1, false));
        // Farbplätze: beim Kreis die Kategorien
        QCOMPARE(c.colorSlots(), d.categoryCount());
        c.setKind(Kind::Column);
        QCOMPARE(c.colorSlots(), 1);
    }

    // --- Lücken zum Online-Gestaltungsprogramm, Teil A (ROKA 15.12.2026): Textfeld mit automatischer Höhe, Nummerierung,
    // Durchgestrichen, Gross/Klein ---------------------------------------------------------------------------------------

private:
    // Eine installierte Schrift (nicht Arial: die Linux-Pakete haben keine)
    static QString canvaTestFamily()
    {
        const QStringList installed = QFontDatabase::families();
        for (const QString& f : {QStringLiteral("DejaVu Sans"), QStringLiteral("Liberation Sans"), QStringLiteral("Segoe UI"),
                                 QStringLiteral("Verdana")})
            if (installed.contains(f))
                return f;
        return installed.value(0);
    }

private slots:
    // Mengentext mit automatischer Höhe: Höhe folgt dem Text, Breite bleibt; Strecken nur in der Höhe macht ihn fest;
    // Speichern und Laden (ältere Versionen lesen die gesetzte Höhe); in einer Kette wächst er nicht
    void textFrameAutoHeight()
    {
        const CharFormat f{canvaTestFamily(), 12.0};
        TextObject t(TextObject::Kind::Paragraph, QSizeF(50, 1));
        t.setAutoHeight(true);
        t.setPlainText(QStringLiteral("Kurz"), f);
        QVERIFY(t.growsWithText());
        const double one = t.frameSize().height();
        QVERIFY2(one > 3 && one < 8, qPrintable(QString::number(one))); // eine Zeile 12 pt
        QCOMPARE(t.frameSize().width(), 50.0);
        QCOMPARE(t.frameRect(), QRectF(0, 0, 50, one));
        QVERIFY(!t.overflows());
        t.setPlainText(QStringLiteral("Ein längerer Text, der in einem schmalen Feld über mehrere Zeilen umbricht und das Feld "
                                      "dabei höher werden lässt."),
                       f);
        const double many = t.frameSize().height();
        QVERIFY2(many > 3 * one, qPrintable(QStringLiteral("%1 / %2").arg(many).arg(one)));
        QVERIFY(!t.overflows());
        QVERIFY(t.localPath().boundingRect().bottom() <= many + 0.01);
        QCOMPARE(t.boundingRect().height(), many);
        // Breiter: weniger Zeilen, niedriger; die Schrift bleibt
        t.applyTransform(xform::scaling(2.0, 1.0, QPointF()));
        QVERIFY(t.autoHeight());
        QCOMPARE(t.frameSize().width(), 100.0);
        QVERIFY(t.frameSize().height() < many);
        QCOMPARE(t.paragraphs().first().runs.first().format.sizePt, 12.0);
        // Gleichmässig skalieren behält die automatische Höhe
        t.applyTransform(xform::scaling(0.5, 0.5, QPointF()));
        QVERIFY(t.autoHeight());
        QCOMPARE(t.frameSize().width(), 50.0);
        // Speichern und Laden: Kennzeichen und die gesetzte Höhe
        const QJsonObject json = serial::toJson(t);
        QVERIFY(json.value(QStringLiteral("autoHeight")).toBool());
        QVERIFY(std::abs(json.value(QStringLiteral("height")).toDouble() - t.frameSize().height()) < 1e-9);
        auto back = serial::fromJson(json, serial::Ids::Keep);
        const auto* loaded = node_cast<TextObject>(back.get());
        QVERIFY(loaded && loaded->autoHeight() && loaded->growsWithText());
        QCOMPARE(loaded->frameSize(), t.frameSize());
        // Ältere Dateien (ohne Kennzeichen): fester Rahmen wie bisher
        QJsonObject old = json;
        old.remove(QStringLiteral("autoHeight"));
        auto fixed = serial::fromJson(old, serial::Ids::Keep);
        QVERIFY(!node_cast<TextObject>(fixed.get())->autoHeight());
        // Nur in der Höhe gestreckt (Griff unten in «Fortgeschritten»): fester Rahmen in der neuen Höhe
        const double h = t.frameSize().height();
        t.applyTransform(xform::scaling(1.0, 2.0, QPointF()));
        QVERIFY(!t.autoHeight());
        QVERIFY(std::abs(t.frameSize().height() - 2 * h) < 1e-6);
        // Grafiktext hat keine automatische Höhe
        TextObject artistic(TextObject::Kind::Artistic);
        artistic.setAutoHeight(true);
        QVERIFY(!artistic.growsWithText());
        // In einer Kette wächst kein Rahmen
        Document doc;
        auto a = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(40, 10));
        a->setAutoHeight(true);
        a->setPlainText(QStringLiteral("Viel Text für zwei Rahmen, der nicht in den ersten passt und deshalb weiterfliesst, "
                                       "bis er im zweiten Rahmen ankommt."),
                        f);
        auto b = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(40, 30));
        b->applyTransform(xform::translation(QPointF(60, 0)));
        const NodeId layer = firstLayer(doc, 0);
        Transaction tx(doc, QStringLiteral("Kette"));
        const NodeId ia = tx.insert(layer, -1, std::move(a));
        const NodeId ib = tx.insert(layer, -1, std::move(b));
        tx.modify<TextObject>(ia, [ib](TextObject& o) { o.setNextFrame(ib); });
        tx.commit();
        const auto* head = doc.findAs<TextObject>(ia);
        QVERIFY(head->autoHeight() && !head->growsWithText());
        QCOMPARE(head->frameSize(), QSizeF(40, 10));
        QVERIFY(!doc.findAs<TextObject>(ib)->localPath().isEmpty()); // Text fliesst in den zweiten Rahmen
    }

    // Nummerierung zählt über aufeinander folgende nummerierte Absätze; Durchgestrichen und Gross/Klein sind
    // Darstellung (Text bleibt) und überstehen Speichern und Laden sowie die Bearbeitung im QTextDocument
    void textNumberingStrikeoutAndCase()
    {
        const QString family = canvaTestFamily();
        auto paragraph = [&](const QString& text, bool numbered) {
            TextParagraph p;
            p.runs << TextRun{text, CharFormat{family, 12.0}};
            p.numbered = numbered;
            return p;
        };
        TextObject list(TextObject::Kind::Paragraph, QSizeF(80, 1));
        list.setAutoHeight(true);
        list.setParagraphs({paragraph(QStringLiteral("Eins"), true), paragraph(QStringLiteral("Zwei"), true)});
        TextObject plain(TextObject::Kind::Paragraph, QSizeF(80, 1));
        plain.setAutoHeight(true);
        plain.setParagraphs({paragraph(QStringLiteral("Eins"), false), paragraph(QStringLiteral("Zwei"), false)});
        // Die Nummern stehen links, der Text rückt ein (hängender Einzug)
        const QRectF numbered = list.localPath().boundingRect();
        QVERIFY(!list.pieces().isEmpty());
        QPainterPath extras;
        for (const TextObject::Piece& piece : list.pieces())
            extras.addPath(piece.extras);
        QVERIFY(!extras.isEmpty()); // «1.» und «2.»
        QVERIFY(extras.boundingRect().right() < plain.localPath().boundingRect().left() + 8.0);
        QVERIFY(numbered.width() > plain.localPath().boundingRect().width());
        // Ein gewöhnlicher Absatz dazwischen beginnt die Zählung neu
        TextObject restart(TextObject::Kind::Paragraph, QSizeF(80, 1));
        restart.setAutoHeight(true);
        restart.setParagraphs({paragraph(QStringLiteral("A"), true), paragraph(QStringLiteral("B"), false), paragraph(QStringLiteral("C"), true)});
        QVERIFY(!restart.localPath().isEmpty());
        // Speichern und Laden
        auto back = serial::fromJson(serial::toJson(list), serial::Ids::Keep);
        QVERIFY(node_cast<TextObject>(back.get())->paragraphs().first().numbered);
        // Im QTextDocument (Bearbeitung) bleibt das Kennzeichen
        auto doc = list.toDocument();
        TextObject again(TextObject::Kind::Paragraph, QSizeF(80, 10));
        again.setFromDocument(*doc);
        QVERIFY(again.paragraphs().first().numbered && again.paragraphs().last().numbered);

        // Durchgestrichen: ein Strich auf halber x-Höhe (Zusatzpfad wie die Unterstreichung)
        CharFormat struck{family, 20.0};
        struck.strikeout = true;
        TextObject s(TextObject::Kind::Artistic);
        s.setPlainText(QStringLiteral("Preis"), struck);
        QPainterPath bars;
        for (const TextObject::Piece& piece : s.pieces())
            bars.addPath(piece.extras);
        QVERIFY(!bars.isEmpty());
        const QRectF bar = bars.boundingRect();
        const QRectF glyphs = s.frameRect();
        QVERIFY2(bar.center().y() > glyphs.top() + glyphs.height() * 0.3 && bar.center().y() < glyphs.bottom() - glyphs.height() * 0.2,
                 qPrintable(QStringLiteral("%1 in %2..%3").arg(bar.center().y()).arg(glyphs.top()).arg(glyphs.bottom())));
        // Gross/Klein: gleiche Glyphen wie der grossgeschriebene Text, der gespeicherte Text bleibt
        CharFormat upper{family, 20.0};
        upper.caps = CharFormat::Caps::Upper;
        TextObject shown(TextObject::Kind::Artistic);
        shown.setPlainText(QStringLiteral("Sommerfest"), upper);
        TextObject typed(TextObject::Kind::Artistic);
        typed.setPlainText(QStringLiteral("SOMMERFEST"), CharFormat{family, 20.0});
        QCOMPARE(shown.plainText(), QStringLiteral("Sommerfest"));
        QVERIFY2(std::abs(shown.frameRect().width() - typed.frameRect().width()) < 0.05,
                 qPrintable(QStringLiteral("%1 / %2").arg(shown.frameRect().width()).arg(typed.frameRect().width())));
        // Speichern und Laden, Bearbeitung
        for (const CharFormat::Caps caps : {CharFormat::Caps::Upper, CharFormat::Caps::Lower, CharFormat::Caps::SmallCaps}) {
            CharFormat c{family, 14.0};
            c.caps = caps;
            c.strikeout = true;
            TextObject o(TextObject::Kind::Artistic);
            o.setPlainText(QStringLiteral("Text"), c);
            auto loaded = serial::fromJson(serial::toJson(o), serial::Ids::Keep);
            const CharFormat r = node_cast<TextObject>(loaded.get())->paragraphs().first().runs.first().format;
            QCOMPARE(r.caps, caps);
            QVERIFY(r.strikeout);
            auto edit = o.toDocument();
            TextObject round(TextObject::Kind::Artistic);
            round.setFromDocument(*edit);
            QCOMPARE(round.paragraphs().first().runs.first().format.caps, caps);
            QVERIFY(round.paragraphs().first().runs.first().format.strikeout);
        }
    }


    // --- Mockups (ROKA 15.12.2026): Bibliothek, Zusammensetzen, Objekt --------------------------------------------------
private:
    // Foto 200 × 100: dunkler Grund, Platzhalter (50..150 × 20..80) hell beleuchtet, linke Hälfte im Schatten; Maske
    // deckt den Platzhalter, ausser einem «Finger» unten in der Mitte
    static std::pair<QImage, QImage> mockupProbe()
    {
        QImage photo(200, 100, QImage::Format_RGB32);
        photo.fill(QColor(40, 40, 40));
        QImage mask(200, 100, QImage::Format_Grayscale8);
        mask.fill(0);
        QPainter p(&photo);
        p.fillRect(QRect(50, 20, 50, 60), QColor(120, 120, 120)); // Schatten: halbes Licht
        p.fillRect(QRect(100, 20, 50, 60), QColor(240, 240, 240));
        p.end();
        QPainter m(&mask);
        m.fillRect(QRect(50, 20, 100, 60), Qt::white);
        m.fillRect(QRect(95, 65, 10, 15), Qt::black); // Finger
        m.end();
        return {photo, mask};
    }
    static mockup::Surface mockupProbeSurface()
    {
        mockup::Surface s;
        s.quad = QPolygonF({QPointF(50, 20), QPointF(150, 20), QPointF(150, 80), QPointF(50, 80)});
        s.aspect = 100.0 / 60.0;
        return s;
    }
    static QByteArray encoded(const QImage& image, const char* format)
    {
        QByteArray bytes;
        QBuffer buffer(&bytes);
        buffer.open(QIODevice::WriteOnly);
        image.save(&buffer, format, format == QByteArrayLiteral("JPG") ? 95 : -1);
        return bytes;
    }

private slots:
    // Licht des Fotos: Design × Grauwert/240 (Schatten halbiert), Finger bleibt vor dem Design, ausserhalb der Maske
    // das Foto; Zylinder: Abwicklung aussen gestaucht
    void mockupComposeLight()
    {
        const auto [photo, mask] = mockupProbe();
        QImage red(100, 60, QImage::Format_RGB32);
        red.fill(QColor(255, 0, 0));
        const QImage out = mockup::compose(photo, mask, {mockupProbeSurface()}, {red}, 1.0);
        QCOMPARE(out.size(), photo.size());
        const QColor lit = out.pixelColor(130, 40), shadow = out.pixelColor(70, 40), finger = out.pixelColor(100, 72);
        QVERIFY2(lit.red() > 245 && lit.green() < 8 && lit.blue() < 8, qPrintable(lit.name()));
        QVERIFY2(std::abs(shadow.red() - 127) <= 3 && shadow.green() < 6, qPrintable(shadow.name()));
        QCOMPARE(finger, photo.pixelColor(100, 72));          // Finger: Foto bleibt
        QCOMPARE(out.pixelColor(10, 10), QColor(40, 40, 40)); // ausserhalb
        // Ohne Design: leeres Papier im Licht (Grauwert des Fotos bleibt)
        const QImage blank = mockup::compose(photo, mask, {mockupProbeSurface()}, {}, 1.0);
        QVERIFY(std::abs(blank.pixelColor(130, 40).red() - 255) <= 1 && std::abs(blank.pixelColor(70, 40).red() - 127) <= 2);
        // Verkleinert (Vorschau): gleiche Farben an der entsprechenden Stelle
        const QImage half = mockup::compose(photo.scaled(100, 50), mask.scaled(100, 50), {mockupProbeSurface()}, {red}, 0.5);
        QVERIFY(half.pixelColor(65, 20).red() > 240 && half.pixelColor(65, 20).green() < 12);
        // Zwei nahe Flächen stören sich nicht: jede nur, wo ihr Design hinkommt
        mockup::Surface left = mockupProbeSurface(), right = mockupProbeSurface();
        left.quad = QPolygonF({QPointF(50, 20), QPointF(98, 20), QPointF(98, 80), QPointF(50, 80)});
        right.quad = QPolygonF({QPointF(102, 20), QPointF(150, 20), QPointF(150, 80), QPointF(102, 80)});
        QImage blue(50, 60, QImage::Format_RGB32);
        blue.fill(QColor(0, 0, 255));
        const QImage two = mockup::compose(photo, mask, {left, right}, {red, blue}, 1.0);
        QVERIFY(two.pixelColor(60, 30).red() > 100 && two.pixelColor(60, 30).blue() < 10);
        QVERIFY(two.pixelColor(140, 30).blue() > 200 && two.pixelColor(140, 30).red() < 10);
        // Zylinder: Mitte bleibt Mitte, Ränder bleiben Ränder, dazwischen aussen gestaucht
        QCOMPARE(mockup::cylinderU(0.5, 1.0), 0.5);
        QVERIFY(std::abs(mockup::cylinderU(0.0, 0.75)) < 1e-9 && std::abs(mockup::cylinderU(1.0, 0.75) - 1.0) < 1e-9);
        QVERIFY(std::abs(mockup::cylinderU(0.25, 1.0) - 1.0 / 3.0) < 1e-9);
        QVERIFY(mockup::cylinderU(0.25, 0.2) > 0.25 && mockup::cylinderU(0.25, 0.2) < mockup::cylinderU(0.25, 1.0));
        mockup::Surface cyl = mockupProbeSurface();
        cyl.kind = mockup::Surface::Kind::Cylinder;
        cyl.topMid = QPointF(100, 16);
        cyl.bottomMid = QPointF(100, 84);
        const QImage round = mockup::compose(photo, mask, {cyl}, {red}, 1.0);
        QVERIFY(round.pixelColor(130, 40).red() > 200 && round.pixelColor(130, 40).green() < 60);
        // Rundung: zum Rand hin dunkler als in der Mitte (gleiches Licht im Platzhalter), Glanz auf der helleren Seite
        QImage even = photo.copy();
        QPainter ep(&even);
        ep.fillRect(QRect(50, 20, 100, 60), QColor(200, 200, 200));
        ep.end();
        QImage white(100, 60, QImage::Format_RGB32);
        white.fill(QColor(160, 160, 160));
        const QImage wrapped = mockup::compose(even, mask, {cyl}, {white}, 1.0);
        QVERIFY2(qGray(wrapped.pixel(52, 40)) < qGray(wrapped.pixel(100, 40)) - 8, qPrintable(QStringLiteral("%1 %2").arg(qGray(wrapped.pixel(52, 40))).arg(qGray(wrapped.pixel(100, 40)))));
        // Grösse des Designs: im Seitenverhältnis der Fläche, scharf genug
        const QSize ds = mockup::designSize(mockupProbeSurface(), 1.0);
        QVERIFY(ds.width() >= 100 && std::abs(double(ds.width()) / ds.height() - 100.0 / 60.0) < 0.05);
    }

    // Bibliothek: Datei schreiben und lesen (Inhaltsverzeichnis, Fotos, Flächen); fehlt sie, ist nichts da
    void mockupLibraryPack()
    {
        QTemporaryDir dir;
        const auto [photo, mask] = mockupProbe();
        mockup::Surface s = mockupProbeSurface();
        s.tint = QColor(255, 240, 220);
        mockup::Surface c = s;
        c.kind = mockup::Surface::Kind::Cylinder;
        c.topMid = QPointF(100, 15);
        c.bottomMid = QPointF(100, 85);
        c.arc = 0.6;
        QList<mockup::PackItem> items;
        items << mockup::PackItem{QStringLiteral("print-probe"), QStringLiteral("print"), photo.size(), {s}, encoded(photo, "JPG"), encoded(mask, "PNG")};
        items << mockup::PackItem{QStringLiteral("pack-probe"), QStringLiteral("packaging"), photo.size(), {c, s}, encoded(photo, "JPG"), encoded(mask, "PNG")};
        const QString path = dir.filePath(QStringLiteral("mockups.tgm"));
        QString error;
        QVERIFY2(mockup::writePack(path, items, &error), qPrintable(error));
        const auto reset = qScopeGuard([] { mockup::setPackPath(QString()); });
        mockup::setPackPath(path);
        QCOMPARE(mockup::packPath(), path);
        QVERIFY(mockup::available());
        QCOMPARE(mockup::entries().size(), 2);
        const mockup::Entry* e = mockup::find(QStringLiteral("pack-probe"));
        QVERIFY(e);
        QCOMPARE(e->section, QStringLiteral("packaging"));
        QCOMPARE(e->size, QSize(200, 100));
        QCOMPARE(e->surfaces.size(), 2);
        QCOMPARE(e->surfaces[0], c);
        QCOMPARE(e->surfaces[1].tint, QColor(255, 240, 220));
        QCOMPARE(mockup::photoData(QStringLiteral("print-probe")), items[0].photo);
        QCOMPARE(mockup::maskData(QStringLiteral("pack-probe")), items[1].mask);
        QCOMPARE(mockup::photo(QStringLiteral("print-probe")).size(), QSize(200, 100));
        QCOMPARE(mockup::mask(QStringLiteral("print-probe"), 50).size(), QSize(50, 25)); // verkleinert gelesen
        QVERIFY(!mockup::find(QStringLiteral("nope")));
        QVERIFY(mockup::photoData(QStringLiteral("nope")).isEmpty());
        // Kaputte und fehlende Datei: leer, kein Absturz
        QFile broken(dir.filePath(QStringLiteral("broken.tgm")));
        QVERIFY(broken.open(QIODevice::WriteOnly));
        broken.write("TGMOCKUP\x01\x00\x00\x00\xff\xff\x00\x00garbage");
        broken.close();
        mockup::setPackPath(broken.fileName());
        QVERIFY(!mockup::available());
        mockup::setPackPath(dir.filePath(QStringLiteral("fehlt.tgm")), false);
        QVERIFY(!mockup::available());
        QVERIFY(mockup::packPath().isEmpty());
        QVERIFY(mockup::photo(QStringLiteral("print-probe")).isNull());
        // Die mitgelieferte Bibliothek (Quellbaum): jedes Foto mit Maske und mindestens einer Fläche
        mockup::setPackPath(QString());
        QVERIFY2(mockup::available(), "resources/mockups/mockups.tgm fehlt");
        QVERIFY2(mockup::entries().size() >= 85, qPrintable(QString::number(mockup::entries().size())));
        QSet<QString> sections;
        for (const mockup::Entry& entry : mockup::entries())
            sections.insert(entry.section);
        QCOMPARE(sections.size(), 5); // Print, Geräte, Kleidung und Taschen, Verpackung, Wand und Rahmen
        for (const mockup::Entry& entry : mockup::entries()) {
            QVERIFY2(mockup::sections().contains(entry.section), qPrintable(entry.id));
            QVERIFY2(!entry.surfaces.isEmpty() && entry.surfaces.first().quad.size() == 4, qPrintable(entry.id));
            for (const mockup::Surface& sf : entry.surfaces)
                for (const QPointF& pt : sf.quad)
                    QVERIFY2(pt.x() > -0.2 * entry.size.width() && pt.x() < 1.2 * entry.size.width(), qPrintable(entry.id));
        }
        const mockup::Entry& first = mockup::entries().first();
        const QImage m = mockup::mask(first.id);
        QCOMPARE(m.size(), first.size);
    }

    // Objekt: speichert Foto, Maske, Flächen und Quelle (auch im .vek mit den Bildern); Ausschnitt der Quelle
    void mockupObjectRoundTrip()
    {
        const auto [photo, mask] = mockupProbe();
        Document doc;
        const QString photoKey = imagepool::add(encoded(photo, "JPG")), maskKey = imagepool::add(encoded(mask, "PNG"));
        QVERIFY(!photoKey.isEmpty() && !maskKey.isEmpty());
        auto m = std::make_unique<MockupObject>();
        m->setLibraryId(QStringLiteral("print-probe"));
        m->setImages(photoKey, maskKey);
        m->setPixelSize(QSize(200, 100));
        m->setSize(QSizeF(120, 60));
        m->setSurfaces({mockupProbeSurface()});
        m->setPages({doc.page(0).id()});
        m->setFit(MockupObject::Fit::Contain);
        m->setTransform(QTransform::fromTranslate(10, 20));
        Transaction tx(doc, QStringLiteral("x"));
        const NodeId id = tx.insert(firstLayer(doc, 0), -1, std::move(m));
        tx.commit();
        QString error;
        std::unique_ptr<Document> loaded = io::loadFromBytes(io::saveToBytes(doc, &error), &error);
        QVERIFY2(loaded, qPrintable(error));
        const auto* back = loaded->findAs<MockupObject>(id);
        QVERIFY(back);
        QCOMPARE(back->typeName(), QStringLiteral("mockup"));
        QCOMPARE(back->libraryId(), QStringLiteral("print-probe"));
        QCOMPARE(back->photoKey(), photoKey);
        QCOMPARE(back->maskKey(), maskKey);
        QCOMPARE(back->pixelSize(), QSize(200, 100));
        QCOMPARE(back->size(), QSizeF(120, 60));
        QCOMPARE(back->surfaces(), QList<mockup::Surface>{mockupProbeSurface()});
        QCOMPARE(back->pages(), QList<NodeId>{doc.page(0).id()});
        QCOMPARE(back->fit(), MockupObject::Fit::Contain);
        QVERIFY(!back->showsObjects());
        QCOMPARE(back->boundingRect(), QRectF(10, 20, 120, 60));
        QVERIFY(back->hitTest(QPointF(70, 50), 0.1, false)); // überall im Foto
        QVERIFY(imagepool::contains(photoKey) && imagepool::contains(maskKey));
        // Objekte als Quelle
        auto o = std::make_unique<MockupObject>();
        o->setObjects({7, 9});
        const QJsonObject json = serial::toJson(*o);
        auto copy = serial::fromJson(json, serial::Ids::Keep);
        QCOMPARE(node_cast<MockupObject>(copy.get())->objects(), (QList<NodeId>{7, 9}));
        QCOMPARE(node_cast<MockupObject>(copy.get())->fit(), MockupObject::Fit::Cover);
        // Ausschnitt: A4 hoch in eine quadratische Fläche
        const QRectF a4(0, 0, 210, 297);
        QCOMPARE(MockupObject::sourceArea(a4, 1.0, MockupObject::Fit::Cover), QRectF(0, 43.5, 210, 210));
        QCOMPARE(MockupObject::sourceArea(a4, 1.0, MockupObject::Fit::Contain), QRectF(-43.5, 0, 297, 297));
        QCOMPARE(MockupObject::sourceArea(a4, 210.0 / 297.0, MockupObject::Fit::Cover), a4);
        // Eigenschaft «Einpassen»
        QVERIFY(o->setPropertyValue(QStringLiteral("fit"), 1));
        QCOMPARE(o->fit(), MockupObject::Fit::Contain);
        QCOMPARE(o->propertyValue(QStringLiteral("fit")).toInt(), 1);
    }

    // --- Grundlayouts («Einfach» › Layouts, ROKA 15.12.2026) -------------------------------------------------------------
    // Jedes Layout passt auf Hoch-, Quer- und Quadratformat: Felder im Satzspiegel bzw. bis an den Anschnitt (nur Kanten,
    // die randlos sein sollen), Texte immer im Satzspiegel, Fotos überlappen sich nicht (ausser die verstreuten Polaroids),
    // ein Text über einem Foto liegt auf einer Farbfläche; benachbarte Felder stehen genau einen Abstand auseinander
    void basicLayoutsFitEveryPage()
    {
        using namespace basiclayout;
        QCOMPARE(int(all().size()), 325); // 40 Grundlayouts, 55 nach Anlass und Raster (17.12.), 150 mehr je Kategorie (18.12.), 80 mehr (19.12.)
        QHash<int, int> perGroup;
        QSet<QString> ids;
        for (const Layout& l : all()) {
            ++perGroup[int(l.group)];
            QVERIFY2(!ids.contains(l.id), qPrintable(l.id));
            ids.insert(l.id);
            QVERIFY2(!name(l).isEmpty() && l.keywords && *l.keywords, qPrintable(l.id));
            QCOMPARE(find(l.id), &l);
            if (l.group == Group::Photos)
                QVERIFY2(photoCount(l) >= 1 && photoCount(l) <= 16, qPrintable(l.id));
            if (l.group == Group::PhotoText || l.group == Group::ColorBlock)
                QVERIFY2(photoCount(l) >= 1 && std::any_of(l.fields.begin(), l.fields.end(), [](const Field& f) { return f.isText(); }), qPrintable(l.id));
            if (l.group == Group::Text)
                QVERIFY2(photoCount(l) == 0, qPrintable(l.id));
            if (l.group == Group::ColorBlock)
                QVERIFY2(std::any_of(l.fields.begin(), l.fields.end(), [](const Field& f) { return f.kind == Kind::Block; }), qPrintable(l.id));
        }
        QCOMPARE(perGroup.value(int(Group::Photos)), 30);
        QCOMPARE(perGroup.value(int(Group::PhotoText)), 31);
        QCOMPARE(perGroup.value(int(Group::Text)), 27);
        QCOMPARE(perGroup.value(int(Group::ColorBlock)), 32);
        QVERIFY(find(QStringLiteral("photos-3l")) && photoCount(*find(QStringLiteral("photos-3l"))) == 3); // D:\layouts.jpg
        QCOMPARE(inGroup(Group::Photos).first()->id, QStringLiteral("photos-3l"));

        struct PageCase {
            QSizeF size;
            QRectF margins;
        };
        const QList<PageCase> pages{
            {QSizeF(210, 297), QRectF(12.6, 12.6, 184.8, 271.8)},  // A4 hoch
            {QSizeF(297, 210), QRectF(20, 15, 257, 180)},          // A4 quer, ungleiche Ränder
            {QSizeF(200, 200), QRectF(12, 12, 176, 176)},          // Quadrat
            {QSizeF(85, 55), QRectF(3.3, 3.3, 78.4, 48.4)},        // Visitenkarte
        };
        const double bleed = 3.0;
        const double eps = 1e-6;
        for (const PageCase& pc : pages) {
            const double gap = std::clamp(std::min(pc.margins.width(), pc.margins.height()) * 0.02, 1.5, 6.0);
            const QRectF withBleed(-bleed, -bleed, pc.size.width() + 2 * bleed, pc.size.height() + 2 * bleed);
            for (const Layout& l : all()) {
                // Visitenkarte: nur Layouts, die überall passen oder für dieses Format gedacht sind (kein Brief auf 85 × 55 mm)
                if (pc.size == QSizeF(85, 55) && l.fits != FitAny && !suits(l, pc.size))
                    continue;
                const QString what = QStringLiteral("%1 auf %2×%3").arg(l.id).arg(pc.size.width()).arg(pc.size.height());
                const QList<Placed> placed = place(l, pc.size, pc.margins, bleed, gap);
                // Zahlteil der QR-Rechnung nur, wenn die Seite dafür reicht
                const bool bill = std::any_of(l.fields.begin(), l.fields.end(), [](const Field& f) { return f.kind == Kind::QrBill; });
                QCOMPARE(placed.size(), l.fields.size() - (bill && !qrBillFits(pc.size) ? 1 : 0));
                QList<QRectF> photos, blocks;
                for (const Placed& p : placed) {
                    const Field& f = p.field;
                    QVERIFY2(p.rect.width() > 1.0 && p.rect.height() > (f.kind == Kind::Rule ? 0.0 : 1.0), qPrintable(what));
                    const QRectF covered = p.outline.boundingRect();
                    QVERIFY2(withBleed.adjusted(-eps, -eps, eps, eps).contains(covered), qPrintable(what));
                    if (f.kind == Kind::QrBill)
                        continue; // am unteren Seitenrand, ausserhalb des Satzspiegels
                    // Kanten ohne Anschnitt bleiben im Satzspiegel; Kanten mit Anschnitt liegen genau am Rand des Anschnitts
                    auto check = [&](Qt::Edge edge, double value, double inner, double outer, bool low) {
                        if (f.bleed.testFlag(edge))
                            QVERIFY2(std::abs(value - outer) < eps, qPrintable(what + QStringLiteral(" Anschnitt")));
                        else
                            QVERIFY2(low ? value >= inner - eps : value <= inner + eps, qPrintable(what + QStringLiteral(" Satzspiegel")));
                    };
                    check(Qt::LeftEdge, covered.left(), pc.margins.left(), -bleed, true);
                    check(Qt::TopEdge, covered.top(), pc.margins.top(), -bleed, true);
                    check(Qt::RightEdge, covered.right(), pc.margins.right(), pc.size.width() + bleed, false);
                    check(Qt::BottomEdge, covered.bottom(), pc.margins.bottom(), pc.size.height() + bleed, false);
                    if (f.isText()) {
                        QVERIFY2(f.bleed == Qt::Edges(), qPrintable(what));
                        QVERIFY2(pc.margins.adjusted(-eps, -eps, eps, eps).contains(p.rect), qPrintable(what + QStringLiteral(" Text")));
                    }
                    if (f.kind == Kind::PhotoCircle)
                        QVERIFY(std::abs(p.rect.width() - p.rect.height()) < eps);
                    if (f.kind == Kind::Polaroid)
                        QVERIFY(std::abs(p.rect.height() / p.rect.width() - PolaroidRatio) < 1e-6);
                    if (f.isPhoto() && f.kind != Kind::Polaroid)
                        photos << p.rect;
                    if (f.kind == Kind::Block)
                        blocks << p.rect;
                }
                // Fotos überlappen sich nicht; benachbarte stehen genau einen Abstand (bzw. ohne Abstand an tight-Kanten)
                for (int a = 0; a < photos.size(); ++a)
                    for (int b = a + 1; b < photos.size(); ++b) {
                        const QRectF i = photos[a].intersected(photos[b]);
                        QVERIFY2(i.width() < eps || i.height() < eps, qPrintable(what + QStringLiteral(" Fotos überlappen")));
                    }
                // Text über einem Foto: nur auf einer Farbfläche
                for (const Placed& p : placed) {
                    if (!p.field.isText())
                        continue;
                    for (const QRectF& ph : std::as_const(photos)) {
                        const QRectF i = p.rect.intersected(ph);
                        if (i.width() < eps || i.height() < eps)
                            continue;
                        const bool onBlock = std::any_of(blocks.begin(), blocks.end(), [&](const QRectF& b) { return b.adjusted(-eps, -eps, eps, eps).contains(p.rect); });
                        QVERIFY2(onBlock, qPrintable(what + QStringLiteral(" Text auf Foto")));
                    }
                }
            }
        }
        // Abstand: zwei Fotos nebeneinander stehen genau gap auseinander und füllen den Satzspiegel
        {
            const QRectF m(10, 10, 190, 277);
            const QList<Placed> two = place(*find(QStringLiteral("photos-2h")), QSizeF(210, 297), m, 3.0, 4.0);
            QCOMPARE(two.size(), 2);
            QVERIFY(std::abs(two[1].rect.left() - two[0].rect.right() - 4.0) < eps);
            QVERIFY(std::abs(two[0].rect.left() - 10) < eps && std::abs(two[1].rect.right() - 200) < eps);
            QVERIFY(std::abs(two[0].rect.top() - 10) < eps && std::abs(two[0].rect.bottom() - 287) < eps);
            // randlos: ein Foto über die Seite samt Anschnitt
            const QList<Placed> full = place(*find(QStringLiteral("photos-1-full")), QSizeF(210, 297), m, 3.0, 4.0);
            QCOMPARE(full.first().rect, QRectF(-3, -3, 216, 303));
            // Farbband ohne Abstand am Foto (tight)
            const QList<Placed> band = place(*find(QStringLiteral("color-bottom")), QSizeF(210, 297), m, 3.0, 4.0);
            QVERIFY(std::abs(band[0].rect.bottom() - band[1].rect.top()) < eps);
            QCOMPARE(band[1].rect.bottom(), 300.0);
            // Polaroids: gedrehte Karten bleiben im Satzspiegel
            for (const Placed& p : place(*find(QStringLiteral("photos-polaroids")), QSizeF(210, 297), m, 3.0, 4.0)) {
                QVERIFY(p.field.angle != 0.0);
                QVERIFY(m.adjusted(-eps, -eps, eps, eps).contains(p.outline.boundingRect()));
                QVERIFY(p.outline.boundingRect().width() > p.rect.width()); // wirklich gedreht
            }
        }
    }

    // --- Tabellenstil, Etiketten, Bildzellen; Diagramme 100 % und Halbkreis (ROKA 15.12.2026, Elemente Runde 3) ----------

    // Tabellenstil: Rollen der Zeilen, Farben aus der Akzentfarbe, eigene Zellfarben gehen vor, Linienarten, runde Ecken
    void tableLookRolesColorsAndLines()
    {
        TableObject t(QSizeF(90, 42), 6, 3);
        QVERIFY(!t.look().active());
        QCOMPARE(t.rowRole(0), TableObject::RowRole::Body);
        QVERIFY(!t.lookFill(0, 0));
        const QHash<int, QPainterPath> plain = t.borderPaths();
        const Color accent(0x13, 0x8d, 0x90);
        TableObject::Look look;
        look.accent = accent;
        look.titleRows = 1;
        look.headerRows = 1;
        look.bands = true;
        look.totalRows = 1;
        look.firstColumn = true;
        look.lines = TableObject::Lines::Rows;
        t.setLook(look);
        using R = TableObject::RowRole;
        QCOMPARE(t.rowRole(0), R::Title);
        QCOMPARE(t.rowRole(1), R::Header);
        QCOMPARE(t.rowRole(2), R::Body);
        QCOMPARE(t.rowRole(3), R::Band);
        QCOMPARE(t.rowRole(4), R::Body);
        QCOMPARE(t.rowRole(5), R::Total);
        // Titel kräftig mit weisser Schrift, Kopf (mit Titel) hell getönt, Streifen und Summe getönt
        QCOMPARE(t.lookFill(0, 1), std::optional<Color>(accent));
        QCOMPARE(t.lookTextColor(0, 1), std::optional<Color>(Color(255, 255, 255)));
        QCOMPARE(t.lookFill(1, 0), std::optional<Color>(TableObject::tint(accent, 0.8)));
        QVERIFY(!t.lookTextColor(1, 0));
        QCOMPARE(t.lookFill(3, 2), std::optional<Color>(TableObject::tint(accent, 0.91)));
        QVERIFY(!t.lookFill(2, 2));
        QCOMPARE(t.lookFill(5, 0), std::optional<Color>(TableObject::tint(accent, 0.84)));
        QVERIFY(t.lookBold(1, 2) && t.lookBold(5, 2) && t.lookBold(2, 0) && !t.lookBold(2, 1));
        // Gezeigte Füllung: der Stil; eine eigene Zellfarbe geht vor
        t.setCellText(3, 1, QStringLiteral("x"));
        QCOMPARE(t.shownFill(3, 1), std::optional<Color>(TableObject::tint(accent, 0.91)));
        t.setCellFill(3, 1, Color(255, 0, 0));
        QCOMPARE(t.shownFill(3, 1), std::optional<Color>(Color(255, 0, 0)));
        // Ohne Titel ist der Kopf kräftig (helle Schrift auf dunklem Akzent, dunkle auf hellem)
        look.titleRows = 0;
        t.setLook(look);
        QCOMPARE(t.lookFill(0, 0), std::optional<Color>(accent));
        QCOMPARE(t.lookTextColor(0, 0), std::optional<Color>(Color(255, 255, 255)));
        QCOMPARE(TableObject::inkOn(Color(0xf6, 0xd3, 0x65)), Color(0x1f, 0x29, 0x37));
        // Neue Zeilen folgen dem Stil (Streifen nach Lage, die Summe bleibt die letzte Zeile)
        t.insertRow(3);
        QCOMPARE(t.rows(), 7);
        QCOMPARE(t.rowRole(6), R::Total);
        QCOMPARE(t.rowRole(2), R::Band);
        // Linien: nur waagrechte im Innern; keine; Rahmen und waagrecht; nur unter dem Kopf
        auto segments = [](const QPainterPath& p, bool vertical) {
            int n = 0;
            for (int i = 0; i + 1 < p.elementCount(); ++i)
                if (p.elementAt(i).isMoveTo() && p.elementAt(i + 1).isLineTo()) {
                    const bool v = std::abs(p.elementAt(i).x - p.elementAt(i + 1).x) < 1e-9;
                    n += v == vertical ? 1 : 0;
                }
            return n;
        };
        QCOMPARE(segments(plain.value(0), true), 6 * 4);
        QHash<int, QPainterPath> paths = t.borderPaths();
        QCOMPARE(segments(paths.value(0), true), 0);
        QCOMPARE(segments(paths.value(0), false), 6 * 3); // 6 Grenzen zwischen 7 Zeilen, je 3 Spalten
        look.lines = TableObject::Lines::None;
        t.setLook(look);
        QVERIFY(t.borderPaths().value(0).isEmpty());
        look.lines = TableObject::Lines::FrameRows;
        t.setLook(look);
        paths = t.borderPaths();
        QCOMPARE(segments(paths.value(0), true), 2 * 7);
        QCOMPARE(segments(paths.value(0), false), 8 * 3);
        look.lines = TableObject::Lines::Header;
        t.setLook(look);
        paths = t.borderPaths();
        QCOMPARE(segments(paths.value(0), false), 2 * 3); // unter dem Kopf, über der Summe
        // Eigene Rahmen einer Zelle bleiben in jeder Linienart
        t.setCellBorder(3, 1, 2, 4);
        QVERIFY(!t.borderPaths().value(4).isEmpty());
        // Runde Ecken: Umriss gerundet, der äussere Rahmen ist ein Stück
        look.lines = TableObject::Lines::FrameRows;
        look.radius = 3.0;
        t.setLook(look);
        QVERIFY(!t.outline().contains(QPointF(0.2, 0.2)));
        QVERIFY(t.outline().contains(QPointF(45, 21)));
    }

    // Etiketten (Status): Marke um den Text, Zelle selbst im Stil; Bildzellen; Speichern und Laden, ältere Dateien
    void tableChipsPicturesAndSaving()
    {
        TableObject t(QSizeF(80, 30), 3, 2);
        CharFormat f(QStringLiteral("DejaVu Sans"), 10);
        t.setTextFormat(f);
        t.setCellText(1, 1, QStringLiteral("Erledigt"));
        t.setCellFill(1, 1, Color(0xdc, 0xf3, 0xe4));
        t.setCellChip(1, 1, true);
        t.setCellFormat(1, 1, false, 1, 1);
        QVERIFY(!t.shownFill(1, 1)); // ohne Stil: keine Zellfarbe, die Farbe gehört der Marke
        const QList<std::pair<QPainterPath, Color>> chips = t.chipShapes();
        QCOMPARE(chips.size(), 1);
        QCOMPARE(chips.first().second, Color(0xdc, 0xf3, 0xe4));
        const QRectF pill = chips.first().first.boundingRect();
        const QRectF cell = t.cellRect(1, 1);
        QVERIFY2(cell.contains(pill), qPrintable(QStringLiteral("%1 %2").arg(pill.width()).arg(cell.width())));
        QVERIFY(pill.width() < cell.width() * 0.9 && pill.height() < cell.height());
        // Der Text steht in der Marke
        QRectF ink;
        for (const TextObject::Piece& piece : t.textPieces())
            ink = ink.united(piece.path.boundingRect());
        QVERIFY2(pill.contains(ink), qPrintable(QStringLiteral("%1,%2 %3x%4").arg(ink.x()).arg(ink.y()).arg(ink.width()).arg(ink.height())));
        // Bildzelle: Fläche ohne Innenabstand, Bildschlüssel fürs Speichern
        t.setCellPicture(2, 0, true);
        QVERIFY(t.cell(2, 0).picture && t.cell(2, 0).image.isEmpty());
        QVERIFY(t.cellRect(2, 0).contains(t.pictureRect(2, 0)) && t.pictureRect(2, 0).width() < t.cellRect(2, 0).width());
        t.setCellImage(2, 0, QStringLiteral("abc123"));
        QCOMPARE(t.imageKeys(), QStringList{QStringLiteral("abc123")});
        TableObject::Look look;
        look.accent = Color(0x4a, 0x42, 0xc8);
        look.headerRows = 1;
        look.totalRows = 1;
        look.lines = TableObject::Lines::Header;
        look.radius = 2.5;
        t.setLook(look);
        // Speichern und Laden
        const QJsonObject json = serial::toJson(t);
        QCOMPARE(json.value(QStringLiteral("look")).toObject().value(QStringLiteral("lines")).toString(), QStringLiteral("header"));
        std::unique_ptr<Node> back = serial::fromJson(json);
        auto* r = node_cast<TableObject>(back.get());
        QVERIFY(r);
        QVERIFY(r->look() == look);
        QVERIFY(r->cell(1, 1).chip);
        QVERIFY(r->cell(2, 0).picture);
        QCOMPARE(r->cell(2, 0).image, QStringLiteral("abc123"));
        QVERIFY(r->sameContent(t));
        // Ältere Datei ohne Stil und Etikett: wie bisher
        QJsonObject old = json;
        old.remove(QStringLiteral("look"));
        QJsonArray cells = old.value(QStringLiteral("cells")).toArray();
        for (int i = 0; i < cells.size(); ++i) {
            QJsonObject c = cells[i].toObject();
            c.remove(QStringLiteral("chip"));
            c.remove(QStringLiteral("picture"));
            c.remove(QStringLiteral("imageKey"));
            cells[i] = c;
        }
        old[QStringLiteral("cells")] = cells;
        back = serial::fromJson(old);
        r = node_cast<TableObject>(back.get());
        QVERIFY(r && !r->look().active() && !r->cell(1, 1).chip && !r->cell(2, 0).picture);
        QCOMPARE(r->shownFill(1, 1), std::optional<Color>(Color(0xdc, 0xf3, 0xe4)));
        // Ohne Stil schreibt die Tabelle keinen Eintrag «look» (Dateien bleiben wie bisher)
        TableObject fresh(QSizeF(20, 10), 2, 2);
        QVERIFY(!serial::toJson(fresh).contains(QStringLiteral("look")));
    }

    // 100 % gestapelt, Teilkreis (Halbring, Tacho): reine Rechnung und Zeichnung, Speichern
    void chartPercentAndHalfCircle()
    {
        chart::Data d;
        d.categories = {QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")};
        d.series << chart::Series{QStringLiteral("x"), {30, 10, 0}} << chart::Series{QStringLiteral("y"), {70, -30, 0}}
                 << chart::Series{QStringLiteral("z"), {chart::empty(), 60, 0}};
        const chart::Data p = chart::percentData(d);
        QCOMPARE(p.value(0, 0), 30.0);
        QCOMPARE(p.value(1, 0), 70.0);
        QVERIFY(chart::isEmpty(p.value(2, 0)));
        QCOMPARE(p.value(0, 1), 10.0);
        QCOMPARE(p.value(1, 1), -30.0); // Vorzeichen bleibt, Summe der Beträge 100
        QCOMPARE(p.value(2, 1), 60.0);
        QCOMPARE(p.value(0, 2), 0.0);
        // Bögen: Halbkreis oben (9 bis 3 Uhr über 12), ganzer Ring, Viertel mit Mittelpunkt
        auto near = [](const QRectF& a, const QRectF& b) {
            return std::abs(a.left() - b.left()) < 1e-6 && std::abs(a.top() - b.top()) < 1e-6 && std::abs(a.width() - b.width()) < 1e-6
                   && std::abs(a.height() - b.height()) < 1e-6;
        };
        QVERIFY(near(chart::arcBounds(270, 180, 0.0), QRectF(-1, -1, 2, 1)));
        QVERIFY(near(chart::arcBounds(0, 360, 0.5), QRectF(-1, -1, 2, 2)));
        QVERIFY(near(chart::arcBounds(0, 90, 0.0), QRectF(0, -1, 1, 1)));
        const auto angles = chart::pieAngles({1, 1, 2}, 270.0, 180.0);
        QCOMPARE(angles[0].first, 270.0);
        QCOMPARE(angles[0].second, 45.0);
        QCOMPARE(angles[2].first, 360.0);
        QCOMPARE(angles[2].second, 90.0);
        // 100 %: alle Säulen gleich hoch
        ChartObject c;
        c.setSize(QSizeF(120, 80));
        c.setFontFamily(QStringLiteral("DejaVu Sans"));
        c.setStacked(true);
        c.setPercent(true);
        const ChartObject::Drawing& draw = c.drawing();
        const QList<double> totalsUp = chart::stackTotals(c.data(), true);
        QVERIFY(totalsUp[0] != totalsUp[1]);
        double top0 = 1e9, top1 = 1e9;
        for (const QList<QPainterPath>& series : draw.marks)
            for (int i = 0; i < series.size(); ++i)
                (i == 0 ? top0 : top1) = std::min(i == 0 ? top0 : top1, series[i].boundingRect().top());
        QVERIFY2(std::abs(top0 - top1) < 0.05, qPrintable(QStringLiteral("%1 %2").arg(top0).arg(top1)));
        // Halbring: die Zeichenfläche ist doppelt so breit wie hoch
        ChartObject half;
        half.setKind(chart::Kind::Donut);
        half.setData(chart::sampleData(chart::Kind::Donut));
        half.setSize(QSizeF(100, 100));
        half.setLegend(ChartObject::Legend::None);
        half.setSweep(180.0);
        half.setStartAngle(270.0);
        const QRectF plot = half.drawing().plot;
        QVERIFY2(std::abs(plot.width() - 2.0 * plot.height()) < 0.05, qPrintable(QStringLiteral("%1 x %2").arg(plot.width()).arg(plot.height())));
        QCOMPARE(half.propertyValue(QStringLiteral("chartHalf")).toBool(), true);
        // Tacho: Fortschritt als Halbring, die Marke reicht nicht unter die Mitte
        ChartObject gauge;
        gauge.setKind(chart::Kind::Progress);
        gauge.setData(chart::sampleData(chart::Kind::Progress));
        gauge.setSize(QSizeF(80, 50));
        gauge.setFontFamily(QStringLiteral("DejaVu Sans"));
        QVERIFY(gauge.setPropertyValue(QStringLiteral("chartHalf"), true));
        QCOMPARE(gauge.sweep(), 180.0);
        QCOMPARE(gauge.drawing().marks.value(0).size(), 1);
        // Speichern und Laden; ältere Dateien: ganzer Kreis, nicht 100 %
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(c));
        QVERIFY(node_cast<ChartObject>(back.get())->percent());
        back = serial::fromJson(serial::toJson(gauge));
        QCOMPARE(node_cast<ChartObject>(back.get())->sweep(), 180.0);
        QJsonObject old = serial::toJson(gauge);
        old.remove(QStringLiteral("sweep"));
        old.remove(QStringLiteral("percent"));
        back = serial::fromJson(old);
        QCOMPARE(node_cast<ChartObject>(back.get())->sweep(), 360.0);
        QVERIFY(!node_cast<ChartObject>(back.get())->percent());
        QVERIFY(!serial::toJson(ChartObject()).contains(QStringLiteral("sweep")));
    }

    // 3D (ROKA 19.12.2026): Projektion und Sichtbarkeit, Körper (Umriss, Licht, Flächen), Bänder, Malreihenfolge von hinten
    // nach vorne; Speichern und Laden, ältere Dateien ohne die Schlüssel laden flach
    void chart3D()
    {
        namespace d3 = chart::d3;
        const d3::Oblique view = d3::Oblique::fromTilt(30.0);
        QVERIFY(view.kx > view.ky && view.ky > 0.0);
        QVERIFY(view.faces({0, 0, -1}) && view.faces({0, -1, 0}) && view.faces({1, 0, 0}));  // vorne, oben, rechts
        QVERIFY(!view.faces({0, 0, 1}) && !view.faces({0, 1, 0}) && !view.faces({-1, 0, 0})); // hinten, unten, links
        QVERIFY(d3::Oblique::fromTilt(60.0).ky > view.ky); // steiler: mehr von oben
        // Licht von links oben vorne: Deckfläche heller, rechte Seite dunkler, die Vorderseite behält die Farbe
        const Color base(0x2f, 0x6f, 0xb3);
        QCOMPARE(d3::shade(base, {0, 0, -1}, {0, 0, -1}), base);
        QVERIFY(chart::luminance(d3::shade(base, {0, -1, 0}, {0, 0, -1})) > chart::luminance(base));
        QVERIFY(chart::luminance(d3::shade(base, {1, 0, 0}, {0, 0, -1})) < chart::luminance(base));
        // Quader: Unterlage, dann Vorderseite, Deckfläche und rechte Seite; Umriss von vorne links unten bis hinten rechts oben
        d3::BodySpec spec;
        spec.from = 50.0;
        spec.to = 10.0;
        spec.across = 20.0;
        spec.halfWidth = 5.0;
        spec.z0 = 0.0;
        spec.z1 = 10.0;
        QPainterPath outline;
        QList<d3::Face> faces = d3::body(d3::Body::Box, spec, base, view, &outline);
        QCOMPARE(faces.size(), 4);
        auto near = [](double a, double b) { return std::abs(a - b) < 0.02; };
        QRectF r = outline.boundingRect();
        QVERIFY2(near(r.left(), 15.0) && near(r.right(), 25.0 + view.kx * 10.0) && near(r.top(), 10.0 - view.ky * 10.0) && near(r.bottom(), 50.0),
                 qPrintable(QStringLiteral("%1 %2 %3 %4").arg(r.left()).arg(r.right()).arg(r.top()).arg(r.bottom())));
        int exact = 0;
        for (const d3::Face& f : faces)
            exact += f.color == base ? 1 : 0;
        QCOMPARE(exact, 1); // nur die Vorderseite in der Reihenfarbe
        // Säule nach unten (negativer Wert): die Deckfläche liegt oben an der Null
        std::swap(spec.from, spec.to);
        QCOMPARE(d3::body(d3::Body::Box, spec, base, view).size(), 4);
        std::swap(spec.from, spec.to);
        // Zylinder: Breite der Ellipse aus Breite und Tiefe; Mantel in Streifen, oben der Deckel
        faces = d3::body(d3::Body::Cylinder, spec, base, view, &outline);
        QVERIFY(faces.size() > 6);
        r = outline.boundingRect();
        const double halfX = std::hypot(5.0, view.kx * 5.0);
        QVERIFY2(near(r.center().x(), 20.0 + view.kx * 5.0) && near(r.width(), 2.0 * halfX), qPrintable(QString::number(r.width())));
        // Kegel: Spitze zuoberst, kein Deckel
        faces = d3::body(d3::Body::Cone, [&] { d3::BodySpec c = spec; c.scaleTo = 0.0; return c; }(), base, view, &outline);
        QVERIFY(near(outline.boundingRect().top(), 10.0 - view.ky * 5.0));
        // Pyramide: zwei sichtbare Seiten (vorne, rechts) und die Unterlage
        faces = d3::body(d3::Body::Pyramid, [&] { d3::BodySpec c = spec; c.scaleTo = 0.0; return c; }(), base, view, &outline);
        QCOMPARE(faces.size(), 3);
        // Band aus einem Quadrat: Unterlage, Seiten (oben, rechts), Vorderseite zuletzt
        const QPolygonF square{QPointF(0, 0), QPointF(10, 0), QPointF(10, 10), QPointF(0, 10)};
        faces = d3::prism(square, 2.0, 6.0, base, view);
        QCOMPARE(faces.size(), 4);
        QCOMPARE(faces.last().color, base);
        r = faces.last().path.boundingRect();
        QVERIFY(near(r.left(), 2 * view.kx) && near(r.top(), -2 * view.ky) && near(r.width(), 10) && near(r.height(), 10));
        // Gerundete Kurve als Vieleck
        QPainterPath arc;
        arc.moveTo(0, 0);
        arc.cubicTo(10, 0, 10, 10, 20, 10);
        QVERIFY(d3::flatten(arc).size() > 8);

        // Säulen in 3D: Wände zuerst, Körper von links nach rechts (gruppiert: je Kategorie die Reihen nebeneinander)
        ChartObject c;
        c.setSize(QSizeF(120, 80));
        c.setFontFamily(QStringLiteral("DejaVu Sans"));
        c.setLegend(ChartObject::Legend::None); // sonst kommen die Farbfelder der Legende zuerst
        const ChartObject::Drawing flat = c.drawing();
        c.setThreeD(true);
        const ChartObject::Drawing& d = c.drawing();
        QCOMPARE(d.marks.size(), 2);
        QCOMPARE(d.marks[0].size(), c.data().categoryCount());
        for (int i = 0; i < 3; ++i)
            QVERIFY(d.shapes[i].fill && chart::luminance(*d.shapes[i].fill) > 0.7); // linke Wand, Rückwand, Boden
        QList<double> fronts;
        for (const ChartObject::Shape& sh : d.shapes)
            if (sh.fill && (*sh.fill == c.color(0) || *sh.fill == c.color(1)))
                fronts << sh.path.boundingRect().center().x();
        QCOMPARE(fronts.size(), 2 * c.data().categoryCount());
        QVERIFY(std::is_sorted(fronts.begin(), fronts.end()));
        // Höhere Werte, höhere Säulen; alles im Rahmen, Begrenzung und Fangen am Rahmen
        const QRectF frame(QPointF(-0.3, -0.3), c.size() + QSizeF(0.6, 0.6));
        QVERIFY(frame.contains(d.all.boundingRect()));
        for (const QList<QPainterPath>& series : d.marks)
            for (const QPainterPath& m : series)
                QVERIFY(!m.isEmpty() && frame.contains(m.boundingRect()));
        QVERIFY(d.plot.width() > 50.0 && flat.plot.isValid());
        // Balken: von unten nach oben gemalt
        c.setKind(chart::Kind::Bar);
        fronts.clear();
        for (const ChartObject::Shape& sh : c.drawing().shapes)
            if (sh.fill && (*sh.fill == c.color(0) || *sh.fill == c.color(1)))
                fronts << -sh.path.boundingRect().center().y();
        QVERIFY(std::is_sorted(fronts.begin(), fronts.end()));
        // Kegel gestapelt: Stümpfe eines Kegels, der oberste Teil endet in der Spitze
        c.setKind(chart::Kind::Column);
        c.setStacked(true);
        c.setBodyShape(ChartObject::BodyShape::Cone);
        const QRectF lower = c.drawing().marks[0][0].boundingRect(), upper = c.drawing().marks[1][0].boundingRect();
        QVERIFY(upper.width() < lower.width() && upper.bottom() <= lower.bottom());
        // Kreis in 3D: zuerst die Wände (dunkler), zuletzt die Deckflächen in den Farben der Stücke
        ChartObject pie;
        pie.setKind(chart::Kind::Pie);
        pie.setData(chart::sampleData(chart::Kind::Pie));
        pie.setSize(QSizeF(100, 70));
        pie.setLegend(ChartObject::Legend::None);
        pie.setThreeD(true);
        const int slices = pie.data().categoryCount();
        const QList<ChartObject::Shape>& shapes = pie.drawing().shapes;
        QVERIFY(shapes.size() > slices * 2);
        int exactTops = 0;
        for (int i = 0; i < shapes.size(); ++i)
            for (int k = 0; k < slices; ++k)
                exactTops += shapes[i].fill && *shapes[i].fill == pie.color(k) ? 1 : 0;
        QCOMPARE(exactTops, slices); // die Wände sind alle dunkler
        for (int i = 0; i < slices; ++i)
            QCOMPARE(*shapes[shapes.size() - slices + i].fill, pie.color(i));
        // geneigt: breiter als hoch; herausgezogen: das erste Stück rückt von den anderen weg
        const QRectF plotTilted = pie.drawing().plot;
        QVERIFY(plotTilted.width() > plotTilted.height() * 1.2);
        auto spread = [&pie] {
            const ChartObject::Drawing& pd = pie.drawing();
            return QLineF(pd.marks[0].first().boundingRect().center(), pd.marks[2].first().boundingRect().center()).length() / pd.plot.width();
        };
        const double together = spread();
        pie.setExplode(20.0);
        pie.setExplodeSlice(0);
        QVERIFY2(spread() > together + 0.03, qPrintable(QStringLiteral("%1 %2").arg(spread()).arg(together)));
        // Flächen als Bänder: die grösste Reihe ganz hinten (zuerst gemalt)
        ChartObject area;
        area.setKind(chart::Kind::Area);
        area.setData(chart::sampleData(chart::Kind::Area));
        area.setSize(QSizeF(120, 80));
        area.setThreeD(true);
        QCOMPARE(area.drawing().marks.size(), area.data().seriesCount());
        QVERIFY(!area.drawing().marks[0].isEmpty() && !area.drawing().marks[1].isEmpty());
        // Fortschritt bleibt flach
        ChartObject progress;
        progress.setKind(chart::Kind::Progress);
        progress.setThreeD(true);
        QVERIFY(!progress.drawsThreeD());
        QVERIFY(!progress.propertyValue(QStringLiteral("chart3d")).isNull());

        // Speichern und Laden; Kopieren der Einstellungen; Eigenschaften
        ChartObject saved;
        saved.setThreeD(true);
        saved.setDepth(70.0);
        saved.setTilt(45.0);
        saved.setBodyShape(ChartObject::BodyShape::Pyramid);
        saved.setExplode(12.0);
        saved.setExplodeSlice(1);
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(saved));
        auto* r3 = node_cast<ChartObject>(back.get());
        QVERIFY(r3);
        QVERIFY(r3->threeD());
        QCOMPARE(r3->depth(), 70.0);
        QCOMPARE(r3->tilt(), 45.0);
        QCOMPARE(r3->bodyShape(), ChartObject::BodyShape::Pyramid);
        QCOMPARE(r3->explode(), 12.0);
        QCOMPARE(r3->explodeSlice(), 1);
        ChartObject copy;
        copy.copyChartFrom(saved);
        QVERIFY(copy.threeD() && copy.bodyShape() == ChartObject::BodyShape::Pyramid && copy.explodeSlice() == 1);
        QJsonObject old = serial::toJson(saved);
        for (const char* key : {"threeD", "depth", "tilt", "bodyShape", "explode", "explodeSlice"})
            old.remove(QLatin1String(key));
        back = serial::fromJson(old);
        r3 = node_cast<ChartObject>(back.get());
        QVERIFY(!r3->threeD());
        QCOMPARE(r3->depth(), 50.0);
        QCOMPARE(r3->tilt(), 30.0);
        QCOMPARE(r3->bodyShape(), ChartObject::BodyShape::Box);
        QCOMPARE(r3->explode(), 0.0);
        QCOMPARE(r3->explodeSlice(), -1);
        const QJsonObject plain = serial::toJson(ChartObject());
        for (const char* key : {"threeD", "depth", "tilt", "bodyShape", "explode", "explodeSlice"})
            QVERIFY2(!plain.contains(QLatin1String(key)), key);
        // Flach unverändert: ohne 3D dieselbe Zeichnung wie vorher
        ChartObject again;
        again.setSize(QSizeF(120, 80));
        again.setFontFamily(QStringLiteral("DejaVu Sans"));
        again.setLegend(ChartObject::Legend::None);
        again.setThreeD(true);
        again.setThreeD(false);
        QCOMPARE(again.drawing().shapes.size(), flat.shapes.size());
        QCOMPARE(again.drawing().all.boundingRect(), flat.all.boundingRect());
        QVERIFY(saved.setPropertyValue(QStringLiteral("chartShape"), 1));
        QCOMPARE(saved.bodyShape(), ChartObject::BodyShape::Cylinder);
        QVERIFY(saved.setPropertyValue(QStringLiteral("chartTilt"), 95.0));
        QCOMPARE(saved.tilt(), 80.0);
        QVERIFY(saved.setPropertyValue(QStringLiteral("chartExplodeSlice"), 0));
        QCOMPARE(saved.explodeSlice(), -1);
    }

    // --- Links und Alternativtext (Teil D, ROKA 15.12.2026) ---------------------------------------------------------

    // Adressen: Eingaben werden zu gespeicherten Links, andere Schemata nie
    void hyperlinkAddresses()
    {
        using namespace hyperlink;
        QCOMPARE(normalized(QStringLiteral("www.tangenta.ch")), QStringLiteral("https://www.tangenta.ch"));
        QCOMPARE(normalized(QStringLiteral("  https://tangenta.ch/de/download.html  ")), QStringLiteral("https://tangenta.ch/de/download.html"));
        QCOMPARE(normalized(QStringLiteral("http://beispiel.ch:8080/a?b=c")), QStringLiteral("http://beispiel.ch:8080/a?b=c"));
        QCOMPARE(normalized(QStringLiteral("info@tangenta.ch")), QStringLiteral("mailto:info@tangenta.ch"));
        QCOMPARE(normalized(QStringLiteral("mailto:a.b@c.ch?subject=Anmeldung")), QStringLiteral("mailto:a.b@c.ch?subject=Anmeldung"));
        QCOMPARE(normalized(QStringLiteral("+41 71 123 45 67")), QStringLiteral("tel:+41711234567"));
        QCOMPARE(normalized(QStringLiteral("071 / 123 45-67"), Kind::Phone), QStringLiteral("tel:0711234567"));
        QCOMPARE(normalized(QStringLiteral("3"), Kind::Page), QStringLiteral("#seite-3"));
        QCOMPARE(normalized(QStringLiteral("#seite-12")), QStringLiteral("#seite-12"));
        QCOMPARE(normalized(QStringLiteral("tangenta.ch"), Kind::Web), QStringLiteral("https://tangenta.ch"));
        QCOMPARE(normalized(QStringLiteral("name@x.ch"), Kind::Mail), QStringLiteral("mailto:name@x.ch"));
        // ungültig oder gefährlich
        for (const QString& bad : {QStringLiteral("javascript:alert(1)"), QStringLiteral("javascript:a.b"), QStringLiteral("file:///C:/x.pdf"),
                                   QStringLiteral("data:text/html,x"), QStringLiteral("hallo welt"), QStringLiteral("ftp://x.ch"), QString(),
                                   QStringLiteral("12")})
            QVERIFY2(normalized(bad).isEmpty(), qPrintable(bad));
        QVERIFY(normalized(QStringLiteral("kein-at.ch"), Kind::Mail).isEmpty());
        QVERIFY(normalized(QStringLiteral("0"), Kind::Page).isEmpty());
        // Arten, Anzeige, Seiten
        QCOMPARE(kind(QStringLiteral("https://x.ch")), Kind::Web);
        QCOMPARE(kind(QStringLiteral("mailto:a@b.ch")), Kind::Mail);
        QCOMPARE(kind(QStringLiteral("tel:+41")), Kind::Phone);
        QCOMPARE(kind(QStringLiteral("#seite-2")), Kind::Page);
        QCOMPARE(kind(QStringLiteral("javascript:x")), Kind::Invalid);
        QVERIFY(isValid(QStringLiteral("https://www.tangenta.ch")));
        QVERIFY(!isValid(QStringLiteral("www.tangenta.ch"))); // gespeichert wird nur die Normalform
        QCOMPARE(displayText(QStringLiteral("mailto:info@tangenta.ch?subject=x")), QStringLiteral("info@tangenta.ch"));
        QCOMPARE(displayText(QStringLiteral("tel:+41711234567")), QStringLiteral("+41711234567"));
        QCOMPARE(displayText(QStringLiteral("#seite-4")), QStringLiteral("Seite 4"));
        QCOMPARE(pageIndex(QStringLiteral("#seite-4")), std::optional<int>(3));
        QCOMPARE(pageIndex(QStringLiteral("https://x.ch")), std::nullopt);
        QCOMPARE(pageUrl(0), QStringLiteral("#seite-1"));
        // Blitzkorrektur: Adresse am Ende, ohne Satzzeichen und Klammern
        std::optional<Found> f = trailingAddress(QStringLiteral("Anmeldung unter www.tangenta.ch."));
        QVERIFY(f);
        QCOMPARE(f->start, 16);
        QCOMPARE(f->length, 15);
        QCOMPARE(f->url, QStringLiteral("https://www.tangenta.ch"));
        f = trailingAddress(QStringLiteral("Mail (info@tangenta.ch)"));
        QVERIFY(f);
        QCOMPARE(f->url, QStringLiteral("mailto:info@tangenta.ch"));
        QCOMPARE(f->start, 6);
        f = trailingAddress(QStringLiteral("«https://tangenta.ch/a»"));
        QVERIFY(f);
        QCOMPARE(f->url, QStringLiteral("https://tangenta.ch/a"));
        QVERIFY(!trailingAddress(QStringLiteral("Das ist z.B. ein Satz")));
        QVERIFY(!trailingAddress(QStringLiteral("tangenta.ch"))); // ohne www. oder Schema kein Link beim Tippen
        QVERIFY(!trailingAddress(QString()));
    }

    // Link und Alternativtext an Objekten und Textstellen: Datei, QTextDocument und ältere Dateien ohne die Angaben
    void hyperlinkAltTextRoundTrip()
    {
        RectangleObject r(QSizeF(20, 10));
        r.setHyperlink(QStringLiteral("https://www.tangenta.ch"));
        r.setAltText(QStringLiteral("Logo der Firma"));
        std::unique_ptr<Node> back = serial::fromJson(serial::toJson(r));
        auto* rb = node_cast<RectangleObject>(back.get());
        QVERIFY(rb);
        QCOMPARE(rb->hyperlink(), QStringLiteral("https://www.tangenta.ch"));
        QCOMPARE(rb->altText(), QStringLiteral("Logo der Firma"));
        // ohne Angaben: nichts gespeichert, nichts gelesen (Dateien älterer Versionen)
        RectangleObject plain(QSizeF(5, 5));
        const QJsonObject json = serial::toJson(plain);
        QVERIFY(!json.contains(QStringLiteral("hyperlink")) && !json.contains(QStringLiteral("altText")));
        back = serial::fromJson(json);
        QVERIFY(node_cast<DrawObject>(back.get())->hyperlink().isEmpty() && node_cast<DrawObject>(back.get())->altText().isEmpty());
        // Bild
        QImage pixels(4, 4, QImage::Format_RGB32);
        pixels.fill(Qt::red);
        ImageObject img(imagepool::addImage(pixels), QSizeF(10, 10));
        img.setAltText(QStringLiteral("Rotes Quadrat"));
        back = serial::fromJson(serial::toJson(img));
        QCOMPARE(node_cast<ImageObject>(back.get())->altText(), QStringLiteral("Rotes Quadrat"));
        // Tabelle: ihr «link» (Tabellenquelle) bleibt etwas anderes als der Hyperlink
        TableObject table;
        table.setHyperlink(QStringLiteral("mailto:a@b.ch"));
        back = serial::fromJson(serial::toJson(table));
        QCOMPARE(node_cast<TableObject>(back.get())->hyperlink(), QStringLiteral("mailto:a@b.ch"));
        QVERIFY(node_cast<TableObject>(back.get())->link().isEmpty());

        // Textstelle: im Zeichenformat, als Anker im QTextDocument
        const QString family = QFontDatabase::families().contains(QStringLiteral("DejaVu Sans")) ? QStringLiteral("DejaVu Sans")
                                                                                                 : QFontDatabase::families().value(0);
        CharFormat linked(family, 12);
        linked.hyperlink = QStringLiteral("https://tangenta.ch");
        const QTextCharFormat qt = TextObject::toQtFormat(linked);
        QVERIFY(qt.isAnchor());
        QCOMPARE(qt.anchorHref(), QStringLiteral("https://tangenta.ch"));
        QCOMPARE(TextObject::fromQtFormat(qt).hyperlink, QStringLiteral("https://tangenta.ch"));
        QVERIFY(TextObject::fromQtFormat(TextObject::toQtFormat(CharFormat(family, 12))).hyperlink.isEmpty());
        TextObject t(TextObject::Kind::Paragraph, QSizeF(80, 40));
        TextParagraph par;
        par.runs << TextRun{QStringLiteral("Mehr unter "), CharFormat(family, 12)} << TextRun{QStringLiteral("tangenta.ch"), linked}
                 << TextRun{QStringLiteral(" und mehr"), CharFormat(family, 12)};
        t.setParagraphs({par});
        QVERIFY(t.hasTextLinks());
        back = serial::fromJson(serial::toJson(t));
        auto* tb = node_cast<TextObject>(back.get());
        QVERIFY(tb);
        QCOMPARE(tb->paragraphs().first().runs.size(), 3);
        QCOMPARE(tb->paragraphs().first().runs[1].format.hyperlink, QStringLiteral("https://tangenta.ch"));
        QVERIFY(tb->paragraphs().first().runs[0].format.hyperlink.isEmpty());
        // über die Arbeitskopie des Textwerkzeugs und zurück
        const std::unique_ptr<QTextDocument> d = t.toDocument();
        TextObject again(TextObject::Kind::Paragraph, QSizeF(80, 40));
        again.setFromDocument(*d);
        QCOMPARE(again.paragraphs().first().runs.size(), 3);
        QCOMPARE(again.paragraphs().first().runs[1].format.hyperlink, QStringLiteral("https://tangenta.ch"));
    }

    // Flächen der Links auf der Seite: gedrehte Objekte schräg, Textstellen je Zeile, verkettete Rahmen, ausgeblendete und
    // nicht druckbare nicht, Masterseite ja; Bilder ohne Alternativtext
    void hyperlinkAreas()
    {
        using namespace hyperlink;
        QString family = QFontDatabase::families().value(0);
        for (const QString& f : {QStringLiteral("DejaVu Sans"), QStringLiteral("Liberation Sans"), QStringLiteral("Segoe UI"), QStringLiteral("Verdana")})
            if (QFontDatabase::families().contains(f)) {
                family = f;
                break;
            }
        Document doc;
        NodeId rotated = 0, plain = 0, hidden = 0, text = 0, first = 0, second = 0, onMaster = 0, image = 0, groupedImage = 0, group = 0;
        {
            Transaction tx(doc, QStringLiteral("Aufbau"));
            const NodeId layer = firstLayer(doc, 0);
            auto r = makeRect(0, 0, 40, 20);
            r->setTransform(QTransform().translate(100, 100).rotate(30));
            r->setHyperlink(QStringLiteral("https://www.tangenta.ch"));
            r->setAltText(QStringLiteral("Knopf"));
            rotated = tx.insert(layer, -1, std::move(r));
            auto p = makeRect(10, 200, 30, 15);
            p->setHyperlink(QStringLiteral("mailto:info@tangenta.ch"));
            plain = tx.insert(layer, -1, std::move(p));
            auto h = makeRect(10, 250, 30, 15);
            h->setHyperlink(QStringLiteral("tel:+41"));
            h->setHidden(true);
            hidden = tx.insert(layer, -1, std::move(h));
            // Mengentext: der Link liegt mitten im Text und bricht über zwei Zeilen
            auto t = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(50, 60));
            CharFormat normal(family, 12), linked(family, 12);
            linked.hyperlink = QStringLiteral("https://tangenta.ch/anmeldung");
            TextParagraph par;
            par.runs << TextRun{QStringLiteral("Bitte "), normal} << TextRun{QStringLiteral("hier online bis Ende Monat anmelden"), linked}
                     << TextRun{QStringLiteral(" und kommen."), normal};
            t->setParagraphs({par});
            t->setTransform(QTransform::fromTranslate(20, 20));
            text = tx.insert(layer, -1, std::move(t));
            // Kette: der Link steht im zweiten Rahmen
            auto a = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(50, 6.5));
            auto b = std::make_unique<TextObject>(TextObject::Kind::Paragraph, QSizeF(50, 30));
            // Link als eigener Absatz: mit anderen Schriften (z. B. auf dem GitHub-Rechner) bricht der erste Absatz
            // anders um; im eigenen Absatz bleibt «Webseite» sicher auf einer Zeile im zweiten Rahmen
            TextParagraph chained, linkPar;
            chained.runs << TextRun{QStringLiteral("Erste Zeile füllt den Rahmen ganz und gar aus."), normal};
            linkPar.runs << TextRun{QStringLiteral("Webseite"), linked};
            a->setParagraphs({chained, linkPar});
            a->setTransform(QTransform::fromTranslate(120, 200));
            b->setTransform(QTransform::fromTranslate(120, 240));
            first = tx.insert(layer, -1, std::move(a));
            second = tx.insert(layer, -1, std::move(b));
            tx.modify<TextObject>(first, [second](TextObject& o) { o.setNextFrame(second); });
            auto m = makeRect(5, 5, 10, 10);
            m->setHyperlink(QStringLiteral("#seite-1"));
            onMaster = tx.insert(doc.masterPage().child(0)->id(), -1, std::move(m));
            QImage pixels(4, 4, QImage::Format_RGB32);
            pixels.fill(Qt::blue);
            image = tx.insert(layer, -1, std::make_unique<ImageObject>(imagepool::addImage(pixels), QSizeF(10, 10)));
            auto g = std::make_unique<GroupObject>();
            g->setAltText(QStringLiteral("Gruppe mit Bild"));
            group = tx.insert(layer, -1, std::move(g));
            groupedImage = tx.insert(group, -1, std::make_unique<ImageObject>(imagepool::addImage(pixels), QSizeF(10, 10)));
            tx.commit();
        }
        QList<Area> areas = linkAreas(doc, 0);
        auto find = [&areas](NodeId id) {
            QList<Area> out;
            for (const Area& a : areas)
                if (a.object == id)
                    out << a;
            return out;
        };
        // gedrehtes Rechteck: schräges Viereck genau über dem Objekt, mit Alternativtext als Beschreibung
        QCOMPARE(find(rotated).size(), 1);
        const Area r = find(rotated).first();
        const QPolygonF expected = doc.findAs<DrawObject>(rotated)->transform().map(QPolygonF(QRectF(0, 0, 40, 20)));
        for (int i = 0; i < 4; ++i)
            QVERIFY2(QLineF(r.quad[i], expected[i]).length() < 1e-6, qPrintable(QString::number(i)));
        QCOMPARE(r.alt, QStringLiteral("Knopf"));
        QCOMPARE(find(plain).size(), 1);
        QVERIFY(QLineF(find(plain).first().quad.boundingRect().topLeft(), QPointF(10, 200)).length() < 1e-6);
        QVERIFY(find(hidden).isEmpty());
        QCOMPARE(find(onMaster).size(), 1);
        QCOMPARE(find(onMaster).first().url, QStringLiteral("#seite-1"));
        // Textstelle: je Zeile eine Fläche (der Link ist breiter als der Rahmen), alle im Rahmen, untereinander; die erste
        // beginnt nach «Bitte», die folgenden am Rahmenrand
        const QList<Area> spans = find(text);
        QVERIFY2(spans.size() >= 2, qPrintable(QString::number(spans.size())));
        for (int i = 0; i < spans.size(); ++i) {
            const QRectF b = spans[i].quad.boundingRect();
            QCOMPARE(spans[i].url, QStringLiteral("https://tangenta.ch/anmeldung"));
            QVERIFY2(QRectF(19.9, 19.9, 50.2, 60.2).contains(b), qPrintable(QStringLiteral("%1 %2 %3 %4").arg(b.x()).arg(b.y()).arg(b.width()).arg(b.height())));
            QVERIFY(b.height() > 3.0 && b.height() < 8.0);
            if (i > 0) {
                QVERIFY(b.top() >= spans[i - 1].quad.boundingRect().bottom() - 0.01);
                QVERIFY(b.left() < 20.5);
            }
        }
        QVERIFY(spans[0].quad.boundingRect().left() > 24.0); // nach «Bitte »
        // Kette: Fläche im zweiten Rahmen, nicht im ersten
        QVERIFY(find(first).isEmpty());
        QCOMPARE(find(second).size(), 1);
        QVERIFY(QRectF(119.9, 239.9, 50.2, 30.2).contains(find(second).first().quad.boundingRect()));
        // Nur ausgewählte Objekte
        areas = linkAreas(doc, 0, {plain});
        QCOMPARE(areas.size(), 1);
        QCOMPARE(areas.first().object, plain);
        // nicht druckbare Ebene: keine Links
        {
            Transaction tx(doc, QStringLiteral("Ebene"));
            tx.modify<Layer>(firstLayer(doc, 0), [](Layer& l) { l.setPrintable(false); });
            tx.commit();
        }
        areas = linkAreas(doc, 0);
        QCOMPARE(areas.size(), 1); // nur die Masterseite
        doc.undo();
        // Alternativtext: Flächen und Bilder ohne Beschreibung (die Gruppe beschreibt ihr Bild)
        const QList<Area> alts = altTextAreas(doc, 0);
        QCOMPARE(alts.size(), 2);
        QCOMPARE(imagesWithoutAltText(doc, 0), QList<NodeId>{image});
        Q_UNUSED(groupedImage);
        QCOMPARE(doc.findAs<TextObject>(text)->linkSpans().size(), spans.size());
        QVERIFY(doc.findAs<TextObject>(second)->linkSpans().isEmpty()); // Folgerahmen: Text steht im ersten
    }

    // Zahlen in Tabellen folgen der Region des Systems wie die Währung (ROKA 16.12.2026): Anzeige, Eingabe, Einfügen;
    // de-CH bleibt wie bisher
    void tableNumbersFollowRegion()
    {
        using namespace tablecalc;
        const QLocale system;
        const auto restore = qScopeGuard([&system] { QLocale::setDefault(system); });
        auto number = [](double x) {
            Value v;
            v.kind = Value::Kind::Number;
            v.number = x;
            return v;
        };
        const QString nnb(QChar(0x202f)); // schmales geschütztes Leerzeichen (Qt, Französisch)
        struct Case {
            QLocale locale;
            QString grouped, plain, general, percent, percent0, chf, chfMinus, eur, eurMinus, usd, usdMinus, excel, excelDecimals;
        };
        const QList<Case> cases{
            {QLocale(QLocale::German, QLocale::Switzerland), QStringLiteral("1’234.50"), QStringLiteral("1234.50"), QStringLiteral("1234.5"),
             QStringLiteral("15.5 %"), QStringLiteral("15 %"), QStringLiteral("CHF 2’000.00"), QStringLiteral("CHF -2’000.00"),
             QStringLiteral("2’000.00 €"), QStringLiteral("-2’000.00 €"), QStringLiteral("$2’000.00"), QStringLiteral("-$2’000.00"),
             QStringLiteral("1’234.50"), QStringLiteral("2.50")},
            {QLocale(QLocale::German, QLocale::Germany), QStringLiteral("1.234,50"), QStringLiteral("1234,50"), QStringLiteral("1234,5"),
             QStringLiteral("15,5 %"), QStringLiteral("15 %"), QStringLiteral("CHF 2.000,00"), QStringLiteral("CHF -2.000,00"),
             QStringLiteral("2.000,00 €"), QStringLiteral("-2.000,00 €"), QStringLiteral("$2.000,00"), QStringLiteral("-$2.000,00"),
             QStringLiteral("1.234,50"), QStringLiteral("2,50")},
            // Qt (wie Windows) schreibt in fr-CH Dezimalkomma und schmales Leerzeichen, die eigene Währung hinten, % ohne Abstand
            {QLocale(QLocale::French, QLocale::Switzerland), QStringLiteral("1") + nnb + QStringLiteral("234,50"), QStringLiteral("1234,50"),
             QStringLiteral("1234,5"), QStringLiteral("15,5%"), QStringLiteral("15%"), QStringLiteral("2") + nnb + QStringLiteral("000,00 CHF"),
             QStringLiteral("-2") + nnb + QStringLiteral("000,00 CHF"), QStringLiteral("2") + nnb + QStringLiteral("000,00 €"),
             QStringLiteral("-2") + nnb + QStringLiteral("000,00 €"), QStringLiteral("$2") + nnb + QStringLiteral("000,00"),
             QStringLiteral("-$2") + nnb + QStringLiteral("000,00"), QStringLiteral("1") + nnb + QStringLiteral("234,50"), QStringLiteral("2,50")},
            {QLocale(QLocale::English, QLocale::UnitedStates), QStringLiteral("1,234.50"), QStringLiteral("1234.50"), QStringLiteral("1234.5"),
             QStringLiteral("15.5%"), QStringLiteral("15%"), QStringLiteral("CHF 2,000.00"), QStringLiteral("CHF -2,000.00"),
             QStringLiteral("2,000.00 €"), QStringLiteral("-2,000.00 €"), QStringLiteral("$2,000.00"), QStringLiteral("-$2,000.00"),
             QStringLiteral("1,234.50"), QStringLiteral("2.50")},
            {QLocale(QLocale::Italian, QLocale::Switzerland), QStringLiteral("1’234.50"), QStringLiteral("1234.50"), QStringLiteral("1234.5"),
             QStringLiteral("15.5%"), QStringLiteral("15%"), QStringLiteral("CHF 2’000.00"), QStringLiteral("CHF -2’000.00"),
             QStringLiteral("2’000.00 €"), QStringLiteral("-2’000.00 €"), QStringLiteral("$2’000.00"), QStringLiteral("-$2’000.00"),
             QStringLiteral("1’234.50"), QStringLiteral("2.50")},
        };
        for (const Case& c : cases) {
            QLocale::setDefault(c.locale);
            const QByteArray where = c.locale.name().toUtf8();
            // Anzeige: Zahl, Betrag, Prozent, Währung, Excel-Muster
            QCOMPARE(formatValue(number(1234.5), QStringLiteral("n:2:1")), c.grouped);
            QCOMPARE(formatValue(number(1234.5), QStringLiteral("n:2:0")), c.plain);
            QCOMPARE(formatValue(number(1234), QStringLiteral("n:0:0")), QStringLiteral("1234"));
            QCOMPARE(formatNumber(1234.5), c.general);
            QCOMPARE(formatValue(number(0.155), QStringLiteral("p:1")), c.percent);
            QCOMPARE(formatValue(number(0.15), QStringLiteral("p:0")), c.percent0);
            QCOMPARE(formatValue(number(2000), QStringLiteral("c:2:CHF")), c.chf);
            QCOMPARE(formatValue(number(-2000), QStringLiteral("c:2:CHF")), c.chfMinus);
            QCOMPARE(formatValue(number(2000), QStringLiteral("c:2:EUR")), c.eur);
            QCOMPARE(formatValue(number(-2000), QStringLiteral("c:2:EUR")), c.eurMinus);
            QCOMPARE(formatValue(number(2000), QStringLiteral("c:2:USD")), c.usd);
            QCOMPARE(formatValue(number(-2000), QStringLiteral("c:2:USD")), c.usdMinus);
            QCOMPARE(formatExcel(number(1234.5), QStringLiteral("#,##0.00")), c.excel);
            QCOMPARE(formatExcel(number(2.5), QStringLiteral("0.00")), c.excelDecimals);
            QCOMPARE(formatExcel(number(0.15), QStringLiteral("0%")), QStringLiteral("15%")); // Abstand bestimmt das Muster
            QCOMPARE(formatExcel(number(1234.5), QStringLiteral("#,##0.00\\ [$€-407]")), c.excel + QStringLiteral(" €"));
            // was angezeigt wird, liest die Eingabe zurück
            for (const QString& shown : {c.grouped, c.plain, c.general, c.excel})
                QVERIFY2(parseNumber(shown) && qAbs(*parseNumber(shown) - 1234.5) < 1e-9, (where + " " + shown.toUtf8()).constData());
            QVERIFY2(qAbs(*parseNumber(c.percent) - 0.155) < 1e-12, where.constData());
            // Eingabe: «2.5» geht überall, Apostroph und Leerräume trennen nur Tausender
            QCOMPARE(*parseNumber(QStringLiteral("2.5")), 2.5);
            QCOMPARE(*parseNumber(QStringLiteral("1’234.50")), 1234.5);
            QCOMPARE(*parseNumber(QStringLiteral("1'234,50")), 1234.5);
            QCOMPARE(*parseNumber(QStringLiteral("12,5")), 12.5);
            QCOMPARE(*parseNumber(QStringLiteral("1.234,5")), 1234.5);
            QCOMPARE(*parseNumber(QStringLiteral("1,234.5")), 1234.5);
            QCOMPARE(*parseNumber(QStringLiteral("0.125")), 0.125); // führende Null: nie Tausender
            QCOMPARE(*parseNumber(QStringLiteral("15%")), 0.15);
            QVERIFY(!parseNumber(QStringLiteral("28.11.2026")) && parseDate(QStringLiteral("28.11.2026")));
            QVERIFY(!parseNumber(QStringLiteral("CHF")) && !parseNumber(QStringLiteral("%")));
            // Zahlen aus Excel/Calc (mit Punkt) liest jede Region so zurück, wie sie in der Datei stehen
            for (const double x : {1.234, 0.125, 12.5, 1234.5, -999.999, 1199099.0})
                QVERIFY2(qAbs(*parseNumber(numberText(x)) - x) < 1e-12, (where + " " + numberText(x).toUtf8()).constData());
        }
        // mehrdeutig ist nur eine Gruppe mit drei Ziffern: dort gilt die Region
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        QCOMPARE(*parseNumber(QStringLiteral("1.234")), 1.234);
        QCOMPARE(*parseNumber(QStringLiteral("1,234")), 1.234); // wie bisher
        QCOMPARE(numberText(1.234), QStringLiteral("1.234"));
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Germany));
        QCOMPARE(*parseNumber(QStringLiteral("2,5")), 2.5);
        QCOMPARE(*parseNumber(QStringLiteral("1.234")), 1234.0);
        QCOMPARE(*parseNumber(QStringLiteral("1,234")), 1.234);
        QCOMPARE(*parseNumber(QStringLiteral("1.234.567")), 1234567.0);
        QCOMPARE(*parseNumber(QStringLiteral("1.234.567,5")), 1234567.5);
        QCOMPARE(*parseNumber(QStringLiteral("12,5 %")), 0.125);
        QCOMPARE(numberText(1.234), QStringLiteral("1.2340"));
        QCOMPARE(numberText(12.5), QStringLiteral("12.5"));
        QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
        QCOMPARE(*parseNumber(QStringLiteral("1,234")), 1234.0);
        QCOMPARE(*parseNumber(QStringLiteral("1.234")), 1.234);
        QCOMPARE(*parseNumber(QStringLiteral("1,234,567")), 1234567.0);
        QLocale::setDefault(QLocale(QLocale::French, QLocale::Switzerland));
        QCOMPARE(*parseNumber(QStringLiteral("1") + nnb + QStringLiteral("234,5")), 1234.5);
        QCOMPARE(*parseNumber(QStringLiteral("1 234,5")), 1234.5);
        QCOMPARE(*parseNumber(QStringLiteral("2,5")), 2.5);

        // Formeln: Punkt immer Dezimalzeichen, Komma ausserhalb von Argumenten auch, unabhängig von der Region
        for (const QLocale& l : {QLocale(QLocale::German, QLocale::Germany), QLocale(QLocale::English, QLocale::UnitedStates)}) {
            QLocale::setDefault(l);
            TableObject f(QSizeF(40, 20), 2, 2);
            f.setCellText(0, 0, QStringLiteral("=2.5*2"));
            f.setCellText(0, 1, QStringLiteral("=2,5*2"));
            f.setCellText(1, 0, QStringLiteral("=SUMME(1,5)"));    // Komma trennt Argumente
            f.setCellText(1, 1, QStringLiteral("=SUMME(1,5;2)"));  // mit Semikolon ist das Komma Dezimalzeichen
            QCOMPARE(f.value(0, 0).number, 5.0);
            QCOMPARE(f.value(0, 1).number, 5.0);
            QCOMPARE(f.value(1, 0).number, 6.0);
            QCOMPARE(f.value(1, 1).number, 3.5);
        }

        // Tabelle: gespeichert wird der Text, die Anzeige rechnet in der Region des Rechners (wie eine Tabellenkalkulation)
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Germany));
        TableObject t(QSizeF(80, 40), 4, 2);
        t.setCellText(0, 0, QStringLiteral("1234,5"));
        t.setCellNumberFormat(0, 0, QStringLiteral("n:2:1"));
        t.setCellText(1, 0, QStringLiteral("=A1*2"));
        t.setCellNumberFormat(1, 0, QStringLiteral("c:2:EUR"));
        t.setCellText(2, 0, QStringLiteral("=A1/4"));
        t.setCellText(3, 0, QStringLiteral("=\"Total \"&A1"));
        QCOMPARE(t.displayText(0, 0), QStringLiteral("1.234,50"));
        QCOMPARE(t.displayText(1, 0), QStringLiteral("2.469,00 €"));
        QCOMPARE(t.displayText(2, 0), QStringLiteral("308,625"));
        QCOMPARE(t.displayText(3, 0), QStringLiteral("Total 1234,5"));
        QVERIFY(t.isNumericCell(0, 0));
        auto back = serial::fromJson(serial::toJson(t), serial::Ids::Keep);
        const auto* loaded = node_cast<TableObject>(back.get());
        QVERIFY(loaded);
        QCOMPARE(loaded->cell(0, 0).text, QStringLiteral("1234,5")); // keine formatierte Anzeige im Dokument
        QLocale::setDefault(QLocale(QLocale::German, QLocale::Switzerland));
        QCOMPARE(loaded->displayText(0, 0), QStringLiteral("1’234.50"));
        QCOMPARE(loaded->displayText(1, 0), QStringLiteral("2’469.00 €"));
        QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
        QCOMPARE(loaded->displayText(0, 0), QStringLiteral("1,234.50"));
        QCOMPARE(loaded->displayText(2, 0), QStringLiteral("308.625"));

        // Einfügen aus Excel/Calc (Tabulatoren): dieselben Regeln wie die Eingabe
        struct Paste {
            QLocale locale;
            QString tsv;
            double sum;
            QString shown;
        };
        const QList<Paste> pastes{
            {QLocale(QLocale::German, QLocale::Germany), QStringLiteral("Betrag\r\n1.234,50\r\n2,5\r\n10%\r\n"), 1237.1, QStringLiteral("1.237,10")},
            {QLocale(QLocale::French, QLocale::Switzerland), QStringLiteral("Betrag\r\n1") + nnb + QStringLiteral("234,50\r\n2,5\r\n10 %\r\n"), 1237.1,
             QStringLiteral("1") + nnb + QStringLiteral("237,10")},
            {QLocale(QLocale::English, QLocale::UnitedStates), QStringLiteral("Betrag\r\n1,234.50\r\n2.5\r\n10%\r\n"), 1237.1, QStringLiteral("1,237.10")},
            {QLocale(QLocale::German, QLocale::Switzerland), QStringLiteral("Betrag\r\n1’234.50\r\n2.5\r\n10%\r\n"), 1237.1, QStringLiteral("1’237.10")},
        };
        for (const Paste& p : pastes) {
            QLocale::setDefault(p.locale);
            TableObject pt(QSizeF(40, 40), 5, 1);
            pt.pasteValues(sheet::readTsv(p.tsv).rows, 0, 0);
            pt.setCellText(4, 0, QStringLiteral("=SUMME(A2:A4)"));
            pt.setCellNumberFormat(4, 0, QStringLiteral("n:2:1"));
            QVERIFY2(pt.value(1, 0).kind == Value::Kind::Number && pt.isNumericCell(1, 0), qPrintable(p.locale.name()));
            QVERIFY2(qAbs(pt.value(4, 0).number - p.sum) < 1e-9, qPrintable(p.locale.name() + QStringLiteral(" ") + QString::number(pt.value(4, 0).number)));
            QCOMPARE(pt.displayText(4, 0), p.shown);
        }
    }

    // Hauptfarben von Bildern (Teil B, «Farben aus Fotos»): dasselbe k-Means wie SuperTrace, nach Pixelanzahl, durchsichtige
    // Pixel zählen nicht, grosse Bilder werden verkleinert
    void dominantColorsOfImages()
    {
        QImage a(200, 100, QImage::Format_ARGB32);
        a.fill(QColor(0xe0, 0x40, 0x20));
        {
            QPainter p(&a);
            p.fillRect(QRect(150, 0, 50, 100), QColor(0x20, 0x60, 0xc0));
        }
        QImage b(40, 40, QImage::Format_ARGB32);
        b.fill(Qt::transparent);
        b.setPixelColor(0, 0, QColor(0x20, 0x60, 0xc0)); // ein deckender Punkt; der Rest ist durchsichtig
        const QList<trace::PaletteEntry> colors = trace::dominantColors({a, b}, 4, 50);
        QVERIFY(colors.size() >= 2);
        QCOMPARE(colors.first().color, QColor(0xe0, 0x40, 0x20)); // die grösste Fläche zuerst
        QCOMPARE(colors.at(1).color, QColor(0x20, 0x60, 0xc0));
        QVERIFY(colors.first().pixels > colors.at(1).pixels * 2);
        int total = 0;
        for (const trace::PaletteEntry& e : colors)
            total += e.pixels;
        QCOMPARE(total, 50 * 25 + 1); // verkleinert auf höchstens 50 Pixel, ohne durchsichtige
        QVERIFY(trace::dominantColors({QImage()}, 4).isEmpty());
    }
    // Marke «Mustertext» (Schriftkombinationen, Vor dem Druck prüfen): gespeichert, nur solange der Text gleich ist; ältere
    // Dateien ohne Marke
    void textSampleMarkerRoundTrip()
    {
        Document doc;
        NodeId id = InvalidNodeId;
        {
            auto text = std::make_unique<TextObject>(TextObject::Kind::Artistic);
            text->setPlainText(QStringLiteral("GROSSE NEUIGKEITEN"));
            text->setSampleText(text->plainText());
            QVERIFY(text->isUnchangedSample());
            Transaction tx(doc, QStringLiteral("Text"));
            id = tx.insert(firstLayer(doc, 0), -1, std::move(text));
            tx.commit();
        }
        auto loaded = io::loadFromBytes(io::saveToBytes(doc));
        const auto* back = loaded->findAs<TextObject>(id);
        QVERIFY(back);
        QCOMPARE(back->sampleText(), QStringLiteral("GROSSE NEUIGKEITEN"));
        QVERIFY(back->isUnchangedSample());
        // geändert: kein Mustertext mehr, die Marke bleibt
        {
            Transaction tx(*loaded, QStringLiteral("Tippen"));
            tx.modify<TextObject>(id, [](TextObject& t) { t.setPlainText(QStringLiteral("Unser Sommerfest")); });
            tx.commit();
        }
        QVERIFY(!loaded->findAs<TextObject>(id)->isUnchangedSample());
        // ohne Marke (gewöhnlicher Text, ältere Datei): nie Mustertext, nichts Zusätzliches gespeichert
        TextObject plain(TextObject::Kind::Artistic);
        plain.setPlainText(QStringLiteral("GROSSE NEUIGKEITEN"));
        QVERIFY(!plain.isUnchangedSample());
        QJsonObject json;
        plain.writeProperties(json);
        QVERIFY(!json.contains(QStringLiteral("sampleText")));
    }

    // --- DirectML aus dem NuGet-Paket: einzelne ZIP-Einträge über Teilabrufe (ROKA 16.12.2026) ---
    void zipRangeSingleEntries()
    {
        // Paket wie Microsoft.AI.DirectML: viele Einträge, die DLL gepackt, die Lizenz gespeichert, Kommentar am Ende
        QByteArray dll(300000, Qt::Uninitialized);
        quint32 x = 12345;
        for (char& c : dll) {
            x = x * 1103515245u + 12345u;
            c = char((x >> 16) % 7); // gut packbar, aber nicht trivial
        }
        const QByteArray license = "MICROSOFT SOFTWARE LICENSE TERMS (Probe)\n";
        mz_zip_archive zip{};
        QVERIFY(mz_zip_writer_init_heap(&zip, 0, 0));
        for (int i = 0; i < 60; ++i) { // Zentralverzeichnis grösser als ein kleines Ende
            const QByteArray name = QByteArray("lib/net/padding-") + QByteArray::number(i) + QByteArray(80, 'x') + ".txt";
            QVERIFY(mz_zip_writer_add_mem(&zip, name.constData(), "x", 1, MZ_BEST_COMPRESSION));
        }
        QVERIFY(mz_zip_writer_add_mem(&zip, "bin/x64-win/DirectML.dll", dll.constData(), size_t(dll.size()), MZ_BEST_COMPRESSION));
        QVERIFY(mz_zip_writer_add_mem(&zip, "LICENSE.txt", license.constData(), size_t(license.size()), MZ_NO_COMPRESSION));
        void* buffer = nullptr;
        size_t size = 0;
        QVERIFY(mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size));
        QByteArray file(static_cast<const char*>(buffer), qsizetype(size));
        mz_zip_writer_end(&zip);
        const auto bytes = [&file](qint64 from) { return reinterpret_cast<const uint8_t*>(file.constData()) + from; };

        // Nur 2000 Bytes vom Ende: das Verzeichnis reicht weiter zurück, dann ab seinem Beginn
        std::vector<ziprange::Entry> entries;
        uint64_t needFrom = 0;
        std::string error;
        qint64 tailFrom = file.size() - 2000;
        QCOMPARE(ziprange::readDirectory(bytes(tailFrom), 2000, uint64_t(tailFrom), uint64_t(file.size()), &entries, &needFrom, &error),
                 ziprange::Status::NeedMore);
        QVERIFY(qint64(needFrom) < tailFrom);
        tailFrom = qint64(needFrom);
        QCOMPARE(ziprange::readDirectory(bytes(tailFrom), size_t(file.size() - tailFrom), uint64_t(tailFrom), uint64_t(file.size()),
                                         &entries, &needFrom, &error),
                 ziprange::Status::Ok);
        QCOMPARE(int(entries.size()), 62);
        const ziprange::Entry* e = ziprange::find(entries, "bin/x64-win/DirectML.dll");
        QVERIFY(e);
        QCOMPARE(e->method, 8);
        QVERIFY(e->compressedSize < e->size);
        uint64_t first = 0, last = 0;
        ziprange::span(*e, uint64_t(file.size()), &first, &last);
        QCOMPARE(first, e->localOffset);
        QVERIFY(last < uint64_t(file.size()));
        std::vector<uint8_t> out;
        QVERIFY2(ziprange::extract(bytes(qint64(first)), size_t(last - first + 1), *e, &out, &error), error.c_str());
        QCOMPARE(QByteArray(reinterpret_cast<const char*>(out.data()), qsizetype(out.size())), dll);
        // gespeichert (ohne Packen)
        const ziprange::Entry* lic = ziprange::find(entries, "LICENSE.txt");
        QVERIFY(lic);
        QCOMPARE(lic->method, 0);
        ziprange::span(*lic, uint64_t(file.size()), &first, &last);
        QVERIFY(ziprange::extract(bytes(qint64(first)), size_t(last - first + 1), *lic, &out, &error));
        QCOMPARE(QByteArray(reinterpret_cast<const char*>(out.data()), qsizetype(out.size())), license);
        QVERIFY(!ziprange::find(entries, "bin/arm64-win/DirectML.dll"));

        // Beschädigt: ein Byte in den gepackten Daten, abgeschnittene Daten, kein ZIP
        ziprange::span(*e, uint64_t(file.size()), &first, &last);
        QByteArray broken = file.mid(qint64(first), qint64(last - first + 1));
        broken[broken.size() / 2] = char(broken[broken.size() / 2] ^ 0x55);
        QVERIFY(!ziprange::extract(reinterpret_cast<const uint8_t*>(broken.constData()), size_t(broken.size()), *e, &out, &error));
        QVERIFY(!ziprange::extract(bytes(qint64(first)), 100, *e, &out, &error));
        const QByteArray junk(5000, 'j');
        QCOMPARE(ziprange::readDirectory(reinterpret_cast<const uint8_t*>(junk.constData()), size_t(junk.size()), 0, uint64_t(junk.size()),
                                         &entries, &needFrom, &error),
                 ziprange::Status::Error);
        mz_free(buffer);
    }

    // Vorlagenbilder auf Druckauflösung (ROKA 16.12.2026): wirksame dpi aus Pixeln, Grösse und Transformation, die
    // grösste Platzierung zählt; deckende Fotos werden JPEG, Transparenz bleibt PNG, Kleines und anders Verwendetes bleibt
    void imageShrinkToPrintResolution()
    {
        auto encoded = [](const QImage& image, const char* format) {
            QByteArray bytes;
            QBuffer buffer(&bytes);
            buffer.open(QIODevice::WriteOnly);
            image.save(&buffer, format, format == QByteArrayLiteral("png") ? 100 : 95);
            return bytes;
        };
        // Foto mit Rauschen (PNG schlecht packbar): 2400 × 1600 Pixel
        QImage photo(2400, 1600, QImage::Format_RGB32);
        quint32 seed = 7;
        for (int y = 0; y < photo.height(); ++y) {
            auto* line = reinterpret_cast<QRgb*>(photo.scanLine(y));
            for (int x = 0; x < photo.width(); ++x) {
                seed = seed * 1103515245u + 12345u;
                const int n = int((seed >> 16) % 24);
                line[x] = qRgb((x / 10 + n) % 256, (y / 7 + n) % 256, ((x + y) / 20 + n) % 256);
            }
        }
        const QString photoKey = imagepool::add(encoded(photo, "png"));
        // Logo mit Transparenz: 1500 × 1500
        QImage logo(1500, 1500, QImage::Format_ARGB32);
        logo.fill(Qt::transparent);
        {
            QPainter p(&logo);
            p.setRenderHint(QPainter::Antialiasing);
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(200, 30, 40));
            p.drawEllipse(100, 100, 1300, 1300);
        }
        const QString logoKey = imagepool::add(encoded(logo, "png"));
        // JPEG mit passender Auflösung, Symbol, Bild, das auch ein Muster füllt
        const QString jpegKey = imagepool::add(encoded(photo.copy(0, 0, 900, 600), "jpeg"));
        const QString iconKey = imagepool::add(encoded(logo.scaled(64, 64), "png"));
        const QString patternKey = imagepool::add(encoded(photo.copy(0, 0, 1800, 1200), "png"));
        QVERIFY(!photoKey.isEmpty() && !logoKey.isEmpty() && !jpegKey.isEmpty() && !iconKey.isEmpty() && !patternKey.isEmpty());

        Document doc;
        NodeId big = 0, small = 0, rotated = 0, logoId = 0, jpegId = 0, iconId = 0, patternImage = 0;
        {
            Transaction tx(doc, QStringLiteral("Bilder"));
            const NodeId layer = firstLayer(doc, 0);
            // 2400 px auf 50.8 mm = 1200 dpi; mit Faktor 2 skaliert 101.6 mm = 600 dpi (massgebend)
            big = tx.insert(layer, -1, std::make_unique<ImageObject>(photoKey, QSizeF(50.8, 50.8 * 1600 / 2400)));
            tx.modify<ImageObject>(big, [](ImageObject& o) { o.setTransform(QTransform::fromScale(2, 2)); });
            small = tx.insert(layer, -1, std::make_unique<ImageObject>(photoKey, QSizeF(50.8, 50.8 * 1600 / 2400)));
            // Gedreht ändert die Auflösung nicht
            rotated = tx.insert(layer, -1, std::make_unique<ImageObject>(photoKey, QSizeF(50.8, 50.8 * 1600 / 2400)));
            tx.modify<ImageObject>(rotated, [](ImageObject& o) { o.setTransform(QTransform().rotate(30)); });
            logoId = tx.insert(layer, -1, std::make_unique<ImageObject>(logoKey, QSizeF(50.8, 50.8))); // 750 dpi
            jpegId = tx.insert(layer, -1, std::make_unique<ImageObject>(jpegKey, QSizeF(76.2, 50.8)));  // 300 dpi
            iconId = tx.insert(layer, -1, std::make_unique<ImageObject>(iconKey, QSizeF(2, 2)));        // 813 dpi, klein
            patternImage = tx.insert(layer, -1, std::make_unique<ImageObject>(patternKey, QSizeF(25.4, 25.4 * 1200 / 1800)));
            auto rect = makeRect(0, 0, 50, 50);
            Style style = rect->style();
            style.fill.type = Fill::Type::Pattern;
            style.fill.pattern.kind = PatternFill::Kind::Bitmap;
            style.fill.pattern.imageKey = patternKey;
            rect->setStyle(style);
            tx.insert(layer, -1, std::move(rect));
            tx.commit();
        }
        QCOMPARE(std::round(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(big))), 600.0);
        QCOMPARE(std::round(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(small))), 1200.0);
        QCOMPARE(std::round(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(rotated))), 1200.0);
        QCOMPARE(std::round(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(jpegId))), 300.0);

        const QList<imageshrink::Entry> result = imageshrink::shrink(doc);
        QCOMPARE(int(result.size()), 5);
        auto entry = [&result](const QString& key) {
            for (const imageshrink::Entry& e : result)
                if (e.oldKey == key)
                    return e;
            return imageshrink::Entry{};
        };
        const imageshrink::Entry p = entry(photoKey);
        QCOMPARE(p.action, QStringLiteral("resampled"));
        QCOMPARE(p.uses, 3);
        QCOMPARE(std::round(p.dpi), 600.0);
        QCOMPARE(p.newPixels, QSize(1200, 800));
        QCOMPARE(p.newFormat, QStringLiteral("jpg"));
        QVERIFY(p.newBytes < p.oldBytes / 4);
        QCOMPARE(imagepool::suffix(p.newKey), QStringLiteral("jpg"));
        QCOMPARE(imagepool::size(p.newKey), QSize(1200, 800));
        for (NodeId id : {big, small, rotated})
            QCOMPARE(doc.findAs<ImageObject>(id)->key(), p.newKey);
        // Grösse und Lage bleiben; in der grössten Platzierung genau 300 dpi, kein Hinweis der Druckprüfung
        QCOMPARE(doc.findAs<ImageObject>(big)->size(), QSizeF(50.8, 50.8 * 1600 / 2400));
        QCOMPARE(std::round(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(big))), 300.0);
        QVERIFY(imageshrink::effectiveDpi(*doc.findAs<ImageObject>(big)) >= 299.5);
        // Bildinhalt: verkleinert und wieder vergrössert praktisch gleich (mittlere Abweichung klein)
        {
            const QImage shrunk = imagepool::image(p.newKey).convertToFormat(QImage::Format_RGB32);
            const QImage reference = photo.scaled(1200, 800, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            double diff = 0;
            for (int y = 0; y < 800; y += 7)
                for (int x = 0; x < 1200; x += 7) {
                    const QRgb a = shrunk.pixel(x, y), b = reference.pixel(x, y);
                    diff += std::abs(qRed(a) - qRed(b)) + std::abs(qGreen(a) - qGreen(b)) + std::abs(qBlue(a) - qBlue(b));
                }
            diff /= 3.0 * (800 / 7 + 1) * (1200 / 7 + 1);
            QVERIFY2(diff < 8.0, qPrintable(QString::number(diff)));
        }
        const imageshrink::Entry l = entry(logoKey);
        QCOMPARE(l.action, QStringLiteral("resampled"));
        QCOMPARE(l.newPixels, QSize(600, 600));
        QCOMPARE(l.newFormat, QStringLiteral("png"));
        const QImage logoAfter = imagepool::image(l.newKey);
        QVERIFY(logoAfter.hasAlphaChannel());
        QCOMPARE(qAlpha(logoAfter.convertToFormat(QImage::Format_ARGB32).pixel(5, 5)), 0);
        QCOMPARE(qAlpha(logoAfter.convertToFormat(QImage::Format_ARGB32).pixel(300, 300)), 255);
        QCOMPARE(doc.findAs<ImageObject>(logoId)->key(), l.newKey);
        // Unberührt
        QCOMPARE(entry(jpegKey).action, QStringLiteral("fine"));
        QCOMPARE(entry(iconKey).action, QStringLiteral("small"));
        QCOMPARE(entry(patternKey).action, QStringLiteral("other-use"));
        QCOMPARE(doc.findAs<ImageObject>(jpegId)->key(), jpegKey);
        QCOMPARE(doc.findAs<ImageObject>(iconId)->key(), iconKey);
        QCOMPARE(doc.findAs<ImageObject>(patternImage)->key(), patternKey);

        // Speichern: nur noch die neuen Bilder im Container (und das Muster), Laden ergibt dasselbe
        const QByteArray saved = io::saveToBytes(doc);
        QVERIFY(!saved.contains(photoKey.toLatin1()));
        QVERIFY(saved.contains("images/" + p.newKey.toLatin1() + ".jpg"));
        QVERIFY(saved.contains("images/" + patternKey.toLatin1() + ".png"));
        const std::unique_ptr<Document> loaded = io::loadFromBytes(saved);
        QVERIFY(loaded);
        QCOMPARE(loaded->findAs<ImageObject>(big)->key(), p.newKey);
        // Zweiter Lauf: nichts mehr zu tun
        for (const imageshrink::Entry& e : imageshrink::shrink(*loaded))
            QVERIFY2(e.newKey.isEmpty(), qPrintable(e.action));
    }

    // Stilvorlagen als Datei data/styles.rcc im Bauordner (src/core/ResourcePacks.h)
    void initTestCase() { QVERIFY(resourcepacks::ensure(QStringLiteral("data/styles.rcc"))); }

    // Layouts nach Anlass (ROKA 17.12.2026): Formate, Adressfeld rechts (SN 010130), Zahlteil der QR-Rechnung unten mit
    // allen übrigen Feldern darüber, Linien dünn an der Oberkante ihres Felds
    void basicLayoutsOccasionGeometry()
    {
        using namespace basiclayout;
        QCOMPARE(orientation(QSizeF(210, 297)), int(FitPortrait));
        QCOMPARE(orientation(QSizeF(297, 210)), int(FitLandscape));
        QCOMPARE(orientation(QSizeF(200, 205)), int(FitSquare));
        QVERIFY(!formatHint(*find(QStringLiteral("bc-classic"))).isEmpty() && formatHint(*find(QStringLiteral("photos-9"))).isEmpty());
        const QRectF a4(12.6, 12.6, 184.8, 271.8);
        const QList<Placed> bill = place(*find(QStringLiteral("invoice-qr")), QSizeF(210, 297), a4, 3.0, 4.0);
        bool billFound = false, addressFound = false;
        for (const Placed& p : bill) {
            if (p.field.kind == Kind::QrBill) {
                QCOMPARE(p.rect, QRectF(0, 192, 210, 105));
                billFound = true;
            } else {
                QVERIFY(p.rect.bottom() <= 188.0 + 1e-6);
            }
            if (p.field.kind == Kind::Address) {
                QCOMPARE(p.rect, QRectF(118, 48, 79.4, 36)); // rechts bis an den Satzspiegel
                addressFound = true;
            }
        }
        QVERIFY(billFound && addressFound);
        // Brief: Adressfeld 118 mm von links, 50 mm von oben; quer liegend nach Anteilen
        for (const Placed& p : place(*find(QStringLiteral("letter-classic")), QSizeF(210, 297), a4, 3.0, 4.0))
            if (p.field.kind == Kind::Address)
                QCOMPARE(p.rect.topLeft(), QPointF(118, 50));
        for (const Placed& p : place(*find(QStringLiteral("letter-classic")), QSizeF(297, 210), QRectF(12.6, 12.6, 271.8, 184.8), 3.0, 4.0)) {
            if (p.field.kind == Kind::Address)
                QVERIFY(p.rect.left() > 12.6 + 0.5 * 271.8 && p.rect.bottom() < 12.6 + 0.3 * 184.8);
            if (p.field.kind == Kind::Rule)
                QVERIFY(p.rect.height() > 0.2 && p.rect.height() < 1.0);
        }
        // Raster: 4 × 4 gleich grosse Felder
        const QList<Placed> grid = place(*find(QStringLiteral("photos-16")), QSizeF(210, 297), a4, 3.0, 4.0);
        QCOMPARE(grid.size(), 16);
        for (const Placed& p : grid)
            QVERIFY(std::abs(p.rect.width() - grid.first().rect.width()) < 1e-6 && std::abs(p.rect.height() - grid.first().rect.height()) < 1e-6);
    }
};

QTEST_MAIN(TestCore)
#include "tst_core.moc"
