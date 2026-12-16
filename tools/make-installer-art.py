"""Erzeugt die Bilder des Windows-Setups (WiX-Standard-Bootstrapper mit eigenem Theme).

  packaging/windows/art/banner.png, banner@2x.png     Kopf: Zeichen, Schriftzug, Tangentenschar
  packaging/windows/art/primary-*.png (+@2x)           Hauptknopf (normal, hover, gedrückt, Fokus)
  packaging/windows/art/progress.png                   Fortschrittsbalken (4 Spalten: Rand, voll, leer, Rand)
  packaging/windows/setup-ui/logo.png, logo@2x.png      Kopf des eigenen Setups (hell): Programmzeichen und Schriftzug in Tinte
  packaging/windows/setup-ui/Inter-*.ttf               Schrift der Setup-Oberfläche, auf Lateinisch beschränkt
                                                       (nur mit --inter <Ordner mit Inter-400.ttf und Inter-600.ttf>)

Das Zeichen kommt aus tools/make-logo.py, der Schriftzug ist Unbounded 700 in Grossbuchstaben
(SIL Open Font License). Aufruf:  python tools/make-installer-art.py [--font <unbounded-700.woff2|ttf>]
"""

import argparse
import importlib.util
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "packaging" / "windows" / "art"
DEFAULT_FONT = Path(r"K:\Claude\thurSite\assets\fonts\unbounded-700.woff2")

spec = importlib.util.spec_from_file_location("make_logo", ROOT / "tools" / "make-logo.py")
logo = importlib.util.module_from_spec(spec)
spec.loader.exec_module(logo)

# Masse in logischen Pixeln (96 dpi); thmutil skaliert und wählt @2x bei hoher Auflösung
BANNER = (640, 96)
PRIMARY = {"primary": (124, 32), "launch": (172, 32)}
INK = logo.INK
WHITE = logo.WHITE
SS = 4  # Überabtastung


def banner(scale, font_path):
    w, h = BANNER
    k = scale * SS
    img = Image.new("RGBA", (w * k, h * k), INK + (255,))
    # Das Zeichen gross und blass rechts angeschnitten, ausserhalb des Textbereichs (Etiketten bis x=470)
    big = logo.render(320 * scale, plate=False, dark=True).resize((320 * k, 320 * k), Image.LANCZOS)
    big.putalpha(big.getchannel("A").point(lambda v: round(v * 0.32)))
    img.paste(big, (452 * k, -104 * k), big)
    # Akzentlinie unten im Verlauf Rot → Orange
    acc = ImageDraw.Draw(img)
    for x in range(w * k):
        acc.line([(x, h * k - 2 * k), (x, h * k)], fill=logo.mix(logo.RED_FROM, logo.RED_TO, x / (w * k)) + (255,))
    # Zeichen (ohne Platte) und Schriftzug
    mark = logo.render(84 * scale, plate=False, dark=True).resize((84 * k, 84 * k), Image.LANCZOS)
    img.alpha_composite(mark, (16 * k, 6 * k))
    font = ImageFont.truetype(str(font_path), 27 * k)
    text = "TANGENTA"
    x, y = 110 * k, 15 * k
    tracking = 1.2 * k
    td = ImageDraw.Draw(img)
    for ch in text:
        td.text((x, y), ch, font=font, fill=WHITE + (255,))
        x += font.getlength(ch) + tracking
    return img.resize((w * scale, h * scale), Image.LANCZOS)


def button(size, scale, state):
    w, h = size
    k = scale * SS
    img = Image.new("RGBA", (w * k, h * k), (0, 0, 0, 0))
    top, bottom = {"normal": ((222, 72, 40), (200, 46, 32)),
                   "hover": ((236, 96, 52), (214, 62, 38)),
                   "pressed": ((178, 40, 28), (160, 34, 26)),
                   "focus": ((222, 72, 40), (200, 46, 32))}[state]
    grad = Image.new("RGBA", img.size)
    gd = ImageDraw.Draw(grad)
    for y in range(h * k):
        gd.line([(0, y), (w * k, y)], fill=logo.mix(top, bottom, y / (h * k)) + (255,))
    mask = Image.new("L", img.size, 0)
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, w * k - 1, h * k - 1), radius=5 * k, fill=255)
    img.paste(grad, (0, 0), mask)
    if state == "focus":  # Tastaturfokus: heller Innenrand
        ImageDraw.Draw(img).rounded_rectangle((2 * k, 2 * k, w * k - 1 - 2 * k, h * k - 1 - 2 * k), radius=4 * k,
                                              outline=(255, 214, 190, 255), width=max(1, k))
    # thmutil malt das Bild auf den Fensterhintergrund; Ecken weiss statt durchsichtig, damit nichts flackert
    flat = Image.new("RGBA", img.size, (255, 255, 255, 255))
    flat.alpha_composite(img)
    return flat.resize((w * scale, h * scale), Image.LANCZOS)


def progress():
    # Spalte 0 und 3: Rand, 1: gefüllt, 2: leer; thmutil streckt die Spalten
    img = Image.new("RGBA", (4, 8))
    for y in range(8):
        img.putpixel((0, y), (226, 229, 233, 255))
        img.putpixel((1, y), logo.mix((226, 78, 44), (204, 50, 34), y / 7) + (255,))
        img.putpixel((2, y), (226, 229, 233, 255))
        img.putpixel((3, y), (226, 229, 233, 255))
    return img


def setup_logo(scale, font_path):
    """Kopf des eigenen Setups auf weissem Grund: Programmzeichen (mit Platte), Schriftzug in Tinte."""
    w, h = 250, 52
    k = scale * SS
    img = Image.new("RGBA", (w * k, h * k), (0, 0, 0, 0))
    mark = logo.render(48 * scale, plate=True, dark=True).resize((48 * k, 48 * k), Image.LANCZOS)
    img.alpha_composite(mark, (0, 2 * k))
    font = ImageFont.truetype(str(font_path), 24 * k)
    x, y = 60 * k, 10 * k
    td = ImageDraw.Draw(img)
    for ch in "TANGENTA":
        td.text((x, y), ch, font=font, fill=INK + (255,))
        x += font.getlength(ch) + 1.1 * k
    return img.resize((w * scale, h * scale), Image.LANCZOS)


def subset_inter(folder, out):
    """Inter (SIL OFL) für die Setup-Oberfläche: nur Lateinisch und Satzzeichen (de, en, fr, it, es, pt)."""
    from fontTools import subset
    for weight in ("400", "600"):
        options = subset.Options()
        options.layout_features = ["kern", "liga", "calt", "ccmp", "locl", "mark", "mkmk", "tnum"]
        options.name_IDs = ["*"]
        font = subset.load_font(str(Path(folder) / f"Inter-{weight}.ttf"), options)
        sub = subset.Subsetter(options)
        sub.populate(unicodes=list(range(0x20, 0x250)) + list(range(0x2000, 0x2070)) + [0x20AC, 0x2122, 0x2192, 0x2026, 0x00A0])
        sub.subset(font)
        font.save(str(out / f"Inter-{weight}.ttf"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--font", type=Path, default=DEFAULT_FONT)
    ap.add_argument("--inter", type=Path)
    args = ap.parse_args()
    setup_ui = ROOT / "packaging" / "windows" / "setup-ui"
    setup_ui.mkdir(parents=True, exist_ok=True)
    for scale, suffix in ((1, ""), (2, "@2x")):
        setup_logo(scale, args.font).save(setup_ui / f"logo{suffix}.png", optimize=True)
    if args.inter:
        subset_inter(args.inter, setup_ui)
    OUT.mkdir(parents=True, exist_ok=True)
    for scale, suffix in ((1, ""), (2, "@2x")):
        banner(scale, args.font).save(OUT / f"banner{suffix}.png", optimize=True)
        for name, size in PRIMARY.items():
            for state in ("normal", "hover", "pressed", "focus"):
                button(size, scale, state).save(OUT / f"{name}-{state}{suffix}.png", optimize=True)
    progress().save(OUT / "progress.png")
    print(f"Bilder nach {OUT}")


if __name__ == "__main__":
    main()
