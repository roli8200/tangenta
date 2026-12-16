"""Bilder und Schriftproben für das eigene Windows-Setup (tools/package-windows.ps1, ROKA 14.12.2026).

  python tools/make-setup-assets.py --font-table <font-table.json> --fonts <fonts-cache> --out <ui-ordner>

Legt in <ui-ordner> ab:
  slides/*.jpg          Bilderschau während der Installation (1392 x 560, doppelte Auflösung), randlos (ROKA 15.12.2026):
                        aus docs/screenshots, packaging/windows/setup-ui/slides (deutsche Bildschirmfotos der neuen
                        Funktionen), website/img/tutorials (de/en), den Vorschaubildern der Vorlagen und einer Schriftprobe
  fonts/<n>.ttf         je Schriftfamilie eine Teilschrift nur mit den Zeichen ihres Namens (Register «Fonts» zeigt jeden
                        Namen in seiner Schrift); Familienname umbenannt in «TGP <n>», damit sie nie eine echte Schrift
                        (z.B. Inter der Oberfläche) verdeckt
  assets.json           Bilder (Datei, Bildtext-Schlüssel, Sprache) und Schriftproben (Familie -> Datei, Familienname)
Braucht Pillow und fontTools.
"""

import argparse
import json
import random
from pathlib import Path

from fontTools import subset
from fontTools.ttLib import TTFont
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageStat

ROOT = Path(__file__).resolve().parent.parent
W, H = 1392, 560          # 696 x 280 logisch, doppelt
INK = (21, 25, 30)
LIGHT_TOP, LIGHT_BOTTOM = (255, 250, 246), (246, 238, 231)  # warmes Weiss statt Grau (Vorlagen, Schriften)
DARK_TOP, DARK_BOTTOM = (30, 34, 41), (16, 19, 23)


def gradient(top, bottom):
    img = Image.new("RGB", (W, H))
    d = ImageDraw.Draw(img)
    for y in range(H):
        t = y / (H - 1)
        d.line([(0, y), (W, y)], fill=tuple(round(a + (b - a) * t) for a, b in zip(top, bottom)))
    return img


def rounded(img, radius):
    mask = Image.new("L", img.size, 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, img.width - 1, img.height - 1), radius=radius, fill=255)
    out = img.convert("RGBA")
    out.putalpha(mask)
    return out


def place(canvas, picture, box, radius=16, shadow=True):
    """Bild einpassen (ganz sichtbar), mit runden Ecken und weichem Schatten."""
    bx, by, bw, bh = box
    scale = min(bw / picture.width, bh / picture.height)
    pic = picture.convert("RGB").resize((max(1, round(picture.width * scale)), max(1, round(picture.height * scale))), Image.LANCZOS)
    x = bx + (bw - pic.width) // 2
    y = by + (bh - pic.height) // 2
    if shadow:
        sh = Image.new("RGBA", (pic.width + 80, pic.height + 80), (0, 0, 0, 0))
        ImageDraw.Draw(sh).rounded_rectangle((40, 48, 40 + pic.width, 48 + pic.height), radius=radius, fill=(0, 0, 0, 70))
        sh = sh.filter(ImageFilter.GaussianBlur(18))
        canvas.paste(sh, (x - 40, y - 40), sh)
    pr = rounded(pic, radius)
    canvas.paste(pr, (x, y), pr)


def crop(picture, aspect, focus, zoom):
    """Ausschnitt im Seitenverhältnis der Bilderschau um einen Blickpunkt (Anteile 0..1), zoom > 1 = näher."""
    pw, ph = picture.size
    cw = pw / zoom
    ch = cw / aspect
    if ch > ph:
        ch = ph
        cw = ch * aspect
    x = min(max(focus[0] * pw - cw / 2, 0), pw - cw)
    y = min(max(focus[1] * ph - ch / 2, 0), ph - ch)
    return picture.crop((round(x), round(y), round(x + cw), round(y + ch)))


MARKS = 64  # unten: Streifen der Seitenmarken (doppelte Auflösung), soll ruhig sein


def strip_unrest(img):
    """Unruhe im Streifen der Seitenmarken (Standardabweichung der Helligkeit, mittlere zwei Drittel unten)."""
    g = img.convert("L")
    band = g.crop((round(W * 0.16), H - MARKS, round(W * 0.84), H - 8))
    return ImageStat.Stat(band).stddev[0]


def screenshot_slide(path, dark=False, focus=None, zoom=1.0, search=0.2):
    """Bildschirmfoto randlos im Format der Bilderschau: Ausschnitt um den Blickpunkt, ohne Rahmen und Schatten.
    Der Blickpunkt wandert senkrecht (bis +/- search), bis unten unter den Seitenmarken eine ruhige Fläche liegt."""
    picture = Image.open(path).convert("RGB")
    fx, fy = focus or (0.5, 0.5)
    best = None
    for step in range(-10, 11):
        y = min(max(fy + step * search / 10, 0.0), 1.0)
        img = crop(picture, W / H, (fx, y), zoom).resize((W, H), Image.LANCZOS)
        score = strip_unrest(img) + abs(step) * 0.6  # nah am gewünschten Blickpunkt bleiben
        if best is None or score < best[0]:
            best = (score, img)
    return best[1]


def edge_color(picture):
    """Mittlere Farbe des Bildrands (für eine nahtlose Fläche um ein eingepasstes Bild)."""
    w, h = picture.size
    strips = [picture.crop((0, 0, w, 4)), picture.crop((0, h - 4, w, h)), picture.crop((0, 0, 4, h)), picture.crop((w - 4, 0, w, h))]
    sums = [0, 0, 0]
    count = 0
    for strip in strips:
        stat = ImageStat.Stat(strip.convert("RGB"))
        n = strip.size[0] * strip.size[1]
        for i in range(3):
            sums[i] += stat.mean[i] * n
        count += n
    return tuple(round(v / count) for v in sums)


def fitted_slide(path, background=None, margin=0, radius=0, shadow=False, part=None):
    """Ganzes Bild über dem Streifen der Seitenmarken; rundherum Weiss bzw. die Randfarbe des Bildes (nahtlos),
    damit nichts abgeschnitten ist und die Marken auf einer ruhigen Fläche liegen (Dialoge, Videobilder).
    part = (x0, y0, x1, y1) in Anteilen: nur dieser Teil des Bildes (z.B. der obere Teil eines hohen Dialogs)."""
    picture = Image.open(path).convert("RGB")
    if part:
        pw, ph = picture.size
        picture = picture.crop((round(part[0] * pw), round(part[1] * ph), round(part[2] * pw), round(part[3] * ph)))
    canvas = Image.new("RGB", (W, H), background or edge_color(picture))
    top = margin if margin else 0
    place(canvas, picture, (margin, top, W - 2 * margin, H - MARKS - top - (margin // 2 if margin else 0)), radius=radius, shadow=shadow)
    return canvas


def charts_slide(folder):
    """Zwei ganze Diagramme auf Weiss (der Ausschnitt der Übersicht schnitt die Kreise ab, die Seitenmarken lagen
    auf der Legende); unten bleibt ein ruhiger Streifen für die Seitenmarken."""
    canvas = Image.new("RGB", (W, H), "white")
    marks = 64  # unten frei (doppelte Auflösung)
    margin, gap = 40, 40
    box_w = (W - 2 * margin - gap) // 2
    box_h = H - marks - 36
    for i, name in enumerate(("diagramm-saeulen.webp", "diagramm-ring.webp")):
        picture = Image.open(folder / name).convert("RGB")
        place(canvas, picture, (margin + i * (box_w + gap), 24, box_w, box_h), radius=0, shadow=False)
    return canvas


def templates_slide(lang):
    """Vorschaubilder der Vorlagen als Fächer."""
    canvas = gradient(LIGHT_TOP, LIGHT_BOTTOM)
    folder = ROOT / "packaging" / "templates" / lang
    previews = sorted(folder.glob("*/*.png"))
    if not previews:  # en/fr/it ohne eigene Vorschaubilder: die deutschen (sonst blieb das Bild leer)
        previews = sorted((ROOT / "packaging" / "templates" / "de").glob("*/*.png"))
    rnd = random.Random(14122026)
    rnd.shuffle(previews)
    picks = previews[:7]
    n = len(picks)
    for i, p in enumerate(picks):
        img = Image.open(p).convert("RGB")
        img.thumbnail((280, 340), Image.LANCZOS)
        cx = W // 2 + round((i - (n - 1) / 2) * 175)
        cy = (H - MARKS) // 2 + 4 + abs(i - (n - 1) / 2) * 12
        angle = (i - (n - 1) / 2) * 4.5
        card = rounded(img, 10)
        sh = Image.new("RGBA", (card.width + 60, card.height + 60), (0, 0, 0, 0))
        ImageDraw.Draw(sh).rounded_rectangle((30, 36, 30 + card.width, 36 + card.height), radius=10, fill=(0, 0, 0, 60))
        sh = sh.filter(ImageFilter.GaussianBlur(12))
        sh = sh.rotate(-angle, resample=Image.BICUBIC, expand=True)
        card = card.rotate(-angle, resample=Image.BICUBIC, expand=True)
        canvas.paste(sh, (round(cx - sh.width / 2), round(cy - sh.height / 2)), sh)
        canvas.paste(card, (round(cx - card.width / 2), round(cy - card.height / 2)), card)
    return canvas


def regular_face(group, faces):
    """Normaler Schnitt einer Familie. «Regular» allein genügt nicht: «Barlow Thin» hat Unterfamilie «Regular»."""
    normal = ("regular", "book", "normal")
    rules = (lambda f: f["style"].lower() in normal and f["family"] == group,
             lambda f: f["file"].rsplit("-", 1)[-1].split(".")[0] in ("400", "Regular"),
             lambda f: f["style"].lower() in normal)
    for rule in rules:
        hits = [f for f in faces if rule(f)]
        if hits:
            return hits[0]
    return faces[0]


def fonts_slide(table, fonts_dir):
    """Schriftprobe: Familiennamen in ihrer Schrift, locker verteilt."""
    canvas = gradient(LIGHT_TOP, LIGHT_BOTTOM)
    d = ImageDraw.Draw(canvas)
    wanted = ["Playfair Display", "Inter", "Caveat", "Bebas Neue", "Lora", "Pacifico", "JetBrains Mono", "Cinzel",
              "Montserrat", "UnifrakturMaguntia", "Abril Fatface", "Dancing Script", "Oswald", "EB Garamond", "Lobster",
              "Fira Code", "Merriweather", "Great Vibes", "Raleway", "Bungee"]
    families = {}
    for face in table:
        if face["group"] in wanted:
            families.setdefault(face["group"], []).append(face)
    regular = {g: fonts_dir / regular_face(g, faces)["file"] for g, faces in families.items()}
    colours = [INK, (200, 52, 36), (90, 98, 110), INK, (232, 110, 52)]
    x, y, row_h = 70, 46, 0
    sizes = [64, 52, 58, 70, 48]
    for i, name in enumerate([w for w in wanted if w in regular]):
        font = ImageFont.truetype(str(regular[name]), sizes[i % len(sizes)])
        w = d.textlength(name, font=font)
        if x + w > W - 70:
            x = 70 + (i % 3) * 30
            y += row_h + 22
            row_h = 0
        if y > H - 150:
            break
        d.text((x, y), name, font=font, fill=colours[i % len(colours)])
        bbox = d.textbbox((x, y), name, font=font)
        row_h = max(row_h, bbox[3] - y)
        x += w + 56
    return canvas


def preview_fonts(table, fonts_dir, out):
    """Je Familie eine Teilschrift mit den Zeichen des Namens, umbenannt in «TGP <n>»."""
    target = out / "fonts"
    target.mkdir(parents=True, exist_ok=True)
    families = {}
    for face in table:
        fam = families.setdefault(face["group"], [])
        fam.append(face)
    result = {}
    for n, (name, faces) in enumerate(sorted(families.items())):
        face = regular_face(name, faces)
        src = fonts_dir / face["file"]
        options = subset.Options()
        options.name_IDs = ["*"]
        options.layout_features = ["*"]
        options.notdef_outline = True
        options.drop_tables += ["FFTM", "meta", "TTFA", "DSIG"]  # ohne Teilungsregel: weglassen statt warnen
        try:
            font = subset.load_font(str(src), options)
            sub = subset.Subsetter(options)
            sub.populate(text=name + " ")
            sub.subset(font)
            alias = f"TGP {n:03d}"
            names = font["name"]
            for rec in list(names.names):
                if rec.nameID in (1, 3, 4, 16, 21):
                    rec.string = alias
                elif rec.nameID == 6:
                    rec.string = alias.replace(" ", "")
                elif rec.nameID in (2, 17, 22):
                    rec.string = "Regular"
            ext = ".otf" if "CFF " in font else ".ttf"
            file = target / f"{n:03d}{ext}"
            font.save(str(file))
            result[name] = {"file": f"fonts/{file.name}", "family": alias}
        except Exception as e:  # Schrift lässt sich nicht teilen: ohne Probe
            print(f"Schriftprobe fehlt: {name}: {e}")
    return result


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--font-table", type=Path)
    ap.add_argument("--fonts", type=Path)
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()
    out = args.out
    (out / "slides").mkdir(parents=True, exist_ok=True)
    table = json.loads(args.font_table.read_text(encoding="utf-8")) if args.font_table and args.font_table.exists() else []
    shots = ROOT / "docs" / "screenshots"
    tutorials = ROOT / "website" / "img" / "tutorials"
    slides = []

    def save(img, name, caption, lang=""):
        img.convert("RGB").save(out / "slides" / name, quality=86, optimize=True, progressive=True)
        slides.append({"image": f"slides/{name}", "caption": caption, "lang": lang})

    new = ROOT / "packaging" / "windows" / "setup-ui" / "slides"
    save(screenshot_slide(shots / "01-hauptfenster.png", focus=(0.45, 0.42), zoom=1.0, search=0), "01-main.jpg", "main")
    # Neu (ROKA 15.12.2026): Perspektive «Einfach», Elemente, KI auf dem Rechner, Auflösung mit KI, Diagramme
    save(screenshot_slide(new / "einfach.webp", focus=(0.33, 0.28), zoom=1.55, search=0), "02-einfach.jpg", "einfach")
    for lang in ("de", "en"):
        save(templates_slide(lang), f"03-templates-{lang}.jpg", "templates", lang)
    save(screenshot_slide(new / "elemente.webp", focus=(0.5, 0.5), zoom=1.0, search=0.05), "03b-elements.jpg", "elements")
    save(screenshot_slide(shots / "02-ki-assistent.png", focus=(0.62, 0.42), zoom=1.35), "03c-ai.jpg", "ai")
    save(fitted_slide(new / "aufloesung-ki.webp", background=(255, 255, 255), margin=28, radius=14, shadow=True), "03d-upscale.jpg", "upscale")
    save(screenshot_slide(new / "ki-rechner.webp", focus=(0.3, 0.42), zoom=1.4), "03e-aigpu.jpg", "aigpu")
    save(charts_slide(new), "03f-charts.jpg", "charts")
    # SuperTrace mit deutscher Oberfläche (das alte Bild zeigte englische Beschriftungen)
    save(fitted_slide(new / "supertrace.webp", background=(255, 255, 255), margin=28, radius=14, shadow=True), "04-trace.jpg", "trace")
    for lang in ("de", "en"):
        save(fitted_slide(tutorials / f"39-{lang}.webp"), f"05-effects-{lang}.jpg", "effects", lang)
    if table and args.fonts:
        save(fonts_slide(table, args.fonts), "06-fonts.jpg", "fonts")
    save(fitted_slide(shots / "04-bildersuche.png", background=(255, 255, 255), margin=28, radius=14, shadow=True, part=(0, 0, 1, 0.6)), "07-images.jpg", "images")
    for lang in ("de", "en"):
        save(fitted_slide(tutorials / f"30-{lang}.webp"), f"08-text-{lang}.jpg", "text", lang)
    save(screenshot_slide(shots / "06-andockfenster.png", focus=(0.62, 0.45), zoom=1.0), "09-docks.jpg", "docks")
    save(screenshot_slide(shots / "07-ausschiessen.png", focus=(0.5, 0.5), zoom=1.0), "10-imposition.jpg", "imposition")
    previews = preview_fonts(table, args.fonts, out) if table and args.fonts else {}
    (out / "assets.json").write_text(json.dumps({"slides": slides, "previews": previews}, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"{len(slides)} Bilder, {len(previews)} Schriftproben nach {out}")


if __name__ == "__main__":
    main()
