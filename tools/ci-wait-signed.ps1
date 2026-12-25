# Windows-CI, Signieren mit Certum (SimplySign): wartet, bis tools/sign-ci-run.ps1 auf dem PC mit dem Zertifikat die
# signierten Dateien als Anhang des Release-Entwurfs «ci-signing» abgelegt hat, entpackt sie nach -Dest und löscht den
# Anhang wieder. Der Entwurf wird nie veröffentlicht; er dient nur der Übergabe zwischen Runner und PC.
#
# Aufruf (pwsh, im Runner): tools/ci-wait-signed.ps1 -Name signed-binaries-<run-id>.zip -Dest build\signed-binaries
# Umgebung: GH_TOKEN (github.token mit contents: write, sonst sieht man Entwürfe nicht), GITHUB_REPOSITORY, GITHUB_RUN_ID
param([Parameter(Mandatory)][string]$Name, [Parameter(Mandatory)][string]$Dest, [int]$TimeoutMinutes = 240,
      [string]$Tag = 'ci-signing')
$ErrorActionPreference = 'Stop'
$api = "https://api.github.com/repos/$env:GITHUB_REPOSITORY"
$h = @{ Authorization = "Bearer $env:GH_TOKEN"; Accept = 'application/vnd.github+json'; 'X-GitHub-Api-Version' = '2022-11-28' }
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
$stage = if ($Name -like 'signed-binaries-*') { 'binaries' } else { 'packages' }
Write-Host "Warte auf $Name im Release-Entwurf «$Tag» (höchstens $TimeoutMinutes Minuten)."
Write-Host "Auf dem PC mit dem Zertifikat: tools\sign-ci-run.ps1 -RunId $env:GITHUB_RUN_ID (signiert beide Stufen)"
$last = Get-Date
while ($true) {
    $asset = $null
    try {
        $rels = Invoke-RestMethod -Headers $h -Uri "$api/releases?per_page=100"
        $rel = $rels | Where-Object { $_.draft -and $_.tag_name -eq $Tag } | Select-Object -First 1
        if ($rel) { $asset = $rel.assets | Where-Object { $_.name -eq $Name -and $_.state -eq 'uploaded' } | Select-Object -First 1 }
    } catch { Write-Host "GitHub-Abfrage fehlgeschlagen, neuer Versuch: $($_.Exception.Message)" }
    if ($asset) { break }
    if ((Get-Date) -gt $deadline) { throw "Keine signierten Dateien ($Name) nach $TimeoutMinutes Minuten" }
    if (((Get-Date) - $last).TotalMinutes -ge 5) { Write-Host "$(Get-Date -Format HH:mm) wartet noch auf $Name ($stage)"; $last = Get-Date }
    Start-Sleep -Seconds 20
}
$zip = Join-Path $env:RUNNER_TEMP $Name
# Anhang laden: Umleitung auf den Speicher von GitHub ohne Anmeldekopf (Invoke-WebRequest in pwsh lässt ihn dort weg)
Invoke-WebRequest -Headers @{ Authorization = "Bearer $env:GH_TOKEN"; Accept = 'application/octet-stream' } `
    -Uri "$api/releases/assets/$($asset.id)" -OutFile $zip
Write-Host ("{0}: {1:N1} MB geladen" -f $Name, ((Get-Item $zip).Length / 1MB))
New-Item -ItemType Directory -Force $Dest | Out-Null
Expand-Archive -LiteralPath $zip -DestinationPath $Dest -Force
Get-ChildItem -Recurse -File $Dest | ForEach-Object {
    $sig = Get-AuthenticodeSignature -LiteralPath $_.FullName
    Write-Host "  $($_.FullName.Substring((Resolve-Path $Dest).Path.Length + 1)): $($sig.Status) $($sig.SignerCertificate.Subject)"
}
try { Invoke-RestMethod -Method Delete -Headers $h -Uri "$api/releases/assets/$($asset.id)" | Out-Null }
catch { Write-Host "Anhang $Name nicht gelöscht: $($_.Exception.Message)" }
Remove-Item -LiteralPath $zip -Force
