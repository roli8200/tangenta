#!/bin/bash
# Prüfstand: das GEBAUTE TANGENTA wie ein Mensch über die echte Oberfläche prüfen (Linux).
#
#   1. Version bauen          (cmake --build mit allen Kernen; mit --ohne-bau überspringen)
#   2. Version starten        (eigener virtueller Bildschirm, Fenstermanager, Barrierefreiheit AT-SPI)
#   3. Bedienen und prüfen    (tests/pruefstand.py: echte Maus- und Tastatureingaben an die Stellen, an denen die
#                              Bedienelemente auf dem Bildschirm stehen; Wirkung über Bildschirmbilder und AT-SPI)
#   4. Bericht                (bericht.html mit Bildern der Befunde; Rückgabewert = Anzahl Fehler)
#
# Aufruf auf der Build-Box:  tests/pruefstand.sh [--ohne-bau] [--build DIR] [--bereiche Start,Menüs,...] [--nur MUSTER]
#                            [--skript DATEI]
# Umgebung: Bildschirm :77, Arbeitsordner ~/pruef (Einstellungen frisch je Lauf). Beendet werden nur die eigenen
# Prozesse (Nummern in ~/pruef/pids.txt); fremde TANGENTA-Instanzen auf anderen Bildschirmen bleiben unberührt.
set -u
SRC="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$HOME/build-vek"
DISPLAY_NR=":77"
W="$HOME/pruef"
BAUEN=1
NUR=""
BEREICHE=""
SKRIPT="$SRC/tests/pruefstand.py"
while [ $# -gt 0 ]; do
    case "$1" in
    --ohne-bau) BAUEN=0 ;;
    --build) BUILD="$2"; shift ;;
    --nur) NUR="$2"; shift ;;
    --bereiche) BEREICHE="$2"; shift ;;
    --skript) SKRIPT="$2"; shift ;;
    *) echo "unbekannt: $1"; exit 2 ;;
    esac
    shift
done

if [ "$BAUEN" = 1 ]; then
    echo "== 1. Bauen"
    cmake --build "$BUILD" -j"$(nproc)" --target tangenta > /tmp/pruefstand-bau.log 2>&1 || { tail -20 /tmp/pruefstand-bau.log; exit 2; }
fi
[ -x "$BUILD/tangenta" ] || { echo "kein Programm in $BUILD"; exit 2; }

echo "== 2. Starten"
rm -rf "$W/cfg" "$W/data" "$W/cache" "$W/bericht"
mkdir -p "$W/cfg" "$W/data" "$W/cache" "$W/bericht" "$W/dateien"
: > "$W/pids.txt"
aufraeumen() {
    for p in $(tac "$W/pids.txt" 2>/dev/null); do kill "$p" 2>/dev/null; done
}
trap aufraeumen EXIT
if ! pgrep -f "^Xvfb $DISPLAY_NR " > /dev/null; then
    setsid Xvfb "$DISPLAY_NR" -screen 0 1920x1080x24 -dpi 96 -nolisten tcp > /dev/null 2>&1 < /dev/null &
    echo $! >> "$W/pids.txt"
    sleep 1
fi
export DISPLAY="$DISPLAY_NR" W BUILD NUR BEREICHE SKRIPT SRC
dbus-run-session -- bash -c '
    /usr/libexec/at-spi-bus-launcher --launch-immediately > /dev/null 2>&1 < /dev/null &
    echo $! >> "$W/pids.txt"
    sleep 1
    kwin_x11 --replace > /dev/null 2>&1 < /dev/null &
    echo $! >> "$W/pids.txt"
    sleep 2
    # Schweizer Tastatur wie am Arbeitsplatz (nach dem Fenstermanager, der die Belegung beim Start setzt): Umlaute
    # sind eigene Tasten, sonst baut xdotool die Belegung beim Tippen um, und dabei gehen Tastendrücke verloren
    setxkbmap -layout ch
    sleep 1
    # Programm mit eindeutigem Namen (tangenta:77), eigene Einstellungen, Barrierefreiheit an
    QT_LINUX_ACCESSIBILITY_ALWAYS_ON=1 QT_ACCESSIBILITY=1 \
    XDG_CONFIG_HOME="$W/cfg" XDG_DATA_HOME="$W/data" XDG_CACHE_HOME="$W/cache" \
        bash -c "exec -a tangenta:77 \"$BUILD/tangenta\" -qwindowgeometry 1920x1080+0+0" > "$W/tangenta.log" 2>&1 < /dev/null &
    echo $! >> "$W/pids.txt"
    echo $! > "$W/tangenta.pid"
    echo "== 3. Bedienen und prüfen"
    python3 "$SKRIPT" --bericht "$W/bericht" --dateien "$W/dateien" --pid "$(cat "$W/tangenta.pid")" ${NUR:+--nur "$NUR"} ${BEREICHE:+--bereiche "$BEREICHE"}
    echo $? > "$W/ergebnis.txt"
'
FEHLER="$(cat "$W/ergebnis.txt" 2>/dev/null || echo 99)"
echo "== 4. Bericht: $W/bericht/bericht.html ($FEHLER Fehler)"
exit "$FEHLER"
