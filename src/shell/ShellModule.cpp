// tangenta-thumbs.dll: Kennungen, Klassenfabriken, Anmeldung und das Lesen des Vorschaubilds (thumbnail.png im
// ZIP-Container, WIC) für die Miniaturansicht (ThumbnailProvider.cpp) und das Vorschaufenster (PreviewHandler.cpp).

#include "ShellCommon.h"

#include <shlobj.h>
#include <shlwapi.h>
#include <wincodec.h>

#include <algorithm>
#include <new>
#include <string>

#include "miniz.h"

namespace vekshell {

std::atomic<long> g_objects{0};

namespace {

// Kennungen nur hier und nur als Text wie in der Registry (Setup tools/package-windows.ps1,
// MainWindow::registerThumbnailHandler); die Binärform wird daraus gelesen. Bis 0.94 stand die Miniaturansicht hier
// zusätzlich als Zahlen mit einer abweichenden Ziffer (ACF4 statt AEF4): der Explorer fand die DLL, sie lehnte aber
// jede Anfrage ab, Vorschaubilder fehlten überall. tst_tools::explorerHandlerIds vergleicht alle Stellen.
const wchar_t kThumbnailClsid[] = L"{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}";
const wchar_t kPreviewClsid[] = L"{287008CC-0A45-4405-A75D-5C7042A253BD}";
// Schlüssel unter .vek/.vte\ShellEx (= IID der Schnittstelle), prevhost.exe (64 Bit) als Ersatzprozess
const wchar_t kThumbnailHandlerKey[] = L"{e357fccd-a995-4576-b01f-234630154e96}";
const wchar_t kPreviewHandlerKey[] = L"{8895b1c6-b41f-4c1c-a562-0d564250836f}";
const wchar_t kPrevhostAppId[] = L"{6d2b5079-2f0b-48dd-ab7f-97cec514d30b}";
const wchar_t kThumbnailName[] = L"TANGENTA-Vorschau";
const wchar_t kPreviewName[] = L"TANGENTA-Vorschaufenster";
const wchar_t kPreviewHandlersKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\PreviewHandlers";

CLSID parseClsid(const wchar_t* text)
{
    CLSID id = {};
    CLSIDFromString(text, &id);
    return id;
}
const CLSID& thumbnailClassId()
{
    static const CLSID id = parseClsid(kThumbnailClsid);
    return id;
}
const CLSID& previewClassId()
{
    static const CLSID id = parseClsid(kPreviewClsid);
    return id;
}

const char kEntry[] = "thumbnail.png";
const mz_uint64 kMaxPng = 16u * 1024u * 1024u;

HMODULE g_module = nullptr;
std::atomic<long> g_locks{0};

// miniz liest über das IStream des Explorers (keine ganze Datei in den Speicher: .vek mit Bildern kann gross sein)
size_t readStream(void* opaque, mz_uint64 offset, void* buffer, size_t n)
{
    auto* stream = static_cast<IStream*>(opaque);
    LARGE_INTEGER pos;
    pos.QuadPart = LONGLONG(offset);
    if (FAILED(stream->Seek(pos, STREAM_SEEK_SET, nullptr)))
        return 0;
    size_t total = 0;
    while (total < n) {
        ULONG got = 0;
        const ULONG want = ULONG(std::min<size_t>(n - total, 1u << 20));
        if (FAILED(stream->Read(static_cast<char*>(buffer) + total, want, &got)) || got == 0)
            break;
        total += got;
    }
    return total;
}

// Quelle (beliebiges Format) als vormultipliziertes BGRA in den Speicher
HRESULT copyPixels(IWICImagingFactory* factory, IWICBitmapSource* source, UINT w, UINT h, Pixels* out)
{
    IWICFormatConverter* converter = nullptr;
    HRESULT hr = factory->CreateFormatConverter(&converter);
    if (SUCCEEDED(hr))
        hr = converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) {
        Pixels px;
        px.width = w;
        px.height = h;
        px.bgra.resize(size_t(w) * h * 4);
        hr = converter->CopyPixels(nullptr, w * 4, UINT(px.bgra.size()), px.bgra.data());
        if (SUCCEEDED(hr))
            *out = std::move(px);
    }
    if (converter)
        converter->Release();
    return hr;
}

HRESULT createFactory(IWICImagingFactory** factory)
{
    return CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(factory));
}

} // namespace

HMODULE module()
{
    return g_module;
}

bool readThumbnailPng(IStream* stream, std::vector<unsigned char>* png)
{
    png->clear();
    STATSTG stat = {};
    if (!stream || FAILED(stream->Stat(&stat, STATFLAG_NONAME)))
        return false;
    mz_zip_archive zip = {};
    zip.m_pRead = readStream;
    zip.m_pIO_opaque = stream;
    if (!mz_zip_reader_init(&zip, stat.cbSize.QuadPart, 0))
        return false;
    bool ok = false;
    const int index = mz_zip_reader_locate_file(&zip, kEntry, nullptr, 0);
    mz_zip_archive_file_stat entry = {};
    if (index >= 0 && mz_zip_reader_file_stat(&zip, mz_uint(index), &entry) && entry.m_uncomp_size > 0
        && entry.m_uncomp_size <= kMaxPng) {
        png->resize(size_t(entry.m_uncomp_size));
        ok = mz_zip_reader_extract_to_mem(&zip, mz_uint(index), png->data(), png->size(), 0);
        if (!ok)
            png->clear();
    }
    mz_zip_reader_end(&zip);
    return ok;
}

HRESULT decodePng(const void* data, size_t size, UINT maxSide, Pixels* out)
{
    IWICImagingFactory* factory = nullptr;
    HRESULT hr = createFactory(&factory);
    if (FAILED(hr))
        return hr;
    IWICStream* wicStream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    hr = factory->CreateStream(&wicStream);
    if (SUCCEEDED(hr))
        hr = wicStream->InitializeFromMemory(static_cast<BYTE*>(const_cast<void*>(data)), DWORD(size));
    if (SUCCEEDED(hr))
        hr = factory->CreateDecoderFromStream(wicStream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder);
    if (SUCCEEDED(hr))
        hr = decoder->GetFrame(0, &frame);
    UINT w = 0, h = 0;
    if (SUCCEEDED(hr))
        hr = frame->GetSize(&w, &h);
    if (SUCCEEDED(hr) && (w == 0 || h == 0))
        hr = E_FAIL;
    IWICBitmapSource* source = frame;
    if (SUCCEEDED(hr) && maxSide > 0 && (w > maxSide || h > maxSide)) {
        // längere Seite auf maxSide, Seitenverhältnis bleibt
        const double f = double(maxSide) / double(std::max(w, h));
        const UINT sw = std::max<UINT>(1, UINT(w * f + 0.5)), sh = std::max<UINT>(1, UINT(h * f + 0.5));
        hr = factory->CreateBitmapScaler(&scaler);
        if (SUCCEEDED(hr))
            hr = scaler->Initialize(frame, sw, sh, WICBitmapInterpolationModeFant);
        if (SUCCEEDED(hr)) {
            source = scaler;
            w = sw;
            h = sh;
        }
    }
    if (SUCCEEDED(hr))
        hr = copyPixels(factory, source, w, h, out);
    if (scaler)
        scaler->Release();
    if (frame)
        frame->Release();
    if (decoder)
        decoder->Release();
    if (wicStream)
        wicStream->Release();
    factory->Release();
    return hr;
}

HRESULT scalePixels(const Pixels& in, UINT width, UINT height, Pixels* out)
{
    if (in.empty() || width == 0 || height == 0)
        return E_INVALIDARG;
    if (width == in.width && height == in.height) {
        *out = in;
        return S_OK;
    }
    IWICImagingFactory* factory = nullptr;
    HRESULT hr = createFactory(&factory);
    if (FAILED(hr))
        return hr;
    IWICBitmap* bitmap = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    hr = factory->CreateBitmapFromMemory(in.width, in.height, GUID_WICPixelFormat32bppPBGRA, in.width * 4,
                                         UINT(in.bgra.size()), const_cast<BYTE*>(in.bgra.data()), &bitmap);
    if (SUCCEEDED(hr))
        hr = factory->CreateBitmapScaler(&scaler);
    if (SUCCEEDED(hr)) {
        const bool enlarge = width > in.width || height > in.height;
        // HighQualityCubic (Windows 10 und neuer) fehlt in den MinGW-Kopfdateien
        const auto cubic = static_cast<WICBitmapInterpolationMode>(4);
        hr = scaler->Initialize(bitmap, width, height, enlarge ? cubic : WICBitmapInterpolationModeFant);
        if (FAILED(hr) && enlarge)
            hr = scaler->Initialize(bitmap, width, height, WICBitmapInterpolationModeCubic);
    }
    if (SUCCEEDED(hr))
        hr = copyPixels(factory, scaler, width, height, out);
    if (scaler)
        scaler->Release();
    if (bitmap)
        bitmap->Release();
    factory->Release();
    return hr;
}

namespace {

class ClassFactory final : public IClassFactory {
public:
    using Create = HRESULT (*)(REFIID, void**);
    explicit ClassFactory(Create create) : m_create(create) {}

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override
    {
        if (!ppv)
            return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return 2; }
    IFACEMETHODIMP_(ULONG) Release() override { return 1; }
    IFACEMETHODIMP CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override
    {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        if (outer)
            return CLASS_E_NOAGGREGATION;
        return m_create(riid, ppv);
    }
    IFACEMETHODIMP LockServer(BOOL lock) override
    {
        lock ? ++g_locks : --g_locks;
        return S_OK;
    }

private:
    Create m_create;
};

ClassFactory g_thumbnailFactory(createThumbnailProvider);
ClassFactory g_previewFactory(createPreviewHandler);

bool setValue(HKEY root, const std::wstring& key, const wchar_t* name, const std::wstring& value)
{
    return RegSetKeyValueW(root, key.c_str(), name, REG_SZ, value.c_str(), DWORD((value.size() + 1) * sizeof(wchar_t)))
           == ERROR_SUCCESS;
}

bool registerServer(const std::wstring& classes, const wchar_t* clsid, const wchar_t* name, const wchar_t* path)
{
    const std::wstring key = classes + L"CLSID\\" + clsid;
    return setValue(HKEY_CURRENT_USER, key, nullptr, name)
           && setValue(HKEY_CURRENT_USER, key + L"\\InprocServer32", nullptr, path)
           && setValue(HKEY_CURRENT_USER, key + L"\\InprocServer32", L"ThreadingModel", L"Apartment");
}

} // namespace
} // namespace vekshell

using namespace vekshell;

extern "C" {

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = instance;
        DisableThreadLibraryCalls(instance);
    }
    return TRUE;
}

__declspec(dllexport) HRESULT WINAPI DllGetClassObject(REFCLSID clsid, REFIID riid, void** ppv)
{
    if (clsid == thumbnailClassId())
        return g_thumbnailFactory.QueryInterface(riid, ppv);
    if (clsid == previewClassId())
        return g_previewFactory.QueryInterface(riid, ppv);
    if (ppv)
        *ppv = nullptr;
    return CLASS_E_CLASSNOTAVAILABLE;
}

__declspec(dllexport) HRESULT WINAPI DllCanUnloadNow()
{
    if (g_objects != 0 || g_locks != 0)
        return S_FALSE;
    unregisterPreviewWindowClass();
    return S_OK;
}

// Anmeldung für den eigenen Benutzer (HKCU); das Setup meldet für den ganzen Rechner an (HKLM)
__declspec(dllexport) HRESULT WINAPI DllRegisterServer()
{
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(g_module, path, MAX_PATH))
        return HRESULT_FROM_WIN32(GetLastError());
    const std::wstring classes = L"Software\\Classes\\";
    bool ok = registerServer(classes, kThumbnailClsid, kThumbnailName, path)
              && registerServer(classes, kPreviewClsid, kPreviewName, path);
    // Vorschaufenster: läuft in prevhost.exe (AppID), Name für die Liste der Vorschauprogramme
    const std::wstring previewKey = classes + L"CLSID\\" + kPreviewClsid;
    ok = ok && setValue(HKEY_CURRENT_USER, previewKey, L"DisplayName", kPreviewName)
         && setValue(HKEY_CURRENT_USER, previewKey, L"AppID", kPrevhostAppId)
         && setValue(HKEY_CURRENT_USER, kPreviewHandlersKey, kPreviewClsid, kPreviewName);
    for (const wchar_t* ext : {L".vek", L".vte"}) {
        ok = ok && setValue(HKEY_CURRENT_USER, classes + ext + L"\\ShellEx\\" + kThumbnailHandlerKey, nullptr, kThumbnailClsid)
             && setValue(HKEY_CURRENT_USER, classes + ext + L"\\ShellEx\\" + kPreviewHandlerKey, nullptr, kPreviewClsid);
    }
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok ? S_OK : E_ACCESSDENIED;
}

__declspec(dllexport) HRESULT WINAPI DllUnregisterServer()
{
    const std::wstring classes = L"Software\\Classes\\";
    for (const wchar_t* clsid : {kThumbnailClsid, kPreviewClsid})
        RegDeleteTreeW(HKEY_CURRENT_USER, (classes + L"CLSID\\" + clsid).c_str());
    RegDeleteKeyValueW(HKEY_CURRENT_USER, kPreviewHandlersKey, kPreviewClsid);
    for (const wchar_t* ext : {L".vek", L".vte"})
        for (const wchar_t* handler : {kThumbnailHandlerKey, kPreviewHandlerKey})
            RegDeleteTreeW(HKEY_CURRENT_USER, (classes + ext + L"\\ShellEx\\" + handler).c_str());
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return S_OK;
}

} // extern "C"
