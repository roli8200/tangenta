# Files, Import, Export, and Printing

This chapter describes which file formats TANGENTA reads and writes, and how you save, export, output as PDF, print, and impose documents for printing.

## File formats {#formats}

| Format | Open / Import | Export |
|---|---|---|
| VEK (TANGENTA document) | yes | Save |
| CDR, CMX | yes | CDR (version 16/X6 and 13/X3) |
| PDF | yes | yes |
| AI (Adobe Illustrator) | yes | yes |
| SVG | yes | yes |
| EPS, PS | yes (via Ghostscript) | EPS |
| DXF | yes | yes |
| PNG, JPEG, TIFF, WebP, BMP, GIF | yes | yes |
| PSD, PCX | yes | yes |
| ICO | yes | yes |
| Camera raw data (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | yes | |
| HTML | | yes |
| TTF (font glyphs) | | yes |

### Opening and importing {#import}

- **File > Open …** (`Ctrl+O`) opens a file as a separate document. Vector files (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) get a new document in their page size; each page of the file becomes a page of the document. Images open in a new A4 document.
- **File > Import …** (`Ctrl+I`) places one or more files into the current document. A vector file arrives as a group on the current page. If it has several pages (for example a PDF), the **Import Pages** dialog asks which ones: **All pages**, **Only page:** or **Pages from:** … **to** …. A single page goes onto the current page, several pages become new pages after it; existing content stays unchanged (see [Import Pages](#dlg-import-pages)).

If a TANGENTA file contains the same object number more than once (for example from a script that generates files), TANGENTA makes the numbers unique when opening it. References such as text on path, clones, and connectors then point to the object on the same page. A message states how many numbers and references were adjusted; check the document and save it. Text on path only follows a path on the same page or on the master page.

Vector files are read as editable curves and text. If fonts used in the file are missing, TANGENTA asks whether to substitute them or convert them to curves (see [Font substitution when opening](06-text.md#dlg-font-match)).

| Format | Notes |
|---|---|
| PDF, AI | TANGENTA reads PDF and PDF-compatible AI files directly; older AI files via Ghostscript. |
| EPS, PS | are converted to PDF via Ghostscript and then read |
| SVG | including files from Inkscape |
| DXF | drawings from CAD programs |
| Images | see [Bitmaps](08-bitmaps.md) |

### Import Pages {#dlg-import-pages}

If you import a file with several pages (PDF, AI, CDR …) with **File > Import …**, the **Import Pages** dialog asks: "‹File› has n pages. Which ones should be imported?"

| Choice | Effect |
|---|---|
| **All pages** | each page of the file becomes a new page after the current one |
| **Only page:** | one page; it arrives as a group on the current page |
| **Pages from:** … **to** … | a range; several pages arrive as new pages after the current one |

If the file should become a document of its own, open it with **File > Open …** instead of importing it.

### CDR and CMX files {#cdr}

TANGENTA opens CDR and CMX files directly, without any additional program. It imports curves, fills (including fountain fills and mesh fills), outlines, transparency, frame contents (as SuperClip in TANGENTA), text, layers, and all pages.

When exporting, choose between **CDR – vector drawing (version 16, X6)** and **CDR – vector drawing (version 13, X3)** as the file type. Curves, fills, outlines, layers, and pages are written.

## Place Page {#dlg-place-page}

With **Insert > Place Page …** (also under **Edit**) you put a page of this or another TANGENTA document on the current page as a **linked object**, similar to a placed file in a layout program. The object shows the page with all its objects as vectors and follows it automatically: if you change the source page, the object changes with it.

1. Choose **This document** or **Other file:** and, with **Browse …**, a document (.vek).
2. Choose the page in the list of thumbnails. Pages that would show themselves (for example the current page) are locked.
3. **Place** puts the page at its original size in the middle of the current page.

You can move, scale, rotate and skew the object like any other; the content is distorted along with it. In the [Object Manager](11-seiten-ebenen.md#docker-objects) it is called, for example, "Page 3 from flyer.vek".

**Property bar** (object selected):

| Element | Effect |
|---|---|
| Source | file name or "This document"; red if the source is missing (the tooltip shows the full path) |
| Page list | shows another page of the same source (one undo step) |
| Clip to the page | on: the frame is the source page; off: the frame is the bounding box of the content |
| Include master page objects | also shows the objects of the source's master page (default: on) |
| **Edit source** | this document: jumps to the source page; other file: opens it in TANGENTA. Double-clicking the object does the same |
| **Update** | reloads the source file |
| **Unlink** | replaces the object with a group of editable copies of the source objects, in the same place and at the same size; if the content extends beyond the frame, a SuperClip clips it as before. One undo step |

The fill and outline of the object act as the background and border line of the placed page; a newly placed page has neither.

**Other files:** The path is saved relative to the document (plus the absolute path as a fallback); if you move both files together, the link is kept. TANGENTA watches the file: when you save it (also from within TANGENTA), TANGENTA reloads the placed page; if the document is not in front at that moment, at the latest when you switch back to it. The document remembers the last seen state of the source. **If the file is missing**, the object shows this state with an orange "File missing" warning sign; the status bar reports it when the document is opened, and so does the preflight under **Share as PDF**. If the page is missing in the source, a red cross appears.

**Self-reference:** A page cannot show itself, neither directly nor via other pages or files (A shows B, B shows A). TANGENTA refuses this when placing; if such a loop already exists in a file, the object stays empty and carries the warning sign "Page shows itself".

**Languages:** If the source page has language versions (see [Multilingual documents](11-seiten-ebenen.md#languages)), the object shows the version in the language that the document is currently showing or outputting; if there is none, the original. Page numbers and text variables on the source page show the values of their own document.

**Output:** PDF, SVG, printing and the other exports output the placed page as vectors, and text stays text (as in the rest of the document). **Collect for output** copies linked documents as well.

## Saving

- **File > Save** (`Ctrl+S`) saves in TANGENTA format `.vek`.
- **File > Save As …** (`Ctrl+Shift+S`) saves under a new name.

TANGENTA files (`.vek`) are ZIP archives; inserted images are stored in them unchanged. Under **Tools > Options > Workspace > Save**, turn on **Make backup copy on save**.

On Windows, you can set `.vek` files to open in TANGENTA when you double-click them under **Tools > Options > Global > Filters > Associate**.

## Templates {#templates}

> **Workflow:** Step by step under [Creating and sharing a template](18-ablaeufe.md#workflow-template).

A template (extension **.vte**) is a document from which you create new documents again and again: letterhead, a calendar, a flyer with a fixed layout. It behaves like a Word template:

- **File > Save as Template …** stores a copy of the document as a template in your **own template folder** (default "TANGENTA-Vorlagen" under Documents), with a preview image of the first page. A subfolder becomes a category in the template dialog. The open document keeps its name.
- **File > New from Template …** (also on the start page) opens the [template dialog](#dlg-templates). It turns the chosen template into a **new, untitled document**; the template itself stays unchanged. A double-click on a .vte file in Explorer also gives a new document.

### The template dialog {#dlg-templates}

The **New from template** dialog (heading "Choose a template"):

| Part | Effect |
|---|---|
| Categories on the left | **All templates**, the categories (subfolders of the template folders, e.g. Flyers, Invitations, Business cards) and **My templates** |
| **Search …** at the top right | filters the templates by the search text |
| Tiles | the templates with preview images; your own templates are marked "my template". A double-click opens the template as a new document |
| Line at the bottom | which folders the templates come from (for all users and your own, as links) and where to set the folders (**Tools > Options … > Global > Templates**) |
| **Browse …** | picks a template (.vte) or drawing (.vek) from another folder |
| **New document** | opens the highlighted template as a new document |

If there are no templates yet, a note explains how to create your own with **File > Save as Template …**.

### Templates in several languages

The bundled templates are available in German, English, French and Italian; you choose which languages are installed during installation (see [Installation](01-erste-schritte.md)). For this, the template folder contains a subfolder per language with the language code (`de`, `en`, `fr`, `it`, as well as `es`, `pt`, `zh`), and the categories inside it. The template dialog shows only the templates in the language of the user interface; if there are none, the English ones, otherwise the German ones. Subfolders with any other name are ordinary categories, so your own templates always appear.

A document created from a template remembers its language: date fields write months and weekdays in this language, hyphenation follows it (in documents without their own [language versions](11-seiten-ebenen.md#languages)), and the payment part of the [QR-bill](07-effekte.md#dlg-qrbill) with receipt is in this language.

### Template folders {#template-folders}

TANGENTA reads templates from two folders, both set under **Tools > Options … > Global > Templates**:

| Folder | Default | Contents |
|---|---|---|
| **Global** (for all users) | `C:\ProgramData\Tangenta\Vorlagen` | the bundled templates (installed by Setup) and company templates from IT; only administrators may write |
| **Own** (local, per user) | `Documents\TANGENTA-Vorlagen` | your own templates |

IT can also set the folders through the registry or group policies, for example a network drive with company templates:

| Key | Value | Meaning |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | global folder for all users (Setup writes the default) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1`: this folder always applies, the field in the options is locked; `0` (default): the user's choice comes first |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | global folder chosen by the user (TANGENTA writes it when it is changed in the options) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | the user's own template folder |

Order for the global folder: IT setting with priority, otherwise the user's choice (options or HKCU), otherwise the IT setting without priority, otherwise `C:\ProgramData\Tangenta\Vorlagen`. An update of TANGENTA only replaces the bundled templates; added ones are kept.

#### Linux and macOS {#template-folders-linux-mac}

| System | Global folder (default) | IT setting |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (package **tangenta-templates**) | file `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (included in the package) | the same file `/etc/tangenta/tangenta.ini` of the computer |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` ("Templates" part of the installer package) | profile or file `ch.tangenta.Tangenta.plist` |

On Linux the packages only create the empty folder `/etc/tangenta`; **without** `tangenta.ini` every user can choose the global folder in the options. If IT wants to set it, it creates (as root) this file:

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/company/tangenta-templates
# 1 (default): this folder always applies, the field in the options is locked
# 0: only a suggestion, the user's choice comes first
GlobalTemplateFolderHasPriority=1
```

- If `GlobalTemplateFolderHasPriority` is missing, `1` applies: whoever creates the file sets the folder. `0` or `false` turns it into a mere suggestion.
- If `GlobalTemplateFolder` is empty or the file is missing, the user's choice or the default from the table applies.
- The Flatpak reads the computer's file read-only (inside the sandbox at `/run/host/etc/tangenta/tangenta.ini`). The folder must be visible to the Flatpak, i.e. lie in the home folder, under `/media` or `/run/media`; otherwise grant access with `flatpak override --filesystem=<folder>:ro ch.tangenta.Tangenta`.
- TANGENTA reads the file when the options or the template dialog open; no restart is needed.

On macOS the same keys `GlobalTemplateFolder` (text) and `GlobalTemplateFolderHasPriority` (number or yes/no, default 1) apply at the top level of the settings for `ch.tangenta.Tangenta`. TANGENTA first reads a deployed configuration profile (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM), otherwise `/Library/Preferences/ch.tangenta.Tangenta.plist`, created for example with:

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Company/TANGENTA-Templates"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

On Linux and macOS TANGENTA remembers the user's choice only in its own settings (no registry).

#### Working with templates

- **Save** asks for a name the first time (suggestion: the name of the template) and writes an ordinary document. The template itself stays unchanged.
- **Date fields:** Write fields in square brackets in the template and TANGENTA fills in today's date when you open it: **[YYYY]** year (2027), **[YY]** (27), **[YYYY+1]** next or **[YYYY-1]** previous year (e.g. for New Year cards in December), **[MM]** month (03), **[M]** (3), **[MMM]** month name (March), **[DD]** day (06), **[D]** (6), **[DDDD]** weekday (Saturday), **[HH]** hour (09), **[H]** (9), **[mm]** minute, **[ss]** second. Upper and lower case matter (**[MM]** month, **[mm]** minute). Month and weekday names are in the language of the page. Example: "London, [D] [MMM] [YYYY]". In the template itself the fields stay as they are.
- To change a template, create a document from it, adjust it, and store it with **Save as Template …** under the same name.

Under **Tools > Options … > Workspace > General**, **On TANGENTA startup: New Document from Template** starts right away with the choice of a template.

## Exporting {#dlg-export}

> **Workflow:** Step by step under [Exporting for the web and social media](18-ablaeufe.md#workflow-web).

**File > Export …** (`Ctrl+E`) writes the document or the selection to another format.

1. In the file dialog, choose the **file type** and the name. If you do not type an extension, TANGENTA adds the one for the selected type. TANGENTA remembers the folder and format.
2. Depending on the format, an **Export – …** dialog with settings follows.
3. Click **Export**.

![Export – PNG dialog with resolution, width, and height](img/dlg-export.png)

**Selected Objects Only** outputs only the selection (a rectangle around the selected objects). If something is selected, the checkbox is already checked. The size of the area in mm is shown below it.

### Vector formats

| Format | Notes |
|---|---|
| **SVG – Scalable Vector Graphics** | for websites and other vector programs |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | The format cannot represent transparency, shadows, blur, or lenses. These areas are inserted together with what lies beneath them as an image in exactly their shape; everything opaque stays vector. You choose the resolution for this under **Rasterize transparencies at:**. |
| **DXF – AutoCAD** | for CAD, lasers, and plotters; transparency as with EPS |
| **CDR – vector drawing** | version 16 (X6) or 13 (X3), see [CDR](#cdr) |
| **TTF – TrueType font (selection as glyph)** | see [Export as font glyph](#dlg-export-glyph) |

### Export as font glyph {#dlg-export-glyph}

With the file type **TTF – TrueType font (selection as glyph)**, the selected objects become a glyph of a font, for example a logo or a symbol that you can then type in any program. First select the objects that form the glyph. In the **Export as Font Glyph** dialog, you specify:

| Field | Effect |
|---|---|
| **Font name:** | name of the font; an existing TANGENTA font (the same file) is extended by the glyph |
| **Character:** | the key or character under which the object is placed |
| **Object height:** | in font units; one em has 1000 units, capital letters are about 700 high |
| **Bottom edge (baseline = 0):** | how far above (positive) or below (negative) the baseline the object starts |
| **Left and right spacing:** | empty space next to the glyph |

### Image formats

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD, and PCX:

| Setting | Effect |
|---|---|
| **Resolution** | in dpi; the pixel size results from the area and resolution |
| **Width**, **Height** | in pixels; changing them changes the resolution, the aspect ratio is kept |
| **Color mode:** | **RGB Color (24-bit)**, **Grayscale (8-bit)**, or **Black and White (1-bit)** |
| **Transparent background** | only for formats with transparency (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Quality:** | for JPEG and WebP, 1–100% (default 90%) |

### HTML

**HTML – all pages** as the file type, or **File > Publish to the Web: HTML …**, writes all pages of the document as a web page.

## PDF {#dlg-pdf}

> **Workflow:** Step by step under [Print-ready PDF for the print shop](18-ablaeufe.md#workflow-print-pdf).

You can create a PDF in two ways:

- **File > Share as PDF …**: In the save dialog, choose a preset under **PDF preset:**; **Settings …** opens all settings.
- **File > Export …** with the PDF file type opens the **PDF Settings** dialog directly. If something is selected, the export range is set to **Selection**.

The built-in presets are **Prepress**, **Web**, **Document Distribution**, **Editing**, **PDF/X-1a**, **PDF/X-3**, **Archive (CMYK)**, and **Archive (RGB)**. Use **+** to save the current settings as a custom preset and **−** to delete a custom preset. TANGENTA remembers the last preset used.

![PDF Settings, General tab](img/dlg-pdf.png)

| Tab | Key settings |
|---|---|
| **General** | **Export Range** (**Current Document**, **Selection**, **Current Page**, **Pages:** e.g. `1-3, 5`), **Page Size** (**As defined in TANGENTA** or **Determined by selected objects**), **PDF preset:**, **Compatibility:** (Acrobat 4.0 to 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Color** | **Output colors as:** **Native** (as in the document, RGB), **RGB**, **CMYK**, or **Grayscale**; **Embed color profile: sRGB IEC61966-2.1**; **Preserve document overprints** |
| **Document** | **Author:**, **Keywords:**, **Subject:**, **Optimize for fast web view**, **Include hyperlinks** ([links](04-objekte.md#links) clickable; off for PDF/X), **Generate bookmarks** (one per page with its name), **Generate thumbnails**, **On start, display:**, **Encoding** ASCII 85 or Binary, **Accessibility**: **Report images without alt text** (preflight) |
| **Objects** | **Bitmap Compression** (None, ZIP, JPEG with JPEG quality), **Bitmap Downsampling** for color, grayscale, and monochrome, **Compress text and line art**, **Export all text as curves**, **Embed fonts in document**, **Embed Base 14 fonts**, **Subset fonts**, **Render complex fills as bitmaps** (for older imagesetters) |
| **Prepress** | **Bleed limit:** in mm, **Printer's Marks**: **Crop marks**, **Registration marks**, **File information**, **Densitometer scales**. With bleed or marks, the PDF page becomes larger; the final format (TrimBox) and bleed (BleedBox) are stored in the PDF. |
| **Security** | **Password to open the document**, **Permissions password**, **Printing allowed:**, **Changes allowed:**, **Enable copying of text, images and other content** |
| **No Issues** / **Issues** | Preflight: lists possible problems with an explanation. **Don't check again** turns it off. If it reports errors, TANGENTA asks before writing the file. For bitmaps below 150 dpi (CMYK and PDF/X), it states the lowest resolution and suggests [Increase Resolution with AI](08-bitmaps.md#dlg-ai-upscale) as the remedy. |

Some settings require Ghostscript: CMYK and grayscale output, PDF/X, PDF/A-2b, password protection, author and keywords, bookmarks, thumbnails, and fast web view. If Ghostscript is missing, TANGENTA still writes the PDF and reports what is missing. Preflight warns you beforehand.

## Printing {#dlg-print}

> **Workflow:** Step by step under [Printing on your own printer](18-ablaeufe.md#workflow-print).

- **File > Print …** (`Ctrl+P`) opens the system print dialog. You can print all pages, the current page, or a range of pages.
- **File > Print Preview …** shows the pages before printing, see below.

Under **Tools > Options > Global > Print**, you specify whether only the current page is printed by default. Under **Driver Compatibility**, **Printer can adjust document page sizes** determines how the page is placed on the paper: without this option, the sheet is centered on the paper and reduced if necessary. Text is always printed as curves.

Labels and layouts such as "Book" from the document options are distributed across the sheets when printing.

### Print Preview {#dlg-print-preview}

**File > Print Preview …** shows the pages as they will be printed (all pages, or only the current one if **Print only the current page by default** is switched on under **Tools > Options … > Global > Print**). The bar at the top is the system's print preview: fit page or fit width, zoom, portrait and landscape, paging through the pages, page setup and printing. Labels and layouts such as "Book" appear on their sheets as when printing.

For print and export, 3D objects are rendered at the resolution of the output and clipped sharply with their outline as a vector path; see [3D in print and export](07-effekte.md#print-3d).

## Labels {#labels}

> **Workflow:** Step by step under [Business cards and labels on one sheet](18-ablaeufe.md#workflow-step-repeat).

For label sheets (address labels, name badges, stickers), switch to **Labels** under **Tools > Options … > Document > Label** and choose the sheet by manufacturer and name in the **Label types** list. On the right, a preview shows the sheet with all labels.

- With **OK**, each page of the document becomes the size of one label. Design one page per label. [Print merge](#dlg-print-merge) does not distribute its records across labels; it outputs each page on a separate sheet.
- When printing, each page goes onto the next label of the sheet; when the sheet is full, a new one begins.
- **Customize Label …** lets you enter the dimensions yourself, see below. The sheet is then called "Custom".
- **Normal Paper** switches back: each page is printed as a whole sheet again.

### Customize Label {#dlg-label-custom}

If your sheet is missing from the list or the printer prints offset, enter the dimensions yourself with **Customize Label …** under **Tools > Options … > Document > Label** (pre-filled with the chosen sheet):

| Field | Effect |
|---|---|
| **Label width (mm):**, **Label height (mm):** | size of one label; each page becomes this size |
| **Columns:**, **Rows:** | how many labels side by side and one below the other on a sheet |
| **Left margin (mm):**, **Top margin (mm):** | distance of the first label from the left or top edge of the sheet; this compensates for a printer that prints offset |
| **Column gap (mm):**, **Row gap (mm):** | gap between the labels |

The preview on the options page shows the sheet with all labels.

If the same design is to appear several times on normal paper or card without creating a page for each copy, use the layout **Repeat the layout (e.g. business cards)** in [imposition](#dlg-imposition).

## Print merge {#dlg-print-merge}

> **Workflow:** Step by step under [Print merge](18-ablaeufe.md#workflow-print-merge).

Print merge prints a document several times with changing details, for example name badges, invitations or vouchers.

1. Write placeholders in your texts, for example "Dear {FirstName} {Name}". Field names are enclosed in curly braces { }. Placeholders in the quotation marks « » from older documents still work.
2. Create a data table as a CSV file, for example in a spreadsheet. The first row contains the field names (FirstName, Name …), every further row one record. TANGENTA recognises the separator (semicolon, comma, tab) by itself.
3. Choose **File > Print merge …** and **Open data table …**.
4. With **Preview record:** or a click in the table, the drawing area shows what a record looks like. **Show placeholders** shows the fields again.
5. If needed, limit the output under **Records:**, for example "1-3, 7". Empty means all.
6. **Save as PDF …** writes all records into one PDF (each record with all pages), **Print …** sends them to the printer.

The dialog shows which placeholders the document contains and which of them have no column in the table. Placeholders without a column stay unchanged.

## Collect for output {#collect-output}

> **Workflow:** Step by step under [Collecting files for handover](18-ablaeufe.md#workflow-collect).

**File > Collect for output …** puts everything a print shop or another computer needs into a new folder "‹Name› – Output" in the chosen target folder:

- a copy of the document (.vek) and a PDF of all pages,
- in the folder "Fonts", the font files of all fonts used in the document,
- in the folder "Images", the images in their original form,
- in the folder "Linked documents", the documents that [placed pages](#dlg-place-page) come from; the copy of the document points to these files,
- the report "Output-Info.txt" with page sizes, fonts, images and their effective resolution.

Fonts without a font file and images below 200 dpi are reported at the end and in the report. For images that are too small, the message names **Bitmaps > Increase Resolution with AI …** as the remedy (see [Increase Resolution with AI](08-bitmaps.md#dlg-ai-upscale)).

> **Warning:** Check the licence of a font before passing on font files.

## Imposition {#dlg-imposition}

> **Workflows:** Step by step under [Which layout for what](18-ablaeufe.md#workflow-imposition), [Saddle-stitched booklet](18-ablaeufe.md#workflow-booklet), [8-page signature](18-ablaeufe.md#workflow-signature) and [Business cards and labels on one sheet](18-ablaeufe.md#workflow-step-repeat).

**File > Imposition …** arranges the pages on larger sheets for printing, for example for a booklet or for several business cards on one sheet. On the right, you see a preview of each sheet with front and back.

<!-- Image: Imposition with a booklet on landscape A4 and crop marks -->

| Setting | Meaning |
|---|---|
| **Layout:** | **Prepare for print (final format + bleed)**, **Booklet – saddle stitching (2 pages per sheet side)**, **8-page signature – right-angle fold (4 pages per sheet side)**, **Multiple-up (pages in sequence)**, **Repeat the layout (e.g. business cards)**, **Single pages (with bleed and marks)** |
| **Paper:** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid, or **Custom** with your own width and height |
| **Pages:** | which pages of the document (from … **to** …) |
| **Duplex flip:** | **on the short edge** or **on the long edge**, matching how the printer turns the sheet in duplex printing (booklet and signature only). For a booklet on landscape A4: short edge. |
| **Signatures:** | **nested (saddle stitch)** or **stacked (perfect binding)** (8-page signature only) |
| **Columns / rows:** | number of copies per sheet; **auto** fits as many as possible (multiple-up, repeat the layout) |
| **Spacing:** | between the copies; for signatures, the head trim |
| **Bleed:** | margin printed beyond the final format |
| **Fill missing bleed (mirror the page edge)** | Where nothing reaches beyond the page edge, the outermost edge of the page is mirrored into the bleed. This way no white edge remains after trimming, even if images and areas end exactly at the page edge. Whatever really reaches beyond the edge takes precedence. |
| **Creep:** | The pages of the inner sheets move toward the spine so that they do not shift outward after folding (booklet and signature only). |
| **Marks:** | **Crop Marks**, **Fold Marks**, **File Information** |

Below the preview, TANGENTA describes the result and, for booklets and signatures, how to gather, fold, and staple the sheets after printing.

**Print …** prints the imposed sheets; **Save as PDF …** writes them to a PDF file. As with **Share as PDF**, the save window offers a **PDF preset:**; **Settings …** opens the PDF settings, for example for CMYK, PDF/X or **Export all text as curves** (**Objects** tab). The imposition determines the export range, bleed and marks, so **Export Range**, **Page Size** and the **Prepress** tab are not shown there.

### Prepare for print {#print-ready}

> **Workflow:** Step by step under [Print-ready PDF for the print shop](18-ablaeufe.md#workflow-print-pdf).

Print shops usually want the data as a PDF in the **final format plus bleed**: for an A3 calendar with 2 mm bleed, each PDF page is 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). After printing, it is trimmed to the final format.

1. Open **File > Imposition …** and choose **Prepare for print (final format + bleed)** under **Layout**.
2. Set the **Bleed**, for example **2 mm** (TANGENTA suggests 2 mm). TANGENTA turns crop marks and file information off, because print shops usually do not want them.
3. **Size:** **Original size** if the document already has the final format; otherwise, for example, **To A3** to enlarge A4 pages to A3.
4. Leave **Fill missing bleed (mirror the page edge)** on if photos or areas end exactly at the page edge.
5. **Save as PDF …** – the suggested name is "… – print-ready.pdf".

The PDF contains the final format (TrimBox) and the bleed (BleedBox) for each page so that the print shop trims correctly. The paper format does not matter here: each page becomes its own PDF sheet.

> **Tip:** In the "Simple" perspective, **File > Download … > PDF for the print shop** does the same in one step: bleed from the context bar (otherwise 3 mm), missing bleed mirrored, Prepress preset. See [Download](21-einfach.md#simple-download).
