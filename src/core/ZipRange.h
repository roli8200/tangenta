#pragma once

// Einzelne Einträge aus einer ZIP-Datei holen, ohne die ganze Datei zu haben (HTTP-Teilabruf): zuerst das Ende der
// Datei (Zentralverzeichnis), dann nur Kopf und Daten des gesuchten Eintrags. Für DirectML.dll aus dem NuGet-Paket
// (202 MB, die DLL braucht 9 MB; ROKA 16.12.2026). Reines C++17 mit miniz, ohne Qt: dieselbe Datei nutzen Programm,
// Setup und tangenta-msi.dll (Custom Action des MSI). Kein ZIP64 (nicht nötig, Pakete unter 4 GB).

#include <cstdint>
#include <string>
#include <vector>

namespace vek::ziprange {

struct Entry {
    std::string name;
    uint64_t localOffset = 0;    // lokaler Kopf ab Dateianfang
    uint64_t compressedSize = 0;
    uint64_t size = 0;
    uint32_t crc = 0;
    int method = 0;              // 0 gespeichert, 8 Deflate
};

// So viele Bytes vom Dateiende reichen für Endsatz und Zentralverzeichnis kleiner Pakete (Kommentar bis 64 KB)
constexpr uint64_t kTailBytes = 128 * 1024;

enum class Status { Ok, NeedMore, Error };

// Zentralverzeichnis lesen. tail = die Bytes [tailOffset, fileSize). NeedMore: das Verzeichnis beginnt vor tailOffset,
// *needFrom sagt, ab wo die Bytes nötig sind (dann mit einem grösseren Ende erneut aufrufen).
Status readDirectory(const uint8_t* tail, size_t tailSize, uint64_t tailOffset, uint64_t fileSize,
                     std::vector<Entry>* entries, uint64_t* needFrom, std::string* error);

const Entry* find(const std::vector<Entry>& entries, const std::string& name);

// Byte-Bereich [first, last] (einschliesslich), der Kopf und Daten eines Eintrags sicher umfasst: der lokale Kopf darf
// ein anderes Zusatzfeld haben als das Zentralverzeichnis, darum 64 KB Reserve (höchstens bis Dateiende)
void span(const Entry& entry, uint64_t fileSize, uint64_t* first, uint64_t* last);

// Daten ab localOffset (mindestens Kopf + Name + Zusatzfeld + komprimierte Daten): entpacken, Grösse und CRC-32 prüfen
bool extract(const uint8_t* local, size_t localSize, const Entry& entry, std::vector<uint8_t>* out, std::string* error);

} // namespace vek::ziprange
