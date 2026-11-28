#!/bin/bash
# Macht aus dem gebauten TANGENTA.app ein eigenständiges Programmpaket und ein Disk-Image.
#
#   packaging/macos/package-macos.sh <build-ordner> <qt-ordner>
#
# Ohne MACOS_SIGN_IDENTITY wird ad hoc signiert (startet nach Rechtsklick > Öffnen); mit einer
# «Developer ID Application»-Identität im Schlüsselbund wird mit Hardened Runtime signiert.
# Ergebnis: <build-ordner>/TANGENTA-<version>-macos.dmg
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
hdiutil create -volname "TANGENTA $VERSION" -srcfolder "$STAGE" -fs HFS+ -format UDZO "$DMG"
rm -rf "$STAGE"
echo "$DMG"
