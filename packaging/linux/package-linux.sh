#!/bin/bash
# Baut die .deb-Pakete von TANGENTA in Containern (Podman oder Docker) und prüft jedes durch
# eine Installation in einem zweiten, frischen Container.
#
#   packaging/linux/package-linux.sh [ziel ...]           Vorgabe: alle, nacheinander
#   packaging/linux/package-linux.sh --extras [ziel]      nur die _all-Zusatzpakete (im Bau-Abbild von ziel)
#   packaging/linux/package-linux.sh --build ziel ...     nur Programmpaket bauen und testen
#   packaging/linux/package-linux.sh --trial ziel ...     nur Probeinstallation
#   ziele: debian12 debian13 ubuntu24.04 ubuntu26.04
# Alle Linux-Pakete parallel: package-all.sh.
#
# Ergebnis: build/packages/tangenta_<version>-1~<ziel>_amd64.deb und einmal für alle Ziele (ROKA 04.12.2026)
#   tangenta-templates-<sprache>_<version>-1_all.deb   Vorlagen nach /usr/share/tangenta/vorlagen/<sprache>,
#                                                      sprache = de, en, fr, it (ROKA 07.12.2026)
#   tangenta-templates_<version>-1_all.deb   leeres Übergangspaket für Updates von 0.94 (zieht -de nach)
#   tangenta-fonts_<version>-1_all.deb    Schriften nach /usr/share/fonts/truetype/tangenta
#   tangenta-models_<version>-1_all.deb   KI-Modelle nach /usr/share/tangenta/models
# tangenta empfiehlt Schriften, Modelle und eine Vorlagen-Sprache (en, wenn keine andere installiert oder genannt
# ist): apt install tangenta holt sie, mit --no-install-recommends nur das Programm.
# Schriften und Modelle liegen nicht im Repo: TANGENTA_EXTRAS wie in common.sh beschrieben.
set -euo pipefail
source "$(dirname "$0")/common.sh"

# _all-Zusatzpakete, soweit sie fehlen
extras() {
    local t=${1:-debian12} builder
    builder=$(ensure_builder "$t")
    echo "##### Zusatzpakete (_all, $builder)"
    run_builder "$builder" build-deb.sh --extras "$t" 2>&1 | tee "$OUT/build-extras-deb.log"
    for p in tangenta-templates $EXTRA_PACKAGES; do
        [ -f "$OUT/${p}_${VERSION}-1_all.deb" ] || { echo "Fehlt: ${p}_${VERSION}-1_all.deb"; return 1; }
    done
}

build() {
    local t=$1 builder
    builder=$(ensure_builder "$t")
    echo "##### $t ($builder)"
    run_builder "$builder" build-deb.sh "$t" 2>&1 | tee "$OUT/build-$t.log"
    [ -f "$OUT/tangenta_${VERSION}-1~${t}_amd64.deb" ] || { echo "Fehlt: $OUT/tangenta_${VERSION}-1~${t}_amd64.deb"; return 1; }
}

trial() {
    local t=$1 img deb extras p TPLCHECK
    img=$(base_image "$t")
    deb="tangenta_${VERSION}-1~${t}_amd64.deb"
    extras=$(for p in $EXTRA_PACKAGES; do printf ' /out/%s_%s-1_all.deb' "$p" "$VERSION"; done)
    TPLCHECK=$(template_check)
    echo "##### Probeinstallation $deb"
    "$ENGINE" run --rm -v "$OUT:/out:ro" "$img" bash -c "
        set -e
        $PRIO10
        export DEBIAN_FRONTEND=noninteractive
        apt-get update -q >/dev/null
        apt-get install -y -q /out/$deb $extras >/dev/null
        test -x /usr/bin/tangenta
        test -d /etc/tangenta && test ! -e /etc/tangenta/tangenta.ini
        test -f /usr/share/tangenta/models/adain-encoder.onnx
        test -f /usr/share/tangenta/models/BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx
        $TPLCHECK
        echo \"Schriften: \$(fc-list | grep -c /usr/share/fonts/truetype/tangenta/)\"
        fc-list | grep -q 'Alfa Slab One'
        apt-get remove -y -q tangenta-fonts >/dev/null
        if fc-list | grep -q /usr/share/fonts/truetype/tangenta/; then echo 'Schriften nach Entfernen noch da'; exit 1; fi
        echo 'tangenta-fonts entfernt: Schriften weg'
        ! ldd /opt/tangenta/bin/tangenta | grep 'not found'
        for p in /opt/tangenta/plugins/platforms/*.so; do ! ldd \$p | grep 'not found'; done
        rc=0; QT_QPA_PLATFORM=offscreen timeout 8 tangenta || rc=\$?
        [ \$rc = 124 ] && echo 'Startprobe: läuft (nach 8 s beendet)' || { echo \"Startprobe: Ende mit Code \$rc\"; exit 1; }
    " 2>&1 | tee "$OUT/install-$t.log"
}

case "${1:-}" in
    --extras) shift; extras "$@"; exit ;;
    --build) shift; for t in "$@"; do build "$t"; done; exit ;;
    --trial) shift; for t in "$@"; do trial "$t"; done; exit ;;
esac
TARGETS=("$@")
[ ${#TARGETS[@]} -gt 0 ] || TARGETS=("${DEB_TARGETS[@]}")
extras "${TARGETS[0]}"
for t in "${TARGETS[@]}"; do
    build "$t"
    trial "$t"
done
ls -l "$OUT"/*.deb
