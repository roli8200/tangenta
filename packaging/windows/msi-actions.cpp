// tangenta-msi.dll, weitere benutzerdefinierte Aktionen des MSI (ROKA 14.12.2026, eigenes Setup):
//
//   NormalizeSelection   (immediate, vor CostFinalize, beide Folgen)  FONTS und TEMPLATECATS in Listen für die Bedingungen
//                        der Komponenten: FONTSLIST=",sans,lora," bzw. FONTSALL=1, TEMPLATECATSLIST, TEMPLATECATSALL.
//                        FONTS leer, Default oder Ask: bisherige Auswahl (Registry FontSelection), sonst All.
//                        Ebenso UILANG (Sprachen des Programms, lang\<code>.rcc): UILANGLIST, UILANGALL, UILANGSELECTION;
//                        leer = bisherige Auswahl (Registry UiLanguages), sonst All.
//   SkipPresentFonts     (immediate, vor CostFinalize)  Schriften, die schon anders im System sind (gleicher Dateiname
//                        in C:\Windows\Fonts oder gleicher Name in der Registry), installiert das MSI nicht: es würde sie
//                        sonst überschreiben und beim Entfernen löschen. Was das alte Setup (bis 0.94) installiert hat
//                        (Software\TANGENTA\InstalledFonts) oder eine frühere MSI-Fassung (gleiche Komponente), übernimmt
//                        das MSI. Ergebnis: FONTSSKIP="|datei.ttf|…|" für die Bedingungen der Schriftkomponenten
//                        (MsiSetComponentState nach CostFinalize hielt die Komponenten nicht zurück, VM-Test 14.12.2026).
//   PrepareLegacyFonts   (immediate)  Daten für RemoveLegacyFonts: Schriftdateien, die das MSI jetzt besitzt
//   RemoveLegacyFonts    (deferred, SYSTEM)  vom alten Setup installierte Schriften, die das MSI nicht übernimmt,
//                        entfernen; die Liste Software\TANGENTA\InstalledFonts leeren
//   RemoveDownloadedModels (deferred, SYSTEM, nur beim Entfernen)  vom Setup geladene KI-Modelle in <Ziel>\models löschen,
//                        dazu die geladene DirectML.dll und ihre Lizenz im Zielordner
//   DownloadDirectML     (deferred, SYSTEM, DIRECTML=1, Vorgabe; ROKA 16.12.2026)  DirectML.dll (Microsoft, nicht im
//                        Paket) für die KI auf der Grafikkarte von nuget.org neben onnxruntime.dll legen: per
//                        HTTP-Teilabruf nur den Eintrag aus dem NuGet-Paket (sonst das ganze Paket), Grösse und SHA-256
//                        geprüft (generated/directml-source.h aus packaging/third-party-downloads.json). Nur mit
//                        Grafikkarte; scheitert es, läuft die Installation weiter (TANGENTA rechnet dann mit WebGPU oder
//                        dem Prozessor und bietet das Laden selbst an). Das eigene Setup lädt selbst und setzt DIRECTML=0.
//   AnnounceFonts        (commit, als Benutzer, immer)  einmal WM_FONTCHANGE an alle Fenster: die Schriften sind Dateien
//                        mit Registry-Eintrag (keine Font-Tabelle mehr, 15.12.2026); offene Programme lesen damit ihre
//                        Schriftliste neu, auch bei msiexec /qn ohne Setup-Oberfläche. Nach dem Erfolg (commit), damit
//                        ein Zurückrollen keine Meldung auslöst; nicht blockierend (SendNotifyMessage)
//   RemoveSetupEntry     (commit, SYSTEM, nur beim Entfernen)  Eintrag «TANGENTA» des Setups in «Apps» und den
//                        Setup-Zwischenspeicher löschen. Nötig, wenn Windows Installer selbst entfernt («Apps» ohne
//                        Setup-Kopie: MsiExec /X, ROKA 15.12.2026); nach dem Erfolg, damit ein Zurückrollen nichts verliert
//
// Bauen: tools/package-windows.ps1 (mit template-language.cpp, src/core/ZipRange.cpp, miniz und den Versionsangaben
//        msi-actions.rc; -lmsi -ladvapi32 -lgdi32 -luser32 -lwinhttp -lbcrypt -ldxgi -ldxguid)

#include <windows.h>
#include <bcrypt.h>
#include <dxgi.h>
#include <msi.h>
#include <msiquery.h>
#include <winhttp.h>

#include "ZipRange.h"
#include "directml-source.h"

#include <algorithm>
#include <cwctype>
#include <set>
#include <string>
#include <vector>

namespace {

void logLine(MSIHANDLE install, const std::wstring& text)
{
    const MSIHANDLE record = MsiCreateRecord(1);
    MsiRecordSetStringW(record, 0, L"TANGENTA: [1]");
    MsiRecordSetStringW(record, 1, text.c_str());
    MsiProcessMessage(install, INSTALLMESSAGE_INFO, record);
    MsiCloseHandle(record);
}

std::wstring getProperty(MSIHANDLE install, const wchar_t* name)
{
    DWORD size = 0;
    wchar_t empty[1] = {0};
    MsiGetPropertyW(install, name, empty, &size);
    std::wstring value(size + 1, L'\0');
    size = DWORD(value.size());
    if (MsiGetPropertyW(install, name, value.data(), &size) != ERROR_SUCCESS)
        return {};
    value.resize(size);
    return value;
}

std::wstring recordString(MSIHANDLE record, UINT field)
{
    DWORD size = 0;
    wchar_t empty[1] = {0};
    MsiRecordGetStringW(record, field, empty, &size);
    std::wstring value(size + 1, L'\0');
    size = DWORD(value.size());
    if (MsiRecordGetStringW(record, field, value.data(), &size) != ERROR_SUCCESS)
        return {};
    value.resize(size);
    return value;
}

std::wstring lower(std::wstring s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return wchar_t(std::towlower(c)); });
    return s;
}

std::wstring trim(const std::wstring& s)
{
    const size_t a = s.find_first_not_of(L" \t\r\n\"");
    if (a == std::wstring::npos)
        return {};
    const size_t b = s.find_last_not_of(L" \t\r\n\"");
    return s.substr(a, b - a + 1);
}

std::vector<std::wstring> split(const std::wstring& text, const wchar_t* separators)
{
    std::vector<std::wstring> out;
    size_t start = 0;
    while (start <= text.size()) {
        const size_t end = text.find_first_of(separators, start);
        const std::wstring part = trim(text.substr(start, end == std::wstring::npos ? std::wstring::npos : end - start));
        if (!part.empty())
            out.push_back(part);
        if (end == std::wstring::npos)
            break;
        start = end + 1;
    }
    return out;
}

// Angabe in Wörter; @Datei liest eine Angabe je Zeile (UTF-8)
std::vector<std::wstring> tokens(const std::wstring& spec)
{
    std::vector<std::wstring> out;
    for (const std::wstring& part : split(spec, L",;\r\n")) {
        if (part.size() > 1 && part[0] == L'@') {
            HANDLE file = CreateFileW(part.c_str() + 1, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
            if (file == INVALID_HANDLE_VALUE)
                continue;
            std::string bytes(GetFileSize(file, nullptr), '\0');
            DWORD read = 0;
            if (!bytes.empty())
                ReadFile(file, bytes.data(), DWORD(bytes.size()), &read, nullptr);
            CloseHandle(file);
            const int n = MultiByteToWideChar(CP_UTF8, 0, bytes.data(), int(read), nullptr, 0);
            std::wstring text(size_t(n), L'\0');
            MultiByteToWideChar(CP_UTF8, 0, bytes.data(), int(read), text.data(), n);
            for (const std::wstring& line : split(text, L",;\r\n"))
                out.push_back(line);
            continue;
        }
        out.push_back(part);
    }
    return out;
}

// Liste und «alles»-Schalter aus einer Angabe; leer/Default/Ask: bisherige oder alles
void normalize(MSIHANDLE install, const wchar_t* property, const wchar_t* previous, const wchar_t* list, const wchar_t* all,
               const wchar_t* selection)
{
    std::wstring spec = trim(getProperty(install, property));
    const std::wstring l = lower(spec);
    if (spec.empty() || l == L"default" || l == L"ask") {
        spec = getProperty(install, previous);
        if (spec.empty())
            spec = L"All";
    }
    std::wstring joined = L",";
    bool everything = false;
    for (const std::wstring& t : tokens(spec)) {
        const std::wstring lt = lower(t);
        everything = everything || lt == L"all";
        joined += lt + L",";
    }
    MsiSetPropertyW(install, list, joined.c_str());
    MsiSetPropertyW(install, all, everything ? L"1" : L"");
    MsiSetPropertyW(install, selection, spec.c_str());
    logLine(install, std::wstring(property) + L"=" + spec + L" -> " + list + L"=" + joined + (everything ? L" (alle)" : L""));
}

// Registry: Software\TANGENTA\InstalledFonts (altes Setup): Name -> Pfad
std::vector<std::pair<std::wstring, std::wstring>> legacyRecord()
{
    std::vector<std::pair<std::wstring, std::wstring>> out;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\TANGENTA\\InstalledFonts", 0, KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
        return out;
    for (DWORD i = 0;; ++i) {
        wchar_t name[16384];
        DWORD nameSize = 16384;
        wchar_t data[2048];
        DWORD dataSize = sizeof(data);
        DWORD type = 0;
        const LONG r = RegEnumValueW(key, i, name, &nameSize, nullptr, &type, reinterpret_cast<BYTE*>(data), &dataSize);
        if (r == ERROR_NO_MORE_ITEMS)
            break;
        if (r != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ))
            continue;
        out.emplace_back(std::wstring(name, nameSize), std::wstring(data, wcsnlen(data, dataSize / sizeof(wchar_t))));
    }
    RegCloseKey(key);
    return out;
}

std::wstring fontsFolder()
{
    wchar_t windows[MAX_PATH];
    GetWindowsDirectoryW(windows, MAX_PATH);
    return std::wstring(windows) + L"\\Fonts\\";
}

std::wstring fileNameOf(const std::wstring& path)
{
    const size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? path : path.substr(slash + 1);
}

// Wert unter ...\CurrentVersion\Fonts (leer, wenn es ihn nicht gibt)
std::wstring registeredFont(const std::wstring& name)
{
    wchar_t data[2048];
    DWORD size = sizeof(data);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Fonts", name.c_str(),
                     RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, nullptr, data, &size) != ERROR_SUCCESS)
        return {};
    return data;
}

struct FontRow {
    std::wstring component, registry, file, guid, condition;
};

std::vector<FontRow> fontRows(MSIHANDLE install)
{
    std::vector<FontRow> out;
    const MSIHANDLE db = MsiGetActiveDatabase(install);
    MSIHANDLE view = 0;
    if (MsiDatabaseOpenViewW(db,
                             L"SELECT `TangentaFont`.`Component_`, `TangentaFont`.`Registry`, `TangentaFont`.`FileName`, "
                             L"`Component`.`ComponentId`, `Component`.`Condition` FROM `TangentaFont`, `Component` "
                             L"WHERE `TangentaFont`.`Component_` = `Component`.`Component`",
                             &view) == ERROR_SUCCESS
        && MsiViewExecute(view, 0) == ERROR_SUCCESS) {
        MSIHANDLE record = 0;
        while (MsiViewFetch(view, &record) == ERROR_SUCCESS) {
            out.push_back({recordString(record, 1), recordString(record, 2), recordString(record, 3), recordString(record, 4),
                           recordString(record, 5)});
            MsiCloseHandle(record);
        }
        MsiViewClose(view);
    }
    if (view)
        MsiCloseHandle(view);
    MsiCloseHandle(db);
    return out;
}

} // namespace

extern "C" __declspec(dllexport) UINT __stdcall NormalizeSelection(MSIHANDLE install)
{
    normalize(install, L"FONTS", L"PREVIOUSFONTS", L"FONTSLIST", L"FONTSALL", L"FONTSELECTION");
    normalize(install, L"TEMPLATECATS", L"PREVIOUSTEMPLATECATS", L"TEMPLATECATSLIST", L"TEMPLATECATSALL", L"TEMPLATECATSELECTION");
    normalize(install, L"UILANG", L"PREVIOUSUILANG", L"UILANGLIST", L"UILANGALL", L"UILANGSELECTION");
    return ERROR_SUCCESS;
}

// Gehört die Komponente (gleiche GUID wie in früheren Versionen) schon einem TANGENTA-Produkt? Dann ist die Datei
// unsere eigene: beim Aktualisieren entfernt RemoveExistingProducts sie und dieses MSI legt sie neu an.
// Nur wirklich installierte Komponenten zählen: eine übersprungene Schrift (Bedingung falsch) registriert MSI trotzdem
// für das Produkt, Zustand INSTALLSTATE_NOTUSED. Sonst überschrieb «Ändern» eine fremde Lato (Test-VM 14.12.).
bool ownedByTangenta(const std::wstring& componentGuid, const std::set<std::wstring>& products)
{
    wchar_t product[39];
    for (DWORD i = 0; MsiEnumClientsW(componentGuid.c_str(), i, product) == ERROR_SUCCESS; ++i)
        if (products.count(lower(product))
            && MsiGetComponentPathW(product, componentGuid.c_str(), nullptr, nullptr) == INSTALLSTATE_LOCAL)
            return true;
    return false;
}

extern "C" __declspec(dllexport) UINT __stdcall SkipPresentFonts(MSIHANDLE install)
{
    std::set<std::wstring> legacyFiles;
    for (const auto& entry : legacyRecord())
        legacyFiles.insert(lower(fileNameOf(entry.second)));
    std::set<std::wstring> products; // installierte TANGENTA-Fassungen (gleicher UpgradeCode)
    const std::wstring upgrade = getProperty(install, L"UpgradeCode");
    wchar_t product[39];
    for (DWORD i = 0; !upgrade.empty() && MsiEnumRelatedProductsW(upgrade.c_str(), 0, i, product) == ERROR_SUCCESS; ++i)
        products.insert(lower(product));
    const std::wstring folder = fontsFolder();
    int skipped = 0;
    std::wstring skip = L"|";
    for (const FontRow& row : fontRows(install)) {
        // Eigene Schriften (diese oder eine frühere Fassung) und die des alten Setups gehören uns
        if (ownedByTangenta(row.guid, products))
            continue;
        bool foreign = false;
        const DWORD attr = GetFileAttributesW((folder + row.file).c_str());
        if (attr != INVALID_FILE_ATTRIBUTES)
            foreign = !legacyFiles.count(lower(row.file));
        if (!foreign && !row.registry.empty()) {
            const std::wstring data = registeredFont(row.registry);
            if (!data.empty() && lower(fileNameOf(data)) != lower(row.file) && !legacyFiles.count(lower(fileNameOf(data))))
                foreign = true;
        }
        if (foreign) {
            skip += lower(row.file) + L"|";
            logLine(install, L"Schrift schon im System, bleibt unangetastet: " + row.registry + L" (" + row.file + L")");
            ++skipped;
        }
    }
    MsiSetPropertyW(install, L"FONTSSKIP", skip.c_str());
    if (skipped > 0)
        logLine(install, L"Schriften übersprungen: " + std::to_wstring(skipped));
    return ERROR_SUCCESS;
}

extern "C" __declspec(dllexport) UINT __stdcall PrepareLegacyFonts(MSIHANDLE install)
{
    if (legacyRecord().empty())
        return ERROR_SUCCESS;
    // Schriftdateien, die nach dieser Installation dem MSI gehören: alle, deren Komponente gewählt ist (Bedingung wahr).
    // Nicht die Aktion abfragen: liegt die Datei des alten Setups schon gleich (Hash) da, setzt MSI die Aktion auf
    // «Null» («Disallowing installation of component ... higher versioned keyfile exists»), registriert die
    // Komponente aber trotzdem. Mit der Aktion als Kriterium löschte RemoveLegacyFonts danach 373 von 377 Schnitten
    // (Test-VM 14.12., Aktualisieren von 0.94).
    std::wstring kept;
    for (const FontRow& row : fontRows(install)) {
        const bool chosen = row.condition.empty() || MsiEvaluateConditionW(install, row.condition.c_str()) == MSICONDITION_TRUE;
        if (chosen)
            kept += lower(row.file) + L"|";
    }
    MsiSetPropertyW(install, L"RemoveLegacyFonts", kept.c_str());
    MsiSetPropertyW(install, L"LEGACYFONTS", L"1");
    logLine(install, L"Schriften des alten Setups werden übernommen bzw. entfernt");
    return ERROR_SUCCESS;
}

extern "C" __declspec(dllexport) UINT __stdcall RemoveLegacyFonts(MSIHANDLE install)
{
    std::set<std::wstring> kept;
    for (const std::wstring& f : split(getProperty(install, L"CustomActionData"), L"|"))
        kept.insert(f);
    HKEY fonts = nullptr;
    RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Fonts", 0, KEY_READ | KEY_SET_VALUE | KEY_WOW64_64KEY, &fonts);
    HKEY record = nullptr;
    RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\TANGENTA\\InstalledFonts", 0, KEY_READ | KEY_SET_VALUE | KEY_WOW64_64KEY, &record);
    int removed = 0, adopted = 0;
    for (const auto& [name, path] : legacyRecord()) {
        if (kept.count(lower(fileNameOf(path)))) {
            ++adopted; // gehört jetzt dem MSI
        } else {
            RemoveFontResourceW(path.c_str());
            if (fonts) {
                const std::wstring data = registeredFont(name);
                if (!data.empty() && lower(fileNameOf(data)) == lower(fileNameOf(path)))
                    RegDeleteValueW(fonts, name.c_str());
            }
            if (!DeleteFileW(path.c_str()) && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
                MoveFileExW(path.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
            ++removed;
        }
        if (record)
            RegDeleteValueW(record, name.c_str());
    }
    if (record)
        RegCloseKey(record);
    if (fonts)
        RegCloseKey(fonts);
    RegDeleteKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\TANGENTA\\InstalledFonts", KEY_WOW64_64KEY, 0);
    HKEY tangenta = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\TANGENTA", 0, KEY_SET_VALUE | KEY_WOW64_64KEY, &tangenta) == ERROR_SUCCESS) {
        RegDeleteValueW(tangenta, L"FontsChosen");
        RegCloseKey(tangenta);
    }
    logLine(install, L"altes Setup: " + std::to_wstring(adopted) + L" Schnitte übernommen, " + std::to_wstring(removed) + L" entfernt");
    return ERROR_SUCCESS;
}

extern "C" __declspec(dllexport) UINT __stdcall AnnounceFonts(MSIHANDLE install)
{
    const BOOL sent = SendNotifyMessageW(HWND_BROADCAST, WM_FONTCHANGE, 0, 0);
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    logLine(install, (sent ? std::wstring(L"Schriften gemeldet (WM_FONTCHANGE), Sitzung ") : L"WM_FONTCHANGE nicht gesendet (" + std::to_wstring(GetLastError())
                                                                                     + L"), Sitzung ")
                         + std::to_wstring(session));
    return ERROR_SUCCESS;
}

extern "C" __declspec(dllexport) UINT __stdcall RemoveSetupEntry(MSIHANDLE install)
{
    HKEY uninstall = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall", 0,
                      KEY_READ | KEY_WRITE | DELETE | KEY_WOW64_64KEY, &uninstall) == ERROR_SUCCESS) {
        const LSTATUS r = RegDeleteTreeW(uninstall, L"TANGENTA");
        RegDeleteKeyExW(uninstall, L"TANGENTA", KEY_WOW64_64KEY, 0);
        RegCloseKey(uninstall);
        logLine(install, L"Eintrag des Setups in «Apps» entfernt: " + std::to_wstring(r));
    }
    // Zwischenspeicher: nur unsere Dateien (Setup-Kopien, Hilfsprogramm), dann den leeren Ordner
    std::wstring folder = getProperty(install, L"CustomActionData");
    while (!folder.empty() && folder.back() == L'\\')
        folder.pop_back();
    const std::wstring suffix = L"\\TANGENTA-Setup";
    if (folder.size() <= suffix.size() || lower(folder.substr(folder.size() - suffix.size())) != lower(suffix))
        return ERROR_SUCCESS;
    for (const wchar_t* pattern : {L"\\TANGENTA-*-setup*.exe", L"\\tangenta-setup-helper.exe"}) {
        WIN32_FIND_DATAW data;
        HANDLE find = FindFirstFileW((folder + pattern).c_str(), &data);
        if (find == INVALID_HANDLE_VALUE)
            continue;
        do {
            if (data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))
                continue;
            const std::wstring path = folder + L"\\" + data.cFileName;
            if (!DeleteFileW(path.c_str()))
                MoveFileExW(path.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT); // läuft gerade (Entfernen aus der Kopie)
        } while (FindNextFileW(find, &data));
        FindClose(find);
    }
    if (!RemoveDirectoryW(folder.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND)
        MoveFileExW(folder.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
    logLine(install, L"Setup-Zwischenspeicher geleert: " + folder);
    return ERROR_SUCCESS;
}

extern "C" __declspec(dllexport) UINT __stdcall RemoveDownloadedModels(MSIHANDLE install)
{
    std::wstring folder = getProperty(install, L"CustomActionData");
    if (folder.empty())
        return ERROR_SUCCESS;
    if (folder.back() != L'\\')
        folder += L'\\';
    folder += L"models\\";
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((folder + L"*.onnx").c_str(), &data);
    int removed = 0;
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))
                continue;
            const std::wstring path = folder + data.cFileName;
            if (!DeleteFileW(path.c_str()))
                MoveFileExW(path.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
            ++removed;
        } while (FindNextFileW(find, &data));
        FindClose(find);
    }
    RemoveDirectoryW(folder.c_str());
    // Den Programmordner hat RemoveFiles stehen lassen, weil die Modelle noch darin lagen: jetzt, falls leer
    // (RemoveDirectoryW entfernt nur leere Ordner; Test-VM 14.12.: leerer C:\Program Files\TANGENTA blieb zurück)
    folder.resize(folder.size() - wcslen(L"models\\"));
    // DirectML.dll und Lizenz, vom Setup, vom MSI (DownloadDirectML) oder von Hand geladen
    for (const wchar_t* name : {L"DirectML.dll", L"DirectML.dll.part", L"" VEK_DIRECTML_LICENSE_FILE, L"DirectML.nupkg.part"}) {
        const std::wstring path = folder + name;
        if (GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES && !DeleteFileW(path.c_str()))
            MoveFileExW(path.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT);
    }
    RemoveDirectoryW(folder.c_str());
    logLine(install, L"geladene KI-Modelle entfernt: " + std::to_wstring(removed));
    return ERROR_SUCCESS;
}

// --- DirectML von nuget.org (DownloadDirectML) ---------------------------------------------------------------------

namespace {

std::wstring widen(const std::string& s)
{
    std::wstring out;
    for (char c : s)
        out += wchar_t(static_cast<unsigned char>(c));
    return out;
}

std::string sha256Hex(const uint8_t* data, size_t size)
{
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    unsigned char digest[32] = {};
    std::string out;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0) {
        if (BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0) == 0) {
            if (BCryptHashData(hash, const_cast<PUCHAR>(data), ULONG(size), 0) == 0 && BCryptFinishHash(hash, digest, 32, 0) == 0) {
                static const char* hex = "0123456789abcdef";
                for (unsigned char b : digest) {
                    out += hex[b >> 4];
                    out += hex[b & 15];
                }
            }
            BCryptDestroyHash(hash);
        }
        BCryptCloseAlgorithmProvider(alg, 0);
    }
    return out;
}

bool readFile(const std::wstring& path, std::vector<uint8_t>* data)
{
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(f, &size) && size.QuadPart < (1LL << 31);
    if (ok) {
        data->resize(size_t(size.QuadPart));
        DWORD got = 0;
        ok = data->empty() || (ReadFile(f, data->data(), DWORD(data->size()), &got, nullptr) && got == data->size());
    }
    CloseHandle(f);
    return ok;
}

bool writeFile(const std::wstring& path, const std::vector<uint8_t>& data)
{
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return false;
    DWORD written = 0;
    const bool ok = data.empty() || (WriteFile(f, data.data(), DWORD(data.size()), &written, nullptr) && written == data.size());
    CloseHandle(f);
    return ok;
}

bool validDirectMl(const std::wstring& path)
{
    std::vector<uint8_t> data;
    return readFile(path, &data) && int64_t(data.size()) == VEK_DIRECTML_DLL_BYTES
           && sha256Hex(data.data(), data.size()) == VEK_DIRECTML_DLL_SHA256;
}

// Eine Grafikkarte (auch im Prozessor), keine Software-Grafik: sonst lohnt DirectML nicht
bool hardwareGpu()
{
    IDXGIFactory1* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(IID_IDXGIFactory1, reinterpret_cast<void**>(&factory))))
        return false;
    bool found = false;
    IDXGIAdapter1* adapter = nullptr;
    for (UINT i = 0; !found && factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i) {
        DXGI_ADAPTER_DESC1 d{};
        if (SUCCEEDED(adapter->GetDesc1(&d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && d.VendorId != 0x1414)
            found = true;
        adapter->Release();
    }
    factory->Release();
    return found;
}

struct Http {
    HINTERNET session = nullptr;
    HINTERNET connection = nullptr;
    std::wstring path;
    bool https = true;
    ~Http()
    {
        if (connection)
            WinHttpCloseHandle(connection);
        if (session)
            WinHttpCloseHandle(session);
    }
    bool open(const std::wstring& url)
    {
        URL_COMPONENTS parts{};
        parts.dwStructSize = sizeof(parts);
        wchar_t host[256] = {}, file[2048] = {};
        parts.lpszHostName = host;
        parts.dwHostNameLength = 256;
        parts.lpszUrlPath = file;
        parts.dwUrlPathLength = 2048;
        if (!WinHttpCrackUrl(url.c_str(), 0, 0, &parts))
            return false;
        https = parts.nScheme == INTERNET_SCHEME_HTTPS;
        path = file;
        // Proxy wie im System (Windows 8.1 und neuer), sonst die WinHTTP-Einstellung
        session = WinHttpOpen(L"TANGENTA-MSI/" VEK_DIRECTML_VERSION, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                              WINHTTP_NO_PROXY_BYPASS, 0);
        if (!session)
            session = WinHttpOpen(L"TANGENTA-MSI", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
        if (!session)
            return false;
        WinHttpSetTimeouts(session, 15000, 15000, 30000, 60000);
        connection = WinHttpConnect(session, host, parts.nPort, 0);
        return connection != nullptr;
    }
    // GET, optional mit Bereich («bytes=-131072»); sink: in eine Datei statt in body. total aus Content-Range.
    bool get(const std::wstring& range, int* status, std::vector<uint8_t>* body, uint64_t* total, HANDLE sink = INVALID_HANDLE_VALUE)
    {
        HINTERNET request = WinHttpOpenRequest(connection, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                               https ? WINHTTP_FLAG_SECURE : 0);
        if (!request)
            return false;
        std::wstring headers;
        if (!range.empty())
            headers = L"Range: " + range + L"\r\n";
        bool ok = WinHttpSendRequest(request, headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headers.c_str(), DWORD(-1L),
                                     WINHTTP_NO_REQUEST_DATA, 0, 0, 0)
                  && WinHttpReceiveResponse(request, nullptr);
        if (ok) {
            DWORD code = 0, size = sizeof(code);
            WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &size,
                                WINHTTP_NO_HEADER_INDEX);
            *status = int(code);
            wchar_t contentRange[128] = {};
            size = sizeof(contentRange);
            if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_RANGE, WINHTTP_HEADER_NAME_BY_INDEX, contentRange, &size,
                                    WINHTTP_NO_HEADER_INDEX)) {
                const wchar_t* slash = wcsrchr(contentRange, L'/');
                if (slash)
                    *total = _wcstoui64(slash + 1, nullptr, 10);
            }
            if (!range.empty() && code == 200) {
                ok = false; // Server ohne Bereiche: nicht das ganze Paket in den Speicher
            } else {
                for (;;) {
                    DWORD available = 0;
                    if (!WinHttpQueryDataAvailable(request, &available)) {
                        ok = false;
                        break;
                    }
                    if (available == 0)
                        break;
                    std::vector<uint8_t> chunk(available);
                    DWORD read = 0;
                    if (!WinHttpReadData(request, chunk.data(), available, &read)) {
                        ok = false;
                        break;
                    }
                    chunk.resize(read);
                    if (sink != INVALID_HANDLE_VALUE) {
                        DWORD written = 0;
                        if (!WriteFile(sink, chunk.data(), read, &written, nullptr) || written != read) {
                            ok = false;
                            break;
                        }
                    } else {
                        body->insert(body->end(), chunk.begin(), chunk.end());
                    }
                }
            }
        }
        WinHttpCloseHandle(request);
        return ok;
    }
};

std::wstring rangeHeader(uint64_t first, uint64_t last)
{
    return L"bytes=" + std::to_wstring(first) + L"-" + std::to_wstring(last);
}

// DLL und Lizenz aus dem Paket holen; read(first, last, data) liefert einen Bereich (Teilabruf oder Datei)
template <typename Read>
bool extractBoth(uint64_t size, std::vector<uint8_t> tail, Read read, std::vector<uint8_t>* dll, std::vector<uint8_t>* license,
                 std::string* error)
{
    std::vector<vek::ziprange::Entry> entries;
    for (int round = 0;; ++round) {
        uint64_t needFrom = 0;
        const auto st = vek::ziprange::readDirectory(tail.data(), tail.size(), size - tail.size(), size, &entries, &needFrom, error);
        if (st == vek::ziprange::Status::Ok)
            break;
        if (st == vek::ziprange::Status::Error || round > 0 || !read(needFrom, size - 1, &tail))
            return false;
    }
    const struct {
        const char* name;
        const char* sha;
        long long bytes;
        std::vector<uint8_t>* out;
    } wanted[] = {{VEK_DIRECTML_DLL_ENTRY, VEK_DIRECTML_DLL_SHA256, VEK_DIRECTML_DLL_BYTES, dll},
                  {VEK_DIRECTML_LICENSE_ENTRY, VEK_DIRECTML_LICENSE_SHA256, VEK_DIRECTML_LICENSE_BYTES, license}};
    for (const auto& w : wanted) {
        const vek::ziprange::Entry* e = vek::ziprange::find(entries, w.name);
        if (!e) {
            *error = std::string(w.name) + " fehlt im Paket";
            return false;
        }
        uint64_t first = 0, last = 0;
        vek::ziprange::span(*e, size, &first, &last);
        std::vector<uint8_t> local;
        if (!read(first, last, &local)) {
            *error = std::string(w.name) + ": Laden fehlgeschlagen";
            return false;
        }
        if (!vek::ziprange::extract(local.data(), local.size(), *e, w.out, error))
            return false;
        if (int64_t(w.out->size()) != w.bytes || sha256Hex(w.out->data(), w.out->size()) != w.sha) {
            *error = std::string(w.name) + ": Prüfsumme stimmt nicht";
            return false;
        }
    }
    return true;
}

} // namespace

extern "C" __declspec(dllexport) UINT __stdcall DownloadDirectML(MSIHANDLE install)
{
    std::wstring folder = getProperty(install, L"CustomActionData");
    if (folder.empty())
        return ERROR_SUCCESS;
    if (folder.back() != L'\\')
        folder += L'\\';
    const std::wstring target = folder + L"DirectML.dll";
    if (validDirectMl(target)) {
        logLine(install, L"DirectML " VEK_DIRECTML_VERSION L" schon vorhanden");
        return ERROR_SUCCESS;
    }
    if (!hardwareGpu()) {
        logLine(install, L"DirectML: keine Grafikkarte, nicht geladen");
        return ERROR_SUCCESS;
    }
    Http http;
    if (!http.open(L"" VEK_DIRECTML_URL)) {
        logLine(install, L"DirectML: keine Verbindung");
        return ERROR_SUCCESS;
    }
    std::vector<uint8_t> dll, license;
    std::string error;
    // 1. Teilabruf: Ende des Pakets, dann nur DLL und Lizenz
    int status = 0;
    uint64_t total = 0;
    std::vector<uint8_t> tail;
    bool ok = false;
    if (http.get(L"bytes=-" + std::to_wstring(vek::ziprange::kTailBytes), &status, &tail, &total) && status == 206 && total > 0) {
        auto remote = [&http](uint64_t first, uint64_t last, std::vector<uint8_t>* data) {
            int st = 0;
            uint64_t t = 0;
            data->clear();
            return http.get(rangeHeader(first, last), &st, data, &t) && st == 206;
        };
        ok = extractBoth(total, tail, remote, &dll, &license, &error);
        logLine(install, ok ? L"DirectML: Teilabruf" : L"DirectML: Teilabruf fehlgeschlagen: " + widen(error));
    }
    // 2. Rückfall: das ganze Paket in eine Datei im Zielordner, daraus die Einträge
    if (!ok) {
        const std::wstring part = folder + L"DirectML.nupkg.part";
        HANDLE sink = CreateFileW(part.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (sink != INVALID_HANDLE_VALUE) {
            const bool got = http.get(L"", &status, nullptr, &total, sink) && status == 200;
            CloseHandle(sink);
            std::vector<uint8_t> package;
            if (got && readFile(part, &package)) {
                const uint64_t size = package.size();
                const size_t from = size > vek::ziprange::kTailBytes ? size_t(size - vek::ziprange::kTailBytes) : 0;
                std::vector<uint8_t> end(package.begin() + std::ptrdiff_t(from), package.end());
                auto local = [&package](uint64_t first, uint64_t last, std::vector<uint8_t>* data) {
                    if (last >= package.size() || first > last)
                        return false;
                    data->assign(package.begin() + std::ptrdiff_t(first), package.begin() + std::ptrdiff_t(last + 1));
                    return true;
                };
                ok = extractBoth(size, end, local, &dll, &license, &error);
            } else {
                error = "Paket nicht geladen (HTTP " + std::to_string(status) + ")";
            }
            DeleteFileW(part.c_str());
        }
        logLine(install, ok ? L"DirectML: ganzes Paket" : L"DirectML: nicht geladen: " + widen(error));
    }
    if (!ok)
        return ERROR_SUCCESS; // Installation läuft weiter
    const std::wstring partDll = target + L".part";
    if (writeFile(partDll, dll) && MoveFileExW(partDll.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        writeFile(folder + L"" VEK_DIRECTML_LICENSE_FILE, license);
        logLine(install, L"DirectML " VEK_DIRECTML_VERSION L" abgelegt: " + target);
    } else {
        DeleteFileW(partDll.c_str());
        logLine(install, L"DirectML: kann " + target + L" nicht schreiben");
    }
    return ERROR_SUCCESS;
}
