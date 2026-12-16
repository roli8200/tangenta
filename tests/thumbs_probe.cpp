// Ruft die Explorer-Vorschau-DLL so auf wie der Explorer (eigene Datei: <windows.h> stört tst_tools.cpp)
#include "thumbs_probe.h"

#ifdef _WIN32
#include <windows.h>
#include <objidl.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <thumbcache.h>

namespace {
// Kennungen als Text wie in der Registry (Setup, MainWindow::registerThumbnailHandler): die DLL muss genau diese
// annehmen (0.94 verglich mit einer abweichenden Binärform, der Explorer bekam nie ein Vorschaubild)
const wchar_t kThumbnailClsid[] = L"{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}";
const wchar_t kPreviewClsid[] = L"{287008CC-0A45-4405-A75D-5C7042A253BD}";
const IID kIidThumbnailProvider = {0xe357fccd, 0xa995, 0x4576, {0xb0, 0x1f, 0x23, 0x46, 0x30, 0x15, 0x4e, 0x96}};
const IID kIidInitializeWithStream = {0xb824b49d, 0x22ac, 0x4161, {0xac, 0x8a, 0x99, 0x16, 0xe8, 0xfa, 0x3f, 0x7f}};

using GetClassObject = HRESULT(WINAPI*)(REFCLSID, REFIID, void**);

GetClassObject loadDll(const std::wstring& dll)
{
    HMODULE module = LoadLibraryW(dll.c_str());
    if (!module)
        return nullptr;
    // DLL bleibt geladen (wie im Explorer-Hilfsprozess); FreeLibrary nach Release wäre auch zulässig
    return reinterpret_cast<GetClassObject>(reinterpret_cast<void*>(GetProcAddress(module, "DllGetClassObject")));
}

// Fensterinhalt über WM_PRINTCLIENT (das unsichtbare Fenster hat keine Bildschirmpunkte)
struct Capture {
    int width = 0;
    int height = 0;
    std::vector<unsigned char> bgra;
    unsigned at(int x, int y) const
    {
        const unsigned char* p = bgra.data() + (std::size_t(y) * std::size_t(width) + std::size_t(x)) * 4;
        return (unsigned(p[2]) << 16) | (unsigned(p[1]) << 8) | p[0];
    }
    unsigned center() const { return at(width / 2, height / 2); }
    int count(unsigned rgb, bool equal) const
    {
        int n = 0;
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                n += (at(x, y) == rgb) == equal ? 1 : 0;
        return n;
    }
};

const unsigned kUnpainted = 0xff00ff;

bool capture(HWND window, Capture* out)
{
    RECT rc = {};
    GetClientRect(window, &rc);
    out->width = rc.right;
    out->height = rc.bottom;
    if (out->width <= 0 || out->height <= 0)
        return false;
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = out->width;
    bmi.bmiHeader.biHeight = -out->height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC mem = CreateCompatibleDC(nullptr);
    HBITMAP dib = CreateDIBSection(mem, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) {
        DeleteDC(mem);
        return false;
    }
    HGDIOBJ old = SelectObject(mem, dib);
    const std::size_t bytes = std::size_t(out->width) * std::size_t(out->height) * 4;
    // vorbelegt mit Magenta: nicht Gezeichnetes fällt auf
    for (std::size_t i = 0; i < bytes; i += 4) {
        static_cast<unsigned char*>(bits)[i] = 0xff;
        static_cast<unsigned char*>(bits)[i + 1] = 0x00;
        static_cast<unsigned char*>(bits)[i + 2] = 0xff;
        static_cast<unsigned char*>(bits)[i + 3] = 0xff;
    }
    SendMessageW(window, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(mem), PRF_CLIENT | PRF_ERASEBKGND);
    GdiFlush();
    out->bgra.assign(static_cast<unsigned char*>(bits), static_cast<unsigned char*>(bits) + bytes);
    SelectObject(mem, old);
    DeleteObject(dib);
    DeleteDC(mem);
    return true;
}

COLORREF toColorRef(unsigned rgb)
{
    return RGB((rgb >> 16) & 0xff, (rgb >> 8) & 0xff, rgb & 0xff);
}
} // namespace

int probeThumbnail(const std::wstring& dll, const std::wstring& file, unsigned cx, ThumbProbe* out)
{
    *out = {};
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const GetClassObject get = loadDll(dll);
    if (!get)
        return -1;
    int result = -2;
    IClassFactory* factory = nullptr;
    IInitializeWithStream* init = nullptr;
    IThumbnailProvider* provider = nullptr;
    IStream* stream = nullptr;
    CLSID clsid = {};
    if (SUCCEEDED(CLSIDFromString(kThumbnailClsid, &clsid)) && SUCCEEDED(get(clsid, IID_IClassFactory, reinterpret_cast<void**>(&factory)))
        && SUCCEEDED(factory->CreateInstance(nullptr, kIidInitializeWithStream, reinterpret_cast<void**>(&init)))
        && SUCCEEDED(SHCreateStreamOnFileEx(file.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, 0, FALSE, nullptr, &stream))
        && SUCCEEDED(init->Initialize(stream, STGM_READ))
        && SUCCEEDED(init->QueryInterface(kIidThumbnailProvider, reinterpret_cast<void**>(&provider)))) {
        HBITMAP bitmap = nullptr;
        WTS_ALPHATYPE alpha = WTSAT_UNKNOWN;
        if (SUCCEEDED(provider->GetThumbnail(cx, &bitmap, &alpha)) && bitmap) {
            DIBSECTION dib = {};
            if (GetObjectW(bitmap, sizeof(dib), &dib) == sizeof(dib) && dib.dsBm.bmBits) {
                out->width = dib.dsBm.bmWidth;
                out->height = dib.dsBm.bmHeight;
                const auto* row = static_cast<const unsigned char*>(dib.dsBm.bmBits)
                                  + std::size_t(dib.dsBm.bmWidthBytes) * std::size_t(out->height / 2);
                const unsigned char* px = row + 4 * (out->width / 2);
                out->pixel = (unsigned(px[3]) << 24) | (unsigned(px[2]) << 16) | (unsigned(px[1]) << 8) | px[0];
                result = 0;
            }
            DeleteObject(bitmap);
        } else {
            result = 1; // keine Vorschau in der Datei
        }
    }
    if (provider)
        provider->Release();
    if (stream)
        stream->Release();
    if (init)
        init->Release();
    if (factory)
        factory->Release();
    return result;
}

int probePreview(const std::wstring& dll, const std::vector<std::wstring>& files, unsigned background, unsigned text,
                 std::vector<PreviewProbe>* out)
{
    out->clear();
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const GetClassObject get = loadDll(dll);
    if (!get)
        return -1;
    CLSID clsid = {};
    IClassFactory* factory = nullptr;
    IPreviewHandler* handler = nullptr;
    if (FAILED(CLSIDFromString(kPreviewClsid, &clsid)) || FAILED(get(clsid, IID_IClassFactory, reinterpret_cast<void**>(&factory)))
        || FAILED(factory->CreateInstance(nullptr, __uuidof(IPreviewHandler), reinterpret_cast<void**>(&handler)))) {
        if (factory)
            factory->Release();
        return -2;
    }
    IInitializeWithStream* init = nullptr;
    IPreviewHandlerVisuals* visuals = nullptr;
    IOleWindow* oleWindow = nullptr;
    handler->QueryInterface(kIidInitializeWithStream, reinterpret_cast<void**>(&init));
    handler->QueryInterface(__uuidof(IPreviewHandlerVisuals), reinterpret_cast<void**>(&visuals));
    handler->QueryInterface(__uuidof(IOleWindow), reinterpret_cast<void**>(&oleWindow));
    int result = init && visuals && oleWindow ? 0 : -3;
    // Fenster des Explorers: nie sichtbar, ausserhalb des Bildschirms
    HWND parent = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP, -32000, -32000, 400, 300, nullptr, nullptr,
                                  GetModuleHandleW(nullptr), nullptr);
    if (!parent)
        result = -4;
    if (result == 0) {
        visuals->SetBackgroundColor(toColorRef(background));
        visuals->SetTextColor(toColorRef(text));
        for (const std::wstring& file : files) {
            PreviewProbe p;
            IStream* stream = nullptr;
            if (SUCCEEDED(SHCreateStreamOnFileEx(file.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, 0, FALSE, nullptr, &stream))) {
                p.initialize = init->Initialize(stream, STGM_READ);
                stream->Release(); // gehört jetzt dem Vorschaufenster
            }
            RECT rect = {0, 0, 400, 300};
            handler->SetWindow(parent, &rect);
            p.doPreview = handler->DoPreview();
            HWND child = FindWindowExW(parent, nullptr, nullptr, nullptr);
            p.child = child != nullptr;
            HWND reported = nullptr;
            p.oleWindow = SUCCEEDED(oleWindow->GetWindow(&reported)) && reported == parent;
            Capture shot;
            if (child && capture(child, &shot)) {
                p.width = shot.width;
                p.height = shot.height;
                p.center = shot.center();
                p.corner = shot.at(0, 0);
                p.side = shot.at(shot.width / 8, shot.height / 2);
                p.painted = shot.count(background, false);
                p.unpainted = shot.count(kUnpainted, true);
            }
            RECT tall = {0, 0, 240, 480};
            handler->SetRect(&tall);
            if (child && capture(child, &shot)) {
                p.resizedWidth = shot.width;
                p.resizedHeight = shot.height;
                p.resizedCenter = shot.center();
            }
            handler->Unload();
            p.unloaded = !(child && IsWindow(child)) && !FindWindowExW(parent, nullptr, nullptr, nullptr);
            out->push_back(p);
        }
    }
    if (oleWindow)
        oleWindow->Release();
    if (visuals)
        visuals->Release();
    if (init)
        init->Release();
    handler->Release();
    factory->Release();
    if (parent)
        DestroyWindow(parent);
    return result;
}
#else
int probeThumbnail(const std::wstring&, const std::wstring&, unsigned, ThumbProbe* out)
{
    *out = {};
    return -1;
}

int probePreview(const std::wstring&, const std::vector<std::wstring>&, unsigned, unsigned, std::vector<PreviewProbe>* out)
{
    out->clear();
    return -1;
}
#endif
