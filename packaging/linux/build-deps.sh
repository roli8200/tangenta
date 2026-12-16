#!/bin/bash
# Installiert Compiler, Werkzeuge und Bibliotheken für build-deb.sh bzw. build-rpm.sh. Läuft IM Container:
#   - einmal je Ziel beim Anlegen des Bau-Abbilds (common.sh, ensure_builder): das Ergebnis wird als
#     localhost/tangenta-builder:<ziel>-<prüfsumme> gespeichert und von allen weiteren Läufen benutzt
#   - in einem frischen Grundabbild ruft build-deb.sh/build-rpm.sh es selbst auf (ohne Bau-Abbild)
#
#   build-deps.sh <ziel>    ziel = debian12 | debian13 | ubuntu24.04 | ubuntu26.04
#                                  fedora43 | el9 | el10 | tumbleweed | leap16
#
# Ändert sich diese Datei, legt common.sh die Bau-Abbilder neu an (die Prüfsumme steckt im Namen).
set -euo pipefail

TARGET=${1:?Ziel fehlt}
log() { printf '\n=== %s\n' "$*"; }

# ccache für die Wiederholungsläufe: offizielles statisches Programm (EL9/EL10 haben ccache nur in EPEL);
# fehlt es (kein Netz, falsche Prüfsumme), wird ohne ccache gebaut
CCACHE_VERSION=4.14.3
CCACHE_SHA256=d553fac006ed93a37342cee9228cf4e13dd66690fa1a8075c54c7bace9b72ae6
install_ccache() {
    local name="ccache-$CCACHE_VERSION-linux-x86_64-musl-static" tmp=/tmp/ccache-dl
    rm -rf "$tmp" && mkdir -p "$tmp"
    if python3 -c "import urllib.request,sys; urllib.request.urlretrieve(sys.argv[1], sys.argv[2])" \
            "https://github.com/ccache/ccache/releases/download/v$CCACHE_VERSION/$name.tar.xz" "$tmp/c.tar.xz" \
        && echo "$CCACHE_SHA256  $tmp/c.tar.xz" | sha256sum -c --status \
        && tar -xJf "$tmp/c.tar.xz" -C "$tmp"; then
        install -m755 "$tmp/$name/ccache" /usr/local/bin/ccache
        ccache --version | head -1
    else
        echo "ccache nicht verfügbar: es wird ohne ccache gebaut"
    fi
    rm -rf "$tmp"
}

log "Werkzeuge und Bibliotheken ($TARGET)"
case "$TARGET" in
    debian*|ubuntu*)
        export DEBIAN_FRONTEND=noninteractive
        apt-get update -q
        # Erstes vorhandene Paket aus einer Liste (Namen mit t64 ab Debian 13/Ubuntu 24.04)
        pick() { for p in "$@"; do apt-cache show "$p" >/dev/null 2>&1 && { echo "$p"; return; }; done; echo "$1"; }
        apt-get install -y -q --no-install-recommends \
            g++ cmake ninja-build python3 python3-venv patchelf file dpkg-dev ca-certificates fakeroot xz-utils \
            libgl1-mesa-dev libegl-dev libopengl0 libxkbcommon-dev libxkbcommon-x11-0 libfontconfig1-dev libfreetype-dev \
            libx11-xcb1 libxcb-cursor0 libxcb-icccm4 libxcb-image0 libxcb-keysyms1 libxcb-randr0 libxcb-render-util0 \
            libxcb-shape0 libxcb-sync1 libxcb-xfixes0 libxcb-xinerama0 libxcb-xkb1 libxcb-shm0 libxcb-render0 \
            "$(pick libxcb-util1 libxcb-util0)" libdbus-1-3 "$(pick libcups2t64 libcups2)" "$(pick libglib2.0-0t64 libglib2.0-0)" \
            "$(pick libssl3t64 libssl3)" libwayland-client0 libwayland-cursor0 libwayland-egl1 libgomp1 zlib1g \
            fonts-dejavu-core fonts-liberation fontconfig "$(pick libgs10 libgs9)"
        apt-get clean
        rm -rf /var/lib/apt/lists/*
        ;;
    fedora43|el9|el10)
        # Werkzeuge, Bibliotheken für Bau und Tests (ctest mit offscreen)
        DNF_PKGS=(gcc-c++ cmake ninja-build python3 file rpm-build xz findutils diffutils which tar gzip
            mesa-libGL-devel mesa-libEGL-devel libglvnd-opengl libxkbcommon-devel libxkbcommon-x11 fontconfig-devel freetype-devel
            libX11-xcb libxcb xcb-util xcb-util-cursor xcb-util-wm xcb-util-image xcb-util-keysyms xcb-util-renderutil
            dbus-libs cups-libs glib2 openssl-libs libwayland-client libwayland-cursor libwayland-egl libgomp zlib
            dejavu-sans-fonts liberation-fonts fontconfig libgs)
        if [ "$TARGET" = fedora43 ]; then
            dnf -y -q install "${DNF_PKGS[@]}" patchelf
        else
            dnf -y -q install dnf-plugins-core
            dnf config-manager --set-enabled crb # ninja-build
            dnf -y -q install "${DNF_PKGS[@]}"
            if [ "$TARGET" = el9 ]; then
                # GCC 11 von EL9 reicht für C++20 von TANGENTA nicht; gcc-toolset bindet neuere libstdc++-Teile
                # statisch ein, das Programm braucht zur Laufzeit nur die libstdc++ des Systems
                dnf -y -q install gcc-toolset-14-gcc-c++
            fi
            # patchelf gibt es nur in EPEL: aus PyPI (fertiges Programm im Wheel)
            python3 -m venv /opt/patchelf && /opt/patchelf/bin/pip install -q patchelf
        fi
        dnf clean all >/dev/null
        ;;
    tumbleweed|leap16)
        ZYPPER_PKGS=(gcc-c++ cmake ninja python3 patchelf file rpm-build xz findutils diffutils which tar gzip
            Mesa-libGL-devel Mesa-libEGL-devel libglvnd-devel libxkbcommon-devel libxkbcommon-x11-0 fontconfig-devel freetype2-devel
            libX11-xcb1 libxcb-cursor0 libxcb-icccm4 libxcb-image0 libxcb-keysyms1 libxcb-render-util0 libxcb-util1
            libxcb-shape0 libxcb-sync1 libxcb-xfixes0 libxcb-xinerama0 libxcb-xkb1 libxcb-shm0 libxcb-render0 libxcb-randr0
            libdbus-1-3 libcups2 libglib-2_0-0 libgthread-2_0-0 libopenssl3 libwayland-client0 libwayland-cursor0 libwayland-egl1 libgomp1 libz1
            dejavu-fonts liberation-fonts fontconfig ghostscript)
        zypper -n -q refresh
        zypper -n -q install --no-recommends "${ZYPPER_PKGS[@]}"
        zypper -n -q clean --all
        ;;
    *) echo "Unbekanntes Ziel: $TARGET"; exit 1 ;;
esac

install_ccache
echo "$TARGET" > /etc/tangenta-builder
