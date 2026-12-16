# Code-Signing über die SignPath Foundation

TANGENTA lässt die Windows-Pakete kostenlos über die SignPath Foundation signieren (Open-Source-Programm). Das
Zertifikat lautet auf «SignPath Foundation»; dieser Name erscheint in Windows als Herausgeber. SignPath signiert nur,
was auf einem GitHub-gehosteten Runner aus dem öffentlichen Repository gebaut wurde, und jede Veröffentlichung muss
von Hand freigegeben werden.

## Ablauf (`.github/workflows/windows.yml`)

1. Bauen und testen auf `windows-latest` (Qt 6.10.3 MinGW aus aqtinstall, Fremddateien aus
   `packaging/third-party-downloads.json`, KI-Modelle aus `src/core/Matting.cpp`, AdaIN und Schriften aus dem
   Repository).
2. `tools/package-windows.ps1 -Stage Binaries` legt die fünf eigenen Programmdateien nach
   `build/packages/unsigned-binaries` (`program/tangenta.exe`, `program/tangenta-thumbs.dll`,
   `setup/tangenta-setup.exe`, `setup/tangenta-setup-helper.exe`, `setup/tangenta-msi.dll`).
3. Erste Signieranfrage, Artefakt-Konfiguration **binaries** (`artifact-configuration-binaries.xml`).
4. `tools/package-windows.ps1 -SignedBinaries build/signed-binaries` baut MSI, Setup und Offline-Setup mit den
   signierten Dateien (prüft jede Signatur).
5. Zweite Signieranfrage, Artefakt-Konfiguration **packages** (`artifact-configuration-packages.xml`): MSI und die
   beiden Setups.
6. Signaturen prüfen, Prüfsummen schreiben, Artefakt `TANGENTA-windows` hochladen.

Warum zwei Anfragen: Das Setup ist ein eigener Stub mit angehängtem Paket (MSI, Setup-Oberfläche, Hilfsprogramm),
dessen Format SignPath nicht öffnen kann. Darum werden die eigenen Dateien vor dem Einpacken signiert und die fertigen
Pakete danach. Das MSI ohne Modelle, das im Setup steckt, bleibt unsigniert; alles, was es installiert und was davon
ausgeführt wird, ist signiert. Soll auch dieses MSI signiert sein, braucht es eine dritte Anfrage zwischen MSI und
Setup (Schritt 4 aufteilen).

Fremde Programmdateien (Qt, MinGW-Laufzeit, ONNX Runtime, Ghostscript, Open Image Denoise, VC++-Laufzeit) werden
nicht signiert (SignPath: «sign your own binaries only»).

## Einschalten

Ohne die Variable `SIGNPATH_ENABLED` baut der Workflow unsigniert, wie bisher.

Repository › Settings › Secrets and variables › Actions:

| Art | Name | Wert |
|---|---|---|
| Secret | `SIGNPATH_API_TOKEN` | API-Token eines SignPath-Benutzers mit Einreichrecht (Submitter) im Projekt |
| Variable | `SIGNPATH_ENABLED` | `true` |
| Variable | `SIGNPATH_ORGANIZATION_ID` | Organisations-ID aus SignPath |
| Variable | `SIGNPATH_PROJECT_SLUG` | Projekt-Slug, Vorgabe `tangenta` |
| Variable | `SIGNPATH_RELEASE_POLICY` | Richtlinie für Tags `v*`, Vorgabe `release-signing` |
| Variable | `SIGNPATH_TEST_POLICY` | Richtlinie für `ci/**` und Handstarts, Vorgabe `test-signing` |
| Variable | `SIGNPATH_AC_BINARIES` | Slug der ersten Artefakt-Konfiguration, Vorgabe `binaries` |
| Variable | `SIGNPATH_AC_PACKAGES` | Slug der zweiten, Vorgabe `packages` |
| Variable | `TANGENTA_AI` | `cpu` (Vorgabe, nur quelloffene KI-Laufzeit) oder `directml` |

In SignPath: im Projekt den vordefinierten Trusted Build System «GitHub.com» verknüpfen, die beiden
Artefakt-Konfigurationen aus diesem Ordner mit den Slugs `binaries` und `packages` anlegen und in den
Signier-Richtlinien Freigabe (Approval) einstellen.

## Hinweise

- `windows.yml` wartet je Anfrage höchstens zwei Stunden auf die Freigabe (`wait-for-completion-timeout-in-seconds`).
- Die Metadaten-Prüfung (`product-name="TANGENTA"`, `product-version="${version}"`) setzt voraus, dass jede signierte
  Datei Versionsangaben hat: `resources/brand/tangenta.rc`, `packaging/windows/setup-versioninfo.rc` (Setup,
  Hilfsprogramm, Stub), `src/shell/tangenta-thumbs.rc`, `packaging/windows/msi-actions.rc`.
- `DirectML.dll` (Microsoft, nicht quelloffen) kommt nie ins signierte Paket (ROKA 16.12.2026): `TANGENTA_AI=gpu`
  (Vorgabe) baut die Fassung für die Grafikkarte ohne diese DLL, `cpu` die Fassung nur für den Prozessor. Setup, MSI
  (`DIRECTML=1`) und Programm laden sie bei Bedarf von nuget.org (BUILD.md, Abschnitt «DirectML»).
