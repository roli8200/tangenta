# Nachbearbeitung Teil Y, Typografischer Kunstdruck (Y08): das grosse Wort nach der Übersetzung auf den Satzspiegel
# einpassen. texts.py ersetzt nur den Text; «COURAGE» oder «CORAGGIO» wären im Schriftgrad von «MUT» mehr als doppelt
# so breit wie das Plakat. Dieses Skript sucht den Text mit dem grössten Schriftgrad (das Wort), rechnet den
# Schriftgrad so, dass die Buchstaben (ohne Vor- und Nachbreite des ersten und letzten Zeichens) genau von LINKS bis
# LINKS + BREITE reichen, und hält die Grundlinie fest – dieselbe Regel, nach der die deutsche Vorlage gebaut ist.
# Ablauf: texts.py apply → py <dieses Skript> <ausgabe.vte> → tangenta --template-refresh … --compare …
# Braucht fontTools (py-Launcher-Python); Schrift aus dem Schriften-Cache.
import json
import os
import sys
import zipfile

from fontTools.ttLib import TTFont

FONTS = r"K:/Claude/vektoreditor/build/fonts-cache"
PT = 25.4 / 72.0
LEFT, WIDTH = 30.0, 440.0       # Satzspiegel des Plakats 50 × 70 cm (Rand 30 mm)


def metrics(family):
    base = family.replace(" ", "")
    f = TTFont(os.path.join(FONTS, base, base + "-400.ttf"))
    return f.getBestCmap(), f["hmtx"], f["glyf"], f["head"].unitsPerEm, f["hhea"].ascent


def fit(word, family, left=LEFT, width=WIDTH, baseline=None):
    """Schriftgrad (pt), x (Textursprung) und y (Oberkante) für ein Wort, dessen Buchstaben genau die Breite füllen."""
    cmap, hmtx, glyf, upm, asc = metrics(family)
    gs = [cmap[ord(c)] for c in word]
    adv = sum(hmtx[g][0] for g in gs)
    lsb = glyf[gs[0]].xMin
    rsb = hmtx[gs[-1]][0] - glyf[gs[-1]].xMax
    ink = (adv - lsb - rsb) / upm               # Geviert
    em = width / ink                            # mm je Geviert
    size = em / PT
    x = left - lsb / upm * em
    y = None if baseline is None else baseline - asc / upm * em
    return size, x, y, asc / upm


def process(doc):
    texts = []

    def walk(o):
        if isinstance(o, dict):
            if o.get("type") == "text" and o.get("paragraphs"):
                texts.append(o)
            for ch in o.get("children", []):
                walk(ch)
    walk(doc["root"])
    o = max(texts, key=lambda t: t["paragraphs"][0]["runs"][0]["size"])
    r = o["paragraphs"][0]["runs"][0]
    tr = o["transform"]
    _, _, _, a = fit(r["text"], r["font"])
    baseline = tr[5] + a * r["size"] * PT
    size, x, y, _ = fit(r["text"], r["font"], baseline=baseline)
    print("Wort %r: %.1f pt -> %.1f pt" % (r["text"], r["size"], size))
    r["size"] = round(size, 2)
    o["transform"] = [tr[0], tr[1], tr[2], tr[3], round(x, 3), round(y, 3)]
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
