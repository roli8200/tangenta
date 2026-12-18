# Baut TANGENTA als Release unter Windows (Qt/MinGW aus aqtinstall) und legt eine
# startfähige Fassung samt Qt-DLLs nach %USERPROFILE%\Tangenta.
#
#   powershell -ExecutionPolicy Bypass -File tools\build-windows.ps1

# -CpuOnlyAi: KI-Modelle nur auf dem Prozessor (ONNX Runtime 1.32.0 ohne Grafikkarte, wie bis 0.96); Vorgabe ist die
#             Fassung für die Grafikkarte: ONNX Runtime mit DirectML-Anbindung und die WebGPU-Erweiterung (ROKA 14.12.2026),
#             aber ohne DirectML.dll im Programmordner (das Offline-Setup bringt sie mit, ROKA 18.12.2026; Online-Setup,
#             MSI DIRECTML=1 und TANGENTA laden sie)
# -BundleDirectML: DirectML.dll doch in den Programmordner und damit ins MSI (interne Pakete)
# -QtRoot:    Ordner von aqtinstall (Vorgabe Variable VEK_QT_ROOT, sonst %USERPROFILE%\Qt; GitHub Actions)
# Fremddateien (Ghostscript, ONNX Runtime, DirectML) mit Adresse und SHA-256 in packaging\third-party-downloads.json
param([string]$Target = (Join-Path $env:USERPROFILE 'Tangenta'), [switch]$SkipTests, [switch]$CpuOnlyAi, [switch]$BundleDirectML,
      [string]$Build = (Join-Path $env:USERPROFILE 'build\tangenta-release'),
      [string]$QtRoot = $(if ($env:VEK_QT_ROOT) { $env:VEK_QT_ROOT } else { Join-Path $env:USERPROFILE 'Qt' }))

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'third-party.ps1')

$qtVersion = '6.10.3'
$qtRoot    = $QtRoot
$qtDir     = Join-Path $qtRoot "$qtVersion\mingw_64"
$mingwBin  = Join-Path $qtRoot 'Tools\mingw1310_64\bin'
$source    = Split-Path -Parent $PSScriptRoot
$build     = $Build  # Bauordner (package-windows.ps1 -BuildDir)
$target    = $Target

$env:PATH = "$mingwBin;$qtDir\bin;$env:PATH"
$ninja = python -c "import ninja,os;print(os.path.join(ninja.BIN_DIR,'ninja.exe'))"

python -m cmake -S $source -B $build -G Ninja "-DCMAKE_MAKE_PROGRAM=$ninja" `
    -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtDir" `
    -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
if ($LASTEXITCODE -ne 0) { throw 'CMake-Konfiguration fehlgeschlagen' }
python -m cmake --build $build
if ($LASTEXITCODE -ne 0) { throw 'Build fehlgeschlagen' }
if (-not $SkipTests) {
    python -m cmake -E chdir $build ctest --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw 'Tests fehlgeschlagen' }
}

New-Item -ItemType Directory -Force $target | Out-Null
Copy-Item (Join-Path $build 'tangenta.exe') $target -Force
# Explorer-Vorschau für .vek/.vte (eigenständig, ohne Qt; Setup und Programm melden sie an)
Copy-Item (Join-Path $build 'tangenta-thumbs.dll') $target -Force
# Warnungen auf stderr (z.B. fehlende dxcompiler.dll) sind kein Fehler; es zählt der Rückgabewert
$ErrorActionPreference = 'Continue'
# Ohne QML-Debugger-Plugins (qmltooling): gehören nicht in eine Auslieferung (ROKA 15.12.2026)
& (Join-Path $qtDir 'bin\windeployqt.exe') --release --no-system-d3d-compiler `
    --no-opengl-sw --skip-plugin-types qmltooling (Join-Path $target 'tangenta.exe') 2>&1 | Out-Null
$qmlTooling = Join-Path $target 'qmltooling'
if (Test-Path $qmlTooling) { Remove-Item -Recurse -Force $qmlTooling } # von einem früheren Lauf
$ErrorActionPreference = 'Stop'
if ($LASTEXITCODE -ne 0) { throw 'windeployqt fehlgeschlagen' }
# MinGW-Laufzeit, falls windeployqt sie nicht mitgenommen hat
# libgomp: OpenMP für das Entwickeln von Kamera-Rohdaten (LibRaw)
foreach ($dll in 'libgcc_s_seh-1.dll', 'libstdc++-6.dll', 'libwinpthread-1.dll', 'libgomp-1.dll') {
    Copy-Item (Join-Path $mingwBin $dll) $target -Force
}
# Sprachpakete (lang\<sprache>.rcc: Übersetzung und Hilfe je Sprache, lang\help-images.rcc) und Daten für «Einfach»
# (data\*.rcc): Qt-Binärressourcen aus dem Bauordner, die TANGENTA erst bei Bedarf anmeldet (src\core\ResourcePacks.h).
# Je Sprache eine Datei: Setup und MSI können Sprachen später als Komponenten anbieten.
foreach ($pack in 'lang', 'data') {
    $packTarget = Join-Path $target $pack
    if (Test-Path $packTarget) { Remove-Item -Recurse -Force $packTarget }
    Copy-Item (Join-Path $build $pack) $packTarget -Recurse -Force
}
# Wörterbücher der Rechtschreibprüfung
$dictTarget = Join-Path $target 'dictionaries'
New-Item -ItemType Directory -Force $dictTarget | Out-Null
Copy-Item (Join-Path $source 'resources\dictionaries\*') $dictTarget -Force
# 3D-Materialbibliothek (Fotomaterialien und HDRI-Umgebungen, CC0)
$matTarget = Join-Path $target 'materials3d'
if (Test-Path $matTarget) { Remove-Item -Recurse -Force $matTarget }
Copy-Item (Join-Path $source 'resources\materials3d') $matTarget -Recurse -Force
# Grafiken für «Einfach» › Elemente (Fluent Emoji, OpenMoji, Simple Icons; tools\graphics-pack.py): ein Datenpaket
# graphics\graphics.pack, das TANGENTA erst beim Öffnen des Registers liest; fehlt es, bleibt «Grafiken» leer mit Hinweis
$gfxTarget = Join-Path $target 'graphics'
New-Item -ItemType Directory -Force $gfxTarget | Out-Null
Copy-Item (Join-Path $source 'resources\graphics\graphics.pack') $gfxTarget -Force
# Mockup-Fotos (eigene, mit der Bild-KI erzeugt, tools\mockups): eine Datei, rund 17 MB, 87 Fotos, geladen nur bei Bedarf
$mockTarget = Join-Path $target 'mockups'
New-Item -ItemType Directory -Force $mockTarget | Out-Null
Copy-Item (Join-Path $source 'resources\mockups\mockups.tgm') $mockTarget -Force
# Ghostscript (EPS/PS-Import) als Bibliothek im Programmordner, läuft im TANGENTA-Prozess.
# Quelle: offizielles Windows-Paket 10.08.0 (third-party-downloads.json, SHA-256 geprüft), mit 7-Zip entpackt.
$gsDir = Get-ThirdParty 'ghostscript'
Copy-Item (Join-Path $gsDir 'bin\gsdll64.dll') $target -Force
$licTarget = Join-Path $target 'licenses'
New-Item -ItemType Directory -Force $licTarget | Out-Null
Copy-Item (Join-Path $gsDir 'doc\COPYING') (Join-Path $licTarget 'Ghostscript-AGPL-3.0.txt') -Force
# Ed25519-Signatur der CI-Pakete: TweetNaCl (gemeinfrei), fest im Programm
Copy-Item (Join-Path $source 'third_party\tweetnacl\LICENSE') (Join-Path $licTarget 'TweetNaCl-PublicDomain.txt') -Force
# Symbole in «Einfach» › Elemente: Tabler Icons (MIT), fest im Programm
Copy-Item (Join-Path $source 'packaging\LICENSE-TablerIcons.txt') (Join-Path $licTarget 'TablerIcons-MIT.txt') -Force
# gsdll64.dll ist mit MSVC gebaut: dessen Laufzeit app-lokal beilegen (von Microsoft erlaubt)
foreach ($dll in 'msvcp140.dll', 'vcruntime140.dll', 'vcruntime140_1.dll') {
    Copy-Item (Join-Path $env:WINDIR "System32\$dll") $target -Force
}
# ONNX Runtime (MIT) für die lokalen KI-Modelle (Freistellen, Zeichnen, Stiltransfer, Hochrechnen): wird zur Laufzeit
# geladen; aus den offiziellen NuGet-Paketen (Prüfsummen fest). Windows bringt in System32 eine alte Fassung mit (1.10),
# deshalb liegt die eigene neben tangenta.exe.
# Grafikkarte (Vorgabe): ONNX Runtime mit DirectML 1.24.4 (neuer gibt es DirectML nicht), dazu DirectML.dll 1.15.4 aus dem
# Paket Microsoft.AI.DirectML (die Fassung 1.8 in System32 ist zu alt: Resize scheitert) und die WebGPU-Erweiterung 0.6.0
# (Direct3D 12; braucht dxcompiler.dll, nicht aber die D3D12-Vorschau aus dem Paket).
# DirectML.dll steht unter der Microsoft-Lizenz für DirectML (Weitergabe mit Anwendungen für Windows erlaubt, Lizenztext
# liegt bei); TANGENTA lädt sie nicht selbst, ONNX Runtime tut es (verzögert: ohne DirectML.dll läuft ONNX Runtime mit
# WebGPU bzw. auf dem Prozessor). DirectML ist nicht quelloffen und darum nur mit -BundleDirectML im Programmordner; das
# Offline-Setup bringt sie mit (tools\package-windows.ps1, ROKA 18.12.2026), sonst lädt sie das Setup bzw. das MSI
# (DIRECTML=1) von nuget.org, oder TANGENTA selbst auf Wunsch (ROKA 16.12.2026).
# NuGet-Pakete, Fassungen und Prüfsummen: packaging\third-party-downloads.json
$gpuFiles = 'DirectML.dll', 'onnxruntime_providers_shared.dll', 'onnxruntime_providers_webgpu.dll', 'dxcompiler.dll'
if ($CpuOnlyAi) {
    $ortDir = Get-ThirdParty 'onnxruntime-cpu'
    Copy-Item (Join-Path $ortDir 'runtimes\win-x64\native\onnxruntime.dll') $target -Force
    Copy-Item (Join-Path $ortDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-MIT.txt') -Force
    # Reste einer Fassung mit Grafikkarte entfernen
    foreach ($f in $gpuFiles) { Remove-Item (Join-Path $target $f) -ErrorAction SilentlyContinue }
    foreach ($f in 'DirectML-Lizenz.txt', 'ONNXRuntime-ThirdPartyNotices.txt', 'ONNXRuntime-WebGPU-MIT.txt', 'ONNXRuntime-WebGPU-ThirdPartyNotices.txt') {
        Remove-Item (Join-Path $licTarget $f) -ErrorAction SilentlyContinue
    }
} else {
    $ortDir = Get-ThirdParty 'onnxruntime-directml'
    $webgpuDir = Get-ThirdParty 'onnxruntime-webgpu'
    foreach ($f in 'onnxruntime.dll', 'onnxruntime_providers_shared.dll') {
        Copy-Item (Join-Path $ortDir "runtimes\win-x64\native\$f") $target -Force
    }
    if ($BundleDirectML) {
        $dmlDir = Get-ThirdParty 'directml'
        Copy-Item (Join-Path $dmlDir 'bin\x64-win\DirectML.dll') $target -Force
        Copy-Item (Join-Path $dmlDir 'LICENSE.txt') (Join-Path $licTarget 'DirectML-Lizenz.txt') -Force
    } else {
        # Rest einer Fassung mit mitgelieferter DirectML.dll
        Remove-Item (Join-Path $target 'DirectML.dll'), (Join-Path $licTarget 'DirectML-Lizenz.txt') -ErrorAction SilentlyContinue
    }
    foreach ($f in 'onnxruntime_providers_webgpu.dll', 'dxcompiler.dll') {
        Copy-Item (Join-Path $webgpuDir "runtimes\win-x64\native\$f") $target -Force
    }
    Copy-Item (Join-Path $ortDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-MIT.txt') -Force
    Copy-Item (Join-Path $ortDir 'ThirdPartyNotices.txt') (Join-Path $licTarget 'ONNXRuntime-ThirdPartyNotices.txt') -Force
    Copy-Item (Join-Path $webgpuDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-WebGPU-MIT.txt') -Force
    Copy-Item (Join-Path $webgpuDir 'ThirdPartyNotices.txt') (Join-Path $licTarget 'ONNXRuntime-WebGPU-ThirdPartyNotices.txt') -Force
}
Write-Host "Fertig: $target\tangenta.exe"
