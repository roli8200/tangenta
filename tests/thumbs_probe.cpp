// Ruft die Explorer-Vorschau-DLL so auf wie der Explorer (eigene Datei: <windows.h> stört tst_tools.cpp)
#include "thumbs_probe.h"

#ifdef _WIN32
#include <windows.h>
#include <objidl.h>
#include <shlwapi.h>
#include <thumbcache.h>

namespace {
const CLSID kClsid = {0xf496c6a2, 0x0be3, 0x43a7, {0xac, 0xf4, 0xac, 0x98, 0x47, 0xb9, 0xad, 0x73}};
const IID kIidThumbnailProvider = {0xe357fccd, 0xa995, 0x4576, {0xb0, 0x1f, 0x23, 0x46, 0x30, 0x15, 0x4e, 0x96}};
const IID kIidInitializeWithStream = {0xb824b49d, 0x22ac, 0x4161, {0xac, 0x8a, 0x99, 0x16, 0xe8, 0xfa, 0x3f, 0x7f}};
} // namespace

int probeThumbnail(const std::wstring& dll, const std::wstring& file, unsigned cx, ThumbProbe* out)
{
    *out = {};
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    HMODULE module = LoadLibraryW(dll.c_str());
    if (!module)
        return -1;
    using GetClassObject = HRESULT(WINAPI*)(REFCLSID, REFIID, void**);
    auto get = reinterpret_cast<GetClassObject>(reinterpret_cast<void*>(GetProcAddress(module, "DllGetClassObject")));
    int result = -2;
    IClassFactory* factory = nullptr;
    IInitializeWithStream* init = nullptr;
    IThumbnailProvider* provider = nullptr;
    IStream* stream = nullptr;
    if (get && SUCCEEDED(get(kClsid, IID_IClassFactory, reinterpret_cast<void**>(&factory)))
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
    // DLL bleibt geladen (wie im Explorer-Hilfsprozess); FreeLibrary nach Release wäre auch zulässig
    return result;
}
#else
int probeThumbnail(const std::wstring&, const std::wstring&, unsigned, ThumbProbe* out)
{
    *out = {};
    return -1;
}
#endif
