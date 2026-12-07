#!/bin/bash
# Baut die .rpm-Pakete von TANGENTA in Containern (Podman oder Docker) und prüft jedes durch
# eine Installation in einem zweiten, frischen Container.
#
#   packaging/linux/package-rpm.sh [ziel ...]     Vorgabe: alle
#   ziele: fedora43 el9 el10 tumbleweed leap16
#
# Ergebnis: build/packages/tangenta-<version>-1.<dist>.x86_64.rpm (dist: fc43, el9, el10, suse.tw, suse.lp160)
# und einmal für alle Ziele (ROKA 04.12.2026)
#   tangenta-templates-<version>-1.noarch.rpm   Vorlagen nach /usr/share/tangenta/vorlagen
#   tangenta-fonts-<version>-1.noarch.rpm       Schriften nach /usr/share/fonts/tangenta
#   tangenta-models-<version>-1.noarch.rpm      KI-Modelle nach /usr/share/tangenta/models
# tangenta empfiehlt die drei (Recommends): dnf und zypper holen sie mit, ausser mit
# --setopt=install_weak_deps=False bzw. --no-recommends. el9/el10 gelten auch für Rocky Linux und RHEL.
# AlmaLinux 10 läuft hier als x86-64-v2-Ausgabe (das normale Abbild braucht eine CPU mit x86-64-v3);
# das Paket ist x86_64 und läuft auf beiden.
# Schriften und Modelle liegen nicht im Repo: TANGENTA_EXTRAS wie bei package-linux.sh.
set -euo pipefail

SRC=$(cd "$(dirname "$0")/../.." && pwd)
OUT="$SRC/build/packages"
CACHE=${TANGENTA_CACHE:-$HOME/.cache/tangenta-pkg}
ENGINE=$(command -v podman || command -v docker || true)
[ -n "$ENGINE" ] || { echo "Podman oder Docker fehlt (sudo apt install podman)"; exit 1; }
EXTRAS=${TANGENTA_EXTRAS:-$SRC/build/extras}
[ -f "$EXTRAS/models/adain-encoder.onnx" ] && [ -f "$EXTRAS/fonts/fonts-index.json" ] \
    || { echo "Fehlt: $EXTRAS/models bzw. $EXTRAS/fonts (siehe package-linux.sh)"; exit 1; }
VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' "$SRC/CMakeLists.txt")
mkdir -p "$OUT" "$CACHE"

# Abbild (mit Plattform) und dist-Kennung je Ziel
image() {
    case "$1" in
        fedora43) echo docker.io/library/fedora:43 ;;
        el9) echo docker.io/library/almalinux:9 ;;
        el10) echo "--platform=linux/amd64/v2 quay.io/almalinuxorg/almalinux:10" ;;
        tumbleweed) echo docker.io/opensuse/tumbleweed ;;
        leap16) echo registry.opensuse.org/opensuse/leap:16.0 ;;
        *) echo "Unbekanntes Ziel: $1" >&2; exit 1 ;;
    esac
}
dist() {
    case "$1" in
        tumbleweed) echo suse.tw ;;
        leap16) echo suse.lp160 ;;
        fedora43) echo fc43 ;;
        *) echo "$1" ;;
    esac
}

TARGETS=("$@")
[ ${#TARGETS[@]} -gt 0 ] || TARGETS=(fedora43 el9 el10 tumbleweed leap16)
for t in "${TARGETS[@]}"; do
    read -r -a img <<< "$(image "$t")"
    echo "##### $t (${img[*]})"
    "$ENGINE" run --rm -v "$SRC:/src:ro" -v "$EXTRAS:/extras:ro" -v "$CACHE:/cache" -v "$OUT:/out" "${img[@]}" \
        bash /src/packaging/linux/build-rpm.sh "$t" 2>&1 | tee "$OUT/build-$t.log"
    rpm="tangenta-$VERSION-1.$(dist "$t").x86_64.rpm"
    [ -f "$OUT/$rpm" ] || { echo "Fehlt: $OUT/$rpm"; exit 1; }
    case "$t" in
        tumbleweed|leap16)
            install="zypper -n -q --no-gpg-checks install --allow-unsigned-rpm"
            remove="zypper -n -q remove"
            ;;
        *)
            install="dnf -y -q install"
            remove="dnf -y -q remove"
            ;;
    esac
    echo "##### Probeinstallation $rpm"
    "$ENGINE" run --rm -v "$OUT:/out:ro" "${img[@]}" bash -c "
        set -e
        $install /out/$rpm /out/tangenta-templates-$VERSION-1.noarch.rpm \
            /out/tangenta-fonts-$VERSION-1.noarch.rpm /out/tangenta-models-$VERSION-1.noarch.rpm >/dev/null
        command -v find >/dev/null || $install findutils >/dev/null
        rpm -q tangenta tangenta-templates tangenta-fonts tangenta-models
        test -x /usr/bin/tangenta
        test -d /etc/tangenta
        if [ -e /etc/tangenta/tangenta.ini ]; then echo '/etc/tangenta/tangenta.ini darf nicht im Paket sein'; exit 1; fi
        test -f /usr/share/tangenta/models/adain-encoder.onnx
        test -f /usr/share/tangenta/models/BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx
        echo \"Modelle: \$(ls /usr/share/tangenta/models | wc -l)\"
        echo \"Vorlagen: \$(find /usr/share/tangenta/vorlagen -name '*.vte' | wc -l)\"
        echo \"Schriften: \$(fc-list | grep -c /usr/share/fonts/tangenta/)\"
        fc-list | grep -q 'Alfa Slab One'
        if ldd /opt/tangenta/bin/tangenta | grep 'not found'; then exit 1; fi
        for p in /opt/tangenta/plugins/*/*.so /opt/tangenta/lib/*.so*; do
            if ldd \$p | grep 'not found'; then echo \"  in \$p\"; exit 1; fi
        done
        echo 'ldd: alles gefunden'
        rc=0; QT_QPA_PLATFORM=offscreen timeout 8 tangenta || rc=\$?
        [ \$rc = 124 ] && echo 'Startprobe: läuft (nach 8 s beendet)' || { echo \"Startprobe: Ende mit Code \$rc\"; exit 1; }
        $remove tangenta-fonts >/dev/null
        if fc-list | grep -q /usr/share/fonts/tangenta/; then echo 'Schriften nach Entfernen noch da'; exit 1; fi
        if [ -d /usr/share/fonts/tangenta ]; then echo 'Ordner /usr/share/fonts/tangenta nach Entfernen noch da'; exit 1; fi
        echo 'tangenta-fonts entfernt: Schriften weg'
        rpm -q tangenta >/dev/null
    " 2>&1 | tee "$OUT/install-$t.log"
done
ls -l "$OUT"/*.rpm
