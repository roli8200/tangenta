"""Schaubild einer zweiseitigen Vorlage wie die bestehenden packaging/templates/de/<Kategorie>/<Name>.png (800 x 565):
zwei Seiten nebeneinander auf hellem Grund mit weichem Schatten. Braucht Pillow.

    tangenta --template-refresh <kopie.vte> --no-save --fonts <schriften> --pages <ordner>
    python tools/templates/schaubild.py <ordner>/<Name>-s1.png <ordner>/<Name>-s2.png <Name>.png [--tune <altes.png>]

--tune sucht Deckkraft, Weichheit und Versatz des Schattens, die dem alten Schaubild am nächsten kommen
(Vorgabe: 80, 8, 4 wie bei Rechnung-Offerte-Informatik).
"""
import sys
from PIL import Image, ImageDraw, ImageFilter

BG = (232, 230, 226)
W, H = 800, 565
MARGIN, GAP = 28, 24
PAGE_W = (W - 2 * MARGIN - GAP) // 2          # 360
PAGE_H = H - 2 * MARGIN                        # 509


def compose(pages, alpha=80, blur=8.0, dy=4):
    out = Image.new('RGB', (W, H), BG)
    mask = Image.new('L', (W, H), 0)
    d = ImageDraw.Draw(mask)
    boxes = []
    for i in range(len(pages)):
        x = MARGIN + i * (PAGE_W + GAP)
        boxes.append((x, MARGIN))
        d.rectangle([x, MARGIN + dy, x + PAGE_W - 1, MARGIN + dy + PAGE_H - 1], fill=alpha)
    mask = mask.filter(ImageFilter.GaussianBlur(blur))
    out = Image.composite(Image.new('RGB', (W, H), (0, 0, 0)), out, mask)
    for (x, y), page in zip(boxes, pages):
        out.paste(page.convert('RGB').resize((PAGE_W, PAGE_H), Image.LANCZOS), (x, y))
    return out


def error(img, ref):
    # nur der Grund um die Seiten (Schatten), nicht die Seiten selbst
    err = n = 0
    for y in range(0, H, 2):
        for x in range(0, W, 2):
            inside = MARGIN <= y < MARGIN + PAGE_H and any(bx <= x < bx + PAGE_W for bx in (MARGIN, MARGIN + PAGE_W + GAP))
            if inside:
                continue
            a, b = img.getpixel((x, y)), ref.getpixel((x, y))
            err += sum(abs(p - q) for p, q in zip(a, b))
            n += 1
    return err / n


if __name__ == '__main__':
    p1, p2, out = sys.argv[1:4]
    pages = [Image.open(p1), Image.open(p2)]
    params = dict(alpha=80, blur=8.0, dy=4)
    if '--tune' in sys.argv:
        ref = Image.open(sys.argv[sys.argv.index('--tune') + 1]).convert('RGB')
        best = None
        for alpha in range(40, 121, 10):
            for blur in (4.0, 5.0, 6.0, 7.0, 8.0, 9.0):
                for dy in (2, 3, 4, 5):
                    e = error(compose(pages, alpha, blur, dy), ref)
                    if best is None or e < best[0]:
                        best = (e, dict(alpha=alpha, blur=blur, dy=dy))
        print('beste Werte', best)
        params = best[1]
    compose(pages, **params).save(out, optimize=True)
    print(out, params)
