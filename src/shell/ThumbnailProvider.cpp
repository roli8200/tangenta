// Miniaturansicht im Explorer für TANGENTA-Dateien (.vek, .vte): gibt das beim Speichern eingebettete thumbnail.png
// aus dem ZIP-Container als Bild zurück (IThumbnailProvider). Dateien ohne Vorschaubild (älter als 0.96) liefern
// E_FAIL: der Explorer zeigt dann das Programmsymbol. Kennung und Anmeldung: ShellModule.cpp.

#include "ShellCommon.h"

#include <propsys.h>
#include <thumbcache.h>

#include <cstring>
#include <new>

namespace vekshell {
namespace {

// IThumbnailProvider; MinGW liefert die Kennung nicht in libuuid
const IID kIidThumbnailProvider = {0xe357fccd, 0xa995, 0x4576, {0xb0, 0x1f, 0x23, 0x46, 0x30, 0x15, 0x4e, 0x96}};

HRESULT toBitmap(const Pixels& px, HBITMAP* out)
{
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = LONG(px.width);
    bmi.bmiHeader.biHeight = -LONG(px.height); // von oben nach unten
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap)
        return E_OUTOFMEMORY;
    std::memcpy(bits, px.bgra.data(), px.bgra.size());
    *out = bitmap;
    return S_OK;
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
        std::vector<unsigned char> png;
        if (!readThumbnailPng(m_stream, &png))
            return E_FAIL;
        Pixels px;
        HRESULT hr = decodePng(png.data(), png.size(), cx, &px);
        if (SUCCEEDED(hr))
            hr = toBitmap(px, bitmap);
        return hr;
    }

private:
    std::atomic<long> m_refs{1};
    IStream* m_stream = nullptr;
};

} // namespace

HRESULT createThumbnailProvider(REFIID riid, void** ppv)
{
    auto* provider = new (std::nothrow) ThumbnailProvider();
    if (!provider)
        return E_OUTOFMEMORY;
    const HRESULT hr = provider->QueryInterface(riid, ppv);
    provider->Release();
    return hr;
}

} // namespace vekshell
