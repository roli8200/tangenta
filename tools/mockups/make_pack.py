"""Mockup-Bibliothek schreiben (resources/mockups/mockups.tgm).

Liest die aufbereiteten Fotos von process.py (<Arbeitsordner>/out/<name>.jpg, <name>-mask.png, <name>.json) und schreibt
die Datei im Format von src/core/MockupLibrary.cpp:
  "TGMOCKUP" | u32 Version (1) | u32 Länge des Verzeichnisses | Verzeichnis (JSON, qCompress) | Fotos und Masken
Aufruf: py make_pack.py <arbeitsordner> <ziel.tgm> [name ...]   (ohne Namen: alle in out/, ausser denen in skip.txt)
"""
import json
import os
import struct
import sys
import zlib

SECTION = {"print": "print", "dev": "devices", "wear": "apparel", "pack": "packaging", "wall": "wall"}
ORDER = ["print", "devices", "apparel", "packaging", "wall"]


def main():
    work, target = sys.argv[1], sys.argv[2]
    out = os.path.join(work, "out")
    names = sys.argv[3:]
    if not names:
        skip = set()
        sk = os.path.join(work, "skip.txt")
        if os.path.exists(sk):
            skip = {l.strip() for l in open(sk, encoding="utf-8") if l.strip() and not l.startswith("#")}
        names = sorted(f[:-5] for f in os.listdir(out) if f.endswith(".json") and f[:-5] not in skip)
    items = []
    blobs = bytearray()
    for name in names:
        meta = json.load(open(os.path.join(out, name + ".json"), encoding="utf-8"))
        photo = open(os.path.join(out, name + ".jpg"), "rb").read()
        mask = open(os.path.join(out, name + "-mask.png"), "rb").read()
        section = meta.get("section") or SECTION[name.split("-")[0]]
        surfaces = []
        for s in meta["surfaces"]:
            e = {"kind": s["kind"], "quad": s["quad"], "aspect": round(float(s["aspect"]), 4)}
            if s["kind"] == "cyl":
                e["topMid"] = s["topMid"]
                e["bottomMid"] = s["bottomMid"]
                e["arc"] = s.get("arc", 0.75)
            t = s.get("tint")
            if t and any(abs(v - 1) > 0.004 for v in t):
                e["tint"] = "#%02x%02x%02x" % tuple(max(0, min(255, round(255 * v / max(t)))) for v in t)
            surfaces.append(e)
        item = {"id": name, "section": section, "w": meta["width"], "h": meta["height"],
                "photo": [len(blobs), len(photo)]}
        blobs += photo
        item["mask"] = [len(blobs), len(mask)]
        blobs += mask
        item["surfaces"] = surfaces
        items.append(item)
    items.sort(key=lambda i: ORDER.index(i["section"]))
    raw = json.dumps({"version": 1, "items": items}, separators=(",", ":")).encode("utf-8")
    index = struct.pack(">I", len(raw)) + zlib.compress(raw, 9)  # wie qCompress
    with open(target, "wb") as f:
        f.write(b"TGMOCKUP")
        f.write(struct.pack("<II", 1, len(index)))
        f.write(index)
        f.write(blobs)
    print(len(items), "Mockups,", os.path.getsize(target), "Bytes ->", target)


if __name__ == "__main__":
    main()
