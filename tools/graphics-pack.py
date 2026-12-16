#!/usr/bin/env python3
"""Grafiken für «Einfach» › Elemente › Grafiken: drei freie Sammlungen als ein komprimiertes Datenpaket neben dem Programm.

Aufruf:  python -I tools/graphics-pack.py <Fluent-Checkout> <OpenMoji-Ordner> <Simple-Icons-Ordner> [Ziel]
         Ziel: resources/graphics/graphics.pack (Vorgabe)

Quellen (nur die offiziellen Repositorys bzw. Releases, ROKA 15.12.2026):
  Microsoft Fluent Emoji (MIT)    git clone --filter=blob:none --no-checkout https://github.com/microsoft/fluentui-emoji.git
                                  sparse-checkout (non-cone): /assets/**/metadata.json, /assets/**/Color/, /assets/**/Flat/
                                  Stand FLUENT_COMMIT; die 3D-Fassung (PNG, 54 MB) und High Contrast bleiben weg,
                                  Hauttöne nur «Default».
  OpenMoji (CC BY-SA 4.0)         Release OPENMOJI_VERSION: openmoji-svg-color.zip, dazu data/openmoji.json und
                                  LICENSE.txt vom selben Tag; Hautton-Varianten, Bausteine (component) und zwei Extras mit
                                  lebenden Personen (OPENMOJI_SKIP) bleiben weg.
  Simple Icons (CC0 1.0)          Quellarchiv des Tags SIMPLE_ICONS_VERSION (icons/, data/simple-icons.json,
                                  LICENSE.md); Marken mit einer eigenen Lizenz nur, wenn sie zur GPLv3 passt (LICENSES_OK).

Die SVG-Dateien kommen unverändert ins Paket (Änderungen wie die Markenfarbe erst beim Einfügen). Aufbau:
    8 Byte  «TGFXPACK»
    4 Byte  Version (1, big endian)
    4 Byte  Länge des Inhaltsverzeichnisses (n)
    n Byte  Inhaltsverzeichnis: qCompress (4 Byte Länge big endian + zlib) einer UTF-8-Textdatei mit Tabulatoren
    dann    Blöcke: je qCompress mehrerer aufeinanderfolgender SVG-Dateien (bis BLOCK Byte), einzeln lesbar
Inhaltsverzeichnis, je Zeile:
    S  Sammlung  Name  Version  Lizenz  Adresse
    B  Versatz ab dem Ende des Verzeichnisses (16 + n)  Länge (komprimiert)
    E  Sammlung  Schlüssel  Block  Versatz im Block  Länge  Rang  Gruppe  Untergruppe  Name  Stichwörter  Zusatz
Sammlungen: fc = Fluent Color, ff = Fluent Flat, om = OpenMoji, si = Simple Icons. Schlüssel: Codepunkte in Hex mit «-»
(ohne FE0F) bzw. der Slug der Marke. Gruppe/Untergruppe: Unicode (aus openmoji.json, auch für Fluent). Zusatz: bei si
die Markenfarbe und eine Lizenz, falls nicht CC0. Dazu schreibt das Skript packaging/LICENSE-SimpleIcons.txt (CC0 und die
Liste der Marken mit eigener Lizenz) und gibt die Grössen aus.
"""
import io
import json
import os
import pathlib
import re
import struct
import sys
import unicodedata
import zipfile
import zlib

FLUENT_COMMIT = "1ffb34c752ecf5d402f04cfb4b392c77f57c54bc"
OPENMOJI_VERSION = "17.0.0"
SIMPLE_ICONS_VERSION = "16.41.0"
BLOCK = 64 * 1024
# Lizenzen einzelner Marken, die mit der GPLv3 des Programms zusammen weitergegeben werden dürfen (keine «NC», «ND»,
# keine eigenen Bedingungen, keine älteren CC-BY(-SA)-Fassungen)
LICENSES_OK = {"CC0-1.0", "MIT", "Apache-2.0", "BSD-3-Clause", "Unlicense", "CC-BY-4.0", "CC-BY-SA-4.0",
               "GPL-3.0-only", "GPL-3.0-or-later", "GPL-2.0-or-later", "MPL-2.0"}

FLUENT_GROUPS = {"Smileys & Emotion": "smileys-emotion", "People & Body": "people-body", "Animals & Nature": "animals-nature",
                 "Food & Drink": "food-drink", "Travel & Places": "travel-places", "Activities": "activities",
                 "Objects": "objects", "Symbols": "symbols", "Flags": "flags"}

# OpenMoji-Extras mit lebenden Personen des öffentlichen Lebens: nicht in eine Grafiksammlung für alle
OPENMOJI_SKIP = {"trump", "greta thunberg"}

SLUG_REPLACEMENTS = {"+": "plus", ".": "dot", "&": "and", "đ": "d", "ħ": "h", "ı": "i", "ĸ": "k", "ŀ": "l", "ł": "l",
                     "ß": "ss", "ŧ": "t", "ø": "o"}


def clean(text):
    return re.sub(r"[\t\r\n]+", " ", str(text or "")).strip()


def hexkey(code):
    """«1f44d 1f3fb», «1F600-FE0F» -> «1F44D-1F3FB», «1F600»"""
    parts = [p for p in re.split(r"[\s\-_]+", code.strip().upper()) if p and p != "FE0F"]
    return "-".join(parts)


def slug_of(title):
    t = title.lower()
    t = "".join(SLUG_REPLACEMENTS.get(c, c) for c in t)
    t = unicodedata.normalize("NFD", t)
    return re.sub(r"[^a-z0-9]", "", t)


def load_openmoji(folder):
    data = json.loads((folder / "openmoji.json").read_text(encoding="utf-8"))
    zipped = zipfile.ZipFile(folder / "openmoji-svg-color.zip")
    names = {pathlib.PurePosixPath(n).name.upper(): n for n in zipped.namelist() if n.lower().endswith(".svg")}
    meta, entries = {}, []
    for e in data:
        key = hexkey(e["hexcode"])
        info = {"group": e["group"], "subgroup": e["subgroups"], "order": int(e.get("order") or 0) or 900000,
                "name": clean(e["annotation"]), "tags": clean(", ".join(x for x in (e.get("tags"), e.get("openmoji_tags")) if x))}
        meta.setdefault(key, info)
        if e.get("skintone") or e["group"] == "component" or info["name"].lower() in OPENMOJI_SKIP:
            continue
        file = names.get(e["hexcode"].upper() + ".SVG")
        if not file:
            print("OpenMoji: Datei fehlt für", e["hexcode"], file=sys.stderr)
            continue
        entries.append(dict(info, coll="om", key=key, svg=zipped.read(file), extra=""))
    return meta, entries


def load_fluent(root, meta):
    entries = []
    assets = root / "assets"
    for folder in sorted(assets.iterdir()):
        m = json.loads((folder / "metadata.json").read_text(encoding="utf-8"))
        key = hexkey(m["unicode"])
        info = meta.get(key, {})
        base = folder / "Default" if (folder / "Default").is_dir() else folder
        for style, coll in (("Color", "fc"), ("Flat", "ff")):
            files = sorted((base / style).glob("*.svg")) if (base / style).is_dir() else []
            if not files:
                print("Fluent: keine Datei", folder.name, style, file=sys.stderr)
                continue
            words = [w for w in m.get("keywords", []) if w]
            entries.append({"coll": coll, "key": key, "svg": files[0].read_bytes(),
                            "group": info.get("group") or FLUENT_GROUPS.get(m.get("group"), "symbols"),
                            "subgroup": info.get("subgroup", ""), "order": info.get("order", 900000),
                            "name": clean(m.get("cldr") or folder.name), "tags": clean(", ".join(words)), "extra": ""})
    return entries


def load_simple_icons(root):
    data = json.loads((root / "data" / "simple-icons.json").read_text(encoding="utf-8"))
    entries, licensed, skipped = [], [], []
    for e in data:
        lic = (e.get("license") or {}).get("type", "")
        slug = e.get("slug") or slug_of(e["title"])
        if lic and lic not in LICENSES_OK:
            skipped.append((e["title"], lic))
            continue
        path = root / "icons" / (slug + ".svg")
        if not path.is_file():
            print("Simple Icons: Datei fehlt", slug, file=sys.stderr)
            continue
        aliases = e.get("aliases") or {}
        words = list(aliases.get("aka", []))
        for d in aliases.get("dup", []):
            words.append(d.get("title", ""))
        for v in (aliases.get("loc") or {}).values():
            words.append(v)
        extra = e["hex"].upper()
        if lic and lic != "CC0-1.0":
            extra += " " + lic
            licensed.append((e["title"], lic, e.get("source", ""), (e.get("license") or {}).get("url", "")))
        entries.append({"coll": "si", "key": slug, "svg": path.read_bytes(), "group": "brand", "subgroup": "",
                        "order": 0, "name": clean(e["title"]), "tags": clean(", ".join(w for w in words if w)), "extra": extra})
    entries.sort(key=lambda x: x["name"].lower())
    return entries, licensed, skipped


def qcompress(data):
    return struct.pack(">I", len(data)) + zlib.compress(data, 9)


def write_pack(target, sources, entries):
    blocks, current, lines = [], [], []
    size = 0
    for e in entries:
        if current and (size + len(e["svg"]) > BLOCK or current[-1]["coll"] != e["coll"]):
            blocks.append(current)
            current, size = [], 0
        current.append(e)
        size += len(e["svg"])
    if current:
        blocks.append(current)
    payload = []
    for b, members in enumerate(blocks):
        raw = io.BytesIO()
        for e in members:
            e["block"], e["offset"], e["length"] = b, raw.tell(), len(e["svg"])
            raw.write(e["svg"])
        payload.append(qcompress(raw.getvalue()))
    for s in sources:
        lines.append("S\t" + "\t".join(clean(x) for x in s))
    index_entries = []
    for e in entries:
        index_entries.append("E\t" + "\t".join(str(x) for x in (
            e["coll"], e["key"], e["block"], e["offset"], e["length"], e["order"], e["group"], e["subgroup"], e["name"],
            e["tags"], e["extra"])))

    # Versatz der Blöcke ab dem Ende des Verzeichnisses (hängt so nicht von dessen komprimierter Länge ab)
    offsets, pos = [], 0
    for p in payload:
        offsets.append(pos)
        pos += len(p)
    text = "#TGFX 1\n" + "\n".join(lines + ["B\t%d\t%d" % (o, len(p)) for o, p in zip(offsets, payload)] + index_entries) + "\n"
    index = qcompress(text.encode("utf-8"))
    with open(target, "wb") as f:
        f.write(b"TGFXPACK" + struct.pack(">II", 1, len(index)) + index)
        for p in payload:
            f.write(p)
    return len(index), len(blocks)


def write_simple_icons_license(root, target, licensed, skipped, count):
    cc0 = (root / "LICENSE.md").read_text(encoding="utf-8")
    out = ["Simple Icons %s (https://simpleicons.org, https://github.com/simple-icons/simple-icons)" % SIMPLE_ICONS_VERSION,
           "",
           "In TANGENTA: «Einfach» › Elemente › Grafiken › «Logos und Social Media» (%d Marken, Datei graphics/graphics.pack)." % count,
           "Die Sammlung steht unter CC0 1.0 (Text unten). Die Logos sind Marken ihrer Inhaber: Wer ein Logo verwendet,",
           "beachtet die Richtlinien der Marke (siehe DISCLAIMER.md der Sammlung). Marken mit einer eigenen Lizenz, die nicht",
           "zur GNU GPL v3 passt (nicht kommerziell, keine Bearbeitung, eigene Bedingungen, ältere CC-BY-Fassungen), sind nicht",
           "enthalten (%d)." % len(skipped),
           "",
           "Marken mit eigener Lizenz (Titel, Lizenz, Quelle):", ""]
    for title, lic, source, url in sorted(licensed, key=lambda x: x[0].lower()):
        out.append("  %s - %s - %s%s" % (title, lic, source, (" - " + url) if url else ""))
    out += ["", "-" * 78, "", cc0]
    pathlib.Path(target).write_text("\n".join(out), encoding="utf-8", newline="\n")


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    fluent, openmoji, simple = (pathlib.Path(a) for a in sys.argv[1:4])
    repo = pathlib.Path(__file__).resolve().parent.parent
    target = pathlib.Path(sys.argv[4]) if len(sys.argv) > 4 else repo / "resources" / "graphics" / "graphics.pack"
    meta, om = load_openmoji(openmoji)
    fl = load_fluent(fluent, meta)
    si, licensed, skipped = load_simple_icons(simple)
    fc = [e for e in fl if e["coll"] == "fc"]
    ff = [e for e in fl if e["coll"] == "ff"]
    for part in (fc, ff, om):
        part.sort(key=lambda e: (e["order"], e["key"]))
    sources = [("fc", "Microsoft Fluent Emoji (Color)", FLUENT_COMMIT[:10], "MIT", "https://github.com/microsoft/fluentui-emoji"),
               ("ff", "Microsoft Fluent Emoji (Flat)", FLUENT_COMMIT[:10], "MIT", "https://github.com/microsoft/fluentui-emoji"),
               ("om", "OpenMoji", OPENMOJI_VERSION, "CC BY-SA 4.0", "https://openmoji.org"),
               ("si", "Simple Icons", SIMPLE_ICONS_VERSION, "CC0 1.0", "https://simpleicons.org")]
    entries = fc + ff + om + si
    target.parent.mkdir(parents=True, exist_ok=True)
    index_size, block_count = write_pack(target, sources, entries)
    write_simple_icons_license(simple, repo / "packaging" / "LICENSE-SimpleIcons.txt", licensed, skipped, len(si))
    raw = sum(len(e["svg"]) for e in entries)
    print("Fluent Color %d, Fluent Flat %d, OpenMoji %d, Simple Icons %d (ausgelassen: %d mit unpassender Lizenz)"
          % (len(fc), len(ff), len(om), len(si), len(skipped)))
    print("SVG %.1f MB -> Paket %.2f MB (Verzeichnis %.0f KB, %d Blöcke): %s"
          % (raw / 1e6, target.stat().st_size / 1e6, index_size / 1e3, block_count, target))
    return 0


if __name__ == "__main__":
    sys.exit(main())
