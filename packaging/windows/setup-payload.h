// Format des Setup-Pakets TANGENTA-<version>-x64-setup.exe (ROKA 14.12.2026), gemeinsam für den Stub
// (setup-stub.cpp), den Packer (setup-stub.cpp mit SETUP_PACKER) und tests/tst_setup.cpp. Nur C++17.
//
//   [Stub (PE)] [Daten der Einträge] [Index] [Trailer] [Authenticode-Signatur, falls signiert]
//
// Index: eine Zeile je Eintrag, durch Tabulatoren getrennt:
//   Name (UTF-8, mit /) · Offset ab Paketbeginn · gespeicherte Länge · echte Länge · Verfahren (0 roh, 1 LZMS)
//   · SHA-256 der echten Daten (hex) · Gruppen (ui = für die Oberfläche, all = nur für die Installation)
// Trailer (48 Byte): "TGSETUP1" · Index-Offset · Index-Länge · Paketbeginn (Ende des Stubs) · 2 x reserviert,
// alles little endian, ab Paketbeginn gezählt bzw. absolut (Paketbeginn). Der SHA-256 des Index steht als
// Ressource RCDATA «TGINDEX» im Stub: der erhöhte Stub prüft damit, dass er sein eigenes Paket liest.
#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace tgsetup {

constexpr char kMagic[] = "TGSETUP1";
constexpr size_t kTrailerSize = 48;

struct Entry {
    std::string name;
    uint64_t offset = 0; // ab Paketbeginn
    uint64_t stored = 0;
    uint64_t size = 0;
    int method = 0;
    std::string sha256;
    std::string groups; // "ui" oder "all"
};

struct Trailer {
    uint64_t indexOffset = 0; // ab Paketbeginn
    uint64_t indexSize = 0;
    uint64_t payloadStart = 0; // absolut in der Datei
};

inline void putU64(char* p, uint64_t v)
{
    for (int i = 0; i < 8; ++i)
        p[i] = char((v >> (8 * i)) & 0xff);
}

inline uint64_t getU64(const char* p)
{
    uint64_t v = 0;
    for (int i = 7; i >= 0; --i)
        v = (v << 8) | uint8_t(p[i]);
    return v;
}

inline std::string encodeTrailer(const Trailer& t)
{
    std::string out(kTrailerSize, '\0');
    std::memcpy(&out[0], kMagic, 8);
    putU64(&out[8], t.indexOffset);
    putU64(&out[16], t.indexSize);
    putU64(&out[24], t.payloadStart);
    return out;
}

// Trailer in einem Puffer suchen (die Signatur kann Füllbytes davor setzen): letztes Vorkommen der Kennung
inline bool findTrailer(const char* data, size_t size, Trailer& t)
{
    if (size < kTrailerSize)
        return false;
    for (size_t pos = size - kTrailerSize + 1; pos-- > 0;) {
        if (std::memcmp(data + pos, kMagic, 8) == 0) {
            t.indexOffset = getU64(data + pos + 8);
            t.indexSize = getU64(data + pos + 16);
            t.payloadStart = getU64(data + pos + 24);
            return true;
        }
    }
    return false;
}

// Name sicher? Nur relative Pfade ohne «..», Laufwerk, führenden Schrägstrich oder Steuerzeichen
inline bool safeName(const std::string& name)
{
    if (name.empty() || name.size() > 240 || name[0] == '/' || name[0] == '\\')
        return false;
    if (name.find(':') != std::string::npos || name.find('\\') != std::string::npos)
        return false;
    size_t start = 0;
    while (start <= name.size()) {
        const size_t end = name.find('/', start);
        const std::string part = name.substr(start, end == std::string::npos ? std::string::npos : end - start);
        if (part.empty() || part == "." || part == "..")
            return false;
        if (end == std::string::npos)
            break;
        start = end + 1;
    }
    for (unsigned char c : name)
        if (c < 0x20)
            return false;
    return true;
}

inline std::string formatIndex(const std::vector<Entry>& entries)
{
    std::string out;
    for (const Entry& e : entries) {
        out += e.name + '\t' + std::to_string(e.offset) + '\t' + std::to_string(e.stored) + '\t' + std::to_string(e.size) + '\t'
               + std::to_string(e.method) + '\t' + e.sha256 + '\t' + e.groups + '\n';
    }
    return out;
}

inline bool parseIndex(const std::string& text, std::vector<Entry>& out)
{
    out.clear();
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos)
            end = text.size();
        const std::string line = text.substr(start, end - start);
        start = end + 1;
        if (line.empty())
            continue;
        std::vector<std::string> f;
        size_t s = 0;
        while (true) {
            const size_t tab = line.find('\t', s);
            f.push_back(line.substr(s, tab == std::string::npos ? std::string::npos : tab - s));
            if (tab == std::string::npos)
                break;
            s = tab + 1;
        }
        if (f.size() != 7 || !safeName(f[0]) || f[5].size() != 64)
            return false;
        Entry e;
        e.name = f[0];
        try {
            e.offset = std::stoull(f[1]);
            e.stored = std::stoull(f[2]);
            e.size = std::stoull(f[3]);
            e.method = std::stoi(f[4]);
        } catch (...) {
            return false;
        }
        if (e.method != 0 && e.method != 1)
            return false;
        if (e.method == 0 && e.stored != e.size)
            return false;
        e.sha256 = f[5];
        e.groups = f[6];
        out.push_back(e);
    }
    return true;
}

} // namespace tgsetup
