#pragma once

#include <string>
#include <vector>

struct ThumbProbe {
    int width = 0;
    int height = 0;
    unsigned pixel = 0; // ARGB (vormultipliziert) der Bildmitte
};

// 0 = Vorschau geliefert, 1 = Datei ohne Vorschau, <0 = DLL/COM-Fehler
int probeThumbnail(const std::wstring& dll, const std::wstring& file, unsigned cx, ThumbProbe* out);

// Ergebnis des Vorschaufensters für eine Datei; Farben als 0xRRGGBB
struct PreviewProbe {
    long initialize = -1;    // HRESULT von IInitializeWithStream::Initialize
    long doPreview = -1;     // HRESULT von DoPreview
    bool child = false;      // Kindfenster im übergebenen Fenster
    bool oleWindow = false;  // IOleWindow::GetWindow liefert das übergebene Fenster
    int width = 0;           // Grösse des Kindfensters nach SetWindow
    int height = 0;
    unsigned center = 0;     // Mitte
    unsigned corner = 0;     // links oben
    unsigned side = 0;       // links aussen auf halber Höhe (neben der Seite)
    int painted = 0;         // Bildpunkte, die nicht Hintergrund sind
    int unpainted = 0;       // nicht gezeichnete Bildpunkte (Vorbelegung blieb stehen)
    int resizedWidth = 0;    // nach SetRect
    int resizedHeight = 0;
    unsigned resizedCenter = 0;
    bool unloaded = false;   // Kindfenster nach Unload entfernt
};

// Ruft das Vorschaufenster auf wie der Explorer (prevhost): ein Objekt für alle Dateien nacheinander, je Datei
// Initialize, SetWindow auf ein unsichtbares Fenster (400 × 300), DoPreview, SetRect (240 × 480), Unload.
// Bildpunkte über WM_PRINTCLIENT (das Fenster wird nie gezeigt). 0 = durchlaufen, <0 = DLL/COM-Fehler
int probePreview(const std::wstring& dll, const std::vector<std::wstring>& files, unsigned background, unsigned text,
                 std::vector<PreviewProbe>* out);
