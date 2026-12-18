<?php
// Vorlage für die Einstellungen von feedback.php. NICHT in public_html ablegen und NIE mit echtem Schlüssel einchecken
// (das Repo ist öffentlich). Auf dem Server z. B. als /home/roli8200/feedback-config.php mit Rechten 600 anlegen;
// ein anderer Ort geht über die Umgebungsvariable FEEDBACK_CONFIG oder die PHP-Konstante FEEDBACK_CONFIG.
// Schlüssel erzeugen: php -r 'echo bin2hex(random_bytes(32)), "\n";'
return [
    // Empfänger der Rückmeldungen
    'recipient' => 'empfaenger@example.org',
    // HMAC-SHA256-Schlüssel für die Aufgaben (mindestens 32 Zeichen; mit «CHANGE» gilt der Dienst als nicht eingerichtet)
    'hmac_key' => 'CHANGE-ME-64-HEX-CHARACTERS',
    // Datenordner ausserhalb von public_html: used/ (verbrauchte Lösungen), rate/ (Zähler je IP-Hash), messages/ (JSON)
    'data_dir' => '/home/BENUTZER/feedback-data',
    // Absender der Mail (From und Envelope)
    'sender' => 'noreply@tangenta.ch',
    // Obergrenze der Zahl im Arbeitsnachweis (200000: im Mittel rund 100000 SHA-256-Rechnungen, im Browser unter 1 s)
    'max_number' => 200000,
    // Nachrichten je IP-Adresse und Stunde
    'rate_limit' => 5,
    // Mindestzeit in Sekunden zwischen Abruf der Aufgabe und Absenden im Webformular
    'min_fill_seconds' => 3,
    // Aufbewahrung der JSON-Dateien in messages/ in Tagen (Datenschutzerklärung: 12 Monate)
    'retention_days' => 365,
    // Nur für Tests: Mails in diese Datei schreiben statt mail() aufzurufen
    'mail_file' => '',
    // Versand per SMTP direkt an den Mailserver (leer = PHP mail()); Port 25 mit STARTTLS, Anmeldung nur falls nötig
    'smtp_host' => 'mail.thurdata.ch',
    'smtp_port' => 25,
    'smtp_tls' => 'starttls',
    'smtp_user' => '',
    'smtp_pass' => '',
    'smtp_helo' => 'tangenta.ch',
];
