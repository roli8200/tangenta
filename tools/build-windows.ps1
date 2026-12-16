# Baut TANGENTA als Release unter Windows (Qt/MinGW aus aqtinstall) und legt eine
# startfähige Fassung samt Qt-DLLs nach %USERPROFILE%\Tangenta.
#
#   powershell -ExecutionPolicy Bypass -File tools\build-windows.ps1

# -CpuOnlyAi: KI-Modelle nur auf dem Prozessor (ONNX Runtime 1.32.0 ohne Grafikkarte, wie bis 0.96); Vorgabe ist die
#             Fassung mit DirectML und der WebGPU-Erweiterung (Grafikkarte, ROKA 14.12.2026)
param([string]$Target = (Join-Path $env:USERPROFILE 'Tangenta'), [switch]$SkipTests, [switch]$CpuOnlyAi,
      [string]$Build = (Join-Path $env:USERPROFILE 'build\tangenta-release'))

$ErrorActionPreference = 'Stop'

$qtVersion = '6.10.3'
$qtRoot    = Join-Path $env:USERPROFILE 'Qt'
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
# Quelle: offizielles Windows-Paket, einmalig nach %USERPROFILE%\ghostscript entpackt (7-Zip).
$gsVersion = '10.08.0'
$gsTag     = 'gs10080'
$gsDir     = Join-Path $env:USERPROFILE "ghostscript\$gsVersion"
if (-not (Test-Path (Join-Path $gsDir 'bin\gsdll64.dll'))) {
    $setup = Join-Path $env:USERPROFILE "ghostscript\dl\${gsTag}w64.exe"
    New-Item -ItemType Directory -Force (Split-Path $setup) | Out-Null
    if (-not (Test-Path $setup)) {
        Invoke-WebRequest "https://github.com/ArtifexSoftware/ghostpdl-downloads/releases/download/$gsTag/${gsTag}w64.exe" -OutFile $setup
    }
    & 'C:\Program Files\7-Zip\7z.exe' x -y "-o$gsDir" $setup 'bin\gsdll64.dll' 'doc\COPYING' | Out-Null
    if ($LASTEXITCODE -ne 0) { throw 'Ghostscript entpacken fehlgeschlagen' }
}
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
# liegt bei); TANGENTA lädt sie nicht selbst, ONNX Runtime tut es.
function Get-NuGetFiles([string]$id, [string]$version, [string]$sha256, [string]$dir, [string[]]$files) {
    if (Test-Path (Join-Path $dir $files[0])) { return }
    $pkg = Join-Path $env:USERPROFILE "onnxruntime\dl\$id.$version.nupkg"
    New-Item -ItemType Directory -Force (Split-Path $pkg) | Out-Null
    if (-not (Test-Path $pkg)) {
        Invoke-WebRequest "https://api.nuget.org/v3-flatcontainer/$id/$version/$id.$version.nupkg" -OutFile $pkg
    }
    if ((Get-FileHash $pkg -Algorithm SHA256).Hash -ne $sha256) { Remove-Item $pkg; throw "Prüfsumme falsch: $pkg" }
    & 'C:\Program Files\7-Zip\7z.exe' x -y "-o$dir" $pkg @files | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "$id entpacken fehlgeschlagen" }
}
$gpuFiles = 'DirectML.dll', 'onnxruntime_providers_shared.dll', 'onnxruntime_providers_webgpu.dll', 'dxcompiler.dll'
if ($CpuOnlyAi) {
    $ortVersion = '1.32.0'
    $ortDir = Join-Path $env:USERPROFILE "onnxruntime\$ortVersion"
    Get-NuGetFiles 'microsoft.ml.onnxruntime' $ortVersion 'A9150BC2992CBBB6722070DA9910E1FFA989A8BFC67BDD5BB8E745CA755641DB' $ortDir `
        @('runtimes\win-x64\native\onnxruntime.dll', 'LICENSE')
    Copy-Item (Join-Path $ortDir 'runtimes\win-x64\native\onnxruntime.dll') $target -Force
    Copy-Item (Join-Path $ortDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-MIT.txt') -Force
    # Reste einer Fassung mit Grafikkarte entfernen
    foreach ($f in $gpuFiles) { Remove-Item (Join-Path $target $f) -ErrorAction SilentlyContinue }
    foreach ($f in 'DirectML-Lizenz.txt', 'ONNXRuntime-ThirdPartyNotices.txt', 'ONNXRuntime-WebGPU-MIT.txt', 'ONNXRuntime-WebGPU-ThirdPartyNotices.txt') {
        Remove-Item (Join-Path $licTarget $f) -ErrorAction SilentlyContinue
    }
} else {
    $ortDir = Join-Path $env:USERPROFILE 'onnxruntime\1.24.4-dml'
    Get-NuGetFiles 'microsoft.ml.onnxruntime.directml' '1.24.4' '57E9F11B73437BEF7A309496135D4C1F96B1A8E9DDBA60013FA27BFC1D788681' $ortDir `
        @('runtimes\win-x64\native\onnxruntime.dll', 'runtimes\win-x64\native\onnxruntime_providers_shared.dll', 'LICENSE', 'ThirdPartyNotices.txt')
    $dmlDir = Join-Path $env:USERPROFILE 'onnxruntime\directml-1.15.4'
    Get-NuGetFiles 'microsoft.ai.directml' '1.15.4' '4E7CB7DDCE8CF837A7A75DC029209B520CA0101470FCDF275C1F49736A3615B9' $dmlDir `
        @('bin\x64-win\DirectML.dll', 'LICENSE.txt')
    $webgpuDir = Join-Path $env:USERPROFILE 'onnxruntime\webgpu-0.6.0'
    Get-NuGetFiles 'microsoft.ml.onnxruntime.ep.webgpu' '0.6.0' 'EC1123D85EDFF3DD4AA6ED40ADCF55DF6D69C60319F4430732D930E3DB5F83E7' $webgpuDir `
        @('runtimes\win-x64\native\onnxruntime_providers_webgpu.dll', 'runtimes\win-x64\native\dxcompiler.dll', 'LICENSE', 'ThirdPartyNotices.txt')
    foreach ($f in 'onnxruntime.dll', 'onnxruntime_providers_shared.dll') {
        Copy-Item (Join-Path $ortDir "runtimes\win-x64\native\$f") $target -Force
    }
    Copy-Item (Join-Path $dmlDir 'bin\x64-win\DirectML.dll') $target -Force
    foreach ($f in 'onnxruntime_providers_webgpu.dll', 'dxcompiler.dll') {
        Copy-Item (Join-Path $webgpuDir "runtimes\win-x64\native\$f") $target -Force
    }
    Copy-Item (Join-Path $ortDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-MIT.txt') -Force
    Copy-Item (Join-Path $ortDir 'ThirdPartyNotices.txt') (Join-Path $licTarget 'ONNXRuntime-ThirdPartyNotices.txt') -Force
    Copy-Item (Join-Path $dmlDir 'LICENSE.txt') (Join-Path $licTarget 'DirectML-Lizenz.txt') -Force
    Copy-Item (Join-Path $webgpuDir 'LICENSE') (Join-Path $licTarget 'ONNXRuntime-WebGPU-MIT.txt') -Force
    Copy-Item (Join-Path $webgpuDir 'ThirdPartyNotices.txt') (Join-Path $licTarget 'ONNXRuntime-WebGPU-ThirdPartyNotices.txt') -Force
}
Write-Host "Fertig: $target\tangenta.exe"
