# Fremddateien des Windows-Baus aus packaging\third-party-downloads.json (ROKA 16.12.2026): feste Adresse, feste
# Version, SHA-256 geprüft, einmal geladen und entpackt. Gemeinsam für den lokalen Bau (build-windows.ps1,
# package-windows.ps1) und GitHub Actions (.github/workflows/windows.yml). Nur Funktionen, zum Einbinden:
#
#   . (Join-Path $PSScriptRoot 'third-party.ps1')
#   $gs = Get-ThirdParty 'ghostscript'          # Ordner mit bin\gsdll64.dll
#
# Von Hand (alles laden, z.B. für den Zwischenspeicher der CI):
#   powershell -ExecutionPolicy Bypass -Command ". tools\third-party.ps1; Get-ThirdParty ghostscript, oidn"
#
# Ablageordner: Variable VEK_DEPS_ROOT, sonst %USERPROFILE% (dieselben Unterordner wie bis 0.95: ghostscript\10.08.0,
# onnxruntime\…, deps\oidn-2.5.1.x64.windows). 7-Zip: Variable VEK_7Z, sonst C:\Program Files\7-Zip\7z.exe bzw. 7z im PATH.

$ThirdPartyManifest = Join-Path (Split-Path -Parent $PSScriptRoot) 'packaging\third-party-downloads.json'

function Get-ThirdPartyRoot {
    if ($env:VEK_DEPS_ROOT) { return $env:VEK_DEPS_ROOT }
    return $env:USERPROFILE
}

function Get-ThirdPartyEntry([string]$Id) {
    $all = (Get-Content -LiteralPath $ThirdPartyManifest -Raw -Encoding UTF8 | ConvertFrom-Json).downloads
    $entry = @($all | Where-Object { $_.id -eq $Id })
    if ($entry.Count -ne 1) { throw "Unbekannte Fremddatei '$Id' (packaging\third-party-downloads.json)" }
    return $entry[0]
}

# Eine Datei laden (oder die vorhandene nehmen) und gegen die Prüfsumme halten
function Save-ThirdPartyFile([string]$Url, [string]$Sha256, [string]$Path) {
    if (Test-Path -LiteralPath $Path) {
        if ((Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash -eq $Sha256) { return }
        Remove-Item -LiteralPath $Path -Force # unvollständig oder andere Fassung
    }
    New-Item -ItemType Directory -Force (Split-Path $Path) | Out-Null
    [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
    $old = $ProgressPreference
    $ProgressPreference = 'SilentlyContinue' # Fortschrittsanzeige bremst Invoke-WebRequest stark
    try {
        for ($try = 1; ; $try++) {
            try {
                Write-Host "Lade $Url"
                Invoke-WebRequest -Uri $Url -OutFile "$Path.part" -UseBasicParsing
                break
            } catch {
                if ($try -ge 3) { throw }
                Write-Warning "Laden fehlgeschlagen ($($_.Exception.Message)), neuer Versuch"
                Start-Sleep -Seconds (10 * $try)
            }
        }
    } finally { $ProgressPreference = $old }
    $hash = (Get-FileHash -LiteralPath "$Path.part" -Algorithm SHA256).Hash
    if ($hash -ne $Sha256) {
        Remove-Item -LiteralPath "$Path.part" -Force
        throw "Prüfsumme falsch: $Url`n  erwartet $Sha256`n  erhalten $hash"
    }
    Move-Item -Force -LiteralPath "$Path.part" -Destination $Path
}

function Get-SevenZip {
    if ($env:VEK_7Z) { return $env:VEK_7Z }
    $p = 'C:\Program Files\7-Zip\7z.exe'
    if (Test-Path -LiteralPath $p) { return $p }
    $cmd = Get-Command 7z -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    throw '7-Zip fehlt (C:\Program Files\7-Zip\7z.exe oder Variable VEK_7Z)'
}

# Fremddatei bereitstellen; gibt den Ordner zurück (dir bzw. extractTo, ohne Entpacken der Ordner der Datei)
function Get-ThirdParty([string[]]$Id, [string]$Root = '') {
    if (-not $Root) { $Root = Get-ThirdPartyRoot }
    $result = @()
    foreach ($name in $Id) {
        $e = Get-ThirdPartyEntry $name
        $archive = Join-Path $Root $e.archive
        if (-not $e.extractTo) {
            # nur laden (z.B. Ausgangsdateien eines Werkzeugs)
            Save-ThirdPartyFile $e.url $e.sha256 $archive
            foreach ($x in @($e.extra)) { if ($x) { Save-ThirdPartyFile $x.url $x.sha256 (Join-Path $Root $x.archive) } }
            $result += Split-Path $archive
            continue
        }
        $dir = Join-Path $Root $(if ($e.dir) { $e.dir } else { $e.extractTo })
        $check = Join-Path $dir $e.check
        if (-not (Test-Path -LiteralPath $check)) {
            Save-ThirdPartyFile $e.url $e.sha256 $archive
            $target = Join-Path $Root $e.extractTo
            New-Item -ItemType Directory -Force $target | Out-Null
            $files = @($e.files | Where-Object { $_ } | ForEach-Object { $_ -replace '/', '\' })
            & (Get-SevenZip) x -y "-o$target" $archive @files | Out-Null
            if ($LASTEXITCODE -ne 0) { throw "$name entpacken fehlgeschlagen ($archive)" }
            if (-not (Test-Path -LiteralPath $check)) { throw "$name`: $check fehlt nach dem Entpacken" }
            Write-Host "$name $($e.version): $dir"
        }
        $result += $dir
    }
    return $result
}
