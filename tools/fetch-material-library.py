#!/usr/bin/env python
"""Mitgelieferte 3D-Materialbibliothek holen (resources/materials3d).

Fotomaterialien von ambientCG (https://ambientcg.com) und Poly Haven (https://polyhaven.com),
beide CC0. Je Material: color.jpg, normal.jpg (OpenGL), roughness.jpg, metalness.jpg (falls
vorhanden), preview.jpg, meta.json. Dazu HDRI-Umgebungen von Poly Haven (1K, .hdr).

Die Karten werden auf 1024 Bildpunkte gebracht und als JPEG gespeichert, damit das
Installationspaket klein bleibt; grössere Fassungen lädt TANGENTA bei Bedarf selbst herunter.

Aufruf: python tools/fetch-material-library.py [--only ID ...]
"""

import argparse
import io
import json
import os
import shutil
import sys
import urllib.request
import zipfile

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "resources", "materials3d")
UA = {"User-Agent": "TANGENTA"}

# ambientCG: Kennung, deutscher Name, englischer Name, Kategorie, Kachelgrösse mm (0 = aus der API)
AMBIENTCG = [
    ("Metal049A", "Edelstahl poliert", "Polished stainless steel", "metal", 500),
    ("Metal055A", "Stahl gebürstet", "Brushed steel", "metal", 500),
    ("Metal046B", "Schwarzstahl", "Black steel", "metal", 500),
    ("Metal048A", "Messing", "Brass", "metal", 500),
    ("Metal034", "Gold poliert", "Polished gold", "metal", 500),
    ("Metal007", "Bronze", "Bronze", "metal", 500),
    ("Foil002", "Goldfolie", "Gold foil", "metal", 300),
    ("CorrugatedSteel009", "Wellblech", "Corrugated steel", "metal", 1000),
    ("Plastic010", "Kunststoff weiss", "White plastic", "plastic", 300),
    ("Plastic012A", "Kunststoff schwarz matt", "Matte black plastic", "plastic", 300),
    ("Rubber004", "Gummi schwarz", "Black rubber", "plastic", 0),
    ("Marble012", "Marmor Carrara", "Carrara marble", "stone", 1000),
    ("Marble016", "Marmor Nero", "Black marble", "stone", 1000),
    ("Travertine009", "Travertin", "Travertine", "stone", 0),
    ("Onyx013", "Onyx", "Onyx", "stone", 800),
    ("Granite005A", "Granit hell", "Light granite", "stone", 800),
    ("Terrazzo018", "Terrazzo bunt", "Colourful terrazzo", "floor", 800),
    ("Leather037", "Leder rot", "Red leather", "fabric", 400),
    ("Leather034C", "Leder gesteppt", "Quilted leather", "fabric", 0),
    ("Fabric083", "Karostoff", "Checked fabric", "fabric", 200),
    ("Fabric026", "Cord rot", "Red corduroy", "fabric", 300),
    ("Carpet016", "Teppich beige", "Beige carpet", "fabric", 0),
    ("WoodFloor051", "Parkett", "Parquet", "floor", 0),
    ("Paper005", "Papier zerknittert", "Crumpled paper", "other", 400),
    ("Cardboard004", "Wellkarton", "Corrugated cardboard", "other", 300),
]

# Poly Haven: Kennung, deutscher Name, Kategorie (Grösse aus der API)
POLYHAVEN = [
    ("plywood", "Sperrholz", "wood"),
    ("oak_veneer_01", "Eichenfurnier", "wood"),
    ("weathered_brown_planks", "Bretter verwittert", "wood"),
    ("bark_brown_02", "Baumrinde", "nature"),
    ("red_brick_03", "Backsteinmauer", "wall"),
    ("stone_brick_wall_001", "Natursteinmauer", "wall"),
    ("plastered_wall", "Verputzte Wand", "wall"),
    ("concrete_floor_02", "Betonboden", "floor"),
    ("interior_tiles", "Badfliesen", "floor"),
    ("cobblestone_floor_04", "Kopfsteinpflaster", "floor"),
    ("clay_roof_tiles_02", "Dachziegel", "wall"),
    ("rock_face_03", "Fels", "nature"),
    ("sand_01", "Sand", "nature"),
    ("rusty_metal_02", "Rostiges Blech", "metal"),
    ("denim_fabric", "Jeansstoff", "fabric"),
]

# HDRI-Umgebungen: Kennung, deutscher Name, Kategorie
HDRIS = [
    ("studio_small_09", "Kleines Studio", "studio"),
    ("brown_photostudio_02", "Fotostudio warm", "studio"),
    ("photo_studio_loft_hall", "Loft-Studio", "studio"),
    ("studio_small_03", "Studio Softboxen", "studio"),
    ("kloofendal_48d_partly_cloudy_puresky", "Himmel bewölkt", "outdoor"),
    ("spruit_sunrise", "Sonnenaufgang", "outdoor"),
    ("canary_wharf", "Stadt", "outdoor"),
    ("fireplace", "Wohnzimmer mit Kamin", "indoor"),
]

DEFAULT_SIZE = {"metal": 500, "plastic": 300, "stone": 1000, "floor": 1000, "fabric": 300, "other": 400, "wood": 1000}


def get(url):
    req = urllib.request.Request(url, headers=UA)
    with urllib.request.urlopen(req, timeout=120) as r:
        return r.read()


def save_jpeg(data_or_img, path, size=1024, gray=False, quality=88):
    img = data_or_img if isinstance(data_or_img, Image.Image) else Image.open(io.BytesIO(data_or_img))
    img = img.convert("L" if gray else "RGB")
    if max(img.size) > size:
        img.thumbnail((size, size), Image.LANCZOS)
    img.save(path, "JPEG", quality=quality, optimize=True)


def write_meta(folder, meta):
    with open(os.path.join(folder, "meta.json"), "w", encoding="utf-8") as f:
        json.dump(meta, f, ensure_ascii=False, indent=1)


def fetch_ambientcg(asset, de, en, category, size):
    folder = os.path.join(OUT, "materials", "ambientcg_" + asset)
    os.makedirs(folder, exist_ok=True)
    info = json.loads(get("https://ambientcg.com/api/v2/full_json?id=%s&include=dimensionsData" % asset))
    found = info.get("foundAssets", [])
    if not size and found and found[0].get("dimensionX"):
        size = int(found[0]["dimensionX"]) * 10  # cm -> mm
    if not size:
        size = DEFAULT_SIZE.get(category, 500)
    z = zipfile.ZipFile(io.BytesIO(get("https://ambientcg.com/get?file=%s_1K-JPG.zip" % asset)))
    maps = {"_Color.": ("color.jpg", False, 88), "_NormalGL.": ("normal.jpg", False, 92),
            "_Roughness.": ("roughness.jpg", True, 85), "_Metalness.": ("metalness.jpg", True, 85)}
    for name in z.namelist():
        for marker, (target, gray, q) in maps.items():
            if marker in name:
                save_jpeg(z.read(name), os.path.join(folder, target), gray=gray, quality=q)
    save_jpeg(get("https://acg-media.struffelproductions.com/file/ambientCG-Web/media/thumbnail/256-PNG/%s.png" % asset),
              os.path.join(folder, "preview.jpg"), size=256, quality=85)
    write_meta(folder, {"id": "ambientcg:" + asset, "names": {"de": de, "en": en}, "category": category, "source": "ambientCG",
                        "license": "CC0", "url": "https://ambientcg.com/a/" + asset, "size_mm": size, "kind": "material"})


def fetch_polyhaven(asset, de, category, assets):
    folder = os.path.join(OUT, "materials", "polyhaven_" + asset)
    os.makedirs(folder, exist_ok=True)
    files = json.loads(get("https://api.polyhaven.com/files/" + asset))
    maps = {"Diffuse": ("color.jpg", False, 88), "nor_gl": ("normal.jpg", False, 92), "Rough": ("roughness.jpg", True, 85),
            "Metal": ("metalness.jpg", True, 85)}
    for key, (target, gray, q) in maps.items():
        entry = files.get(key, {}).get("1k", {}).get("jpg") or files.get(key, {}).get("1k", {}).get("png")
        if entry:
            save_jpeg(get(entry["url"]), os.path.join(folder, target), gray=gray, quality=q)
    save_jpeg(get("https://cdn.polyhaven.com/asset_img/thumbs/%s.png?width=256&height=256" % asset), os.path.join(folder, "preview.jpg"),
              size=256, quality=85)
    a = assets.get(asset, {})
    dims = a.get("dimensions") or [1000, 1000]
    write_meta(folder, {"id": "polyhaven:" + asset, "names": {"de": de, "en": a.get("name", asset)}, "category": category,
                        "source": "Poly Haven", "license": "CC0", "url": "https://polyhaven.com/a/" + asset,
                        "size_mm": round(float(dims[0])), "kind": "material"})


def fetch_hdri(asset, de, category, assets):
    folder = os.path.join(OUT, "environments", "polyhaven_" + asset)
    os.makedirs(folder, exist_ok=True)
    files = json.loads(get("https://api.polyhaven.com/files/" + asset))
    with open(os.path.join(folder, "environment.hdr"), "wb") as f:
        f.write(get(files["hdri"]["1k"]["hdr"]["url"]))
    save_jpeg(get("https://cdn.polyhaven.com/asset_img/thumbs/%s.png?width=256&height=128" % asset), os.path.join(folder, "preview.jpg"),
              size=256, quality=85)
    a = assets.get(asset, {})
    write_meta(folder, {"id": "polyhaven:" + asset, "names": {"de": de, "en": a.get("name", asset)}, "category": category,
                        "source": "Poly Haven", "license": "CC0", "url": "https://polyhaven.com/a/" + asset, "kind": "environment"})


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", nargs="*")
    a = ap.parse_args()
    os.makedirs(OUT, exist_ok=True)
    tex = json.loads(get("https://api.polyhaven.com/assets?t=textures"))
    hdr = json.loads(get("https://api.polyhaven.com/assets?t=hdris"))
    want = set(a.only or [])
    for asset, de, en, cat, size in AMBIENTCG:
        if not want or asset in want:
            print("ambientCG", asset, flush=True)
            fetch_ambientcg(asset, de, en, cat, size)
    for asset, de, cat in POLYHAVEN:
        if not want or asset in want:
            print("Poly Haven", asset, flush=True)
            fetch_polyhaven(asset, de, cat, tex)
    for asset, de, cat in HDRIS:
        if not want or asset in want:
            print("HDRI", asset, flush=True)
            fetch_hdri(asset, de, cat, hdr)
    with open(os.path.join(OUT, "LICENSE.txt"), "w", encoding="utf-8") as f:
        f.write("Materials and HDRI environments in this folder come from ambientCG (https://ambientcg.com) and\n"
                "Poly Haven (https://polyhaven.com) and are released under CC0 1.0 Universal (public domain).\n"
                "Source of each item: meta.json (\"source\", \"url\").\n")
    total = sum(os.path.getsize(os.path.join(d, f)) for d, _, fs in os.walk(OUT) for f in fs)
    print("Bibliothek: %.1f MB" % (total / 1e6))


if __name__ == "__main__":
    main()
