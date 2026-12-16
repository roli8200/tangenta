"""Texte der mitgelieferten Vorlagen (.vte) übersetzen (ROKA 07.12.2026). Nur Python-Standardbibliothek.

Aufrufe (im Quellordner, Anleitung: packaging/templates/_Uebersetzung.md):

  python -I tools/templates/texts.py extract <de.vte> <texte.json> [--lang fr] [--previous <alt.json>]
      Alle sichtbaren Texte zum Übersetzen: je Absatz ein Eintrag mit seinen Läufen (Formatwechsel mitten im Satz),
      Tabellenzellen, QR-/Strichcode-Inhalte, Inhaltsverzeichnis-Titel, Seiten-, Ebenen- und Objektnamen, Stilnamen.
      --lang füllt Standardnamen (Ebene 1 …) vor, --previous übernimmt Übersetzungen unveränderter Einträge.
  python -I tools/templates/texts.py check <de.vte> <texte.json>
      Prüft die Übersetzung (vollständig, Anzahl Läufe, Platzhalter, eindeutige Stilnamen), schreibt nichts.
  python -I tools/templates/texts.py apply <de.vte> <texte.json> <out.vte> --lang fr [--title "…"]
      Schreibt die Übersetzung in eine Kopie: Texte, Namen, Stile samt allen Verweisen, manifest.json (title,
      language), ohne thumbnail.png (das rechnet danach «tangenta --template-refresh» neu).
  python -I tools/templates/texts.py manifest <datei.vte> [--title "…"] [--lang de]
      Setzt nur Titel/Sprache im Manifest einer bestehenden Vorlage; alles andere bleibt Byte für Byte.
  python -I tools/templates/texts.py categories
      Kategorie-Ordner in den vier Sprachen.

Rückgabe: 0 = gut, 1 = Fehler in der Übersetzung bzw. Datei, 2 = falscher Aufruf.
"""
import argparse
import collections
import hashlib
import json
import re
import sys
import zipfile
from pathlib import Path

FORMAT = "tangenta-texts"
FORMAT_VERSION = 1
LANGUAGES = ("de", "en", "fr", "it", "es", "pt", "zh")

# Kategorie-Ordner (Bindestriche werden im Vorlagen-Dialog zu Leerzeichen); Schlüssel = deutscher Ordner
CATEGORIES = {
    "Broschüren": {"en": "Brochures", "fr": "Brochures", "it": "Opuscoli"},
    "Bewerbung": {"en": "Job-Applications", "fr": "Candidatures", "it": "Candidature"},
    "Büro": {"en": "Office", "fr": "Bureau", "it": "Ufficio"},
    "Einladungen": {"en": "Invitations", "fr": "Invitations", "it": "Inviti"},
    "Etiketten": {"en": "Labels", "fr": "Étiquettes", "it": "Etichette"},
    "Flyer": {"en": "Flyers", "fr": "Flyers", "it": "Volantini"},
    "Gutscheine-und-Urkunden": {"en": "Vouchers-and-Certificates", "fr": "Bons-et-diplômes", "it": "Buoni-e-attestati"},
    "Haushalt": {"en": "Household", "fr": "Maison", "it": "Casa"},
    "Kalender": {"en": "Calendars", "fr": "Calendriers", "it": "Calendari"},
    "Karten": {"en": "Cards", "fr": "Cartes", "it": "Biglietti"},
    "Logos": {"en": "Logos", "fr": "Logos", "it": "Loghi"},
    "Plakate": {"en": "Posters", "fr": "Affiches", "it": "Manifesti"},
    "Präsentationen": {"en": "Presentations", "fr": "Présentations", "it": "Presentazioni"},
    "Schule": {"en": "School", "fr": "École", "it": "Scuola"},
    "Social-Media": {"en": "Social-Media", "fr": "Réseaux-sociaux", "it": "Social-media"},
    "Speisekarten": {"en": "Menus", "fr": "Menus", "it": "Menu"},
    "Verein": {"en": "Clubs", "fr": "Associations", "it": "Associazioni"},
    "Visitenkarten": {"en": "Business-Cards", "fr": "Cartes-de-visite", "it": "Biglietti-da-visita"},
}

# Standardnamen, wie TANGENTA sie in der jeweiligen Sprache vergibt (translations/tangenta_<lang>.ts)
STANDARD_NAMES = [
    (re.compile(r"^Master-Ebene (\d+)$"), {"en": "Master Layer {}", "fr": "Calque maître {}", "it": "Livello master {}"}),
    (re.compile(r"^Ebene (\d+)$"), {"en": "Layer {}", "fr": "Calque {}", "it": "Livello {}"}),
    (re.compile(r"^Seite (\d+)$"), {"en": "Page {}", "fr": "Page {}", "it": "Pagina {}"}),
    (re.compile(r"^Vorderseite$"), {"en": "Front", "fr": "Recto", "it": "Fronte"}),
    (re.compile(r"^Rückseite$"), {"en": "Back", "fr": "Verso", "it": "Retro"}),
    (re.compile(r"^Hintergrund$"), {"en": "Background", "fr": "Arrière-plan", "it": "Sfondo"}),
]

# Zeichen im gespeicherten Text: Seitenzahl, Seitenanzahl, Variable «‹Angabe›» (TextObject.h)
PAGE_FIELD, PAGES_FIELD, VAR_START, VAR_END = "", "", "", ""
VARIABLE = re.compile("([^]*)")
# In der Übersetzungsdatei lesbar als ⟦page⟧, ⟦pages⟧, ⟦var:heading:Überschrift 1:first⟧
TOKEN = re.compile(r"⟦([^⟦⟧]*)⟧")
# Datumsfelder der Vorlagen (TemplateFields.h): bleiben wörtlich
DATE_FIELD = re.compile(r"\[(?:YYYY|YY|MMM|MM|M|DDDD|DD|D|HH|H|mm|ss)(?:[+-]\d{1,2})?\]")
# Seriendruckfelder: dürfen übersetzt werden, aber überall gleich
MERGE_FIELD = re.compile(r"\{([^{}\n]{1,60})\}")
# Nummerierter Objektname: Vorsilbe und Nummer bzw. Datum («Tag 2027-01-05», «Linie 3», «Feld12»)
NUMBERED_NAME = re.compile(r"^(.*?)(\d[\d\-.:/]*)$")
# Eintrag des Inhaltsverzeichnisses: Überschrift, Tabulator, Verweis auf ihre Seite
TOC_ENTRY = re.compile("^(.*)\tref:([^:]+):page$", re.S)

# QR-Code-Felder, die keine Inhalte sind
QR_SKIP = {"hidden", "security", "encryption"}
# QR-Rechnung: Felder mit Namen und Adressen (Konto, Betrag, Referenz bleiben)
QRBILL_TEXT = {"creditorName", "creditorStreet", "creditorBuilding", "creditorPostalCode", "creditorTown",
               "debtorName", "debtorStreet", "debtorBuilding", "debtorPostalCode", "debtorTown", "message"}

STYLE_KINDS = {"paragraph": "Absatzstil", "character": "Zeichenstil", "object": "Objektstil", "color": "Farbstil"}
TYPE_NAMES = {"page": "Seite", "masterPage": "Masterseite", "layer": "Ebene", "text": "Text", "table": "Tabelle",
              "group": "Gruppe", "image": "Bild", "rectangle": "Rechteck", "ellipse": "Ellipse", "curve": "Kurve",
              "qrcode": "QR-Code", "barcode": "Strichcode", "superclip": "SuperClip", "qrbill": "QR-Rechnung"}


class Problem(Exception):
    pass


# ---------------------------------------------------------------- Datei

def read_vte(path):
    """Einträge des Containers (Name -> (ZipInfo, Bytes)) in Dateireihenfolge, Manifest und Dokument."""
    try:
        with zipfile.ZipFile(path) as z:
            entries = [(info, z.read(info.filename)) for info in z.infolist()]
    except (OSError, zipfile.BadZipFile) as e:
        raise Problem(f"{path}: kein lesbarer Container ({e})")
    names = {info.filename: data for info, data in entries}
    if names.get("mimetype") != b"application/x-vektoreditor":
        raise Problem(f"{path}: kein TANGENTA-Dokument")
    manifest = json.loads(names["manifest.json"].decode("utf-8"))
    document = json.loads(names["document.json"].decode("utf-8"))
    return entries, manifest, document


def dump_json(value):
    # Wie Qt (QJsonDocument::Indented): vier Leerzeichen, UTF-8
    return (json.dumps(value, ensure_ascii=False, indent=4) + "\n").encode("utf-8")


def write_vte(path, entries, manifest=None, document=None, drop=()):
    """Container schreiben: mimetype zuerst und unkomprimiert, übrige Einträge wie gelesen (Bilder ungepackt)."""
    path = Path(path)
    tmp = path.with_name(path.name + ".tmp")
    with zipfile.ZipFile(tmp, "w") as z:
        for info, data in entries:
            name = info.filename
            if name in drop:
                continue
            if name == "manifest.json" and manifest is not None:
                data = dump_json(manifest)
            elif name == "document.json" and document is not None:
                data = dump_json(document)
            out = zipfile.ZipInfo(name, date_time=info.date_time)
            out.compress_type = zipfile.ZIP_STORED if name == "mimetype" else info.compress_type
            out.external_attr = info.external_attr
            z.writestr(out, data)
    tmp.replace(path)


# ---------------------------------------------------------------- Text

def to_tokens(text):
    text = text.replace(PAGE_FIELD, "⟦page⟧").replace(PAGES_FIELD, "⟦pages⟧")
    return VARIABLE.sub(lambda m: "⟦var:" + m.group(1) + "⟧", text)


def rename_spec(spec, styles):
    # heading:<Absatzstil>[:first|last] nennt einen Stil
    if spec.startswith("heading:"):
        parts = spec.split(":")
        if len(parts) >= 2:
            parts[1] = styles.get(parts[1], parts[1])
            return ":".join(parts)
    return spec


def from_tokens(text, styles):
    def repl(m):
        inner = m.group(1)
        if inner == "page":
            return PAGE_FIELD
        if inner == "pages":
            return PAGES_FIELD
        if inner.startswith("var:"):
            return VAR_START + rename_spec(inner[4:], styles) + VAR_END
        raise Problem(f"unbekannter Platzhalter ⟦{inner}⟧")
    return TOKEN.sub(repl, text)


def token_signature(token):
    """Vergleichsform eines Platzhalters: Fussnoten- und Datumsinhalt dürfen sich ändern, alles andere nicht."""
    if token.startswith("var:fn:"):
        return "var:fn:…"
    if token.startswith("var:date"):
        return "var:date…"
    return token


def placeholders(text):
    out = DATE_FIELD.findall(text)
    out += ["⟦" + t + "⟧" for t in TOKEN.findall(text)]
    out += ["{" + f + "}" for f in MERGE_FIELD.findall(text)]
    return out


def worth_translating(text):
    """Absätze ohne Buchstaben und Ziffern (Zierrat) und kurze Zahlen (Kalendertage) bleiben aussen vor."""
    core = TOKEN.sub("", DATE_FIELD.sub("", text))
    if not re.search(r"[^\W_]", core):
        return False
    if not re.search(r"[^\W\d_]", core) and len(core.strip()) <= 3:
        return False
    return True


def run_format(run):
    parts = [run.get("font", "?"), f"{run.get('size', 0):g} pt"]
    for key, label in (("bold", "fett"), ("italic", "kursiv"), ("underline", "unterstrichen")):
        if run.get(key):
            parts.append(label)
    if run.get("tracking"):
        parts.append(f"Sperrung {run['tracking']:g}")
    if run.get("charStyle"):
        parts.append(f"Zeichenstil «{run['charStyle']}»")
    if run.get("color"):
        parts.append(run["color"])
    return " ".join(parts)


def cell_name(row, col):
    letters = ""
    c = col + 1
    while c > 0:
        c, rem = divmod(c - 1, 26)
        letters = chr(65 + rem) + letters
    return f"{letters}{row + 1}"


def looks_numeric(text):
    return re.fullmatch(r"[-+]?[\d'’ ]*[.,]?\d+(?:[.,]\d+)?%?", text.strip()) is not None


# ---------------------------------------------------------------- Auszug

class Extractor:
    """Läuft einmal durch document.json und sammelt die Einträge (Reihenfolge = Seiten, Lesereihenfolge)."""

    def __init__(self, document):
        self.document = document
        self.entries = []      # Texte, Zellen, Codes in Seitenfolge
        self.names = {}        # Name -> Eintrag (gleiche Namen einmal)
        self.anchors = {}      # Anker -> (Text-Id, Absatz)
        self.toc_derived = set()  # (Text-Id, Absatz) der Verzeichniseinträge, die apply selbst setzt
        self.toc_titles = {}   # Text-Id -> Absatz, aus dem generator.title folgt
        self.styles = collections.OrderedDict()
        self.table_names = set()
        self.page_number = 0
        self._collect_anchors(document["root"])
        self._walk(document["root"], page=0, page_name="Masterseite")
        self._collect_styles()

    # Anker der Überschriften (für das Inhaltsverzeichnis)
    def _collect_anchors(self, node):
        if node.get("type") == "text":
            for i, p in enumerate(node.get("paragraphs", [])):
                if p.get("anchor"):
                    self.anchors[p["anchor"]] = (node["id"], i)
        for child in node.get("children", []):
            self._collect_anchors(child)

    def _name(self, node, page):
        name = node.get("name")
        if not isinstance(name, str) or not name.strip():
            return
        entry = self.names.get(name)
        if entry is None:
            entry = {"key": "name/" + name, "kind": "name", "page": page, "types": [], "count": 0,
                     "source": name, "translation": None}
            self.names[name] = entry
        entry["count"] += 1
        t = TYPE_NAMES.get(node.get("type"), node.get("type"))
        if t not in entry["types"]:
            entry["types"].append(t)

    def _walk(self, node, page, page_name):
        t = node.get("type")
        if t == "masterPage":
            page, page_name = 0, "Masterseite"
        elif t == "page":
            self.page_number += 1
            page, page_name = self.page_number, node.get("name") or f"Seite {self.page_number}"
        if t not in ("document",):
            self._name(node, page)
        if t == "text":
            self._text(node, page, page_name)
        elif t == "table":
            self._table(node, page, page_name)
            if node.get("name"):
                self.table_names.add(node["name"])
        elif t == "qrcode":
            self._qrcode(node, page, page_name)
        elif t == "barcode":
            data = node.get("data", "")
            if isinstance(data, str) and re.search(r"[^\W\d_]", data):
                self._add({"key": f"barcode/{node['id']}", "kind": "code", "page": page, "pageName": page_name,
                           "object": node.get("name", ""), "info": f"Strichcode {node.get('barcode', '')}",
                           "source": data, "translation": None})
        elif t == "qrbill":
            values = node.get("values", {})
            for field in sorted(values):
                if field in QRBILL_TEXT and isinstance(values[field], str) and values[field].strip():
                    self._add({"key": f"qrbill/{node['id']}/{field}", "kind": "code", "page": page,
                               "pageName": page_name, "object": node.get("name", ""),
                               "info": f"QR-Rechnung: {field}", "source": values[field], "translation": None,
                               "note": "gleich wie die Angaben im Rechnungstext; Konto, Betrag (verknüpfte Tabellenzelle) "
                                       "und Referenz bleiben, die Beschriftung des Zahlteils setzt apply auf die Zielsprache"})
        for child in node.get("children", []):
            self._walk(child, page, page_name)

    def _add(self, entry):
        self.entries.append(entry)

    def _text(self, node, page, page_name):
        paragraphs = node.get("paragraphs", [])
        kind = node.get("kind")
        if kind == "paragraph":
            info = f"Mengentext {node.get('width', 0):g}×{node.get('height', 0):g} mm"
            if node.get("next"):
                info += ", verkettet"
        else:
            info = "Grafiktext" + (", an Pfad" if node.get("onPath") else "")
        generator = node.get("generator") or {}
        toc = generator.get("type") == "toc"
        if toc:
            info += ", Inhaltsverzeichnis"
        for i, p in enumerate(paragraphs):
            runs = p.get("runs", [])
            full = "".join(r.get("text", "") for r in runs)
            if toc:
                m = TOC_ENTRY.match(full)
                if m and len(runs) == 1 and m.group(2) in self.anchors:
                    self.toc_derived.add((node["id"], i))
                    continue
            if not worth_translating(to_tokens(full)):
                continue
            source = [to_tokens(r.get("text", "")) for r in runs]
            entry = {"key": f"text/{node['id']}/{i}", "kind": "text", "page": page, "pageName": page_name,
                     "object": node.get("name", ""), "info": info, "runs": [run_format(r) for r in runs],
                     "source": source, "translation": None}
            if p.get("style"):
                entry["style"] = p["style"]
            if p.get("anchor"):
                entry["note"] = "Überschrift im Inhaltsverzeichnis: der Eintrag dort folgt automatisch"
            found = placeholders("".join(source))
            if found:
                entry["placeholders"] = found
            if "\t" in full:
                entry.setdefault("note", "Tabulatoren (\\t) beibehalten")
            self._add(entry)
            if toc and generator.get("title") and full == generator.get("title"):
                self.toc_titles[node["id"]] = i
        if toc and generator.get("title") and node["id"] not in self.toc_titles:
            self._add({"key": f"toc/{node['id']}/title", "kind": "toc", "page": page, "pageName": page_name,
                       "object": node.get("name", ""), "info": "Titel des Inhaltsverzeichnisses",
                       "source": generator["title"], "translation": None})

    def _table(self, node, page, page_name):
        cols = len(node.get("columns", [])) or 1
        for index, cell in enumerate(node.get("cells", [])):
            text = cell.get("text", "")
            if not isinstance(text, str) or not text.strip() or text.startswith("="):
                continue  # leer oder Formel (Formeln bleiben, Funktionsnamen versteht TANGENTA deutsch und englisch)
            if looks_numeric(text) or not worth_translating(text):
                continue
            row, col = divmod(index, cols)
            entry = {"key": f"cell/{node['id']}/{row}/{col}", "kind": "cell", "page": page, "pageName": page_name,
                     "object": node.get("name", ""), "info": f"Tabellenzelle {cell_name(row, col)}",
                     "source": text, "translation": None}
            found = placeholders(text)
            if found:
                entry["placeholders"] = found
            self._add(entry)

    def _qrcode(self, node, page, page_name):
        values = node.get("values", {})
        kind = node.get("kind", "")
        for field, value in values.items():
            if field in QR_SKIP or not isinstance(value, str) or not value.strip():
                continue
            if field == "text" and value.startswith("SPC\n"):
                continue  # Swiss-QR-Code einer Rechnung: Zahlungsdaten, nicht übersetzen
            self._add({"key": f"qr/{node['id']}/{field}", "kind": "code", "page": page, "pageName": page_name,
                       "object": node.get("name", ""), "info": f"QR-Code ({kind}): {field}",
                       "source": value, "translation": None})

    def _collect_styles(self):
        root = self.document["root"]
        master = next((c for c in root.get("children", []) if c.get("type") == "masterPage"), None)
        styles = ((master or {}).get("options") or {}).get("styles") or {}
        for kind in STYLE_KINDS:
            for s in styles.get(kind, []):
                name = s.get("name")
                if name:
                    self.styles[f"style/{kind}/{name}"] = {"key": f"style/{kind}/{name}", "kind": "style",
                                                           "info": STYLE_KINDS[kind], "source": name,
                                                           "translation": None}

    def all_entries(self):
        # Nummerierte Namen («Tag 2027-01-05», «Linie 3») als ein Muster «Tag {}», sobald es drei oder mehr gibt
        groups = collections.defaultdict(list)
        for name in self.names:
            m = NUMBERED_NAME.match(name)
            if m:
                groups[m.group(1)].append(name)
        grouped = {prefix for prefix, members in groups.items() if len(members) >= 3}
        out, emitted = [], set()
        for name, e in self.names.items():
            m = NUMBERED_NAME.match(name)
            if m and m.group(1) in grouped:
                prefix = m.group(1)
                if prefix not in emitted:
                    emitted.add(prefix)
                    members = groups[prefix]
                    count = sum(self.names[n]["count"] for n in members)
                    out.append({"key": "names/" + prefix + "{}", "kind": "names", "page": e["page"],
                                "source": prefix + "{}", "translation": None,
                                "info": f"Namensmuster für {count} Objekte ({members[0]} … {members[-1]}); {{}} = Nummer/Datum"})
                continue
            e["info"] = ", ".join(e.pop("types")) + (f" ({e['count']}×)" if e["count"] > 1 else "")
            e.pop("count")
            out.append(e)
        return self.entries + out + list(self.styles.values())


def document_hash(document):
    return hashlib.sha1(json.dumps(document, sort_keys=True, ensure_ascii=False).encode("utf-8")).hexdigest()[:16]


def default_title(path, manifest):
    title = manifest.get("title")
    if title:
        return title
    return Path(path).stem.replace("-", " ").replace("_", " ")


def extract(args):
    _, manifest, document = read_vte(args.source)
    ex = Extractor(document)
    entries = ex.all_entries()
    previous = {}
    if args.previous:
        old = json.loads(Path(args.previous).read_text(encoding="utf-8"))
        previous = {e["key"]: e for e in old.get("entries", [])}
    prefilled = 0
    for e in entries:
        old = previous.get(e["key"])
        if old is not None and old.get("source") == e["source"] and old.get("translation") is not None:
            e["translation"] = old["translation"]
            prefilled += 1
        elif args.lang and e["kind"] in ("name", "names"):
            sample = e["source"].replace("{}", "1") if e["kind"] == "names" else e["source"]
            for pattern, names in STANDARD_NAMES:
                m = pattern.match(sample)
                if m and args.lang in names:
                    groups = ["{}"] * len(m.groups()) if e["kind"] == "names" else m.groups()
                    e["translation"] = names[args.lang].format(*groups)
                    prefilled += 1
                    break
    result = {
        "format": FORMAT,
        "version": FORMAT_VERSION,
        "source": Path(args.source).as_posix(),
        "sourceHash": document_hash(document),
        "language": args.lang or "",
        "title": {"source": default_title(args.source, manifest), "translation": None},
        "hints": [
            "translation: bei Texten eine Liste mit gleich vielen Läufen wie source (leere erlaubt), sonst eine Zeichenkette",
            "Datumsfelder wie [YYYY] und Platzhalter ⟦…⟧ unverändert übernehmen; {Seriendruckfelder} überall gleich übersetzen",
            "\\n in einem Lauf teilt den Absatz, [] als translation entfernt ihn",
            "Unveränderte Einträge (Telefonnummern, Marken) trotzdem eintragen: null heisst «fehlt»",
            "Zu breiter Grafiktext: erst kürzer formulieren, sonst im Eintrag \"scale\": 0.92 (Faktor Schriftgrad) "
            "oder \"tracking\": 60 (Sperrung in 1/1000 Geviert, 0 = keine)",
            "Grafiktext, der im Bild mittig bzw. rechtsbündig steht, aber links ausgerichtet ist: \"align\": \"center\" "
            "bzw. \"right\" (--template-refresh --compare hält dann Mitte bzw. rechte Kante der deutschen Vorlage)",
        ],
        "entries": entries,
    }
    if previous:
        old_title = json.loads(Path(args.previous).read_text(encoding="utf-8")).get("title", {})
        if old_title.get("source") == result["title"]["source"]:
            result["title"]["translation"] = old_title.get("translation")
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    counts = collections.Counter(e["kind"] for e in entries)
    print(f"{args.out}: {len(entries)} Einträge ({', '.join(f'{k} {v}' for k, v in sorted(counts.items()))}), "
          f"{prefilled} vorausgefüllt, {len(ex.toc_derived)} Verzeichniseinträge folgen den Überschriften")
    return 0


# ---------------------------------------------------------------- Prüfen

def load_translation(path):
    try:
        data = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        raise Problem(f"{path}: nicht lesbar ({e})")
    if data.get("format") != FORMAT:
        raise Problem(f"{path}: keine Übersetzungsdatei ({FORMAT})")
    return data


def validate(source_path, translation_path):
    """Liefert (Extractor, (Übersetzungen je Schlüssel, Passung je Schlüssel), Fehler, Warnungen, Datei, Titel)."""
    _, manifest, document = read_vte(source_path)
    ex = Extractor(document)
    entries = ex.all_entries()
    data = load_translation(translation_path)
    errors, warnings = [], []
    if data.get("sourceHash") != document_hash(document):
        warnings.append("Die deutsche Vorlage hat sich seit dem Auszug geändert: neu ausziehen und mit --previous "
                        "übernehmen, wenn Schlüssel fehlen")
    given = {}
    for e in data.get("entries", []):
        if "key" not in e:
            errors.append("Eintrag ohne key")
            continue
        if e["key"] in given:
            errors.append(f"{e['key']}: doppelt")
        given[e["key"]] = e
    expected = {e["key"]: e for e in entries}
    for key in given:
        if key not in expected:
            errors.append(f"{key}: gibt es in der Vorlage nicht (mehr)")
    merge_map = {}
    translations = {}
    fits = {}
    for key, e in expected.items():
        g = given.get(key)
        if g is None:
            errors.append(f"{key}: fehlt")
            continue
        tr = g.get("translation")
        if tr is None:
            errors.append(f"{key}: nicht übersetzt («{short(e['source'])}»)")
            continue
        src = e["source"]
        if e["kind"] == "text":
            if not isinstance(tr, list) or not all(isinstance(r, str) for r in tr):
                errors.append(f"{key}: translation muss eine Liste von Zeichenketten sein")
                continue
            if tr and len(tr) != len(src):
                errors.append(f"{key}: {len(tr)} statt {len(src)} Läufe («{short(src)}»)")
                continue
            src_text, tr_text = "".join(src), "".join(tr)
        else:
            if not isinstance(tr, str):
                errors.append(f"{key}: translation muss eine Zeichenkette sein")
                continue
            if e["kind"] in ("name", "names", "style") and not tr.strip():
                errors.append(f"{key}: leerer Name")
                continue
            if e["kind"] == "names" and tr.count("{}") != 1:
                errors.append(f"{key}: Namensmuster braucht genau ein {{}} für die Nummer («{tr}»)")
                continue
            src_text, tr_text = src, tr
        if e["kind"] == "text" and not tr:
            translations[key] = tr  # Absatz entfernen
            if placeholders("".join(src)):
                warnings.append(f"{key}: entfernter Absatz hatte Platzhalter {placeholders(''.join(src))}")
            continue
        dates_src, dates_tr = collections.Counter(DATE_FIELD.findall(src_text)), collections.Counter(DATE_FIELD.findall(tr_text))
        if dates_src != dates_tr:
            errors.append(f"{key}: Datumsfelder {sorted(dates_src.elements())} -> {sorted(dates_tr.elements())}")
        tok_src = collections.Counter(token_signature(t) for t in TOKEN.findall(src_text))
        tok_tr = collections.Counter(token_signature(t) for t in TOKEN.findall(tr_text))
        if tok_src != tok_tr:
            errors.append(f"{key}: Platzhalter ⟦…⟧ {sorted(tok_src.elements())} -> {sorted(tok_tr.elements())}")
        m_src, m_tr = MERGE_FIELD.findall(src_text), MERGE_FIELD.findall(tr_text)
        if len(m_src) != len(m_tr):
            errors.append(f"{key}: {len(m_src)} Seriendruckfelder im Original, {len(m_tr)} in der Übersetzung")
        else:
            for a, b in zip(m_src, m_tr):
                if merge_map.setdefault(a, b) != b:
                    errors.append(f"{key}: Seriendruckfeld {{{a}}} einmal als {{{merge_map[a]}}}, hier als {{{b}}}")
        if src_text.count("\t") != tr_text.count("\t"):
            warnings.append(f"{key}: {src_text.count(chr(9))} Tabulatoren im Original, {tr_text.count(chr(9))} in der Übersetzung")
        if "\n" in tr_text and e["kind"] not in ("text",) and "\n" not in src_text:
            warnings.append(f"{key}: Zeilenumbruch in der Übersetzung")
        translations[key] = tr
        # Passung: Schriftgrad-Faktor und Sperrung je Absatz (Grafiktext, der sonst zu breit wird)
        if e["kind"] == "text":
            fit = {}
            if "scale" in g:
                if not isinstance(g["scale"], (int, float)) or not 0.5 <= g["scale"] <= 1.2:
                    errors.append(f"{key}: scale muss eine Zahl zwischen 0.5 und 1.2 sein")
                else:
                    fit["scale"] = float(g["scale"])
                    if g["scale"] < 0.85:
                        warnings.append(f"{key}: Schrift um {round((1 - g['scale']) * 100)} % verkleinert – lieber kürzer formulieren")
            if "tracking" in g:
                if not isinstance(g["tracking"], (int, float)) or not -200 <= g["tracking"] <= 1000:
                    errors.append(f"{key}: tracking muss eine Zahl zwischen -200 und 1000 sein")
                else:
                    fit["tracking"] = g["tracking"]
            if "align" in g:
                if g["align"] not in ("left", "center", "right"):
                    errors.append(f"{key}: align muss left, center oder right sein")
                elif "Grafiktext" not in e.get("info", ""):
                    errors.append(f"{key}: align nur für Grafiktext (Mengentext bricht im Rahmen um)")
                else:
                    fit["align"] = g["align"]
            if fit:
                fits[key] = fit
    # Stilnamen je Art eindeutig
    for kind in STYLE_KINDS:
        seen = {}
        for key, tr in translations.items():
            if key.startswith(f"style/{kind}/"):
                if tr in seen:
                    errors.append(f"{key}: {STYLE_KINDS[kind]} «{tr}» doppelt (auch {seen[tr]})")
                seen[tr] = key
    title = (data.get("title") or {}).get("translation")
    return ex, (translations, fits), errors, warnings, data, title


def short(value):
    text = "".join(value) if isinstance(value, list) else str(value)
    text = " ".join(text.split())
    return text if len(text) <= 50 else text[:49] + "…"


def report(errors, warnings):
    for w in warnings:
        print(f"Warnung: {w}", file=sys.stderr)
    for e in errors:
        print(f"Fehler: {e}", file=sys.stderr)


def check(args):
    _, (translations, _), errors, warnings, _, title = validate(args.source, args.translation)
    if not title:
        warnings.append("title.translation fehlt (sonst --title bei apply)")
    report(errors, warnings)
    print(f"{len(translations)} Einträge geprüft: {len(errors)} Fehler, {len(warnings)} Warnungen")
    return 1 if errors else 0


# ---------------------------------------------------------------- Zurückschreiben

def split_paragraph(paragraph, runs_text):
    """Läufe einsetzen; \\n in einem Lauf beginnt einen neuen Absatz mit denselben Absatzeigenschaften."""
    result = []
    current = dict(paragraph)
    current_runs = []
    for run, text in zip(paragraph.get("runs", []), runs_text):
        pieces = text.split("\n")
        for n, piece in enumerate(pieces):
            if n > 0:
                current["runs"] = current_runs
                result.append(current)
                current = {k: v for k, v in paragraph.items() if k not in ("anchor", "dropCap")}
                current_runs = []
            r = dict(run)
            r["text"] = piece
            current_runs.append(r)
    current["runs"] = current_runs
    result.append(current)
    return result


def rename_sheet_refs(formula, renames):
    """Bezüge auf umbenannte Tabellen in einer Formel: «Positionen!F9», «'Name mit Leerzeichen'!A1»."""
    for old, new in renames.items():
        target = f"'{new}'" if re.search(r"[^\w]", new) else new
        formula = formula.replace(f"'{old}'!", target + "!")
        formula = re.sub(r"(?<![\w'])" + re.escape(old) + r"!", lambda m: target + "!", formula)
    return formula


def plain(text):
    # Text eines Absatzes ohne Felder und Variablen (wie Document::placedParagraphs)
    return VARIABLE.sub("", text).replace(PAGE_FIELD, "").replace(PAGES_FIELD, "")


def apply_translation(document, ex, translations, lang, fits=None):
    fits = fits or {}
    styles = {kind: {} for kind in STYLE_KINDS}
    for key, tr in translations.items():
        if key.startswith("style/"):
            _, kind, name = key.split("/", 2)
            styles[kind][name] = tr
    paragraph_styles = styles["paragraph"]
    names = {key[5:]: tr for key, tr in translations.items() if key.startswith("name/")}
    # Namensmuster «Tag {}» -> «Jour {}»
    name_patterns = [(re.compile("^" + re.escape(key[6:-2]) + r"(\d[\d\-.:/]*)$"), tr)
                     for key, tr in translations.items() if key.startswith("names/")]

    def renamed(name):
        if name in names:
            return names[name]
        for pattern, tr in name_patterns:
            m = pattern.match(name)
            if m:
                return tr.replace("{}", m.group(1))
        return None
    # Tabellennamen kommen in Formeln vor («Positionen!F9»): Bezüge ziehen mit
    table_renames = {old: names[old] for old in ex.table_names if old in names and names[old] != old}
    changed = collections.Counter()

    # Überschriften mit Anker: übersetzter Text für das Inhaltsverzeichnis
    headings = {}
    for anchor, (text_id, index) in ex.anchors.items():
        tr = translations.get(f"text/{text_id}/{index}")
        if isinstance(tr, list) and tr:
            headings[anchor] = plain(from_tokens("".join(tr), paragraph_styles)).replace("\n", " ")

    def visit(node):
        t = node.get("type")
        if isinstance(node.get("name"), str) and renamed(node["name"]) is not None:
            node["name"] = renamed(node["name"])
            changed["Namen"] += 1
        for key in ("objectStyle",):
            if node.get(key) in styles["object"]:
                node[key] = styles["object"][node[key]]
        for key in ("fillColorStyle", "strokeColorStyle"):
            if node.get(key) in styles["color"]:
                node[key] = styles["color"][node[key]]
        if t == "text":
            new_paragraphs = []
            for i, p in enumerate(node.get("paragraphs", [])):
                key = f"text/{node['id']}/{i}"
                if (node["id"], i) in ex.toc_derived:
                    run = p["runs"][0]
                    m = TOC_ENTRY.match(run.get("text", ""))
                    if m.group(2) in headings:
                        run["text"] = headings[m.group(2)] + run["text"][len(m.group(1)):]
                        changed["Verzeichniseinträge"] += 1
                    pieces = [p]
                elif key in translations:
                    tr = translations[key]
                    if not tr:
                        changed["entfernte Absätze"] += 1
                        continue
                    pieces = split_paragraph(p, [from_tokens(x, paragraph_styles) for x in tr])
                    fit = fits.get(key, {})
                    for piece in pieces:
                        # Ausrichtung: «tangenta --template-refresh --compare» hält dann Mitte bzw. rechte Kante der Vorlage
                        if fit.get("align") == "left":
                            piece.pop("align", None)
                        elif "align" in fit:
                            piece["align"] = fit["align"]
                        for run in piece.get("runs", []):
                            if "scale" in fit and isinstance(run.get("size"), (int, float)):
                                run["size"] = round(run["size"] * fit["scale"], 2)
                            if "tracking" in fit:
                                if fit["tracking"]:
                                    run["tracking"] = fit["tracking"]
                                else:
                                    run.pop("tracking", None)
                    if fit:
                        changed["angepasste Absätze"] += 1
                    changed["Absätze"] += 1
                else:
                    pieces = [p]
                for piece in pieces:
                    if piece.get("style") in paragraph_styles:
                        piece["style"] = paragraph_styles[piece["style"]]
                    for run in piece.get("runs", []):
                        if run.get("charStyle") in styles["character"]:
                            run["charStyle"] = styles["character"][run["charStyle"]]
                        # Variablen in unübersetzten Absätzen (Kolumnentitel) folgen den Stilnamen
                        run["text"] = VARIABLE.sub(lambda m: VAR_START + rename_spec(m.group(1), paragraph_styles) + VAR_END,
                                                   run.get("text", ""))
                new_paragraphs.extend(pieces)
            if "paragraphs" in node:
                node["paragraphs"] = new_paragraphs
            generator = node.get("generator")
            if isinstance(generator, dict):
                for level in generator.get("levels", []):
                    if level.get("style") in paragraph_styles:
                        level["style"] = paragraph_styles[level["style"]]
                if node["id"] in ex.toc_titles:
                    tr = translations.get(f"text/{node['id']}/{ex.toc_titles[node['id']]}")
                    if isinstance(tr, list) and tr:
                        generator["title"] = plain(from_tokens("".join(tr), paragraph_styles))
                elif f"toc/{node['id']}/title" in translations:
                    generator["title"] = translations[f"toc/{node['id']}/title"]
        elif t == "table":
            cols = len(node.get("columns", [])) or 1
            for index, cell in enumerate(node.get("cells", [])):
                row, col = divmod(index, cols)
                key = f"cell/{node['id']}/{row}/{col}"
                if key in translations:
                    cell["text"] = translations[key]
                    changed["Zellen"] += 1
                elif isinstance(cell.get("text"), str) and cell["text"].startswith("=") and "!" in cell["text"]:
                    cell["text"] = rename_sheet_refs(cell["text"], table_renames)
        elif t == "qrcode":
            for field in list(node.get("values", {})):
                key = f"qr/{node['id']}/{field}"
                if key in translations:
                    node["values"][field] = translations[key]
                    changed["Codes"] += 1
        elif t == "barcode":
            key = f"barcode/{node['id']}"
            if key in translations:
                node["data"] = translations[key]
                changed["Codes"] += 1
        elif t == "qrbill":
            for field in list(node.get("values", {})):
                key = f"qrbill/{node['id']}/{field}"
                if key in translations:
                    node["values"][field] = translations[key]
                    changed["Codes"] += 1
            # Beschriftung des Zahlteils in der Sprache der Vorlage (de, fr, it, en)
            if lang in ("de", "fr", "it", "en"):
                node["language"] = lang
        for child in node.get("children", []):
            visit(child)

    root = document["root"]
    visit(root)
    master = next((c for c in root.get("children", []) if c.get("type") == "masterPage"), None)
    sheet = ((master or {}).get("options") or {}).get("styles") or {}
    for kind, renames in styles.items():
        for s in sheet.get(kind, []):
            if s.get("name") in renames:
                s["name"] = renames[s["name"]]
                changed["Stile"] += 1
            if kind == "paragraph" and s.get("next") in renames:
                s["next"] = renames[s["next"]]
            chars = s.get("chars")
            if isinstance(chars, dict) and chars.get("charStyle") in styles["character"]:
                chars["charStyle"] = styles["character"][chars["charStyle"]]
    return changed


def category_hint(out, lang):
    """Warnung, wenn der Ordner der Ausgabe keine bekannte Kategorie der Sprache ist."""
    parts = Path(out).resolve().parts
    if len(parts) < 3 or parts[-3] != lang:
        return f"Ausgabe nicht unter <...>/{lang}/<Kategorie>/: {out}"
    known = {names.get(lang) for names in CATEGORIES.values()} if lang != "de" else set(CATEGORIES)
    if parts[-2] not in known:
        return f"Kategorie-Ordner «{parts[-2]}» ist für {lang} nicht festgelegt (texts.py categories)"
    return None


def apply(args):
    if args.lang not in LANGUAGES:
        raise Problem(f"--lang: eine von {', '.join(LANGUAGES)}")
    out = Path(args.out)
    if out.suffix != ".vte":
        raise Problem(f"{out}: Endung .vte erwartet")
    if not out.name.isascii() or " " in out.name:
        raise Problem(f"{out.name}: Dateiname nur ASCII ohne Leerzeichen")
    if out.resolve() == Path(args.source).resolve():
        raise Problem("Ausgabe und Vorlage sind dieselbe Datei")
    ex, (translations, fits), errors, warnings, data, title = validate(args.source, args.translation)
    title = args.title or title
    if not title:
        errors.append("Titel fehlt: --title oder title.translation in der Übersetzungsdatei")
    hint = category_hint(out, args.lang)
    if hint:
        warnings.append(hint)
    report(errors, warnings)
    if errors:
        print(f"Nicht geschrieben: {len(errors)} Fehler", file=sys.stderr)
        return 1
    entries, manifest, document = read_vte(args.source)
    changed = apply_translation(document, ex, translations, args.lang, fits)
    manifest["title"] = title
    manifest["language"] = args.lang
    out.parent.mkdir(parents=True, exist_ok=True)
    write_vte(out, entries, manifest, document, drop={"thumbnail.png"})
    print(f"{out}: «{title}» ({args.lang}), {', '.join(f'{k} {v}' for k, v in sorted(changed.items()))}")
    print("Weiter: tangenta --template-refresh (Vorschaubild, Seitenbilder, Bericht)")
    return 0


def set_manifest(args):
    entries, manifest, _ = read_vte(args.file)
    if args.title is None and args.lang is None:
        print(json.dumps(manifest, ensure_ascii=False, indent=2))
        return 0
    if args.lang is not None and args.lang not in LANGUAGES:
        raise Problem(f"--lang: eine von {', '.join(LANGUAGES)}")
    for key, value in (("title", args.title), ("language", args.lang)):
        if value is None:
            continue
        if value:
            manifest[key] = value
        else:
            manifest.pop(key, None)
    write_vte(args.file, entries, manifest)
    print(f"{args.file}: title «{manifest.get('title', '')}», language «{manifest.get('language', '')}»")
    return 0


def categories(_args):
    print(f"{'de':26} {'en':28} {'fr':20} it")
    for de, names in CATEGORIES.items():
        print(f"{de:26} {names['en']:28} {names['fr']:20} {names['it']}")
    return 0


def main(argv=None):
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("extract", help="Texte zum Übersetzen herausziehen")
    p.add_argument("source")
    p.add_argument("out")
    p.add_argument("--lang", choices=LANGUAGES)
    p.add_argument("--previous", help="frühere Übersetzungsdatei: unveränderte Einträge übernehmen")
    p.set_defaults(run=extract)
    p = sub.add_parser("check", help="Übersetzung prüfen")
    p.add_argument("source")
    p.add_argument("translation")
    p.set_defaults(run=check)
    p = sub.add_parser("apply", help="Übersetzung in eine Kopie schreiben")
    p.add_argument("source")
    p.add_argument("translation")
    p.add_argument("out")
    p.add_argument("--lang", required=True)
    p.add_argument("--title")
    p.set_defaults(run=apply)
    p = sub.add_parser("manifest", help="Titel/Sprache im Manifest setzen (ohne Angaben: zeigen)")
    p.add_argument("file")
    p.add_argument("--title")
    p.add_argument("--lang")
    p.set_defaults(run=set_manifest)
    p = sub.add_parser("categories", help="Kategorie-Ordner in vier Sprachen")
    p.set_defaults(run=categories)
    args = parser.parse_args(argv)
    try:
        return args.run(args)
    except Problem as e:
        print(f"Fehler: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
