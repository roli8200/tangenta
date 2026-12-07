"""Baut die Benutzerhilfe aus docs/help/<sprache>/*.md (siehe docs/help/README.md).

  python tools/build-help.py

Ergebnis:
  resources/help/<sprache>/<kapitel>.html   Seiten für die eingebaute Hilfe (QTextBrowser, :/help/…)
  resources/help/<sprache>/toc.json         Inhaltsverzeichnis: Kapitel, Abschnitte, Kennungen -> Seite
  resources/help/img/*                      Bilder (gemeinsam für alle Sprachen)
Prüft Verweise zwischen den Kapiteln und doppelte Kennungen; bei Fehlern Abbruch mit Liste.
Braucht Python-Markdown (pip install markdown).
"""
import html
import json
import os
import re
import shutil
import sys

import markdown

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'docs', 'help')
OUT = os.path.join(ROOT, 'resources', 'help')

# QTextBrowser kennt nur einen Teil von CSS: schlicht halten
CSS = """
body { font-size: 10pt; color: #1d1d1d; }
h1 { font-size: 18pt; color: #1f2d3a; margin-top: 4px; margin-bottom: 10px; }
h2 { font-size: 13pt; color: #1f2d3a; margin-top: 18px; margin-bottom: 6px; }
h3 { font-size: 11pt; color: #1f2d3a; margin-top: 12px; margin-bottom: 4px; }
p, li { line-height: 135%; }
code { font-family: Consolas, 'DejaVu Sans Mono', monospace; background-color: #f2f3f5; }
pre { font-family: Consolas, 'DejaVu Sans Mono', monospace; background-color: #f2f3f5; padding: 6px; }
table { border-collapse: collapse; margin-top: 4px; margin-bottom: 8px; }
th { background-color: #e4ecf6; text-align: left; padding: 3px 8px; }
td { padding: 3px 8px; }
blockquote { background-color: #fff6e5; margin: 6px 0px; padding: 4px 10px; }
a { color: #1f5fae; }
"""


def chapters(lang):
    folder = os.path.join(SRC, lang)
    return sorted(f for f in os.listdir(folder) if re.match(r'\d\d-.*\.md$', f))


def convert(text):
    # Bild-Platzhalter und andere Kommentare fallen weg
    text = re.sub(r'<!--.*?-->', '', text, flags=re.S)
    md = markdown.Markdown(extensions=['attr_list', 'tables', 'fenced_code', 'sane_lists', 'toc'],
                           extension_configs={'toc': {'slugify': lambda value, sep: re.sub(r'[^a-z0-9]+', '-', value.lower()).strip('-')}})
    body = md.convert(text)
    return body, md.toc_tokens


def flatten(tokens):
    for t in tokens:
        yield t
        yield from flatten(t.get('children', []))


def build(lang):
    errors = []
    files = chapters(lang)
    pages, ids, toc = {}, {}, []
    for f in files:
        name = f[:-3]
        text = open(os.path.join(SRC, lang, f), encoding='utf-8').read()
        body, tokens = convert(text)
        heads = list(flatten(tokens))
        title = heads[0]['name'] if heads else name
        sections = []
        for h in heads:
            if h['id'] in ids and h['level'] > 1 and not re.match(r'^[a-z0-9-]+$', h['id']):
                continue
            if h['level'] == 2:
                sections.append({'id': h['id'], 'title': html.unescape(h['name'])})
            # Kennungen aus der README (explizit vergeben) müssen eindeutig sein
            if h['id'] in ids and ids[h['id']] != name and '{#' + h['id'] + '}' in text:
                errors.append(f'{lang}/{f}: Kennung {h["id"]} doppelt (auch in {ids[h["id"]]})')
            ids.setdefault(h['id'], name)
        pages[name] = body
        toc.append({'file': name + '.html', 'title': html.unescape(title), 'sections': sections})
    # Verweise prüfen und auf .html umschreiben
    for name, body in list(pages.items()):
        def link(m):
            target, anchor = m.group(1), m.group(2) or ''
            if target and not os.path.exists(os.path.join(SRC, lang, target)):
                errors.append(f'{lang}/{name}.md: Verweis auf fehlendes Kapitel {target}')
            page = target[:-3] if target else name
            if anchor and ids.get(anchor[1:]) != page:
                errors.append(f'{lang}/{name}.md: Kennung {anchor} nicht in {page}')
            return 'href="%s%s"' % (page + '.html' if target else '', anchor)
        body = re.sub(r'href="([0-9][0-9]-[a-z0-9-]+\.md)?(#[a-z0-9-]+)?"', link, body)
        # QTextBrowser springt zu <a name>, nicht zu id-Attributen
        body = re.sub(r'<(h[1-6]) id="([^"]+)">', r'<\1 id="\2"><a name="\2"></a>', body)
        # Bilder je Sprache (img/<sprache>/), im Hilfefenster höchstens 760 Punkte breit
        def image(m):
            name = m.group(1)
            folder = lang
            path = os.path.join(SRC, 'img', folder, name)
            if not os.path.exists(path) and lang not in ('de', 'en'):
                # fr, it, es, pt, zh: noch keine eigenen Bildschirmfotos, die englischen zeigen (ROKA 06.12.)
                folder = 'en'
                path = os.path.join(SRC, 'img', folder, name)
            if not os.path.exists(path):
                errors.append(f'{lang}/{name}: Bild fehlt')
                return m.group(0)
            from PIL import Image
            width = min(Image.open(path).width, 760)
            return 'src="../img/%s/%s" width="%d"' % (folder, name, width)
        body = re.sub(r'src="img/([^"]+)"', image, body)
        pages[name] = body
    return pages, toc, ids, errors


def main():
    langs = sorted(d for d in os.listdir(SRC) if os.path.isdir(os.path.join(SRC, d)) and d != 'img')
    all_errors = []
    for lang in langs:
        pages, toc, ids, errors = build(lang)
        all_errors += errors
        target = os.path.join(OUT, lang)
        shutil.rmtree(target, ignore_errors=True)
        os.makedirs(target)
        for name, body in pages.items():
            title = next(c['title'] for c in toc if c['file'] == name + '.html')
            page = ('<!DOCTYPE html>\n<html><head><meta charset="utf-8"><title>%s</title><style>%s</style></head>\n'
                    '<body>\n%s\n</body></html>\n') % (html.escape(title), CSS, body)
            open(os.path.join(target, name + '.html'), 'w', encoding='utf-8').write(page)
        json.dump({'chapters': toc, 'anchors': ids}, open(os.path.join(target, 'toc.json'), 'w', encoding='utf-8'),
                  ensure_ascii=False, indent=1)
        print(lang, len(pages), 'Kapitel', len(ids), 'Kennungen')
    img = os.path.join(SRC, 'img')
    if os.path.isdir(img):
        shutil.rmtree(os.path.join(OUT, 'img'), ignore_errors=True)
        shutil.copytree(img, os.path.join(OUT, 'img'))
    if all_errors:
        print('\n'.join(all_errors))
        sys.exit(1)


if __name__ == '__main__':
    main()
