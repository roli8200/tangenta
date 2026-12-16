// tangenta-msi.dll: benutzerdefinierte Aktion des MSI für die Sprache der mitgelieferten Vorlagen.
//
// Das MSI enthält die Vorlagen in vier Sprachen (de, en, fr, it) und installiert nach
// C:\ProgramData\Tangenta\Vorlagen\<sprache>\… nur die Sprachen in der Eigenschaft TEMPLATELANG
// (de, en, fr, it, eine Liste wie de,fr, All oder None). Ist TEMPLATELANG leer, setzt
// DetectTemplateLanguage sie aus der Anzeigesprache von Windows (GetUserDefaultUILanguage,
// Hauptsprache): Deutsch de, Französisch fr, Italienisch it, alle anderen en.
//
// Läuft «immediate» vor CostFinalize in InstallUISequence und InstallExecuteSequence
// (tools\package-windows.ps1). Gibt immer ERROR_SUCCESS zurück: im Zweifel en.
// Bauen: g++ -O2 -s -shared -static template-language.cpp -o tangenta-msi.dll -lmsi

#include <windows.h>
#include <msi.h>
#include <msiquery.h>

namespace {

const wchar_t* languageFor(LANGID ui)
{
    switch (PRIMARYLANGID(ui)) {
    case LANG_GERMAN: return L"de";
    case LANG_FRENCH: return L"fr";
    case LANG_ITALIAN: return L"it";
    default: return L"en";
    }
}

// Zeile im MSI-Protokoll (msiexec /l*v)
void logLine(MSIHANDLE install, const wchar_t* text)
{
    const MSIHANDLE record = MsiCreateRecord(1);
    MsiRecordSetStringW(record, 0, L"TANGENTA: [1]");
    MsiRecordSetStringW(record, 1, text);
    MsiProcessMessage(install, INSTALLMESSAGE_INFO, record);
    MsiCloseHandle(record);
}

} // namespace

extern "C" __declspec(dllexport) UINT __stdcall DetectTemplateLanguage(MSIHANDLE install)
{
    const LANGID ui = GetUserDefaultUILanguage();
    const wchar_t* language = languageFor(ui);
    MsiSetPropertyW(install, L"TEMPLATELANG", language);
    wchar_t text[96];
    wsprintfW(text, L"Anzeigesprache 0x%04X, Vorlagen TEMPLATELANG=%s", unsigned(ui), language);
    logLine(install, text);
    return ERROR_SUCCESS;
}
