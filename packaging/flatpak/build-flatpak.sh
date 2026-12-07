#!/bin/bash
# Baut TANGENTA als Flatpak und legt zwei Installationspakete ab (ROKA 04.12.2026):
#   build/packages/TANGENTA-<version>-x86_64.flatpak          Programm, Vorlagen, Schriften, Stiltransfer
#   build/packages/TANGENTA-<version>-x86_64-models.flatpak   dasselbe mit allen KI-Modellen (ohne Internet)
# Beide haben dieselbe App-Kennung; installiert wird das eine oder das andere. Ohne Modelle lädt TANGENTA
# sie bei Bedarf selbst.
#
#   packaging/flatpak/build-flatpak.sh [ohne|mit|beide]     Vorgabe: beide
#
# Voraussetzungen: flatpak und flatpak-builder (sudo apt install flatpak flatpak-builder) und build/extras
# (TANGENTA_EXTRAS) mit fonts/ (tools/fonts/fetch_fonts.py) und models/ (*.onnx, siehe packaging/linux).
# Die KDE-Laufzeit kommt von Flathub; beim Installieren des Pakets holt flatpak sie selbst:
#   flatpak install --user TANGENTA-<version>-x86_64.flatpak
set -euo pipefail
SRC=$(cd "$(dirname "$0")/../.." && pwd)
APP=ch.tangenta.Tangenta
VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' "$SRC/CMakeLists.txt")
WORK=${TANGENTA_FLATPAK_WORK:-$HOME/.cache/tangenta-flatpak}
OUT="$SRC/build/packages"
EXTRAS=${TANGENTA_EXTRAS:-$SRC/build/extras}
VARIANTS=${1:-beide}
mkdir -p "$WORK" "$OUT"
[ -f "$EXTRAS/fonts/fonts-index.json" ] && [ -f "$EXTRAS/models/adain-encoder.onnx" ] \
    || { echo "Fehlt: $EXTRAS/fonts bzw. $EXTRAS/models"; exit 1; }
# Das Manifest erwartet die Zusätze unter build/extras
if [ "$(cd "$EXTRAS" && pwd)" != "$SRC/build/extras" ]; then
    mkdir -p "$SRC/build"
    rm -rf "$SRC/build/extras"
    ln -s "$(cd "$EXTRAS" && pwd)" "$SRC/build/extras"
fi

flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
flatpak install --user -y --noninteractive flathub org.kde.Platform//6.10 org.kde.Sdk//6.10

build() { # build <0|1> <dateiname>
    local manifest="$SRC/packaging/flatpak/.$APP-build.yml"
    sed "s/WITH_MODELS: '0'/WITH_MODELS: '$1'/" "$SRC/packaging/flatpak/$APP.yml" > "$manifest"
    flatpak-builder --user --force-clean --disable-rofiles-fuse \
        --state-dir="$WORK/state" --repo="$WORK/repo" \
        "$WORK/app" "$manifest"
    rm -f "$manifest"
    flatpak build-bundle --runtime-repo=https://dl.flathub.org/repo/flathub.flatpakrepo \
        "$WORK/repo" "$OUT/$2" "$APP"
    ls -l "$OUT/$2"
}
case "$VARIANTS" in
    ohne) build 0 "TANGENTA-$VERSION-x86_64.flatpak" ;;
    mit) build 1 "TANGENTA-$VERSION-x86_64-models.flatpak" ;;
    beide)
        build 0 "TANGENTA-$VERSION-x86_64.flatpak"
        build 1 "TANGENTA-$VERSION-x86_64-models.flatpak"
        ;;
    *) echo "Unbekannt: $VARIANTS (ohne, mit, beide)"; exit 1 ;;
esac
