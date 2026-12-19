# Gemeinsame Teile von package-linux.sh, package-rpm.sh und package-all.sh (wird mit «source» eingebunden).
#
# Bau-Abbilder: Compiler, Werkzeuge und Bibliotheken installiert build-deps.sh einmal je Ziel in ein
# eigenes Abbild localhost/tangenta-builder:<ziel>-<prüfsumme>. Die Prüfsumme umfasst build-deps.sh und
# das Grundabbild; ändert sich eins davon, oder ist das Bau-Abbild älter als TANGENTA_BUILDER_MAX_DAYS
# (Vorgabe 7 Tage, damit Fehlerbehebungen der Distribution hineinkommen), wird es neu angelegt und das
# alte gelöscht. Die Probeinstallation läuft dagegen immer im frischen Grundabbild.

SRC=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
OUT="$SRC/build/packages"
CACHE=${TANGENTA_CACHE:-$HOME/.cache/tangenta-pkg}
# TANGENTA_ENGINE erzwingt Podman oder Docker (GitHub Actions: docker)
ENGINE=${TANGENTA_ENGINE:-$(command -v podman || command -v docker || true)}
[ -n "$ENGINE" ] || { echo "Podman oder Docker fehlt (sudo apt install podman)"; exit 1; }
# Schriften und Modelle liegen nicht im Repo: TANGENTA_EXTRAS (Vorgabe build/extras) mit
#   fonts/   Inhalt von build/fonts-cache (tools/fonts/fetch_fonts.py, mit fonts-index.json)
#   models/  *.onnx aus dem Modell-Cache (deps/tangenta-models; AdaIN gehört ins Programmpaket)
EXTRAS=${TANGENTA_EXTRAS:-$SRC/build/extras}
[ -f "$EXTRAS/models/adain-encoder.onnx" ] && [ -f "$EXTRAS/fonts/fonts-index.json" ] \
    || { echo "Fehlt: $EXTRAS/models bzw. $EXTRAS/fonts (siehe common.sh)"; exit 1; }
VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' "$SRC/CMakeLists.txt")
mkdir -p "$OUT" "$CACHE"

# Unter package-all.sh (TANGENTA_SLOTS gesetzt) laufen Probeinstallation und Bau-Abbilder mit
# Priorität 10 für ihre ganze Sitzung, damit die Tests Vorrang haben (siehe prio.py)
PRIO10=':'
[ -z "${TANGENTA_SLOTS:-}" ] || PRIO10='for _ in $(seq 50); do echo 10 2>/dev/null > /proc/self/autogroup && break; [ -e /proc/self/autogroup ] || break; sleep 0.05; done'

source "$SRC/packaging/linux/templates.sh"
# Zusatzpakete, die einmal je Version gebaut werden (Namen ohne Version und Endung)
EXTRA_PACKAGES="$(for l in $TEMPLATE_LANGUAGES; do printf 'tangenta-templates-%s ' "$l"; done)tangenta-fonts tangenta-models"

# Prüfung der Vorlagen für die Probeinstallation (Befehle für die Shell im Container): je Sprache so viele
# Vorlagen wie im Quellcode, keine Ordner ohne Sprachebene (wie bis 0.94)
template_check() {
    local l n
    for l in $TEMPLATE_LANGUAGES; do
        n=$(find "$SRC/packaging/templates/$l" -name '*.vte' | wc -l)
        printf 'n=$(find /usr/share/tangenta/vorlagen/%s -name "*.vte" | wc -l); echo "Vorlagen %s: $n"; [ "$n" = %s ] || { echo "Vorlagen %s: erwartet %s"; exit 1; }\n' \
            "$l" "$l" "$n" "$l" "$n"
    done
    echo 'if ls /usr/share/tangenta/vorlagen | grep -vx -e de -e en -e fr -e it; then echo "Ordner ohne Sprache in /usr/share/tangenta/vorlagen"; exit 1; fi'
    echo 'echo "Vorlagen: alle Sprachen vollständig"'
}

DEB_TARGETS=(debian12 debian13 ubuntu24.04 ubuntu26.04)
RPM_TARGETS=(fedora43 el9 el10 tumbleweed leap16)

# Grundabbild je Ziel (mit Plattform, wo nötig)
base_image() {
    case "$1" in
        debian12) echo docker.io/library/debian:12 ;;
        debian13) echo docker.io/library/debian:13 ;;
        ubuntu24.04) echo docker.io/library/ubuntu:24.04 ;;
        ubuntu26.04) echo docker.io/library/ubuntu:26.04 ;;
        fedora43) echo docker.io/library/fedora:43 ;;
        el9) echo docker.io/library/almalinux:9 ;;
        # Das normale AlmaLinux-10-Abbild braucht eine CPU mit x86-64-v3
        el10) echo "--platform=linux/amd64/v2 quay.io/almalinuxorg/almalinux:10" ;;
        tumbleweed) echo docker.io/opensuse/tumbleweed ;;
        leap16) echo registry.opensuse.org/opensuse/leap:16.0 ;;
        *) echo "Unbekanntes Ziel: $1" >&2; return 1 ;;
    esac
}

# run_builder <abbild> <skript> [argumente]: build-deb.sh/build-rpm.sh im Bau-Abbild ausführen.
# Mit TANGENTA_TMPFS=1 (package-all.sh) liegen /build und /tmp im Arbeitsspeicher: schneller, und die
# Bauordner mehrerer gleichzeitiger Container belegen keinen Platz auf der Platte.
run_builder() {
    local image=$1 script=$2 tmpfs=()
    shift 2
    if [ "${TANGENTA_TMPFS:-0}" = 1 ]; then
        tmpfs=(--tmpfs /build:rw,exec,size=10g --tmpfs /tmp:rw,exec,mode=1777,size=6g)
    fi
    "$ENGINE" run --rm "${tmpfs[@]}" \
        -e TANGENTA_JOBS -e TANGENTA_TEST_JOBS -e TANGENTA_ZSTD_THREADS -e TANGENTA_CCACHE -e CCACHE_MAXSIZE \
        -e TANGENTA_SLOTS -e TANGENTA_TEST_SLOTS -e TANGENTA_TESTS \
        -v "$SRC:/src:ro" -v "$EXTRAS:/extras:ro" -v "$CACHE:/cache" -v "$OUT:/out" \
        "$image" bash "/src/packaging/linux/$script" "$@"
}

# builder_current <ziel>: gibt den Namen des Bau-Abbilds aus; Erfolg, wenn es schon da und nicht zu alt ist
builder_current() {
    local t=$1 img base_id hash tag created
    read -r -a img <<< "$(base_image "$t")"
    base_id=$("$ENGINE" image inspect --format '{{.Id}}' "${img[-1]}" 2>/dev/null || true)
    hash=$( { cat "$SRC/packaging/linux/build-deps.sh"; echo "$base_id"; } | sha256sum | cut -c1-12)
    tag="localhost/tangenta-builder:$t-$hash"
    echo "$tag"
    [ -n "$base_id" ] || return 1
    created=$("$ENGINE" image inspect --format '{{index .Config.Labels "tangenta.created"}}' "$tag" 2>/dev/null || true)
    [ -n "$created" ] && [ $(( $(date +%s) - created )) -lt $(( ${TANGENTA_BUILDER_MAX_DAYS:-7} * 86400 )) ]
}

# Bau-Abbild für <ziel> sicherstellen; gibt seinen Namen aus. Protokoll: $OUT/image-<ziel>.log
ensure_builder() {
    local t=$1 img tag log name
    read -r -a img <<< "$(base_image "$t")"
    log="$OUT/image-$t.log"
    mkdir -p "$CACHE/locks"
    (
        flock 9
        if ! "$ENGINE" image inspect "${img[-1]}" >/dev/null 2>&1; then
            "$ENGINE" pull -q "${img[@]}" >> "$log" 2>&1
        fi
        if tag=$(builder_current "$t"); then
            echo "$tag"
            exit 0
        fi
        name="tangenta-builder-$t-$$"
        "$ENGINE" rm -f "$name" >/dev/null 2>&1 || true
        {
            echo "##### Bau-Abbild $tag ($(date '+%F %T'))"
            "$ENGINE" run --name "$name" -v "$SRC/packaging/linux/build-deps.sh:/build-deps.sh:ro" "${img[@]}" \
                bash -c "$PRIO10; exec bash /build-deps.sh $t"
        } >> "$log" 2>&1 || { "$ENGINE" rm -f "$name" >/dev/null 2>&1; echo "Bau-Abbild $t fehlgeschlagen, siehe $log" >&2; exit 1; }
        # Immer nur ein «commit» zur gleichen Zeit: jeder legt kurz eine Kopie der Schicht (gut 1 GB)
        # unter /var/tmp an; vier gleichzeitig liessen den freien Platz um 5 GB einbrechen
        (
            flock 8
            "$ENGINE" commit --change "LABEL tangenta.created=$(date +%s)" "$name" "$tag" >> "$log" 2>&1 \
                || { echo "Bau-Abbild $t: commit fehlgeschlagen, siehe $log" >&2; exit 1; }
            "$ENGINE" rm "$name" >/dev/null
        ) 8> "$CACHE/locks/commit.lock"
        # Ältere Bau-Abbilder dieses Ziels entfernen
        { "$ENGINE" images --format '{{.Repository}}:{{.Tag}}' localhost/tangenta-builder \
            | grep "^localhost/tangenta-builder:$t-" | grep -vx "$tag" || true; } \
            | while read -r old; do "$ENGINE" rmi "$old" >> "$log" 2>&1 || true; done
        # und ein gleichnamiges, das eben ersetzt wurde (jetzt ohne Namen)
        "$ENGINE" image prune -f >> "$log" 2>&1 || true
        echo "$tag"
    ) 9> "$CACHE/locks/builder-$t.lock"
}
