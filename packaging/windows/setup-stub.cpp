// TANGENTA-<version>-x64-setup.exe: selbstentpackender Stub des eigenen Setups (ROKA 14.12.2026).
//
// Ohne Qt und ohne DLLs ausser denen von Windows, statisch gebaut, damit es auf einem leeren Windows 10/11 läuft.
// Das Paket hängt hinten an (Format: setup-payload.h). Abläufe:
//   setup.exe [Schalter]          Oberfläche: Teile «ui» nach %TEMP%\TANGENTA-Setup-…\ entpacken,
//                                 tangenta-setup.exe --package <setup.exe> starten, warten, aufräumen
//   setup.exe --elevated <pipe>   (vom Setup mit «runas» gestartet) alles in einen nur für Administratoren
//                                 zugänglichen Ordner unter %SystemRoot%\SystemTemp bzw. \Temp entpacken und dort
//                                 tangenta-setup.exe --worker <pipe> ausführen (Windows Installer, Modelle, «Apps»)
//   setup.exe /quiet …            still: ohne erhöhte Rechte einmal «runas» (UAC), sonst wie --elevated ohne Oberfläche
// Der erhöhte Stub liest sein Paket über die Abbilddatei des laufenden Prozesses (lässt sich nicht verändern, solange
// er läuft) und prüft den Index gegen den SHA-256 in der eigenen Ressource TGINDEX.
//
// Mit -DSETUP_HELPER entsteht tangenta-setup-helper.exe («Ändern» in «Apps», auch ohne Setup-Kopie; siehe unten).
// Mit -DSETUP_PACKER entsteht setup-pack.exe (Konsole) für tools\package-windows.ps1:
//   setup-pack.exe <stub.exe> <ziel.exe> <liste.txt>    Liste: Gruppen<TAB>Verfahren<TAB>Name<TAB>Quelldatei
//   setup-pack.exe --verify <setup.exe> <ordner>         prüft ein fertiges Paket und entpackt alles (ohne Installation)
//
// Bauen (tools\package-windows.ps1):
//   windres setup-stub.rc -O coff -o setup-stub.res
//   g++ -std=c++17 -O2 -s -static -municode -mwindows setup-stub.cpp setup-stub.res -o setup-stub.exe -lbcrypt -lcabinet -ladvapi32 -lshell32
//   g++ -std=c++17 -O2 -s -static -municode -DSETUP_PACKER setup-stub.cpp -o setup-pack.exe -lbcrypt -lcabinet -ladvapi32 -lshell32
//   windres setup-helper.rc -O coff -o setup-helper.res
//   g++ -std=c++17 -O2 -s -static -municode -mwindows -DSETUP_HELPER setup-stub.cpp setup-helper.res -o tangenta-setup-helper.exe
//       -lbcrypt -lcabinet -ladvapi32 -lshell32 -lwinhttp -lcomctl32 -lcomdlg32 -lole32 -luuid

#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <bcrypt.h>
#include <compressapi.h>
#include <sddl.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

#include "setup-payload.h"

#ifdef SETUP_HELPER
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <winhttp.h>

#include <atomic>
#include <cwchar>
#include <cwctype>
#endif

namespace {

using tgsetup::Entry;

// --- Hilfen -------------------------------------------------------------------------------------------------------

std::wstring widen(const std::string& s)
{
    if (s.empty())
        return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring out(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), &out[0], n);
    return out;
}

[[maybe_unused]] std::wstring env(const wchar_t* name)
{
    wchar_t buffer[MAX_PATH * 2];
    const DWORD n = GetEnvironmentVariableW(name, buffer, DWORD(std::size(buffer)));
    return n > 0 && n < std::size(buffer) ? std::wstring(buffer, n) : std::wstring();
}

[[maybe_unused]] std::wstring randomHex(int bytes)
{
    std::vector<unsigned char> b(static_cast<size_t>(bytes));
    BCryptGenRandom(nullptr, b.data(), ULONG(b.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    static const wchar_t hex[] = L"0123456789abcdef";
    std::wstring out;
    for (unsigned char c : b) {
        out += hex[c >> 4];
        out += hex[c & 15];
    }
    return out;
}

[[maybe_unused]] std::wstring quoteArg(const std::wstring& arg)
{
    if (!arg.empty() && arg.find_first_of(L" \t\"") == std::wstring::npos)
        return arg;
    std::wstring out = L"\"";
    size_t slashes = 0;
    for (wchar_t c : arg) {
        if (c == L'\\') {
            ++slashes;
            continue;
        }
        if (c == L'"')
            out.append(slashes * 2 + 1, L'\\');
        else
            out.append(slashes, L'\\');
        slashes = 0;
        out += c;
    }
    out.append(slashes * 2, L'\\');
    return out + L"\"";
}

class Sha256 {
public:
    Sha256()
    {
        if (BCryptOpenAlgorithmProvider(&m_alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0)
            BCryptCreateHash(m_alg, &m_hash, nullptr, 0, nullptr, 0, 0);
    }
    ~Sha256()
    {
        if (m_hash)
            BCryptDestroyHash(m_hash);
        if (m_alg)
            BCryptCloseAlgorithmProvider(m_alg, 0);
    }
    void add(const void* data, size_t size)
    {
        const auto* p = static_cast<const unsigned char*>(data);
        while (size > 0) {
            const ULONG chunk = ULONG(size > 0x40000000 ? 0x40000000 : size);
            BCryptHashData(m_hash, const_cast<PUCHAR>(p), chunk, 0);
            p += chunk;
            size -= chunk;
        }
    }
    std::string hex()
    {
        unsigned char digest[32] = {};
        BCryptFinishHash(m_hash, digest, 32, 0);
        static const char h[] = "0123456789abcdef";
        std::string out;
        for (unsigned char c : digest) {
            out += h[c >> 4];
            out += h[c & 15];
        }
        return out;
    }
    std::vector<unsigned char> raw()
    {
        std::vector<unsigned char> digest(32);
        BCryptFinishHash(m_hash, digest.data(), 32, 0);
        return digest;
    }

private:
    BCRYPT_ALG_HANDLE m_alg = nullptr;
    BCRYPT_HASH_HANDLE m_hash = nullptr;
};

struct Handle {
    HANDLE h = INVALID_HANDLE_VALUE;
    Handle() = default;
    explicit Handle(HANDLE v) : h(v) {}
    ~Handle()
    {
        if (h && h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
    }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    bool ok() const { return h && h != INVALID_HANDLE_VALUE; }
};

bool readAt(HANDLE file, uint64_t offset, void* buffer, DWORD size)
{
    LARGE_INTEGER pos;
    pos.QuadPart = LONGLONG(offset);
    if (!SetFilePointerEx(file, pos, nullptr, FILE_BEGIN))
        return false;
    DWORD done = 0;
    return ReadFile(file, buffer, size, &done, nullptr) && done == size;
}

bool writeAll(HANDLE file, const void* data, size_t size)
{
    const auto* p = static_cast<const char*>(data);
    while (size > 0) {
        const DWORD chunk = DWORD(size > (1u << 30) ? (1u << 30) : size);
        DWORD done = 0;
        if (!WriteFile(file, p, chunk, &done, nullptr) || done != chunk)
            return false;
        p += chunk;
        size -= chunk;
    }
    return true;
}

bool makeDirs(const std::wstring& path)
{
    if (path.empty())
        return false;
    const DWORD attr = GetFileAttributesW(path.c_str());
    if (attr != INVALID_FILE_ATTRIBUTES)
        return (attr & FILE_ATTRIBUTE_DIRECTORY) && !(attr & FILE_ATTRIBUTE_REPARSE_POINT);
    const size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos && slash > 2 && !makeDirs(path.substr(0, slash)))
        return false;
    return CreateDirectoryW(path.c_str(), nullptr) || GetLastError() == ERROR_ALREADY_EXISTS;
}

// Ordner samt Inhalt löschen; Verknüpfungspunkte werden nie betreten
void removeTree(const std::wstring& dir)
{
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((dir + L"\\*").c_str(), &data);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            const std::wstring name = data.cFileName;
            if (name == L"." || name == L"..")
                continue;
            const std::wstring path = dir + L"\\" + name;
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT))
                    removeTree(path);
                RemoveDirectoryW(path.c_str());
            } else {
                SetFileAttributesW(path.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(path.c_str());
            }
        } while (FindNextFileW(find, &data));
        FindClose(find);
    }
    RemoveDirectoryW(dir.c_str());
}

#ifndef SETUP_PACKER

bool isElevated()
{
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return false;
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    const bool ok = GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size) && elevation.TokenIsElevated;
    CloseHandle(token);
    return ok;
}

std::wstring modulePath()
{
    std::wstring path(32768, L'\0');
    const DWORD n = GetModuleFileNameW(nullptr, &path[0], DWORD(path.size()));
    path.resize(n);
    return path;
}

// Die Datei, aus der dieser Prozess läuft (auch wenn sie inzwischen umbenannt wurde): über den Namen des
// eingeblendeten Abbilds. Solange der Prozess läuft, kann niemand sie überschreiben.
std::wstring imagePath()
{
    using GetMappedFileNameFn = DWORD(WINAPI*)(HANDLE, LPVOID, LPWSTR, DWORD);
    auto fn = reinterpret_cast<GetMappedFileNameFn>(
        reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "K32GetMappedFileNameW")));
    if (fn) {
        wchar_t device[32768];
        const DWORD n = fn(GetCurrentProcess(), reinterpret_cast<LPVOID>(GetModuleHandleW(nullptr)), device, DWORD(std::size(device)));
        if (n > 0)
            return L"\\\\?\\GLOBALROOT" + std::wstring(device, n);
    }
    return modulePath();
}

#endif

// Ende der Paketdaten: vor der Authenticode-Signatur (Sicherheitsverzeichnis im PE-Kopf), sonst Dateiende
uint64_t payloadEnd(HANDLE file)
{
    LARGE_INTEGER size{};
    GetFileSizeEx(file, &size);
    uint64_t end = uint64_t(size.QuadPart);
    IMAGE_DOS_HEADER dos{};
    if (!readAt(file, 0, &dos, sizeof(dos)) || dos.e_magic != IMAGE_DOS_SIGNATURE)
        return end;
    IMAGE_NT_HEADERS64 nt{};
    if (!readAt(file, uint64_t(dos.e_lfanew), &nt, sizeof(nt)) || nt.Signature != IMAGE_NT_SIGNATURE)
        return end;
    if (nt.OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC && nt.OptionalHeader.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_SECURITY) {
        const IMAGE_DATA_DIRECTORY& sec = nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_SECURITY];
        if (sec.Size > 0 && sec.VirtualAddress > 0 && sec.VirtualAddress <= end)
            end = sec.VirtualAddress; // bei der Signatur ist das ein Datei-Offset
    }
    return end;
}

struct Package {
    std::wstring path;
    Handle file;
    tgsetup::Trailer trailer;
    std::vector<Entry> entries;
    std::vector<unsigned char> indexHash;
    std::string error;

    bool open(const std::wstring& p)
    {
        path = p;
        file.h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (!file.ok()) {
            error = "Paket nicht lesbar";
            return false;
        }
        const uint64_t end = payloadEnd(file.h);
        const uint64_t tail = end < 4096 ? end : 4096;
        std::string buffer(size_t(tail), '\0');
        if (!readAt(file.h, end - tail, &buffer[0], DWORD(tail)) || !tgsetup::findTrailer(buffer.data(), buffer.size(), trailer)) {
            error = "kein Paket angehängt";
            return false;
        }
        if (trailer.indexSize > (64u << 20) || trailer.payloadStart + trailer.indexOffset + trailer.indexSize > end) {
            error = "Index beschädigt";
            return false;
        }
        std::string index(size_t(trailer.indexSize), '\0');
        if (!readAt(file.h, trailer.payloadStart + trailer.indexOffset, &index[0], DWORD(index.size())) || !tgsetup::parseIndex(index, entries)) {
            error = "Index unlesbar";
            return false;
        }
        Sha256 h;
        h.add(index.data(), index.size());
        indexHash = h.raw();
        for (const Entry& e : entries)
            if (trailer.payloadStart + e.offset + e.stored > end) {
                error = "Eintrag ausserhalb des Pakets: " + e.name;
                return false;
            }
        return true;
    }

    // Stimmt der Index mit dem SHA-256 aus der Ressource dieses Programms überein?
    // module: nullptr = dieses Programm, sonst ein als Daten geladenes (Prüfung im Packer)
    bool matchesOwnResource(HMODULE module = nullptr)
    {
        HRSRC res = FindResourceW(module, L"TGINDEX", reinterpret_cast<LPCWSTR>(RT_RCDATA));
        if (!res || SizeofResource(module, res) != 32)
            return false;
        const void* data = LockResource(LoadResource(module, res));
        return data && std::memcmp(data, indexHash.data(), 32) == 0;
    }

    // Eintrag nach dir\name entpacken und prüfen
    bool extract(const Entry& e, const std::wstring& dir)
    {
        std::wstring target = dir;
        for (wchar_t c : widen(e.name))
            target += c == L'/' ? L'\\' : c;
        const size_t slash = target.find_last_of(L'\\');
        if (!makeDirs(target.substr(0, slash))) {
            error = "Ordner nicht anlegbar für " + e.name;
            return false;
        }
        Handle out(CreateFileW(target.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr));
        if (!out.ok()) {
            error = "nicht schreibbar: " + e.name;
            return false;
        }
        Sha256 h;
        const uint64_t start = trailer.payloadStart + e.offset;
        if (e.method == 0) {
            std::vector<char> buffer(4u << 20);
            uint64_t done = 0;
            while (done < e.size) {
                const DWORD chunk = DWORD(std::min<uint64_t>(buffer.size(), e.size - done));
                if (!readAt(file.h, start + done, buffer.data(), chunk) || !writeAll(out.h, buffer.data(), chunk)) {
                    error = "Lesefehler bei " + e.name;
                    return false;
                }
                h.add(buffer.data(), chunk);
                done += chunk;
            }
        } else {
            if (e.stored > (512u << 20) || e.size > (1024u << 20)) {
                error = "Eintrag zu gross: " + e.name;
                return false;
            }
            std::vector<char> packed(size_t(e.stored));
            std::vector<char> raw(size_t(e.size) + 1);
            DECOMPRESSOR_HANDLE d = nullptr;
            SIZE_T produced = 0;
            const bool ok = readAt(file.h, start, packed.data(), DWORD(packed.size()))
                            && CreateDecompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &d)
                            && Decompress(d, packed.data(), packed.size(), raw.data(), e.size, &produced) && produced == e.size;
            if (d)
                CloseDecompressor(d);
            if (!ok || !writeAll(out.h, raw.data(), size_t(e.size))) {
                error = "Entpacken fehlgeschlagen: " + e.name;
                return false;
            }
            h.add(raw.data(), size_t(e.size));
        }
        if (h.hex() != e.sha256) {
            error = "Prüfsumme falsch: " + e.name;
            return false;
        }
        return true;
    }

    bool extractGroup(const std::wstring& dir, bool uiOnly)
    {
        for (const Entry& e : entries)
            if (!uiOnly || e.groups == "ui")
                if (!extract(e, dir))
                    return false;
        return true;
    }
};

#ifndef SETUP_PACKER

bool germanUi() { return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_GERMAN; }

void showError(const std::string& detail)
{
    const std::wstring text = (germanUi() ? L"Das Setup ist unvollständig oder beschädigt. Bitte laden Sie es neu von tangenta.ch herunter.\n\n"
                                          : L"The setup is incomplete or damaged. Please download it again from tangenta.ch.\n\n")
                              + widen(detail);
    MessageBoxW(nullptr, text.c_str(), L"TANGENTA Setup", MB_OK | MB_ICONERROR);
}

// Ordner, den nur SYSTEM und Administratoren lesen und schreiben (für den erhöhten Teil)
std::wstring secureFolder()
{
    std::wstring base = env(L"SystemRoot");
    if (base.empty())
        base = L"C:\\Windows";
    const DWORD attr = GetFileAttributesW((base + L"\\SystemTemp").c_str());
    base += (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY)) ? L"\\SystemTemp" : L"\\Temp";
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)", SDDL_REVISION_1, &sd, nullptr))
        return {};
    SECURITY_ATTRIBUTES sa{sizeof(sa), sd, FALSE};
    std::wstring dir;
    for (int attempt = 0; attempt < 8; ++attempt) {
        dir = base + L"\\TANGENTA-" + randomHex(8);
        if (CreateDirectoryW(dir.c_str(), &sa))
            break;
        dir.clear();
    }
    LocalFree(sd);
    return dir;
}

std::wstring userTempFolder()
{
    wchar_t temp[MAX_PATH + 1];
    const DWORD n = GetTempPathW(MAX_PATH + 1, temp);
    std::wstring base(temp, n);
    if (!base.empty() && base.back() == L'\\')
        base.pop_back();
    for (int attempt = 0; attempt < 8; ++attempt) {
        const std::wstring dir = base + L"\\TANGENTA-Setup-" + randomHex(6);
        if (CreateDirectoryW(dir.c_str(), nullptr))
            return dir;
    }
    return {};
}

DWORD runAndWait(const std::wstring& exe, const std::wstring& args, const std::wstring& dir)
{
    std::wstring command = quoteArg(exe) + (args.empty() ? L"" : L" " + args);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.c_str(), &command[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, dir.c_str(), &si, &pi))
        return 1603;
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1603;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return code;
}

// Nach dem Ende diesen Ordner (samt dieser exe) löschen: ein verstecktes cmd wartet kurz und räumt auf
void deleteAfterExit(const std::wstring& dir)
{
    std::wstring cmd = env(L"ComSpec");
    if (cmd.empty())
        cmd = L"C:\\Windows\\System32\\cmd.exe";
    std::wstring command = quoteArg(cmd) + L" /c ping -n 3 127.0.0.1 >nul & rmdir /s /q " + quoteArg(dir);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    // Arbeitsordner = übergeordneter Ordner: mit dem geerbten (dem zu löschenden) entfernte rmdir nur den Inhalt,
    // ein leerer TANGENTA-Setup-…-Ordner blieb in %TEMP% (Test-VM 14.12.)
    const std::wstring parent = dir.substr(0, dir.find_last_of(L'\\'));
    if (CreateProcessW(cmd.c_str(), &command[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, parent.c_str(), &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

bool startsWithI(const std::wstring& s, const std::wstring& prefix)
{
    return s.size() >= prefix.size() && CompareStringOrdinal(s.c_str(), int(prefix.size()), prefix.c_str(), int(prefix.size()), TRUE) == CSTR_EQUAL;
}

bool isSwitch(const std::wstring& a, std::initializer_list<const wchar_t*> names)
{
    for (const wchar_t* n : names)
        if (CompareStringOrdinal(a.c_str(), -1, n, -1, TRUE) == CSTR_EQUAL)
            return true;
    return false;
}

#endif // !SETUP_PACKER

} // namespace

#ifdef SETUP_PACKER

// --- Packer ---------------------------------------------------------------------------------------------------------

int wmain(int argc, wchar_t** argv)
{
    // Prüfen (Paketbau, Tests): Index gegen die Ressource, alle Einträge entpacken und Prüfsummen vergleichen
    if (argc == 4 && std::wstring(argv[1]) == L"--verify") {
        Package package;
        if (!package.open(argv[2])) {
            std::fprintf(stderr, "Paket: %s\n", package.error.c_str());
            return 1;
        }
        HMODULE module = LoadLibraryExW(argv[2], nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        const bool resource = module && package.matchesOwnResource(module);
        if (module)
            FreeLibrary(module);
        if (!resource) {
            std::fputs("Index passt nicht zur Ressource TGINDEX\n", stderr);
            return 1;
        }
        std::wstring dir = argv[3];
        if (!dir.empty() && dir.back() != L'\\')
            dir += L'\\';
        if (!makeDirs(dir.substr(0, dir.size() - 1)) || !package.extractGroup(dir, false)) {
            std::fprintf(stderr, "Entpacken: %s\n", package.error.c_str());
            return 1;
        }
        uint64_t raw = 0, stored = 0;
        for (const Entry& e : package.entries) {
            raw += e.size;
            stored += e.stored;
        }
        std::printf("%zu Einträge geprüft, %llu Byte (%llu gespeichert)\n", package.entries.size(), static_cast<unsigned long long>(raw),
                    static_cast<unsigned long long>(stored));
        return 0;
    }
    if (argc != 4) {
        std::fputs("setup-pack <stub.exe> <ziel.exe> <liste.txt>\n"
                   "setup-pack --verify <setup.exe> <ordner>\n", stderr);
        return 2;
    }
    const std::wstring stub = argv[1], target = argv[2], list = argv[3];
    // Liste lesen
    Handle lf(CreateFileW(list.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr));
    if (!lf.ok()) {
        std::fputs("Liste nicht lesbar\n", stderr);
        return 1;
    }
    LARGE_INTEGER ls{};
    GetFileSizeEx(lf.h, &ls);
    std::string text(size_t(ls.QuadPart), '\0');
    readAt(lf.h, 0, &text[0], DWORD(text.size()));
    if (text.size() >= 3 && text.compare(0, 3, "\xEF\xBB\xBF") == 0)
        text.erase(0, 3);
    // Daten in eine Zwischendatei neben dem Ziel
    const std::wstring dataPath = target + L".data";
    Handle data(CreateFileW(dataPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr));
    if (!data.ok()) {
        std::fputs("Zwischendatei nicht anlegbar\n", stderr);
        return 1;
    }
    std::vector<Entry> entries;
    uint64_t offset = 0;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos)
            end = text.size();
        std::string line = text.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        std::vector<std::string> f;
        size_t s = 0;
        for (int i = 0; i < 3; ++i) {
            const size_t tab = line.find('\t', s);
            if (tab == std::string::npos)
                break;
            f.push_back(line.substr(s, tab - s));
            s = tab + 1;
        }
        f.push_back(line.substr(s));
        if (f.size() != 4 || !tgsetup::safeName(f[2])) {
            std::fprintf(stderr, "Zeile ungültig: %s\n", line.c_str());
            return 1;
        }
        Entry e;
        e.groups = f[0];
        e.method = std::atoi(f[1].c_str());
        e.name = f[2];
        Handle src(CreateFileW(widen(f[3]).c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr));
        if (!src.ok()) {
            std::fprintf(stderr, "Quelle fehlt: %s\n", f[3].c_str());
            return 1;
        }
        LARGE_INTEGER size{};
        GetFileSizeEx(src.h, &size);
        e.size = uint64_t(size.QuadPart);
        e.offset = offset;
        Sha256 h;
        if (e.method == 1 && e.size < (256u << 20)) {
            std::vector<char> raw(size_t(e.size));
            if (e.size && !readAt(src.h, 0, raw.data(), DWORD(raw.size())))
                return 1;
            h.add(raw.data(), raw.size());
            COMPRESSOR_HANDLE c = nullptr;
            SIZE_T needed = 0;
            std::vector<char> packed;
            bool ok = CreateCompressor(COMPRESS_ALGORITHM_LZMS, nullptr, &c);
            if (ok) {
                Compress(c, raw.data(), raw.size(), nullptr, 0, &needed);
                packed.resize(needed);
                ok = Compress(c, raw.data(), raw.size(), packed.data(), packed.size(), &needed);
                CloseCompressor(c);
            }
            if (!ok || needed >= raw.size()) { // lohnt nicht: roh speichern
                e.method = 0;
                writeAll(data.h, raw.data(), raw.size());
                e.stored = e.size;
            } else {
                writeAll(data.h, packed.data(), needed);
                e.stored = needed;
            }
        } else {
            e.method = 0;
            std::vector<char> buffer(4u << 20);
            uint64_t done = 0;
            while (done < e.size) {
                const DWORD chunk = DWORD(std::min<uint64_t>(buffer.size(), e.size - done));
                if (!readAt(src.h, done, buffer.data(), chunk) || !writeAll(data.h, buffer.data(), chunk))
                    return 1;
                h.add(buffer.data(), chunk);
                done += chunk;
            }
            e.stored = e.size;
        }
        e.sha256 = h.hex();
        offset += e.stored;
        entries.push_back(e);
    }
    const std::string index = tgsetup::formatIndex(entries);
    Sha256 ih;
    ih.add(index.data(), index.size());
    std::vector<unsigned char> indexHash = ih.raw();
    // Stub kopieren und den Index-Hash als Ressource eintragen (vor dem Anhängen: UpdateResource kürzt Anhänge)
    if (!CopyFileW(stub.c_str(), target.c_str(), FALSE)) {
        std::fputs("Stub nicht kopierbar\n", stderr);
        return 1;
    }
    HANDLE update = BeginUpdateResourceW(target.c_str(), FALSE);
    if (!update || !UpdateResourceW(update, reinterpret_cast<LPCWSTR>(RT_RCDATA), L"TGINDEX", MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL),
                                    indexHash.data(), DWORD(indexHash.size()))
        || !EndUpdateResourceW(update, FALSE)) {
        std::fputs("Ressource nicht schreibbar\n", stderr);
        return 1;
    }
    Handle out(CreateFileW(target.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr));
    LARGE_INTEGER stubSize{};
    GetFileSizeEx(out.h, &stubSize);
    LARGE_INTEGER zero{};
    SetFilePointerEx(out.h, zero, nullptr, FILE_END);
    std::vector<char> buffer(4u << 20);
    uint64_t done = 0;
    while (done < offset) {
        const DWORD chunk = DWORD(std::min<uint64_t>(buffer.size(), offset - done));
        if (!readAt(data.h, done, buffer.data(), chunk) || !writeAll(out.h, buffer.data(), chunk))
            return 1;
        done += chunk;
    }
    tgsetup::Trailer t;
    t.indexOffset = offset;
    t.indexSize = index.size();
    t.payloadStart = uint64_t(stubSize.QuadPart);
    const std::string trailer = tgsetup::encodeTrailer(t);
    if (!writeAll(out.h, index.data(), index.size()) || !writeAll(out.h, trailer.data(), trailer.size()))
        return 1;
    // Länge auf ein Vielfaches von 8 (Authenticode hängt die Signatur ausgerichtet an)
    const uint64_t total = uint64_t(stubSize.QuadPart) + offset + index.size() + trailer.size();
    if (total % 8)
        writeAll(out.h, "\0\0\0\0\0\0\0\0", size_t(8 - total % 8));
    CloseHandle(data.h);
    data.h = INVALID_HANDLE_VALUE;
    DeleteFileW(dataPath.c_str());
    std::printf("%zu Einträge, %llu Byte Daten\n", entries.size(), static_cast<unsigned long long>(offset));
    return 0;
}

#elif defined(SETUP_HELPER)

// --- Hilfsprogramm für «Ändern» in «Apps» (tangenta-setup-helper.exe) ----------------------------------------------
// Liegt im Setup-Zwischenspeicher %ProgramData%\TANGENTA-Setup und steht in «Apps» als «Ändern». Liegt dort die Kopie
// des Setups, startet es diese. Sonst (Kopie abgewählt, ROKA 15.12.2026) fragt es nach dem Setup derselben Version oder
// lädt es herunter, prüft den SHA-256 gegen den beim Installieren gespeicherten Wert und startet es (als Benutzer; die
// Administratorrechte holt das Setup selbst). Ein geladenes Setup läuft mit --clean-room und löscht seinen Ordner.

#ifndef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
#define WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY 4
#endif

namespace {

struct SetupInfo {
    std::wstring version, file, sha256, url;
    uint64_t bytes = 0;
};

struct HelperTexts {
    const wchar_t* heading;
    const wchar_t* body;
    const wchar_t* choose;
    const wchar_t* download;
    const wchar_t* downloading;
    const wchar_t* progress;
    const wchar_t* wrongFile;
    const wchar_t* badDownload;
    const wchar_t* failed;
    const wchar_t* noInfo;
    const wchar_t* startFailed;
    const wchar_t* filter;
    const wchar_t* chooseTitle;
};

const HelperTexts kGerman = {
    L"Setup von TANGENTA {v} benötigt",
    L"Für «Ändern» und «Reparieren» braucht TANGENTA das Setup der installierten Version {v}. Es wurde beim Installieren "
    L"nicht aufbewahrt.\n\nWählen Sie die Datei {f} aus, oder laden Sie sie herunter. Die Datei wird anhand ihrer "
    L"Prüfsumme (SHA-256) geprüft.",
    L"Setup-Datei auswählen …\nZum Beispiel aus dem Ordner «Downloads»",
    L"Herunterladen ({s})\nvon {h}",
    L"Setup von TANGENTA {v} wird heruntergeladen …",
    L"{a} von {b}",
    L"Die gewählte Datei ist nicht das Setup von TANGENTA {v}: die Prüfsumme stimmt nicht.\n\nBitte wählen Sie die Datei "
    L"{f}, oder laden Sie sie herunter.",
    L"Die heruntergeladene Datei ist nicht das Setup von TANGENTA {v}: die Prüfsumme stimmt nicht. Bitte versuchen Sie es "
    L"später noch einmal, oder wählen Sie die Datei aus.",
    L"Das Setup liess sich nicht herunterladen. Prüfen Sie die Internetverbindung, oder wählen Sie die Datei aus.\n\n{e}",
    L"Die Angaben zum Setup fehlen. Bitte laden Sie das Setup von TANGENTA von tangenta.ch herunter und starten Sie es: "
    L"es bietet «Ändern», «Reparieren» und «Entfernen» an.",
    L"Das Setup liess sich nicht starten.\n\n{e}",
    L"Setup von TANGENTA (*.exe)",
    L"Setup von TANGENTA {v} auswählen",
};

const HelperTexts kEnglish = {
    L"Setup of TANGENTA {v} needed",
    L"To change or repair TANGENTA, the setup of the installed version {v} is needed. It was not kept during the "
    L"installation.\n\nChoose the file {f} or download it. The file is verified by its checksum (SHA-256).",
    L"Choose setup file …\nfor example from the Downloads folder",
    L"Download ({s})\nfrom {h}",
    L"Downloading the setup of TANGENTA {v} …",
    L"{a} of {b}",
    L"The chosen file is not the setup of TANGENTA {v}: the checksum does not match.\n\nPlease choose the file {f} or "
    L"download it.",
    L"The downloaded file is not the setup of TANGENTA {v}: the checksum does not match. Please try again later or choose "
    L"the file.",
    L"The setup could not be downloaded. Check the internet connection or choose the file.\n\n{e}",
    L"The setup information is missing. Please download the TANGENTA setup from tangenta.ch and run it: it offers "
    L"Change, Repair and Remove.",
    L"The setup could not be started.\n\n{e}",
    L"TANGENTA setup (*.exe)",
    L"Choose the setup of TANGENTA {v}",
};

const HelperTexts& helperTexts() { return germanUi() ? kGerman : kEnglish; }

std::wstring fill(std::wstring text, std::initializer_list<std::pair<const wchar_t*, std::wstring>> values)
{
    for (const auto& [key, value] : values)
        for (size_t at = text.find(key); at != std::wstring::npos; at = text.find(key, at + value.size()))
            text.replace(at, wcslen(key), value);
    return text;
}

std::wstring megabytes(uint64_t bytes)
{
    return std::to_wstring((bytes + 512 * 1024) / (1024 * 1024)) + L" MB";
}

std::wstring regText(HKEY key, const wchar_t* name)
{
    DWORD type = 0, size = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &size) != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ) || size == 0)
        return {};
    std::wstring out(size / sizeof(wchar_t) + 1, L'\0');
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(&out[0]), &size) != ERROR_SUCCESS)
        return {};
    out.resize(wcsnlen(out.c_str(), out.size()));
    return out;
}

SetupInfo readSetupInfo()
{
    SetupInfo info;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\TANGENTA", 0,
                      KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
        return info;
    info.version = regText(key, L"DisplayVersion");
    info.file = regText(key, L"SetupFile");
    info.sha256 = regText(key, L"SetupSha256");
    info.url = regText(key, L"SetupUrl");
    info.bytes = _wcstoui64(regText(key, L"SetupBytes").c_str(), nullptr, 10);
    RegCloseKey(key);
    for (wchar_t& c : info.sha256)
        c = wchar_t(towlower(c));
    if (info.file.empty())
        info.file = L"TANGENTA-" + info.version + L"-x64-setup.exe";
    return info;
}

std::wstring hashFile(const std::wstring& path)
{
    Handle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
    if (!file.ok())
        return {};
    Sha256 h;
    std::vector<unsigned char> buffer(1 << 20);
    DWORD got = 0;
    while (ReadFile(file.h, buffer.data(), DWORD(buffer.size()), &got, nullptr) && got > 0)
        h.add(buffer.data(), got);
    return widen(h.hex());
}

std::wstring hostOf(const std::wstring& url)
{
    const size_t start = url.find(L"://");
    if (start == std::wstring::npos)
        return url;
    const size_t end = url.find_first_of(L"/:?", start + 3);
    return url.substr(start + 3, end == std::wstring::npos ? std::wstring::npos : end - start - 3);
}

void message(const std::wstring& heading, const std::wstring& text, PCWSTR icon)
{
    TASKDIALOGCONFIG c{};
    c.cbSize = sizeof(c);
    c.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_POSITION_RELATIVE_TO_WINDOW;
    c.pszWindowTitle = L"TANGENTA";
    c.pszMainIcon = icon;
    c.pszMainInstruction = heading.c_str();
    c.pszContent = text.c_str();
    c.dwCommonButtons = TDCBF_OK_BUTTON;
    TaskDialogIndirect(&c, nullptr, nullptr, nullptr);
}

enum : int { kChoose = 1001, kDownload = 1002 };

int askSource(HINSTANCE instance, const SetupInfo& info, const HelperTexts& t)
{
    const std::wstring heading = fill(t.heading, {{L"{v}", info.version}});
    const std::wstring body = fill(t.body, {{L"{v}", info.version}, {L"{f}", info.file}});
    const std::wstring choose = t.choose;
    const std::wstring download = fill(t.download, {{L"{s}", megabytes(info.bytes)}, {L"{h}", hostOf(info.url)}});
    std::vector<TASKDIALOG_BUTTON> buttons{{kChoose, choose.c_str()}};
    if (!info.url.empty())
        buttons.push_back({kDownload, download.c_str()});
    const std::wstring title = L"TANGENTA " + info.version;
    TASKDIALOGCONFIG c{};
    c.cbSize = sizeof(c);
    c.hInstance = instance;
    c.dwFlags = TDF_USE_COMMAND_LINKS | TDF_ALLOW_DIALOG_CANCELLATION;
    c.pszWindowTitle = title.c_str();
    c.pszMainIcon = MAKEINTRESOURCEW(1);
    c.pszMainInstruction = heading.c_str();
    c.pszContent = body.c_str();
    c.cButtons = UINT(buttons.size());
    c.pButtons = buttons.data();
    c.dwCommonButtons = TDCBF_CANCEL_BUTTON;
    int pressed = IDCANCEL;
    if (FAILED(TaskDialogIndirect(&c, &pressed, nullptr, nullptr)))
        return IDCANCEL;
    return pressed;
}

std::wstring chooseFile(const SetupInfo& info, const HelperTexts& t)
{
    std::vector<wchar_t> file(32768, L'\0');
    std::copy(info.file.begin(), info.file.end(), file.begin());
    std::wstring filter = t.filter;
    filter += L'\0';
    filter += L"*.exe";
    filter += L'\0';
    filter += L'\0';
    const std::wstring title = fill(t.chooseTitle, {{L"{v}", info.version}});
    PWSTR downloads = nullptr;
    SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &downloads);
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = filter.c_str();
    ofn.lpstrFile = file.data();
    ofn.nMaxFile = DWORD(file.size());
    ofn.lpstrInitialDir = downloads;
    ofn.lpstrTitle = title.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER | OFN_DONTADDTORECENT;
    const bool ok = GetOpenFileNameW(&ofn);
    if (downloads)
        CoTaskMemFree(downloads);
    return ok ? std::wstring(file.data()) : std::wstring();
}

struct Download {
    std::wstring url, target, version, progressText;
    const HelperTexts* t = nullptr;
    uint64_t expected = 0;
    std::atomic<uint64_t> got{0};
    std::atomic<uint64_t> total{0};
    std::atomic<bool> cancel{false};
    std::atomic<bool> finished{false};
    bool ok = false;
    std::wstring error;
    HANDLE thread = nullptr;
};

bool httpGet(Download& d)
{
    URL_COMPONENTSW uc{};
    uc.dwStructSize = sizeof(uc);
    std::vector<wchar_t> host(512), path(8192), extra(4096);
    uc.lpszHostName = host.data();
    uc.dwHostNameLength = DWORD(host.size());
    uc.lpszUrlPath = path.data();
    uc.dwUrlPathLength = DWORD(path.size());
    uc.lpszExtraInfo = extra.data();
    uc.dwExtraInfoLength = DWORD(extra.size());
    if (!WinHttpCrackUrl(d.url.c_str(), 0, 0, &uc)) {
        d.error = L"URL: " + d.url;
        return false;
    }
    HINTERNET session = WinHttpOpen(L"TANGENTA-Setup-Helper", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) // vor Windows 8.1
        session = WinHttpOpen(L"TANGENTA-Setup-Helper", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) {
        d.error = L"WinHttpOpen " + std::to_wstring(GetLastError());
        return false;
    }
    WinHttpSetTimeouts(session, 30000, 30000, 30000, 60000);
    bool ok = false;
    HINTERNET connect = WinHttpConnect(session, host.data(), uc.nPort, 0);
    const std::wstring object = std::wstring(path.data()) + extra.data();
    HINTERNET request = connect ? WinHttpOpenRequest(connect, L"GET", object.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                     uc.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)
                                : nullptr;
    if (request && WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)
        && WinHttpReceiveResponse(request, nullptr)) {
        DWORD status = 0, size = sizeof(status);
        WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
                            WINHTTP_NO_HEADER_INDEX);
        if (status != 200) {
            d.error = L"HTTP " + std::to_wstring(status) + L" " + d.url;
        } else {
            wchar_t length[32] = {};
            DWORD lengthSize = sizeof(length);
            if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, length, &lengthSize, WINHTTP_NO_HEADER_INDEX))
                d.total = _wcstoui64(length, nullptr, 10);
            Handle out(CreateFileW(d.target.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
            if (!out.ok()) {
                d.error = L"CreateFile " + std::to_wstring(GetLastError());
            } else {
                std::vector<char> buffer(256 * 1024);
                ok = true;
                while (!d.cancel) {
                    DWORD n = 0;
                    if (!WinHttpReadData(request, buffer.data(), DWORD(buffer.size()), &n)) {
                        d.error = L"WinHttpReadData " + std::to_wstring(GetLastError());
                        ok = false;
                        break;
                    }
                    if (n == 0)
                        break;
                    if (!writeAll(out.h, buffer.data(), n)) {
                        d.error = L"WriteFile " + std::to_wstring(GetLastError());
                        ok = false;
                        break;
                    }
                    d.got += n;
                }
                ok = ok && !d.cancel;
            }
        }
    } else {
        d.error = L"WinHTTP " + std::to_wstring(GetLastError()) + L" " + d.url;
    }
    if (request)
        WinHttpCloseHandle(request);
    if (connect)
        WinHttpCloseHandle(connect);
    WinHttpCloseHandle(session);
    return ok;
}

DWORD WINAPI downloadThread(void* p)
{
    auto* d = static_cast<Download*>(p);
    d->ok = httpGet(*d);
    d->finished = true;
    return 0;
}

HRESULT CALLBACK downloadCallback(HWND hwnd, UINT msg, WPARAM wParam, LPARAM, LONG_PTR ref)
{
    auto* d = reinterpret_cast<Download*>(ref);
    switch (msg) {
    case TDN_CREATED:
        SendMessageW(hwnd, TDM_SET_PROGRESS_BAR_RANGE, 0, MAKELPARAM(0, 1000));
        d->thread = CreateThread(nullptr, 0, downloadThread, d, 0, nullptr);
        if (!d->thread) {
            d->error = L"CreateThread " + std::to_wstring(GetLastError());
            d->finished = true;
        }
        break;
    case TDN_TIMER: {
        const uint64_t total = d->total ? d->total.load() : d->expected;
        const uint64_t got = d->got;
        if (total > 0)
            SendMessageW(hwnd, TDM_SET_PROGRESS_BAR_POS, WPARAM(std::min<uint64_t>(1000, got * 1000 / total)), 0);
        d->progressText = fill(d->t->progress, {{L"{a}", megabytes(got)}, {L"{b}", megabytes(total)}});
        SendMessageW(hwnd, TDM_UPDATE_ELEMENT_TEXT, TDE_CONTENT, reinterpret_cast<LPARAM>(d->progressText.c_str()));
        if (d->finished)
            SendMessageW(hwnd, TDM_CLICK_BUTTON, IDCANCEL, 0);
        break;
    }
    case TDN_BUTTON_CLICKED:
        if (wParam == IDCANCEL && !d->finished)
            d->cancel = true;
        break;
    default:
        break;
    }
    return S_OK;
}

// Laden mit Fortschritt; true nur, wenn die Datei vollständig da ist
bool downloadSetup(HINSTANCE instance, Download& d)
{
    const std::wstring heading = fill(d.t->downloading, {{L"{v}", d.version}});
    d.progressText = fill(d.t->progress, {{L"{a}", megabytes(0)}, {L"{b}", megabytes(d.expected)}}) + L"            ";
    const std::wstring title = L"TANGENTA " + d.version;
    TASKDIALOGCONFIG c{};
    c.cbSize = sizeof(c);
    c.hInstance = instance;
    c.dwFlags = TDF_SHOW_PROGRESS_BAR | TDF_CALLBACK_TIMER | TDF_ALLOW_DIALOG_CANCELLATION;
    c.pszWindowTitle = title.c_str();
    c.pszMainIcon = MAKEINTRESOURCEW(1);
    c.pszMainInstruction = heading.c_str();
    c.pszContent = d.progressText.c_str();
    c.dwCommonButtons = TDCBF_CANCEL_BUTTON;
    c.pfCallback = downloadCallback;
    c.lpCallbackData = reinterpret_cast<LONG_PTR>(&d);
    c.cxWidth = 260;
    TaskDialogIndirect(&c, nullptr, nullptr, nullptr);
    if (!d.finished)
        d.cancel = true;
    if (d.thread) {
        WaitForSingleObject(d.thread, INFINITE);
        CloseHandle(d.thread);
    }
    return d.ok;
}

bool launch(const std::wstring& exe, const std::wstring& params, const HelperTexts& t)
{
    wchar_t temp[MAX_PATH + 1] = {};
    GetTempPathW(MAX_PATH + 1, temp);
    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOASYNC;
    info.lpVerb = L"open";
    info.lpFile = exe.c_str();
    info.lpParameters = params.c_str();
    info.lpDirectory = temp;
    info.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&info))
        return true;
    const DWORD error = GetLastError();
    if (error != ERROR_CANCELLED)
        message(L"TANGENTA", fill(t.startFailed, {{L"{e}", std::to_wstring(error) + L" " + exe}}), TD_ERROR_ICON);
    return false;
}

} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR, int)
{
    // Keine DLLs aus dem eigenen Ordner laden: nur System32
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::wstring passThrough;
    for (int i = 1; i < argc; ++i)
        passThrough += (passThrough.empty() ? L"" : L" ") + quoteArg(argv[i]);
    LocalFree(argv);
    if (passThrough.empty())
        passThrough = L"--modify";

    const HelperTexts& t = helperTexts();
    const std::wstring self = modulePath();
    const std::wstring dir = self.substr(0, self.find_last_of(L'\\'));
    const SetupInfo info = readSetupInfo();
    if (info.version.empty()) {
        message(L"TANGENTA", t.noInfo, TD_WARNING_ICON);
        return 1605;
    }
    // Kopie vorhanden: diese starten (sie kopiert sich für Ändern/Entfernen selbst nach %TEMP%)
    const std::wstring cached = dir + L"\\TANGENTA-" + info.version + L"-x64-setup.exe";
    if (GetFileAttributesW(cached.c_str()) != INVALID_FILE_ATTRIBUTES)
        return launch(cached, passThrough, t) ? 0 : 1603;
    if (info.sha256.size() != 64) {
        message(L"TANGENTA", t.noInfo, TD_WARNING_ICON);
        return 1605;
    }
    for (;;) {
        const int choice = askSource(instance, info, t);
        if (choice == kChoose) {
            const std::wstring file = chooseFile(info, t);
            if (file.empty())
                continue;
            HCURSOR previous = SetCursor(LoadCursorW(nullptr, IDC_WAIT));
            const std::wstring hash = hashFile(file);
            SetCursor(previous);
            if (hash != info.sha256) {
                message(fill(t.heading, {{L"{v}", info.version}}), fill(t.wrongFile, {{L"{v}", info.version}, {L"{f}", info.file}}), TD_WARNING_ICON);
                continue;
            }
            return launch(file, passThrough, t) ? 0 : 1603;
        }
        if (choice == kDownload) {
            const std::wstring folder = userTempFolder();
            if (folder.empty())
                continue;
            Download d;
            d.url = info.url;
            d.target = folder + L"\\" + info.file;
            d.version = info.version;
            d.expected = info.bytes;
            d.t = &t;
            const bool loaded = downloadSetup(instance, d);
            if (loaded && hashFile(d.target) == info.sha256)
                return launch(d.target, L"--clean-room " + passThrough, t) ? 0 : 1603;
            removeTree(folder);
            if (loaded)
                message(fill(t.heading, {{L"{v}", info.version}}), fill(t.badDownload, {{L"{v}", info.version}}), TD_WARNING_ICON);
            else if (!d.cancel)
                message(fill(t.heading, {{L"{v}", info.version}}), fill(t.failed, {{L"{e}", d.error}}), TD_ERROR_ICON);
            continue;
        }
        return 1602;
    }
}

#else

// --- Stub -----------------------------------------------------------------------------------------------------------

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
    // Keine DLLs aus dem Ordner des Setups laden (Downloads-Ordner): nur System32
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::vector<std::wstring> args;
    for (int i = 1; i < argc; ++i)
        args.push_back(argv[i]);
    LocalFree(argv);

    std::wstring pipe;
    bool quiet = false, cleanRoom = false, fromCacheAction = false;
    std::wstring passThrough;
    for (size_t i = 0; i < args.size(); ++i) {
        const std::wstring& a = args[i];
        if (isSwitch(a, {L"--elevated"}) && i + 1 < args.size()) {
            pipe = args[++i];
            continue;
        }
        if (isSwitch(a, {L"--clean-room"})) {
            cleanRoom = true;
            continue;
        }
        if (isSwitch(a, {L"/quiet", L"/q", L"/qn", L"--quiet", L"-q", L"/silent", L"/s"}))
            quiet = true;
        if (isSwitch(a, {L"--uninstall", L"/uninstall", L"--modify", L"/modify"}))
            fromCacheAction = true;
        passThrough += (passThrough.empty() ? L"" : L" ") + quoteArg(a);
    }

    const std::wstring self = modulePath();
    // Aus dem Setup-Zwischenspeicher gestartet («Apps» > Ändern/Deinstallieren) mit Oberfläche: Kopie nach %TEMP%
    // starten und sofort enden, damit das Entfernen den Zwischenspeicher löschen kann
    const std::wstring cache = env(L"ProgramData") + L"\\TANGENTA-Setup\\";
    if (!quiet && pipe.empty() && !cleanRoom && fromCacheAction && startsWithI(self, cache)) {
        const std::wstring dir = userTempFolder();
        const std::wstring copy = dir + self.substr(self.find_last_of(L'\\'));
        if (!dir.empty() && CopyFileW(imagePath().c_str(), copy.c_str(), TRUE)) {
            std::wstring command = quoteArg(copy) + L" --clean-room " + passThrough;
            STARTUPINFOW si{};
            si.cb = sizeof(si);
            PROCESS_INFORMATION pi{};
            if (CreateProcessW(copy.c_str(), &command[0], nullptr, nullptr, FALSE, 0, nullptr, dir.c_str(), &si, &pi)) {
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                return 0;
            }
        }
    }

    // Still ohne erhöhte Rechte: sich selbst einmal mit «runas» starten (Windows fragt nach)
    if (quiet && pipe.empty() && !isElevated()) {
        SHELLEXECUTEINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
        info.lpVerb = L"runas";
        info.lpFile = self.c_str();
        info.lpParameters = passThrough.c_str();
        info.nShow = SW_HIDE;
        if (!ShellExecuteExW(&info) || !info.hProcess)
            return GetLastError() == ERROR_CANCELLED ? 1602 : 1603;
        WaitForSingleObject(info.hProcess, INFINITE);
        DWORD code = 1603;
        GetExitCodeProcess(info.hProcess, &code);
        CloseHandle(info.hProcess);
        return int(code);
    }

    const bool elevatedRun = !pipe.empty() || quiet;
    Package package;
    if (!package.open(elevatedRun ? imagePath() : self)) {
        if (!elevatedRun)
            showError(package.error);
        return 1603;
    }
    if (elevatedRun && !package.matchesOwnResource())
        return 1603; // Paket passt nicht zu diesem Programm: nichts mit Administratorrechten ausführen

    if (elevatedRun) {
        if (!isElevated())
            return 1603;
        const std::wstring dir = secureFolder();
        if (dir.empty() || !package.extractGroup(dir + L"\\", false)) {
            if (!dir.empty())
                removeTree(dir);
            return 1603;
        }
        std::wstring workerArgs = quiet && pipe.empty() ? L"--worker-quiet " : L"--worker " + quoteArg(pipe) + L" ";
        workerArgs += L"--package " + quoteArg(imagePath()) + L" --payload " + quoteArg(dir) + L" " + passThrough;
        const DWORD code = runAndWait(dir + L"\\tangenta-setup.exe", workerArgs, dir);
        removeTree(dir);
        return int(code);
    }

    // Oberfläche
    const std::wstring dir = userTempFolder();
    if (dir.empty() || !package.extractGroup(dir + L"\\", true)) {
        showError(package.error.empty() ? "Temp" : package.error);
        if (!dir.empty())
            removeTree(dir);
        return 1603;
    }
    const DWORD code = runAndWait(dir + L"\\tangenta-setup.exe", L"--package " + quoteArg(self) + L" --ui " + quoteArg(dir + L"\\ui") + L" " + passThrough, dir);
    removeTree(dir);
    if (cleanRoom) // Kopie aus dem Zwischenspeicher: sich selbst samt Ordner entfernen
        deleteAfterExit(self.substr(0, self.find_last_of(L'\\')));
    return int(code);
}

#endif
