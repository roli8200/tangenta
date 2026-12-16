#!/bin/bash
# Baut TANGENTA in einem Container und packt .rpm-Pakete mit eigenem Qt.
# Läuft IM Container (siehe package-rpm.sh):
#   /src     Quellcode (nur lesend)
#   /extras  fonts/ und models/ (nur lesend, siehe common.sh)
#   /cache   Qt aus aqtinstall (wird von allen Distributionen geteilt), ccache je Ziel
#   /out     fertige Pakete
#
#   build-rpm.sh <ziel>            Programmpaket bauen und testen
#   build-rpm.sh --extras <ziel>   nur die Zusatzpakete (noarch), soweit sie in /out noch fehlen
#   ziel = fedora43 | el9 | el10 | tumbleweed | leap16
#
# Ergebnis:
#   tangenta-<version>-1.<dist>.x86_64.rpm   Programm mit Qt 6.10 unter /opt/tangenta
#   tangenta-templates-{de,en,fr,it}-<version>-1.noarch.rpm, tangenta-fonts-…, tangenta-models-…
#     einmal je Version für alle Ziele (--extras; werden nur gebaut, wenn sie in /out noch fehlen)
# Das el9- und el10-Paket gilt auch für Rocky Linux und RHEL.
#
# Läuft es im Bau-Abbild (common.sh), sind Compiler und Bibliotheken schon da, sonst installiert
# build-deps.sh sie. Steuerung von aussen (package-all.sh):
#   TANGENTA_JOBS        gleichzeitige Compiler-Aufrufe (Vorgabe: alle Kerne)
#   TANGENTA_TEST_JOBS   gleichzeitige Testprogramme (Vorgabe 4)
#   TANGENTA_ZSTD_THREADS  Threads für die zstd-Kompression der Pakete (Vorgabe: alle Kerne)
#   TANGENTA_CCACHE=0    ohne ccache; sonst Zwischenspeicher in /cache/ccache/<ziel>, höchstens CCACHE_MAXSIZE
set -euo pipefail

MODE=program
if [ "${1:-}" = --extras ]; then MODE=extras; shift; fi
TARGET=${1:?Ziel fehlt (fedora43, el9, el10, tumbleweed, leap16)}
QT_VERSION=${QT_VERSION:-6.10.3}
QT_DIR=/cache/qt/$QT_VERSION/gcc_64
PREFIX=/opt/tangenta

log() { printf '\n=== %s\n' "$*"; }

# package-all.sh (TANGENTA_SLOTS gesetzt): Linux teilt die Rechenzeit zuerst auf Sitzungen auf, jeder
# Container ist eine. Dieser Container läuft mit Priorität 10, das Übersetzen in einer eigenen Sitzung
# mit 19 und die Tests in einer eigenen mit 0 (prio.py): so haben die Tests, die Zeiten messen, Vorrang.
PRIO_COMPILE=()
if [ -n "${TANGENTA_SLOTS:-}" ]; then
    for _ in $(seq 50); do echo 10 2>/dev/null > /proc/self/autogroup && break; [ -e /proc/self/autogroup ] || break; sleep 0.05; done
    PRIO_COMPILE=(env PYTHONCOERCECLOCALE=0 python3 -S /src/packaging/linux/prio.py 19)
fi

case "$TARGET" in
    fedora43) DIST=fc43 ;;
    el9|el10) DIST=$TARGET ;;
    tumbleweed) DIST=suse.tw ;;
    leap16) DIST=suse.lp160 ;;
    *) echo "Unbekanntes Ziel: $TARGET"; exit 1 ;;
esac
if [ "$(cat /etc/tangenta-builder 2>/dev/null)" != "$TARGET" ]; then
    bash /src/packaging/linux/build-deps.sh "$TARGET"
fi
# GCC 11 von EL9 reicht für C++20 von TANGENTA nicht: gcc-toolset-14 (build-deps.sh)
if [ "$TARGET" = el9 ]; then set +u; source /opt/rh/gcc-toolset-14/enable; set -u; fi
# patchelf aus PyPI (build-deps.sh), weil es auf EL nur in EPEL liegt
[ -d /opt/patchelf/bin ] && export PATH="$PATH:/opt/patchelf/bin"
g++ --version | head -1

VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' /src/CMakeLists.txt)
[ -n "$VERSION" ] || { echo "Version nicht gefunden"; exit 1; }
# Nutzlast zstd Stufe 19; ab rpm 4.17 mit mehreren Threads (wNTk). rpm 4.16 (EL9) kennt «T» nicht und
# läse «w19T4» als Stufe 4, darum dort ohne Threads.
PAYLOAD=w19.zstdio
RPM_VERSION=$(rpm --version | sed 's/[^0-9.]//g')
if [ "$(printf '%s\n' 4.17 "$RPM_VERSION" | sort -V | head -1)" = 4.17 ]; then
    PAYLOAD="w19T${TANGENTA_ZSTD_THREADS:-$(nproc)}.zstdio"
fi
echo "rpm $RPM_VERSION, Nutzlast $PAYLOAD"

# --- rpm aus einem fertigen Verzeichnisbaum: generierte .spec, kein Quellpaket ---
# make_rpm <spec> <stage> <arch>
make_rpm() {
    local spec=$1 stage=$2 arch=$3 top
    top=$(mktemp -d /tmp/rpmbuild.XXXXXX)
    rpmbuild -bb --target "$arch" \
        --define "_topdir $top" \
        --define "_rpmdir /out" \
        --define "_build_name_fmt %%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.rpm" \
        --define "_stage $stage" \
        "$spec"
    rm -rf "$top"
}
# Gemeinsamer Kopf: nichts nachbearbeiten (schon gestrippt), keine debuginfo, keine build-id-Verweise.
# Die Nutzlast ist mit und ohne Threads gleich aufgebaut; jedes rpm ab 4.14 liest sie.
spec_head() {
    cat <<'EOF'
%global debug_package %{nil}
%global _build_id_links none
%global __os_install_post %{nil}
%global __arch_install_post %{nil}
%global __brp_check_rpaths %{nil}
%global source_date_epoch_from_changelog 0
EOF
    echo "%global _binary_payload $PAYLOAD"
}
# Einträge für %files: Dateien unter <stage>/<pfad> einzeln, in Anführungszeichen (Leerzeichen)
files_in() {
    local stage=$1; shift
    for p in "$@"; do (cd "$stage" && find ".$p" \( -type f -o -type l \) | sed 's|^\.\(.*\)$|"\1"|' | sort); done
}

# --- Zusatzpakete für alle Ziele (noarch), einmal je Version (ROKA 04.12.2026) ---
# noarch_rpm <name> <stage> <summary> <description> <Requires> <scriptlets> <%files-einträge ...>
# RPM_TAGS: weitere Kopfzeilen (Supplements, Obsoletes …)
noarch_rpm() {
    local name=$1 stage=$2 summary=$3 desc=$4 requires=$5 scripts=$6
    mkdir -p "$stage/usr/share/doc/$name"
    cp /src/LICENSE "$stage/usr/share/doc/$name/LICENSE"
    local spec=/tmp/$name.spec
    {
        spec_head
        echo "Name: $name"
        echo "Version: $VERSION"
        echo "Release: 1"
        echo "Summary: $summary"
        echo "License: GPL-3.0-or-later AND OFL-1.1 AND MIT AND Apache-2.0"
        echo "URL: https://tangenta.ch"
        echo "Vendor: Roland Käser (InterSoft Networks)"
        echo "BuildArch: noarch"
        [ -n "$requires" ] && echo "Requires: $requires"
        [ -n "${RPM_TAGS:-}" ] && echo "$RPM_TAGS"
        echo "Enhances: tangenta"
        printf '\n%%description\n%s\n' "$desc"
        printf '\n%%install\ncp -a %%{_stage}/. %%{buildroot}/\n'
        [ -n "$scripts" ] && printf '\n%s\n' "$scripts"
        printf '\n%%files -f /tmp/%s.files\n' "$name"
    } > "$spec"
    printf '%s\n' "${@:7}" "/usr/share/doc/$name" > "/tmp/$name.files"
    make_rpm "$spec" "$stage" noarch
    ls -l "/out/$name-$VERSION-1.noarch.rpm"
}

source /src/packaging/linux/templates.sh
EXTRA_NOTE='Zusatz für den Vektorgrafik-Editor TANGENTA; wird von tangenta empfohlen.'

build_extras() {
    # Vorlagen je Sprache (templates.sh). Supplements: dnf installiert zu tangenta die Sprache, deren Langpack da ist
    # (Fedora, EL: langpacks-<sprache>); openSUSE wählt über locale(tangenta:<sprache>) nach den Systemsprachen
    # (libzypp nimmt en immer dazu). Ohne de/fr/it-Langpack ergänzt sich en selbst («unless» geht nur in Supplements).
    # Keine Empfehlung «(en or de or …)» bei tangenta: libsolv nimmt dort de; eine if/else-Kette in Recommends holt
    # langpacks-de gleich mit (ROKA 08.12.2026: ohne Langpack en; geprüft in Fedora 43 und AlmaLinux 9).
    # tangenta-templates-de ersetzt tangenta-templates bis 0.94 (deutsche Vorlagen ohne Sprachebene). Nur ein Paket
    # darf es ersetzen, sonst holt «dnf upgrade» alle vier.
    local lang tags
    for lang in $TEMPLATE_LANGUAGES; do
        [ ! -f "/out/tangenta-templates-$lang-$VERSION-1.noarch.rpm" ] || continue
        log "tangenta-templates-$lang"
        S=/tmp/stage-templates-$lang
        stage_templates "$lang" "$S"
        tags="Supplements: (tangenta and langpacks-$lang)
Provides: locale(tangenta:$lang)"
        [ "$lang" = en ] && tags="$tags
Supplements: (tangenta unless (langpacks-de or langpacks-fr or langpacks-it))"
        [ "$lang" = de ] && tags="$tags
Obsoletes: tangenta-templates < $TEMPLATES_SPLIT
Provides: tangenta-templates = %{version}-%{release}"
        RPM_TAGS="$tags" noarch_rpm "tangenta-templates-$lang" "$S" "$(template_summary "$lang")" \
            "$(template_description "$lang")" "" "" \
            '%dir /usr/share/tangenta' '%dir /usr/share/tangenta/vorlagen' "/usr/share/tangenta/vorlagen/$lang"
        rm -rf "$S"
    done

    if [ ! -f "/out/tangenta-fonts-$VERSION-1.noarch.rpm" ]; then
        log "tangenta-fonts"
        S=/tmp/stage-fonts && rm -rf "$S"
        FD="$S/usr/share/fonts/tangenta"
        # Liste aus fonts-index.json; Liberation bringen die Distributionen selbst mit (liberation-fonts)
        python3 - /extras/fonts "$FD" "$S/usr/share/doc/tangenta-fonts" <<'PY'
import json, os, re, shutil, sys
src, dst, doc = sys.argv[1:4]
index = json.load(open(os.path.join(src, 'fonts-index.json'), encoding='utf-8'))
folders = set()
for f in index:
    if f['family'].startswith('Liberation '):
        continue
    folder, name = f['file'].split('/', 1)
    os.makedirs(os.path.join(dst, folder), exist_ok=True)
    shutil.copy(os.path.join(src, folder, name), os.path.join(dst, folder, name))
    folders.add(folder)
for folder in folders:
    for n in os.listdir(os.path.join(src, folder)):
        if re.search(r'(OFL|LICEN[CS]E|UFL|GUST)', n, re.I):
            os.makedirs(os.path.join(doc, folder), exist_ok=True)
            shutil.copy(os.path.join(src, folder, n), os.path.join(doc, folder, n))
print(len([f for f in index if not f['family'].startswith('Liberation ')]), 'Schriftdateien in', len(folders), 'Familien')
PY
        find "$S" -type f -exec chmod 644 {} \;
        noarch_rpm tangenta-fonts "$S" "Schriften für TANGENTA" \
            "Schriften für TANGENTA (freie Lizenzen, mit Umlauten).
$EXTRA_NOTE" "fontconfig, liberation-fonts" \
            "$(printf '%%post\ncommand -v fc-cache >/dev/null && fc-cache -s /usr/share/fonts/tangenta >/dev/null 2>&1 || :\n\n%%postun\ncommand -v fc-cache >/dev/null && fc-cache -s >/dev/null 2>&1 || :')" \
            /usr/share/fonts/tangenta
    fi

    if [ ! -f "/out/tangenta-models-$VERSION-1.noarch.rpm" ]; then
        log "tangenta-models"
        S=/tmp/stage-models && rm -rf "$S"
        mkdir -p "$S/usr/share/tangenta/models"
        for m in /extras/models/*.onnx; do
            case "$(basename "$m")" in adain-*) continue ;; esac # gehört ins Programm
            install -m644 "$m" "$S/usr/share/tangenta/models/"
        done
        mapfile -t MODELS < <(files_in "$S" /usr/share/tangenta/models)
        noarch_rpm tangenta-models "$S" "KI-Modelle für TANGENTA" \
            "KI-Modelle für TANGENTA (Freistellen, Strichzeichnung, Skizze, Tiefe, Hochrechnen).
$EXTRA_NOTE" "" "" \
            '%dir /usr/share/tangenta' '%dir /usr/share/tangenta/models' "${MODELS[@]}"
    fi
}

if [ "$MODE" = extras ]; then
    build_extras
    exit 0
fi

log "Qt $QT_VERSION"
if [ ! -x "$QT_DIR/bin/qmake" ] && [ ! -x "$QT_DIR/bin/qtpaths" ]; then
    python3 -m venv /tmp/aqt
    /tmp/aqt/bin/pip install -q aqtinstall
    # Erst in einen eigenen Ordner, dann umbenennen: andere Container laden vielleicht gleichzeitig
    QT_TMP=$(mktemp -d /cache/qt-download.XXXXXX)
    /tmp/aqt/bin/aqt install-qt linux desktop "$QT_VERSION" linux_gcc_64 -m qtimageformats -O "$QT_TMP"
    mkdir -p /cache/qt
    mv -T "$QT_TMP/$QT_VERSION" "/cache/qt/$QT_VERSION" 2>/dev/null || true
    rm -rf "$QT_TMP"
fi

# TIFF-Plugin einmal je System aus den Qt-Quellen bauen, mit eingebautem libtiff (wie build-deb.sh)
OVERLAY=/cache/imageformats-$TARGET
if [ ! -f "$OVERLAY/imageformats/libqtiff.so" ]; then
    log "TIFF-Plugin aus den Qt-Quellen"
    SRCURL="https://download.qt.io/official_releases/qt/${QT_VERSION%.*}/$QT_VERSION/submodules/qtimageformats-everywhere-src-$QT_VERSION.tar.xz"
    rm -rf /tmp/qif && mkdir -p /tmp/qif && cd /tmp/qif
    python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], 'src.tar.xz')" "$SRCURL"
    tar xf src.tar.xz
    mkdir build && cd build
    "$QT_DIR/bin/qt-configure-module" ../qtimageformats-everywhere-src-$QT_VERSION -- -G Ninja \
        -DFEATURE_system_tiff=OFF -DFEATURE_system_webp=OFF -DFEATURE_jasper=OFF -DFEATURE_mng=OFF >/dev/null
    cmake --build . --target QTiffPlugin
    mkdir -p "$OVERLAY/imageformats"
    cp "$(find . -name libqtiff.so | head -1)" "$OVERLAY/imageformats/"
    cd / && rm -rf /tmp/qif
fi
export QT_PLUGIN_PATH="$OVERLAY:$QT_DIR/plugins"

log "Bauen und testen"
# /build kann ein tmpfs sein (package-all.sh): leeren statt löschen
mkdir -p /build && find /build -mindepth 1 -maxdepth 1 -exec rm -rf {} +
LAUNCHER=()
# package-all.sh: gemeinsame Compiler-Plätze aller gleichzeitigen Container (compile-slot.py)
# (PYTHONCOERCECLOCALE=0: sonst setzt Python LC_CTYPE, und ccache fände nichts aus Läufen ohne Plätze)
[ -n "${TANGENTA_SLOTS:-}" ] && LAUNCHER+=(env PYTHONCOERCECLOCALE=0 python3 -S /src/packaging/linux/compile-slot.py)
if [ "${TANGENTA_CCACHE:-1}" != 0 ] && command -v ccache >/dev/null; then
    # Ein Zwischenspeicher je Ziel (jedes Ziel hat seinen eigenen Compiler); Pfade sind immer /src und /build
    export CCACHE_DIR=/cache/ccache/$TARGET CCACHE_MAXSIZE=${CCACHE_MAXSIZE:-1G}
    LAUNCHER+=(ccache)
    ccache --zero-stats >/dev/null
fi
LAUNCH_ARGS=()
if [ ${#LAUNCHER[@]} -gt 0 ]; then
    LAUNCH=$(IFS=';'; echo "${LAUNCHER[*]}")
    LAUNCH_ARGS=(-DCMAKE_C_COMPILER_LAUNCHER="$LAUNCH" -DCMAKE_CXX_COMPILER_LAUNCHER="$LAUNCH")
fi
cmake -S /src -B /build -G Ninja -DCMAKE_BUILD_TYPE=Release "${LAUNCH_ARGS[@]}" \
    -DCMAKE_PREFIX_PATH="$QT_DIR" -DCMAKE_INSTALL_PREFIX="$PREFIX" \
    -DCMAKE_INSTALL_RPATH='$ORIGIN/../lib' -DCMAKE_BUILD_WITH_INSTALL_RPATH=OFF
# Dauer jedes Schritts vom letzten Lauf: ninja ab 1.12 beginnt damit die langen Dateien zuerst
NINJA_LOG=/cache/ninja-log/$TARGET
mkdir -p /cache/ninja-log
[ -f "$NINJA_LOG" ] && cp "$NINJA_LOG" /build/.ninja_log
"${PRIO_COMPILE[@]}" cmake --build /build -j"${TANGENTA_JOBS:-$(nproc)}"
cp /build/.ninja_log "$NINJA_LOG"
[ -z "${CCACHE_DIR:-}" ] || ccache --show-stats
log "Tests" # package-all.sh erkennt daran, dass das Übersetzen vorbei ist
# Jedes Testprogramm hat seine eigenen Einstellungs- und Temp-Ordner (CMakeLists.txt), darum parallel.
# package-all.sh: eigene Sitzung mit Priorität 0, und höchstens TANGENTA_TEST_SLOTS Ziele testen
# gleichzeitig (einige Tests messen Zeiten)
TEST_SLOT=()
if [ -n "${TANGENTA_SLOTS:-}" ]; then
    TEST_SLOT=(env PYTHONCOERCECLOCALE=0 python3 -S /src/packaging/linux/prio.py 0)
    [ -n "${TANGENTA_TEST_SLOTS:-}" ] && TEST_SLOT+=(env TANGENTA_SLOTS_DIR=/cache/slots-test
        TANGENTA_SLOTS="$TANGENTA_TEST_SLOTS" python3 -S /src/packaging/linux/compile-slot.py)
fi
(cd /build && QT_QPA_PLATFORM=offscreen VEK_REQUIRE_TIFF=1 VEK_NO_TIMING=1 LD_LIBRARY_PATH="$QT_DIR/lib" \
    "${TEST_SLOT[@]}" ctest --output-on-failure -j"${TANGENTA_TEST_JOBS:-4}")

log "Paketinhalt"
STAGE=/tmp/stage
rm -rf "$STAGE" && mkdir -p "$STAGE"
DESTDIR="$STAGE" cmake --install /build
# Startmenü, Symbole und Dateityp gehören nach /usr/share, das Programm bleibt unter /opt
mkdir -p "$STAGE/usr/share" "$STAGE/usr/bin" "$STAGE/usr/share/mime/packages"
mv "$STAGE$PREFIX/share/applications" "$STAGE/usr/share/"
mv "$STAGE$PREFIX/share/icons" "$STAGE/usr/share/"
rmdir "$STAGE$PREFIX/share" 2>/dev/null || true
cp /src/packaging/linux/tangenta-mime.xml "$STAGE/usr/share/mime/packages/tangenta.xml"
ln -s "$PREFIX/bin/tangenta" "$STAGE/usr/bin/tangenta"
mkdir -p "$STAGE/usr/share/doc/tangenta"
cp /src/LICENSE "$STAGE/usr/share/doc/tangenta/LICENSE"

# Qt beilegen: Bibliotheken, die das Programm und die Plugins aus $QT_DIR/lib brauchen
LIB="$STAGE$PREFIX/lib"
PLUG="$STAGE$PREFIX/plugins"
mkdir -p "$LIB" "$PLUG"
for d in platforms xcbglintegrations imageformats iconengines tls printsupport platforminputcontexts \
         wayland-decoration-client wayland-graphics-integration-client wayland-shell-integration networkinformation; do
    [ -d "$QT_DIR/plugins/$d" ] && cp -a "$QT_DIR/plugins/$d" "$PLUG/"
done
cp "$OVERLAY/imageformats/libqtiff.so" "$PLUG/imageformats/"
# Nur Plattformen, die wir unterstützen (X11, Wayland, ohne Bildschirm)
find "$PLUG/platforms" -name '*.so' ! -name 'libqxcb.so' ! -name 'libqwayland*.so' ! -name 'libqoffscreen.so' -delete
find "$PLUG" -name '*.debug' -delete
copy_qt_deps() {
    local changed=1
    while [ $changed = 1 ]; do
        changed=0
        while read -r so; do
            for dep in $(LD_LIBRARY_PATH="$QT_DIR/lib" ldd "$so" 2>/dev/null | awk '/=>/ {print $3}' | grep "^$QT_DIR/lib/" || true); do
                base=$(basename "$dep")
                if [ ! -e "$LIB/$base" ]; then
                    cp -L "$dep" "$LIB/$base"
                    changed=1
                fi
            done
        done < <(find "$STAGE$PREFIX/bin" "$LIB" "$PLUG" -type f \( -name '*.so*' -o -perm -u+x \))
    done
}
copy_qt_deps
# Wo Programm und Plugins Qt finden
for so in "$LIB"/*.so*; do patchelf --set-rpath '$ORIGIN' "$so"; done
find "$PLUG" -name '*.so' -exec patchelf --set-rpath '$ORIGIN/../../lib' {} \;
patchelf --set-rpath '$ORIGIN/../lib' "$STAGE$PREFIX/bin/tangenta"
# ONNX Runtime (MIT) für «Bild freistellen» (lokal): wird zur Laufzeit geladen, aus dem offiziellen NuGet-Paket
ORT_VERSION=1.32.0
ORT_PKG=/cache/microsoft.ml.onnxruntime.$ORT_VERSION.nupkg
if ! echo "a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db  $ORT_PKG" | sha256sum -c --status 2>/dev/null; then
    # Unter eigenem Namen laden, geprüft umbenennen (andere Container lesen die Datei vielleicht gerade)
    python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], sys.argv[2])" \
        "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/$ORT_VERSION/microsoft.ml.onnxruntime.$ORT_VERSION.nupkg" "$ORT_PKG.$TARGET"
    echo "a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db  $ORT_PKG.$TARGET" | sha256sum -c
    mv -f "$ORT_PKG.$TARGET" "$ORT_PKG"
fi
python3 - "$ORT_PKG" "$LIB/libonnxruntime.so" "$STAGE/usr/share/doc/tangenta/ONNXRuntime-MIT.txt" <<'PY'
import sys, zipfile
z = zipfile.ZipFile(sys.argv[1])
open(sys.argv[2], 'wb').write(z.read('runtimes/linux-x64/native/libonnxruntime.so'))
open(sys.argv[3], 'wb').write(z.read('LICENSE'))
PY
chmod 755 "$LIB/libonnxruntime.so"
# WebGPU-Erweiterung (MIT, ONNX Runtime 0.6.0): KI-Modelle auf der Grafikkarte über Vulkan (NVIDIA, AMD, Intel). Liegt neben
# libonnxruntime, TANGENTA meldet sie zur Laufzeit an; Vulkan lädt sie selbst (libvulkan.so.1, empfohlen). Ohne Vulkan oder
# Grafikkarte rechnet alles wie bisher auf dem Prozessor.
WEBGPU_VERSION=0.6.0
WEBGPU_PKG=/cache/microsoft.ml.onnxruntime.ep.webgpu.$WEBGPU_VERSION.nupkg
WEBGPU_SHA=ec1123d85edff3dd4aa6ed40adcf55df6d69c60319f4430732d930e3db5f83e7
if ! echo "$WEBGPU_SHA  $WEBGPU_PKG" | sha256sum -c --status 2>/dev/null; then
    python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], sys.argv[2])" \
        "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime.ep.webgpu/$WEBGPU_VERSION/microsoft.ml.onnxruntime.ep.webgpu.$WEBGPU_VERSION.nupkg" "$WEBGPU_PKG.$TARGET"
    echo "$WEBGPU_SHA  $WEBGPU_PKG.$TARGET" | sha256sum -c
    mv -f "$WEBGPU_PKG.$TARGET" "$WEBGPU_PKG"
fi
python3 - "$WEBGPU_PKG" "$LIB/libonnxruntime_providers_webgpu.so" "$STAGE/usr/share/doc/tangenta/ONNXRuntime-WebGPU-MIT.txt" \
    "$STAGE/usr/share/doc/tangenta/ONNXRuntime-WebGPU-ThirdPartyNotices.txt" <<'PY'
import sys, zipfile
z = zipfile.ZipFile(sys.argv[1])
open(sys.argv[2], 'wb').write(z.read('runtimes/linux-x64/native/libonnxruntime_providers_webgpu.so'))
open(sys.argv[3], 'wb').write(z.read('LICENSE'))
open(sys.argv[4], 'wb').write(z.read('ThirdPartyNotices.txt'))
PY
chmod 755 "$LIB/libonnxruntime_providers_webgpu.so"
cat > "$STAGE$PREFIX/bin/qt.conf" <<EOF
[Paths]
Prefix = ..
Plugins = plugins
Libraries = lib
Translations = translations
EOF
if [ -d "$QT_DIR/translations" ]; then
    mkdir -p "$STAGE$PREFIX/translations"
    for lang in de en fr it es pt_BR zh_CN; do
        cp "$QT_DIR"/translations/qt*_$lang.qm "$STAGE$PREFIX/translations/" 2>/dev/null || true
    done
fi
strip --strip-unneeded "$STAGE$PREFIX/bin/tangenta" "$LIB"/*.so* 2>/dev/null || true
find "$PLUG" -name '*.so' -exec strip --strip-unneeded {} \; 2>/dev/null || true

# Stiltransfer AdaIN (MIT) gehört zum Programm (kein Download möglich); Vorgabe-Ordner für die IT-Datei
# /etc/tangenta/tangenta.ini (ROKA 04.12.2026: nur das leere Verzeichnis, keine ini)
mkdir -p "$STAGE/usr/share/tangenta/models" "$STAGE/etc/tangenta"
for m in adain-encoder.onnx adain-decoder.onnx; do
    install -m644 "/extras/models/$m" "$STAGE/usr/share/tangenta/models/$m"
done
cp /src/packaging/LICENSE-AdaIN.txt "$STAGE/usr/share/doc/tangenta/AdaIN-MIT.txt"
cp /src/packaging/LICENSE-RealESRGAN.txt "$STAGE/usr/share/doc/tangenta/RealESRGAN-BSD-3-Clause.txt"
cp /src/packaging/LICENSE-TablerIcons.txt "$STAGE/usr/share/doc/tangenta/TablerIcons-MIT.txt"
# Grafiken («Einfach» › Elemente): das Paket graphics.pack kommt mit cmake --install nach share/tangenta/graphics
cp /src/packaging/LICENSE-FluentEmoji.txt "$STAGE/usr/share/doc/tangenta/FluentEmoji-MIT.txt"
cp /src/packaging/LICENSE-OpenMoji.txt "$STAGE/usr/share/doc/tangenta/OpenMoji-CC-BY-SA-4.0.txt"
cp /src/packaging/LICENSE-SimpleIcons.txt "$STAGE/usr/share/doc/tangenta/SimpleIcons-CC0.txt"
cp /src/third_party/tweetnacl/LICENSE "$STAGE/usr/share/doc/tangenta/TweetNaCl-PublicDomain.txt"

log "tangenta $VERSION-1.$DIST"
# Beigelegte Bibliotheken (Qt, ICU, ONNX Runtime) nicht als Abhängigkeit ausweisen; alles unter /opt/tangenta
# auch nicht anbieten. Die übrigen Abhängigkeiten (glibc, libxcb, Wayland, fontconfig …) ermittelt rpm selbst.
BUNDLED=$(cd "$LIB" && ls | sed 's/\.so.*//' | sort -u | paste -sd'|')
case "$BUNDLED" in *[!A-Za-z0-9_\|-]*) echo "Unerwarteter Bibliotheksname: $BUNDLED"; exit 1 ;; esac
echo "Beigelegt (ohne Requires): $BUNDLED"
SPEC=/tmp/tangenta.spec
{
    spec_head
    echo '%global __provides_exclude_from ^/opt/tangenta/.*$'
    echo "%global __requires_exclude ^($BUNDLED)\\\\.so"
    cat <<EOF
Name: tangenta
Version: $VERSION
Release: 1.$DIST
Summary: Vektorgrafik-Editor im klassischen Stil
License: GPL-3.0-or-later
URL: https://tangenta.ch
Vendor: Roland Käser (InterSoft Networks)
Packager: Roland Käser (InterSoft Networks) <info@intersoft-networks.ch>
Requires: fontconfig, shared-mime-info, desktop-file-utils
Requires: (dejavu-sans-fonts or dejavu-fonts or liberation-fonts)
Recommends: (libgs.so.10()(64bit) or libgs.so.9()(64bit))
Recommends: tangenta-fonts, tangenta-models
Recommends: libvulkan.so.1()(64bit)

%description
TANGENTA ist ein freier Vektorgrafik-Editor (GPLv3) für Linux und Windows mit
Seiten und Ebenen, Kurvenwerkzeugen, Text, Tabellen, Effekten, SuperTrace
(Bitmaps nachzeichnen), Bildersuche, KI-Assistent, PDF-, SVG- und Bildexport.
Bringt ein eigenes Qt 6 mit (unter /opt/tangenta).

%install
cp -a %{_stage}/. %{buildroot}/

%post
command -v update-mime-database >/dev/null && update-mime-database /usr/share/mime >/dev/null 2>&1 || :
command -v update-desktop-database >/dev/null && update-desktop-database -q /usr/share/applications || :
command -v gtk-update-icon-cache >/dev/null && gtk-update-icon-cache -q -t /usr/share/icons/hicolor || :

%postun
command -v update-mime-database >/dev/null && update-mime-database /usr/share/mime >/dev/null 2>&1 || :
command -v update-desktop-database >/dev/null && update-desktop-database -q /usr/share/applications || :
command -v gtk-update-icon-cache >/dev/null && gtk-update-icon-cache -q -t /usr/share/icons/hicolor || :

%files -f /tmp/tangenta.files
EOF
} > "$SPEC"
{
    echo /opt/tangenta
    echo /usr/bin/tangenta
    files_in "$STAGE" /usr/share/applications /usr/share/icons /usr/share/mime /usr/share/tangenta/models
    echo '%dir /etc/tangenta'
    echo '%dir /usr/share/tangenta'
    echo '%dir /usr/share/tangenta/models'
    echo /usr/share/doc/tangenta
} > /tmp/tangenta.files
make_rpm "$SPEC" "$STAGE" x86_64
RPM="/out/tangenta-$VERSION-1.$DIST.x86_64.rpm"
rpm -qp --requires "$RPM" | sort > /tmp/requires.txt
echo "Requires ($(wc -l < /tmp/requires.txt)):"; sed 's/^/  /' /tmp/requires.txt
if grep -E "^($BUNDLED)\.so" /tmp/requires.txt; then echo "Beigelegte Bibliothek in Requires"; exit 1; fi
if [ -n "$(rpm -qp --provides "$RPM" | grep '\.so')" ]; then echo "Bibliotheken in Provides"; exit 1; fi
rpm -qp --recommends "$RPM"
ls -l "$RPM"
