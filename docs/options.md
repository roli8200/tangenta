# Options dialog

Dialog "Options": tree on the left, page with a blue title on the right; OK / Cancel / Help at the bottom.
Changes take effect only with OK (document values as one undo step). Settings whose function TANGENTA
does not have yet are grayed out (tooltip "Coming in a later version of TANGENTA"). With the main window
the dialog is not modal: the rest of the main window is locked, but commands can be dragged onto custom
toolbars. Tree nodes without a page of their own show their first subpage.

Tree: Workspace (General, Display, Edit, Snap to Objects, Dynamic Guides, Alignment Guides, Warnings,
Scripts, Save, SuperTrace, Plug-ins, Text[Paragraph Text Frames, Fonts, Spell Check, QuickCorrect],
Toolbox[Dimension, Shape Recognition, Freehand/Bézier, Pick Tool, Ellipse Tool, Eraser Tool, Rectangle Tool,
Table Tool, Connector Tool, Mesh Fill, Knife, Graph Paper, Spiral, Angular Dimension, Zoom/Pan],
Customization[Command Bars, Commands, Color Palette, Application]),
Document (General, Page Size, Layout, Label, Background, Guidelines[Horizontal, Vertical, Guidelines,
Presets], Grid, Rulers, Save, HTML Export),
Global (Print[Driver Compatibility], Bitmap Effects, Templates, QR Bill, Filters[Associate], Color, Image Search,
AI, MCP, 3D, Web Search).

## Workspace
- General: Startup: "On TANGENTA startup:" combo (Welcome Screen, Nothing, (•) New Document, New Document
  from Template, Open Document, Open Last Edited Document); [ ] Show 'New Document' dialog box;
  [x] Check for new versions at startup (asks GitHub for the latest public release); note: Welcome Screen
  and Nothing start without a document, showing the start page (New, Open, recent files).
  Perspective: "Perspective at startup:" Simple (Einfach) / Advanced (Fortgeschritten) / (•) Last used / Adobe®
  Illustrator® / Adobe® InDesign® (key `ws/general/startPerspective`, index 0/1/2/3/4: the two perspectives for switchers
  are appended so stored values stay valid); [x] Ask for the perspective when creating and opening
  (`ws/general/askPerspective`; the question's "Don't ask again" clears it; default from the machine value
  `AskPerspective`); note on the two perspectives and where to switch (top right next to the menus, Window ›
  Perspective); note on the perspectives for switchers (all commands of Advanced, arrangement and shortcuts like the
  model program).
  Undo levels: Regular 150, Bitmap effects 2 (grayed out).
  User interface: Language: Same as system / Deutsch / English / Français / Italiano / Español / Português /
  简体中文 (takes effect at the next start); Color scheme: Same as system / (•) Light / Dark (key
  `ws/general/colorScheme`, index 0/1/2; applies immediately with OK; Light is the unchanged system look, Dark puts the
  Fusion style under TangentaStyle with a dark palette, dark title bars, recoloured icons and a dark grey area around
  the page; the page and the drawing keep their real colours; Same as system follows the OS setting and switches
  along when it changes); [x] Center dialog boxes when displayed;
  grayed out: [x] Show titles on floating dockers, [ ] Auto-execute single-item pop-up menus, [x] Enable sounds.
- Display: [ ] Proof colors by default (grayed out). Other controls: grayed out [x] Interruptible refresh,
  [ ] Manual refresh, [x] Use offscreen image, [x] Auto-panning; [x] Show tooltips; grayed out
  [ ] Show node tracking, [x] Show PostScript fills in enhanced view, [x] Antialiased bitmaps in Enhanced view,
  [ ] Hide bounding box for curve tools, [ ] Highlight outline of selected objects.
  Full-Screen Preview: ( ) Draft view / (•) Enhanced view (grayed out); [x] Show page border.
  Preview fountain steps: 256 (grayed out). Default mouse wheel action: Zoom (Zoom / Scroll).
- Edit: General: Constrain angle 15.0 degrees; grayed out: Drawing precision 3 decimal places, Min. extrude
  facet size 1.00 mm, Node size Small (Small / Medium / Large), [ ] Save facet size with document;
  [x] Double-click to edit bitmaps; [x] Show curve direction while editing (grayed out).
  SuperClip frame: Auto-center new SuperClip frame contents: (•) When contents lie completely outside the
  frame / ( ) Always / ( ) Never.
- Snap to Objects: [x] Enable Snap to Objects (Alt+Z), Snap radius 10 pixels; [x] Show snap location
  marks, [x] Screen tip; [ ] Snap to page. Modes (list with checkmarks, all on): Node, Intersection,
  Midpoint, Quadrant, Tangent, Perpendicular, Edge, Center, Text baseline; only Node, Edge and Center are
  active, the others grayed out. Buttons Select All / Deselect All.
- Dynamic Guides: [ ] Enable Dynamic Guides (Alt+Shift+D); [x] Snap to tick marks; [x] Angle screen tip;
  Tick spacing 2.5 mm; [x] Distance screen tip. Angle list with checkmarks 0°/30°/45°/60°/90°/120°/135°/150°
  (0, 45, 90, 135 on). [x] Extend along segment (grayed out). Note text.
- Alignment Guides: [ ] Alignment guides on (Alt+Shift+A); Color (magenta); Show alignment guides for:
  (•) Bounding box of a group / ( ) Individual objects in a group; [x] Edge-to-center alignment;
  [ ] Use margins as alignment guides; Margin 5.0 mm; Show for: ( ) Margins only / (•) Margins and object.
- Warnings (grayed out): "Show warnings for:" list with checkmarks, all on: applying transparency to a spot
  color, pattern fill not in RGB mode, duotone bitmaps, applying lens effects, distortion too complex, soft
  mask, effects on text with graphics, pasting and importing text, importing facing pages, target file format
  supports only single pages, changing existing guidelines.
- Scripts — title "Scripts (JavaScript)": Script folder (empty = `<app data>/Skripte`); Abort script after
  30 seconds. Note: scripts are JavaScript (ECMAScript 7) and work through the object `tg`; each run is one
  undo step, on an error the document stays unchanged; Scripts docker or Tools > Scripts; no access to
  files or network.
- Save: Auto-backup: [x] Back up automatically, every (minutes) 20 (combo 1, 2, 5, 10, 15, 20, 30, 45, 60);
  Default folder: (•) User's temporary folder / ( ) Specific folder; Folder [path]; Browse … (selects
  Specific folder). Saving text to an earlier version (grayed out): (•) Preserve text appearance /
  ( ) Keep text editable; [x] Ask before saving. [x] Make backup copy on save.
- SuperTrace: Quick Trace: Last used (Line Art, Logo, Detailed Logo, Clipart, Low-Quality Image,
  High-Quality Image); Performance (better performance … higher quality): slider 50; Color merging:
  (•) Average color merging / ( ) Merge with first selected color.
- Plug-ins (grayed out): Plug-in folder list; Add … / Remove.
- Text > Paragraph Text Frames: [x] Show text frame linking, [x] Show text frames; grayed out: [ ] Expand and
  shrink paragraph text frames to fit text; When editing, apply paragraph frame formatting to:
  ( ) all linked frames / ( ) selected frames only / (•) selected and subsequent frames;
  [ ] Make all new paragraph text frames web-compatible.
- Text > Fonts: Font list content: [x] Show TrueType fonts, [x] Show TrueType symbols, [x] Show Type 1 fonts
  (grayed out), [x] Show Type 1 symbols (grayed out), [ ] Show only document fonts. Grayed out:
  [ ] Flyout with font sample next to the font list, [x] Flyout with available font styles.
  [x] Use the font to display the font name; Number of recently used fonts 5. Grayed out: Font matching:
  ( ) Don't use font catalog / (•) Use font catalog when opening; PANOSE Font Matching ….
- Text > Spell Check: [x] Perform automatic spell checking; Error visibility: ( ) Show errors in all text
  frames / (•) Show errors in the selected text frame only; Show (spelling suggestions) 10; [ ] Add
  corrections to QuickCorrect; [x] Show ignored errors. Note: dictionary follows the QuickCorrect language;
  right-click shows suggestions; Text > Spell Check (Ctrl+F12) checks the whole document.
- Text > QuickCorrect: [ ] Capitalize first letter of sentences; [x] Correct two initial, consecutive
  capitals; [x] Capitalize names of days; [x] Hyperlink automatically (grayed out); Language: German
  (Switzerland) (German (Germany), English, French); [x] Change straight quotes to typographic quotes;
  [x] Use straight quotes after numbers; Single: Open ‹, Single: Close ›, Double: Open «, Double: Close »;
  [x] Replace text while typing; Replacement text: one field, entries "old=new" separated by semicolon or
  new line.

### Toolbox
- Dimension: Style Decimal (Fractional); Precision 0.00 (0 … 0.000); Units mm (mm, cm, m, in, pt, px, pc,
  km, ft); Prefix; Suffix; note (text and outline come from the Text tool and outline defaults).
- Shape Recognition: Delay slider 1.00 second(s) (0.10–10.00); note: applies to Smart Drawing (Shift+S).
- Freehand/Bézier: Freehand smoothing slider 50; Corner threshold 5 pixels; Straight line threshold
  5 pixels; Auto-join 5 pixels.
- Pick Tool: [ ] Cross hair cursor; [x] Treat all objects as filled; Moving and transforming: [x] Redraw
  complex objects, Delay 0.5 seconds; Ctrl and Shift keys: (•) Classic: Ctrl = constrain, Shift = change from
  the center / ( ) Windows standard: Ctrl = duplicate/keep original, Shift = constrain.
- Ellipse Tool: (•) Ellipse ( ) Pie ( ) Arc; Starting angle 0.0 degrees; Ending angle 270.0 degrees;
  (•) Counterclockwise ( ) Clockwise.
- Eraser Tool: Thickness 1.00 mm; [x] Automatically reduce nodes of resulting objects.
- Rectangle Tool: Corner type: (•) Round ( ) Scalloped ( ) Chamfer; Rectangle corners 0.0 mm; [x] Scale corners.
- Table Tool: Rows 3, Columns 4; When editing a table, the Tab key can be used to: ( ) Insert a tab character
  into the text / (•) Move to the next cell; Tab order: Left to right, top to bottom (or Right to left, top
  to bottom).
- Connector Tool: [x] Use geometric anchor points as snap points; Line distance from objects 8.0 mm.
- Mesh Fill: Number of columns 2, Number of rows 2.
- Knife: [ ] Leave as one object; [x] Automatically close object.
- Graph Paper: Number of cells (width) 4, (height) 3.
- Spiral: (•) Symmetrical / ( ) Logarithmic; Number of revolutions 4; Expansion slider 100 (1–100).
- Angular Dimension: Precision 0.00; Units ° (Radians, Gradians); Prefix; Suffix; note as for Dimension.
- Zoom/Pan: Right mouse button for Zoom tool: (•) Zoom out / ( ) Context menu; Right mouse button for the
  'Pan' tool: (•) Zoom out / ( ) Context menu; [x] Zoom relative to 1:1; [ ] Center the mouse when zooming
  with the mouse wheel; Calibrate Rulers … (screen ruler 0–10 cm, size factor in %, default 100 %).

### Customization
- Command Bars: [x] Menu bar, [x] Status bar, [x] Standard, [x] Property bar, [x] Toolbox, [x] Rulers.
  Size (grayed out): Button 1 - Large (2 - Medium, 3 - Small), Border 2, Default button appearance Standard
  (Icon only, Icon and text, Text only), [x] Show titles on floating toolbars, [x] Lock toolbars, Menu bar
  mode Normal mode. Toolbars: list with checkmarks (visible), built-in bars marked "(built-in)"; New …,
  Rename …, Delete (custom bars only), Reset (built-in bar back to its original layout). Note: drag commands
  from Customization > Commands onto a toolbar, also the standard toolbar; while Options is open, buttons can
  be moved, dragged to another bar or dragged out to remove them (otherwise hold Alt).
- Commands: category combo (menus of the menu bar plus command groups outside the menus, e.g. tool keys and
  nudging); command list with icons, items can be dragged onto a custom toolbar. Tabs: General (Tooltip help,
  Currently available in: menu path and toolbars), Shortcut Keys (New shortcut key + Assign, Currently
  assigned to, Current shortcut keys; Delete, Reset All; assigning removes the key from its previous owner),
  Appearance (Caption, read-only and grayed out; icon).
- Color Palette (grayed out): [x] Automatically update document palette; Maximum number of palette rows when
  docked 1; [ ] Wide borders, [ ] Large swatches, [x] Show 'No Color' well; Right mouse button:
  ( ) Context menu / (•) Set outline color.
- Application (grayed out): [ ] Make user interface transparent; [ ] Command Bars, [ ] Dockers, [ ] User
  interface with color information; Transparency level slider 0 %.

## Document
- General: Basic settings: [ ] Fill open curves; [x] Automatically convert all bitmaps for bitmap effects
  (grayed out); View mode: Enhanced (Draft, Enhanced, Simple Wireframe, Wireframe, Normal, Pixels).
  Duplicate distance: Horizontal 5.00 mm, Vertical 5.00 mm. Colors: Default color mode RGB (RGB / CMYK,
  grayed out); note: TANGENTA works in RGB, color images internally at 16 bits per channel.
- Page Size: Size and orientation: Size combo (Custom, A3, A4, A5, A6, Letter, Legal), Width / Height in mm
  (current page), buttons Portrait / Landscape; [ ] Apply size to current page only; [x] Show page border;
  Add Page Frame. Resolution: Rendering resolution 300 DPI (for bitmap export and raw images without their
  own resolution). Bleed: Bleed 0.0 mm; [ ] Show bleed area.
- Layout: Layout combo (Full Page, Book, Booklet, Tent Card, Side-Fold, Top-Fold, Parallel Fold), panel
  width/height and "One page per sheet" / "n pages per sheet", preview of the sheet; [ ] Facing pages;
  [ ] Book: output objects across the gutter on both pages; Start on: Right Side (Left Side / Right Side);
  note. Multi-Page View: [ ] Show all pages at once; Layout (arrangement): Grid (Horizontal, Vertical);
  Columns 4; Spacing between pages 40.0 mm.
- Label: (•) Normal Paper / ( ) Labels; tree "Label types" by manufacturer (Avery Zweckform, Herma), preview
  of the sheet; Customize Label … (label width/height, columns, rows, left/top margin, column/row gap in mm).
  In label mode one page is one label.
- Background: (•) No background / ( ) Solid / ( ) Bitmap; Color (white); Bitmap [path] Browse …; Source:
  ( ) Linked / (•) Embedded; [ ] Custom size (otherwise default size, tiled), H 0.0 mm, V 0.0 mm;
  [x] Maintain aspect ratio; [x] Print and export background.
- Guidelines: [x] Show guidelines; [ ] Snap to guidelines; Default guideline color (blue); Default color for
  preset guidelines (green).
- Guidelines > Horizontal / Vertical: value field (mm), [ ] This page only, list of positions (marked
  "(this page only)" where applicable); Add, Move, Delete, Delete All; [x] Show guidelines, [ ] Snap to
  guidelines.
- Guidelines > Guidelines (slanted): X, Y (mm), Angle (degrees), [ ] This page only; list "(x, y) angle°";
  Add, Move, Delete, Delete All.
- Guidelines > Presets: (•) Standard presets / ( ) User-defined presets; checkmarks (all off): One-centimeter
  margins, Bleed area, Page borders, Printable area, Three-column newsletter, Basic grid, Origin of the grid
  (upper left corner). Custom: Margins 12.70 mm, Columns 3, Gutter width 5.00 mm, Horizontal grid (with
  'Basic grid') 25.40 mm, Vertical grid 25.40 mm. Apply Preset.
- Grid: Document grid: Specify: Grid lines per millimeter (or Spacing in millimeters); Horizontal 0.2,
  Vertical 0.2; [ ] Snap to grid; [ ] Show grid; (•) As lines ( ) As dots. Baseline grid: Top line (from top)
  15.00 mm, Line spacing 5.00 mm, Bottom line (from bottom) 15.00 mm, Color (light blue); [ ] Snap to grid;
  [ ] Show grid; [x] Snap paragraph text to grid; Reset moved lines (n); note on dragging the handles beside
  the page. Pixel grid: Opacity slider 60; Color (light lavender); [x] Show grid (zoom in to at least 800%);
  [x] Snap to pixels.
- Rulers: Nudge: Nudge distance 0.100 mm; Super nudge (Shift) × 2; Micro nudge (Ctrl) ÷ 2; [x] Same units
  for duplicate placement, nudge distance and rulers (grayed out). Units: Horizontal Millimeters, Vertical
  Millimeters (Millimeters, Centimeters, Meters, Inches, Points, Pixels, Picas, Kilometers, Feet); [x] Same
  units for horizontal and vertical rulers. Origin: Horizontal 0.000 mm, Vertical 0.000 mm; tip (drag from
  the ruler corner). Tick divisions: Tick divisions per unit 10; [x] Show additional tick marks.
  [x] Show rulers. Drawing scale (edit scale): 1 mm on the page equals (mm) 1; note (example 1:100).
- Save: [ ] Save presentation exchange (CMX) (grayed out). File optimization (grayed out): [x] Use bitmap
  compression, [x] Use graphic object compression; Fill patterns: (•) Save fill patterns with file /
  ( ) Rebuild fill patterns when opening the file; Blends and extrusions: ( ) Save with the file /
  (•) Rebuild when opening the file. Note: .vek files are ZIP archives, images stored unchanged.
- HTML Export (grayed out): Position tolerance 0, Image white space 100, Position white space 4;
  [x] Image map: client, [ ] Image map: server, (•) NCSA ( ) CERN.

## Global
- Print: Default print style: TANGENTA Default; [ ] Print only the current page by default; note: labels and
  layouts such as Book are distributed across the sheets when printing.
- Print > Driver Compatibility: grayed out [ ] All text as graphics, [ ] Use software clipping for fills,
  [ ] Output bitmaps in 64 KB chunks, [ ] Send Bézier curves and lines to the driver, [ ] Send bands to
  driver; [ ] Printer can adjust document page sizes; note: without it the sheet is centered on the paper
  and reduced if necessary; text is always printed as curves.
- Bitmap Effects: Preview mode when opening: ( ) Full Screen / ( ) Before/After / ( ) Result Only /
  (•) Last used; [ ] Show last used values in the input fields; note (Effects > Adjust and Correction).
- Templates: Templates for all users (global): Folder [path] Browse …; empty = default folder where the
  setup/package installs the bundled templates; IT can set the folder (Windows: HKLM\Software\TANGENTA
  GlobalTemplateFolder, with GlobalTemplateFolderHasPriority = 1 it takes precedence; macOS: profile for
  ch.tangenta.Tangenta; Linux: /etc/tangenta/tangenta.ini, [Templates] GlobalTemplateFolder=); if set by IT
  the field is grayed out with "Set by IT (group policy): path". My templates (local): Folder [path]
  Browse …; File › Save as template stores here, subfolders appear as categories in the template dialog.
  CI packages for all users (global): Folder [path] Browse …; empty = default folder next to the global
  template folder (`C:\ProgramData\Tangenta\CI`, `/usr/share/tangenta/ci`,
  `/Library/Application Support/Tangenta/CI`); Layout › CI › Link CI and File › New Project offer the
  packages (.vci) found there; set by IT like the template folder (see "Machine policies" below), then the
  field is grayed out with "Set by IT: path".
- QR Bill (keys `global/qrbill/*`, local per user): note (Swiss QR bill; bills with "Use payee from the options"
  show and print these details, documents keep a copy). Group Payee: Account (IBAN or QR-IBAN) `account`, Name `name`,
  Street and house number `street` + `building`, Postcode and town `postalCode` + `town`, Country `country` (CH).
  Checked while typing with the rules of the Implementation Guidelines (qrbill::validateCreditor): red frame and
  tooltip per field, list of reasons below ("✘ …") or "✔ Complete and valid"; a valid IBAN is reformatted in groups
  of four when leaving the field; a QR-IBAN shows a note (needs a QR reference and CHF). Group Defaults for new QR
  bills: Currency CHF / EUR (`currency`, index), Payment part language: Language of the page / German / French /
  Italian / English / Romansh (`language`, index). New bills get "Use payee from the options" on as soon as account
  or address are filled, plus currency, language and (QR-IBAN) the QR reference type. Every change of a
  `global/qrbill/` key is passed on immediately (qrbill::setOptionsCreditor); the main window publishes the stored
  payee at startup, tools without a window (`--template-refresh`) never do.
- Filters: note (imports all Qt image formats incl. 16-bit TIFF, WebP and camera raw data NEF, CR2, CR3,
  ARW, DNG, RAF, ORF …); Reset (grayed out).
- Filters > Associate: checkmark list [x] VEK (TANGENTA), [ ] SVG (Scalable Vector Graphics), [ ] NEF (Nikon
  raw data), [ ] PNG. Windows: VEK opens with a double-click, the others appear under 'Open with'. On macOS
  (application bundle) and Linux (tangenta.desktop) the list is grayed out with a note.
- Color (grayed out): Default spot color palette: None (RGB only); PANTONE colors: None; [x] Show 'Select
  Color Palette' dialog box.
- Image Search: note (Wikimedia Commons, Openverse and Icons8 small PNG work without a key; empty field =
  archive not queried; keys stay local). API key fields (masked) with Test button and result line: Icons8,
  Magnific / Flaticon, Pixabay, Unsplash, Pexels, Adobe Stock, Getty Images, iStock. Note: Flaticon uses the
  Magnific key; Getty, iStock and Adobe Stock deliver only watermarked previews.
- AI: note (★ = default access in the AI window; keys stay local). List of accesses "★ name — type · model";
  New …, Edit … (also double-click), Remove, Set as Default, Test, Sign In (Claude Code only); result line.
  [x] AI may modify the document (default in the AI window); Path to Claude Code (empty = search
  automatically: PATH, npm, ~/.local/bin).
  Dialog "AI Account": Type, hint text, Name (free text), API key (masked), Address, Model (editable combo)
  + Load Models; OK / Cancel. Types and default model:
  - Claude (subscription via Claude Code): opus (opus, sonnet, haiku); no key or address; sign in with
    "Sign In".
  - Claude (API key): claude-sonnet-5-5 (claude-opus-5-5, claude-sonnet-5-5, claude-haiku-5-5).
  - OpenAI: gpt-5.5 (gpt-5.5, gpt-5.4-mini, gpt-4.1); own address for Azure OpenAI.
  - Google Gemini: gemini-2.5-flash (gemini-2.5-flash, gemini-2.5-pro, gemini-2.0-flash).
  - DeepSeek: deepseek-flash (deepseek-flash, deepseek-v4-pro).
  - Ollama (address required, default http://localhost:11434/v1; model must support tools) and LiteLLM
    (address required, key optional): no default model.
  A new access starts as Claude (subscription via Claude Code) if there is none of that type yet,
  otherwise as Claude (API key).
- MCP: note (Model Context Protocol; programs such as Claude Code control TANGENTA; listens only on
  127.0.0.1, requires the key; start parameter --mcp for a single session). [ ] MCP interface for external
  programs; Port 47811; [x] Programs may change the document (otherwise read only); Key (masked, read-only;
  generated automatically) + Generate new; Copy command for Claude Code; Install Claude skill; note: address
  and key of the running interface are in `mcp.json` in the configuration folder.
- 3D: note (ray tracer; graphics card fastest, CPU always works with the same image). Compute with:
  Automatic (CUDA, Vulkan, Direct3D 11, OpenGL, Metal, CPU); Check graphics cards (lists the available back
  ends).
- Web Search: note. Search service: (•) SearXNG (own server) / ( ) Brave Search API; SearXNG address
  http://127.0.0.1:8888; SearXNG key (if required) (masked); Brave key (masked); Test + result line.

## Machine policies (perspective)

Schools and clubs can preset the perspective for everyone on a computer, in the same three places as the global
template folder: Windows `HKLM\Software\TANGENTA` (MSI properties `PERSPECTIVE=Simple|Advanced|Illustrator|InDesign` and
`ASKPERSPECTIVE=0|1`, also as Setup.exe variables `Perspective` and `AskPerspective`); Linux
`/etc/tangenta/tangenta.ini`, section `[Perspective]` (Flatpak reads `/run/host/etc/tangenta/tangenta.ini`); macOS:
profile or plist `ch.tangenta.Tangenta` (keys at the top level). `VEK_SYSTEM_CONFIG` replaces the file (tests).

| Key | Type | Meaning |
|---|---|---|
| `DefaultPerspective` | text `Simple` / `Advanced` / `Illustrator` / `InDesign` | perspective while the user has not used one yet (with "Last used") |
| `AskPerspective` | DWORD / `0`, `1` | default of "Ask for the perspective when creating and opening" |

The user's own choices (option values, last perspective) take precedence.

## Machine policies (CI)

Corporate design packages (.vci, see help chapter "CI und Projekte") use the same three places as the global
template folder. Windows: `HKLM\Software\TANGENTA`; Linux: `/etc/tangenta/tangenta.ini`, section `[Ci]`
(Flatpak reads `/run/host/etc/tangenta/tangenta.ini`); macOS: profile or plist `ch.tangenta.Tangenta`
(keys at the top level). `VEK_SYSTEM_CONFIG` replaces the file (tests).

| Key | Type | Meaning |
|---|---|---|
| `GlobalCiFolder` | text | global CI folder (e.g. a network share with the customer CIs) |
| `GlobalCiFolderHasPriority` | DWORD / 1 | `1`: the folder always applies, the options field is locked (ini/plist: default 1 when the folder is set) |
| `TrustedCiKeys` | text | public Ed25519 keys (Base64, 32 bytes) of Intake, separated by comma, semicolon or space; signed packages with these keys are "trusted" |
| `RequireSignedCi` | DWORD / 1 | `1`: unsigned packages and packages signed with an unknown key are rejected |

Rules: a signed package whose content was changed is always rejected. Keys listed in an accepted parent CI
(CI editor, General, "Trusted keys for the levels below") are trusted for the packages below it. The user's
own folder choice is stored in the options (`global/ci/folder`) and under `HKCU\Software\TANGENTA`
`GlobalCiFolder`.
