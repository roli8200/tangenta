#!/bin/bash
# Alle Linux-Pakete von TANGENTA bauen und prüfen: 4 .deb- und 5 .rpm-Ziele, mehrere gleichzeitig.
#
#   packaging/linux/package-all.sh [ziel ...]      Vorgabe: alle neun
#
# Ablauf (Einzelheiten in BUILD.md, 5.4):
#   1. Im Hintergrund: Bau-Abbilder sicherstellen (common.sh), und die Zusatzpakete einmal je Version,
#      noarch-rpm (package-rpm.sh --extras) und _all-deb (package-linux.sh --extras); sie werden nur
#      gebaut, wenn sie in build/packages fehlen.
#   2. Je Ziel: bauen und alle Tests im Bau-Abbild (package-*.sh --build), danach Probeinstallation im
#      frischen Grundabbild (package-*.sh --trial), sobald die Zusatzpakete da sind.
#      Ein neues Ziel beginnt, solange weniger als TANGENTA_COMPILING Ziele übersetzen (oder der Rechner
#      halb leer ist) und weniger als TANGENTA_PARALLEL Ziele laufen. So testen und installieren die
#      ersten Ziele, während die nächsten übersetzen; mit vollem ccache laufen fast alle gleichzeitig.
#   3. Übersicht: jedes Protokoll muss «100% tests passed», «Startprobe: läuft»,
#      «Vorlagen: alle Sprachen vollständig» und «tangenta-fonts entfernt: Schriften weg» enthalten.
#
# Einstellungen (Umgebungsvariablen):
#   TANGENTA_PARALLEL      Ziele gleichzeitig (Vorgabe 9)
#   TANGENTA_COMPILING     davon höchstens so viele beim Übersetzen (Vorgabe 3)
#   TANGENTA_SLOTS         Compiler-Aufrufe aller Ziele zusammen (Vorgabe: Anzahl Kerne, compile-slot.py)
#   TANGENTA_JOBS          Compiler-Aufrufe je Ziel (ninja -j, Vorgabe: Anzahl Kerne)
#   TANGENTA_TEST_JOBS     Testprogramme gleichzeitig je Ziel (Vorgabe 1, allein 4)
#   TANGENTA_TEST_SLOTS    Ziele, die gleichzeitig testen (Vorgabe 2)
#   TANGENTA_ZSTD_THREADS  Threads der rpm-Kompression je Ziel (Vorgabe 4)
#   TANGENTA_TMPFS         1 (Vorgabe): /build und /tmp der Bau-Container im Arbeitsspeicher
#   CCACHE_MAXSIZE         Grösse des ccache je Ziel (Vorgabe 1G); TANGENTA_CCACHE=0 schaltet ihn ab
#   TANGENTA_EXTRAS, TANGENTA_CACHE, TANGENTA_BUILDER_MAX_DAYS wie in common.sh
# Protokolle in build/packages: build-<ziel>.log, install-<ziel>.log, image-<ziel>.log,
# build-extras-{rpm,deb}.log und die Übersicht package-all.log.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)

CORES=$(nproc)
PARALLEL=${TANGENTA_PARALLEL:-9}
COMPILING=${TANGENTA_COMPILING:-3}
export TANGENTA_TMPFS=${TANGENTA_TMPFS:-1}
# Alle Container zusammen höchstens TANGENTA_SLOTS Compiler gleichzeitig; jeder darf so viele
# starten, wie gerade frei sind
export TANGENTA_SLOTS=${TANGENTA_SLOTS:-$CORES}
export TANGENTA_JOBS=${TANGENTA_JOBS:-$CORES}
# Tests wie früher in den zwei Strängen: je Ziel ein Testprogramm nach dem anderen, höchstens zwei
# Ziele testen gleichzeitig, und die Tests haben Vorrang (Übersetzen mit Priorität 19, Packen und
# Probeinstallation mit 10, prio.py). Grund: tst_tools und tst_render rechnen mit allen Kernen, und
# zwei Tests haben Zeitgrenzen, die VEK_NO_TIMING nicht abschaltet (tst_release: ein Griff folgt der
# Maus in 120 ms; tst_core: SuperTrace eines Fotos unter 5 s). Mit «ctest -j4» neben dem Übersetzen
# anderer Ziele schlugen diese fehl (132 ms, 146 ms, 5,9 s, 7,6 s), auch wenn nur ein Ziel testete.
# Allein (package-linux.sh, package-rpm.sh) laufen die vier Testprogramme parallel.
export TANGENTA_TEST_JOBS=${TANGENTA_TEST_JOBS:-1}
export TANGENTA_TEST_SLOTS=${TANGENTA_TEST_SLOTS:-2}
export TANGENTA_ZSTD_THREADS=${TANGENTA_ZSTD_THREADS:-4}
# erst jetzt: common.sh richtet sich nach TANGENTA_SLOTS (Prioritäten)
source "$HERE/common.sh"

# Reihenfolge: rpm und deb abwechselnd, damit beide Zusatzpaket-Sätze früh gebraucht werden
ORDER=(fedora43 debian12 el9 ubuntu24.04 el10 debian13 tumbleweed ubuntu26.04 leap16)
TARGETS=("$@")
[ ${#TARGETS[@]} -gt 0 ] || TARGETS=("${ORDER[@]}")
family() {
    case "$1" in
        debian*|ubuntu*) echo deb ;;
        fedora43|el9|el10|tumbleweed|leap16) echo rpm ;;
        *) echo "Unbekanntes Ziel: $1" >&2; return 1 ;;
    esac
}
script() { [ "$1" = deb ] && echo "$HERE/package-linux.sh" || echo "$HERE/package-rpm.sh"; }
for t in "${TARGETS[@]}"; do family "$t" >/dev/null; done

SUMMARY="$OUT/package-all.log"
STATE=$(mktemp -d)
trap 'rm -rf "$STATE"' EXIT
say() { echo "$(date +%T) $*" | tee -a "$SUMMARY"; }
elapsed() { local s=$(( $(date +%s) - $1 )); printf '%d:%02d' $(( s / 60 )) $(( s % 60 )); }

# Platz: während des ganzen Laufs sollen 8 GB frei bleiben. Dazu kommen etwa 2 GB Pakete, 1 GB je
# Bau-Abbild, das neu angelegt werden muss, beim Anlegen kurz 2 GB mehr (commit, Container), und der
# ccache (etwa 30 MB je Ziel). Abbilder und ccache liegen unter $HOME, die Pakete unter $OUT.
free_gb() { df -BG --output=avail "$1" | tail -1 | tr -dc 0-9; }
need=$(( 8 + 2 ))
missing=0
for t in "${TARGETS[@]}"; do builder_current "$t" >/dev/null || missing=$(( missing + 1 )); done
[ "$missing" = 0 ] || need=$(( need + missing + 2 ))
if [ "$(free_gb "$HOME")" -lt "$need" ] || [ "$(free_gb "$OUT")" -lt "$need" ]; then
    echo "Zu wenig Platz: frei $(free_gb "$HOME") GB, nötig $need GB (8 GB sollen frei bleiben)"; exit 1
fi

: > "$SUMMARY"
for t in "${TARGETS[@]}"; do rm -f "$OUT/build-$t.log" "$OUT/install-$t.log"; done
T0=$(date +%s)
say "TANGENTA $VERSION: ${TARGETS[*]}"
say "bis $PARALLEL Ziele gleichzeitig, davon $COMPILING beim Übersetzen und $TANGENTA_TEST_SLOTS beim Testen; zusammen $TANGENTA_SLOTS Compiler"

# 1a. Bau-Abbilder im Hintergrund, vier gleichzeitig (ensure_builder sperrt je Ziel; ein Ziel, das
#     früher drankommt, wartet auf sein Abbild oder legt es selbst an)
(
    for t in "${TARGETS[@]}"; do
        while [ "$(jobs -rp | wc -l)" -ge 4 ]; do sleep 1; done
        ensure_builder "$t" >/dev/null 2>&1 &
    done
    wait
) &

# 1b. Zusatzpakete im Hintergrund, je Familie im Bau-Abbild des ersten Ziels dieser Familie
declare -A FIRST=()
for t in "${TARGETS[@]}"; do f=$(family "$t"); [ -n "${FIRST[$f]:-}" ] || FIRST[$f]=$t; done
for f in "${!FIRST[@]}"; do
    (
        s=$(date +%s)
        if bash "$(script "$f")" --extras "${FIRST[$f]}" >/dev/null 2>&1; then
            touch "$STATE/extras-$f.ok"; say "Zusatzpakete $f fertig ($(elapsed "$s"))"
        else
            touch "$STATE/extras-$f.fail"; say "Zusatzpakete $f FEHLER (build-extras-$f.log)"
        fi
    ) &
done

# 2. Ziele
target_job() {
    local t=$1 f s b
    f=$(family "$t")
    s=$(date +%s)
    if ! bash "$(script "$f")" --build "$t" >/dev/null 2>&1; then
        say "$t: Bauen/Testen FEHLER (build-$t.log)"; touch "$STATE/$t.fail"; return 1
    fi
    b=$(elapsed "$s")
    while [ ! -e "$STATE/extras-$f.ok" ] && [ ! -e "$STATE/extras-$f.fail" ]; do sleep 3; done
    if [ -e "$STATE/extras-$f.fail" ]; then
        say "$t: ohne Zusatzpakete keine Probeinstallation"; touch "$STATE/$t.fail"; return 1
    fi
    s=$(date +%s)
    if ! bash "$(script "$f")" --trial "$t" >/dev/null 2>&1; then
        say "$t: Probeinstallation FEHLER (install-$t.log)"; touch "$STATE/$t.fail"; return 1
    fi
    say "$(printf '%-12s fertig: bauen+testen+packen %s, Probeinstallation %s' "$t" "$b" "$(elapsed "$s")")"
    touch "$STATE/$t.ok"
}
declare -A PID=() START=()
# Ziele, deren Job läuft, und davon die, die noch übersetzen (noch kein «=== Tests» im Protokoll)
count_running() {
    local n=0 c=0 t
    for t in "${!PID[@]}"; do
        kill -0 "${PID[$t]}" 2>/dev/null || continue
        n=$((n + 1))
        if ! grep -q '^=== Tests' "$OUT/build-$t.log" 2>/dev/null; then
            c=$((c + 1))
        elif [ -z "${COMPILED[$t]:-}" ]; then
            COMPILED[$t]=1
            say "$(printf '%-12s übersetzt nach %s' "$t" "$(elapsed "${START[$t]}")")"
        fi
    done
    RUNNING=$n COMPILING_NOW=$c
}
declare -A COMPILED=()
# Zum Schluss übersetzt jedes Ziel oft nur noch eine grosse Datei (tst_tools.cpp, einige Minuten auf
# einem Kern). Ist der Rechner darum halb leer (Last unter der Hälfte der Kerne) und hat seit zwei
# Minuten kein Ziel begonnen, darf ein weiteres anfangen, auch wenn schon TANGENTA_COMPILING übersetzen.
LAST=0
may_start() {
    count_running
    [ "$RUNNING" -lt "$PARALLEL" ] || return 1
    [ "$COMPILING_NOW" -lt "$COMPILING" ] && return 0
    [ $(( $(date +%s) - LAST )) -ge 120 ] && awk -v c="$CORES" '{ exit !($1 < c / 2) }' /proc/loadavg
}
for t in "${TARGETS[@]}"; do
    until may_start; do sleep 2; done
    say "$t: Start"
    START[$t]=$(date +%s)
    LAST=${START[$t]}
    target_job "$t" &
    PID[$t]=$!
done
while count_running; [ "$RUNNING" -gt 0 ]; do sleep 2; done
wait || true

# 3. Übersicht: dieselben Prüfungen wie in den Protokollen nachlesen
fail=0
for t in "${TARGETS[@]}"; do
    ok=1
    [ -e "$STATE/$t.ok" ] || ok=0
    grep -q '100% tests passed' "$OUT/build-$t.log" 2>/dev/null || ok=0
    grep -q 'Startprobe: läuft' "$OUT/install-$t.log" 2>/dev/null || ok=0
    grep -q 'Vorlagen: alle Sprachen vollständig' "$OUT/install-$t.log" 2>/dev/null || ok=0
    grep -q 'tangenta-fonts entfernt: Schriften weg' "$OUT/install-$t.log" 2>/dev/null || ok=0
    [ $ok = 1 ] || { say "$t: NICHT in Ordnung"; fail=1; }
done
for f in "${!FIRST[@]}"; do [ -e "$STATE/extras-$f.ok" ] || fail=1; done
say "Gesamt $(elapsed "$T0"), $([ $fail = 0 ] && echo 'alles in Ordnung' || echo FEHLER)"
ls -l "$OUT"/*.deb "$OUT"/*.rpm 2>/dev/null | tee -a "$SUMMARY"
exit $fail
