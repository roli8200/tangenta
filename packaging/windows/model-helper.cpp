// tangenta-models.exe: Hilfsprogramm des Windows-Setups für die KI-Modelle.
//
// Burn lädt die Modelle selbst herunter (mit Fortschritt und SHA-512-Prüfung) und legt sie neben
// dieses Programm in den Paket-Cache. Das Hilfsprogramm kopiert sie in den Ordner «models» neben
// tangenta.exe, wo TANGENTA mitgelieferte Modelle zuerst sucht (Matting.cpp, modelPath).
//
//   tangenta-models.exe install   <zielordner> <datei> ...   Dateien von hier nach <zielordner> kopieren
//   tangenta-models.exe uninstall <zielordner> <datei> ...   diese Dateien löschen, leeren Ordner entfernen
//   tangenta-models.exe register                              nichts tun (Paket, das nur das Entfernen trägt)
//
// Ohne Fenster, ohne Konsole; Rückgabewert 0 = in Ordnung, sonst ein Windows-Fehlercode.
// Bauen: g++ -O2 -s -static -municode -mwindows model-helper.cpp -o tangenta-models.exe -lshell32

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>

#include <string>

namespace {

std::wstring ownDirectory()
{
    wchar_t path[MAX_PATH * 4];
    const DWORD n = GetModuleFileNameW(nullptr, path, DWORD(std::size(path)));
    std::wstring dir(path, n);
    const size_t slash = dir.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring() : dir.substr(0, slash);
}

std::wstring withoutTrailingSlash(std::wstring dir)
{
    while (dir.size() > 3 && (dir.back() == L'\\' || dir.back() == L'/'))
        dir.pop_back();
    return dir;
}

// Nur einfache Dateinamen, damit niemand ausserhalb des Zielordners schreibt oder löscht
bool plainName(const std::wstring& name)
{
    return !name.empty() && name.find_first_of(L"\\/:") == std::wstring::npos && name != L"." && name != L"..";
}

DWORD install(const std::wstring& target, int count, wchar_t** names)
{
    const int made = SHCreateDirectoryExW(nullptr, target.c_str(), nullptr);
    if (made != ERROR_SUCCESS && made != ERROR_ALREADY_EXISTS && made != ERROR_FILE_EXISTS)
        return DWORD(made);
    const std::wstring source = ownDirectory();
    for (int i = 0; i < count; ++i) {
        const std::wstring name = names[i];
        if (!plainName(name))
            return ERROR_INVALID_PARAMETER;
        const std::wstring from = source + L'\\' + name;
        const std::wstring to = target + L'\\' + name;
        const std::wstring part = to + L".part";
        if (!CopyFileW(from.c_str(), part.c_str(), FALSE))
            return GetLastError();
        if (!MoveFileExW(part.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            const DWORD error = GetLastError();
            DeleteFileW(part.c_str());
            return error;
        }
    }
    return ERROR_SUCCESS;
}

DWORD uninstall(const std::wstring& target, int count, wchar_t** names)
{
    for (int i = 0; i < count; ++i) {
        const std::wstring name = names[i];
        if (!plainName(name))
            return ERROR_INVALID_PARAMETER;
        const std::wstring file = target + L'\\' + name;
        if (!DeleteFileW(file.c_str())) {
            const DWORD error = GetLastError();
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND)
                MoveFileExW(file.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT); // gerade in Gebrauch
        }
        DeleteFileW((file + L".part").c_str());
    }
    RemoveDirectoryW(target.c_str()); // nur wenn leer
    return ERROR_SUCCESS;
}

} // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv || argc < 2)
        return ERROR_BAD_ARGUMENTS;
    const std::wstring verb = argv[1];
    DWORD result = ERROR_BAD_ARGUMENTS;
    if (verb == L"register") {
        result = ERROR_SUCCESS;
    } else if (argc >= 4 && (verb == L"install" || verb == L"uninstall")) {
        const std::wstring target = withoutTrailingSlash(argv[2]);
        result = verb == L"install" ? install(target, argc - 3, argv + 3) : uninstall(target, argc - 3, argv + 3);
    }
    LocalFree(argv);
    return int(result);
}
