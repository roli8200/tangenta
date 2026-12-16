# Velo-Skizze mit dem Gruss in der Sprache der Vorlage einsetzen (Gutschein Velowerkstatt, Sprache: it).
# Die deutsche Vorlage zeigt im Bild «Velo-Skizze» den eingezeichneten Schriftzug «Gute Fahrt!». «texts.py apply»
# kopiert dieses Bild unverändert; dieses Skript ersetzt es durch Buono-regalo-Officina-bici.velo-skizze.jpg («Buona strada!», gleiches Bild,
# gleiche Pixelmasse, nur der Schriftzug neu; erzeugt am 08.12.2026 mit gpt-image-2 und von Hand eingepasst).
# Nach «texts.py apply» und vor «tangenta --template-refresh … --compare …» ausführen:
#   python -I <dieses Skript> packaging/templates/it/Buoni-e-attestati/Buono-regalo-Officina-bici.vte
import hashlib
import json
import os
import sys
import zipfile

OLD_KEY = "18a30313982e9d8fd2bf5907a38eb88c2034cea7"  # Bild der deutschen Vorlage («Gute Fahrt!»)
IMAGE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "Buono-regalo-Officina-bici.velo-skizze.jpg")


def main(path):
    data = open(IMAGE, "rb").read()
    key = hashlib.sha1(data).hexdigest()  # TANGENTA bildet den Schlüssel aus dem Inhalt
    with zipfile.ZipFile(path) as z:
        items = [(i, z.read(i.filename)) for i in z.infolist()]
    doc = json.loads(next(d for i, d in items if i.filename == "document.json"))
    hits = []

    def walk(n):
        if n.get("type") == "image" and n.get("image") == OLD_KEY:
            n["image"] = key
            hits.append(n.get("id"))
        for c in n.get("children", []):
            walk(c)
    walk(doc["root"])
    if not hits:
        print("Bild der deutschen Vorlage nicht gefunden (schon ersetzt?)")
        return 1
    tmp = path + ".tmp"
    with zipfile.ZipFile(tmp, "w") as z:
        for info, d in items:
            name = info.filename
            if name == "images/" + OLD_KEY + ".jpg":
                name, d = "images/" + key + ".jpg", data
            elif name == "document.json":
                d = (json.dumps(doc, ensure_ascii=False, indent=4) + "\n").encode("utf-8")
            out = zipfile.ZipInfo(name, date_time=info.date_time)
            out.compress_type = info.compress_type  # Bilder bleiben unkomprimiert
            out.external_attr = info.external_attr
            z.writestr(out, d)
    os.replace(tmp, path)
    print(path + ": Velo-Skizze " + OLD_KEY[:8] + " -> " + key[:8] + " (Objekt " + ", ".join(hits) + ")")
    return 0


sys.exit(main(sys.argv[1]))
