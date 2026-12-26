# Signiert die Windows-Dateien eines laufenden CI-Laufs mit dem Certum-Zertifikat (SimplySign) auf diesem PC.
#
# Die Windows-CI (.github/workflows/windows.yml, Signierweg «certum») lädt in zwei Stufen unsignierte Dateien als
# Artefakt hoch und wartet dann (tools/ci-wait-signed.ps1):
#   1. Artefakt «unsigned-binaries»: eigene Programmdateien (exe, dll) vor dem Einpacken
#   2. Artefakt «unsigned-packages»: MSI und die beiden Setups
# Dieses Skript holt jedes Artefakt, sobald es da ist, signiert alle Dateien darin mit signtool (SHA-256, Zeitstempel
# von Certum), prüft die Signaturen und legt sie als Anhänge des Release-Entwurfs «ci-signing» ab (wird nie
# veröffentlicht): die Programmdateien als ein ZIP, die Pakete einzeln (GitHub nimmt höchstens 2 GiB je Anhang),
# zuletzt je Stufe eine Marke «<stufe>-<lauf>.done» mit den Dateinamen. Die CI holt die Anhänge, löscht sie und baut weiter.
#
# Voraussetzungen:
#   - SimplySign Desktop läuft und ist angemeldet (Code aus der SimplySign-App); das Zertifikat steht dann unter
#     «Eigene Zertifikate» des Benutzers. -Thumbprint wählt es aus; ohne Angabe nimmt das Skript das einzige gültige
#     Code-Signing-Zertifikat mit «Open Source Developer» im Namen.
#   - signtool.exe (Windows SDK oder NuGet-Paket Microsoft.Windows.SDK.BuildTools) über -SignTool oder im PATH.
#   - GitHub-Token mit Zugriff auf das Repository (Inhalte schreiben, Actions lesen) in -Token oder $env:GITHUB_TOKEN.
#
# Beispiele:
#   powershell -ExecutionPolicy Bypass -File tools\sign-ci-run.ps1 -RunId 123456789
#   powershell -ExecutionPolicy Bypass -File tools\sign-ci-run.ps1 -RunId 123456789 -PfxFile test.pfx -PfxPassword test
#     (Probe mit einem Testzertifikat; die CI nimmt es nur ausserhalb von Tags an)
param([Parameter(Mandatory)][long]$RunId, [string]$Repo = 'roli8200/tangenta', [string]$Thumbprint = '',
      [string]$PfxFile = '', [string]$PfxPassword = '', [string]$SignTool = '', [string]$TimestampUrl = 'http://time.certum.pl',
      [string]$Token = $env:GITHUB_TOKEN, [ValidateSet('both', 'binaries', 'packages')][string]$Stage = 'both',
      [int]$TimeoutMinutes = 240, [string]$Tag = 'ci-signing', [string]$WorkDir = '')
$ErrorActionPreference = 'Stop'
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
if (-not $Token) { throw 'Kein GitHub-Token (-Token oder GITHUB_TOKEN)' }
$api = "https://api.github.com/repos/$Repo"
$h = @{ Authorization = "Bearer $Token"; Accept = 'application/vnd.github+json'; 'X-GitHub-Api-Version' = '2022-11-28' }
if (-not $WorkDir) { $WorkDir = Join-Path $env:TEMP "tangenta-sign-$RunId" }
New-Item -ItemType Directory -Force $WorkDir | Out-Null

if (-not $SignTool) {
    $cmd = Get-Command signtool.exe -ErrorAction SilentlyContinue
    if ($cmd) { $SignTool = $cmd.Source }
    else {
        $SignTool = Get-ChildItem "${env:ProgramFiles(x86)}\Windows Kits\10\bin\*\x64\signtool.exe" -ErrorAction SilentlyContinue |
            Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
    }
}
if (-not $SignTool -or -not (Test-Path -LiteralPath $SignTool)) { throw 'signtool.exe nicht gefunden (-SignTool)' }

$keyArgs = @()
if ($PfxFile) {
    $keyArgs = @('/f', (Resolve-Path $PfxFile).Path)
    if ($PfxPassword) { $keyArgs += @('/p', $PfxPassword) }
    Write-Host "Testzertifikat: $PfxFile"
} else {
    if (-not $Thumbprint) {
        $now = Get-Date
        $certs = @(Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert |
            Where-Object { $_.Subject -like '*Open Source Developer*' -and $_.NotAfter -gt $now -and $_.NotBefore -lt $now })
        if ($certs.Count -ne 1) {
            throw "Gefunden: $($certs.Count) passende Zertifikate. Ist SimplySign Desktop angemeldet? Sonst -Thumbprint angeben."
        }
        $Thumbprint = $certs[0].Thumbprint
    }
    $c = Get-Item "Cert:\CurrentUser\My\$Thumbprint"
    Write-Host "Zertifikat: $($c.Subject), gültig bis $($c.NotAfter.ToString('yyyy-MM-dd'))"
    $keyArgs = @('/sha1', $Thumbprint)
}

# Download und Upload mit curl.exe (Windows 10/11): curl schickt den Anmeldekopf nicht an die Umleitung auf den
# Speicher von GitHub weiter; der Kopf steht in einer Datei statt in der Befehlszeile.
$hdr = Join-Path $WorkDir 'auth.txt'
Set-Content -LiteralPath $hdr -Value "Authorization: Bearer $Token" -Encoding ascii
function Invoke-Curl([string[]]$CurlArgs) {
    & curl.exe -sS -f -H "@$hdr" -H 'X-GitHub-Api-Version: 2022-11-28' @CurlArgs
    if ($LASTEXITCODE -ne 0) { throw "curl fehlgeschlagen ($LASTEXITCODE): $($CurlArgs -join ' ')" }
}

function Get-Draft {
    $rels = Invoke-RestMethod -Headers $h -Uri "$api/releases?per_page=100"
    $rel = $rels | Where-Object { $_.draft -and $_.tag_name -eq $Tag } | Select-Object -First 1
    if ($rel) { return $rel }
    $body = @{ tag_name = $Tag; name = 'CI signing handoff (draft, never published)'; draft = $true
               body = 'Temporary hand-over of signed Windows files between the CI runner and the signing PC (tools/sign-ci-run.ps1). Never published.' } |
            ConvertTo-Json
    return Invoke-RestMethod -Method Post -Headers $h -Uri "$api/releases" -Body ([Text.Encoding]::UTF8.GetBytes($body)) -ContentType 'application/json'
}

function Wait-Artifact([string]$name) {
    $deadline = (Get-Date).AddMinutes($TimeoutMinutes)
    $last = Get-Date
    Write-Host "Warte auf Artefakt «$name» von Lauf $RunId (https://github.com/$Repo/actions/runs/$RunId)"
    while ($true) {
        $run = Invoke-RestMethod -Headers $h -Uri "$api/actions/runs/$RunId"
        $arts = Invoke-RestMethod -Headers $h -Uri "$api/actions/runs/$RunId/artifacts?per_page=100"
        $a = $arts.artifacts | Where-Object { $_.name -eq $name -and -not $_.expired } | Select-Object -First 1
        if ($a) { return $a }
        if ($run.status -eq 'completed') { throw "Lauf $RunId ist beendet ($($run.conclusion)), ohne Artefakt «$name»" }
        if ((Get-Date) -gt $deadline) { throw "Kein Artefakt «$name» nach $TimeoutMinutes Minuten" }
        if (((Get-Date) - $last).TotalMinutes -ge 5) { Write-Host "$(Get-Date -Format HH:mm) Lauf: $($run.status), warte weiter"; $last = Get-Date }
        Start-Sleep -Seconds 30
    }
}

function Send-Asset([object]$rel, [string]$name, [string]$path, [string]$type) {
    foreach ($old in @($rel.assets | Where-Object { $_.name -eq $name })) {
        Invoke-RestMethod -Method Delete -Headers $h -Uri "$api/releases/assets/$($old.id)" | Out-Null
    }
    $up = "https://uploads.github.com/repos/$Repo/releases/$($rel.id)/assets?name=$name"
    $t0 = Get-Date
    # -T schickt die Datei gestreamt (nicht ganz im Speicher)
    Invoke-Curl @('-o', 'NUL', '-X', 'POST', '-H', "Content-Type: $type", '-T', $path, $up)
    $mb = (Get-Item -LiteralPath $path).Length / 1MB
    $s = [math]::Max(1, ((Get-Date) - $t0).TotalSeconds)
    Write-Host ("Abgelegt: {0} ({1:N1} MB, {2:N0} s, {3:N1} MB/s)" -f $name, $mb, $s, ($mb / $s))
}

function Invoke-Stage([string]$artifact, [string]$asset, [string[]]$patterns, [switch]$PerFile) {
    $a = Wait-Artifact $artifact
    $dir = Join-Path $WorkDir $artifact
    if (Test-Path $dir) { Remove-Item -Recurse -Force $dir }
    New-Item -ItemType Directory -Force $dir | Out-Null
    $zipIn = Join-Path $WorkDir "$artifact.zip"
    Invoke-Curl @('-L', '-o', $zipIn, "$api/actions/artifacts/$($a.id)/zip")
    Expand-Archive -LiteralPath $zipIn -DestinationPath $dir -Force
    $files = @(Get-ChildItem -Recurse -File $dir | Where-Object { $n = $_.Name; @($patterns | Where-Object { $n -like $_ }).Count -gt 0 })
    if (-not $files) { throw "Keine Dateien zum Signieren in «$artifact»" }
    Write-Host "Signiere $($files.Count) Dateien aus «$artifact»"
    & $SignTool sign /fd sha256 /tr $TimestampUrl /td sha256 /d TANGENTA /du https://tangenta.ch @keyArgs @($files.FullName)
    if ($LASTEXITCODE -ne 0) { throw "signtool sign fehlgeschlagen ($LASTEXITCODE)" }
    foreach ($f in $files) {
        $sig = Get-AuthenticodeSignature -LiteralPath $f.FullName
        $ok = if ($PfxFile) { $sig.SignerCertificate -and $sig.Status -notin 'NotSigned', 'HashMismatch' } else { $sig.Status -eq 'Valid' }
        if (-not $ok -or -not $sig.TimeStamperCertificate) { throw "Signatur von $($f.Name) nicht in Ordnung: $($sig.Status) $($sig.StatusMessage)" }
        Write-Host "  $($f.FullName.Substring($dir.Length + 1)): $($sig.Status), Zeitstempel $($sig.TimeStamperCertificate.Subject)"
    }
    $rel = Get-Draft
    $names = @()
    if ($PerFile) {
        foreach ($f in $files) {
            $n = "$asset--$($f.Name)"
            Send-Asset $rel $n $f.FullName 'application/octet-stream'
            $names += $n
        }
    } else {
        $zipOut = Join-Path $WorkDir "$asset.zip"
        if (Test-Path $zipOut) { Remove-Item -Force $zipOut }
        Compress-Archive -Path (Join-Path $dir '*') -DestinationPath $zipOut -CompressionLevel Fastest
        Send-Asset $rel "$asset.zip" $zipOut 'application/zip'
        $names += "$asset.zip"
    }
    # Marke zuletzt: erst jetzt holt die CI ab
    $done = Join-Path $WorkDir "$asset.done"
    Set-Content -LiteralPath $done -Value $names -Encoding ascii
    Send-Asset $rel "$asset.done" $done 'text/plain'
    Write-Host "Stufe fertig im Entwurf «$Tag»: $($names -join ', ')"
}

try {
    if ($Stage -in 'both', 'binaries') { Invoke-Stage 'unsigned-binaries' "signed-binaries-$RunId" @('*.exe', '*.dll') }
    if ($Stage -in 'both', 'packages') { Invoke-Stage 'unsigned-packages' "signed-packages-$RunId" @('*.msi', '*.exe') -PerFile }
    Write-Host 'Fertig. Die CI holt die Dateien selbst ab.'
} finally {
    Remove-Item -LiteralPath $hdr -Force -ErrorAction SilentlyContinue
}
