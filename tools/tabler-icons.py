#!/usr/bin/env python3
"""Symbole für «Einfach» › Elemente › Symbole: Tabler Icons (MIT) kompakt als eine Textdatei.

Aufruf:  python -I tools/tabler-icons.py <tabler-icons-Checkout> <Version> [Ziel]
         Ziel: resources/elements/tabler-icons.tsv (Vorgabe)

Der Checkout ist das offizielle GitHub-Repo tabler/tabler-icons am Tag v<Version> (es genügt der Ordner icons/ und
LICENSE, z. B. «git clone --depth 1 --filter=blob:none --sparse --branch v3.59.0 …» und «git sparse-checkout set icons»).
Je Symbol eine Zeile (Tabulator getrennt):
    Name  Kategorie  Stichwörter (Komma)  Umriss: Pfade mit Kontur  Umriss: gefüllte Pfade  Gefüllt: Pfade
Pfade als SVG-Pfaddaten im 24er-Raster (mehrere Elemente mit «|» getrennt). Kreise, Rechtecke, Linien und Polylinien
werden zu Pfaden. Die Lizenz kommt unverändert nach packaging/LICENSE-TablerIcons.txt.
"""
import pathlib
import re
import shutil
import sys

HEADER = re.compile(r"<!--(.*?)-->", re.S)
ELEMENT = re.compile(r"<(path|circle|rect|line|polyline|polygon|ellipse)\b([^>]*)/?>", re.S)
ATTR = re.compile(r'([\w-]+)="([^"]*)"')


def num(v):
    f = float(v)
    s = ("%.3f" % f).rstrip("0").rstrip(".")
    return s if s not in ("-0", "") else "0"


def to_path(tag, a):
    """Grundform als Pfaddaten"""
    if tag == "path":
        return a.get("d", "")
    if tag == "circle" or tag == "ellipse":
        cx, cy = float(a.get("cx", 0)), float(a.get("cy", 0))
        rx = float(a.get("r", a.get("rx", 0)))
        ry = float(a.get("r", a.get("ry", rx)))
        return "M%s %sa%s %s 0 1 0 %s 0a%s %s 0 1 0 %s 0" % (
            num(cx - rx), num(cy), num(rx), num(ry), num(2 * rx), num(rx), num(ry), num(-2 * rx))
    if tag == "rect":
        x, y = float(a.get("x", 0)), float(a.get("y", 0))
        w, h = float(a.get("width", 0)), float(a.get("height", 0))
        rx = float(a.get("rx", a.get("ry", 0)))
        if rx <= 0:
            return "M%s %sh%sv%sh%sz" % (num(x), num(y), num(w), num(h), num(-w))
        rx = min(rx, w / 2, h / 2)
        return ("M%s %sh%sa%s %s 0 0 1 %s %sv%sa%s %s 0 0 1 %s %sh%sa%s %s 0 0 1 %s %sv%sa%s %s 0 0 1 %s %sz" % (
            num(x + rx), num(y), num(w - 2 * rx), num(rx), num(rx), num(rx), num(rx), num(h - 2 * rx), num(rx), num(rx),
            num(-rx), num(rx), num(-(w - 2 * rx)), num(rx), num(rx), num(-rx), num(-rx), num(-(h - 2 * rx)), num(rx), num(rx),
            num(rx), num(-rx)))
    if tag == "line":
        return "M%s %sL%s %s" % (num(a.get("x1", 0)), num(a.get("y1", 0)), num(a.get("x2", 0)), num(a.get("y2", 0)))
    if tag in ("polyline", "polygon"):
        pts = [p for p in re.split(r"[\s,]+", a.get("points", "").strip()) if p]
        if len(pts) < 4:
            return ""
        d = "M%s %s" % (num(pts[0]), num(pts[1]))
        for i in range(2, len(pts) - 1, 2):
            d += "L%s %s" % (num(pts[i]), num(pts[i + 1]))
        return d + ("z" if tag == "polygon" else "")
    return ""


def compact(d):
    """Pfaddaten ohne überflüssige Leerzeichen"""
    d = re.sub(r"\s+", " ", d.strip())
    d = re.sub(r" ?([MmLlHhVvCcSsQqTtAaZz]) ?", r"\1", d)
    d = re.sub(r" -", "-", d)
    return d


def read_icon(path):
    text = path.read_text(encoding="utf-8")
    meta = {}
    m = HEADER.search(text)
    if m:
        for line in m.group(1).splitlines():
            if ":" in line:
                k, v = line.split(":", 1)
                meta[k.strip()] = v.strip()
    body = text[m.end():] if m else text
    svg = re.search(r"<svg\b([^>]*)>", body, re.S)
    root = dict(ATTR.findall(svg.group(1))) if svg else {}
    root_fill = root.get("fill", "none")
    stroke, fill = [], []
    for tag, attrs in ELEMENT.findall(body):
        a = dict(ATTR.findall(attrs))
        d = compact(to_path(tag, a))
        if not d:
            continue
        own_fill = a.get("fill", root_fill)
        if own_fill not in ("none", ""):
            fill.append(d)
        else:
            stroke.append(d)
    tags = meta.get("tags", "").strip()
    if tags.startswith("[") and tags.endswith("]"):
        tags = tags[1:-1]
    tags = ",".join(t.strip().strip('"').strip("'") for t in tags.split(",") if t.strip())
    category = meta.get("category", "").strip().strip('"')
    return category, tags, stroke, fill


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    src = pathlib.Path(sys.argv[1])
    version = sys.argv[2]
    root = pathlib.Path(__file__).resolve().parent.parent
    target = pathlib.Path(sys.argv[3]) if len(sys.argv) > 3 else root / "resources" / "elements" / "tabler-icons.tsv"
    outline = {p.stem: p for p in sorted((src / "icons" / "outline").glob("*.svg"))}
    filled = {p.stem: p for p in sorted((src / "icons" / "filled").glob("*.svg"))}
    rows = []
    for name in sorted(set(outline) | set(filled)):
        category, tags, o_stroke, o_fill, f_fill = "", "", [], [], []
        if name in outline:
            category, tags, o_stroke, o_fill = read_icon(outline[name])
        if name in filled:
            c2, t2, s2, f2 = read_icon(filled[name])
            category = category or c2
            tags = tags or t2
            f_fill = f2 + s2
        for field in (category, tags):
            assert "\t" not in field and "\n" not in field
        rows.append("\t".join([name, category, tags, "|".join(o_stroke), "|".join(o_fill), "|".join(f_fill)]))
    target.parent.mkdir(parents=True, exist_ok=True)
    with open(target, "w", encoding="utf-8", newline="\n") as f:
        f.write("# Tabler Icons %s (MIT-Lizenz, (c) Paweł Kuna) https://github.com/tabler/tabler-icons - "
                "erzeugt mit tools/tabler-icons.py\n" % version)
        f.write("# Name\tKategorie\tStichwörter\tUmriss (Kontur)\tUmriss (gefüllt)\tGefüllt\n")
        for r in rows:
            f.write(r + "\n")
    lic = src / "LICENSE"
    if lic.exists():
        shutil.copyfile(lic, root / "packaging" / "LICENSE-TablerIcons.txt")
    print("%d Symbole (%d Umriss, %d gefüllt) -> %s (%d Bytes)" % (
        len(rows), len(outline), len(filled), target, target.stat().st_size))
    return 0


if __name__ == "__main__":
    sys.exit(main())
