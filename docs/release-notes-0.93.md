## TANGENTA 0.93

The biggest TANGENTA release so far: **real 3D with a physically based path tracer**, **tables that work like a
small spreadsheet** with Excel and Calc import, **imposition** that scales pages, **artistic strokes that are
really drawn**, **AI cut-out in one click** and a new **AI image editing** dialog, a much stronger
**SuperTrace**, professional **typography and layout**, built-in **help**, and a
large round of speed, memory and stability work.

### New: real 3D
- **3D objects** right in your drawing: extrude, inflate or revolve your own shapes and lettering, basic solids
  and your own OBJ models. Rotate them with the 3D tool; lights and suns are handles you drag.
- **Physically based path tracer**: GGX microfacets with anisotropy (brushed metal), measured metal colours,
  clear coat, glass with Fresnel and dispersion (diamonds sparkle in rainbow colours), global illumination,
  next-event estimation, denoiser, bloom and star filter, sparkle lights.
- **Lights like in a photo studio**: spotlight, neon tube, indirect LED panel, sun (direct, overcast, behind fog),
  morning and evening light, colour temperature in Kelvin, sky model or computed studio when there is no HDRI.
- **Material library**, texture maps and **HDRI environments** with download, material presets such as gold,
  chrome, copper, diamond, crystal and frosted glass.
- **Fire and smoke** from particles: candle flames and burning lettering (Effects → 3D → Insert Flame).
- Slice into layers, translucency, objects that rest on each other, weld/trim/intersect for 3D objects.
- Renders on the CPU, on the GPU (Qt RHI) and with CUDA.

### New: tables like a small spreadsheet
- Type directly into cells like in Word or Excel; Enter moves down, Shift+Enter breaks the line.
- **Formulas** with point-and-click references (`=SUM(` then drag over the cells): SUM, AVERAGE, MIN, MAX, MEDIAN,
  COUNT/COUNTA/COUNTBLANK, PRODUCT, STDEV, ROUND/ROUNDUP/ROUNDDOWN, ABS, SQRT, INT, IF, COUNTIF, SUMIF, AVERAGEIF
  (with wildcards), PERCENTILE/QUANTILE, P95 and band means like P0595, TRIMMEAN, SORT (spills), DATE, YEAR, MONTH,
  DAY, WEEKDAY, AND, OR, NOT, ISERROR, IFERROR, ISTEXT, ISBLANK, ISNUMBER, UPPER, LOWER – German and English names,
  times and dates you can calculate with.
- **Import or link CSV, Excel (.xlsx) and Calc (.ods)** with sheet selection. A linked table updates itself when
  the file changes. Imported sheets look like in Excel: column widths, row heights, merged cells, fonts, fills
  (including theme colours), hairlines and coloured borders, alignment, vertical text, Excel number formats
  (`[h]:mm`, red/blue sections, dates, weekdays), conditional formatting and the 1904 date system. Formulas that
  TANGENTA cannot compute (other sheets, names) show the result saved in the file.
- **Visible section (viewport)** chosen graphically in a preview of the sheet: drag the frame by its corners and
  edges, move it, pick whole rows or columns, fixed header rows and columns (taken from Excel's freeze panes).
  On the page you scroll with the mouse wheel, Shift+wheel and scroll bars. Large tables (1200 × 100 cells)
  stay fast.
- Column and row headers like in Office, drag column widths and row heights, cell colours, bold, alignment,
  vertical text, per-side borders, number formats (number, percent, currency, time, date, text), merge and split.
- Everything is in the **Table** menu.

### New: layout and typography
- Character and line spacing, space before/after, indents, **columns** in paragraph text, **text wrap** around
  objects.
- **Styles**: paragraph, character, object and colour styles; change a style and everything using it follows.
- **Layer manager**: active layer, master layers, visible/printable/locked, move objects between layers.
- **Automatic page numbers** (page number and page count fields, master layer).
- **Mail merge**: placeholders in text, CSV data, preview per record, PDF and print.
- **Perspective drawing**: floor and wall planes, shapes land flat and stay editable.
- **Live path effects** (roughen, round corners, bend, pattern along path, mirror and rotational symmetry) and
  symmetry drawing.
- **Variable stroke width** with width profiles and a profile editor.
- **LiveSketch** tool: draw over a stroke to average it, continue to extend it.
- **Barcodes** (EAN-13, EAN-8, UPC-A, Code 128, ITF) as editable objects.
- **Tiling clones** with symmetries, offsets and colour variations; **linked effects**.
- **Collect for output**: document, PDF, fonts, images and a report in one folder.

### New: imposition, drawing and images
- **Imposition** scales pages: fit, shrink or enlarge, or go straight to A6, A5, A4, A3 or A2 (e.g. A4 pages as an
  A5 booklet); big Back/Next buttons right under the sheet preview, Page Up/Page Down.
- **Artistic strokes are really drawn**, stroke by stroke like a person would: pencil sketch, charcoal,
  impressionism with a slider from detailed (Renoir) to loose (Monet), and watercolour with glazes.
- **SuperTrace**: detects gradients and turns them into gradient fills, **centerline** and **contour line**
  tracing besides outline tracing, busy indicator while it recalculates.
- **PDF import** like images: drag and drop, choose pages, existing pages stay.
- SuperClip by dragging with W (add) and R (replace).
- Guides snap to objects and to the page while you drag them.

### Improved: AI cut-out and AI image editing
- **Cut Out with AI in one click** is now the first step of the Cutout Assistant (Bitmaps menu): locally with a
  segmentation model (BiRefNet, no image leaves your computer) or via OpenAI. The AI finds the subject, draws the
  edge band and fills it; you only touch up where needed. ONNX Runtime for the local model is included in every
  package.
- **Cutout Assistant for difficult edges** (hair, fur) reduced to three tools: *Draw Edge*, *Eraser* and *Fill*.
  Drawing and preview are clearly separated; the edges are computed when you click *Preview*, on all processor
  cores. Shift the edge inwards or outwards, edge width and hardness, remove colour fringes, check the result on
  checkerboard, black, white, grey or green, scroll bars when zoomed in. Refilling replaces a wrong fill.
- **Optimize Image with AI** (Bitmaps menu) has a new dialog with a **large preview**: zoom in with the mouse
  wheel up to 16×, drag to move, and drag the **before/after split** across the picture to compare. Every request
  adds a variant; colour and light can be transferred to your sharp original or the AI image taken as it is.
- **Progress window** for both: provider and model, the steps *Send*, *AI working* and *Apply* with a progress
  bar, a token estimate before the answer and the tokens used afterwards, and the **intermediate images** while
  OpenAI is still painting (models without them are retried in one piece).

### New: help and integration
- **Built-in user help** (Help → Help Contents) in English and German; **F1** jumps to the matching chapter for
  the dialog, docker or tool you are in. Also online at tangenta.ch.
- **Update notice** when a new version is out (can be switched off).
- **Standard toolbar is customizable** like your own toolbars.
- **File → Recent Files** with the ten most recent drawings.
- **MCP interface** for external programs (Options → MCP, fixed port, key, read-only mode, `--mcp[=PORT]`) and a
  Claude skill that can be installed from the options.
- **Help → Tutorial Videos** opens the TANGENTA channel on YouTube.
- Share as PDF: the file dialog shows folders and drives in the sidebar and starts in Documents.

### Faster and leaner
- **Memory**: images are kept as a bounded cache with older states on disk, shown only at the resolution you see
  (in tiles for large images). A 24-megapixel photo now needs 71 MB instead of 323 MB, after three effects 198 MB
  instead of 1472 MB; a 52-page calendar about 100 MB.
- **Snapping** with many objects: under 1 ms per mouse move instead of about 430 ms.
- Moving many objects without delay; the text tool opens without the 1.6-second pause.
- Large tables: drawing a 1200 × 100 table takes 0.05 s instead of seconds.

### Fixed
- Selected text was invisible in some dialogs and input fields.
- SuperTrace computed its preview on the main thread (the window froze for up to 25 s).
- The view jumped after opening or resizing; the page now stays where it was.
- Drop shadow and block shadow: dragging the start moved the end; invisible end handle.
- Choosing the perspective tool already converted the object to curves.
- The tool cursor stayed from the previous tool; value windows covered the handles while dragging.
- Menu check marks were missing in the main window.
- Font field: search and drop-down did not work; recently used fonts now stay on top.
- Transparency and blur "fade to edges" now fade evenly to all four edges.
- Effect handles: an object shrank into its top-left corner while dragging.
- 3D: the shadow catcher no longer darkens the open side; brushed gold, glass noise and several docker issues.
- Toolbars removed but not yet deleted crashed TANGENTA on exit under Linux.
- Dialog buttons follow one order everywhere: extra buttons left, Cancel, main action on the right.
- The vectorize dialog fits on 1366 × 768 screens; the property bar keeps its height.
- Many more fixes found by the new automatic release test, which operates every menu command (295), every
  dialog (116), every tool and every handle like a person would, and by the recordings of the tutorial videos.

### Packages
| File | System |
|---|---|
| `TANGENTA-0.93-x64-setup.exe` | Windows 10/11, setup wizard (`/quiet`, `/passive`) |
| `TANGENTA-0.93-x64.msi` | Windows, network deployment (`msiexec /i … /qn`) |
| `TANGENTA-0.93-macos.dmg` | macOS 13 or newer, Apple silicon and Intel |
| `tangenta_0.93-1.debian12_amd64.deb` etc. | Debian 12/13, Ubuntu 24.04/26.04 (`sudo apt install ./…`) |
| `TANGENTA-0.93-x86_64.flatpak` | every Linux system with Flatpak (`flatpak install --user …`) |

**AI features** need your own API key (OpenAI or Google Gemini for image editing) or a Claude subscription for the
assistant; costs are billed by the provider. ONNX Runtime for the local cut-out is now included in the Windows,
Linux and Mac packages.

**macOS:** the Mac version is not notarized by Apple yet. On first start open *System Settings → Privacy & Security*
and click *Open Anyway*, or run `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`.

**Windows:** the packages are not signed yet. If Windows shows "Windows protected your PC", click *More info* → *Run anyway*.

Checksums: `SHA256SUMS-0.93.txt` (`sha256sum --ignore-missing -c SHA256SUMS-0.93.txt`).

### A free alternative to CorelDRAW
Looking for a **free CorelDRAW alternative** for Windows, macOS or Linux? TANGENTA works the way CorelDRAW users
are used to – menus, shortcuts, dockers, PowerClip-style SuperClip, PowerTRACE-style SuperTrace – opens **CDR and
CMX** files and saves CDR, and goes far beyond it: real 3D with a path tracer, an AI assistant that draws vectors in
your document, AI image editing and local background removal, tables with Excel import and live linking, and all
of it free and open source under the GPL.

*CorelDRAW, PowerClip and PowerTRACE are trademarks of Corel Corporation. TANGENTA is an independent project and is
not affiliated with or endorsed by Corel Corporation.*
