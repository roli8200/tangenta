"""Mockup-Fotos mit der OpenAI-Bild-API erzeugen (TANGENTA, Mockups). Ablauf: make_jobs.py -> gen.py -> process.py
(Prüfbilder in check/ ansehen) -> make_pack.py <arbeitsordner> resources/mockups/mockups.tgm.
Schluessel nur aus der Umgebung (OPENAI_API_KEY), nie ausgeben.
Aufruf: py gen.py jobs.json [name ...]   -> raw/<name>.png, raw/<name>.json (Modell, Prompt, Verbrauch)
jobs.json: [{"name": ..., "size": "landscape|portrait|square", "prompt": ...}, ...]
Vorhandene Bilder werden uebersprungen. Parallel 3."""
import base64
import concurrent.futures as cf
import json
import os
import sys
import threading
import time
import urllib.error
import urllib.request

HERE = os.environ.get("MOCKUP_WORK") or os.path.dirname(os.path.abspath(__file__))  # Arbeitsordner (Fotos, Zwischenstände)
RAW = os.path.join(HERE, "raw")
SIZES = {"landscape": "1536x1024", "portrait": "1024x1536", "square": "1024x1024"}
STYLE = ("Photorealistic professional product mockup photograph, high-end stock photo look, natural soft daylight, "
         "realistic shadows, shallow depth of field, clean modern styling, muted natural colours. "
         "No text, no letters, no logos, no brand names, no watermark anywhere in the image. ")
PLACEHOLDER = ("The printable/display area described is a completely blank chroma-key green (#00C853) matte surface with "
               "nothing printed on it. It is lit exactly like the rest of the scene: a gentle natural brightness gradient "
               "across it, slightly darker where it turns away from the light, soft shadows of nearby objects or fingers "
               "falling onto it, so the green varies naturally in brightness. Its corners and edges are clearly visible and "
               "sharp. Nothing else in the image is green, no green reflections on other objects. ")


# Kostengrenze (USD) für diesen Lauf: MOCKUP_BUDGET_USD; geschätzt mit den Preisen von gpt-image-1 (Bild-Ausgabe 40 $/M Tokens,
# Text-Eingabe 5 $/M); vor jedem Bild wird geprüft, ob noch ein Bild (höchstens 0.30 $) Platz hat
BUDGET = float(os.environ.get("MOCKUP_BUDGET_USD", "0") or 0)
SPENT = [0.0]
LOCK = threading.Lock()


def cost(usage):
    usage = usage or {}
    return usage.get("output_tokens", 0) * 40e-6 + usage.get("input_tokens", 0) * 5e-6


def generate(job):
    out = os.path.join(RAW, job["name"] + ".png")
    if os.path.exists(out):
        return job["name"], "vorhanden", None
    with LOCK:
        if BUDGET and SPENT[0] + 0.30 > BUDGET:
            return job["name"], "Budget erreicht (%.2f USD)" % SPENT[0], None
        SPENT[0] += 0.30  # vorgemerkt, nach dem Bild durch die echten Kosten ersetzt
    prompt = STYLE + job["prompt"].strip() + " " + PLACEHOLDER + job.get("extra", "")
    body = {"model": job.get("model", "gpt-image-2"), "prompt": prompt, "size": SIZES[job["size"]],
            "quality": job.get("quality", "high"), "n": 1}
    key = os.environ.get("OPENAI_API_KEY", "").strip()
    if not key:
        return job["name"], "kein Schluessel", None
    for attempt in range(3):
        req = urllib.request.Request("https://api.openai.com/v1/images/generations", data=json.dumps(body).encode(),
                                     headers={"Authorization": "Bearer " + key, "Content-Type": "application/json"})
        try:
            t = time.time()
            with urllib.request.urlopen(req, timeout=600) as r:
                data = json.load(r)
            with open(out, "wb") as f:
                f.write(base64.b64decode(data["data"][0]["b64_json"]))
            with open(out[:-4] + ".json", "w", encoding="utf-8") as f:
                json.dump({"model": body["model"], "size": body["size"], "quality": body["quality"], "prompt": prompt,
                           "usage": data.get("usage"), "seconds": round(time.time() - t)}, f, indent=1)
            with LOCK:
                SPENT[0] += cost(data.get("usage")) - 0.30
            return job["name"], "ok", data.get("usage")
        except urllib.error.HTTPError as e:
            msg = e.read()[:300].decode(errors="replace")
            if e.code in (429, 500, 502, 503) and attempt < 2:
                time.sleep(20)
                continue
            return job["name"], "Fehler %d %s" % (e.code, msg), None
        except Exception as e:  # Zeitlimit, Netz
            if attempt < 2:
                time.sleep(10)
                continue
            return job["name"], "Fehler " + type(e).__name__, None
    return job["name"], "Fehler", None


def main():
    os.makedirs(RAW, exist_ok=True)
    jobs = json.load(open(sys.argv[1], encoding="utf-8"))
    names = set(sys.argv[2:])
    if names:
        jobs = [j for j in jobs if j["name"] in names]
    with cf.ThreadPoolExecutor(max_workers=3) as ex:
        for name, status, usage in ex.map(generate, jobs):
            print(name, status, json.dumps(usage) if usage else "", flush=True)
    print("Kosten dieses Laufs (geschätzt): %.2f USD" % max(0.0, SPENT[0]), flush=True)


if __name__ == "__main__":
    main()
