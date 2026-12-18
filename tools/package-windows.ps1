# Baut die Windows-Pakete von TANGENTA:
#   build\packages\TANGENTA-<version>-x64.msi        (msiexec /i ... /qn INSTALLFOLDER=... MODELS=All|None|Drawing,Matting,…;
#                                                     mit den KI-Modellen, Vorgabe All;
#                                                     FONTS=All|None|Recommended|Sans,Serif,Display,Script,Mono,Decorative,
#                                                     Historic|Familiennamen («Open Sans,Lora»)|@Datei; Vorgabe All bzw. beim
#                                                     Aktualisieren die bisherige Auswahl; die Schriften installiert das MSI
#                                                     selbst in C:\Windows\Fonts (ROKA 14.12.2026);
#                                                     TEMPLATELANG=de|en|fr|it|de,fr|All|None = Sprachen der Vorlagen,
#                                                     leer = bisherige Auswahl, sonst Anzeigesprache von Windows;
#                                                     UILANG=All|None|en,fr,… = Sprachen des Programms (lang\<code>.rcc
#                                                     für en, fr, it, es, pt, zh, je eine Komponente; lang\de.rcc und
#                                                     lang\help-images.rcc immer, None = nur Deutsch); Vorgabe All, leer
#                                                     beim Aktualisieren und Ändern = bisherige Auswahl (ROKA 18.12.2026);
#                                                     TEMPLATECATS=All|Flyers,Cards,… = Kategorien; ASSOCIATE=0|1 Dateitypen;
#                                                     UPDATECHECK=1|0 (automatisch nach neuen Versionen suchen, Vorgabe 1),
#                                                     DIRECTML=1|0 (DirectML.dll von nuget.org laden, Vorgabe 1),
#                                                     PERSPECTIVE=Simple|Advanced|Illustrator|InDesign,
#                                                     ASKPERSPECTIVE=0|1 = Perspektive für
#                                                     alle Benutzer (Schulen, Vereine), leer = nichts vorgeben)
#   build\packages\TANGENTA-<version>-x64-setup.exe  (eigenes Setup, ROKA 14.12.2026: Qt-Oberfläche tangenta-setup.exe
#                                                     in einem selbstentpackenden Stub mit dem MSI; lädt die KI-Modelle
#                                                     beim Installieren, SHA-256 geprüft)
#   build\packages\TANGENTA-<version>-x64-setup-offline.exe  (dasselbe mit eingebauten Modellen und DirectML.dll samt
#                                                     Lizenz, ohne Internet; ROKA 18.12.2026)
#   mit -LegacyBundles zusätzlich die bisherigen Burn-Setups …-x64-burn-setup.exe und …-x64-burn-setup-offline.exe
#
#   powershell -ExecutionPolicy Bypass -File tools\package-windows.ps1 [-SkipBuild] [-SkipTests] [-CpuOnlyAi]
#              [-LegacyBundles] [-BuildDir <bauordner>] [-Dist <programmordner>] [-Out <zielordner>]
#              [-FontCache <schriftenordner>] [-Work <zwischenordner>]
#   (-CpuOnlyAi: KI-Modelle nur auf dem Prozessor, ohne DirectML und WebGPU; siehe build-windows.ps1)
#
# Signieren über die SignPath Foundation (.github/workflows/windows.yml, packaging\windows\signpath\README.md):
#   -Stage Binaries         baut nur die eigenen Programmdateien (tangenta.exe, tangenta-thumbs.dll, tangenta-setup.exe,
#                           tangenta-setup-helper.exe, tangenta-msi.dll) und legt sie zum Signieren nach
#                           <Out>\unsigned-binaries\program|setup, ohne MSI und Setup
#   -SignedBinaries <ordner> nimmt diese Dateien signiert aus <ordner> (gleiche Struktur, Signatur geprüft) und baut
#                           damit MSI und Setups; die fertigen Pakete signiert danach die zweite Signieranfrage
#   -AllowTestSignature     auch nicht vertrauenswürdige Signaturen annehmen (SignPath-Testzertifikat)
#   -QtRoot <ordner>        Ordner von aqtinstall (Vorgabe Variable VEK_QT_ROOT, sonst %USERPROFILE%\Qt)
#
# Setup.exe (packaging\windows\setup-stub.cpp, src\setup): Lizenz, Typisch/Angepasst mit den Registern Modelle, Fonts,
#   Sprachen und Vorlagen (Sprachen des Programms und der Vorlagen getrennt), Zielordner, Installation mit Bilderschau; ist TANGENTA installiert: Aktualisieren, Ändern, Reparieren,
#   Entfernen. Schalter: /quiet, /passive, /lang <LCID>, --uninstall, --repair, --modify, InstallFolder=<ordner>,
#   DesktopShortcut=1, InstallDrawingModels=0, InstallMattingModel=0, Install<Gruppe>Models=0, MODELS=…, FONTS=…,
#   TemplateLang=…, UiLang=… (UILANG ans MSI), TEMPLATECATS=…, ASSOCIATE=0, PERSPECTIVE=Simple|Advanced|Illustrator|InDesign, ASKPERSPECTIVE=0|1,
#   UPDATECHECK=0|1 (ans MSI), DIRECTML=0|1 (das Setup lädt DirectML.dll selbst bzw. legt sie offline aus dem Paket ab und
#   gibt dem MSI DIRECTML=0; eine vorhandene bleibt beim Aktualisieren, ausser DIRECTML=0),
#   KEEPSETUP=0 (keine Setup-Kopie für «Ändern» behalten), SETUPURL=… (Herkunft des Setups für «Ändern» ohne Kopie) und
#   jede weitere
#   EIGENSCHAFT=Wert (unverändert ans MSI). Die Burn-Setups (-LegacyBundles) nehmen Perspective=…, AskPerspective=….
#
# Voraussetzungen (ohne Administratorrechte, siehe BUILD.md):
#   dotnet tool install --global wix --version 4.0.6
#   wix extension add -g WixToolset.UI.wixext/4.0.6
#   wix extension add -g WixToolset.Bal.wixext/4.0.6
#   wix extension add -g WixToolset.Util.wixext/4.0.6
#   MinGW aus Qt (Stub, tangenta-msi.dll, tangenta-models.exe), Python mit Pillow und fontTools (Bilder und
#   Schriftproben des Setups), 7-Zip, Internet beim ersten Lauf (KI-Modelle aus src\core\Matting.cpp, Fremddateien aus
#   packaging\third-party-downloads.json, je mit SHA-256)
param([switch]$SkipBuild, [switch]$SkipTests, [switch]$CpuOnlyAi, [switch]$LegacyBundles,
      [string]$Dist = '', [string]$Out = '', [string]$BuildDir = '', [string]$FontCache = '', [string]$Work = '',
      [ValidateSet('All', 'Binaries')][string]$Stage = 'All', [string]$SignedBinaries = '', [switch]$AllowTestSignature,
      [string]$QtRoot = $(if ($env:VEK_QT_ROOT) { $env:VEK_QT_ROOT } else { Join-Path $env:USERPROFILE 'Qt' }))

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
. (Join-Path $PSScriptRoot 'third-party.ps1')
$source   = Split-Path -Parent $PSScriptRoot
$out      = if ($Out) { $Out } else { Join-Path $source 'build\packages' }
$dist     = if ($Dist) { $Dist } else { Join-Path $source 'build\dist\TANGENTA' }
$build    = if ($BuildDir) { $BuildDir } else { Join-Path $env:USERPROFILE 'build\tangenta-release' }
$work     = if ($Work) { $Work } else { Join-Path $source 'build\wix' }  # Zwischendateien (WiX, Setup)
$setupSrc = Join-Path $source 'packaging\windows'
$wix      = Join-Path $env:USERPROFILE '.dotnet\tools\wix.exe'
if (-not (Test-Path $wix)) { $wix = 'wix' }
$qtDir    = Join-Path $QtRoot '6.10.3\mingw_64'
$mingw    = Join-Path $QtRoot 'Tools\mingw1310_64\bin'
$env:PATH = "$mingw;$qtDir\bin;$env:PATH"

# Version aus CMakeLists.txt (project(Tangenta VERSION x.y[.z] ...))
$cmake = Get-Content (Join-Path $source 'CMakeLists.txt') -Raw -Encoding UTF8
if ($cmake -notmatch 'project\(Tangenta VERSION ([0-9]+\.[0-9]+(?:\.[0-9]+)?)') { throw 'Version in CMakeLists.txt nicht gefunden' }
$version = $Matches[1]

# Feste Kennungen: nie ändern, sonst erkennt Windows Updates nicht als solche
$upgradeMsi    = '6F1A0C0E-6B9C-4E1D-9C59-3A7E5B2D8A41'
$upgradeBundle = 'B4D7E2A9-1F53-4C8E-A0B6-5E9D3C71F2A8'
$manufacturer  = 'Roland Käser (InterSoft Networks)'  # Herausgeber in «Apps» (ROKA 15.12.2026); Codes bleiben
$homepage      = 'https://tangenta.ch'

if (-not $SkipBuild) {
    if (Test-Path $dist) { Remove-Item -Recurse -Force $dist }
    $buildArgs = @('-ExecutionPolicy', 'Bypass', '-File', (Join-Path $PSScriptRoot 'build-windows.ps1'), '-Target', $dist, '-Build', $build,
                   '-QtRoot', $QtRoot)
    if ($SkipTests) { $buildArgs += '-SkipTests' }
    if ($CpuOnlyAi) { $buildArgs += '-CpuOnlyAi' }
    & powershell @buildArgs
    if ($LASTEXITCODE -ne 0) { throw 'Build fehlgeschlagen' }
}
if (-not (Test-Path (Join-Path $dist 'tangenta.exe'))) { throw "Keine Programmfassung in $dist" }
$setupExe = Join-Path $build 'tangenta-setup.exe'
if (-not (Test-Path $setupExe)) { throw "Setup-Oberfläche fehlt: $setupExe (Ziel tangenta-setup im Bauordner)" }
$dist = (Get-Item -LiteralPath $dist).FullName  # lange Form, sonst stimmen die relativen Namen nicht (8.3-Pfade)
# Keine Fehlersuch-Bausteine im Paket (ROKA 15.12.2026): QML-Debugger-Plugins (qmltooling\qmldbg_*, windeployqt legt
# sie ohne --skip-plugin-types qmltooling ab), Symboldateien, leere Ordner
foreach ($item in @(Get-ChildItem -LiteralPath $dist -Recurse -Force | Where-Object {
        ($_.PSIsContainer -and $_.Name -eq 'qmltooling') -or (-not $_.PSIsContainer -and $_.Name -match '^qmldbg_|\.(pdb|debug|map|ilk|exp)$') })) {
    if (Test-Path -LiteralPath $item.FullName) {
        Write-Host "Fehlersuch-Baustein entfernt: $($item.FullName.Substring($dist.Length).TrimStart('\'))"
        Remove-Item -LiteralPath $item.FullName -Recurse -Force
    }
}
Get-ChildItem -LiteralPath $dist -Recurse -Directory | Sort-Object { $_.FullName.Length } -Descending |
    Where-Object { -not (Get-ChildItem -LiteralPath $_.FullName -Force) } | ForEach-Object { Remove-Item -LiteralPath $_.FullName -Force }
Copy-Item (Join-Path $source 'LICENSE') (Join-Path $dist 'LICENSE.txt') -Force
# Entrauscher Open Image Denoise (Apache 2.0) neben das Programm; ohne ihn rechnet TANGENTA ohne Entrauschen.
# Quelle: Release 2.5.1 auf GitHub (third-party-downloads.json, SHA-256 geprüft) bzw. Variable VEK_OIDN_DIR
$oidn = if ($env:VEK_OIDN_DIR) { $env:VEK_OIDN_DIR } else { Get-ThirdParty 'oidn' }
if (Test-Path (Join-Path $oidn 'bin\OpenImageDenoise.dll')) {
    foreach ($dll in 'OpenImageDenoise.dll', 'OpenImageDenoise_core.dll', 'OpenImageDenoise_device_cpu.dll', 'OpenImageDenoise_device_cuda.dll', 'tbb12.dll') {
        Copy-Item (Join-Path $oidn "bin\$dll") $dist -Force
    }
    Copy-Item (Join-Path $oidn 'doc\LICENSE.txt') (Join-Path $dist 'LICENSE-OpenImageDenoise.txt') -Force
    Copy-Item (Join-Path $oidn 'doc\third-party-programs-oneTBB.txt') (Join-Path $dist 'LICENSE-oneTBB.txt') -Force
} else {
    Write-Warning "Open Image Denoise fehlt ($oidn): Paket ohne Entrauscher"
}
# Stiltransfer AdaIN (MIT): Encoder + Decoder immer mitliefern (zusammen 28 MB). Sie liegen im Repository
# (packaging\models, erzeugt mit tools\models\adain-export.py; ROKA 16.12.2026: alles für den Bau gehört ins Repository)
$styleModels = Join-Path $source 'packaging\models'
$modelDir = Join-Path $dist 'models'
New-Item -ItemType Directory -Force $modelDir | Out-Null
foreach ($m in 'adain-encoder.onnx', 'adain-decoder.onnx') {
    $file = Join-Path $styleModels $m
    if (-not (Test-Path $file)) { throw "Stiltransfer-Modell fehlt: $file (tools\models\adain-export.py)" }
    Copy-Item $file $modelDir -Force
}
Copy-Item (Join-Path $source 'packaging\LICENSE-AdaIN.txt') (Join-Path $dist 'LICENSE-AdaIN.txt') -Force
# Hochrechnen Real-ESRGAN (BSD-3-Clause): die Modelle kommen wie die übrigen über das Setup bzw. den Download im Programm
Copy-Item (Join-Path $source 'packaging\LICENSE-RealESRGAN.txt') (Join-Path $dist 'LICENSE-RealESRGAN.txt') -Force
# Symbole in «Einfach» › Elemente: Tabler Icons (MIT), fest im Programm (resources/elements)
Copy-Item (Join-Path $source 'packaging\LICENSE-TablerIcons.txt') (Join-Path $dist 'LICENSE-TablerIcons.txt') -Force
# Grafiken in «Einfach» › Elemente: Datenpaket graphics\graphics.pack (von build-windows.ps1, eine Komponente des MSI wie
# jede Datei im Programmordner) mit Fluent Emoji (MIT), OpenMoji (CC BY-SA 4.0) und Simple Icons (CC0)
if (-not (Test-Path (Join-Path $dist 'graphics\graphics.pack'))) {
    New-Item -ItemType Directory -Force (Join-Path $dist 'graphics') | Out-Null
    Copy-Item (Join-Path $source 'resources\graphics\graphics.pack') (Join-Path $dist 'graphics\graphics.pack') -Force
}
foreach ($gfx in 'LICENSE-FluentEmoji.txt', 'LICENSE-OpenMoji.txt', 'LICENSE-SimpleIcons.txt') {
    Copy-Item (Join-Path $source "packaging\$gfx") (Join-Path $dist $gfx) -Force
}
# Mockup-Fotos (eigene, KI-erzeugt, rund 17 MB; build-windows.ps1 legt sie nach mockups\mockups.tgm, das MSI nimmt den Ordner mit)
if (-not (Test-Path (Join-Path $dist 'mockups\mockups.tgm'))) { Write-Warning 'Mockup-Fotos fehlen (resources\mockups\mockups.tgm): Paket ohne Mockups' }
# Sprachpakete und Daten für «Einfach» (lang\*.rcc, data\*.rcc; build-windows.ps1 aus dem Bauordner): das MSI nimmt die
# Ordner mit, je Sprache eine Datei. lang\<code>.rcc ausser de ist je eine Komponente mit Bedingung UILANG (unten,
# Emit-Directory); lang\de.rcc (Quellsprache, Rückfall der Hilfe) und lang\help-images.rcc immer
# Elemente, Layouts und Paletten je Abschnitt (data\elements-<abschnitt>.rcc), Trennmuster, Schriftlisten, Exportvorlagen
$elementPacks = 'shapes', 'lines', 'strokes', 'stickers', 'frames', 'backgrounds', 'more', 'textdesigns', 'layouts', 'palettes' | ForEach-Object { "data\elements-$_.rcc" }
foreach ($pack in @('lang\de.rcc', 'lang\help-images.rcc', 'data\elements.rcc', 'data\styles.rcc', 'data\rt.rcc', 'data\hyphenation.rcc',
                    'data\fonts.rcc', 'data\export-templates.rcc') + $elementPacks) {
    if (-not (Test-Path (Join-Path $dist $pack))) { throw "$pack fehlt im Programmordner (build-windows.ps1)" }
}
# Ed25519-Signatur der CI-Pakete: TweetNaCl (gemeinfrei), fest im Programm
Copy-Item (Join-Path $source 'third_party\tweetnacl\LICENSE') (Join-Path $dist 'LICENSE-TweetNaCl.txt') -Force

New-Item -ItemType Directory -Force $out, $work | Out-Null
$work = (Get-Item -LiteralPath $work).FullName  # lange Form (8.3-Pfade verschieben sonst die relativen Namen)

# --- Eigene Hilfsprogramme des Setups (MinGW, statisch, ohne MinGW-DLLs) ----------------------------------------
# Vor MSI und Setup gebaut, damit sie wie tangenta.exe vor dem Einpacken signiert werden können (-Stage Binaries)
$setupWork = Join-Path $work 'setup'
if (Test-Path $setupWork) { Remove-Item -Recurse -Force $setupWork }
$runtime = Join-Path $setupWork 'runtime'
$ui = Join-Path $setupWork 'ui'
New-Item -ItemType Directory -Force $runtime, $ui | Out-Null
$runtime = (Get-Item -LiteralPath $runtime).FullName
$ui = (Get-Item -LiteralPath $ui).FullName
# Versionsnummern für die Dateieigenschaften von Stub, Hilfsprogramm und tangenta-msi.dll (setup-versioninfo.rc): die
# Kopfdatei aus dem Bauordner, mit derselben Baunummer im 4. Feld wie tangenta.exe (VEK_RC_BUILD, CMakeLists.txt; ohne
# sie ersetzt Windows Installer beim Aktualisieren auf einen neuen Bau derselben Version die eigenen Dateien nicht)
$versionHeader = Join-Path $build 'generated\tangenta-version-rc.h'
if (-not (Test-Path $versionHeader) -or (Get-Content $versionHeader -Raw) -notmatch '#define VEK_RC_BUILD (\d+)') {
    throw "Baunummer VEK_RC_BUILD fehlt in $versionHeader (CMake-Konfiguration)"
}
$buildNumber = [int]$Matches[1]
Copy-Item $versionHeader (Join-Path $setupWork 'tangenta-version-rc.h') -Force
Write-Host "Baunummer $buildNumber (Dateiversion $version.$buildNumber)"
# tangenta-msi.dll mit den Custom Actions (MinGW, statisch: läuft ohne MinGW-DLLs aus dem MSI):
# DetectTemplateLanguage (template-language.cpp), NormalizeSelection, SkipPresentFonts, PrepareLegacyFonts,
# RemoveLegacyFonts, RemoveDownloadedModels, DownloadDirectML (msi-actions.cpp; DirectML von nuget.org mit
# src\core\ZipRange.cpp und miniz, Quelle und Prüfsummen aus <Bauordner>\generated\directml-source.h, das CMake aus
# packaging\third-party-downloads.json erzeugt)
$msiDll = Join-Path $work 'tangenta-msi.dll'
$generated = Join-Path $build 'generated'
if (-not (Test-Path (Join-Path $generated 'directml-source.h'))) { throw "directml-source.h fehlt in $generated (CMake-Konfiguration)" }
& windres --include-dir $setupWork (Join-Path $setupSrc 'msi-actions.rc') -O coff -o (Join-Path $setupWork 'msi-actions.res')
if ($LASTEXITCODE -ne 0) { throw 'Ressourcen von tangenta-msi.dll nicht übersetzt' }
& gcc -O2 -w -c (Join-Path $source 'third_party\miniz\miniz.c') -o (Join-Path $setupWork 'miniz.o')
if ($LASTEXITCODE -ne 0) { throw 'miniz für tangenta-msi.dll nicht übersetzt' }
& g++ -std=c++17 -O2 -s -shared -static "-I$generated" ("-I" + (Join-Path $source 'src\core')) ("-I" + (Join-Path $source 'third_party\miniz')) `
    (Join-Path $setupSrc 'template-language.cpp') (Join-Path $setupSrc 'msi-actions.cpp') (Join-Path $source 'src\core\ZipRange.cpp') `
    (Join-Path $setupWork 'miniz.o') (Join-Path $setupWork 'msi-actions.res') -o $msiDll `
    -lmsi -ladvapi32 -lgdi32 -luser32 -lwinhttp -lbcrypt -ldxgi -ldxguid
if ($LASTEXITCODE -ne 0) { throw 'tangenta-msi.dll nicht gebaut' }
& windres --include-dir $setupWork (Join-Path $setupSrc 'setup-stub.rc') -O coff -o (Join-Path $setupWork 'setup-stub.res')
if ($LASTEXITCODE -ne 0) { throw 'Ressourcen des Stubs nicht übersetzt' }
$stub = Join-Path $setupWork 'setup-stub.exe'
$packer = Join-Path $setupWork 'setup-pack.exe'
& g++ -std=c++17 -O2 -s -static -municode -mwindows (Join-Path $setupSrc 'setup-stub.cpp') (Join-Path $setupWork 'setup-stub.res') -o $stub -lbcrypt -lcabinet -ladvapi32 -lshell32
if ($LASTEXITCODE -ne 0) { throw 'Setup-Stub nicht gebaut' }
& g++ -std=c++17 -O2 -s -static -municode -DSETUP_PACKER (Join-Path $setupSrc 'setup-stub.cpp') -o $packer -lbcrypt -lcabinet -ladvapi32 -lshell32
if ($LASTEXITCODE -ne 0) { throw 'Packer nicht gebaut' }
# Hilfsprogramm für «Ändern» in «Apps» (ROKA 15.12.2026): startet die Setup-Kopie oder fragt nach dem Setup bzw. lädt es
& windres --include-dir $setupWork (Join-Path $setupSrc 'setup-helper.rc') -O coff -o (Join-Path $setupWork 'setup-helper.res')
if ($LASTEXITCODE -ne 0) { throw 'Ressourcen des Hilfsprogramms nicht übersetzt' }
$setupHelper = Join-Path $setupWork 'tangenta-setup-helper.exe'
& g++ -std=c++17 -O2 -s -static -municode -mwindows -DSETUP_HELPER (Join-Path $setupSrc 'setup-stub.cpp') (Join-Path $setupWork 'setup-helper.res') -o $setupHelper -lbcrypt -lcabinet -ladvapi32 -lshell32 -lwinhttp -lcomctl32 -lcomdlg32 -lole32 -luuid
if ($LASTEXITCODE -ne 0) { throw 'Hilfsprogramm tangenta-setup-helper.exe nicht gebaut' }

# --- Signieren (SignPath Foundation): eigene Programmdateien vor dem Einpacken ----------------------------------
# Erste Signieranfrage: diese fünf Dateien (packaging\windows\signpath\artifact-configuration-binaries.xml). Der Stub
# selbst wird erst als fertiges Setup signiert (zweite Anfrage), Fremd-DLLs bleiben unsigniert (SignPath: «sign your
# own binaries only»).
$ownBinaries = [ordered]@{
    'program\tangenta.exe'            = Join-Path $dist 'tangenta.exe'
    'program\tangenta-thumbs.dll'     = Join-Path $dist 'tangenta-thumbs.dll'
    'setup\tangenta-setup.exe'        = $setupExe
    'setup\tangenta-setup-helper.exe' = $setupHelper
    'setup\tangenta-msi.dll'          = $msiDll
}
$shipSetupExe = $setupExe # tangenta-setup.exe, die ins Setup kommt
if ($Stage -eq 'Binaries') {
    $unsigned = Join-Path $out 'unsigned-binaries'
    if (Test-Path $unsigned) { Remove-Item -Recurse -Force $unsigned }
    foreach ($rel in $ownBinaries.Keys) {
        $target = Join-Path $unsigned $rel
        New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
        Copy-Item -LiteralPath $ownBinaries[$rel] -Destination $target
    }
    Write-Host "Zum Signieren bereit: $unsigned"
    return
}
if ($SignedBinaries) {
    foreach ($rel in $ownBinaries.Keys) {
        $signed = Join-Path $SignedBinaries $rel
        if (-not (Test-Path -LiteralPath $signed)) { throw "Signierte Datei fehlt: $signed" }
        $sig = Get-AuthenticodeSignature -LiteralPath $signed
        $ok = $sig.Status -eq 'Valid' -or ($AllowTestSignature -and $sig.SignerCertificate -and $sig.Status -notin 'NotSigned', 'HashMismatch')
        if (-not $ok) { throw "Signatur von $signed nicht gültig: $($sig.Status) $($sig.StatusMessage)" }
        Write-Host "Signiert ($($sig.SignerCertificate.Subject)): $rel"
        if ($rel -eq 'setup\tangenta-setup.exe') {
            # Bauordner nicht verändern: die signierte Fassung geht nur ins Setup
            $shipSetupExe = Join-Path $setupWork 'tangenta-setup.exe'
            Copy-Item -LiteralPath $signed -Destination $shipSetupExe -Force
        } else {
            Copy-Item -LiteralPath $signed -Destination $ownBinaries[$rel] -Force
        }
    }
}

# Lizenz als RTF (MSI-Dialog und Lesefeld im Setup): Absätze fliessen, Überschriften fett,
# eingerückte Blöcke (Titel, Beispieltexte am Schluss) behalten ihre Zeilen
function Rtf-Escape([string]$s) {
    $s = $s -replace '\\', '\\' -replace '\{', '\{' -replace '\}', '\}'
    return [regex]::Replace($s, '[^\x00-\x7f]', { param($m) '\u' + [int][char]$m.Value + '?' })
}
$license = (Get-Content (Join-Path $source 'LICENSE') -Raw -Encoding UTF8) -replace "`r`n", "`n"
$rtf = New-Object Text.StringBuilder
[void]$rtf.Append('{\rtf1\ansi\deff0{\fonttbl{\f0\fswiss Segoe UI;}{\f1\fmodern Consolas;}}\viewkind4\uc1\f0\fs18\sa120' + "`r`n")
foreach ($para in ($license.Trim("`n") -split "`n\s*`n")) {
    $lines = $para -split "`n"
    $text = ($lines | ForEach-Object { $_.Trim() }) -join ' ' -replace '\s{2,}', ' '
    if (($lines | Where-Object { $_ -notmatch '^\s{8,}\S' }).Count -eq 0) {
        # zentrierter Titelblock
        $body = ($lines | ForEach-Object { Rtf-Escape $_.Trim() }) -join '\line '
        [void]$rtf.Append("\pard\qc\sa120\b $body\b0\par`r`n")
    } elseif ($lines.Count -eq 1 -and $text -match '^(\d+\. .{3,70}\.|Preamble|TERMS AND CONDITIONS|END OF TERMS AND CONDITIONS|How to Apply These Terms to Your New Programs\.)$') {
        [void]$rtf.Append("\pard\sb160\sa80\b $(Rtf-Escape $text)\b0\par`r`n")
    } elseif (($lines | Where-Object { $_ -match '^\s{4,}\S' }).Count -eq $lines.Count) {
        # Beispieltext (Hinweise für eigene Programme): Zeilen wie im Original
        $body = ($lines | ForEach-Object { Rtf-Escape $_.Trim() }) -join '\line '
        [void]$rtf.Append("\pard\li360\sa120\f1\fs16 $body\f0\fs18\par`r`n")
    } else {
        [void]$rtf.Append("\pard\sa120 $(Rtf-Escape $text)\par`r`n")
    }
}
[void]$rtf.Append('}')
Set-Content -Path (Join-Path $work 'license.rtf') -Encoding ASCII -Value $rtf.ToString()

# Verzeichnisbaum und Komponenten aus dem Programmordner erzeugen (WiX 4 kennt kein <Files>)
function Id([string]$prefix, [string]$path) {
    $sha = [System.Security.Cryptography.SHA1]::Create()
    $hash = ($sha.ComputeHash([Text.Encoding]::UTF8.GetBytes($path.ToLowerInvariant())) | ForEach-Object { $_.ToString('x2') }) -join ''
    return $prefix + $hash.Substring(0, 24)
}
function Esc([string]$s) { return [Security.SecurityElement]::Escape($s) }
# Cabs (Media) werden zugeteilt statt per MediaTemplate: das Programm in Stücken bis 200 MB (WiX packt die Cabs
# gleichzeitig), die Schriften ebenso, die Vorlagen nach Gruppen (siehe unten), die KI-Modelle je in ein eigenes
$mediaLimit = 200MB
$script:disk = 1
$script:diskBytes = 0
function Next-Disk([int64]$bytes) {
    if ($script:diskBytes -gt 0 -and $script:diskBytes + $bytes -gt $mediaLimit) { $script:disk++; $script:diskBytes = 0 }
    $script:diskBytes += $bytes
    return $script:disk
}
# Fremdformate, die TANGENTA öffnet (MainWindow::vectorImportSuffixes): erscheinen unter «Öffnen mit»
$openWith = @('cdr', 'cmx', 'svg', 'ai', 'eps', 'ps', 'dxf', 'pdf')
$sb = New-Object Text.StringBuilder
# Wählbare Sprachpakete des Programms (Code, Grösse) fürs Setup-Manifest
$uiLangPacks = New-Object System.Collections.ArrayList
function Emit-Directory([string]$dir, [string]$indent) {
    foreach ($file in Get-ChildItem -LiteralPath $dir -File | Sort-Object Name) {
        $rel = $file.FullName.Substring($dist.Length + 1)
        $fileId = if ($rel -eq 'tangenta.exe') { 'MainExe' } else { Id 'f' $rel }
        # Sprachpaket lang\<code>.rcc (ausser de): nur mit UILANG=All oder dem Code in der Liste (NormalizeSelection setzt
        # UILANGALL/UILANGLIST); transitiv, damit «Ändern» Sprachen hinzufügt oder entfernt
        $langCondition = ''
        if ($rel -match '^lang\\([a-z]{2})\.rcc$') {
            $code = $Matches[1]
            if ($code -ne 'de') {
                [void]$uiLangPacks.Add([ordered]@{ code = $code; bytes = [int64]$file.Length })
                $cond = Esc "UILANGALL OR UILANGLIST ~>< `",$code,`""
                $langCondition = " Condition=`"$cond`" Transitive=`"yes`""
            }
        }
        [void]$sb.AppendLine("$indent<Component Id=`"$(Id 'c' $rel)`"$langCondition Bitness=`"always64`" DiskId=`"$(Next-Disk $file.Length)`">")
        [void]$sb.AppendLine("$indent  <File Id=`"$fileId`" Source=`"$(Esc $file.FullName)`" KeyPath=`"yes`">")
        if ($rel -eq 'tangenta.exe') {
            # Startmenü: eigene Komponente StartMenuShortcut (nicht angekündigt, siehe unten)
            [void]$sb.AppendLine("$indent  </File>")
            # Link-Protokoll tangenta:ofe|u|<Adresse> («In TANGENTA bearbeiten» im ThurWiki, wie ms-word:)
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta`" Type=`"string`" Value=`"URL:TANGENTA`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta`" Name=`"URL Protocol`" Type=`"string`" Value=`"`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta\DefaultIcon`" Type=`"string`" Value=`"[#MainExe],0`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta\shell\open\command`" Type=`"string`" Value=`"&quot;[#MainExe]&quot; &quot;%1&quot;`" />")
            # Zielordner für das nächste Setup (schlägt ihn beim Aktualisieren wieder vor)
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\TANGENTA`" Name=`"InstallFolder`" Type=`"string`" Value=`"[INSTALLFOLDER]`" />")
            [void]$sb.AppendLine("$indent</Component>")
            # Dateitypen (ASSOCIATE, Vorgabe 1; im Setup unter Zielordner und Optionen): eigenes Format fest verknüpft
            # (nicht angekündigt), gleiche ProgIds wie MainWindow::registerFileTypes. Transitiv: «Ändern» kann es umschalten.
            [void]$sb.AppendLine("$indent<Component Id=`"FileAssociations`" Condition=`"ASSOCIATE &lt;&gt; &quot;0&quot;`" Transitive=`"yes`" Bitness=`"always64`" DiskId=`"1`">")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\TANGENTA`" Name=`"Associate`" Type=`"integer`" Value=`"1`" KeyPath=`"yes`" />")
            [void]$sb.AppendLine("$indent  <ProgId Id=`"Tangenta.Document`" Description=`"TANGENTA-Zeichnung`" Icon=`"MainExe`" IconIndex=`"0`">")
            [void]$sb.AppendLine("$indent    <Extension Id=`"vek`" ContentType=`"application/x-tangenta`">")
            [void]$sb.AppendLine("$indent      <Verb Id=`"open`" Command=`"Öffnen`" TargetFile=`"MainExe`" Argument=`"&quot;%1&quot;`" />")
            [void]$sb.AppendLine("$indent    </Extension>")
            [void]$sb.AppendLine("$indent  </ProgId>")
            # Vorlagen: Öffnen ergibt ein neues Dokument (MainWindow::openFile)
            [void]$sb.AppendLine("$indent  <ProgId Id=`"Tangenta.Template`" Description=`"TANGENTA-Vorlage`" Icon=`"MainExe`" IconIndex=`"0`">")
            [void]$sb.AppendLine("$indent    <Extension Id=`"vte`" ContentType=`"application/x-tangenta-template`">")
            [void]$sb.AppendLine("$indent      <Verb Id=`"open`" Command=`"Neu`" TargetFile=`"MainExe`" Argument=`"&quot;%1&quot;`" />")
            [void]$sb.AppendLine("$indent    </Extension>")
            [void]$sb.AppendLine("$indent  </ProgId>")
            # Fremdformate nur unter «Öffnen mit», das bisherige Standardprogramm bleibt
            [void]$sb.AppendLine("$indent  <ProgId Id=`"Tangenta.Import`" Description=`"Zeichnung (TANGENTA)`" Icon=`"MainExe`" IconIndex=`"0`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\Tangenta.Import\shell\open\command`" Type=`"string`" Value=`"&quot;[#MainExe]&quot; &quot;%1&quot;`" />")
            foreach ($ext in $openWith) {
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\.$ext\OpenWithProgids`" Name=`"Tangenta.Import`" Type=`"string`" Value=`"`" />")
            }
            # Eintrag in Einstellungen > Apps > Standard-Apps
            $cap = 'Software\TANGENTA\Capabilities'
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$cap`" Name=`"ApplicationName`" Type=`"string`" Value=`"TANGENTA`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$cap`" Name=`"ApplicationDescription`" Type=`"string`" Value=`"Vektorgrafik`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$cap\FileAssociations`" Name=`".vek`" Type=`"string`" Value=`"Tangenta.Document`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$cap\FileAssociations`" Name=`".vte`" Type=`"string`" Value=`"Tangenta.Template`" />")
            foreach ($ext in $openWith) {
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$cap\FileAssociations`" Name=`".$ext`" Type=`"string`" Value=`"Tangenta.Import`" />")
            }
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\RegisteredApplications`" Name=`"TANGENTA`" Type=`"string`" Value=`"$cap`" />")
            [void]$sb.AppendLine("$indent</Component>")
            continue
        } elseif ($rel -eq 'tangenta-thumbs.dll') {
            [void]$sb.AppendLine("$indent  </File>")
            # Explorer-Vorschau für .vek/.vte aus src/shell: Miniaturansicht (IThumbnailProvider) und Vorschaufenster
            # (IPreviewHandler, Alt+P, läuft in prevhost.exe). Kennungen wie in src/shell/ShellModule.cpp und
            # MainWindow::registerThumbnailHandler (Vergleich: tst_tools::explorerHandlerIds)
            $thumbnailClsid = '{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}'
            $previewClsid = '{287008CC-0A45-4405-A75D-5C7042A253BD}'
            $thumbnailHandler = '{e357fccd-a995-4576-b01f-234630154e96}'
            $previewHandler = '{8895b1c6-b41f-4c1c-a562-0d564250836f}'
            $prevhostAppId = '{6d2b5079-2f0b-48dd-ab7f-97cec514d30b}'  # prevhost.exe, 64 Bit
            $previewName = 'TANGENTA-Vorschaufenster'
            foreach ($server in @(@($thumbnailClsid, 'TANGENTA-Vorschau'), @($previewClsid, $previewName))) {
                $key = "Software\Classes\CLSID\$($server[0])"
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$key`" Type=`"string`" Value=`"$($server[1])`" />")
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$key\InprocServer32`" Type=`"string`" Value=`"[#$fileId]`" />")
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"$key\InprocServer32`" Name=`"ThreadingModel`" Type=`"string`" Value=`"Apartment`" />")
            }
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\CLSID\$previewClsid`" Name=`"DisplayName`" Type=`"string`" Value=`"$previewName`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\CLSID\$previewClsid`" Name=`"AppID`" Type=`"string`" Value=`"$prevhostAppId`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Microsoft\Windows\CurrentVersion\PreviewHandlers`" Name=`"$previewClsid`" Type=`"string`" Value=`"$previewName`" />")
            foreach ($ext in 'vek', 'vte') {
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\.$ext\ShellEx\$thumbnailHandler`" Type=`"string`" Value=`"$thumbnailClsid`" />")
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\.$ext\ShellEx\$previewHandler`" Type=`"string`" Value=`"$previewClsid`" />")
            }
        } else {
            [void]$sb.AppendLine("$indent  </File>")
        }
        [void]$sb.AppendLine("$indent</Component>")
    }
    foreach ($sub in Get-ChildItem -LiteralPath $dir -Directory | Sort-Object Name) {
        $rel = $sub.FullName.Substring($dist.Length + 1)
        [void]$sb.AppendLine("$indent<Directory Id=`"$(Id 'd' $rel)`" Name=`"$(Esc $sub.Name)`">")
        Emit-Directory $sub.FullName ($indent + '  ')
        [void]$sb.AppendLine("$indent</Directory>")
    }
}
# Mitgelieferte Schriften (ROKA 14.12.2026, löst den Dialog nach der Installation ab): das MSI installiert die gewählten
# Familien selbst nach C:\Windows\Fonts (Font-Tabelle, für alle Programme), ohne Kopie im Programmordner. Je Schnitt eine
# Komponente mit Bedingung auf FONTS (NormalizeSelection macht daraus FONTSLIST/FONTSALL), transitiv: «Ändern» im Setup
# installiert hinzugekommene und entfernt abgewählte. Schriften, die schon anders im System sind, lässt SkipPresentFonts
# aus; Schriften des alten Setups (bis 0.94) übernimmt bzw. entfernt RemoveLegacyFonts. Gruppen und Kategorien wie im
# Programm: tangenta-setup.exe --font-table (src/core/BundledFontIndex.cpp).
# Schriften: im Repository unter packaging\fonts\bundled (ROKA 16.12.2026, mit fonts-index.json; nachführen mit
# VEK_FONT_CACHE=packaging\fonts\bundled python tools\fonts\fetch_fonts.py), sonst build\fonts-cache
$bundledFonts = Join-Path $source 'packaging\fonts\bundled'
$fontCache = if ($FontCache) { $FontCache } elseif ($env:VEK_FONT_CACHE) { $env:VEK_FONT_CACHE } `
             elseif (Test-Path (Join-Path $bundledFonts 'fonts-index.json')) { $bundledFonts } else { Join-Path $source 'build\fonts-cache' }
if (Test-Path -LiteralPath $fontCache) { $fontCache = (Get-Item -LiteralPath $fontCache).FullName }
$fontIndex = Join-Path $fontCache 'fonts-index.json'
foreach ($old in 'fonts', 'fonts-licenses') { $p = Join-Path $dist $old; if (Test-Path $p) { Remove-Item -Recurse -Force $p } }
$fontTable = Join-Path $work 'font-table.json'
$fonts = @()
if (Test-Path $fontIndex) {
    & $setupExe --font-table $fontCache (Join-Path $source 'packaging\fonts\fonts-approved.json') $fontTable
    if ($LASTEXITCODE -ne 0) { throw 'Schriftentabelle nicht erzeugt (tangenta-setup --font-table)' }
    # PowerShell 5.1 gibt ein JSON-Feld als ein Objekt weiter: ausrollen
    $fonts = @((Get-Content $fontTable -Raw -Encoding UTF8 | ConvertFrom-Json) | ForEach-Object { $_ })
    # Jede Familie braucht ihren Lizenztext (OFL 1.1 Bedingung 2): fehlt er oder ist die Datei leer, bricht der Bau ab
    # (bis 0.94 lagen 131 leere OFL.txt im Paket, ROKA 14.12.2026; tools\fonts\fetch_fonts.py lädt sie neu)
    $licenseProblems = @()
    foreach ($folder in $fonts | ForEach-Object { ($_.file -split '/')[0] } | Sort-Object -Unique) {
        $licenses = @(Get-ChildItem -LiteralPath (Join-Path $fontCache $folder) -File | Where-Object { $_.Name -match '(OFL|LICEN[CS]E|UFL|GUST)' })
        if ($licenses.Count -eq 0) { $licenseProblems += "$folder`: keine Lizenzdatei" }
        foreach ($l in $licenses | Where-Object { $_.Length -eq 0 }) { $licenseProblems += "$folder`: $($l.Name) ist leer" }
    }
    if ($licenseProblems.Count -gt 0) {
        throw "Lizenztexte der Schriften fehlen oder sind leer (python tools\fonts\fetch_fonts.py):`n  " + ($licenseProblems -join "`n  ")
    }
    # Lizenztexte der Schriften in den Programmordner (fonts-licenses\<Familie>\...)
    foreach ($lic in Get-ChildItem $fontCache -Recurse -File | Where-Object { $_.Name -match '(OFL|LICEN[CS]E|UFL|GUST)' -and $_.FullName -notlike '*\_api\*' }) {
        $rel = $lic.FullName.Substring($fontCache.Length + 1)
        $destination = Join-Path $dist (Join-Path 'fonts-licenses' $rel)
        New-Item -ItemType Directory -Force (Split-Path $destination) | Out-Null
        Copy-Item $lic.FullName $destination -Force
    }
    Write-Host "Schriften: $($fonts.Count) Schnitte in $(@($fonts | Group-Object group).Count) Familien"
} else {
    Write-Warning "Keine Schriften ($fontIndex fehlt): tools\fonts\fetch_fonts.py ausführen"
}
Emit-Directory $dist '        '
$icon = Join-Path $source 'resources\brand\tangenta.ico'
$programMedia = 1..$script:disk
$programBytes = (Get-ChildItem -LiteralPath $dist -Recurse -File | Where-Object { $_.FullName -notlike "$modelDir\*" } | Measure-Object Length -Sum).Sum
# Die wählbaren Sprachpakete zählt das Setup je nach Auswahl dazu (Manifest uiLanguages)
foreach ($langPack in $uiLangPacks) { $programBytes -= $langPack.bytes }
if ($uiLangPacks.Count -eq 0) { throw 'Keine Sprachpakete lang\<code>.rcc im Programmordner (build-windows.ps1)' }

$categoryKeys = @{ san = 'sans'; ser = 'serif'; dis = 'display'; hand = 'script'; tech = 'mono'; dek = 'decorative'; hist = 'historic' }
$fontXml = New-Object Text.StringBuilder
$fontRows = New-Object Text.StringBuilder
$fontIds = @()
$fontMedia = @()
$script:diskBytes = $mediaLimit # neues Cab
foreach ($face in $fonts) {
    $src = Join-Path $fontCache ($face.file -replace '/', '\')
    $name = Split-Path $face.file -Leaf
    $cid = Id 'cf' $face.file
    $fontIds += $cid
    $d = Next-Disk ([int64]$face.bytes)
    if ($fontMedia -notcontains $d) { $fontMedia += $d }
    $group = $face.group.ToLowerInvariant()
    $cond = "FONTSALL OR FONTSLIST ~&gt;&lt; &quot;,$($categoryKeys[$face.category]),&quot; OR FONTSLIST ~&gt;&lt; &quot;,$(Esc $group),&quot;"
    if ($face.recommended) { $cond += ' OR FONTSLIST ~&gt;&lt; &quot;,recommended,&quot;' }
    # Schon anders im System (SkipPresentFonts): nicht anfassen
    $cond = "($cond) AND NOT FONTSSKIP ~&gt;&lt; &quot;|$(Esc $name.ToLowerInvariant())|&quot;"
    # Datei und Eintrag unter ...\CurrentVersion\Fonts statt der Font-Tabelle (ROKA 15.12.2026): RegisterFonts meldete
    # jede Schrift einzeln mit WM_FONTCHANGE an alle Fenster, 258 von 314 s einer typischen Installation (909 Schnitte,
    # VM-Messung). Windows zeigt Schriften mit Datei und Eintrag sofort an; offene Programme benachrichtigt der erhöhte
    # Teil des Setups einmal am Ende. Zurückrollen, Reparieren und Entfernen erledigt Windows Installer wie bei allen
    # Dateien und Registry-Werten der Komponente.
    $registry = "$($face.fullname) ($($face.kind))"
    [void]$fontXml.AppendLine("      <Component Id=`"$cid`" Condition=`"$cond`" Transitive=`"yes`" DiskId=`"$d`" Bitness=`"always64`">")
    [void]$fontXml.AppendLine("        <File Id=`"$(Id 'ff' $face.file)`" Name=`"$(Esc $name)`" Source=`"$(Esc $src)`" KeyPath=`"yes`" />")
    [void]$fontXml.AppendLine("        <RegistryValue Root=`"HKLM`" Key=`"SOFTWARE\Microsoft\Windows NT\CurrentVersion\Fonts`" Name=`"$(Esc $registry)`" Type=`"string`" Value=`"$(Esc $name)`" />")
    [void]$fontXml.AppendLine('      </Component>')
    [void]$fontRows.AppendLine("      <Row><Data Column=`"Component_`" Value=`"$cid`" /><Data Column=`"Registry`" Value=`"$(Esc $registry)`" /><Data Column=`"FileName`" Value=`"$(Esc $name)`" /></Row>")
}

# Mitgelieferte Vorlagen (ROKA 03.12./07.12.2026) in vier Sprachen in den globalen Vorlagenordner
# C:\ProgramData\Tangenta\Vorlagen\<sprache>\<Kategorie>. Installiert werden nur die Sprachen in TEMPLATELANG
# (de, en, fr, it, Liste de,fr, All, None) und die Kategorien in TEMPLATECATS (englische Schlüssel, Vorgabe All);
# TEMPLATELANG leer = Auswahl der installierten Version, sonst setzt sie die Custom Action aus tangenta-msi.dll
# (packaging\windows\template-language.cpp) nach der Anzeigesprache von Windows. Transitiv: «Ändern» im Setup fügt
# Sprachen und Kategorien hinzu oder entfernt sie. Update ersetzt nur diese Dateien, von der IT dazugelegte bleiben. Der
# Ordner steht zusätzlich in HKLM\Software\TANGENTA GlobalTemplateFolder (+ GlobalTemplateFolderHasPriority, Vorgabe 0;
# Rangfolge in TemplateLibrary.h).
$tplLanguages = 'de', 'en', 'fr', 'it'
# Kategorien je Sprache -> gemeinsamer Schlüssel (englischer Ordnername)
$tplCategories = @{
    'Broschüren' = 'Brochures'; 'Opuscoli' = 'Brochures'
    'Visitenkarten' = 'Business-Cards'; 'Cartes-de-visite' = 'Business-Cards'; 'Biglietti-da-visita' = 'Business-Cards'
    'Kalender' = 'Calendars'; 'Calendriers' = 'Calendars'; 'Calendari' = 'Calendars'
    'Karten' = 'Cards'; 'Cartes' = 'Cards'; 'Biglietti' = 'Cards'
    'Verein' = 'Clubs'; 'Associations' = 'Clubs'; 'Associazioni' = 'Clubs'
    'Flyer' = 'Flyers'; 'Volantini' = 'Flyers'
    'Haushalt' = 'Household'; 'Maison' = 'Household'; 'Casa' = 'Household'
    'Einladungen' = 'Invitations'; 'Inviti' = 'Invitations'
    'Etiketten' = 'Labels'; 'Étiquettes' = 'Labels'; 'Etichette' = 'Labels'
    'Speisekarten' = 'Menus'; 'Menu' = 'Menus'
    'Büro' = 'Office'; 'Bureau' = 'Office'; 'Ufficio' = 'Office'
    'Bewerbung' = 'Job-Applications'; 'Candidatures' = 'Job-Applications'; 'Candidature' = 'Job-Applications'
    'Loghi' = 'Logos' # de, en, fr: Logos
    'Präsentationen' = 'Presentations'; 'Présentations' = 'Presentations'; 'Presentazioni' = 'Presentations'
    'Plakate' = 'Posters'; 'Affiches' = 'Posters'; 'Manifesti' = 'Posters'
    'Schule' = 'School'; 'École' = 'School'; 'Scuola' = 'School'
    'Social-Media' = 'Social-Media'; 'Réseaux-sociaux' = 'Social-Media' # it: Social-media (Schlüssel ohne Gross/klein)
    'Gutscheine-und-Urkunden' = 'Vouchers-and-Certificates'; 'Bons-et-diplômes' = 'Vouchers-and-Certificates'; 'Buoni-e-attestati' = 'Vouchers-and-Certificates'
}
function Category-Key([string]$folder) {
    if ($tplCategories.ContainsKey($folder)) { return $tplCategories[$folder] }
    return $folder # englische Ordner heissen wie ihr Schlüssel
}
$tplSource = Join-Path $source 'packaging\templates'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$templates = @()
foreach ($lang in $tplLanguages) {
    $langDir = Join-Path $tplSource $lang
    if (-not (Test-Path -LiteralPath $langDir)) { throw "Vorlagen fehlen: $langDir" }
    foreach ($cat in Get-ChildItem -LiteralPath $langDir -Directory | Sort-Object Name) {
        foreach ($f in Get-ChildItem -LiteralPath $cat.FullName -File | Where-Object Extension -eq '.vte' | Sort-Object Name) {
            $zip = [IO.Compression.ZipFile]::OpenRead($f.FullName)
            try { $images = @($zip.Entries | Where-Object { $_.FullName.StartsWith('images/') } | ForEach-Object { $_.FullName }) }
            finally { $zip.Dispose() }
            $templates += [pscustomobject]@{ Lang = $lang; Category = $cat.Name; Key = (Category-Key $cat.Name); File = $f; Rel = "$lang\$($cat.Name)\$($f.Name)"
                                             Images = $images; Group = 0; Disk = 0 }
        }
    }
}
# Grösse: Die Sprachfassungen einer Vorlage enthalten dieselben Bilder (images/<sha1>, im ZIP unkomprimiert). LZX findet
# Wiederholungen nur in einem Fenster von 2 MB, und WiX ordnet die Dateien eines Cabs nach Zielordner: in einem
# gemeinsamen Cab lägen die Fassungen über 100 MB auseinander. Darum kommt jede Gruppe von Vorlagen mit gemeinsamen
# Bildern in ein eigenes Cab, darin folgen de, en, fr, it direkt aufeinander (gemessen 07.12.2026 mit 4 x 156
# Vorlagen, Übersetzungen nachgebildet: 227 statt 445 MB). Vorlagen ohne gemeinsame Bilder teilen sich Cabs bis 200 MB.
$owner = @{}   # Bild -> Gruppe
$nextGroup = 1
foreach ($t in $templates) {
    $found = @($t.Images | Where-Object { $owner.ContainsKey($_) } | ForEach-Object { $owner[$_] } | Sort-Object -Unique)
    if ($found.Count -eq 0) {
        $t.Group = $nextGroup++
    } else {
        $t.Group = $found[0]
        foreach ($other in $found | Select-Object -Skip 1) { # verbindet zwei Gruppen
            foreach ($u in $templates) { if ($u.Group -eq $other) { $u.Group = $found[0] } }
            foreach ($k in @($owner.Keys)) { if ($owner[$k] -eq $other) { $owner[$k] = $found[0] } }
        }
    }
    foreach ($i in $t.Images) { $owner[$i] = $t.Group }
}
$tplMedia = @()
$restDisk = 0
$restBytes = 0
foreach ($grp in $templates | Group-Object Group) {
    if ($grp.Count -gt 1) {
        $d = ++$script:disk
        $tplMedia += $d
    } else {
        $bytes = $grp.Group[0].File.Length
        if (-not $restDisk -or $restBytes + $bytes -gt $mediaLimit) { $restDisk = ++$script:disk; $restBytes = 0; $tplMedia += $restDisk }
        $restBytes += $bytes
        $d = $restDisk
    }
    foreach ($t in $grp.Group) { $t.Disk = $d }
}
$tplXml = New-Object Text.StringBuilder
$tplIds = @()
foreach ($lang in $tplLanguages) {
    [void]$tplXml.AppendLine("          <Directory Id=`"$(Id 'dl' $lang)`" Name=`"$lang`">")
    foreach ($cat in $templates | Where-Object Lang -eq $lang | Group-Object Category) {
        $key = $cat.Group[0].Key.ToLowerInvariant()
        $condition = Esc "(TEMPLATELANG ~= `"All`" OR TEMPLATELANG ~>< `"$lang`") AND (TEMPLATECATSALL OR TEMPLATECATSLIST ~>< `",$key,`")"
        [void]$tplXml.AppendLine("            <Directory Id=`"$(Id 'dt' "$lang\$($cat.Name)")`" Name=`"$(Esc $cat.Name)`">")
        foreach ($t in $cat.Group) {
            $cid = Id 'ct' $t.Rel
            $tplIds += $cid
            [void]$tplXml.AppendLine("              <Component Id=`"$cid`" Condition=`"$condition`" Transitive=`"yes`" DiskId=`"$($t.Disk)`" Bitness=`"always64`"><File Id=`"$(Id 'ft' $t.Rel)`" Source=`"$(Esc $t.File.FullName)`" KeyPath=`"yes`" /></Component>")
        }
        [void]$tplXml.AppendLine('            </Directory>')
    }
    [void]$tplXml.AppendLine('          </Directory>')
    Write-Host "Vorlagen $lang`: $(@($templates | Where-Object Lang -eq $lang).Count) Dateien"
}
Write-Host "Vorlagen: $($tplMedia.Count) Cabs für $(@($templates | Group-Object Group).Count) Gruppen"
# tangenta-msi.dll (Custom Actions) ist oben gebaut bzw. signiert übernommen


$product = @"
<Wix xmlns="http://wixtoolset.org/schemas/v4/wxs" xmlns:ui="http://wixtoolset.org/schemas/v4/wxs/ui">
  <Package Name="TANGENTA" Manufacturer="$manufacturer" Version="$version" UpgradeCode="$upgradeMsi"
           Scope="perMachine" Language="1031" Codepage="1252" Compressed="yes">
    <SummaryInformation Description="TANGENTA $version - Vektorgrafik" Manufacturer="$manufacturer" />
    <!-- Neue Fassung zuerst, dann die alte entfernen: gemeinsame Komponenten (gleiche GUID, z.B. die Schriften) bleiben
         liegen, geladene Schriften müssen nicht ersetzt werden (sonst Neustart). Gleiche Version neu gebaut = Update. -->
    <MajorUpgrade Schedule="afterInstallExecute" AllowSameVersionUpgrades="yes"
                  DowngradeErrorMessage="Eine neuere Version von TANGENTA ist bereits installiert." />
@@MEDIA@@    <Icon Id="TangentaIcon.ico" SourceFile="$(Esc $icon)" />
    <Property Id="ARPPRODUCTICON" Value="TangentaIcon.ico" />
    <Property Id="ARPURLINFOABOUT" Value="$homepage" />
    <Property Id="ARPHELPLINK" Value="$homepage" />
    <Property Id="DESKTOPSHORTCUT" Value="0" />
    <Property Id="ASSOCIATE" Value="1" Secure="yes" />
    <Property Id="MODELS" Value="All" Secure="yes" />
    <!-- Automatisch nach neuen Versionen suchen (ROKA 16.12.2026): UPDATECHECK=1|0, leer = bisherige Wahl, sonst 1. Steht als
         UpdateCheck in HKLM\Software\TANGENTA, TANGENTA nimmt es als Vorgabe und fragt dann nicht mehr (Perspective.h) -->
    <Property Id="UPDATECHECK" Secure="yes" />
    <Property Id="PREVIOUSUPDATECHECK" Secure="yes">
      <RegistrySearch Id="FindUpdateCheck" Root="HKLM" Key="Software\TANGENTA" Name="UpdateCheck" Type="raw" Bitness="always64" />
    </Property>
    <SetProperty Id="UPDATECHECK" Action="SetUpdateCheckPrevious" Value="[PREVIOUSUPDATECHECK]" After="AppSearch" Sequence="both" Condition="NOT UPDATECHECK AND PREVIOUSUPDATECHECK" />
    <SetProperty Id="UPDATECHECK" Action="SetUpdateCheckDefault" Value="1" After="SetUpdateCheckPrevious" Sequence="both" Condition="NOT UPDATECHECK" />
    <!-- DirectML.dll (Microsoft, nicht im Paket) von nuget.org neben das Programm legen (ROKA 16.12.2026): DIRECTML=1|0,
         Vorgabe 1; nur mit Grafikkarte, Fehler brechen nicht ab (msi-actions.cpp DownloadDirectML). Das Setup lädt selbst. -->
    <Property Id="DIRECTML" Value="1" Secure="yes" />
    <CustomAction Id="DownloadDirectML" BinaryRef="TangentaMsi" DllEntry="DownloadDirectML" Execute="deferred" Impersonate="no" Return="ignore" />
    <SetProperty Id="DownloadDirectML" Value="[INSTALLFOLDER]" Before="DownloadDirectML" Sequence="execute" Condition="DIRECTML = &quot;1&quot; AND NOT REMOVE~=&quot;ALL&quot;" />
    <!-- Schriften (ROKA 14.12.2026): All, None, Recommended, Gruppen Sans,Serif,Display,Script,Mono,Decorative,Historic,
         Familiennamen oder @Datei; leer bzw. Default/Ask: bisherige Auswahl (FontSelection), sonst All. Das MSI installiert
         sie selbst (Font-Tabelle), NormalizeSelection setzt FONTSLIST/FONTSALL für die Bedingungen der Komponenten. -->
    <Property Id="FONTS" Secure="yes" />
    <Property Id="PREVIOUSFONTS" Secure="yes">
      <RegistrySearch Id="FindFontSelection" Root="HKLM" Key="Software\TANGENTA" Name="FontSelection" Type="raw" Bitness="always64" />
    </Property>
    <Property Id="TEMPLATECATS" Secure="yes" />
    <!-- Sprachen des Programms (ROKA 18.12.2026): UILANG=All|None|en,fr,… (lang\<code>.rcc; Deutsch immer), Vorgabe All;
         leer = Auswahl der installierten Version (UiLanguages), NormalizeSelection setzt UILANGLIST/UILANGALL -->
    <Property Id="UILANG" Secure="yes" />
    <Property Id="PREVIOUSUILANG" Secure="yes">
      <RegistrySearch Id="FindUiLanguages" Root="HKLM" Key="Software\TANGENTA" Name="UiLanguages" Type="raw" Bitness="always64" />
    </Property>
    <Property Id="PREVIOUSTEMPLATECATS" Secure="yes">
      <RegistrySearch Id="FindTemplateCategories" Root="HKLM" Key="Software\TANGENTA" Name="TemplateCategories" Type="raw" Bitness="always64" />
    </Property>
    <Binary Id="TangentaMsi" SourceFile="$(Esc $msiDll)" />
    <CustomAction Id="NormalizeSelection" BinaryRef="TangentaMsi" DllEntry="NormalizeSelection" Execute="immediate" Return="ignore" />
    <CustomAction Id="SkipPresentFonts" BinaryRef="TangentaMsi" DllEntry="SkipPresentFonts" Execute="immediate" Return="ignore" />
    <CustomAction Id="PrepareLegacyFonts" BinaryRef="TangentaMsi" DllEntry="PrepareLegacyFonts" Execute="immediate" Return="ignore" />
    <CustomAction Id="RemoveLegacyFonts" BinaryRef="TangentaMsi" DllEntry="RemoveLegacyFonts" Execute="deferred" Impersonate="no" Return="ignore" />
    <CustomAction Id="RemoveDownloadedModels" BinaryRef="TangentaMsi" DllEntry="RemoveDownloadedModels" Execute="deferred" Impersonate="no" Return="ignore" />
    <SetProperty Id="RemoveDownloadedModels" Value="[INSTALLFOLDER]" Before="RemoveDownloadedModels" Sequence="execute" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
    <!-- Schriften sind Dateien mit Registry-Eintrag: einmal WM_FONTCHANGE nach dem Erfolg, als Benutzer (dessen
         Sitzung), auch bei msiexec /qn ohne Setup-Oberfläche und beim Entfernen -->
    <CustomAction Id="AnnounceFonts" BinaryRef="TangentaMsi" DllEntry="AnnounceFonts" Execute="commit" Impersonate="yes" Return="ignore" />
    <!-- «Apps»-Eintrag des Setups und Zwischenspeicher: beim Entfernen über MsiExec /X (ohne Setup-Kopie) -->
    <CustomAction Id="RemoveSetupEntry" BinaryRef="TangentaMsi" DllEntry="RemoveSetupEntry" Execute="commit" Impersonate="no" Return="ignore" />
    <SetProperty Id="RemoveSetupEntry" Value="[CommonAppDataFolder]TANGENTA-Setup" Before="RemoveSetupEntry" Sequence="execute" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
    <!-- Vom alten Setup (bis 0.94) mit tangenta.exe installierte Schriften: beim Entfernen nur die noch eingetragenen -->
    <CustomAction Id="RemoveBundledFonts" Directory="INSTALLFOLDER" Execute="deferred" Impersonate="no" Return="ignore"
                  ExeCommand="&quot;[INSTALLFOLDER]tangenta.exe&quot; --remove-fonts" />
    <InstallExecuteSequence>
      <Custom Action="DetectTemplateLanguage" Before="CostFinalize" Condition="NOT TEMPLATELANG" />
      <Custom Action="NormalizeSelection" Before="CostFinalize" />
      <Custom Action="SkipPresentFonts" Before="CostFinalize" Condition="NOT REMOVE~=&quot;ALL&quot;" />
      <Custom Action="PrepareLegacyFonts" After="CostFinalize" Condition="NOT REMOVE~=&quot;ALL&quot;" />
      <Custom Action="RemoveLegacyFonts" Before="InstallFinalize" Condition="LEGACYFONTS AND NOT REMOVE~=&quot;ALL&quot;" />
      <!-- Verknüpfungen erst nach dem Entfernen der alten Fassung (afterInstallExecute): 0.94 hatte eine angekündigte
           Startmenü-Verknüpfung am selben Ort, ihr Entfernen löschte sonst die neue (Test-VM 14.12.) -->
      <CreateShortcuts Sequence="6550" /><!-- RemoveExistingProducts 6501, InstallFinalize 6600 -->
      <Custom Action="RemoveBundledFonts" Before="RemoveFiles" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
      <Custom Action="RemoveDownloadedModels" After="RemoveFiles" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
      <Custom Action="DownloadDirectML" Before="InstallFinalize" Condition="DIRECTML = &quot;1&quot; AND NOT REMOVE~=&quot;ALL&quot;" />
      <Custom Action="RemoveSetupEntry" After="RemoveDownloadedModels" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
      <Custom Action="AnnounceFonts" After="RemoveSetupEntry" Condition="NOT UPGRADINGPRODUCTCODE" />
    </InstallExecuteSequence>
    <!-- Sprachen der Vorlagen: de, en, fr, it, Liste de,fr, All oder None. Leer: die Auswahl der installierten Version
         (Update), sonst die Anzeigesprache von Windows (tangenta-msi.dll, andere Sprachen en). Vor CostFinalize,
         weil dort die Bedingungen der Komponenten ausgewertet werden. -->
    <Property Id="TEMPLATELANG" Secure="yes" />
    <Property Id="PREVIOUSTEMPLATELANG" Secure="yes">
      <RegistrySearch Id="FindTemplateLanguages" Root="HKLM" Key="Software\TANGENTA" Name="TemplateLanguages" Type="raw" Bitness="always64" />
    </Property>
    <SetProperty Id="TEMPLATELANG" Action="SetTemplateLangPrevious" Value="[PREVIOUSTEMPLATELANG]" After="AppSearch" Sequence="both" Condition="NOT TEMPLATELANG AND PREVIOUSTEMPLATELANG" />
    <CustomAction Id="DetectTemplateLanguage" BinaryRef="TangentaMsi" DllEntry="DetectTemplateLanguage" Execute="immediate" Return="ignore" />
    <SetProperty Id="TEMPLATELANG" Action="SetTemplateLangEnglish" Value="en" After="DetectTemplateLanguage" Sequence="both" Condition="NOT TEMPLATELANG" />
    <InstallUISequence>
      <Custom Action="DetectTemplateLanguage" Before="CostFinalize" Condition="NOT TEMPLATELANG" />
      <Custom Action="NormalizeSelection" Before="CostFinalize" />
      <Custom Action="SkipPresentFonts" Before="CostFinalize" Condition="NOT REMOVE~=&quot;ALL&quot;" />
    </InstallUISequence>
    <!-- Perspektive für alle Benutzer des Rechners (Schulen, Vereine; ROKA 14.12.2026): PERSPECTIVE=Simple|Advanced,
         für Umsteiger auch Illustrator|InDesign (ROKA 15.12.2026)
         (HKLM\Software\TANGENTA DefaultPerspective: Perspektive, solange ein Benutzer noch keine verwendet hat) und
         ASKPERSPECTIVE=0|1 (AskPerspective: Vorgabe von «Beim Anlegen und Öffnen nach der Perspektive fragen»).
         Leer = nichts vorgeben; einmal gesetzt bleibt der Wert bei Updates (Permanent), ein neuer Wert ersetzt ihn. -->
    <Property Id="PERSPECTIVE" Secure="yes" />
    <Property Id="ASKPERSPECTIVE" Secure="yes" />
    <!-- Registry-Namen und Dateinamen der Schriften für SkipPresentFonts/PrepareLegacyFonts -->
    <CustomTable Id="TangentaFont">
      <Column Id="Component_" Type="string" Width="72" PrimaryKey="yes" Category="identifier" KeyTable="Component" KeyColumn="1" Modularize="column" Description="Komponente der Schrift" />
      <Column Id="Registry" Type="string" Width="255" Category="text" Description="Name unter CurrentVersion\Fonts" />
      <Column Id="FileName" Type="string" Width="255" Category="text" Description="Dateiname in C:\Windows\Fonts" />
@@FONTROWS@@    </CustomTable>
    <WixVariable Id="WixUILicenseRtf" Value="$(Esc (Join-Path $work 'license.rtf'))" />
    <ui:WixUI Id="WixUI_InstallDir" InstallDirectory="INSTALLFOLDER" />

    <StandardDirectory Id="ProgramFiles64Folder">
      <Directory Id="INSTALLFOLDER" Name="TANGENTA">
$($sb.ToString())@@MODELDIR@@      </Directory>
    </StandardDirectory>
    <StandardDirectory Id="FontsFolder">
$($fontXml.ToString())    </StandardDirectory>
    <!-- Startmenü nicht angekündigt (ROKA 14.12.2026): das Setup legt das MSI nicht als Quelle ab, eine Selbstreparatur
         beim Start fände keine Quelle; Reparieren geht über das Setup («Apps» > Ändern > Reparieren) -->
    <StandardDirectory Id="ProgramMenuFolder">
      <Component Id="StartMenuShortcut" Bitness="always64">
        <Shortcut Id="StartMenu" Name="TANGENTA" Description="Vektorgrafik" Target="[INSTALLFOLDER]tangenta.exe" WorkingDirectory="INSTALLFOLDER" Icon="TangentaIcon.ico" />
        <RegistryValue Root="HKMU" Key="Software\TANGENTA" Name="StartMenuShortcut" Type="integer" Value="1" KeyPath="yes" />
      </Component>
    </StandardDirectory>
    <StandardDirectory Id="CommonAppDataFolder">
      <Directory Id="TangentaData" Name="Tangenta">
        <Directory Id="TEMPLATEFOLDER" Name="Vorlagen">
          <Component Id="TemplateFolderKey" Bitness="always64">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="GlobalTemplateFolder" Type="string" Value="[TEMPLATEFOLDER]" KeyPath="yes" />
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="TemplateLanguages" Type="string" Value="[TEMPLATELANG]" />
            <!-- Auswahl für das nächste Setup (Aktualisieren, Ändern, Reparieren) -->
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="TemplateCategories" Type="string" Value="[TEMPLATECATSELECTION]" />
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="UiLanguages" Type="string" Value="[UILANGSELECTION]" />
            <!-- Baunummer (4. Feld der Dateiversion): ein neuer Bau derselben Version ist im Setup «Aktualisieren» -->
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="Build" Type="integer" Value="$buildNumber" />
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="FontSelection" Type="string" Value="[FONTSELECTION]" />
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="UpdateCheck" Type="string" Value="[UPDATECHECK]" />
          </Component>
          <Component Id="TemplateFolderPriority" Bitness="always64" NeverOverwrite="yes" Permanent="yes">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="GlobalTemplateFolderHasPriority" Type="integer" Value="0" KeyPath="yes" />
            <CreateFolder />
          </Component>
          <Component Id="PerspectiveDefault" Bitness="always64" Permanent="yes"
                     Condition="PERSPECTIVE ~= &quot;Simple&quot; OR PERSPECTIVE ~= &quot;Advanced&quot; OR PERSPECTIVE ~= &quot;Illustrator&quot; OR PERSPECTIVE ~= &quot;InDesign&quot;">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="DefaultPerspective" Type="string" Value="[PERSPECTIVE]" KeyPath="yes" />
          </Component>
          <Component Id="PerspectiveAsk" Bitness="always64" Permanent="yes"
                     Condition="ASKPERSPECTIVE = &quot;0&quot; OR ASKPERSPECTIVE = &quot;1&quot;">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="AskPerspective" Type="integer" Value="[ASKPERSPECTIVE]" KeyPath="yes" />
          </Component>
$($tplXml.ToString())        </Directory>
      </Directory>
    </StandardDirectory>
    <StandardDirectory Id="DesktopFolder">
      <Component Id="DesktopShortcut" Condition="DESKTOPSHORTCUT = 1" Transitive="yes" Bitness="always64">
        <Shortcut Id="Desktop" Name="TANGENTA" Target="[INSTALLFOLDER]tangenta.exe" WorkingDirectory="INSTALLFOLDER" Icon="TangentaIcon.ico" />
        <RegistryValue Root="HKMU" Key="Software\TANGENTA" Name="DesktopShortcut" Type="integer" Value="1" KeyPath="yes" />
      </Component>
    </StandardDirectory>

    <Feature Id="Main" Title="TANGENTA" Level="1">
      <ComponentRef Id="DesktopShortcut" />
      <ComponentRef Id="StartMenuShortcut" />
"@
# Alle Komponenten ins Feature
foreach ($m in [regex]::Matches($sb.ToString(), '<Component Id="([^"]+)"')) {
    $product += "      <ComponentRef Id=`"$($m.Groups[1].Value)`" />`r`n"
}
$product += "      <ComponentRef Id=`"TemplateFolderKey`" />`r`n      <ComponentRef Id=`"TemplateFolderPriority`" />`r`n"
$product += "      <ComponentRef Id=`"PerspectiveDefault`" />`r`n      <ComponentRef Id=`"PerspectiveAsk`" />`r`n"
foreach ($id in $tplIds) { $product += "      <ComponentRef Id=`"$id`" />`r`n" }
foreach ($id in $fontIds) { $product += "      <ComponentRef Id=`"$id`" />`r`n" }
$product += "    </Feature>`r`n"
$product += @"
@@MODELFEATURE@@  </Package>
</Wix>
"@
$product = $product.Replace('@@FONTROWS@@', $fontRows.ToString())

# --- KI-Modelle: alle Modelle aus src\core\Matting.cpp (neue erscheinen von selbst), Dateien einmalig laden ---
# Gruppen für MODELS=… und die Setup-Schalter Install<Gruppe>Models (Drawing, Matting wie bisher)
$matting = Get-Content (Join-Path $source 'src\core\Matting.cpp') -Raw -Encoding UTF8
$knownGroups = @{ lineArtModel = 'Drawing'; sketchModel = 'Drawing'; depthModel = 'Drawing'; defaultModel = 'Matting'
                  upscaleModel = 'Upscale'; upscaleFastModel = 'Upscale'; styleEncoderModel = 'Style'; styleDecoderModel = 'Style' }
$allModels = @()
foreach ($m in [regex]::Matches($matting, '(?s)const Model& (\w+)\(\)\s*\{(.*?)\n\}')) {
    $function = $m.Groups[1].Value
    $body = $m.Groups[2].Value
    $info = [ordered]@{ id = $function }
    foreach ($field in 'file', 'name', 'url', 'license') {
        $info[$field] = if ($body -match "x\.$field = QStringLiteral\(`"([^`"]+)`"\)") { $Matches[1] } else { '' }
    }
    if (-not $info.file) { continue }
    if ($body -notmatch 'x\.sha256 = QByteArrayLiteral\("([0-9a-f]{64})"\)') { throw "$function`: x.sha256 fehlt" }
    $info.sha256 = $Matches[1]
    if ($body -notmatch 'x\.bytes = (\d+);') { throw "$function`: x.bytes fehlt" }
    $info.bytes = [int64]$Matches[1]
    $info.group = if ($knownGroups.ContainsKey($function)) { $knownGroups[$function] } else {
        $g = $function -replace 'Model$', ''; $g.Substring(0, 1).ToUpperInvariant() + $g.Substring(1) }
    $info.always = -not $info.url # ohne Adresse: kommt mit dem Programm (AdaIN)
    $allModels += [pscustomobject]$info
}
$downloadModels = @($allModels | Where-Object { -not $_.always })
# Modelle im Programm (AdaIN aus packaging\models) gegen Matting.cpp prüfen
foreach ($m in $allModels | Where-Object { $_.always }) {
    $f = Join-Path $modelDir $m.file
    if (-not (Test-Path $f) -or (Get-FileHash $f -Algorithm SHA256).Hash -ne $m.sha256) { throw "Modell $f fehlt oder Prüfsumme falsch (Matting.cpp)" }
}
Write-Host "KI-Modelle: $($allModels.Count) ($($downloadModels.Count) zum Laden): $(($allModels | ForEach-Object { $_.file }) -join ', ')"
$modelCache = if ($env:VEK_MODEL_CACHE) { $env:VEK_MODEL_CACHE } else { Join-Path $env:USERPROFILE 'deps\tangenta-models' }
New-Item -ItemType Directory -Force $modelCache | Out-Null
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
# Online: Burn lädt das Modell beim Installieren (SHA-512 geprüft); offline: das Modell steckt im Setup
function Get-ModelPayload($info, [bool]$embed) {
    $file = Join-Path $modelCache $info.file
    if (-not (Test-Path $file) -or (Get-Item $file).Length -ne $info.bytes) {
        Write-Host "Lade $($info.file) ..."
        Invoke-WebRequest -Uri $info.url -OutFile "$file.part" -UseBasicParsing
        Move-Item -Force "$file.part" $file
    }
    if ((Get-FileHash $file -Algorithm SHA256).Hash.ToLowerInvariant() -ne $info.sha256) { throw "Prüfsumme von $file stimmt nicht" }
    if ($embed) {
        return "        <Payload Name=`"$($info.file)`" SourceFile=`"$(Esc $file)`" Compressed=`"yes`" />"
    }
    $sha512 = (Get-FileHash $file -Algorithm SHA512).Hash
    return "        <Payload Name=`"$($info.file)`" DownloadUrl=`"$(Esc $info.url)`" Size=`"$($info.bytes)`" Hash=`"$sha512`" />"
}
foreach ($m in $downloadModels) { [void](Get-ModelPayload $m $true) } # laden und prüfen

# Zwei MSI (ROKA 04.12.2026): das eigenständige TANGENTA-<version>-x64.msi enthält die KI-Modelle, Auswahl per
#   msiexec /i TANGENTA-<version>-x64.msi MODELS=All|None|Drawing|Matting|Upscale|Drawing,Matting,…   (Vorgabe All);
# die Setups nehmen ein MSI ohne Modelle (das eigene Setup lädt sie bzw. bringt sie offline mit).
$modelMedia = @()
$modelDirXml = New-Object Text.StringBuilder
$modelFeatureXml = New-Object Text.StringBuilder
[void]$modelDirXml.AppendLine('        <Directory Id="MODELFOLDER" Name="models">')
[void]$modelFeatureXml.AppendLine('    <Feature Id="Models" Title="KI-Modelle" Level="1">')
foreach ($m in $downloadModels) {
    $condition = Esc "MODELS ~= `"All`" OR MODELS ~>< `"$($m.group)`""
    $cid = Id 'cm' $m.file
    $d = ++$script:disk
    $modelMedia += $d
    [void]$modelDirXml.AppendLine("          <Component Id=`"$cid`" Condition=`"$condition`" DiskId=`"$d`" Bitness=`"always64`">")
    [void]$modelDirXml.AppendLine("            <File Id=`"$(Id 'fm' $m.file)`" Source=`"$(Esc (Join-Path $modelCache $m.file))`" KeyPath=`"yes`" />")
    [void]$modelDirXml.AppendLine('          </Component>')
    [void]$modelFeatureXml.AppendLine("      <ComponentRef Id=`"$cid`" />")
}
[void]$modelDirXml.AppendLine('        </Directory>')
[void]$modelFeatureXml.AppendLine('    </Feature>')
function Build-Msi([bool]$withModels, [string]$path) {
    $media = $programMedia + $fontMedia + $tplMedia + $(if ($withModels) { $modelMedia } else { @() })
    $mediaXml = ($media | Sort-Object -Unique | ForEach-Object { "    <Media Id=`"$_`" Cabinet=`"cab$_.cab`" EmbedCab=`"yes`" CompressionLevel=`"high`" />`r`n" }) -join ''
    $xml = $product.Replace('@@MEDIA@@', $mediaXml)
    $xml = $xml.Replace('@@MODELDIR@@', $(if ($withModels) { $modelDirXml.ToString() } else { '' }))
    $xml = $xml.Replace('@@MODELFEATURE@@', $(if ($withModels) { $modelFeatureXml.ToString() } else { '' }))
    $wxs = Join-Path $work ([IO.Path]::GetFileNameWithoutExtension($path) + '.wxs')
    Set-Content -Path $wxs -Value $xml -Encoding UTF8
    & $wix build $wxs -arch x64 -ext WixToolset.UI.wixext -culture de-DE -o $path
    if ($LASTEXITCODE -ne 0) { throw "MSI-Build fehlgeschlagen ($path)" }
    Set-FontHashes $path
}
# Schriften ohne Dateiversion, dafür mit Prüfsumme (MsiFileHash): WiX gibt TrueType-Dateien die Version 0.0.0.0, damit
# ersetzt Windows Installer jede vorhandene gleiche Datei; ist sie geladen, braucht es einen Neustart (VM-Test 14.12.2026).
# Mit Prüfsumme bleibt eine gleiche Datei einfach liegen (Update, Übernahme vom alten Setup).
function Invoke-Com($obj, [string]$name, $arguments, [string]$kind = 'InvokeMethod') {
    # Werte ohne PowerShell-Hülle übergeben, sonst DISP_E_TYPEMISMATCH
    $a = $null
    if ($null -ne $arguments) {
        $a = New-Object object[] $arguments.Count
        for ($i = 0; $i -lt $arguments.Count; $i++) { $v = $arguments[$i]; if ($v -is [psobject]) { $v = $v.PSObject.BaseObject }; $a[$i] = $v }
    }
    return $obj.GetType().InvokeMember($name, $kind, $null, $obj, $a)
}
function Set-FontHashes([string]$msiPath) {
    if ($fonts.Count -eq 0) { return }
    $installer = New-Object -ComObject WindowsInstaller.Installer
    $db = Invoke-Com $installer 'OpenDatabase' @($msiPath, 1)
    $run = { param($sql) $v = Invoke-Com $db 'OpenView' @($sql); [void](Invoke-Com $v 'Execute' $null); [void](Invoke-Com $v 'Close' $null) }
    # Einfügen mit Parametern (negative Zahlen nimmt das MSI-SQL nicht als Konstante)
    $insert = Invoke-Com $db 'OpenView' @('INSERT INTO `MsiFileHash` (`File_`, `Options`, `HashPart1`, `HashPart2`, `HashPart3`, `HashPart4`) VALUES (?, ?, ?, ?, ?, ?)')
    foreach ($face in $fonts) {
        $fid = Id 'ff' $face.file
        $hash = Invoke-Com $installer 'FileHash' @((Join-Path $fontCache ($face.file -replace '/', '\')), 0)
        & $run "UPDATE ``File`` SET ``Version`` = '' WHERE ``File`` = '$fid'"
        & $run "DELETE FROM ``MsiFileHash`` WHERE ``File_`` = '$fid'" # OTF-Dateien haben schon eine Prüfsumme
        $record = Invoke-Com $installer 'CreateRecord' @(6)
        [void](Invoke-Com $record 'StringData' @(1, $fid) 'SetProperty')
        [void](Invoke-Com $record 'IntegerData' @(2, 0) 'SetProperty')
        $parts = foreach ($n in 1..4) { Invoke-Com $hash 'IntegerData' @($n) 'GetProperty' }
        foreach ($n in 1..4) { [void](Invoke-Com $record 'IntegerData' @(($n + 2), $parts[$n - 1]) 'SetProperty') }
        [void](Invoke-Com $insert 'Execute' @($record))
        [void](Invoke-Com $insert 'Close' $null) # erst schliessen, dann wieder ausführen
    }
    [void](Invoke-Com $insert 'Close' $null)
    [void](Invoke-Com $db 'Commit' $null)
    [void][Runtime.InteropServices.Marshal]::ReleaseComObject($db)
    [void][Runtime.InteropServices.Marshal]::ReleaseComObject($installer)
    [GC]::Collect(); [GC]::WaitForPendingFinalizers()
}
function Get-ProductCode([string]$msiPath) {
    $installer = New-Object -ComObject WindowsInstaller.Installer
    $db = Invoke-Com $installer 'OpenDatabase' @($msiPath, 0)
    $v = Invoke-Com $db 'OpenView' @("SELECT ``Value`` FROM ``Property`` WHERE ``Property`` = 'ProductCode'")
    [void](Invoke-Com $v 'Execute' $null)
    $code = Invoke-Com (Invoke-Com $v 'Fetch' $null) 'StringData' @(1) 'GetProperty'
    [void](Invoke-Com $v 'Close' $null)
    [void][Runtime.InteropServices.Marshal]::ReleaseComObject($db)
    [GC]::Collect(); [GC]::WaitForPendingFinalizers()
    return $code
}
$msi = Join-Path $work 'tangenta-ohne-modelle.msi'   # für die Setups
Build-Msi $false $msi
Build-Msi $true (Join-Path $out "TANGENTA-$version-x64.msi")

# --- Eigenes Setup (ROKA 14.12.2026): Stub + Qt-Oberfläche + MSI (+ Modelle offline) -----------------------------
# Inhalt (Format packaging\windows\setup-payload.h): «ui» entpackt der Stub für die Oberfläche nach %TEMP%, «all» erst
# der erhöhte Teil in einen nur für Administratoren zugänglichen Ordner. Laufzeit und ui-Dateien LZMS-gepackt.
# Arbeitsordner, Stub, Packer und Hilfsprogramm: siehe oben (vor dem Signieren gebaut)
Copy-Item -LiteralPath $shipSetupExe -Destination (Join-Path $runtime 'tangenta-setup.exe')
foreach ($dll in 'Qt6Core.dll', 'Qt6Gui.dll', 'Qt6Widgets.dll', 'Qt6Network.dll') { Copy-Item (Join-Path $qtDir "bin\$dll") $runtime }
foreach ($plugin in 'platforms\qwindows.dll', 'imageformats\qjpeg.dll', 'tls\qschannelbackend.dll') {
    $target = Join-Path $runtime $plugin
    New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
    Copy-Item (Join-Path $qtDir "plugins\$plugin") $target
}
foreach ($dll in 'libgcc_s_seh-1.dll', 'libstdc++-6.dll', 'libwinpthread-1.dll') { Copy-Item (Join-Path $mingw $dll) $runtime }
Copy-Item (Join-Path $source 'LICENSE') (Join-Path $ui 'LICENSE.txt')
Copy-Item (Join-Path $setupSrc 'setup-ui\OFL-Inter.txt') (Join-Path $ui 'OFL-Inter.txt')
# Bilderschau und Schriftproben
& python (Join-Path $PSScriptRoot 'make-setup-assets.py') --font-table $fontTable --fonts $fontCache --out $ui
if ($LASTEXITCODE -ne 0) { throw 'Bilder/Schriftproben des Setups nicht erzeugt (Pillow, fontTools?)' }
$assets = Get-Content (Join-Path $ui 'assets.json') -Raw -Encoding UTF8 | ConvertFrom-Json
Remove-Item (Join-Path $ui 'assets.json')
# Herkunft der Setups im Release (Hilfsprogramm «Ändern» ohne Setup-Kopie; beim Installieren mit SETUPURL=… änderbar)
$releaseBase = "https://github.com/roli8200/tangenta/releases/download/v$version"
# Manifest: Version, Grössen, Modelle, Schriftfamilien, Vorlagen, Bilder
function New-Manifest([string]$variant) {
    $families = @()
    foreach ($g in $fonts | Group-Object group) {
        $first = $g.Group[0]
        $preview = $assets.previews.($g.Name)
        $families += [ordered]@{ family = $g.Name; category = $first.category; license = $first.license
                                 bytes = [int64](($g.Group | Measure-Object bytes -Sum).Sum); faces = $g.Count
                                 files = @($g.Group | ForEach-Object { ($_.file -split '/')[-1] })
                                 preview = $(if ($preview) { $preview.file } else { '' }) }
    }
    $tpl = @()
    foreach ($g in $templates | Group-Object Lang, Category) {
        $t = $g.Group[0]
        $tpl += [ordered]@{ lang = $t.Lang; category = $t.Key; folder = $t.Category; count = $g.Count
                            bytes = [int64](($g.Group | ForEach-Object { $_.File.Length } | Measure-Object -Sum).Sum) }
    }
    return [ordered]@{
        product = 'TANGENTA'; version = $version; upgradeCode = "{$upgradeMsi}"; manufacturer = $manufacturer
        productCode = (Get-ProductCode $msi) # gleiche Version, anderer Bau: Aktualisieren statt Ändern
        variant = $variant; msi = 'TANGENTA.msi'; programBytes = [int64]$programBytes
        build = $buildNumber # Baunummer: anderer Bau derselben Version = Aktualisieren
        directMl = ($variant -eq 'offline') # DirectML.dll und Lizenz im Paket (directml/…)
        # Für «Ändern» ohne Setup-Kopie: so heisst das Setup im Release, dort lädt es das Hilfsprogramm
        setupFile = $(if ($variant -eq 'offline') { "TANGENTA-$version-x64-setup-offline.exe" } else { "TANGENTA-$version-x64-setup.exe" })
        setupUrl = "$releaseBase/$(if ($variant -eq 'offline') { "TANGENTA-$version-x64-setup-offline.exe" } else { "TANGENTA-$version-x64-setup.exe" })"
        models = @($allModels | ForEach-Object { [ordered]@{ id = $_.id; file = $_.file; name = $_.name; url = $_.url; sha256 = $_.sha256
                                                             license = $_.license; group = $_.group; bytes = $_.bytes; always = $_.always } })
        fonts = $families; templates = $tpl; slides = @($assets.slides)
        # Sprachen des Programms, im Setup wählbar (UILANG); Deutsch immer dabei
        uiLanguages = @($uiLangPacks | ForEach-Object { [ordered]@{ code = $_.code; bytes = $_.bytes } })
    }
}
# DirectML.dll 1.15.4 und ihre Lizenz im Offline-Setup (ROKA 18.12.2026; signiert wird über SSL.com): aus dem festen
# NuGet-Eintrag «directml» in packaging\third-party-downloads.json (Paket mit sha256 geprüft), DLL und Lizenz zusätzlich
# mit dllSha256/licenseSha256. Das Setup legt sie mit Grafikkarte neben das Programm (SetupWorker::placeDirectMl), die
# Lizenz als DirectML-LICENSE.txt daneben; das Online-Setup lädt sie weiter von nuget.org. Nicht im MSI.
$dmlEntry = Get-ThirdPartyEntry 'directml'
$dmlDir = Get-ThirdParty 'directml'
$dmlDll = Join-Path $dmlDir ($dmlEntry.dllEntry -replace '/', '\')
$dmlLicense = Join-Path $dmlDir ($dmlEntry.licenseEntry -replace '/', '\')
foreach ($pair in @(@($dmlDll, $dmlEntry.dllSha256), @($dmlLicense, $dmlEntry.licenseSha256))) {
    if (-not (Test-Path -LiteralPath $pair[0])) { throw "DirectML fehlt: $($pair[0])" }
    if ((Get-FileHash -LiteralPath $pair[0] -Algorithm SHA256).Hash -ne $pair[1].ToUpperInvariant()) { throw "Prüfsumme falsch: $($pair[0])" }
}
function Build-Setup([string]$variant, [string]$fileName) {
    $manifest = New-Manifest $variant
    $utf8 = New-Object Text.UTF8Encoding($false)
    [IO.File]::WriteAllText((Join-Path $ui 'setup-manifest.json'), ($manifest | ConvertTo-Json -Depth 6), $utf8)
    $lines = New-Object Text.StringBuilder
    foreach ($f in Get-ChildItem -LiteralPath $runtime -Recurse -File) {
        $name = $f.FullName.Substring($runtime.Length + 1) -replace '\\', '/'
        [void]$lines.AppendLine("ui`t1`t$name`t$($f.FullName)")
    }
    foreach ($f in Get-ChildItem -LiteralPath $ui -Recurse -File) {
        $name = 'ui/' + ($f.FullName.Substring($ui.Length + 1) -replace '\\', '/')
        $method = if ($f.Extension -eq '.jpg') { 0 } else { 1 }
        [void]$lines.AppendLine("ui`t$method`t$name`t$($f.FullName)")
    }
    [void]$lines.AppendLine("all`t0`tTANGENTA.msi`t$msi")
    [void]$lines.AppendLine("all`t1`ttangenta-setup-helper.exe`t$setupHelper")
    if ($variant -eq 'offline') {
        foreach ($m in $downloadModels) { [void]$lines.AppendLine("all`t0`tmodels/$($m.file)`t$(Join-Path $modelCache $m.file)") }
        [void]$lines.AppendLine("all`t1`tdirectml/DirectML.dll`t$dmlDll")
        [void]$lines.AppendLine("all`t1`tdirectml/$($dmlEntry.licenseFile)`t$dmlLicense")
    }
    $list = Join-Path $setupWork "$variant.txt"
    [IO.File]::WriteAllText($list, $lines.ToString(), $utf8)
    & $packer $stub (Join-Path $out $fileName) $list
    if ($LASTEXITCODE -ne 0) { throw "Setup nicht gepackt ($fileName)" }
    # Prüfen wie der Stub: Index gegen die Ressource, alles entpacken, Prüfsummen (installiert nichts). Die entpackte
    # Online-Fassung bleibt in build\wix\setup\check-online (Probelauf: tangenta-setup.exe --ui ui --dry-run)
    $check = Join-Path $setupWork "check-$variant"
    if (Test-Path $check) { Remove-Item -Recurse -Force $check }
    & $packer --verify (Join-Path $out $fileName) $check
    if ($LASTEXITCODE -ne 0) { throw "Setup-Prüfung fehlgeschlagen ($fileName)" }
    if ($variant -eq 'offline') { Remove-Item -Recurse -Force $check }
}
Build-Setup 'online' "TANGENTA-$version-x64-setup.exe"
Build-Setup 'offline' "TANGENTA-$version-x64-setup-offline.exe"

if ($LegacyBundles) {
# --- Bisherige Burn-Setups (bis zur Abnahme des eigenen Setups, -LegacyBundles) ----------------------------------
# Hilfsprogramm, das die geladenen Modelle nach <Zielordner>\models legt und beim Entfernen löscht
$helper = Join-Path $work 'tangenta-models.exe'
& g++ -std=c++17 -O2 -s -static -municode -mwindows (Join-Path $setupSrc 'model-helper.cpp') -o $helper -lshell32
if ($LASTEXITCODE -ne 0) { throw 'tangenta-models.exe nicht gebaut' }
# Modellsätze je Gruppe (Variable Install<Gruppe>Models; Matting heisst wie bisher InstallMattingModel)
$modelSets = @()
foreach ($g in $downloadModels | Group-Object group) {
    $choice = if ($g.Name -eq 'Matting') { 'InstallMattingModel' } else { "Install$($g.Name)Models" }
    $modelSets += @{ Id = "$($g.Name)Models"; Choice = $choice; Found = "$($g.Name)ModelsFound"; Name = $g.Name; Models = @($g.Group) }
}
$searches = New-Object Text.StringBuilder
$packages = New-Object Text.StringBuilder        # online: Modelle werden geladen
$packagesOffline = New-Object Text.StringBuilder # offline: Modelle im Setup
$allModelFiles = @()
$after = 'UsePreviousFolder'
$variables = New-Object Text.StringBuilder
foreach ($set in $modelSets) {
    $files = @($set.Models | ForEach-Object { $_.file })
    $allModelFiles += $files
    [void]$variables.AppendLine("    <Variable Name=`"$($set.Choice)`" Type=`"numeric`" Value=`"1`" bal:Overridable=`"yes`" Persisted=`"yes`" />")
    [void]$searches.AppendLine("    <util:FileSearch Id=`"Find$($set.Id)`" Variable=`"$($set.Found)`" Result=`"exists`" After=`"$after`" Path=`"[InstallFolder]\models\$($files[-1])`" />")
    $after = "Find$($set.Id)"
    # Laden und Ablegen; dauerhaft (nie von Burn deinstalliert), danach aus dem Paket-Cache entfernt
    $cacheId = "$($set.Id)-" + $set.Models[-1].sha256.Substring(0, 16) # neues Modell im Satz = neuer Paketstand
    foreach ($variant in @(@{ Sb = $packages; Embed = $false }, @{ Sb = $packagesOffline; Embed = $true })) {
        $pk = $variant.Sb
        [void]$pk.AppendLine("      <ExePackage Id=`"$($set.Id)`" CacheId=`"$cacheId`" DisplayName=`"$($set.Name)`" Vital=`"no`" Permanent=`"yes`" Cache=`"remove`" PerMachine=`"yes`"")
        [void]$pk.AppendLine("                  DetectCondition=`"$($set.Found)`" InstallCondition=`"$($set.Choice) = 1`"")
        [void]$pk.AppendLine("                  InstallArguments=`"install &quot;[InstallFolder]\models&quot; $($files -join ' ')`">")
        [void]$pk.AppendLine("        <ExePackagePayload Name=`"tangenta-models.exe`" SourceFile=`"$(Esc $helper)`" />")
        foreach ($m in $set.Models) { [void]$pk.AppendLine((Get-ModelPayload $m $variant.Embed)) }
        [void]$pk.AppendLine('      </ExePackage>')
    }
}
# Kleines Paket, das nur das Entfernen trägt: liegen Modelle im Zielordner, löscht es sie beim Deinstallieren.
# Provides: beim Aktualisieren behält das neue Setup es, die Modelle bleiben liegen.
$helperId = 'ModelCleanup-' + (Get-FileHash $helper -Algorithm SHA256).Hash.Substring(0, 16)
foreach ($pk in @($packages, $packagesOffline)) {
    [void]$pk.AppendLine("      <ExePackage Id=`"ModelCleanup`" CacheId=`"$helperId`" DisplayName=`"TANGENTA`" Vital=`"no`" PerMachine=`"yes`" Cache=`"keep`"")
    [void]$pk.AppendLine("                  DetectCondition=`"$(($modelSets | ForEach-Object { $_.Found }) -join ' OR ')`"")
    [void]$pk.AppendLine("                  InstallCondition=`"$(($modelSets | ForEach-Object { "$($_.Choice) = 1" }) -join ' OR ')`" InstallArguments=`"register`"")
    [void]$pk.AppendLine("                  UninstallArguments=`"uninstall &quot;[InstallFolder]\models&quot; $($allModelFiles -join ' ')`">")
    [void]$pk.AppendLine("        <ExePackagePayload Name=`"tangenta-models.exe`" SourceFile=`"$(Esc $helper)`" />")
    [void]$pk.AppendLine('        <Provides Key="TANGENTA.ModelCleanup" Version="1.0.0.0" />')
    [void]$pk.AppendLine('      </ExePackage>')
}

# Theme, Bilder und Texte des Setups (Theme «rtfLicense» liefert thm.xml, thm.wxl und license.rtf aus den
# Angaben ThemeFile, LocalizationFile, LicenseFile); Texte je Sprachkennung (thmutil sucht <LCID>\thm.wxl,
# dann die Hauptsprache, sonst Englisch). es und pt auch für Lateinamerika bzw. Brasilien.
$uiLanguages = [ordered]@{ de = @(1031); en = @(1033); fr = @(1036); it = @(1040); es = @(3082, 1034); pt = @(2070, 1046); zh = @(2052, 4100) }
$baPayloads = New-Object Text.StringBuilder
foreach ($img in Get-ChildItem (Join-Path $setupSrc 'art') -Filter '*.png' | Sort-Object Name) {
    [void]$baPayloads.AppendLine("      <Payload Name=`"$($img.Name)`" SourceFile=`"$(Esc $img.FullName)`" />")
}
foreach ($lang in $uiLanguages.Keys) {
    foreach ($lcid in $uiLanguages[$lang]) {
        [void]$baPayloads.AppendLine("      <Payload Id=`"thm$lcid`" Name=`"$lcid\thm.wxl`" SourceFile=`"$(Esc (Join-Path $setupSrc "loc\$lang.wxl"))`" />")
    }
}

function Build-Bundle([string]$chain, [string]$fileName, [string]$wxsName) {
$bundle = @"
<Wix xmlns="http://wixtoolset.org/schemas/v4/wxs" xmlns:bal="http://wixtoolset.org/schemas/v4/wxs/bal"
     xmlns:util="http://wixtoolset.org/schemas/v4/wxs/util">
  <Bundle Name="TANGENTA $version" Manufacturer="$manufacturer" Version="$version" UpgradeCode="$upgradeBundle"
          IconSourceFile="$(Esc $icon)" AboutUrl="$homepage" HelpUrl="$homepage">
    <BootstrapperApplication>
      <bal:WixStandardBootstrapperApplication Theme="rtfLicense" ThemeFile="$(Esc (Join-Path $setupSrc 'theme.xml'))"
                                              LocalizationFile="$(Esc (Join-Path $setupSrc 'loc\en.wxl'))"
                                              LicenseFile="$(Esc (Join-Path $work 'license.rtf'))"
                                              ShowVersion="yes" SuppressOptionsUI="yes" />
$($baPayloads.ToString())    </BootstrapperApplication>
    <Variable Name="InstallFolder" Type="formatted" Value="[ProgramFiles64Folder]TANGENTA" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="DesktopShortcut" Type="numeric" Value="0" bal:Overridable="yes" Persisted="yes" />
$($variables.ToString())    <!-- Schriften installiert das MSI selbst (Vorgabe All bzw. bisherige Auswahl) -->
    <Variable Name="FONTS" Type="string" Value="" bal:Overridable="yes" Persisted="yes" />
    <!-- Sprachen der Vorlagen wie TEMPLATELANG beim MSI (de, en, fr, it, de,fr, All, None); leer = automatisch -->
    <Variable Name="TemplateLang" bal:Overridable="yes" Persisted="yes" />
    <!-- Sprachen des Programms wie UILANG beim MSI (All, None, en,fr, …); leer = bisherige Auswahl bzw. alle -->
    <Variable Name="UiLang" bal:Overridable="yes" Persisted="yes" />
    <!-- Perspektive für alle Benutzer wie PERSPECTIVE / ASKPERSPECTIVE beim MSI; leer = nichts vorgeben -->
    <Variable Name="Perspective" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="AskPerspective" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="UpdateCheck" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="LaunchTarget" Type="formatted" Value="[InstallFolder]\tangenta.exe" />
    <!-- Beim Aktualisieren den bisherigen Zielordner vorschlagen -->
    <util:RegistrySearch Id="FindPreviousFolder" Variable="PreviousInstallFolder" Root="HKLM" Key="Software\TANGENTA"
                         Value="InstallFolder" Bitness="always64" />
    <SetVariable Id="UsePreviousFolder" Variable="InstallFolder" Value="[PreviousInstallFolder]" Type="formatted"
                 Condition="PreviousInstallFolder AND NOT WixBundleInstalled" After="FindPreviousFolder" />
$($searches.ToString())    <Chain>
      <MsiPackage Id="Tangenta" SourceFile="$(Esc $msi)" Vital="yes">
        <MsiProperty Name="INSTALLFOLDER" Value="[InstallFolder]" />
        <MsiProperty Name="DESKTOPSHORTCUT" Value="[DesktopShortcut]" />
        <MsiProperty Name="FONTS" Value="[FONTS]" Condition="FONTS" />
        <MsiProperty Name="TEMPLATELANG" Value="[TemplateLang]" Condition="TemplateLang" />
        <MsiProperty Name="UILANG" Value="[UiLang]" Condition="UiLang" />
        <MsiProperty Name="PERSPECTIVE" Value="[Perspective]" Condition="Perspective" />
        <MsiProperty Name="ASKPERSPECTIVE" Value="[AskPerspective]" Condition="AskPerspective = &quot;0&quot; OR AskPerspective = &quot;1&quot;" />
        <MsiProperty Name="UPDATECHECK" Value="[UpdateCheck]" Condition="UpdateCheck = &quot;0&quot; OR UpdateCheck = &quot;1&quot;" />
      </MsiPackage>
$chain    </Chain>
  </Bundle>
</Wix>
"@
$bundleWxs = Join-Path $work $wxsName
Set-Content -Path $bundleWxs -Value $bundle -Encoding UTF8
$setup = Join-Path $out $fileName
& $wix build $bundleWxs -ext WixToolset.Bal.wixext -ext WixToolset.Util.wixext -o $setup
if ($LASTEXITCODE -ne 0) { throw "Setup-Build fehlgeschlagen ($fileName)" }
}
# Online-Setup (klein, lädt die Modelle beim Installieren) und Offline-Setup (Modelle eingebaut, für Rechner ohne Internet)
Build-Bundle $packages.ToString() "TANGENTA-$version-x64-burn-setup.exe" 'bundle.wxs'
Build-Bundle $packagesOffline.ToString() "TANGENTA-$version-x64-burn-setup-offline.exe" 'bundle-offline.wxs'
}

Get-ChildItem $out -Filter "TANGENTA-$version-x64*" | ForEach-Object { '{0}  {1:N1} MB' -f $_.Name, ($_.Length / 1MB) }
