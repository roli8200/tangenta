# Bildersuche

Mit der Bildersuche finden Sie freie Fotos und Symbole in mehreren Online-Archiven und setzen sie direkt ins Dokument ein, mit Urheber und Lizenz im Objektnamen.

## Bildersuche {#dlg-image-search}

Öffnen Sie die Suche mit **Einfügen > Bild aus Suche …** oder **Bitmaps > Bildersuche …**.

<!-- Bild: Bildersuche mit Kacheln, Urheber und Lizenz unter den Bildern -->

### Suchen

1. Beschreiben Sie das Motiv im Suchfeld, nicht den Zweck. Zwei bis drei Wörter genügen, zum Beispiel «Serverschrank». Englische Begriffe bringen oft mehr Treffer.
2. Wählen Sie, ob Sie **Fotos und Symbole**, **Nur Fotos** oder **Nur Symbole** suchen.
3. Kreuzen Sie die Archive an, die gefragt werden sollen.
4. Klicken Sie **Suchen** oder drücken Sie `Enter`. **Mehr laden** holt weitere Treffer.

Ist **nur frei verwendbare** angekreuzt, erscheinen nur Bilder, die Sie einfügen dürfen. Ohne Häkchen zeigt die Suche auch Vorschauen von Getty, iStock, Adobe Stock und Premium-Treffer: Diese helfen beim Finden eines Motivs, einfügen lassen sie sich nicht.

Nach einer Suche über mehrere Archive können Sie die Anzeige unter **Anzeigen** auf einzelne Archive eingrenzen; **Alle** zeigt wieder alles. Die Suche selbst ändert sich dabei nicht.

### Treffer ansehen

- Ein Klick auf eine Kachel zeigt darunter Titel, Archiv, **Urheber**, **Lizenz**, Grösse und die Bedingung der Lizenz sowie einen Link **Seite beim Anbieter**.
- Ein Doppelklick öffnet eine grössere Ansicht, siehe unten.

### Grosse Ansicht {#dlg-image-viewer}

Ein Doppelklick auf eine Kachel öffnet das Bild in einem eigenen Fenster; das Bild passt sich der Fenstergrösse an. Darunter stehen dieselben Angaben wie unter den Kacheln (Titel, Archiv, Urheber, Lizenz).

| Knopf | Wirkung |
|---|---|
| **◀**, **▶** | voriger bzw. nächster Treffer (auch mit den Pfeiltasten links und rechts) |
| **Im Browser öffnen** | zeigt die Seite des Bildes beim Anbieter |
| **Einfügen** | setzt das Bild ins Dokument, wie **Einfügen** in der Bildersuche |
| **Schliessen** | schliesst die Ansicht (auch `Esc`) |

### Einfügen und Auflösung

1. Wählen Sie eine Kachel.
2. Wählen Sie unter **Auflösung**, welche Fassung eingefügt wird. Das Original ist die beste, aber auch die grösste Datei; je nach Archiv gibt es kleinere Stufen. Symbole gibt es teils als **SVG (Vektor)**: Diese kommen als bearbeitbare Kurven ins Dokument.
3. Klicken Sie **Einfügen**.

### Nachweis im Objektnamen

TANGENTA schreibt den Nachweis in den Namen des eingefügten Objekts, zum Beispiel «Matterhorn von Max Muster (Wikimedia Commons, CC BY-SA 4.0)». Sie finden ihn im Objekt-Manager. Die Statusleiste zeigt nach dem Einfügen zusätzlich die Bedingung der Lizenz an.

> **Achtung:** Viele freie Lizenzen verlangen eine Namensnennung. Setzen Sie den Nachweis in Ihr fertiges Werk, wie es die Lizenz verlangt.

[Video: Bildersuche: freie Fotos und Symbole finden, API-Schlüssel einrichten](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Archive und Schlüssel

Einige Archive funktionieren ohne Schlüssel, für die übrigen tragen Sie unter **Extras > Optionen > Global > Bildersuche** je einen API-Schlüssel ein. Der Knopf **Schlüssel …** im Suchdialog führt direkt dorthin. Archive ohne Schlüssel sind im Suchdialog ausgegraut; der Tooltip sagt, woher der Schlüssel kommt.

| Archiv | Schlüssel | Hinweis |
|---|---|---|
| **Wikimedia Commons** | nicht nötig | freie Bilder, meist mit Namensnennungspflicht |
| **Openverse** | nicht nötig | sammelt freie Bilder aus vielen Archiven, darunter Flickr; ohne Schlüssel 20 Suchen je Minute, 200 je Tag |
| **Icons8** | optional | ohne Schlüssel nur kleine PNG (100 Pixel) mit Pflicht-Link auf icons8.com; mit Schlüssel (developers.icons8.com) als SVG |
| **Flaticon** | Magnific-Schlüssel | läuft über die Magnific-Schnittstelle; freie Symbole als SVG mit Namensnennung |
| **Magnific (früher Freepik)** | magnific.com/developers/dashboard | der grösste Katalog; die Schnittstelle wird getrennt vom Abonnement abgerechnet |
| **Pixabay** | im Pixabay-Konto unter «Dokumentation → API» | |
| **Unsplash** | «Access Key» einer Anwendung aus unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | nur Vorschauen mit Wasserzeichen |
| **Getty Images** | developers.gettyimages.com | nur Vorschauen mit Wasserzeichen |
| **iStock** | eigener Schlüssel, Schnittstelle wie Getty | nur Vorschauen mit Wasserzeichen |

Neben jedem Schlüsselfeld prüft **Test** den Schlüssel mit einer kleinen Probesuche, ohne etwas herunterzuladen. Leere Felder bedeuten: Das Archiv wird nicht gefragt. Die Schlüssel bleiben lokal in Ihren Einstellungen und sind auch beim Tippen verdeckt.

> **Tipp:** Auch der [KI-Assistent](09-ki.md#docker-ai) nutzt die Bildersuche, wenn Sie ihn um ein Foto bitten.
