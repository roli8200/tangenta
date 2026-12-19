#!/bin/bash
# Macht aus dem gebauten TANGENTA.app ein eigenständiges Programmpaket und ein Disk-Image.
#
#   packaging/macos/package-macos.sh <build-ordner> <qt-ordner>
#
# Ohne MACOS_SIGN_IDENTITY wird ad hoc signiert (startet nach Rechtsklick > Öffnen); mit einer
# «Developer ID Application»-Identität im Schlüsselbund wird mit Hardened Runtime signiert.
# Ergebnis: <build-ordner>/TANGENTA-<version>-macos.dmg (nur das Programm zum Hineinziehen) und
#           <build-ordner>/TANGENTA-<version>-macos.pkg (Installer mit Vorlagen, Schriften, KI-Modellen wählbar)
# Silent für die IT: sudo installer -pkg TANGENTA-<v>-macos.pkg -target /  (alle Teile); Auswahl per
#   installer -showChoiceChangesXML -pkg ... > choices.xml, bearbeiten, dann -applyChoiceChangesXML choices.xml
set -euo pipefail

BUILD=$(cd "$1" && pwd)
QT=$(cd "$2" && pwd)
APP="$BUILD/TANGENTA.app"
[ -d "$APP" ] || { echo "Fehlt: $APP"; exit 1; }
VERSION=$(/usr/libexec/PlistBuddy -c "Print CFBundleShortVersionString" "$APP/Contents/Info.plist")

# Qt-Bibliotheken und Plugins (Bildformate, Plattform, Druck, SVG) ins Paket
"$QT/bin/macdeployqt" "$APP" -always-overwrite

# ONNX Runtime (MIT) für «Bild freistellen» (lokal), aus dem offiziellen NuGet-Paket. Es enthält nur die
# Fassung für Apple-Chips; auf Intel-Macs meldet TANGENTA die fehlende Bibliothek wie bisher.
ORT_VERSION=1.32.0
ORT_PKG="$BUILD/microsoft.ml.onnxruntime.$ORT_VERSION.nupkg"
if ! echo "a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db  $ORT_PKG" | shasum -a 256 -c --status 2>/dev/null; then
    curl -fsSL -o "$ORT_PKG" "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/$ORT_VERSION/microsoft.ml.onnxruntime.$ORT_VERSION.nupkg"
    echo "a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db  $ORT_PKG" | shasum -a 256 -c
fi
mkdir -p "$APP/Contents/Frameworks" "$APP/Contents/Resources/licenses"
unzip -p "$ORT_PKG" runtimes/osx-arm64/native/libonnxruntime.dylib > "$APP/Contents/Frameworks/libonnxruntime.dylib"
unzip -p "$ORT_PKG" LICENSE > "$APP/Contents/Resources/licenses/ONNXRuntime-MIT.txt"
cp "$(dirname "$0")/../../third_party/tweetnacl/LICENSE" "$APP/Contents/Resources/licenses/TweetNaCl-PublicDomain.txt"
cp "$(dirname "$0")/../LICENSE-RealESRGAN.txt" "$APP/Contents/Resources/licenses/RealESRGAN-BSD-3-Clause.txt"
cp "$(dirname "$0")/../LICENSE-TablerIcons.txt" "$APP/Contents/Resources/licenses/TablerIcons-MIT.txt"
# Grafiken («Einfach» › Elemente): graphics.pack kopiert der Bau nach Resources/graphics (CMakeLists.txt), sonst hier
cp "$(dirname "$0")/../LICENSE-FluentEmoji.txt" "$APP/Contents/Resources/licenses/FluentEmoji-MIT.txt"
cp "$(dirname "$0")/../LICENSE-OpenMoji.txt" "$APP/Contents/Resources/licenses/OpenMoji-CC-BY-SA-4.0.txt"
cp "$(dirname "$0")/../LICENSE-SimpleIcons.txt" "$APP/Contents/Resources/licenses/SimpleIcons-CC0.txt"
if [ ! -f "$APP/Contents/Resources/graphics/graphics.pack" ]; then
    mkdir -p "$APP/Contents/Resources/graphics"
    cp "$(dirname "$0")/../../resources/graphics/graphics.pack" "$APP/Contents/Resources/graphics/"
fi

# Zusätze (ROKA 04.12.2026), nicht im Repo: TANGENTA_EXTRAS (Vorgabe <build-ordner>/extras) mit
#   fonts/   Inhalt von build/fonts-cache (tools/fonts/fetch_fonts.py, mit fonts-index.json)
#   models/  *.onnx (AdaIN gehört ins Programm, die übrigen in den Teil «KI-Modelle»)
EXTRAS=${TANGENTA_EXTRAS:-$BUILD/extras}
mkdir -p "$APP/Contents/Resources/models"
if [ -f "$EXTRAS/models/adain-encoder.onnx" ]; then
    cp "$EXTRAS/models/adain-encoder.onnx" "$EXTRAS/models/adain-decoder.onnx" "$APP/Contents/Resources/models/"
    cp "$(dirname "$0")/../LICENSE-AdaIN.txt" "$APP/Contents/Resources/licenses/AdaIN-MIT.txt"
else
    echo "WARNUNG: $EXTRAS/models/adain-*.onnx fehlt, Paket ohne Stiltransfer" >&2
fi

# Qt-eigene Übersetzungen (Abbrechen, Ja/Nein, Dateidialog) für die Oberflächensprachen
mkdir -p "$APP/Contents/Resources/translations"
for lang in en fr it es pt_BR zh_CN de; do
    for f in "$QT/translations/qt_$lang.qm" "$QT/translations/qtbase_$lang.qm"; do
        [ -f "$f" ] && cp "$f" "$APP/Contents/Resources/translations/"
    done
done

if [ -n "${MACOS_SIGN_IDENTITY:-}" ]; then
    codesign --force --deep --options runtime --timestamp --sign "$MACOS_SIGN_IDENTITY" "$APP"
else
    codesign --force --deep --sign - "$APP"
fi
codesign --verify --deep --strict "$APP"

# Disk-Image mit Verknüpfung auf den Programme-Ordner zum Hineinziehen
STAGE="$BUILD/dmg"
rm -rf "$STAGE"
mkdir -p "$STAGE"
cp -R "$APP" "$STAGE/"
ln -s /Applications "$STAGE/Applications"
DMG="$BUILD/TANGENTA-$VERSION-macos.dmg"
rm -f "$DMG"
# hdiutil create scheitert auf den GitHub-Runnern zufaellig mit "Resource busy" (Spotlight oder ein Volume-Dienst
# haelt das Quellvolume): bis zu 5 Versuche mit wachsender Pause, vorher ein halbfertiges Image und haengende
# Volumes wegraeumen
if [ -n "${CI:-}" ]; then sudo mdutil -a -i off >/dev/null 2>&1 || true; fi
for attempt in 1 2 3 4 5; do
    rm -f "$DMG" "$DMG.dmg"
    if hdiutil create -volname "TANGENTA $VERSION" -srcfolder "$STAGE" -fs HFS+ -format UDZO "$DMG"; then break; fi
    [ "$attempt" -lt 5 ] || { echo "hdiutil create: 5 Versuche fehlgeschlagen"; exit 1; }
    echo "hdiutil create fehlgeschlagen (Versuch $attempt), neuer Versuch in $((attempt * 10)) s"
    hdiutil info | grep -E '^/dev/disk' | awk '{print $1}' | sort -u | while read -r d; do hdiutil detach "$d" -force >/dev/null 2>&1 || true; done || true
    sleep $((attempt * 10))
done
rm -rf "$STAGE"
echo "$DMG"

# --- Installationspaket (.pkg, ROKA 04.12.2026): Programm plus wählbare Teile unter «Anpassen» ---
#   Vorlagen    -> /Library/Application Support/Tangenta/Vorlagen/<sprache> (globaler Vorlagenordner; de, en, fr, it,
#                  TANGENTA zeigt die der Oberflächensprache)
#   Schriften   -> /Library/Fonts/TANGENTA (für alle Programme)
#   KI-Modelle  -> /Library/Application Support/Tangenta/models
# Ohne MACOS_INSTALLER_IDENTITY («Developer ID Installer») unsigniert. Ergebnis: TANGENTA-<version>-macos.pkg
SRC=$(cd "$(dirname "$0")/../.." && pwd)
PKGW="$BUILD/pkg"
rm -rf "$PKGW"
mkdir -p "$PKGW/parts" "$PKGW/app"
cp -R "$APP" "$PKGW/app/"
pkgbuild --root "$PKGW/app" --install-location /Applications --identifier ch.tangenta.Tangenta \
    --version "$VERSION" "$PKGW/parts/app.pkg"
CHOICES=""
OUTLINE=""
part() { # part <kennung> <stage> <titel> <beschreibung>; PART_SCRIPTS: Ordner mit preinstall/postinstall
    if [ -n "${PART_SCRIPTS:-}" ]; then
        pkgbuild --root "$2" --install-location / --identifier "ch.tangenta.$1" --version "$VERSION" --scripts "$PART_SCRIPTS" \
            "$PKGW/parts/$1.pkg"
    else
        pkgbuild --root "$2" --install-location / --identifier "ch.tangenta.$1" --version "$VERSION" "$PKGW/parts/$1.pkg"
    fi
    CHOICES="$CHOICES
    <choice id=\"$1\" title=\"$3\" description=\"$4\" start_selected=\"true\">
        <pkg-ref id=\"ch.tangenta.$1\"/>
    </choice>
    <pkg-ref id=\"ch.tangenta.$1\">$1.pkg</pkg-ref>"
    OUTLINE="$OUTLINE<line choice=\"$1\"/>"
}
S="$PKGW/vorlagen/Library/Application Support/Tangenta/Vorlagen"
mkdir -p "$S"
(cd "$SRC/packaging/templates" && find de en fr it -name '*.vte' | while read -r f; do mkdir -p "$S/$(dirname "$f")"; cp "$f" "$S/$f"; done)
# Ein .pkg entfernt keine Dateien der Vorversion: vorher die Vorlagen löschen, die das Teilpaket zuletzt
# installiert hat (Beleg in pkgutil, bis 0.94 ohne Sprachebene); von der IT dazugelegte Dateien bleiben.
mkdir -p "$PKGW/vorlagen-scripts"
cat > "$PKGW/vorlagen-scripts/preinstall" <<'EOF'
#!/bin/sh
base="Library/Application Support/Tangenta/Vorlagen/"
pkgutil --files ch.tangenta.vorlagen 2>/dev/null | sed 's|^\./||' | sort -r | while IFS= read -r f; do
    case "$f" in
        "$base"*.vte) rm -f "/$f" ;;
        "$base"?*) [ -d "/$f" ] && rmdir "/$f" 2>/dev/null ;;
    esac
done
exit 0
EOF
chmod 755 "$PKGW/vorlagen-scripts/preinstall"
PART_SCRIPTS="$PKGW/vorlagen-scripts" part vorlagen "$PKGW/vorlagen" "Vorlagen" "Mitgelieferte Vorlagen im globalen Vorlagenordner (Deutsch, Englisch, Französisch, Italienisch)"
if [ -f "$EXTRAS/fonts/fonts-index.json" ]; then
    python3 - "$EXTRAS/fonts" "$PKGW/schriften/Library/Fonts/TANGENTA" <<'PY'
import json, os, shutil, sys
src, dst = sys.argv[1:3]
index = json.load(open(os.path.join(src, 'fonts-index.json'), encoding='utf-8'))
for f in index:
    folder, name = f['file'].split('/', 1)
    os.makedirs(os.path.join(dst, folder), exist_ok=True)
    shutil.copy(os.path.join(src, folder, name), os.path.join(dst, folder, name))
print(len(index), 'Schriftdateien')
PY
    part schriften "$PKGW/schriften" "Schriften" "Freie Schriften für Vorlagen und eigene Dokumente, für alle Programme"
else
    echo "WARNUNG: $EXTRAS/fonts fehlt, Paket ohne Schriften" >&2
fi
if ls "$EXTRAS/models/"*.onnx >/dev/null 2>&1; then
    M="$PKGW/modelle/Library/Application Support/Tangenta/models"
    mkdir -p "$M"
    for m in "$EXTRAS/models/"*.onnx; do
        case "$(basename "$m")" in adain-*) ;; *) cp "$m" "$M/" ;; esac
    done
    part modelle "$PKGW/modelle" "KI-Modelle" "Bild freistellen, Strichzeichnung, Skizze, Tiefe und Hochrechnen ohne Internet"
fi
cat > "$PKGW/distribution.xml" <<EOF
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="2">
    <title>TANGENTA $VERSION</title>
    <options customize="allow" require-scripts="false" hostArchitectures="arm64,x86_64"/>
    <domains enable_localSystem="true"/>
    <choices-outline>
        <line choice="app"/>$OUTLINE
    </choices-outline>
    <choice id="app" title="TANGENTA" description="Das Programm" enabled="false" start_selected="true">
        <pkg-ref id="ch.tangenta.Tangenta"/>
    </choice>
    <pkg-ref id="ch.tangenta.Tangenta">app.pkg</pkg-ref>$CHOICES
</installer-gui-script>
EOF
PKG="$BUILD/TANGENTA-$VERSION-macos.pkg"
rm -f "$PKG"
if [ -n "${MACOS_INSTALLER_IDENTITY:-}" ]; then
    productbuild --distribution "$PKGW/distribution.xml" --package-path "$PKGW/parts" --sign "$MACOS_INSTALLER_IDENTITY" "$PKG"
else
    productbuild --distribution "$PKGW/distribution.xml" --package-path "$PKGW/parts" "$PKG"
fi
pkgutil --check-signature "$PKG" || true
rm -rf "$PKGW"
echo "$PKG"
