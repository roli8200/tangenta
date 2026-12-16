// Vorschaufenster des Explorers (Ansicht › Vorschaufenster, Alt+P) für TANGENTA-Dateien (.vek, .vte): zeigt das beim
// Speichern eingebettete thumbnail.png eingepasst und zentriert auf dem Hintergrund des Explorers (Farben über
// IPreviewHandlerVisuals, passt so auch zum dunklen Explorer), ohne Vorschaubild einen kurzen Hinweis. Läuft in
// prevhost.exe mit niedriger Integrität und liest nur aus dem übergebenen Stream. Kennung und Anmeldung: ShellModule.cpp.

#include "ShellCommon.h"

#include <ocidl.h>
#include <oleidl.h>
#include <propsys.h>
#include <shobjidl.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <new>

namespace vekshell {
namespace {

const wchar_t kWindowClass[] = L"TangentaPreviewPane";
// Hinweis ohne Vorschaubild in der Sprache der Windows-Oberfläche (die DLL hat keine Qt-Übersetzungen)
const wchar_t* noPreviewText()
{
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
    case LANG_GERMAN: return L"Keine Vorschau gespeichert";
    case LANG_FRENCH: return L"Aucun aperçu enregistré";
    case LANG_ITALIAN: return L"Nessuna anteprima salvata";
    case LANG_SPANISH: return L"No hay vista previa guardada";
    case LANG_PORTUGUESE: return L"Nenhuma visualização salva";
    case LANG_CHINESE: return L"未保存预览";
    default: return L"No preview saved";
    }
}
// Grenze für fremde Dateien mit riesigem Vorschaubild (TANGENTA speichert 512 px)
const UINT kMaxImageSide = 2048;

bool ensureWindowClass();

uint32_t toPixel(COLORREF c)
{
    return 0xff000000u | (uint32_t(GetRValue(c)) << 16) | (uint32_t(GetGValue(c)) << 8) | GetBValue(c);
}

// a + (b - a) * t je Kanal
COLORREF mix(COLORREF a, COLORREF b, int percent)
{
    auto channel = [percent](int x, int y) { return BYTE(x + (y - x) * percent / 100); };
    return RGB(channel(GetRValue(a), GetRValue(b)), channel(GetGValue(a), GetGValue(b)), channel(GetBValue(a), GetBValue(b)));
}

class PreviewHandler final : public IPreviewHandler,
                             public IInitializeWithStream,
                             public IObjectWithSite,
                             public IOleWindow,
                             public IPreviewHandlerVisuals {
public:
    PreviewHandler()
        : m_background(GetSysColor(COLOR_WINDOW))
        , m_text(GetSysColor(COLOR_WINDOWTEXT))
    {
        ++g_objects;
    }
    ~PreviewHandler()
    {
        Unload();
        SetSite(nullptr);
        if (m_font)
            DeleteObject(m_font);
        if (m_defaultFont)
            DeleteObject(m_defaultFont);
        --g_objects;
    }

    // IUnknown
    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override
    {
        if (!ppv)
            return E_POINTER;
        if (riid == IID_IUnknown || riid == __uuidof(IPreviewHandler))
            *ppv = static_cast<IPreviewHandler*>(this);
        else if (riid == __uuidof(IInitializeWithStream))
            *ppv = static_cast<IInitializeWithStream*>(this);
        else if (riid == __uuidof(IObjectWithSite))
            *ppv = static_cast<IObjectWithSite*>(this);
        else if (riid == __uuidof(IOleWindow))
            *ppv = static_cast<IOleWindow*>(this);
        else if (riid == __uuidof(IPreviewHandlerVisuals))
            *ppv = static_cast<IPreviewHandlerVisuals*>(this);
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

    // IInitializeWithStream: der Explorer verwendet das Objekt nach Unload für die nächste Datei weiter
    IFACEMETHODIMP Initialize(IStream* stream, DWORD) override
    {
        if (!stream)
            return E_INVALIDARG;
        if (m_stream)
            return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
        m_stream = stream;
        m_stream->AddRef();
        m_loaded = false;
        return S_OK;
    }

    // IPreviewHandler
    IFACEMETHODIMP SetWindow(HWND parent, const RECT* rect) override
    {
        if (!parent || !rect)
            return E_INVALIDARG;
        m_parent = parent;
        m_rect = *rect;
        if (m_window) {
            ::SetParent(m_window, m_parent);
            place();
        }
        return S_OK;
    }
    IFACEMETHODIMP SetRect(const RECT* rect) override
    {
        if (!rect)
            return E_INVALIDARG;
        m_rect = *rect;
        if (m_window)
            place();
        return S_OK;
    }
    IFACEMETHODIMP DoPreview() override
    {
        if (!m_parent)
            return E_UNEXPECTED;
        load();
        if (m_window) {
            InvalidateRect(m_window, nullptr, FALSE);
            return S_OK;
        }
        if (!ensureWindowClass())
            return E_FAIL;
        m_window = CreateWindowExW(0, kWindowClass, L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, m_rect.left, m_rect.top,
                                   std::max(0L, m_rect.right - m_rect.left), std::max(0L, m_rect.bottom - m_rect.top),
                                   m_parent, nullptr, module(), this);
        return m_window ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    }
    IFACEMETHODIMP Unload() override
    {
        if (m_window) {
            DestroyWindow(m_window);
            m_window = nullptr;
        }
        if (m_stream) {
            m_stream->Release();
            m_stream = nullptr;
        }
        m_image = {};
        m_scaled = {};
        m_loaded = false;
        return S_OK;
    }
    IFACEMETHODIMP SetFocus() override
    {
        if (!m_window)
            return S_FALSE;
        ::SetFocus(m_window);
        return S_OK;
    }
    IFACEMETHODIMP QueryFocus(HWND* focus) override
    {
        if (!focus)
            return E_INVALIDARG;
        *focus = ::GetFocus();
        return *focus ? S_OK : S_FALSE;
    }
    // Tasten (Tab, F6, Kürzel des Explorers) gehören dem Explorer
    IFACEMETHODIMP TranslateAccelerator(MSG* msg) override { return m_frame ? m_frame->TranslateAccelerator(msg) : S_FALSE; }

    // IObjectWithSite
    IFACEMETHODIMP SetSite(IUnknown* site) override
    {
        if (m_frame) {
            m_frame->Release();
            m_frame = nullptr;
        }
        if (m_site) {
            m_site->Release();
            m_site = nullptr;
        }
        if (site) {
            m_site = site;
            m_site->AddRef();
            site->QueryInterface(IID_PPV_ARGS(&m_frame));
        }
        return S_OK;
    }
    IFACEMETHODIMP GetSite(REFIID riid, void** ppv) override
    {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        return m_site ? m_site->QueryInterface(riid, ppv) : E_FAIL;
    }

    // IOleWindow
    IFACEMETHODIMP GetWindow(HWND* window) override
    {
        if (!window)
            return E_INVALIDARG;
        *window = m_parent;
        return m_parent ? S_OK : E_FAIL;
    }
    IFACEMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }

    // IPreviewHandlerVisuals: Farben und Schrift des Explorers (hell/dunkel)
    IFACEMETHODIMP SetBackgroundColor(COLORREF color) override
    {
        m_background = color;
        repaint();
        return S_OK;
    }
    IFACEMETHODIMP SetTextColor(COLORREF color) override
    {
        m_text = color;
        repaint();
        return S_OK;
    }
    IFACEMETHODIMP SetFont(const LOGFONTW* font) override
    {
        if (!font)
            return E_INVALIDARG;
        HFONT created = CreateFontIndirectW(font);
        if (!created)
            return E_FAIL;
        if (m_font)
            DeleteObject(m_font);
        m_font = created;
        repaint();
        return S_OK;
    }

    static LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
    {
        auto* self = reinterpret_cast<PreviewHandler*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        switch (msg) {
        case WM_NCCREATE:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams));
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            if (self)
                self->paint(hwnd, dc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_PRINTCLIENT:
            if (self)
                self->paint(hwnd, reinterpret_cast<HDC>(wp));
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            break;
        default:
            break;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

private:
    void place()
    {
        SetWindowPos(m_window, nullptr, m_rect.left, m_rect.top, std::max(0L, m_rect.right - m_rect.left),
                     std::max(0L, m_rect.bottom - m_rect.top), SWP_NOZORDER | SWP_NOACTIVATE);
        InvalidateRect(m_window, nullptr, FALSE);
    }
    void repaint()
    {
        if (m_window)
            InvalidateRect(m_window, nullptr, FALSE);
    }

    // Vorschaubild einmal lesen, die Datei danach nicht offen halten (Umbenennen, Löschen im Explorer)
    void load()
    {
        if (m_loaded)
            return;
        m_loaded = true;
        m_image = {};
        m_scaled = {};
        std::vector<unsigned char> png;
        if (m_stream && readThumbnailPng(m_stream, &png) && FAILED(decodePng(png.data(), png.size(), kMaxImageSide, &m_image)))
            m_image = {};
        if (m_stream) {
            m_stream->Release();
            m_stream = nullptr;
        }
    }

    HFONT font()
    {
        if (m_font)
            return m_font;
        if (!m_defaultFont) {
            NONCLIENTMETRICSW metrics = {};
            metrics.cbSize = sizeof(metrics);
            if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0))
                m_defaultFont = CreateFontIndirectW(&metrics.lfMessageFont);
        }
        return m_defaultFont ? m_defaultFont : static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    }

    // Alles in ein Bild im Speicher, dann auf einmal ins Fenster (kein Flackern beim Ziehen der Fenstergrösse)
    void paint(HWND hwnd, HDC target)
    {
        RECT client = {};
        GetClientRect(hwnd, &client);
        const int cw = client.right, ch = client.bottom;
        if (cw <= 0 || ch <= 0)
            return;
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
        bmi.bmiHeader.biWidth = cw;
        bmi.bmiHeader.biHeight = -ch; // von oben nach unten
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HDC mem = CreateCompatibleDC(target);
        HBITMAP dib = mem ? CreateDIBSection(mem, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
        if (!dib) {
            if (mem)
                DeleteDC(mem);
            HBRUSH brush = CreateSolidBrush(m_background);
            FillRect(target, &client, brush);
            DeleteObject(brush);
            return;
        }
        HGDIOBJ oldBitmap = SelectObject(mem, dib);
        auto* px = static_cast<uint32_t*>(bits);
        std::fill(px, px + size_t(cw) * size_t(ch), toPixel(m_background));
        const int margin = std::max(4, std::min(cw, ch) / 32);
        if (!m_image.empty())
            drawImage(px, cw, ch, margin);
        else
            drawHint(mem, client, margin);
        BitBlt(target, 0, 0, cw, ch, mem, 0, 0, SRCCOPY);
        SelectObject(mem, oldBitmap);
        DeleteObject(dib);
        DeleteDC(mem);
    }

    void drawImage(uint32_t* px, int cw, int ch, int margin)
    {
        const int aw = cw - 2 * margin, ah = ch - 2 * margin;
        if (aw < 1 || ah < 1)
            return;
        const double f = std::min(double(aw) / m_image.width, double(ah) / m_image.height);
        const UINT tw = UINT(std::max(1L, std::lround(m_image.width * f)));
        const UINT th = UINT(std::max(1L, std::lround(m_image.height * f)));
        if ((m_scaled.width != tw || m_scaled.height != th) && FAILED(scalePixels(m_image, tw, th, &m_scaled))) {
            m_scaled = {};
            return;
        }
        const int ox = (cw - int(tw)) / 2, oy = (ch - int(th)) / 2;
        // Feiner Rahmen um die Seite (weisses Blatt auf hellem Explorer)
        const uint32_t frame = toPixel(mix(m_background, m_text, 22));
        auto put = [&](int x, int y) {
            if (x >= 0 && y >= 0 && x < cw && y < ch)
                px[size_t(y) * size_t(cw) + size_t(x)] = frame;
        };
        for (int x = ox - 1; x <= ox + int(tw); ++x) {
            put(x, oy - 1);
            put(x, oy + int(th));
        }
        for (int y = oy; y < oy + int(th); ++y) {
            put(ox - 1, y);
            put(ox + int(tw), y);
        }
        // Bild (vormultipliziert) über den Hintergrund
        const auto* src = reinterpret_cast<const uint32_t*>(m_scaled.bgra.data());
        for (UINT y = 0; y < th; ++y) {
            uint32_t* row = px + size_t(oy + int(y)) * size_t(cw) + size_t(ox);
            for (UINT x = 0; x < tw; ++x) {
                const uint32_t s = src[size_t(y) * tw + x];
                const uint32_t a = s >> 24;
                if (a == 255) {
                    row[x] = s;
                } else if (a > 0) {
                    const uint32_t d = row[x];
                    uint32_t out = 0xff000000u;
                    for (int shift = 0; shift < 24; shift += 8) {
                        const uint32_t c = ((s >> shift) & 0xff) + (((d >> shift) & 0xff) * (255 - a) + 127) / 255;
                        out |= std::min<uint32_t>(c, 255) << shift;
                    }
                    row[x] = out;
                }
            }
        }
    }

    void drawHint(HDC mem, const RECT& client, int margin)
    {
        HGDIOBJ oldFont = SelectObject(mem, font());
        ::SetBkMode(mem, TRANSPARENT);
        ::SetTextColor(mem, m_text);
        RECT box = client;
        InflateRect(&box, -margin, 0);
        RECT measure = box;
        const UINT format = DT_CENTER | DT_WORDBREAK | DT_NOPREFIX;
        DrawTextW(mem, noPreviewText(), -1, &measure, format | DT_CALCRECT);
        const int h = measure.bottom - measure.top;
        box.top = (client.bottom - h) / 2;
        box.bottom = box.top + h;
        DrawTextW(mem, noPreviewText(), -1, &box, format);
        SelectObject(mem, oldFont);
    }

    std::atomic<long> m_refs{1};
    IStream* m_stream = nullptr;
    IUnknown* m_site = nullptr;
    IPreviewHandlerFrame* m_frame = nullptr;
    HWND m_parent = nullptr;
    HWND m_window = nullptr;
    RECT m_rect = {};
    COLORREF m_background;
    COLORREF m_text;
    HFONT m_font = nullptr;
    HFONT m_defaultFont = nullptr;
    bool m_loaded = false;
    Pixels m_image;  // Vorschaubild der Datei
    Pixels m_scaled; // auf die Fenstergrösse skaliert (Zwischenspeicher)
};

bool ensureWindowClass()
{
    // Klasse einer früher geladenen, inzwischen entladenen Fassung der DLL nicht weiterverwenden
    WNDCLASSEXW existing = {};
    existing.cbSize = sizeof(existing);
    if (GetClassInfoExW(module(), kWindowClass, &existing)) {
        if (existing.lpfnWndProc == PreviewHandler::windowProc)
            return true;
        UnregisterClassW(kWindowClass, module());
    }
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = PreviewHandler::windowProc;
    wc.hInstance = module();
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.lpszClassName = kWindowClass;
    return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

} // namespace

HRESULT createPreviewHandler(REFIID riid, void** ppv)
{
    auto* handler = new (std::nothrow) PreviewHandler();
    if (!handler)
        return E_OUTOFMEMORY;
    const HRESULT hr = handler->QueryInterface(riid, ppv);
    handler->Release();
    return hr;
}

void unregisterPreviewWindowClass()
{
    UnregisterClassW(kWindowClass, module());
}

} // namespace vekshell
