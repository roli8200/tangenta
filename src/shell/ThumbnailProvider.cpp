// Explorer-Vorschau für TANGENTA-Dateien (.vek, .vte): liest das beim Speichern eingebettete thumbnail.png aus dem
// ZIP-Container und gibt es dem Explorer als Bild. Ohne Qt (läuft im Explorer-Hilfsprozess), nur WIC und miniz.
// Dateien ohne Vorschaubild (älter als 0.96) liefern E_FAIL: der Explorer zeigt dann das Programmsymbol.

#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <thumbcache.h>
#include <wincodec.h>

#include <atomic>
#include <new>
#include <string>
#include <vector>

#include "miniz.h"

namespace {

// {F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}
const CLSID kClsid = {0xf496c6a2, 0x0be3, 0x43a7, {0xac, 0xf4, 0xac, 0x98, 0x47, 0xb9, 0xad, 0x73}};
const wchar_t kClsidText[] = L"{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}";
// IThumbnailProvider; MinGW liefert die Kennung nicht in libuuid
const IID kIidThumbnailProvider = {0xe357fccd, 0xa995, 0x4576, {0xb0, 0x1f, 0x23, 0x46, 0x30, 0x15, 0x4e, 0x96}};
const wchar_t kThumbnailHandlerKey[] = L"{e357fccd-a995-4576-b01f-234630154e96}";
const char kEntry[] = "thumbnail.png";
const mz_uint64 kMaxPng = 16u * 1024u * 1024u;

HMODULE g_module = nullptr;
std::atomic<long> g_objects{0};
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

HRESULT pngToBitmap(const void* data, size_t size, UINT cx, HBITMAP* out)
{
    IWICImagingFactory* factory = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
    if (FAILED(hr))
        return hr;
    IWICStream* wicStream = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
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
    if (SUCCEEDED(hr) && (w > cx || h > cx)) {
        // längere Seite auf cx, Seitenverhältnis bleibt
        const double f = double(cx) / double(std::max(w, h));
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
        hr = factory->CreateFormatConverter(&converter);
    if (SUCCEEDED(hr))
        hr = converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) {
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
        bmi.bmiHeader.biWidth = LONG(w);
        bmi.bmiHeader.biHeight = -LONG(h); // von oben nach unten
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP bitmap = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap) {
            hr = E_OUTOFMEMORY;
        } else {
            hr = converter->CopyPixels(nullptr, w * 4, w * h * 4, static_cast<BYTE*>(bits));
            if (SUCCEEDED(hr))
                *out = bitmap;
            else
                DeleteObject(bitmap);
        }
    }
    if (converter)
        converter->Release();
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

class ThumbnailProvider final : public IInitializeWithStream, public IThumbnailProvider {
public:
    ThumbnailProvider() { ++g_objects; }
    ~ThumbnailProvider()
    {
        if (m_stream)
            m_stream->Release();
        --g_objects;
    }

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override
    {
        if (!ppv)
            return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IInitializeWithStream)
            *ppv = static_cast<IInitializeWithStream*>(this);
        else if (riid == kIidThumbnailProvider)
            *ppv = static_cast<IThumbnailProvider*>(this);
        else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return ULONG(++m_refs); }
    IFACEMETHODIMP_(ULONG) Release() override
    {
        const long left = --m_refs;
        if (left == 0)
            delete this;
        return ULONG(left);
    }

    IFACEMETHODIMP Initialize(IStream* stream, DWORD) override
    {
        if (m_stream)
            return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        if (!stream)
            return E_INVALIDARG;
        m_stream = stream;
        m_stream->AddRef();
        return S_OK;
    }

    IFACEMETHODIMP GetThumbnail(UINT cx, HBITMAP* bitmap, WTS_ALPHATYPE* alpha) override
    {
        if (!bitmap || !alpha)
            return E_POINTER;
        *bitmap = nullptr;
        *alpha = WTSAT_ARGB;
        if (!m_stream)
            return E_UNEXPECTED;
        STATSTG stat = {};
        if (FAILED(m_stream->Stat(&stat, STATFLAG_NONAME)))
            return E_FAIL;
        mz_zip_archive zip = {};
        zip.m_pRead = readStream;
        zip.m_pIO_opaque = m_stream;
        if (!mz_zip_reader_init(&zip, stat.cbSize.QuadPart, 0))
            return E_FAIL;
        HRESULT hr = E_FAIL;
        const int index = mz_zip_reader_locate_file(&zip, kEntry, nullptr, 0);
        mz_zip_archive_file_stat entry = {};
        if (index >= 0 && mz_zip_reader_file_stat(&zip, mz_uint(index), &entry) && entry.m_uncomp_size > 0
            && entry.m_uncomp_size <= kMaxPng) {
            std::vector<unsigned char> png(size_t(entry.m_uncomp_size));
            if (mz_zip_reader_extract_to_mem(&zip, mz_uint(index), png.data(), png.size(), 0))
                hr = pngToBitmap(png.data(), png.size(), cx, bitmap);
        }
        mz_zip_reader_end(&zip);
        return hr;
    }

private:
    std::atomic<long> m_refs{1};
    IStream* m_stream = nullptr;
};

class ClassFactory final : public IClassFactory {
public:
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
        if (outer)
            return CLASS_E_NOAGGREGATION;
        auto* provider = new (std::nothrow) ThumbnailProvider();
        if (!provider)
            return E_OUTOFMEMORY;
        const HRESULT hr = provider->QueryInterface(riid, ppv);
        provider->Release();
        return hr;
    }
    IFACEMETHODIMP LockServer(BOOL lock) override
    {
        lock ? ++g_locks : --g_locks;
        return S_OK;
    }
};

ClassFactory g_factory;

bool setValue(HKEY root, const std::wstring& key, const wchar_t* name, const std::wstring& value)
{
    return RegSetKeyValueW(root, key.c_str(), name, REG_SZ, value.c_str(), DWORD((value.size() + 1) * sizeof(wchar_t)))
           == ERROR_SUCCESS;
}

} // namespace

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
    if (clsid != kClsid)
        return CLASS_E_CLASSNOTAVAILABLE;
    return g_factory.QueryInterface(riid, ppv);
}

__declspec(dllexport) HRESULT WINAPI DllCanUnloadNow()
{
    return g_objects == 0 && g_locks == 0 ? S_OK : S_FALSE;
}

// Anmeldung für den eigenen Benutzer (HKCU); das Setup meldet für den ganzen Rechner an (HKLM)
__declspec(dllexport) HRESULT WINAPI DllRegisterServer()
{
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(g_module, path, MAX_PATH))
        return HRESULT_FROM_WIN32(GetLastError());
    const std::wstring classes = L"Software\\Classes\\";
    const std::wstring clsidKey = classes + L"CLSID\\" + kClsidText;
    bool ok = setValue(HKEY_CURRENT_USER, clsidKey, nullptr, L"TANGENTA-Vorschau")
              && setValue(HKEY_CURRENT_USER, clsidKey + L"\\InprocServer32", nullptr, path)
              && setValue(HKEY_CURRENT_USER, clsidKey + L"\\InprocServer32", L"ThreadingModel", L"Apartment");
    for (const wchar_t* ext : {L".vek", L".vte"})
        ok = ok && setValue(HKEY_CURRENT_USER, classes + ext + L"\\ShellEx\\" + kThumbnailHandlerKey, nullptr, kClsidText);
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return ok ? S_OK : E_ACCESSDENIED;
}

__declspec(dllexport) HRESULT WINAPI DllUnregisterServer()
{
    const std::wstring classes = L"Software\\Classes\\";
    RegDeleteTreeW(HKEY_CURRENT_USER, (classes + L"CLSID\\" + kClsidText).c_str());
    for (const wchar_t* ext : {L".vek", L".vte"})
        RegDeleteTreeW(HKEY_CURRENT_USER, (classes + ext + L"\\ShellEx\\" + kThumbnailHandlerKey).c_str());
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    return S_OK;
}

} // extern "C"
