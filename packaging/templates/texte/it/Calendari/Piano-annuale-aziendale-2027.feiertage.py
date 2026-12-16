# Feiertage der Region in den Monatstabellen des Firmenjahresplaners 2027 setzen (Zellfarbe + Beschriftung).
# texts.py ändert nur Texte; die orangen Feiertagszeilen der deutschen Vorlage (Kanton Thurgau) passen nicht zur
# Region der Übersetzung. Nach «texts.py apply» und vor «tangenta --template-refresh» ausführen:
#   python -I <dieses Skript> packaging/templates/it/Calendari/Piano-annuale-aziendale-2027.vte
# Region: Kanton Tessin (Bioggio). Feiertage TI 2027: Capodanno, Epifania, San Giuseppe, Lunedì di Pasqua,
# 1° maggio, Ascensione, Lunedì di Pentecoste, Corpus Domini, SS. Pietro e Paolo, 1° agosto, Assunzione,
# Ognissanti, Immacolata, Natale, Santo Stefano. Der 2.1. und der Karfreitag sind im Tessin keine Feiertage.
import datetime, json, sys, zipfile

WEEK = "Sett. %d"
WD = ["lu", "ma", "me", "gi", "ve", "sa", "do"]
# (Monat, Tag): ("H" Feiertag | "L" Beschriftung ohne Feiertag | "N" ohne Beschriftung, Text)
DAYS = {
    (1, 2): ("N", ""),
    (1, 6): ("H", "Epifania"),
    (3, 19): ("H", "San Giuseppe"),
    (3, 26): ("L", "Venerdì santo"),
    (5, 1): ("H", "Festa del lavoro"),
    (5, 27): ("H", "Corpus Domini"),
    (6, 29): ("H", "SS. Pietro e Paolo"),
    (8, 15): ("H", "Assunzione"),
    (11, 1): ("H", "Ognissanti"),
    (12, 8): ("H", "Immacolata"),
}

TABLE_ID = {m: str(12 + m) for m in range(1, 13)}  # Monat Januar = id 13 … Dezember = id 24
HOL = ("#FCE3CF", "#EF7D22")
WEEKEND = ("#EDF0F5", "#7B8494")
NORMAL = ("#FFFFFF", "#1F2633")


def row_cells(date, kind, label):
    wd = date.weekday()
    if kind == "H":
        fill, col = HOL
        lab_col = col
    else:
        fill, col = WEEKEND if wd >= 5 else NORMAL
        lab_col = "#7B8494"
    cells = [
        {"text": "%02d" % date.day, "fill": fill, "color": col, "bold": True, "align": 2, "valign": 1, "size": 7.5},
        {"text": WD[wd], "fill": fill, "color": col, "align": 1, "valign": 1, "size": 6.5},
    ]
    if kind == "N" and wd == 0:
        cells.append({"text": WEEK % date.isocalendar()[1], "fill": fill, "color": "#A0A8B5", "align": 3, "valign": 1, "size": 5.5})
    else:
        cells.append({"text": label if kind != "N" else "", "fill": fill, "color": lab_col, "align": 1, "valign": 1, "size": 6.0})
    return cells


def main(path):
    z = zipfile.ZipFile(path)
    items = [(i, z.read(i.filename)) for i in z.infolist()]
    z.close()
    out = []
    for info, data in items:
        if info.filename == "document.json":
            doc = json.loads(data)
            tables = {}

            def walk(o):
                if isinstance(o, dict):
                    if o.get("type") == "table":
                        tables[o.get("id")] = o
                    for v in o.values():
                        walk(v)
                elif isinstance(o, list):
                    for v in o:
                        walk(v)
            walk(doc)
            for (m, d), (kind, label) in DAYS.items():
                t = tables[TABLE_ID[m]]
                date = datetime.date(2027, m, d)
                t["cells"][d * 3:d * 3 + 3] = row_cells(date, kind, label)
                print("%02d.%02d. %s %s" % (d, m, kind, label))
            data = json.dumps(doc, ensure_ascii=False, indent=1).encode("utf-8")
        out.append((info, data))
    with zipfile.ZipFile(path, "w") as z:
        for info, data in out:
            z.writestr(info, data, compress_type=info.compress_type)


main(sys.argv[1])
