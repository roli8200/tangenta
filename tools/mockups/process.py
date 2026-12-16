"""Mockup-Fotos aufbereiten: grüne Platzhalterfläche finden (Maske, Viereck bzw. Zylinder), Fläche zu neutralem
Papiergrau mit dem Licht der Szene machen, Vorschau mit Prüfbild rechnen.
Aufruf: py process.py mockups.json [name ...]
  -> out/<name>.jpg (Foto, Platzhalter grau), out/<name>-mask.png (Maske), out/<name>.json (Flächen),
     check/<name>.jpg (Prüfbild eingesetzt, Ecken markiert)
Flächen je Auftrag: "surfaces": [{"aspect": B/H, "kind": "flat|screen|cyl"}], Reihenfolge links→rechts bzw. nach
"order": "x|y|area". Optional je Fläche "quad": [x0,y0,...] (von Hand, überschreibt die Erkennung)."""
import json
import math
import os
import sys

import cv2
import numpy as np
from PIL import Image

HERE = os.environ.get("MOCKUP_WORK") or os.path.dirname(os.path.abspath(__file__))  # Arbeitsordner (Fotos, Zwischenstände)
RAW = os.path.join(HERE, "raw")
OUT = os.path.join(HERE, "out")
CHECK = os.path.join(HERE, "check")
PAPER = 240.0  # Grauwert der voll beleuchteten Fläche


def key_score(a):
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    return g - np.maximum(r, b)


def soft_mask(k, lo=18.0, hi=55.0):
    t = np.clip((k - lo) / (hi - lo), 0, 1)
    return t * t * (3 - 2 * t)


def line_fit(pts):
    # Gerade durch Punkte (Hauptachse): Punkt + Richtung
    pts = np.asarray(pts, dtype=np.float64)
    c = pts.mean(axis=0)
    u, s, vt = np.linalg.svd(pts - c)
    return c, vt[0]


def intersect(l1, l2):
    (p, d), (q, e) = l1, l2
    m = np.array([[d[0], -e[0]], [d[1], -e[1]]])
    if abs(np.linalg.det(m)) < 1e-9:
        return (p + q) / 2
    t = np.linalg.solve(m, q - p)
    return p + t[0] * d


def order_quad(q):
    # oben links, oben rechts, unten rechts, unten links (im Uhrzeigersinn, Bild-y nach unten)
    q = np.asarray(q, dtype=np.float64)
    c = q.mean(axis=0)
    ang = np.arctan2(q[:, 1] - c[1], q[:, 0] - c[0])
    q = q[np.argsort(ang)]  # -pi..pi: beginnt links oben/oben
    start = int(np.argmin(q[:, 0] + q[:, 1]))
    return np.roll(q, -start, axis=0)


def refine_quad(contour, approx):
    # Jede Kante aus den Konturpunkten nahe der genäherten Kante neu fitten; Ecken = Schnittpunkte (auch unter Fingern)
    pts = contour.reshape(-1, 2).astype(np.float64)
    a = approx.reshape(-1, 2).astype(np.float64)
    lines = []
    for i in range(4):
        p0, p1 = a[i], a[(i + 1) % 4]
        d = p1 - p0
        L = np.linalg.norm(d)
        if L < 1:
            return a
        d /= L
        n = np.array([-d[1], d[0]])
        rel = pts - p0
        t = rel @ d
        dist = np.abs(rel @ n)
        sel = (t > 0.12 * L) & (t < 0.88 * L) & (dist < max(3.0, 0.015 * L))
        if sel.sum() < 8:
            lines.append((p0, d))
            continue
        c, dd = line_fit(pts[sel])
        lines.append((c, dd))
    return np.array([intersect(lines[(i - 1) % 4], lines[i]) for i in range(4)])


def ransac_lines(pts, count=4, tol=1.6, iters=600, rng=None):
    # Die count längsten Geraden der Kontur (Finger und Daumen sind krumm und fallen heraus)
    rng = rng or np.random.default_rng(7)
    rest = pts.copy()
    lines = []
    for _ in range(count):
        if len(rest) < 20:
            break
        best, best_in = None, None
        n = len(rest)
        for _ in range(iters):
            i, j = rng.integers(0, n, 2)
            p, q = rest[i], rest[j]
            d = q - p
            L = np.hypot(*d)
            if L < 15:
                continue
            nrm = np.array([-d[1], d[0]]) / L
            dist = np.abs((rest - p) @ nrm)
            inl = dist < tol
            if best_in is None or inl.sum() > best_in.sum():
                best, best_in = (p, d / L), inl
        c, dd = line_fit(rest[best_in])
        nrm = np.array([-dd[1], dd[0]])
        lines.append((c, dd, int(best_in.sum())))
        far = np.abs((rest - c) @ nrm) > 6.0
        rest = rest[far]
    return lines


def quad_from_mask(m):
    cs, _ = cv2.findContours(m.astype(np.uint8), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
    c = max(cs, key=cv2.contourArea)
    pts = c.reshape(-1, 2).astype(np.float64)
    lines = ransac_lines(pts)
    if len(lines) == 4:
        cen = pts.mean(axis=0)
        # nach dem Winkel der Lotrichtung vom Schwerpunkt sortieren, dann benachbarte schneiden
        def foot_angle(l):
            p, d, _ = l
            foot = p + ((cen - p) @ d) * d
            return math.atan2(foot[1] - cen[1], foot[0] - cen[0])
        lines.sort(key=foot_angle)
        q = np.array([intersect((lines[i - 1][0], lines[i - 1][1]), (lines[i][0], lines[i][1])) for i in range(4)])
        # plausibel? Ecken nicht weit ausserhalb der Fläche
        x0, y0, w, h = cv2.boundingRect(c)
        if np.all(q[:, 0] > x0 - 0.25 * w) and np.all(q[:, 0] < x0 + 1.25 * w) and np.all(q[:, 1] > y0 - 0.25 * h) and np.all(q[:, 1] < y0 + 1.25 * h):
            return order_quad(q)
    hull = cv2.convexHull(c)
    peri = cv2.arcLength(hull, True)
    approx = None
    for f in np.linspace(0.005, 0.1, 60):
        ap = cv2.approxPolyDP(hull, f * peri, True)
        if len(ap) == 4:
            approx = ap
            break
        if len(ap) < 4:
            break
    if approx is None:
        rect = cv2.minAreaRect(c)
        approx = cv2.boxPoints(rect).reshape(-1, 1, 2)
    return order_quad(approx.reshape(-1, 2))


def quad_aspect(q, W, H):
    # Seitenverhältnis des Rechtecks hinter dem Viereck (Zhang/He, Whiteboard-Scanning); sonst Mittel der Seiten
    m = [np.array([p[0] - W / 2, p[1] - H / 2, 1.0]) for p in q]  # oben links, oben rechts, unten rechts, unten links
    m1, m2, m3, m4 = m[3], m[2], m[0], m[1]  # Zhang: m1 unten links, m2 unten rechts, m3 oben links, m4 oben rechts
    try:
        k2 = np.dot(np.cross(m1, m4), m3) / np.dot(np.cross(m2, m4), m3)
        k3 = np.dot(np.cross(m1, m4), m2) / np.dot(np.cross(m3, m4), m2)
        n2 = k2 * m2 - m1
        n3 = k3 * m3 - m1
        f2 = -(n2[0] * n3[0] + n2[1] * n3[1]) / (n2[2] * n3[2])
        if f2 > 0 and abs(n2[2]) > 1e-6 and abs(n3[2]) > 1e-6:
            f = math.sqrt(f2)
            A = np.array([[f, 0, 0], [0, f, 0], [0, 0, 1.0]])
            Ai = np.linalg.inv(A)
            B = Ai.T @ Ai
            r = math.sqrt((n2 @ B @ n2) / (n3 @ B @ n3))
            if 0.15 < r < 7 and 0.3 * max(W, H) < f < 8 * max(W, H):
                return r
    except Exception:
        pass
    tl, tr, br, bl = q
    w = (np.linalg.norm(tr - tl) + np.linalg.norm(br - bl)) / 2
    h = (np.linalg.norm(bl - tl) + np.linalg.norm(br - tr)) / 2
    return w / max(1.0, h)


def cyl_from_mask(m):
    # Zylinder (Becher, Flasche, Dose): linke/rechte Kante gerade, obere/untere Kante als Bogen. Ergebnis: 4 Ecken und
    # die Mitte der oberen/unteren Kante (Bogenpunkte)
    # Ecken aus den Randspalten der Fläche (die Bögen enden dort höher bzw. tiefer als in der Mitte)
    cover = m.sum(axis=0).astype(np.float64)
    full = np.nonzero(cover >= 0.6 * cover.max())[0]
    xl, xr = int(full.min()) + 2, int(full.max()) - 2
    xm = (xl + xr) // 2

    def span(x):
        rows = np.nonzero(m[:, x])[0]
        return float(rows.min()), float(rows.max() + 1)

    (tl, bl), (tr, br), (tm, bm) = span(xl), span(xr), span(xm)
    # Finger vor einer Ecke: die Seite ist dort kürzer; dann wie die andere Seite (Zylinder steht gerade)
    if br - tr < 0.92 * (bl - tl):
        tr, br = (tr, tr + (bl - tl)) if abs(tr - tl) < abs(br - bl) else (br - (bl - tl), br)
    elif bl - tl < 0.92 * (br - tr):
        tl, bl = (tl, tl + (br - tr)) if abs(tl - tr) < abs(bl - br) else (bl - (br - tr), bl)
    # Kegel (Kaffeebecher) und Finger an der Seite: die Breite oben und unten aus einer Zeile knapp innerhalb der Bögen;
    # ist eine Seite von Fingern verdeckt, spiegelt sie die andere an der Achse (aus der oberen Zeile)
    hm = bm - tm

    def extent(y):
        cols = np.nonzero(m[int(round(y)), :])[0]
        return float(cols.min()), float(cols.max() + 1)

    xl_t, xr_t = extent(max(tl, tr) + 0.05 * hm)
    xl_b, xr_b = extent(min(bl, br) - 0.05 * hm)
    axis = (xl_t + xr_t) / 2
    for side in ("t", "b"):
        a, b = (xl_t, xr_t) if side == "t" else (xl_b, xr_b)
        if b - axis < 0.94 * (axis - a):
            b = axis + (axis - a)
        elif axis - a < 0.94 * (b - axis):
            a = axis - (b - axis)
        if side == "t":
            xl_t, xr_t = a, b
        else:
            xl_b, xr_b = a, b
    q = np.array([[xl_t, tl], [xr_t, tr], [xr_b, br], [xl_b, bl]], dtype=np.float64)
    return q, np.array([(xl_t + xr_t) / 2, tm]), np.array([(xl_b + xr_b) / 2, bm])


def components(core, count, order):
    n, lab, stats, cent = cv2.connectedComponentsWithStats(core.astype(np.uint8), 8)
    idx = sorted(range(1, n), key=lambda i: -stats[i, cv2.CC_STAT_AREA])[:count]
    if order == "y":
        idx.sort(key=lambda i: cent[i][1])
    elif order == "x":
        idx.sort(key=lambda i: cent[i][0])
    return [(lab == i) for i in idx]


def fill_holes(m):
    # Finger und Schatten im Inneren gehören zur Fläche (für die Form, nicht für die Maske)
    m8 = m.astype(np.uint8) * 255
    h, w = m8.shape
    ff = m8.copy()
    pad = np.zeros((h + 2, w + 2), np.uint8)
    cv2.floodFill(ff, pad, (0, 0), 255)
    return (m8 | cv2.bitwise_not(ff)) > 0


def test_pattern(w, h):
    # Prüfbild: Farbfelder, Raster, «OBEN»-Pfeil, Rand
    img = Image.new("RGB", (w, h), (255, 255, 255))
    a = np.asarray(img).copy()
    yy, xx = np.mgrid[0:h, 0:w]
    a[..., 0] = (40 + 180 * xx / w).astype(np.uint8)
    a[..., 1] = (90 + 120 * yy / h).astype(np.uint8)
    a[..., 2] = 200
    step = max(8, min(w, h) // 8)
    a[(xx % step) < 2] = 255
    a[(yy % step) < 2] = 255
    bw = max(4, min(w, h) // 40)
    a[:bw] = a[-bw:] = (230, 60, 40)
    a[:, :bw] = a[:, -bw:] = (230, 60, 40)
    cv2.circle(a, (bw * 3, bw * 3), bw * 2, (255, 220, 0), -1)  # oben links: gelber Punkt
    cv2.arrowedLine(a, (w // 2, int(h * 0.75)), (w // 2, int(h * 0.25)), (20, 20, 20), max(3, bw), tipLength=0.25)
    return a


def warp_flat(design, quad, shape):
    h, w = design.shape[:2]
    src = np.float32([[0, 0], [w, 0], [w, h], [0, h]])
    M = cv2.getPerspectiveTransform(src, np.float32(quad))
    return cv2.warpPerspective(design, M, (shape[1], shape[0]), flags=cv2.INTER_LINEAR, borderMode=cv2.BORDER_REPLICATE), M


def cyl_points(quad, top_mid, bot_mid, u, arc=0.75):
    # Punkt auf der oberen/unteren Kante bei u (0..1 gleichmässig über die Breite im Bild): Ellipsenbogen (Kreis um den
    # Zylinder von der Seite gesehen) durch die Ecken und die Mitte, wie MockupLibrary.cpp
    tl, tr, br, bl = quad
    m = arc * math.pi / 2
    x = (2 * u - 1) * math.sin(m)
    frac = (math.sqrt(max(0.0, 1 - x * x)) - math.cos(m)) / max(1e-6, 1 - math.cos(m))
    top = tl + (tr - tl) * u + (top_mid - (tl + tr) / 2) * frac
    bot = bl + (br - bl) * u + (bot_mid - (bl + br) / 2) * frac
    return top, bot


def cyl_u(s, arc=1.0):
    # sichtbare Breite der Fläche s (0..1, gleichmässig im Bild) -> Position auf der Abwicklung (Zylinder: arcsin)
    m = arc * math.pi / 2
    return (math.asin(max(-1.0, min(1.0, 2 * s - 1)) * math.sin(m)) + m) / (2 * m)


def warp_cyl(design, quad, top_mid, bot_mid, shape, strips=48, arc=0.75):
    h, w = design.shape[:2]
    out = np.zeros((shape[0], shape[1], 3), np.uint8)
    cover = np.zeros(shape[:2], np.uint8)
    for i in range(strips):
        s0, s1 = i / strips, (i + 1) / strips
        u0, u1 = cyl_u(s0, arc), cyl_u(s1, arc)
        t0, b0 = cyl_points(quad, top_mid, bot_mid, s0, arc)
        t1, b1 = cyl_points(quad, top_mid, bot_mid, s1, arc)
        src = np.float32([[u0 * w, 0], [u1 * w, 0], [u1 * w, h], [u0 * w, h]])
        dst = np.float32([t0, t1, b1, b0])
        M = cv2.getPerspectiveTransform(src, dst)
        part = cv2.warpPerspective(design, M, (shape[1], shape[0]), flags=cv2.INTER_LINEAR, borderMode=cv2.BORDER_REPLICATE)
        poly = np.zeros(shape[:2], np.uint8)
        cv2.fillConvexPoly(poly, np.int32(np.round(dst + np.float32([[-0.5, 0], [0.5, 0], [0.5, 0], [-0.5, 0]]))), 1)
        sel = (poly > 0) & (cover == 0)
        out[sel] = part[sel]
        cover |= poly
    return out


def process(job):
    name = job["name"]
    src = os.path.join(RAW, name + ".png")
    a = np.asarray(Image.open(src).convert("RGB")).astype(np.float64)
    H, W = a.shape[:2]
    k = key_score(a)
    # Grün auch im Schatten (dunkel, aber deutlich grün): relativer Abstand zur Helligkeit
    rel = np.where(a[..., 1] > 28, k / np.maximum(a[..., 1], 1.0), 0.0)
    alpha = np.maximum(soft_mask(k), soft_mask(rel, 0.14, 0.32))
    core = (k > 40) | (rel > 0.3)
    core = cv2.morphologyEx(core.astype(np.uint8), cv2.MORPH_OPEN, np.ones((3, 3), np.uint8)) > 0
    surfaces = job.get("surfaces", [{"aspect": 1.0, "kind": "flat"}])
    comps = components(core, len(surfaces), job.get("order", "x"))
    if len(comps) < len(surfaces):
        print(name, "FEHLER: nur", len(comps), "Flächen")
        return None
    result = []
    keep = np.zeros((H, W), bool)
    for sdef, comp in zip(surfaces, comps):
        region = fill_holes(cv2.dilate(comp.astype(np.uint8), np.ones((3, 3), np.uint8)) > 0)
        keep |= cv2.dilate(region.astype(np.uint8), np.ones((9, 9), np.uint8)) > 0
        kind = sdef.get("kind", "flat")
        entry = {"kind": kind}
        if "quad" in sdef:
            q = np.array(sdef["quad"], dtype=np.float64).reshape(4, 2)
        elif sdef.get("round"):
            # runde Fläche (Aufkleber, Deckel): Ellipse einpassen, das umschriebene Rechteck entlang ihrer Achsen
            cs, _ = cv2.findContours(region.astype(np.uint8), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
            (cx, cy), (ew, eh), ang = cv2.fitEllipse(max(cs, key=cv2.contourArea))
            if ew < eh:  # lange Achse waagrecht legen, damit «oben» oben bleibt
                ew, eh, ang = eh, ew, ang + 90
            while ang > 45:
                ang -= 90
                ew, eh = eh, ew
            while ang < -45:
                ang += 90
                ew, eh = eh, ew
            if min(ew, eh) > 0.9 * max(ew, eh):
                ang = 0.0  # fast ein Kreis (von oben): der Winkel der Ellipse ist Zufall, das Design bleibt gerade
            q = order_quad(cv2.boxPoints(((cx, cy), (ew, eh), ang)))
        elif kind == "cyl":
            q, tm, bm = cyl_from_mask(region)
            entry["topMid"] = [round(float(v), 2) for v in tm]
            entry["bottomMid"] = [round(float(v), 2) for v in bm]
        else:
            q = quad_from_mask(region)
        if "topMid" in sdef:
            entry["topMid"] = sdef["topMid"]
            entry["bottomMid"] = sdef["bottomMid"]
        entry["aspect"] = round(float(sdef["aspect"]) if "aspect" in sdef else quad_aspect(q, W, H), 4)
        if kind == "cyl":
            # Abwicklung: sichtbar ist der Winkel ±arc·90°, die Fläche ist um θ/sin θ breiter als im Bild
            entry["arc"] = sdef.get("arc", 0.75)
            th = entry["arc"] * math.pi / 2
            if "aspect" not in sdef:
                entry["aspect"] = round(entry["aspect"] * th / math.sin(th), 4)
        entry["aspectAuto"] = round(quad_aspect(q, W, H), 4)
        # etwas nach aussen, damit kein Rand der Platzhalterfarbe stehen bleibt (die Maske schneidet)
        c = q.mean(axis=0)
        grow = sdef.get("grow", 1.5)
        q = np.array([p + (p - c) / np.linalg.norm(p - c) * grow for p in q])
        entry["quad"] = [round(float(v), 2) for v in q.reshape(-1)]
        g = a[..., 1][comp & ((k > 50) | (rel > 0.35))]
        gref = float(np.percentile(g, 98)) if g.size else 200.0
        entry["gref"] = round(gref, 1)
        # Lichtfarbe der Umgebung (Ring um die Fläche, ohne Grün) für einen leichten Farbstich
        ring = (cv2.dilate(region.astype(np.uint8), np.ones((41, 41), np.uint8)) > 0) & ~(cv2.dilate(region.astype(np.uint8), np.ones((15, 15), np.uint8)) > 0) & (k < 5)
        rgb = a[ring].mean(axis=0) if ring.sum() > 100 else np.array([128, 128, 128.0])
        tint = rgb / max(1.0, rgb.mean())
        tint = 1 + np.clip(tint - 1, -0.08, 0.08) * 0.5
        entry["tint"] = [round(float(v), 3) for v in tint]
        result.append(entry)
    alpha = alpha * keep
    # Foto: Platzhalter -> Papiergrau mit dem Licht der Fläche; Ränder entgrünen
    out = a.copy()
    g = a[..., 1]
    gref = np.ones((H, W)) * 200.0
    for entry, comp in zip(result, comps):
        region = cv2.dilate(comp.astype(np.uint8), np.ones((15, 15), np.uint8)) > 0
        gref[region] = entry["gref"]
    shade = np.clip(g / gref, 0, 1.08) * PAPER
    grey = np.stack([shade] * 3, axis=-1)
    am = alpha[..., None]
    despill = a.copy()
    lim = np.maximum(a[..., 0], a[..., 2])
    despill[..., 1] = np.where(keep, np.minimum(a[..., 1], lim + 6), a[..., 1])
    out = despill * (1 - am) + grey * am
    out = np.clip(out, 0, 255).astype(np.uint8)
    os.makedirs(OUT, exist_ok=True)
    os.makedirs(CHECK, exist_ok=True)
    Image.fromarray(out).save(os.path.join(OUT, name + ".jpg"), quality=88, optimize=True, progressive=True)
    Image.fromarray(np.clip(alpha * 255 + 0.5, 0, 255).astype(np.uint8), "L").save(os.path.join(OUT, name + "-mask.png"), optimize=True)
    meta = {"name": name, "section": job.get("section", ""), "width": W, "height": H, "surfaces": result}
    json.dump(meta, open(os.path.join(OUT, name + ".json"), "w"), indent=1)
    # Prüfbild einsetzen (wie TANGENTA: Design × Licht, Maske)
    comp_img = out.astype(np.float64)
    for entry, comp in zip(result, comps):
        own = (cv2.dilate(fill_holes(comp).astype(np.uint8), np.ones((25, 25), np.uint8)) > 0)[..., None]
        q = np.array(entry["quad"]).reshape(4, 2)
        asp = entry["aspect"]
        dw = 600 if asp >= 1 else int(600 * asp)
        dh = int(dw / asp)
        design = test_pattern(dw, dh)
        if entry["kind"] == "cyl":
            warped = warp_cyl(design, q, np.array(entry["topMid"]), np.array(entry["bottomMid"]), (H, W), arc=entry.get("arc", 0.75))
        else:
            warped, _ = warp_flat(design, q, (H, W))
        sh = out[..., 1].astype(np.float64) / PAPER
        if entry["kind"] == "screen":
            sh = 0.75 + 0.25 * sh
        lit = warped.astype(np.float64) * sh[..., None] * np.array(entry["tint"])[None, None, :]
        a_s = am * own
        comp_img = comp_img * (1 - a_s) + np.clip(lit, 0, 255) * a_s
    ck = np.clip(comp_img, 0, 255).astype(np.uint8).copy()
    for entry in result:
        q = np.array(entry["quad"]).reshape(4, 2)
        for i, p in enumerate(q):
            cv2.circle(ck, (int(p[0]), int(p[1])), 5, (255, 0, 255), -1)
        if "topMid" in entry:
            for p in (entry["topMid"], entry["bottomMid"]):
                cv2.circle(ck, (int(p[0]), int(p[1])), 5, (0, 255, 255), -1)
    Image.fromarray(ck).save(os.path.join(CHECK, name + ".jpg"), quality=85)
    return meta


def main():
    jobs = json.load(open(sys.argv[1], encoding="utf-8"))
    names = set(sys.argv[2:])
    for job in jobs:
        if names and job["name"] not in names:
            continue
        if not os.path.exists(os.path.join(RAW, job["name"] + ".png")):
            continue
        m = process(job)
        if m:
            print(m["name"], [(s["kind"], s["quad"][:2], s["gref"]) for s in m["surfaces"]])


if __name__ == "__main__":
    main()
