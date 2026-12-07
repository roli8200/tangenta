#!/usr/bin/env python3
"""Prüfstand: bedient das GEBAUTE TANGENTA über die echte Oberfläche wie ein Mensch und prüft, ob sie richtig reagiert.

Gestartet von tests/pruefstand.sh (eigener Bildschirm, Barrierefreiheit an). Eingaben gehen als echte Maus- und
Tastaturereignisse (xdotool) an die Stelle, an der ein Bedienelement auf dem Bildschirm steht; welches Element wo
steht, liefert die Barrierefreiheit (AT-SPI), wie ein Bildschirmleser es sieht. Geprüft wird, was ein Mensch sieht:
Bildschirmbilder (verändert sich die Zeichnung? bleibt das Objekt beim Ziehen am Platz?) und die sichtbaren
Bedienelemente (öffnet sich ein Fenster, wo steht die Hauptaktion, schliesst Escape, ist der Knopf beschriftet?).

Erweitern: eine Funktion «pruef_…» schreiben und in PRUEFUNGEN eintragen. Befunde mit fehler()/hinweis() melden.
"""
import argparse
import html
import json
import os
import re
import subprocess
import sys
import time
import traceback

import gi

gi.require_version("Atspi", "2.0")
from gi.repository import Atspi  # noqa: E402
from PIL import Image, ImageChops, ImageDraw, ImageOps, ImageStat  # noqa: E402

BREITE, HOEHE = 1920, 1080
ARGS = None
ERGEBNISSE = []      # je Prüfung: bereich, name, status (ok/fehler/hinweis), meldung, bild
BEREICH = ["Start"]
BILDNR = [0]

# Befehle, die das Programm beenden, drucken, ins Netz gehen, die Sprache umstellen (Neustart) oder Fenster und
# Dokumente schliessen: nicht automatisch auslösen (wie tst_release)
AUSGENOMMEN = [
    "Datei/Neu", "Datei/Schliessen", "Datei/Alle schliessen", "Datei/Drucken", "Datei/Druckvorschau", "Datei/Beenden",
    "Datei/Bildersuche", "Datei/Zuletzt geöffnete", "Datei/Öffnen", "Bitmaps/Bildersuche", "Bitmaps/Bild mit KI",
    "Bitmaps/Bild freistellen", "Extras/KI-Assistent", "Ansicht/Sprache", "Ansicht/Oberflächengrösse",
    "Fenster/Schliessen", "Fenster/Alle schliessen", "Fenster/Andockfenster/KI", "Hilfe/TANGENTA im Web",
    "Hilfe/Nach neuer Version", "Ansicht/Ganzseitenvorschau", "Ansicht/Vorschau markierter Objekte", "Fenster/Neues Fenster",
]
# Menüeinträge, die sich als Auswahlgruppe gezeigt haben (Klick nimmt einem Nachbarn das Häkchen): (Menü, Eintrag)
AUSWAHLGRUPPE = set()
# Wörter für Knöpfe, die einen Dialog abbrechen oder nur schliessen (alles andere ist eine Hauptaktion)
ABBRECHEN = {"abbrechen", "cancel"}
NEBEN = {"hilfe", "help", "zurücksetzen", "standard", "vorgaben", "alle zurücksetzen"}


# --- Ergebnisse -------------------------------------------------------------------------------------------------

def bild(name, img=None, markiere=None):
    """Bildschirmbild für den Bericht speichern; markiere = Rechteck (x, y, w, h), das rot umrandet wird."""
    img = img or grab()
    if markiere:
        img = img.copy()
        d = ImageDraw.Draw(img)
        x, y, w, h = markiere
        for k in range(3):
            d.rectangle((x - 4 - k, y - 4 - k, x + w + 4 + k, y + h + 4 + k), outline=(230, 30, 30))
    BILDNR[0] += 1
    datei = f"{BILDNR[0]:03d}-{re.sub(r'[^A-Za-z0-9äöüÄÖÜ-]+', '_', name)[:60]}.png"
    img.save(os.path.join(ARGS.bericht, datei))
    return datei


def melde(status, name, meldung="", img=None, markiere=None):
    eintrag = {"bereich": BEREICH[0], "name": name, "status": status, "meldung": meldung, "bild": None}
    if status != "ok" and (img is not None or markiere is not None or status == "fehler"):
        try:
            eintrag["bild"] = bild(name, img, markiere)
        except Exception:  # noqa: BLE001
            pass
    ERGEBNISSE.append(eintrag)
    zeichen = {"ok": "  ok ", "fehler": "FEHLER", "hinweis": "Hinweis"}[status]
    print(f"[{zeichen}] {BEREICH[0]} / {name}" + (f": {meldung}" if meldung else ""), flush=True)


def ok(name, meldung=""):
    melde("ok", name, meldung)


def fehler(name, meldung, img=None, markiere=None):
    melde("fehler", name, meldung, img, markiere)


def hinweis(name, meldung, img=None, markiere=None):
    melde("hinweis", name, meldung, img, markiere)


def pruefe(bedingung, name, meldung_fehler, markiere=None, img=None):
    if bedingung:
        ok(name)
    else:
        fehler(name, meldung_fehler, img=img, markiere=markiere)
    return bedingung


# --- Bildschirm und Eingabe (wie ein Mensch: Maus und Tastatur) ------------------------------------------------

def grab():
    raw = subprocess.run(["ffmpeg", "-v", "error", "-f", "x11grab", "-video_size", f"{BREITE}x{HOEHE}", "-i", os.environ["DISPLAY"],
                          "-frames:v", "1", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], capture_output=True, check=True).stdout
    return Image.frombytes("RGB", (BREITE, HOEHE), raw)


def x(*args):
    subprocess.run(["xdotool", *map(str, args)], check=True)


def maus(px, py):
    x("mousemove", int(px), int(py))
    time.sleep(.05)


def klick(px, py, taste=1, doppelt=False, warte=.35):
    maus(px, py)
    time.sleep(.1)
    x("click", "--repeat", 2 if doppelt else 1, "--delay", 80, taste)
    time.sleep(warte)


def ziehen(a, b, schritte=12, warte=.3, loslassen=True):
    maus(*a)
    time.sleep(.1)
    x("mousedown", 1)
    for i in range(1, schritte + 1):
        maus(a[0] + (b[0] - a[0]) * i / schritte, a[1] + (b[1] - a[1]) * i / schritte)
        time.sleep(.02)
    time.sleep(.15)
    if loslassen:
        x("mouseup", 1)
        time.sleep(warte)


def los():
    x("mouseup", 1)
    time.sleep(.3)


# xdotool schickt F-Tasten im virtuellen Bildschirm über eine Belegung mit Alt (F4 kommt als Alt+F4 an). F-Tasten samt
# Umschaltern darum direkt als Tastencodes über XTest senden (wie tests/…/drive.py der Videos).
_MODS = {"ctrl": "Control_L", "shift": "Shift_L", "alt": "Alt_L", "super": "Super_L"}
_XLIB = {}


def _xtest(kombi):
    import ctypes
    if not _XLIB:
        x11, xtst = ctypes.CDLL("libX11.so.6"), ctypes.CDLL("libXtst.so.6")
        x11.XOpenDisplay.restype = ctypes.c_void_p
        x11.XStringToKeysym.restype = ctypes.c_ulong
        x11.XStringToKeysym.argtypes = [ctypes.c_char_p]
        x11.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
        x11.XFlush.argtypes = [ctypes.c_void_p]
        xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint, ctypes.c_int, ctypes.c_ulong]
        _XLIB.update(x11=x11, xtst=xtst, dpy=ctypes.c_void_p(x11.XOpenDisplay(None)))
    x11, xtst, dpy = _XLIB["x11"], _XLIB["xtst"], _XLIB["dpy"]
    teile = [_MODS.get(t.lower(), t) for t in kombi.split("+")]
    codes = [x11.XKeysymToKeycode(dpy, x11.XStringToKeysym(t.encode())) for t in teile]
    for c in codes:
        xtst.XTestFakeKeyEvent(dpy, c, 1, 0)
    for c in reversed(codes):
        xtst.XTestFakeKeyEvent(dpy, c, 0, 0)
    x11.XFlush(dpy)


def taste(*kombis, warte=.3):
    for k in kombis:
        letzte = k.split("+")[-1]
        if letzte[:1] == "F" and letzte[1:].isdigit():
            _xtest(k)
        else:
            x("key", "--clearmodifiers", k)
        time.sleep(warte)


def tippe(text):
    """Text eintippen wie auf einer Tastatur (der Prüfstand stellt eine Schweizer Belegung ein: Umlaute sind Tasten)."""
    time.sleep(.5)
    x("type", "--delay", 70, "--", text)
    time.sleep(.3)


def unterschied(a, b, box=None):
    """Anteil der Bildpunkte (0..1), die sich deutlich unterscheiden; box = (x, y, w, h)."""
    if box:
        bx, by, bw, bh = [int(v) for v in box]
        a = a.crop((bx, by, bx + bw, by + bh))
        b = b.crop((bx, by, bx + bw, by + bh))
    d = ImageChops.difference(a, b).convert("L").point(lambda v: 255 if v > 40 else 0)
    hist = d.histogram()
    return hist[255] / max(1, a.width * a.height)


def rote_flaeche(img, box):
    """Rechteck (x, y, w, h) der kräftig roten Bildpunkte in box (das rot gefüllte Prüfobjekt), oder None."""
    bx, by, bw, bh = [int(v) for v in box]
    r, g, bl = img.crop((bx, by, bx + bw, by + bh)).split()
    maske = ImageChops.multiply(ImageChops.multiply(r.point(lambda v: 255 if v > 200 else 0), g.point(lambda v: 255 if v < 60 else 0)),
                                bl.point(lambda v: 255 if v < 60 else 0))
    rr = maske.getbbox()
    return None if not rr else (bx + rr[0], by + rr[1], rr[2] - rr[0], rr[3] - rr[1])


def blaue_mitte(img, box):
    """Mitte der kräftig blauen Bildpunkte in box (die blau gefüllte Prüf-Ellipse), oder None."""
    bx, by, bw, bh = [int(v) for v in box]
    r, g, bl = img.crop((bx, by, bx + bw, by + bh)).split()
    maske = ImageChops.multiply(ImageChops.multiply(r.point(lambda v: 255 if v < 60 else 0), g.point(lambda v: 255 if v < 60 else 0)),
                                bl.point(lambda v: 255 if v > 200 else 0))
    rr = maske.getbbox()
    return None if not rr else (bx + (rr[0] + rr[2]) / 2, by + (rr[1] + rr[3]) / 2)


def geaendert(a, b, box, mindest=40):
    """Ob sich in box mindestens «mindest» Bildpunkte deutlich verändert haben (auch dünne Linien zählen)."""
    bx, by, bw, bh = [int(v) for v in box]
    bx, by = max(0, bx), max(0, by)
    d = ImageChops.difference(a.crop((bx, by, bx + bw, by + bh)), b.crop((bx, by, bx + bw, by + bh)))
    return d.convert("L").point(lambda v: 255 if v > 40 else 0).histogram()[255] >= mindest


def _ohne_gegenstueck(g, v, innen, sx, sy):
    """Bildpunkte von g (innerhalb innen), die in v in der Nachbarschaft (±sx, ±sy) keine Entsprechung haben."""
    gg = g.crop(innen)
    m = None
    for dx in range(-sx, sx + 1):
        for dy in range(-sy, sy + 1):
            w = v.crop((innen[0] + dx, innen[1] + dy, innen[2] + dx, innen[3] + dy))
            # Unterschied in Farbe, nicht nur in Helligkeit (Rot und das Grau daraus sind gleich hell)
            d = ImageChops.difference(gg, w).convert("L")
            m = d if m is None else ImageChops.darker(m, d)
    return m.point(lambda w: 255 if w > 40 else 0).histogram()[255]


def wie_vorher(grund, img, box, mindest=60, sx=10, sy=2):
    """Sieht img in box aus wie grund? Verschiebungen des ganzen Bildes um ein paar Punkte zählen nicht (kommt z.B. ein
    Reiter an die Andockleiste, rückt «Seite einpassen» die Seite). In beide Richtungen geprüft: was in einem Bild
    keine Entsprechung in der Nähe hat, zählt; so fällt auch eine dazugekommene dünne Linie auf."""
    if not geaendert(grund, img, box, mindest):
        return True
    bx, by, bw, bh = [int(v) for v in box]
    bx, by = max(0, bx), max(0, by)
    innen = (bx + sx, by + sy, bx + bw - sx, by + bh - sy)
    return max(_ohne_gegenstueck(grund, img, innen, sx, sy), _ohne_gegenstueck(img, grund, innen, sx, sy)) < mindest


def bedeckt(img, grund, box):
    """Rechteck (x, y, w, h) der Bildpunkte, die sich vom Grund unterscheiden (innerhalb box), oder None."""
    bx, by, bw, bh = [int(v) for v in box]
    d = ImageChops.difference(img.crop((bx, by, bx + bw, by + bh)), grund.crop((bx, by, bx + bw, by + bh)))
    d = d.convert("L").point(lambda v: 255 if v > 40 else 0)
    r = d.getbbox()
    return None if not r else (bx + r[0], by + r[1], r[2] - r[0], r[3] - r[1])


# --- Barrierefreiheit (AT-SPI): was steht wo ------------------------------------------------------------------

class Ui:
    def __init__(self, pid):
        self.pid = pid
        self.app = None

    def verbinden(self, frist=40):
        ende = time.time() + frist
        while time.time() < ende:
            d = Atspi.get_desktop(0)
            for i in range(d.get_child_count()):
                a = d.get_child_at_index(i)
                try:
                    if a and a.get_process_id() == self.pid:
                        self.app = a
                        if self.hauptfenster():
                            return True
                except Exception:  # noqa: BLE001
                    pass
            time.sleep(.5)
        return False

    def fenster(self):
        out = []
        for i in range(self.app.get_child_count()):
            c = self.app.get_child_at_index(i)
            if c and c.get_role_name() in ("frame", "dialog", "alert", "window", "file chooser") and zeigt(c):
                out.append(c)
        return out

    def hauptfenster(self):
        for f in self.fenster():
            if f.get_role_name() == "frame" and "TANGENTA" in (f.get_name() or ""):
                return f
        return None

    def dialoge(self):
        return [f for f in self.fenster() if f.get_role_name() != "frame" or "TANGENTA" not in (f.get_name() or "")]


def lebt():
    """Läuft das Programm noch (Prozess vorhanden)?"""
    try:
        os.kill(ARGS.pid, 0)
        return True
    except OSError:
        return False


def hauptfenster_abwarten(frist=4.0):
    ende = time.time() + frist
    while time.time() < ende:
        h = UI.hauptfenster()
        if h is not None:
            return h
        time.sleep(.3)
    return None


def rolle(n):
    try:
        return n.get_role_name()
    except Exception:  # noqa: BLE001
        return ""


def name(n):
    try:
        return n.get_name() or ""
    except Exception:  # noqa: BLE001
        return ""


def zustand(n, s):
    try:
        return n.get_state_set().contains(s)
    except Exception:  # noqa: BLE001
        return False


def zeigt(n):
    return zustand(n, Atspi.StateType.SHOWING)


def aktiv(n):
    return zustand(n, Atspi.StateType.ENABLED) or zustand(n, Atspi.StateType.SENSITIVE)


def lage(n):
    e = n.get_extents(Atspi.CoordType.SCREEN)
    return e.x, e.y, e.width, e.height


def mitte(n):
    x0, y0, w, h = lage(n)
    return x0 + w / 2, y0 + h / 2


def kinder(n):
    out = []
    try:
        for i in range(n.get_child_count()):
            c = n.get_child_at_index(i)
            if c:
                out.append(c)
    except Exception:  # noqa: BLE001
        pass
    return out


def suche(wurzel, wann, tiefe=25, nur_sichtbar=True, grenze=4000):
    """Alle Nachfahren, für die wann(knoten) wahr ist (Breitensuche, unsichtbare Zweige übersprungen)."""
    out, schlange, besucht = [], [(wurzel, 0)], 0
    while schlange and besucht < grenze:
        n, t = schlange.pop(0)
        besucht += 1
        for c in kinder(n):
            if nur_sichtbar and not zeigt(c):
                continue
            if wann(c):
                out.append(c)
            if t < tiefe:
                schlange.append((c, t + 1))
    return out


def eins(wurzel, rolle_=None, name_=None, **kw):
    r = suche(wurzel, lambda c: (rolle_ is None or rolle(c) == rolle_) and (name_ is None or name(c) == name_), **kw)
    return r[0] if r else None


def text_ohne_kuerzel(s):
    return s.replace("&", "").replace("…", "").replace("...", "").strip()


# --- Bausteine wie ein Mensch -----------------------------------------------------------------------------------

UI = None


def menue_oeffnen(pfad):
    """Menü über Klicks öffnen: Titel in der Menüleiste anklicken, Untermenüs mit der Maus aufklappen.
    Rückgabe: Liste der Einträge (Knoten) des zuletzt geöffneten Menüs, oder None."""
    haupt = UI.hauptfenster()
    leiste = eins(haupt, "menu bar", tiefe=2)
    teile = pfad.split("/")
    titel = next((m for m in kinder(leiste) if text_ohne_kuerzel(name(m)) == teile[0]), None)
    if not titel:
        return None
    klick(*mitte(titel), warte=.5)
    knoten = titel
    for teil in teile[1:]:
        eintraege = menue_eintraege(knoten)
        ziel = next((e for e in eintraege if text_ohne_kuerzel(name(e)) == teil), None)
        if not ziel:
            return None
        maus(*mitte(ziel))
        time.sleep(.6)
        knoten = ziel
    return menue_eintraege(knoten)


def popup(knoten):
    """Das aufgeklappte Menü unter einem Menütitel, Menüeintrag oder Knopf mit Menü (Rolle «popup menu»)."""
    for c in kinder(knoten):
        if rolle(c) == "popup menu":
            return c
    return None


def untermenue(eintrag):
    return popup(eintrag) is not None


def menue_eintraege(knoten):
    """Sichtbare Einträge des geöffneten Menüs unter knoten (Menütitel, Eintrag mit Untermenü, Knopf mit Menü)."""
    pm = popup(knoten)
    if pm is None or not zeigt(pm):
        return []
    out = []
    for c in kinder(pm):
        if rolle(c) in ("menu item", "check menu item", "radio menu item", "menu") and zeigt(c):
            x0, y0, w, h = lage(c)
            if w > 0 and h > 0:
                out.append(c)
    return out


def menue_zu():
    for _ in range(4):
        taste("Escape", warte=.15)
    time.sleep(.2)


def bereit(frist=6.0):
    """Warten, bis das Programm wieder auf Eingaben reagiert (wie ein Mensch, der sieht, dass die Leiste fertig ist):
    zwei Bildschirmbilder im Abstand von 0,25 s gleich. Vorher eine Frage ans Programm (Lage des Hauptfensters): ein
    rechnendes Programm antwortet erst danach. Sonst sah ein beschäftigtes Programm (unveränderter Bildschirm) «bereit»
    aus, und gemessen wurde vor dem Ergebnis (Prüfstand 27.11.: Invertieren eines 69-MP-Bildes «ohne Wirkung»)."""
    ende = time.time() + frist
    while time.time() < ende:
        try:
            lage(UI.hauptfenster())
            break
        except Exception:  # noqa: BLE001
            time.sleep(.5)
    alt = grab()
    while time.time() < ende:
        time.sleep(.25)
        neu = grab()
        if unterschied(alt, neu) < 0.0002:
            return True
        alt = neu
    return False


def werkzeug(name_):
    kasten = eins(UI.hauptfenster(), "tool bar", "Hilfsmittel", tiefe=2)
    b = eins(kasten, name_=name_, tiefe=1) if kasten else None
    if not b:
        # der Knopf einer Ausklappliste zeigt das zuletzt gewählte Werkzeug der Gruppe: dann aus der Liste wählen
        ok_ = flyout_waehlen(name_)
        bereit()
        return ok_
    klick(*mitte(b))
    bereit()
    return True


def farbe_waehlen(rot=True):
    """Gewähltes Objekt einfärben wie ein Mensch: in der Farbpalette am rechten Rand ein kräftiges Rot (bzw. Blau)
    suchen und anklicken."""
    palette = eins(UI.hauptfenster(), "tool bar", "Farbpalette", tiefe=2)
    if not palette:
        return False
    x0, y0, w, h = lage(palette)
    img = grab()
    cx = x0 + w // 2
    for y in range(y0 + 4, y0 + h - 4):
        r, g, bl = img.getpixel((cx, y))
        if (rot and r > 200 and g < 60 and bl < 60) or (not rot and bl > 200 and r < 60 and g < 90):
            klick(cx, y + 3)
            return True
    return False


def zeichenflaeche():
    """Bereich der Zeichenfläche (Dokumentfenster im Arbeitsbereich)."""
    haupt = UI.hauptfenster()
    ebene = eins(haupt, "layered pane", tiefe=2)
    if ebene:
        x0, y0, w, h = lage(ebene)
        # unten 50 Punkte frei: Seitenleiste und waagrechter Rollbalken. Mit 30 traf der Klick «leere Ecke»
        # (fx + 8, fy + fh - 8) den Rollbalken und blätterte die Ansicht ganz nach links (27.11.).
        return x0 + 30, y0 + 50, w - 60, h - 100
    return 100, 200, 1300, 730


def rueckgaengig_aktiv():
    leiste = eins(UI.hauptfenster(), "tool bar", "Standard", tiefe=2)
    b = eins(leiste, name_="Rückgängig", tiefe=1) if leiste else None
    return bool(b and aktiv(b))


def alles_rueckgaengig(grenze=40):
    n = 0
    while rueckgaengig_aktiv() and n < grenze:
        taste("ctrl+z", warte=.25)
        n += 1
    return n


def dialog_abwarten(vorher, frist=3.0):
    ende = time.time() + frist
    while time.time() < ende:
        neu = [d for d in UI.dialoge() if d not in vorher]
        if neu:
            time.sleep(.4)
            return neu[0]
        time.sleep(.15)
    return None


KNOPF = ("push button", "button")


def knopfreihe(dialog):
    """Knöpfe der untersten Reihe eines Dialogs, von links nach rechts (Qt meldet sie als «button»)."""
    knoepfe = [k for k in suche(dialog, lambda c: rolle(c) in KNOPF, tiefe=8) if lage(k)[2] > 0]
    if not knoepfe:
        return []
    unten = max(lage(k)[1] for k in knoepfe)
    reihe = [k for k in knoepfe if abs(lage(k)[1] - unten) < 8]
    return sorted(reihe, key=lambda k: lage(k)[0])


def mm_box_px(box):
    """(x, y, w, h) als Ausschnitt (links, oben, rechts, unten) für PIL."""
    x0, y0, w0, h0 = [int(v) for v in box]
    return (x0, y0, x0 + w0, y0 + h0)


def zeile_bild(eintrag):
    """Bild des Anfangs einer Menüzeile (Häkchen und Symbol, vor dem Text)."""
    x0, y0, w0, h0 = [int(v) for v in lage(eintrag)]
    return grab().crop((x0, y0, x0 + min(64, w0), y0 + h0))


def deutlich_anders(a, b):
    """Zahl der Bildpunkte, die sich deutlich unterscheiden (in irgendeinem Farbkanal mehr als 80)."""
    if a.size != b.size:
        b = b.resize(a.size)
    rr, gg, bb = ImageChops.difference(a, b).split()
    m = ImageChops.lighter(ImageChops.lighter(rr, gg), bb)
    return m.point(lambda v: 255 if v > 80 else 0).histogram()[255]


def bildflaeche(dialog):
    """Die grosse Bildfläche eines Dialogs (Vorschau, Arbeitsfläche): ein Element ohne Kinder, das mindestens ein
    Achtel des Fensters bedeckt; None, wenn es keine gibt."""
    dx, dy, dw, dh = lage(dialog)
    if dw <= 0 or dh <= 0:
        return None
    kandidaten = [c for c in suche(dialog, lambda c: rolle(c) in ("label", "image", "filler", "panel", "drawing area", "canvas",
                                                                  "unknown") and not kinder(c), tiefe=12)]
    kandidaten = [c for c in kandidaten if lage(c)[2] * lage(c)[3] >= dw * dh / 8]
    return max(kandidaten, key=lambda c: lage(c)[2] * lage(c)[3]) if kandidaten else None


def fenster_breite(dialog, breite, hoehe):
    """Dialogfenster auf eine Grösse ziehen (wie ein Mensch am Rand, hier über den Fenstermanager). Der Dialog ist das
    aktive Fenster; die Suche nach dem Titel findet ihn unter Xvfb nicht."""
    try:
        x("getactivewindow", "windowsize", str(int(breite)), str(int(hoehe)))
    except Exception:  # noqa: BLE001
        pass
    time.sleep(.8)


# Beim Verbreitern bewusst anders (entschieden 27.11.): Menüpfad -> Grund
VERBREITERN_ANDERS = {
    "Bearbeiten/QR-Code einfügen": "die Eingabefelder (Adresse, Text) brauchen die Breite, ein grösserer QR-Code nützt nichts",
    "Ansicht/Farbtiefe des Bildschirms": "feste Grösse, nur Anzeige",
    "Hilfe/Über TANGENTA": "feste Grösse, nur Anzeige",
}


def vorschau_plausibel(dialog, pfad):
    """Plausibilität (ROKA 27.11.): Ein Dialog mit grosser Bildfläche soll beim Verbreitern das Bild wachsen lassen,
    nicht die Bedienelemente; die Vorschau soll sich mit dem Mausrad zoomen lassen."""
    flaeche = bildflaeche(dialog)
    if flaeche is None or pfad in VERBREITERN_ANDERS:
        return
    eigene = name(flaeche) == "Vorschau"   # Vorschau der Bilddialoge (PreviewView): dort sind es Fehler, sonst Hinweise
    melden = fehler if eigene else hinweis
    dx, dy, dw, dh = lage(dialog)
    fx_, fy_, fw_, fh_ = lage(flaeche)
    regler = [c for c in suche(dialog, lambda c: rolle(c) in ("slider", "spin button", "combo box", "text"), tiefe=12)
              if zeigt(c) and lage(c)[2] > 0]
    breiten = {id(c): lage(c)[2] for c in regler}
    fenster_breite(dialog, dw + 300, dh)
    nx, ny, nw, nh = lage(dialog)
    if nw >= dw + 150:
        gw = lage(flaeche)[2]
        gewachsen = [c for c in regler if lage(c)[2] > breiten[id(c)] + 100]
        if gw >= fw_ + 150:
            ok(f"{pfad}: Fenster verbreitern", f"Bildfläche {fw_} → {gw} Punkte breit")
        else:
            melden(f"{pfad}: Fenster verbreitern", f"die Bildfläche wächst nicht mit ({fw_} → {gw} Punkte)"
                   + (f", dafür {len(gewachsen)} Bedienelement(e) breiter" if gewachsen else ""), img=grab())
        fenster_breite(dialog, dw, dh)
    else:
        hinweis(f"{pfad}: Fenster verbreitern", f"Fenster lässt sich nicht verbreitern ({dw} → {nw} Punkte)")
    if not eigene:
        return   # Zoomen mit dem Mausrad erwartet nur die Bildvorschau der Bilddialoge
    # Mausrad über der Bildfläche: zoomt die Vorschau?
    fx_, fy_, fw_, fh_ = lage(flaeche)
    box = (fx_ + 4, fy_ + 4, fw_ - 8, fh_ - 8)
    vorher = grab()
    maus(fx_ + fw_ / 2, fy_ + fh_ / 2)
    for _ in range(3):
        x("click", "4")
        time.sleep(.15)
    time.sleep(.6)
    nachher = grab()
    if geaendert(vorher, nachher, box, mindest=200):
        ok(f"{pfad}: Vorschau zoomen", "Mausrad vergrössert")
    else:
        melden(f"{pfad}: Vorschau zoomen", "Mausrad über der Bildfläche ändert nichts (kein Zoom)", img=nachher)
    for _ in range(3):
        x("click", "5")
        time.sleep(.15)
    time.sleep(.3)


def dialog_pruefen(dialog, pfad):
    """Was ein Mensch an jedem Dialog sieht: beschriftete Knöpfe, Hauptaktion ganz rechts, Escape schliesst."""
    titel = name(dialog)
    try:
        vorschau_plausibel(dialog, pfad)
    except Exception as e:  # noqa: BLE001
        hinweis(f"{pfad}: Vorschau prüfen", f"ging nicht: {e}")
    reihe = knopfreihe(dialog)
    namen = [text_ohne_kuerzel(name(k)) for k in reihe]
    ohne = [k for k in suche(dialog, lambda c: rolle(c) in KNOPF and not name(c).strip() and lage(c)[2] > 0, tiefe=8)]
    if ohne:
        hinweis(f"{pfad}: Knöpfe ohne Beschriftung", f"{len(ohne)} Knopf/Knöpfe ohne Text oder Name in «{titel}»",
                markiere=lage(ohne[0]))
    if not reihe:
        hinweis(f"{pfad}: Knopfreihe", f"«{titel}» hat keine Knöpfe (oder die Barrierefreiheit meldet keine)", img=grab())
    if len(reihe) >= 2:
        klein = [n.lower() for n in namen]
        abbr = [i for i, n in enumerate(klein) if n in ABBRECHEN]
        haupt = [i for i, n in enumerate(klein) if n not in ABBRECHEN and n not in NEBEN]
        if abbr and haupt and max(haupt) < abbr[-1]:
            fehler(f"{pfad}: Hauptaktion ganz rechts", f"Reihe {namen}: «{namen[abbr[-1]]}» steht rechts von «{namen[max(haupt)]}»",
                   markiere=lage(reihe[abbr[-1]]))
        else:
            ok(f"{pfad}: Knopfreihe", " | ".join(namen))
    # Escape schliesst den Dialog
    taste("Escape", warte=.6)
    if dialog in UI.dialoge() and zeigt(dialog):
        fehler(f"{pfad}: Escape schliesst", f"«{titel}» blieb nach Escape offen")
        for k in reihe:
            if text_ohne_kuerzel(name(k)).lower() in ABBRECHEN | {"schliessen", "close", "ok"}:
                klick(*mitte(k))
                break
        if dialog in UI.dialoge():
            taste("alt+F4")
    else:
        ok(f"{pfad}: Escape schliesst")


# --- Prüfungen ----------------------------------------------------------------------------------------------------

def pruef_start():
    haupt = UI.hauptfenster()
    pruefe(haupt is not None, "Hauptfenster erscheint", "kein Hauptfenster")
    leiste = eins(haupt, "menu bar", tiefe=2)
    menues = [text_ohne_kuerzel(name(m)) for m in kinder(leiste)] if leiste else []
    pruefe(len(menues) >= 10, "Menüleiste", f"nur {menues}")
    # jedes Bedienelement in den Leisten hat einen Namen (sonst sagt der Bildschirmleser nichts, und meist fehlt
    # auch der Tooltip)
    for leistenname in ("Standard", "Hilfsmittel"):
        l = eins(haupt, "tool bar", leistenname, tiefe=2)
        if not l:
            fehler(f"Leiste {leistenname}", "nicht gefunden")
            continue
        namenlos = [k for k in kinder(l) if rolle(k) in ("push button", "button", "check box", "push button menu", "toggle button")
                    and not name(k).strip() and lage(k)[2] > 0]
        if namenlos:
            fehler(f"Leiste {leistenname}: alle Knöpfe benannt", f"{len(namenlos)} Knopf/Knöpfe ohne Namen (Tooltip/Bildschirmleser)",
                   markiere=lage(namenlos[0]))
        else:
            ok(f"Leiste {leistenname}: alle Knöpfe benannt")
    # Reaktionszeit: das erste Umschalten aufs Textwerkzeug (die Eigenschaftsleiste zeigt dann die Schriften)
    kasten = eins(haupt, "tool bar", "Hilfsmittel", tiefe=2)
    knopf = eins(kasten, name_="Text", tiefe=1) if kasten else None
    if knopf:
        def umschalten(k):
            t0 = time.time()
            klick(*mitte(k), warte=0)
            bereit(frist=10)
            return time.time() - t0

        # Vergleich: ein einfaches Werkzeug genauso gemessen (Bildschirm muss stillstehen, der Tooltip über dem Knopf
        # gehört dazu); zählt nur, was das Textwerkzeug länger braucht
        hand = eins(kasten, name_="Rechteck", tiefe=1)
        grund = umschalten(hand) if hand else 0.0
        werkzeug("Auswahl")
        mehr = umschalten(knopf) - grund
        if mehr > 0.7:
            hinweis("Textwerkzeug wählen: Reaktionszeit", f"das erste Umschalten dauert {mehr:.1f} s länger als bei einem einfachen Werkzeug")
        else:
            ok("Textwerkzeug wählen: Reaktionszeit", f"{max(0.0, mehr):.1f} s mehr als ein einfaches Werkzeug ({grund:.1f} s)")
        werkzeug("Auswahl")
    # Schweizer Schreibweise: kein ß in sichtbaren Texten des Hauptfensters
    mit_sz = sorted({name(n) for n in suche(haupt, lambda c: "ß" in name(c), tiefe=12, nur_sichtbar=False)})
    if mit_sz:
        hinweis("Kein ß in der Oberfläche", "Texte mit ß: " + ", ".join(mit_sz[:8]))
    else:
        ok("Kein ß in der Oberfläche")


def pruef_menues():
    """Jedes Menü öffnet per Klick, jeder Eintrag ist beschriftet, Escape schliesst."""
    leiste = eins(UI.hauptfenster(), "menu bar", tiefe=2)
    for m in kinder(leiste):
        titel = text_ohne_kuerzel(name(m))
        eintraege = menue_oeffnen(titel)
        if not eintraege:
            fehler(f"Menü {titel} öffnet", "nach dem Klick keine Einträge sichtbar")
            menue_zu()
            continue
        leer = [e for e in eintraege if not text_ohne_kuerzel(name(e))]
        if leer:
            fehler(f"Menü {titel}: Einträge beschriftet", f"{len(leer)} Einträge ohne Text", markiere=lage(leer[0]))
        else:
            ok(f"Menü {titel} öffnet", f"{len(eintraege)} Einträge")
        menue_zu()
        offen = menue_eintraege(m)
        pruefe(not offen, f"Menü {titel}: Escape schliesst", "Menü blieb offen")


def seite_leeren():
    """Leere Seite wie ein Mensch: in die Seite klicken, alles auswählen und löschen (Reste früherer Bereiche
    verfälschen sonst Vergleiche und Auswahl)."""
    fx, fy, fw, fh = zeichenflaeche()
    werkzeug("Auswahl")
    klick(fx + fw * .5, fy + fh * .5)
    taste("ctrl+a", warte=.3)
    taste("Delete", warte=.5)
    taste("Escape")


def vorbereiten_zeichnung():
    """Wie ein Mensch ein paar Objekte zeichnen: Rechteck, Ellipse, Text (auf leerer Seite)."""
    seite_leeren()
    fx, fy, fw, fh = zeichenflaeche()
    werkzeug("Rechteck")
    ziehen((fx + fw * .25, fy + fh * .2), (fx + fw * .45, fy + fh * .4))
    farbe_waehlen()
    werkzeug("Ellipse")
    ziehen((fx + fw * .55, fy + fh * .2), (fx + fw * .7, fy + fh * .45))
    farbe_waehlen(rot=False)
    werkzeug("Text")
    klick(fx + fw * .3, fy + fh * .65)
    tippe("Liederbüchlein")
    taste("Escape")
    werkzeug("Auswahl")
    taste("Escape")


def pruef_zeichnen():
    """Jedes Zeichenwerkzeug: Ziehen auf der Seite zeichnet etwas Sichtbares, Rückgängig nimmt es weg, Wiederherstellen
    bringt es zurück."""
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    for wz, a, b in (("Rechteck", (.3, .3), (.5, .5)), ("Ellipse", (.3, .3), (.5, .55)), ("Polygon", (.3, .3), (.5, .55)),
                     ("Freihand", (.3, .3), (.55, .5)), ("Grundformen", (.3, .3), (.5, .5)), ("Tabelle", (.3, .3), (.55, .5)),
                     ("Parallelbemassung", (.3, .4), (.55, .4))):
        if not werkzeug(wz):
            fehler(f"Werkzeug {wz}", "Knopf nicht gefunden")
            continue
        vorher = grab()
        pa, pb = (fx + fw * a[0], fy + fh * a[1]), (fx + fw * b[0], fy + fh * b[1])
        ziehen(pa, pb)
        if wz == "Parallelbemassung":
            klick(pb[0], pb[1] + 40)
        nachher = grab()
        u = unterschied(vorher, nachher, box)
        if not pruefe(u > 0.0005, f"Werkzeug {wz}: Ziehen zeichnet", f"nichts Sichtbares gezeichnet ({u:.5f})"):
            taste("Escape")
            continue
        taste("Escape")
        werkzeug("Auswahl")
        taste("Escape")
        taste("ctrl+z", warte=.6)
        zurueck = grab()
        u2 = unterschied(vorher, zurueck, box)
        pruefe(u2 < 0.0005, f"Werkzeug {wz}: Rückgängig", f"nach Rückgängig bleibt etwas ({u2:.5f})", markiere=bedeckt(zurueck, vorher, box))
        taste("ctrl+shift+z", warte=.6)
        wieder = grab()
        pruefe(unterschied(vorher, wieder, box) > 0.0005, f"Werkzeug {wz}: Wiederherstellen", "kommt nicht wieder")
        taste("ctrl+z", warte=.4)
    # Text: klicken, mit Umlaut tippen, Escape beendet; der Text steht da und geht mit Rückgängig wieder weg
    werkzeug("Text")
    vorher = grab()
    klick(fx + fw * .3, fy + fh * .5)
    tippe("Liederbüchlein")
    taste("Escape", warte=.5)
    werkzeug("Auswahl")
    taste("Escape")
    nachher = grab()
    if pruefe(unterschied(vorher, nachher, box) > 0.0003, "Werkzeug Text: Klicken und Tippen (mit Umlaut)", "kein Text zu sehen"):
        taste("ctrl+z", warte=.6)
        pruefe(unterschied(vorher, grab(), box) < 0.0003, "Werkzeug Text: Rückgängig", "Text bleibt nach Rückgängig")


def blaetter(pfad="", tiefe=0):
    """Alle Menübefehle als Pfade (Titel/Untermenü/Eintrag), über Klicks gelesen."""
    out = []
    if not pfad:
        leiste = eins(UI.hauptfenster(), "menu bar", tiefe=2)
        for m in kinder(leiste):
            out += blaetter(text_ohne_kuerzel(name(m)), 1)
        return out
    eintraege = menue_oeffnen(pfad)
    if eintraege is None:
        menue_zu()
        return out
    gelesen = [(text_ohne_kuerzel(name(e)), untermenue(e), aktiv(e)) for e in eintraege]
    menue_zu()
    for text, hat_unter, ein in gelesen:
        if not text:
            continue
        p = f"{pfad}/{text}"
        if hat_unter and tiefe < 3:
            out += blaetter(p, tiefe + 1)
        elif not hat_unter:
            out.append((p, ein))
    return out


def speichern_unter(ziel):
    """Datei > Speichern unter wie ein Mensch: Tastenkürzel, Pfad eintippen, Eingabetaste."""
    if os.path.exists(ziel):
        os.remove(ziel)
    vorher = UI.dialoge()
    taste("ctrl+shift+s", warte=1.0)
    d = dialog_abwarten(vorher, frist=4)
    if not d:
        return False
    taste("ctrl+a")
    tippe(ziel)
    taste("Return", warte=1.5)
    for _ in range(10):
        if os.path.exists(ziel):
            return True
        time.sleep(.3)
    return False


def schliessen_ohne_speichern():
    """Datei > Schliessen; auf die Frage nach dem Speichern «Nicht speichern» klicken."""
    vorher = UI.dialoge()
    eintraege = menue_oeffnen("Datei")
    ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == "Schliessen"), None)
    if not ziel:
        menue_zu()
        return False
    klick(*mitte(ziel), warte=.8)
    d = dialog_abwarten(vorher, frist=2.5)
    if d is not None:
        for k in suche(d, lambda c: rolle(c) in KNOPF, tiefe=8):
            if text_ohne_kuerzel(name(k)).lower() in ("nicht speichern", "verwerfen", "nein", "don't save", "discard"):
                klick(*mitte(k), warte=.8)
                break
    return True


def grundlage_laden():
    """Die gespeicherte Ausgangszeichnung über Datei > Zuletzt geöffnete wieder öffnen."""
    eintraege = menue_oeffnen("Datei/Zuletzt geöffnete")
    ziel = next((e for e in (eintraege or []) if "grundlage.vek" in name(e)), None)
    if not ziel:
        menue_zu()
        return False
    klick(*mitte(ziel), warte=1.5)
    return True


def zur_grundlage(grund, grund_objekte, box):
    """Zurück zur Ausgangszeichnung: erst Rückgängig (bis Bild und Objekt-Manager stimmen), sonst schliessen ohne
    Speichern und die gespeicherte Grundlage neu öffnen."""
    fx, fy, fw, fh = box
    for _ in range(8):
        bereit(frist=8)
        klick(fx + 8, fy + fh - 8, warte=.2)   # Auswahl aufheben wie ein Mensch (leere Ecke der Zeichenfläche)
        taste("Escape")
        if wie_vorher(grund, grab(), box) and objektliste() == grund_objekte:
            return True
        taste("ctrl+z", warte=.3)
    schliessen_ohne_speichern()
    grundlage_laden()
    werkzeug("Auswahl")
    taste("Escape")
    taste("shift+F4", warte=.6)   # Seite einpassen wie beim Vergleichsbild
    klick(fx + 8, fy + fh - 8, warte=.2)
    taste("Escape")
    bereit()
    return wie_vorher(grund, grab(), box) and objektliste() == grund_objekte


MIT_OK = ("Effekte/", "Bitmaps/", "Anordnen/", "Text/", "Tabelle/", "Bearbeiten/Vielfach duplizieren", "Bearbeiten/Objekteigenschaften")
OHNE_OK = ("Effekte/3D/3D-Modell importieren", "Bitmaps/Bild mit KI", "Bitmaps/Freistellungs-Assistent", "Text/Rechtschreibprüfung",
           "Effekte/Fotomosaik", "Anordnen/Ausrichten und verteilen/Ausrichten und verteilen")


def hauptaktion_ausfuehren(pfad, grund, box, erwartet_aenderung=None):
    """Den Befehl noch einmal auslösen und das Fenster mit seiner Hauptaktion (OK, Anwenden …) bestätigen wie ein
    Mensch: das Fenster geht zu, das Programm läuft weiter, die Zeichnung zeigt eine Wirkung."""
    teile = pfad.split("/")
    eintraege = menue_oeffnen("/".join(teile[:-1]))
    ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == teile[-1]), None)
    if not ziel or not aktiv(ziel):
        menue_zu()
        return None
    vorher = UI.dialoge()
    klick(*mitte(ziel), warte=.6)
    d = dialog_abwarten(vorher, frist=2.5)
    if d is None:
        hinweis(f"{pfad}: Ausführen", "beim zweiten Aufruf ging kein Fenster auf")
        return None
    # Ausgegraute Hauptaktion (Querverweis ohne Ziel, Dateifenster ohne Datei): richtig so, nicht drücken (Prüfstand 06.12.)
    gesperrt = hauptaktion_gesperrt(d)
    if gesperrt:
        hinweis(f"{pfad}: «{gesperrt}»", "ausgegraut, das Fenster braucht im Prüfdokument erst eine Eingabe")
        for _ in range(3):
            if d not in UI.dialoge() or not zeigt(d):
                break
            taste("Escape", warte=.4)
        return None
    knopf = hauptaktion_druecken(d)
    zu = False
    for _ in range(40):
        if d not in UI.dialoge() or not zeigt(d):
            zu = True
            break
        time.sleep(.25)
    if not lebt():
        fehler(f"{pfad}: «{knopf}»", "das Programm ist abgestürzt")
        return False
    if not zu:
        fehler(f"{pfad}: «{knopf}» schliesst das Fenster", f"«{name(d)}» blieb offen", img=grab())
        for _ in range(3):
            taste("Escape", warte=.3)
        return False
    # weitere Fenster (Rückfragen, Hinweise) wie ein Mensch bestätigen und nennen
    for _ in range(3):
        neu = [x for x in UI.dialoge() if x not in vorher and zeigt(x)]  # nur sichtbare: der geschlossene Dialog lebt noch kurz, während das Programm rechnet
        if not neu:
            break
        hinweis(f"{pfad}: Rückfrage nach «{knopf}»", f"«{name(neu[0])}»", img=grab())
        hauptaktion_druecken(neu[0])
    bereit(frist=10)
    auswahl_aufheben()
    gewirkt = not wie_vorher(grund, grab(), box)
    if erwartet_aenderung is True:
        pruefe(gewirkt, f"{pfad}: «{knopf}» wirkt", "Zeichnung unverändert", img=grab())
    elif gewirkt:
        ok(f"{pfad}: «{knopf}» wirkt")
    else:
        hinweis(f"{pfad}: «{knopf}» wirkt", "Zeichnung unverändert (mit den vorgegebenen Werten evtl. richtig)")
    return gewirkt


def pruef_befehle():
    """Jeden Menübefehl auslösen wie ein Mensch (Menü öffnen, Eintrag anklicken), mit markierten Objekten. Öffnet sich
    ein Fenster: Knopfreihe und Escape prüfen. Danach die Zeichnung wiederherstellen."""
    vorbereiten_zeichnung()
    fx, fy, fw, fh = zeichenflaeche()
    if not pruefe(speichern_unter(os.path.join(ARGS.dateien, "grundlage.vek")), "Grundlage speichern", "Speichern unter klappt nicht"):
        return
    werkzeug("Auswahl")
    taste("Escape")
    taste("shift+F4", warte=.6)   # Seite einpassen: dieselbe Ansicht lässt sich nach neuem Öffnen wieder herstellen
    bereit()
    grund = grab()
    grund_objekte = objektliste()
    befehle = blaetter()
    ok("Befehle gefunden", str(len(befehle)))
    for pfad, ein in befehle:
        if ARGS.nur and ARGS.nur not in pfad:
            continue
        if any(pfad.startswith(a) for a in AUSGENOMMEN):
            continue
        klick(fx + 8, fy + fh - 8, warte=.2)   # in die Zeichenfläche (leere Ecke), sonst wählt Strg+A in einem Andockfenster
        taste("ctrl+a", warte=.2)
        teile = pfad.split("/")
        eintraege = menue_oeffnen("/".join(teile[:-1]))
        ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == teile[-1]), None)
        if not ziel or not aktiv(ziel):
            menue_zu()
            continue
        schalter = zustand(ziel, Atspi.StateType.CHECKABLE)
        war_an = zustand(ziel, Atspi.StateType.CHECKED)
        zeile_vorher = zeile_bild(ziel) if schalter else None
        # Häkchen der Nachbarn: in einer Auswahlgruppe (Darstellungsart) nimmt der Klick das Häkchen eines anderen weg
        gesetzt = {text_ohne_kuerzel(name(e)) for e in eintraege if e is not ziel and zustand(e, Atspi.StateType.CHECKED)}
        vorher_dialoge = UI.dialoge()
        klick(*mitte(ziel), warte=.6)
        d = dialog_abwarten(vorher_dialoge, frist=2.5)
        if d is not None:
            dialog_pruefen(d, pfad)
            if pfad.startswith(MIT_OK) and not pfad.startswith(OHNE_OK):
                hauptaktion_ausfuehren(pfad, grund, (fx, fy, fw, fh))
        # Programm lebt noch?
        if not hauptfenster_abwarten():
            if not lebt():
                fehler(f"{pfad}: Programm läuft weiter", "das Programm ist abgestürzt")
                return
            fehler(f"{pfad}: Programm reagiert", "Hauptfenster nach 4 s nicht wieder bedienbar", img=grab())
            for _ in range(3):
                taste("Escape", warte=.3)
            if not hauptfenster_abwarten():
                return
        # Zeichnung wiederherstellen wie ein Mensch: Rückgängig, sonst ohne Speichern schliessen und neu öffnen
        if schalter and d is None:
            # Schalter (Lineale, Raster, Andockfenster …): umgeschaltet? dann wieder zurückschalten, Rückgängig gilt dafür nicht
            eintraege = menue_oeffnen("/".join(teile[:-1]))
            wieder = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == teile[-1]), None)
            if wieder is None:
                menue_zu()
            else:
                jetzt_an = zustand(wieder, Atspi.StateType.CHECKED)
                weg = [e for e in eintraege if text_ohne_kuerzel(name(e)) in gesetzt and not zustand(e, Atspi.StateType.CHECKED)]
                gruppe = "/".join(teile[:-1])
                if weg:
                    AUSWAHLGRUPPE.update((gruppe, text_ohne_kuerzel(name(e))) for e in weg + [wieder])
                if (gruppe, teile[-1]) in AUSWAHLGRUPPE:
                    # Auswahlgruppe: der gewählte Eintrag hat das Häkchen, auch wenn er es schon hatte
                    pruefe(jetzt_an, f"{pfad}: Auswahl wechselt", "Häkchen bleibt leer")
                else:
                    pruefe(jetzt_an != war_an, f"{pfad}: Schalter wechselt", f"Häkchen bleibt {'gesetzt' if war_an else 'leer'}")
                if jetzt_an != war_an and zeile_vorher is not None:
                    # Plausibilität (ROKA 27.11., «Ausrichten an»): der Zustand muss im Menü zu sehen sein
                    jetzt = zeile_bild(wieder)
                    n = deutlich_anders(zeile_vorher, jetzt)
                    pruefe(n >= 12, f"{pfad}: Häkchen sichtbar",
                           f"Menüzeile sieht an und aus fast gleich aus ({n} deutlich veränderte Punkte vor dem Text)", img=grab(),
                           markiere=lage(wieder))
                if weg:
                    klick(*mitte(weg[0]), warte=.6)   # vorher gewählten Eintrag wieder wählen
                elif jetzt_an != war_an:
                    klick(*mitte(wieder), warte=.6)
                else:
                    menue_zu()
        for _ in range(3):
            taste("Escape", warte=.1)
        if teile[0] == "Fenster" and teile[-1] in ("Überlappend", "Nebeneinander"):
            # Dokumentfenster wieder gross machen wie ein Mensch: Doppelklick auf die Titelleiste
            ebene = eins(UI.hauptfenster(), "layered pane", tiefe=2)
            rahmen = suche(ebene, lambda c: rolle(c) in ("frame", "internal frame") and lage(c)[2] > 0, tiefe=2) if ebene else []
            if rahmen:
                x0, y0, w0, _ = lage(rahmen[0])
                klick(x0 + w0 / 2, y0 + 10, doppelt=True, warte=.8)
            else:
                hinweis(f"{pfad}: Fenster wieder maximieren", "kein Dokumentfenster gefunden")
        if teile[0] == "Bearbeiten" and teile[-1].startswith("Rückgängig"):
            taste("ctrl+shift+z", warte=.5)   # was Rückgängig wegnahm, stellt Wiederherstellen zurück
        werkzeug("Auswahl")
        time.sleep(.3)   # ein aufgegangenes Andockfenster verschiebt die Zeichenfläche erst nach dem Neuzeichnen
        bereit()
        if tuple(zeichenflaeche()) != (fx, fy, fw, fh):
            # Fensteraufteilung bleibt geändert (z.B. ein Andockfenster ging auf): dann zählt der Objekt-Manager,
            # und das Vergleichsbild wird neu genommen
            if objektliste() != grund_objekte:
                schliessen_ohne_speichern()
                grundlage_laden()
                werkzeug("Auswahl")
                taste("Escape")
            if objektliste() != grund_objekte:
                fehler(f"{pfad}: zurück zur Ausgangszeichnung", f"Objekte {objektliste()} statt {grund_objekte}", img=grab())
                return
            fx, fy, fw, fh = zeichenflaeche()
            klick(fx + 8, fy + fh - 8, warte=.2)   # Auswahl aufheben (Escape landet sonst evtl. im Andockfenster)
            taste("Escape")
            bereit()
            grund = grab()
            continue
        if not zur_grundlage(grund, grund_objekte, (fx, fy, fw, fh)):
            if tuple(zeichenflaeche()) != (fx, fy, fw, fh) and objektliste() == grund_objekte:
                # die Zeichenfläche hat sich erst spät verschoben: Zeichnung stimmt, Vergleichsbild neu nehmen
                fx, fy, fw, fh = zeichenflaeche()
                klick(fx + 8, fy + fh - 8, warte=.2)
                taste("Escape")
                bereit()
                grund = grab()
                continue
            jetzt = grab()
            grund.save(os.path.join(ARGS.bericht, "grund.png"))
            fehler(f"{pfad}: zurück zur Ausgangszeichnung", "weder Rückgängig noch neu Öffnen bringt die Zeichnung zurück "
                   f"(Abweichung {bedeckt(jetzt, grund, (fx, fy, fw, fh))}, Zeichenfläche {zeichenflaeche()} statt {(fx, fy, fw, fh)}, "
                   f"Objekte {objektliste()} statt {grund_objekte}; Vergleichsbild grund.png)", img=jetzt,
                   markiere=bedeckt(jetzt, grund, (fx, fy, fw, fh)))
            return


def flyout_knopf(eintrag):
    """Knopf der Hilfsmittelleiste, in dessen Ausklappliste eintrag steht (der Knopf zeigt das zuletzt gewählte Werkzeug
    der Gruppe, sein Name wechselt also)."""
    kasten = eins(UI.hauptfenster(), "tool bar", "Hilfsmittel", tiefe=2)
    for k in kinder(kasten):
        pm = popup(k)
        if pm is not None and any(text_ohne_kuerzel(name(c)) == eintrag for c in kinder(pm)):
            return k
    return None


def flyout_eintraege(knopf):
    """Einträge der Ausklappliste (Reihenfolge wie auf dem Bildschirm, ohne Trennlinien): Name, aktiv."""
    pm = popup(knopf)
    return [(text_ohne_kuerzel(name(c)), aktiv(c)) for c in kinder(pm) if rolle(c).endswith("menu item") and name(c)] if pm else []


def flyout_waehlen(eintrag):
    """Werkzeug aus einer Ausklappliste wählen wie ein Mensch: Liste über das Dreieck unten rechts am Knopf öffnen, die
    aufgegangene Liste im Bildschirmbild finden und die Zeile des Eintrags anklicken (Reihenfolge der Einträge von der
    Barrierefreiheit). Danach zeigt der Knopf das gewählte Werkzeug."""
    knopf = flyout_knopf(eintrag)
    if not knopf:
        return False
    x0, y0, w, h = lage(knopf)
    for versuch in range(3):
        # Maus erst auf eine ruhige Stelle (leere Menüleiste): ein Tooltip neben der Leiste sähe sonst wie die
        # aufgegangene Liste aus, und über der Zeichenfläche wandern Lineal- und Statusanzeige mit
        leiste = eins(UI.hauptfenster(), "menu bar", tiefe=2)
        maus(BREITE * .6, mitte(leiste)[1] if leiste else 46)
        time.sleep(.4 + .4 * versuch)
        vorher = grab()
        klick(x0 + w - 3, y0 + h - 3, warte=.7 + .3 * versuch)
        nachher = grab()
        bereich = (x0 + w, 0, 420, HOEHE)
        liste_box = bedeckt(nachher, vorher, bereich)
        liste = [n for n, _ in flyout_eintraege(knopf)]
        if eintrag not in liste:
            menue_zu()
            return False
        if not liste_box:
            menue_zu()
            continue
        lx, ly, lw, lh = liste_box
        zeile = lh / len(liste)
        i = liste.index(eintrag)
        klick(lx + min(60, lw / 2), ly + zeile * (i + .5), warte=.5)
        bereit()
        if name(knopf) == eintrag or name(flyout_knopf(eintrag) or knopf) == eintrag:
            return True
        menue_zu()
    return False


def pruef_effektgriffe():
    """Transparenz, Unschärfe, Füllung, Schatten: Verlauf über ein Rechteck ziehen, dann den Endgriff ziehen. Bei gedrückter
    Maustaste muss das Objekt am Platz bleiben (wie nach dem Loslassen), und der Griff landet, wo die Maus ist."""
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    seite_leeren()
    leer = grab()
    if not pruefe(werkzeug("Rechteck"), "Rechteckwerkzeug wählen", "Rechteck in der Ausklappliste nicht wählbar"):
        return
    a, b = (fx + fw * .3, fy + fh * .3), (fx + fw * .55, fy + fh * .55)
    ziehen(a, b)
    pruefe(farbe_waehlen(), "Rechteck rot füllen (Farbpalette)", "kein Rot in der Farbpalette gefunden")
    werkzeug("Auswahl")
    taste("Escape")
    nur_rechteck = grab()
    objekt = rote_flaeche(nur_rechteck, box)   # wie ein Mensch: das rote Rechteck
    if not pruefe(objekt is not None, "Rechteck als Prüfobjekt", "kein rotes Rechteck zu sehen"):
        return
    for wname in ("Interaktive Füllung", "Transparenz", "Blur (Unschärfe)", "Hinterlegter Schatten"):
        if not flyout_waehlen(wname):
            fehler(f"{wname}: Werkzeug wählen", "nicht in der Liste oder Liste öffnet nicht")
            continue
        klick(objekt[0] + objekt[2] * .5, objekt[1] + objekt[3] * .5)   # Objekt wählen
        start, ende = (objekt[0] + objekt[2] * .2, objekt[1] + objekt[3] * .5), (objekt[0] + objekt[2] * .8, objekt[1] + objekt[3] * .5)
        if wname == "Hinterlegter Schatten":
            # bewusst nicht genau in der Mitte angesetzt, wie ein Mensch (der Endgriff muss trotzdem unter der Maus liegen)
            start, ende = (objekt[0] + objekt[2] * .44, objekt[1] + objekt[3] * .46), (objekt[0] + objekt[2] * .8, objekt[1] + objekt[3] * .8)
        ziehen(start, ende)
        time.sleep(.6)
        angelegt = grab()
        if unterschied(nur_rechteck, angelegt, box) < 0.0005:
            fehler(f"{wname}: Ziehen über das Objekt wirkt", "nichts verändert", img=angelegt)
            continue
        # Endgriff ziehen und bei gedrückter Taste das Bild nehmen
        ziel = (ende[0] + 25, ende[1] + 30)
        ziehen(ende, ziel, loslassen=False)
        time.sleep(.5)
        waehrend = grab()
        los()
        time.sleep(1.0)
        danach = grab()
        bw = bedeckt(waehrend, leer, box)
        bd = bedeckt(danach, leer, box)
        if not bw:
            fehler(f"{wname}: Objekt beim Ziehen sichtbar", "verschwindet, solange der Griff gezogen wird", img=waehrend)
        elif bd and (abs(bw[0] - bd[0]) > 12 or abs(bw[1] - bd[1]) > 12 or abs(bw[2] - bd[2]) > 30 or abs(bw[3] - bd[3]) > 30):
            fehler(f"{wname}: Objekt bleibt beim Ziehen am Platz", f"beim Ziehen {bw}, nach dem Loslassen {bd}", img=waehrend, markiere=bw)
        else:
            ok(f"{wname}: Objekt bleibt beim Ziehen am Platz")
        # der Griff steht jetzt bei der Maus: dort hat sich das Bild gegenüber vorher verändert
        u = unterschied(angelegt, danach, (ziel[0] - 9, ziel[1] - 9, 18, 18))
        pruefe(u > 0.08, f"{wname}: Griff folgt der Maus", f"am Ziel ist kein Griff zu sehen ({u:.2f})",
               markiere=(ziel[0] - 9, ziel[1] - 9, 18, 18))
        # Rückgängig Schritt für Schritt: erst der Griff, dann der Effekt; das Rechteck bleibt
        schritte = 0
        jetzt = grab()
        while schritte < 4 and unterschied(nur_rechteck, jetzt, box) >= 0.002:
            taste("ctrl+z", warte=.5)
            schritte += 1
            jetzt = grab()
        if unterschied(nur_rechteck, jetzt, box) < 0.002:
            if schritte == 2:
                ok(f"{wname}: Rückgängig in zwei Schritten (Griff, dann Effekt)")
            else:
                hinweis(f"{wname}: Rückgängig", f"{schritte} Schritt(e) statt zwei (Effekt anlegen, Griff ziehen)")
        elif bedeckt(jetzt, leer, box) is None:
            fehler(f"{wname}: Rückgängig", f"nach {schritte} Schritten ist auch das Rechteck weg: Anlegen und Griffziehen waren "
                   "zusammen nur ein Schritt, oder Rückgängig nahm zu viel weg", img=jetzt)
            taste("ctrl+shift+z", warte=.5)
        else:
            fehler(f"{wname}: Rückgängig", f"nach {schritte} Schritten bleibt ein Rest des Effekts", img=jetzt)
        werkzeug("Auswahl")
    alles_rueckgaengig()


def objektliste():
    """Namen der Objekte im Objekt-Manager (wie ein Mensch dort nachsieht, ob ein Objekt dazugekommen ist)."""
    haupt = UI.hauptfenster()
    if haupt is None:
        return []
    panels = [p for p in suche(haupt, lambda c: rolle(c) == "panel" and name(c) == "Objekt-Manager", tiefe=3) if lage(p)[0] > 0]
    if not panels:
        reiter = eins(haupt, "page tab", "Objekt-Manager", tiefe=4)
        if reiter:
            klick(*mitte(reiter), warte=.4)
            panels = [p for p in suche(haupt, lambda c: rolle(c) == "panel" and name(c) == "Objekt-Manager", tiefe=3) if lage(p)[0] > 0]
    if not panels:
        return []
    # mit der Seite davor (Masterseite, Seite 1 ...): sonst fiele ein Objekt nicht auf, das auf die Masterseite wandert
    seite, out = "", []
    for n in (name(c) for c in suche(panels[0], lambda c: rolle(c) in ("table cell", "tree item", "list item"), tiefe=10)):
        if not n:
            continue
        if n == "Masterseite" or re.fullmatch(r"Seite \d+", n):
            seite = n
        out.append(f"{seite}/{n}" if seite and n != seite else n)
    return sorted(out)


# Werkzeuge: wie ein Mensch sie benutzt. Art -> was zu tun ist (Koordinaten relativ zur Zeichenfläche, 0..1)
#   ziehen        auf freier Stelle der Seite ziehen
#   ziehen_klick  ziehen, dann einmal klicken (3-Punkt-Formen, Bemassung)
#   klicks        mehrere Punkte klicken, mit Doppelklick abschliessen (Bézier, Polylinie ...)
#   text          klicken und tippen
#   objekt        über das rote Rechteck ziehen (von innen nach aussen)
#   objekt_klick  auf das rote Rechteck klicken
#   zwei          vom roten Rechteck zur blauen Ellipse ziehen
#   ansicht       Ansicht ändern (Zoom, Schwenken): kein Rückgängig-Schritt
#   beschneiden   Rahmen über einen Teil des Rechtecks ziehen, Eingabetaste
#   dreh3d        Rechteck in 3D umwandeln (Menü), dann mit «3D drehen» ziehen
#   form          eine Ecke des Rechtecks nach innen ziehen
#   halten        auf der Kante des Rechtecks die Maustaste eine Weile halten (Pinsel wie Wirbel, Anziehen)
WERKZEUG_ART = {
    "Text": "text", "2-Punkt-Linie": "ziehen", "3-Punkt-Rechteck": "ziehen_klick", "3-Punkt-Ellipse": "ziehen_klick",
    "3-Punkt-Kurve": "ziehen_klick", "Parallelbemassung": "ziehen_klick", "Horizontal- oder Vertikalbemassung": "ziehen_klick",
    "Winkelbemassung": "klicks", "Bézier": "klicks", "Stift": "klicks", "B-Spline": "klicks", "Polylinie": "klicks",
    "Form": "form", "Verschmieren": "objekt", "Wirbel": "halten", "Anziehen": "halten", "Abstossen": "halten",
    "Verwischen": "objekt", "Aufrauen": "objekt", "Freie Transformation": "objekt", "Messer": "objekt", "Radierer": "objekt",
    "Virtuelles Segment löschen": "objekt_klick", "Interaktive Füllung": "objekt", "Maschenfüllung": "objekt_klick",
    "Smart-Füllung": "objekt_klick", "Überblendung": "zwei", "Kontur": "objekt", "Verzerren": "objekt",
    "Hinterlegter Schatten": "objekt", "Blockschatten": "objekt", "Hülle": "objekt_klick", "Extrusion": "objekt",
    "3D drehen": "dreh3d", "Transparenz": "objekt", "Blur (Unschärfe)": "objekt", "Farbpipette": "objekt_klick",
    "Attributpipette": "objekt_klick", "Gerade Verbindung": "zwei", "Rechtwinklige Verbindung": "zwei",
    "Abgerundete rechtwinklige Verbindung": "zwei", "Zoom": "ansicht", "Schwenken": "ansicht", "Beschneiden": "beschneiden",
    "Auswahl": "ansicht",
}


# Was ein Mensch nach dem Werkzeug sehen will (über das rote Rechteck gezogen, Überblendung bis zur blauen Ellipse)
def zaehle(a, b, box):
    """Zahl der deutlich veränderten Bildpunkte in box."""
    bx, by, bw, bh = [int(v) for v in box]
    if bw <= 0 or bh <= 0:
        return 0
    bx, by = max(0, bx), max(0, by)
    d = ImageChops.difference(a.crop((bx, by, bx + bw, by + bh)), b.crop((bx, by, bx + bw, by + bh)))
    return d.convert("L").point(lambda v: 255 if v > 40 else 0).histogram()[255]


def ring(r, innen=6, aussen=60):
    x0, y0, w, h = r
    return [(x0 - aussen, y0 - aussen, w + 2 * aussen, aussen - innen), (x0 - aussen, y0 + h + innen, w + 2 * aussen, aussen - innen),
            (x0 - aussen, y0 - innen, aussen - innen, h + 2 * innen), (x0 + w + innen, y0 - innen, aussen - innen, h + 2 * innen)]


def aussen_neu(v, n, r, e, ov, on):
    k = sum(zaehle(v, n, b) for b in ring(r))
    return k >= 80, f"rund ums Rechteck nur {k} veränderte Bildpunkte"


def pixel_im(img, r, bedingung, rand=4):
    x0, y0, w, h = [int(q) for q in r]
    n = t = 0
    for yy in range(y0 + rand, y0 + h - rand, 3):
        for xx in range(x0 + rand, x0 + w - rand, 3):
            t += 1
            n += bedingung(*img.getpixel((xx, yy)))
    return n / max(1, t)


def heller_als_rot(v, n, r, e, ov, on):
    a = pixel_im(n, r, lambda R, G, B: R > 200 and 50 < G < 240 and 50 < B < 240)
    return a > .1, f"nur {a:.0%} des Rechtecks durchscheinend (heller als Rot)"


def weiche_kante(v, n, r, e, ov, on):
    # Gezogen wird von innen (Anfang 0 mm) nach rechts unten hinaus (Ende 2 mm): weich wird die rechte Kante,
    # die linke liegt vor dem Anfang und bleibt scharf (Prüfstand 06.12.: vorher an der linken Kante gemessen)
    x0, y0, w, h = [int(q) for q in r]
    band = (x0 + w - 14, y0 + h // 3, 28, h // 3)
    k = 0
    for yy in range(band[1], band[1] + band[3], 2):
        for xx in range(band[0], band[0] + band[2]):
            R, G, B = n.getpixel((xx, yy))
            k += R > 120 and 40 < G < 225 and abs(G - B) < 40
    return k > 30, f"an der rechten Kante nur {k} Übergangspunkte (Kante nicht weich)"


def verlauf(v, n, r, e, ov, on):
    x0, y0, w, h = r
    a = n.getpixel((int(x0 + w * .12), int(y0 + h * .5)))
    b = n.getpixel((int(x0 + w * .88), int(y0 + h * .5)))
    d = max(abs(p - q) for p, q in zip(a, b))
    return d > 50, f"links {a}, rechts {b}: kein Verlauf"


def zwischen(v, n, r, e, ov, on):
    mx = (r[0] + r[2] + e[0] - 30) / 2
    k = zaehle(v, n, (mx - 25, r[1] + r[3] / 2 - 25, 50, 50))
    return k > 40, f"zwischen Rechteck und Ellipse nur {k} veränderte Punkte"


def form_anders(v, n, r, e, ov, on):
    a = pixel_im(v, (r[0] - 40, r[1] - 40, r[2] + 80, r[3] + 80), FARBEN["rot"], rand=0)
    b = pixel_im(n, (r[0] - 40, r[1] - 40, r[2] + 80, r[3] + 80), FARBEN["rot"], rand=0)
    return abs(a - b) > .02, f"rote Fläche {a:.2f} → {b:.2f}: Form kaum verändert"


def innen_neu(v, n, r, e, ov, on):
    k = zaehle(v, n, r)
    return k > 30, f"im Rechteck nur {k} veränderte Punkte"


def objekt_mehr(v, n, r, e, ov, on):
    return len(on) > len(ov), f"Objekt-Manager vorher {len(ov)}, nachher {len(on)} Einträge"


ERWARTET = {
    "Kontur": aussen_neu, "Hinterlegter Schatten": aussen_neu, "Blockschatten": aussen_neu, "Extrusion": aussen_neu,
    "Transparenz": heller_als_rot, "Blur (Unschärfe)": weiche_kante, "Interaktive Füllung": verlauf, "Überblendung": zwischen,
    "Verzerren": form_anders, "Maschenfüllung": innen_neu, "Smart-Füllung": objekt_mehr,
}
WERT_AENDERN = {"Kontur", "Hinterlegter Schatten", "Blockschatten", "Extrusion", "Transparenz", "Blur (Unschärfe)", "Überblendung",
                "Verzerren", "Interaktive Füllung"}
GEOMETRIE = {"Lage x (Mitte)", "Lage y (Mitte)", "Breite", "Höhe", "Skalierung waagrecht", "Skalierung senkrecht",
             "Drehwinkel (gegen den Uhrzeigersinn)"}


def wert_aendern_pruefen(wname, box):
    """Wie ein Mensch: nach dem Anwenden den ersten Wert in der Eigenschaftsleiste ändern; das Bild reagiert."""
    felder = [c for c in leiste_elemente() if rolle(c) == "spin button" and name(c) not in GEOMETRIE and aktiv(c)]
    if not felder:
        hinweis(f"{wname}: Wert in der Eigenschaftsleiste ändern", "kein Zahlenfeld in der Leiste")
        return
    f = felder[0]
    alt = wert(f) or 0
    neu = round(alt / 2 if alt >= 50 else (alt * 2 if alt else 10), 1)
    vorher = grab()
    leiste_setzen(name(f), neu)
    time.sleep(.8)
    nach = grab()
    jetzt = next((wert(c) for c in leiste_elemente() if name(c) == name(f)), None)
    pruefe(geaendert(vorher, nach, box), f"{wname}: «{name(f)}» {alt:g} → {neu:g} wirkt",
           f"Bild unverändert (Feld zeigt danach {jetzt})", img=nach)


def pruef_werkzeuge():
    """Jedes Werkzeug der Werkzeugleiste, auch jedes in den Ausklapplisten: wählen (der Knopf zeigt es danach), so
    benutzen, wie es gedacht ist, sichtbare Wirkung (Zeichnung oder Objekt-Manager), Rückgängig stellt die Zeichnung
    wieder her."""
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    P = lambda u, v: (fx + fw * u, fy + fh * v)   # noqa: E731
    # Ausgangslage wie ein Mensch: rotes Rechteck links, blaue Ellipse rechts daneben
    werkzeug("Rechteck")
    ziehen(P(.18, .25), P(.34, .45))
    farbe_waehlen()
    werkzeug("Ellipse")
    ziehen(P(.52, .25), P(.64, .45))
    farbe_waehlen(rot=False)
    werkzeug("Auswahl")
    taste("Escape")
    taste("shift+F4", warte=.8)   # Seite einpassen: dieselbe Ansicht lässt sich später wieder herstellen
    if not pruefe(speichern_unter(os.path.join(ARGS.dateien, "grundlage.vek")), "Ausgangslage speichern", "Speichern unter klappt nicht"):
        return
    basis = grab()
    objekte = objektliste()
    rot = rote_flaeche(basis, box)
    if not pruefe(rot is not None and len(objekte) >= 2, "Ausgangslage: Rechteck und Ellipse", f"Objekt-Manager {objekte}"):
        return
    r_mitte = (rot[0] + rot[2] / 2, rot[1] + rot[3] / 2)
    e_mitte = blaue_mitte(basis, box)
    if not pruefe(e_mitte is not None, "Ausgangslage: blaue Ellipse sichtbar", "keine blaue Fläche"):
        return
    # alle Werkzeuge aus der Leiste und ihren Ausklapplisten
    kasten = eins(UI.hauptfenster(), "tool bar", "Hilfsmittel", tiefe=2)
    alle = []
    for k in kinder(kasten):
        if rolle(k) not in ("button", "check box", "push button menu", "toggle button") or not name(k):
            continue
        pm = popup(k)
        if pm is None:
            alle.append((name(k), True))
            continue
        # Werkzeuge sind wählbar (Häkchen); Befehlslisten (Kontur, Füllung) öffnen Dialoge und gehören zu den Befehlen
        wahl = [text_ohne_kuerzel(name(c)) for c in kinder(pm)
                if name(c) and (rolle(c) in ("check menu item", "radio menu item") or zustand(c, Atspi.StateType.CHECKABLE))]
        if not wahl and any(rolle(c).endswith("menu item") for c in kinder(pm)):
            continue
        alle += [(n, True) for n in (wahl or [name(k)])]
    namen = []
    for n, _ in alle:
        if n not in namen and n != "Bildersuche":
            namen.append(n)
    ok("Werkzeuge gefunden", f"{len(namen)}: " + ", ".join(namen))
    for wname in namen:
        if ARGS.nur and ARGS.nur not in wname:
            continue
        art = WERKZEUG_ART.get(wname, "ziehen")
        werkzeug("Auswahl")
        taste("Escape")
        # Werkzeug wählen: direkt (Knopf zeigt es schon) oder über die Ausklappliste
        kasten = eins(UI.hauptfenster(), "tool bar", "Hilfsmittel", tiefe=2)
        direkt = next((k for k in kinder(kasten) if name(k) == wname), None)
        if direkt is not None:
            klick(*mitte(direkt))
        elif not flyout_waehlen(wname):
            fehler(f"{wname}: wählen", "nicht in der Werkzeugleiste oder Ausklappliste wählbar")
            continue
        if art in ("objekt", "objekt_klick", "zwei") and "pipette" not in wname.lower():
            # Ziel wählen: aufs Rechteck klicken (die meisten Werkzeuge wirken auf die Auswahl; nicht bei der Pipette,
            # dort nimmt schon dieser Klick eine Farbe auf)
            klick(*r_mitte, warte=.4)
        vorher = grab()
        vorher_objekte = objektliste()
        if art == "ziehen":
            ziehen(P(.2, .6), P(.4, .8))
        elif art == "ziehen_klick":
            ziehen(P(.2, .6), P(.4, .62))
            klick(*P(.32, .78))
        elif art == "klicks":
            klick(*P(.2, .6), warte=.2)
            klick(*P(.3, .75), warte=.2)
            klick(*P(.4, .62), doppelt=True, warte=.5)
            taste("Return")
        elif art == "text":
            klick(*P(.2, .7))
            tippe("Prüfstand")
            taste("Escape")
        elif art == "objekt":
            ziehen((r_mitte[0] - rot[2] * .1, r_mitte[1] - rot[3] * .1), (rot[0] + rot[2] * 1.3, rot[1] + rot[3] * 1.2))
        elif art == "form":
            ziehen((rot[0] + 1, rot[1] + 1), (rot[0] + rot[2] * .25, rot[1] + rot[3] * .3))
        elif art == "halten":
            kante = (rot[0] + rot[2], rot[1] + rot[3] / 2)
            maus(*kante)
            time.sleep(.1)
            x("mousedown", 1)
            for k in range(30):
                maus(kante[0] + (k % 3) - 1, kante[1] + (k % 2))
                time.sleep(.05)
            x("mouseup", 1)
            time.sleep(.4)
        elif art == "objekt_klick":
            if wname in ("Farbpipette", "Attributpipette"):
                klick(*e_mitte, warte=.4)   # Farbe der Ellipse aufnehmen ...
                klick(*r_mitte, warte=.6)   # ... und aufs Rechteck übertragen
            elif wname == "Virtuelles Segment löschen":
                klick(rot[0] + rot[2] / 2, rot[1] + 1, warte=.6)   # obere Kante
            else:
                klick(r_mitte[0] + rot[2] * .2, r_mitte[1] + rot[3] * .15, warte=.6)
        elif art == "zwei":
            ziehen(r_mitte, e_mitte)
        elif art == "ansicht":
            if wname == "Zoom":
                klick(*r_mitte, warte=.8)
            elif wname == "Schwenken":
                ziehen(P(.5, .5), P(.6, .62))
            else:
                klick(*r_mitte, warte=.4)
        elif art == "beschneiden":
            ziehen((rot[0] + rot[2] * .1, rot[1] + rot[3] * .1), (rot[0] + rot[2] * .6, rot[1] + rot[3] * .7))
            taste("Return", warte=.6)
        elif art == "dreh3d":
            werkzeug("Auswahl")
            klick(*r_mitte)
            eintraege = menue_oeffnen("Effekte/3D")
            ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == "In 3D umwandeln"), None)
            if not ziel:
                menue_zu()
                fehler("3D drehen: vorbereiten", "Effekte > 3D > In 3D umwandeln nicht gefunden")
                alles_rueckgaengig()
                continue
            klick(*mitte(ziel), warte=2.5)
            flyout_waehlen(wname)
            vorher = grab()
            vorher_objekte = objektliste()
            ziehen(r_mitte, (r_mitte[0] + 80, r_mitte[1] + 30))
            time.sleep(3.0)   # 3D rechnet nach
        time.sleep(.6)
        nachher = grab()
        sichtbar = geaendert(vorher, nachher, box) or objektliste() != vorher_objekte
        if art == "ansicht" and wname == "Auswahl":
            ok(f"{wname}: wählen")
        elif not sichtbar:
            fehler(f"{wname}: Wirkung sichtbar", f"nach {art} keine sichtbare Veränderung", img=nachher)
        else:
            ok(f"{wname}: Wirkung sichtbar")
            if wname in ERWARTET:
                stimmt, meldung = ERWARTET[wname](vorher, nachher, rot, (e_mitte[0] - 40, e_mitte[1] - 40, 80, 80), vorher_objekte, objektliste())
                pruefe(stimmt, f"{wname}: Ergebnis wie erwartet", meldung, img=nachher)
        if art != "ansicht":
            leiste_namen_pruefen(wname)
        if sichtbar and wname in WERT_AENDERN:
            wert_aendern_pruefen(wname, box)
        # zurück: Werkzeug beenden, Rückgängig bis die Zeichnung wieder aussieht wie am Anfang
        taste("Escape", warte=.2)
        taste("Escape", warte=.2)
        werkzeug("Auswahl")
        taste("Escape")
        if art == "ansicht":
            taste("shift+F4", warte=.8)   # Seite einpassen
            if not wie_vorher(basis, grab(), box):
                fehler(f"{wname}: Ansicht zurück", "nach Umschalt+F4 (Seite einpassen) sieht die Seite anders aus als vorher", img=grab())
            continue
        taste("shift+F4", warte=.6)   # falls das Werkzeug die Ansicht verändert hat
        # Hat sich die Fensteraufteilung geändert (z.B. neuer Reiter «3D» an der Andockleiste), ist die Zeichenfläche
        # schmaler und das Bild nicht mehr vergleichbar: dann zählt der Objekt-Manager, danach neues Vergleichsbild
        umgebaut = tuple(zeichenflaeche()) != tuple(box)

        def wie_basis(img):
            return objektliste() == objekte and (umgebaut or wie_vorher(basis, img, box))

        schritte = 0
        jetzt = grab()
        while schritte < 8 and not wie_basis(jetzt):
            taste("ctrl+z", warte=.3)
            bereit(frist=8)
            schritte += 1
            jetzt = grab()
        if not wie_basis(jetzt):
            fehler(f"{wname}: Rückgängig", f"nach {schritte} Schritten sieht die Zeichnung anders aus als vorher (Abweichung "
                   f"{bedeckt(jetzt, basis, box)}, Objekte {objektliste()} statt {objekte})", img=jetzt, markiere=bedeckt(jetzt, basis, box))
            # für die nächsten Werkzeuge die gespeicherte Ausgangslage neu öffnen
            schliessen_ohne_speichern()
            grundlage_laden()
            werkzeug("Auswahl")
            taste("Escape")
            taste("shift+F4", warte=.6)
            if not wie_vorher(basis, grab(), box):
                fehler("Ausgangslage wiederherstellen", f"auch nach neuem Öffnen nicht wie vorher (Abweichung {bedeckt(grab(), basis, box)}); Abbruch",
                       img=grab(), markiere=bedeckt(grab(), basis, box))
                basis.save(os.path.join(ARGS.bericht, "basis.png"))
                return
        else:
            ok(f"{wname}: Rückgängig", f"{schritte} Schritt(e)" + (" (Objekt-Manager; Fensteraufteilung geändert)" if umgebaut else ""))
        if umgebaut:
            fx, fy, fw, fh = zeichenflaeche()
            box = (fx, fy, fw, fh)
            basis = grab()
            rot = rote_flaeche(basis, box)
            if rot is None:
                fehler("Neues Vergleichsbild", "nach geänderter Fensteraufteilung kein rotes Rechteck; Abbruch", img=basis)
                return
            r_mitte = (rot[0] + rot[2] / 2, rot[1] + rot[3] / 2)
            e_mitte = blaue_mitte(basis, box) or e_mitte


def pruef_datei():
    """Speichern unter (Dateidialog bedienen), schliessen, über Datei > Zuletzt geöffnete wieder öffnen."""
    vorbereiten_zeichnung()
    ziel = os.path.join(ARGS.dateien, "Liederbüchlein.vek")
    if os.path.exists(ziel):
        os.remove(ziel)
    vorher = UI.dialoge()
    taste("ctrl+shift+s", warte=1.0)
    d = dialog_abwarten(vorher, frist=4)
    if not d:
        fehler("Speichern unter: Dialog", "kein Dateidialog")
        return
    ok("Speichern unter: Dialog", name(d))
    taste("ctrl+a")
    tippe(ziel)
    taste("Return", warte=1.5)
    for _ in range(10):
        if os.path.exists(ziel):
            break
        time.sleep(.3)
    pruefe(os.path.exists(ziel), "Speichern unter: Datei entsteht", f"{ziel} fehlt")
    haupt = UI.hauptfenster()
    pruefe("Liederbüchlein" in name(haupt), "Titel zeigt den Dateinamen", f"Titel «{name(haupt)}»")
    eintraege = menue_oeffnen("Datei/Zuletzt geöffnete")
    texte = [text_ohne_kuerzel(name(e)) for e in (eintraege or [])]
    pruefe(any("Liederbüchlein.vek" in t for t in texte), "Zuletzt geöffnete: Datei oben", f"Einträge {texte}")
    menue_zu()


# --- Ergebnisse ablesen wie ein Mensch: Zahlen der Eigenschaftsleiste, Farbflächen, Seitenzähler, Dateien ------------

SKALA = {}   # Bildpunkte je mm (s) und Lage der Seitenecke oben links (x0, y0) bei eingepasster Seite
BEDIENROLLEN = ("spin button", "push button", "button", "check box", "toggle button", "combo box", "slider", "radio button")
FARBEN = {
    "rot": lambda r, g, b: r > 200 and g < 70 and b < 70,
    "blau": lambda r, g, b: b > 200 and r < 70 and g < 70,
    "gruen": lambda r, g, b: g > 180 and r < 70 and b < 70,
    "schwarz": lambda r, g, b: r < 70 and g < 70 and b < 70,
    "weiss": lambda r, g, b: r > 230 and g > 230 and b > 230,
}


def leiste():
    return eins(UI.hauptfenster(), "tool bar", "Eigenschaftsleiste", tiefe=2)


def leiste_elemente():
    l_ = leiste()
    return [c for c in suche(l_, lambda c: rolle(c) in BEDIENROLLEN, tiefe=6) if lage(c)[2] > 0] if l_ else []


def wert(knoten):
    try:
        return knoten.get_value_iface().get_current_value()
    except Exception:  # noqa: BLE001
        return None


def masse():
    """Lage (Mitte) und Grösse der Auswahl in mm, wie sie in der Eigenschaftsleiste stehen."""
    felder = {name(c): c for c in leiste_elemente() if rolle(c) == "spin button"}
    out = {}
    for k, n in (("x", "Lage x (Mitte)"), ("y", "Lage y (Mitte)"), ("b", "Breite"), ("h", "Höhe")):
        out[k] = wert(felder[n]) if n in felder else None
    return out


def leiste_setzen(name_, zahl):
    """Zahl in ein Feld der Eigenschaftsleiste tippen wie ein Mensch: Feld anklicken, alles markieren, tippen, Eingabe."""
    f = next((c for c in leiste_elemente() if name(c) == name_), None)
    if f is None:
        return False
    klick(*mitte(f), warte=.2)
    taste("ctrl+a", warte=.1)
    tippe(f"{zahl:g}".replace(".", ","))
    taste("Return", warte=.4)
    bereit()
    return True


def farbflaeche(img, box, farbe):
    """Rechteck (x, y, w, h) der Bildpunkte in der kräftigen Farbe innerhalb box, oder None."""
    bx, by, bw, bh = [int(v) for v in box]
    r, g, b = img.crop((bx, by, bx + bw, by + bh)).split()
    hoch = lambda k, s=200: k.point(lambda v: 255 if v > s else 0)  # noqa: E731
    tief = lambda k: k.point(lambda v: 255 if v < 70 else 0)  # noqa: E731
    teile = {"rot": (hoch(r), tief(g), tief(b)), "blau": (tief(r), tief(g), hoch(b)), "gruen": (tief(r), hoch(g, 180), tief(b)),
             "schwarz": (tief(r), tief(g), tief(b))}[farbe]
    maske = ImageChops.multiply(ImageChops.multiply(teile[0], teile[1]), teile[2])
    rr = maske.getbbox()
    return None if not rr else (bx + rr[0], by + rr[1], rr[2] - rr[0], rr[3] - rr[1])


def farbe_bei(img, punkt, farbe):
    return FARBEN[farbe](*img.getpixel((int(punkt[0]), int(punkt[1]))))


def farbe_waehlen_name(farbe):
    """Gewähltes Objekt in der Farbpalette einfärben (rot, blau, gruen)."""
    palette = eins(UI.hauptfenster(), "tool bar", "Farbpalette", tiefe=2)
    if not palette:
        return False
    x0, y0, w, h = lage(palette)
    img = grab()
    cx = x0 + w // 2
    for y in range(y0 + 4, y0 + h - 4):
        if FARBEN[farbe](*img.getpixel((cx, y))) and FARBEN[farbe](*img.getpixel((cx, y + 4))):
            klick(cx, y + 3)
            return True
    return False


def px(xmm, ymm):
    return SKALA["x0"] + xmm * SKALA["s"], SKALA["y0"] + ymm * SKALA["s"]


def mm_box(x, y, b, h):
    """Bildschirmrechteck einer Form mit Mitte (x, y) und Grösse b × h in mm."""
    ax, ay = px(x - b / 2, y - h / 2)
    return ax, ay, b * SKALA["s"], h * SKALA["s"]


def seite_einpassen():
    werkzeug("Auswahl")
    taste("Escape")
    taste("shift+F4", warte=.8)
    bereit()


def kalibrieren():
    """Wie ein Mensch am Lineal: ein Rechteck zeichnen, seine Zahlen ablesen und mit dem Bild vergleichen; daraus
    ergibt sich, wo auf dem Bildschirm welcher Millimeter der Seite liegt."""
    seite_leeren()
    seite_einpassen()
    fx, fy, fw, fh = zeichenflaeche()
    werkzeug("Rechteck")
    ziehen((fx + fw * .4, fy + fh * .3), (fx + fw * .5, fy + fh * .45))
    farbe_waehlen_name("rot")
    m = masse()
    werkzeug("Auswahl")
    taste("Escape")
    r = farbflaeche(grab(), (fx, fy, fw, fh), "rot")
    if not r or not m["b"]:
        fehler("Masse ablesen", f"Rechteck oder Zahlen fehlen (Bild {r}, Leiste {m})", img=grab())
        return False
    s = r[2] / m["b"]
    if abs(r[3] / m["h"] - s) > .05 * s:
        fehler("Masse ablesen: Breite und Höhe passen zum Bild", f"waagrecht {s:.3f} px/mm, senkrecht {r[3] / m['h']:.3f} px/mm", img=grab(), markiere=r)
    SKALA.update(s=s, x0=r[0] - (m["x"] - m["b"] / 2) * s, y0=r[1] - (m["y"] - m["h"] / 2) * s)
    seite_leeren()
    return True


def form(x, y, b, h, farbe="rot", werkzeug_="Rechteck"):
    """Form wie ein Mensch: ungefähr aufziehen, einfärben, dann Lage und Grösse in der Eigenschaftsleiste eintippen.
    Rückgabe: was die Leiste danach zeigt."""
    werkzeug(werkzeug_)
    a, e = px(x - b / 2, y - h / 2), px(x + b / 2, y + h / 2)
    ziehen(a, e)
    farbe_waehlen_name(farbe)
    # genaue Masse: wie ein Mensch zuerst das Schloss «Seitenverhältnis beibehalten» lösen, danach wieder einrasten
    schloss = next((c for c in leiste_elemente() if name(c) == "Seitenverhältnis beibehalten"), None)
    zu = schloss is not None and zustand(schloss, Atspi.StateType.CHECKED)
    if zu:
        klick(*mitte(schloss), warte=.3)
    for n, v in (("Breite", b), ("Höhe", h), ("Lage x (Mitte)", x), ("Lage y (Mitte)", y)):
        leiste_setzen(n, v)
    m = masse()
    if zu:
        klick(*mitte(schloss), warte=.3)
    werkzeug("Auswahl")
    taste("Escape")
    return m


def masse_stimmen(m, x, y, b, h, tol=.05):
    return all(m.get(k) is not None and abs(m[k] - v) <= tol for k, v in (("x", x), ("y", y), ("b", b), ("h", h)))


def text_schreiben(x, y, inhalt):
    werkzeug("Text")
    klick(*px(x, y))
    tippe(inhalt)
    taste("Escape", warte=.5)
    werkzeug("Auswahl")
    taste("Escape")


def objekte():
    """Objekte (ohne Seiten und Ebenen) im Objekt-Manager."""
    return [o for o in objektliste() if "/" in o and not re.search(r"/(Master-)?Ebene \d+$", o)]


def auswahl_aufheben():
    werkzeug("Auswahl")
    fx, fy, fw, fh = zeichenflaeche()
    klick(fx + 8, fy + fh - 8, warte=.2)
    taste("Escape")


def alle_waehlen():
    auswahl_aufheben()
    taste("ctrl+a", warte=.3)


def waehle(punkt):
    auswahl_aufheben()
    klick(*punkt, warte=.3)


HAUPT = ("ok", "anwenden", "übernehmen", "erstellen", "einfügen", "speichern")


def hauptknopf(d):
    """Knopf der Hauptaktion: ganz rechts in der Knopfreihe, der nicht abbricht (OK, Speichern, Anwenden …).
    Dateifenster haben «Öffnen»/«Speichern» über der Reihe mit «Abbrechen»: dann dort suchen."""
    reihe = knopfreihe(d)
    haupt = [k for k in reihe if text_ohne_kuerzel(name(k)).lower() not in ABBRECHEN | NEBEN]
    bevorzugt = [k for k in haupt if text_ohne_kuerzel(name(k)).lower() in HAUPT]
    haupt = bevorzugt or haupt
    if haupt:
        return haupt[-1]
    alle = [k for k in suche(d, lambda c: rolle(c) in KNOPF, tiefe=8) if lage(k)[2] > 0
            and text_ohne_kuerzel(name(k)).lower() in HAUPT + ("öffnen",)]
    return alle[-1] if alle else None


def hauptaktion_gesperrt(d):
    """Beschriftung der Hauptaktion, wenn sie ausgegraut ist (das Fenster braucht erst eine Eingabe), sonst None."""
    k = hauptknopf(d)
    return text_ohne_kuerzel(name(k)) if k is not None and not aktiv(k) else None


def hauptaktion_druecken(d):
    """Hauptaktion auslösen (Knopf, sonst Eingabetaste)."""
    k = hauptknopf(d)
    if k is not None:
        beschriftung = text_ohne_kuerzel(name(k))   # vor dem Klick lesen: danach ist das Fenster evtl. schon zu
        klick(*mitte(k), warte=.8)
        return beschriftung
    taste("Return", warte=.8)
    return "Eingabetaste"


def befehl(pfad, dialog=None):
    """Menübefehl anklicken wie ein Mensch. Geht ein Fenster auf: dialog(d) bedienen lassen, sonst die Hauptaktion
    drücken. Rückgabe: (ausgeführt, Fenstertitel oder None)."""
    teile = pfad.split("/")
    eintraege = menue_oeffnen("/".join(teile[:-1]))
    ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == teile[-1]), None)
    if not ziel or not aktiv(ziel):
        menue_zu()
        return False, None
    vorher = UI.dialoge()
    klick(*mitte(ziel), warte=.6)
    d = dialog_abwarten(vorher, frist=2.0)
    titel = name(d) if d is not None else None
    if d is not None:
        (dialog or hauptaktion_druecken)(d)
        for _ in range(10):
            if d not in UI.dialoge():
                break
            time.sleep(.3)
    bereit()
    return True, titel


def seitenzaehler():
    """(aktuelle Seite, Seitenzahl) aus der Anzeige «1 von 2» unten links."""
    for c in suche(UI.hauptfenster(), lambda c: rolle(c) == "label" and re.fullmatch(r"\d+ von \d+", name(c)), tiefe=10):
        a, b = name(c).split(" von ")
        return int(a), int(b)
    return None


def seitenreiter(titel):
    return eins(UI.hauptfenster(), "page tab", titel, tiefe=10)


def nur_eine_seite():
    """Aufräumen wie ein Mensch: überzählige Seiten löschen, die verbleibende leeren."""
    for _ in range(6):
        z = seitenzaehler()
        if not z or z[1] <= 1:
            break
        befehl("Layout/Seite löschen")
    seite_leeren()
    seite_einpassen()


def leiste_namen_pruefen(wo):
    """Jedes Bedienelement der Eigenschaftsleiste hat einen Namen (Bildschirmleser, Prüfstand)."""
    ohne = [c for c in leiste_elemente() if not name(c).strip()]
    if ohne:
        fehler(f"{wo}: Eigenschaftsleiste beschriftet", f"{len(ohne)} Bedienelement(e) ohne Namen: "
               + ", ".join(f"{rolle(c)} bei x={lage(c)[0]}" for c in ohne[:6]), markiere=lage(ohne[0]))
    else:
        ok(f"{wo}: Eigenschaftsleiste beschriftet")


# --- Eigenschaftsleiste: Zahlen eintippen, ablesen, Bild stimmt dazu ------------------------------------------------

def pruef_leiste():
    """Lage und Grösse in der Eigenschaftsleiste eintippen: die Form steht danach genau dort (Zahlen und Bild),
    Drehen um 90° tauscht Breite und Höhe, Rückgängig nimmt die Eingabe zurück."""
    if not kalibrieren():
        return
    ok("Masstab abgelesen", f"{SKALA['s']:.3f} Bildpunkte je mm")
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    werkzeug("Rechteck")
    leiste_namen_pruefen("Rechteckwerkzeug")
    m = form(60, 80, 70, 30, "rot")
    pruefe(masse_stimmen(m, 60, 80, 70, 30), "Rechteck: Lage und Grösse eintippen", f"Leiste zeigt {m} statt x 60, y 80, 70 × 30 mm")
    r = farbflaeche(grab(), box, "rot")
    soll = mm_box(60, 80, 70, 30)
    pruefe(r is not None and all(abs(a - b) <= 3 for a, b in zip(r, soll)), "Rechteck: Bild passt zu den Zahlen",
           f"rote Fläche {r} statt {tuple(int(v) for v in soll)}", markiere=r)
    waehle(px(60, 80))
    leiste_namen_pruefen("Rechteck gewählt")
    leiste_setzen("Drehwinkel (gegen den Uhrzeigersinn)", 90)
    m = masse()
    pruefe(m["b"] is not None and abs(m["b"] - 30) < .1 and abs(m["h"] - 70) < .1, "Drehen um 90°: Breite und Höhe getauscht",
           f"Leiste zeigt {m}")
    r = farbflaeche(grab(), box, "rot")
    soll = mm_box(60, 80, 30, 70)
    pruefe(r is not None and all(abs(a - b) <= 3 for a, b in zip(r, soll)), "Drehen um 90°: Bild steht hochkant",
           f"rote Fläche {r} statt {tuple(int(v) for v in soll)}", markiere=r)
    taste("ctrl+z", warte=.6)
    waehle(px(60, 80))
    m = masse()
    pruefe(masse_stimmen(m, 60, 80, 70, 30, tol=.1), "Drehen rückgängig", f"Leiste zeigt {m}")
    # Ellipse und Text: auch ihre Leisten sind beschriftet
    form(150, 80, 40, 40, "blau", "Ellipse")
    waehle(px(150, 80))
    leiste_namen_pruefen("Ellipse gewählt")
    text_schreiben(40, 160, "Liederbüchlein")
    waehle(px(55, 157))
    leiste_namen_pruefen("Text gewählt")
    auswahl_aufheben()
    leiste_namen_pruefen("nichts gewählt")
    seite_leeren()


# --- Anordnen und Formen: jedes Ergebnis wie ein Mensch nachsehen -------------------------------------------------

AUSRICHTEN = [
    ("Linksbündig ausrichten", lambda r, b, s: abs(r[0] - b[0]) <= 3),
    ("Rechtsbündig ausrichten", lambda r, b, s: abs(r[0] + r[2] - b[0] - b[2]) <= 3),
    ("Oben ausrichten", lambda r, b, s: abs(r[1] - b[1]) <= 3),
    ("Unten ausrichten", lambda r, b, s: abs(r[1] + r[3] - b[1] - b[3]) <= 3),
    ("Horizontal zentrieren", lambda r, b, s: abs(r[0] + r[2] / 2 - b[0] - b[2] / 2) <= 3),
    ("Vertikal zentrieren", lambda r, b, s: abs(r[1] + r[3] / 2 - b[1] - b[3] / 2) <= 3),
    ("Mittelpunkt auf Seite", lambda r, b, s: all(abs(q[0] + q[2] / 2 - s[0]) <= 3 and abs(q[1] + q[3] / 2 - s[1]) <= 3 for q in (r, b))),
    ("Mittelpunkt horizontal auf Seite", lambda r, b, s: all(abs(q[0] + q[2] / 2 - s[0]) <= 3 for q in (r, b))),
    ("Mittelpunkt vertikal auf Seite", lambda r, b, s: all(abs(q[1] + q[3] / 2 - s[1]) <= 3 for q in (r, b))),
]


def zurueck_zu(basis, box, datei, farbe=None):
    """Einen Schritt Rückgängig; sieht die Zeichnung nicht wie vorher aus, die gespeicherte Grundlage neu öffnen.
    farbe: Ausschnitt, in dem auch die Farben wieder stimmen müssen (wie_vorher duldet bis 60 Stufen je Bildpunkt,
    eine Farbverschiebung wie Temperatur +40 gälte sonst als «wie vorher», und es würde nichts rückgängig gemacht)."""
    def zurueck():
        img = grab()
        return (wie_vorher(basis, img, box) and (farbe is None or not farbe_veraendert(basis, img, farbe))
                and (soll is None or objekte() == soll))
    auswahl_aufheben()
    soll = BASIS_OBJEKTE.get(datei)
    for _ in range(4):
        if zurueck():
            return True
        taste("ctrl+z", warte=.5)
        auswahl_aufheben()
    schliessen_ohne_speichern()
    grundlage_laden_von(datei)
    seite_einpassen()
    auswahl_aufheben()
    return zurueck()


BASIS_OBJEKTE = {}   # Datei der Ausgangslage -> Objekte im Objekt-Manager


def grundlage_laden_von(datei):
    eintraege = menue_oeffnen("Datei/Zuletzt geöffnete")
    ziel = next((e for e in (eintraege or []) if os.path.basename(datei) in name(e)), None)
    if not ziel:
        menue_zu()
        return False
    klick(*mitte(ziel), warte=1.5)
    bereit()
    return True


def pruef_anordnen():
    if not SKALA and not kalibrieren():
        return
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    # 1. Ausrichten: rotes Rechteck oben links, blaue Ellipse unten rechts (überlappen nicht)
    seite_leeren()
    form(50, 60, 60, 40, "rot")
    form(140, 150, 50, 50, "blau", "Ellipse")
    datei = os.path.join(ARGS.dateien, "anordnen1.vek")
    if not pruefe(speichern_unter(datei), "Ausgangslage speichern", "Speichern unter klappt nicht"):
        return
    seite_einpassen()
    auswahl_aufheben()
    basis = grab()
    BASIS_OBJEKTE[datei] = objekte()
    mitte_seite = px(105, 148.5)
    for eintrag, stimmt in AUSRICHTEN:
        alle_waehlen()
        ausgefuehrt, _ = befehl(f"Anordnen/Ausrichten und verteilen/{eintrag}")
        if not ausgefuehrt:
            fehler(f"{eintrag}", "bei zwei gewählten Objekten nicht anwählbar (ausgegraut)", img=grab())
            continue
        auswahl_aufheben()
        img = grab()
        r, b = farbflaeche(img, box, "rot"), farbflaeche(img, box, "blau")
        if not r or not b:
            fehler(f"{eintrag}", f"Rechteck oder Ellipse nicht mehr zu sehen (rot {r}, blau {b})", img=img)
        else:
            pruefe(stimmt(r, b, mitte_seite) and not wie_vorher(basis, img, box), f"{eintrag}: Ergebnis stimmt",
                   f"rot {r}, blau {b} (Seitenmitte {tuple(int(v) for v in mitte_seite)})", markiere=(min(r[0], b[0]), min(r[1], b[1]),
                   max(r[0] + r[2], b[0] + b[2]) - min(r[0], b[0]), max(r[1] + r[3], b[1] + b[3]) - min(r[1], b[1])))
        pruefe(zurueck_zu(basis, box, datei), f"{eintrag}: Rückgängig", "Zeichnung kommt nicht zurück")

    # 2. Reihenfolge und Formen: rotes Rechteck A und blaues Rechteck C überlappen; O liegt in beiden
    seite_leeren()
    form(50, 60, 60, 40, "rot")
    form(75, 75, 40, 40, "blau")
    nur_a, nur_c, o = px(30, 50), px(90, 90), px(70, 70)
    datei = os.path.join(ARGS.dateien, "anordnen2.vek")
    if not pruefe(speichern_unter(datei), "Überlappende Ausgangslage speichern", "Speichern unter klappt nicht"):
        return
    seite_einpassen()
    auswahl_aufheben()
    basis = grab()
    BASIS_OBJEKTE[datei] = objekte()
    pruefe(farbe_bei(basis, o, "blau"), "Zuletzt gezeichnet liegt oben", "in der Überlappung ist nicht Blau zu sehen", markiere=(o[0] - 5, o[1] - 5, 10, 10))
    anzahl = len(objekte())
    reihenfolge = [
        ("Nach hinten auf der Ebene", nur_c, None, "rot"), ("Nach vorn auf der Ebene", nur_a, None, "rot"),
        ("Eins nach hinten", nur_c, None, "rot"), ("Eins nach vorn", nur_a, None, "rot"),
        ("Nach hinten auf der Seite", nur_c, None, "rot"), ("Nach vorn auf der Seite", nur_a, None, "rot"),
        ("Reihenfolge umkehren", None, None, "rot"), ("Vor", nur_a, nur_c, "rot"), ("Hinter", nur_c, nur_a, "rot"),
    ]
    for eintrag, waehlen, ziel, soll in reihenfolge:
        if waehlen:
            waehle(waehlen)
        else:
            alle_waehlen()
        ausgefuehrt, _ = befehl(f"Anordnen/Anordnung/{eintrag}")
        if not ausgefuehrt:
            fehler(eintrag, "nicht anwählbar (ausgegraut) trotz Auswahl", img=grab())
            continue
        if ziel:
            klick(*ziel, warte=.6)   # «Vor …»/«Hinter …»: wie ein Mensch das Bezugsobjekt anklicken
        auswahl_aufheben()
        img = grab()
        pruefe(farbe_bei(img, o, soll), f"{eintrag}: Ergebnis stimmt", f"in der Überlappung ist nicht {soll} zu sehen",
               markiere=(o[0] - 6, o[1] - 6, 12, 12))
        pruefe(zurueck_zu(basis, box, datei), f"{eintrag}: Rückgängig", "Zeichnung kommt nicht zurück")

    def loeschen_bei(punkt):
        waehle(punkt)
        taste("Delete", warte=.5)

    def bild_nach(loeschen=()):
        for p_ in loeschen:
            loeschen_bei(p_)
        auswahl_aufheben()
        return grab()

    formen = [
        # Eintrag, erwartete Zahl der Objekte, Punkte die danach (nach optionalem Löschen) farbig bzw. weiss sein sollen
        ("Verschmelzen", 1, (), (nur_a, nur_c, o), ()),
        ("Schnittmenge", anzahl + 1, (nur_a, nur_c), (o,), (nur_a, nur_c)),
        ("Vorn minus hinten", 1, (), (nur_c,), (nur_a, o)),
        ("Hinten minus vorn", 1, (), (nur_a,), (nur_c, o)),
        ("Kombinieren", 1, (), (nur_a, nur_c), ()),
        ("Begrenzung", anzahl + 1, (), (nur_a, nur_c, o), ()),
    ]
    for eintrag, zahl, loesch, farbig, weiss in formen:
        alle_waehlen()
        ausgefuehrt, _ = befehl(f"Anordnen/Formen/{eintrag}" if eintrag != "Kombinieren" else "Anordnen/Kombinieren")
        if not ausgefuehrt:
            fehler(eintrag, "bei zwei gewählten Objekten nicht anwählbar (ausgegraut)", img=grab())
            continue
        jetzt = len(objekte())
        pruefe(jetzt == zahl, f"{eintrag}: Zahl der Objekte", f"{jetzt} statt {zahl} im Objekt-Manager ({objekte()})")
        img = bild_nach(loesch)
        falsch = [p_ for p_ in farbig if farbe_bei(img, p_, "weiss")] + [p_ for p_ in weiss if not farbe_bei(img, p_, "weiss")]
        pruefe(not falsch, f"{eintrag}: Ergebnis stimmt", f"an {len(falsch)} Prüfpunkt(en) falsch (farbig/weiss vertauscht)",
               markiere=(falsch[0][0] - 6, falsch[0][1] - 6, 12, 12) if falsch else None)
        if eintrag == "Kombinieren":
            alle_waehlen()
            befehl("Anordnen/Kombination aufheben")
            pruefe(len(objekte()) == anzahl, "Kombination aufheben", f"{len(objekte())} statt {anzahl} Objekte")
        pruefe(zurueck_zu(basis, box, datei), f"{eintrag}: Rückgängig", "Zeichnung kommt nicht zurück")

    # Zuschneiden: eines der beiden verliert die Überlappung (welches, legt die Auswahlreihenfolge fest)
    alle_waehlen()
    if befehl("Anordnen/Formen/Zuschneiden")[0]:
        geschnitten = False
        for oben, unten in ((nur_c, nur_a), (nur_a, nur_c)):
            img = bild_nach((oben,))
            if farbe_bei(img, o, "weiss") and not farbe_bei(img, unten, "weiss"):
                geschnitten = True
                break
            taste("ctrl+z", warte=.5)
        pruefe(geschnitten, "Zuschneiden: Ergebnis stimmt", "keines der beiden Objekte hat die Überlappung verloren", img=grab())
        pruefe(zurueck_zu(basis, box, datei), "Zuschneiden: Rückgängig", "Zeichnung kommt nicht zurück")
    else:
        fehler("Zuschneiden", "bei zwei gewählten Objekten nicht anwählbar (ausgegraut)", img=grab())

    # Gruppieren
    alle_waehlen()
    befehl("Anordnen/Gruppieren")
    namen = objekte()
    pruefe(any(n.endswith("/Gruppe") or "Gruppe" in n.rsplit("/", 1)[-1] for n in namen), "Gruppieren: Gruppe im Objekt-Manager", f"Objekt-Manager {namen}")
    klick(*nur_a, warte=.3)
    ziehen(nur_a, (nur_a[0] + 40, nur_a[1] + 30))
    auswahl_aufheben()
    img = grab()
    pruefe(farbe_bei(img, (nur_c[0] + 40, nur_c[1] + 30), "blau"), "Gruppe bewegt sich als Ganzes", "Ziehen am Rechteck nahm das Blaue nicht mit", img=img)
    taste("ctrl+z", warte=.5)
    alle_waehlen()
    befehl("Anordnen/Gruppierung aufheben")
    pruefe(len(objekte()) == anzahl, "Gruppierung aufheben", f"Objekt-Manager {objekte()}")
    zurueck_zu(basis, box, datei)

    # In Kurven konvertieren: Bild bleibt, Objekt wird eine Kurve
    waehle(nur_a)
    vorher_namen = objekte()
    befehl("Anordnen/In Kurven konvertieren")
    auswahl_aufheben()
    pruefe(objekte() != vorher_namen and wie_vorher(basis, grab(), box), "In Kurven konvertieren",
           f"Objekt-Manager vorher {vorher_namen}, nachher {objekte()}; Bild gleich: {wie_vorher(basis, grab(), box)}")
    zurueck_zu(basis, box, datei)

    # Duplizieren: Kopie leicht versetzt, ein Objekt mehr
    waehle(nur_a)
    vor = farbflaeche(grab(), box, "rot")
    befehl("Bearbeiten/Duplizieren")
    auswahl_aufheben()
    nach = farbflaeche(grab(), box, "rot")
    pruefe(len(objekte()) == anzahl + 1 and nach and vor and (nach[2] > vor[2] + 3 or nach[3] > vor[3] + 3 or nach[0] != vor[0]),
           "Duplizieren: versetzte Kopie", f"{len(objekte())} Objekte, rote Fläche vorher {vor}, nachher {nach}")
    zurueck_zu(basis, box, datei)

    # Spiegeln: Text sieht danach spiegelverkehrt aus
    seite_leeren()
    text_schreiben(60, 120, "Lied")
    textbox = mm_box(85, 112, 70, 30)
    fl = farbflaeche(grab(), textbox, "schwarz")
    if fl:
        vorher_bild = grab().crop((fl[0], fl[1], fl[0] + fl[2], fl[1] + fl[3])).convert("L")
        for eintrag, spiegel in (("Waagrecht spiegeln", ImageOps.mirror), ("Senkrecht spiegeln", ImageOps.flip)):
            waehle((fl[0] + fl[2] / 2, fl[1] + fl[3] / 2))
            befehl(f"Anordnen/{eintrag}")
            auswahl_aufheben()
            neu = farbflaeche(grab(), textbox, "schwarz")
            if not neu:
                fehler(eintrag, "Text nicht mehr zu sehen", img=grab())
                continue
            nachher_bild = grab().crop((neu[0], neu[1], neu[0] + neu[2], neu[1] + neu[3])).convert("L").resize(vorher_bild.size)
            u = unterschied(spiegel(vorher_bild).convert("RGB"), nachher_bild.convert("RGB"))
            u0 = unterschied(vorher_bild.convert("RGB"), nachher_bild.convert("RGB"))
            pruefe(u < u0 * .6, f"{eintrag}: Text spiegelverkehrt", f"Abweichung zum Spiegelbild {u:.3f}, zum Original {u0:.3f}", markiere=neu)
            taste("ctrl+z", warte=.5)
    else:
        fehler("Spiegeln vorbereiten", "Text nicht zu sehen", img=grab())
    seite_leeren()


# --- Bitmaps: jeder Bitmap- und Anpassungsbefehl mit OK auf einer echten Bitmap ---------------------------------

SICHER_WIRKSAM = ("Effekte/Korrektur/Invertieren", "Effekte/Anpassen/Sättigung reduzieren")


def regler_verstellen(d, richtung=1):
    """Wie ein Mensch im Einstellungsfenster: den ersten Regler oder das erste Zahlenfeld deutlich verstellen.
    Rückgabe: Beschreibung «Name alt → neu» oder None (nichts zum Verstellen)."""
    felder = [n for n in suche(d, lambda n: rolle(n) in ("spin button", "slider")) if aktiv(n) and zeigt(n)]
    for f in felder:
        try:
            v = f.get_value_iface()
            alt, lo, hi = v.get_current_value(), v.get_minimum_value(), v.get_maximum_value()
        except Exception:  # noqa: BLE001
            continue
        if hi - lo <= 0:
            continue
        schritt = (hi - lo) * .3 * richtung
        # in die gewünschte Richtung, höchstens bis zum Anschlag (Abstufen 4 -> 2, nicht zurück auf 32);
        # liegt der Wert schon am Anschlag, in die andere
        neu = min(hi, max(lo, alt + schritt))
        if abs(neu - alt) < 1e-9:
            neu = min(hi, max(lo, alt - schritt))
        if abs(hi - lo) > 20:
            neu = round(neu)
        if rolle(f) == "spin button":
            klick(*mitte(f), warte=.2)
            taste("ctrl+a", warte=.1)
            tippe(f"{neu:g}".replace(".", ","))
            taste("Tab", warte=.6)
        else:
            x_, y_, w_, h_ = lage(f)
            ziel = .8 if neu > alt else .2
            if w_ >= h_:
                klick(x_ + w_ * ziel, y_ + h_ / 2, warte=.4)
            else:
                klick(x_ + w_ / 2, y_ + h_ * (1 - ziel), warte=.4)
            for _ in range(3):
                taste("Page_Up" if neu > alt else "Page_Down", warte=.15)
        jetzt = wert(f)
        if jetzt is not None and abs(jetzt - alt) > 1e-6:
            return f"«{name(f) or rolle(f)}» {alt:g} → {jetzt:g}"
    return None


# Verstellter Wert, Bild darf trotzdem gleich aussehen (die Wirkung ist auf den Prüffarben unsichtbar)
# Selektive Farbe (Cyan in den Rottönen) und Farben ersetzen (Rot -> Blau, Bereich): der erste Regler ändert das
# blasse Prüffoto nur knapp (10,7 % bzw. 3,3 % der Bildpunkte um mehr als 12 Stufen, tst_core
# correctionsChangeTheTestPhoto), verkleinert angezeigt bleibt es unter der Schwelle. Dass beide Dialoge das Bild
# ändern, prüft tst_tools (Effekte > Anpassen, je Dialog mit passenden Werten).
UNSICHTBAR_ERLAUBT = ("Bitmaps/Bitmap neu aufbauen", "Bitmaps/Bitmap-Farbmaske", "Effekte/Anpassen/Selektive Farbe",
                      "Effekte/Anpassen/Farben ersetzen")


def pruef_foto(ziel):
    """Ein Foto wie aus der Kamera: Mitteltöne, Verläufe in allen Farben, etwas Rauschen (reine Prüffarben wie
    255/0/0 bleiben bei Farbbalance, Selektiver Farbe, Abstufen oder Lokalem Ausgleich zu Recht gleich)."""
    import colorsys
    import random
    random.seed(7)
    b, h = 600, 450
    img = Image.new("RGB", (b, h))
    pix = img.load()
    for yy in range(h):
        for xx in range(b):
            if yy > h - 60:
                g = int(30 + 195 * xx / b)   # Graukeil unten
                rgb = (g, g, g)
            else:
                r_, g_, b_ = colorsys.hsv_to_rgb(xx / b, .35 + .3 * (yy / h), .3 + .55 * (1 - yy / h))
                rgb = (int(r_ * 255), int(g_ * 255), int(b_ * 255))
            n = random.randint(-12, 12)
            pix[xx, yy] = tuple(max(0, min(255, c + n)) for c in rgb)
    img.save(ziel, dpi=(96, 96))


def importieren(datei):
    """Datei > Importieren wie ein Mensch: Dateinamen in den Dateidialog tippen, Öffnen."""
    vorher = UI.dialoge()
    ausgefuehrt, titel = befehl("Datei/Importieren", dialog=lambda d: speichern_dialog_bedienen(d, datei))
    for _ in range(3):
        neu = [x for x in UI.dialoge() if x not in vorher and zeigt(x)]  # nur sichtbare: der geschlossene Dialog lebt noch kurz, während das Programm rechnet
        if not neu:
            break
        hinweis("Importieren: Rückfrage", f"«{name(neu[0])}»", img=grab())
        hauptaktion_druecken(neu[0])
    bereit(frist=10)
    return ausgefuehrt, titel


def farbe_veraendert(a, b, r, schwelle=12, anteil=.03):
    """Hat sich in r ein Teil der Bildpunkte in irgendeinem Farbkanal deutlich verändert? (Temperatur oder Farbbalance
    verschieben Rot gegen Blau; in Graustufen bleibt davon fast nichts.)"""
    x0, y0, w, h = [int(q) for q in r]
    d = ImageChops.difference(a.crop((x0, y0, x0 + w, y0 + h)), b.crop((x0, y0, x0 + w, y0 + h)))
    rr, gg, bb = d.split()
    m = ImageChops.lighter(ImageChops.lighter(rr, gg), bb)
    n = m.point(lambda v: 255 if v > schwelle else 0).histogram()[255]
    return n / max(1, w * h) > anteil


def pruef_bitmaps():
    if not SKALA and not kalibrieren():
        return
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    nur_eine_seite()
    form(70, 90, 80, 60, "rot")
    form(110, 110, 60, 60, "blau", "Ellipse")
    alle_waehlen()
    ausgefuehrt, titel = befehl("Bitmaps/In Bitmap konvertieren")
    namen = objekte()
    if not pruefe(ausgefuehrt and len(namen) == 1, "In Bitmap konvertieren", f"Fenster «{titel}», Objekt-Manager {namen}", img=grab()):
        return
    auswahl_aufheben()
    img = grab()
    pruefe(farbflaeche(img, box, "rot") is not None and farbflaeche(img, box, "blau") is not None, "Bitmap sieht aus wie vorher",
           "Rot oder Blau fehlt nach dem Umwandeln", img=img)
    # die Bildeffekte an einem Foto ausprobieren, wie ein Mensch es täte
    alle_waehlen()
    taste("Delete", warte=.5)
    foto = os.path.join(ARGS.dateien, "Foto.png")
    pruef_foto(foto)
    ausgefuehrt, titel = importieren(foto)
    namen = objekte()
    seite_einpassen()
    auswahl_aufheben()
    img = grab()
    mitte_foto = px(105, 148.5)
    farbig = img.getpixel((int(mitte_foto[0]), int(mitte_foto[1])))
    if not pruefe(ausgefuehrt and len(namen) == 1 and max(farbig) - min(farbig) > 20, "Foto importieren (Datei > Importieren)",
                  f"Fenster «{titel}», Objekt-Manager {namen}, Farbe in der Seitenmitte {farbig}", img=img):
        return
    datei = os.path.join(ARGS.dateien, "bitmap.vek")
    if not pruefe(speichern_unter(datei), "Bitmap speichern", "Speichern unter klappt nicht"):
        return
    seite_einpassen()
    auswahl_aufheben()
    basis = grab()
    BASIS_OBJEKTE[datei] = objekte()
    innen = px(105, 140)
    befehle = [p_ for p_, _ in blaetter("Bitmaps", 1) + blaetter("Effekte", 1)
               if p_.startswith(("Bitmaps/", "Effekte/Anpassen/", "Effekte/Korrektur/", "Effekte/Künstlerische Medien", "Effekte/Blur",
                                 "Effekte/Linse", "Effekte/Punktraster", "Effekte/Abschrägung"))
               and not any(p_.startswith(a) for a in AUSGENOMMEN + list(OHNE_OK)) and p_ != "Bitmaps/In Bitmap konvertieren"]
    ok("Bitmap-Befehle gefunden", str(len(befehle)))
    foto_box = mm_box(105, 148.5, 140, 100)

    def ausfuehren(pfad, richtung):
        """Befehl über das Menü, im Fenster einen Regler verstellen, OK. Rückgabe (verstellt, gewirkt, Bild) oder None."""
        waehle(innen)
        teile = pfad.split("/")
        eintraege = menue_oeffnen("/".join(teile[:-1]))
        ziel = next((e for e in (eintraege or []) if text_ohne_kuerzel(name(e)) == teile[-1]), None)
        if not ziel:
            menue_zu()
            return None
        if not aktiv(ziel):
            menue_zu()
            hinweis(f"{pfad}: mit gewählter Bitmap", "ausgegraut")
            return None
        vorher = UI.dialoge()
        klick(*mitte(ziel), warte=.8)
        d = dialog_abwarten(vorher, frist=2.5)
        verstellt = None
        if d is not None:
            verstellt = regler_verstellen(d, richtung)
            t0 = time.time()
            knopf = hauptaktion_druecken(d)
            for _ in range(120):
                if d not in UI.dialoge() or not zeigt(d):
                    break
                time.sleep(.25)
            else:
                fehler(f"{pfad}: «{knopf}» schliesst das Fenster", f"«{name(d)}» blieb offen", img=grab())
                for _ in range(3):
                    taste("Escape", warte=.3)
            if time.time() - t0 > 5:
                hinweis(f"{pfad}: Dauer", f"«{knopf}» brauchte {time.time() - t0:.1f} s bis das Fenster zu war")
        if not lebt():
            fehler(f"{pfad}", "das Programm ist abgestürzt")
            return None
        for _ in range(3):
            neu = [x for x in UI.dialoge() if x not in vorher and zeigt(x)]  # nur sichtbare: der geschlossene Dialog lebt noch kurz, während das Programm rechnet
            if not neu:
                break
            hinweis(f"{pfad}: Rückfrage", f"«{name(neu[0])}»", img=grab())
            hauptaktion_druecken(neu[0])
        bereit(frist=30)
        auswahl_aufheben()
        jetzt = grab()
        gewirkt = not wie_vorher(basis, jetzt, box) or farbe_veraendert(basis, jetzt, foto_box) or len(objekte()) != 1
        return verstellt, gewirkt, jetzt

    for pfad in befehle:
        if ARGS.nur and ARGS.nur not in pfad:
            continue
        unmittelbar_davor = grab()
        r = ausfuehren(pfad, 1)
        if r is None:
            if not lebt():
                return
            continue
        verstellt, gewirkt, jetzt = r
        if verstellt and not gewirkt:
            # wie ein Mensch: in die andere Richtung probieren (Abstufen wirkt mit weniger Stufen, nicht mit mehr)
            zurueck_zu(basis, box, datei, foto_box)
            r = ausfuehren(pfad, -1)
            if r is None:
                if not lebt():
                    return
                continue
            verstellt = f"{verstellt}, dann {r[0]}" if r[0] else verstellt
            gewirkt, jetzt = r[1], r[2]
        if pfad in SICHER_WIRKSAM:
            pruefe(gewirkt, f"{pfad}: wirkt auf die Bitmap", "Bild unverändert", img=jetzt)
        elif gewirkt:
            ok(f"{pfad}: wirkt auf die Bitmap", verstellt or "")
        elif verstellt and pfad not in UNSICHTBAR_ERLAUBT:
            fehler(f"{pfad}: wirkt auf die Bitmap", f"{verstellt} verstellt, Bild trotzdem unverändert", img=jetzt)
        elif verstellt:
            hinweis(f"{pfad}: wirkt auf die Bitmap", f"{verstellt} verstellt, Bild unverändert (auf diesen Farben evtl. richtig)", img=jetzt)
        elif pfad.startswith(("Effekte/Blur", "Effekte/Künstlerische Medien", "Effekte/Linse")):
            ok(f"{pfad}: öffnet Werkzeug oder Andockfenster")
        else:
            hinweis(f"{pfad}: wirkt auf die Bitmap", "Bild unverändert (mit den vorgegebenen Werten evtl. richtig)", img=jetzt)
        if pfad == "Effekte/Korrektur/Invertieren":
            # Mittel über 21 x 21 Bildpunkte: das Foto ist verrauscht und verkleinert dargestellt
            m = (int(innen[0]) - 10, int(innen[1]) - 10, int(innen[0]) + 11, int(innen[1]) + 11)
            a = tuple(int(v) for v in ImageStat.Stat(unmittelbar_davor.crop(m)).mean)
            b = tuple(int(v) for v in ImageStat.Stat(jetzt.crop(m)).mean)
            pruefe(all(abs(p_ + q - 255) < 30 for p_, q in zip(a, b)), "Invertieren: jede Farbe wird zur Gegenfarbe",
                   f"vorher {a}, nachher {b}", img=jetzt)
        if pruefe(zurueck_zu(basis, box, datei, foto_box), f"{pfad}: Rückgängig", "Bild kommt nicht zurück", img=grab()):
            nach = grab()
            fa = ImageStat.Stat(basis.convert("RGB").crop(mm_box_px(foto_box))).mean
            fb = ImageStat.Stat(nach.convert("RGB").crop(mm_box_px(foto_box))).mean
            pruefe(max(abs(p_ - q) for p_, q in zip(fa, fb)) < 3, f"{pfad}: Rückgängig stellt die Farben wieder her",
                   "mittlere Farbe vorher (%d, %d, %d), nach Rückgängig (%d, %d, %d)" % (*fa, *fb), img=nach)
    nur_eine_seite()


# --- Seiten -------------------------------------------------------------------------------------------------------

def pruef_seiten():
    """Seiten einfügen, wechseln, umbenennen, duplizieren, löschen, Masterseite, Ausrichtung: jeweils nachsehen."""
    if not SKALA and not kalibrieren():
        return
    fx, fy, fw, fh = zeichenflaeche()
    box = (fx, fy, fw, fh)
    nur_eine_seite()
    z = seitenzaehler()
    if not pruefe(z == (1, 1), "Seitenzähler zeigt 1 von 1", f"Anzeige {z}"):
        return
    form(60, 60, 50, 30, "rot")
    ausgefuehrt, titel = befehl("Layout/Seite einfügen")
    z = seitenzaehler()
    pruefe(ausgefuehrt and z and z[1] == 2, "Seite einfügen", f"Seitenzähler {z} (Fenster «{titel}»)")
    pruefe(any(o.startswith("Seite 2") for o in objektliste()), "Seite einfügen: Objekt-Manager zeigt Seite 2", f"{objektliste()}")
    if z and z[0] != 2:
        reiter = seitenreiter("Seite 2")
        if reiter:
            klick(*mitte(reiter), warte=.8)
    seite_einpassen()
    pruefe(farbflaeche(grab(), box, "rot") is None, "Neue Seite ist leer", "das rote Rechteck von Seite 1 ist zu sehen", img=grab())
    form(140, 200, 40, 40, "gruen")
    pruefe(any(o.startswith("Seite 2/") and "Ebene" not in o for o in objektliste()), "Zeichnen auf Seite 2", f"{objektliste()}")
    reiter = seitenreiter("Seite 1")
    if pruefe(reiter is not None, "Reiter «Seite 1»", "unten kein Reiter"):
        klick(*mitte(reiter), warte=.8)
        bereit()
        img = grab()
        pruefe(farbflaeche(img, box, "rot") is not None and farbflaeche(img, box, "gruen") is None and seitenzaehler() == (1, 2),
               "Wechsel auf Seite 1", f"Zähler {seitenzaehler()}, rot {farbflaeche(img, box, 'rot')}, grün {farbflaeche(img, box, 'gruen')}", img=img)
    # Masterseite: Objekt erscheint auf allen Seiten
    waehle(px(60, 60))
    befehl("Anordnen/Auf Masterseite verschieben")
    pruefe(any(o.startswith("Masterseite/") and "Ebene" not in o for o in objektliste()), "Auf Masterseite verschieben", f"{objektliste()}")
    reiter = seitenreiter("Seite 2")
    if reiter:
        klick(*mitte(reiter), warte=.8)
        bereit()
        pruefe(farbflaeche(grab(), box, "rot") is not None, "Masterseite: Objekt auch auf Seite 2", "auf Seite 2 nicht zu sehen", img=grab())
    taste("ctrl+z", warte=.6)
    # Seite umbenennen
    def umbenennen(d):
        feld = next((c for c in suche(d, lambda c: rolle(c) == "text", tiefe=10) if lage(c)[2] > 0), None)
        if feld:
            klick(*mitte(feld), warte=.2)
        taste("ctrl+a")
        tippe("Rückseite")
        hauptaktion_druecken(d)
    befehl("Layout/Seite umbenennen", dialog=umbenennen)
    pruefe(seitenreiter("Rückseite") is not None or any("Rückseite" in o for o in objektliste()), "Seite umbenennen",
           f"kein Reiter «Rückseite»; Objekt-Manager {objektliste()}", img=grab())
    # Seite duplizieren: Kopie mit Inhalt
    befehl("Layout/Seite duplizieren")
    z = seitenzaehler()
    pruefe(z and z[1] == 3, "Seite duplizieren", f"Seitenzähler {z}")
    seite_einpassen()
    pruefe(farbflaeche(grab(), box, "gruen") is not None, "Duplizierte Seite hat den Inhalt", "kein grünes Rechteck", img=grab())
    # Seite löschen
    befehl("Layout/Seite löschen")
    z = seitenzaehler()
    pruefe(z and z[1] == 2, "Seite löschen", f"Seitenzähler {z}")
    # Ausrichtung
    befehl("Layout/Seitenausrichtung wechseln")
    status = [name(c) for c in suche(UI.hauptfenster(), lambda c: rolle(c) == "label" and "×" in name(c), tiefe=10)]
    pruefe(any("297,0 × 210,0" in s_ for s_ in status), "Seitenausrichtung wechseln", f"Statusleiste {status}")
    befehl("Layout/Seitenausrichtung wechseln")
    # aufräumen: weitere Seiten löschen
    for _ in range(3):
        z = seitenzaehler()
        if not z or z[1] <= 1:
            break
        befehl("Layout/Seite löschen")
    seite_leeren()
    seite_einpassen()


# --- PDF und Export -----------------------------------------------------------------------------------------------

def speichern_dialog_bedienen(d, ziel):
    feld = next((c for c in suche(d, lambda c: rolle(c) == "text" and name(c).startswith("Dateiname"), tiefe=12)), None)
    if feld is not None:
        klick(*mitte(feld), warte=.2)
    taste("ctrl+a")
    tippe(ziel)
    taste("Return", warte=1.0)


def ausgeben(menue, ziel, einstellungen=None, frist=40):
    """Datei > Exportieren / Als PDF freigeben wie ein Mensch: Dateiname tippen, Speichern; folgende Fenster
    (Exportoptionen, Hinweise) mit ihrer Hauptaktion bestätigen. Rückgabe: (Datei entstanden, Titel der Fenster)."""
    if os.path.exists(ziel):
        os.remove(ziel)
    gesehen, dateidialog = [], []

    def bedienen(d):
        gesehen.append(name(d))
        dateidialog.append(d)
        if einstellungen:
            einstellungen(d)
        speichern_dialog_bedienen(d, ziel)
    vorher = UI.dialoge()
    ausgefuehrt, _ = befehl(menue, dialog=bedienen)
    if not ausgefuehrt:
        return False, gesehen
    ende = time.time() + frist
    while time.time() < ende:
        neu = [x for x in UI.dialoge() if x not in vorher and x not in dateidialog]
        if neu:
            gesehen.append(name(neu[0]))
            hauptaktion_druecken(neu[0])
            continue
        if os.path.exists(ziel) and os.path.getsize(ziel) > 0:
            time.sleep(.5)
            if not [x for x in UI.dialoge() if x not in vorher and x not in dateidialog]:
                break
        time.sleep(.4)
    return os.path.exists(ziel) and os.path.getsize(ziel) > 0, gesehen


def pdf_seite_bild(pdf, seite, dpi=50):
    ziel = os.path.join(ARGS.bericht, f"pdf-{os.path.basename(pdf)}-{seite}")
    subprocess.run(["pdftoppm", "-r", str(dpi), "-f", str(seite), "-l", str(seite), "-singlefile", "-png", pdf, ziel], check=True)
    return Image.open(ziel + ".png").convert("RGB")


def pdf_formen_pruefen(pdf, seite, erwartet, wo):
    """Farbflächen im gerenderten PDF liegen dort, wo sie auf der Seite gezeichnet wurden (in mm, ±1 mm)."""
    dpi = 50
    img = pdf_seite_bild(pdf, seite, dpi)
    k = 25.4 / dpi
    for farbe, (x, y, b, h) in erwartet:
        f = farbflaeche(img, (0, 0, img.width, img.height), farbe)
        if not f:
            fehler(f"{wo}: Seite {seite} zeigt {farbe}", "Fläche fehlt im PDF", img=img)
            continue
        ist = (f[0] * k, f[1] * k, f[2] * k, f[3] * k)
        soll = (x - b / 2, y - h / 2, b, h)
        pruefe(all(abs(a - c) <= 1.2 for a, c in zip(ist, soll)), f"{wo}: Seite {seite}, {farbe} an der richtigen Stelle",
               f"im PDF {tuple(round(v, 1) for v in ist)} mm statt {soll} mm")


def pdf_text(pdf, seite):
    return subprocess.run(["pdftotext", "-f", str(seite), "-l", str(seite), "-enc", "UTF-8", pdf, "-"], capture_output=True, text=True).stdout


def pruef_pdf():
    """Zweiseitige Zeichnung als PDF freigeben und das PDF prüfen wie ein Mensch, der es öffnet: Seitenzahl, A4,
    Formen an ihrem Platz und in ihrer Farbe, Text mit Umlauten echt (kopierbar), Schriften eingebettet; dazu
    «Text als Kurven», «Aktuelle Seite», Export als PNG und SVG."""
    if not SKALA and not kalibrieren():
        return
    nur_eine_seite()
    form(50, 60, 60, 40, "rot")
    form(140, 60, 50, 50, "blau", "Ellipse")
    text_schreiben(30, 150, "Liederbüchlein")
    befehl("Layout/Seite einfügen")
    if seitenzaehler() != (2, 2):
        reiter = seitenreiter("Seite 2")
        if reiter:
            klick(*mitte(reiter), warte=.8)
    seite_einpassen()
    form(105, 148.5, 80, 60, "gruen")
    text_schreiben(40, 250, "Seite zwei")
    reiter = seitenreiter("Seite 1")
    if reiter:
        klick(*mitte(reiter), warte=.8)
    seite_erwartet = {1: [("rot", (50, 60, 60, 40)), ("blau", (140, 60, 50, 50))], 2: [("gruen", (105, 148.5, 80, 60))]}

    pdf = os.path.join(ARGS.dateien, "Liederbüchlein.pdf")
    entstanden, fenster = ausgeben("Datei/Als PDF freigeben", pdf)
    if not pruefe(entstanden, "Als PDF freigeben: Datei entsteht", f"{pdf} fehlt (Fenster: {fenster})"):
        return
    ok("Als PDF freigeben: Fenster", " → ".join(fenster))
    info = subprocess.run(["pdfinfo", pdf], capture_output=True, text=True).stdout
    seiten = re.search(r"Pages:\s+(\d+)", info)
    groesse = re.search(r"Page size:\s+([\d.]+) x ([\d.]+) pts", info)
    pruefe(seiten and int(seiten.group(1)) == 2, "PDF: 2 Seiten", f"pdfinfo: {seiten.group(1) if seiten else info[:200]}")
    pruefe(groesse and abs(float(groesse.group(1)) - 595.3) < 1.5 and abs(float(groesse.group(2)) - 841.9) < 1.5, "PDF: Format A4",
           f"Seitengrösse {groesse.group(0) if groesse else '?'}")
    for s, erwartet in seite_erwartet.items():
        pdf_formen_pruefen(pdf, s, erwartet, "PDF")
    t1, t2 = pdf_text(pdf, 1), pdf_text(pdf, 2)
    pruefe("Liederbüchlein" in t1, "PDF: Text auf Seite 1 echt und mit Umlaut", f"pdftotext liefert {t1.strip()[:80]!r}")
    pruefe("Seite zwei" in t2, "PDF: Text auf Seite 2", f"pdftotext liefert {t2.strip()[:80]!r}")
    fonts = subprocess.run(["pdffonts", pdf], capture_output=True, text=True).stdout.splitlines()[2:]
    pruefe(fonts and all(" yes " in f for f in fonts), "PDF: Schriften eingebettet", "\n".join(fonts) or "keine Schriften")
    bilder = subprocess.run(["pdfimages", "-list", "-f", "1", "-l", "1", pdf], capture_output=True, text=True).stdout.splitlines()[2:]
    pruefe(not bilder, "PDF: Formen als Vektoren (nicht gerastert)", f"{len(bilder)} Bild(er) auf Seite 1")

    # Einstellungen: Text als Kurven
    def objekte_reiter(haken, reiter="Objekte", feld="Allen Text als Kurven exportieren"):
        def bedienen(d):
            k = next((c for c in suche(d, lambda c: rolle(c) in KNOPF and "Einstellungen" in name(c), tiefe=12)), None)
            if k is None:
                fehler("PDF-Einstellungen öffnen", "kein Knopf «Einstellungen …»")
                return
            v = UI.dialoge()
            klick(*mitte(k), warte=1.0)
            e = dialog_abwarten(v, frist=3)
            if e is None:
                fehler("PDF-Einstellungen öffnen", "kein Fenster")
                return
            r = eins(e, "page tab", reiter, tiefe=8)
            if r is not None:
                klick(*mitte(r), warte=.5)
            c = next((c for c in suche(e, lambda c: name(c) == feld, tiefe=12)), None)
            if c is None:
                fehler(f"PDF-Einstellungen: «{feld}»", "nicht gefunden")
            elif zustand(c, Atspi.StateType.CHECKED) != haken:
                klick(*mitte(c), warte=.3)
            hauptaktion_druecken(e)
        return bedienen

    pdf2 = os.path.join(ARGS.dateien, "Kurven.pdf")
    entstanden, _ = ausgeben("Datei/Als PDF freigeben", pdf2, einstellungen=objekte_reiter(True))
    if pruefe(entstanden, "PDF mit Text als Kurven: Datei entsteht", "Datei fehlt"):
        fonts = subprocess.run(["pdffonts", pdf2], capture_output=True, text=True).stdout.splitlines()[2:]
        t = pdf_text(pdf2, 1)
        pruefe(not fonts and "Lieder" not in t, "Text als Kurven: keine Schrift, kein Text im PDF", f"Schriften {fonts}, Text {t.strip()[:60]!r}")
        img = pdf_seite_bild(pdf2, 1)
        k = 25.4 / 50
        schwarz = farbflaeche(img, (int(20 / k), int(130 / k), int(120 / k), int(30 / k)), "schwarz")
        pruefe(schwarz is not None, "Text als Kurven: Text trotzdem zu sehen", "an der Stelle des Texts nichts Schwarzes", img=img)
        pdf_formen_pruefen(pdf2, 1, seite_erwartet[1], "PDF Kurven")
    # Einstellung zurück und nur die aktuelle Seite
    pdf3 = os.path.join(ARGS.dateien, "Seite1.pdf")

    def nur_aktuelle_seite(d):
        objekte_reiter(False)(d)
        k = next((c for c in suche(d, lambda c: rolle(c) in KNOPF and "Einstellungen" in name(c), tiefe=12)), None)
        v = UI.dialoge()
        klick(*mitte(k), warte=1.0)
        e = dialog_abwarten(v, frist=3)
        if e is not None:
            r = eins(e, "page tab", "Allgemein", tiefe=8)
            if r is not None:
                klick(*mitte(r), warte=.5)
            c = next((c for c in suche(e, lambda c: rolle(c) == "radio button" and name(c) == "Aktuelle Seite", tiefe=12)), None)
            if c is not None:
                klick(*mitte(c), warte=.3)
            hauptaktion_druecken(e)
    entstanden, _ = ausgeben("Datei/Als PDF freigeben", pdf3, einstellungen=nur_aktuelle_seite)
    if pruefe(entstanden, "PDF nur aktuelle Seite: Datei entsteht", "Datei fehlt"):
        info = subprocess.run(["pdfinfo", pdf3], capture_output=True, text=True).stdout
        pruefe(re.search(r"Pages:\s+1\b", info) is not None, "PDF nur aktuelle Seite: 1 Seite", info[:120])
        pruefe(bool(subprocess.run(["pdffonts", pdf3], capture_output=True, text=True).stdout.splitlines()[2:]),
               "PDF: «Text als Kurven» wieder aus", "noch immer keine Schriften im PDF")

    # PNG und SVG über Datei > Exportieren
    png = os.path.join(ARGS.dateien, "Liederbüchlein.png")
    entstanden, fenster = ausgeben("Datei/Exportieren", png)
    if pruefe(entstanden, "Export PNG: Datei entsteht", f"Datei fehlt (Fenster {fenster})"):
        img = Image.open(png).convert("RGB")
        r, b = farbflaeche(img, (0, 0, img.width, img.height), "rot"), farbflaeche(img, (0, 0, img.width, img.height), "blau")
        pruefe(r and b and r[0] + r[2] < b[0] and abs(r[2] / b[2] - 60 / 50) < .1 and abs(r[3] / b[3] - 40 / 50) < .1,
               "Export PNG: Formen in Lage und Grösse", f"{img.size}, rot {r}, blau {b}", markiere=None)
    svg = os.path.join(ARGS.dateien, "Liederbüchlein.svg")
    entstanden, fenster = ausgeben("Datei/Exportieren", svg)
    if pruefe(entstanden, "Export SVG: Datei entsteht", f"Datei fehlt (Fenster {fenster})"):
        inhalt = open(svg, encoding="utf-8", errors="replace").read().lower()
        pruefe(("#ff0000" in inhalt or "rgb(255,0,0)" in inhalt) and ("#0000ff" in inhalt or "rgb(0,0,255)" in inhalt),
               "Export SVG: Farben der Formen", "Rot oder Blau fehlt im SVG")
        als_text = "liederbüchlein" in inhalt or "liederb&#252;chlein" in inhalt or "liederb&#xfc;chlein" in inhalt
        # Text als Umriss: ein Pfad, der an der Textstelle (30 mm / 150 mm, 96 dpi) beginnt
        als_umriss = any(abs(float(a) / 3.7795 - 30) < 4 and abs(float(b) / 3.7795 - 150) < 8
                         for a, b in re.findall(r'd="m([0-9.]+),([0-9.]+)', inhalt))
        pruefe(als_text or als_umriss, "Export SVG: Text an seiner Stelle", "weder Text noch Umriss an der Textstelle im SVG")
        if als_umriss and not als_text:
            hinweis("Export SVG: Text als Text", "der Text steht als Umriss im SVG (sichtbar, aber nicht als Text bearbeitbar)")
        g = re.search(r'<svg width="([0-9.]+)mm" height="([0-9.]+)mm"', inhalt)
        pruefe(g and abs(float(g.group(1)) - 210) < .01 and abs(float(g.group(2)) - 297) < .01, "Export SVG: Grösse genau A4",
               f"{g.group(0) if g else 'keine Grösse'}")
    # aufräumen
    for _ in range(3):
        z = seitenzaehler()
        if not z or z[1] <= 1:
            break
        befehl("Layout/Seite löschen")
    seite_leeren()


PRUEFUNGEN = [
    ("Start", pruef_start),
    ("Menüs", pruef_menues),
    ("Zeichnen", pruef_zeichnen),
    ("Werkzeuge", pruef_werkzeuge),
    ("Effektgriffe", pruef_effektgriffe),
    ("Datei", pruef_datei),
    ("Leiste", pruef_leiste),
    ("Anordnen", pruef_anordnen),
    ("Seiten", pruef_seiten),
    ("PDF", pruef_pdf),
    ("Bitmaps", pruef_bitmaps),
    ("Befehle", pruef_befehle),
]


def bericht():
    fehlerzahl = sum(1 for e in ERGEBNISSE if e["status"] == "fehler")
    hinweise = sum(1 for e in ERGEBNISSE if e["status"] == "hinweis")
    with open(os.path.join(ARGS.bericht, "bericht.json"), "w", encoding="utf-8") as f:
        json.dump(ERGEBNISSE, f, ensure_ascii=False, indent=1)
    zeilen = []
    for e in ERGEBNISSE:
        farbe = {"ok": "#2e7d32", "fehler": "#c62828", "hinweis": "#ef6c00"}[e["status"]]
        bildzelle = f'<a href="{e["bild"]}"><img src="{e["bild"]}" width="320"></a>' if e["bild"] else ""
        zeilen.append(f'<tr><td>{html.escape(e["bereich"])}</td><td>{html.escape(e["name"])}</td>'
                      f'<td style="color:{farbe};font-weight:600">{e["status"]}</td><td>{html.escape(e["meldung"])}</td><td>{bildzelle}</td></tr>')
    seite = f"""<!doctype html><meta charset="utf-8"><title>Prüfstand TANGENTA</title>
<style>body{{font-family:sans-serif;margin:24px}}td,th{{border-bottom:1px solid #ddd;padding:6px;vertical-align:top;text-align:left}}
table{{border-collapse:collapse;width:100%}}</style>
<h1>Prüfstand TANGENTA</h1><p>{len(ERGEBNISSE)} Prüfungen, <b style="color:#c62828">{fehlerzahl} Fehler</b>,
<b style="color:#ef6c00">{hinweise} Hinweise</b>. {time.strftime('%d.%m.%Y %H:%M')}</p>
<table><tr><th>Bereich</th><th>Prüfung</th><th>Ergebnis</th><th>Meldung</th><th>Bild</th></tr>{''.join(zeilen)}</table>"""
    with open(os.path.join(ARGS.bericht, "bericht.html"), "w", encoding="utf-8") as f:
        f.write(seite)
    print(f"{len(ERGEBNISSE)} Prüfungen, {fehlerzahl} Fehler, {hinweise} Hinweise", flush=True)
    return fehlerzahl


def programm_stapel(proben=3):
    """Antwortet das Programm nicht mehr: wo steht der Hauptthread? Drei Stapelproben (eu-stack) im Abstand von 2 s,
    ganz in den Bericht, die obersten Zeilen der letzten Probe in die Meldung."""
    texte = []
    for k in range(proben):
        try:
            r = subprocess.run(["sudo", "-n", "eu-stack", "-1", "-p", str(ARGS.pid)], capture_output=True, text=True, timeout=30)
            texte.append(f"=== Probe {k + 1}\n{r.stdout}{r.stderr[:300]}")
        except Exception as e:  # noqa: BLE001
            texte.append(f"=== Probe {k + 1}: {e}")
        time.sleep(2)
    datei = os.path.join(ARGS.bericht, f"stapel-{len(ERGEBNISSE) + 1:03d}.txt")
    try:
        open(datei, "w").write("\n".join(texte))
    except OSError:
        pass
    zeilen = [z.strip() for z in texte[-1].splitlines() if z.strip().startswith("#")][:18]
    return "\nHauptthread (" + os.path.basename(datei) + "):\n" + "\n".join(zeilen)


def main():
    global ARGS, UI
    p = argparse.ArgumentParser()
    p.add_argument("--bericht", required=True)
    p.add_argument("--dateien", required=True)
    p.add_argument("--pid", type=int, required=True)
    p.add_argument("--nur", default="")
    p.add_argument("--bereiche", default="")
    ARGS = p.parse_args()
    os.makedirs(ARGS.bericht, exist_ok=True)
    os.makedirs(ARGS.dateien, exist_ok=True)
    UI = Ui(ARGS.pid)
    if not UI.verbinden():
        fehler("Start", "Programm meldet sich nicht über die Barrierefreiheit (AT-SPI)")
        return bericht()
    time.sleep(2)
    bereiche = [b.strip() for b in ARGS.bereiche.split(",") if b.strip()]
    for titel, fn in PRUEFUNGEN:
        if bereiche and titel not in bereiche:
            continue
        BEREICH[0] = titel
        try:
            fn()
        except Exception as e:  # noqa: BLE001
            stapel = programm_stapel() if "Did not receive a reply" in str(e) else ""
            fehler("Ablauf", f"{type(e).__name__}: {e}\n{traceback.format_exc()[-600:]}{stapel}")
        menue_zu()
        if not hauptfenster_abwarten():
            fehler("Programm", "das Programm ist abgestürzt" if not lebt() else "Hauptfenster nicht mehr bedienbar")
            break
    return bericht()


if __name__ == "__main__":
    sys.exit(min(main(), 120))
