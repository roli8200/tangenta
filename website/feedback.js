/* tangenta.ch – Feedback-Formular (eigenes Skript, GPLv3 wie TANGENTA, keine fremden Dienste).
 * Arbeitsnachweis nach dem ALTCHA-Schema (altcha.org): feedback.php?challenge liefert {algorithm, challenge, maxnumber,
 * salt, signature}; gesucht ist die Zahl n ≤ maxnumber mit SHA-256(salt + n) == challenge. Die Suche läuft in einem
 * Worker (dieselbe Datei), die Lösung geht als Base64-JSON im Feld «altcha» mit der Nachricht an feedback.php. */
(function () {
  'use strict';

  function hexBytes(hex) {
    var out = new Uint8Array(hex.length / 2);
    for (var i = 0; i < out.length; i++) out[i] = parseInt(hex.substr(i * 2, 2), 16);
    return out;
  }

  // Sucht in Blöcken zu 1000 parallel gerechneten Hashes; null, wenn keine Zahl passt
  function solvePow(c) {
    var enc = new TextEncoder(), target = hexBytes(c.challenge), max = c.maxnumber, start = 0, block = 1000;
    function same(buffer) {
      var a = new Uint8Array(buffer);
      for (var i = 0; i < 32; i++) if (a[i] !== target[i]) return false;
      return true;
    }
    function step() {
      if (start > max) return Promise.resolve(null);
      var end = Math.min(max, start + block - 1), jobs = [];
      for (var n = start; n <= end; n++) jobs.push(crypto.subtle.digest('SHA-256', enc.encode(c.salt + n)));
      return Promise.all(jobs).then(function (hashes) {
        for (var i = 0; i < hashes.length; i++) if (same(hashes[i])) return start + i;
        start = end + 1;
        return step();
      });
    }
    return step();
  }

  // Als Worker geladen: nur rechnen
  if (typeof document === 'undefined') {
    self.onmessage = function (e) {
      solvePow(e.data).then(function (n) { self.postMessage({ number: n }); }, function () { self.postMessage({ number: null }); });
    };
    return;
  }

  var form = document.getElementById('feedback-form');
  if (!form || !window.fetch || !window.crypto || !crypto.subtle) return;
  var T = JSON.parse(form.getAttribute('data-texts') || '{}');
  var endpoint = form.getAttribute('action');
  var lang = form.getAttribute('data-lang') || 'de';
  function $(id) { return document.getElementById(id); }
  var message = $('fb-message'), email = $('fb-email'), count = $('fb-count'), system = $('fb-system'), status = $('fb-status'),
      send = $('fb-send'), fallback = $('fb-fallback'), honeypot = $('fb-homepage');
  var pending = null;   // Promise der vorbereiteten Lösung
  var MAX = 5000, MIN_FILL = 3200, STALE = 9 * 60 * 1000;

  function systemInfo() { return { browser: navigator.userAgent.slice(0, 300), page: lang }; }
  $('fb-system-text').textContent = T.browser + ': ' + systemInfo().browser + '\n' + T.page + ': ' + lang;

  function updateCount() {
    var n = message.value.trim().length;
    count.textContent = n + ' / ' + MAX;
    count.classList.toggle('over', n > MAX);
  }
  message.addEventListener('input', updateCount);
  updateCount();

  function show(text, error) {
    status.textContent = text || '';
    status.classList.toggle('error', !!error);
  }

  function solve(c) {
    return new Promise(function (resolve) {
      var worker = null;
      try { worker = new Worker(form.getAttribute('data-worker')); } catch (e) { worker = null; }
      if (!worker) { solvePow(c).then(resolve); return; }
      worker.onmessage = function (e) { worker.terminate(); resolve(e.data.number); };
      worker.onerror = function () { worker.terminate(); solvePow(c).then(resolve); };
      worker.postMessage({ salt: c.salt, challenge: c.challenge, maxnumber: c.maxnumber });
    });
  }

  // Aufgabe holen und lösen, sobald jemand das Formular benutzt (beim Absenden ist sie meist schon fertig)
  function prepare() {
    if (pending) return pending;
    var fetched = Date.now();
    pending = fetch(endpoint + '?challenge', { headers: { Accept: 'application/json' }, cache: 'no-store' })
      .then(function (r) {
        return r.json().catch(function () { return {}; }).then(function (j) {
          if (!r.ok || !j.challenge) throw { code: j.code || 'http_' + r.status, status: r.status };
          return j;
        });
      })
      .then(function (c) {
        return solve(c).then(function (n) {
          if (n === null) throw { code: 'unsolved', status: 0 };
          return { c: c, number: n, fetched: fetched, took: Date.now() - fetched };
        });
      });
    pending.catch(function () { pending = null; });
    return pending;
  }
  form.addEventListener('focusin', function () { prepare(); }, { once: true });

  function kindName() {
    var checked = form.querySelector('input[name=kind]:checked');
    return checked ? checked.nextElementSibling.textContent : '';
  }
  function plainText() {
    var text = 'TANGENTA-Feedback: ' + kindName() + ' (' + T.source + ')\n\n' + message.value.trim() + '\n';
    if (email.value.trim()) text += '\nE-Mail: ' + email.value.trim() + '\n';
    return text;
  }

  function failed(code, httpStatus) {
    var text;
    if (code === 'network') text = T.offline;
    else if (code === 'rate_limited') text = T.rate_limited;
    else if (code === 'invalid_email') text = T.invalid_email;
    else if (code === 'too_many_links') text = T.too_many_links;
    else if (code === 'message_empty' || code === 'message_too_long') text = T.empty;
    else if (/^challenge|^unsolved$|^too_fast$/.test(code)) text = T.challenge;
    else if (code === 'not_configured' || httpStatus === 503) text = T.unavailable;
    else text = T.error.replace('{code}', code || httpStatus);
    show(text, true);
    var body = plainText();
    if (body.length > 1800) body = body.slice(0, 1800) + ' […]';
    $('fb-mail').href = 'mailto:info@intersoft-networks.ch?subject=' + encodeURIComponent('TANGENTA-Feedback: ' + kindName() + ' (' + T.source + ')')
      + '&body=' + encodeURIComponent(body.slice(body.indexOf('\n') + 2));
    fallback.hidden = false;
  }

  $('fb-copy').addEventListener('click', function () {
    var done = function () { show(T.copied, false); };
    if (navigator.clipboard && navigator.clipboard.writeText) {
      navigator.clipboard.writeText(plainText()).then(done, function () { message.select(); });
    } else {
      message.select();
    }
  });

  form.addEventListener('submit', function (ev) {
    ev.preventDefault();
    var text = message.value.trim();
    if (!text || text.length > MAX) { show(T.empty, true); message.focus(); return; }
    if (email.value.trim() && !email.checkValidity()) { show(T.invalid_email, true); email.focus(); return; }
    send.disabled = true;
    fallback.hidden = true;
    show(T.checking, false);
    prepare().then(function (s) {
      if (Date.now() - s.fetched > STALE) { pending = null; return prepare(); }
      return s;
    }).then(function (s) {
      // feedback.php verlangt eine kurze Mindestzeit ab der Aufgabe; meist ist sie längst vorbei
      var wait = Math.max(0, MIN_FILL - (Date.now() - s.fetched));
      return new Promise(function (resolve) { setTimeout(function () { resolve(s); }, wait); });
    }).then(function (s) {
      show(T.sending, false);
      var body = {
        kind: (form.querySelector('input[name=kind]:checked') || {}).value || 'bug', message: text, email: email.value.trim(),
        source: 'web', lang: lang, homepage: honeypot.value,
        altcha: btoa(JSON.stringify({ algorithm: s.c.algorithm, challenge: s.c.challenge, number: s.number, salt: s.c.salt,
                                      signature: s.c.signature, took: s.took }))
      };
      if (system.checked) body.system = systemInfo();
      pending = null; // jede Lösung gilt nur einmal
      return fetch(endpoint, { method: 'POST', headers: { 'Content-Type': 'application/json', Accept: 'application/json' },
                               body: JSON.stringify(body) })
        .then(function (r) { return r.json().catch(function () { return {}; }).then(function (j) { j.httpStatus = r.status; return j; }); });
    }).then(function (j) {
      if (j.ok) {
        form.hidden = true;
        var done = $('fb-done');
        done.hidden = false;
        done.focus();
        return;
      }
      failed(j.code, j.httpStatus);
    }, function (err) {
      pending = null;
      failed(err && err.code ? err.code : 'network', err && err.status ? err.status : 0);
    }).then(function () { send.disabled = false; });
  });
})();
