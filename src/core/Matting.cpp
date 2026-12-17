#include "Matting.h"
#include "StartupTrace.h"

#include "AiDevice.h"
#include "directml-source.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QLibrary>
#include <QMutex>
#include <QMutexLocker>
#include <QColor>
#include <QPainter>
#include <QScopeGuard>
#include <QStandardPaths>
#include <QThread>

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

#include "onnxruntime_c_api.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#undef near // windows.h: unten heissen Bilder so
#undef far
#undef small
#elif defined(Q_OS_MACOS)
#include <sys/sysctl.h>
#else
// Linux: Vulkan nur zum Nachsehen, welche Karten einen echten Treiber haben (die Bibliothek wird zur Laufzeit geladen)
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan_core.h>
#endif

#include <set>
#include <utility>

namespace vek::matting {

namespace {

// Ältere Laufzeiten (Linux-Pakete) reichen: verwendet werden nur Funktionen aus ONNX Runtime 1.16. Die Grafikkarte
// braucht die Gerätesuche aus 1.22 (GetEpDevices, Erweiterungen); ohne sie rechnet alles auf dem Prozessor.
constexpr uint32_t kApiVersion = 16;
constexpr uint32_t kApiVersionDevices = 22;

// Erste Funktion von OrtDmlApi (dml_provider_factory.h; der Header zöge d3d12.h nach sich)
struct DmlApi {
    OrtStatus*(ORT_API_CALL* appendExecutionProvider)(OrtSessionOptions* options, int deviceId);
};

struct Runtime {
    QLibrary library;
    const OrtApiBase* base = nullptr;
    const OrtApi* api = nullptr;
    uint32_t apiVersion = 0;
    OrtEnv* env = nullptr;
    QString error;
    QString version;
    QString directory; // Ordner der geladenen Bibliothek (leer = aus dem System)
    QString directMl;  // DirectML.dll neben ONNX Runtime oder von TANGENTA geladen (leer = keine)
    bool directMlMissing = false;
    // Grafikkarten (einmal gesucht) und je Versuch (attemptKey) das Gerät von ONNX Runtime
    bool scanned = false;
    QList<aidevice::Adapter> adapters;
    QHash<QString, const OrtEpDevice*> devices;
    QStringList notes;
    QList<aidevice::Provider> registered; // angemeldete Erweiterungen (WebGPU, CUDA)
};

QMutex& mutex()
{
    static QMutex m;
    return m;
}

// Was die Oberfläche über Karten und Rechenwege wissen will, ohne auf eine laufende Rechnung zu warten (die hält mutex()
// für die Dauer einer Kachel): eigener, kurzer Riegel
struct Info {
    bool scanned = false;
    QList<aidevice::Adapter> adapters;
    QStringList notes;
    QString version;
    int generation = -1;                      // Stand der Einstellung, zu dem «used» gilt
    QString preference;                       // dazu die Wahl (auch aus VEK_AI_DEVICE)
    QHash<QString, aidevice::Attempt> used;  // je Modelldatei der Rechenweg der geladenen Sitzung
};

QMutex& infoMutex()
{
    static QMutex m;
    return m;
}

Info& info()
{
    static Info i;
    return i;
}

#ifdef _WIN32
// DirectML.dll mit Grösse und SHA-256 wie in directml-source.h (packaging/third-party-downloads.json)?
bool validDirectMl(const QString& file)
{
    QFile f(file);
    if (f.size() != VEK_DIRECTML_DLL_BYTES || !f.open(QIODevice::ReadOnly))
        return false;
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(&f);
    return hash.result().toHex() == QByteArrayLiteral(VEK_DIRECTML_DLL_SHA256);
}

// Die von TANGENTA geladene DirectML.dll vor ONNX Runtime laden: ONNX Runtime lädt «DirectML.dll» erst bei Bedarf
// (verzögert) und nimmt dann das schon geladene Modul gleichen Namens. Leer, wenn keine da ist oder schon eine andere
// (z.B. die zu alte aus System32) im Prozess steckt.
QString preloadDirectMl()
{
    const QString file = directMlDirectory() + QStringLiteral("/DirectML.dll");
    if (!QFileInfo::exists(file) || GetModuleHandleW(L"DirectML.dll") || !validDirectMl(file))
        return {};
    const std::wstring path = QDir::toNativeSeparators(file).toStdWString();
    return LoadLibraryExW(path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH) ? file : QString();
}
#endif

std::function<void()>& directMlHandler()
{
    static std::function<void()> h;
    return h;
}

Runtime& runtime()
{
    static Runtime r;
    static bool tried = false;
    if (tried)
        return r;
    tried = true;
    startuptrace::Scope startupTrace("ONNX Runtime laden");
    QStringList candidates;
    if (const QString env = qEnvironmentVariable("VEK_ONNXRUNTIME"); !env.isEmpty())
        candidates << env;
    const QString appDir = QCoreApplication::applicationDirPath();
#if defined(Q_OS_WIN)
    candidates << appDir + QStringLiteral("/onnxruntime.dll") << QStringLiteral("onnxruntime");
#elif defined(Q_OS_MACOS)
    candidates << appDir + QStringLiteral("/../Frameworks/libonnxruntime.dylib") << appDir + QStringLiteral("/libonnxruntime.dylib")
               << QStringLiteral("libonnxruntime");
#else
    candidates << appDir + QStringLiteral("/libonnxruntime.so") << appDir + QStringLiteral("/../lib/libonnxruntime.so")
               << appDir + QStringLiteral("/../lib/tangenta/libonnxruntime.so")
               << QStringLiteral("libonnxruntime.so.1") << QStringLiteral("onnxruntime");
#endif
#ifdef _WIN32
    // DirectML: liegt keine neben dem Programm, die von TANGENTA geladene vor ONNX Runtime laden
    if (!QFileInfo::exists(appDir + QStringLiteral("/DirectML.dll")))
        r.directMl = preloadDirectMl();
#endif
    using GetApiBase = const OrtApiBase* (*)();
    for (const QString& c : candidates) {
        r.library.setFileName(c);
        if (!r.library.load())
            continue;
        auto getBase = reinterpret_cast<GetApiBase>(r.library.resolve("OrtGetApiBase"));
        if (!getBase) {
            r.library.unload();
            continue;
        }
        r.base = getBase();
        r.apiVersion = kApiVersionDevices;
        r.api = r.base ? r.base->GetApi(r.apiVersion) : nullptr;
        if (!r.api && r.base) {
            r.apiVersion = kApiVersion;
            r.api = r.base->GetApi(r.apiVersion);
        }
        if (!r.api) {
            r.error = QCoreApplication::translate("vek::matting", "ONNX Runtime %1 ist zu alt (mindestens 1.16 nötig).")
                          .arg(QString::fromLatin1(r.base ? r.base->GetVersionString() : "?"));
            r.library.unload();
            continue;
        }
        r.version = QString::fromLatin1(r.base->GetVersionString());
        // Warnungen (z.B. «nicht alle Knoten auf der Grafikkarte») nicht ins Terminal; Fehler kommen als Status zurück
        if (OrtStatus* s = r.api->CreateEnv(ORT_LOGGING_LEVEL_ERROR, "tangenta", &r.env)) {
            r.error = QString::fromUtf8(r.api->GetErrorMessage(s));
            r.api->ReleaseStatus(s);
            r.api = nullptr;
            continue;
        }
        if (const QFileInfo file(c); file.isAbsolute() && file.exists())
            r.directory = file.absolutePath();
#ifdef _WIN32
        // mitgeliefert bzw. vom Setup neben onnxruntime.dll gelegt
        if (r.directMl.isEmpty() && !r.directory.isEmpty() && QFileInfo::exists(r.directory + QStringLiteral("/DirectML.dll")))
            r.directMl = r.directory + QStringLiteral("/DirectML.dll");
#endif
        r.error.clear();
        return r;
    }
    if (r.error.isEmpty())
        r.error = QCoreApplication::translate("vek::matting",
                                              "ONNX Runtime wurde nicht gefunden. Sie gehört neben das Programm "
                                              "(onnxruntime.dll bzw. libonnxruntime) oder wird als Paket installiert.");
    return r;
}

// Fehler einer ONNX-Funktion in Text; true = Fehler
bool failed(OrtStatus* status, QString* error)
{
    if (!status)
        return false;
    const OrtApi* api = runtime().api;
    if (error)
        *error = QString::fromUtf8(api->GetErrorMessage(status));
    api->ReleaseStatus(status);
    return true;
}

// Rechenkerne ohne Hyperthreading. Faltungsnetze rechnen mit einem Faden je Kern schneller (gemessen 14.12.2026 auf
// 8 Kernen mit 16 Fäden: Real-ESRGAN mit 8 Fäden 1,5-mal so schnell wie mit 16); 0 = unbekannt
int physicalCores()
{
    static const int cores = [] {
        int n = 0;
#ifdef _WIN32
        DWORD length = 0;
        GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &length);
        std::vector<char> buffer(length);
        if (length > 0
            && GetLogicalProcessorInformationEx(RelationProcessorCore, reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buffer.data()),
                                                &length)) {
            for (DWORD offset = 0; offset < length;) {
                const auto* info = reinterpret_cast<const SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX*>(buffer.data() + offset);
                if (info->Relationship == RelationProcessorCore)
                    ++n;
                if (info->Size == 0)
                    break;
                offset += info->Size;
            }
        }
#elif defined(Q_OS_MACOS)
        int value = 0;
        size_t size = sizeof(value);
        if (sysctlbyname("hw.physicalcpu", &value, &size, nullptr, 0) == 0)
            n = value;
#else
        // Linux: verschiedene Paare (physical id, core id)
        QFile info(QStringLiteral("/proc/cpuinfo"));
        if (info.open(QIODevice::ReadOnly)) {
            std::set<std::pair<int, int>> seen;
            int physical = 0;
            for (const QByteArray& line : info.readAll().split('\n')) {
                if (line.startsWith("physical id"))
                    physical = line.mid(line.indexOf(':') + 1).trimmed().toInt();
                else if (line.startsWith("core id"))
                    seen.insert({physical, line.mid(line.indexOf(':') + 1).trimmed().toInt()});
            }
            n = int(seen.size());
        }
#endif
        const int logical = std::max(1, QThread::idealThreadCount());
        return n > 0 && n <= logical ? n : 0;
    }();
    return cores;
}

// --- Grafikkarten -------------------------------------------------------------------------------------------------

// Bibliothek einer Erweiterung (WebGPU, CUDA): neben ONNX Runtime bzw. dem Programm, oder aus der Umgebungsvariablen
QString pluginFile(const Runtime& r, aidevice::Provider provider)
{
    const char* variable = provider == aidevice::Provider::Cuda ? "VEK_ORT_CUDA" : "VEK_ORT_WEBGPU";
    if (const QString env = qEnvironmentVariable(variable); !env.isEmpty())
        return QFileInfo(env).isFile() ? QFileInfo(env).absoluteFilePath() : QString();
#if defined(Q_OS_WIN)
    const QString name = provider == aidevice::Provider::Cuda ? QStringLiteral("onnxruntime_providers_cuda.dll")
                                                              : QStringLiteral("onnxruntime_providers_webgpu.dll");
#elif defined(Q_OS_MACOS)
    const QString name = QStringLiteral("libonnxruntime_providers_webgpu.dylib");
#else
    const QString name = provider == aidevice::Provider::Cuda ? QStringLiteral("libonnxruntime_providers_cuda.so")
                                                              : QStringLiteral("libonnxruntime_providers_webgpu.so");
#endif
    const QString appDir = QCoreApplication::applicationDirPath();
    QStringList folders;
    if (!r.directory.isEmpty())
        folders << r.directory;
    folders << appDir << appDir + QStringLiteral("/../lib") << appDir + QStringLiteral("/../lib/tangenta")
            << appDir + QStringLiteral("/../Frameworks");
    for (const QString& folder : std::as_const(folders))
        if (const QFileInfo file(folder + QLatin1Char('/') + name); file.isFile())
            return file.absoluteFilePath();
    return {};
}

#if !defined(_WIN32) && !defined(Q_OS_MACOS)
// Karte mit Vulkan-Treiber (Linux): WebGPU rechnet über Vulkan. ONNX Runtime kennt die Karten nur aus /sys; ob ein Treiber
// da ist und wie viel Speicher die Karte hat, sagt Vulkan. Software-Vulkan (llvmpipe) hat den Typ CPU.
struct VulkanDevice {
    QString name;
    quint32 vendorId = 0;
    quint32 deviceId = 0;
    bool cpu = false;
    bool discrete = false;
    qint64 memoryMB = 0;
};

QList<VulkanDevice> vulkanDevices()
{
    QList<VulkanDevice> out;
    static QLibrary library(QStringLiteral("vulkan"), 1);
    if (!library.load())
        return out;
    auto getProc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(library.resolve("vkGetInstanceProcAddr"));
    if (!getProc)
        return out;
    auto create = reinterpret_cast<PFN_vkCreateInstance>(getProc(nullptr, "vkCreateInstance"));
    if (!create)
        return out;
    VkApplicationInfo app{};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pApplicationName = "tangenta";
    app.apiVersion = VK_API_VERSION_1_1;
    VkInstanceCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    info.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    if (create(&info, nullptr, &instance) != VK_SUCCESS)
        return out;
    auto enumerate = reinterpret_cast<PFN_vkEnumeratePhysicalDevices>(getProc(instance, "vkEnumeratePhysicalDevices"));
    auto properties = reinterpret_cast<PFN_vkGetPhysicalDeviceProperties>(getProc(instance, "vkGetPhysicalDeviceProperties"));
    auto memory = reinterpret_cast<PFN_vkGetPhysicalDeviceMemoryProperties>(getProc(instance, "vkGetPhysicalDeviceMemoryProperties"));
    auto destroy = reinterpret_cast<PFN_vkDestroyInstance>(getProc(instance, "vkDestroyInstance"));
    uint32_t count = 0;
    if (enumerate && properties && memory && enumerate(instance, &count, nullptr) == VK_SUCCESS && count > 0) {
        std::vector<VkPhysicalDevice> devices(count);
        enumerate(instance, &count, devices.data());
        for (uint32_t i = 0; i < count; ++i) {
            VkPhysicalDeviceProperties p{};
            properties(devices[i], &p);
            VkPhysicalDeviceMemoryProperties m{};
            memory(devices[i], &m);
            VulkanDevice d;
            d.name = QString::fromUtf8(p.deviceName);
            d.vendorId = p.vendorID;
            d.deviceId = p.deviceID;
            d.cpu = p.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU;
            d.discrete = p.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
            for (uint32_t h = 0; h < m.memoryHeapCount; ++h)
                if (m.memoryHeaps[h].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
                    d.memoryMB = std::max<qint64>(d.memoryMB, qint64(m.memoryHeaps[h].size >> 20));
            out << d;
        }
    }
    if (destroy)
        destroy(instance, nullptr);
    return out;
}
#endif

QString metadata(const OrtApi* api, const OrtKeyValuePairs* kv, const char* key)
{
    if (!kv)
        return {};
    const char* const* keys = nullptr;
    const char* const* values = nullptr;
    size_t n = 0;
    api->GetKeyValuePairs(kv, &keys, &values, &n);
    for (size_t i = 0; i < n; ++i)
        if (qstrcmp(keys[i], key) == 0)
            return QString::fromUtf8(values[i]);
    return {};
}

// Software-Grafik (llvmpipe/lavapipe, SwiftShader, WARP) ist langsamer als der Prozessor selbst: nur für Prüfungen
// (VEK_AI_SOFTWARE_GPU)
bool softwareAdapter(const QString& name, quint32 vendor)
{
    static const QStringList names{QStringLiteral("llvmpipe"), QStringLiteral("lavapipe"), QStringLiteral("swiftshader"),
                                   QStringLiteral("basic render")};
    return vendor == 0x10005 || vendor == 0x1414
           || std::any_of(names.begin(), names.end(), [&](const QString& n) { return name.contains(n, Qt::CaseInsensitive); });
}

void scanDevicesOnce(Runtime& r);

// Erweiterungen laden und die Karten bei ONNX Runtime erfragen (einmal; unter dem Riegel)
void scanDevices(Runtime& r)
{
    if (r.scanned)
        return;
    r.scanned = true;
    scanDevicesOnce(r);
    {
        QMutexLocker lock(&infoMutex());
        info().adapters = r.adapters;
        info().notes = r.notes;
        info().version = r.version;
        info().scanned = true;
    }
    // DirectML fehlt: einmal je Programmlauf melden (das Programm bietet das Laden an), nicht bei «Prozessor»
    static bool told = false;
    if (r.directMlMissing && !told && directMlHandler() && aidevice::preference() != QLatin1String(aidevice::kCpu)) {
        told = true;
        directMlHandler()();
    }
}

void scanDevicesOnce(Runtime& r)
{
    startuptrace::Scope startupTrace("Grafikkarten für KI abfragen");
    if (!r.api || r.apiVersion < kApiVersionDevices || qEnvironmentVariableIsSet("VEK_NO_GPU"))
        return;
    const QList<aidevice::Provider> wanted = aidevice::platformProviders();
    for (aidevice::Provider p : wanted) {
        if (p == aidevice::Provider::DirectML)
            continue; // eingebaut
        const QString file = pluginFile(r, p);
        if (file.isEmpty() || r.registered.contains(p))
            continue;
        r.registered << p; // nach dem Laden von DirectML wird neu gesucht: Erweiterungen nur einmal anmelden
#ifdef _WIN32
        const std::wstring path = QDir::toNativeSeparators(file).toStdWString();
#else
        const std::string path = QFile::encodeName(file).toStdString();
#endif
        const QByteArray name = aidevice::providerName(p).toLatin1().toLower();
        QString error;
        if (failed(r.api->RegisterExecutionProviderLibrary(r.env, name.constData(), path.c_str()), &error))
            r.notes << QStringLiteral("%1: %2").arg(aidevice::providerName(p), error.section(QLatin1Char('\n'), 0, 0));
    }
    // DirectML aus System32 (Windows 10/11: Fassung 1.8) ist für ONNX Runtime 1.24 zu alt (Resize scheitert); nur mit der
    // DirectML.dll neben onnxruntime.dll (Setup, MSI) bzw. der von TANGENTA geladenen (runtime())
    const bool directMl = !r.directMl.isEmpty();
    r.directMlMissing = false;
    const OrtEpDevice* const* list = nullptr;
    size_t count = 0;
    QString error;
    if (failed(r.api->GetEpDevices(r.env, &list, &count), &error)) {
        r.notes << error;
        return;
    }
    const bool software = qEnvironmentVariableIsSet("VEK_AI_SOFTWARE_GPU");
    QHash<QString, int> byIdentity;
    for (size_t i = 0; i < count; ++i) {
        const QString ep = QString::fromUtf8(r.api->EpDevice_EpName(list[i]));
        aidevice::Provider provider;
        if (ep == QLatin1String("DmlExecutionProvider"))
            provider = aidevice::Provider::DirectML;
        else if (ep == QLatin1String("WebGpuExecutionProvider"))
            provider = aidevice::Provider::WebGpu;
        else if (ep.contains(QLatin1String("cuda"), Qt::CaseInsensitive))
            provider = aidevice::Provider::Cuda;
        else
            continue;
        if (!wanted.contains(provider))
            continue;
        const OrtHardwareDevice* hw = r.api->EpDevice_Device(list[i]);
        if (!hw || r.api->HardwareDevice_Type(hw) == OrtHardwareDeviceType_NPU)
            continue;
        if (provider == aidevice::Provider::DirectML && !directMl) {
            // ONNX Runtime kann DirectML und eine Grafikkarte ist da, nur die DLL fehlt (nicht im Paket)
            if (r.api->HardwareDevice_Type(hw) == OrtHardwareDeviceType_GPU)
                r.directMlMissing = true;
            continue;
        }
        const OrtKeyValuePairs* meta = r.api->HardwareDevice_Metadata(hw);
        aidevice::Adapter a;
        a.vendorId = r.api->HardwareDevice_VendorId(hw);
        a.deviceId = r.api->HardwareDevice_DeviceId(hw);
        a.name = metadata(r.api, meta, "Description");
        if (a.name.isEmpty())
            a.name = QString::fromUtf8(r.api->HardwareDevice_Vendor(hw)).trimmed();
        if ((r.api->HardwareDevice_Type(hw) == OrtHardwareDeviceType_CPU || softwareAdapter(a.name, a.vendorId)) && !software)
            continue;
        a.memoryMB = metadata(r.api, meta, "DxgiVideoMemory").section(QLatin1Char(' '), 0, 0).toLongLong();
        if (const QString d = metadata(r.api, meta, "Discrete"); !d.isEmpty())
            a.discrete = d == QLatin1String("1");
        else // ohne Angabe: Intel ausser Arc (0x56xx, 0xe2xx) sitzt im Prozessor
            a.discrete = a.vendorId != 0x8086 || (a.deviceId & 0xff00) == 0x5600 || (a.deviceId & 0xff00) == 0xe200;
#if !defined(_WIN32) && !defined(Q_OS_MACOS)
        // Linux: nur Karten mit Vulkan-Treiber (sonst nähme WebGPU llvmpipe, langsamer als der Prozessor); Name, Speicher und
        // Art von Vulkan. Software-Vulkan nur mit VEK_AI_SOFTWARE_GPU (Prüfungen ohne Grafikkarte)
        {
            static const QList<VulkanDevice> vulkan = vulkanDevices();
            const VulkanDevice* match = nullptr;
            for (const VulkanDevice& v : vulkan)
                if (!v.cpu && v.vendorId == a.vendorId && (v.deviceId == a.deviceId || a.deviceId == 0))
                    match = &v;
            if (!match && software)
                for (const VulkanDevice& v : vulkan)
                    if (v.cpu)
                        match = &v;
            if (!match && provider == aidevice::Provider::WebGpu) {
                r.notes << QStringLiteral("%1 (%2): kein Vulkan-Treiber").arg(a.name, aidevice::providerName(provider));
                continue;
            }
            if (match) {
                a.name = match->name;
                a.memoryMB = match->memoryMB;
                a.discrete = match->discrete || match->cpu;
            }
        }
#endif
        bool numbered = false;
        const int dxgi = metadata(r.api, meta, "DxgiAdapterNumber").toInt(&numbered);
        // dieselbe Karte über mehrere Rechenwege: gleiche LUID (Windows) bzw. gleiche Kennung und gleicher Name
        const QString luid = metadata(r.api, meta, "LUID");
        const QString identity = !luid.isEmpty() ? luid : QStringLiteral("%1:%2:%3").arg(a.vendorId).arg(a.deviceId).arg(a.name);
        int at = byIdentity.value(identity, -1);
        if (at < 0) {
            a.index = numbered ? dxgi : int(r.adapters.size());
            at = int(r.adapters.size());
            byIdentity.insert(identity, at);
            r.adapters << a;
        }
        aidevice::Adapter& target = r.adapters[at];
        if (!target.providers.contains(provider))
            target.providers << provider;
        if (target.memoryMB <= 0)
            target.memoryMB = a.memoryMB;
        r.devices.insert(aidevice::attemptKey(r.adapters, aidevice::Attempt{provider, at}), list[i]);
    }
    // Karten nach ihrer Nummer (Windows: DXGI, die erste ist die Hauptkarte); Rechenwege je Karte in der Reihenfolge des
    // Systems (der schnellste zuerst). Die Kennungen in r.devices hängen an der Nummer, nicht an der Stelle in der Liste
    std::stable_sort(r.adapters.begin(), r.adapters.end(), [](const aidevice::Adapter& x, const aidevice::Adapter& y) { return x.index < y.index; });
    for (aidevice::Adapter& a : r.adapters)
        std::sort(a.providers.begin(), a.providers.end(),
                  [&wanted](aidevice::Provider x, aidevice::Provider y) { return wanted.indexOf(x) < wanted.indexOf(y); });
}

// --- Sitzungen ----------------------------------------------------------------------------------------------------

// Geladenes Modell auf einem Rechenweg
struct Loaded {
    OrtSession* session = nullptr;
    aidevice::Attempt attempt;
    QString key;   // attemptKey
    QString label; // attemptLabel
    QString group; // Modelle, die zusammen rechnen (Model::group, sonst die Datei)
};

QHash<QString, Loaded>& sessions()
{
    static QHash<QString, Loaded> loaded;
    return loaded;
}

SimulatedFailure& simulated()
{
    static SimulatedFailure f = SimulatedFailure::None;
    return f;
}

// Sitzungen verwerfen, wenn die Einstellung «Grafikkarte für KI-Modelle» geändert wurde (auch über VEK_AI_DEVICE)
void dropStaleSessions(Runtime& r)
{
    static int seen = -1;
    static QString seenPreference;
    const int now = aidevice::generation();
    const QString preference = aidevice::preference();
    if (seen == now && seenPreference == preference)
        return;
    seen = now;
    seenPreference = preference;
    for (Loaded& l : sessions())
        if (l.session)
            r.api->ReleaseSession(l.session);
    sessions().clear();
    QMutexLocker lock(&infoMutex());
    info().used.clear();
    info().generation = now;
    info().preference = preference;
}

// Bedürfnisse des Modells; VEK_AI_IGNORE_NEEDS (Messungen): jedes Modell auf jeder Karte
aidevice::Needs needsOf(const Model& model)
{
    if (qEnvironmentVariableIsSet("VEK_AI_IGNORE_NEEDS"))
        return aidevice::Needs{true, 0, true};
    return model.needs;
}

QList<aidevice::Attempt> attemptsFor(Runtime& r, const Model& model)
{
    // nur Prozessor: die Erweiterungen gar nicht erst laden
    if (!needsOf(model).gpu || aidevice::preference() == QLatin1String(aidevice::kCpu))
        return {aidevice::Attempt{}};
    scanDevices(r);
    return aidevice::plan(r.adapters, aidevice::preference(), needsOf(model), [&](const aidevice::Attempt& a) {
        return aidevice::hasFailed(model.file, aidevice::attemptKey(r.adapters, a), r.version);
    });
}

// Kurzer Grund für die Statusleiste
QString reason(const QString& error)
{
    static const QStringList memory{QStringLiteral("8007000E"), QStringLiteral("out of memory"), QStringLiteral("not enough memory"),
                                    QStringLiteral("nicht genügend Speicher"), QStringLiteral("nicht gen"), QStringLiteral("OutOfMemory"),
                                    QStringLiteral("887A0005")};
    if (std::any_of(memory.begin(), memory.end(), [&](const QString& m) { return error.contains(m, Qt::CaseInsensitive); }))
        return QCoreApplication::translate("vek::matting", "zu wenig Grafikspeicher");
    return QCoreApplication::translate("vek::matting", "Fehler der Grafikkarte");
}

// Versuch gescheitert: merken (auch über das Programmende hinaus) und nicht mehr nehmen
void rememberFailure(Runtime& r, const Model& model, const Loaded& l, const QString& error)
{
    qWarning("KI-Modell %s auf %s gescheitert: %s", qUtf8Printable(model.file), qUtf8Printable(l.label), qUtf8Printable(error));
    aidevice::markFailed(model.file, l.key, r.version, error);
}

OrtSessionOptions* sessionOptions(Runtime& r, const aidevice::Attempt& attempt, bool perCore, QString* error)
{
    OrtSessionOptions* options = nullptr;
    if (failed(r.api->CreateSessionOptions(&options), error))
        return nullptr;
    // VEK_ONNX_THREADS: Zahl der Rechenfäden (Messungen); sonst alle bzw. einer je Kern
    int threads = qEnvironmentVariableIntValue("VEK_ONNX_THREADS");
    if (threads <= 0)
        threads = perCore && physicalCores() > 0 ? physicalCores() : std::max(1, QThread::idealThreadCount());
    r.api->SetIntraOpNumThreads(options, threads);
    if (perCore) {
        // Hochrechnen: ohne Vorratsspeicher, sonst hielte ONNX nach einem Foto über einen Gigabyte bis zum Programmende
        if (OrtStatus* st = r.api->DisableCpuMemArena(options))
            r.api->ReleaseStatus(st);
        if (OrtStatus* st = r.api->DisableMemPattern(options))
            r.api->ReleaseStatus(st);
    }
    r.api->SetSessionGraphOptimizationLevel(options, ORT_ENABLE_ALL);
    bool bad = false;
    const aidevice::Adapter* adapter = attempt.adapter >= 0 && attempt.adapter < r.adapters.size() ? &r.adapters[attempt.adapter] : nullptr;
    switch (attempt.provider) {
    case aidevice::Provider::Cpu: break;
    case aidevice::Provider::DirectML: {
        // DirectML verlangt: kein Speichermuster, der Reihe nach
        if (OrtStatus* st = r.api->DisableMemPattern(options))
            r.api->ReleaseStatus(st);
        r.api->SetSessionExecutionMode(options, ORT_SEQUENTIAL);
        const void* dml = nullptr;
        bad = failed(r.api->GetExecutionProviderApi("DML", r.apiVersion, &dml), error) || !dml || !adapter
              || failed(static_cast<const DmlApi*>(dml)->appendExecutionProvider(options, adapter->index), error);
        break;
    }
    case aidevice::Provider::WebGpu:
    case aidevice::Provider::Cuda: {
        const OrtEpDevice* device = r.devices.value(aidevice::attemptKey(r.adapters, attempt));
        std::vector<const char*> keys, values;
        QByteArray index;
#ifdef _WIN32
        // WebGPU nimmt sonst die erste Karte; die Nummer ist dieselbe wie bei DXGI (gemessen 14.12.2026)
        if (attempt.provider == aidevice::Provider::WebGpu && adapter) {
            index = QByteArray::number(adapter->index);
            keys.push_back("adapterIndex");
            values.push_back(index.constData());
        }
#endif
        bad = !device || failed(r.api->SessionOptionsAppendExecutionProvider_V2(options, r.env, &device, 1, keys.data(), values.data(), keys.size()),
                                error);
        break;
    }
    }
    if (bad) {
        if (error && error->isEmpty())
            *error = QStringLiteral("Rechenweg nicht verfügbar");
        r.api->ReleaseSessionOptions(options);
        return nullptr;
    }
    return options;
}

// Grafikspeicher: eine geladene Sitzung hält auf der Karte ihren Speicher für Gewichte und Zwischenergebnisse bis zum
// Freigeben. Auf Karten unter 8 GB (Quadro P620 mit 2 GB: x4plus nach Line-Art, Tiefe und AdaIN fünfmal langsamer, weil
// Windows auslagert) bleibt darum nur eine Gruppe von Modellen zugleich auf der Karte; die übrigen werden freigegeben und bei
// Bedarf neu geladen (Sekunden statt Minuten).
void releaseOtherGpuSessions(Runtime& r, const QString& group, const aidevice::Attempt& attempt)
{
    const aidevice::Adapter* adapter = attempt.adapter >= 0 && attempt.adapter < r.adapters.size() ? &r.adapters[attempt.adapter] : nullptr;
    if (!adapter || adapter->memoryMB >= 8192)
        return;
    for (auto it = sessions().begin(); it != sessions().end();) {
        if (it->attempt.provider != aidevice::Provider::Cpu && it->group != group) {
            r.api->ReleaseSession(it->session);
            {
                QMutexLocker lock(&infoMutex());
                info().used.remove(it.key());
            }
            it = sessions().erase(it);
        } else {
            ++it;
        }
    }
}

// Sitzung für ein Modell (das Laden dauert, sie bleibt bis zum Programmende oder bis die Einstellung wechselt).
// Rechenwege der Reihe nach (aidevice::plan); scheitert das Laden auf der Karte, kommt der nächste. perCore: ein Faden je
// Rechenkern statt je logischem Prozessor (schneller für grosse Faltungsnetze). failedOn: Karte, die zuvor scheiterte
// (für die Meldung)
Loaded* session(const Model& model, bool perCore, QString* error, QString* failedOn = nullptr, QString* failedWhy = nullptr)
{
    Runtime& r = runtime();
    dropStaleSessions(r);
    const QString path = modelPath(model);
    if (auto it = sessions().find(path); it != sessions().end())
        return &it.value();
#ifdef _WIN32
    const std::wstring file = QDir::toNativeSeparators(path).toStdWString();
#else
    const std::string file = QFile::encodeName(path).toStdString();
#endif
    const QString group = model.group.isEmpty() ? model.file : model.group;
    for (const aidevice::Attempt& attempt : attemptsFor(r, model)) {
        Loaded l;
        l.attempt = attempt;
        l.key = aidevice::attemptKey(r.adapters, attempt);
        l.label = aidevice::attemptLabel(r.adapters, attempt);
        l.group = group;
        if (attempt.provider != aidevice::Provider::Cpu)
            releaseOtherGpuSessions(r, group, attempt);
        QString why;
        OrtSessionOptions* options = sessionOptions(r, attempt, perCore, &why);
        bool bad = !options;
        if (options) {
            if (attempt.provider != aidevice::Provider::Cpu && simulated() == SimulatedFailure::Session) {
                why = QStringLiteral("Prüfung: Laden auf der Grafikkarte vorgetäuscht gescheitert");
                bad = true;
            } else {
                bad = failed(r.api->CreateSession(r.env, file.c_str(), options, &l.session), &why);
            }
            r.api->ReleaseSessionOptions(options);
        }
        if (!bad) {
            if (failedOn && !failedOn->isEmpty()) {
                aidevice::notice(attempt.provider == aidevice::Provider::Cpu
                                     ? QCoreApplication::translate("vek::matting", "KI-Modell «%1» rechnet auf dem Prozessor: %2 hat es nicht geschafft (%3).")
                                           .arg(model.name, *failedOn, failedWhy ? *failedWhy : QString())
                                     : QCoreApplication::translate("vek::matting", "KI-Modell «%1» rechnet über %2: %3 hat es nicht geschafft (%4).")
                                           .arg(model.name, l.label, *failedOn, failedWhy ? *failedWhy : QString()));
                failedOn->clear();
            }
            {
                QMutexLocker lock(&infoMutex());
                info().used.insert(path, attempt);
            }
            return &sessions().insert(path, l).value();
        }
        if (attempt.provider == aidevice::Provider::Cpu) {
            if (error)
                *error = why;
            return nullptr;
        }
        rememberFailure(r, model, l, why);
        if (failedOn && failedOn->isEmpty()) {
            *failedOn = l.label;
            if (failedWhy)
                *failedWhy = reason(why);
        }
    }
    if (error && error->isEmpty())
        *error = QStringLiteral("Keine Sitzung");
    return nullptr;
}

// Ein Lauf auf einer Sitzung: eine Eingabe (float) -> erste Ausgabe mit Form
bool runOnce(Runtime& r, OrtSession* s, const float* input, const std::vector<int64_t>& shape, std::vector<float>& output,
             std::vector<int64_t>& outShape, QString* error)
{
    OrtAllocator* allocator = nullptr;
    if (failed(r.api->GetAllocatorWithDefaultOptions(&allocator), error))
        return false;
    char* inName = nullptr;
    char* outName = nullptr;
    if (failed(r.api->SessionGetInputName(s, 0, allocator, &inName), error))
        return false;
    if (failed(r.api->SessionGetOutputName(s, 0, allocator, &outName), error)) {
        r.api->AllocatorFree(allocator, inName);
        return false;
    }
    auto freeNames = qScopeGuard([&] {
        r.api->AllocatorFree(allocator, inName);
        r.api->AllocatorFree(allocator, outName);
    });
    OrtMemoryInfo* memory = nullptr;
    if (failed(r.api->CreateCpuMemoryInfo(OrtArenaAllocator, OrtMemTypeDefault, &memory), error))
        return false;
    std::size_t elements = 1;
    for (int64_t d : shape)
        elements *= std::size_t(std::max<int64_t>(1, d));
    OrtValue* in = nullptr;
    // ONNX liest die Eingabe nur; die Schnittstelle will trotzdem einen veränderbaren Zeiger
    const bool badTensor = failed(r.api->CreateTensorWithDataAsOrtValue(memory, const_cast<float*>(input), elements * sizeof(float), shape.data(),
                                                                        shape.size(), ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT, &in), error);
    r.api->ReleaseMemoryInfo(memory);
    if (badTensor)
        return false;
    OrtValue* out = nullptr;
    const char* inNames[] = {inName};
    const char* outNames[] = {outName};
    const bool badRun = failed(r.api->Run(s, nullptr, inNames, &in, 1, outNames, 1, &out), error);
    r.api->ReleaseValue(in);
    if (badRun)
        return false;
    auto releaseOut = qScopeGuard([&] { r.api->ReleaseValue(out); });
    OrtTensorTypeAndShapeInfo* info = nullptr;
    if (failed(r.api->GetTensorTypeAndShape(out, &info), error))
        return false;
    size_t dims = 0;
    r.api->GetDimensionsCount(info, &dims);
    outShape.assign(dims, 0);
    r.api->GetDimensions(info, outShape.data(), dims);
    r.api->ReleaseTensorTypeAndShapeInfo(info);
    float* data = nullptr;
    if (failed(r.api->GetTensorMutableData(out, reinterpret_cast<void**>(&data)), error))
        return false;
    std::size_t n = 1;
    for (int64_t d : outShape)
        n *= std::size_t(std::max<int64_t>(1, d));
    output.assign(data, data + n);
    return true;
}

// Ein Lauf eines Modells (unter dem Riegel). Scheitert er auf der Grafikkarte (Speicher, Treiber, fehlende Rechenart),
// rechnet dasselbe auf dem nächsten Rechenweg, zuletzt auf dem Prozessor; das wird je Modell und Karte gemerkt.
bool runModel(const Model& model, bool perCore, const float* input, const std::vector<int64_t>& shape, std::vector<float>& output,
              std::vector<int64_t>& outShape, QString* error)
{
    Runtime& r = runtime();
    if (!r.api) {
        if (error)
            *error = r.error;
        return false;
    }
    QString failedOn, failedWhy;
    for (int attempt = 0; attempt < 8; ++attempt) {
        Loaded* s = session(model, perCore, error, &failedOn, &failedWhy);
        if (!s)
            return false;
        QString why;
        const bool gpu = s->attempt.provider != aidevice::Provider::Cpu;
        if (gpu && simulated() == SimulatedFailure::Run)
            why = QStringLiteral("Prüfung: Rechnen auf der Grafikkarte vorgetäuscht gescheitert");
        else if (runOnce(r, s->session, input, shape, output, outShape, &why))
            return true;
        if (!gpu) {
            if (error)
                *error = why;
            return false;
        }
        // Karte gescheitert: merken, Sitzung weg, nächster Rechenweg
        rememberFailure(r, model, *s, why);
        if (failedOn.isEmpty()) {
            failedOn = s->label;
            failedWhy = reason(why);
        }
        r.api->ReleaseSession(s->session);
        sessions().remove(modelPath(model));
        QMutexLocker lock(&infoMutex());
        info().used.remove(modelPath(model));
    }
    return false;
}

} // namespace

namespace {

// Karten einmal suchen (unter dem grossen Riegel), danach nur noch aus Info
void ensureScanned()
{
    {
        QMutexLocker lock(&infoMutex());
        if (info().scanned)
            return;
    }
    QMutexLocker lock(&mutex());
    Runtime& r = runtime();
    scanDevices(r);
    if (!r.api) { // ohne ONNX Runtime gibt es nichts zu suchen
        QMutexLocker infoLock(&infoMutex());
        info().scanned = true;
    }
}

} // namespace

QList<aidevice::Adapter> adapters()
{
    ensureScanned();
    QMutexLocker lock(&infoMutex());
    return info().adapters;
}

QStringList deviceNotes()
{
    ensureScanned();
    QMutexLocker lock(&infoMutex());
    return info().notes;
}

DeviceUse deviceFor(const Model& model)
{
    DeviceUse use;
    use.label = aidevice::providerName(aidevice::Provider::Cpu);
    if (!needsOf(model).gpu || aidevice::preference() == QLatin1String(aidevice::kCpu))
        return use;
    ensureScanned();
    QMutexLocker lock(&infoMutex());
    const Info& i = info();
    if (i.version.isEmpty())
        return use;
    aidevice::Attempt attempt;
    const QString path = modelPath(model);
    if (i.generation == aidevice::generation() && i.preference == aidevice::preference() && i.used.contains(path))
        attempt = i.used.value(path);
    else
        attempt = aidevice::plan(i.adapters, aidevice::preference(), needsOf(model), [&](const aidevice::Attempt& a) {
                      return aidevice::hasFailed(model.file, aidevice::attemptKey(i.adapters, a), i.version);
                  }).value(0);
    use.provider = attempt.provider;
    use.key = aidevice::attemptKey(i.adapters, attempt);
    use.label = aidevice::attemptLabel(i.adapters, attempt);
    if (attempt.provider != aidevice::Provider::Cpu && attempt.adapter >= 0 && attempt.adapter < i.adapters.size()) {
        use.memoryMB = i.adapters[attempt.adapter].memoryMB;
        use.discrete = i.adapters[attempt.adapter].discrete;
    }
    return use;
}

void simulateGpuFailure(SimulatedFailure failure)
{
    QMutexLocker lock(&mutex());
    simulated() = failure;
}

QStringList loadedModels()
{
    QMutexLocker lock(&mutex());
    QStringList out;
    for (auto it = sessions().cbegin(); it != sessions().cend(); ++it)
        out << QFileInfo(it.key()).fileName() + QLatin1Char('@') + it->key;
    out.sort();
    return out;
}

QString directMlDirectory()
{
    if (const QString env = qEnvironmentVariable("VEK_DIRECTML_DIR"); !env.isEmpty())
        return env;
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + QStringLiteral("/directml");
}

bool directMlActive()
{
    QMutexLocker lock(&mutex());
    return !runtime().directMl.isEmpty();
}

bool directMlMissing()
{
    QMutexLocker lock(&mutex());
    return runtime().directMlMissing;
}

void setDirectMlMissingHandler(std::function<void()> handler)
{
    QMutexLocker lock(&mutex());
    directMlHandler() = std::move(handler);
}

bool activateDirectMl(QString* error)
{
#ifdef _WIN32
    QMutexLocker lock(&mutex());
    Runtime& r = runtime();
    if (!r.directMl.isEmpty())
        return true;
    if (GetModuleHandleW(L"DirectML.dll")) {
        if (error)
            *error = QCoreApplication::translate("vek::matting", "DirectML wird ab dem nächsten Start von TANGENTA verwendet.");
        return false;
    }
    r.directMl = preloadDirectMl();
    if (r.directMl.isEmpty()) {
        if (error)
            *error = QCoreApplication::translate("vek::matting", "DirectML.dll fehlt oder ist beschädigt.");
        return false;
    }
    // Karten neu suchen (jetzt mit DirectML), geladene Modelle neu laden
    if (r.api)
        for (Loaded& l : sessions())
            if (l.session)
                r.api->ReleaseSession(l.session);
    sessions().clear();
    r.scanned = false;
    r.directMlMissing = false;
    r.adapters.clear();
    r.devices.clear();
    r.notes.clear();
    QMutexLocker infoLock(&infoMutex());
    info().scanned = false;
    info().used.clear();
    return true;
#else
    if (error)
        *error = QStringLiteral("DirectML gibt es nur unter Windows");
    return false;
#endif
}

void releaseSessions()
{
    QMutexLocker lock(&mutex());
    Runtime& r = runtime();
    if (!r.api)
        return;
    for (Loaded& l : sessions())
        if (l.session)
            r.api->ReleaseSession(l.session);
    sessions().clear();
    QMutexLocker infoLock(&infoMutex());
    info().used.clear();
}

// Was die Modelle von der Grafikkarte brauchen: gemessen 14.12.2026 auf einer Quadro P620 (2 GB, davon ~0,8 GB frei)
// und einer UHD Graphics 630 im Core i7-10700 (docs/architecture.md, «AI on the graphics card»)
const Model& defaultModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx");
        x.name = QStringLiteral("BiRefNet (general, Swin-T)");
        x.url = QStringLiteral("https://github.com/danielgatis/rembg/releases/download/v0.0.0/BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx");
        x.sha256 = QByteArrayLiteral("5600024376f572a557870a5eb0afb1e5961636bef4e1e22132025467d0f03333");
        x.bytes = 224005088;
        x.license = QStringLiteral("MIT");
        // 1024 x 1024 mit Swin-T: auf 2 GB zu wenig Speicher, auf der Grafik im Prozessor zwei Minuten Laden und dann ein
        // Treiberfehler. Erst ab 4 GB eigenem Grafikspeicher
        x.needs.minMemoryMB = 4096;
        return x;
    }();
    return m;
}

const Model& lineArtModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("informative-drawings-lineart.onnx");
        x.name = QStringLiteral("Informative Drawings (Line-Art)");
        x.url = QStringLiteral("https://huggingface.co/rocca/informative-drawings-line-art-onnx/resolve/main/model.onnx");
        x.sha256 = QByteArrayLiteral("1fef40b8f7126d827e30fbebccf95ae9b0b391795df926bf9366a821bad4f498");
        x.bytes = 17193338;
        x.license = QStringLiteral("MIT");
        x.size = 0; // beliebige Grösse (Achterschritte)
        x.sigmoid = false;
        // auf 2 GB nicht schneller als der Prozessor (grosse Merkmalsbilder): erst ab 4 GB
        x.needs.minMemoryMB = 4096;
        return x;
    }();
    return m;
}

const Model& sketchModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("informative-drawings-opensketch.onnx");
        x.name = QStringLiteral("Informative Drawings (OpenSketch)");
        x.url = QStringLiteral("https://huggingface.co/backnotprop/informative-drawings-image-to-opensketch-onnx/resolve/main/model.onnx");
        x.sha256 = QByteArrayLiteral("4ed7a5c28aadf8655fbbafe0ed5340be2beab9ad1baa84894bbabeb5d5c9bb4b");
        x.bytes = 17198443;
        x.license = QStringLiteral("MIT");
        x.size = 0;
        x.sigmoid = false;
        x.needs.minMemoryMB = 4096;
        return x;
    }();
    return m;
}

const Model& depthModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("depth-anything-v2-small-q.onnx");
        x.name = QStringLiteral("Depth Anything V2 Small");
        x.url = QStringLiteral("https://huggingface.co/onnx-community/depth-anything-v2-small/resolve/main/onnx/model_quantized.onnx");
        x.sha256 = QByteArrayLiteral("fcf51f1b230362b28690bb9d1809bf0431f29cad20534e3f589bd7285547f20d");
        x.bytes = 27258801;
        x.license = QStringLiteral("Apache-2.0");
        x.size = 518; // kurze Seite, Vielfache von 14
        x.sigmoid = false;
        // quantisiert (8 Bit): auf den Grafikkarten nicht schneller und mit anderen Werten; immer auf dem Prozessor
        x.needs.gpu = false;
        return x;
    }();
    return m;
}

bool depthModelReady()
{
    if (qEnvironmentVariableIsSet("VEK_NO_DRAWING_MODELS"))
        return false;
    return modelPresent(depthModel()) && runtimeAvailable();
}

QImage depthMap(const QImage& image, const Model& model, QString* error)
{
    QMutexLocker lock(&mutex());
    if (image.isNull())
        return {};
    // kurze Seite model.size, beide Seiten Vielfache von 14 (Seitenverhältnis bleibt ungefähr)
    const double k = double(model.size) / std::max(1, std::min(image.width(), image.height()));
    const int w = std::max(14, int(std::lround(image.width() * k / 14.0)) * 14);
    const int h = std::max(14, int(std::lround(image.height() * k / 14.0)) * 14);
    const QImage rgb = image.convertToFormat(QImage::Format_RGB888).scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    std::vector<float> input(std::size_t(3) * w * h);
    for (int y = 0; y < h; ++y) {
        const uchar* line = rgb.constScanLine(y);
        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 3; ++c)
                input[std::size_t(c) * w * h + std::size_t(y) * w + x] = (line[x * 3 + c] / 255.0f - model.mean[c]) / model.std[c];
    }
    std::vector<float> values;
    std::vector<int64_t> d;
    if (!runModel(model, false, input.data(), {1, 3, h, w}, values, d, error))
        return {};
    if (d.size() < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[d.size() - 2]), ow = int(d[d.size() - 1]);
    values.resize(std::size_t(oh) * ow);
    // relative inverse Tiefe (gross = nah) auf 0..255; die äussersten 1 % gekappt
    std::vector<float> sorted = values;
    auto pick = [&sorted](double f) {
        auto it = sorted.begin() + std::ptrdiff_t(f * double(sorted.size() - 1));
        std::nth_element(sorted.begin(), it, sorted.end());
        return *it;
    };
    const float lo = pick(0.01), hi = pick(0.99);
    QImage near(ow, oh, QImage::Format_Grayscale8);
    for (int y = 0; y < oh; ++y) {
        uchar* line = near.scanLine(y);
        for (int x = 0; x < ow; ++x)
            line[x] = uchar(std::clamp(int(std::lround((values[std::size_t(y) * ow + x] - lo) / std::max(1e-6f, hi - lo) * 255.f)), 0, 255));
    }
    return near.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

const Model& styleEncoderModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("adain-encoder.onnx");
        x.name = QStringLiteral("AdaIN Encoder (VGG-19 bis relu4_1)");
        x.group = QStringLiteral("adain");
        x.sha256 = QByteArrayLiteral("10d2fc0194446dd61e33f05621d052e24b77c0cd93a6afd9006da5fb00de3aca");
        x.bytes = 14040039;
        x.license = QStringLiteral("MIT");
        x.size = 0;
        x.sigmoid = false;
        return x; // P620: doppelt so schnell wie der Prozessor; im Prozessor kaum schneller, aber 13 s Anlauf
    }();
    return m;
}

const Model& styleDecoderModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("adain-decoder.onnx");
        x.name = QStringLiteral("AdaIN Decoder");
        x.group = QStringLiteral("adain");
        x.sha256 = QByteArrayLiteral("65b35b26985ceed5e7706bd0860a3daf9bcfbb66ca91c0495a8cea217df70dc9");
        x.bytes = 14038065;
        x.license = QStringLiteral("MIT");
        x.size = 0;
        x.sigmoid = false;
        return x;
    }();
    return m;
}

bool styleTransferReady()
{
    if (qEnvironmentVariableIsSet("VEK_NO_STYLE_TRANSFER"))
        return false;
    return modelPresent(styleEncoderModel()) && modelPresent(styleDecoderModel()) && runtimeAvailable();
}

QImage styleTransfer(const QImage& content, const QImage& style, double alpha, int maxSide, QString* error)
{
    QMutexLocker lock(&mutex());
    if (content.isNull() || style.isNull())
        return {};
    // Bild -> NCHW, Seiten in Achterschritten
    auto tensor = [](const QImage& img, int side, int& w, int& h) {
        const double k = double(side) / std::max(img.width(), img.height());
        w = std::max(16, int(std::lround(img.width() * k / 8.0)) * 8);
        h = std::max(16, int(std::lround(img.height() * k / 8.0)) * 8);
        QImage rgb = img.convertToFormat(QImage::Format_ARGB32);
        if (rgb.hasAlphaChannel()) { // durchsichtig = Leinwand
            QImage flat(rgb.size(), QImage::Format_RGB32);
            flat.fill(QColor(235, 228, 214));
            QPainter(&flat).drawImage(0, 0, rgb);
            rgb = flat;
        }
        rgb = rgb.convertToFormat(QImage::Format_RGB888).scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        std::vector<float> t(std::size_t(3) * w * h);
        for (int y = 0; y < h; ++y) {
            const uchar* line = rgb.constScanLine(y);
            for (int x = 0; x < w; ++x)
                for (int c = 0; c < 3; ++c)
                    t[std::size_t(c) * w * h + std::size_t(y) * w + x] = line[x * 3 + c] / 255.f;
        }
        return t;
    };
    int cw = 0, ch = 0, sw = 0, sh = 0;
    std::vector<float> c = tensor(content, std::max(64, maxSide), cw, ch);
    std::vector<float> s = tensor(style, std::min(768, std::max(256, maxSide)), sw, sh);
    std::vector<int64_t> fcShape, fsShape, outShape;
    std::vector<float> fc, fs, out;
    if (!runModel(styleEncoderModel(), false, c.data(), {1, 3, ch, cw}, fc, fcShape, error)
        || !runModel(styleEncoderModel(), false, s.data(), {1, 3, sh, sw}, fs, fsShape, error))
        return {};
    if (fcShape.size() != 4 || fsShape.size() != 4) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    // AdaIN: Mittel und Streuung jedes Merkmalskanals des Inhalts auf die des Stils setzen
    const int channels = int(fcShape[1]);
    const std::size_t nc = std::size_t(fcShape[2] * fcShape[3]), ns = std::size_t(fsShape[2] * fsShape[3]);
    const float a = float(std::clamp(alpha, 0.0, 1.0));
    for (int k = 0; k < channels; ++k) {
        auto stats = [](const float* p, std::size_t n) {
            double sum = 0, sum2 = 0;
            for (std::size_t i = 0; i < n; ++i) {
                sum += p[i];
                sum2 += double(p[i]) * p[i];
            }
            const double mean = sum / n;
            return std::pair<double, double>{mean, std::sqrt(std::max(1e-10, sum2 / n - mean * mean))};
        };
        float* pc = fc.data() + std::size_t(k) * nc;
        const auto [mc, sc] = stats(pc, nc);
        const auto [ms, ss] = stats(fs.data() + std::size_t(k) * ns, ns);
        for (std::size_t i = 0; i < nc; ++i) {
            const float styled = float((pc[i] - mc) / sc * ss + ms);
            pc[i] = a * styled + (1 - a) * pc[i];
        }
    }
    if (!runModel(styleDecoderModel(), false, fc.data(), fcShape, out, outShape, error) || outShape.size() != 4)
        return {};
    const int oh = int(outShape[2]), ow = int(outShape[3]);
    QImage img(ow, oh, QImage::Format_ARGB32);
    for (int y = 0; y < oh; ++y) {
        auto* line = reinterpret_cast<QRgb*>(img.scanLine(y));
        for (int x = 0; x < ow; ++x) {
            auto at = [&](int ch2) {
                return std::clamp(int(std::lround(out[std::size_t(ch2) * ow * oh + std::size_t(y) * ow + x] * 255.f)), 0, 255);
            };
            line[x] = qRgb(at(0), at(1), at(2));
        }
    }
    return img.scaled(content.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

const Model& upscaleModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("RealESRGAN_x4plus.onnx");
        x.name = QStringLiteral("Real-ESRGAN x4plus");
        x.url = QStringLiteral("https://huggingface.co/julienkay/Real-ESRGAN-onnx/resolve/main/onnx/RealESRGAN_x4plus.onnx");
        x.sha256 = QByteArrayLiteral("249541812cd304f157c230e5019e2710c3ae91204e7f5bb292cd792b4a44cd0d");
        x.bytes = 33732421;
        x.license = QStringLiteral("BSD-3-Clause");
        x.size = 0; // beliebige Grösse, Ausgabe vierfach
        x.sigmoid = false;
        // in Kacheln: läuft auf 2 GB und lohnt sich auch auf der Grafik im Prozessor (Rechnen am Stück)
        x.needs.integrated = true;
        return x;
    }();
    return m;
}

const Model& upscaleFastModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("realesr-general-x4v3.onnx");
        x.name = QStringLiteral("Real-ESRGAN General x4v3");
        x.url = QStringLiteral("https://huggingface.co/julienkay/Real-ESRGAN-onnx/resolve/main/onnx/realesr-general-x4v3.onnx");
        x.sha256 = QByteArrayLiteral("2320f29a244ab02758a81283d627d9d86f4f7621da18f3ff51f48ceff4856a8a");
        x.bytes = 2452487;
        x.license = QStringLiteral("BSD-3-Clause");
        x.size = 0;
        x.sigmoid = false;
        x.needs.integrated = true;
        return x;
    }();
    return m;
}

bool runImageModel(const Model& model, const std::vector<float>& input, int width, int height, std::vector<float>& output, int& outWidth,
                   int& outHeight, QString* error)
{
    QMutexLocker lock(&mutex());
    if (width <= 0 || height <= 0 || input.size() < std::size_t(3) * width * height)
        return false;
    std::vector<int64_t> d;
    if (!runModel(model, true, input.data(), {1, 3, height, width}, output, d, error))
        return false;
    if (d.size() != 4 || d[1] != 3) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return false;
    }
    outHeight = int(d[2]);
    outWidth = int(d[3]);
    output.resize(std::size_t(3) * outWidth * outHeight);
    return true;
}

bool drawingModelsReady()
{
    if (qEnvironmentVariableIsSet("VEK_NO_DRAWING_MODELS")) // Tests: Rechnung ohne Modell
        return false;
    return modelPresent(lineArtModel()) && modelPresent(sketchModel()) && runtimeAvailable();
}

QImage lineDrawing(const QImage& image, const Model& model, int maxSide, QString* error)
{
    QMutexLocker lock(&mutex());
    if (image.isNull())
        return {};
    // Rechengrösse: lange Seite maxSide, in Achterschritten (die Kanten wiederholt statt schwarz aufgefüllt). Kleine Bilder
    // (Vorschau) werden hochgerechnet: das Modell sieht dann gleich viel wie beim fertigen Bild
    const double k = std::min(3.0, double(std::max(64, maxSide)) / std::max(image.width(), image.height()));
    const QImage small = image.convertToFormat(QImage::Format_RGB888)
                             .scaled(std::max(8, int(image.width() * k)), std::max(8, int(image.height() * k)), Qt::IgnoreAspectRatio,
                                     Qt::SmoothTransformation);
    const int w = small.width(), h = small.height();
    const int w8 = (w + 7) / 8 * 8, h8 = (h + 7) / 8 * 8;
    std::vector<float> input(std::size_t(3) * w8 * h8);
    for (int y = 0; y < h8; ++y) {
        const uchar* line = small.constScanLine(std::min(y, h - 1));
        for (int x = 0; x < w8; ++x)
            for (int c = 0; c < 3; ++c)
                input[std::size_t(c) * w8 * h8 + std::size_t(y) * w8 + x] = line[std::min(x, w - 1) * 3 + c] / 255.0f;
    }
    std::vector<float> data;
    std::vector<int64_t> d;
    if (!runModel(model, false, input.data(), {1, 3, h8, w8}, data, d, error))
        return {};
    if (d.size() < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[d.size() - 2]), ow = int(d[d.size() - 1]);
    QImage lines(w, h, QImage::Format_Grayscale8);
    for (int y = 0; y < h; ++y) {
        uchar* line = lines.scanLine(y);
        for (int x = 0; x < w; ++x) {
            const float v = (y < oh && x < ow) ? data[std::size_t(y) * ow + x] : 1.f;
            line[x] = uchar(std::clamp(int(std::lround(v * 255.f)), 0, 255));
        }
    }
    return lines.size() == image.size() ? lines : lines.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

QString modelDirectory()
{
    if (const QString env = qEnvironmentVariable("VEK_MATTING_MODEL_DIR"); !env.isEmpty())
        return env;
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + QStringLiteral("/models");
}

QString modelPath(const Model& model)
{
    // mit dem Programm geliefert (Ordner «models» daneben bzw. im Mac-Paket unter Resources) hat Vorrang
    const QString appDir = QCoreApplication::applicationDirPath();
    for (const QString& bundled : {appDir + QStringLiteral("/models/"), appDir + QStringLiteral("/../Resources/models/"),
                                   appDir + QStringLiteral("/../share/tangenta/models/"),
                                   // Modellpakete: Linux tangenta-models, Mac Teil «KI-Modelle» des Installers
                                   QStringLiteral("/usr/share/tangenta/models/"),
                                   QStringLiteral("/Library/Application Support/Tangenta/models/")}) {
        const QFileInfo info(bundled + model.file);
        if (info.isFile() && info.size() == model.bytes)
            return info.absoluteFilePath();
    }
    return modelDirectory() + QLatin1Char('/') + model.file;
}

bool modelPresent(const Model& model)
{
    const QFileInfo info(modelPath(model));
    return info.isFile() && info.size() == model.bytes;
}

bool runtimeAvailable(QString* error)
{
    QMutexLocker lock(&mutex());
    Runtime& r = runtime();
    if (error)
        *error = r.error;
    return r.api != nullptr;
}

QString runtimeVersion()
{
    QMutexLocker lock(&mutex());
    return runtime().version;
}

QImage subjectMask(const QImage& image, const Model& model, QString* error)
{
    QMutexLocker lock(&mutex()); // eine Rechnung zur Zeit; ONNX nutzt dafür alle Kerne
    if (image.isNull())
        return {};
    // Eingabe: size x size, RGB, normalisiert, NCHW
    const int n = model.size;
    const QImage rgb = image.convertToFormat(QImage::Format_RGB888).scaled(n, n, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    std::vector<float> input(std::size_t(3) * n * n);
    for (int y = 0; y < n; ++y) {
        const uchar* line = rgb.constScanLine(y);
        for (int x = 0; x < n; ++x)
            for (int c = 0; c < 3; ++c)
                input[std::size_t(c) * n * n + std::size_t(y) * n + x] = (line[x * 3 + c] / 255.0f - model.mean[c]) / model.std[c];
    }
    // Ausgabe 1x1xHxW
    std::vector<float> v;
    std::vector<int64_t> d;
    if (!runModel(model, false, input.data(), {1, 3, n, n}, v, d, error))
        return {};
    if (d.size() < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[d.size() - 2]);
    const int ow = int(d[d.size() - 1]);
    v.resize(std::size_t(ow) * oh);
    if (model.sigmoid)
        for (float& f : v)
            f = 1.0f / (1.0f + std::exp(-f));
    const auto [lo, hi] = std::minmax_element(v.begin(), v.end());
    const float minV = *lo;
    const float range = std::max(1e-6f, *hi - minV);
    QImage mask(ow, oh, QImage::Format_Grayscale8);
    for (int y = 0; y < oh; ++y) {
        uchar* line = mask.scanLine(y);
        for (int x = 0; x < ow; ++x)
            line[x] = uchar(std::clamp(int(std::lround((v[std::size_t(y) * ow + x] - minV) / range * 255.0f)), 0, 255));
    }
    return mask.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

QImage applyMask(const QImage& image, const QImage& mask, int hardness)
{
    if (image.isNull() || mask.isNull())
        return image;
    const QImage m = (mask.size() == image.size() ? mask : mask.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation))
                         .convertToFormat(QImage::Format_Grayscale8);
    // Kantenhärte: Steigung um die Mitte, 1 (weich wie berechnet) bis 10 (fast hart)
    const double k = 1.0 + std::clamp(hardness, 0, 100) * 0.09;
    uchar table[256];
    for (int i = 0; i < 256; ++i)
        table[i] = uchar(std::clamp(int(std::lround(((i / 255.0 - 0.5) * k + 0.5) * 255.0)), 0, 255));
    if (image.depth() == 64) {
        QImage out = image.convertToFormat(QImage::Format_RGBA64);
        for (int y = 0; y < out.height(); ++y) {
            auto* px = reinterpret_cast<QRgba64*>(out.scanLine(y));
            const uchar* a = m.constScanLine(y);
            for (int x = 0; x < out.width(); ++x)
                px[x].setAlpha(quint16(px[x].alpha() * table[a[x]] / 255));
        }
        return out;
    }
    QImage out = image.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < out.height(); ++y) {
        auto* px = reinterpret_cast<QRgb*>(out.scanLine(y));
        const uchar* a = m.constScanLine(y);
        for (int x = 0; x < out.width(); ++x)
            px[x] = qRgba(qRed(px[x]), qGreen(px[x]), qBlue(px[x]), qAlpha(px[x]) * table[a[x]] / 255);
    }
    return out;
}

} // namespace vek::matting
