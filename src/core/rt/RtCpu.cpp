// CPU-Fassung des Raytracer-Kerns: RtKernel.inc als Elementfunktionen einer Struktur, die die
// Puffer als Zeiger hält; Zeilen der Kachel verteilt auf alle Kerne.

#include "RtDevice.h"
#include "RtMath.h"
#include "RtLayout.h"

#include <QThread>

#include <algorithm>
#include <atomic>
#include <thread>
#include <vector>

namespace rtk {

struct CpuKernel {
    const float* F = nullptr;
    const uint* U = nullptr;
    const float* G = nullptr;
    const uint* T = nullptr;
    const uint* BD = nullptr;
    RtParams P{};

#define RT_FN inline
#define RT_OUT(X) X&
#define RT_INOUT(X) X&
#include "RtKernel.inc"
#undef RT_FN
#undef RT_OUT
#undef RT_INOUT
};

} // namespace rtk

namespace vek::rt {

namespace {

class CpuDevice final : public Device {
public:
    d3::Backend backend() const override { return d3::Backend::Cpu; }
    QString deviceName() const override
    {
        return QStringLiteral("%1 Threads").arg(std::max(1u, std::thread::hardware_concurrency()));
    }
    bool isGpu() const override { return false; }

    bool upload(const Packed& packed, QString*) override
    {
        m_packed = &packed;
        return true;
    }

    bool dispatch(const RtParams& params, float* acc, QString* error) override
    {
        if (!m_packed) {
            if (error)
                *error = QStringLiteral("keine Szene");
            return false;
        }
        rtk::CpuKernel base;
        base.F = m_packed->f.data();
        base.U = m_packed->u.data();
        base.G = m_packed->g.data();
        base.T = m_packed->t.data();
        base.BD = m_packed->bd.data();
        base.P = params;
        const int threads = std::max(1, std::min<int>(int(std::thread::hardware_concurrency()), params.tileH));
        std::atomic<int> next{0};
        auto work = [&] {
            rtk::CpuKernel k = base;
            for (int y = next++; y < params.tileH; y = next++) {
                for (int x = 0; x < params.tileW; ++x) {
                    rtk::vec4 a1;
                    rtk::vec4 a2;
                    const rtk::vec4 s = k.renderPixel(params.tileX + x, params.tileY + y, a1, a2);
                    float* o = acc + (size_t(y) * params.tileW + x) * 4 * RT_ACC_STRIDE;
                    o[0] = s.x, o[1] = s.y, o[2] = s.z, o[3] = s.w;
                    o[4] = a1.x, o[5] = a1.y, o[6] = a1.z, o[7] = a1.w;
                    o[8] = a2.x, o[9] = a2.y, o[10] = a2.z, o[11] = a2.w;
                }
            }
        };
        std::vector<std::thread> pool;
        for (int i = 1; i < threads; ++i)
            pool.emplace_back(work);
        work();
        for (std::thread& t : pool)
            t.join();
        return true;
    }

private:
    const Packed* m_packed = nullptr;
};

} // namespace

std::unique_ptr<Device> createCpuDevice() { return std::make_unique<CpuDevice>(); }

} // namespace vek::rt
