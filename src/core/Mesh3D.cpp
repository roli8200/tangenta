#include "Mesh3D.h"

#include "ImagePool.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QObject>
#include <QtEndian>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace vek::d3 {

qsizetype Mesh::triangleCount() const
{
    qsizetype n = 0;
    for (const Group& g : groups)
        n += g.indices.size() / 3;
    return n;
}

void Mesh::updateBounds()
{
    minimum = {1e300, 1e300, 1e300};
    maximum = {-1e300, -1e300, -1e300};
    for (qsizetype i = 0; i + 2 < positions.size(); i += 3) {
        minimum = {std::min(minimum.x, double(positions[i])), std::min(minimum.y, double(positions[i + 1])), std::min(minimum.z, double(positions[i + 2]))};
        maximum = {std::max(maximum.x, double(positions[i])), std::max(maximum.y, double(positions[i + 1])), std::max(maximum.z, double(positions[i + 2]))};
    }
    if (positions.isEmpty())
        minimum = maximum = {};
}

namespace {

struct RawTri {
    Vec3 p[3];
    Vec3 n[3];
    float uv[3][2];
    bool hasNormal = false;
    bool hasUv = false;
    int group = 0;
};

// Ecken zusammenführen, fehlende Normalen mit Knickwinkel 40° glätten
Mesh buildMesh(const QList<RawTri>& tris, const QStringList& groupNames)
{
    Mesh m;
    for (const QString& n : groupNames)
        m.groups << Mesh::Group{n, {}};
    if (m.groups.isEmpty())
        m.groups << Mesh::Group{QStringLiteral("default"), {}};
    auto posKey = [](const Vec3& p) {
        return QByteArray::number(qint64(std::llround(p.x * 1e4))) + ',' + QByteArray::number(qint64(std::llround(p.y * 1e4))) + ','
               + QByteArray::number(qint64(std::llround(p.z * 1e4)));
    };
    QList<Vec3> faceN(tris.size());
    QList<double> faceA(tris.size());
    QHash<QByteArray, QList<int>> around;
    bool needNormals = false;
    for (qsizetype t = 0; t < tris.size(); ++t) {
        const RawTri& r = tris[t];
        const Vec3 c = (r.p[1] - r.p[0]).cross(r.p[2] - r.p[0]);
        faceA[t] = c.length();
        faceN[t] = c.normalized();
        if (!r.hasNormal) {
            needNormals = true;
            for (const Vec3& p : r.p)
                around[posKey(p)] << int(t);
        }
    }
    const double creaseCos = std::cos(40.0 * M_PI / 180.0);
    QHash<QByteArray, quint32> unique;
    for (qsizetype t = 0; t < tris.size(); ++t) {
        const RawTri& r = tris[t];
        if (faceA[t] <= 0.0)
            continue;
        const int g = std::clamp(r.group, 0, int(m.groups.size()) - 1);
        for (int k = 0; k < 3; ++k) {
            Vec3 n = r.n[k];
            if (!r.hasNormal && needNormals) {
                Vec3 sum;
                for (int o : std::as_const(around[posKey(r.p[k])]))
                    if (faceN[o].dot(faceN[t]) >= creaseCos)
                        sum = sum + faceN[o] * faceA[o];
                n = sum.length() > 0 ? sum.normalized() : faceN[t];
            }
            const float u = r.hasUv ? r.uv[k][0] : 0.0f, v = r.hasUv ? r.uv[k][1] : 0.0f;
            const QByteArray key = posKey(r.p[k]) + '|' + QByteArray::number(qint64(std::llround(n.x * 1e3))) + ','
                                   + QByteArray::number(qint64(std::llround(n.y * 1e3))) + ',' + QByteArray::number(qint64(std::llround(n.z * 1e3)))
                                   + '|' + QByteArray::number(qint64(std::llround(u * 1e5))) + ',' + QByteArray::number(qint64(std::llround(v * 1e5)));
            auto it = unique.constFind(key);
            quint32 index;
            if (it == unique.constEnd()) {
                index = quint32(m.positions.size() / 3);
                m.positions << float(r.p[k].x) << float(r.p[k].y) << float(r.p[k].z);
                m.normals << float(n.x) << float(n.y) << float(n.z);
                m.uvs << u << v;
                unique.insert(key, index);
            } else {
                index = *it;
            }
            m.groups[g].indices << index;
        }
    }
    // Leere Gruppen entfernen
    m.groups.erase(std::remove_if(m.groups.begin(), m.groups.end(), [](const Mesh::Group& g) { return g.indices.isEmpty(); }), m.groups.end());
    m.updateBounds();
    return m;
}

// Auf die Mitte setzen und einpassen
void fitMesh(Mesh& m, double fitSize)
{
    m.updateBounds();
    const Vec3 c = (m.minimum + m.maximum) * 0.5;
    const Vec3 e = m.maximum - m.minimum;
    const double ext = std::max({e.x, e.y, e.z});
    const double s = ext > 0 && fitSize > 0 ? fitSize / ext : 1.0;
    for (qsizetype i = 0; i + 2 < m.positions.size(); i += 3) {
        m.positions[i] = float((m.positions[i] - c.x) * s);
        m.positions[i + 1] = float((m.positions[i + 1] - c.y) * s);
        m.positions[i + 2] = float((m.positions[i + 2] - c.z) * s);
    }
    m.updateBounds();
}

QList<QByteArray> tokens(const QByteArray& line) { return line.simplified().split(' '); }

struct MtlInfo {
    Material material;
    QString texture;
};

QHash<QString, MtlInfo> parseMtl(const QString& path)
{
    QHash<QString, MtlInfo> out;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return out;
    QString current;
    auto color = [](const QList<QByteArray>& t) {
        auto c = [&](int i) { return std::uint8_t(std::clamp(std::pow(t.value(i).toDouble(), 1.0) * 255.0, 0.0, 255.0)); };
        return Color(c(1), c(2), c(3));
    };
    for (const QByteArray& raw : f.readAll().split('\n')) {
        const QByteArray line = raw.trimmed();
        if (line.isEmpty() || line.startsWith('#'))
            continue;
        const QList<QByteArray> t = tokens(line);
        const QByteArray k = t[0];
        if (k == "newmtl") {
            current = QString::fromUtf8(line.mid(7).trimmed());
            out[current] = MtlInfo{};
            out[current].material.gloss = 30;
            out[current].material.roughness = 50;
            continue;
        }
        if (current.isEmpty())
            continue;
        MtlInfo& m = out[current];
        if (k == "Kd" && t.size() >= 4) {
            m.material.color = color(t);
        } else if (k == "Ns" && t.size() >= 2) {
            const double ns = std::clamp(t[1].toDouble(), 0.0, 1000.0);
            m.material.roughness = std::clamp((1.0 - std::sqrt(ns / 1000.0)) * 100.0, 0.0, 100.0);
            m.material.gloss = std::clamp(std::sqrt(ns / 1000.0) * 100.0 + 10.0, 0.0, 100.0);
        } else if (k == "d" && t.size() >= 2) {
            m.material.transparency = std::clamp((1.0 - t[1].toDouble()) * 100.0, 0.0, 100.0);
        } else if (k == "Tr" && t.size() >= 2) {
            m.material.transparency = std::clamp(t[1].toDouble() * 100.0, 0.0, 100.0);
        } else if (k == "Ni" && t.size() >= 2) {
            m.material.ior = std::clamp(t[1].toDouble(), 1.0, 3.0);
        } else if (k == "Pm" && t.size() >= 2) {
            m.material.metal = std::clamp(t[1].toDouble() * 100.0, 0.0, 100.0);
        } else if (k == "Pr" && t.size() >= 2) {
            m.material.roughness = std::clamp(t[1].toDouble() * 100.0, 0.0, 100.0);
        } else if (k == "Ke" && t.size() >= 4) {
            const Color e = color(t);
            m.material.glow = std::max({e.r, e.g, e.b}) / 255.0 * 100.0;
        } else if (k == "map_Kd" && t.size() >= 2) {
            m.texture = QString::fromUtf8(t.last());
        }
    }
    return out;
}

std::optional<Mesh> parseObjImpl(const QByteArray& text, bool flipY, QStringList* materialNames, QString* mtlFile, QString* error)
{
    QList<Vec3> v, vn;
    QList<std::pair<float, float>> vt;
    QList<RawTri> tris;
    QStringList groups;
    int group = 0;
    auto index = [](const QByteArray& s, qsizetype count) -> qsizetype {
        if (s.isEmpty())
            return -1;
        bool ok = false;
        const qsizetype i = s.toLongLong(&ok);
        if (!ok || i == 0)
            return -1;
        return i > 0 ? i - 1 : count + i;
    };
    for (const QByteArray& raw : text.split('\n')) {
        const QByteArray line = raw.trimmed();
        if (line.isEmpty() || line.startsWith('#'))
            continue;
        const QList<QByteArray> t = tokens(line);
        const QByteArray& k = t[0];
        if (k == "v" && t.size() >= 4) {
            v << Vec3{t[1].toDouble(), (flipY ? -1.0 : 1.0) * t[2].toDouble(), t[3].toDouble()};
        } else if (k == "vn" && t.size() >= 4) {
            vn << Vec3{t[1].toDouble(), (flipY ? -1.0 : 1.0) * t[2].toDouble(), t[3].toDouble()}.normalized();
        } else if (k == "vt" && t.size() >= 3) {
            vt << std::pair{t[1].toFloat(), t[2].toFloat()};
        } else if (k == "usemtl") {
            const QString name = QString::fromUtf8(line.mid(6).trimmed());
            group = int(groups.indexOf(name));
            if (group < 0) {
                groups << name;
                group = int(groups.size()) - 1;
            }
        } else if (k == "mtllib" && mtlFile) {
            *mtlFile = QString::fromUtf8(line.mid(6).trimmed());
        } else if (k == "f" && t.size() >= 4) {
            if (groups.isEmpty())
                groups << QStringLiteral("default");
            struct Corner {
                qsizetype v, t, n;
            };
            QList<Corner> cs;
            for (qsizetype i = 1; i < t.size(); ++i) {
                const QList<QByteArray> p = t[i].split('/');
                cs << Corner{index(p.value(0), v.size()), index(p.value(1), vt.size()), index(p.value(2), vn.size())};
            }
            for (qsizetype i = 1; i + 1 < cs.size(); ++i) {
                RawTri r;
                const Corner c[3] = {cs[0], cs[i], cs[i + 1]};
                bool ok = true;
                r.hasNormal = true;
                r.hasUv = true;
                for (int k3 = 0; k3 < 3; ++k3) {
                    if (c[k3].v < 0 || c[k3].v >= v.size()) {
                        ok = false;
                        break;
                    }
                    r.p[k3] = v[c[k3].v];
                    if (c[k3].n >= 0 && c[k3].n < vn.size())
                        r.n[k3] = vn[c[k3].n];
                    else
                        r.hasNormal = false;
                    if (c[k3].t >= 0 && c[k3].t < vt.size()) {
                        r.uv[k3][0] = vt[c[k3].t].first;
                        r.uv[k3][1] = vt[c[k3].t].second;
                    } else {
                        r.hasUv = false;
                    }
                }
                if (!ok)
                    continue;
                r.group = group;
                tris << r;
            }
        }
    }
    if (tris.isEmpty()) {
        if (error)
            *error = QObject::tr("Die Datei enthält keine Flächen.");
        return std::nullopt;
    }
    if (materialNames)
        *materialNames = groups;
    return buildMesh(tris, groups);
}

struct Pool {
    QMutex mutex;
    QHash<QString, std::shared_ptr<const Mesh>> meshes;
    QHash<QString, QByteArray> encoded;
};

Pool& pool()
{
    static Pool p;
    return p;
}

} // namespace

std::optional<Mesh> parseObj(const QByteArray& text, QStringList* materialNames, QString* error)
{
    return parseObjImpl(text, true, materialNames, nullptr, error);
}

std::optional<Mesh> parseStl(const QByteArray& data, QString* error)
{
    QList<RawTri> tris;
    auto flip = [](Vec3 p) { return Vec3{p.x, -p.y, p.z}; };
    if (data.size() >= 84) {
        const quint32 n = qFromLittleEndian<quint32>(data.constData() + 80);
        if (qint64(84) + qint64(n) * 50 == data.size()) {
            for (quint32 i = 0; i < n; ++i) {
                const char* rec = data.constData() + 84 + i * 50;
                RawTri r;
                for (int k = 0; k < 3; ++k) {
                    float xyz[3];
                    std::memcpy(xyz, rec + 12 + k * 12, 12);
                    r.p[k] = flip({xyz[0], xyz[1], xyz[2]});
                }
                tris << r;
            }
        }
    }
    if (tris.isEmpty()) {
        QList<Vec3> corners;
        for (const QByteArray& raw : data.split('\n')) {
            const QList<QByteArray> t = tokens(raw.trimmed());
            if (t.size() >= 4 && t[0] == "vertex") {
                corners << flip({t[1].toDouble(), t[2].toDouble(), t[3].toDouble()});
                if (corners.size() == 3) {
                    RawTri r;
                    for (int k = 0; k < 3; ++k)
                        r.p[k] = corners[k];
                    tris << r;
                    corners.clear();
                }
            } else if (t.size() >= 1 && t[0] == "endloop") {
                corners.clear();
            }
        }
    }
    if (tris.isEmpty()) {
        if (error)
            *error = QObject::tr("Die Datei enthält keine Flächen.");
        return std::nullopt;
    }
    return buildMesh(tris, {QStringLiteral("default")});
}

QByteArray writeObj(const Mesh& m)
{
    QByteArray out;
    out.reserve(m.positions.size() * 40);
    out += "# TANGENTA\n";
    auto num = [](float f) { return QByteArray::number(double(f), 'g', 7); };
    for (qsizetype i = 0; i + 2 < m.positions.size(); i += 3)
        out += "v " + num(m.positions[i]) + ' ' + num(-m.positions[i + 1]) + ' ' + num(m.positions[i + 2]) + '\n';
    for (qsizetype i = 0; i + 1 < m.uvs.size(); i += 2)
        out += "vt " + num(m.uvs[i]) + ' ' + num(m.uvs[i + 1]) + '\n';
    for (qsizetype i = 0; i + 2 < m.normals.size(); i += 3)
        out += "vn " + num(m.normals[i]) + ' ' + num(-m.normals[i + 1]) + ' ' + num(m.normals[i + 2]) + '\n';
    for (const Mesh::Group& g : m.groups) {
        out += "usemtl " + (g.name.isEmpty() ? QByteArray("default") : g.name.toUtf8()) + '\n';
        for (qsizetype i = 0; i + 2 < g.indices.size(); i += 3) {
            out += 'f';
            for (int k = 0; k < 3; ++k) {
                const QByteArray n = QByteArray::number(g.indices[i + k] + 1);
                out += ' ' + n + '/' + n + '/' + n;
            }
            out += '\n';
        }
    }
    return out;
}

std::optional<ImportedMesh> importMeshFile(const QString& path, double fitSize, QString* error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = f.errorString();
        return std::nullopt;
    }
    const QByteArray data = f.readAll();
    const QString suffix = QFileInfo(path).suffix().toLower();
    ImportedMesh out;
    std::optional<Mesh> mesh;
    QStringList names;
    QString mtl;
    if (suffix == QLatin1String("stl"))
        mesh = parseStl(data, error);
    else
        mesh = parseObjImpl(data, true, &names, &mtl, error);
    if (!mesh)
        return std::nullopt;
    fitMesh(*mesh, fitSize);
    QHash<QString, MtlInfo> materials;
    const QDir dir = QFileInfo(path).absoluteDir();
    if (!mtl.isEmpty())
        materials = parseMtl(dir.filePath(mtl));
    for (const Mesh::Group& g : std::as_const(mesh->groups)) {
        Part part;
        part.name = g.name;
        part.material.color = Color(190, 190, 195);
        if (const auto it = materials.constFind(g.name); it != materials.constEnd()) {
            part.material = it->material;
            if (!it->texture.isEmpty()) {
                QFile tf(dir.filePath(QString(it->texture).replace(QLatin1Char('\\'), QLatin1Char('/'))));
                if (tf.open(QIODevice::ReadOnly)) {
                    const QString key = imagepool::add(tf.readAll());
                    if (!key.isEmpty()) {
                        part.material.texture.kind = Texture::Kind::Image;
                        part.material.texture.mapping = Texture::Mapping::Uv;
                        part.material.texture.image = key;
                    }
                }
            }
        }
        out.parts << part;
    }
    out.key = meshpool::add(*mesh);
    out.size = mesh->maximum - mesh->minimum;
    return out;
}

namespace meshpool {

QString add(const Mesh& mesh)
{
    const QByteArray obj = writeObj(mesh);
    const QString key = QString::fromLatin1(QCryptographicHash::hash(obj, QCryptographicHash::Sha1).toHex());
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    if (!p.meshes.contains(key)) {
        // Wie nach dem Laden: aus dem Text gelesen, damit gerundete Werte gleich sind
        std::optional<Mesh> back = parseObjImpl(obj, true, nullptr, nullptr, nullptr);
        p.meshes.insert(key, std::make_shared<const Mesh>(back ? *back : mesh));
        p.encoded.insert(key, obj);
    }
    return key;
}

QString addEncoded(const QByteArray& obj)
{
    const QString key = QString::fromLatin1(QCryptographicHash::hash(obj, QCryptographicHash::Sha1).toHex());
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    if (!p.meshes.contains(key)) {
        std::optional<Mesh> m = parseObjImpl(obj, true, nullptr, nullptr, nullptr);
        if (!m)
            return {};
        p.meshes.insert(key, std::make_shared<const Mesh>(*m));
        p.encoded.insert(key, obj);
    }
    return key;
}

std::shared_ptr<const Mesh> mesh(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.meshes.value(key);
}

QByteArray encoded(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.encoded.value(key);
}

bool contains(const QString& key)
{
    Pool& p = pool();
    QMutexLocker lock(&p.mutex);
    return p.meshes.contains(key);
}

} // namespace meshpool

} // namespace vek::d3
