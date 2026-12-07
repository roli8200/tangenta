#!/bin/bash
# Baut die .deb-Pakete von TANGENTA in Containern (Podman oder Docker) und prüft jedes durch
# eine Installation in einem zweiten, frischen Container.
#
#   packaging/linux/package-linux.sh [ziel ...]     Vorgabe: alle
#   ziele: debian12 debian13 ubuntu24.04 ubuntu26.04
#
# Ergebnis: build/packages/tangenta_<version>-1~<ziel>_amd64.deb und einmal für alle Ziele (ROKA 04.12.2026)
#   tangenta-templates_<version>-1_all.deb     Vorlagen nach /usr/share/tangenta/vorlagen
#   tangenta-fonts_<version>-1_all.deb    Schriften nach /usr/share/fonts/truetype/tangenta
#   tangenta-models_<version>-1_all.deb   KI-Modelle nach /usr/share/tangenta/models
# tangenta empfiehlt die drei: apt install tangenta holt sie, mit --no-install-recommends nur das Programm.
# Schriften und Modelle liegen nicht im Repo: TANGENTA_EXTRAS (Vorgabe build/extras) mit
#   fonts/   Inhalt von build/fonts-cache (tools/fonts/fetch_fonts.py, mit fonts-index.json)
#   models/  *.onnx aus dem Modell-Cache (deps/tangenta-models; AdaIN gehört ins Programmpaket)
set -euo pipefail

SRC=$(cd "$(dirname "$0")/../.." && pwd)
OUT="$SRC/build/packages"
CACHE=${TANGENTA_CACHE:-$HOME/.cache/tangenta-pkg}
ENGINE=$(command -v podman || command -v docker || true)
[ -n "$ENGINE" ] || { echo "Podman oder Docker fehlt (sudo apt install podman)"; exit 1; }
EXTRAS=${TANGENTA_EXTRAS:-$SRC/build/extras}
[ -f "$EXTRAS/models/adain-encoder.onnx" ] && [ -f "$EXTRAS/fonts/fonts-index.json" ] \
    || { echo "Fehlt: $EXTRAS/models bzw. $EXTRAS/fonts (siehe Kopf)"; exit 1; }
mkdir -p "$OUT" "$CACHE"

image() {
    case "$1" in
        debian12) echo docker.io/library/debian:12 ;;
        debian13) echo docker.io/library/debian:13 ;;
        ubuntu24.04) echo docker.io/library/ubuntu:24.04 ;;
        ubuntu26.04) echo docker.io/library/ubuntu:26.04 ;;
        *) echo "Unbekanntes Ziel: $1" >&2; exit 1 ;;
    esac
}

TARGETS=("$@")
[ ${#TARGETS[@]} -gt 0 ] || TARGETS=(debian12 debian13 ubuntu24.04 ubuntu26.04)
for t in "${TARGETS[@]}"; do
    img=$(image "$t")
    echo "##### $t ($img)"
    "$ENGINE" run --rm -v "$SRC:/src:ro" -v "$EXTRAS:/extras:ro" -v "$CACHE:/cache" -v "$OUT:/out" "$img" \
        bash /src/packaging/linux/build-deb.sh "$t" 2>&1 | tee "$OUT/build-$t.log"
    deb=$(ls -t "$OUT"/tangenta_*~"${t}"_amd64.deb | head -1)
    echo "##### Probeinstallation $(basename "$deb")"
    "$ENGINE" run --rm -v "$OUT:/out:ro" "$img" bash -c "
        set -e
        export DEBIAN_FRONTEND=noninteractive
        apt-get update -q >/dev/null
        apt-get install -y -q /out/$(basename "$deb") /out/tangenta-templates_*_all.deb \
            /out/tangenta-fonts_*_all.deb /out/tangenta-models_*_all.deb >/dev/null
        test -x /usr/bin/tangenta
        test -d /etc/tangenta && test ! -e /etc/tangenta/tangenta.ini
        test -f /usr/share/tangenta/models/adain-encoder.onnx
        test -f /usr/share/tangenta/models/BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx
        echo \"Vorlagen: \$(find /usr/share/tangenta/vorlagen -name '*.vte' | wc -l)\"
        echo \"Schriften: \$(fc-list | grep -c /usr/share/fonts/truetype/tangenta/)\"
        fc-list | grep -q 'Alfa Slab One'
        apt-get remove -y -q tangenta-fonts >/dev/null
        if fc-list | grep -q /usr/share/fonts/truetype/tangenta/; then echo 'Schriften nach Entfernen noch da'; exit 1; fi
        ! ldd /opt/tangenta/bin/tangenta | grep 'not found'
        for p in /opt/tangenta/plugins/platforms/*.so; do ! ldd \$p | grep 'not found'; done
        rc=0; QT_QPA_PLATFORM=offscreen timeout 8 tangenta || rc=\$?
        [ \$rc = 124 ] && echo 'Startprobe: läuft (nach 8 s beendet)' || { echo \"Startprobe: Ende mit Code \$rc\"; exit 1; }
    " 2>&1 | tee "$OUT/install-$t.log"
done
ls -l "$OUT"/*.deb
