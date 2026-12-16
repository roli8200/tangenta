# Nachbearbeitung Bogenschrift (Teil T, Etiketten; Kopie von Teil Q): Text an Pfad nach der Übersetzung wieder mittig setzen.
# texts.py ändert nur Texte. Bogenschrift (Text an Pfad, «onPath») beginnt an einer festen Stelle des Pfads
# (pathOffset); ein längerer oder kürzerer Text stünde danach nicht mehr mittig auf dem Bogen. Dieses Skript setzt
# für jeden Text an Pfad pathOffset = (Bogenlänge des Pfads - Textbreite) / 2 – dieselbe Regel, nach der die deutsche
# Vorlage gebaut ist. Textbreite aus den Schriftdateien (Laufweite, Sperrung, Schriftgrad wie im Dokument).
# Ablauf: texts.py apply → py <dieses Skript> <ausgabe.vte> → tangenta --template-refresh … --compare …
# Braucht fontTools (py-Launcher-Python, ohne -I wegen Benutzer-Paketen); Schriften aus dem Schriften-Cache.
import json
import math
import os
import sys
import zipfile

from fontTools.ttLib import TTFont

FONTS = r"K:/Claude/vektoreditor/build/fonts-cache"
PT = 25.4 / 72.0
_fonts = {}


def font(family, bold, italic):
    key = (family, bold, italic)
    if key not in _fonts:
        base = family.replace(" ", "")
        if base.startswith("Basteleur"):
            cands = ["Basteleur/Basteleur-Bold.ttf"]
        else:
            w, it = ("700" if bold else "400"), ("Italic" if italic else "")
            cands = ["%s/%s-%s%s.ttf" % (base, base, w, it), "%s/%s-%s.ttf" % (base, base, w),
                     "%s/%s-400.ttf" % (base, base)]
        for c in cands:
            p = os.path.join(FONTS, c)
            if os.path.exists(p):
                f = TTFont(p)
                _fonts[key] = (f.getBestCmap(), f["hmtx"], f["head"].unitsPerEm)
                break
        else:
            raise FileNotFoundError(family)
    return _fonts[key]


def run_width(r):
    cmap, hmtx, upm = font(r.get("font", ""), bool(r.get("bold")), bool(r.get("italic")))
    size = r.get("size", 12.0)
    t = r.get("text", "")
    w = sum(hmtx[cmap[ord(ch)]][0] if ord(ch) in cmap else upm * 0.5 for ch in t) / upm * size * PT
    return w + r.get("tracking", 0.0) / 1000.0 * size * PT * len(t)


def curve_length(o):
    total = 0.0
    for path in o.get("paths", []):
        nodes = path["nodes"]
        for a, b in zip(nodes, nodes[1:]):
            if len(b) >= 7:
                p0, c1, c2, p1 = (a[0], a[1]), (b[3], b[4]), (b[5], b[6]), (b[0], b[1])
                prev = p0
                for i in range(1, 65):
                    t = i / 64.0
                    mt = 1 - t
                    x = mt ** 3 * p0[0] + 3 * mt * mt * t * c1[0] + 3 * mt * t * t * c2[0] + t ** 3 * p1[0]
                    y = mt ** 3 * p0[1] + 3 * mt * mt * t * c1[1] + 3 * mt * t * t * c2[1] + t ** 3 * p1[1]
                    total += math.hypot(x - prev[0], y - prev[1])
                    prev = (x, y)
            else:
                total += math.hypot(b[0] - a[0], b[1] - a[1])
    return total


def process(doc):
    objs = {}

    def walk(o):
        if isinstance(o, dict):
            if "id" in o:
                objs[str(o["id"])] = o
            for ch in o.get("children", []):
                walk(ch)
    walk(doc["root"])
    n = 0
    for o in objs.values():
        if o.get("type") == "text" and o.get("onPath") and str(o["onPath"]) in objs:
            L = curve_length(objs[str(o["onPath"])])
            runs = [r for p in o.get("paragraphs", [])[:1] for r in p.get("runs", [])]
            w = sum(run_width(r) for r in runs)
            # Sperrung steht hinter jedem Zeichen, sichtbar ist sie nur zwischen den Zeichen
            if runs and runs[-1].get("tracking"):
                w -= runs[-1]["tracking"] / 1000.0 * runs[-1].get("size", 12.0) * PT
            o["pathOffset"] = round((L - w) / 2.0, 3)
            n += 1
    print("Bogenschrift mittig:", n, "Texte")
    return doc


def main(path):
    z = zipfile.ZipFile(path)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    z.close()
    out = []
    for info, data in items:
        if info.filename == "document.json":
            data = json.dumps(process(json.loads(data)), ensure_ascii=False).encode("utf-8")
        out.append((info, data))
    with zipfile.ZipFile(path, "w") as z:
        for info, data in out:
            z.writestr(info, data, compress_type=info.compress_type)


if __name__ == "__main__":
    main(sys.argv[1])
