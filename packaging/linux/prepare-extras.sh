#!/bin/bash
# Legt die Zusätze für die Linux-Pakete aus dem Repository an (GitHub Actions; auf der Box liegen sie schon in
# build/extras, siehe common.sh):
#
#   packaging/linux/prepare-extras.sh <ordner> [alle]
#
#   <ordner>/fonts/   die mitgelieferten Schriften (packaging/fonts/bundled)
#   <ordner>/models/  die Stiltransfer-Modelle (packaging/models); mit «alle» zusätzlich die übrigen KI-Modelle von
#                     den Adressen in src/core/Matting.cpp, mit SHA-256-Prüfung. Bereits vorhandene und
#                     richtige Dateien werden nicht erneut geladen (Zwischenspeicher des Ordners).
set -euo pipefail
SRC=$(cd "$(dirname "$0")/../.." && pwd)
DST=${1:?Zielordner fehlt}
mkdir -p "$DST/models"
rm -rf "$DST/fonts"
cp -R "$SRC/packaging/fonts/bundled" "$DST/fonts"
cp "$SRC/packaging/models/adain-encoder.onnx" "$SRC/packaging/models/adain-decoder.onnx" "$DST/models/"
[ "${2:-}" = alle ] || exit 0
python3 - "$SRC/src/core/Matting.cpp" "$DST/models" <<'PY'
import hashlib, os, re, sys, urllib.request
src = open(sys.argv[1], encoding='utf-8').read()
dst = sys.argv[2]
for body in re.findall(r'Model x;(.*?)return x;', src, re.S):
    f = re.search(r'x\.file = QStringLiteral\("([^"]+)"\)', body)
    u = re.search(r'x\.url = QStringLiteral\("([^"]+)"\)', body)
    h = re.search(r'x\.sha256 = QByteArrayLiteral\("([0-9a-f]{64})"\)', body)
    if not (f and u and h):
        continue
    path = os.path.join(dst, f.group(1))
    if os.path.isfile(path) and hashlib.sha256(open(path, 'rb').read()).hexdigest() == h.group(1):
        print('Modell (schon da)', f.group(1))
        continue
    urllib.request.urlretrieve(u.group(1), path)
    assert hashlib.sha256(open(path, 'rb').read()).hexdigest() == h.group(1), path
    print('Modell', f.group(1))
PY
