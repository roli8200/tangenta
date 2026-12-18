<?php
// TANGENTA-Feedback (ROKA 18.12.2026): nimmt Rückmeldungen aus dem Programm (Hilfe › Feedback senden …) und vom
// Formular feedback.html an, schickt sie per mail() und legt sie als JSON-Datei ab.
//
//   GET  feedback.php?challenge   Aufgabe für den Arbeitsnachweis, kompatibel mit ALTCHA (altcha.org):
//                                 {algorithm: "SHA-256", challenge, maxnumber, salt, signature}
//                                 challenge = SHA-256(salt + Zahl), signature = HMAC-SHA256(Schlüssel, challenge);
//                                 das Salz trägt das Ablaufdatum («…?expires=<Unix-Zeit>&», 10 Minuten).
//   POST feedback.php             JSON oder Formular: kind, message, email, source (app|web), lang, system, altcha
//                                 (Base64 von {algorithm, challenge, number, salt, signature}), homepage (Honigtopf)
//
// Antworten immer JSON {ok, code}; Codes siehe fail()-Aufrufe. Die Einstellungen (Empfänger, HMAC-Schlüssel,
// Datenordner) liegen AUSSERHALB von public_html: Umgebungsvariable FEEDBACK_CONFIG, sonst Konstante
// FEEDBACK_CONFIG, sonst /home/roli8200/feedback-config.php. Vorlage: feedback-config.sample.php.

declare(strict_types=1);

ini_set('display_errors', '0');
error_reporting(E_ALL);

const FEEDBACK_TTL = 600;          // Gültigkeit einer Aufgabe in Sekunden (wie ALTCHA expires)
const FEEDBACK_MAX_CHARS = 5000;   // Länge der Nachricht
const FEEDBACK_MAX_LINKS = 2;
const FEEDBACK_KINDS = ['bug' => 'Fehler', 'wish' => 'Wunsch', 'praise' => 'Lob', 'question' => 'Frage'];
const FEEDBACK_SOURCES = ['app' => 'Programm', 'web' => 'Webseite'];
const FEEDBACK_SYSTEM_LABELS = ['version' => 'Version', 'build' => 'Build', 'os' => 'Betriebssystem', 'language' => 'Sprache',
    'perspective' => 'Perspektive', 'browser' => 'Browser', 'page' => 'Seite'];

function respond(int $status, array $body): void
{
    http_response_code($status);
    header('Content-Type: application/json; charset=utf-8');
    header('Cache-Control: no-store');
    header('X-Content-Type-Options: nosniff');
    echo json_encode($body, JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES);
    exit;
}

function fail(int $status, string $code): void
{
    respond($status, ['ok' => false, 'code' => $code]);
}

set_exception_handler(function (Throwable $e): void {
    error_log('feedback.php: ' . $e->getMessage());
    fail(500, 'server_error');
});

function load_config(): ?array
{
    $path = getenv('FEEDBACK_CONFIG');
    if (!is_string($path) || $path === '') {
        $path = defined('FEEDBACK_CONFIG') ? (string)constant('FEEDBACK_CONFIG') : '/home/roli8200/feedback-config.php';
    }
    if (!is_file($path) || !is_readable($path)) {
        return null;
    }
    $config = include $path;
    if (!is_array($config)) {
        return null;
    }
    $key = (string)($config['hmac_key'] ?? '');
    $dir = (string)($config['data_dir'] ?? '');
    $to = (string)($config['recipient'] ?? '');
    // Platzhalter der Vorlage oder zu kurzer Schlüssel: nicht betriebsbereit
    if (strlen($key) < 32 || str_contains($key, 'CHANGE') || $dir === '' || !filter_var($to, FILTER_VALIDATE_EMAIL)) {
        return null;
    }
    foreach (['', '/used', '/rate', '/messages'] as $sub) {
        if (!is_dir($dir . $sub) && !@mkdir($dir . $sub, 0700, true) && !is_dir($dir . $sub)) {
            return null;
        }
    }
    $config += ['max_number' => 200000, 'rate_limit' => 5, 'min_fill_seconds' => 3, 'retention_days' => 365, 'mail_file' => '',
        'sender' => 'noreply@tangenta.ch', 'smtp_host' => '', 'smtp_port' => 25, 'smtp_tls' => 'starttls', 'smtp_user' => '',
        'smtp_pass' => '', 'smtp_helo' => 'tangenta.ch'];
    return $config;
}

function utf8_length(string $s): int
{
    return function_exists('mb_strlen') ? mb_strlen($s, 'UTF-8') : (int)preg_match_all('/./su', $s);
}

function clean_line(string $s, int $max): string
{
    $s = preg_replace('/[\x00-\x1F\x7F]+/u', ' ', $s) ?? '';
    $s = trim($s);
    return utf8_length($s) > $max ? (function_exists('mb_substr') ? mb_substr($s, 0, $max, 'UTF-8') : substr($s, 0, $max)) : $s;
}

// Abgelaufene Einträge entfernen (Lösungen, Zähler, Nachrichten nach der Aufbewahrungsfrist)
function prune(array $config): void
{
    $now = time();
    foreach (glob($config['data_dir'] . '/used/*') ?: [] as $f) {
        if (@filemtime($f) < $now - FEEDBACK_TTL - 60) {
            @unlink($f);
        }
    }
    foreach (glob($config['data_dir'] . '/rate/*') ?: [] as $f) {
        if (@filemtime($f) < $now - 3600) {
            @unlink($f);
        }
    }
    $keep = max(1, (int)$config['retention_days']) * 86400;
    foreach (glob($config['data_dir'] . '/messages/*.json') ?: [] as $f) {
        if (@filemtime($f) < $now - $keep) {
            @unlink($f);
        }
    }
}

// --- Aufgabe -------------------------------------------------------------------------------------------------------

function make_challenge(array $config): array
{
    $max = max(1000, (int)$config['max_number']);
    $salt = bin2hex(random_bytes(12)) . '?expires=' . (time() + FEEDBACK_TTL) . '&';
    $number = random_int(0, $max);
    $challenge = hash('sha256', $salt . $number);
    return ['algorithm' => 'SHA-256', 'challenge' => $challenge, 'maxnumber' => $max, 'salt' => $salt,
        'signature' => hash_hmac('sha256', $challenge, (string)$config['hmac_key'])];
}

// Prüft die Lösung; gibt [Fehlercode|null, challenge, Ausgabezeit] zurück
function verify_solution(array $config, $payload): array
{
    if (is_string($payload)) {
        $decoded = base64_decode($payload, true);
        $payload = $decoded === false ? null : json_decode($decoded, true);
    }
    if (!is_array($payload)) {
        return ['challenge_missing', '', 0];
    }
    $algorithm = $payload['algorithm'] ?? '';
    $challenge = $payload['challenge'] ?? '';
    $salt = $payload['salt'] ?? '';
    $signature = $payload['signature'] ?? '';
    $number = $payload['number'] ?? null;
    if (is_string($number) && preg_match('/^(0|[1-9][0-9]{0,9})$/', $number)) {
        $number = (int)$number;
    }
    if ($algorithm !== 'SHA-256' || !is_string($challenge) || !preg_match('/^[0-9a-f]{64}$/', $challenge)
        || !is_string($signature) || !is_string($salt) || !is_int($number) || $number < 0 || $number > (int)$config['max_number']) {
        return ['challenge_invalid', '', 0];
    }
    // Festes Format des Salzes: das «&» am Ende verhindert, dass Ziffern der Zahl ins Ablaufdatum rutschen
    if (!preg_match('/^[0-9a-f]{24}\?expires=([0-9]{10})&$/', $salt, $m)) {
        return ['challenge_invalid', '', 0];
    }
    if (!hash_equals(hash('sha256', $salt . $number), $challenge)
        || !hash_equals(hash_hmac('sha256', $challenge, (string)$config['hmac_key']), $signature)) {
        return ['challenge_invalid', '', 0];
    }
    $expires = (int)$m[1];
    if ($expires < time() || $expires > time() + FEEDBACK_TTL + 5) {
        return ['challenge_expired', '', 0];
    }
    if (is_file($config['data_dir'] . '/used/' . $challenge)) {
        return ['challenge_used', '', 0];
    }
    return [null, $challenge, $expires - FEEDBACK_TTL];
}

// --- Begrenzung je Anschluss (nur ein gesalzener Hash der IP-Adresse wird gespeichert) -------------------------------

function rate_limited(array $config): bool
{
    $ip = (string)($_SERVER['REMOTE_ADDR'] ?? '');
    $file = $config['data_dir'] . '/rate/' . hash_hmac('sha256', 'ip:' . $ip, (string)$config['hmac_key']);
    $fh = fopen($file, 'c+');
    if ($fh === false) {
        return false;
    }
    flock($fh, LOCK_EX);
    $now = time();
    $stamps = json_decode((string)stream_get_contents($fh), true);
    $stamps = array_values(array_filter(is_array($stamps) ? $stamps : [], fn($t) => is_int($t) && $t > $now - 3600));
    $limited = count($stamps) >= max(1, (int)$config['rate_limit']);
    if (!$limited) {
        $stamps[] = $now;
        ftruncate($fh, 0);
        rewind($fh);
        fwrite($fh, json_encode($stamps));
    }
    flock($fh, LOCK_UN);
    fclose($fh);
    return $limited;
}

// --- Nachricht -----------------------------------------------------------------------------------------------------

function read_input(): ?array
{
    $type = strtolower((string)($_SERVER['CONTENT_TYPE'] ?? ''));
    if (str_starts_with($type, 'application/json')) {
        $raw = file_get_contents('php://input', false, null, 0, 64 * 1024);
        $data = json_decode((string)$raw, true);
        return is_array($data) ? $data : null;
    }
    return $_POST ?: null;
}

function system_lines($system): array
{
    if (is_string($system)) {
        $decoded = json_decode($system, true);
        $system = is_array($decoded) ? $decoded : [];
    }
    $lines = [];
    if (is_array($system)) {
        foreach (FEEDBACK_SYSTEM_LABELS as $key => $label) {
            if (isset($system[$key]) && is_scalar($system[$key]) && (string)$system[$key] !== '') {
                $lines[$key] = clean_line((string)$system[$key], 300);
            }
        }
    }
    return $lines;
}

function send_mail(array $config, string $subject, string $body, string $replyTo): bool
{
    $headers = [
        'From: TANGENTA <' . $config['sender'] . '>',
        'MIME-Version: 1.0',
        'Content-Type: text/plain; charset=UTF-8',
        'Content-Transfer-Encoding: 8bit',
        'X-Mailer: TANGENTA-Feedback',
    ];
    if ($replyTo !== '') {
        $headers[] = 'Reply-To: ' . $replyTo;
    }
    $encodedSubject = '=?UTF-8?B?' . base64_encode($subject) . '?=';
    if ((string)$config['mail_file'] !== '') {
        // Tests: Mail in eine Datei statt an mail()
        $text = 'To: ' . $config['recipient'] . "\n" . 'Subject: ' . $subject . "\n" . implode("\n", $headers) . "\n\n" . $body
            . "\n----\n";
        return file_put_contents((string)$config['mail_file'], $text, FILE_APPEND | LOCK_EX) !== false;
    }
    if ((string)$config['smtp_host'] !== '') {
        return smtp_send($config, $encodedSubject, $headers, $body);
    }
    return mail((string)$config['recipient'], $encodedSubject, $body, implode("\r\n", $headers), '-f' . $config['sender']);
}

// Kleiner SMTP-Versand (ROKA 18.12.2026): direkt an den Mailserver statt mail(), denn mail() stellte Adressen der Domains,
// die auch auf diesem Webserver liegen, ins lokale Postfach zu. EHLO, STARTTLS (oder TLS von Anfang an), bei Bedarf
// AUTH LOGIN, eine Nachricht. Fehler gehen nur ins Fehlerprotokoll des Servers, die Antwort bleibt «mail_failed».
function smtp_send(array $config, string $encodedSubject, array $headers, string $body): bool
{
    $host = (string)$config['smtp_host'];
    $port = (int)$config['smtp_port'];
    $tls = (string)$config['smtp_tls'];
    $context = stream_context_create(['ssl' => ['peer_name' => $host, 'verify_peer' => true, 'verify_peer_name' => true]]);
    $fp = @stream_socket_client(($tls === 'tls' ? 'tls://' : 'tcp://') . $host . ':' . $port, $errno, $errstr, 15,
        STREAM_CLIENT_CONNECT, $context);
    if (!$fp) {
        error_log("feedback smtp: connect $host:$port failed: $errstr");
        return false;
    }
    stream_set_timeout($fp, 20);
    $reply = function () use ($fp): string {
        $all = '';
        while (($line = fgets($fp, 1024)) !== false) {
            $all .= $line;
            if (strlen($line) < 4 || $line[3] !== '-') {
                break;
            }
        }
        return $all;
    };
    $step = function (?string $command, array $expect, string $label) use ($fp, $reply): bool {
        if ($command !== null) {
            fwrite($fp, $command . "\r\n");
        }
        $answer = $reply();
        if (!in_array(substr($answer, 0, 3), $expect, true)) {
            error_log('feedback smtp: ' . $label . ' -> ' . trim($answer));
            return false;
        }
        return true;
    };
    $helo = 'EHLO ' . $config['smtp_helo'];
    $ok = $step(null, ['220'], 'greeting') && $step($helo, ['250'], 'EHLO');
    if ($ok && $tls === 'starttls') {
        $ok = $step('STARTTLS', ['220'], 'STARTTLS')
            && stream_socket_enable_crypto($fp, true, STREAM_CRYPTO_METHOD_TLS_CLIENT) === true
            && $step($helo, ['250'], 'EHLO after TLS');
    }
    if ($ok && (string)$config['smtp_user'] !== '') {
        $ok = $step('AUTH LOGIN', ['334'], 'AUTH') && $step(base64_encode((string)$config['smtp_user']), ['334'], 'AUTH user')
            && $step(base64_encode((string)$config['smtp_pass']), ['235'], 'AUTH password');
    }
    $to = (string)$config['recipient'];
    $ok = $ok && $step('MAIL FROM:<' . $config['sender'] . '>', ['250'], 'MAIL FROM')
        && $step('RCPT TO:<' . $to . '>', ['250', '251'], 'RCPT TO') && $step('DATA', ['354'], 'DATA');
    if ($ok) {
        $at = strrchr((string)$config['sender'], '@');
        $domain = $at === false ? 'tangenta.ch' : substr($at, 1);
        $head = array_merge(['Date: ' . date(DATE_RFC2822), 'To: <' . $to . '>', 'Subject: ' . $encodedSubject,
            'Message-ID: <' . bin2hex(random_bytes(12)) . '@' . $domain . '>'], $headers);
        $text = implode("\r\n", $head) . "\r\n\r\n" . preg_replace("/\r?\n/", "\r\n", $body);
        // Punkt am Zeilenanfang verdoppeln (RFC 5321)
        $text = preg_replace('/^\./m', '..', $text);
        fwrite($fp, $text . "\r\n.\r\n");
        $ok = $step(null, ['250'], 'message');
    }
    @fwrite($fp, "QUIT\r\n");
    fclose($fp);
    return $ok;
}

// --- Ablauf --------------------------------------------------------------------------------------------------------

$config = load_config();
if ($config === null) {
    fail(503, 'not_configured');
}
$method = $_SERVER['REQUEST_METHOD'] ?? 'GET';

if ($method === 'GET' && isset($_GET['challenge'])) {
    respond(200, make_challenge($config));
}
if ($method !== 'POST') {
    header('Allow: GET, POST');
    fail(405, 'method_not_allowed');
}

prune($config);
$input = read_input();
if ($input === null) {
    fail(400, 'bad_request');
}
if (rate_limited($config)) {
    fail(429, 'rate_limited');
}
// Honigtopf: Feld ist im Formular unsichtbar, Menschen lassen es leer
if (trim((string)($input['homepage'] ?? '')) !== '') {
    fail(400, 'rejected');
}

[$error, $challenge, $issued] = verify_solution($config, $input['altcha'] ?? null);
if ($error !== null) {
    fail($error === 'challenge_used' ? 409 : 403, $error);
}

$source = (string)($input['source'] ?? 'web');
if (!isset(FEEDBACK_SOURCES[$source])) {
    fail(400, 'invalid_source');
}
// Mindestzeit fürs Ausfüllen des Formulars (gemessen ab der Ausgabe der Aufgabe)
if ($source === 'web' && time() - $issued < (int)$config['min_fill_seconds']) {
    fail(400, 'too_fast');
}
$kind = (string)($input['kind'] ?? '');
if (!isset(FEEDBACK_KINDS[$kind])) {
    fail(400, 'invalid_kind');
}
$message = str_replace(["\r\n", "\r"], "\n", trim((string)($input['message'] ?? '')));
$message = preg_replace('/[\x00-\x08\x0B\x0C\x0E-\x1F\x7F]/u', '', $message);
if ($message === null) {
    fail(400, 'bad_encoding');
}
if ($message === '') {
    fail(400, 'message_empty');
}
if (utf8_length($message) > FEEDBACK_MAX_CHARS) {
    fail(400, 'message_too_long');
}
if (preg_match_all('~(https?://|www\.)~i', $message) > FEEDBACK_MAX_LINKS) {
    fail(400, 'too_many_links');
}
$email = trim((string)($input['email'] ?? ''));
if ($email !== '' && (strlen($email) > 254 || !filter_var($email, FILTER_VALIDATE_EMAIL))) {
    fail(400, 'invalid_email');
}
$lang = preg_match('/^[a-z]{2}(_[A-Z]{2})?$/', (string)($input['lang'] ?? '')) ? (string)$input['lang'] : '';
$system = system_lines($input['system'] ?? null);

// Lösung verbrauchen (x: legt nur an, wenn es sie noch nicht gibt; zwei gleichzeitige Anfragen gewinnt eine)
$used = @fopen($config['data_dir'] . '/used/' . $challenge, 'x');
if ($used === false) {
    fail(409, 'challenge_used');
}
fclose($used);

$id = gmdate('Ymd-His') . '-' . bin2hex(random_bytes(4));
$record = ['id' => $id, 'received' => gmdate('c'), 'kind' => $kind, 'source' => $source, 'lang' => $lang, 'email' => $email,
    'message' => $message, 'system' => $system];
file_put_contents($config['data_dir'] . '/messages/' . $id . '.json',
    json_encode($record, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE | JSON_UNESCAPED_SLASHES), LOCK_EX);

$subject = 'TANGENTA-Feedback: ' . FEEDBACK_KINDS[$kind] . ' (' . FEEDBACK_SOURCES[$source] . ')';
$body = $message . "\n\n-- \n";
$body .= 'Art: ' . FEEDBACK_KINDS[$kind] . "\nQuelle: " . FEEDBACK_SOURCES[$source] . "\n";
$body .= 'E-Mail: ' . ($email !== '' ? $email : '(keine)') . "\n";
if ($lang !== '') {
    $body .= 'Sprache der Seite/Anfrage: ' . $lang . "\n";
}
if ($system) {
    $body .= "\nSystemangaben:\n";
    foreach ($system as $key => $value) {
        $body .= FEEDBACK_SYSTEM_LABELS[$key] . ': ' . $value . "\n";
    }
} else {
    $body .= "\nSystemangaben: nicht mitgesendet\n";
}
$body .= "\nEingang: " . gmdate('Y-m-d H:i:s') . " UTC, Nr. " . $id . "\n";

if (!send_mail($config, $subject, $body, $email)) {
    fail(500, 'mail_failed');
}
respond(200, ['ok' => true, 'code' => 'ok', 'id' => $id]);
