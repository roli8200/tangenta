# Nachbearbeitung Wandkalender (Übersetzung von de/Kalender/Wandkalender-Lichtblicke.vte), Sprache: it – Tessin: Epifania, San Giuseppe, 1° maggio, Corpus Domini, SS. Pietro e Paolo, Assunzione, Ognissanti, Immacolata neu; 2.1. entfällt, Karfreitag nur Gedenktag.
# texts.py ändert nur Texte. Dieses Skript passt zusätzlich an, was an Texten hängt:
#  1. Jahr neben dem Monatsnamen: x = 13 + Breite(Monatsname, Playfair Display Italic 44 pt) + 5 mm
#     (dieselbe Regel, nach der die deutsche Vorlage gebaut ist), sonst überlappt bzw. klafft es.
#  2. Feiertage der Region: Beschriftung unter dem Tag ergänzen/entfernen, Tageszahl rot (Sonntag und Feiertag)
#     bzw. normal.
# Ablauf: texts.py apply → py <dieses Skript> <ausgabe.vte> → tangenta --template-refresh … --compare …
# Braucht fontTools (py-Launcher-Python, ohne -I wegen Benutzer-Paketen); Schrift aus dem Schriften-Cache von TANGENTA.
import copy, datetime, json, sys, zipfile
from fontTools.ttLib import TTFont

FONT = r"K:/Claude/vektoreditor/build/fonts-cache/PlayfairDisplay/PlayfairDisplay-400Italic.ttf"
CFG = {
 "month": "Mese",
 "year": "Anno",
 "month_style": "Mese",
 "day_prefix": "Giorno ",
 "hol_prefix": "Festivo ",
 "styles": {
  "neighbour": "Giorno mese adiacente",
  "sunhol": "Giorno domenica e festivo",
  "day": "Giorno",
  "holiday": "Festivo",
  "memorial": "Ricorrenza"
 },
 "days": {
  "2027-01-02": [
   "remove",
   ""
  ],
  "2027-01-06": [
   "holiday",
   "Epifania"
  ],
  "2027-03-19": [
   "holiday",
   "San Giuseppe"
  ],
  "2027-03-26": [
   "memorial",
   "Venerdì santo"
  ],
  "2027-05-01": [
   "holiday",
   "Festa del lavoro"
  ],
  "2027-05-27": [
   "holiday",
   "Corpus Domini"
  ],
  "2027-06-29": [
   "holiday",
   "SS. Pietro e Paolo"
  ],
  "2027-08-15": [
   "holiday",
   "Assunzione"
  ],
  "2027-11-01": [
   "holiday",
   "Ognissanti"
  ],
  "2027-12-08": [
   "holiday",
   "Immacolata"
  ]
 }
}

LABEL_DY = 8.4005  # Beschriftung liegt 8.4 mm unter der Tageszahl
RED, DARK, MEMO = "#B5432F", "#26332B", "#C0782A"


def width_mm(text, size):
    f = TTFont(FONT)
    cmap, hmtx, upm = f.getBestCmap(), f["hmtx"], f["head"].unitsPerEm
    return sum(hmtx[cmap[ord(c)]][0] for c in text) / upm * size * 25.4 / 72


def main(path):
    z = zipfile.ZipFile(path)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    z.close()
    out = []
    for info, data in items:
        if info.filename == "document.json":
            data = json.dumps(process(json.loads(data)), ensure_ascii=False, indent=1).encode("utf-8")
        out.append((info, data))
    with zipfile.ZipFile(path, "w") as z:
        for info, data in out:
            z.writestr(info, data, compress_type=info.compress_type)


def process(doc):
    S = CFG["styles"]
    ids = []
    pages = [c for c in doc["root"]["children"] if c.get("type") == "page"]

    def walk(o, parent, fn):
        if isinstance(o, dict):
            fn(o, parent)
            for ch in o.get("children", []):
                walk(ch, o, fn)

    walk(doc["root"], None, lambda o, p: ids.append(int(o["id"])) if str(o.get("id", "")).isdigit() else None)
    next_id = [max(ids) + 1]

    # 1. Jahr hinter dem Monatsnamen
    for page in pages:
        objs = []
        walk(page, None, lambda o, p: objs.append(o))
        month = [o for o in objs if o.get("name") == CFG["month"] and o.get("type") == "text"]
        year = [o for o in objs if o.get("name") == CFG["year"] and o.get("type") == "text"]
        if month and year and month[0]["paragraphs"][0].get("style") == CFG["month_style"]:
            run = month[0]["paragraphs"][0]["runs"][0]
            x = month[0]["transform"][4] + width_mm(run["text"], run["size"]) + 5.0
            print("%-10s Jahr x %.2f -> %.2f" % (run["text"], year[0]["transform"][4], x))
            year[0]["transform"][4] = x

    # 2. Feiertage
    label_tpl = {}
    for page in pages:
        walk(page, None, lambda o, p: label_tpl.setdefault(o["paragraphs"][0].get("style"), o)
             if o.get("type") == "text" and o.get("paragraphs") and str(o.get("name", "")).startswith(CFG["hol_prefix"]) else None)
    for ds, (action, text) in sorted(CFG["days"].items()):
        date = datetime.date.fromisoformat(ds)
        found = []
        for page in pages:
            walk(page, None, lambda o, p: found.append((o, p)) if o.get("name") in (CFG["day_prefix"] + ds, CFG["hol_prefix"] + ds) else None)
        day = [(o, p) for o, p in found if o["name"] == CFG["day_prefix"] + ds and o["paragraphs"][0].get("style") != S["neighbour"]]
        lab = [(o, p) for o, p in found if o["name"] == CFG["hol_prefix"] + ds]
        assert len(day) == 1, (ds, len(day))
        d, parent = day[0]
        red = action == "holiday" or date.weekday() == 6
        para, run = d["paragraphs"][0], d["paragraphs"][0]["runs"][0]
        para["style"] = S["sunhol"] if red else S["day"]
        run["color"] = RED if red else DARK
        if red:
            run["bold"] = True
        else:
            run.pop("bold", None)
        d["style"]["fill"] = run["color"]
        for o, p in lab:
            p["children"].remove(o)
        if action in ("holiday", "memorial"):
            style = S["holiday"] if action == "holiday" else S["memorial"]
            tpl = label_tpl.get(S["holiday"])
            n = copy.deepcopy(tpl)
            n["id"] = str(next_id[0]); next_id[0] += 1
            n["name"] = CFG["hol_prefix"] + ds
            n["transform"] = [1, 0, 0, 1, d["transform"][4], d["transform"][5] + LABEL_DY]
            col = RED if action == "holiday" else MEMO
            n["paragraphs"][0]["style"] = style
            n["paragraphs"][0]["runs"][0]["text"] = text
            n["paragraphs"][0]["runs"][0]["color"] = col
            n["style"]["fill"] = col
            parent["children"].insert(parent["children"].index(d) + 1, n)
        print("%s %-8s %s" % (ds, action, text))
    return doc


main(sys.argv[1])
