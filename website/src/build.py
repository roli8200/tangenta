#!/usr/bin/env python3
"""Erzeugt die statische Webseite tangenta.ch in vier Sprachen.

    python website/src/build.py

Vorlage hier, Texte je Sprache in i18n/<sprache>.py. Deutsch liegt im Wurzelordner, die anderen
Sprachen in en/, fr/ und it/. Alle Sprachen haben dieselben Seiten mit denselben Dateinamen, damit
der Sprachwechsel immer auf die gleiche Seite führt.
"""
import hashlib
import html
import importlib.util
import json
import os
import re
from html.parser import HTMLParser
from urllib.parse import urljoin

from tutorials import VIDEOS

HERE = os.path.dirname(os.path.abspath(__file__))
SITE = os.path.dirname(HERE)
LANGS = ['de', 'en', 'fr', 'it']
PAGES = ['index', 'features', 'tutorials', 'ai', 'download', 'privacy', 'feedback']
DOMAIN = 'https://tangenta.ch'
GITHUB = 'https://github.com/roli8200/tangenta'
RELEASES = GITHUB + '/releases/latest'
# Direkte Links auf die Dateien der aktuellen Version (GitHub ersetzt ~ im Namen durch ., asset() ebenso;
# angezeigt werden die Namen, wie man sie herunterlädt)
ASSETS = GITHUB + '/releases/download/v{}/'
VERSION = '0.94'
DEBS = ['debian12', 'debian13', 'ubuntu24.04', 'ubuntu26.04']
DEB_NAMES = {'debian12': 'Debian 12', 'debian13': 'Debian 13', 'ubuntu24.04': 'Ubuntu 24.04', 'ubuntu26.04': 'Ubuntu 26.04'}
RPMS = ['fc43', 'el9', 'el10', 'suse.tw', 'suse.lp160']
RPM_NAMES = {'fc43': 'Fedora 43', 'el9': 'AlmaLinux / Rocky / RHEL 9', 'el10': 'AlmaLinux / Rocky / RHEL 10',
             'suse.tw': 'openSUSE Tumbleweed', 'suse.lp160': 'openSUSE Leap 16'}
# Zusatzpakete für alle Linux-Systeme (Vorlagen, Schriften, KI-Modelle), Reihenfolge wie die Texte 'extras'
EXTRAS = ['templates', 'fonts', 'models']
PUBLISHER = {'@type': 'Organization', 'name': 'Roland Käser (InterSoft Networks)', 'url': 'https://intersoft-networks.ch'}
# Vorschaubild je Seite (Open Graph, Twitter, JSON-LD)
OG_IMAGE = {'index': '01-hauptfenster.png', 'features': '06-andockfenster.png', 'tutorials': '01-hauptfenster.png',
            'ai': '02-ki-assistent.png', 'download': '01-hauptfenster.png', 'privacy': '01-hauptfenster.png',
            'feedback': '01-hauptfenster.png'}
# Code signing policy (Bedingung der SignPath Foundation: Begriff auf Start- und Downloadseite, beide Namen verlinkt,
# Rollen, Datenschutz). Platzhalter in den Texten: {signpath}, {roka}, {privacy}, {download}
SIGNPATH_IO = '<a href="https://about.signpath.io">SignPath.io</a>'
SIGNPATH_ORG = '<a href="https://signpath.org">SignPath Foundation</a>'
# Der Satz steht in allen Sprachen im englischen Wortlaut der SignPath-Bedingungen
SIGNPATH_SENTENCE = f'Free code signing provided by {SIGNPATH_IO}, certificate by {SIGNPATH_ORG}.'
DEVELOPER = '<a href="https://github.com/roli8200">Roland Käser</a>'
# Datenschutzerklärungen der Dienste, die TANGENTA auf Wunsch anspricht (Seite privacy)
PRIVACY_LINKS = [
    ('GitHub', 'https://docs.github.com/en/site-policy/privacy-policies/github-general-privacy-statement'),
    ('Hugging Face', 'https://huggingface.co/privacy'),
    ('Anthropic (Claude)', 'https://www.anthropic.com/legal/privacy'),
    ('OpenAI', 'https://openai.com/policies/privacy-policy/'),
    ('Google (Gemini, YouTube)', 'https://policies.google.com/privacy'),
    ('DeepSeek', 'https://cdn.deepseek.com/policies/en-US/deepseek-privacy-policy.html'),
    ('Brave Search', 'https://search.brave.com/help/privacy-policy'),
    ('Wikimedia Commons', 'https://foundation.wikimedia.org/wiki/Policy:Privacy_policy'),
    ('Openverse', 'https://openverse.org/privacy'),
    ('Icons8', 'https://icons8.com/privacy-policy'),
    ('Pixabay', 'https://pixabay.com/service/privacy/'),
    ('Unsplash', 'https://unsplash.com/privacy'),
    ('Pexels', 'https://www.pexels.com/privacy-policy/'),
    ('Adobe Stock', 'https://www.adobe.com/privacy/policy.html'),
    ('Getty Images, iStock', 'https://www.gettyimages.com/company/privacy-policy'),
    ('Magnific, Flaticon', 'https://www.magnific.com/legal/privacy'),
    ('ambientCG', 'https://docs.ambientcg.com/legal/'),
    ('Poly Haven', 'https://polyhaven.com/privacy'),
]
# Stand der Gestaltung im Link: Browser halten styles.css 7 Tage, eine Änderung soll sofort gelten
CSS_VERSION = hashlib.sha256(open(os.path.join(SITE, 'styles.css'), 'rb').read()).hexdigest()[:10]
# Ebenso das Skript des Feedback-Formulars (eigenes Skript, auch als Worker für den Arbeitsnachweis)
FEEDBACK_JS_VERSION = hashlib.sha256(open(os.path.join(SITE, 'feedback.js'), 'rb').read()).hexdigest()[:10]
FEEDBACK_KINDS = ['bug', 'wish', 'praise', 'question']  # wie feedback.php und Hilfe › Feedback senden im Programm
SYSTEMS = ('Windows 10, Windows 11, macOS 13 or later, Debian 12, Debian 13, Ubuntu 24.04, Ubuntu 26.04, Fedora 43, '
           'AlmaLinux, Rocky Linux and RHEL 9 and 10, openSUSE Tumbleweed, openSUSE Leap 16')
# Tutorials: Rubriken in dieser Reihenfolge; Videos und Vorschaubilder erzeugt web_tutorials.py (YouTube-Werkzeuge)
CHANNEL = 'https://www.youtube.com/channel/UCaCO4A6aae508OXRuN7OF1g'
CATEGORIES = ['basics', 'program', 'logos', 'patterns', 'lettering', 'photos', 'flyers']
HOME_VIDEOS = ['33', '39', '40', '10']
INTRO_VIDEO = '02'  # Player oben auf der Startseite
EMBEDDED = {'31'}  # auf der Tutorials-Seite direkt abspielbar eingebettet


def load(lang):
    spec = importlib.util.spec_from_file_location(lang, os.path.join(HERE, 'i18n', lang + '.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.T


def prefix(lang):
    return '' if lang == 'de' else '../'


# Benutzerhilfe: docs/help/<sprache>/*.md, deutsch unter /hilfe/, sonst /<sprache>/help/ (fehlt eine
# Sprache, zeigt der Link die englische Hilfe). Nur die Sprachen der Webseite, die Hilfe hat noch mehr.
HELP_SRC = os.path.join(os.path.dirname(SITE), 'docs', 'help')
HELP_LANGS = [l for l in LANGS if os.path.isdir(os.path.join(HELP_SRC, l))]


def help_lang(lang):
    return lang if lang in HELP_LANGS else ('en' if 'en' in HELP_LANGS else 'de')


def help_dir(lang):
    return 'hilfe' if lang == 'de' else lang + '/help'


def help_rel(lang, chapter='00-index'):
    """Relativer Link von einer Seite in lang auf ein Hilfe-Kapitel."""
    return prefix(lang) + help_dir(help_lang(lang)) + '/' + chapter + '.html'


# Dateiname je Sprache, wo er vom Seitennamen abweicht (deutsche Datenschutzseite, wie /hilfe/ bei der Hilfe)
FILE_NAMES = {('de', 'privacy'): 'datenschutz'}


def file_name(lang, page):
    return FILE_NAMES.get((lang, page), page)


def page_url(lang, page):
    folder = '' if lang == 'de' else lang + '/'
    return DOMAIN + '/' + folder + ('' if page == 'index' else file_name(lang, page) + '.html')


def rel(lang, target_lang, page):
    """Relativer Link von einer Seite in lang auf page in target_lang."""
    up = prefix(lang)
    folder = '' if target_lang == 'de' else target_lang + '/'
    return up + folder + file_name(target_lang, page) + '.html'


def esc(s):
    return html.escape(s, quote=True)


def links(lang, s):
    """Setzt die Links der Code signing policy in Texte ein."""
    sentence = SIGNPATH_SENTENCE if lang == 'en' else f'<span lang="en">{SIGNPATH_SENTENCE}</span>'
    for key, value in (('{signpath}', sentence), ('{roka}', DEVELOPER),
                       ('{privacy}', rel(lang, lang, 'privacy')), ('{download}', rel(lang, lang, 'download')),
                       ('{feedback}', rel(lang, lang, 'feedback'))):
        s = s.replace(key, value)
    return s


def md_url(lang, page):
    """Markdown-Fassung einer Seite (llmstxt.org: gleiche Adresse mit angehängtem .md)."""
    folder = '' if lang == 'de' else lang + '/'
    return DOMAIN + '/' + folder + file_name(lang, page) + '.html.md'


def json_ld(t, lang, page, title, description):
    """Strukturierte Daten: Herausgeber, Webseite und auf Start- und Downloadseite das Programm."""
    image = f'{DOMAIN}/img/{OG_IMAGE[page]}'
    graph = [
        dict(PUBLISHER, **{'@id': PUBLISHER['url'] + '/#organization', 'logo': f'{DOMAIN}/img/tangenta-256.png'}),
        {'@type': 'WebPage', '@id': page_url(lang, page) + '#webpage', 'url': page_url(lang, page), 'name': title,
         'description': description, 'inLanguage': lang, 'primaryImageOfPage': image,
         'isPartOf': {'@type': 'WebSite', '@id': DOMAIN + '/#website', 'url': DOMAIN + '/', 'name': 'TANGENTA',
                      'publisher': {'@id': PUBLISHER['url'] + '/#organization'}}},
    ]
    if page in ('index', 'download'):
        graph.append({
            '@type': 'SoftwareApplication', '@id': DOMAIN + '/#software', 'name': 'TANGENTA',
            'description': t['meta']['index'][1], 'applicationCategory': 'DesignApplication',
            'applicationSubCategory': 'Vector graphics editor',
            'operatingSystem': SYSTEMS,
            'softwareVersion': VERSION, 'license': 'https://www.gnu.org/licenses/gpl-3.0.html',
            'isAccessibleForFree': True, 'downloadUrl': GITHUB + f'/releases/tag/v{VERSION}', 'codeRepository': GITHUB,
            'screenshot': [f'{DOMAIN}/img/{n}' for n in ('01-hauptfenster.png', '02-ki-assistent.png', '03-supertrace.png')],
            'image': f'{DOMAIN}/img/tangenta-256.png', 'inLanguage': LANGS, 'url': page_url(lang, 'index'),
            'offers': {'@type': 'Offer', 'price': '0', 'priceCurrency': 'CHF'},
            'publisher': {'@id': PUBLISHER['url'] + '/#organization'}})
    if page == 'tutorials':
        graph.append({'@type': 'ItemList', 'name': title, 'itemListElement': [
            {'@type': 'ListItem', 'position': i + 1, 'item': {
                '@type': 'VideoObject', 'name': video_title(v, lang), 'description': video_title(v, lang),
                'thumbnailUrl': f'{DOMAIN}/img/tutorials/{video_thumb(v, lang)}', 'uploadDate': v['date'],
                'duration': 'PT{}M{}S'.format(*v['duration'].split(':')), 'url': video_url(v), 'inLanguage': 'de'}}
            for i, v in enumerate(VIDEOS)]})
    data = json.dumps({'@context': 'https://schema.org', '@graph': graph}, ensure_ascii=False, indent=1)
    return '<script type="application/ld+json">\n' + data.replace('</', '<\\/') + '\n</script>'


def head(t, lang, page, title, description):
    alts = '\n'.join(f'  <link rel="alternate" hreflang="{l}" href="{page_url(l, page)}">' for l in LANGS)
    other_locales = '\n'.join(f'  <meta property="og:locale:alternate" content="{LOCALES[l]}">' for l in LANGS if l != lang)
    p = prefix(lang)
    image = f'{DOMAIN}/img/{OG_IMAGE[page]}'
    return f'''<!doctype html>
<html lang="{lang}">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{esc(title)}</title>
  <meta name="description" content="{esc(description)}">
  <meta name="robots" content="index, follow, max-image-preview:large">
  <meta name="theme-color" content="#0b1020">
  <link rel="canonical" href="{page_url(lang, page)}">
{alts}
  <link rel="alternate" hreflang="x-default" href="{page_url('de', page)}">
  <link rel="alternate" type="text/markdown" href="{md_url(lang, page)}" title="Markdown">
  <meta property="og:type" content="website">
  <meta property="og:site_name" content="TANGENTA">
  <meta property="og:url" content="{page_url(lang, page)}">
  <meta property="og:title" content="{esc(title)}">
  <meta property="og:description" content="{esc(description)}">
  <meta property="og:image" content="{image}">
  <meta property="og:image:alt" content="{esc(title)}">
  <meta property="og:locale" content="{t['locale']}">
{other_locales}
  <meta name="twitter:card" content="summary_large_image">
  <meta name="twitter:title" content="{esc(title)}">
  <meta name="twitter:description" content="{esc(description)}">
  <meta name="twitter:image" content="{image}">
  <link rel="icon" href="{p}img/favicon.png">
  <link rel="apple-touch-icon" href="{p}img/tangenta-256.png">
  <link rel="stylesheet" href="{p}styles.css?v={CSS_VERSION}">
  {json_ld(t, lang, page, title, description)}
</head>
<body>
'''


def nav(t, lang, page):
    n = t['nav']
    links = [('features', n['features']), ('tutorials', n['tutorials']), ('ai', n['ai']), ('help', n['help']), ('download', n['download']), ('feedback', n['feedback'])]
    items = ''.join(f'<a href="{help_rel(lang) if k == "help" else rel(lang, lang, k)}"{" aria-current=\"page\"" if k == page else ""}>{v}</a>'
                    for k, v in links)
    items += f'<a href="{GITHUB}">GitHub</a>'
    langs = ''.join(f'<a href="{rel(lang, l, page)}" hreflang="{l}" lang="{l}"{" aria-current=\"true\"" if l == lang else ""}>'
                    f'<b>{l.upper()}</b> {LANG_NAMES[l]}</a>' for l in LANGS)
    return f'''<header class="nav">
  <a class="brand" href="{rel(lang, lang, 'index')}"><img src="{prefix(lang)}img/tangenta.svg" alt="" width="32" height="32"><span>TANGENTA</span></a>
  <nav class="links">{items}</nav>
  <details class="lang"><summary aria-label="{n['language']}">{lang.upper()}</summary><div class="lang-menu">{langs}</div></details>
  <a class="btn btn-primary btn-small" href="{rel(lang, lang, 'download')}">{n['cta']}</a>
  <details class="menu"><summary aria-label="{n['menu']}"><span></span><span></span><span></span></summary><div class="menu-panel">{items}</div></details>
</header>
'''


def footer(t, lang):
    f = t['footer']
    r = lambda k: rel(lang, lang, k)
    return f'''<footer class="footer">
  <div class="footer-cols">
    <div>
      <a class="brand" href="{r('index')}"><img src="{prefix(lang)}img/tangenta.svg" alt="" width="28" height="28"><span>TANGENTA</span></a>
      <p>{f['claim']}</p>
    </div>
    <div><h4>{f['program']}</h4><a href="{r('features')}">{t['nav']['features']}</a><a href="{r('tutorials')}">{t['nav']['tutorials']}</a><a href="{r('ai')}">{t['nav']['ai']}</a><a href="{help_rel(lang)}">{t['nav']['help']}</a><a href="{r('download')}">{t['nav']['download']}</a></div>
    <div><h4>{f['project']}</h4><a href="{GITHUB}">GitHub</a><a href="{CHANNEL}">YouTube</a><a href="{GITHUB}/blob/main/BUILD.md">{f['build']}</a><a href="{GITHUB}/issues">{f['issues']}</a><a href="{r('feedback')}">{f['feedback']}</a></div>
    <div><h4>{f['publisher']}</h4><a href="https://intersoft-networks.ch">Roland Käser (InterSoft Networks)</a><a href="{GITHUB}/blob/main/LICENSE">{f['license']}</a><a href="{r('privacy')}">{f['privacy']}</a></div>
  </div>
  <p class="fine">© 2026 Roland Käser (InterSoft Networks) · {f['fine']}</p>
</footer>

</body>
</html>
'''


def img(lang, name, alt, cls='shot', eager=False):
    return (f'<figure class="{cls}"><img src="{prefix(lang)}img/{name}" alt="{esc(alt)}" '
            f'loading="{"eager" if eager else "lazy"}"></figure>')


def label(num, text):
    return f'<p class="label"><b>{num}</b> / {text}</p>'


def ticks(items):
    return '<ul class="ticks">' + ''.join(f'<li>{i}</li>' for i in items) + '</ul>'


def faq(items):
    return ''.join(f'<details><summary>{q}</summary><p>{a}</p></details>' for q, a in items)


def video_title(v, lang):
    return v['de'] if lang == 'de' else v['en']


def video_thumb(v, lang):
    return f"{v['nr']}-{'de' if lang == 'de' else 'en'}.webp"


def video_url(v):
    return f"https://www.youtube.com/watch?v={v['id']}"


def video_link(lang, v):
    """Vorschaubild mit Dauer als Link; für Bildschirmleser und Markdown zählt nur der Titel-Link."""
    return (f'<a class="thumb" href="{video_url(v)}" tabindex="-1" aria-hidden="true">'
            f'<img src="{prefix(lang)}img/tutorials/{video_thumb(v, lang)}" alt="" width="480" height="270" loading="lazy">'
            f'<span class="dur">{v["duration"]}</span></a>')


def video_card(lang, v):
    return f'<article class="video">{video_link(lang, v)}<h3><a href="{video_url(v)}">{esc(video_title(v, lang))}</a></h3></article>'


def video(nr):
    return next((v for v in VIDEOS if v['nr'] == nr), None)


def youtube_player(v, lang, lazy=True):
    """Klassisch eingebetteter YouTube-Player, startet erst auf Klick im Player."""
    return (f'<div class="embed"><iframe src="https://www.youtube.com/embed/{v['id']}" title="{esc(video_title(v, lang))}"'
            f'{' loading="lazy"' if lazy else ''} allow="accelerometer; clipboard-write; encrypted-media; gyroscope; '
            f'picture-in-picture; web-share" referrerpolicy="strict-origin-when-cross-origin" allowfullscreen></iframe></div>')


def asset(name):
    return ASSETS.format(VERSION) + name.replace('~', '.')


def v(s):
    """Setzt die Versionsnummer in Texte mit {v} ein."""
    return s.replace('{v}', VERSION)


def deb_file(target):
    return f'tangenta_{VERSION}-1.{target}_amd64.deb'  # so liefert GitHub die Datei aus (~ wird zu .)


def deb_extra(name):
    return f'tangenta-{name}_{VERSION}-1_all.deb'


def rpm_file(target):
    return f'tangenta-{VERSION}-1.{target}.x86_64.rpm'


def rpm_extra(name):
    return f'tangenta-{name}-{VERSION}-1.noarch.rpm'


def install_cmd(tool, files):
    """Installationsbefehl für Programm- und Zusatzpakete, zwei Dateien je Zeile."""
    files = ['./' + f for f in files]
    lines = [' '.join(files[i:i + 2]) for i in range(0, len(files), 2)]
    return f'sudo {tool} install ' + ' \\\n     '.join(lines)


def downloads_cards(t, lang):
    d = t['download_cards']
    link = lambda f, text: f'<li><a class="more" href="{asset(f)}">{text}</a></li>'
    debs = ''.join(link(deb_file(x), DEB_NAMES[x]) for x in DEBS)
    deb_extras = ''.join(link(deb_extra(x), n) for x, n in zip(EXTRAS, d['extras']))
    rpms = ''.join(link(rpm_file(x), RPM_NAMES[x]) for x in RPMS)
    rpm_extras = ''.join(link(rpm_extra(x), n) for x, n in zip(EXTRAS, d['extras']))
    apt = install_cmd('apt', [deb_file('debian13')] + [deb_extra(x) for x in EXTRAS])
    dnf = install_cmd('dnf', [rpm_file('fc43')] + [rpm_extra(x) for x in EXTRAS])
    return f'''<div class="downloads">
      <article class="card">
        <h3>{d['win_h']}</h3>
        <p>{d['win_p']}</p>
        <a class="btn btn-primary" href="{asset(f'TANGENTA-{VERSION}-x64-setup.exe')}">{d['win_btn']}</a>
        <ul class="dl-list">{link(f'TANGENTA-{VERSION}-x64-setup-offline.exe', d['offline'])}{link(f'TANGENTA-{VERSION}-x64.msi', d['msi'])}</ul>
        <pre><code>TANGENTA-{VERSION}-x64-setup.exe /quiet
msiexec /i TANGENTA-{VERSION}-x64.msi /qn</code></pre>
      </article>
      <article class="card">
        <h3>{d['mac_h']}</h3>
        <p>{d['mac_p']}</p>
        <a class="btn btn-primary" href="{asset(f'TANGENTA-{VERSION}-macos.pkg')}">{d['mac_btn']}</a>
        <ul class="dl-list">{link(f'TANGENTA-{VERSION}-macos.dmg', d['dmg'])}</ul>
        <pre><code>sudo installer -pkg TANGENTA-{VERSION}-macos.pkg -target /</code></pre>
      </article>
      <article class="card">
        <h3>{d['lin_h']}</h3>
        <p>{d['lin_p']}</p>
        <a class="btn btn-primary" href="{asset(deb_file('debian13'))}">{d['lin_btn']} (Debian 13)</a>
        <p>{d['debs_h']}</p>
        <ul class="dl-list">{debs}</ul>
        <p>{d['extras_h']}</p>
        <ul class="dl-list">{deb_extras}</ul>
        <pre><code>{apt}</code></pre>
      </article>
      <article class="card">
        <h3>{d['rpm_h']}</h3>
        <p>{d['rpm_p']}</p>
        <a class="btn btn-primary" href="{asset(rpm_file('fc43'))}">{d['rpm_btn']} (Fedora 43)</a>
        <p>{d['debs_h']}</p>
        <ul class="dl-list">{rpms}</ul>
        <p>{d['extras_h']}</p>
        <ul class="dl-list">{rpm_extras}</ul>
        <pre><code>{dnf}</code></pre>
      </article>
      <article class="card">
        <h3>{d['flat_h']}</h3>
        <p>{d['flat_p']}</p>
        <a class="btn btn-primary" href="{asset(f'TANGENTA-{VERSION}-x86_64.flatpak')}">{d['flat_btn']}</a>
        <ul class="dl-list">{link(f'TANGENTA-{VERSION}-x86_64-models.flatpak', d['flat_models'])}</ul>
        <pre><code>flatpak install --user TANGENTA-{VERSION}-x86_64.flatpak
flatpak run ch.tangenta.Tangenta</code></pre>
      </article>
      <article class="card">
        <h3>GitHub</h3>
        <p>{d['gh_p']}</p>
        <a class="btn btn-primary" href="{asset(f'SHA256SUMS-{VERSION}.txt')}">SHA256SUMS-{VERSION}.txt</a>
        <ul class="dl-list"><li><a class="more" href="{GITHUB}/releases/tag/v{VERSION}">{d['all']} →</a></li></ul>
        <pre><code>sha256sum --ignore-missing -c SHA256SUMS-{VERSION}.txt</code></pre>
      </article>
    </div>'''


# ---------------------------------------------------------------- Seiten

def home(t, lang):
    h = t['home']
    hero = h['hero']
    ticker = ''.join(f'<span>{x}</span>' for x in h['ticker']) * 2
    stats = ''.join(f'<div><b>{n}</b><span>{s}</span></div>' for n, s in h['stats'])
    keys = ''.join(f'<span>{k} {v}</span>' for k, v in h['familiar']['keys'])
    cols = ''.join(f'<div><h3>{a}</h3><p>{b}</p></div>' for a, b in h['familiar']['cols'])
    cards = ''.join(f'<article class="card {c}"><span class="num">{i + 1:02d}</span><h3>{a}</h3><p>{b}</p></article>'
                    for i, (a, b, c) in enumerate(h['tools']['cards']))
    acc = h['tools']['accent']
    free = ''.join(f'<div><span class="letter">{"ABC"[i]}</span><h3>{a}</h3><p>{b}</p></div>' for i, (a, b) in enumerate(h['free']['cols']))
    who = ''.join(f'<div class="card"><h3>{a}</h3><p>{b}</p></div>' for a, b in h['who']['cards'])
    chips = ''.join(f'<span>{c}</span>' for c in t['providers_short'])
    r = lambda k: rel(lang, lang, k)
    return f'''<main id="top">

  <section class="hero">
    <p class="eyebrow">{hero['eyebrow']}</p>
    <h1>{hero['h1a']}<br><span class="grad">{hero['h1b']}</span></h1>
    <p class="lead">{hero['lead']}</p>
    <div class="ctas">
      <a class="btn btn-primary" href="{r('download')}">{hero['cta']}</a>
      <a class="btn btn-ghost" href="{GITHUB}">{hero['cta2']}</a>
      <a class="btn btn-ghost" href="{r('feedback')}">{hero['cta3']}</a>
    </div>
    <p class="platforms">Windows 10 / 11 · macOS 13+ · Debian · Ubuntu · Fedora · RHEL · openSUSE · Flatpak</p>
    <p class="note">{hero['note']}</p>
    <div class="hero-video">{youtube_player(video(INTRO_VIDEO), lang, lazy=False) if video(INTRO_VIDEO) else ''}</div>
  </section>

  <div class="ticker" aria-hidden="true"><div class="ticker-track">{ticker}</div></div>

  <section class="section stats">{stats}</section>

  <section class="section">
    {label('01', h['familiar']['label'])}
    <h2>{h['familiar']['h2']}</h2>
    <p class="sub">{h['familiar']['sub']}</p>
    <div class="keys">{keys}</div>
    <div class="cols3">{cols}</div>
  </section>

  <section class="section split">
    <div class="split-text">
      {label('02', h['ai']['label'])}
      <h2>{h['ai']['h2']}</h2>
      <p class="sub">{h['ai']['sub']}</p>
      {ticks(h['ai']['ticks'])}
      <div class="chips">{chips}</div>
      <p><a class="more" href="{r('ai')}">{h['ai']['more']} →</a></p>
    </div>
    {img(lang, '02-ki-assistent.png', h['ai']['alt'])}
  </section>

  <section class="section">
    {label('03', h['tools']['label'])}
    <h2>{h['tools']['h2']}</h2>
    <div class="bento">{cards}
      <article class="card accent full"><span class="num">{len(h['tools']['cards']) + 1:02d}</span><h3>{acc[0]}</h3><p>{acc[1]}</p><a href="{r('features')}">{acc[2]} →</a></article>
    </div>
  </section>

  <section class="section split reverse">
    <div class="split-text">
      {label('04', 'SuperTrace')}
      <h2>{h['trace']['h2']}</h2>
      <p class="sub">{h['trace']['sub']}</p>
    </div>
    {img(lang, '03-supertrace.png', h['trace']['alt'])}
  </section>

  <section class="section split">
    <div class="split-text">
      {label('05', h['search']['label'])}
      <h2>{h['search']['h2']}</h2>
      <p class="sub">{h['search']['sub']}</p>
    </div>
    {img(lang, '04-bildersuche.png', h['search']['alt'])}
  </section>

  <section class="section split reverse">
    <div class="split-text">
      {label('06', h['print']['label'])}
      <h2>{h['print']['h2']}</h2>
      <p class="sub">{h['print']['sub']}</p>
    </div>
    {img(lang, '07-ausschiessen.png', h['print']['alt'])}
  </section>

  <section class="section">
    {label('07', h['free']['label'])}
    <h2>{h['free']['h2']}</h2>
    <div class="cols3 lettered">{free}</div>
  </section>

  <section class="section">
    {label('08', h['who']['label'])}
    <h2>{h['who']['h2']}</h2>
    <div class="cols4">{who}</div>
  </section>

  <section class="section">
    {label('09', h['tutorials']['label'])}
    <h2>{h['tutorials']['h2']}</h2>
    <p class="sub">{h['tutorials']['sub'].format(n=len(VIDEOS))}</p>
    <div class="videos">{''.join(video_card(lang, v) for v in map(video, HOME_VIDEOS) if v)}</div>
    <p class="center"><a class="more" href="{r('tutorials')}">{h['tutorials']['more']} →</a></p>
  </section>

  <section id="download" class="section">
    {label('10', t['nav']['download'])}
    <h2>{h['download_h2']}</h2>
    {downloads_cards(t, lang)}
    <p class="center"><a class="more" href="{r('download')}">{h['download_more']} →</a></p>
    <p class="center">{links(lang, h['signing'])}</p>
  </section>

  <section id="faq" class="section narrow">
    {label('11', h['faq']['label'])}
    <h2>{h['faq']['h2']}</h2>
    {faq(h['faq']['items'])}
  </section>

  {final(t, lang)}

</main>
'''


def final(t, lang):
    f = t['final']
    return f'''<section class="final">
    <h2>{f['h2']}</h2>
    <p>{f['p']}</p>
    <div class="ctas">
      <a class="btn btn-primary" href="{rel(lang, lang, 'download')}">{t['nav']['cta']}</a>
      <a class="btn btn-ghost" href="{GITHUB}">{f['gh']}</a>
    </div>
  </section>'''


def page_hero(p):
    return f'''<section class="hero page-hero">
    <p class="eyebrow">{p['eyebrow']}</p>
    <h1>{p['h1']}</h1>
    <p class="lead">{p['lead']}</p>
  </section>'''


def features(t, lang):
    f = t['features']
    groups = ''.join(f'<article class="card"><h3>{g}</h3><ul class="dots">{"".join(f"<li>{i}</li>" for i in items)}</ul></article>'
                     for g, items in f['groups'])
    keys = ''.join(f'<tr><td>{k}</td><td>{v}</td></tr>' for k, v in f['shortcuts']['rows'])
    fmt_in = ''.join(f'<span>{x}</span>' for x in f['formats']['import'])
    fmt_out = ''.join(f'<span>{x}</span>' for x in f['formats']['export'])
    detail = ''
    for title, text, nr in f['detail']['cards']:
        v = video(nr)
        watch = f'<a class="more" href="{video_url(v)}">{f["detail"]["watch"]} ({v["duration"]}) →</a>' if v else ''
        detail += f'<article class="card feature">{video_link(lang, v) if v else ""}<h3>{title}</h3><p>{text}</p>{watch}</article>'
    return f'''<main id="top">
  {page_hero(f['hero'])}

  <section class="section">
    <div class="grid3">{groups}</div>
  </section>

  <section class="section">
    {label('01', f['detail']['label'])}
    <h2>{f['detail']['h2']}</h2>
    <p class="sub">{f['detail']['sub']}</p>
    <div class="grid3">{detail}</div>
    <p class="center"><a class="more" href="{rel(lang, lang, 'tutorials')}">{f['detail']['more']} →</a></p>
  </section>

  <section class="section split">
    <div class="split-text">
      {label('02', f['docks']['label'])}
      <h2>{f['docks']['h2']}</h2>
      <p class="sub">{f['docks']['sub']}</p>
      {ticks(f['docks']['ticks'])}
    </div>
    {img(lang, '06-andockfenster.png', f['docks']['alt'])}
  </section>

  <section class="section split reverse">
    <div class="split-text">
      {label('03', f['options']['label'])}
      <h2>{f['options']['h2']}</h2>
      <p class="sub">{f['options']['sub']}</p>
    </div>
    {img(lang, '08-optionen.png', f['options']['alt'])}
  </section>

  <section class="section">
    {label('04', f['formats']['label'])}
    <h2>{f['formats']['h2']}</h2>
    <div class="downloads">
      <article class="card"><h3>{f['formats']['import_h']}</h3><div class="chips plain">{fmt_in}</div></article>
      <article class="card"><h3>{f['formats']['export_h']}</h3><div class="chips plain">{fmt_out}</div></article>
    </div>
    <p class="sub small">{f['formats']['note']}</p>
  </section>

  <section class="section narrow">
    {label('05', f['shortcuts']['label'])}
    <h2>{f['shortcuts']['h2']}</h2>
    <p class="sub">{f['shortcuts']['sub']}</p>
    <table class="table"><thead><tr><th>{f['shortcuts']['th'][0]}</th><th>{f['shortcuts']['th'][1]}</th></tr></thead><tbody>{keys}</tbody></table>
  </section>

  {final(t, lang)}
</main>
'''


def tutorials_page(t, lang):
    tu = t['tutorials']
    cats = [c for c in CATEGORIES if any(v['cat'] == c for v in VIDEOS)]
    jump = ' '.join(f'<a href="#{c}">{tu["cats"][c][0]}</a>' for c in cats)
    sections = ''
    for i, c in enumerate(cats):
        name, h2, sub = tu['cats'][c]
        # Eingebettete Videos gross und direkt abspielbar, die übrigen als Kacheln
        players = ''.join(f'''
    {youtube_player(v, lang)}
    <h3 class="embed-title"><a href="{video_url(v)}">{esc(video_title(v, lang))}</a> <span>{v['duration']}</span></h3>'''
                          for v in VIDEOS if v['cat'] == c and v['nr'] in EMBEDDED)
        cards = ''.join(video_card(lang, v) for v in VIDEOS if v['cat'] == c and v['nr'] not in EMBEDDED)
        sections += f'''
  <section id="{c}" class="section">
    {label(f'{i + 1:02d}', name)}
    <h2>{h2}</h2>
    <p class="sub">{sub}</p>{players}
    {f'<div class="videos">{cards}</div>' if cards else ''}
  </section>
'''
    hero = dict(tu['hero'], lead=tu['hero']['lead'].format(n=len(VIDEOS)))
    return f'''<main id="top">
  {page_hero(hero)}
  <nav class="jump" aria-label="{tu['jump']}">{jump}</nav>
  <p class="audio-note">{tu['audio']} <a class="more" href="{CHANNEL}">{tu['channel']} →</a></p>
{sections}
  {final(t, lang)}
</main>
'''


def ai_page(t, lang):
    a = t['ai']
    steps = ''.join(f'<div class="step"><span class="letter">{i + 1}</span><h3>{h}</h3><p>{p}</p></div>' for i, (h, p) in enumerate(a['how']['steps']))
    can = ''.join(f'<article class="card"><h3>{h}</h3><p>{p}</p></article>' for h, p in a['can']['cards'])
    th = ''.join(f'<th>{x}</th>' for x in a['providers']['th'])
    rows = ''.join('<tr>' + ''.join(f'<td>{c}</td>' for c in row) + '</tr>' for row in a['providers']['rows'])
    prompts = ''.join(f'<blockquote>{p}</blockquote>' for p in a['prompts']['items'])
    setup = ''.join(f'<li>{s}</li>' for s in a['setup']['steps'])
    return f'''<main id="top">
  {page_hero(a['hero'])}

  <section class="section">
    {img(lang, '02-ki-assistent.png', a['hero']['alt'], cls='window')}
  </section>

  <section class="section">
    {label('01', a['how']['label'])}
    <h2>{a['how']['h2']}</h2>
    <div class="cols3 lettered">{steps}</div>
  </section>

  <section class="section">
    {label('02', a['can']['label'])}
    <h2>{a['can']['h2']}</h2>
    <div class="grid3">{can}</div>
  </section>

  <section class="section">
    {label('03', a['providers']['label'])}
    <h2>{a['providers']['h2']}</h2>
    <p class="sub">{a['providers']['sub']}</p>
    <div class="table-wrap"><table class="table"><thead><tr>{th}</tr></thead><tbody>{rows}</tbody></table></div>
  </section>

  <section class="section split">
    <div class="split-text">
      {label('04', a['safety']['label'])}
      <h2>{a['safety']['h2']}</h2>
      {ticks(a['safety']['ticks'])}
    </div>
    <div class="prompts">
      <h3>{a['prompts']['h3']}</h3>
      {prompts}
    </div>
  </section>

  <section class="section narrow">
    {label('05', a['setup']['label'])}
    <h2>{a['setup']['h2']}</h2>
    <ol class="steps">{setup}</ol>
    <p class="sub small">{a['setup']['note']}</p>
  </section>

  {final(t, lang)}
</main>
'''


def download_page(t, lang):
    d = t['download']
    req = ''.join(f'<tr><td>{a}</td><td>{b}</td><td>{c}</td></tr>' for a, b, c in d['req']['rows'])
    win = ''.join(f'<li>{v(s)}</li>' for s in d['win']['steps'])
    lin = ''.join(f'<li>{v(s)}</li>' for s in d['lin']['steps'])
    mac = ''.join(f'<li>{v(s)}</li>' for s in d['mac']['steps'])
    extras_deb = [deb_extra(x) for x in EXTRAS]
    extras_rpm = [rpm_extra(x) for x in EXTRAS]
    commands = (f"# Debian, Ubuntu\n{install_cmd('apt', [deb_file('debian13')] + extras_deb)}\n\n"
                f"# Fedora, AlmaLinux, Rocky Linux, RHEL\n{install_cmd('dnf', [rpm_file('el10')] + extras_rpm)}\n\n"
                f"# openSUSE\n{install_cmd('zypper', [rpm_file('suse.tw')] + extras_rpm)}")
    silent = ''.join(f'<tr><td>{label_}</td><td><code>{v(cmd)}</code></td></tr>' for label_, cmd in d['silent']['rows'])
    notes = ''.join(f'<li>{n}</li>' for n in d['notes']['items'])
    return f'''<main id="top">
  {page_hero(dict(d['hero'], eyebrow=v(d['hero']['eyebrow'])))}

  <section class="section">
    {downloads_cards(t, lang)}
  </section>

  <section class="section split">
    <div class="split-text">
      {label('01', 'Windows')}
      <h2>{d['win']['h2']}</h2>
      <ol class="steps">{win}</ol>
      <p class="sub small">{d['win']['note']}</p>
    </div>
    <div class="split-text">
      {label('02', 'Linux')}
      <h2>{d['lin']['h2']}</h2>
      <ol class="steps">{lin}</ol>
      <pre><code>{commands}</code></pre>
    </div>
  </section>

  <section class="section narrow">
    {label('03', 'macOS')}
    <h2>{d['mac']['h2']}</h2>
    <ol class="steps">{mac}</ol>
    <p class="sub small">{v(d['mac']['note'])}</p>
  </section>

  <section class="section narrow">
    {label('04', d['req']['label'])}
    <h2>{d['req']['h2']}</h2>
    <div class="table-wrap"><table class="table"><thead><tr>{''.join(f'<th>{x}</th>' for x in d['req']['th'])}</tr></thead><tbody>{req}</tbody></table></div>
  </section>

  <section class="section narrow">
    {label('05', d['silent']['label'])}
    <h2>{d['silent']['h2']}</h2>
    <p class="sub">{d['silent']['sub']}</p>
    <div class="table-wrap"><table class="table"><tbody>{silent}</tbody></table></div>
  </section>

  <section class="section narrow">
    {label('06', d['notes']['label'])}
    <h2>{d['notes']['h2']}</h2>
    <ul class="dots">{notes}</ul>
  </section>

  <section id="code-signing-policy" class="section narrow">
    {label('07', d['signing']['label'])}
    <h2>Code signing policy</h2>
    {'\n    '.join(f'<p class="sub{" small" if i else ""}">{links(lang, v(s))}</p>' for i, s in enumerate(d['signing']['text']))}
  </section>

  <section class="section narrow">
    {label('08', d['source']['label'])}
    <h2>{d['source']['h2']}</h2>
    <p class="sub">{d['source']['sub']}</p>
    <pre><code>git clone {GITHUB}.git
cd tangenta
make test &amp;&amp; make run</code></pre>
    <p><a class="more" href="{GITHUB}/blob/main/BUILD.md">{d['source']['more']} →</a></p>
  </section>

  {final(t, lang)}
</main>
'''


def privacy_page(t, lang):
    """Datenschutz: was das Programm überträgt, von selbst und auf Wunsch (Grundlage: Prüfung aller Netzzugriffe)."""
    p = t['privacy']
    th = ''.join(f'<th>{x}</th>' for x in p['request']['th'])
    rows = ''.join('<tr>' + ''.join(f'<td>{c}</td>' for c in row) + '</tr>' for row in p['request']['rows'])
    services = ''.join(f'<li><a href="{url}">{esc(name)}</a></li>' for name, url in PRIVACY_LINKS)
    section = lambda num, key: f'''<section class="section narrow" id="{key}">
    {label(num, p[key]['label'])}
    <h2>{p[key]['h2']}</h2>
    {'\n    '.join(f'<p class="sub{" small" if i else ""}">{links(lang, s)}</p>' for i, s in enumerate(p[key]['text']))}
  </section>'''
    return f'''<main id="top">
  {page_hero(p['hero'])}

  {section('01', 'auto')}

  <section class="section">
    {label('02', p['request']['label'])}
    <h2>{p['request']['h2']}</h2>
    <div class="table-wrap"><table class="table"><thead><tr>{th}</tr></thead><tbody>{rows}</tbody></table></div>
    <p class="sub small">{p['request']['note']}</p>
  </section>

  <section class="section narrow">
    {label('03', p['services']['label'])}
    <h2>{p['services']['h2']}</h2>
    <p class="sub">{p['services']['sub']}</p>
    <ul class="dots">{services}</ul>
  </section>

  {section('04', 'site')}

  {section('05', 'feedback')}

  {section('06', 'contact')}
</main>
'''


def feedback_page(t, lang):
    """Feedback-Formular: gleiche Felder wie Hilfe › Feedback senden im Programm; feedback.js holt die Aufgabe von
    feedback.php, löst den Arbeitsnachweis (ALTCHA-Schema) in einem Worker und sendet JSON. Ohne fremde Dienste."""
    p = t['feedback']
    pre = prefix(lang)
    kinds = ''.join(f'<label class="fb-kind"><input type="radio" name="kind" value="{k}"{" checked" if i == 0 else ""}><span>{name}</span></label>'
                    for i, (k, name) in enumerate(zip(FEEDBACK_KINDS, p['kinds'])))
    texts = esc(json.dumps(p['js'], ensure_ascii=False))
    script = f'{pre}feedback.js?v={FEEDBACK_JS_VERSION}'
    return f'''<main id="top">
  {page_hero(p['hero'])}

  <section class="section narrow fb-section">
    <form class="fb-form" id="feedback-form" action="{pre}feedback.php" method="post" novalidate data-lang="{lang}" data-worker="{script}" data-texts="{texts}">
      <fieldset class="fb-kinds"><legend>{p['kind']}</legend>{kinds}</fieldset>
      <label class="fb-field" for="fb-message">{p['message']}</label>
      <textarea id="fb-message" name="message" rows="8" maxlength="5000" required placeholder="{esc(p['placeholder'])}"></textarea>
      <p class="fb-count" id="fb-count">0 / 5000</p>
      <label class="fb-field" for="fb-email">{p['email']}</label>
      <input id="fb-email" name="email" type="email" autocomplete="email" maxlength="254" placeholder="{esc(p['email_ph'])}">
      <div class="fb-hp" aria-hidden="true"><label for="fb-homepage">{p['honeypot']}</label><input id="fb-homepage" name="homepage" type="text" tabindex="-1" autocomplete="off"></div>
      <label class="fb-check"><input id="fb-system" name="system" type="checkbox" checked> {p['system']}</label>
      <details class="fb-details"><summary>{p['what']}</summary><pre id="fb-system-text"></pre></details>
      <p class="fb-privacy">{links(lang, p['privacy'])}</p>
      <div class="fb-actions">
        <button class="btn btn-primary" type="submit" id="fb-send">{p['send']}</button>
        <span class="fb-status" id="fb-status" role="status" aria-live="polite"></span>
      </div>
      <div class="fb-fallback" id="fb-fallback" hidden><button class="btn btn-ghost btn-small" type="button" id="fb-copy">{p['copy']}</button><a class="btn btn-ghost btn-small" id="fb-mail" href="mailto:info@intersoft-networks.ch">{p['mail']}</a></div>
      <noscript><p class="fb-privacy">{p['noscript']}</p></noscript>
    </form>
    <div class="fb-done" id="fb-done" hidden tabindex="-1"><div class="fb-mark" aria-hidden="true"></div><h2>{p['done_h']}</h2><p class="sub">{p['done_p']}</p></div>
  </section>
</main>
<script src="{script}" defer></script>
'''


# ---------------------------------------------------------------- Markdown, llms.txt, Sitemap

class Markdown(HTMLParser):
    """Wandelt den Inhalt einer Seite (<main>) in Markdown für Sprachmodelle (llms.txt).

    Bewusst klein: nur die Elemente, die build.py selbst erzeugt. Links und Bilder werden absolut.
    """
    BLOCKS = {'p', 'figure', 'section', 'article', 'div', 'details', 'ul', 'ol', 'table', 'blockquote'}

    def __init__(self, base):
        super().__init__(convert_charrefs=True)
        self.base = base
        self.out = []
        self.skip = 0           # in aria-hidden (Laufband) oder Fensterleiste
        self.pre = False
        self.lists = []         # ['ul'|'ol', Zähler]
        self.link = None        # [href, text]
        self.row = None
        self.rows = 0
        self.quote = False
        self.lists_of_chips = 0  # in Kürzel-/Chip-Leisten: Einträge mit · trennen

    def write(self, s):
        if self.link is not None:
            self.link[1] += s
        elif self.row is not None and not self.pre:
            self.row[-1] += s
        else:
            self.out.append(s)

    def block(self):
        self.out.append('\n\n')

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if self.skip or a.get('aria-hidden') == 'true' or a.get('class') == 'window-bar' or tag in ('script', 'style'):
            if tag not in ('img', 'br', 'i'):
                self.skip += 1
            return
        if tag in ('h1', 'h2', 'h3', 'h4'):
            self.block()
            self.out.append('#' * int(tag[1]) + ' ')
        elif tag in ('ul', 'ol'):
            self.lists.append([tag, 0])
            self.block()
        elif tag == 'li':
            kind = self.lists[-1] if self.lists else ['ul', 0]
            kind[1] += 1
            self.out.append('\n' + ('  ' * (len(self.lists) - 1)) + (f'{kind[1]}. ' if kind[0] == 'ol' else '- '))
        elif tag == 'pre':
            self.block()
            self.out.append('```\n')
            self.pre = True
        elif tag == 'code' and not self.pre:
            self.write('`')
        elif tag in ('b', 'strong'):
            self.write('**')
        elif tag == 'summary':
            self.block()
            self.out.append('**')
        elif tag == 'blockquote':
            self.block()
            self.out.append('> ')
        elif tag == 'br' or (tag == 'span' and not self.lists_of_chips):
            self.write(' ')
        elif tag == 'a':
            self.link = [urljoin(self.base, a.get('href', '')), '']
        elif tag == 'img':
            if a.get('alt'):
                self.block()
                self.out.append(f'![{a["alt"]}]({urljoin(self.base, a.get("src", ""))})')
                self.block()
        elif tag == 'div' and any(c in a.get('class', '').split() for c in ('keys', 'chips')):
            self.lists_of_chips += 1
            self.block()
        elif tag == 'tr':
            self.row = []
        elif tag in ('td', 'th') and self.row is not None:
            self.row.append('')
        elif tag in self.BLOCKS:
            self.block()

    def handle_endtag(self, tag):
        if self.skip:
            if tag not in ('img', 'br', 'i'):
                self.skip -= 1
            return
        if tag in ('h1', 'h2', 'h3', 'h4'):
            self.block()
        elif tag in ('ul', 'ol'):
            if self.lists:
                self.lists.pop()
            self.block()
        elif tag == 'pre':
            self.out.append('\n```')
            self.block()
            self.pre = False
        elif tag == 'code' and not self.pre:
            self.write('`')
        elif tag in ('b', 'strong'):
            self.write('**')
        elif tag == 'summary':
            self.out.append('**')
            self.block()
        elif tag == 'a' and self.link is not None:
            href, text = self.link
            self.link = None
            text = ' '.join(text.split())
            if text:
                self.write(f'[{text}]({href})')
        elif tag == 'tr' and self.row is not None:
            cells = [' '.join(c.split()).replace('|', '\\|') for c in self.row]
            self.row = None
            self.out.append('| ' + ' | '.join(cells) + ' |\n')
            if self.rows == 0:
                self.out.append('|' + '---|' * len(cells) + '\n')
            self.rows += 1
        elif tag == 'table':
            self.rows = 0
            self.block()
        elif tag == 'span':
            self.write(' · ' if self.lists_of_chips else ' ')
        elif tag == 'div' and self.lists_of_chips:
            self.lists_of_chips -= 1
            self.block()
        elif tag in self.BLOCKS:
            self.block()

    def handle_data(self, data):
        if self.skip:
            return
        if self.pre:
            self.out.append(data)
        else:
            self.write(re.sub(r'\s+', ' ', data))

    def text(self):
        s = ''.join(self.out)
        s = re.sub(r'[ \t·]+\n', '\n', s)
        s = re.sub(r'\n[ \t]+(?=[^\s-])', '\n', s)
        s = re.sub(r'\n{3,}', '\n\n', s)
        return s.strip() + '\n'


def markdown(lang, page, title, description, body):
    m = Markdown(page_url(lang, page))
    m.feed(body)
    return f'# {title}\n\n> {description}\n\nURL: {page_url(lang, page)}\n\n' + m.text()


def llms_txt(texts):
    """llms.txt (llmstxt.org): Überblick und Links auf die Markdown-Fassungen aller Seiten."""
    de = texts['de']
    lines = ['# TANGENTA', '', f'> {de["meta"]["index"][1]}', '',
             f'TANGENTA ist freie Software (GPLv3) von Roland Käser, InterSoft Networks (https://intersoft-networks.ch, '
             f'IT-Dienstleister in Frauenfeld), Version {VERSION}, '
             'für Windows 10/11, macOS 13 und neuer, Debian 12/13, Ubuntu 24.04/26.04, Fedora 43, AlmaLinux/Rocky Linux/RHEL 9 und 10, '
             'openSUSE Tumbleweed und Leap 16 sowie als Flatpak. Quellcode und Downloads: '
             f'{GITHUB}. Die Seiten gibt es auf Deutsch, Englisch, Französisch und Italienisch; '
             'jede Seite liegt zusätzlich als Markdown unter ihrer Adresse mit angehängtem .md.', '']
    for l in LANGS:
        t = texts[l]
        lines += [f'## {t["lang_name"]}', '']
        lines += [f'- [{t["meta"][p][0]}]({md_url(l, p)}): {t["meta"][p][1]}' for p in PAGES]
        lines.append('')
    lines += ['## Optional', '',
              f'- [Quellcode auf GitHub]({GITHUB}): Programm, Tests und Bauanleitung',
              f'- [Bauanleitung]({GITHUB}/blob/main/BUILD.md): eigene Build-Umgebung für Windows und Linux',
              f'- [Neueste Version]({RELEASES}): Setup (online und offline), MSI, Installationspaket und Disk-Image für macOS, .deb- und .rpm-Pakete, Flatpak',
              f'- [Tutorial-Videos auf YouTube]({CHANNEL}): {len(VIDEOS)} Anleitungen, gesprochen auf Deutsch, mit englischer Tonspur', '']
    return '\n'.join(lines)


def sitemap():
    entries = []
    for l in LANGS:
        for p in PAGES:
            alts = ''.join(f'\n    <xhtml:link rel="alternate" hreflang="{a}" href="{page_url(a, p)}"/>' for a in LANGS)
            alts += f'\n    <xhtml:link rel="alternate" hreflang="x-default" href="{page_url("de", p)}"/>'
            prio = '1.0' if p == 'index' else '0.3' if p in ('privacy', 'feedback') else '0.8'
            entries.append(f'  <url>\n    <loc>{page_url(l, p)}</loc>{alts}\n    <changefreq>monthly</changefreq>\n'
                           f'    <priority>{prio}</priority>\n  </url>')
    for url in HELP_URLS:
        entries.append(f'  <url>\n    <loc>{url}</loc>\n    <changefreq>monthly</changefreq>\n    <priority>0.6</priority>\n  </url>')
    return ('<?xml version="1.0" encoding="UTF-8"?>\n'
            '<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9" xmlns:xhtml="http://www.w3.org/1999/xhtml">\n'
            + '\n'.join(entries) + '\n</urlset>\n')


def robots():
    return f'User-agent: *\nAllow: /\nDisallow: /src/\n\nSitemap: {DOMAIN}/sitemap.xml\n'


LANG_NAMES = {}
HELP_URLS = []
LOCALES = {}


def help_pages(texts):
    """Hilfe-Seiten der Webseite aus docs/help (gleiche Quelle wie die eingebaute Hilfe)."""
    import markdown as md_lib
    import re as _re
    count = 0
    urls = []
    for hl in HELP_LANGS:
        t = texts[hl]
        folder = os.path.join(SITE, *help_dir(hl).split('/'))
        os.makedirs(folder, exist_ok=True)
        files = sorted(f for f in os.listdir(os.path.join(HELP_SRC, hl)) if _re.match(r'\d\d-.*\.md$', f))
        # Bildschirmfotos gibt es nur auf Deutsch und Englisch, die übrigen Sprachen zeigen die englischen
        img_lang = hl if os.path.isdir(os.path.join(HELP_SRC, 'img', hl)) else 'en'
        img_src = os.path.join(HELP_SRC, 'img', hl)
        if os.path.isdir(img_src):
            import shutil as _sh
            img_dst = os.path.join(SITE, 'hilfe', 'img', hl)
            _sh.rmtree(img_dst, ignore_errors=True)
            _sh.copytree(img_src, img_dst)
        up = '../' * len(help_dir(hl).split('/'))
        chapters = []
        for f in files:
            text = open(os.path.join(HELP_SRC, hl, f), encoding='utf-8').read()
            text = _re.sub(r'<!--.*?-->', '', text, flags=_re.S)
            title = text.splitlines()[0].lstrip('# ').strip()
            chapters.append((f[:-3], title, text))
        toc = ''.join(f'<li><a href="{c[0]}.html">{esc(c[1])}</a></li>' for c in chapters)
        for name, title, text in chapters:
            body = md_lib.markdown(text, extensions=['attr_list', 'tables', 'fenced_code', 'sane_lists', 'toc'])
            body = _re.sub(r'href="([0-9][0-9]-[a-z0-9-]+)\.md', r'href="\1.html', body)
            body = body.replace('src="img/', 'src="' + up + 'hilfe/img/' + img_lang + '/').replace('<img ', '<img loading="lazy" ')
            url = f'{DOMAIN}/{help_dir(hl)}/{name}.html'
            urls.append(url)
            nav_toc = toc.replace(f'<li><a href="{name}.html">', f'<li class="current"><a href="{name}.html" aria-current="page">')
            page = f'''<!doctype html>
<html lang="{hl}">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{esc(title)} – {esc(t['help']['title'])} – TANGENTA</title>
  <meta name="description" content="{esc(t['help']['title'])}: {esc(title)}">
  <link rel="canonical" href="{url}">
  <link rel="icon" href="{up}img/favicon.png">
  <link rel="stylesheet" href="{up}styles.css?v={CSS_VERSION}">
</head>
<body>
'''
            # Seitenkopf und -fuss sind für Seiten eine Ebene höher gebaut: nur relative Verweise anpassen
            def relink(html_text):
                return _re.sub(r'(href|src)="(?!https?:|mailto:|#|/)(?:\.\./)?', lambda m: m.group(1) + '="' + up, html_text)
            page_nav = relink(nav(t, hl, 'help'))
            page += page_nav + f'''
<main class="help">
  <aside class="help-toc"><h2>{esc(t['help']['contents'])}</h2><ol>{nav_toc}</ol></aside>
  <article class="help-body">
{body}
  </article>
</main>
''' + relink(footer(t, hl))
            write(os.path.join(folder, name + '.html'), page)
            count += 1
    return count, urls


def write(path, text):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def main():
    texts = {l: load(l) for l in LANGS}
    for l in LANGS:
        LANG_NAMES[l] = texts[l]['lang_name']
        LOCALES[l] = texts[l]['locale']
    for l in LANGS:
        t = texts[l]
        out = SITE if l == 'de' else os.path.join(SITE, l)
        os.makedirs(out, exist_ok=True)
        bodies = {'index': home, 'features': features, 'tutorials': tutorials_page, 'ai': ai_page, 'download': download_page,
                  'privacy': privacy_page, 'feedback': feedback_page}
        for page in PAGES:
            title, description = t['meta'][page]
            body = bodies[page](t, l)
            name = file_name(l, page)
            write(os.path.join(out, name + '.html'), head(t, l, page, title, description) + nav(t, l, page) + '\n' + body + '\n' + footer(t, l))
            write(os.path.join(out, name + '.html.md'), markdown(l, page, title, description, body))
    help_count, help_urls = help_pages(texts)
    HELP_URLS[:] = help_urls
    write(os.path.join(SITE, 'llms.txt'), llms_txt(texts))
    write(os.path.join(SITE, 'sitemap.xml'), sitemap())
    write(os.path.join(SITE, 'robots.txt'), robots())
    print('Seiten:', len(LANGS) * len(PAGES), '+ Markdown, llms.txt, sitemap.xml, robots.txt, Hilfe:', help_count)


if __name__ == '__main__':
    main()
