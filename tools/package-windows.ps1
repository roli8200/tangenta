# Baut die Windows-Pakete von TANGENTA:
#   build\packages\TANGENTA-<version>-x64.msi        (msiexec /i ... /qn INSTALLFOLDER=... MODELS=All|None|Drawing,Matting;
#                                                     mit den KI-Modellen, Vorgabe All;
#                                                     FONTS=Ask|Default|All|None|Sans,Serif,Display,Script,Mono,Decorative,Historic;
#                                                     Ask = Schriftenauswahl nach der Installation, Vorgabe mit Oberfläche,
#                                                     still Default = alle, solange noch nie gewählt wurde)
#   build\packages\TANGENTA-<version>-x64-setup.exe  (Setup in 7 Sprachen, lädt die KI-Modelle beim Installieren)
#   build\packages\TANGENTA-<version>-x64-setup-offline.exe  (dasselbe mit eingebauten Modellen, ohne Internet; ROKA 30.11.)
#
#   powershell -ExecutionPolicy Bypass -File tools\package-windows.ps1 [-SkipBuild] [-SkipTests]
#
# Setup.exe (WiX-Standard-Bootstrapper mit eigenem Theme aus packaging\windows):
#   zeigt die GPL v3 im Lesefeld, fragt den Zielordner und bietet die KI-Modelle an. Burn lädt die
#   Modelle beim Installieren selbst herunter (Fortschritt, SHA-512-Prüfung) und tangenta-models.exe
#   legt sie nach <Zielordner>\models; ein Fehlschlag beim Laden bricht die Installation nicht ab.
#   Schalter: /quiet, /passive, /log <datei>, /lang <LCID>, InstallFolder=<ordner>, DesktopShortcut=1,
#             InstallDrawingModels=0, InstallMattingModel=0, FONTS=Ask|Default|All|None|Sans,Serif,... (wie beim MSI;
#             mit Oberfläche Ask = Schriftenauswahl am Ende, still Default)
#
# Voraussetzungen (ohne Administratorrechte, siehe BUILD.md):
#   dotnet tool install --global wix --version 4.0.6
#   wix extension add -g WixToolset.UI.wixext/4.0.6
#   wix extension add -g WixToolset.Bal.wixext/4.0.6
#   wix extension add -g WixToolset.Util.wixext/4.0.6
#   MinGW aus Qt (für tangenta-models.exe), Internet beim ersten Lauf (Modelle für die Prüfsummen)
param([switch]$SkipBuild, [switch]$SkipTests,
      [string]$Dist = '', [string]$Out = '')

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$source   = Split-Path -Parent $PSScriptRoot
$out      = if ($Out) { $Out } else { Join-Path $source 'build\packages' }
$dist     = if ($Dist) { $Dist } else { Join-Path $source 'build\dist\TANGENTA' }
$work     = Join-Path $source 'build\wix'
$setupSrc = Join-Path $source 'packaging\windows'
$wix      = Join-Path $env:USERPROFILE '.dotnet\tools\wix.exe'
if (-not (Test-Path $wix)) { $wix = 'wix' }

# Version aus CMakeLists.txt (project(Tangenta VERSION x.y[.z] ...))
$cmake = Get-Content (Join-Path $source 'CMakeLists.txt') -Raw -Encoding UTF8
if ($cmake -notmatch 'project\(Tangenta VERSION ([0-9]+\.[0-9]+(?:\.[0-9]+)?)') { throw 'Version in CMakeLists.txt nicht gefunden' }
$version = $Matches[1]

# Feste Kennungen: nie ändern, sonst erkennt Windows Updates nicht als solche
$upgradeMsi    = '6F1A0C0E-6B9C-4E1D-9C59-3A7E5B2D8A41'
$upgradeBundle = 'B4D7E2A9-1F53-4C8E-A0B6-5E9D3C71F2A8'
$manufacturer  = 'Intersoft Networks'
$homepage      = 'https://tangenta.ch'

if (-not $SkipBuild) {
    if (Test-Path $dist) { Remove-Item -Recurse -Force $dist }
    $buildArgs = @('-ExecutionPolicy', 'Bypass', '-File', (Join-Path $PSScriptRoot 'build-windows.ps1'), '-Target', $dist)
    if ($SkipTests) { $buildArgs += '-SkipTests' }
    & powershell @buildArgs
    if ($LASTEXITCODE -ne 0) { throw 'Build fehlgeschlagen' }
}
if (-not (Test-Path (Join-Path $dist 'tangenta.exe'))) { throw "Keine Programmfassung in $dist" }
$dist = (Get-Item -LiteralPath $dist).FullName  # lange Form, sonst stimmen die relativen Namen nicht (8.3-Pfade)
Copy-Item (Join-Path $source 'LICENSE') (Join-Path $dist 'LICENSE.txt') -Force
# Entrauscher Open Image Denoise (Apache 2.0) neben das Programm; ohne ihn rechnet TANGENTA ohne Entrauschen
$oidn = if ($env:VEK_OIDN_DIR) { $env:VEK_OIDN_DIR } else { Join-Path $env:USERPROFILE 'deps\oidn-2.5.1.x64.windows' }
if (Test-Path (Join-Path $oidn 'bin\OpenImageDenoise.dll')) {
    foreach ($dll in 'OpenImageDenoise.dll', 'OpenImageDenoise_core.dll', 'OpenImageDenoise_device_cpu.dll', 'OpenImageDenoise_device_cuda.dll', 'tbb12.dll') {
        Copy-Item (Join-Path $oidn "bin\$dll") $dist -Force
    }
    Copy-Item (Join-Path $oidn 'doc\LICENSE.txt') (Join-Path $dist 'LICENSE-OpenImageDenoise.txt') -Force
    Copy-Item (Join-Path $oidn 'doc\third-party-programs-oneTBB.txt') (Join-Path $dist 'LICENSE-oneTBB.txt') -Force
} else {
    Write-Warning "Open Image Denoise fehlt ($oidn): Paket ohne Entrauscher"
}
# Stiltransfer AdaIN (MIT): Encoder + Decoder immer mitliefern (zusammen 28 MB), aus dem Modell-Cache
$styleModels = if ($env:VEK_MODEL_CACHE) { $env:VEK_MODEL_CACHE } else { Join-Path $env:USERPROFILE 'deps\tangenta-models' }
$modelDir = Join-Path $dist 'models'
New-Item -ItemType Directory -Force $modelDir | Out-Null
foreach ($m in 'adain-encoder.onnx', 'adain-decoder.onnx') {
    $file = Join-Path $styleModels $m
    if (-not (Test-Path $file)) { throw "Stiltransfer-Modell fehlt: $file (aus ~/Claude/tangenta-hilfen/adain erzeugen)" }
    Copy-Item $file $modelDir -Force
}
Copy-Item (Join-Path $source 'packaging\LICENSE-AdaIN.txt') (Join-Path $dist 'LICENSE-AdaIN.txt') -Force

New-Item -ItemType Directory -Force $out, $work | Out-Null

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
# Fremdformate, die TANGENTA öffnet (MainWindow::vectorImportSuffixes): erscheinen unter «Öffnen mit»
$openWith = @('cdr', 'cmx', 'svg', 'ai', 'eps', 'ps', 'dxf', 'pdf')
$sb = New-Object Text.StringBuilder
function Emit-Directory([string]$dir, [string]$indent) {
    foreach ($file in Get-ChildItem -LiteralPath $dir -File | Sort-Object Name) {
        $rel = $file.FullName.Substring($dist.Length + 1)
        $fileId = if ($rel -eq 'tangenta.exe') { 'MainExe' } else { Id 'f' $rel }
        [void]$sb.AppendLine("$indent<Component Id=`"$(Id 'c' $rel)`" Bitness=`"always64`">")
        [void]$sb.AppendLine("$indent  <File Id=`"$fileId`" Source=`"$(Esc $file.FullName)`" KeyPath=`"yes`">")
        if ($rel -eq 'tangenta.exe') {
            [void]$sb.AppendLine("$indent    <Shortcut Id=`"StartMenu`" Directory=`"ProgramMenuFolder`" Name=`"TANGENTA`" Description=`"Vektorgrafik`" WorkingDirectory=`"INSTALLFOLDER`" Icon=`"TangentaIcon.ico`" Advertise=`"yes`" />")
            [void]$sb.AppendLine("$indent  </File>")
            # Eigenes Format fest verknüpft (nicht angekündigt), gleiche ProgIds wie MainWindow::registerFileTypes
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
            # Link-Protokoll tangenta:ofe|u|<Adresse> («In TANGENTA bearbeiten» im ThurWiki, wie ms-word:)
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta`" Type=`"string`" Value=`"URL:TANGENTA`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta`" Name=`"URL Protocol`" Type=`"string`" Value=`"`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta\DefaultIcon`" Type=`"string`" Value=`"[#MainExe],0`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\tangenta\shell\open\command`" Type=`"string`" Value=`"&quot;[#MainExe]&quot; &quot;%1&quot;`" />")
            # Zielordner für das nächste Setup (schlägt ihn beim Aktualisieren wieder vor)
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\TANGENTA`" Name=`"InstallFolder`" Type=`"string`" Value=`"[INSTALLFOLDER]`" />")
        } elseif ($rel -eq 'tangenta-thumbs.dll') {
            [void]$sb.AppendLine("$indent  </File>")
            # Explorer-Vorschau für .vek/.vte (src/shell/ThumbnailProvider.cpp, gleiche CLSID wie MainWindow::registerThumbnailHandler)
            $clsid = '{F496C6A2-0BE3-43A7-AEF4-AC9847B9AD73}'
            $handler = '{e357fccd-a995-4576-b01f-234630154e96}'
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\CLSID\$clsid`" Type=`"string`" Value=`"TANGENTA-Vorschau`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\CLSID\$clsid\InprocServer32`" Type=`"string`" Value=`"[#$fileId]`" />")
            [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\CLSID\$clsid\InprocServer32`" Name=`"ThreadingModel`" Type=`"string`" Value=`"Apartment`" />")
            foreach ($ext in 'vek', 'vte') {
                [void]$sb.AppendLine("$indent  <RegistryValue Root=`"HKLM`" Key=`"Software\Classes\.$ext\ShellEx\$handler`" Type=`"string`" Value=`"$clsid`" />")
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
# Mitgelieferte Schriften (ROKA 03.12./06.12.2026): alle Dateien in den Programmordner fonts\ (mit fonts-index.json
# aus tools/fonts/fetch_fonts.py und fonts-approved.json für die Familien). Installiert wird nur die Auswahl:
# mit Oberfläche im Dialog, den das Setup am Ende öffnet (FONTS=Ask), still über FONTS=All|None|Default|Sans,Serif,…
# (tangenta.exe --install-fonts, src/core/BundledFonts.h). Die Deinstallation entfernt, was TANGENTA installiert hat.
$fontCache = Join-Path $source 'build\fonts-cache'
$fontIndex = Join-Path $fontCache 'fonts-index.json'
$fontTarget = Join-Path $dist 'fonts'
if (Test-Path $fontTarget) { Remove-Item -Recurse -Force $fontTarget }
$fontCount = 0
if (Test-Path $fontIndex) {
    New-Item -ItemType Directory -Force $fontTarget | Out-Null
    foreach ($font in (Get-Content $fontIndex -Raw -Encoding UTF8 | ConvertFrom-Json)) {
        $src = Join-Path $fontCache ($font.file -replace '/', '\')
        if (-not (Test-Path -LiteralPath $src)) { continue }
        $destination = Join-Path $fontTarget ($font.file -replace '/', '\')
        New-Item -ItemType Directory -Force (Split-Path $destination) | Out-Null
        Copy-Item -LiteralPath $src $destination -Force
        $fontCount++
    }
    Copy-Item $fontIndex (Join-Path $fontTarget 'fonts-index.json') -Force
    Copy-Item (Join-Path $source 'packaging\fonts\fonts-approved.json') (Join-Path $fontTarget 'fonts-approved.json') -Force
    # Lizenztexte der Schriften in den Programmordner (fonts-licenses\<Familie>\...)
    foreach ($lic in Get-ChildItem $fontCache -Recurse -File | Where-Object { $_.Name -match '(OFL|LICEN[CS]E|UFL|GUST)' }) {
        $rel = $lic.FullName.Substring($fontCache.Length + 1)
        $destination = Join-Path $dist (Join-Path 'fonts-licenses' $rel)
        New-Item -ItemType Directory -Force (Split-Path $destination) | Out-Null
        Copy-Item $lic.FullName $destination -Force
    }
    Write-Host "Schriften: $fontCount Schnitte in fonts\ (installiert wird die Auswahl)"
} else {
    Write-Warning "Keine Schriften ($fontIndex fehlt): tools\fonts\fetch_fonts.py ausführen"
}
Emit-Directory $dist '        '
$icon = Join-Path $source 'resources\brand\tangenta.ico'

# Mitgelieferte Vorlagen (ROKA 03.12.2026) in den globalen Vorlagenordner C:\ProgramData\Tangenta\Vorlagen\<Kategorie>;
# Update ersetzt nur diese Dateien, von der IT dazugelegte bleiben. Der Ordner steht zusätzlich in
# HKLM\Software\TANGENTA GlobalTemplateFolder (+ GlobalTemplateFolderHasPriority, Vorgabe 0; Rangfolge in TemplateLibrary.h).
$tplSource = Join-Path $source 'packaging\templates'
$tplXml = New-Object Text.StringBuilder
$tplIds = @()
if (Test-Path $tplSource) {
    foreach ($cat in Get-ChildItem $tplSource -Directory | Sort-Object Name) {
        $files = Get-ChildItem $cat.FullName -Filter '*.vte' | Sort-Object Name
        if (-not $files) { continue }
        [void]$tplXml.AppendLine("          <Directory Id=`"$(Id 'dt' $cat.Name)`" Name=`"$(Esc $cat.Name)`">")
        foreach ($f in $files) {
            $rel = "$($cat.Name)\$($f.Name)"
            $cid = Id 'ct' $rel
            $tplIds += $cid
            [void]$tplXml.AppendLine("            <Component Id=`"$cid`" Bitness=`"always64`"><File Id=`"$(Id 'ft' $rel)`" Source=`"$(Esc $f.FullName)`" KeyPath=`"yes`" /></Component>")
        }
        [void]$tplXml.AppendLine("          </Directory>")
    }
    Write-Host "Vorlagen: $($tplIds.Count) Dateien"
}


$product = @"
<Wix xmlns="http://wixtoolset.org/schemas/v4/wxs" xmlns:ui="http://wixtoolset.org/schemas/v4/wxs/ui">
  <Package Name="TANGENTA" Manufacturer="$manufacturer" Version="$version" UpgradeCode="$upgradeMsi"
           Scope="perMachine" Language="1031" Codepage="1252" Compressed="yes">
    <SummaryInformation Description="TANGENTA $version - Vektorgrafik" Manufacturer="$manufacturer" />
    <MajorUpgrade DowngradeErrorMessage="Eine neuere Version von TANGENTA ist bereits installiert." />
    <MediaTemplate EmbedCab="yes" CompressionLevel="high" />
    <Icon Id="TangentaIcon.ico" SourceFile="$(Esc $icon)" />
    <Property Id="ARPPRODUCTICON" Value="TangentaIcon.ico" />
    <Property Id="ARPURLINFOABOUT" Value="$homepage" />
    <Property Id="ARPHELPLINK" Value="$homepage" />
    <Property Id="DESKTOPSHORTCUT" Value="0" />
    <Property Id="MODELS" Value="All" Secure="yes" />
    <!-- Schriften: Ask = Auswahl im Dialog nach der Installation (volle Oberfläche), sonst Default = alle, solange nie
         gewählt wurde; ausdrücklich All, None oder Kategorien Sans,Serif,Display,Script,Mono,Decorative,Historic -->
    <Property Id="FONTS" Secure="yes" />
    <SetProperty Id="FONTS" Action="SetFontsAsk" Value="Ask" Before="AppSearch" Sequence="both" Condition="NOT FONTS AND UILevel = 5" />
    <SetProperty Id="FONTS" Action="SetFontsDefault" Value="Default" After="AppSearch" Sequence="both" Condition="NOT FONTS" />
    <CustomAction Id="InstallBundledFonts" Directory="INSTALLFOLDER" Execute="deferred" Impersonate="no" Return="ignore"
                  ExeCommand="&quot;[INSTALLFOLDER]tangenta.exe&quot; --install-fonts &quot;[FONTS]&quot;" />
    <CustomAction Id="RemoveBundledFonts" Directory="INSTALLFOLDER" Execute="deferred" Impersonate="no" Return="ignore"
                  ExeCommand="&quot;[INSTALLFOLDER]tangenta.exe&quot; --remove-fonts" />
    <CustomAction Id="ChooseBundledFonts" Directory="INSTALLFOLDER" Execute="immediate" Return="asyncNoWait"
                  ExeCommand="&quot;[INSTALLFOLDER]tangenta.exe&quot; --fonts-dialog" />
    <InstallExecuteSequence>
      <Custom Action="InstallBundledFonts" After="InstallFiles" Condition="NOT Installed AND NOT REMOVE~=&quot;ALL&quot; AND FONTS &lt;&gt; &quot;Ask&quot; AND FONTS &lt;&gt; &quot;None&quot;" />
      <Custom Action="RemoveBundledFonts" Before="RemoveFiles" Condition="REMOVE~=&quot;ALL&quot; AND NOT UPGRADINGPRODUCTCODE" />
      <Custom Action="ChooseBundledFonts" After="InstallFinalize" Condition="NOT Installed AND FONTS = &quot;Ask&quot;" />
    </InstallExecuteSequence>
    <WixVariable Id="WixUILicenseRtf" Value="$(Esc (Join-Path $work 'license.rtf'))" />
    <ui:WixUI Id="WixUI_InstallDir" InstallDirectory="INSTALLFOLDER" />

    <StandardDirectory Id="ProgramFiles64Folder">
      <Directory Id="INSTALLFOLDER" Name="TANGENTA">
$($sb.ToString())@@MODELDIR@@      </Directory>
    </StandardDirectory>
    <StandardDirectory Id="ProgramMenuFolder" />
    <StandardDirectory Id="CommonAppDataFolder">
      <Directory Id="TangentaData" Name="Tangenta">
        <Directory Id="TEMPLATEFOLDER" Name="Vorlagen">
          <Component Id="TemplateFolderKey" Bitness="always64">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="GlobalTemplateFolder" Type="string" Value="[TEMPLATEFOLDER]" KeyPath="yes" />
          </Component>
          <Component Id="TemplateFolderPriority" Bitness="always64" NeverOverwrite="yes" Permanent="yes">
            <RegistryValue Root="HKLM" Key="Software\TANGENTA" Name="GlobalTemplateFolderHasPriority" Type="integer" Value="0" KeyPath="yes" />
            <CreateFolder />
          </Component>
$($tplXml.ToString())        </Directory>
      </Directory>
    </StandardDirectory>
    <StandardDirectory Id="DesktopFolder">
      <Component Id="DesktopShortcut" Condition="DESKTOPSHORTCUT = 1" Bitness="always64">
        <Shortcut Id="Desktop" Name="TANGENTA" Target="[INSTALLFOLDER]tangenta.exe" WorkingDirectory="INSTALLFOLDER" Icon="TangentaIcon.ico" />
        <RegistryValue Root="HKMU" Key="Software\TANGENTA" Name="DesktopShortcut" Type="integer" Value="1" KeyPath="yes" />
      </Component>
    </StandardDirectory>

    <Feature Id="Main" Title="TANGENTA" Level="1">
      <ComponentRef Id="DesktopShortcut" />
"@
# Alle Komponenten ins Feature
foreach ($m in [regex]::Matches($sb.ToString(), '<Component Id="([^"]+)"')) {
    $product += "      <ComponentRef Id=`"$($m.Groups[1].Value)`" />`r`n"
}
$product += "      <ComponentRef Id=`"TemplateFolderKey`" />`r`n      <ComponentRef Id=`"TemplateFolderPriority`" />`r`n"
foreach ($id in $tplIds) { $product += "      <ComponentRef Id=`"$id`" />`r`n" }
$product += "    </Feature>`r`n"
$product += @"
@@MODELFEATURE@@  </Package>
</Wix>
"@

# --- KI-Modelle: Angaben aus src\core\Matting.cpp, Dateien einmalig laden (Burn braucht SHA-512 und Grösse) ---
$matting = Get-Content (Join-Path $source 'src\core\Matting.cpp') -Raw -Encoding UTF8
function Get-ModelInfo([string]$function) {
    if ($matting -notmatch "(?s)const Model& $function\(\)\s*\{(.*?)\n\}") { throw "Modell $function fehlt in Matting.cpp" }
    $body = $Matches[1]
    $info = @{}
    foreach ($field in 'file', 'url') {
        if ($body -notmatch "x\.$field = QStringLiteral\(`"([^`"]+)`"\)") { throw "$function`: x.$field fehlt" }
        $info[$field] = $Matches[1]
    }
    if ($body -notmatch 'x\.sha256 = QByteArrayLiteral\("([0-9a-f]{64})"\)') { throw "$function`: x.sha256 fehlt" }
    $info.sha256 = $Matches[1]
    if ($body -notmatch 'x\.bytes = (\d+);') { throw "$function`: x.bytes fehlt" }
    $info.bytes = [int64]$Matches[1]
    return $info
}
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
$modelSets = @(
    @{ Id = 'DrawingModels'; Choice = 'InstallDrawingModels'; Found = 'DrawingModelsFound'; Name = 'Informative Drawings'
       Models = @((Get-ModelInfo 'lineArtModel'), (Get-ModelInfo 'sketchModel'), (Get-ModelInfo 'depthModel')) },
    @{ Id = 'MattingModel'; Choice = 'InstallMattingModel'; Found = 'MattingModelFound'; Name = 'BiRefNet'
       Models = @((Get-ModelInfo 'defaultModel')) }
)
foreach ($set in $modelSets) { foreach ($m in $set.Models) { [void](Get-ModelPayload $m $true) } } # laden und prüfen

# Zwei MSI (ROKA 04.12.2026): das eigenständige TANGENTA-<version>-x64.msi enthält die KI-Modelle, Auswahl per
#   msiexec /i TANGENTA-<version>-x64.msi MODELS=All|None|Drawing|Matting|Drawing,Matting   (Vorgabe All);
# das Setup.exe nimmt ein MSI ohne Modelle (die lädt Burn bzw. bringt das Offline-Setup selbst mit).
$modelKeys = @{ DrawingModels = 'Drawing'; MattingModel = 'Matting' }
$modelDirXml = New-Object Text.StringBuilder
$modelFeatureXml = New-Object Text.StringBuilder
[void]$modelDirXml.AppendLine('        <Directory Id="MODELFOLDER" Name="models">')
[void]$modelFeatureXml.AppendLine('    <Feature Id="Models" Title="KI-Modelle" Level="1">')
foreach ($set in $modelSets) {
    $key = $modelKeys[$set.Id]
    $condition = Esc "MODELS ~= `"All`" OR MODELS ~>< `"$key`""
    foreach ($m in $set.Models) {
        $cid = Id 'cm' $m.file
        [void]$modelDirXml.AppendLine("          <Component Id=`"$cid`" Condition=`"$condition`" Bitness=`"always64`">")
        [void]$modelDirXml.AppendLine("            <File Id=`"$(Id 'fm' $m.file)`" Source=`"$(Esc (Join-Path $modelCache $m.file))`" KeyPath=`"yes`" />")
        [void]$modelDirXml.AppendLine('          </Component>')
        [void]$modelFeatureXml.AppendLine("      <ComponentRef Id=`"$cid`" />")
    }
}
[void]$modelDirXml.AppendLine('        </Directory>')
[void]$modelFeatureXml.AppendLine('    </Feature>')
function Build-Msi([bool]$withModels, [string]$path) {
    $xml = $product.Replace('@@MODELDIR@@', $(if ($withModels) { $modelDirXml.ToString() } else { '' }))
    $xml = $xml.Replace('@@MODELFEATURE@@', $(if ($withModels) { $modelFeatureXml.ToString() } else { '' }))
    $wxs = Join-Path $work ([IO.Path]::GetFileNameWithoutExtension($path) + '.wxs')
    Set-Content -Path $wxs -Value $xml -Encoding UTF8
    & $wix build $wxs -arch x64 -ext WixToolset.UI.wixext -culture de-DE -o $path
    if ($LASTEXITCODE -ne 0) { throw "MSI-Build fehlgeschlagen ($path)" }
}
$msi = Join-Path $work 'tangenta-ohne-modelle.msi'   # für die Setup.exe
Build-Msi $false $msi
Build-Msi $true (Join-Path $out "TANGENTA-$version-x64.msi")

# Hilfsprogramm, das die geladenen Modelle nach <Zielordner>\models legt und beim Entfernen löscht
$mingw = Join-Path $env:USERPROFILE 'Qt\Tools\mingw1310_64\bin'
$helper = Join-Path $work 'tangenta-models.exe'
$env:PATH = "$mingw;$env:PATH"
& g++ -std=c++17 -O2 -s -static -municode -mwindows (Join-Path $setupSrc 'model-helper.cpp') -o $helper -lshell32
if ($LASTEXITCODE -ne 0) { throw 'tangenta-models.exe nicht gebaut' }

$searches = New-Object Text.StringBuilder
$packages = New-Object Text.StringBuilder        # online: Modelle werden geladen
$packagesOffline = New-Object Text.StringBuilder # offline: Modelle im Setup
$allModelFiles = @()
$after = 'UsePreviousFolder'
foreach ($set in $modelSets) {
    $files = @($set.Models | ForEach-Object { $_.file })
    $allModelFiles += $files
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
    <Variable Name="InstallDrawingModels" Type="numeric" Value="1" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="InstallMattingModel" Type="numeric" Value="1" bal:Overridable="yes" Persisted="yes" />
    <!-- Ask: mit Oberfläche öffnet das Setup am Ende die Schriftenauswahl; still (/quiet, /passive) wird daraus Default -->
    <Variable Name="FONTS" Type="string" Value="Ask" bal:Overridable="yes" Persisted="yes" />
    <Variable Name="LaunchTarget" Type="formatted" Value="[InstallFolder]\tangenta.exe" />
    <!-- Beim Aktualisieren den bisherigen Zielordner vorschlagen -->
    <util:RegistrySearch Id="FindPreviousFolder" Variable="PreviousInstallFolder" Root="HKLM" Key="Software\TANGENTA"
                         Value="InstallFolder" Bitness="always64" />
    <SetVariable Id="UsePreviousFolder" Variable="InstallFolder" Value="[PreviousInstallFolder]" Type="formatted"
                 Condition="PreviousInstallFolder AND NOT WixBundleInstalled" After="FindPreviousFolder" />
    <!-- Still (/quiet, /passive): keine Schriftenauswahl öffnen, sondern Default (WixBundleUILevel 4 = volle Oberfläche) -->
    <SetVariable Id="FontsWithoutUi" Variable="FONTS" Value="Default" Type="string"
                 Condition="FONTS = &quot;Ask&quot; AND WixBundleUILevel &lt;&gt; 4" />
$($searches.ToString())    <Chain>
      <MsiPackage Id="Tangenta" SourceFile="$(Esc $msi)" Vital="yes">
        <MsiProperty Name="INSTALLFOLDER" Value="[InstallFolder]" />
        <MsiProperty Name="DESKTOPSHORTCUT" Value="[DesktopShortcut]" />
        <MsiProperty Name="FONTS" Value="[FONTS]" />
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
Build-Bundle $packages.ToString() "TANGENTA-$version-x64-setup.exe" 'bundle.wxs'
Build-Bundle $packagesOffline.ToString() "TANGENTA-$version-x64-setup-offline.exe" 'bundle-offline.wxs'

Get-ChildItem $out -Filter "TANGENTA-$version-x64*" | ForEach-Object { '{0}  {1:N1} MB' -f $_.Name, ($_.Length / 1MB) }
