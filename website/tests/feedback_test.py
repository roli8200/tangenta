"""Prüft website/feedback.php gegen den eingebauten PHP-Server (php -S) mit einer Test-Konfiguration im Temp-Ordner.

  python website/tests/feedback_test.py            (PHP aus der Umgebungsvariable PHP, sonst C:/tools/php82/php, sonst php)

Mails gehen über 'mail_file' in eine Datei statt an mail(). Keine Anfrage verlässt den Rechner.
"""
import base64
import hashlib
import hmac
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
SITE = os.path.dirname(HERE)
KEY = 'test-key-0123456789abcdef0123456789abcdef'
FAILS = []
PASSES = 0


def php_binary():
    for p in (os.environ.get('PHP'), 'C:/tools/php82/php.exe', 'C:/tools/php82/php'):
        if p and os.path.isfile(p):
            return p
    return shutil.which('php') or 'php'


def free_port():
    with socket.socket() as s:
        s.bind(('127.0.0.1', 0))
        return s.getsockname()[1]


def check(name, condition, detail=''):
    global PASSES
    if condition:
        PASSES += 1
        print('PASS  ' + name)
    else:
        FAILS.append(name)
        print('FAIL! ' + name + ('  ' + str(detail) if detail else ''))


class Server:
    def __init__(self, root):
        self.root = root
        self.config = os.path.join(root, 'config.php')
        self.mail = os.path.join(root, 'mail.txt')
        self.port = free_port()
        env = dict(os.environ, FEEDBACK_CONFIG=self.config)
        self.proc = subprocess.Popen([php_binary(), '-S', '127.0.0.1:%d' % self.port, '-t', SITE], env=env,
                                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for _ in range(100):
            try:
                socket.create_connection(('127.0.0.1', self.port), 0.2).close()
                break
            except OSError:
                time.sleep(0.05)

    def write_config(self, data_dir, rate_limit=100, min_fill=3):
        with open(self.config, 'w', encoding='utf-8') as f:
            f.write("<?php return ['recipient' => 'team@example.org', 'hmac_key' => %r, 'data_dir' => %r, "
                    "'max_number' => 50000, 'rate_limit' => %d, 'min_fill_seconds' => %d, 'retention_days' => 365, "
                    "'mail_file' => %r];\n" % (KEY, data_dir.replace('\\', '/'), rate_limit, min_fill, self.mail.replace('\\', '/')))

    def request(self, method, query='', body=None):
        url = 'http://127.0.0.1:%d/feedback.php%s' % (self.port, query)
        data = json.dumps(body).encode() if body is not None else None
        req = urllib.request.Request(url, data=data, method=method, headers={'Content-Type': 'application/json'})
        try:
            with urllib.request.urlopen(req, timeout=10) as r:
                return r.status, json.loads(r.read() or b'{}')
        except urllib.error.HTTPError as e:
            raw = e.read()
            try:
                return e.code, json.loads(raw)
            except ValueError:
                return e.code, {'raw': raw.decode('utf-8', 'replace')}

    def stop(self):
        self.proc.terminate()
        self.proc.wait(5)


def solve(ch):
    for n in range(ch['maxnumber'] + 1):
        if hashlib.sha256((ch['salt'] + str(n)).encode()).hexdigest() == ch['challenge']:
            return n
    return None


def payload(ch, number, **override):
    p = {'algorithm': 'SHA-256', 'challenge': ch['challenge'], 'number': number, 'salt': ch['salt'],
         'signature': ch['signature'], 'took': 5}
    p.update(override)
    return base64.b64encode(json.dumps(p).encode()).decode()


def forged(expires, number=1234):
    """Aufgabe mit dem Testschlüssel selbst signiert (z. B. abgelaufen)"""
    salt = os.urandom(12).hex() + '?expires=%d&' % expires
    challenge = hashlib.sha256((salt + str(number)).encode()).hexdigest()
    sig = hmac.new(KEY.encode(), challenge.encode(), hashlib.sha256).hexdigest()
    return {'algorithm': 'SHA-256', 'challenge': challenge, 'maxnumber': 50000, 'salt': salt, 'signature': sig}, number


def message(srv, **fields):
    status, ch = srv.request('GET', '?challenge')
    assert status == 200, (status, ch)
    body = {'kind': 'bug', 'message': 'Der Knopf fehlt.', 'source': 'app', 'lang': 'de', 'altcha': payload(ch, solve(ch))}
    body.update(fields)
    return body


def main():
    root = tempfile.mkdtemp(prefix='tg-feedback-')
    srv = Server(root)
    try:
        data = os.path.join(root, 'data')
        srv.write_config(data)

        # Aufgabe im ALTCHA-Format
        status, ch = srv.request('GET', '?challenge')
        check('challenge 200', status == 200, status)
        check('challenge fields', set(ch) == {'algorithm', 'challenge', 'maxnumber', 'salt', 'signature'}, ch)
        check('challenge salt expiry', re.fullmatch(r'[0-9a-f]{24}\?expires=\d{10}&', ch.get('salt', '')) is not None
              and 590 <= int(ch['salt'].split('=')[1][:-1]) - time.time() <= 601, ch.get('salt'))
        check('challenge signature', ch.get('signature') == hmac.new(KEY.encode(), ch['challenge'].encode(), hashlib.sha256).hexdigest())

        # Lösen und senden
        number = solve(ch)
        check('solve', number is not None)
        body = {'kind': 'bug', 'message': 'Beim Export fehlt die Ebene «Hintergrund».', 'email': 'anna@example.org', 'source': 'app',
                'lang': 'de', 'system': {'version': '0.95', 'build': '4711', 'os': 'Windows 11', 'language': 'de', 'perspective': 'Simple'},
                'altcha': payload(ch, number)}
        status, r = srv.request('POST', '', body)
        check('post ok', status == 200 and r.get('ok') is True and r.get('code') == 'ok', (status, r))
        mail = open(srv.mail, encoding='utf-8').read() if os.path.exists(srv.mail) else ''
        check('mail subject', 'Subject: TANGENTA-Feedback: Fehler (Programm)' in mail, mail[:300])
        check('mail reply-to', 'Reply-To: anna@example.org' in mail and 'From: TANGENTA <noreply@tangenta.ch>' in mail)
        check('mail system info', 'Version: 0.95' in mail and 'Build: 4711' in mail and 'Perspektive: Simple' in mail)
        stored = os.listdir(os.path.join(data, 'messages'))
        check('stored json', len(stored) == 1 and json.load(open(os.path.join(data, 'messages', stored[0]), encoding='utf-8'))['email']
              == 'anna@example.org', stored)
        rate_files = os.listdir(os.path.join(data, 'rate'))
        check('ip stored only as hash', len(rate_files) == 1 and re.fullmatch(r'[0-9a-f]{64}', rate_files[0]) is not None
              and '127.0.0.1' not in open(os.path.join(data, 'rate', rate_files[0])).read())

        # Dasselbe mit dem Skript des Webformulars (feedback.js als Worker), wenn Node.js da ist
        node = shutil.which('node')
        if node:
            status, chj = srv.request('GET', '?challenge')
            js = ("const vm=require('vm'),fs=require('fs');const out=[];const ctx={TextEncoder,crypto:globalThis.crypto,Promise,Math,"
                  "self:{postMessage:m=>console.log(JSON.stringify(m))}};vm.createContext(ctx);"
                  "vm.runInContext(fs.readFileSync(process.argv[1],'utf8'),ctx);ctx.self.onmessage({data:JSON.parse(process.argv[2])});")
            out = subprocess.run([node, '-e', js, os.path.join(SITE, 'feedback.js'), json.dumps(chj)], capture_output=True, text=True, timeout=60)
            got = json.loads(out.stdout.strip() or '{}').get('number')
            check('feedback.js solver', got == solve(chj), out.stderr[-300:])
            status, r = srv.request('POST', '', dict(body, altcha=payload(chj, got)))
            check('feedback.js solution accepted', status == 200 and r.get('ok') is True, (status, r))
        else:
            print('SKIP  feedback.js solver (kein node)')

        # Wiederholung derselben Lösung
        status, r = srv.request('POST', '', body)
        check('replay rejected', status == 409 and r.get('code') == 'challenge_used', (status, r))

        # Abgelaufen
        ch2, n2 = forged(int(time.time()) - 5)
        status, r = srv.request('POST', '', dict(body, altcha=payload(ch2, n2)))
        check('expired rejected', status == 403 and r.get('code') == 'challenge_expired', (status, r))

        # Falsche Signatur
        status, ch3 = srv.request('GET', '?challenge')
        status, r = srv.request('POST', '', dict(body, altcha=payload(ch3, solve(ch3), signature='0' * 64)))
        check('bad signature rejected', status == 403 and r.get('code') == 'challenge_invalid', (status, r))
        # Falsche Zahl
        status, ch4 = srv.request('GET', '?challenge')
        status, r = srv.request('POST', '', dict(body, altcha=payload(ch4, (solve(ch4) + 1) % 50000)))
        check('wrong number rejected', status == 403 and r.get('code') == 'challenge_invalid', (status, r))
        # Ziffern zwischen Salz und Zahl verschoben (Ablaufdatum verlängern)
        ch5, n5 = forged(int(time.time()) + 300, 12)
        spliced = dict(ch5, salt=ch5['salt'] + '1')  # gleiche Zeichenfolge Salz+Zahl, gleicher Hash und gleiche Signatur
        status, r = srv.request('POST', '', dict(body, altcha=payload(spliced, 2)))
        check('salt splicing rejected', status == 403 and r.get('code') == 'challenge_invalid', (status, r))

        # Honigtopf
        status, r = srv.request('POST', '', message(srv, homepage='http://spam.example'))
        check('honeypot rejected', status == 400 and r.get('code') == 'rejected', (status, r))
        # Links
        status, r = srv.request('POST', '', message(srv, message='a https://a.example b http://b.example c www.c.example'))
        check('links limit', status == 400 and r.get('code') == 'too_many_links', (status, r))
        status, r = srv.request('POST', '', message(srv, message='Siehe https://a.example und https://b.example'))
        check('two links ok', status == 200 and r.get('ok') is True, (status, r))
        # Länge, E-Mail, Art
        status, r = srv.request('POST', '', message(srv, message='x' * 5001))
        check('length limit', status == 400 and r.get('code') == 'message_too_long', (status, r))
        status, r = srv.request('POST', '', message(srv, message='ä' * 5000))
        check('5000 umlauts ok', status == 200, (status, r))
        status, r = srv.request('POST', '', message(srv, email='kein-mail\r\nBcc: x@example.org'))
        check('invalid email', status == 400 and r.get('code') == 'invalid_email', (status, r))
        status, r = srv.request('POST', '', message(srv, kind='spam'))
        check('invalid kind', status == 400 and r.get('code') == 'invalid_kind', (status, r))
        status, r = srv.request('POST', '', message(srv, message='   '))
        check('empty message', status == 400 and r.get('code') == 'message_empty', (status, r))
        # Webformular: Mindestzeit
        status, r = srv.request('POST', '', message(srv, source='web'))
        check('web too fast', status == 400 and r.get('code') == 'too_fast', (status, r))
        status, r = srv.request('GET')
        check('get without challenge 405', status == 405 and r.get('code') == 'method_not_allowed', (status, r))

        # Begrenzung: 5 je IP und Stunde (frischer Datenordner)
        srv.write_config(os.path.join(root, 'data-rate'), rate_limit=5)
        codes = [srv.request('POST', '', message(srv))[0] for _ in range(6)]
        check('rate limit', codes == [200] * 5 + [429], codes)

        # Ohne Konfiguration
        os.remove(srv.config)
        status, r = srv.request('GET', '?challenge')
        check('no config 503 (challenge)', status == 503 and r.get('code') == 'not_configured', (status, r))
        status, r = srv.request('POST', '', {'kind': 'bug'})
        check('no config 503 (post)', status == 503 and r.get('code') == 'not_configured', (status, r))
        # Platzhalter der Vorlage zählt als nicht eingerichtet
        shutil.copy(os.path.join(SITE, 'feedback-config.sample.php'), srv.config)
        status, r = srv.request('GET', '?challenge')
        check('sample config 503', status == 503, (status, r))
    finally:
        srv.stop()
        shutil.rmtree(root, ignore_errors=True)
    print('Totals: %d passed, %d failed' % (PASSES, len(FAILS)))
    return 1 if FAILS else 0


if __name__ == '__main__':
    sys.exit(main())
