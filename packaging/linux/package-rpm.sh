#!/bin/bash
# Baut die .rpm-Pakete von TANGENTA in Containern (Podman oder Docker) und prüft jedes durch
# eine Installation in einem zweiten, frischen Container.
#
#   packaging/linux/package-rpm.sh [ziel ...]             Vorgabe: alle, nacheinander
#   packaging/linux/package-rpm.sh --extras [ziel]        nur die noarch-Zusatzpakete (im Bau-Abbild von ziel)
#   packaging/linux/package-rpm.sh --build ziel ...       nur Programmpaket bauen und testen
#   packaging/linux/package-rpm.sh --trial ziel ...       nur Probeinstallation
#   ziele: fedora43 el9 el10 tumbleweed leap16
# Alle Linux-Pakete parallel: package-all.sh.
#
# Ergebnis: build/packages/tangenta-<version>-1.<dist>.x86_64.rpm (dist: fc43, el9, el10, suse.tw, suse.lp160)
# und einmal für alle Ziele (ROKA 04.12.2026)
#   tangenta-templates-<sprache>-<version>-1.noarch.rpm   Vorlagen nach /usr/share/tangenta/vorlagen/<sprache>,
#                                                         sprache = de, en, fr, it (ROKA 07.12.2026)
#   tangenta-fonts-<version>-1.noarch.rpm       Schriften nach /usr/share/fonts/tangenta
#   tangenta-models-<version>-1.noarch.rpm      KI-Modelle nach /usr/share/tangenta/models
# tangenta empfiehlt Schriften, Modelle und eine Vorlagen-Sprache (Recommends): dnf und zypper holen sie mit, ausser
# mit --setopt=install_weak_deps=False bzw. --no-recommends. Die Sprache wählt dnf nach den installierten
# langpacks-<sprache>, zypper nach den Systemsprachen und dazu en (Supplements, build-rpm.sh); ohne
# passendes Langpack wählt dnf selbst (im Test de).
# el9/el10 gelten auch für Rocky Linux und RHEL.
# AlmaLinux 10 läuft hier als x86-64-v2-Ausgabe (das normale Abbild braucht eine CPU mit x86-64-v3);
# das Paket ist x86_64 und läuft auf beiden.
# Schriften und Modelle liegen nicht im Repo: TANGENTA_EXTRAS wie in common.sh beschrieben.
set -euo pipefail
source "$(dirname "$0")/common.sh"

dist() {
    case "$1" in
        tumbleweed) echo suse.tw ;;
        leap16) echo suse.lp160 ;;
        fedora43) echo fc43 ;;
        *) echo "$1" ;;
    esac
}

# Noarch-Zusatzpakete, soweit sie fehlen
extras() {
    local t=${1:-fedora43} builder
    builder=$(ensure_builder "$t")
    echo "##### Zusatzpakete (noarch, $builder)"
    run_builder "$builder" build-rpm.sh --extras "$t" 2>&1 | tee "$OUT/build-extras-rpm.log"
    for p in $EXTRA_PACKAGES; do
        [ -f "$OUT/$p-$VERSION-1.noarch.rpm" ] || { echo "Fehlt: $p-$VERSION-1.noarch.rpm"; return 1; }
    done
}

build() {
    local t=$1 builder rpm
    builder=$(ensure_builder "$t")
    echo "##### $t ($builder)"
    run_builder "$builder" build-rpm.sh "$t" 2>&1 | tee "$OUT/build-$t.log"
    rpm="tangenta-$VERSION-1.$(dist "$t").x86_64.rpm"
    [ -f "$OUT/$rpm" ] || { echo "Fehlt: $OUT/$rpm"; return 1; }
}

trial() {
    local t=$1 img rpm install remove extras p TPLCHECK
    read -r -a img <<< "$(base_image "$t")"
    rpm="tangenta-$VERSION-1.$(dist "$t").x86_64.rpm"
    extras=$(for p in $EXTRA_PACKAGES; do printf ' /out/%s-%s-1.noarch.rpm' "$p" "$VERSION"; done)
    TPLCHECK=$(template_check)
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
        $PRIO10
        $install /out/$rpm $extras >/dev/null
        command -v find >/dev/null || $install findutils >/dev/null
        rpm -q tangenta $EXTRA_PACKAGES
        test -x /usr/bin/tangenta
        test -d /etc/tangenta
        if [ -e /etc/tangenta/tangenta.ini ]; then echo '/etc/tangenta/tangenta.ini darf nicht im Paket sein'; exit 1; fi
        test -f /usr/share/tangenta/models/adain-encoder.onnx
        test -f /usr/share/tangenta/models/BiRefNet-general-bb_swin_v1_tiny-epoch_232.onnx
        echo \"Modelle: \$(ls /usr/share/tangenta/models | wc -l)\"
        $TPLCHECK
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
}

case "${1:-}" in
    --extras) shift; extras "$@"; exit ;;
    --build) shift; for t in "$@"; do build "$t"; done; exit ;;
    --trial) shift; for t in "$@"; do trial "$t"; done; exit ;;
esac
TARGETS=("$@")
[ ${#TARGETS[@]} -gt 0 ] || TARGETS=("${RPM_TARGETS[@]}")
extras "${TARGETS[0]}"
for t in "${TARGETS[@]}"; do
    build "$t"
    trial "$t"
done
ls -l "$OUT"/*.rpm
