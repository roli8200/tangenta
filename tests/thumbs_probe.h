#pragma once

#include <string>

struct ThumbProbe {
    int width = 0;
    int height = 0;
    unsigned pixel = 0; // ARGB (vormultipliziert) der Bildmitte
};

// 0 = Vorschau geliefert, 1 = Datei ohne Vorschau, <0 = DLL/COM-Fehler
int probeThumbnail(const std::wstring& dll, const std::wstring& file, unsigned cx, ThumbProbe* out);
