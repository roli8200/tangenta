// Gemeinsames der Explorer-DLL tangenta-thumbs.dll (Miniaturansicht und Vorschaufenster). Ohne Qt: die DLL läuft in
// Hilfsprozessen des Explorers (Miniaturansicht im Explorer bzw. dllhost, Vorschaufenster in prevhost mit niedriger
// Integrität) und liest nur aus dem übergebenen IStream.
#pragma once

#include <windows.h>
#include <objidl.h>

#include <atomic>
#include <vector>

namespace vekshell {

// Lebende COM-Objekte der DLL (DllCanUnloadNow)
extern std::atomic<long> g_objects;
HMODULE module();

// Bild im Speicher: 32 bpp, vormultipliziertes BGRA, Zeilen von oben nach unten ohne Lücke
struct Pixels {
    UINT width = 0;
    UINT height = 0;
    std::vector<unsigned char> bgra;
    bool empty() const { return width == 0 || height == 0; }
};

// thumbnail.png aus dem ZIP-Container im Stream; false bei Dateien ohne Vorschaubild (älter als 0.96) oder ohne Container
bool readThumbnailPng(IStream* stream, std::vector<unsigned char>* png);
// PNG dekodieren; die längere Seite höchstens maxSide (0 = Originalgrösse), Seitenverhältnis bleibt
HRESULT decodePng(const void* data, size_t size, UINT maxSide, Pixels* out);
// Auf width × height skalieren (verkleinern mit Fant, vergrössern kubisch)
HRESULT scalePixels(const Pixels& in, UINT width, UINT height, Pixels* out);

HRESULT createThumbnailProvider(REFIID riid, void** ppv);
HRESULT createPreviewHandler(REFIID riid, void** ppv);
// Fensterklasse des Vorschaufensters abmelden, bevor die DLL entladen wird (sonst zeigt sie auf freigegebenen Code)
void unregisterPreviewWindowClass();

} // namespace vekshell
