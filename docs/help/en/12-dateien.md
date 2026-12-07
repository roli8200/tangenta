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

### Opening and importing

- **File > Open …** (`Ctrl+O`) opens a file as a separate document. Vector files (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) get a new document in their page size; each page of the file becomes a page of the document. Images open in a new A4 document.
- **File > Import …** (`Ctrl+I`) places one or more files into the current document. A vector file arrives as a group on the current page.

If a TANGENTA file contains the same object number more than once (for example from a script that generates files), TANGENTA makes the numbers unique when opening it. References such as text on path, clones, and connectors then point to the object on the same page. A message states how many numbers and references were adjusted; check the document and save it. Text on path only follows a path on the same page or on the master page.

Vector files are read as editable curves and text. If fonts used in the file are missing, TANGENTA asks whether to substitute them or convert them to curves (see [Font substitution when opening](06-text.md#dlg-font-match)).

| Format | Notes |
|---|---|
| PDF, AI | TANGENTA reads PDF and PDF-compatible AI files directly; older AI files via Ghostscript. |
| EPS, PS | are converted to PDF via Ghostscript and then read |
| SVG | including files from Inkscape |
| DXF | drawings from CAD programs |
| Images | see [Bitmaps](08-bitmaps.md) |

### CorelDRAW files (CDR, CMX) {#cdr}

TANGENTA opens CDR and CMX files directly, without any additional program. It imports curves, fills (including fountain fills and mesh fills), outlines, transparency, PowerClip contents (as SuperClip in TANGENTA), text, layers, and all pages.

When exporting, choose between **CDR – vector drawing (version 16, X6)** and **CDR – vector drawing (version 13, X3)** as the file type. Curves, fills, outlines, layers, and pages are written.

## Saving

- **File > Save** (`Ctrl+S`) saves in TANGENTA format `.vek`.
- **File > Save As …** (`Ctrl+Shift+S`) saves under a new name.

TANGENTA files (`.vek`) are ZIP archives; inserted images are stored in them unchanged. Under **Tools > Options > Workspace > Save**, turn on **Make backup copy on save**.

On Windows, you can set `.vek` files to open in TANGENTA when you double-click them under **Tools > Options > Global > Filters > Associate**.

## Templates {#templates}

A template (extension **.vte**) is a document from which you create new documents again and again: letterhead, a calendar, a flyer with a fixed layout. It behaves like a Word template:

- **File > Save as Template …** stores a copy of the document as a template in your **own template folder** (default "TANGENTA-Vorlagen" under Documents), with a preview image of the first page. A subfolder becomes a category in the template dialog. The open document keeps its name.
- **File > New from Template …** (also on the start page) opens the **template dialog**: categories on the left (Flyers, Invitations, Business cards …, plus "All templates" and "My templates"), the templates as tiles with preview images on the right, a search box at the top. A double-click or **New document** opens a **new, untitled document** with the template's content; the template itself stays unchanged. **Browse …** picks a template or drawing from another folder. A double-click on a .vte file in Explorer also gives a new document.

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
| **TTF – TrueType font (selection as glyph)** | The selected objects become a glyph of a font. You specify **Font name:**, **Character:**, **Object height:**, **Bottom edge (baseline = 0):**, and **Left and right spacing:** in font units (one em = 1000 units). An existing TANGENTA font is extended. |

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

You can create a PDF in two ways:

- **File > Share as PDF …**: In the save dialog, choose a preset under **PDF preset:**; **Settings …** opens all settings.
- **File > Export …** with the PDF file type opens the **PDF Settings** dialog directly. If something is selected, the export range is set to **Selection**.

The built-in presets are **Prepress**, **Web**, **Document Distribution**, **Editing**, **PDF/X-1a**, **PDF/X-3**, **Archive (CMYK)**, and **Archive (RGB)**. Use **+** to save the current settings as a custom preset and **−** to delete a custom preset. TANGENTA remembers the last preset used.

![PDF Settings, General tab](img/dlg-pdf.png)

| Tab | Key settings |
|---|---|
| **General** | **Export Range** (**Current Document**, **Selection**, **Current Page**, **Pages:** e.g. `1-3, 5`), **Page Size** (**As defined in TANGENTA** or **Determined by selected objects**), **PDF preset:**, **Compatibility:** (Acrobat 4.0 to 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Color** | **Output colors as:** **Native** (as in the document, RGB), **RGB**, **CMYK**, or **Grayscale**; **Embed color profile: sRGB IEC61966-2.1**; **Preserve document overprints** |
| **Document** | **Author:**, **Keywords:**, **Subject:**, **Optimize for fast web view**, **Generate bookmarks** (one per page with its name), **Generate thumbnails**, **On start, display:**, **Encoding** ASCII 85 or Binary |
| **Objects** | **Bitmap Compression** (None, ZIP, JPEG with JPEG quality), **Bitmap Downsampling** for color, grayscale, and monochrome, **Compress text and line art**, **Export all text as curves**, **Embed fonts in document**, **Embed Base 14 fonts**, **Subset fonts**, **Render complex fills as bitmaps** (for older imagesetters) |
| **Prepress** | **Bleed limit:** in mm, **Printer's Marks**: **Crop marks**, **Registration marks**, **File information**, **Densitometer scales**. With bleed or marks, the PDF page becomes larger; the final format (TrimBox) and bleed (BleedBox) are stored in the PDF. |
| **Security** | **Password to open the document**, **Permissions password**, **Printing allowed:**, **Changes allowed:**, **Enable copying of text, images and other content** |
| **No Issues** / **Issues** | Preflight: lists possible problems with an explanation. **Don't check again** turns it off. If it reports errors, TANGENTA asks before writing the file. |

Some settings require Ghostscript: CMYK and grayscale output, PDF/X, PDF/A-2b, password protection, author and keywords, bookmarks, thumbnails, and fast web view. If Ghostscript is missing, TANGENTA still writes the PDF and reports what is missing. Preflight warns you beforehand.

## Printing {#dlg-print}

- **File > Print …** (`Ctrl+P`) opens the system print dialog. You can print all pages, the current page, or a range of pages.
- **File > Print Preview …** shows the pages before printing.

Under **Tools > Options > Global > Print**, you specify whether only the current page is printed by default. Under **Driver Compatibility**, **Printer can adjust document page sizes** determines how the page is placed on the paper: without this option, the sheet is centered on the paper and reduced if necessary. Text is always printed as curves.

Labels and layouts such as "Book" from the document options are distributed across the sheets when printing.

## Print merge {#dlg-print-merge}

Print merge prints a document several times with changing details, for example name badges, invitations or vouchers.

1. Write placeholders in your texts, for example "Dear {FirstName} {Name}". Field names are enclosed in curly braces { }. Placeholders in the quotation marks « » from older documents still work.
2. Create a data table as a CSV file, for example in a spreadsheet. The first row contains the field names (FirstName, Name …), every further row one record. TANGENTA recognises the separator (semicolon, comma, tab) by itself.
3. Choose **File > Print merge …** and **Open data table …**.
4. With **Preview record:** or a click in the table, the drawing area shows what a record looks like. **Show placeholders** shows the fields again.
5. If needed, limit the output under **Records:**, for example "1-3, 7". Empty means all.
6. **Save as PDF …** writes all records into one PDF (each record with all pages), **Print …** sends them to the printer.

The dialog shows which placeholders the document contains and which of them have no column in the table. Placeholders without a column stay unchanged.

## Collect for output {#collect-output}

**File > Collect for output …** puts everything a print shop or another computer needs into a new folder "‹Name› – Output" in the chosen target folder:

- a copy of the document (.tng) and a PDF of all pages,
- in the folder "Fonts", the font files of all fonts used in the document,
- in the folder "Images", the images in their original form,
- the report "Output-Info.txt" with page sizes, fonts, images and their effective resolution.

Fonts without a font file and images below 200 dpi are reported at the end and in the report.

> **Warning:** Check the licence of a font before passing on font files.

## Imposition {#dlg-imposition}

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

**Print …** prints the imposed sheets; **Save as PDF …** writes them to a PDF file.

### Prepare for print {#print-ready}

Print shops usually want the data as a PDF in the **final format plus bleed**: for an A3 calendar with 2 mm bleed, each PDF page is 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). After printing, it is trimmed to the final format.

1. Open **File > Imposition …** and choose **Prepare for print (final format + bleed)** under **Layout**.
2. Set the **Bleed**, for example **2 mm** (TANGENTA suggests 2 mm). TANGENTA turns crop marks and file information off, because print shops usually do not want them.
3. **Size:** **Original size** if the document already has the final format; otherwise, for example, **To A3** to enlarge A4 pages to A3.
4. Leave **Fill missing bleed (mirror the page edge)** on if photos or areas end exactly at the page edge.
5. **Save as PDF …** – the suggested name is "… – print-ready.pdf".

The PDF contains the final format (TrimBox) and the bleed (BleedBox) for each page so that the print shop trims correctly. The paper format does not matter here: each page becomes its own PDF sheet.
