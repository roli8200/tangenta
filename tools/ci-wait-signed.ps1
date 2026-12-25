# Windows-CI, Signieren mit Certum (SimplySign): wartet, bis tools/sign-ci-run.ps1 auf dem PC mit dem Zertifikat die
# signierten Dateien als Anhänge des Release-Entwurfs «ci-signing» abgelegt hat (Marke <name>.done mit den Namen, zuletzt
# hochgeladen), holt sie nach -Dest (ZIP entpackt, sonst der Dateiname nach «--») und löscht die Anhänge wieder. Der
# Entwurf wird nie veröffentlicht; er dient nur der Übergabe zwischen Runner und PC.
#
# Aufruf (pwsh, im Runner): tools/ci-wait-signed.ps1 -Name signed-binaries-<run-id> -Dest build\signed-binaries
# Umgebung: GH_TOKEN (github.token mit contents: write, sonst sieht man Entwürfe nicht), GITHUB_REPOSITORY, GITHUB_RUN_ID
param([Parameter(Mandatory)][string]$Name, [Parameter(Mandatory)][string]$Dest, [int]$TimeoutMinutes = 240,
      [string]$Tag = 'ci-signing')
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue' # Invoke-WebRequest lädt sonst grosse Dateien sehr langsam
$api = "https://api.github.com/repos/$env:GITHUB_REPOSITORY"
$h = @{ Authorization = "Bearer $env:GH_TOKEN"; Accept = 'application/vnd.github+json'; 'X-GitHub-Api-Version' = '2022-11-28' }
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
$stage = if ($Name -like 'signed-binaries-*') { 'binaries' } else { 'packages' }
Write-Host "Warte auf $Name.done im Release-Entwurf «$Tag» (höchstens $TimeoutMinutes Minuten)."
Write-Host "Auf dem PC mit dem Zertifikat: tools\sign-ci-run.ps1 -RunId $env:GITHUB_RUN_ID (signiert beide Stufen)"
$last = Get-Date
while ($true) {
    $marker = $null
    try {
        $rels = Invoke-RestMethod -Headers $h -Uri "$api/releases?per_page=100"
        $rel = $rels | Where-Object { $_.draft -and $_.tag_name -eq $Tag } | Select-Object -First 1
        if ($rel) { $marker = $rel.assets | Where-Object { $_.name -eq "$Name.done" -and $_.state -eq 'uploaded' } | Select-Object -First 1 }
    } catch { Write-Host "GitHub-Abfrage fehlgeschlagen, neuer Versuch: $($_.Exception.Message)" }
    if ($marker) { break }
    if ((Get-Date) -gt $deadline) { throw "Keine signierten Dateien ($Name) nach $TimeoutMinutes Minuten" }
    if (((Get-Date) - $last).TotalMinutes -ge 5) { Write-Host "$(Get-Date -Format HH:mm) wartet noch auf $Name ($stage)"; $last = Get-Date }
    Start-Sleep -Seconds 20
}
# Anhang laden: Umleitung auf den Speicher von GitHub ohne Anmeldekopf (Invoke-WebRequest in pwsh lässt ihn dort weg)
function Get-Asset([object]$a, [string]$out) {
    Invoke-WebRequest -Headers @{ Authorization = "Bearer $env:GH_TOKEN"; Accept = 'application/octet-stream' } `
        -Uri "$api/releases/assets/$($a.id)" -OutFile $out
    Write-Host ("{0}: {1:N1} MB geladen" -f $a.name, ((Get-Item $out).Length / 1MB))
}
New-Item -ItemType Directory -Force $Dest | Out-Null
$listFile = Join-Path $env:RUNNER_TEMP "$Name.done"
Get-Asset $marker $listFile
$names = @(Get-Content -LiteralPath $listFile | Where-Object { $_.Trim() })
$used = @($marker)
foreach ($n in $names) {
    $a = $rel.assets | Where-Object { $_.name -eq $n -and $_.state -eq 'uploaded' } | Select-Object -First 1
    if (-not $a) { throw "Anhang $n fehlt im Entwurf «$Tag»" }
    $used += $a
    if ($n -like '*.zip') {
        $zip = Join-Path $env:RUNNER_TEMP $n
        Get-Asset $a $zip
        Expand-Archive -LiteralPath $zip -DestinationPath $Dest -Force
        Remove-Item -LiteralPath $zip -Force
    } else {
        Get-Asset $a (Join-Path $Dest ($n -replace '^.*?--', ''))
    }
}
Get-ChildItem -Recurse -File $Dest | ForEach-Object {
    $sig = Get-AuthenticodeSignature -LiteralPath $_.FullName
    Write-Host "  $($_.FullName.Substring((Resolve-Path $Dest).Path.Length + 1)): $($sig.Status) $($sig.SignerCertificate.Subject)"
}
foreach ($a in $used) {
    try { Invoke-RestMethod -Method Delete -Headers $h -Uri "$api/releases/assets/$($a.id)" | Out-Null }
    catch { Write-Host "Anhang $($a.name) nicht gelöscht: $($_.Exception.Message)" }
}
