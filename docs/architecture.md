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
ITF, drawn with the object's fill), `qrcode`, `superclip`, `connector`, `object3d`.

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
never writes into the template. `src/shell/ThumbnailProvider.cpp` builds `tangenta-thumbs.dll`, an
Explorer `IThumbnailProvider` without Qt (WIC and miniz over the Explorer's `IStream`) that shows
`thumbnail.png` for both types.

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

GPL-3.0-or-later. miniz is licensed under MIT and therefore compatible. Loaded at run time, not
linked: ONNX Runtime (MIT), Intel Open Image Denoise (Apache 2.0), Ghostscript (AGPLv3, combinable
under GPLv3 § 13). Models: BiRefNet and Informative Drawings (MIT), Depth Anything V2 Small
(Apache 2.0), AdaIN weights (MIT).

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
  the first page is rendered and cached.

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
- **Help**: `tools/build-help.py` turns `docs/help/<language>/*.md` into the Qt resource
  `:/help/<language>/` and the website pages. `HelpWindow` has contents and full-text search; F1
  goes to `MainWindow::helpTopic()` (dialogs by class, dockers by name, else the active tool),
  also inside modal dialogs.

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

### User interface

- **Rendering on the canvas.** `Canvas::paint3D` draws an `Object3D` as an image of its scene
  plane (`Object3D::renderBounds`), placed with the object's transform, so moving, scaling or
  rotating the object on the page never re-renders. `Render3DQueue` (app) renders in one worker
  thread, which owns the GPU devices (`d3::render` keeps them per thread). Each view has a slot
  (the object id; library thumbnails use the top bit); a new request for a slot replaces the
  waiting one or cancels the running one, and progressive passes are shown as they arrive. The
  image resolution is the zoom rounded up to a power of two, at most 4 megapixels; until the
  first pass arrives the outline is filled in the part colour. Print and export call
  `Render3DQueue::renderNow`, which runs before all other jobs, at the output resolution but at
  most 300 dpi and 24 megapixels. 3D objects are always output as images; vector output (planned
  as stage 5) does not exist yet. Glass and mirror scenes get what lies below the object on the
  page as backdrop (`paintBackdrop`, cached until the next document change).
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
