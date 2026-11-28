<p align="center">
  <img src="resources/brand/tangenta-256.png" width="128" alt="TANGENTA">
</p>

<h1 align="center">TANGENTA</h1>

<p align="center">
  <b>Vector graphics the way you know it – free, for Windows, macOS and Linux, with a built-in AI assistant.</b>
</p>

<p align="center">
  <a href="https://github.com/roli8200/tangenta/releases/latest"><img alt="Download" src="https://img.shields.io/badge/Download-Windows%20%7C%20macOS%20%7C%20Linux-2f6fdf?style=for-the-badge"></a>
  <a href="LICENSE"><img alt="GPL-3.0" src="https://img.shields.io/badge/License-GPL--3.0-6c3fb5?style=for-the-badge"></a>
  <img alt="Qt 6" src="https://img.shields.io/badge/Qt-6.10-41cd52?style=for-the-badge">
  <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-00599c?style=for-the-badge">
</p>

<p align="center">
  <img src="docs/screenshots/01-hauptfenster.png" alt="TANGENTA with a poster" width="900">
</p>

---

## A free alternative to CorelDRAW

Looking for a **free CorelDRAW alternative** for Windows, macOS or Linux? TANGENTA works the way CorelDRAW users
are used to – menus, shortcuts, dockers, SuperClip instead of PowerClip, SuperTrace instead of PowerTRACE – opens
**CDR and CMX** files and saves CDR. And it goes far beyond: **real 3D with a physically based path tracer**, an
**AI assistant that draws vectors** in your document, AI image editing and local background removal, **tables
with Excel import and live linking**, mail merge, live path effects and much more – free and open source.

## The tools you know. No subscription, no lock-in.

TANGENTA is made for people who have worked with classic vector graphics software for years. Menus,
shortcuts, dockers and tools sit where your hand expects them: F6 draws a rectangle, Ctrl+Q converts to
curves, G starts the interactive fill. Instead of license fees you get free software under the GPL.
Your files stay with you.

- **Familiar workflow**: standard toolbar and property bar, toolbox with flyouts, dockers and an
  Options dialog laid out the way you are used to.
- **Precise**: measurements in mm, number fields that calculate (`297/2`). Snapping to nodes, guides
  and the page, dynamic guides.
- **Fast and lean**: a native program in C++ and Qt 6. It starts in seconds and installs with one
  click or silently across the network.
- **Your language**: the interface speaks English, German, French, Italian, Spanish, Portuguese and Simplified Chinese (View > Language).
- **Open**: your document is a plain file. Opens CDR, CMX, PDF, AI, SVG, EPS and DXF. Exports PDF, SVG,
  EPS, DXF and all common image formats. Scripting in JavaScript.

## An AI assistant that really draws

<p align="center">
  <img src="docs/screenshots/02-ki-assistent.png" alt="The AI assistant adds stars and a moon" width="900">
</p>

Say what you need and the assistant works directly in your document. For this picture it got just one
sentence: *"Put three small glowing stars in the sky and a subtle moon next to the title."* It looked at
the poster and drew the stars and the moon as vectors. It cut out the crescent with "Back Minus Front",
checked the result itself and then reported what it had done.

- **Draws real vectors**: shapes, text and whole illustrations as editable curves.
- **Operates TANGENTA**: group, align, weld shapes, convert to curves, trace bitmaps, export.
- **Sees what it does**: it looks at the page as an image and corrects itself.
- **Searches images and the web** and inserts photos with author and license.
- **One Ctrl+Z** undoes everything it changed in a single answer.
- **Your choice of provider**:
  - **Claude through your subscription** (Pro or Max, via Claude Code) without API costs.
  - Claude, OpenAI, Google Gemini or DeepSeek with your own API key.
  - Your own Ollama or LiteLLM server.
- **Read-only if you want**: without the "may edit" checkbox it touches nothing.

## Turn bitmaps into vectors

<p align="center">
  <img src="docs/screenshots/03-supertrace.png" alt="SuperTrace: before and after" width="900">
</p>

**SuperTrace** traces logos, line art, clip art and photos. You see before and after side by side
and adjust detail, smoothing, number of colors and background live. Colors can be merged or replaced.
Quick Trace does the whole job with a single click.

## Photos: AI retouching and precise cut-outs

**Optimize image with AI** (Bitmaps menu) lets an image model edit your photo: remove colour casts,
fix exposure and contrast, bring back natural colours, emphasize the sky, sharpen, denoise, smooth
skin, restore old photos or colourize black-and-white pictures. Pick the tasks, a look and a wish in
your own words.
- **Your original stays sharp**: TANGENTA compares the AI result with your photo and transfers colour
  and light onto the original, in full resolution and colour depth. For tasks that change the content
  (sharpen, restore, colourize) you can take the AI image itself.
- **Variants**: every request adds a variant to compare; strength and the classic sliders fine-tune it.
- **Providers**: OpenAI (gpt-image) or Google Gemini with your own API key. Alternatively the AI only
  suggests slider values and TANGENTA does the computing.

The **Cutout Assistant** (Bitmaps menu) removes backgrounds: **Cut out with AI** does it in one click, locally
with a segmentation model (BiRefNet, nothing leaves your computer) or via OpenAI. For difficult edges you touch
it up by hand: paint a green band over the edge, fill the inside, and TANGENTA computes the opacity of every
pixel in the band (closed-form matting), so fine hair stays and colour fringes are removed. Brushes to keep or
remove details, edge shift, feather and hardness, preview on checkerboard, black, white or green.

## Real 3D with a path tracer

Extrude, inflate or revolve your own shapes and lettering, add basic solids or your own OBJ models, and render them
right in the drawing with a **physically based path tracer**: brushed metal, measured metal colours, clear coat,
glass and diamonds with dispersion, global illumination, denoiser, bloom and star filter. Light them like in a
photo studio – spotlight, neon tube, LED panel, sun, morning and evening light, colour temperature in Kelvin – or
with an HDRI environment from the built-in download. Even **fire and smoke**: candle flames and burning lettering.
Renders on the CPU, the GPU or with CUDA.

## Tables that calculate – with Excel and Calc import

Type into cells like in Word or Excel, write **formulas** with point-and-click references (SUM, AVERAGE, IF,
COUNTIF, SUMIF, ROUND, PERCENTILE, P95, TRIMMEAN, SORT, DATE, WEEKDAY and many more, German and English names),
calculate with times and dates, and format cells with number formats, colours, borders and vertical text.
**Import or link** CSV, Excel and Calc files: linked tables update themselves when the file changes, and imported
sheets keep their look – column widths, merged cells, fonts, fills, borders, Excel number formats and conditional
formatting. For big sheets you pick the **visible section** in a preview by dragging a frame, with fixed header
rows and columns; on the page you scroll through the rest.

## Layout and typography for real documents

Paragraph and character styles, columns, text wrap around objects, character and line spacing, indents, a
baseline grid, automatic page numbers, a layer manager with master layers, **mail merge** from CSV data,
**imposition** for booklets that scales pages (for example A4 pages as an A5 booklet), and **collect for output**
with document, PDF, fonts and images in one folder.

## Millions of free images, right inside the program

<p align="center">
  <img src="docs/screenshots/04-bildersuche.png" alt="Image search across several archives" width="900">
</p>

The **image search** queries several archives at once:
- without a key: Wikimedia Commons, Openverse and Icons8
- with your own key: Flaticon, Magnific (Freepik), Pixabay, Unsplash and Pexels

Every tile shows title, license and source; the globe opens the image's page. You choose the
resolution up to the original, and the credit is kept in the object name after inserting.

## Everything a graphic needs

| | |
|---|---|
| **Drawing** | rectangle, ellipse and arc, polygon and star, spiral, freehand, LiveSketch, 2-point line, Bézier, artistic media, perfect shapes, perspective drawing on floor and wall planes, symmetry drawing, barcodes (EAN, UPC, Code 128, ITF), dimensions, connectors |
| **Shaping** | Shape tool with all node types, knife, eraser, crop, weld, intersect, trim, outline to object, join curves |
| **Fill and outline** | uniform, gradient, pattern, texture, mesh fill, interactive fill, arrowheads, line styles, variable stroke width with width profiles |
| **Effects** | blend, contour, extrude, envelope, perspective, drop shadow, transparency, lens, bevel, blur, SuperClip, live path effects (roughen, round corners, bend, pattern along path, symmetry), tiling clones, linked effects, real 3D with path tracer, fire and smoke |
| **Text** | artistic and paragraph text, paragraph/character/object/colour styles, columns, text wrap, character and line spacing, indents, baseline grid, linked frames, text on path, bullets, drop caps, automatic page numbers, hyphenation, spell checking, QuickCorrect |
| **Bitmaps** | import up to camera raw files (NEF, CR2, CR3, ARW, DNG …), tone curve, brightness/contrast, color balance, live bitmap effects, filters, artistic strokes that are really drawn (pencil, charcoal, impressionism from Renoir to Monet, watercolour), SuperTrace with gradient detection and centerline tracing, AI image editing, Cutout Assistant with AI cut-out |
| **Document** | pages with master page, layer manager with master layers, object manager, symbols and clones, guides, grid, tables with formulas and Excel/Calc import or link, mail merge, unlimited undo |
| **Exchange** | open: CDR (with transparency, PowerClip, gradients and mesh fills), CMX, PDF, AI, SVG (including Inkscape), EPS/PS, DXF, images. Export: CDR (X6 or X3), PDF, SVG, EPS, DXF, PNG, JPEG, TIFF, WebP, PSD, HTML. Clipboard in both directions |
| **Printing** | print preview, imposition for booklets and step-and-repeat with page scaling (A6 to A2), collect for output |
| **Automation** | JavaScript scripting with editor and its own API, AI assistant, MCP interface for external programs and Claude |
| **Workspace** | several documents in their own windows, your own toolbars by drag & drop from Options > Customization > Commands, customizable standard toolbar, icons on every menu command, adjustable interface size, recent files, built-in help with F1, update notice |

The most important shortcuts and moves are listed in [docs/usage.md](docs/usage.md); the full user help is built
in (Help > Help Contents, F1) and online at [tangenta.ch](https://tangenta.ch/en/help/). Tutorial videos:
Help > Tutorial Videos.

## Installation

### Windows 10 / 11

[Download the latest version](https://github.com/roli8200/tangenta/releases/latest). There are two
packages:
- `TANGENTA-<version>-x64-setup.exe` with a setup wizard
- `TANGENTA-<version>-x64.msi` for network deployment

Silent installation, e.g. via GPO, Intune or a script:

```bat
TANGENTA-0.93-x64-setup.exe /quiet
msiexec /i TANGENTA-0.93-x64.msi /qn INSTALLFOLDER="D:\Programs\TANGENTA" DESKTOPSHORTCUT=1
```

The packages are not signed yet. If Windows shows "Windows protected your PC", click *More info* →
*Run anyway*.

### macOS 13 or newer

`TANGENTA-0.93-macos.dmg` runs on Macs with Apple silicon and with Intel processors. Open the disk image
and drag TANGENTA into *Applications*.

The Mac version is not signed by Apple yet. On first start macOS refuses to open it: open
*System Settings* → *Privacy & Security*, scroll down and click *Open Anyway* next to TANGENTA. Or in the
terminal: `xattr -dr com.apple.quarantine /Applications/TANGENTA.app`

The Mac version is built automatically on GitHub Actions and has had less hands-on testing than the
Windows and Linux versions. Feedback is welcome.

### Debian and Ubuntu

One package each for Debian 12, Debian 13, Ubuntu 24.04 and Ubuntu 26.04. Qt 6.10 is included.

```sh
sudo apt install ./tangenta_0.93-1.debian12_amd64.deb
```

### Other Linux systems (Flatpak)

For Fedora, openSUSE, Arch, Mint and every other system with Flatpak. Flatpak fetches the KDE runtime
(Qt 6.10) from Flathub during installation.

```sh
flatpak install --user TANGENTA-0.93-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Build it yourself: `packaging/flatpak/build-flatpak.sh` (needs `flatpak` and `flatpak-builder`).

### Build from source

The complete toolchain is described in [BUILD.md](BUILD.md), with diagrams of the process. In short:

```sh
make test && make run              # Linux
mingw32-make test                  # Windows
```

## Contributing

Bug reports, feature requests and pull requests are welcome. Every feature has a test in `tests/` that
operates the program like a person would: with real mouse and keyboard events, without a screen. The
architecture is described in [docs/architecture.md](docs/architecture.md), the scripting API in
[docs/scripting.md](docs/scripting.md).

## License

TANGENTA is free software under the [GNU General Public License 3.0 or later](LICENSE).
Bundled with it:
- [miniz](https://github.com/richgel999/miniz) (MIT)
- [Potrace](https://potrace.sourceforge.net/) (GPL)
- [LibRaw](https://www.libraw.org/) (LGPL/CDDL)
- [Hunspell](https://hunspell.github.io/) (LGPL/MPL)
- [libcdr](https://wiki.documentfoundation.org/DLP/Libraries/libcdr) and librevenge (MPL 2.0) for CDR and CMX files
- [Little CMS](https://www.littlecms.com/) (MIT)

For EPS/PS import TANGENTA uses [Ghostscript](https://www.ghostscript.com/) (AGPL).

The photos in the image search above come from Wikimedia Commons; license and author are shown on
each tile.

*CorelDRAW, PowerClip and PowerTRACE are trademarks of Corel Corporation. TANGENTA is an independent project and is
not affiliated with or endorsed by Corel Corporation.*
