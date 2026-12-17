// GPU-Fassung über Qt RHI: derselbe Kern als Compute-Shader (resources/rt/raytrace.qsb, aus
// RtKernel.inc erzeugt von tools/build-rt-kernels.py) für Vulkan, Direct3D 11/12, Metal, OpenGL.

#include "RtDevice.h"
#include "ResourcePacks.h"
#include "RtLayout.h"

#include <QCoreApplication>
#include <QFile>
#include <QGuiApplication>
#include <QOffscreenSurface>
#include <QThread>
#if QT_CONFIG(vulkan)
#include <QVulkanInstance> // macOS-Qt hat kein Vulkan
#endif
#include <rhi/qrhi.h>
#include <rhi/qshader.h>

#include <cstring>

namespace vek::rt {

namespace {

QShader loadShader()
{
    resourcepacks::ensure(QStringLiteral("data/rt.rcc")); // Rechenkern als Datei neben dem Programm
    QFile f(QStringLiteral(":/rt/raytrace.qsb"));
    if (!f.open(QIODevice::ReadOnly))
        return {};
    QShader shader = QShader::fromSerialized(f.readAll());
    // Vorübersetzter DXBC (tools/build-rt-kernels.py, qsb -r) bringt keine Registerzuordnung mit:
    // die des HLSL-Quelltexts übernehmen, sonst liest der Shader aus falschen Puffern
    for (const QShaderKey& key : shader.availableShaders()) {
        if (key.source() != QShader::DxbcShader || !shader.nativeResourceBindingMap(key).isEmpty())
            continue;
        const QShaderKey hlsl(QShader::HlslShader, key.sourceVersion(), key.sourceVariant());
        shader.setResourceBindingMap(key, shader.nativeResourceBindingMap(hlsl));
    }
    return shader;
}

#if QT_CONFIG(vulkan)
QVulkanInstance* vulkanInstance(QString* error)
{
    // Eine Instanz für das ganze Programm
    static QVulkanInstance* inst = nullptr;
    static bool tried = false;
    if (!tried) {
        tried = true;
        auto* v = new QVulkanInstance;
        v->setExtensions(QRhiVulkanInitParams::preferredInstanceExtensions());
        if (v->create()) {
            inst = v;
        } else {
            delete v;
        }
    }
    if (!inst && error)
        *error = QCoreApplication::translate("vek::rt", "Vulkan lässt sich nicht starten");
    return inst;
}
#endif

class RhiDevice final : public Device {
public:
    explicit RhiDevice(d3::Backend b) : m_backend(b) {}
    ~RhiDevice() override
    {
        // Nach dem Ende der Anwendung (Fadenende im Hauptfaden) gibt es die Grafikanbindung nicht
        // mehr: dann nichts mehr anfassen, das Betriebssystem räumt auf
        if (!QCoreApplication::instance()) {
            (void)m_rhi.release();
            return;
        }
        releaseResources();
        delete m_ubuf;
        m_rhi.reset();
        delete m_surface;
    }

    bool init(QString* error)
    {
        if (!qobject_cast<QGuiApplication*>(QCoreApplication::instance())) {
            *error = QCoreApplication::translate("vek::rt", "ohne grafische Oberfläche");
            return false;
        }
        QRhi::Flags flags;
        switch (m_backend) {
#if QT_CONFIG(vulkan)
        case d3::Backend::Vulkan: {
            QVulkanInstance* inst = vulkanInstance(error);
            if (!inst)
                return false;
            QRhiVulkanInitParams p;
            p.inst = inst;
            m_rhi.reset(QRhi::create(QRhi::Vulkan, &p, flags));
            break;
        }
#endif
#if defined(Q_OS_WIN)
        case d3::Backend::D3D11: {
            QRhiD3D11InitParams p;
            m_rhi.reset(QRhi::create(QRhi::D3D11, &p, flags));
            break;
        }
        case d3::Backend::D3D12: {
            QRhiD3D12InitParams p;
            m_rhi.reset(QRhi::create(QRhi::D3D12, &p, flags));
            break;
        }
#endif
#if defined(Q_OS_MACOS) || defined(Q_OS_IOS)
        case d3::Backend::Metal: {
            QRhiMetalInitParams p;
            m_rhi.reset(QRhi::create(QRhi::Metal, &p, flags));
            break;
        }
#endif
#if QT_CONFIG(opengl)
        case d3::Backend::OpenGL: {
            if (QThread::currentThread() != QCoreApplication::instance()->thread()) {
                *error = QCoreApplication::translate("vek::rt", "rechnet nicht im Hintergrund");
                return false;
            }
            QSurfaceFormat fmt = QSurfaceFormat::defaultFormat();
            fmt.setVersion(4, 3);
            fmt.setProfile(QSurfaceFormat::CoreProfile);
            QRhiGles2InitParams p;
            p.format = fmt;
            m_surface = QRhiGles2InitParams::newFallbackSurface(fmt);
            p.fallbackSurface = m_surface;
            m_rhi.reset(QRhi::create(QRhi::OpenGLES2, &p, flags));
            break;
        }
#endif
        default:
            *error = QCoreApplication::translate("vek::rt", "auf dieser Plattform nicht vorhanden");
            return false;
        }
        if (!m_rhi) {
            *error = QCoreApplication::translate("vek::rt", "Grafikkarte lässt sich nicht öffnen");
            return false;
        }
        if (!m_rhi->isFeatureSupported(QRhi::Compute)) {
            *error = QCoreApplication::translate("vek::rt", "keine Compute-Shader");
            return false;
        }
        m_shader = loadShader();
        if (!m_shader.isValid()) {
            *error = QCoreApplication::translate("vek::rt", "Shader fehlt");
            return false;
        }
        m_ubuf = m_rhi->newBuffer(QRhiBuffer::Dynamic, QRhiBuffer::UniformBuffer, 32);
        if (!m_ubuf->create()) {
            *error = QStringLiteral("Puffer");
            return false;
        }
        m_name = QString::fromUtf8(m_rhi->driverInfo().deviceName);
        return true;
    }

    d3::Backend backend() const override { return m_backend; }
    QString deviceName() const override { return m_name; }
    bool isSoftware() const override { return m_rhi && m_rhi->driverInfo().deviceType == QRhiDriverInfo::CpuDevice; }

    bool upload(const Packed& pk, QString* error) override
    {
        const bool big = pk.bigKey != m_bigKey;
        bool rebuild = false;
        rebuild |= ensure(m_fbuf, pk.f.size() * 4);
        rebuild |= ensure(m_u, pk.u.size() * 4);
        rebuild |= ensure(m_bd, pk.bd.size() * 4);
        if (big) {
            rebuild |= ensure(m_g, pk.g.size() * 4);
            rebuild |= ensure(m_t, pk.t.size() * 4);
        }
        rebuild |= ensure(m_acc, 512 * 512 * 16 * RT_ACC_STRIDE);
        if (!m_fbuf || !m_u || !m_g || !m_t || !m_bd || !m_acc) {
            *error = QCoreApplication::translate("vek::rt", "Grafikspeicher reicht nicht");
            return false;
        }
        QRhiResourceUpdateBatch* u = m_rhi->nextResourceUpdateBatch();
        u->uploadStaticBuffer(m_fbuf, 0, quint32(pk.f.size() * 4), pk.f.data());
        u->uploadStaticBuffer(m_u, 0, quint32(pk.u.size() * 4), pk.u.data());
        u->uploadStaticBuffer(m_bd, 0, quint32(pk.bd.size() * 4), pk.bd.data());
        if (big) {
            u->uploadStaticBuffer(m_g, 0, quint32(pk.g.size() * 4), pk.g.data());
            u->uploadStaticBuffer(m_t, 0, quint32(pk.t.size() * 4), pk.t.data());
            m_bigKey = pk.bigKey;
        }
        m_pending = u;
        if (rebuild || !m_pipeline) {
            delete m_pipeline;
            delete m_srb;
            m_srb = m_rhi->newShaderResourceBindings();
            const auto stage = QRhiShaderResourceBinding::ComputeStage;
            m_srb->setBindings({QRhiShaderResourceBinding::uniformBuffer(0, stage, m_ubuf),
                                QRhiShaderResourceBinding::bufferLoad(1, stage, m_fbuf),
                                QRhiShaderResourceBinding::bufferLoad(2, stage, m_u),
                                QRhiShaderResourceBinding::bufferLoad(3, stage, m_g),
                                QRhiShaderResourceBinding::bufferLoad(4, stage, m_t),
                                QRhiShaderResourceBinding::bufferLoad(5, stage, m_bd),
                                QRhiShaderResourceBinding::bufferLoadStore(6, stage, m_acc)});
            if (!m_srb->create()) {
                *error = QStringLiteral("Bindungen");
                return false;
            }
            m_pipeline = m_rhi->newComputePipeline();
            m_pipeline->setShaderStage({QRhiShaderStage::Compute, m_shader});
            m_pipeline->setShaderResourceBindings(m_srb);
            if (!m_pipeline->create()) {
                delete m_pipeline;
                m_pipeline = nullptr;
                *error = QCoreApplication::translate("vek::rt", "Shader lässt sich nicht übersetzen");
                return false;
            }
        }
        return true;
    }

    bool dispatch(const RtParams& params, float* acc, QString* error) override
    {
        QRhiCommandBuffer* cb = nullptr;
        if (m_rhi->beginOffscreenFrame(&cb) != QRhi::FrameOpSuccess) {
            *error = QCoreApplication::translate("vek::rt", "Grafikkarte antwortet nicht");
            return false;
        }
        QRhiResourceUpdateBatch* u = m_pending ? m_pending : m_rhi->nextResourceUpdateBatch();
        m_pending = nullptr;
        u->updateDynamicBuffer(m_ubuf, 0, sizeof(RtParams), &params);
        cb->beginComputePass(u);
        cb->setComputePipeline(m_pipeline);
        cb->setShaderResources();
        cb->dispatch((params.tileW + 7) / 8, (params.tileH + 7) / 8, 1);
        QRhiResourceUpdateBatch* rb = m_rhi->nextResourceUpdateBatch();
        QRhiReadbackResult result;
        const quint32 bytes = quint32(params.tileW) * quint32(params.tileH) * 16 * RT_ACC_STRIDE;
        rb->readBackBuffer(m_acc, 0, bytes, &result);
        cb->endComputePass(rb);
        if (m_rhi->endOffscreenFrame() != QRhi::FrameOpSuccess) {
            *error = QCoreApplication::translate("vek::rt", "Grafikkarte abgebrochen");
            return false;
        }
        if (quint32(result.data.size()) < bytes) {
            *error = QCoreApplication::translate("vek::rt", "Rücklesen fehlgeschlagen");
            return false;
        }
        std::memcpy(acc, result.data.constData(), bytes);
        return true;
    }

private:
    // Puffer anlegen oder vergrössern; true = neu (Bindungen neu bauen)
    bool ensure(QRhiBuffer*& buf, size_t bytes)
    {
        bytes = std::max<size_t>(bytes, 16);
        bytes = (bytes + 15) & ~size_t(15);
        if (buf && buf->size() >= bytes)
            return false;
        delete buf;
        buf = m_rhi->newBuffer(QRhiBuffer::Static, QRhiBuffer::StorageBuffer, quint32(bytes + bytes / 4));
        if (!buf->create()) {
            delete buf;
            buf = nullptr;
        }
        if (buf == m_g || buf == m_t)
            m_bigKey.clear();
        return true;
    }

    void releaseResources()
    {
        delete m_pipeline;
        delete m_srb;
        for (QRhiBuffer* b : {m_fbuf, m_u, m_g, m_t, m_bd, m_acc})
            delete b;
        if (m_pending)
            m_pending->release();
        m_pipeline = nullptr;
        m_srb = nullptr;
        m_fbuf = m_u = m_g = m_t = m_bd = m_acc = nullptr;
        m_pending = nullptr;
    }

    d3::Backend m_backend;
    std::unique_ptr<QRhi> m_rhi;
    QOffscreenSurface* m_surface = nullptr;
    QShader m_shader;
    QRhiBuffer* m_ubuf = nullptr;
    QRhiBuffer *m_fbuf = nullptr, *m_u = nullptr, *m_g = nullptr, *m_t = nullptr, *m_bd = nullptr, *m_acc = nullptr;
    QRhiShaderResourceBindings* m_srb = nullptr;
    QRhiComputePipeline* m_pipeline = nullptr;
    QRhiResourceUpdateBatch* m_pending = nullptr;
    QByteArray m_bigKey;
    QString m_name;
};

} // namespace

std::unique_ptr<Device> createRhiDevice(d3::Backend backend, QString* error)
{
    auto d = std::make_unique<RhiDevice>(backend);
    QString err;
    if (!d->init(&err)) {
        if (error)
            *error = err;
        return nullptr;
    }
    return d;
}

} // namespace vek::rt
