# Architecture

This document describes how TANGENTA is built: the document model, the editor, rendering and the
import and export paths.

## Document model

A tree of `Node` objects, owned solely by the `Document`:

    document
    ├── masterPage      global object tree, visible on every page
    │   └── layer
    │       └── DrawObject …
    └── page …          page-specific object tree
        └── layer
            └── DrawObject …

- `canContain()` defines what may go where (pages only under the root, layers only in pages,
  drawing objects in layers and groups).
- Every node has a stable `NodeId` that is unique within the document. It stays the same across
  undo, redo, saving and loading. Tools and the UI remember ids, never pointers.
- References between nodes (text chain, text on path, clone source, linked effect, connector
  ends) are ids, listed by `serial::referenceKeys()`. Copies (duplicate, paste, duplicate page)
  are serialized with ids and inserted without them, so `Transaction::relinkCopies` points them at
  the copied partners. On load, `serial::repairDuplicateIds()` renumbers duplicate ids and
  reports it through `Document::loadNotice()`.
- Document-wide data (styles, document palette, languages, `doc/layout/…` flags) lives in the
  options of the master page.
- All measurements are in mm, origin at the top left of the page, y pointing down.

## Drawing objects

Object-oriented: everything that can be drawn inherits from `DrawObject`. An object is a base shape
in local coordinates (`localPath()`) plus an affine transformation. Scaling, stretching, rotating and
skewing only change the transformation; a rotated rectangle remains a rectangle with a width and a
height. After rotation, the handles sit on the axis-aligned bounding box, and stretching a rotated
rectangle produces a parallelogram.

A group has no transformation of its own; transformations apply directly to its children.

A new object type needs: a subclass of `DrawObject`, `typeName()`, `localPath()`,
`writeProperties()`/`readProperties()` and an entry in `Serialization.cpp`. Examples beyond the
basic shapes: `table` (`TableObject`), `barcode` (`BarcodeObject`: EAN-13, EAN-8, UPC-A, Code 128,
ITF, drawn with the object's fill), `qrcode`, `qrbill`, `chart` (`ChartObject`), `superclip`, `connector`, `object3d`, `placedpage`.

`DrawObject::path()` is the base shape mapped by the transformation, bent by envelopes and passed
through the live path effects; drawing, hit-testing and export use it, the Shape tool edits the
base shape underneath.

## Undo/redo

No command pattern with hand-written inverses. Every change goes through a `Transaction` and is
recorded as data:

- `insert` records the inserted subtree,
- `remove` the removed subtree together with its position,
- `modify` the properties before and after.

Undo replays this data backwards, redo forwards. It is based on the same serialization as the file
format: what an object does not save, it cannot undo either, and the tests cover both together. A
transaction without `commit()` reverts its changes in the destructor.

Tools do not change the document while dragging. They show a preview and write exactly one undo
step on release. `Document::undoMark()`/`mergeUndo()` merge several transactions into one step.

## File format (.vek)

ZIP container (miniz, in the repo under `third_party/miniz`), `DocumentIO.cpp`:

    mimetype                 application/x-vektoreditor, uncompressed, first entry
    manifest.json            format, format version (still 1) and generator
    document.json            node tree as JSON
    thumbnail.png            first page, rendered at every save (optional)
    images/<sha1>.<ext>      image files unchanged (JPEG stays JPEG), uncompressed
    meshes/<sha1>.obj        meshes of 3D objects
    environments/<sha1>.hdr  HDRI environments of 3D objects

Only referenced pool entries are written (image objects, bitmap patterns, 3D textures, images in
the stored source objects of 3D objects, an embedded page background). Files from newer format
versions are rejected instead of being read halfway. Saving goes through `QSaveFile`, so a
half-written document never ends up on disk. Loading reports progress through `busy::step`.

Templates (`.vte`) use the same container; opening one gives a new, untitled document, and saving
never writes into the template. `src/shell` builds `tangenta-thumbs.dll` without Qt (WIC and miniz over
the Explorer's `IStream`) for both types: an `IThumbnailProvider` (ThumbnailProvider.cpp) that returns
`thumbnail.png` as the thumbnail, and an `IPreviewHandler` (PreviewHandler.cpp) for the preview pane
(Alt+P) that shows it fitted and centered on the Explorer's colors (`IPreviewHandlerVisuals`), or a short
note when a file has no embedded preview; it runs in prevhost.exe at low integrity and only reads the
stream. ShellModule.cpp holds the class factories, the registration and both class IDs, each written once
as text (the binary form comes from `CLSIDFromString`); the setup (`tools/package-windows.ps1`, HKLM) and
`MainWindow::registerThumbnailHandler` (HKCU) use the same IDs, which `tst_tools::explorerHandlerIds`
checks.

## Color

RGB only (sRGB, 8 bits per channel, with opacity). Deviation from the architecture reference: CMYK,
spot colors and separations are not planned. This also removes the need, for now, to separate the
screen renderer from the export renderer. CMYK or grey PDF output and PDF/X/A happen only at
export: Qt writes the pages, Ghostscript converts colours and applies the standard (`PdfExport.h`).

## Rendering

QPainter instead of Skia. It is sufficient for RGB and avoids the elaborate Skia build on both
platforms. The canvas only calls `path()` and `style()`; switching to Skia would stay confined to
`Canvas::paintObject`.

`imagepool` (`ImagePool.h`) holds image data keyed by the SHA-1 of the file; image objects store
only the key, so undo steps and copies stay small and an edited image is a new entry. Only the
encoded file is kept for good: decoded images are a bounded cache, files of old undo states move
to a session folder on disk, and on open images are decoded only on first use. The screen gets the
smallest halving level that covers the displayed size in device pixels; large levels are drawn in
tiles, and levels and tiles are also cached on disk by content.

## License

GPL-3.0-or-later. miniz is licensed under MIT and therefore compatible; TweetNaCl (Ed25519 signatures of CI
packages, `third_party/tweetnacl`) is in the public domain. Loaded at run time, not
linked: ONNX Runtime (MIT) with its WebGPU plugin (MIT), Intel Open Image Denoise (Apache 2.0),
Ghostscript (AGPLv3, combinable under GPLv3 § 13). On Windows ONNX Runtime loads `DirectML.dll`
(Microsoft DirectML licence, not open source); it is not in the packages: the setup, the MSI (`DIRECTML=1`) or, on
request, TANGENTA itself download it from nuget.org (`src/app/DirectMlDownload.h`), and TANGENTA does not call it
itself. Models: BiRefNet and Informative Drawings (MIT), Depth Anything V2 Small
(Apache 2.0), AdaIN weights (MIT), Real-ESRGAN x4plus and General x4v3 (BSD-3-Clause).
Data: the label catalog (`resources/labels/labels.json`, about 1500 sheets of more than 30 makers) is converted from the
gLabels template database (Copyright 2001-2026 Jaye Evins, MIT; `tools/convert-label-templates.py`, licence text in
`resources/labels/LICENSE-glabels-templates.txt`, embedded as `:/labels/`).

## Property bar and object-specific editing

Every object type describes for itself how it is edited: `DrawObject::propertyDescriptors()` returns
a list of `PropertyDescriptor` entries (length, angle, on/off, choice, command) with an icon and a
tooltip; `propertyValue()`/`setPropertyValue()`/`invokeAction()` implement them. The property bar
builds its controls from this list; every change runs as a transaction. A new object type thus gets
its own property bar without the UI having to know about it.

The rectangle is the first example: corner type (round, scalloped, chamfered), four corner radii,
linked or individual. As usual, scaling a rectangle that is not skewed transfers the scaling into
width and height, so that the radii are preserved in mm.

## Guidelines and snapping

Guidelines live on the master page (they apply to all pages), are saved with the document and can be
undone. The `SnapEngine` snaps to object nodes, object centers, object edges, guidelines and the page
edges/center; the snap radius is defined in screen pixels.

## Fills and gradients

`Fill` supports no fill, uniform fills and gradient fills (linear, radial, conical) with any number of
color stops. The gradient axis is relative to the local bounding box of the base shape (0..1), so the
gradient rotates, scales and skews along with the object. `GradientGeometry` translates this axis into
the terms of the classic dialog (angle, edge pad, center offset) and back. The fill is part of `Style`
and therefore applies to every drawing object; the Interactive Fill tool (G) drags the axis directly
on the object.

## Path effects, perspective and masks

`PathEffect` (`PathEffects.h`) is applied in order inside `path()`: roughen, round corners, bend,
pattern along path, mirror and rotational symmetry, and perspective (a projective map from a flat
reference rectangle onto a quad); "Convert to Curves" bakes the result. For symmetry and
perspective drawing the editor attaches an effect to every new shape
(`Editor::setDrawingSymmetry()`, `setDrawingPerspective()`); the perspective plane is a preset
(floor, left or right wall from the page size) or taken from a selected quad, so shapes land on the
plane and stay editable flat. `PerspectiveTool` distorts a single object by four corner handles.

A `SuperClipObject` whose frame is or contains an image clips with the image's opacity, so a
cut-out photo becomes a mask; `cutOut` punches out instead, `frameHidden` uses the frame only as a
mask. Trim, Intersect and Back/Front Minus with images therefore build such a SuperClip instead of
turning the image into a rectangle curve. Trim and Intersect take an optional gap
(`EditorShaping.cpp`): Trim grows the cutting shape like a contour, Intersect shrinks both.

## SuperTrace

`vectorize` (`Vectorizer.h`) has three modes: outline (k-means colour reduction, despeckling,
optional background removal, boundary following along pixel edges, Potrace), centerline (Otsu
threshold, Zhang-Suen thinning, line following, measured stroke width) and contour lines. Adjacent
colour steps that follow an even ramp can become one area with a linear gradient fill. The dialog
computes the preview off the main thread.

## Tables

`TableObject` lives in the local rectangle (0,0)–size with its own column widths and row heights;
cells carry text, formats, per-side border codes, number formats and merges (the top-left cell holds
`rowSpan`/`colSpan`). A viewport (`setWindow`: first row/column, count, fixed header rows and
columns) shows a section of large sheets; positions are computed incrementally and set text is
cached per cell, so typing only re-lays out changed cells.

- `TableFormula.h` evaluates cells starting with `=` for display (German and English function
  names, ranges, Excel-style errors, dates as day numbers since 30.12.1899, number format codes);
  conditional formatting from Excel is kept.
- `SpreadsheetImport.h` reads CSV/TSV, `.xlsx` and `.ods` (miniz and `QXmlStreamReader`) with
  sheet choice, sizes, merges, fonts, fills and borders; formulas it cannot evaluate keep the cached
  result. Tab-separated clipboard text from Excel or Calc becomes a table.
- A linked table keeps its source path and sheet; `MainWindow` watches links with a
  `QFileSystemWatcher` and re-imports after a short delay.

## Charts

`ChartObject` (type `chart`, `src/core/ChartObject.h`) draws a chart from a small table (categories × series, at most
100 × 12) in the local rectangle (0,0)–size; scaling changes the size, not the font (like a table). Kinds: column, bar
(both optionally stacked), line (markers, smooth), area (stacked), pie, donut, progress (one value of a maximum, ring or
bar, big number). Pure steps in `src/core/Chart.h` (`chart::niceTicks`, `stackRanges`, `formatNumber`/`parseNumber`
in the chart's number locale, `pieAngles`, `smoothPath` (monotone cubic), `fromRows`/`toRows` for pasted tables,
`sampleData`, the colour schemes; the first scheme is the CVD-checked default palette).

- **Drawing**: `drawing()` lays out once per change (cached) into shapes (filled paths, stroked lines) and text pieces
  with glyph runs; `chart::paint` draws them, `Canvas::paintObjectSharp` calls it, so screen, print, PDF (text as real
  text), PNG, SVG, EPS go through the normal path, and CDR, DXF and AI get curves per object like every other object.
  Gaps between touching marks are real geometry (no strokes in the surface colour), area fills are opaque tints, so EPS
  and DXF need no transparency flattening.
- **File format**: properties of the object (`chartKind`, `categories`, `series` with `values`, null = empty cell, look
  options, `colors`, `font`, `fontSize`, `locale`, `chartFormat` 1); missing keys take their defaults.
- **Colours**: `colors` is the list per series (pie, donut: per category); `chartui::colorSchemes` offers the CI colours
  (`chart::seriesColorsFrom` drops near-white and grey), the document palette and the built-in schemes.
- **In Kurven umwandeln** (`Editor::convertSelectionToCurves`): one group of curves and artistic texts placed on the
  chart's glyphs, one undo step.
- **UI**: `ChartDialog` («Diagrammdaten …», help id `dlg-chart`): kind thumbnails, data grid (Ctrl+V pastes tables from
  Excel/Calc at the current cell, «Tabelle aus der Zwischenablage übernehmen» replaces all, import of CSV/XLSX/ODS via
  `sheet::read`), look and colour tabs, live preview. Commands `insertChartColumn` … `insertChartProgress` (sample data in
  the middle of the visible page, `chartui::newChart`) and `insertChart` (the dialog) in Bearbeiten › Diagramm, also
  for «Einfach» › Elemente; double-click and the context menu open the data. Property bar: the type descriptors plus
  «Farben» (`PropertyBarChart.cpp`); compact kind `chart` in «Einfach» (Typ, Farben, Legende, Werte, Gestapelt,
  «Daten bearbeiten …»).

## Placed pages

`PlacedPageObject` (type `placedpage`, `PlacedPageObject.h`) shows a page of this or another `.vek`
document as a linked object. Its local coordinates are those of the source page, so the transformation
scales, rotates and skews it like any object; the frame is the page or the bounding box of the content.

- **Resolving** (`placed::resolve`) takes the document the object lies in and its file: an empty path
  means that document, otherwise the path relative to the document, then the absolute one. A path that
  leads back to the open document means the open document, not the saved file. The page follows the
  active language (`Document::variant`).
- **Other files** are loaded by `placed::refresh` into a session cache per file (reloaded when the
  modification time or size changes); painting and `placed::resolveAll` never touch the disk.
  `MainWindow` watches the files with a `QFileSystemWatcher`. Each object keeps a snapshot of the source
  (document tree with the master page and the page with its language versions, ids kept) that is saved
  with it and whose images go into the container; a missing file shows the snapshot with a warning.
- **`placed::resolveAll`** runs in `Document::updateTextFlow` after every change and updates size,
  content frame, page number, snapshot and status (ok, missing, page missing, cycle) without an undo step,
  like the snapshot of a clone.
- **Cycles** (`placed::createsCycle`): a depth-first walk over the placed pages of the source pages,
  across files, looks for the page that holds the object (the master page counts for every page that
  includes it). Placing refuses a cycle; when painting, a stack of the pages in progress stops nested ones.
- **Painting** (`Canvas::paintPlacedPage`) clips to the frame and sets the painter to
  view⁻¹ · transform · view (as for rotated extrusions), so the source objects are painted by the usual
  code: PDF, SVG and printing stay vector, text stays text.
- **Unlink** copies the source objects (references outside the copy dropped for other files, text chains
  restored) into a group, or a SuperClip when the content exceeds the frame.

## Swiss QR-bill

`QrBillObject` (type `qrbill`) is the payment part with receipt, 210 × 105 mm, laid out after the SIX Style Guide;
`QrBill.h` holds the rules of the Implementation Guidelines 2.4 (IBAN/QR-IBAN, QRR mod 10 recursive, SCOR ISO 11649,
structured addresses, character set, the payload with its fixed line order) and the labels in de/fr/it/en/rm. The QR
code is encoded with error correction M in byte mode and drawn as traced module outlines with the Swiss cross; texts
are text pieces with glyph runs, so PDF output keeps real text.

Every field is text (with `{Field}` print-merge placeholders, resolved at paint time from
`TextObject::mergeRecord()`) or a link to a table cell (`links`: `linkTable` id plus cell address; `linkTable` is a
reference key, so copies follow the copied table). `Document::updateTextFlow` resolves the links and the page
language after every change, so the amount and the code follow the invoice total. An invalid bill draws a red
warning instead of the code, and the PDF preflight reports it.

## Long documents

- **Fields and variables** are private-use characters in the text: page number and count
  (U+E100/U+E101) and variables between U+E102 and U+E103 with a spec: `heading:<style>` (running
  head), `date[:<format>]`, `file`, `ref:<anchor>:page` (cross reference), `fn:<text>` (footnote,
  set at the bottom of its frame). The layout asks `Document::variableValue(page, spec)` through
  `TextObject::setVariableResolver`.
- **Anchors** on paragraphs are the targets; `Document::placedParagraphs()` lists all paragraphs in
  reading order with page, style and anchor, cached until the next change. The table of contents
  (`TableOfContents.h`) is a text object with a `generator` spec whose page numbers are `ref:`
  variables, so they stay live.
- **Text flow** (`TextFlow.h`) sets a `QTextDocument` line by line into a chain of frames, keeps
  widows and orphans together and snaps lines to the baseline grid (`BaselineGrid.h`) according to
  the paragraph property `gridAlign` (all lines, first line, none), which paragraph styles carry.

## Multilingual documents

Every original page exists once per language as a page of its own (`Page::language()`,
`variantOf()`), so text, images and positions can differ. The tree holds the master page, the
original pages in order, then the language versions; the first entry of the language list is the
original language. The active language belongs to the view, not to the history:
`Document::pageCount()`/`page(index)` address the active language, falling back to the original.

- `doclang` (`Languages.h`) adds and removes languages; `Copier` gives a version new ids and
  rewrites references inside the copied pages, while references to the master page stay.
- Each version stores a fingerprint (`sourceHash`) and a snapshot of the original
  (`sourceSnapshot`: per object fingerprint, text, position). From these come the page state
  (`Document::variantState()`: original, copy, translated, outdated, missing), the list of changes
  (`sourceChanges()`), a word diff and `applySourceChanges()`, which takes over only what changed
  and keeps manual corrections.
- `PageTranslator` (app) sends the texts of a page (also in groups and table cells) in one request
  to the configured AI provider, formatted runs as `<1>…</1>`, and rebuilds the paragraphs with
  their formats from the JSON answer; it can restrict itself to changed objects.
- `Canvas::setCompareLanguage` shows a second language next to the page (below it with spreads).

## Book view and imposition

The book view (`Canvas::bookView()`, option `doc/layout/book`) shows the document as a booklet on a
table: title page alone, then spreads, dog-ears that turn pages with an animation. Once used,
`doc/layout/spreads` is set, so objects across the spine appear on both pages in every view and in
PDF and print. Objects beside the paper go to the master-page layer `Arbeitsfläche`
(`Editor::desktopLayer()`): drawn in the book view, never output, moved along with the current
spread without an undo step.

`Imposition.h` offers single, n-up, step and repeat, booklet, 8-page signature and `PrintReady`
(one PDF sheet per page in trim size plus bleed), with scaling or fitting and optionally mirrored
bleed.

## Print merge, date fields and templates

- **Print merge** (`PrintMerge.h`): `{Field}` placeholders are filled per CSV record;
  `TextObject::MergeScope` sets the record while the document is output once per record into one
  PDF or print job.
- **Date fields** (`TemplateFields.h`): `[YYYY]`, `[MMM]`, `[DD]`, `[HH]` … with offsets such as
  `[YYYY+1]` are replaced when a template is opened, without an undo step; names follow the page
  language.
- **Template folders** (`TemplateLibrary.h`): a global folder and a local one per user, with
  first-level subfolders as categories. A machine policy can set the global folder with priority
  and lock it (Windows `HKLM\Software\TANGENTA`, Linux `/etc/tangenta/tangenta.ini`, macOS
  managed preferences); otherwise the user's choice wins. Previews come from `thumbnail.png`, else
  the first page is rendered and cached. A first-level subfolder named like a UI language (`de`,
  `en`, `fr`, `it`, `es`, `pt`, `zh`) is a language folder with its own categories; only the one
  for the UI language is shown (fallback `en`, then `de`). The title shown is `title` from
  `manifest.json` (read without loading the document, `io::manifest()`), else the file name;
  `Document::templateTitle()`/`templateLanguage()` carry `title` and `language` through load and
  save, and date fields use the template language.
- **Bundled templates** (`packaging/templates/<lang>/<Category>/`): German originals, translations
  made with `tools/templates/texts.py` (extract, check, apply; guide in
  `packaging/templates/_Uebersetzung.md`). `tangenta --template-refresh <file.vte> [--pages dir]
  [--report file] [--compare reference.vte] [--fonts dir] [--no-save]` (`TemplateRefresh.h`, no
  window) re-renders the embedded thumbnail and reports overflowing text and table cells, text
  outside the page and bleed, missing fonts and the width/height ratio of each text against the
  reference. `tangenta --template-shrink-images <dir|file.vte …> [--dpi 300] [--report file]
  [--pages dir] [--no-save]` brings the images to print resolution (`ImageShrink.h`): an image above
  1.2 × dpi in its largest placement (same dpi as the print check) is resampled to dpi, opaque photos
  become JPEG 90, transparency stays PNG; images also used as patterns, textures, table cells, in
  clones or placed pages, distorted ones and small icons stay untouched. Thumbnail and manifest are
  kept; the print check counts images under 300 dpi before and after.

## Corporate design (CI) and projects

- **CI packages** (`.vci`, `CiPackage.h`): same ZIP container as `.vek` (`mimetype`
  `application/x-tangenta-ci`, `manifest.json`, `ci.json`, `images/`, optional `signature.json`). A package has an
  id (UUID), name, level (customer, project, publication), a version that every save increments, a reference to its
  parent (id, path relative to the package, file name and id looked up in the global CI folder), the rules "foreign
  colours/fonts allowed" and elements: colours, paragraph and character styles, fonts, logos (object JSON, images in
  the container), text variables, page setup (size, margins, columns, baseline grid, grid), master page, templates.
  Every element has a name (its role) and a lock.
- **Cascade** (`CiCascade.h`): `ci::resolve` loads the chain upwards (cycles and missing parents end up in
  `Resolved::error`), `ci::merge` folds it top-down: lower levels add or override same-named elements, a locked
  element above always wins (`Resolved::conflicts`), a prohibition of foreign colours/fonts on any level applies to
  all below. Every element keeps its origin.
- **Signature** (`Ed25519.h` over TweetNaCl): Ed25519 over the canonical content, i.e. the sorted list of
  `<entry> <SHA-256>` of all container entries except `mimetype` and `signature.json`. A signed package whose content
  changed is always rejected; with `RequireSignedCi` unsigned packages and unknown keys are rejected. Trusted keys
  come from the machine policy (`TrustedCiKeys`) and from accepted parent packages (`CiSupport.h`).
- **Document link** (`ci::Link`, master page option `ci`): id, version, path, hash and chain of the linked package
  plus the merged elements with their origin. The document stays usable without the package; locks and the CI check
  (`ci::check`) work from the stored state, and on open `MainWindow::checkCiUpdate` compares it with the package
  ("CI updated – apply?", `ci::diff`). `Editor::applyCi` writes styles, palette, page setup, guides, baseline grid,
  master layers "CI: …" and the link in one undo step; `Editor::setStyles`, `renameStyle`, `deleteStyle`,
  `setPaletteColors`, `setSelectionFill/Stroke` and `setPageSize` enforce locks and colour rules
  (`Editor::ciRefused`). Text variables `ci:<name>` resolve through `Document::variableValue`.
- **Projects** (`Project.h`): a folder with `project.json` (name, CI path, sub-folders for documents, images,
  output) and a project-level CI whose parent is the customer CI. New documents (also from templates) get the
  project CI. UI: `CiEditorDialog`, `ProjectDocker` (dock "Projekt/CI"), `CiDialogs.h`, `MainWindowCi.cpp`.

## Fonts

- **Bundled fonts** (`BundledFonts.h`): the packages place the fonts with `fonts-index.json` in
  `<program>/fonts`; installing them is a separate choice. `FontInstallDialog` (Tools > Install
  Fonts, also opened by the Windows setup) previews every style straight from the file
  (`QRawFont`) and installs for all users (elevated, `--apply-fonts`) or for the current user; on
  Windows the shell installs the selection in one batch. What TANGENTA installed is recorded under
  `Software\TANGENTA\InstalledFonts`, and only that is removed again. `--install-fonts SPEC` takes
  the same values as the MSI property `FONTS=`. On load, `bundledfonts::loadForDocument()` adds the
  bundled families a document uses as application fonts, so templates look right even when their
  fonts are not installed.
- **Font matching** (`FontMatch.h`, `FontMatchDialog`) after PDF and similar imports: base names
  like `ABCDEF+Garamond-BoldItalic` become family and style; candidates are ranked by embedded
  outlines and widths, otherwise by classification, weight and width (OS/2 table, compiled-in
  Google Fonts list). The suggestion is the same-named font, else the closest from 85 %, else
  outlines as curves.

## PDF import

`pdf::read` (`PdfImport.h`) is an own parser, without a PDF library: object streams, the usual
filters (Flate via miniz, LZW, ASCIIHex, ASCII85, RunLength, PNG predictors), paths with grey, RGB
or CMYK colour, clipping as SuperClip, images, form XObjects and simple text. `FontPrograms.h`
reads embedded TrueType, CFF (also CID) and Type 1 fonts for outlines. The result is one group per
page (`svg::Import`, shared with SVG import); encrypted files are rejected, EPS goes through
Ghostscript. Dropped on the canvas, one page lands on the current page, several become new pages
after it, in one undo step.

## AI services and local models

- **Providers** (`Ai.h`): connectors per user in the options, never in the document, with one
  conversation format and one tool set (`AiTools`) for all. `AnthropicProvider` and
  `OpenAiProvider` (also for compatible APIs) stream and retry; "Claude via Claude Code" runs the
  installed Claude Code, which gets the tools over MCP (`McpServer` on 127.0.0.1 with a random
  token; `ExternalMcp` on a fixed port for external programs).
- **Image models** (`AiImageJob`): one request type for OpenAI image edits (mask, partial images)
  and Google Gemini, used by Expand Image and Draw with AI. `ImageExpand.h` computes the margins
  (frame, page edge plus bleed, aspect ratio), aligns the answer to the original by offset and
  per-axis scale, matches colours and composes it so the original stays pixel for pixel.
- **Local models** (`Matting.h`) run on ONNX Runtime, loaded at run time; without it these
  features are off and the program still runs. BiRefNet gives subject masks, the Informative
  Drawings models line art and sketches, Depth Anything V2 nearness, AdaIN style transfer. Models
  bundled with the program or the model packages take precedence over the user folder;
  `ModelDownload` fetches missing ones once with SHA-256 verification.
- **AI on the graphics card** (`AiDevice.h`): ONNX Runtime reports the cards per execution provider
  (`GetEpDevices`; on Windows with the DXGI adapter number, memory and whether the card is discrete).
  `aidevice::plan` orders the attempts per model: the chosen card (Automatic: discrete with the most
  memory) with its providers (Windows DirectML then WebGPU, Linux WebGPU then CUDA), the processor
  last. `Model::needs` keeps models off cards where they do not pay: BiRefNet and the drawing models
  need 4 GB (on 2 GB they run out of memory or are not faster), the quantised depth model always runs
  on the processor, only the upscalers use integrated graphics. One `runModel` serves all models: if
  loading or running fails on the card, the attempt is remembered per model, card and ONNX Runtime
  version (QSettings `ai/gpuFailed`), the next one takes over, and `aidevice::notice` tells the status
  bar once. On cards below 8 GB only one group of models stays loaded on the card at a time (AdaIN
  encoder and decoder form one group); otherwise Windows pages graphics memory and a 2 GB card gets
  five times slower. Upscaling picks its tile size by graphics memory (`upscale::automaticTiling`); with a
  graphics card "Best quality" is the default, and the time estimate uses the speed measured per
  device.
- **Cut-out** (`Cutout.h`, `CutoutAssistant`, `SubjectFinder`): the subject mask comes from
  BiRefNet locally or from OpenAI (only its opacity is used); closed-form matting (Levin,
  Lischinski, Weiss) solves the edge band of the trimap on all cores, re-solving only changed
  regions, followed by colour decontamination.
- **Artistic strokes** (`BitmapArt.h`, `BitmapDrawing.cpp`) draw stroke by stroke (pencil,
  charcoal, impressionism with painter styles, watercolour, each with a settings struct). First
  `sight::look()` (`SceneSight.h`) computes nearness, subject and importance, cached per image
  content, which decide what is worked out and what only suggested. The drawing models supply the
  lines; pencil, charcoal and Monet take their texture by AdaIN style transfer. Without models,
  own computations take over.
- **Increase resolution with AI** (`Upscale.h`, `UpscaleDialog`): Real-ESRGAN (x4plus for best
  quality, General x4v3 for speed) computes four times the resolution in overlapping tiles whose
  seams are blended by complementary weight ramps; finished rows stream through an area-averaging
  resampler straight to the exact target size, so memory stays bounded. Above four times, a
  second pass starts from a quarter of the target (at most eight times). Alpha is scaled
  separately. Targets come from the effective resolution at the placed size
  (`upscale::effectiveDpi`); `upscale::lowResolutionImages` finds every image below a threshold
  (all pages, master page, language versions). The new pixels go into the image pool (JPEG
  sources as JPEG 95, alpha as PNG) and `Editor::setImageKeys` swaps all keys in one undo step;
  size, frame, transform and effects stay.

## Icons

Custom drawings, generated by `tools/make-icons.py` into `resources/icons/` and embedded in the
application. Add new icons there and run the script again; the test `allIconsRender` checks that
every icon is valid.

## Application shell

- **No document**: without an open document the workspace shows `StartPanel` (new, open, template,
  recent files, help, drop target, loading progress). Only menu actions with the property
  `withoutDocument` stay enabled.
- **Progress**: the core reports through `busy::Scope`, `busy::step` and `busy::ThreadProgress`
  (`Busy.h`) without knowing the UI, blocking and background work counted separately;
  `BusyStripe` shows it.
- **Remote documents** (`RemoteDocument`): `tangenta:ofe|u|https://…` links open a document from a
  WebDAV store (wiki, SharePoint): download to a cache, `LOCK` refreshed every 20 minutes, `PUT`
  with the lock token on save, unlock on close.
- **Colour scheme** (`Theme.h`, option `ws/general/colorScheme`: same as system, light, dark): light is the
  unchanged system style under `TangentaStyle`; dark puts `TangentaStyle` over Fusion with a dark palette (also for
  the platform's class palettes, menus and tooltips), requests the dark scheme from the platform and sets the DWM
  attribute for dark title bars on Windows. Switching is immediate and restores the previous palette and style
  exactly. UI colours outside the palette come from tokens (`theme::color`, `theme::css` with `@name` and
  `@{#light|#dark}` placeholders); widgets that cache colours or set style sheets refresh through `theme::bind`.
  `SvgIconEngine` mirrors the lightness of the grey icons in dark mode (`originalIcon` keeps the colours for cursors);
  the page, the drawing and document previews (property `documentPreview`) keep their real colours.
- **Help**: `tools/build-help.py` turns `docs/help/<language>/*.md` into the Qt resource
  `:/help/<language>/` and the website pages. `HelpWindow` has contents and full-text search; F1
  goes to `MainWindow::helpTopic()` (dialogs by class, dockers by name, else the active tool),
  also inside modal dialogs.

## Perspektiven (Einfach / Fortgeschritten)

A perspective is a saved workplace (as in Eclipse): it changes only what is visible, never the document. Same
document, objects, undo history, selection and options in every perspective; switching works at any time.
«Fortgeschritten» (`Perspective::Advanced`) is the classic interface, unchanged; «Einfach» (`Perspective::Simple`) is
the beginner interface. Code: `src/app/Perspective.{h,cpp}` (`PerspectiveManager`, owned by `MainWindow`,
`MainWindow::perspectives()`), `src/app/PerspectiveDialog.{h,cpp}` (the question on create/open).

- **Model**: `current()` (level), `customName()` (active custom perspective, empty = built-in), `setCurrent(p)`,
  `setCustom(name)`, `saveAs(name)` (current layout under a name, level = current), `reset()` (built-in default, or the
  saved layout of a custom one), `remove(name)`; signal `changed(Perspective)` after every switch or reset.
  Settings: `ui/perspective` (`Simple`/`Advanced`), `ui/perspectiveCustom`, `perspectives/<key>/state` and
  `/known` per perspective (`simple`, `advanced`, `custom/<hex id>`; custom ones also `name`, `level`, `definition`),
  written on close (`saveSettings`); `window/state` keeps the Advanced layout for older versions and is adopted by
  Advanced after an update until `perspectives/advanced/state` exists. Geometry stays shared.
- **Window state**: on a switch the old perspective's `saveState(4)` is kept and the new one restored (or its built-in
  default). `captureDefaults()` records the fresh-install layout before the stored one is restored; the Simple default
  hides every toolbar and docker except the property bar (and Simple-registered ones). Without a document
  (start page) the state goes into `m_stateBeforeDocumentless` and applies when the start page closes.
  `MainWindow::applyBarOptions()` applies the bar options (standard bar, property bar, toolbox) only in the built-in
  Advanced perspective; Simple keeps the menu bar visible.
- **Menus**: Simple shows reduced menus built from the same `QAction` objects (central list
  `perspective::simpleMenus()` in `Perspective.cpp`: menu = objectName of the Advanced menu, commands = objectNames
  of actions or submenus, `-` separator, `*` = whole Advanced menu). Missing ids are skipped, empty menus not shown;
  each reduced menu ends with «Alle Befehle: zu «Fortgeschritten» wechseln» (`showAllAction()`). The Advanced menus
  are taken out of the menu bar but stay attached to an invisible holder widget, so every shortcut keeps working.
  Code that needs all commands uses `perspective::commandMenus(window)` (shortcuts, custom toolbars, Options ›
  Commands, AI commands, locking without a document).
- **Switch**: one dropdown button (look of «Ausrichten an») in the top-right corner of the menu bar showing icon and
  name of the current perspective (custom: its name, elided in the middle beyond `kSwitchTextWidth`, full name in the
  tooltip); its menu is `menu()` (Fenster › Perspektive). After every text change `syncSwitch()` sends the menu bar a
  resize event so QMenuBar re-lays out its corner (it only does that on resize). `switcher()` returns the button. Its
  corner container also hosts
  the buttons of a maximized document window (QMdiSubWindow puts them into the menu bar corner; `adoptCorner`).
  Menu Fenster › Perspektive (`menu()`): the built-ins (the two for switchers below the caption «Für Umsteiger»), custom
  ones, «Perspektive speichern unter …», «Perspektive zurücksetzen» (reset), «Eigene Perspektive löschen …».
- **For later stages (B1–B3)**:
  - `registerWidget(widget, Perspective::Simple)`: shown only in that perspective. Toolbars and dockers (with
    objectName) keep their saved visibility within their perspective (new ones: visible) and are always hidden in the
    other one; plain widgets are simply shown/hidden. Register in the `MainWindow` constructor before `start()`.
  - `registerShortcut(action, Perspective::Simple)`: a perspective-only shortcut (B1's T/R/C/L). The action is added
    to the main window; its key (`action->shortcut()` at registration) is active only in that perspective, never
    while typing (an input field has focus, or the text tool is editing: `setTypingGuard`), and actions with the same
    key (T = align top) are suspended meanwhile and restored afterwards (also after Options › Commands re-applies
    shortcuts, `refreshShortcuts()`). Do not put these actions into command groups.
  - Simple menu entries: give the `QAction` an objectName and add it to `perspective::simpleMenus()`.
  - React to switches with `connect(window.perspectives(), &PerspectiveManager::changed, …)`.
- **Question on create/open**: `MainWindow::withPerspectiveQuestion(fn, name)` runs `fn` and, if a document was
  created or opened (`showDocument` counts them), shows `PerspectiveDialog` («Wie möchten Sie an «Name» arbeiten?»,
  current perspective preselected, «Nicht mehr fragen»). Used by File › New/Open/New from template/Open from address,
  recent files, the start page (also dropped files), the project docker and files passed on the command line.
  `openFile`/`createDocument` themselves never ask (MCP, scripts, imports, crash recovery). The question needs
  `perspective::setAskEnabled(true)` (only `main.cpp`; tests that test it switch it on) and the option
  `ws/general/askPerspective`. Several files at once ask once.
- **Options** (Workspace › General › Perspektive): `ws/general/startPerspective` (0 Einfach, 1 Fortgeschritten,
  2 Zuletzt verwendet = default, 3 Adobe® Illustrator®, 4 Adobe® InDesign®) and `ws/general/askPerspective` (default
  true).
- **Perspectives for switchers** (ROKA 15.12.2026): `Perspective::Illustrator` («Adobe® Illustrator®») and
  `Perspective::InDesign` («Adobe® InDesign®»), keys `Illustrator`/`InDesign` (settings, machine default, MSI property
  `PERSPECTIVE`), `perspective::forSwitchers(p)`, `perspective::all()` (UI order). They have the full menus of Advanced
  (only `Simple` builds reduced menus) and differ in arrangement and shortcuts only:
  - **Arrangement**: `PerspectiveManager::setDefaultLayout(p, arrange)`; `captureDefaults` restores the Advanced
    default, hides widgets registered for other perspectives, calls `arrange` and stores the result as the built-in
    default of `p` (`defaultState(p)`), then restores Advanced exactly. `MainWindow::setupSwitcherPerspectives()`
    (`MainWindowSwitchers.cpp`) arranges: no standard bar, property bar on top, toolbox left, colour palette right, no
    document palette strip; right docks in two tab groups (Illustrator: Objekteigenschaften, Objekt-Manager, Seiten |
    Änderungen, Formen, Symbol-Manager; InDesign: Seiten, Objekt-Manager | Stile, Texteigenschaften,
    Objekteigenschaften); all other docks hidden in the lower group. `applyBarOptions()` applies the bar options only in
    the built-in Advanced perspective.
  - **Shortcuts**: one table `perspective::shortcutTable()` in `src/app/PerspectiveShortcuts.cpp` (perspective, keys in
    PortableText, objectName of the TANGENTA action, command name in the model program). Tool actions are named
    `tool:<icon name without tool->` (e.g. `tool:rectangle`); menu commands got objectNames (`arrangeToCurves`,
    `viewRulers`, …); `setupSwitcherPerspectives` adds actions without menu entry for the table (`dock:<objectName>`
    toggles a docker, `viewActualSize` = zoom 100 %, `viewOutlineToggle` = Umriss on/off). Keys without Ctrl/Alt
    (`perspective::isTypingKey`: letters, `\`, Shift+PgUp …) become proxy actions registered with `registerShortcut`
    (typing guard); all others go through `PerspectiveManager::assignShortcut(action, p, keys)`: while `p` is active the
    action gets these keys in front (menus show them), its other keys stay unless the perspective uses them, and every
    other action with the same key is suspended (restored on leaving, also after Options › Commands re-applies the
    shortcuts). Signal `shortcutsRefreshed()` after every redistribution (tool tooltips follow the active key).
  - **Help tables**: `perspective::helpTable(window, p)` renders the Markdown table of 15-tastenkuerzel.md
    (`#keys-illustrator`, `#keys-indesign`); test `perspectiveSwitcherHelpTables` compares and, with
    `VEK_WRITE_HELP_TABLES=1`, rewrites them.
  - **Switch**: the dropdown lists them below the caption «Für Umsteiger» (a `QWidgetAction` label in `menu()`, the
    same `chooseAction(p)` entries as Fenster › Perspektive). The question on create/open
    keeps its two main choices; the link «Sie kommen von Adobe Illustrator oder InDesign? …» reveals two smaller
    choices (`PerspectiveDialog::showSwitchers()`). Trademark note `perspective::trademarkNote()` in About and help.
- **Machine default** (schools, clubs; `perspective::machinePolicy()`): `DefaultPerspective` =
  `Simple|Advanced|Illustrator|InDesign`
  (used while the user has no last perspective) and `AskPerspective` = `0|1` (default of the ask option) in
  `HKLM\Software\TANGENTA` (MSI properties `PERSPECTIVE` and `ASKPERSPECTIVE`), `/etc/tangenta/tangenta.ini`
  section `[Perspective]`, or the `ch.tangenta.Tangenta` plist (top level); `VEK_SYSTEM_CONFIG` replaces the file.
- **Start page with search (stage B3)**, both perspectives: `StartPanel` shows «Was möchten Sie gestalten?», a search
  field over the formats (`StartPanel::formats()`: real sizes, px formats at 96 dpi with px rulers via
  `createDocument(…, docOptions)`) and the templates (`templates::scan()`), category chips and a main-colour filter.
  Search and colour logic without UI in `src/app/TemplateSearch.{h,cpp}` (usable by B1's Vorlagen register):
  `foldForSearch` (lower case, no accents, ä/ae → a …), `searchWords`, `categoryKeywords` (keywords per category of
  every language folder, translated), `searchFields` + `matchScore` (all words must occur; title word start > title >
  category > keyword), `colorBucket(QImage)` (rot, orange, gelb, grün, blau, violett, dunkel, hell) with a cache
  `cachedColor`/`storeColor`/`saveColorCache` (`<CacheLocation>/template-colors-1.json`, key path + mtime). Previews
  are read in a thread pool (`io::thumbnail`), templates without an embedded one are rendered on the GUI thread.
  Signals `formatRequested(name, sizeMm, pixelUnits)` and `templateOpenRequested(path, title)`; MainWindow wraps both
  in `withPerspectiveQuestion`. Enter opens the first hit (formats first while a search text is given), arrow down
  moves into the hits.
- **Equal spacing (stage B3)**, both perspectives: `src/core/EqualSpacing.{h,cpp}` (`spacing::snapMove`,
  `snapEdges`, `measure`: pure geometry on bounding rectangles; row = objects overlapping the moved one across the
  axis, chains of nearest neighbours) and `SnapEngine::prepareSpacing/snapSpacing/snapSpacingEdges/markSpacing`. The
  pick tool applies it after the classic snapping, only on axes that snapping left free; markers travel in
  `SnapResult::gaps`/`centerLines` and are painted by `Canvas::paintSpacingMarks` (violet, distance in mm). Also snaps
  the selection's centre to the page centre lines while moving. Option `ws/alignguides/equalSpacing` (default on,
  Options › Arbeitsbereich › Ausrichtungshilfslinien «Gleiche Abstände anzeigen»), independent of the alignment guides.
- **«Einfach» bars (stage B2)** — `MainWindow::setupSimpleBars()` in `MainWindowSimple.cpp`, the only call in the
  constructor:
  - `SimpleTopBar` (toolbar `simpleTopBar`, own row above the property bar): «Startseite» (`showStartPage(bool)`: the
    start page over the open documents, document commands locked like without a document; ends with the button, a new
    or opened document or the switch to «Fortgeschritten»), undo/redo (the menu actions), document name and
    `pageformat::describe()` of the current page, «Grösse ändern …», accent button «Herunterladen».
  - Context bar = `PropertyBar::setCompact(true)` in Simple (`PropertyBarCompact.cpp`): signatures `compact:<kind>` with
    `compactKind()` = page, text, rectangle, shape, line, image; tools with their own bar keep the full one.
    `setImageSection(QWidget*)` puts a widget (stage C: B4's `SimpleImageBar`) in place of the placeholder buttons for a
    selected bitmap (`imageActionRequested("edit"|"cutout"|"expand"|"trace"|"all")`); `setMoreMenu(fn)` fills «Mehr …».
    Colours: `SimpleColorPopup` (CI colours as colour-style references, document colours, basic colours, «Weitere Farben …»).
  - `SimplePageStrip` (bottom dock `simplePageStrip`): cached thumbnails (`PageThumbnailList`, own drag = one undo),
    «+», context menu, «Rasteransicht» (multi-page view), zoom field.
  - Download (`SimpleDownload.{h,cpp}`): `download::Purpose` PrintPdf (impose `PrintReady`, bleed = document bleed or
    3 mm, mirrored, preset «Druckvorstufe», `exportImposedPdf`), SendPdf, Png, Jpg, Svg (one file per page,
    «Name-<n>»); `DownloadPanel` popup; `MainWindow::downloadFor(purpose, pages, path)`; `download::setPathProvider`
    replaces the file dialog in tests.
  - «Grösse ändern …»: `ResizeDocumentDialog`, `MainWindow::resizeDocumentTo(size, copy)`, the work in
    `Editor::scaleDocumentToPageSize` (all pages in every language and the master page, content scaled uniformly and
    centred, `Editor::fitTransform`; one undo step). Formats: `PageFormats.{h,cpp}` (paper in mm, screen formats in px
    at 96 dpi so a PNG export gives exactly their pixels).
- **Sidebar of «Einfach»** (stage B1, `src/app/SimpleSidebar.{h,cpp}`, registers in `SimpleRegisters.{h,cpp}`, editor
  commands in `EditorSimple.cpp`, wiring in `MainWindowSimple.cpp`): a Simple-only left dock `simpleSidebar` (no float/close,
  no title bar) with a 72 px rail and a 290 px drawer; clicking the active register collapses the drawer.
  `MainWindow::simpleSidebar()`; `addRegister(id, title, icon, widget, scroll = true)`, `setRegisterWidget(id, widget)` (the
  old content is deleted; stage C: `setRegisterWidget("ki", SimpleKiPanel)`), `setCurrent(id)` (empty = collapse),
  `current()`, `registers()`. Ids: `vorlagen`, `layouts`, `elemente`, `text`, `fotos`, `bildersuche`, `marke`, `ki`, `ebenen`; «?» opens
  `SimpleSidebar::helpTopic(id)` = `simple-<id>` once that anchor exists in the German help, else the closest section.
  Inserting: `insertElement(id, at)` (ids from `simple::elementIds()`/`frameIds()` and `table`), `insertText(level, at, style)`
  (`heading`, `subtitle`, `body`, `letter`; CI paragraph styles via `simple::ciStyleFor`), `insertImage(data, name, at, frame)`;
  drag data `SimpleSidebar::mimeFormat()` with `shape:<id>`, `frame:<id>`, `text:<level>`, `photo:<row>`; the sidebar
  filters the canvas's drag/drop and double-click events (only in Simple). Photo frames are ordinary SuperClips (empty or
  with one bitmap: `isPhotoFrame`); `Editor::fillPhotoFrame` puts a bitmap inside (cover, centred, one undo); an overlay
  child of the canvas paints «Foto hierher ziehen» on empty frames (screen only). Templates: `Editor::applyTemplatePage` and
  `insertTemplatePages` (uniform fit, centred, missing styles merged, one undo each), `io::firstPageSize` for «matching
  first». Letters T/R/C/L are `registerShortcut` actions (`simpleInsertText`, `simpleInsertRectangle`, `simpleInsertEllipse`,
  `simpleInsertLine`). The register «Bildersuche» (since 15.12.2026; before: «Fotos») embeds `ImageSearchPanel` (`ImageSearchDialog.h`, `Layout::Compact`), the same
  search widget the dialog uses (`Layout::Dialog`). Objects can be hidden (`DrawObject::hidden`, serialized as `hidden`,
  skipped by `Canvas::paintObject` and `Editor::pickableObjects`; the Advanced object manager shows a closed eye only for
  hidden objects). Tests: `simple*` in `tests/tst_tools.cpp` use `simpledrag::setHandler` instead of a real `QDrag`.

### «Einfach»: Bild und KI (stage B4)

`src/app/SimpleImageTools.{h,cpp}`, `SimpleImagePages.{h,cpp}`, `SimpleImageWidgets.{h,cpp}`: the image and AI
features of «Fortgeschritten» in simple form (decision 5). Everything runs through the existing implementations; no
algorithm is duplicated.

- `SimpleImageTools` (one per window, `MainWindow::simpleImageTools()`, a friend of `MainWindow`): entry points on the
  selected bitmap (`Editor::selectedImage`) – `enhance()`, `expand()`, `cutout()` / `cutoutMore()`, `effects(group)`,
  `straighten()`, `crop()`, `traceImage()`, `drawWithAi()`, `translateText()`, `showAssistant()`, `setupAi()`,
  `showBitmapMenu(pos)`; `available(Need, &reason)` (Image, AiImage, AiText, Document) gives enabled states and the
  reason; signal `stateChanged()` (selection, document, options/AI accounts, coalesced).
- `SimpleImageDialog`: frame of the simple dialogs (content, «Mehr …» = result `More`, «Abbrechen», «Anwenden»); each
  instance sets the help topic of its function. Pages: `SimpleEffectsPage` (gallery: groups Künstlerische Striche,
  Fotofilter, Kreativ, 3D; thumbnails from a 128 px copy and the preview from a 520 px copy in the thread pool; one
  «Stärke» slider), `SimpleStraightenPage` (angle slider, grid), `SimpleTracePage` (SuperTrace presets Logo, Foto
  detailliert, Strichzeichnung), `SimpleAiPage` (chips, optional wish, one button that starts the request of an
  invisible engine dialog – `AiImageDialog`, `AiExpandDialog`, `AiArtDialog` – and polls it; «Mehr …» shows that
  engine dialog with the variants already fetched).
- Presets: `simpleimage::presets()` – each one an fx effect id plus a `setup(values, strength, longSide)` (pixel
  values relative to the image's long side) or `mix` (strength = share of the effect over the original). «Anwenden»:
  `fx::apply` on the full image in `computeInBackground` → `Editor::setImagePixels` (one undo step). «Mehr …» opens
  the effect's own dialog with the preset's values (`setBitmapEffectValues`).
- One-click cutout: `SubjectFinder` (local BiRefNet, download prompt if missing) with `AiProgressWindow`, then
  `CutoutAssistant::cutOutWithMask` (the assistant's edge band, `cutout::solveAlpha`, `compose`) in a thread. Without
  ONNX Runtime it opens the Freistellungs-Assistent.
- «Auflösung erhöhen» (`upscale()`, `Need::Upscale`): triggers the QAction `bitmapUpscale` of the main window
  (Bitmaps › Auflösung mit KI erhöhen …, `UpscaleDialog`), looked up by objectName at click time; without it the entries
  would be disabled («In dieser Fassung noch nicht verfügbar»).
- Widgets: `SimpleImageBar(tools)` (context bar section for a bitmap; buttons `simpleImage-<id>`) and
  `SimpleKiPanel(tools)` (KI register; buttons `simpleKi-<id>`).

### «Einfach»: how the parts fit (stage C1)

- `MainWindow::createSimpleSidebar()` puts `SimpleKiPanel(*simpleImageTools())` into the KI register
  (`setRegisterWidget("ki", …)`; the register is created without its own scroll area, the panel has one).
  `setupSimpleBars()` gives the context bar `SimpleImageBar` as image section (its own «Mehr …» hidden: the bar ends with
  «Mehr …», which offers the Bitmaps menu for an image); the placeholder buttons of B2 are gone.
- The Vorlagen register searches like the start page (`templates::searchWords`, `searchFields` with
  `categoryKeywords`, `matchScore`, best hits first) and keeps its «Passend für …» grouping
  (`TemplatesRegister::shownPaths()` for tests). Format names come from `pageformat::name()` (`PageFormats.h`).
- Numbers in the new displays use `uiLocale()` (`Language.h`: locale of the UI language, no group separator; German
  shows a decimal comma even when the system region uses a point): `pageformat::number/sizeText/describe/name`, the
  start page formats, the equal-spacing markers, «Geraderichten», the resize dialog and the compact page fields.
- «Präsentation 16:9» is 1920 × 1080 px on the start page as in `pageformat::formats()`.
- In «Einfach» the page navigator under the canvas (`pageNavigator`) is hidden; the page strip shows the pages.
- «Startseite» in the top bar hides sidebar, context bar and page strip like the documentless start page
  (`m_stateBeforeDocumentless`; the perspective host saves the layout from before, also on a switch).
- Compact context bar: «Mehr …» follows the buttons; `PropertyBar::fitCompact()` drops the labels of buttons from the
  right while the row is wider than the bar (on rebuild and resize).
- Hidden objects (`DrawObject::hidden`) are skipped by everything that paints through `Canvas::paintObject` (screen,
  print, PDF, PNG, SVG, EPS, AI) and explicitly by DXF (no empty layer), CDR (no empty group) and the PDF preflight
  (`forEachObject`).
- The Simple KI cards keep their description when only the AI access is missing (the hint above the cards says so);
  the reason stays in the tooltip.
- Simple «Datei» menu: Neu, Neu aus Vorlage, Öffnen, Zuletzt geöffnet | Speichern, Speichern unter, Als Vorlage
  speichern | Grösse ändern … | Herunterladen …, Als PDF freigeben, Exportieren, Drucken | Beenden.
- Test `simpleOverview` renders the whole window in «Einfach» with a bundled template (1366 × 768, 1920 × 1080,
  1024 × 768; light and dark with `VEK_SCREENSHOT_DIR`) and checks that the top bar, the context bar and the sidebar
  rail are not cut off.

### «Einfach»: register «Elemente» and first-start hints (0.96, ROKA 15.12.2026)

- Content without UI in `src/app/SimpleElements.{h,cpp}` (namespace `vek::simple`): `Catalog` (every entry with id,
  section, group, UI name and extra search words; `section()`, `find()`, `search(query, within)` grouped by section, best
  first, using `templates::searchWords/searchFields/matchScore` from `TemplateSearch.h`), `makeElement(id, editor)` for
  every id (shapes `rect` … `perfect-<kind>`, `polygon`, `star`, `spiral`; lines `line*`; brush strokes `brush-*` =
  `CurveObject` with `ArtisticMedia::Kind::Preset`; frames `frame-*`; grids `grid-*` = group of SuperClips in
  `marginArea()` with `gridGap()`; backgrounds `bg-*` = rectangle over `backgroundArea()` (page + bleed, at least 3 mm);
  stickers `sticker-*`; icons `icon-o-<name>` / `icon-f-<name>`; `table`). Colours: `elementColors(editor)` (CI: first
  chromatic house colour and the second, CI text colour and font; otherwise petrol `defaultPrimary()` and amber).
  Charts (`chart-*`) only map to the QAction objectNames `insertChartColumn` … `insertChartProgress` (`chartAction`).
- Icons: `SimpleIcons.cpp` reads `:/elements/tabler-icons.tsv` (Tabler Icons, MIT, generated by `tools/tabler-icons.py`
  from the official repository; one line per icon with category, tags and SVG path data of the outline and filled
  version) and `:/elements/icon-keywords.txt` (own keywords for categories and ~400 icons in de en fr it es pt zh; the
  column of the UI language gives the tooltip name). Both are compiled with `rcc -compress 9`. Inserted icons are a
  `GroupObject` with `accent` holding `CurveObject`s: outline strokes keep Tabler's look (2/24, round caps and joins,
  `Style::scaleWithObject`), filled parts are made even-odd safe with `pathops::withoutOverlaps`.
- Strokes and accents («Striche und Akzente», section `Strokes`, ids `stroke-<type>-<n>`): `SimpleStrokes.cpp`, about 130
  generated hand-drawn marks in six groups (underlines, brush strokes and swooshes, dividers, arrows, circles and marks,
  brackets and frames) plus the six older artistic-media brush strokes (`brush-*`). Each mark is drawn in a unit space
  (width 100) from Catmull-Rom spines with seeded wobble (`Rng`, value noise; the seed comes from the type name, so an id
  always gives the same mark) and width profiles (tapered, brush with round nose, marker, pencil, calligraphic nib by
  direction); `Ink::stroke` turns spine + width into short band polygons of one orientation, `QPainterPath::simplified()`
  unites them and `pathops::fitRegion` fits smooth Béziers. The result (cached per id) is one filled `CurveObject` in one
  colour (main colour; highlighters in the second colour), so it prints crisply, scales and recolours like any shape.
  Thumbnails get a thin contour in the fill colour so fine strokes stay readable at tile size.
- Round 3 (shapes, lines, frames, grids in the quantity of a design tool): `SimpleLibrary.h` (namespace
  `vek::simple::library`) lists `shapes()`, `lines()`, `frames()`, `grids()` as `Item`s (id, group, name, English name,
  keywords; entries of stage B1 such as `rect`, `perfect-<k>`, `line-arrow`, `frame-circle`, `grid-4` keep their ids and
  are only placed in a group) and `overviewIds(section)`. `SimpleShapes.cpp`: about 290 shapes `shape-*` in 16 groups;
  real objects where TANGENTA has them (`PolygonObject` polygons and stars, `RectangleObject` with round/scallop/chamfer
  corners per corner, `EllipseObject` pies, `PerfectShapeObject` with a moved glyph for callout tails), otherwise curves
  built in a 100-unit field with the helpers of `SimpleGeometry.h` (regular polygons, rounded corners, polar and
  parametric outlines, unions via `pathops`, inner bands, block arrows along a spine) and fitted back to Béziers with
  `pathops::fitRegion`; every shape fits a square of the given width, main colour, no outline. About 44 lines in four
  groups (styles, arrows, line ends, curved/angled); `outline::arrowShape` gained the open triangle, square and diamond
  (13–15, even-odd holes) and `withArrows` ignores indices it does not know (files of newer versions). The «Linienenden»
  menu of the compact context bar (`buildCompactLineStyle`) gets, below its quick choices, every line end for «Anfang»
  and «Ende» separately as tiles (`PropertyBar::buildCompactLineEnds`, `PropertyBarLineEnds.cpp`; one undo step via
  `Editor::setSelectionOutlineShape`); it works for every open curve without fill. `SimpleFrames.cpp`: about 125 photo frames `frame-*` (shapes of the library as
  frames, film and photo, devices drawn as groups whose screen is the SuperClip, paper with torn edges/tape/curl,
  flowers, colour splashes and retro ornaments in the main colour with `GroupObject::accent`, letters A–Z and digits
  0–9 from an own bold geometric face: skeleton strokes united and clipped to the cap height, `glyphOutline`, so they
  never depend on installed fonts) and about 160 grids: `layoutCells(description, area, gap)` reads `h(…)`/`v(…)` trees
  with weights, `gCxR` and `cCxR:col,row,w,h;…`; the table `SimpleGrids.inc` is generated by a script that enumerates
  row/column partitions, big-plus-small layouts, mosaics and pinwheels, removes duplicates and picks per field count.
  The register shows the sections Formen, Striche und Akzente and Rahmen und Raster group by group (one row each with
  «Alle … ›», `ElementsRegister::openGroup`), grid groups in tiles of the page format.
- Graphics («Grafiken», section `Graphics`, ids `gfx-<collection>-<key>`): `SimpleGraphics.cpp` reads the data pack
  `graphics/graphics.pack` next to the program (Windows), `share/tangenta/graphics` (Linux), `Resources/graphics` (macOS) or
  the source tree (`VEK_GRAPHICS_SOURCE`, development); `TANGENTA_GRAPHICS_PACK` overrides it (tests). The pack is built by
  `tools/graphics-pack.py` from the official releases of Microsoft Fluent Emoji (MIT; Color and Flat, default skin tone),
  OpenMoji (CC BY-SA 4.0) and Simple Icons (CC0; brand licences checked against GPLv3): magic `TGFXPACK`, a qCompress'd
  UTF-8 index (sources, block offsets, one line per graphic with English name, tags, Unicode group/subgroup, brand colour)
  and qCompress'd blocks of about 64 KB holding the unmodified SVG files; only the index is read when the register opens,
  blocks are decompressed on demand (small LRU cache). German names, synonyms, category words, extra theme members and the
  showcase tiles come from `resources/elements/graphics-keywords.txt` (keyed by the English CLDR names). Themes (`kSets`) map
  Unicode subgroups to about 25 sets plus occasion sets (Christmas, Easter, carnival, Swiss national day, school). Inserting
  runs the SVG import (`svg::read`), lets strokes and blur scale with the object and fills logos with the brand colour.
  The drill-down is `SimpleGraphicsPane` (themes with one row each, one theme as a virtual list with style chips, results).
  «Farben ändern» (`graphics::mainColors`, `graphics::recolor`): fills, strokes and gradient stops are clustered in CIE Lab
  (lightness weighted half, so shades of one colour stay together), weighted by area; replacing a main colour moves every
  member by the Lab offset of the representative, so gradients and shading survive. The compact property bar shows the
  button instead of «Füllung» for a single multi-coloured group without accent.
- SVG import (`SvgImport.cpp`) for these graphics: presentation attributes of the root are inherited (`fill="none"`),
  radial gradients that `gradientTransform` stretches, rotates or skews keep their ellipse (the shape is built in gradient
  space and gets the mapping as object transform, because `Fill` only knows circles), Figma «layer blur» filters become
  `Effect::Blur` (shadow filters from `SourceAlpha` are dropped), `clip-path`, alpha masks and black/white luminance masks
  (Figma «inside»/«outside» strokes, the fill may come from the mask element) become a `SuperClipObject` with a hidden
  frame (`cutOut` for «outside»), gradient strokes get the mean colour of their stops, filled open sub-paths are closed
  (`svg::closedSubpaths`; SVG fills them, curves do not), nonzero paths are rewritten for the even-odd curves
  (`svg::nonzeroAsEvenOdd`: nested sub-paths whose edge does not change the fill are dropped, partly overlapping ones are
  merged with `pathops::withoutOverlaps`), and packed arc flags («a.5.5 0 00.5.5») are read one character each.
- Stickers: `SimpleStickers.cpp`, own designs built from ellipses, rectangles, polygons, perfect shapes and artistic text
  in units of the sticker width; texts via `SimpleSidebar::tr`. `GroupObject::accent()` (serialized as `accent`) marks
  the main colour: `Editor::setSelectionFill` and `applyStyle("color", …)` on such a group call
  `GroupObject::recolorAccent`, which recolours only fills, strokes and text runs in that colour (light text stays).
- Backgrounds: `Editor::setPageBackground(object, label)` puts the object alone on the locked layer «Hintergrund»
  (`Editor::backgroundLayerName()`, index 0 of the current page, created when missing; replaces, never stacks; one undo
  step), `removePageBackground`, `pageBackgroundLayer()`, `pageBackground()`.
- UI: `SimpleElementsRegister.{h,cpp}`. `ElementsRegister` (built on first show) has a search field, an overview with
  one `TileView` per section and «Alle anzeigen ›», a results page and a section page («‹ Elemente», scoped search,
  groups; icons as one scrolling list with Umriss/Gefüllt and category). `TileView` is a `QListView` in icon mode with
  a model of catalog indices (virtual, uniform tiles that fill the width); click → `SimpleSidebar::insertElement(id)`,
  drag → `shape:<id>`. On a section page the register sets the property `helpTopic` = `simple-elemente-<section key>`;
  the sidebar's «?» opens it once the German help has that anchor (else `simple-elemente` / the fallback).
  Thumbnails are requested by the delegate, rendered lazily (icons, charts and «Mehr» directly,
  objects through a hidden `Canvas` on a small document) and cached per id, size, colours, page size and scheme.
  `SimpleSidebar::insertElement` handles every id: charts trigger their action (a drop then moves the new chart to the
  drop point and `Document::mergeUndo` keeps one undo step; without the action the tile is disabled with the hint
  «Diagramme folgen in dieser Version.»), `more-*` the hooks (`insertQrCode`,
  `insertQrBill`, `insertBarcode`), `bg-*` the page background, `grid-*` is added in place, the rest is centred.
- First-start hints: `SimpleHints.{h,cpp}` (`MainWindow::simpleHints()`): three non-modal bubbles (child widget of the
  main window, arrow to the target) on the sidebar, the context bar and «Herunterladen»; `maybeShow()` after opening a
  document, leaving the start page and switching to «Einfach»; once per user (`QSettings` `simple/hintsShown`); only
  when `SimpleHints::setEnabled(true)` (main.cpp, not offscreen) unless `start(true)`; Hilfe › «Hinweise wieder
  anzeigen» (`helpShowHints`, visible in «Einfach» only) calls `reset()`.
- Small fixes: the status bar no longer reserves the width of the hidden busy panel (fixed minimum height instead);
  `simplestyle::radioSheet()` (SimpleWidgets.h) gives radio buttons a visible ring and dot in the dark scheme (download
  panel, resize dialog); `SimplePageStrip::setCompact` (automatic below a window height of 900 px: 40 px thumbnails with
  the number inside, grid view and zoom in one row).

### «Einfach»: registers «Layouts» and «Bildersuche» (0.96, ROKA 15.12.2026)

- Geometry without UI in `src/core/BasicLayouts.{h,cpp}` (namespace `vek::basiclayout`, tested in tst_core): 40 basic
  layouts in four groups (Nur Fotos, Foto und Text, Text, Mit Farbfläche). A `Field` (photo, round photo, polaroid,
  colour block, title, subtitle, body, quote, caption, list, agenda) is a rectangle in fractions of the margin area;
  edges in `bleed` reach the bleed instead («randlos»), interior edges move in by half the gap (edges in `tight` touch),
  `inset` keeps text off the edge of a colour block. `place(layout, page, margins, bleed, gap)` gives page rectangles
  and outlines (a polaroid is the largest rotated card that fits its field), so every layout fits portrait, landscape
  and square pages.
- Objects and UI in `src/app/SimpleLayouts.{h,cpp}`: `layoutLook(editor)` (colours from `elementColors`, fonts and
  paragraph styles from the CI or the document via `simple::documentStyleFor`), `layoutPage(editor)` (`marginArea`,
  bleed of `backgroundArea`, `gridGap`), `makeLayout(id, editor)` (empty SuperClip photo frames «Foto n» made with
  `simple::makePhotoFrame`, paragraph text frames with sample text that shrink until nothing overflows, colour blocks),
  `layoutThumbnail(...)` (QPainter: page in the page's proportions, gradient photo fields, titles in the title font,
  text as lines). `LayoutsRegister` (search, overview per group, «Alle anzeigen ›», results) shows `TileView`s; the
  tile view takes any `TileSource` (`SimpleElementsRegister.h`: id, name, tooltip, thumbnail, drag data), implemented by
  `ElementsRegister`, `LayoutsRegister` and `PhotosRegister`.
- Applying: `SimpleSidebar::applyLayout(id)` (click, Enter in the search, drop of `layout:<id>` on the canvas, deferred
  out of the drop). If `Editor::pageHasEditableObjects()`, a `QMessageBox` `simpleLayoutQuestion` asks «Layout
  hinzufügen» / «Seite ersetzen» / «Abbrechen» with «Nicht mehr fragen» (`simple::layoutMode()`, QSettings
  `simple/layoutMode`; «Wieder fragen» at the bottom of the register resets it). `Editor::applyPageLayout(objects,
  replace, label)` is one undo step; replace removes the objects of the unlocked visible layers (the locked background
  stays).
- «Bildersuche»: `ImageSearchRegister` (SimpleRegisters.h) embeds `ImageSearchPanel` (`Layout::Compact`) with its own
  scrolling list; click inserts (or fills the selected photo frame), drag data `photo:<row>`. «Fotos» (`PhotosRegister`)
  keeps «Bild einfügen …», the drop area, the images used in the document (`documentImageKeys()`, tiles with drag data
  `docimage:<key>`, click inserts again or fills the selected frame) and the link «Bilder im Internet suchen ›».
- Rail: the register buttons sit in a scroll area without scroll bars; `SimpleSidebar::fitRail()` picks the largest
  density that fits (`railDensity()`: normal 54 px, compact 44 px with smaller icons and text, tight = icons only).
- `simple::bigButton` is a `BigButton` with height-for-width: the button grows with its wrapped title and description
  (before, the fixed vertical size policy of `QPushButton` cut the second line off).
- No templates: `TemplatesEmptyState` (`TemplatesEmptyState.{h,cpp}`) replaces the empty list in the Vorlagen register
  (`TemplatesRegister::missingState()`) and on the start page (`StartPanel::templatesMissing()`): reason with the folder
  in use (`templates::globalFolder()`), «Ordner wählen …» (sets `global/templates/global` through `Options`, which also
  writes HKCU; disabled when the IT locks the folder) and on Windows «Vorlagen mit dem Setup installieren …»
  (`setupModifyCommand()`: `ModifyPath` of the TANGENTA entry under HKCU/HKLM `...\Uninstall`, the visible bundle
  before the hidden MSI; otherwise `update::downloadPage`). Tests replace the folder dialog and the launcher
  (`setFolderChooser`, `setLauncher`).

### «Einfach»: templates page by page, favourites, recently used (0.96, ROKA 15.12.2026; L04, L05, L22)

- Pages of a template: `io::pageSizes(path)` (core, reads only document.json, skips language variants),
  `templates::pageCount(path)`, `templates::pagePreview(info, page, maxSide)` (page 0 = `preview()`, others rendered from
  the last loaded template, cached on disk like the first page) and `templates::similar(info, all)` (same category,
  colour bucket, aspect) in `src/app/TemplatePages.{h,cpp}`.
- Editor: `insertTemplatePages(source, pages, label)` (chosen pages only) and `replacePagesWithTemplate(source, label)`
  (all pages of the document, with their language variants, replaced by the template's pages in the current page size;
  one undo step). `applyTemplatePage(source, page, …)` already took a page.
- Vorlagen register (`TemplatesRegister`): own tile delegate (image, two-line title, star, «2 von 5» while paging);
  hovering a tile pages through it (`hoverItem`, `stepHover`, 900 ms); click menu with page submenus
  (`simpleTemplateThisPage-<n>`, `simpleTemplateNewPage-<n>`), «Alle Seiten durch diese … ersetzen …» (question
  `simpleTemplateReplaceQuestion`, QSettings `simple/vorlagen/replaceNoAsk`), details and favourite toggle. The detail view
  (`SimpleTemplateDetail.{h,cpp}`, `TemplatesRegister::showDetail`) replaces the list inside the register: big preview,
  all pages, commands for the chosen page or all pages, star, «Ähnliche Vorlagen»; help topic `simple-vorlagen-details`.
- Start page tiles page through on hover and carry the star; the chip «Favoriten» filters (`\x01fav`).
- Favourites and recently used: `simple::Usage` (`SimpleUsage.{h,cpp}`, QSettings `simple/<area>/favorites|recent`,
  areas `vorlagen`, `layouts`, `elemente`, at most 12 recent, signal `changed(area)`). `TileSource::tileUsageArea()` turns
  on the star in `TileView` (painted by the shared delegate, toggled by a click on `TileView::starRect(row)`);
  `UsageSections` shows «Favoriten» and «Zuletzt verwendet» above the overview of Layouts and Elemente (hook in
  `ElementsRegister::buildOverview`; recent from `ElementsRegister::activate`, drops of `shape:` on the canvas and
  `SimpleSidebar::applyLayout`). `TileView::repaintSoon()` repaints while thumbnails are still being rendered.

## Real 3D (ray tracer)

`Object3D` (type `object3d`) holds a `d3::Scene` (`src/core/Scene3D.h`): bodies made of parts,
each part with its own material, plus scene rotation/position, camera, lights and environment.
A group converts into one body (one part per child), so it moves and rotates as a unit. Body
shapes:

- **Extrude / Inflate / Revolve** from a 2D profile. The profile becomes a sampled 2D signed
  distance field (`Render3D.cpp`, exact distances near the outline, propagated inwards); the
  3D distance comes from the cross section in the (distance, depth) plane: front and back face
  plus bevel pieces (segment or quarter ellipse: flat, round, cove). Inflate is a round bevel
  that reaches the middle of the shape. Revolve evaluates the profile at the radius around an axis.
- **Primitive**: sphere, box, cylinder, cone, torus, capsule as analytic distance functions.
- **Mesh**: OBJ (with MTL and image textures) or STL, triangles in a BVH (binned SAH). Meshes
  live in `d3::meshpool` and are stored in the `.vek` container as `meshes/<sha1>.obj`.
- **Fire** (`Fire3D.h`): particles rise from a wick disc or the upper edges of a profile, swirl,
  cool and turn into smoke. There is no time step: the paths are computed once from the seed into a
  voxel grid of emission and extinction, with a brightness CDF for sampling it as a light.

Non-mesh bodies can be sliced into layers and combined like vector shaping (`Combine`: weld, trim,
intersect, with a soft `blend`): a combining body acts on the result of the bodies before it,
brackets group bodies into one tool, and trim and intersect tools are invisible.

The renderer (`d3::render`) packs the scene into flat buffers (`src/core/rt/RtLayout.h`) and runs
one kernel, `src/core/rt/RtKernel.inc`, on one of several back ends:

| Back end | How | Build artifact |
|---|---|---|
| CPU | the kernel as C++ member functions, rows on all cores (`RtCpu.cpp`) | none |
| Vulkan, Direct3D 11/12, Metal, OpenGL | Qt RHI compute shader (`RtRhi.cpp`) | `resources/rt/raytrace.qsb` (SPIR-V, GLSL 430, HLSL + precompiled DXBC, MSL) |
| CUDA | driver API loaded at run time, PTX module (`RtCuda.cpp`) | `resources/rt/raytrace.ptx` (compute_52) |

The kernel source is written in the common subset of C++, CUDA and GLSL (no recursion, no
pointers, no swizzles, `RT_FN`/`RT_OUT`/`RT_INOUT` macros; `RtMath.h` supplies GLSL-style vector
types for C++ and CUDA). `tools/build-rt-kernels.py` generates the shader pack (qsb from Qt
ShaderTools; DXBC via `d3dcompiler_47.dll` on Windows, so Direct3D needs no minute-long compile at
the first frame) and the PTX (NVRTC from `pip install nvidia-cuda-nvrtc-cu12`), and writes
`kernel.sha256`; `tst_render` fails when the artifacts are older than the sources. Building
TANGENTA itself needs neither CUDA nor ShaderTools; Vulkan headers are vendored in
`third_party/vulkan-headers`.

Rendering is tiled (512 px on the GPU, 256 px on the CPU) with adaptive sample batches of about
40 ms per GPU call (Windows aborts GPU calls after 2 s) and progressive passes (1, 4, 16, …
samples) for previews. `Backend::Auto` tries CUDA, then the platform's RHI back ends, then the CPU;
software rasterizers (llvmpipe, lavapipe) are skipped. Every GPU back end must match the CPU image
(`tst_render gpuBackendsMatchCpu`: mean deviation 0.02 of 255 on all of them).

Shading is a path tracer (`tracePath`): next-event estimation of lights and environment with
multiple importance sampling, Russian roulette and 3, 6 or 10 bounces by quality; a single sample
gives a calm preview without scattering. Materials are layered GGX microfacets (clear coat, metal
with measured colours or dielectric Fresnel, anisotropy, diffuse with energy compensation),
translucency scattering inside the body, and glass with Fresnel, refraction, total internal
reflection, Beer absorption and dispersion (one sampled wavelength per path). Lights
(`LightKind`): point light as sun, bulb or spotlight, tube and panel, with colour temperature.
Without an HDRI the environment is a studio or a computed sky. The page is a shadow catcher; rays
that leave the scene downwards see what lies underneath on the page (`RenderRequest::backdrop`), so
glass refracts the drawing below it. Afterwards `Render3D.cpp` denoises with Intel Open Image
Denoise on albedo and normal AOVs (`Denoise3D.h`, unchanged image without the library) and adds
bloom and a star filter on point highlights.

### Materials, textures and environments

Each part's `d3::Material` carries a `Texture`: either an image set (colour, OpenGL normal map,
roughness map, metal map; planar, box/triplanar, cylinder, sphere or mesh UV mapping) or one of
32 procedural patterns computed in the kernel (`pattern()` in `RtKernel.inc`: wood, marble,
granite, concrete, bricks, tiles, hexagons, terrazzo, cork, leather, fabric, carbon, hammered
metal, rust, metallic flakes, planks, diamond plate, stucco, camouflage, dots, ripples, clouds,
lava, scales, herringbone, basket weave, perforated metal, malachite, …). Patterns return two
colour weights, a height (bump) and a roughness factor, and are sharp at any resolution.

`Environment::hdri` names a Radiance `.hdr` in `d3::hdrpool` (`Hdri3D.h`, stored in the `.vek`
container as `environments/<sha1>.hdr`). The kernel samples it for reflections and refraction and
uses a 32 × 16 cosine-convolved irradiance map for diffuse ambient light. The panorama is oriented
like a product shot: up = page up, centre = towards the camera.

`d3::library` (`MaterialLibrary.h`) lists 39 procedural presets plus photo materials and HDRIs
from library folders (`materials/<id>/{color,normal,roughness,metalness,preview}.jpg + meta.json`,
`environments/<id>/{environment.hdr,preview.jpg} + meta.json`). The bundled base set
(`resources/materials3d`, 40 materials and 8 HDRIs from ambientCG and Poly Haven, all CC0, about
38 MB) is fetched by `tools/fetch-material-library.py` and installed next to the program like the
dictionaries. `MaterialDownloader` (app) browses the ambientCG and Poly Haven APIs and installs
further items into the user folder; Poly Haven requires the user agent `TANGENTA` and a visible
"Poly Haven" credit in the UI that lists their items.

### Print and export (stage 5)

3D objects are printed and exported at the output resolution instead of the screen image, with
the body edge as a vector path:

- **Resolution.** `Canvas::outputJob3D` decides it per object: vector devices (PDF, SVG, EPS/DXF
  through `VectorRecorder`) use the scene's `PrintOutput::dpi` (default 600, 72–2400), printers
  and images their own resolution capped by it; at most 400 megapixels per object. The value is
  rounded to 0.01 dpi so that preparation and painting compute the same cache key.
  `PrintOutput::samples` overrides the quality's sample count. The settings live in the scene
  (`output` in its JSON) and are left out of the screen key, so changing them never re-renders
  the view.
- **Tiles.** `d3::renderTiles` renders any pixel region of a large image in tiles (1024 px plus
  a 32 px margin). Rays and random numbers use global pixel coordinates (the kernel already
  dispatches tiles at their image position), so tiles match the whole image exactly; denoising
  runs per tile with its margin, and bloom and the star filter come from a reduced image of the
  whole (at most 2 megapixels, sampled bilinearly) instead of ending at tile borders. Memory is
  one tile, never the whole image.
- **Silhouette.** `d3::renderPrint` first renders a coverage mask of the bodies: the scene from
  `d3::maskScene` (no page shadow, lights, occlusion, glass, bloom or depth of field) with
  `RenderRequest::volumes = false` (no fire or smoke), one sample at each mask pixel centre, at
  twice the output resolution (once or coarser above 64 megapixels), only inside the projected
  hull of the bodies, and with `RenderRequest::geometryPixel` set to the output pixel so the
  distance fields and hit threshold equal those of the image. `trace::maskOutline` (pixel-edge
  loops and Potrace curve fitting, `Vectorizer.cpp`) turns it into a path in the scene plane; it
  lies within about a quarter output pixel of the rendered alpha edge (`tst_render
  printSilhouetteMatchesEdge`). Depth of field turns the silhouette off (soft edges are real).
- **Body and rest.** Each rendered tile is split with the mask coverage: `body` (opaque RGB32,
  one pixel overlap to the right and bottom so viewers show no seams) holds the bodies, and
  pixels the edge passes through continue the pure body pixels around them; `rest` (premultiplied,
  unclipped) holds what is not a body — the shadow catcher, bloom, flames, smoke — and continues
  the pure page pixels under the edge. The output draws `rest`, then clips with the silhouette and
  draws `body`, so the edge against the page is the vector path at any zoom while soft shadows
  are never cut off. Image export skips the mask (the device resolution is the edge).
- **Cache and progress.** `output3d` (app) keeps results by key (scene hash without output
  settings, output settings, area, size, resolution, backdrop, clip): up to 128 MB per result in
  memory, the rest as PNG tiles in a session folder, 384 MB / 4 GB overall, least recently used
  first. Print, PDF, SVG and image export call `Canvas::prepare3DOutput` before opening the
  device: it collects the 3D objects of the pages and renders the missing ones with
  `Render3DQueue::post` in the worker thread (GPU back ends as usual) while a window-modal
  progress dialog with «Abbrechen» and the status bar show progress; cancelling aborts the export
  before the file is written. `Canvas::paint3D` then only draws the cached result (a miss, e.g.
  inside an effect raster, renders synchronously without a dialog).
- **Vector output (simplified).** With `PrintOutput::Mode::Vector` and a suitable scene
  (`d3::vectorApplies`: opaque, no mirror, no fire, no depth of field) `d3::renderVector` emits
  only paths: one sample per pixel at the pixel centre (at most 1.5 megapixels) with albedo and
  normal AOVs (`RenderRequest::aovs`); each normal is rounded to a facet (latitude rings every
  8°), shaded with the scene lights (Lambert plus ambient), albedo in 32 steps; equal colours
  are one face, thin or tiny speckles join their neighbour, and each colour is traced with
  `trace::maskOutline`, grown by one pixel and clipped by the silhouette so neighbours leave no
  gaps. Visibility comes from the ray tracer's first hit, so faces never overlap and need no
  depth sorting (a geometric tessellation with painter's sorting would need meshes of every body
  kind, including blends and trims). The page shadow becomes three nested translucent black
  steps. The result does not depend on the device or resolution.

### User interface

- **Rendering on the canvas.** `Canvas::paint3D` draws an `Object3D` as an image of its scene
  plane (`Object3D::renderBounds`), placed with the object's transform, so moving, scaling or
  rotating the object on the page never re-renders. `Render3DQueue` (app) renders in one worker
  thread, which owns the GPU devices (`d3::render` keeps them per thread). Each view has a slot
  (the object id; library thumbnails use the top bit); a new request for a slot replaces the
  waiting one or cancels the running one, and progressive passes are shown as they arrive. The
  image resolution is the zoom rounded up to a power of two, at most 4 megapixels; until the
  first pass arrives the outline is filled in the part colour. Glass and mirror scenes get what
  lies below the object on the page as backdrop (`paintBackdrop`, cached until the next document
  change). Print and export take the separate output path below.
- **Commands** (`Editor3D.cpp`, menu Effects > 3D): convert the selection into one scene (each
  top-level object, a group as a whole, becomes a body) or one 3D object per object; revert to
  the stored source objects (following later moves); insert primitives and flames; import OBJ/STL
  (also by File > Import and by dropping files on the canvas); weld, trim and intersect 3D
  objects; `set3DScene` is the single undo step for every scene change.
- **Rotate 3D tool** (`Rotate3DTool`): dragging inside the circle rotates the scene like a
  trackball (axis = camera back × drag direction, composed with the current rotation and turned
  back into Euler angles); on the rim it rotates in the picture plane; Ctrl rotates the body under
  the pointer, Alt moves it (Shift+Alt in depth), Shift orbits the camera. Lights are suns on the
  circle: centre = from the front, rim = grazing. While dragging, `Canvas::set3DPreview` shows the
  new scene at half resolution with two samples; releasing commits one undo step.
- **3D docker** (`Object3DDocker`): body selection (all or one), tabs Shape (kind, depth,
  inflation, axis, primitive size, bevel, slices, fire, body and scene rotation/offset, shadows),
  Material (part selection, `MaterialBrowser` with photo previews and rendered spheres for
  procedural materials, surface values, pattern, mapping), Light (list, kind, direction, height,
  colour and temperature, strength, softness, ambient, occlusion) and Scene (camera, bloom and
  star filter, HDRI, studio or sky, shadow on the page, quality, last back end and render time).
  `MaterialDownloadDialog` searches ambientCG and Poly Haven and shows the source credit. Options >
  Global > 3D chooses the back end (`global/3d/backend`) and lists the graphics devices found.
