// Echtes 3D: Datenmodell, Raytracer (CPU als Referenz) und die GPU-Wege (CUDA, Vulkan,
// Direct3D, OpenGL, Metal), die dasselbe Bild liefern müssen.

#include "DocumentIO.h"
#include "ResourcePacks.h"
#include "Document.h"
#include "Denoise3D.h"
#include "Hdri3D.h"
#include "ImagePool.h"
#include "MaterialLibrary.h"
#include "Transaction.h"
#include "Mesh3D.h"
#include "Object3D.h"
#include "Page.h"
#include "RectangleObject.h"
#include "Fire3D.h"
#include "Print3D.h"
#include "Render3D.h"
#include "Scene3D.h"
#include "Serialization.h"
#include "TextObject.h"

#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QDir>
#include <QFont>
#include <QFile>
#include <QJsonDocument>
#include <QBuffer>
#include <QPainter>
#include <QSet>
#include <QTemporaryDir>
#include <QtTest>

#include <array>
#include <private/qzipwriter_p.h>

using namespace vek;
using namespace vek::d3;

namespace {

QPainterPath rectPath(const QRectF& r)
{
    QPainterPath p;
    p.addRect(r);
    return p;
}

Body profileBody(const QPainterPath& profile, const Color& c, double depth)
{
    Body b;
    Part p;
    p.profile = profile;
    p.material.color = c;
    b.parts << p;
    b.geometry.depth = depth;
    return b;
}

Body primitiveBody(Primitive type, const QPointF& at, double size, const Material& m)
{
    Body b;
    b.geometry.shape = Shape::Primitive;
    b.geometry.primitive = type;
    b.geometry.anchor = at;
    b.geometry.size = {size, size, size};
    if (type == Primitive::Torus)
        b.geometry.size.z = size * 0.3;
    Part p;
    p.material = m;
    b.parts << p;
    return b;
}

RenderResult renderScene(const Scene& s, const QRectF& area, double pxPerMm, Backend backend = Backend::Cpu, int samples = 1,
                         const QImage& backdrop = {}, const QRectF& backdropRect = {})
{
    RenderRequest r;
    r.scene = s;
    r.area = area;
    r.size = QSize(int(std::round(area.width() * pxPerMm)), int(std::round(area.height() * pxPerMm)));
    r.samples = samples;
    r.backend = backend;
    r.backdrop = backdrop;
    r.backdropRect = backdropRect;
    return render(r);
}

QRgb at(const QImage& img, const QRectF& area, const QPointF& mm)
{
    const int x = std::clamp(int((mm.x() - area.x()) / area.width() * img.width()), 0, img.width() - 1);
    const int y = std::clamp(int((mm.y() - area.y()) / area.height() * img.height()), 0, img.height() - 1);
    return img.pixel(x, y);
}

double luma(QRgb c) { return 0.2126 * qRed(c) + 0.7152 * qGreen(c) + 0.0722 * qBlue(c); }

// Mittlere Abweichung je Kanal (0..255), vormultipliziert
double meanDiff(const QImage& a, const QImage& b)
{
    if (a.size() != b.size())
        return 255.0;
    double sum = 0.0;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x) {
            const QRgb p = a.pixel(x, y), q = b.pixel(x, y);
            sum += std::abs(qRed(p) - qRed(q)) + std::abs(qGreen(p) - qGreen(q)) + std::abs(qBlue(p) - qBlue(q)) + std::abs(qAlpha(p) - qAlpha(q));
        }
    return sum / (4.0 * a.width() * a.height());
}

void saveDemo(const QImage& img, const QString& name)
{
    const QString dir = qEnvironmentVariable("VEK_RENDER_DIR");
    if (dir.isEmpty() || img.isNull())
        return;
    QDir().mkpath(dir);
    // auf Weiss wie auf der Seite
    QImage out(img.size(), QImage::Format_RGB32);
    out.fill(Qt::white);
    QPainter p(&out);
    p.drawImage(0, 0, img);
    p.end();
    out.save(QDir(dir).filePath(name + QStringLiteral(".png")));
}

// Himmel: oben hell mit Sonne, unten dunkel (z = oben)
HdrImage skyHdr()
{
    HdrImage h;
    h.width = 64;
    h.height = 32;
    h.rgb.assign(size_t(h.width) * h.height * 3, 0.0f);
    for (int y = 0; y < h.height; ++y)
        for (int x = 0; x < h.width; ++x) {
            float* p = h.rgb.data() + (size_t(y) * h.width + x) * 3;
            const bool up = y < h.height / 2;
            p[0] = up ? 1.2f : 0.05f;
            p[1] = up ? 1.1f : 0.05f;
            p[2] = up ? 1.0f : 0.06f;
            if (y >= 6 && y <= 8 && x >= 20 && x <= 22)
                p[0] = p[1] = p[2] = 40.0f;
        }
    return h;
}

QByteArray encodeImage(const QImage& img, const char* format = "JPG")
{
    QBuffer b;
    b.open(QIODevice::WriteOnly);
    img.save(&b, format, 95);
    return b.data();
}

QImage solid(int w, int h, const QColor& c)
{
    QImage img(w, h, QImage::Format_RGB32);
    img.fill(c);
    return img;
}

const char* const kCubeObj = R"(# Würfel
v -1 -1 -1
v 1 -1 -1
v 1 1 -1
v -1 1 -1
v -1 -1 1
v 1 -1 1
v 1 1 1
v -1 1 1
usemtl rot
f 1 2 3 4
f 5 8 7 6
f 1 5 6 2
usemtl blau
f 2 6 7 3
f 3 7 8 4
f 4 8 5 1
)";


Scene printScene()
{
    // Druckprobe: abgerundeter Quader und eine Kugel, gedreht, Schatten auf der Seite
    Scene s;
    QPainterPath plate;
    plate.addRoundedRect(QRectF(-20, -12, 40, 24), 4, 4);
    Body b = profileBody(plate, Color(40, 110, 200), 8);
    b.geometry.bevel = BevelShape::Round;
    b.geometry.bevelWidth = 2;
    b.geometry.bevelDepth = 2;
    s.bodies << b;
    Material red;
    red.color = Color(210, 50, 40);
    s.bodies << primitiveBody(Primitive::Sphere, QPointF(16, -8), 14, red);
    s.rotation = {18, -22, 0};
    return s;
}

} // namespace

class TestRender : public QObject {
    Q_OBJECT

private slots:
    void cleanupTestCase() { releaseDevices(); }

    void kernelArtifactsUpToDate()
    {
        // Shader und PTX müssen aus den aktuellen Quellen stammen (tools/build-rt-kernels.py)
        QCryptographicHash h(QCryptographicHash::Sha256);
        for (const char* name : {"RtMath.h", "RtLayout.h", "RtParams.h", "RtKernel.inc"}) {
            QFile f(QStringLiteral(VEK_SOURCE_DIR "/src/core/rt/") + QLatin1String(name));
            QVERIFY2(f.open(QIODevice::ReadOnly), name);
            h.addData(f.readAll().replace("\r\n", "\n"));
        }
        QFile sha(QStringLiteral(VEK_SOURCE_DIR "/resources/rt/kernel.sha256"));
        QVERIFY(sha.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromLatin1(sha.readAll().trimmed()), QString::fromLatin1(h.result().toHex()));
        QVERIFY(resourcepacks::ensure(QStringLiteral("data/rt.rcc"))); // Rechenkerne als Datei im Bauordner
        QVERIFY(QFile::exists(QStringLiteral(":/rt/raytrace.qsb")));
        QVERIFY(QFile::exists(QStringLiteral(":/rt/raytrace.ptx")));
    }

    void sceneJsonRoundTrip()
    {
        Scene s;
        Body a = profileBody(rectPath({0, 0, 30, 20}), Color(10, 200, 30), 8);
        a.geometry.bevel = BevelShape::Round;
        a.geometry.bevelBack = true;
        a.rotation = {10, 20, 30};
        a.parts[0].material.side = Color(1, 2, 3);
        a.parts[0].material.texture.kind = Texture::Kind::Wood;
        s.bodies << a;
        Material glass = Material::preset(8, Material());
        s.bodies << primitiveBody(Primitive::Torus, {50, 10}, 20, glass);
        Body rev = profileBody(rectPath({60, 0, 10, 30}), Color(5, 5, 200), 1);
        rev.geometry.shape = Shape::Revolve;
        rev.geometry.axis = 0.0;
        s.bodies << rev;
        s.rotation = {5, -7, 0};
        s.camera.yaw = 12;
        s.camera.aperture = 3;
        s.environment.groundGap = 2;
        s.quality = Quality::High;
        s.mutualShadows = false;
        const QJsonObject j = s.toJson();
        const Scene back = Scene::fromJson(j);
        QCOMPARE(QJsonDocument(back.toJson()).toJson(), QJsonDocument(j).toJson());
        QCOMPARE(back.bodies.size(), 3);
        QCOMPARE(back.bodies[1].geometry.primitive, Primitive::Torus);
        QVERIFY(back.bodies[0].parts[0].material.side.has_value());
    }

    void frontFaceProjectsOneToOne()
    {
        // Ohne Drehung liegt die Vorderfläche massstabsgetreu auf ihrer 2D-Vorlage
        Scene s;
        s.bodies << profileBody(rectPath({10, 10, 40, 20}), Color(200, 0, 0), 10);
        const Layout l = layout(s);
        const auto p = l.project(l.bodies[0].toWorld({10, 10, 5}));
        QVERIFY(p);
        QVERIFY(std::abs(p->x() - 10) < 1e-6 && std::abs(p->y() - 10) < 1e-6);
        const auto q = l.project(l.bodies[0].toWorld({50, 30, 5}));
        QVERIFY(std::abs(q->x() - 50) < 1e-6 && std::abs(q->y() - 30) < 1e-6);
        QCOMPARE(l.groundZ, 0.0);
        // Rückseite liegt weiter weg und erscheint kleiner
        const auto r = l.project(l.bodies[0].toWorld({50, 30, -5}));
        QVERIFY(r->x() < 50 && r->y() < 30);
        // Euler-Winkel lassen sich zurückgewinnen
        const Vec3 e = Mat3::rotation({20, -35, 50}).eulerDegrees();
        QVERIFY(std::abs(e.x - 20) < 1e-6 && std::abs(e.y + 35) < 1e-6 && std::abs(e.z - 50) < 1e-6);
    }

    void extrudedRectangleRenders()
    {
        Scene s;
        s.bodies << profileBody(rectPath({10, 10, 40, 20}), Color(220, 30, 20), 10);
        const QRectF area(0, 0, 70, 50);
        const RenderResult r = renderScene(s, area, 4.0);
        QVERIFY2(!r.image.isNull(), qPrintable(r.error));
        const QRgb c = at(r.image, area, {30, 20});
        QCOMPARE(qAlpha(c), 255);
        QVERIFY(qRed(c) > 120 && qRed(c) > 2 * qGreen(c) && qRed(c) > 2 * qBlue(c));
        // oben links (zum Licht hin) nichts, unten rechts der Schatten auf der Seite
        QCOMPARE(qAlpha(at(r.image, area, {4, 4})), 0);
        const QRgb shadow = at(r.image, area, {52, 33});
        QVERIFY2(qAlpha(shadow) > 30, qPrintable(QString::number(qAlpha(shadow))));
        QVERIFY(qRed(shadow) < 30);
        saveDemo(r.image, QStringLiteral("rechteck"));
    }

    void rotationShowsSide()
    {
        Scene s;
        s.bodies << profileBody(rectPath({0, 0, 60, 20}), Color(30, 120, 220), 10);
        s.environment.groundShadow = false;
        const QRectF area(-20, -20, 100, 60);
        const RenderResult flat = renderScene(s, area, 3.0);
        QCOMPARE(qAlpha(at(flat.image, area, {55, 10})), 255);
        s.rotation = {0, 60, 0};
        const RenderResult turned = renderScene(s, area, 3.0);
        // die rechte Hälfte geht nach hinten: die Vorderfläche wird schmaler
        QCOMPARE(qAlpha(at(turned.image, area, {55, 10})), 0);
        QCOMPARE(qAlpha(at(turned.image, area, {30, 10})), 255);
        // die linke Seitenfläche ist zu sehen (links vom ursprünglichen Rand der Vorderfläche)
        QCOMPARE(qAlpha(at(turned.image, area, {12, 10})), 255);
        QVERIFY(!layout(s).outline(s, false).contains(QPointF(55, 10)));
        saveDemo(turned.image, QStringLiteral("gedreht"));
    }

    void bevelAndInflateShade()
    {
        QPainterPath circle;
        circle.addEllipse(QPointF(20, 20), 15, 15);
        Scene s;
        s.environment.groundShadow = false;
        s.bodies << profileBody(circle, Color(240, 200, 60), 6);
        const QRectF area(0, 0, 40, 40);
        const RenderResult flat = renderScene(s, area, 5.0);
        s.bodies[0].geometry.bevel = BevelShape::Round;
        s.bodies[0].geometry.bevelWidth = 4;
        s.bodies[0].geometry.bevelDepth = 3;
        const RenderResult bevel = renderScene(s, area, 5.0);
        saveDemo(flat.image, QStringLiteral("flach"));
        saveDemo(bevel.image, QStringLiteral("abschraegung"));
        // Mitte gleich, am Rand (in der Abschrägung) anders schattiert
        QVERIFY(std::abs(luma(at(flat.image, area, {20, 20})) - luma(at(bevel.image, area, {20, 20}))) < 6);
        // rechts (vom Licht abgewandt) wird die Abschrägung dunkler
        const double edgeFlat = luma(at(flat.image, area, {34.2, 20})), edgeBevel = luma(at(bevel.image, area, {34.2, 20}));
        QVERIFY2(edgeBevel < edgeFlat - 15, qPrintable(QStringLiteral("%1 / %2").arg(edgeFlat).arg(edgeBevel)));
        s.bodies[0].geometry = Geometry();
        s.bodies[0].geometry.shape = Shape::Inflate;
        s.bodies[0].geometry.depth = 10;
        const RenderResult pillow = renderScene(s, area, 5.0);
        QCOMPARE(qAlpha(at(pillow.image, area, {20, 20})), 255);
        QVERIFY(luma(at(pillow.image, area, {33, 20})) < luma(at(pillow.image, area, {20, 20})) - 15);
        saveDemo(bevel.image, QStringLiteral("abschraegung"));
        saveDemo(pillow.image, QStringLiteral("aufgeblasen"));
    }

    void primitivesAndRevolveRender()
    {
        Material m;
        m.color = Color(60, 160, 90);
        for (int t = 0; t <= int(Primitive::Capsule); ++t) {
            Scene s;
            s.bodies << primitiveBody(Primitive(t), {20, 20}, 24, m);
            const QRectF area(0, 0, 40, 40);
            const RenderResult r = renderScene(s, area, 3.0);
            QVERIFY2(qAlpha(at(r.image, area, t == int(Primitive::Torus) ? QPointF(20, 11) : QPointF(20, 20))) == 255,
                     qPrintable(QStringLiteral("Grundkörper %1").arg(t)));
            if (t == int(Primitive::Torus))
                QVERIFY(qAlpha(at(r.image, area, {20, 20})) < 255); // Loch
        }
        // Rotationskörper: Rechteck um seine linke Kante = Zylinder
        Scene s;
        Body b = profileBody(rectPath({20, 5, 10, 30}), Color(200, 200, 200), 1);
        b.geometry.shape = Shape::Revolve;
        s.bodies << b;
        const QRectF area(0, 0, 40, 40);
        const RenderResult r = renderScene(s, area, 3.0);
        QCOMPARE(qAlpha(at(r.image, area, {14, 20})), 255);
        QCOMPARE(qAlpha(at(r.image, area, {26, 20})), 255);
        QCOMPARE(qAlpha(at(r.image, area, {5, 20})), 0);
    }

    void glassShowsWhatIsBehind()
    {
        Scene s;
        s.environment.groundShadow = false;
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 24, Material::preset(8, Material()));
        const QRectF area(0, 0, 40, 40);
        for (const QColor& c : {QColor(0, 200, 0), QColor(0, 0, 220)}) {
            QImage back(200, 200, QImage::Format_RGB32);
            back.fill(c);
            const RenderResult r = renderScene(s, area, 3.0, Backend::Cpu, 1, back, QRectF(-20, -20, 80, 80));
            const QRgb p = at(r.image, area, {20, 20});
            QCOMPARE(qAlpha(p), 255);
            if (c.green() > 0)
                QVERIFY2(qGreen(p) > qRed(p) + 40 && qGreen(p) > qBlue(p) + 40, qPrintable(QColor(p).name()));
            else
                QVERIFY2(qBlue(p) > qRed(p) + 40 && qBlue(p) > qGreen(p) + 40, qPrintable(QColor(p).name()));
        }
    }

    void metalReflects()
    {
        Scene s;
        s.environment.groundShadow = false;
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 30, Material::preset(4, Material()));
        const QRectF area(0, 0, 40, 40);
        const RenderResult r = renderScene(s, area, 3.0);
        double lo = 255, hi = 0;
        for (double y = 8; y <= 32; y += 1)
            for (double x = 8; x <= 32; x += 1) {
                if (std::hypot(x - 20, y - 20) > 13)
                    continue;
                const double l = luma(at(r.image, area, {x, y}));
                lo = std::min(lo, l);
                hi = std::max(hi, l);
            }
        QVERIFY2(hi > 220 && lo < 140, qPrintable(QStringLiteral("%1..%2").arg(lo).arg(hi)));
    }

    void meshImportAndRender()
    {
        QStringList names;
        std::optional<Mesh> cube = parseObj(kCubeObj, &names);
        QVERIFY(cube);
        QCOMPARE(names, QStringList({QStringLiteral("rot"), QStringLiteral("blau")}));
        QCOMPARE(cube->triangleCount(), 12);
        QCOMPARE(cube->groups.size(), 2);
        // harte Kanten: je Fläche eigene Normalen -> 24 Ecken
        QCOMPARE(cube->vertexCount(), 24);
        // Rundlauf über den OBJ-Text
        std::optional<Mesh> back = parseObj(writeObj(*cube));
        QVERIFY(back);
        QCOMPARE(back->triangleCount(), 12);
        QCOMPARE(back->minimum.y, -1.0);
        const QString key = meshpool::add(*cube);
        QVERIFY(meshpool::contains(key));
        QCOMPARE(meshpool::addEncoded(meshpool::encoded(key)), key);

        Scene s;
        Body b;
        b.geometry.shape = Shape::Mesh;
        b.geometry.mesh = key;
        b.geometry.scale = 10.0;
        b.geometry.anchor = {20, 20};
        Part red, blue;
        red.material.color = Color(220, 20, 20);
        blue.material.color = Color(20, 20, 220);
        b.parts << red << blue;
        b.rotation = {25, 35, 0};
        s.bodies << b;
        const QRectF area(0, 0, 40, 40);
        const RenderResult r = renderScene(s, area, 4.0);
        QCOMPARE(qAlpha(at(r.image, area, {20, 20})), 255);
        bool sawRed = false, sawBlue = false;
        for (int y = 0; y < r.image.height(); ++y)
            for (int x = 0; x < r.image.width(); ++x) {
                const QRgb p = r.image.pixel(x, y);
                if (qAlpha(p) < 255)
                    continue;
                sawRed |= qRed(p) > qBlue(p) + 60;
                sawBlue |= qBlue(p) > qRed(p) + 60;
            }
        QVERIFY(sawRed && sawBlue);
        saveDemo(r.image, QStringLiteral("netz"));
    }

    void objectConversionAndDocument()
    {
        RectangleObject rect(QSizeF(40, 20));
        rect.move({10, 10});
        Style st;
        st.fill = Fill::solid(Color(0, 120, 200));
        st.stroke.reset();
        rect.setStyle(st);
        std::unique_ptr<Object3D> o = Object3D::fromObjects({&rect}, 8.0);
        QVERIFY(o);
        QCOMPARE(o->scene().bodies.size(), 1);
        QCOMPARE(o->sources().size(), 1);
        QVERIFY(o->localPath().boundingRect().adjusted(-0.01, -0.01, 0.01, 0.01).contains(QRectF(10, 10, 40, 20)));
        QVERIFY(o->renderBounds().contains(o->localPath().boundingRect()));
        QVERIFY(o->hitTest({30, 20}, 0.5, false));
        QVERIFY(!o->hitTest({80, 80}, 0.5, false));
        // Palettenfarbe färbt die Teile
        Style red = o->style();
        red.fill = Fill::solid(Color(255, 0, 0));
        o->setStyle(red);
        QCOMPARE(o->scene().bodies[0].parts[0].material.color, Color(255, 0, 0));
        QVERIFY(o->setPropertyValue(QStringLiteral("rotY"), 30.0));
        QCOMPARE(o->scene().rotation.y, 30.0);
        // Knoten-JSON
        const QJsonObject j = serial::toJson(*o);
        std::unique_ptr<Node> n = serial::fromJson(j);
        auto* back = node_cast<Object3D>(n.get());
        QVERIFY(back);
        QCOMPARE(QJsonDocument(back->scene().toJson()).toJson(), QJsonDocument(o->scene().toJson()).toJson());
        QCOMPARE(back->sources().size(), 1);
        // Dokument mit Netz speichern und laden
        std::optional<Mesh> cube = parseObj(kCubeObj);
        const QString key = meshpool::add(*cube);
        d3::Scene s = o->scene();
        Body mb;
        mb.geometry.shape = Shape::Mesh;
        mb.geometry.mesh = key;
        mb.parts << Part() << Part();
        s.bodies << mb;
        o->setScene(s);
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("3D"));
            tx.insert(doc.page(0).child(0)->id(), -1, std::move(o));
            tx.commit();
        }
        QString error;
        const QByteArray bytes = io::saveToBytes(doc, &error);
        QVERIFY2(!bytes.isEmpty(), qPrintable(error));
        QVERIFY(bytes.contains(("meshes/" + key + ".obj").toLatin1()));
        std::unique_ptr<Document> loaded = io::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        auto* l = node_cast<Object3D>(loaded->page(0).child(0)->child(0));
        QVERIFY(l);
        QCOMPARE(l->scene().bodies.size(), 2);
        QCOMPARE(l->scene().bodies[1].geometry.mesh, key);
    }

    void textBecomesBody()
    {
        TextObject t;
        t.setPlainText(QStringLiteral("3D"));
        Style st;
        st.fill = Fill::solid(Color(250, 180, 20));
        st.stroke.reset();
        t.setStyle(st);
        std::unique_ptr<Object3D> o = Object3D::fromObjects({&t}, 4.0);
        QVERIFY(o);
        QCOMPARE(o->scene().bodies.size(), 1);
        QVERIFY(!o->scene().bodies[0].parts.isEmpty());
        const QRectF b = t.boundingRect();
        const QRectF area = b.adjusted(-3, -3, 6, 6);
        Scene s = o->scene();
        s.bodies[0].geometry.bevel = BevelShape::Round;
        s.bodies[0].geometry.bevelWidth = 0.6;
        s.bodies[0].geometry.bevelDepth = 0.6;
        s.bodies[0].parts[0].material = Material::preset(5, s.bodies[0].parts[0].material);
        s.rotation = {-15, 25, 0};
        const RenderResult r = renderScene(s, area, 8.0, Backend::Cpu, 4);
        int opaque = 0;
        for (int y = 0; y < r.image.height(); ++y)
            for (int x = 0; x < r.image.width(); ++x)
                opaque += qAlpha(r.image.pixel(x, y)) == 255;
        QVERIFY(opaque > r.image.width() * r.image.height() / 20);
        saveDemo(r.image, QStringLiteral("text-gold"));
    }

    void gpuBackendsMatchCpu()
    {
        Scene s;
        QPainterPath circle;
        circle.addEllipse(QPointF(18, 18), 12, 12);
        Body b = profileBody(circle, Color(230, 120, 30), 8);
        b.geometry.bevel = BevelShape::Round;
        b.geometry.bevelWidth = 2;
        b.geometry.bevelDepth = 2;
        s.bodies << b;
        Material chrome = Material::preset(4, Material());
        s.bodies << primitiveBody(Primitive::Sphere, {44, 20}, 18, chrome);
        s.bodies << primitiveBody(Primitive::Box, {30, 40}, 14, Material::preset(11, Material()));
        // Muster mit Relief, Bild mit Normalen- und Rauheitskarte, HDRI-Umgebung
        Material bricks = *library::material(QStringLiteral("proc:backstein"));
        s.bodies << primitiveBody(Primitive::Cylinder, {12, 44}, 14, bricks);
        Material photo;
        photo.texture.kind = Texture::Kind::Image;
        photo.texture.mapping = Texture::Mapping::Box;
        photo.texture.scale = 8;
        QImage stripes(32, 32, QImage::Format_RGB32);
        stripes.fill(QColor(200, 180, 120));
        for (int y = 0; y < 32; y += 4)
            for (int x = 0; x < 32; ++x)
                stripes.setPixelColor(x, y, QColor(90, 60, 30));
        photo.texture.image = imagepool::addImage(stripes);
        photo.texture.normalMap = imagepool::addImage(solid(16, 16, QColor(200, 128, 220)));
        photo.texture.roughnessMap = imagepool::addImage(solid(16, 16, QColor(40, 40, 40)));
        s.bodies << primitiveBody(Primitive::Sphere, {52, 44}, 14, photo);
        // Feuer (Volumen, Licht aus dem Volumen, Rauch): auf allen Rechenwegen gleich
        Body flame;
        flame.geometry.shape = Shape::Fire;
        flame.geometry.fire.width = 4;
        flame.geometry.fire.height = 12;
        flame.geometry.fire.smoke = 30;
        flame.geometry.anchor = QPointF(30, 30);
        s.bodies << flame;
        s.environment.hdri = hdrpool::add(writeHdr(skyHdr()));
        s.rotation = {15, -20, 0};
        const QRectF area(0, 0, 64, 56);
        const RenderResult cpu = renderScene(s, area, 2.0, Backend::Cpu, 4);
        QVERIFY(!cpu.image.isNull());
        int tested = 0;
        for (Backend gb : candidateBackends()) {
            if (gb == Backend::Cpu)
                continue;
            QString why;
            QElapsedTimer init;
            init.start();
            const bool available = backendAvailable(gb, &why);
            qInfo("%s: Start %lld ms", qPrintable(backendName(gb)), init.elapsed());
            if (!available) {
                qInfo("%s: nicht verfügbar (%s)", qPrintable(backendName(gb)), qPrintable(why));
                continue;
            }
            init.restart();
            const RenderResult g = renderScene(s, area, 2.0, gb, 4);
            qInfo("%s: erstes Bild %lld ms", qPrintable(backendName(gb)), init.elapsed());
            QVERIFY2(g.backend == gb, qPrintable(backendName(gb) + QStringLiteral(": ") + g.error));
            const double d = meanDiff(cpu.image, g.image);
            qInfo("%s (%s): Abweichung zur CPU %.2f", qPrintable(backendName(gb)), qPrintable(backendDevice(gb)), d);
            saveDemo(g.image, QStringLiteral("gpu-") + backendName(gb).remove(QLatin1Char(' ')));
            QVERIFY2(d < 3.0, qPrintable(QStringLiteral("%1 weicht ab: %2").arg(backendName(gb)).arg(d)));
            ++tested;
        }
        saveDemo(cpu.image, QStringLiteral("gpu-referenz-cpu"));
        if (!tested)
            QSKIP("keine GPU verfügbar");
    }

    void hdrFilesAndIrradiance()
    {
        const HdrImage sky = skyHdr();
        const QByteArray flat = writeHdr(sky);
        HdrImage back = parseHdr(flat);
        QCOMPARE(back.width, 64);
        QCOMPARE(back.height, 32);
        for (size_t i = 0; i < sky.rgb.size(); ++i)
            QVERIFY(std::abs(back.rgb[i] - sky.rgb[i]) <= sky.rgb[i] * 0.02f + 1e-3f);
        // Lauflängenkodierte Fassung (wie die meisten .hdr-Dateien)
        QByteArray rle = "#?RADIANCE\nFORMAT=32-bit_rle_rgbe\n\n-Y 32 +X 64\n";
        const std::vector<std::uint32_t> px = sky.packedRgbe();
        for (int y = 0; y < 32; ++y) {
            rle += char(2);
            rle += char(2);
            rle += char(0);
            rle += char(64);
            for (int c = 0; c < 4; ++c) {
                const auto val = [&](int i) { return char((px[size_t(y) * 64 + i] >> (8 * c)) & 255); };
                int x = 0;
                while (x < 64) {
                    int run = 1;
                    while (x + run < 64 && run < 127 && val(x + run) == val(x))
                        ++run;
                    if (run > 2) {
                        rle += char(128 + run);
                        rle += val(x);
                        x += run;
                    } else {
                        rle += char(1);
                        rle += val(x);
                        ++x;
                    }
                }
            }
        }
        const HdrImage fromRle = parseHdr(rle);
        QCOMPARE(fromRle.rgb.size(), back.rgb.size());
        for (size_t i = 0; i < back.rgb.size(); ++i)
            QCOMPARE(fromRle.rgb[i], back.rgb[i]);
        QVERIFY(parseHdr("kein hdr").isNull());
        // Einstrahlung von oben heller als von unten
        const std::vector<float> irr = sky.irradiance(8, 4);
        QVERIFY(irr[0] > 5 * irr[(3 * 8) * 3]);
        const QString key = hdrpool::add(flat);
        QVERIFY(hdrpool::contains(key));
        QCOMPARE(hdrpool::encoded(key), flat);
    }

    void hdriLightsTheScene()
    {
        Scene s;
        s.environment.groundShadow = false;
        s.bodies << primitiveBody(Primitive::Sphere, {15, 20}, 20, Material::preset(4, Material()));
        Material white;
        white.color = Color(220, 220, 220);
        s.bodies << primitiveBody(Primitive::Sphere, {40, 20}, 20, white);
        const QRectF area(0, 0, 55, 40);
        const RenderResult plain = renderScene(s, area, 3.0);
        s.environment.hdri = hdrpool::add(writeHdr(skyHdr()));
        const RenderResult lit = renderScene(s, area, 3.0);
        QVERIFY2(meanDiff(plain.image, lit.image) > 3.0, qPrintable(QString::number(meanDiff(plain.image, lit.image))));
        // Chrom spiegelt oberhalb der Mitte den hellen Himmel (Panorama oben = Seite oben); die Mitte selbst sieht
        // genau auf die Grenze hell/dunkel
        QVERIFY2(luma(at(lit.image, area, {15, 15})) > 120, qPrintable(QString::number(luma(at(lit.image, area, {15, 15})))));
        s.environment.hdriIntensity = 20;
        const RenderResult dim = renderScene(s, area, 3.0);
        QVERIFY(luma(at(dim.image, area, {15, 15})) < luma(at(lit.image, area, {15, 15})) - 20);
        saveDemo(lit.image, QStringLiteral("hdri"));
    }

    void lightKindsAndTemperature()
    {
        // Farbtemperatur: warm = rot über blau, kalt umgekehrt, Tageslicht fast weiss, Helligkeit 1
        const Vec3 warm = kelvinToLinear(2700), cold = kelvinToLinear(9000), day = kelvinToLinear(6504);
        QVERIFY(warm.x > warm.z * 3.0);
        QVERIFY(cold.z > cold.x);
        QVERIFY(std::abs(day.x - day.z) < 0.08);
        QVERIFY(std::abs(0.2126 * warm.x + 0.7152 * warm.y + 0.0722 * warm.z - 1.0) < 1e-6);
        Light candle;
        candle.temperature = 1900;
        QVERIFY(candle.shownColor().r > candle.shownColor().b + 100);
        // Lichtarten: Vorlagen und JSON-Rundlauf
        QCOMPARE(Light::presetNames().size(), 10);
        Scene s;
        Light::applyPreset(2, s.lights[0], s.environment); // Neonröhre
        QCOMPARE(s.lights[0].kind, LightKind::Tube);
        QVERIFY(s.lights[0].distance > 0 && s.lights[0].temperature > 0);
        Light::applyPreset(9, s.lights[1], s.environment); // Abendlicht: Sonne und Himmel
        QVERIFY(s.lights[1].isSun());
        QCOMPARE(s.environment.kind, Environment::Kind::Sky);
        s.lights[0].spotAngle = 30;
        const Scene back = Scene::fromJson(s.toJson());
        QCOMPARE(back.lights, s.lights);
        QCOMPARE(back.environment, s.environment);
        Material m = Material::preset(14, Material());
        m.anisotropy = 70;
        QCOMPARE(Material::fromJson(m.toJson()), m);
        QCOMPARE(m.dispersion, 44.0);
    }

    void localLightsShine()
    {
        // Weisse Kugel: Punktlicht, Röhre und Fläche von links beleuchten die linke Seite heller als die rechte;
        // Scheinwerfer mit engem Kegel daneben vorbei gerichtet bleibt dunkel; Abstand ändert die Stärke in der
        // Mitte nicht (Stärke gilt am Szenenmittelpunkt)
        Scene s;
        s.environment.groundShadow = false;
        s.environment.ambient = 0;
        Material white;
        white.color = Color(230, 230, 230);
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 24, white);
        const QRectF area(0, 0, 40, 40);
        auto sides = [&](const Light& l) {
            Scene sc = s;
            sc.lights = {l};
            const RenderResult r = renderScene(sc, area, 3.0, Backend::Cpu, 16);
            return std::pair<double, double>(luma(at(r.image, area, {12, 20})), luma(at(r.image, area, {28, 20})));
        };
        for (LightKind k : {LightKind::Point, LightKind::Tube, LightKind::Panel}) {
            Light l;
            l.kind = k;
            l.azimuth = 180;
            l.elevation = 20;
            l.distance = 300;
            l.size = k == LightKind::Point ? 40 : 200;
            l.size2 = k == LightKind::Tube ? 20 : 200;
            const auto [left, right] = sides(l);
            QVERIFY2(left > right + 40, qPrintable(QStringLiteral("%1: %2 / %3").arg(int(k)).arg(left).arg(right)));
        }
        Light near;
        near.azimuth = 180, near.elevation = 20, near.distance = 200, near.size = 30;
        Light far = near;
        far.distance = 5000;
        QVERIFY(std::abs(sides(near).first - sides(far).first) < 30);
        Light spot = near;
        spot.spotAngle = 20;
        spot.distance = 2000;
        QVERIFY(sides(spot).first > 100);
        // Kegel zeigt auf die Mitte; ein Kugelpunkt seitlich davon liegt ausserhalb des engen Kegels
        spot.spotAngle = 1.0;
        spot.spotSoftness = 1.0;
        spot.distance = 100;
        QVERIFY(sides(spot).first < sides(near).first - 40);
    }

    void skyEnvironment()
    {
        // Himmel: mittags blau oben; abends (Sonne tief, rechts) wärmer gegen die Sonne als gegenüber
        Scene s;
        s.environment.groundShadow = false;
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 24, Material::preset(4, Material()));
        Light::applyPreset(5, s.lights[0], s.environment);
        s.lights.removeAt(1);
        const QRectF area(0, 0, 40, 40);
        const RenderResult noon = renderScene(s, area, 3.0, Backend::Cpu, 8);
        QVERIFY(!noon.image.isNull());
        const QRgb top = at(noon.image, area, {20, 11}); // spiegelt Richtung Seite oben = Himmel
        QVERIFY2(qBlue(top) > qRed(top), qPrintable(QStringLiteral("%1 %2 %3").arg(qRed(top)).arg(qGreen(top)).arg(qBlue(top))));
        Light::applyPreset(9, s.lights[0], s.environment);
        const RenderResult evening = renderScene(s, area, 3.0, Backend::Cpu, 8);
        const QRgb right = at(evening.image, area, {30, 18}), left = at(evening.image, area, {10, 18});
        QVERIFY(double(qRed(right)) / std::max(1, qBlue(right)) > double(qRed(left)) / std::max(1, qBlue(left)));
        saveDemo(evening.image, QStringLiteral("himmel-abend"));
    }

    // Schattenfänger: Freie Seite bleibt völlig durchsichtig, auch unter ungleichmässigem Himmel (Abendlicht).
    // Früher dunkelte das ganze Bildrechteck um rund 8 % ab: auf dunklem Hintergrund ein sichtbarer Kasten.
    void groundShadowLeavesFreePageClear()
    {
        Scene s;
        s.bodies << primitiveBody(Primitive::Sphere, {40, 40}, 12, Material::preset(4, Material()));
        Light::applyPreset(9, s.lights[0], s.environment); // Abendlicht: tiefe Sonne und Himmel
        QVERIFY(s.environment.groundShadow);
        const QRectF area(0, 0, 80, 80);
        const RenderResult r = renderScene(s, area, 2.0, Backend::Cpu, 24);
        QVERIFY(!r.image.isNull());
        int clearCorners = 0;
        QStringList seen;
        for (const QPointF& p : {QPointF(3, 3), QPointF(77, 3), QPointF(3, 77), QPointF(77, 77)}) {
            const int a = qAlpha(at(r.image, area, p));
            seen << QString::number(a);
            if (a <= 1)
                ++clearCorners;
        }
        // höchstens eine Ecke kann im langen Abendschatten liegen
        QVERIFY2(clearCorners >= 3, qPrintable(seen.join(' ')));
        // die Kugel wirft trotzdem einen Schatten
        int shadowed = 0;
        for (int y = 0; y < r.image.height(); y += 2)
            for (int x = 0; x < r.image.width(); x += 2)
                if (qAlpha(r.image.pixel(x, y)) > 40 && qAlpha(r.image.pixel(x, y)) < 250)
                    ++shadowed;
        QVERIFY(shadowed > 20);
    }

    // Feuer (Partikel -> Volumen): eine Kerze mit aufgesetzter Flamme. Die Flamme leuchtet warm über dem Docht,
    // ist oben zu Ende, beleuchtet das Wachs und ändert die Lage der Kerze nicht
    void candleFlame()
    {
        Scene s;
        Material wax;
        wax.color = Color(238, 224, 196);
        wax.roughness = 45;
        wax.translucency = 60;
        wax.scatterDistance = 4;
        s.bodies << primitiveBody(Primitive::Cylinder, {40, 80}, 18, wax);
        s.bodies[0].geometry.size = {18, 46, 18}; // Oberkante y = 57, Mitte z = 9
        s.lights[0].intensity = 15;
        s.environment.ambient = 6;
        const Layout before = layout(s);
        Body flame;
        flame.geometry.shape = Shape::Fire;
        flame.geometry.fire.width = 5.0;
        flame.geometry.fire.height = 20.0;
        flame.geometry.anchor = QPointF(40, 57);
        flame.offset.z = 9.0 - 2.5; // auf die Mitte der Kerze (die Scheibe liegt sonst bei z = r)
        s.bodies << flame;
        const Layout after = layout(s);
        // die Flamme verschiebt die Kerze nicht (Drehmitte bleibt)
        QVERIFY(std::abs(after.bodies[0].trans.x - before.bodies[0].trans.x) < 1e-9);
        QVERIFY(std::abs(after.bodies[0].trans.y - before.bodies[0].trans.y) < 1e-9);
        // der Umriss reicht über die Flammenspitze hinaus
        const QRectF outline = after.outline(s, false).boundingRect();
        QVERIFY2(outline.top() < 57 - 20, qPrintable(QString::number(outline.top())));
        // Volumen: hell über dem Docht, oben zu Ende, Mitte des Leuchtens über der Quelle
        const auto vol = fireVolume(s.bodies[1], after.bodies[1], 1);
        QVERIFY(vol && vol->nx > 8 && vol->ny > 8 && vol->nz > 8);
        QVERIFY(vol->intensity.x > vol->intensity.y && vol->intensity.y > vol->intensity.z); // warm
        QVERIFY2(vol->centroid.y < 57 && vol->centroid.y > 57 - 20, qPrintable(QString::number(vol->centroid.y)));
        QVERIFY(std::abs(vol->centroid.x - 40) < 1.5);
        QCOMPARE(fireVolume(s.bodies[1], after.bodies[1], 1).get(), vol.get()); // zwischengespeichert

        const QRectF area(10, 20, 60, 90);
        QImage navy(60, 90, QImage::Format_RGB32);
        navy.fill(QColor(12, 23, 48));
        const RenderResult lit = renderScene(s, area, 3.0, Backend::Cpu, 32, navy, area);
        Scene dark = s;
        dark.bodies[1].geometry.fire.intensity = 0.0;
        const RenderResult unlit = renderScene(dark, area, 3.0, Backend::Cpu, 32, navy, area);
        QVERIFY(!lit.image.isNull() && !unlit.image.isNull());
        if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty()) {
            for (const auto& [img, name] : {std::pair{lit.image, "kerze-flamme"}, std::pair{unlit.image, "kerze-ohne"}}) {
                QImage shot(img.size(), QImage::Format_ARGB32_Premultiplied);
                shot.fill(QColor(12, 23, 48));
                QPainter p(&shot);
                p.drawImage(0, 0, img);
                p.end();
                shot.save(QDir(dir).filePath(QStringLiteral("%1.png").arg(QLatin1String(name))));
            }
        }
        // Flamme: hell und warm über dem Docht, auch ohne Körper dahinter
        const QRgb f = at(lit.image, area, QPointF(40, 57 - 6));
        qInfo("Flamme %d %d %d a%d", qRed(f), qGreen(f), qBlue(f), qAlpha(f));
        for (const QPointF& q : {QPointF(40, 57.5), QPointF(40, 59), QPointF(40, 62), QPointF(33, 59), QPointF(40, 70)}) {
            const QRgb a = at(lit.image, area, q), b = at(unlit.image, area, q);
            qInfo("  %.1f,%.1f mit %d %d %d  ohne %d %d %d", q.x(), q.y(), qRed(a), qGreen(a), qBlue(a), qRed(b), qGreen(b), qBlue(b));
        }
        QVERIFY2(luma(f) > 150 && qRed(f) >= qGreen(f) && qGreen(f) >= qBlue(f) && qAlpha(f) > 40,
                 qPrintable(QStringLiteral("%1 %2 %3 a%4").arg(qRed(f)).arg(qGreen(f)).arg(qBlue(f)).arg(qAlpha(f))));
        // weit über der Spitze nichts mehr
        QVERIFY(luma(at(lit.image, area, QPointF(40, 57 - 32))) < 20);
        // Wachs unter der Flamme beleuchtet: oben deutlich heller und wärmer als ohne Flamme (Licht dringt durch die
        // Oberseite ins Wachs), weiter unten kaum noch
        const QRgb top = at(lit.image, area, QPointF(40, 57.5)), topOff = at(unlit.image, area, QPointF(40, 57.5));
        QVERIFY2(qRed(top) > qRed(topOff) + 40 && qRed(top) - qBlue(top) > qRed(topOff) - qBlue(topOff) + 30,
                 qPrintable(QStringLiteral("%1/%2").arg(qRed(top)).arg(qRed(topOff))));
        const QRgb low = at(lit.image, area, QPointF(40, 95)), lowOff = at(unlit.image, area, QPointF(40, 95));
        QVERIFY(std::abs(qRed(low) - qRed(lowOff)) < 20);
    }

    // Brennende Schrift: Flammen wachsen aus den Oberkanten der Buchstaben, darüber Rauch
    void burningLetters()
    {
        QPainterPath word;
        QFont font(QStringLiteral("Arial"));
        font.setPixelSize(20);
        font.setBold(true);
        word.addText(QPointF(10, 70), font, QStringLiteral("FEUER"));
        Material red;
        red.color = Color(150, 20, 20);
        Scene s;
        Body text;
        text.geometry.shape = Shape::Extrude;
        text.geometry.depth = 6;
        Part part;
        part.profile = word;
        part.material = red;
        text.parts << part;
        s.bodies << text;
        Body flames;
        flames.parts = text.parts;
        flames.geometry.shape = Shape::Fire;
        flames.geometry.depth = 6;
        flames.geometry.fire.height = 14;
        flames.geometry.fire.turbulence = 45;
        flames.geometry.fire.temperature = 1500;
        flames.geometry.fire.smoke = 60;
        s.bodies << flames;
        s.lights[0].intensity = 25;
        const Layout l = layout(s);
        const auto vol = fireVolume(s.bodies[1], l.bodies[1], 1);
        QVERIFY(vol);
        // Mitte des Leuchtens über der Schrift (Oberkante y ≈ 55)
        const QRectF b = word.boundingRect();
        QVERIFY2(vol->centroid.y < b.top() + 2 && vol->centroid.y > b.top() - 14, qPrintable(QString::number(vol->centroid.y)));
        QVERIFY(vol->centroid.x > b.left() && vol->centroid.x < b.right());
        const QRectF area(0, 10, 100, 70);
        QImage navy(100, 70, QImage::Format_RGB32);
        navy.fill(QColor(12, 23, 48));
        const RenderResult r = renderScene(s, area, 3.0, Backend::Cpu, 32, navy, area);
        QVERIFY(!r.image.isNull());
        if (const QString dir = qEnvironmentVariable("VEK_SCREENSHOT_DIR"); !dir.isEmpty()) {
            QImage shot(r.image.size(), QImage::Format_ARGB32_Premultiplied);
            shot.fill(QColor(12, 23, 48));
            QPainter p(&shot);
            p.drawImage(0, 0, r.image);
            p.end();
            shot.save(QDir(dir).filePath(QStringLiteral("schrift-brennt.png")));
        }
        // über der Schrift: helle, warme Flammen in einem Streifen über den Buchstaben
        int bright = 0;
        for (double x = b.left(); x < b.right(); x += 0.5) {
            const QRgb c = at(r.image, area, QPointF(x, b.top() - 3));
            if (luma(c) > 120 && qRed(c) > qBlue(c) + 40)
                ++bright;
        }
        QVERIFY2(bright > 10, qPrintable(QString::number(bright)));
        // weit über den Flammen Rauch: deckt etwas (Alpha), leuchtet aber nicht
        int smoky = 0;
        for (double x = b.left(); x < b.right(); x += 0.5) {
            const QRgb c = at(r.image, area, QPointF(x, b.top() - 22));
            if (qAlpha(c) > 8 && luma(c) < 120)
                ++smoky;
        }
        QVERIFY2(smoky > 10, qPrintable(QString::number(smoky)));
    }

    void denoiserSmoothsNoise()
    {
        // Mit Open Image Denoise: wenige Abtastwerte, Rauschen auf einer matten Kugel deutlich geringer
        QString why;
        if (!denoiseAvailable(&why))
            QSKIP(qPrintable(why));
        Scene s;
        Material matte;
        matte.color = Color(200, 200, 200);
        matte.roughness = 80;
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 30, matte);
        s.lights[0].softness = 100;
        const QRectF area(0, 0, 40, 40);
        auto noise = [&](bool dn) {
            RenderRequest r;
            r.scene = s;
            r.area = area;
            r.size = QSize(160, 160);
            r.samples = 4;
            r.backend = Backend::Cpu;
            r.denoise = dn;
            const QImage img = render(r).image;
            // mittlere Abweichung zum Nachbarn im Inneren der Kugel
            double sum = 0;
            int n = 0;
            for (int y = 50; y < 110; ++y)
                for (int x = 50; x < 110; ++x)
                    sum += std::abs(luma(img.pixel(x, y)) - luma(img.pixel(x + 1, y))), ++n;
            return sum / n;
        };
        const double raw = noise(false), clean = noise(true);
        qInfo("Entrauscher %s: Rauschen %.2f -> %.2f", qPrintable(denoiseDevice()), raw, clean);
        QVERIFY2(clean < raw * 0.5, qPrintable(QStringLiteral("%1 / %2").arg(raw).arg(clean)));
    }

    void slicedSphere()
    {
        // Geschichtete Kugel (wie im Vorbild-Video, aber echt 3D): Kugel in 5 Scheiben mit Fuge, Regenbogen
        Scene s;
        Material plastic = Material::preset(0, Material());
        plastic.color = Color(225, 45, 55);
        Body b = primitiveBody(Primitive::Sphere, {40, 40}, 60, plastic);
        b.geometry.slices = 5;
        b.geometry.sliceGap = 3.0;
        b.geometry.sliceColors = 1;
        s.bodies << b;
        s.rotation = {-22, 0, 0};
        // Ausdehnung wächst um die Fugen
        Vec3 mn, mx;
        bodyExtent(b, &mn, &mx, nullptr, nullptr);
        QVERIFY(std::abs((mx.y - mn.y) - 72.0) < 1e-6);
        QCOMPARE(Geometry::fromJson(b.geometry.toJson()), b.geometry);
        QCOMPARE(sliceColor(plastic.color, 1, 0, 5), plastic.color);
        QVERIFY(sliceColor(plastic.color, 1, 2, 5) != plastic.color);
        const QRectF area(0, 0, 80, 80);
        const RenderResult r = renderScene(s, area, 4.0, Backend::Cpu, 16);
        QVERIFY(!r.image.isNull());
        // Regenbogen: mindestens vier verschiedene Farbtöne auf der Kugel
        QSet<int> hues;
        for (int y = 0; y < r.image.height(); y += 2)
            for (int x = 0; x < r.image.width(); x += 2) {
                const QColor c = QColor::fromRgba(r.image.pixel(x, y));
                if (c.alpha() == 255 && c.hsvSaturation() > 120 && c.value() > 60)
                    hues << c.hsvHue() / 30;
            }
        QVERIFY2(hues.size() >= 4, qPrintable(QString::number(hues.size())));
        // in der Fuge scheint die Seite durch oder es liegt Schatten: dunkler als die Scheiben darüber und darunter
        saveDemo(r.image, QStringLiteral("kugel-scheiben"));
    }

    void translucencyLetsLightIn()
    {
        // Durchscheinen: Kugel von rechts beleuchtet; links (Schattenseite) dringt Licht durch, heller als ohne
        Scene s;
        s.environment.groundShadow = false;
        s.environment.ambient = 2;
        Material wax;
        wax.color = Color(240, 225, 200);
        wax.roughness = 50;
        s.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 20, wax);
        s.lights = {Light()};
        s.lights[0].azimuth = 0;
        s.lights[0].elevation = 5;
        s.lights[0].softness = 10;
        const QRectF area(0, 0, 40, 40);
        auto leftSide = [&](double translucency) {
            Scene sc = s;
            sc.bodies[0].parts[0].material.translucency = translucency;
            sc.bodies[0].parts[0].material.scatterDistance = 4.0;
            const RenderResult r = renderScene(sc, area, 3.0, Backend::Cpu, 32);
            return luma(at(r.image, area, {14, 20}));
        };
        const double opaque = leftSide(0), translucent = leftSide(90);
        QVERIFY2(translucent > opaque + 8, qPrintable(QStringLiteral("%1 / %2").arg(opaque).arg(translucent)));
        Material m;
        m.translucency = 40;
        m.scatterDistance = 2.5;
        QCOMPARE(Material::fromJson(m.toJson()), m);
    }

    void combinedBodies()
    {
        // Verknüpfen wie bei Vektoren, aber räumlich: Würfel mit Bohrung, Schnittmenge mit einer Kugel,
        // weich verschmolzene Kugeln, verschachtelt (Würfel minus (Rohr minus Stift))
        Scene s;
        s.environment.groundShadow = false;
        Material plastic;
        plastic.color = Color(60, 120, 220);
        const QRectF area(0, 0, 60, 60);
        auto alphaAt = [&](const Scene& sc, QPointF mm, Backend backend = Backend::Cpu) {
            const RenderResult r = renderScene(sc, area, 2.0, backend, 1);
            return qAlpha(at(r.image, area, mm));
        };
        auto drill = [&](double diameter, Combine how) {
            Body d = primitiveBody(Primitive::Cylinder, {30, 30}, diameter, plastic);
            d.geometry.size = {diameter, 80, diameter};
            d.rotation = {90, 0, 0}; // Achse zur Kamera, durch den Würfel
            d.combine = how;
            return d;
        };
        // Bohrung: ohne Verknüpfung sieht man den Zylinder, mit Verknüpfung ein Loch
        Scene holed = s;
        holed.bodies << primitiveBody(Primitive::Box, {30, 30}, 40, plastic) << drill(16, Combine::None);
        QCOMPARE(alphaAt(holed, {30, 30}), 255);
        holed.bodies[1].combine = Combine::Trim;
        QCOMPARE(visibleBodies(holed), (QList<bool>{true, false}));
        QCOMPARE(alphaAt(holed, {30, 30}), 0);
        QCOMPARE(alphaAt(holed, {14, 14}), 255);
        // das Werkzeug zählt nicht für die Lage der Seite
        QVERIFY(std::abs(layout(holed).groundZ) < 0.5);
        const RenderResult shown = renderScene(holed, area, 4.0, Backend::Cpu, 16);
        saveDemo(shown.image, QStringLiteral("verknuepft-bohrung"));
        // Schnittmenge Würfel und Kugel: die Ecken fallen weg
        Scene both = s;
        Body ball = primitiveBody(Primitive::Sphere, {30, 30}, 50, plastic);
        ball.offset = {0, 0, -5};
        both.bodies << primitiveBody(Primitive::Box, {30, 30}, 40, plastic) << ball;
        QCOMPARE(alphaAt(both, {11.5, 11.5}), 255);
        both.bodies[1].combine = Combine::Intersect;
        QCOMPARE(alphaAt(both, {11.5, 11.5}), 0);
        QCOMPARE(alphaAt(both, {30, 30}), 255);
        // Verschmelzen mit weichem Übergang füllt die Lücke zwischen zwei Kugeln
        Scene pair = s;
        pair.bodies << primitiveBody(Primitive::Sphere, {15, 30}, 20, plastic) << primitiveBody(Primitive::Sphere, {39, 30}, 20, plastic);
        pair.bodies[1].combine = Combine::Weld;
        QCOMPARE(alphaAt(pair, {27, 30}), 0);
        pair.bodies[1].blend = 10;
        QCOMPARE(alphaAt(pair, {27, 30}), 255);
        // Klammern: Würfel minus (Rohr minus Stift) lässt einen Stift im Loch stehen
        Scene nested = s;
        nested.bodies << primitiveBody(Primitive::Box, {30, 30}, 40, plastic) << drill(24, Combine::Trim) << drill(8, Combine::Trim);
        nested.bodies[1].open = 1;
        nested.bodies[2].close = 1;
        QCOMPARE(visibleBodies(nested), (QList<bool>{true, false, false}));
        QCOMPARE(alphaAt(nested, {30, 30}), 255);
        QCOMPARE(alphaAt(nested, {38, 30}), 0);
        QCOMPARE(alphaAt(nested, {14, 14}), 255);
        QCOMPARE(Body::fromJson(nested.bodies[1].toJson()), nested.bodies[1]);
        pair.bodies[1].combine = Combine::Weld;
        QCOMPARE(Body::fromJson(pair.bodies[1].toJson()), pair.bodies[1]);
        // GPU rechnet gleich
        const RenderResult cpuImg = renderScene(nested, area, 2.0, Backend::Cpu, 4);
        for (Backend gb : candidateBackends()) {
            if (gb == Backend::Cpu || !backendAvailable(gb, nullptr))
                continue;
            const RenderResult g = renderScene(nested, area, 2.0, gb, 4);
            QVERIFY2(g.backend == gb, qPrintable(g.error));
            const double d = meanDiff(cpuImg.image, g.image);
            qInfo("%s: Abweichung %.2f", qPrintable(backendName(gb)), d);
            QVERIFY2(d < 3.0, qPrintable(QStringLiteral("%1 weicht ab: %2").arg(backendName(gb)).arg(d)));
        }
    }

    void mapsShapeTheSurface()
    {
        Scene s;
        s.environment.groundShadow = false;
        Material m;
        m.color = Color(255, 255, 255);
        m.gloss = 100;
        m.roughness = 50;
        m.texture.kind = Texture::Kind::Image;
        m.texture.mapping = Texture::Mapping::Planar;
        m.texture.image = imagepool::addImage(solid(16, 16, QColor(180, 180, 180)));
        s.bodies << profileBody(rectPath({0, 0, 30, 30}), Color(255, 255, 255), 4);
        s.bodies[0].parts[0].material = m;
        const QRectF area(-2, -2, 34, 34);
        const RenderResult flat = renderScene(s, area, 3.0);
        // Normalenkarte kippt die Fläche nach rechts (vom Licht weg) -> dunkler
        s.bodies[0].parts[0].material.texture.normalMap = imagepool::addImage(solid(16, 16, QColor(230, 128, 180)));
        const RenderResult tilted = renderScene(s, area, 3.0);
        const double lf = luma(at(flat.image, area, {15, 15})), lt = luma(at(tilted.image, area, {15, 15}));
        QVERIFY2(lt < lf - 10, qPrintable(QStringLiteral("%1 / %2").arg(lf).arg(lt)));
        // Rauheitskarte: glatt (schwarz) zeigt ein helleres Glanzlicht als rau (weiss)
        Scene g;
        g.environment.groundShadow = false;
        Material sm = m;
        sm.texture.image = imagepool::addImage(solid(16, 16, QColor(60, 60, 200)));
        sm.texture.mapping = Texture::Mapping::Sphere;
        sm.texture.roughnessMap = imagepool::addImage(solid(16, 16, QColor(0, 0, 0)));
        g.bodies << primitiveBody(Primitive::Sphere, {20, 20}, 30, sm);
        const QRectF ga(0, 0, 40, 40);
        const RenderResult smooth = renderScene(g, ga, 3.0);
        g.bodies[0].parts[0].material.texture.roughnessMap = imagepool::addImage(solid(16, 16, QColor(255, 255, 255)));
        const RenderResult rough = renderScene(g, ga, 3.0);
        // glatt: kleines, gesättigtes Glanzlicht; rau: breit und gedämpft
        int satSmooth = 0, satRough = 0;
        for (int y = 0; y < smooth.image.height(); ++y)
            for (int x = 0; x < smooth.image.width(); ++x) {
                satSmooth += luma(smooth.image.pixel(x, y)) > 250;
                satRough += luma(rough.image.pixel(x, y)) > 250;
            }
        QVERIFY2(satSmooth > 0 && satRough == 0, qPrintable(QStringLiteral("%1 / %2").arg(satSmooth).arg(satRough)));
        QVERIFY(meanDiff(smooth.image, rough.image) > 2.0);
    }

    void allPatternsRenderDistinct()
    {
        const QRectF area(0, 0, 30, 30);
        QList<QImage> images;
        QList<int> kinds;
        for (int k = 0; k < int(Texture::Kind::Count); ++k) {
            if (k == int(Texture::Kind::Image))
                continue;
            Material m;
            m.color = Color(220, 40, 40);
            m.texture.kind = Texture::Kind(k);
            m.texture.mapping = Texture::Mapping::Box;
            m.texture.color2 = Color(40, 60, 220);
            m.texture.color3 = Color(30, 200, 60);
            m.texture.scale = 9;
            m.texture.bump = 60;
            Scene s;
            s.environment.groundShadow = false;
            s.bodies << primitiveBody(Primitive::Sphere, {15, 15}, 26, m);
            s.rotation = {20, 30, 0};
            const RenderResult r = renderScene(s, area, 2.0);
            QVERIFY2(qAlpha(at(r.image, area, {15, 15})) == 255, qPrintable(Texture::kindName(Texture::Kind(k))));
            QVERIFY(!Texture::kindName(Texture::Kind(k)).isEmpty());
            for (qsizetype i = 0; i < images.size(); ++i)
                QVERIFY2(meanDiff(images[i], r.image) > 0.3, qPrintable(QStringLiteral("Muster %1 gleicht Muster %2").arg(k).arg(kinds[i])));
            images << r.image;
            kinds << k;
            saveDemo(r.image, QStringLiteral("muster-%1").arg(k, 2, 10, QLatin1Char('0')));
        }
    }

    void proceduralLibrary()
    {
        int procedural = 0;
        QSet<QString> ids;
        for (const library::Entry& e : library::materials()) {
            QVERIFY(!ids.contains(e.id));
            ids << e.id;
            if (!e.procedural)
                continue;
            ++procedural;
            QVERIFY(!e.name.isEmpty());
            QVERIFY(!library::categoryName(e.category).isEmpty());
            const std::optional<Material> m = library::material(e.id);
            QVERIFY2(m, qPrintable(e.id));
            // Muster, oder ein Grundmaterial ohne Muster (Glas, Diamant, Metall, Wachs, Jade)
            QVERIFY2(m->texture.kind != Texture::Kind::Image && (m->texture.kind != Texture::Kind::None || m->transparency > 0 || m->metal > 0 || m->translucency > 0),
                     qPrintable(e.id));
        }
        QVERIFY(procedural >= 44);
        QCOMPARE(library::material(QStringLiteral("proc:diamant"))->dispersion, 44.0);
        QCOMPARE(library::categoryName(QStringLiteral("wood")), QStringLiteral("Holz"));
        QVERIFY(!library::material(QStringLiteral("proc:gibt-es-nicht")));
    }

    void libraryInstallsDownloads()
    {
        QTemporaryDir dir;
        library::setUserDirectory(dir.path());
        library::Entry meta;
        meta.id = QStringLiteral("test:stein");
        meta.name = QStringLiteral("Teststein");
        meta.category = QStringLiteral("stone");
        meta.source = QStringLiteral("Test");
        meta.size = 250;
        const QHash<QString, QByteArray> maps{{QStringLiteral("color"), encodeImage(solid(32, 32, QColor(120, 120, 120)))},
                                              {QStringLiteral("normal"), encodeImage(solid(32, 32, QColor(128, 128, 255)))},
                                              {QStringLiteral("roughness"), encodeImage(solid(32, 32, QColor(200, 200, 200)))}};
        QString error;
        QVERIFY2(library::installMaterial(meta, maps, encodeImage(solid(16, 16, Qt::gray)), &error), qPrintable(error));
        const std::optional<library::Entry> e = library::find(meta.id);
        QVERIFY(e && e->userInstalled && !e->preview.isEmpty());
        QCOMPARE(e->name, QStringLiteral("Teststein"));
        std::optional<Material> m = library::material(meta.id);
        QVERIFY(m);
        QVERIFY(!m->texture.image.isEmpty() && !m->texture.normalMap.isEmpty() && !m->texture.roughnessMap.isEmpty());
        QVERIFY(m->texture.metalMap.isEmpty());
        QCOMPARE(m->texture.scale, 250.0);
        QCOMPARE(m->texture.mapping, Texture::Mapping::Box);
        // ambientCG-Archiv
        QBuffer zipBuffer;
        zipBuffer.open(QIODevice::WriteOnly);
        {
            QZipWriter zip(&zipBuffer);
            zip.addFile(QStringLiteral("Metal999_1K-JPG_Color.jpg"), encodeImage(solid(16, 16, QColor(200, 170, 60))));
            zip.addFile(QStringLiteral("Metal999_1K-JPG_NormalGL.jpg"), encodeImage(solid(16, 16, QColor(128, 128, 255))));
            zip.addFile(QStringLiteral("Metal999_1K-JPG_Metalness.jpg"), encodeImage(solid(16, 16, Qt::white)));
            zip.addFile(QStringLiteral("Metal999.usdc"), QByteArray("x"));
            zip.close();
        }
        library::Entry acg = meta;
        acg.id = QStringLiteral("ambientcg:Metal999");
        acg.name = QStringLiteral("Testmetall");
        QVERIFY2(library::installAmbientCgZip(acg, zipBuffer.data(), {}, &error), qPrintable(error));
        m = library::material(acg.id);
        QVERIFY(m && !m->texture.metalMap.isEmpty());
        QCOMPARE(m->metal, 100.0);
        // HDRI
        library::Entry env = meta;
        env.id = QStringLiteral("test:himmel");
        env.category = QStringLiteral("outdoor");
        QVERIFY2(library::installEnvironment(env, writeHdr(skyHdr()), {}, &error), qPrintable(error));
        QVERIFY(!library::installEnvironment(env, "kaputt", {}, &error));
        bool listed = false;
        for (const library::Entry& x : library::environments())
            listed |= x.id == env.id;
        QVERIFY(listed);
        const QString key = library::environment(env.id);
        QVERIFY(hdrpool::contains(key));
        QVERIFY(library::remove(meta.id));
        QVERIFY(!library::find(meta.id));
        library::setUserDirectory({});
    }

    void bundledLibraryLoads()
    {
        const QString root = QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d");
        if (!QFileInfo::exists(root + QStringLiteral("/materials")))
            QSKIP("Bibliothek nicht geholt (tools/fetch-material-library.py)");
        const QStringList before = library::searchPaths();
        library::setSearchPaths({root});
        int photos = 0;
        for (const library::Entry& e : library::materials()) {
            if (e.procedural)
                continue;
            ++photos;
            QVERIFY2(!e.preview.isEmpty(), qPrintable(e.id));
            QVERIFY2(e.size > 0, qPrintable(e.id));
            QCOMPARE(e.license, QStringLiteral("CC0"));
            const std::optional<Material> m = library::material(e.id);
            QVERIFY2(m && !m->texture.image.isEmpty() && !m->texture.normalMap.isEmpty(), qPrintable(e.id));
        }
        int envs = 0;
        for (const library::Entry& e : library::environments()) {
            ++envs;
            QVERIFY2(!library::environment(e.id).isEmpty(), qPrintable(e.id));
        }
        qInfo("Bibliothek: %d Fotomaterialien, %d Umgebungen", photos, envs);
        QVERIFY(photos >= 40);
        QVERIFY(envs >= 8);
        library::setSearchPaths(before);
    }

    void documentKeepsMapsAndHdri()
    {
        Scene s;
        Material m;
        m.texture.kind = Texture::Kind::Image;
        m.texture.image = imagepool::addImage(solid(8, 8, Qt::red));
        m.texture.normalMap = imagepool::addImage(solid(8, 8, QColor(128, 128, 254)));
        m.texture.roughnessMap = imagepool::addImage(solid(8, 8, QColor(77, 77, 77)));
        s.bodies << primitiveBody(Primitive::Box, {10, 10}, 10, m);
        s.environment.hdri = hdrpool::add(writeHdr(skyHdr()));
        Document doc;
        {
            Transaction tx(doc, QStringLiteral("3D"));
            tx.insert(doc.page(0).child(0)->id(), -1, std::make_unique<Object3D>(s));
            tx.commit();
        }
        QString error;
        const QByteArray bytes = io::saveToBytes(doc, &error);
        QVERIFY(bytes.contains(("environments/" + s.environment.hdri + ".hdr").toLatin1()));
        QVERIFY(bytes.contains(("images/" + m.texture.normalMap).toLatin1()));
        QVERIFY(bytes.contains(("images/" + m.texture.roughnessMap).toLatin1()));
        std::unique_ptr<Document> loaded = io::loadFromBytes(bytes, &error);
        QVERIFY2(loaded, qPrintable(error));
        auto* o = node_cast<Object3D>(loaded->page(0).child(0)->child(0));
        QVERIFY(o);
        QCOMPARE(o->scene().environment.hdri, s.environment.hdri);
        QCOMPARE(o->scene().bodies[0].parts[0].material.texture.roughnessMap, m.texture.roughnessMap);
    }

    void showcase()
    {
        // Vorführbild (nur mit VEK_RENDER_DIR): Text in Gold, Glaskugel über bunten Kreisen,
        // Chromring, Holzklotz, aufgeblasener Stern
        if (qEnvironmentVariableIsEmpty("VEK_RENDER_DIR"))
            QSKIP("nur mit VEK_RENDER_DIR");
        const QRectF area(0, 0, 160, 90);
        QImage back(1600, 900, QImage::Format_RGB32);
        {
            back.fill(QColor(250, 250, 248));
            QPainter p(&back);
            p.setRenderHint(QPainter::Antialiasing);
            p.scale(10, 10);
            const QColor colors[] = {QColor(230, 60, 60), QColor(40, 150, 230), QColor(250, 190, 30), QColor(60, 180, 90)};
            for (int i = 0; i < 12; ++i)
                p.setPen(Qt::NoPen), p.setBrush(colors[i % 4]), p.drawEllipse(QPointF(14 + (i % 4) * 9, 50 + (i / 4) * 9), 3.5, 3.5);
            p.setPen(QPen(QColor(40, 40, 40), 0.4));
            for (int x = 0; x <= 160; x += 5)
                p.drawLine(QPointF(x, 82), QPointF(x, 90));
        }
        Scene s;
        TextObject t;
        t.setPlainText(QStringLiteral("TANGENTA"));
        CharFormat f;
        f.family = QStringLiteral("Arial Black");
        f.sizePt = 58;
        t.setPlainText(QStringLiteral("TANGENTA"), f);
        t.move(QPointF(20, 8) - t.boundingRect().topLeft());
        std::unique_ptr<Object3D> text = Object3D::fromObjects({&t}, 7.0);
        QVERIFY(text);
        Body tb = text->scene().bodies[0];
        tb.geometry.bevel = BevelShape::Round;
        tb.geometry.bevelWidth = 1.0;
        tb.geometry.bevelDepth = 1.0;
        for (Part& part : tb.parts)
            part.material = Material::preset(5, part.material);
        s.bodies << tb;
        s.bodies << primitiveBody(Primitive::Sphere, {32, 59}, 30, Material::preset(8, Material()));
        Material chrome = Material::preset(4, Material());
        s.bodies << primitiveBody(Primitive::Torus, {82, 62}, 28, chrome);
        Body box = primitiveBody(Primitive::Box, {118, 62}, 22, Material::preset(11, Material()));
        box.geometry.rounding = 2.0;
        box.rotation = {20, 35, 0};
        s.bodies << box;
        QPainterPath star;
        for (int i = 0; i < 10; ++i) {
            const double r = i % 2 ? 7.0 : 15.0, a = -M_PI / 2 + i * M_PI / 5;
            const QPointF pt(146 + r * std::cos(a), 60 + r * std::sin(a));
            i ? star.lineTo(pt) : star.moveTo(pt);
        }
        star.closeSubpath();
        Body sb = profileBody(star, Color(220, 30, 60), 8);
        sb.geometry.shape = Shape::Inflate;
        sb.parts[0].material = Material::preset(0, sb.parts[0].material);
        s.bodies << sb;
        // Fotomaterialien und Studio-Umgebung aus der mitgelieferten Bibliothek
        const QStringList before = library::searchPaths();
        library::setSearchPaths({QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d")});
        if (const auto wood = library::material(QStringLiteral("polyhaven:oak_veneer_01"), Material(), 40.0)) {
            s.bodies[3].parts[0].material = *wood;
            s.bodies[3].geometry.rounding = 1.5;
        }
        for (const library::Entry& e : library::environments())
            if (e.id.contains(QLatin1String("photo_studio_loft_hall")))
                s.environment.hdri = library::environment(e.id);
        s.environment.hdriRotation = qEnvironmentVariableIntValue("VEK_HDRI_ROT");
        library::setSearchPaths(before);
        s.rotation = {-14, 10, 0};
        s.quality = Quality::High;
        RenderRequest r;
        r.scene = s;
        r.area = area;
        r.size = QSize(1600, 900);
        r.backdrop = back;
        r.backdropRect = area;
        const RenderResult res = render(r);
        QVERIFY(!res.image.isNull());
        qInfo("Vorführbild: %s, %.0f ms, %d Abtastwerte", qPrintable(backendName(res.backend)), res.milliseconds, res.samples);
        QImage out = back.copy();
        QPainter p(&out);
        p.drawImage(0, 0, res.image);
        p.end();
        out.save(QDir(qEnvironmentVariable("VEK_RENDER_DIR")).filePath(QStringLiteral("vorfuehrung.png")));
    }

    void poster()
    {
        // Plakat wie im Tutorial (nur mit VEK_RENDER_DIR): Schriftzug in gebürstetem Gold, Marmorsockel,
        // Goldring, Brillant auf dunklem Grund. VEK_POSTER_SPP = Abtastwerte, VEK_POSTER_HDRI = Teil des
        // Namens einer mitgelieferten Umgebung (sonst Fotostudio), VEK_POSTER_PXMM = Auflösung.
        if (qEnvironmentVariableIsEmpty("VEK_RENDER_DIR"))
            QSKIP("nur mit VEK_RENDER_DIR");
        const QRectF area(0, 0, 297, 210);
        const Color paper(21, 24, 31);
        Scene s;
        TextObject t;
        CharFormat f;
        f.family = QStringLiteral("Arial");
        f.bold = true;
        f.sizePt = 130;
        t.setPlainText(QStringLiteral("LUMEN"), f);
        t.move(QPointF(28, 28) - t.boundingRect().topLeft());
        std::unique_ptr<Object3D> text = Object3D::fromObjects({&t}, 8.0);
        QVERIFY(text);
        Body tb = text->scene().bodies[0];
        tb.geometry.bevel = BevelShape::Round;
        tb.geometry.bevelWidth = 2.0;
        tb.geometry.bevelDepth = 2.0;
        tb.rotation = {14, -24, -7};
        const QStringList before = library::searchPaths();
        library::setSearchPaths({QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d")});
        const std::optional<Material> gold = library::material(QStringLiteral("proc:gold-gebuerstet"));
        QVERIFY(gold);
        for (Part& part : tb.parts)
            part.material = *gold;
        s.bodies << tb;
        // Sockel aus Marmor
        Body plinth = primitiveBody(Primitive::Box, {212, 160}, 1, Material());
        plinth.geometry.size = {90, 22, 56};
        plinth.geometry.rounding = 1.5;
        plinth.rotation = {-20, 30, 0};
        if (const auto marble = library::material(QStringLiteral("ambientcg:Marble012"), Material(), 60.0))
            plinth.parts[0].material = *marble;
        s.bodies << plinth;
        // Goldring
        // Körper auf die Oberseite eines anderen stellen: tiefster Punkt (Stützpunkte) berührt dessen Oberseite;
        // lx, lz = Lage auf der Oberseite (Koordinaten des Sockels), turn = eigene Drehung im Sockel
        auto restOn = [](Body& obj, const Body& base, double lx, double lz, const Vec3& turn) {
            Vec3 bmn, bmx, bsh, omn, omx, osh;
            bodyExtent(base, &bmn, &bmx, &bsh, nullptr);
            const Mat3 Rb = Mat3::rotation(base.rotation);
            const Vec3 bc = bsh + (bmn + bmx) * 0.5 + base.offset;
            const Mat3 Ro = Rb * Mat3::rotation(turn);
            obj.rotation = Ro.eulerDegrees();
            QList<Vec3> sup;
            bodyExtent(obj, &omn, &omx, &osh, &sup);
            const Vec3 oc = (omn + omx) * 0.5;
            double lowest = -1e30;
            for (const Vec3& q : sup)
                lowest = std::max(lowest, (Rb.transposed() * (Ro * (q - oc))).y);
            const Vec3 cw = bc + Rb * Vec3{lx, (bmn.y - bmx.y) * 0.5 - lowest, lz};
            obj.geometry.anchor = {cw.x, cw.y};
            bodyExtent(obj, &omn, &omx, &osh, nullptr);
            obj.offset = cw - (osh + oc);
        };
        Body ring = primitiveBody(Primitive::Torus, {192, 128}, 40, Material::preset(5, Material()));
        ring.geometry.size.z = 12;
        restOn(ring, plinth, -16, 4, {0, 28, 0});
        s.bodies << ring;
        // Brillant (Tolkowsky-Masse, 57 Facetten), Durchmesser 1 -> Massstab
        {
            QString obj;
            QList<std::array<double, 3>> v;
            auto add = [&](double r, double a, double y) {
                v.append({r * std::cos(a), y, r * std::sin(a)});
                return int(v.size());
            };
            const double R = 0.5, gt = 0.012, gb = -0.012, rt = 0.28;
            const double crown = std::tan(34.5 * M_PI / 180.0), pav = std::tan(40.75 * M_PI / 180.0);
            const double H = gt + (R - rt) * crown, C = gb - R * pav;
            int T[8], S[8], G[16], B[16], P[8];
            for (int k = 0; k < 8; ++k) {
                T[k] = add(rt, k * M_PI / 4, H);
                const double rs = 0.40;
                S[k] = add(rs, k * M_PI / 4 + M_PI / 8, gt + (R - rs) * crown);
                const double rp = 0.11;
                P[k] = add(rp, k * M_PI / 4 + M_PI / 8, gb - (R - rp) * pav);
            }
            for (int j = 0; j < 16; ++j)
                G[j] = add(R, j * M_PI / 8, gt), B[j] = add(R, j * M_PI / 8, gb);
            const int top = add(0, 0, H), culet = add(0, 0, C);
            QStringList faces;
            auto tri = [&](int a, int b, int c) { faces << QStringLiteral("f %1 %2 %3").arg(a).arg(b).arg(c); };
            for (int k = 0; k < 8; ++k) {
                const int k1 = (k + 1) % 8, km = (k + 7) % 8;
                tri(top, T[k1], T[k]);                 // Tafel
                tri(T[k], T[k1], S[k]);                // Stern
                tri(S[km], T[k], G[2 * k]);            // Krone (Drachen)
                tri(T[k], S[k], G[2 * k]);
                tri(S[k], G[2 * k + 1], G[2 * k]);     // obere Rundistenfacetten
                tri(S[k], G[(2 * k + 2) % 16], G[2 * k + 1]);
                tri(P[k], B[2 * k], B[2 * k + 1]);     // untere Rundistenfacetten
                tri(P[k], B[2 * k + 1], B[(2 * k + 2) % 16]);
                tri(culet, P[km], B[2 * k]);           // Pavillon
                tri(culet, B[2 * k], P[k]);
            }
            for (int j = 0; j < 16; ++j) {             // Rundiste
                const int j1 = (j + 1) % 16;
                tri(G[j], G[j1], B[j1]);
                tri(G[j], B[j1], B[j]);
            }
            for (const auto& p : v)
                obj += QStringLiteral("v %1 %2 %3\n").arg(p[0]).arg(p[1]).arg(p[2]);
            obj += faces.join(QLatin1Char('\n'));
            const std::optional<Mesh> mesh = parseObj(obj.toUtf8());
            QVERIFY(mesh);
            Body gem;
            gem.geometry.shape = Shape::Mesh;
            gem.geometry.mesh = meshpool::add(*mesh);
            gem.geometry.scale = 30.0;
            gem.geometry.anchor = {250, 122};
            Part part;
            part.material = Material::preset(14, Material());
            gem.parts << part;
            // liegt schräg auf einer Pavillonfacette
            restOn(gem, plinth, 26, -6, {0, 25, 49});
            s.bodies << gem;
        }
        const QString hdri = qEnvironmentVariable("VEK_POSTER_HDRI");
        if (!hdri.isEmpty())
            for (const library::Entry& e : library::environments())
                if (e.id.contains(hdri))
                    s.environment.hdri = library::environment(e.id);
        library::setSearchPaths(before);
        if (qEnvironmentVariableIsSet("VEK_POSTER_LIGHT"))
            Light::applyPreset(qEnvironmentVariableIntValue("VEK_POSTER_LIGHT"), s.lights[0], s.environment);
        if (qEnvironmentVariableIsSet("VEK_POSTER_GLARE"))
            s.camera.glare = qEnvironmentVariableIntValue("VEK_POSTER_GLARE");
        if (qEnvironmentVariableIsSet("VEK_POSTER_BLOOM"))
            s.camera.bloom = qEnvironmentVariableIntValue("VEK_POSTER_BLOOM");
        s.quality = Quality::High;
        const double pxmm = qEnvironmentVariableIsSet("VEK_POSTER_PXMM") ? qEnvironmentVariable("VEK_POSTER_PXMM").toDouble() : 4.0;
        QImage back(int(area.width() * pxmm), int(area.height() * pxmm), QImage::Format_RGB32);
        back.fill(paper.toQColor());
        RenderRequest r;
        r.scene = s;
        r.area = area;
        r.size = back.size();
        r.backdrop = back;
        r.backdropRect = area;
        r.pageColor = paper;
        r.samples = qEnvironmentVariableIsSet("VEK_POSTER_SPP") ? qEnvironmentVariableIntValue("VEK_POSTER_SPP") : 64;
        r.backend = qEnvironmentVariableIsSet("VEK_POSTER_CPU") ? Backend::Cpu : Backend::Auto;
        r.denoise = !qEnvironmentVariableIsSet("VEK_POSTER_NODENOISE");
        const RenderResult res = render(r);
        QVERIFY(!res.image.isNull());
        qInfo("Plakat: %s, %.0f ms, %d Abtastwerte, Entrauscher %s", qPrintable(backendName(res.backend)), res.milliseconds, res.samples,
              qPrintable(denoiseDevice()));
        QImage out = back.copy();
        QPainter p(&out);
        p.drawImage(0, 0, res.image);
        p.end();
        const QString name = qEnvironmentVariable("VEK_POSTER_NAME", QStringLiteral("plakat"));
        out.save(QDir(qEnvironmentVariable("VEK_RENDER_DIR")).filePath(name + QStringLiteral(".png")));
    }

    void showcaseSlices()
    {
        // Vorführbild (nur mit VEK_RENDER_DIR): geschichtete Kugel, verdrehter Turm aus
        // Scheiben, Kerze aus Wachs und Jadekugel (Durchscheinen). VEK_POSTER_SPP = Abtastwerte.
        if (qEnvironmentVariableIsEmpty("VEK_RENDER_DIR"))
            QSKIP("nur mit VEK_RENDER_DIR");
        const QStringList before = library::searchPaths();
        library::setSearchPaths({QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d")});
        Scene s;
        Material plastic = Material::preset(0, Material());
        plastic.color = Color(225, 40, 50);
        plastic.roughness = 12;
        Body sphere = primitiveBody(Primitive::Sphere, {45, 52}, 62, plastic);
        sphere.geometry.slices = 5, sphere.geometry.sliceGap = 3.5, sphere.geometry.sliceColors = 1;
        s.bodies << sphere;
        Body tower = primitiveBody(Primitive::Box, {112, 56}, 1, *library::material(QStringLiteral("proc:kupfer")));
        tower.geometry.size = {34, 70, 34};
        tower.geometry.rounding = 1.0;
        tower.geometry.slices = 12, tower.geometry.sliceGap = 0.8, tower.geometry.sliceTwist = 7.5;
        s.bodies << tower;
        Body candle = primitiveBody(Primitive::Cylinder, {168, 58}, 1, *library::material(QStringLiteral("proc:wachs")));
        candle.geometry.size = {30, 60, 30};
        candle.geometry.rounding = 2.0;
        s.bodies << candle;
        s.bodies << primitiveBody(Primitive::Sphere, {214, 70}, 34, *library::material(QStringLiteral("proc:jade")));
        library::setSearchPaths(before);
        // Messen: VEK_SHOW_ONLY = Nummer des einzigen Körpers
        if (qEnvironmentVariableIsSet("VEK_SHOW_ONLY"))
            s.bodies = {s.bodies[qEnvironmentVariableIntValue("VEK_SHOW_ONLY")]};
        s.rotation = {-18, 0, 0};
        s.quality = Quality::High;
        if (qEnvironmentVariableIsSet("VEK_SHOW_NOGROUND"))
            s.environment.groundShadow = false;
        if (qEnvironmentVariableIsSet("VEK_SHOW_FLAT"))
            s.rotation = {};
        const QRectF area(0, 0, 240, 110);
        const Color paper(236, 233, 228);
        RenderRequest r;
        r.scene = s;
        r.area = area;
        r.size = QSize(1920, 880);
        r.pageColor = paper;
        r.samples = qEnvironmentVariableIsSet("VEK_POSTER_SPP") ? qEnvironmentVariableIntValue("VEK_POSTER_SPP") : 64;
        r.denoise = !qEnvironmentVariableIsSet("VEK_POSTER_NODENOISE");
        const RenderResult res = render(r);
        QVERIFY(!res.image.isNull());
        qInfo("Scheiben: %s, %.0f ms", qPrintable(backendName(res.backend)), res.milliseconds);
        QImage out(r.size, QImage::Format_RGB32);
        out.fill(paper.toQColor());
        QPainter p(&out);
        p.drawImage(0, 0, res.image);
        p.end();
        QDir().mkpath(qEnvironmentVariable("VEK_RENDER_DIR"));
        out.save(QDir(qEnvironmentVariable("VEK_RENDER_DIR")).filePath(QStringLiteral("neu-scheiben.png")));
    }

    void showcaseCombined()
    {
        // Vorführbild (nur mit VEK_RENDER_DIR): verknüpfte Körper. Würfel geschnitten mit Kugel, minus drei
        // Bohrungen (klassisches Beispiel), Sechskantmutter mit Bohrung und Fase aus einer Kugel, drei weich
        // verschmolzene Goldtropfen. VEK_POSTER_SPP = Abtastwerte.
        if (qEnvironmentVariableIsEmpty("VEK_RENDER_DIR"))
            QSKIP("nur mit VEK_RENDER_DIR");
        const QStringList before = library::searchPaths();
        library::setSearchPaths({QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d")});
        Scene s;
        // je Körper gleich in der Ebene gedreht (alle Mitten liegen aufeinander)
        auto turned = [](Body b, double yaw, const Vec3& own = {}) {
            b.rotation = (Mat3::rotation({0, 0, yaw}) * Mat3::rotation(own)).eulerDegrees();
            return b;
        };
        Material red = *library::material(QStringLiteral("proc:lack-rot"));
        Body cube = primitiveBody(Primitive::Box, {50, 58}, 52, red);
        cube.geometry.rounding = 1.5;
        Body ball = primitiveBody(Primitive::Sphere, {50, 58}, 68, red);
        ball.offset = {0, 0, 26 - 34};
        ball.combine = Combine::Intersect;
        ball.blend = 1.5;
        auto bore = [&](const Vec3& own) {
            Body c = primitiveBody(Primitive::Cylinder, {50, 58}, 28, red);
            c.geometry.size = {28, 100, 28};
            c.offset = {0, 0, 26 - 14};
            c.combine = Combine::Weld;
            return turned(c, 25, own);
        };
        s.bodies << turned(cube, 25) << turned(ball, 25) << bore({0, 0, 90}) << bore({0, 0, 0}) << bore({90, 0, 0});
        s.bodies[2].combine = Combine::Trim;
        s.bodies[2].blend = 3;
        s.bodies[2].open = 1;
        s.bodies[4].close = 1;

        // Mutter: Sechskant extrudiert, Bohrung, Fase aus der Schnittmenge mit einer Kugel
        Material steel = *library::material(QStringLiteral("proc:edelstahl"));
        const QPointF nc(128, 64);
        QPolygonF hex;
        for (int i = 0; i < 6; ++i)
            hex << nc + QPointF(24 * std::cos(i * M_PI / 3 + M_PI / 6), 24 * std::sin(i * M_PI / 3 + M_PI / 6));
        QPainterPath hp;
        hp.addPolygon(hex);
        hp.closeSubpath();
        Body nut = profileBody(hp, Color(), 20);
        nut.parts[0].material = steel;
        s.bodies << nut;
        Body chamfer = primitiveBody(Primitive::Sphere, nc, 2 * 24.6, steel);
        chamfer.offset = {0, 0, 10 - 24.6};
        chamfer.combine = Combine::Intersect;
        chamfer.blend = 1;
        s.bodies << chamfer;
        Body hole = primitiveBody(Primitive::Cylinder, nc, 17, steel);
        hole.geometry.size = {17, 40, 17};
        hole.rotation = {90, 0, 0};
        hole.offset = {0, 0, 10 - 8.5};
        hole.combine = Combine::Trim;
        hole.blend = 1.5;
        s.bodies << hole;

        // Goldtropfen, weich verschmolzen
        Material gold = *library::material(QStringLiteral("proc:gold-gebuerstet"));
        gold.texture.kind = Texture::Kind::None;
        gold.anisotropy = 0;
        gold.roughness = 10;
        Body d1 = primitiveBody(Primitive::Sphere, {196, 66}, 36, gold);
        Body d2 = primitiveBody(Primitive::Sphere, {219, 48}, 22, gold);
        Body d3b = primitiveBody(Primitive::Sphere, {222, 78}, 16, gold);
        d2.combine = d3b.combine = Combine::Weld;
        d2.blend = d3b.blend = 11;
        d2.offset = {0, 0, 4};
        s.bodies << d1 << d2 << d3b;
        library::setSearchPaths(before);

        s.rotation = {-34, 0, 0};
        s.quality = Quality::High;
        const QRectF area(0, 0, 240, 110);
        const Color paper(236, 233, 228);
        RenderRequest r;
        r.scene = s;
        r.area = area;
        r.size = QSize(1920, 880);
        r.pageColor = paper;
        r.samples = qEnvironmentVariableIsSet("VEK_POSTER_SPP") ? qEnvironmentVariableIntValue("VEK_POSTER_SPP") : 64;
        r.denoise = !qEnvironmentVariableIsSet("VEK_POSTER_NODENOISE");
        if (qEnvironmentVariableIsSet("VEK_POSTER_CPU"))
            r.backend = Backend::Cpu;
        const RenderResult res = render(r);
        QVERIFY(!res.image.isNull());
        qInfo("Verknüpft: %s, %.0f ms", qPrintable(backendName(res.backend)), res.milliseconds);
        QImage out(r.size, QImage::Format_RGB32);
        out.fill(paper.toQColor());
        QPainter p(&out);
        p.drawImage(0, 0, res.image);
        p.end();
        QDir().mkpath(qEnvironmentVariable("VEK_RENDER_DIR"));
        out.save(QDir(qEnvironmentVariable("VEK_RENDER_DIR")).filePath(QStringLiteral("neu-verknuepft.png")));
    }

    void librarySheet()
    {
        // Übersicht der Bibliothek (nur mit VEK_RENDER_DIR): jedes Material auf einer Kugel
        if (qEnvironmentVariableIsEmpty("VEK_RENDER_DIR"))
            QSKIP("nur mit VEK_RENDER_DIR");
        const QStringList before = library::searchPaths();
        library::setSearchPaths({QStringLiteral(VEK_SOURCE_DIR "/resources/materials3d")});
        const QList<library::Entry> all = library::materials();
        const int cols = 10;
        const double cell = 22.0;
        Scene s;
        s.environment.groundShadow = false;
        for (qsizetype i = 0; i < all.size(); ++i) {
            const std::optional<Material> m = library::material(all[i].id, Material(), 30.0);
            QVERIFY(m);
            s.bodies << primitiveBody(Primitive::Sphere, {cell * (i % cols) + cell / 2, cell * (i / cols) + cell / 2}, 19, *m);
        }
        for (const library::Entry& e : library::environments())
            if (e.id.contains(QLatin1String("studio_small_09")))
                s.environment.hdri = library::environment(e.id);
        s.camera.orthographic = true;
        const int rows = int((all.size() + cols - 1) / cols);
        RenderRequest r;
        r.scene = s;
        r.area = QRectF(0, 0, cols * cell, rows * cell);
        r.size = QSize(cols * 110, rows * 110);
        r.samples = 16;
        r.pageColor = Color(255, 255, 255);
        const RenderResult res = render(r);
        qInfo("Bibliothek: %d Materialien, %s, %.0f ms", int(all.size()), qPrintable(backendName(res.backend)), res.milliseconds);
        QImage out(res.image.size(), QImage::Format_RGB32);
        out.fill(Qt::white);
        QPainter p(&out);
        p.drawImage(0, 0, res.image);
        p.setPen(Qt::black);
        QFont f = p.font();
        f.setPixelSize(10);
        p.setFont(f);
        for (qsizetype i = 0; i < all.size(); ++i)
            p.drawText(QRectF((i % cols) * 110, (i / cols) * 110 + 98, 110, 12), Qt::AlignCenter, all[i].name);
        p.end();
        out.save(QDir(qEnvironmentVariable("VEK_RENDER_DIR")).filePath(QStringLiteral("bibliothek.png")));
        library::setSearchPaths(before);
    }

    void timing()
    {
        // Zeitmessung (nur Ausgabe): Szene 512 × 384 Bildpunkte, Qualität Normal (16 Abtastwerte)
        Scene s;
        QPainterPath circle;
        circle.addEllipse(QPointF(30, 30), 20, 20);
        Body b = profileBody(circle, Color(230, 120, 30), 10);
        b.geometry.bevel = BevelShape::Round;
        b.geometry.bevelWidth = 3;
        b.geometry.bevelDepth = 3;
        s.bodies << b;
        s.bodies << primitiveBody(Primitive::Sphere, {75, 35}, 30, Material::preset(8, Material()));
        s.bodies << primitiveBody(Primitive::Torus, {55, 60}, 26, Material::preset(5, Material()));
        s.rotation = {20, -15, 0};
        const QRectF area(0, 0, 100, 75);
        QImage back(400, 300, QImage::Format_RGB32);
        {
            back.fill(Qt::white);
            QPainter p(&back);
            for (int i = 0; i < 20; ++i)
                p.fillRect(i * 20, 0, 10, 300, QColor(40, 40, 160));
        }
        const bool bench = qEnvironmentVariableIsSet("VEK_BENCH");
        for (Backend gb : candidateBackends()) {
            if (gb == Backend::Cpu && !bench)
                continue;
            if (!backendAvailable(gb))
                continue;
            const RenderResult r = renderScene(s, area, 5.12, gb, 16, back, QRectF(-20, -15, 140, 105));
            qInfo("%s: %.0f ms (%dx%d, %d Abtastwerte)", qPrintable(backendName(gb)), r.milliseconds, r.image.width(), r.image.height(), r.samples);
            saveDemo(r.image, QStringLiteral("zeit-") + backendName(gb).remove(QLatin1Char(' ')));
        }
    }

    // --- Druck und Export in hoher Auflösung (Stufe 5) -------------------------------------------------

    void printSettingsRoundTrip()
    {
        Scene s;
        s.bodies << primitiveBody(Primitive::Sphere, QPointF(0, 0), 20, Material());
        s.output.mode = PrintOutput::Mode::Vector;
        s.output.dpi = 1200;
        s.output.samples = 128;
        s.output.sharpEdges = false;
        QVERIFY(Scene::fromJson(s.toJson()) == s);
        // ältere Dateien ohne Ausgabe: Vorgaben (600 dpi, Abtastwerte nach Qualität, Kante als Vektor)
        QJsonObject j = s.toJson();
        j.remove(QStringLiteral("output"));
        QVERIFY(Scene::fromJson(j).output == PrintOutput());
        QCOMPARE(PrintOutput().dpi, 600.0);
        QVERIFY(PrintOutput().sharpEdges);
        // im Dokument (Eigenschaften des 3D-Objekts)
        const Object3D o(s);
        QJsonObject props;
        o.writeProperties(props);
        Object3D back;
        back.readProperties(props);
        QVERIFY(back.scene().output == s.output);
    }

    // Kacheln: dieselben Strahlen und Zufallszahlen wie im ganzen Bild, also nahtlos; Schein aus dem Ganzen
    void tilesMatchWholeImage()
    {
        Scene s = printScene();
        s.camera.bloom = 0.0;
        const QRectF bounds = Object3D(s).renderBounds();
        RenderRequest r;
        r.scene = s;
        r.size = QSize(int(std::ceil(bounds.width() * 4)), int(std::ceil(bounds.height() * 4)));
        r.area = QRectF(bounds.topLeft(), QSizeF(r.size) / 4.0);
        r.samples = 4;
        r.denoise = false;
        r.backend = Backend::Cpu;
        auto tiled = [&](const RenderRequest& req, int* count, QSize* largest) {
            QImage out(req.size, QImage::Format_ARGB32_Premultiplied);
            out.fill(Qt::transparent);
            TileOptions to;
            to.tile = 64;
            to.margin = 8;
            const RenderResult tr = renderTiles(req, to, [&](const QImage& image, const QRect& imageRect, const QRect& tileRect) {
                ++*count;
                *largest = largest->expandedTo(image.size());
                QPainter p(&out);
                p.setCompositionMode(QPainter::CompositionMode_Source);
                p.drawImage(tileRect.topLeft(), image, tileRect.translated(-imageRect.topLeft()));
                return true;
            });
            return tr.cancelled ? QImage() : out;
        };
        const RenderResult whole = render(r);
        int count = 0;
        QSize largest;
        const QImage t = tiled(r, &count, &largest);
        QVERIFY(!t.isNull());
        QVERIFY2(count >= 6, qPrintable(QString::number(count)));
        QVERIFY2(largest.width() <= 64 + 16 && largest.height() <= 64 + 16, qPrintable(QStringLiteral("%1x%2").arg(largest.width()).arg(largest.height())));
        const double same = meanDiff(whole.image, t);
        QVERIFY2(same < 0.05, qPrintable(QString::number(same)));
        // Mit Schein (Leuchten über Weiss): aus einem verkleinerten Bild des Ganzen, ohne Kanten an den Kachelgrenzen
        s.camera.bloom = 80.0;
        s.bodies[1].parts[0].material.glow = 100.0;
        r.scene = s;
        const RenderResult glowing = render(r);
        count = 0;
        const QImage tg = tiled(r, &count, &largest);
        const double glow = meanDiff(glowing.image, tg);
        QVERIFY2(glow < 1.5, qPrintable(QString::number(glow)));
        saveDemo(tg, QStringLiteral("druck-kacheln-schein"));
    }

    // Silhouette: Potrace-Umriss der doppelt feinen Maske liegt auf der gerechneten Kante (< 0,5 Bildpunkt)
    void printSilhouetteMatchesEdge()
    {
        Scene s = printScene();
        s.environment.groundShadow = false;
        s.camera.bloom = 0.0;
        const double ppm = 6.0;
        const QRectF bounds = Object3D(s).renderBounds();
        RenderRequest r;
        r.scene = s;
        r.size = QSize(int(std::ceil(bounds.width() * ppm)), int(std::ceil(bounds.height() * ppm)));
        r.area = QRectF(bounds.topLeft(), QSizeF(r.size) / ppm);
        r.samples = 2;
        r.denoise = false;
        r.backend = Backend::Cpu;
        PrintOptions po;
        po.tile = 128;
        QList<PrintTile> tiles;
        const PrintResult pr = renderPrint(r, po, [&](PrintTile&& t) {
            tiles << t;
            return true;
        });
        QVERIFY(!pr.render.cancelled);
        QVERIFY(!pr.silhouette.isEmpty());
        QCOMPARE(pr.maskScale, 2.0);
        QVERIFY(pr.tiles >= 4);
        // Vergleich: Deckung bei 64 gestreuten Abtastwerten je Bildpunkt gegen den Umriss, gleich gerastert
        RenderRequest ref = r;
        ref.samples = 64;
        const QImage A = render(ref).image;
        QImage C(r.size, QImage::Format_ARGB32_Premultiplied);
        C.fill(Qt::transparent);
        {
            QPainter p(&C);
            p.setRenderHint(QPainter::Antialiasing);
            p.scale(ppm, ppm);
            p.translate(-r.area.topLeft());
            p.fillPath(pr.silhouette, Qt::black);
        }
        double sum = 0.0, worst = 0.0;
        for (int y = 0; y < A.height(); ++y)
            for (int x = 0; x < A.width(); ++x) {
                const double d = std::abs(qAlpha(A.pixel(x, y)) - qAlpha(C.pixel(x, y))) / 255.0;
                sum += d;
                worst = std::max(worst, d);
            }
        // Fläche zwischen beiden Kanten / Länge der Kante = mittlere Verschiebung in Bildpunkten
        const double shift = sum / (pr.silhouette.length() * ppm);
        QVERIFY2(shift < 0.3, qPrintable(QString::number(shift)));
        QVERIFY2(worst < 0.75, qPrintable(QString::number(worst)));
        // Körper deckend (keine Transparenz in der Ausgabe), Kacheln höchstens eine Kachel plus Überlappung
        for (const PrintTile& t : std::as_const(tiles)) {
            if (!t.body.isNull()) {
                QVERIFY(!t.body.hasAlphaChannel());
                QCOMPARE(t.body.size(), t.bodyRect.size());
                QVERIFY(t.bodyRect.width() <= 129 && t.bodyRect.height() <= 129);
            }
            QVERIFY(t.rect.width() <= 128 && t.rect.height() <= 128);
        }
        qInfo("Silhouette: mittlere Abweichung %.3f, höchstens %.2f Bildpunkte, %d Elemente", shift, worst, int(pr.silhouette.elementCount()));
    }

    // Schatten auf der Seite gehören nicht zu den Körpern: weich und unbeschnitten; zusammengesetzt wie das ganze Bild
    void printSplitKeepsShadow()
    {
        Scene s = printScene();
        s.environment.groundShadow = true;
        s.environment.shadowOpacity = 80.0;
        s.camera.bloom = 0.0;
        const double ppm = 5.0;
        const QRectF bounds = Object3D(s).renderBounds();
        RenderRequest r;
        r.scene = s;
        r.size = QSize(int(std::ceil(bounds.width() * ppm)), int(std::ceil(bounds.height() * ppm)));
        r.area = QRectF(bounds.topLeft(), QSizeF(r.size) / ppm);
        r.samples = 8;
        r.denoise = false;
        r.backend = Backend::Cpu;
        const RenderResult whole = render(r);
        PrintOptions po;
        po.tile = 96;
        QList<PrintTile> tiles;
        const PrintResult pr = renderPrint(r, po, [&](PrintTile&& t) {
            tiles << t;
            return true;
        });
        QVERIFY(!pr.silhouette.isEmpty());
        // wie die Ausgabe zusammensetzen: Rest unbeschnitten, Körper in der Silhouette (Kantenglättung wie ein Betrachter)
        QImage comp(r.size, QImage::Format_ARGB32_Premultiplied);
        comp.fill(Qt::transparent);
        {
            QPainter p(&comp);
            for (const PrintTile& t : std::as_const(tiles))
                if (!t.rest.isNull())
                    p.drawImage(t.rect.topLeft(), t.rest);
            p.setRenderHint(QPainter::Antialiasing);
            p.scale(ppm, ppm);
            p.translate(-r.area.topLeft());
            p.setClipPath(pr.silhouette);
            p.resetTransform();
            for (const PrintTile& t : std::as_const(tiles))
                if (!t.body.isNull())
                    p.drawImage(t.bodyRect.topLeft(), t.body);
        }
        const double diff = meanDiff(whole.image, comp);
        QVERIFY2(diff < 1.5, qPrintable(QString::number(diff)));
        saveDemo(comp, QStringLiteral("druck-zusammengesetzt"));
        // Schatten ausserhalb der Silhouette: im Rest vorhanden und so dunkel wie im ganzen Bild
        int shadow = 0, kept = 0;
        for (int y = 0; y < r.size.height(); ++y)
            for (int x = 0; x < r.size.width(); ++x) {
                const QPointF mm = r.area.topLeft() + QPointF(x + 0.5, y + 0.5) / ppm;
                if (qAlpha(whole.image.pixel(x, y)) < 60 || pr.silhouette.intersects(QRectF(mm - QPointF(0.4, 0.4), QSizeF(0.8, 0.8))))
                    continue;
                ++shadow;
                if (std::abs(qAlpha(comp.pixel(x, y)) - qAlpha(whole.image.pixel(x, y))) < 12)
                    ++kept;
            }
        QVERIFY2(shadow > 100, qPrintable(QString::number(shadow)));
        QVERIFY2(kept >= shadow * 0.98, qPrintable(QStringLiteral("%1 von %2").arg(kept).arg(shadow)));
    }

    // Abbrechen hält die Rechnung an, ohne alle Kacheln zu liefern
    void printCancelStops()
    {
        Scene s = printScene();
        const QRectF bounds = Object3D(s).renderBounds();
        RenderRequest r;
        r.scene = s;
        r.size = QSize(int(std::ceil(bounds.width() * 4)), int(std::ceil(bounds.height() * 4)));
        r.area = QRectF(bounds.topLeft(), QSizeF(r.size) / 4.0);
        r.samples = 2;
        r.backend = Backend::Cpu;
        std::atomic<bool> cancel{false};
        r.cancel = &cancel;
        PrintOptions po;
        po.tile = 32;
        po.progress = [&](double f) {
            if (f > 0.3)
                cancel = true;
        };
        int delivered = 0;
        const PrintResult pr = renderPrint(r, po, [&](PrintTile&&) {
            ++delivered;
            return true;
        });
        QVERIFY(pr.render.cancelled);
        const int all = ((r.size.width() + 31) / 32) * ((r.size.height() + 31) / 32);
        QVERIFY2(delivered > 0 && delivered < all, qPrintable(QStringLiteral("%1 von %2").arg(delivered).arg(all)));
    }

    // Vektor vereinfacht: ein gedrehter Quader zerfällt in seine drei sichtbaren Seiten (gleich ausgerichtete Facetten
    // vereinigt), eine Kugel in schattierte Bänder; Schatten in Stufen; nur Flächen, kein Bild
    void vectorOutputFacets()
    {
        Scene s;
        Body box = primitiveBody(Primitive::Box, QPointF(0, 0), 30, Material());
        box.parts[0].material.color = Color(60, 140, 220);
        s.bodies << box;
        s.rotation = {25, -35, 0};
        QVERIFY(vectorApplies(s));
        const QRectF bounds = Object3D(s).renderBounds();
        RenderRequest r;
        r.scene = s;
        r.area = bounds;
        r.size = QSize(int(std::ceil(bounds.width() * 10)), int(std::ceil(bounds.height() * 10)));
        r.backend = Backend::Cpu;
        const VectorResult v = renderVector(r, 0.3e6);
        if (!qEnvironmentVariableIsEmpty("VEK_RENDER_DIR")) {
            QImage out(int(bounds.width() * 8), int(bounds.height() * 8), QImage::Format_ARGB32_Premultiplied);
            out.fill(Qt::transparent);
            QPainter p(&out);
            p.setRenderHint(QPainter::Antialiasing);
            p.scale(8, 8);
            p.translate(-bounds.topLeft());
            for (const VectorFace& f : v.shadow)
                p.fillPath(f.path, f.color);
            p.setClipPath(v.silhouette);
            for (const VectorFace& f : v.faces)
                p.fillPath(f.path, f.color);
            p.end();
            saveDemo(out, QStringLiteral("druck-vektor"));
        }
        QVERIFY(!v.render.cancelled);
        QVERIFY(!v.silhouette.isEmpty());
        QVERIFY2(v.faces.size() >= 3 && v.faces.size() <= 6, qPrintable(QString::number(v.faces.size())));
        QSet<QRgb> colors;
        for (const VectorFace& f : v.faces)
            colors << f.color.rgb();
        QVERIFY(colors.size() >= 3);
        QVERIFY2(v.shadow.size() >= 1 && v.shadow.size() <= 3, qPrintable(QString::number(v.shadow.size())));
        for (const VectorFace& f : v.shadow)
            QVERIFY(f.color.alpha() < 255 && f.color.red() == 0);
        // die Flächen decken die Silhouette (in einem Raster nachgezählt)
        const double ppm = 4.0;
        QImage a(int(bounds.width() * ppm), int(bounds.height() * ppm), QImage::Format_ARGB32_Premultiplied);
        QImage b = a;
        a.fill(Qt::transparent);
        b.fill(Qt::transparent);
        {
            QPainter p(&a), q(&b);
            for (QPainter* x : {&p, &q}) {
                x->scale(ppm, ppm);
                x->translate(-bounds.topLeft());
            }
            p.fillPath(v.silhouette, Qt::black);
            q.setClipPath(v.silhouette);
            for (const VectorFace& f : v.faces)
                q.fillPath(f.path, Qt::black);
        }
        QVERIFY2(meanDiff(a, b) < 1.0, qPrintable(QString::number(meanDiff(a, b))));
        // Kugel: Bänder gleicher Helligkeit (mehr Flächen), Glas und Feuer gehen nicht als Vektor
        Scene ball;
        ball.bodies << primitiveBody(Primitive::Sphere, QPointF(0, 0), 30, Material());
        r.scene = ball;
        r.area = Object3D(ball).renderBounds();
        const VectorResult vb = renderVector(r, 0.3e6);
        QVERIFY2(vb.faces.size() >= 8, qPrintable(QString::number(vb.faces.size())));
        ball.bodies[0].parts[0].material.transparency = 80.0;
        QVERIFY(!vectorApplies(ball));
    }
};

QTEST_MAIN(TestRender)
#include "tst_render.moc"
