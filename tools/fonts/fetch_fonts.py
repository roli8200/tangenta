#!/usr/bin/env python3
"""Mitgelieferte Schriften für das Setup laden (ROKA 03.12.2026).

Liest packaging/fonts/fonts-approved.json, lädt jede Familie (Google Fonts über die CSS-Schnittstelle als statische
TTF-Schnitte, die übrigen aus ihren Quellen auf GitHub/GitLab/CTAN), legt je Familie die Lizenzdatei dazu, prüft
Umlaute, ß, €, «» und schreibt build/fonts-cache/fonts-index.json (Datei, Familie, voller Name, Schnitt) für das
Setup (tools/package-windows.ps1 registriert damit nur Schriften, die auf dem Zielrechner fehlen).

    python tools/fonts/fetch_fonts.py            # alles laden (bereits Geladenes bleibt)
    python tools/fonts/fetch_fonts.py --check    # nur prüfen und Index neu schreiben
"""
import io
import json
import os
import re
import sys
import tarfile
import urllib.parse
import urllib.request
import zipfile

from fontTools.ttLib import TTFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
APPROVED = os.path.join(ROOT, 'packaging', 'fonts', 'fonts-approved.json')
CACHE = os.path.join(ROOT, 'build', 'fonts-cache')
UA = {'User-Agent': 'Python-urllib/3 (TANGENTA font fetch)'}  # einfache Kennung: Google liefert TTF
NEEDED = 'ÄÖÜäöüß€«»'
# Schnitte: ROKA «Barlow alle», DINish alle; sonst die üblichen Stärken und zwei Kursive
ALL_STYLES = {'Barlow', 'Barlow Semi Condensed', 'Barlow Condensed'}
WEIGHTS = ['300', '400', '500', '600', '700', '800', '900']
ITALICS = ['400i', '700i']

sys.stdout.reconfigure(encoding='utf-8')


def http(url, binary=True):
    # GitHub-API: Antworten zwischenspeichern (ohne Anmeldung nur 60 Abfragen je Stunde), GITHUB_TOKEN wenn gesetzt
    if url.startswith('https://api.github.com/'):
        import hashlib
        cache = os.path.join(CACHE, '_api', hashlib.sha1(url.encode()).hexdigest() + '.json')
        if os.path.exists(cache):
            data = open(cache, 'rb').read()
            return data if binary else data.decode('utf-8', 'replace')
        headers = dict(UA)
        if os.environ.get('GITHUB_TOKEN'):
            headers['Authorization'] = 'Bearer ' + os.environ['GITHUB_TOKEN']
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=120) as r:
            data = r.read()
        os.makedirs(os.path.dirname(cache), exist_ok=True)
        open(cache, 'wb').write(data)
        return data if binary else data.decode('utf-8', 'replace')
    req = urllib.request.Request(url, headers=UA)
    with urllib.request.urlopen(req, timeout=120) as r:
        data = r.read()
    return data if binary else data.decode('utf-8', 'replace')


def safe(name):
    return re.sub(r'[^A-Za-z0-9]+', '', name)


# ---------------------------------------------------------------- Google Fonts
_meta = None


def google_meta():
    global _meta
    if _meta is None:
        text = http('https://fonts.google.com/metadata/fonts', binary=False)
        _meta = {f['family']: f for f in json.loads(text[text.index('{'):])['familyMetadataList']}
    return _meta


def google_license(family):
    slug = re.sub(r'[^a-z0-9]', '', family.lower())
    for folder, name in (('ofl', 'OFL.txt'), ('apache', 'LICENSE.txt'), ('ufl', 'UFL.txt')):
        try:
            return name, http(f'https://raw.githubusercontent.com/google/fonts/main/{folder}/{slug}/{name}', binary=False)
        except Exception:
            continue
    return None, None


def fetch_google(family, target):
    styles = list(google_meta()[family].get('fonts', {}).keys())
    if family not in ALL_STYLES:
        styles = [s for s in styles if s in WEIGHTS or s in ITALICS] or styles[:1]
    italic = any(s.endswith('i') for s in styles)
    specs = sorted(((1 if s.endswith('i') else 0), int(s.rstrip('i'))) for s in styles)
    if italic:
        axis = 'ital,wght@' + ';'.join(f'{i},{w}' for i, w in specs)
    else:
        axis = 'wght@' + ';'.join(str(w) for _, w in specs)
    css = http('https://fonts.googleapis.com/css2?family=' + urllib.parse.quote_plus(family) + ':' + axis, binary=False)
    blocks = re.findall(r'font-style:\s*(\w+);\s*font-weight:\s*(\d+);.*?url\((https://[^)]+)\)', css, re.S)
    if not blocks:  # Familie ohne Achsen
        css = http('https://fonts.googleapis.com/css2?family=' + urllib.parse.quote_plus(family), binary=False)
        blocks = re.findall(r'font-style:\s*(\w+);\s*font-weight:\s*(\d+);.*?url\((https://[^)]+)\)', css, re.S)
    files = []
    for style, weight, url in blocks:
        name = f'{safe(family)}-{weight}{"Italic" if style == "italic" else ""}.ttf'
        path = os.path.join(target, name)
        if not os.path.exists(path):
            open(path, 'wb').write(http(url))
        files.append(path)
    lic_name, lic = google_license(family)
    if lic:
        open(os.path.join(target, lic_name), 'w', encoding='utf-8').write(lic)
    return files


# ---------------------------------------------------------------- andere Quellen
def github_release_asset(repo, pattern):
    rel = json.loads(http(f'https://api.github.com/repos/{repo}/releases/latest', binary=False))
    for a in rel['assets']:
        if re.search(pattern, a['name']):
            return a['browser_download_url']
    # manche Projekte (Liberation) verlinken das Paket nur im Release-Text
    for url in re.findall(r'\((https://github\.com/[^)\s]+)\)', rel.get('body') or ''):
        if re.search(pattern, url.rsplit('/', 1)[-1]):
            return url
    raise RuntimeError(f'{repo}: kein Release-Paket «{pattern}»')


def github_tree(repo, pattern, branch=None):
    info = json.loads(http(f'https://api.github.com/repos/{repo}', binary=False))
    branch = branch or info['default_branch']
    tree = json.loads(http(f'https://api.github.com/repos/{repo}/git/trees/{branch}?recursive=1', binary=False))
    return [f'https://raw.githubusercontent.com/{repo}/{branch}/{urllib.parse.quote(t["path"])}' for t in tree['tree']
            if t['type'] == 'blob' and re.search(pattern, t['path'])]


def gitlab_tree(project, pattern):
    pid = urllib.parse.quote(project, safe='')
    out, page = [], 1
    while True:
        items = json.loads(http(f'https://gitlab.com/api/v4/projects/{pid}/repository/tree?recursive=true&per_page=100&page={page}',
                                binary=False))
        if not items:
            break
        out += [f'https://gitlab.com/{project}/-/raw/HEAD/{urllib.parse.quote(i["path"])}' for i in items
                if i['type'] == 'blob' and re.search(pattern, i['path'])]
        page += 1
    return out


def from_archive(url, pattern, target):
    data = http(url)
    files = []
    if url.endswith(('.tar.gz', '.tgz')):
        with tarfile.open(fileobj=io.BytesIO(data)) as t:
            for m in t.getmembers():
                if m.isfile() and re.search(pattern, m.name):
                    path = os.path.join(target, os.path.basename(m.name))
                    open(path, 'wb').write(t.extractfile(m).read())
                    files.append(path)
    else:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            for n in z.namelist():
                if not n.endswith('/') and re.search(pattern, n):
                    path = os.path.join(target, os.path.basename(n))
                    open(path, 'wb').write(z.read(n))
                    files.append(path)
    return files


def from_urls(urls, target):
    files = []
    for url in urls:
        path = os.path.join(target, urllib.parse.unquote(url.rsplit('/', 1)[1]))
        if not os.path.exists(path):
            data = http(url)  # erst laden, dann schreiben: kein leerer Rest bei Fehlern
            open(path, 'wb').write(data)
        files.append(path)
    return files


FACES = r'(Regular|Bold|Italic|BoldItalic|Bold-Italic)\.(ttf|otf)$'
OTHER = {
    'Libertinus Serif': lambda t: from_archive(github_release_asset('alerque/libertinus', r'\.zip$'), r'static/OTF/LibertinusSerif-' + FACES, t)
                                  + from_archive(github_release_asset('alerque/libertinus', r'\.zip$'), r'OFL\.txt$', t),
    'TeX Gyre Pagella': lambda t: from_urls([f'https://mirrors.ctan.org/fonts/tex-gyre/opentype/texgyrepagella-{s}.otf'
                                             for s in ('regular', 'bold', 'italic', 'bolditalic')]
                                            + ['https://mirrors.ctan.org/fonts/tex-gyre/doc/GUST-FONT-LICENSE.txt'], t),
    'TeX Gyre Heros': lambda t: from_urls([f'https://mirrors.ctan.org/fonts/tex-gyre/opentype/texgyreheros-{s}.otf'
                                           for s in ('regular', 'bold', 'italic', 'bolditalic')]
                                          + ['https://mirrors.ctan.org/fonts/tex-gyre/doc/GUST-FONT-LICENSE.txt'], t),
    'Liberation Serif': lambda t: from_archive(github_release_asset('liberationfonts/liberation-fonts', r'ttf.*\.tar\.gz$'), r'LiberationSerif-.*\.ttf$|LICENSE$', t),
    'Liberation Sans': lambda t: from_archive(github_release_asset('liberationfonts/liberation-fonts', r'ttf.*\.tar\.gz$'), r'LiberationSans-.*\.ttf$|LICENSE$', t),
    'Liberation Mono': lambda t: from_archive(github_release_asset('liberationfonts/liberation-fonts', r'ttf.*\.tar\.gz$'), r'LiberationMono-.*\.ttf$|LICENSE$', t),
    'DejaVu Sans': lambda t: from_archive(github_release_asset('dejavu-fonts/dejavu-fonts', r'dejavu-fonts-ttf-.*\.zip$'),
                                          r'ttf/DejaVuSans(-Bold|-Oblique|-BoldOblique)?\.ttf$|LICENSE$', t),
    'Carlito': lambda t: from_urls(github_tree('googlefonts/carlito', r'fonts/ttf/Carlito-' + FACES) + github_tree('googlefonts/carlito', r'^OFL\.txt$'), t),
    'Ostrich Sans': lambda t: from_urls(github_tree('theleagueof/ostrich-sans', r'\.(otf|ttf)$|OFL.*\.(txt|md)$'), t),
    'Avara': lambda t: from_urls(gitlab_tree('velvetyne/avara', r'fonts?/.*\.(otf|ttf)$|LICEN[CS]E|OFL'), t),
    'Terminal Grotesque': lambda t: from_urls(gitlab_tree('velvetyne/terminal-grotesque', r'\.(otf|ttf)$|LICEN[CS]E|OFL'), t),
    'Le Murmure': lambda t: from_urls(gitlab_tree('velvetyne/murmure', r'\.(otf|ttf)$|LICEN[CS]E|OFL'), t),
    'Basteleur': lambda t: from_urls(gitlab_tree('velvetyne/basteleur', r'\.(otf|ttf)$|LICEN[CS]E|OFL'), t),
    'Cascadia Code': lambda t: from_archive(github_release_asset('microsoft/cascadia-code', r'\.zip$'),
                                            r'ttf/static/CascadiaCode-(Regular|Bold|Italic|BoldItalic)\.ttf$|LICENSE', t),
    'Iosevka': lambda t: from_archive(github_release_asset('be5invis/Iosevka', r'^PkgTTF-Iosevka-[\d.]+\.zip$'),
                                      r'Iosevka-(Regular|Bold|Italic|BoldItalic)\.ttf$', t)
                         + from_urls(['https://raw.githubusercontent.com/be5invis/Iosevka/main/LICENSE.md'], t),
    'Hack': lambda t: from_archive(github_release_asset('source-foundry/Hack', r'ttf\.zip$'), r'\.ttf$', t)
                      + from_urls(['https://raw.githubusercontent.com/source-foundry/Hack/master/LICENSE.md'], t),
    'osifont': lambda t: from_urls(github_tree('hikikomori82/osifont', r'^osifont-lgpl3fe\.ttf$|^LICENSE'), t),
    'DINish': lambda t: from_urls(github_tree('playbeing/dinish', r'fonts/ttf/DINish/.*\.ttf$|^OFL\.txt$'), t),
    'DINish Condensed': lambda t: from_urls(github_tree('playbeing/dinish', r'fonts/ttf/DINishCondensed/.*\.ttf$|^OFL\.txt$'), t),
    'DINish Expanded': lambda t: from_urls(github_tree('playbeing/dinish', r'fonts/ttf/DINishExpanded/.*\.ttf$|^OFL\.txt$'), t),
}


def manual(family):
    """Von Hand geladene Schriften (Seiten nur im Browser): packaging/fonts/manuell/<Familie ohne Leerzeichen>/"""
    def fetch(target):
        import shutil
        src = os.path.join(ROOT, 'packaging', 'fonts', 'manuell', safe(family))
        files = []
        for n in os.listdir(src):
            if re.search(r'\.(ttf|otf)$|OFL|LICEN', n, re.I):
                shutil.copy(os.path.join(src, n), os.path.join(target, n))
                files.append(os.path.join(target, n))
        return files
    return fetch


def strato_web(target):
    page = http('https://fontlibrary.org/en/font/strato', binary=False)
    m = re.search(r'href="(/assets/downloads/strato/[^"]+\.zip)"', page)
    if not m:
        raise RuntimeError('Strato: kein Download-Link auf fontlibrary.org')
    return from_archive('https://fontlibrary.org' + m.group(1), r'\.(ttf|otf)$|OFL|LICEN', target)


OTHER['Strato'] = manual('Strato')


# ---------------------------------------------------------------- Prüfung und Index
def describe(path):
    f = TTFont(path, lazy=True)
    names = {r.nameID: r.toUnicode() for r in f['name'].names if r.platformID == 3}
    cmap = f.getBestCmap() or {}
    missing = ''.join(c for c in NEEDED if ord(c) not in cmap)
    return {'family': names.get(16) or names.get(1, ''), 'style': names.get(17) or names.get(2, ''),
            'fullname': names.get(4, ''), 'missing': missing,
            'kind': 'OpenType' if 'CFF ' in f or 'CFF2' in f else 'TrueType'}


def main():
    check_only = '--check' in sys.argv
    approved = json.load(open(APPROVED, encoding='utf-8'))
    os.makedirs(CACHE, exist_ok=True)
    index, problems = [], []
    for entry in approved:
        family = entry['family']
        target = os.path.join(CACHE, safe(family))
        os.makedirs(target, exist_ok=True)
        try:
            if not check_only and not any(n.lower().endswith(('.ttf', '.otf')) for n in os.listdir(target)):
                if family in google_meta():
                    fetch_google(family, target)
                elif family in OTHER:
                    OTHER[family](target)
                else:
                    raise RuntimeError('keine Quelle bekannt')
        except Exception as e:  # weiter mit den übrigen, am Ende melden
            problems.append(f'{family}: {e}')
        fonts = sorted(n for n in os.listdir(target) if n.lower().endswith(('.ttf', '.otf')))
        if fonts and not check_only and family in google_meta() and not any(
                re.search(r'(OFL|LICEN[CS]E|UFL)', n, re.I) for n in os.listdir(target)):
            lic_name, text = google_license(family)
            if text:
                open(os.path.join(target, lic_name), 'w', encoding='utf-8').write(text)
        lic = [n for n in os.listdir(target) if re.search(r'(OFL|LICEN[CS]E|UFL|GUST)', n, re.I)]
        if not fonts:
            problems.append(f'{family}: keine Schriftdatei')
            continue
        if not lic:
            problems.append(f'{family}: Lizenzdatei fehlt')
        seen = set()  # derselbe Schnitt als TTF und OTF (Velvetyne): nur einmal, TTF bevorzugt
        for n in sorted(fonts, key=lambda n: (not n.lower().endswith('.ttf'), n)):
            try:
                d = describe(os.path.join(target, n))
            except Exception as e:
                problems.append(f'{family}: {n} ist keine gültige Schrift ({e})')
                continue
            if d['fullname'] in seen:
                continue
            seen.add(d['fullname'])
            d.update({'file': f'{safe(family)}/{n}', 'license': entry['license'], 'category': entry['category']})
            index.append(d)
            if d['missing']:
                problems.append(f'{family} {d["style"]}: fehlt {d["missing"]}')
        print(f'{family:32} {len(fonts):3} Schnitte  Lizenz: {", ".join(lic) or "-"}')
    json.dump(index, open(os.path.join(CACHE, 'fonts-index.json'), 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
    size = sum(os.path.getsize(os.path.join(CACHE, i['file'])) for i in index)
    print(f'\n{len(index)} Schriftdateien, {size / 1e6:.0f} MB')
    if problems:
        print('\nProbleme:')
        for p in problems:
            print('  -', p)


if __name__ == '__main__':
    main()
