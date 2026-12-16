#!/bin/bash
# Baut TANGENTA in einem Container und packt ein .deb mit eigenem Qt.
# Läuft IM Container (siehe package-linux.sh):
#   /src     Quellcode (nur lesend)
#   /extras  fonts/ und models/ (nur lesend, siehe common.sh)
#   /cache   Qt aus aqtinstall (wird von allen Distributionen geteilt), ccache je Ziel
#   /out     fertige Pakete
#
#   build-deb.sh <ziel>            Programmpaket bauen und testen
#   build-deb.sh --extras <ziel>   nur die Zusatzpakete (_all), soweit sie in /out noch fehlen
#   ziel = debian12 | debian13 | ubuntu24.04 | ubuntu26.04
#
# Warum Qt mitkommt: Debian 12 und Ubuntu 24.04 haben nur Qt 6.4, TANGENTA braucht 6.5 oder
# neuer. Mit dem eigenen Qt 6.10 verhält sich das Programm auf allen Systemen gleich wie unter
# Windows. Alles liegt unter /opt/tangenta, /usr/bin/tangenta ist ein Verweis darauf.
#
# Läuft es im Bau-Abbild (common.sh), sind Compiler und Bibliotheken schon da, sonst installiert
# build-deps.sh sie. Steuerung von aussen wie bei build-rpm.sh (TANGENTA_JOBS, TANGENTA_TEST_JOBS,
# TANGENTA_CCACHE, CCACHE_MAXSIZE).
set -euo pipefail

MODE=program
if [ "${1:-}" = --extras ]; then MODE=extras; shift; fi
TARGET=${1:?Ziel fehlt (debian12, debian13, ubuntu24.04, ubuntu26.04)}
QT_VERSION=${QT_VERSION:-6.10.3}
QT_DIR=/cache/qt/$QT_VERSION/gcc_64
PREFIX=/opt/tangenta
export DEBIAN_FRONTEND=noninteractive

log() { printf '\n=== %s\n' "$*"; }

# package-all.sh (TANGENTA_SLOTS gesetzt): Linux teilt die Rechenzeit zuerst auf Sitzungen auf, jeder
# Container ist eine. Dieser Container läuft mit Priorität 10, das Übersetzen in einer eigenen Sitzung
# mit 19 und die Tests in einer eigenen mit 0 (prio.py): so haben die Tests, die Zeiten messen, Vorrang.
PRIO_COMPILE=()
if [ -n "${TANGENTA_SLOTS:-}" ]; then
    for _ in $(seq 50); do echo 10 2>/dev/null > /proc/self/autogroup && break; [ -e /proc/self/autogroup ] || break; sleep 0.05; done
    PRIO_COMPILE=(env PYTHONCOERCECLOCALE=0 python3 -S /src/packaging/linux/prio.py 19)
fi

if [ "$(cat /etc/tangenta-builder 2>/dev/null)" != "$TARGET" ]; then
    bash /src/packaging/linux/build-deps.sh "$TARGET"
fi
VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' /src/CMakeLists.txt)
[ -n "$VERSION" ] || { echo "Version nicht gefunden"; exit 1; }

# --- Zusatzpakete für alle Ziele (Architecture: all), einmal je Version (ROKA 04.12.2026) ---
# all_deb <name> <stage> <beschreibung> [Depends] [weitere Felder] [lange Beschreibung]: Steuerdatei schreiben
# und packen. Felder und lange Beschreibung zeilenweise; ohne lange Beschreibung der Satz für Zusatzpakete.
# DEB_SECTION: Abschnitt (Vorgabe graphics).
all_deb() {
    local name=$1 stage=$2 summary=$3 depends=${4:-} fields=${5:-}
    local long=${6:-Zusatz für den Vektorgrafik-Editor TANGENTA; wird von tangenta empfohlen.}
    mkdir -p "$stage/DEBIAN" "$stage/usr/share/doc/$name"
    cp /src/LICENSE "$stage/usr/share/doc/$name/copyright"
    {
        echo "Package: $name"
        echo "Version: ${VERSION}-1"
        echo "Architecture: all"
        echo "Maintainer: Roland Käser (InterSoft Networks) <info@intersoft-networks.ch>"
        echo "Installed-Size: $(du -sk "$stage" | cut -f1)"
        [ -n "$depends" ] && echo "Depends: $depends"
        [ -n "$fields" ] && echo "$fields"
        echo "Enhances: tangenta"
        echo "Section: ${DEB_SECTION:-graphics}"
        echo "Priority: optional"
        echo "Homepage: https://tangenta.ch"
        echo "Description: $summary"
        echo "$long" | sed 's/^$/./; s/^/ /'
    } > "$stage/DEBIAN/control"
    dpkg-deb --root-owner-group -Zxz --build "$stage" "/out/${name}_${VERSION}-1_all.deb"
    ls -l "/out/${name}_${VERSION}-1_all.deb"
}

source /src/packaging/linux/templates.sh

build_extras() {
    # Vorlagen je Sprache (templates.sh). Die Sprachpakete brechen tangenta-templates bis 0.94 (deutsche Vorlagen
    # ohne Sprachebene), damit deren Ordner verschwinden; Dateien teilen sie keine, Replaces ist nicht nötig.
    local lang
    for lang in $TEMPLATE_LANGUAGES; do
        [ ! -f "/out/tangenta-templates-${lang}_${VERSION}-1_all.deb" ] || continue
        log "tangenta-templates-$lang"
        S=/tmp/stage-vorlagen-$lang
        stage_templates "$lang" "$S"
        all_deb "tangenta-templates-$lang" "$S" "$(template_summary "$lang")" "" \
            "Breaks: tangenta-templates (<< $TEMPLATES_SPLIT)" "$(template_description "$lang")"
        rm -rf "$S"
    done
    # Übergangspaket: tangenta-templates 0.94 wird darauf aktualisiert und zieht eine Sprache nach, zuerst de
    # (bisheriger Inhalt); danach kann es weg. Neue Installationen brauchen es nicht (Recommends von tangenta).
    if [ ! -f "/out/tangenta-templates_${VERSION}-1_all.deb" ]; then
        log "tangenta-templates (Übergangspaket)"
        S=/tmp/stage-vorlagen && rm -rf "$S"
        mkdir -p "$S"
        DEB_SECTION=oldlibs all_deb tangenta-templates "$S" "Übergangspaket für die Vorlagen von TANGENTA / transitional package" \
            "tangenta-templates-de | tangenta-templates-en | tangenta-templates-fr | tangenta-templates-it" "" \
            "$(printf '%s\n' "Seit TANGENTA $TEMPLATES_SPLIT liegen die Vorlagen in tangenta-templates-de, -en, -fr und -it." \
                "Dieses leere Paket zieht beim Aktualisieren die deutschen Vorlagen nach und kann danach" \
                "entfernt werden." "" \
                "Since TANGENTA $TEMPLATES_SPLIT the templates are in tangenta-templates-de, -en, -fr and -it." \
                "This empty package pulls in the German templates on update and can be removed afterwards.")"
    fi

    if [ ! -f "/out/tangenta-fonts_${VERSION}-1_all.deb" ]; then
        log "tangenta-fonts"
        S=/tmp/stage-schriften && rm -rf "$S"
        FD="$S/usr/share/fonts/truetype/tangenta"
        # Liste aus fonts-index.json; Liberation bringt Debian selbst mit (fonts-liberation)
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
        mkdir -p "$S/DEBIAN"
        printf '#!/bin/sh\nset -e\ncommand -v fc-cache >/dev/null && fc-cache -s /usr/share/fonts/truetype/tangenta 2>/dev/null || true\n' > "$S/DEBIAN/postinst"
        printf '#!/bin/sh\nset -e\ncommand -v fc-cache >/dev/null && fc-cache -s 2>/dev/null || true\n' > "$S/DEBIAN/postrm"
        chmod 755 "$S/DEBIAN/postinst" "$S/DEBIAN/postrm"
        all_deb tangenta-fonts "$S" "Schriften für TANGENTA (freie Lizenzen, mit Umlauten)" "fontconfig, fonts-liberation"
    fi

    if [ ! -f "/out/tangenta-models_${VERSION}-1_all.deb" ]; then
        log "tangenta-models"
        S=/tmp/stage-modelle && rm -rf "$S"
        mkdir -p "$S/usr/share/tangenta/models"
        for m in /extras/models/*.onnx; do
            case "$(basename "$m")" in adain-*) continue ;; esac # gehört ins Programm
            install -m644 "$m" "$S/usr/share/tangenta/models/"
        done
        all_deb tangenta-models "$S" "KI-Modelle für TANGENTA (Freistellen, Strichzeichnung, Skizze, Tiefe, Hochrechnen)"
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

# Das TIFF-Plugin aus aqtinstall braucht libtiff.so.5 (RHEL 9), Debian und Ubuntu haben nur .so.6:
# einmal je System aus den Qt-Quellen bauen, mit eingebautem libtiff
OVERLAY=/cache/imageformats-$TARGET
if [ ! -f "$OVERLAY/imageformats/libqtiff.so" ]; then
    log "TIFF-Plugin aus den Qt-Quellen"
    SRCURL="https://download.qt.io/official_releases/qt/${QT_VERSION%.*}/$QT_VERSION/submodules/qtimageformats-everywhere-src-$QT_VERSION.tar.xz"
    rm -rf /tmp/qif && mkdir -p /tmp/qif && cd /tmp/qif
    python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], 'src.tar.xz')" "$SRCURL"
    tar xf src.tar.xz
    mkdir build && cd build
    "$QT_DIR/bin/qt-configure-module" ../qtimageformats-everywhere-src-$QT_VERSION -- -G Ninja         -DFEATURE_system_tiff=OFF -DFEATURE_system_webp=OFF -DFEATURE_jasper=OFF -DFEATURE_mng=OFF >/dev/null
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
cp /src/packaging/linux/tangenta-mime.xml "$STAGE/usr/share/mime/packages/tangenta.xml"
ln -s "$PREFIX/bin/tangenta" "$STAGE/usr/bin/tangenta"
mkdir -p "$STAGE/usr/share/doc/tangenta"
cp /src/LICENSE "$STAGE/usr/share/doc/tangenta/copyright"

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
rm -f "$PLUG/platforms/libqwayland-egl.so.debug" 2>/dev/null || true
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
chmod 644 "$LIB/libonnxruntime.so"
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
chmod 644 "$LIB/libonnxruntime_providers_webgpu.so"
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

log "Abhängigkeiten ermitteln"
WORK=/tmp/shlibs
rm -rf "$WORK" && mkdir -p "$WORK/debian"
printf 'Source: tangenta\n\nPackage: tangenta\nArchitecture: amd64\n' > "$WORK/debian/control"
mapfile -t ELFS < <(find "$STAGE$PREFIX" -type f -exec sh -c 'file -b "$1" | grep -q "^ELF" && echo "$1"' _ {} \;)
(cd "$WORK" && dpkg-shlibdeps -O --ignore-missing-info -l"$LIB" "${ELFS[@]}" 2>/dev/null) > "$WORK/substvars"
DEPENDS=$(sed -n 's/^shlibs:Depends=//p' "$WORK/substvars")
[ -n "$DEPENDS" ] || { echo "Keine Abhängigkeiten ermittelt"; exit 1; }
# Laufzeit-Plugins von xcb, die ldd nicht als direkte Abhängigkeit sieht, stehen schon drin; dazu Schriften
DEPENDS="$DEPENDS, fontconfig, fonts-dejavu-core | fonts-liberation, shared-mime-info, desktop-file-utils"

case "$TARGET" in
    debian12) SUFFIX="debian12" ;;
    debian13) SUFFIX="debian13" ;;
    ubuntu24.04) SUFFIX="ubuntu24.04" ;;
    ubuntu26.04) SUFFIX="ubuntu26.04" ;;
    *) SUFFIX="$TARGET" ;;
esac
SIZE=$(du -sk "$STAGE" | cut -f1)
mkdir -p "$STAGE/DEBIAN"
# Vorlagen: apt kennt kein «Supplements» nach Systemsprache. Ohne Wahl kommt en (wie der Rückfall in TANGENTA:
# Oberflächensprache, sonst en, sonst de); ist schon eine Sprache installiert oder mitgenannt
# (apt install tangenta tangenta-templates-fr), genügt sie. Zuletzt tangenta-templates: beim Update von 0.94 gilt
# die Empfehlung damit als erfüllt, und das Übergangspaket holt de statt en (sonst kämen en und de).
cat > "$STAGE/DEBIAN/control" <<EOF
Package: tangenta
Version: ${VERSION}-1~${SUFFIX}
Architecture: amd64
Maintainer: Roland Käser (InterSoft Networks) <info@intersoft-networks.ch>
Installed-Size: $SIZE
Depends: $DEPENDS
Recommends: libgs10 | libgs9, tangenta-templates-en | tangenta-templates-de | tangenta-templates-fr | tangenta-templates-it | tangenta-templates, tangenta-fonts, tangenta-models, libvulkan1
Section: graphics
Priority: optional
Homepage: https://tangenta.ch
Description: Vektorgrafik-Editor im klassischen Stil
 TANGENTA ist ein freier Vektorgrafik-Editor (GPLv3) für Linux und Windows mit
 Seiten und Ebenen, Kurvenwerkzeugen, Text, Tabellen, Effekten, SuperTrace
 (Bitmaps nachzeichnen), Bildersuche, KI-Assistent, PDF-, SVG- und Bildexport.
 Bringt ein eigenes Qt 6 mit (unter /opt/tangenta).
EOF
cat > "$STAGE/DEBIAN/postinst" <<'EOF'
#!/bin/sh
set -e
if [ "$1" = configure ]; then
    command -v update-mime-database >/dev/null && update-mime-database /usr/share/mime || true
    command -v update-desktop-database >/dev/null && update-desktop-database -q /usr/share/applications || true
    command -v gtk-update-icon-cache >/dev/null && gtk-update-icon-cache -q -t /usr/share/icons/hicolor || true
fi
EOF
cp "$STAGE/DEBIAN/postinst" "$STAGE/DEBIAN/postrm"
sed -i 's/\[ "\$1" = configure \]/[ "$1" = remove ] || [ "$1" = purge ]/' "$STAGE/DEBIAN/postrm"
chmod 755 "$STAGE/DEBIAN/postinst" "$STAGE/DEBIAN/postrm"
OUT="/out/tangenta_${VERSION}-1~${SUFFIX}_amd64.deb"
dpkg-deb --root-owner-group -Zxz --build "$STAGE" "$OUT"
dpkg-deb --info "$OUT" | sed -n '/Package:/,/Description:/p'
ls -l "$OUT"
