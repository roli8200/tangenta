#!/bin/bash
# Baut TANGENTA in einem frischen Container und packt .rpm-Pakete mit eigenem Qt.
# Läuft IM Container (siehe package-rpm.sh):
#   /src     Quellcode (nur lesend)
#   /extras  fonts/ und models/ (nur lesend, siehe package-linux.sh)
#   /cache   Qt aus aqtinstall (wird von allen Distributionen geteilt)
#   /out     fertige Pakete
#
#   build-rpm.sh <ziel>    ziel = fedora43 | el9 | el10 | tumbleweed | leap16
#
# Ergebnis:
#   tangenta-<version>-1.<dist>.x86_64.rpm   Programm mit Qt 6.10 unter /opt/tangenta
#   tangenta-templates-<version>-1.noarch.rpm, tangenta-fonts-…, tangenta-models-…
#     einmal je Version für alle Ziele (werden nur gebaut, wenn sie in /out noch fehlen)
# Das el9- und el10-Paket gilt auch für Rocky Linux und RHEL.
set -euo pipefail

TARGET=${1:?Ziel fehlt (fedora43, el9, el10, tumbleweed, leap16)}
QT_VERSION=${QT_VERSION:-6.10.3}
QT_DIR=/cache/qt/$QT_VERSION/gcc_64
PREFIX=/opt/tangenta

log() { printf '\n=== %s\n' "$*"; }

# Werkzeuge, Bibliotheken für Bau und Tests (ctest mit offscreen) je Distribution
DNF_PKGS=(gcc-c++ cmake ninja-build python3 file rpm-build xz findutils diffutils which tar gzip
    mesa-libGL-devel mesa-libEGL-devel libglvnd-opengl libxkbcommon-devel libxkbcommon-x11 fontconfig-devel freetype-devel
    libX11-xcb libxcb xcb-util xcb-util-cursor xcb-util-wm xcb-util-image xcb-util-keysyms xcb-util-renderutil
    dbus-libs cups-libs glib2 openssl-libs libwayland-client libwayland-cursor libwayland-egl libgomp zlib
    dejavu-sans-fonts liberation-fonts fontconfig libgs)
ZYPPER_PKGS=(gcc-c++ cmake ninja python3 patchelf file rpm-build xz findutils diffutils which tar gzip
    Mesa-libGL-devel Mesa-libEGL-devel libglvnd-devel libxkbcommon-devel libxkbcommon-x11-0 fontconfig-devel freetype2-devel
    libX11-xcb1 libxcb-cursor0 libxcb-icccm4 libxcb-image0 libxcb-keysyms1 libxcb-render-util0 libxcb-util1
    libxcb-shape0 libxcb-sync1 libxcb-xfixes0 libxcb-xinerama0 libxcb-xkb1 libxcb-shm0 libxcb-render0 libxcb-randr0
    libdbus-1-3 libcups2 libglib-2_0-0 libgthread-2_0-0 libopenssl3 libwayland-client0 libwayland-cursor0 libwayland-egl1 libgomp1 libz1
    dejavu-fonts liberation-fonts fontconfig ghostscript)

log "Werkzeuge und Bibliotheken ($TARGET)"
case "$TARGET" in
    fedora43)
        DIST=fc43
        dnf -y -q install "${DNF_PKGS[@]}" patchelf
        ;;
    el9|el10)
        DIST=$TARGET
        dnf -y -q install dnf-plugins-core
        dnf config-manager --set-enabled crb # ninja-build
        dnf -y -q install "${DNF_PKGS[@]}"
        if [ "$TARGET" = el9 ]; then
            # GCC 11 von EL9 reicht für C++20 von TANGENTA nicht; gcc-toolset bindet neuere libstdc++-Teile
            # statisch ein, das Programm braucht zur Laufzeit nur die libstdc++ des Systems
            dnf -y -q install gcc-toolset-14-gcc-c++
            set +u; source /opt/rh/gcc-toolset-14/enable; set -u
        fi
        # patchelf gibt es nur in EPEL: aus PyPI (fertiges Programm im Wheel)
        python3 -m venv /tmp/pe && /tmp/pe/bin/pip install -q patchelf
        export PATH="$PATH:/tmp/pe/bin"
        ;;
    tumbleweed|leap16)
        [ "$TARGET" = tumbleweed ] && DIST=suse.tw || DIST=suse.lp160
        zypper -n -q refresh
        zypper -n -q install --no-recommends "${ZYPPER_PKGS[@]}"
        ;;
    *) echo "Unbekanntes Ziel: $TARGET"; exit 1 ;;
esac
g++ --version | head -1

log "Qt $QT_VERSION"
if [ ! -x "$QT_DIR/bin/qmake" ] && [ ! -x "$QT_DIR/bin/qtpaths" ]; then
    python3 -m venv /tmp/aqt
    /tmp/aqt/bin/pip install -q aqtinstall
    /tmp/aqt/bin/aqt install-qt linux desktop "$QT_VERSION" linux_gcc_64 -m qtimageformats -O /cache/qt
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
rm -rf /build && mkdir -p /build
cmake -S /src -B /build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$QT_DIR" -DCMAKE_INSTALL_PREFIX="$PREFIX" \
    -DCMAKE_INSTALL_RPATH='$ORIGIN/../lib' -DCMAKE_BUILD_WITH_INSTALL_RPATH=OFF
cmake --build /build -j"$(nproc)"
(cd /build && QT_QPA_PLATFORM=offscreen VEK_REQUIRE_TIFF=1 VEK_NO_TIMING=1 LD_LIBRARY_PATH="$QT_DIR/lib" ctest --output-on-failure)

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
    python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], sys.argv[2])" \
        "https://api.nuget.org/v3-flatcontainer/microsoft.ml.onnxruntime/$ORT_VERSION/microsoft.ml.onnxruntime.$ORT_VERSION.nupkg" "$ORT_PKG"
    echo "a9150bc2992cbbb6722070da9910e1ffa989a8bfc67bdd5bb8e745ca755641db  $ORT_PKG" | sha256sum -c
fi
python3 - "$ORT_PKG" "$LIB/libonnxruntime.so" "$STAGE/usr/share/doc/tangenta/ONNXRuntime-MIT.txt" <<'PY'
import sys, zipfile
z = zipfile.ZipFile(sys.argv[1])
open(sys.argv[2], 'wb').write(z.read('runtimes/linux-x64/native/libonnxruntime.so'))
open(sys.argv[3], 'wb').write(z.read('LICENSE'))
PY
chmod 755 "$LIB/libonnxruntime.so"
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

VERSION=$(sed -n 's/^project(Tangenta VERSION \([0-9.]*\).*/\1/p' /src/CMakeLists.txt)
[ -n "$VERSION" ] || { echo "Version nicht gefunden"; exit 1; }

# --- rpm aus einem fertigen Verzeichnisbaum: generierte .spec, kein Quellpaket ---
# make_rpm <spec> <stage> <arch>
make_rpm() {
    local spec=$1 stage=$2 arch=$3 top=/tmp/rpmbuild
    rm -rf "$top" && mkdir -p "$top"
    rpmbuild -bb --target "$arch" \
        --define "_topdir $top" \
        --define "_rpmdir /out" \
        --define "_build_name_fmt %%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.rpm" \
        --define "_stage $stage" \
        "$spec"
    rm -rf "$top"
}
# Gemeinsamer Kopf: nichts nachbearbeiten (schon gestrippt), keine debuginfo, keine build-id-Verweise
spec_head() {
    cat <<'EOF'
%global debug_package %{nil}
%global _build_id_links none
%global __os_install_post %{nil}
%global __arch_install_post %{nil}
%global __brp_check_rpaths %{nil}
%global _binary_payload w19.zstdio
%global source_date_epoch_from_changelog 0
EOF
}
# Einträge für %files: Dateien unter <stage>/<pfad> einzeln, in Anführungszeichen (Leerzeichen)
files_in() {
    local stage=$1; shift
    for p in "$@"; do (cd "$stage" && find ".$p" \( -type f -o -type l \) | sed 's|^\.\(.*\)$|"\1"|' | sort); done
}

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
Vendor: Intersoft Networks
Packager: Intersoft Networks <info@intersoft-networks.ch>
Requires: fontconfig, shared-mime-info, desktop-file-utils
Requires: (dejavu-sans-fonts or dejavu-fonts or liberation-fonts)
Recommends: (libgs.so.10()(64bit) or libgs.so.9()(64bit))
Recommends: tangenta-templates, tangenta-fonts, tangenta-models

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

# --- Zusatzpakete für alle Ziele (noarch), einmal je Version (ROKA 04.12.2026) ---
# noarch_rpm <name> <stage> <summary> <description> <Requires> <scriptlets> <%files-einträge ...>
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
        echo "Vendor: Intersoft Networks"
        echo "BuildArch: noarch"
        [ -n "$requires" ] && echo "Requires: $requires"
        echo "Enhances: tangenta"
        printf '\n%%description\n%s\nZusatz für den Vektorgrafik-Editor TANGENTA; wird von tangenta empfohlen.\n' "$desc"
        printf '\n%%install\ncp -a %%{_stage}/. %%{buildroot}/\n'
        [ -n "$scripts" ] && printf '\n%s\n' "$scripts"
        printf '\n%%files -f /tmp/%s.files\n' "$name"
    } > "$spec"
    printf '%s\n' "${@:7}" "/usr/share/doc/$name" > "/tmp/$name.files"
    make_rpm "$spec" "$stage" noarch
    ls -l "/out/$name-$VERSION-1.noarch.rpm"
}

if [ ! -f "/out/tangenta-templates-$VERSION-1.noarch.rpm" ]; then
    log "tangenta-templates"
    S=/tmp/stage-templates && rm -rf "$S"
    mkdir -p "$S/usr/share/tangenta/vorlagen"
    (cd /src/packaging/templates && find . -name '*.vte' -exec install -Dm644 {} "$S/usr/share/tangenta/vorlagen/{}" \;)
    noarch_rpm tangenta-templates "$S" "Vorlagen für TANGENTA" \
        "Vorlagen für TANGENTA (Flyer, Karten, Plakate, Büro ...)." "" "" \
        '%dir /usr/share/tangenta' /usr/share/tangenta/vorlagen
fi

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
        "Schriften für TANGENTA (freie Lizenzen, mit Umlauten)." "fontconfig, liberation-fonts" \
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
        "KI-Modelle für TANGENTA (Freistellen, Strichzeichnung, Skizze, Tiefe)." "" "" \
        '%dir /usr/share/tangenta' '%dir /usr/share/tangenta/models' "${MODELS[@]}"
fi
