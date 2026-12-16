#include "ZipRange.h"

#include "miniz.h"

#include <algorithm>
#include <cstring>

namespace vek::ziprange {

namespace {

uint16_t u16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }
uint32_t u32(const uint8_t* p) { return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24); }

constexpr uint32_t kEndSignature = 0x06054b50;     // End of central directory
constexpr uint32_t kCentralSignature = 0x02014b50; // Eintrag im Zentralverzeichnis
constexpr uint32_t kLocalSignature = 0x04034b50;   // lokaler Kopf
constexpr uint32_t kZip64Locator = 0x07064b50;

} // namespace

Status readDirectory(const uint8_t* tail, size_t tailSize, uint64_t tailOffset, uint64_t fileSize,
                     std::vector<Entry>* entries, uint64_t* needFrom, std::string* error)
{
    entries->clear();
    if (tailOffset + tailSize != fileSize || tailSize < 22) {
        *error = "Ende der ZIP-Datei unvollständig";
        return Status::Error;
    }
    // Endsatz von hinten suchen (dahinter höchstens ein Kommentar)
    size_t end = std::string::npos;
    for (size_t pos = tailSize - 22 + 1; pos-- > 0;) {
        if (u32(tail + pos) == kEndSignature && pos + 22 + u16(tail + pos + 20) == tailSize) {
            end = pos;
            break;
        }
    }
    if (end == std::string::npos) {
        if (tailOffset > 0 && tailSize < 22 + 65535) {
            *needFrom = fileSize > 22 + 65535 ? fileSize - (22 + 65535) : 0;
            return Status::NeedMore;
        }
        *error = "kein ZIP-Endsatz gefunden";
        return Status::Error;
    }
    if (end >= 20 && u32(tail + end - 20) == kZip64Locator) {
        *error = "ZIP64 wird nicht unterstützt";
        return Status::Error;
    }
    const uint16_t count = u16(tail + end + 10);
    const uint32_t cdSize = u32(tail + end + 12);
    const uint32_t cdOffset = u32(tail + end + 16);
    if (count == 0xffff || cdSize == 0xffffffffu || cdOffset == 0xffffffffu) {
        *error = "ZIP64 wird nicht unterstützt";
        return Status::Error;
    }
    if (uint64_t(cdOffset) + cdSize > tailOffset + end) {
        *error = "Zentralverzeichnis ausserhalb der Datei";
        return Status::Error;
    }
    if (cdOffset < tailOffset) {
        *needFrom = cdOffset;
        return Status::NeedMore;
    }
    const uint8_t* p = tail + (cdOffset - tailOffset);
    const uint8_t* stop = p + cdSize;
    for (int i = 0; i < count; ++i) {
        if (stop - p < 46 || u32(p) != kCentralSignature) {
            *error = "Zentralverzeichnis beschädigt";
            return Status::Error;
        }
        Entry e;
        e.method = u16(p + 10);
        e.crc = u32(p + 16);
        e.compressedSize = u32(p + 20);
        e.size = u32(p + 24);
        const uint16_t nameLength = u16(p + 28), extraLength = u16(p + 30), commentLength = u16(p + 32);
        e.localOffset = u32(p + 42);
        if (stop - p < 46 + nameLength + extraLength + commentLength) {
            *error = "Zentralverzeichnis beschädigt";
            return Status::Error;
        }
        e.name.assign(reinterpret_cast<const char*>(p + 46), nameLength);
        if (e.compressedSize == 0xffffffffu || e.size == 0xffffffffu || e.localOffset == 0xffffffffu) {
            *error = "ZIP64 wird nicht unterstützt";
            return Status::Error;
        }
        entries->push_back(std::move(e));
        p += 46 + nameLength + extraLength + commentLength;
    }
    return Status::Ok;
}

const Entry* find(const std::vector<Entry>& entries, const std::string& name)
{
    // NuGet-Pakete schreiben Namen manchmal mit URL-Kodierung (%2B für «+»); gesucht wird genau so, wie angegeben
    for (const Entry& e : entries)
        if (e.name == name)
            return &e;
    return nullptr;
}

void span(const Entry& entry, uint64_t fileSize, uint64_t* first, uint64_t* last)
{
    *first = entry.localOffset;
    const uint64_t want = entry.localOffset + 30 + entry.name.size() + 65535 + entry.compressedSize;
    *last = std::min(want, fileSize) - 1;
}

bool extract(const uint8_t* local, size_t localSize, const Entry& entry, std::vector<uint8_t>* out, std::string* error)
{
    out->clear();
    if (localSize < 30 || u32(local) != kLocalSignature) {
        *error = "lokaler Kopf fehlt";
        return false;
    }
    const size_t header = 30 + size_t(u16(local + 26)) + u16(local + 28);
    if (localSize < header + entry.compressedSize) {
        *error = "Daten des Eintrags unvollständig";
        return false;
    }
    const uint8_t* data = local + header;
    out->resize(size_t(entry.size));
    if (entry.method == 0) {
        if (entry.compressedSize != entry.size) {
            *error = "Grösse stimmt nicht";
            return false;
        }
        if (entry.size)
            std::memcpy(out->data(), data, size_t(entry.size));
    } else if (entry.method == 8) {
        const size_t n = tinfl_decompress_mem_to_mem(out->data(), out->size(), data, size_t(entry.compressedSize), 0);
        if (n == TINFL_DECOMPRESS_MEM_TO_MEM_FAILED || n != entry.size) {
            *error = "Entpacken fehlgeschlagen";
            out->clear();
            return false;
        }
    } else {
        *error = "Packverfahren " + std::to_string(entry.method) + " wird nicht unterstützt";
        return false;
    }
    if (uint32_t(mz_crc32(MZ_CRC32_INIT, out->data(), out->size())) != entry.crc) {
        *error = "CRC-32 stimmt nicht";
        out->clear();
        return false;
    }
    return true;
}

} // namespace vek::ziprange
