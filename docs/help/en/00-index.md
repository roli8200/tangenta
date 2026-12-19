# TANGENTA Help

Welcome to TANGENTA. This help explains how to draw, design, edit images, and print or share your work with the program.

## What is TANGENTA? {#about}

TANGENTA is a free vector graphics program for Windows, macOS, and Linux. It is made for everyone who works with classic vector graphics: menus, shortcuts, dockers, and tools are where you expect them. `F6` draws a rectangle, `Ctrl+Q` converts to curves, `G` starts the interactive fill.

If you just want to design a flyer, an invitation or a social media post quickly, choose the **Simple** perspective: templates, shapes, text and photos with a few clicks, and **File > Download …** by purpose. The full user interface is called **Advanced**; you can switch at any time at the top right next to the menus (see [Working in Simple](21-einfach.md)).

- **Drawing and shapes**: rectangle, ellipse, polygon, star, spiral, freehand, Bézier, artistic media, perfect shapes, tables, charts, dimensions, and connectors; node editing, weld, trim, knife, and eraser.
- **Fill, outline, and effects**: fountain fills, patterns, textures, mesh fill, blend, contour, extrude, envelope, shadow, transparency, lens, and SuperClip.
- **Text**: artistic and paragraph text, linked frames, text on a path, baseline grid, and spell check.
- **Images**: import up to camera raw data, image corrections, bitmap effects, SuperTrace (convert bitmaps to vectors), AI image editing, increasing resolution with AI, and cutouts.
- **AI Assistant**: describes, draws, and operates TANGENTA in your document.
- **Files**: native `.vek` format; opens CDR, CMX, PDF, AI, SVG, EPS, and DXF; exports PDF, SVG, EPS, DXF, CDR, and the common image formats.

TANGENTA is free software under the GNU General Public License, version 3. You may use it without license fees on as many computers as you like, including at work.

### About TANGENTA {#dlg-about}

**Help > About TANGENTA …** shows the splash screen and below it:

- the installed version of TANGENTA, the Qt version and the operating system (you need this information when you report a bug),
- the license (GNU General Public License, version 3) and the publisher,
- links to **tangenta.ch** and the **Source code on GitHub**.

**Close** (or `Esc`) closes the window. To check whether there is a newer version, use **Help > Check for New Version …**.

### Send feedback {#dlg-feedback}

**Help > Send feedback …** sends a message straight to the TANGENTA team, with no mail program and no account:

1. Choose the **Type**: **Error**, **Wish**, **Praise** or **Question**.
2. Write your **Message** (at most 5000 characters). For an error it helps to say what you did, what happened and what you expected.
3. Enter your address under **Email** if you would like a reply. The field is optional.
4. **Include version, build and Windows version** is turned on; the interface language and the perspective are added. **What is sent** unfolds exactly these details. Without the check mark only your text is sent.
5. Click **Send**. Before sending, TANGENTA solves a small computing task (about a second); it replaces a captcha.

If sending fails (no connection, server unreachable), the dialog names the reason. **Copy text** puts the message on the clipboard, **Open email** opens your mail program with a ready message to info@intersoft-networks.ch. The same form is on the website: https://tangenta.ch/feedback.html. What happens to your message is explained at https://tangenta.ch/datenschutz.html#feedback.

![TANGENTA main window with a poster being edited](img/main-window.png)

## How this help is organized

The chapters build on each other. If you are new, start with the first two or go straight to [Working in Simple](21-einfach.md). If you want to complete a specific task, such as printing a booklet or creating a PDF for the print shop, the chapter [Step by Step](18-ablaeufe.md) takes you through each workflow from start to finish.

This help is available in German, English, French, Italian, Spanish, Portuguese, and Chinese. The language follows the user interface language you set under **View > Language**.

| Chapter | Contents |
|---|---|
| [Getting Started](01-erste-schritte.md) | Installation, first document, page size, saving, opening, undo |
| [The User Interface](02-oberflaeche.md) | Main window, bars, dockers, color palette, view, zoom, multiple documents, clipboard |
| [Tools](03-werkzeuge.md) | all tools in the toolbox |
| [Editing Objects](04-objekte.md) | select, transform, order, align, group, shape, edit curves, charts |
| [Fill and Outline](05-fuellung-kontur.md) | fills, outlines, colors, color palette |
| [Text](06-text.md) | artistic text, paragraph text, baseline grid, spell check |
| [Effects](07-effekte.md) | blend, contour, extrude, envelope, shadow, transparency, lens, SuperClip, and more |
| [Bitmaps](08-bitmaps.md) | import and adjust images, bitmap effects, SuperTrace, AI image editing, cutouts |
| [AI Assistant](09-ki.md) | AI Assistant and AI accounts |
| [Image Search](10-bildersuche.md) | find and insert free photos and icons |
| [Pages and Layers](11-seiten-ebenen.md) | pages, master page, layers, Object Manager, guidelines, grid |
| [Files](12-dateien.md) | formats, import and export, CDR, PDF, printing, imposition |
| [Customizing](13-anpassen.md) | options, custom toolbars, shortcuts, language, interface size |
| [Scripts](14-skripte.md) | automate tasks with JavaScript |
| [Shortcuts](15-tastenkuerzel.md) | all shortcuts by area |
| [Frequently Asked Questions](16-fragen.md) | answers to common questions and help with problems |
| [CI and Projects](17-ci-projekte.md) | corporate identity as a CI package, cascade Customer → Project → Publication, locks, signing, projects, CI check |
| [Step by Step](18-ablaeufe.md) | workflows from A to Z: printing, print-ready PDF, booklet and imposition, multilingual documents, print merge, templates, books, cutouts, tracing, handing over files, web, flyer in "Simple", upscaling images, chart from Excel |
| [Bitmap Effects in Detail](19-bitmap-effekte.md) | every effect and correction dialog with all fields |
| [Options in Detail](20-optionen.md) | every page of the Options dialog with all fields |
| [Working in Simple](21-einfach.md) | the "Simple" and "Advanced" perspectives, start page, sidebar with templates, elements, text, photos, brand, AI and layers, context bar, editing images, pages, resize, download |

### Opening the help

- Press `F1` or choose **Help > Help Contents** to open this help in the program. `F1` jumps straight to the right place: to the dialog that is open, to the docker you are working in, or otherwise to the selected tool.
- Dialogs have a small **?** button at the top right, and dockers have one in the title bar next to the undock and close buttons ("Help for this dialog" or "Help for this docker"). A click opens the help for exactly this window. Messages, progress displays and the file selection have no such button, nor does a floating docker on Windows and macOS (it then has the system's window frame); there, `F1` helps. While a dialog is open, the help window belongs to it and closes with it.
- **Help > TANGENTA on the Web (tangenta.ch)** opens the website with features, download, and tutorials.
- **Help > About TANGENTA …** shows the installed version.

### Conventions in this help

- Menu commands appear in bold with an arrow: **File > Save** means: menu "File", command "Save".
- Keys appear like this: `Ctrl+Z`, `Shift`, `Alt`, `F1`. On macOS, `Ctrl` usually corresponds to the Command key `⌘`.
- Notes are highlighted as Tip or Caution.

## Tutorial videos

Video tutorials on YouTube show step by step how to create logos, flyers, patterns, and lettering in TANGENTA. The videos are spoken in German and have an English audio track, which YouTube selects according to your language settings.

To get started:

- [Video: TANGENTA basics for beginners – all important tools in one course](https://www.youtube.com/watch?v=Gho-_xoUqXM)
- [Video: TANGENTA – free vector graphics for Windows and Linux (introduction)](https://www.youtube.com/watch?v=TQNrNcHEbmg)
- [Video: The Pick tool – scale, mirror, rotate, skew, duplicate](https://www.youtube.com/watch?v=NiArYGaMrtI)
- [Video: Logo design for beginners: a monogram with flair](https://www.youtube.com/watch?v=uUS2I5sUQF8)

Program features:

- [Video: Managing multiple pages – Pages docker and Multi-Page View](https://www.youtube.com/watch?v=snarzYb2rqY)
- [Video: Image Search: find free photos and icons, set up API keys](https://www.youtube.com/watch?v=gYRQ35fvKL0)
- [Video: Setting up and using AI in TANGENTA – logo, text, and photo on request](https://www.youtube.com/watch?v=38FLp_RBsBg)
- [Video: Bitmap effects at a glance: 8 effects on one photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

All videos, sorted by category, are on the Tutorials page: https://tangenta.ch/tutorials.html

To the YouTube channel: https://www.youtube.com/channel/UCaCO4A6aae508OXRuN7OF1g
