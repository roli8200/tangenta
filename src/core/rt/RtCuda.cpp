// GPU-Fassung über CUDA (NVIDIA). Der Treiber (nvcuda.dll / libcuda.so.1) wird zur Laufzeit
// geladen, der Kern liegt als PTX bei (resources/rt/raytrace.ptx, aus RtKernel.inc übersetzt
// mit NVRTC von tools/build-rt-kernels.py). So braucht der Bau weder CUDA noch MSVC.

#include "RtDevice.h"
#include "ResourcePacks.h"
#include "RtLayout.h"

#include <QCoreApplication>
#include <QFile>
#include <QLibrary>

#include <algorithm>
#include <cstring>
#include <type_traits>

namespace vek::rt {

namespace {

using CUresult = int;
using CUdevice = int;
using CUdeviceptr = unsigned long long;
using CUcontext = void*;
using CUmodule = void*;
using CUfunction = void*;
using CUstream = void*;

struct CudaApi {
    CUresult (*cuInit)(unsigned) = nullptr;
    CUresult (*cuDeviceGetCount)(int*) = nullptr;
    CUresult (*cuDeviceGet)(CUdevice*, int) = nullptr;
    CUresult (*cuDeviceGetName)(char*, int, CUdevice) = nullptr;
    CUresult (*cuCtxCreate)(CUcontext*, unsigned, CUdevice) = nullptr;
    CUresult (*cuCtxDestroy)(CUcontext) = nullptr;
    CUresult (*cuCtxPushCurrent)(CUcontext) = nullptr;
    CUresult (*cuCtxPopCurrent)(CUcontext*) = nullptr;
    CUresult (*cuModuleLoadDataEx)(CUmodule*, const void*, unsigned, int*, void**) = nullptr;
    CUresult (*cuModuleUnload)(CUmodule) = nullptr;
    CUresult (*cuModuleGetFunction)(CUfunction*, CUmodule, const char*) = nullptr;
    CUresult (*cuMemAlloc)(CUdeviceptr*, size_t) = nullptr;
    CUresult (*cuMemFree)(CUdeviceptr) = nullptr;
    CUresult (*cuMemcpyHtoD)(CUdeviceptr, const void*, size_t) = nullptr;
    CUresult (*cuMemcpyDtoH)(void*, CUdeviceptr, size_t) = nullptr;
    CUresult (*cuLaunchKernel)(CUfunction, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, CUstream, void**, void**) = nullptr;
    CUresult (*cuCtxSynchronize)() = nullptr;
    CUresult (*cuGetErrorString)(CUresult, const char**) = nullptr;
    QLibrary lib;

    bool load(QString* error)
    {
#if defined(Q_OS_WIN)
        lib.setFileName(QStringLiteral("nvcuda"));
#else
        lib.setFileNameAndVersion(QStringLiteral("cuda"), 1);
#endif
        if (!lib.load()) {
            *error = QCoreApplication::translate("vek::rt", "kein NVIDIA-Treiber");
            return false;
        }
        bool ok = true;
        auto get = [&](auto& fn, const char* name) {
            fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(lib.resolve(name));
            ok &= fn != nullptr;
        };
        get(cuInit, "cuInit");
        get(cuDeviceGetCount, "cuDeviceGetCount");
        get(cuDeviceGet, "cuDeviceGet");
        get(cuDeviceGetName, "cuDeviceGetName");
        get(cuCtxCreate, "cuCtxCreate_v2");
        get(cuCtxDestroy, "cuCtxDestroy_v2");
        get(cuCtxPushCurrent, "cuCtxPushCurrent_v2");
        get(cuCtxPopCurrent, "cuCtxPopCurrent_v2");
        get(cuModuleLoadDataEx, "cuModuleLoadDataEx");
        get(cuModuleUnload, "cuModuleUnload");
        get(cuModuleGetFunction, "cuModuleGetFunction");
        get(cuMemAlloc, "cuMemAlloc_v2");
        get(cuMemFree, "cuMemFree_v2");
        get(cuMemcpyHtoD, "cuMemcpyHtoD_v2");
        get(cuMemcpyDtoH, "cuMemcpyDtoH_v2");
        get(cuLaunchKernel, "cuLaunchKernel");
        get(cuCtxSynchronize, "cuCtxSynchronize");
        get(cuGetErrorString, "cuGetErrorString");
        if (!ok)
            *error = QCoreApplication::translate("vek::rt", "NVIDIA-Treiber zu alt");
        return ok;
    }

    QString message(CUresult r) const
    {
        const char* s = nullptr;
        if (cuGetErrorString)
            cuGetErrorString(r, &s);
        return QCoreApplication::translate("vek::rt", "CUDA-Fehler %1%2").arg(r).arg(s ? QStringLiteral(" (%1)").arg(QString::fromLatin1(s)) : QString());
    }
};

class CudaDevice final : public Device {
public:
    ~CudaDevice() override
    {
        if (!m_ctx)
            return;
        m_api.cuCtxPushCurrent(m_ctx);
        for (Buf* b : {&m_f, &m_u, &m_g, &m_t, &m_bd, &m_acc})
            if (b->ptr)
                m_api.cuMemFree(b->ptr);
        if (m_module)
            m_api.cuModuleUnload(m_module);
        CUcontext dummy;
        m_api.cuCtxPopCurrent(&dummy);
        m_api.cuCtxDestroy(m_ctx);
    }

    bool init(QString* error)
    {
        if (!m_api.load(error))
            return false;
        CUresult r = m_api.cuInit(0);
        int count = 0;
        if (r != 0 || m_api.cuDeviceGetCount(&count) != 0 || count <= 0) {
            *error = QCoreApplication::translate("vek::rt", "keine CUDA-Grafikkarte");
            return false;
        }
        CUdevice dev = 0;
        m_api.cuDeviceGet(&dev, 0);
        char name[256] = {};
        m_api.cuDeviceGetName(name, sizeof(name) - 1, dev);
        m_name = QString::fromLatin1(name);
        if ((r = m_api.cuCtxCreate(&m_ctx, 0, dev)) != 0) {
            *error = m_api.message(r);
            m_ctx = nullptr;
            return false;
        }
        resourcepacks::ensure(QStringLiteral("data/rt.rcc")); // Rechenkern als Datei neben dem Programm
        QFile f(QStringLiteral(":/rt/raytrace.ptx"));
        if (!f.open(QIODevice::ReadOnly)) {
            *error = QCoreApplication::translate("vek::rt", "PTX fehlt");
            return false;
        }
        QByteArray ptx = f.readAll();
        ptx.append('\0');
        r = m_api.cuModuleLoadDataEx(&m_module, ptx.constData(), 0, nullptr, nullptr);
        if (r == 0)
            r = m_api.cuModuleGetFunction(&m_fn, m_module, "rtTile");
        CUcontext dummy;
        m_api.cuCtxPopCurrent(&dummy);
        if (r != 0) {
            *error = m_api.message(r);
            return false;
        }
        return true;
    }

    d3::Backend backend() const override { return d3::Backend::Cuda; }
    QString deviceName() const override { return m_name; }

    bool upload(const Packed& pk, QString* error) override
    {
        Ctx c(m_api, m_ctx);
        const bool big = pk.bigKey != m_bigKey;
        bool ok = put(m_f, pk.f.data(), pk.f.size() * 4, error) && put(m_u, pk.u.data(), pk.u.size() * 4, error)
                  && put(m_bd, pk.bd.data(), pk.bd.size() * 4, error) && reserve(m_acc, 512 * 512 * 16 * RT_ACC_STRIDE, error);
        if (ok && big) {
            ok = put(m_g, pk.g.data(), pk.g.size() * 4, error) && put(m_t, pk.t.data(), pk.t.size() * 4, error);
            if (ok)
                m_bigKey = pk.bigKey;
        }
        return ok;
    }

    bool dispatch(const RtParams& params, float* acc, QString* error) override
    {
        Ctx c(m_api, m_ctx);
        RtParams p = params;
        void* args[] = {&m_f.ptr, &m_u.ptr, &m_g.ptr, &m_t.ptr, &m_bd.ptr, &p, &m_acc.ptr};
        CUresult r = m_api.cuLaunchKernel(m_fn, unsigned((p.tileW + 7) / 8), unsigned((p.tileH + 7) / 8), 1, 8, 8, 1, 0, nullptr, args, nullptr);
        if (r == 0)
            r = m_api.cuCtxSynchronize();
        if (r == 0)
            r = m_api.cuMemcpyDtoH(acc, m_acc.ptr, size_t(p.tileW) * p.tileH * 16 * RT_ACC_STRIDE);
        if (r != 0) {
            *error = m_api.message(r);
            return false;
        }
        return true;
    }

private:
    struct Buf {
        CUdeviceptr ptr = 0;
        size_t size = 0;
    };
    struct Ctx {
        CudaApi& api;
        Ctx(CudaApi& a, CUcontext c) : api(a) { api.cuCtxPushCurrent(c); }
        ~Ctx()
        {
            CUcontext d;
            api.cuCtxPopCurrent(&d);
        }
    };

    bool reserve(Buf& b, size_t bytes, QString* error)
    {
        bytes = std::max<size_t>(bytes, 16);
        if (b.ptr && b.size >= bytes)
            return true;
        if (b.ptr)
            m_api.cuMemFree(b.ptr);
        b.ptr = 0;
        const size_t want = bytes + bytes / 4;
        const CUresult r = m_api.cuMemAlloc(&b.ptr, want);
        if (r != 0) {
            b.ptr = 0;
            *error = m_api.message(r);
            return false;
        }
        b.size = want;
        if (&b == &m_g || &b == &m_t)
            m_bigKey.clear();
        return true;
    }

    bool put(Buf& b, const void* data, size_t bytes, QString* error)
    {
        if (!reserve(b, bytes, error))
            return false;
        const CUresult r = m_api.cuMemcpyHtoD(b.ptr, data, bytes);
        if (r != 0) {
            *error = m_api.message(r);
            return false;
        }
        return true;
    }

    CudaApi m_api;
    CUcontext m_ctx = nullptr;
    CUmodule m_module = nullptr;
    CUfunction m_fn = nullptr;
    Buf m_f, m_u, m_g, m_t, m_bd, m_acc;
    QByteArray m_bigKey;
    QString m_name;
};

} // namespace

std::unique_ptr<Device> createCudaDevice(QString* error)
{
    auto d = std::make_unique<CudaDevice>();
    QString err;
    if (!d->init(&err)) {
        if (error)
            *error = err;
        return nullptr;
    }
    return d;
}

} // namespace vek::rt
