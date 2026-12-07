#include "Matting.h"

#include <QCoreApplication>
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

namespace vek::matting {

namespace {

// Ältere Laufzeiten (Linux-Pakete) reichen: verwendet werden nur Funktionen aus ONNX Runtime 1.16
constexpr uint32_t kApiVersion = 16;

struct Runtime {
    QLibrary library;
    const OrtApiBase* base = nullptr;
    const OrtApi* api = nullptr;
    OrtEnv* env = nullptr;
    QString error;
    QString version;
};

QMutex& mutex()
{
    static QMutex m;
    return m;
}

Runtime& runtime()
{
    static Runtime r;
    static bool tried = false;
    if (tried)
        return r;
    tried = true;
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
        r.api = r.base ? r.base->GetApi(kApiVersion) : nullptr;
        if (!r.api) {
            r.error = QCoreApplication::translate("vek::matting", "ONNX Runtime %1 ist zu alt (mindestens 1.16 nötig).")
                          .arg(QString::fromLatin1(r.base ? r.base->GetVersionString() : "?"));
            r.library.unload();
            continue;
        }
        r.version = QString::fromLatin1(r.base->GetVersionString());
        if (OrtStatus* s = r.api->CreateEnv(ORT_LOGGING_LEVEL_WARNING, "tangenta", &r.env)) {
            r.error = QString::fromUtf8(r.api->GetErrorMessage(s));
            r.api->ReleaseStatus(s);
            r.api = nullptr;
            continue;
        }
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

// Sitzung je Modelldatei (das Laden dauert), bleibt bis zum Programmende
OrtSession* session(const QString& path, QString* error)
{
    static QHash<QString, OrtSession*> loaded;
    if (OrtSession* s = loaded.value(path))
        return s;
    Runtime& r = runtime();
    OrtSessionOptions* options = nullptr;
    if (failed(r.api->CreateSessionOptions(&options), error))
        return nullptr;
    r.api->SetIntraOpNumThreads(options, std::max(1, QThread::idealThreadCount()));
    r.api->SetSessionGraphOptimizationLevel(options, ORT_ENABLE_ALL);
    OrtSession* s = nullptr;
#ifdef _WIN32
    const std::wstring file = QDir::toNativeSeparators(path).toStdWString();
#else
    const std::string file = QFile::encodeName(path).toStdString();
#endif
    const bool bad = failed(r.api->CreateSession(r.env, file.c_str(), options, &s), error);
    r.api->ReleaseSessionOptions(options);
    if (bad)
        return nullptr;
    loaded.insert(path, s);
    return s;
}

} // namespace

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
    Runtime& r = runtime();
    if (!r.api) {
        if (error)
            *error = r.error;
        return {};
    }
    if (image.isNull())
        return {};
    OrtSession* s = session(modelPath(model), error);
    if (!s)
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
    OrtAllocator* allocator = nullptr;
    if (failed(r.api->GetAllocatorWithDefaultOptions(&allocator), error))
        return {};
    char* inName = nullptr;
    char* outName = nullptr;
    if (failed(r.api->SessionGetInputName(s, 0, allocator, &inName), error))
        return {};
    if (failed(r.api->SessionGetOutputName(s, 0, allocator, &outName), error)) {
        r.api->AllocatorFree(allocator, inName);
        return {};
    }
    auto freeNames = qScopeGuard([&] {
        r.api->AllocatorFree(allocator, inName);
        r.api->AllocatorFree(allocator, outName);
    });
    OrtMemoryInfo* memory = nullptr;
    if (failed(r.api->CreateCpuMemoryInfo(OrtArenaAllocator, OrtMemTypeDefault, &memory), error))
        return {};
    const int64_t shape[4] = {1, 3, h, w};
    OrtValue* in = nullptr;
    const bool badTensor = failed(r.api->CreateTensorWithDataAsOrtValue(memory, input.data(), input.size() * sizeof(float), shape, 4,
                                                                        ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT, &in), error);
    r.api->ReleaseMemoryInfo(memory);
    if (badTensor)
        return {};
    OrtValue* out = nullptr;
    const char* inNames[] = {inName};
    const char* outNames[] = {outName};
    const bool badRun = failed(r.api->Run(s, nullptr, inNames, &in, 1, outNames, 1, &out), error);
    r.api->ReleaseValue(in);
    if (badRun)
        return {};
    auto releaseOut = qScopeGuard([&] { r.api->ReleaseValue(out); });
    OrtTensorTypeAndShapeInfo* info = nullptr;
    if (failed(r.api->GetTensorTypeAndShape(out, &info), error))
        return {};
    size_t dims = 0;
    r.api->GetDimensionsCount(info, &dims);
    std::vector<int64_t> d(dims);
    r.api->GetDimensions(info, d.data(), dims);
    r.api->ReleaseTensorTypeAndShapeInfo(info);
    if (dims < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[dims - 2]), ow = int(d[dims - 1]);
    float* data = nullptr;
    if (failed(r.api->GetTensorMutableData(out, reinterpret_cast<void**>(&data)), error))
        return {};
    // relative inverse Tiefe (gross = nah) auf 0..255; die äussersten 1 % gekappt
    std::vector<float> values(data, data + std::size_t(oh) * ow);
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
        x.sha256 = QByteArrayLiteral("10d2fc0194446dd61e33f05621d052e24b77c0cd93a6afd9006da5fb00de3aca");
        x.bytes = 14040039;
        x.license = QStringLiteral("MIT");
        x.size = 0;
        x.sigmoid = false;
        return x;
    }();
    return m;
}

const Model& styleDecoderModel()
{
    static const Model m = [] {
        Model x;
        x.file = QStringLiteral("adain-decoder.onnx");
        x.name = QStringLiteral("AdaIN Decoder");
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
    Runtime& r = runtime();
    if (!r.api) {
        if (error)
            *error = r.error;
        return {};
    }
    if (content.isNull() || style.isNull())
        return {};
    OrtSession* enc = session(modelPath(styleEncoderModel()), error);
    OrtSession* dec = enc ? session(modelPath(styleDecoderModel()), error) : nullptr;
    if (!enc || !dec)
        return {};
    // ein Lauf: Eingabe (NCHW float) -> erste Ausgabe mit Form
    auto run = [&](OrtSession* s, std::vector<float>& input, const std::vector<int64_t>& shape, std::vector<int64_t>& outShape,
                   std::vector<float>& output) {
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
        OrtValue* in = nullptr;
        const bool badTensor = failed(r.api->CreateTensorWithDataAsOrtValue(memory, input.data(), input.size() * sizeof(float), shape.data(),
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
    };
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
    if (!run(enc, c, {1, 3, ch, cw}, fcShape, fc) || !run(enc, s, {1, 3, sh, sw}, fsShape, fs))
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
    if (!run(dec, fc, fcShape, outShape, out) || outShape.size() != 4)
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

bool drawingModelsReady()
{
    if (qEnvironmentVariableIsSet("VEK_NO_DRAWING_MODELS")) // Tests: Rechnung ohne Modell
        return false;
    return modelPresent(lineArtModel()) && modelPresent(sketchModel()) && runtimeAvailable();
}

QImage lineDrawing(const QImage& image, const Model& model, int maxSide, QString* error)
{
    QMutexLocker lock(&mutex());
    Runtime& r = runtime();
    if (!r.api) {
        if (error)
            *error = r.error;
        return {};
    }
    if (image.isNull())
        return {};
    OrtSession* s = session(modelPath(model), error);
    if (!s)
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
    OrtAllocator* allocator = nullptr;
    if (failed(r.api->GetAllocatorWithDefaultOptions(&allocator), error))
        return {};
    char* inName = nullptr;
    char* outName = nullptr;
    if (failed(r.api->SessionGetInputName(s, 0, allocator, &inName), error))
        return {};
    if (failed(r.api->SessionGetOutputName(s, 0, allocator, &outName), error)) {
        r.api->AllocatorFree(allocator, inName);
        return {};
    }
    auto freeNames = qScopeGuard([&] {
        r.api->AllocatorFree(allocator, inName);
        r.api->AllocatorFree(allocator, outName);
    });
    OrtMemoryInfo* memory = nullptr;
    if (failed(r.api->CreateCpuMemoryInfo(OrtArenaAllocator, OrtMemTypeDefault, &memory), error))
        return {};
    const int64_t shape[4] = {1, 3, h8, w8};
    OrtValue* in = nullptr;
    const bool badTensor = failed(r.api->CreateTensorWithDataAsOrtValue(memory, input.data(), input.size() * sizeof(float), shape, 4,
                                                                        ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT, &in), error);
    r.api->ReleaseMemoryInfo(memory);
    if (badTensor)
        return {};
    OrtValue* out = nullptr;
    const char* inNames[] = {inName};
    const char* outNames[] = {outName};
    const bool badRun = failed(r.api->Run(s, nullptr, inNames, &in, 1, outNames, 1, &out), error);
    r.api->ReleaseValue(in);
    if (badRun)
        return {};
    auto releaseOut = qScopeGuard([&] { r.api->ReleaseValue(out); });
    OrtTensorTypeAndShapeInfo* info = nullptr;
    if (failed(r.api->GetTensorTypeAndShape(out, &info), error))
        return {};
    size_t dims = 0;
    r.api->GetDimensionsCount(info, &dims);
    std::vector<int64_t> d(dims);
    r.api->GetDimensions(info, d.data(), dims);
    r.api->ReleaseTensorTypeAndShapeInfo(info);
    if (dims < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[dims - 2]), ow = int(d[dims - 1]);
    float* data = nullptr;
    if (failed(r.api->GetTensorMutableData(out, reinterpret_cast<void**>(&data)), error))
        return {};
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
    Runtime& r = runtime();
    if (!r.api) {
        if (error)
            *error = r.error;
        return {};
    }
    if (image.isNull())
        return {};
    OrtSession* s = session(modelPath(model), error);
    if (!s)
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

    OrtAllocator* allocator = nullptr;
    if (failed(r.api->GetAllocatorWithDefaultOptions(&allocator), error))
        return {};
    char* inName = nullptr;
    char* outName = nullptr;
    if (failed(r.api->SessionGetInputName(s, 0, allocator, &inName), error))
        return {};
    if (failed(r.api->SessionGetOutputName(s, 0, allocator, &outName), error)) {
        r.api->AllocatorFree(allocator, inName);
        return {};
    }
    auto freeNames = qScopeGuard([&] {
        r.api->AllocatorFree(allocator, inName);
        r.api->AllocatorFree(allocator, outName);
    });
    OrtMemoryInfo* memory = nullptr;
    if (failed(r.api->CreateCpuMemoryInfo(OrtArenaAllocator, OrtMemTypeDefault, &memory), error))
        return {};
    const int64_t shape[4] = {1, 3, n, n};
    OrtValue* in = nullptr;
    const bool badTensor = failed(r.api->CreateTensorWithDataAsOrtValue(memory, input.data(), input.size() * sizeof(float), shape, 4,
                                                                        ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT, &in), error);
    r.api->ReleaseMemoryInfo(memory);
    if (badTensor)
        return {};
    OrtValue* out = nullptr;
    const char* inNames[] = {inName};
    const char* outNames[] = {outName};
    const bool badRun = failed(r.api->Run(s, nullptr, inNames, &in, 1, outNames, 1, &out), error);
    r.api->ReleaseValue(in);
    if (badRun)
        return {};
    auto releaseOut = qScopeGuard([&] { r.api->ReleaseValue(out); });

    // Ausgabe 1x1xHxW
    OrtTensorTypeAndShapeInfo* info = nullptr;
    if (failed(r.api->GetTensorTypeAndShape(out, &info), error))
        return {};
    size_t dims = 0;
    r.api->GetDimensionsCount(info, &dims);
    std::vector<int64_t> d(dims);
    r.api->GetDimensions(info, d.data(), dims);
    r.api->ReleaseTensorTypeAndShapeInfo(info);
    if (dims < 2) {
        if (error)
            *error = QStringLiteral("Unerwartete Ausgabe des Modells");
        return {};
    }
    const int oh = int(d[dims - 2]);
    const int ow = int(d[dims - 1]);
    float* data = nullptr;
    if (failed(r.api->GetTensorMutableData(out, reinterpret_cast<void**>(&data)), error))
        return {};
    std::vector<float> v(data, data + std::size_t(ow) * oh);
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
