#include "Denoise3D.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QLibrary>
#include <QFile>
#include <QMutex>
#include <QObject>

#include <cstddef>
#include <type_traits>

namespace vek::d3 {

namespace {

// C-Schnittstelle von Open Image Denoise 2 (oidn.h), nur was hier gebraucht wird
using Handle = void*;
enum { kDeviceDefault = 0, kDeviceCpu = 1, kFormatFloat3 = 3, kQualityHigh = 6, kErrorNone = 0 };
using NewDevice = Handle (*)(int);
using CommitDevice = void (*)(Handle);
using GetDeviceError = int (*)(Handle, const char**);
using GetDeviceInt = int (*)(Handle, const char*);
using NewBuffer = Handle (*)(Handle, size_t);
using WriteBuffer = void (*)(Handle, size_t, size_t, const void*);
using ReadBuffer = void (*)(Handle, size_t, size_t, void*);
using Release = void (*)(Handle);
using NewFilter = Handle (*)(Handle, const char*);
using SetFilterImage = void (*)(Handle, const char*, Handle, int, size_t, size_t, size_t, size_t, size_t);
using SetFilterBool = void (*)(Handle, const char*, bool);
using SetFilterInt = void (*)(Handle, const char*, int);
using Plain = void (*)(Handle);

struct Api {
    QLibrary lib;
    bool tried = false;
    bool ok = false;
    QString why;
    Handle device = nullptr;
    QString deviceName;
    NewDevice newDevice = nullptr;
    CommitDevice commitDevice = nullptr;
    GetDeviceError getError = nullptr;
    GetDeviceInt getDeviceInt = nullptr;
    NewBuffer newBuffer = nullptr;
    WriteBuffer writeBuffer = nullptr;
    ReadBuffer readBuffer = nullptr;
    Release releaseBuffer = nullptr;
    NewFilter newFilter = nullptr;
    SetFilterImage setImage = nullptr;
    SetFilterBool setBool = nullptr;
    SetFilterInt setInt = nullptr;
    Plain commitFilter = nullptr;
    Plain executeFilter = nullptr;
    Release releaseFilter = nullptr;
    QMutex mutex;
};

Api& api()
{
    static Api a;
    return a;
}

QStringList candidates()
{
    QStringList dirs;
    const QString env = qEnvironmentVariable("VEK_OIDN_DIR");
    if (!env.isEmpty())
        dirs << env;
    if (QCoreApplication::instance()) {
        const QString app = QCoreApplication::applicationDirPath();
        dirs << app << app + QStringLiteral("/oidn") << app + QStringLiteral("/../lib/tangenta") << app + QStringLiteral("/../Frameworks");
    }
    QStringList files;
    for (const QString& d : dirs) {
#if defined(Q_OS_WIN)
        files << QDir(d).filePath(QStringLiteral("OpenImageDenoise.dll"));
#elif defined(Q_OS_MACOS)
        files << QDir(d).filePath(QStringLiteral("libOpenImageDenoise.2.dylib")) << QDir(d).filePath(QStringLiteral("libOpenImageDenoise.dylib"));
#else
        files << QDir(d).filePath(QStringLiteral("libOpenImageDenoise.so.2")) << QDir(d).filePath(QStringLiteral("libOpenImageDenoise.so"));
#endif
    }
    return files;
}

// Bibliothek laden und Gerät anlegen (einmal); Aufrufer hält die Sperre
bool load(Api& a)
{
    if (a.tried)
        return a.ok;
    a.tried = true;
    for (const QString& f : candidates()) {
        if (!QFile::exists(f))
            continue;
#if !defined(Q_OS_WIN)
        // Die Bibliothek findet ihre Begleiter (Kern, TBB) nicht von selbst im eigenen Ordner: vorher laden
        const QDir dir = QFileInfo(f).absoluteDir();
        for (const QString& pattern : {QStringLiteral("libtbb.so.12*"), QStringLiteral("libtbb.12*.dylib"), QStringLiteral("libOpenImageDenoise_core.*")}) {
            const QStringList hits = dir.entryList({pattern}, QDir::Files | QDir::System, QDir::Name);
            if (hits.isEmpty())
                continue;
            static QList<QLibrary*> keep;
            auto* dep = new QLibrary(dir.filePath(hits.first()));
            if (dep->load())
                keep << dep;
            else
                delete dep;
        }
#endif
        a.lib.setFileName(f);
        if (a.lib.load())
            break;
        a.why = a.lib.errorString();
    }
    if (!a.lib.isLoaded()) {
        if (a.why.isEmpty())
            a.why = QObject::tr("Open Image Denoise nicht gefunden");
        return false;
    }
    auto get = [&](auto& fn, const char* name) {
        fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(a.lib.resolve(name));
        return fn != nullptr;
    };
    if (!(get(a.newDevice, "oidnNewDevice") && get(a.commitDevice, "oidnCommitDevice") && get(a.getError, "oidnGetDeviceError")
          && get(a.getDeviceInt, "oidnGetDeviceInt") && get(a.newBuffer, "oidnNewBuffer") && get(a.writeBuffer, "oidnWriteBuffer")
          && get(a.readBuffer, "oidnReadBuffer") && get(a.releaseBuffer, "oidnReleaseBuffer") && get(a.newFilter, "oidnNewFilter")
          && get(a.setImage, "oidnSetFilterImage") && get(a.setBool, "oidnSetFilterBool") && get(a.setInt, "oidnSetFilterInt")
          && get(a.commitFilter, "oidnCommitFilter") && get(a.executeFilter, "oidnExecuteFilter") && get(a.releaseFilter, "oidnReleaseFilter"))) {
        a.why = QObject::tr("Open Image Denoise: Funktion fehlt (Version 2 nötig)");
        return false;
    }
    // Grafikkarte, wenn Open Image Denoise sie unterstützt, sonst CPU
    a.device = a.newDevice(kDeviceDefault);
    if (a.device)
        a.commitDevice(a.device);
    const char* msg = nullptr;
    if (!a.device || a.getError(a.device, &msg) != kErrorNone) {
        a.device = a.newDevice(kDeviceCpu);
        if (a.device)
            a.commitDevice(a.device);
        if (!a.device || a.getError(a.device, &msg) != kErrorNone) {
            a.why = QStringLiteral("Open Image Denoise: %1").arg(msg ? QString::fromUtf8(msg) : QCoreApplication::translate("vek::rt", "kein Gerät"));
            return false;
        }
    }
    // type: 1 CPU, 2 SYCL, 3 CUDA, 4 HIP, 5 Metal
    static const char* const names[] = {"?", "CPU", "SYCL", "CUDA", "HIP", "Metal"};
    const int type = a.getDeviceInt(a.device, "type");
    a.deviceName = QString::fromLatin1(type >= 0 && type <= 5 ? names[type] : "?");
    a.ok = true;
    return true;
}

} // namespace

bool denoiseAvailable(QString* why)
{
    Api& a = api();
    QMutexLocker lock(&a.mutex);
    const bool ok = load(a);
    if (why)
        *why = a.why;
    return ok;
}

QString denoiseDevice()
{
    Api& a = api();
    QMutexLocker lock(&a.mutex);
    return load(a) ? a.deviceName : QString();
}

bool denoise(int w, int h, float* color, const float* albedo, const float* normal, bool hdr, QString* error)
{
    if (w <= 0 || h <= 0)
        return false;
    Api& a = api();
    QMutexLocker lock(&a.mutex);
    if (!load(a)) {
        if (error)
            *error = a.why;
        return false;
    }
    const size_t bytes = size_t(w) * size_t(h) * 3 * sizeof(float);
    Handle bc = a.newBuffer(a.device, bytes);
    Handle ba = albedo ? a.newBuffer(a.device, bytes) : nullptr;
    Handle bn = albedo && normal ? a.newBuffer(a.device, bytes) : nullptr;
    Handle bo = a.newBuffer(a.device, bytes);
    Handle filter = a.newFilter(a.device, "RT");
    bool ok = bc && bo && filter && (!albedo || ba) && (!(albedo && normal) || bn);
    if (ok) {
        a.writeBuffer(bc, 0, bytes, color);
        a.setImage(filter, "color", bc, kFormatFloat3, size_t(w), size_t(h), 0, 0, 0);
        if (ba) {
            a.writeBuffer(ba, 0, bytes, albedo);
            a.setImage(filter, "albedo", ba, kFormatFloat3, size_t(w), size_t(h), 0, 0, 0);
        }
        if (bn) {
            a.writeBuffer(bn, 0, bytes, normal);
            a.setImage(filter, "normal", bn, kFormatFloat3, size_t(w), size_t(h), 0, 0, 0);
        }
        a.setImage(filter, "output", bo, kFormatFloat3, size_t(w), size_t(h), 0, 0, 0);
        a.setBool(filter, "hdr", hdr);
        a.setInt(filter, "quality", kQualityHigh);
        a.commitFilter(filter);
        a.executeFilter(filter);
        const char* msg = nullptr;
        if (a.getError(a.device, &msg) != kErrorNone) {
            ok = false;
            if (error)
                *error = QStringLiteral("Open Image Denoise: %1").arg(QString::fromUtf8(msg ? msg : "?"));
        } else {
            a.readBuffer(bo, 0, bytes, color);
        }
    }
    if (filter)
        a.releaseFilter(filter);
    for (Handle b : {bc, ba, bn, bo})
        if (b)
            a.releaseBuffer(b);
    return ok;
}

} // namespace vek::d3
