#!/usr/bin/env python3
"""Wandelt die Etikettenvorlagen von gLabels (templates/*.xml, MIT-Lizenz) in resources/labels/labels.json.

Aufruf:  py -I tools/convert-label-templates.py <ordner-mit-den-xml-dateien> [ausgabe.json]

Quelle: https://github.com/jimevins/glabels-qt (Ordner templates/), Lizenztext siehe
resources/labels/LICENSE-glabels-templates.txt. Das Skript ist wiederholbar: gleiche Eingabe, gleiche Ausgabe.

Aufgenommen werden Bogen-Etiketten (rechteckig mit Eckenradius, rund, oval, CD/DVD) und Rollen mit fester
Etikettengrösse (als 1 x 1 mit Bogen = Etikett). Weggelassen werden Endlosrollen, freie Pfade und Bögen mit
verschieden grossen Etiketten. Aliase (equiv) werden aufgelöst, Einheiten (pt, in, mm, cm, pc) nach mm umgerechnet.
Gleiche Geometrie derselben Marke steht nur einmal, mit der Liste der Artikelnummern.
"""
import glob
import json
import os
import re
import sys
import xml.etree.ElementTree as ET

UNITS = {"mm": 1.0, "cm": 10.0, "in": 25.4, "pt": 25.4 / 72.0, "pc": 25.4 / 6.0, "": 25.4 / 72.0}

# Anzeigename der Marke (gLabels-Kennung -> Anzeige)
BRANDS = {"Zweckform": "Avery Zweckform", "PEARL": "Pearl", "Worldlabel": "WorldLabel", "Apli": "APLI"}

# Beschreibungen auf Deutsch (Rest bleibt englisch)
DESC = {
    "Rectangular labels": "Rechteckige Etiketten", "CD/DVD labels": "CD/DVD-Etiketten", "Round labels": "Runde Etiketten",
    "Address labels": "Adressetiketten", "Shipping labels": "Versandetiketten", "Bottle/jar labels": "Flaschen- und Glasetiketten",
    "Business cards": "Visitenkarten", "Mailing labels": "Versandetiketten", "Square labels": "Quadratische Etiketten",
    "Elliptical labels": "Ovale Etiketten", "Multipurpose labels": "Universaletiketten", "Full-page labels": "Ganzseitige Etiketten",
    "Return address labels": "Absenderetiketten", "Photo labels": "Fotoetiketten", "File folder labels": "Ordneretiketten",
    "Diskette labels": "Diskettenetiketten", "CD/DVD labels (disc only)": "CD/DVD-Etiketten (nur Scheibe)",
    "Continuous label tape": "Endlos-Etikettenband", "Arch file labels": "Ordnerrückenetiketten", "Video tape spine labels": "Videokassetten-Rückenetiketten",
    "Name badge labels": "Namensschilder", "Medical chart labels": "Krankenakten-Etiketten", "Floppy disk labels": "Diskettenetiketten",
    "Divider labels": "Registeretiketten", "Video tape face labels": "Videokassetten-Frontetiketten", "Tube labels": "Röhrchenetiketten",
    "Lever arch file labels": "Ordnerrückenetiketten", "CD/DVD insert": "CD/DVD-Einleger", "Target stickers": "Zielscheiben-Aufkleber",
    "Mini labels": "Mini-Etiketten", "Full-page labels with back slit": "Ganzseitige Etiketten mit Rückenschlitz",
    "CD/DVD labels (disc labels)": "CD/DVD-Etiketten (Scheibe)", "Barcode labels": "Barcode-Etiketten", "Window stickers": "Fensteraufkleber",
    "Passport photo labels": "Passfoto-Etiketten", "Mini CD/DVD labels": "Mini-CD/DVD-Etiketten", "Membership cards": "Mitgliederkarten",
    "Large address labels": "Grosse Adressetiketten", "Greeting cards": "Grusskarten", "Filing labels": "Ablageetiketten",
    "DVD insert": "DVD-Einleger", "Business card CD labels": "Visitenkarten-CD-Etiketten", "SD card labels": "SD-Karten-Etiketten",
    "Nutritional labels": "Nährwertetiketten", "Metal tin container labels": "Dosenetiketten", "Labels": "Etiketten", "ID labels": "Ausweisetiketten",
    "Hanging folder labels": "Hängemappen-Etiketten", "Full face CD/DVD labels": "CD/DVD-Etiketten (ganze Fläche)",
    "Foldable business cards": "Faltbare Visitenkarten", "Digital video labels": "Digitalvideo-Etiketten", "Cassette labels": "Kassettenetiketten",
    "Candy labels": "Süsswaren-Etiketten", "Candle labels": "Kerzenetiketten", "CD/DVD insert (front)": "CD/DVD-Einleger (vorne)",
    "CD/DVD insert (back)": "CD/DVD-Einleger (hinten)", "CD/DVD booklet": "CD/DVD-Booklet", "Arch file inserts": "Ordnerrücken-Einlagen",
    "Zip disc labels": "Zip-Disk-Etiketten", "Zip disc insert": "Zip-Disk-Einleger", "Video-8 insert": "Video-8-Einleger",
    "Video labels (face only)": "Videoetiketten (nur Front)", "VHS-C insert": "VHS-C-Einleger", "VHS labels": "VHS-Etiketten",
    "VHS insert": "VHS-Einleger", "VHS face labels": "VHS-Frontetiketten", "Triangular labels": "Dreieckige Etiketten",
    "Trapezoid labels": "Trapezförmige Etiketten", "Tent cards": "Tischkarten", "Seal labels": "Siegeletiketten",
    "Printable mousepad": "Bedruckbares Mauspad", "Postage stamp labels": "Briefmarkenetiketten", "Post cards": "Postkarten",
    "Paper hole reinforcement labels": "Lochverstärker", "Name plates": "Namensschilder", "Mini address labels": "Mini-Adressetiketten",
    "Mini Disc labels": "MiniDisc-Etiketten", "Magnet stickers": "Magnetaufkleber", "Large round labels": "Grosse runde Etiketten",
    "Large arch file labels": "Grosse Ordnerrückenetiketten", "Index cards": "Karteikarten", "Flyer paper": "Flyerpapier",
    "File labels": "Ablageetiketten", "Digital media labels": "Datenträgeretiketten", "DLT labels": "DLT-Etiketten",
    "Correction labels": "Korrekturetiketten", "Coffee and tea labels": "Kaffee- und Teeetiketten", "Classification labels": "Ordnungsetiketten",
    "CD/DVD tray": "CD/DVD-Tray", "CD/DVD spine labels": "CD/DVD-Rückenetiketten", "CD/DVD labels (spine only)": "CD/DVD-Rückenetiketten",
    "CD/DVD labels (spine labels)": "CD/DVD-Rückenetiketten", "CD/DVD labels (rectangles)": "CD/DVD-Etiketten (rechteckig)",
    "CD/DVD center hub labels": "CD/DVD-Mittelring-Etiketten", "CD/DVD case labels": "CD/DVD-Hüllenetiketten", "CD/DVD case booklet": "CD/DVD-Hüllen-Booklet",
    "CD/DVD case (upside down)": "CD/DVD-Hülle (kopfstehend)", "CD/DVD case (rightside up)": "CD/DVD-Hülle (aufrecht)",
    "Business card size labels": "Etiketten im Visitenkartenformat", "Bookplate labels": "Exlibris-Etiketten",
}

# Kategorie-Kennungen von gLabels -> Kurzcodes (Anzeige in Labels.cpp)
CATS = {"round-label": "ro", "elliptical-label": "el", "square-label": "sq", "rectangle-label": "re", "business-card": "bc",
        "name-badge": "nb", "media": "me", "mail": "ma", "foldable": "fo", "photo": "ph", "filing": "fi", "card": "ca"}

stats = {"templates": 0, "skipped_continuous": 0, "skipped_path": 0, "skipped_mixed": 0, "skipped_fit": 0,
         "skipped_overlap": 0, "skipped_other": 0}


def mm(value, default=0.0):
    """Zahl mit Einheit nach mm (ohne Einheit: pt)."""
    if value is None:
        return default
    m = re.fullmatch(r"\s*(-?[0-9.]+(?:e-?[0-9]+)?)\s*([a-z]*)\s*", value)
    if not m:
        if value.strip() in UNITS:   # Tippfehler der Quelle (round="in"): Zahl fehlt, also 0
            return default
        raise ValueError("Zahl nicht lesbar: " + value)
    return float(m.group(1)) * UNITS[m.group(2)]


def r3(x):
    v = round(x + 0.0, 3)
    return int(v) if v == int(v) else v


def load_paper(folder):
    sizes = {}
    for p in ET.parse(os.path.join(folder, "paper-sizes.xml")).getroot():
        sizes[p.get("id")] = (mm(p.get("width")), mm(p.get("height")))
    return sizes


def parse_label(el, tpl, paper):
    """Ein Label-*-Element -> Beschreibung der Form und Raster; None = weglassen."""
    tag = el.tag
    kind = {"Label-rectangle": "r", "Label-round": "o", "Label-ellipse": "e", "Label-cd": "d"}.get(tag)
    if kind is None:
        stats["skipped_continuous" if tag == "Label-continuous" else "skipped_path"] += 1
        return None
    out = {"kind": kind}
    if kind == "r":
        out["w"], out["h"] = mm(el.get("width")), mm(el.get("height"))
        out["rc"] = mm(el.get("round"))
    elif kind == "o":
        radius = mm(el.get("radius"))
        out["w"] = out["h"] = 2 * radius
    elif kind == "e":
        out["w"], out["h"] = mm(el.get("width")), mm(el.get("height"))
    else:
        radius = mm(el.get("radius"))
        out["ra"] = radius
        out["w"] = mm(el.get("width"), 2 * radius)
        out["h"] = mm(el.get("height"), 2 * radius)
        out["ho"] = mm(el.get("hole"))
    grids = []
    for lay in el.findall("Layout"):
        grids.append([int(lay.get("nx", 1)), int(lay.get("ny", 1)), mm(lay.get("x0")), mm(lay.get("y0")),
                      mm(lay.get("dx")), mm(lay.get("dy"))])
    if not grids:
        return None
    out["grids"] = grids
    return out


def origins(grids):
    for nx, ny, x0, y0, dx, dy in grids:
        for j in range(ny):
            for i in range(nx):
                yield x0 + i * dx, y0 + j * dy


def convert(folder):
    paper = load_paper(folder)
    raw = {}   # (brand, part) -> Template-Element
    order = []
    for f in sorted(glob.glob(os.path.join(folder, "*-templates.xml"))):
        for t in ET.parse(f).getroot().findall("Template"):
            key = (t.get("brand"), t.get("part"))
            if key not in raw:
                raw[key] = t
                order.append(key)
    entries = {}   # Geometrieschlüssel -> Eintrag
    for key in order:
        brand, part = key
        t = raw[key]
        seen = set()
        while t.get("equiv") is not None and (brand, t.get("equiv")) in raw and (brand, t.get("equiv")) not in seen:
            seen.add((brand, t.get("equiv")))
            t = raw[(brand, t.get("equiv"))]
        if t.get("equiv") is not None:
            stats["skipped_other"] += 1
            continue
        stats["templates"] += 1
        labels = [parse_label(el, t, paper) for el in t if el.tag.startswith("Label-")]
        if not labels or any(l is None for l in labels):
            continue
        first = labels[0]
        grids = list(first["grids"])
        mixed = False
        for other in labels[1:]:
            same = all(abs(first.get(k, 0) - other.get(k, 0)) < 0.01 for k in ("w", "h", "rc", "ra", "ho")) and first["kind"] == other["kind"]
            if not same:
                mixed = True
            grids += other["grids"]
        if mixed:
            stats["skipped_mixed"] += 1
            continue
        size = t.get("size")
        if size == "roll":
            sheet = (first["w"], first["h"])
        elif size == "other":
            sheet = (mm(t.get("width")), mm(t.get("height")))
        elif size in paper:
            sheet = paper[size]
        else:
            stats["skipped_other"] += 1
            continue
        # Fest gerundetes Raster: Teilung muss die Etiketten tragen
        w, h = first["w"], first["h"]
        ok = True
        for nx, ny, x0, y0, dx, dy in grids:
            if (nx > 1 and dx < w - 0.05) or (ny > 1 and dy < h - 0.05):
                ok = False
        if not ok:
            stats["skipped_overlap"] += 1
            continue
        pts = list(origins(grids))
        tol = 0.6
        if any(x < -tol or y < -tol or x + w > sheet[0] + tol or y + h > sheet[1] + tol for x, y in pts):
            stats["skipped_fit"] += 1
            continue
        cats = []
        for m in t.findall("Meta"):
            c = CATS.get(m.get("category"))
            if c and c not in cats:
                cats.append(c)
        desc = t.get("_description") or t.get("description") or ""
        desc = DESC.get(desc, desc)
        maker = BRANDS.get(brand, brand)
        sheet_key = next((k for k in ("A4", "US-Letter", "A5", "A6", "A3") if k == size), None)
        entry = {"m": maker}
        if desc:
            entry["d"] = desc
        if cats:
            entry["c"] = " ".join(cats)
        if size == "roll":
            entry["s"] = "roll"
        elif sheet_key:
            entry["s"] = {"US-Letter": "Letter"}.get(sheet_key, sheet_key)
        else:
            entry["s"] = [r3(sheet[0]), r3(sheet[1])]
        if first["kind"] != "r":
            entry["f"] = first["kind"]
        entry["w"], entry["h"] = r3(w), r3(h)
        if first.get("rc"):
            entry["rc"] = r3(first["rc"])
        if first["kind"] == "d":
            entry["ra"] = r3(first["ra"])
            entry["ho"] = r3(first["ho"])
        entry["g"] = [[g[0], g[1], r3(g[2]), r3(g[3]), r3(g[4]), r3(g[5])] for g in grids]
        gk = json.dumps({k: v for k, v in entry.items()}, sort_keys=True)
        if gk in entries:
            entries[gk]["p"].append(part)
        else:
            entry["p"] = [part]
            entries[gk] = entry
    return list(entries.values())


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    folder = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "resources", "labels", "labels.json")
    items = convert(folder)
    items.sort(key=lambda e: (e["m"].lower(), e["p"][0]))
    doc = {"v": 1, "source": "gLabels template database (MIT), https://github.com/jimevins/glabels-qt", "labels": items}
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(doc, fh, ensure_ascii=False, separators=(",", ":"))
        fh.write("\n")
    parts = sum(len(e["p"]) for e in items)
    makers = len({e["m"] for e in items})
    print("Einträge:", len(items), "Artikelnummern:", parts, "Hersteller:", makers, stats)
    return 0


if __name__ == "__main__":
    sys.exit(main())
