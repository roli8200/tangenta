# Options in Detail

This chapter describes every page of the Options dialog: all fields, what they do, and which values are preset. For a short overview of the dialog, see [The Options dialog](13-anpassen.md#dlg-options).

- Open **Tools > Options …** (`Ctrl+J`). Some places open the options directly on the matching page, for example **View > Snap To > Settings …**.
- In "Simple", open the options with the gear at the far right of the top bar or with **Window > Options …** (see [The top bar](21-einfach.md#simple-topbar)).
- At the top left is the **Search Options** field (`Ctrl+F` puts the cursor in it). Type one or more words, for example "grid" or "resize": the tree then shows only the pages on which all the words appear (in titles, labels, selection lists and tooltips). Upper and lower case do not matter, and neither do umlauts ("groesse", "grosse" and "Grösse" find the same thing). Below the field is the number of pages or "No results". The matching fields on the page are highlighted in color. `Enter` jumps to the next page with a match, `Esc` first clears the field and only closes the window when the field is empty.
- On the left is the tree with the areas **Workspace**, **Document**, and **Global**; on the right, the selected page. An entry without its own page (for example **Text** or **Toolbox**) shows its first subpage.
- `F1`, the "?" button at the top right, and **Help** at the bottom open the help at the section of the page currently shown.
- Changes only take effect with **OK**; **Cancel** discards them. Exceptions are buttons that perform an action themselves, such as **Add Page Frame** or the buttons for custom toolbars.
- Grayed-out fields belong to features that TANGENTA does not have yet; their tooltip reads "Coming in a later version of TANGENTA". In the tables, they are marked "(no function yet)", as are the few usable fields that do not have any effect yet.
- The "Default" column gives the value after a new installation or in a new document.

## Workspace

These settings apply to your work with TANGENTA, regardless of the document. They are saved for your user.

### General {#opt-ws-general}

Here you set how TANGENTA starts, how many steps it can undo, and what the interface looks like.

| Field | Effect | Default |
|---|---|---|
| **Startup** (group) | | |
| **On TANGENTA startup:** | **Welcome Screen** and **Nothing**: start page without a document (New, Open, recently opened files); **New Document**: an empty document; **New Document from Template**: the template dialog; **Open Document**: the Open dialog; **Open Last Edited Document**: the most recently used file, if it still exists | New Document |
| **Show 'New Document' dialog box** | **File > New** shows the "Create a New Document" dialog with format and page count, as does startup with "New Document"; when off, an A4 document with one page is created right away | off |
| **Check for new versions at startup** | after startup, queries GitHub (`api.github.com`) for the latest release and reports a newer version; only the program version is sent | the choice made in the setup; without it off until you answer the one-time question after the first start |
| **Perspective** (group) | | |
| **Perspective at startup:** | **Simple**, **Advanced** or **Last used**: the perspective in which TANGENTA starts. If a user has never used one, "Last used" applies the computer's default, otherwise "Advanced". | Last used |
| **Ask for the perspective when creating and opening** | asks with New, Open and templates whether you want to work in "Simple" or "Advanced"; turns the question back on after you have chosen "Don’t ask again" | on (IT can specify it for all users) |
| **Undo levels** (group) | | |
| **Regular:** | how many steps **Edit > Undo** can go back (1–99999) | 150 |
| **Bitmap effects:** | (no function yet) | 2 |
| **User interface** (group) | | |
| **Language:** | **Same as system**, Deutsch, English, Français, Italiano, Español, Português, or 简体中文; the same choice as under **View > Language**. The language takes effect the next time you start the program. | Same as system |
| **Color scheme:** | **Same as system**, **Light**, or **Dark**; changes immediately with **OK**, without a restart | Light |
| **Center dialog boxes when displayed** | on: dialogs open centered over the main window; off: each dialog opens where you last moved it | on |
| **Show titles on floating dockers** | (no function yet) | on |
| **Auto-execute single-item pop-up menus** | (no function yet) | off |
| **Enable sounds** | (no function yet) | on |

More information: [The first start](01-erste-schritte.md#first-start), [Creating a new document](01-erste-schritte.md#dlg-new-document), [Two ways of working: Simple and Advanced](21-einfach.md#simple-perspectives), [Color scheme: light or dark](13-anpassen.md#color-scheme).

### Display {#opt-ws-display}

Settings for the on-screen display and the mouse wheel.

| Field | Effect | Default |
|---|---|---|
| **Proof colors by default** | (no function yet) | off |
| **Other controls** (group) | | |
| **Interruptible refresh** | (no function yet) | on |
| **Manual refresh** | (no function yet) | off |
| **Use offscreen image** | (no function yet) | on |
| **Auto-panning** | (no function yet) | on |
| **Show tooltips** | shows the tooltips when the mouse is over a button or field; when off, none appear | on |
| **Show node tracking** | (no function yet) | off |
| **Show PostScript fills in enhanced view** | (no function yet) | on |
| **Antialiased bitmaps in Enhanced view** | (no function yet) | on |
| **Hide bounding box for curve tools** | (no function yet) | off |
| **Highlight outline of selected objects** | (no function yet) | off |
| **Full-Screen Preview** (group) | | |
| **Draft view** / **Enhanced view** | (no function yet) | Enhanced view |
| **Show page border** | draws a frame around the page on screen; the same setting as under **Document > Page Size**, it belongs to the document | on |
| **Preview fountain steps:** | (no function yet) | 256 |
| **Default mouse wheel action:** | **Zoom**: the mouse wheel zooms in or out around the mouse position; **Scroll**: the mouse wheel scrolls the view vertically. With `Ctrl`, the wheel always scrolls horizontally; with `Shift`, vertically. | Zoom |

More information: [The User Interface](02-oberflaeche.md) and [Zoom/Pan](#opt-tool-zoom).

### Edit {#opt-ws-edit}

General settings for editing objects.

| Field | Effect | Default |
|---|---|---|
| **General** (group) | | |
| **Constrain angle:** | step in which the angle snaps when you rotate or skew with the Pick tool while holding down the constrain key (classic `Ctrl`, see [Pick Tool](#opt-tool-pick)); likewise when dragging interactive fills and effects with `Ctrl` (1–90 degrees) | 15.0 degrees |
| **Drawing precision:** | (no function yet; the status bar shows coordinates with 3 decimal places) | 3 decimal places |
| **Min. extrude facet size:** | (no function yet) | 1.00 mm |
| **Node size:** | **Small**, **Medium**, or **Large** (no function yet) | Small |
| **Save facet size with document** | (no function yet) | off |
| **Double-click to edit bitmaps** | on: double-clicking an image opens the [Image Adjustment Editor](08-bitmaps.md#dlg-image-adjust); off: double-clicking only selects | on |
| **Show curve direction while editing** | (no function yet) | on |
| **SuperClip frame** (group) | | |
| **Auto-center new SuperClip frame contents:** | what happens to objects you place in a SuperClip frame: **When contents lie completely outside the frame** – only then are they moved to the center of the frame; **Always** – always to the center; **Never** – the contents keep their position | When contents lie completely outside the frame |

More information: SuperClip in the chapter [Effects](07-effekte.md).

### Snap to Objects {#opt-ws-snap}

How points snap to other objects and to the page when drawing, moving, and scaling. **View > Snap To > Settings …** opens this page directly.

| Field | Effect | Default |
|---|---|---|
| **Enable Snap to Objects (Alt+Z)** | snapping to objects on or off, like **View > Snap To > Objects** (`Alt+Z`) | on |
| **Snap radius:** | capture range in screen pixels (1–50): this is how close a point must come for it to snap | 10 pixels |
| **Show snap location marks** | shows a small square at the snap point | on |
| **Screen tip** | writes next to the snap point what the point snaps to | on |
| **Snap to page** | snapping to the page, like **View > Snap To > Page** | off |
| List of snap modes | checkmarks determine what points snap to. **Node**, **Edge**, and **Center** can be turned on and off. **Intersection**, **Midpoint**, **Quadrant**, **Tangent**, and **Perpendicular** are grayed out (no function yet). **Text baseline** is grayed out but works: when you move text, the start and end of its baselines snap. | all on |
| **Select All** / **Deselect All** | sets or removes all checkmarks in the list | |

More information: [Snapping](04-objekte.md#snapping).

### Dynamic Guides {#opt-ws-dynamic-guides}

Dynamic guides are temporary guidelines that appear at fixed angles from the nodes and centers of other objects while you draw and move.

| Field | Effect | Default |
|---|---|---|
| **Enable Dynamic Guides (Alt+Shift+D)** | on or off, like **View > Snap To > Dynamic Guides** | off |
| **Snap to tick marks** | along a dynamic guide, the point snaps in steps of **Tick spacing:** | on |
| **Angle screen tip** | the hint at the snap point gives the angle of the guide | on |
| **Tick spacing:** | step size along the guide (0.1–100 mm) | 2.5 mm |
| **Distance screen tip** | the hint gives the distance from the starting point in mm | on |
| List of angles | checkmarks determine at which angles guides appear: 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **Extend along segment** | (no function yet) | on |

More information: [Snapping](04-objekte.md#snapping), [Guidelines](11-seiten-ebenen.md#guides).

### Alignment Guides {#opt-ws-alignment-guides}

Alignment guides appear while you move an object as soon as edges or centers of the dragged object line up with those of other objects.

| Field | Effect | Default |
|---|---|---|
| **Alignment guides on (Alt+Shift+A)** | on or off, like **View > Snap To > Alignment Guides** | off |
| **Color:** | color of the lines; a click opens the color picker | Magenta (#ff00ff) |
| **Show alignment guides for:** | **Bounding box of a group**: a group counts as a whole; **Individual objects in a group**: each object in a group provides its own lines | Bounding box of a group |
| **Edge-to-center alignment** | the centers of the objects also provide lines, not just their edges | on |
| **Use margins as alignment guides** | additional lines at the distance **Margin:** outside the object edges | off |
| **Margin:** | distance of these margin lines from the object edges (0–100 mm) | 5.0 mm |
| **Show for:** | **Margins only**: only the margin lines; **Margins and object**: margin lines and object edges | Margins and object |
| **Show equal spacing** | when moving and resizing, show equal distances to the neighbors with their measurement and snap to them; when moving, also to the page center. Applies regardless of the **Alignment guides on** switch, in both perspectives. | on |

More information: [Snapping](04-objekte.md#snapping).

### Warnings {#opt-ws-warnings}

Intended for turning individual warning messages on and off. The list is grayed out.

| Field | Effect | Default |
|---|---|---|
| **Show warnings for:** (list with checkboxes) | Entries: Applying transparency to a spot color, Pattern fill not in RGB mode, Duotone bitmaps, Applying lens effects, Distortion too complex, Soft mask, Effects on text with graphics, Pasting and importing text, Importing facing pages, Target file format supports only single pages, Changing existing guidelines (no function yet) | all on |

### Scripts {#opt-ws-scripts}

The page is titled "Scripts (JavaScript)" and sets where your scripts are located and how long a script may run.

| Field | Effect | Default |
|---|---|---|
| **Script folder:** | folder with your scripts. Empty = `Skripte` folder in the program data folder; the exact path is shown below the field. | empty |
| **Abort script after:** | time limit for one script run (1–3600 seconds) | 30 seconds |

Scripts are JavaScript (ECMAScript 7) and work with the document through the `tg` object. Each run is one undo step; if an error occurs, the document remains unchanged. Scripts have no access to files or the network. More information: [Scripts docker](14-skripte.md#docker-script).

### Save {#opt-ws-save}

Automatic backup and backup copy on save.

| Field | Effect | Default |
|---|---|---|
| **Auto-backup** (group) | | |
| **Back up automatically** | regularly saves modified documents as `AutoBackup_of_<name>.vek` | on |
| **every (minutes):** | interval between backups: 1, 2, 5, 10, 15, 20, 30, 45, or 60 minutes | 20 |
| **Default folder:** | where the backups go: **User's temporary folder** or **Specific folder** (from the **Folder:** field); if this folder does not exist, TANGENTA uses the temporary folder | User's temporary folder |
| **Folder:** | folder for **Specific folder** | empty |
| **Browse …** | chooses the folder and sets **Default folder:** to **Specific folder** | |
| **Saving text to an earlier version** (group) | | |
| **Preserve text appearance** / **Keep text editable** | (no function yet) | Preserve text appearance |
| **Ask before saving** | (no function yet) | on |
| **Make backup copy on save** | before overwriting, puts the previous version as `Backup_of_<file name>` in the same folder | on |

More information: section "Backup copies" in the chapter [Getting Started](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Settings for tracing images.

| Field | Effect | Default |
|---|---|---|
| **Quick Trace:** | image type for **Bitmaps > Quick Trace** (without a dialog): **Last used** takes the image type last selected in the SuperTrace dialog (initially Logo); the fixed choices are **Line Art**, **Logo**, **Detailed Logo**, **Clipart**, **Low-Quality Image**, and **High-Quality Image** | Last used |
| **Performance (better performance … higher quality):** | slider 0–100: TANGENTA reduces the image before tracing so that its longer side measures at most 400 (slider all the way to the left) to 1600 pixels (all the way to the right). Left is faster, right is more accurate. Applies to Quick Trace and to the SuperTrace dialog. | 50 |
| **Color merging:** | which color **Merge** on the **Colors** tab of the SuperTrace dialog produces: **Average color merging** (mean of the colors, weighted by number of pixels) or **Merge with first selected color** | Average color merging |

More information: [SuperTrace and Quick Trace](08-bitmaps.md#dlg-trace), [Tracing a logo or sketch](18-ablaeufe.md#workflow-trace).

### Plug-ins {#opt-ws-plugins}

Intended for folders with extensions. The whole page is grayed out.

| Field | Effect | Default |
|---|---|---|
| **Plug-in folder:** (list) | (no function yet) | empty |
| **Add …** / **Remove** | (no function yet) | |

### Text > Paragraph Text Frames {#opt-text-frames}

How paragraph text frames appear on screen.

| Field | Effect | Default |
|---|---|---|
| **Show text frame linking** | for linked paragraph text frames, shows the connection from frame to frame | on |
| **Show text frames** | shows the frame of paragraph text as a dashed line, on screen only; red if the text does not fit into the (last) frame | on |
| **Expand and shrink paragraph text frames to fit text** | (no function yet) | off |
| **When editing, apply paragraph frame formatting to:** | **all linked frames**, **selected frames only**, or **selected and subsequent frames** (no function yet) | selected and subsequent frames |
| **Make all new paragraph text frames web-compatible** | (no function yet) | off |

More information: paragraph text in the chapter [Text](06-text.md).

### Text > Fonts {#opt-text-fonts}

Which fonts the font list shows, and how.

| Field | Effect | Default |
|---|---|---|
| **Font list content** (group) | | |
| **Show TrueType fonts** | the list contains the scalable outline fonts (TrueType and OpenType) | on |
| **Show TrueType symbols** | the list also contains symbol fonts | on |
| **Show Type 1 fonts** | (no function yet) | on |
| **Show Type 1 symbols** | (no function yet) | on |
| **Show only document fonts** | the list shows only the fonts that already occur in the texts and tables of the document | off |
| **Flyout with font sample next to the font list** | (no function yet) | off |
| **Flyout with available font styles** | (no function yet) | on |
| **Use the font to display the font name** | the list shows each font name in its own font | on |
| **Number of recently used fonts:** | this many recently used fonts appear at the top of the list (0–20) | 5 |
| **Font matching:** | **Don't use font catalog** or **Use font catalog when opening** (no function yet) | Use font catalog when opening |
| **PANOSE Font Matching …** | (no function yet) | |

> **Tip:** If the document is linked to a CI that does not allow other fonts, the list shows only the fonts of the CI, regardless of these settings (see [Locks and rules](17-ci-projekte.md#ci-rules)).

### Text > Spell Check {#opt-text-spelling}

How TANGENTA shows spelling errors and makes suggestions.

| Field | Effect | Default |
|---|---|---|
| **Perform automatic spell checking** | underlines unknown words in red while you edit | on |
| **Error visibility:** | **Show errors in all text frames**: also in the other texts; **Show errors in the selected text frame only**: only in the text you are currently editing | Show errors in the selected text frame only |
| **Show (spelling suggestions):** | maximum number of suggestions in the context menu and in the Spell Check dialog (1–50) | 10 |
| **Add corrections to QuickCorrect** | when you choose a suggestion in the context menu, the correction is added to the QuickCorrect **Replacement text:** as an entry `wrong=right` | off |
| **Show ignored errors** | words you skipped with **Ignore All** remain underlined in gray | on |

The dictionary follows the language under [Text > QuickCorrect](#opt-text-quickcorrect). Right-clicking a word underlined in red shows suggestions; **Text > Spell Check …** (`Ctrl+F12`) checks the whole document. More information: [Checking spelling](06-text.md#dlg-spell).

### Text > QuickCorrect {#opt-text-quickcorrect}

QuickCorrect improves text as you type.

| Field | Effect | Default |
|---|---|---|
| **Capitalize first letter of sentences** | capitalizes the first letter after the end of a sentence | off |
| **Correct two initial, consecutive capitals** | "TAngenta" becomes "Tangenta" | on |
| **Capitalize names of days** | days of the week start with a capital letter | on |
| **Hyperlink automatically** | turns web addresses (`www.…`, `https://…`) and email addresses into [links](04-objekte.md#links) as you type, as soon as a space or the end of a paragraph follows | on |
| **Language:** | **German (Switzerland)**, **German (Germany)**, **English**, or **French**; also determines the spell check dictionary | German (Switzerland) |
| **Change straight quotes to typographic quotes** | as you type, replaces straight quotes with the characters from the four fields below | on |
| **Use straight quotes after numbers** | keeps quotes straight directly after digits (inch and minute marks) | on |
| **Single: Open** | character for the opening single quote | ‹ |
| **Single: Close** | character for the closing single quote | › |
| **Double: Open** | character for the opening double quote | « |
| **Double: Close** | character for the closing double quote | » |
| **Replace text while typing** | as you type, replaces abbreviations according to the **Replacement text:** list | on |
| **Replacement text:** | entries of the form `old=new`, separated by semicolons or new lines, e.g. `eg=e.g.;br=Best regards` | empty |

More information: QuickCorrect in the chapter [Text](06-text.md).

### Toolbox > Dimension {#opt-tool-dimension}

Defaults for the dimension text of new dimensions.

| Field | Effect | Default |
|---|---|---|
| **Style:** | **Decimal** or **Fractional** | Decimal |
| **Precision:** | decimal places of the value: `0`, `0.0`, `0.00`, or `0.000` | 0.00 |
| **Units:** | unit of the value: mm, cm, m, in, pt, px, pc, km, or ft | mm |
| **Prefix:** | text before the value | empty |
| **Suffix:** | text after the value | empty |

The font and outline of the dimension come from the defaults for artistic text and for outlines. The drawing scale under **Document > Rulers** also applies to the value. More information: [Dimension](03-werkzeuge.md#tool-dimension), [Rulers](11-seiten-ebenen.md#rulers).

### Toolbox > Shape Recognition {#opt-tool-shape-recognition}

Setting for Smart Drawing (`Shift+S`).

| Field | Effect | Default |
|---|---|---|
| **Delay:** | slider 0.10–10.00 seconds: this is how long you can keep drawing after releasing before the shape is recognized | 1.00 second |

More information: Smart Drawing under [Drawing curves](03-werkzeuge.md#tool-curve).

### Toolbox > Freehand/Bézier {#opt-tool-freehand}

How a freehand stroke becomes a curve. The pixel values are screen pixels.

| Field | Effect | Default |
|---|---|---|
| **Freehand smoothing:** | slider 0–100: how strongly the stroke is smoothed; more smoothing gives fewer nodes | 50 |
| **Corner threshold:** | from which bend a corner remains (1–10 pixels); smaller values give more corners | 5 pixels |
| **Straight line threshold:** | how far the curve may deviate from the drawn stroke (1–10 pixels) | 5 pixels |
| **Auto-join:** | if a stroke ends this close to its start or, when you continue a curve, to the curve's other end, the curve is closed (0–20 pixels) | 5 pixels |

More information: [Drawing curves](03-werkzeuge.md#tool-curve).

### Toolbox > Pick Tool {#opt-tool-pick}

Behavior of the Pick tool.

| Field | Effect | Default |
|---|---|---|
| **Cross hair cursor** | shows a dotted cross hair across the whole drawing area at the mouse position | off |
| **Treat all objects as filled** | a click inside also selects objects without a fill | on |
| **Moving and transforming** (group) | | |
| **Redraw complex objects** | when dragging, the object itself appears at the new position after the **Delay:**; before that, and without this option, only a blue outline | on |
| **Delay:** | waiting time for this (0–10 seconds) | 0.5 seconds |
| **Ctrl and Shift keys** (group) | | |
| **Classic: Ctrl = constrain, Shift = change from the center** | `Ctrl` constrains (move only horizontally or vertically, angle in steps of the [constrain angle](#opt-ws-edit)), `Shift` changes from the center; `Ctrl`+click selects an object within a group | selected |
| **Windows standard: Ctrl = duplicate/keep original, Shift = constrain** | `Ctrl` on release drops a copy and leaves the original in place, `Shift` constrains, `Alt` changes from the center | |

More information: [Pick](03-werkzeuge.md#tool-pick).

### Toolbox > Ellipse Tool {#opt-tool-ellipse}

Defaults for new ellipses. The property bar sets the same values for the Ellipse tool.

| Field | Effect | Default |
|---|---|---|
| **Ellipse** / **Pie** / **Arc** | type of the new ellipse: closed ellipse, pie, or open arc | Ellipse |
| **Starting angle:** | start of pie and arc (−360 to 360 degrees) | 0.0 degrees |
| **Ending angle:** | end of pie and arc (−360 to 360 degrees) | 270.0 degrees |
| **Counterclockwise** / **Clockwise** | direction from the starting to the ending angle | Counterclockwise |

More information: [Ellipse](03-werkzeuge.md#tool-ellipse).

### Toolbox > Eraser Tool {#opt-tool-eraser}

Defaults for the Eraser tool.

| Field | Effect | Default |
|---|---|---|
| **Thickness:** | width of the eraser tip (0.01–100 mm) | 1.00 mm |
| **Automatically reduce nodes of resulting objects** | the edges of the erased objects get fewer nodes; when off, they follow the track more closely | on |

More information: [Crop, Knife, Eraser](03-werkzeuge.md#tool-crop).

### Toolbox > Rectangle Tool {#opt-tool-rectangle}

Defaults for new rectangles.

| Field | Effect | Default |
|---|---|---|
| **Corner type:** | **Round**, **Scalloped**, or **Chamfer** | Round |
| **Rectangle corners:** | corner radius for all four corners (0–1000 mm) | 0.0 mm |
| **Scale corners** | when you resize a rectangle, the corners grow or shrink with it; when off, they keep their radius. Applies to all rectangles. | on |

More information: [Rectangle](03-werkzeuge.md#tool-rectangle).

### Toolbox > Table Tool {#opt-tool-table}

Defaults for new tables and for the Tab key in tables.

| Field | Effect | Default |
|---|---|---|
| **Rows:** | rows of a new table (1–99) | 3 |
| **Columns:** | columns of a new table (1–99) | 4 |
| **When editing a table, the Tab key can be used to:** | **Insert a tab character into the text** or **Move to the next cell** | Move to the next cell |
| **Tab order:** | **Left to right, top to bottom** or **Right to left, top to bottom** | Left to right, top to bottom |

More information: [Table](03-werkzeuge.md#tool-table).

### Toolbox > Connector Tool {#opt-tool-connector}

Defaults for connector lines.

| Field | Effect | Default |
|---|---|---|
| **Use geometric anchor points as snap points** | the ends of a connector line snap not only to the corners, side midpoints, and center of an object, but also to its nodes | on |
| **Line distance from objects:** | distance of the line from the connected objects for new connectors (0–100 mm); can be changed individually in the property bar | 8.0 mm |

More information: [Connector](03-werkzeuge.md#tool-connector).

### Toolbox > Mesh Fill {#opt-tool-mesh}

Default for the mesh that is created when you click into an object with the Mesh Fill tool.

| Field | Effect | Default |
|---|---|---|
| **Number of columns:** | columns of the mesh (1–50) | 2 |
| **Number of rows:** | rows of the mesh (1–50) | 2 |

More information: [Mesh Fill](03-werkzeuge.md#tool-mesh).

### Toolbox > Knife {#opt-tool-knife}

What happens to the parts that the knife cuts off.

| Field | Effect | Default |
|---|---|---|
| **Leave as one object** | the two parts remain one object (one curve); when off, two objects are created | off |
| **Automatically close object** | the parts become closed shapes; when off, they remain open curves without a cut edge | on |

More information: [Crop, Knife, Eraser](03-werkzeuge.md#tool-crop).

### Toolbox > Graph Paper {#opt-tool-graph-paper}

Default for the Graph Paper tool; it creates a group of equally sized rectangles.

| Field | Effect | Default |
|---|---|---|
| **Number of cells (width):** | cells side by side (1–99) | 4 |
| **Number of cells (height):** | cells one below the other (1–99) | 3 |

More information: [Polygon, Star, Spiral, Graph Paper](03-werkzeuge.md#tool-polygon).

### Toolbox > Spiral {#opt-tool-spiral}

Defaults for new spirals; the property bar sets the same values.

| Field | Effect | Default |
|---|---|---|
| **Symmetrical** / **Logarithmic** | **Symmetrical**: evenly spaced turns; **Logarithmic**: the turns get wider toward the outside | Symmetrical |
| **Number of revolutions:** | turns of the spiral (1–100) | 4 |
| **Expansion:** | slider 1–100, only for logarithmic spirals: the higher the value, the faster the turns get wider | 100 |

More information: [Polygon, Star, Spiral, Graph Paper](03-werkzeuge.md#tool-polygon).

### Toolbox > Angular Dimension {#opt-tool-angular-dimension}

Defaults for the dimension text of new angular dimensions.

| Field | Effect | Default |
|---|---|---|
| **Precision:** | decimal places: `0`, `0.0`, `0.00`, or `0.000` | 0.00 |
| **Units:** | **°** (degrees), **Radians**, or **Gradians** | ° |
| **Prefix:** | text before the value | empty |
| **Suffix:** | text after the value | empty |

As with [Dimension](#opt-tool-dimension), the font and outline come from the defaults for artistic text and outlines. More information: [Dimension](03-werkzeuge.md#tool-dimension).

### Toolbox > Zoom/Pan {#opt-tool-zoom}

Right mouse button, 100% zoom level, and mouse wheel.

| Field | Effect | Default |
|---|---|---|
| **Right mouse button for Zoom tool:** | right-click with the Zoom tool: **Zoom out** (half the magnification) or **Context menu** | Zoom out |
| **Right mouse button for the 'Pan' tool:** | the same for the Pan tool: **Zoom out** or **Context menu** | Zoom out |
| **Zoom relative to 1:1** | 100% shows the page at actual size, calculated from the pixel density of the screen; when off, 100% corresponds to a resolution of 96 dpi | on |
| **Center the mouse when zooming with the mouse wheel** | after each zoom step with the mouse wheel, the spot under the mouse moves to the center of the window | off |
| **Calibrate Rulers …** | opens a dialog with a ruler from 0 to 10 cm. Hold a real ruler against the screen and set the size (10–400%) so that the centimeters match. After **OK** in both dialogs, the value applies to all documents. | 100% |

More information: [Calibrating the rulers](11-seiten-ebenen.md#rulers), [Zoom and Pan](03-werkzeuge.md#tool-zoom).

### Customization > Color Palette {#opt-palette}

Intended for the display of the color palette. The whole page is grayed out.

| Field | Effect | Default |
|---|---|---|
| **Automatically update document palette** | (no function yet) | on |
| **Maximum number of palette rows when docked:** | (no function yet) | 1 |
| **Wide borders** | (no function yet) | off |
| **Large swatches** | (no function yet) | off |
| **Show 'No Color' well** | (no function yet) | on |
| **Right mouse button:** | **Context menu** or **Set outline color** (no function yet) | Set outline color |

### Customization > Application {#opt-application}

Intended for a transparent user interface. The whole page is grayed out.

| Field | Effect | Default |
|---|---|---|
| **Make user interface transparent** | (no function yet) | off |
| **Command Bars** | (no function yet) | off |
| **Dockers** | (no function yet) | off |
| **User interface with color information** | (no function yet) | off |
| **Transparency level:** | (no function yet) | 0% |

**Other pages of the Workspace area** are described in detail in other chapters:

- **Customization > Command Bars**: [Custom toolbars](13-anpassen.md#dlg-customize-toolbars)
- **Customization > Commands**: [Changing shortcuts](13-anpassen.md#dlg-shortcuts)

## Document

These settings belong to the current document and are saved with it; another document has its own values.

### General {#opt-doc-general}

Basic settings, view mode, and duplicate distance of the document.

| Field | Effect | Default |
|---|---|---|
| **Basic settings** (group) | | |
| **Fill open curves** | open curves also show their fill; when off, TANGENTA fills only the closed parts of a curve | off |
| **Automatically convert all bitmaps for bitmap effects** | (no function yet) | on |
| **View mode:** | **Draft**, **Enhanced**, **Simple Wireframe**, **Wireframe**, **Normal**, or **Pixels**, like the view modes in the **View** menu; printing and exporting always use full quality | Enhanced |
| **Duplicate distance** (group) | | |
| **Horizontal:** / **Vertical:** | offset of duplicates and clones from the original (−1000 to 1000 mm); the same value as in the property bar when nothing is selected | 5.00 mm / 5.00 mm |
| **Colors** (group) | | |
| **Default color mode:** | **RGB** or **CMYK** (no function yet) | RGB |

TANGENTA works in RGB; color images are processed internally with 16 bits per channel. For more about the view modes, see the chapter [The User Interface](02-oberflaeche.md).

### Page Size {#opt-doc-page-size}

Size, orientation, resolution, and bleed of the pages.

| Field | Effect | Default |
|---|---|---|
| **Size and orientation** (group) | | |
| **Size:** | **Custom**, **A3**, **A4**, **A5**, **A6**, **Letter**, or **Legal**; a format sets width and height and keeps portrait or landscape orientation | format of the current page |
| **Width:** / **Height:** | dimensions of the page (1–10000 mm); if they do not match any format, **Size:** shows **Custom** | dimensions of the current page |
| **Portrait** / **Landscape** | swaps width and height if necessary | |
| **Apply size to current page only** | the new size applies only to the current page; without the checkmark, to all pages | off |
| **Show page border** | draws a frame around the page on screen | on |
| **Add Page Frame** | immediately (not only with **OK**) creates a rectangle that is exactly as large as the current page and lies on it | |
| **Resolution** (group) | | |
| **Rendering resolution:** | resolution for bitmap export and for raw images without their own resolution (72–2400 DPI); also the default for **Convert to Bitmap** | 300 DPI |
| **Bleed** (group) | | |
| **Bleed:** | width of the bleed around the page (0–100 mm); applies to the display below and to the guideline preset **Bleed area** | 0.0 mm |
| **Show bleed area** | shows the bleed on screen as a dashed red line around the page | off |

More information: [Pages](11-seiten-ebenen.md#pages), [Print-ready PDF for the print shop](18-ablaeufe.md#workflow-print-pdf).

### Layout {#opt-doc-layout}

How the pages are placed on the sheets, how facing pages appear, and how the multi-page view arranges the pages.

| Field | Effect | Default |
|---|---|---|
| **Layout:** | **Full Page** (one page per sheet), **Book** and **Booklet** (2 pages side by side), **Tent Card** (2 one above the other), **Side-Fold** and **Top-Fold** (4 each), **Parallel Fold** (3 side by side). Below it are the width and height of a page and how many pages go on one sheet, next to it a preview of the sheet. With **OK**, each page becomes as large as one cell of the sheet; when printing, TANGENTA distributes the pages across the sheets. | Full Page |
| **Facing pages** | shows the partner page next to the current page, on screen only; a click on the second page makes it the current page | off |
| **Book: output objects across the gutter on both pages** | objects that extend across the gutter also appear on the neighboring page, in the PDF and in print | off |
| **Start on:** | how the facing pages are divided: **Right Side** – page 1 stands alone on the right, followed by 2 and 3, 4 and 5 …; **Left Side** – 1 and 2, 3 and 4 … | Right Side |
| **Multi-Page View** (group) | | |
| **Show all pages at once** | turns on the multi-page view, like **View > Multi-Page View** | off |
| **Arrangement:** | **Grid**, **Horizontal**, or **Vertical** | Grid |
| **Columns:** | pages per row in the grid (1–50) | 4 |
| **Spacing between pages:** | space between the pages (0–1000 mm) | 40.0 mm |

More information: multi-page view in the chapter [Pages, Layers, and Guides](11-seiten-ebenen.md), [Book view](11-seiten-ebenen.md#book-view), [Printing](12-dateien.md#dlg-print), [Saddle-stitched booklet](18-ablaeufe.md#workflow-booklet).

### Background {#opt-doc-background}

A color or an image as the background of all pages.

| Field | Effect | Default |
|---|---|---|
| **No background** / **Solid** / **Bitmap** | type of background: none (the page stays white), a color, or an image | No background |
| **Color:** | color for **Solid**; a click opens the color picker | White (#ffffff) |
| **Bitmap:** | shows the selected image file, "(embedded)" if the image is stored in the document | empty |
| **Browse …** | chooses an image (PNG, JPEG, TIFF, BMP, WebP) and switches to **Bitmap** | |
| **Source:** | **Linked**: the document remembers the path of the image file; **Embedded**: the image goes into the document with **OK** and is saved with it | Embedded |
| **Custom size (otherwise default size, tiled)** | the image is tiled at the size **H:** × **V:**; without the checkmark, at its default size (according to the resolution of the image file, 96 dpi if none is specified) | off |
| **H:** / **V:** | width and height of one tile (0–10000 mm) | 0.0 mm |
| **Maintain aspect ratio** | with **Custom size**: **V:** follows **H:** in the aspect ratio of the image file (V is then display only), the image is not distorted | on |
| **Print and export background** | the background also appears in print and on export; when off, only on screen | on |

### Guidelines {#opt-doc-guides}

The **Guidelines** page turns the guidelines on and off and sets their colors. The subpages contain the lists of individual guidelines.

| Field | Effect | Default |
|---|---|---|
| **Show guidelines** | like **View > Guidelines** | on |
| **Snap to guidelines** | like **View > Snap To > Guidelines** | off |
| **Default guideline color:** | color of the guidelines | Blue (#0000ff) |
| **Default color for preset guidelines:** | color of the guidelines from [Presets](#opt-doc-guides-presets) | Green (#008000) |

More information: [Guidelines](11-seiten-ebenen.md#guides).

### Guidelines > Horizontal {#opt-doc-guides-horizontal}

Create, move, and delete horizontal guidelines numerically. Changes to the list take effect with **OK**.

| Field | Effect | Default |
|---|---|---|
| Position field | position of the guideline in mm, measured from the top edge of the page | |
| **This page only** | the guideline applies only to the current page, otherwise to all pages; the list then shows "(this page only)" | off |
| List | all horizontal guidelines; a click on an entry copies its values into the fields | |
| **Add** | creates a guideline with the values entered | |
| **Move** | gives the selected guideline the values entered | |
| **Delete** | removes the selected guideline | |
| **Delete All** | removes all horizontal guidelines | |
| **Show guidelines** / **Snap to guidelines** | as on the [Guidelines](#opt-doc-guides) page | on / off |

### Guidelines > Vertical {#opt-doc-guides-vertical}

Create, move, and delete vertical guidelines numerically. Changes to the list take effect with **OK**.

| Field | Effect | Default |
|---|---|---|
| Position field | position of the guideline in mm, measured from the left edge of the page | |
| **This page only** | the guideline applies only to the current page, otherwise to all pages; the list then shows "(this page only)" | off |
| List | all vertical guidelines; a click on an entry copies its values into the fields | |
| **Add** | creates a guideline with the values entered | |
| **Move** | gives the selected guideline the values entered | |
| **Delete** | removes the selected guideline | |
| **Delete All** | removes all vertical guidelines | |
| **Show guidelines** / **Snap to guidelines** | as on the [Guidelines](#opt-doc-guides) page | on / off |

### Guidelines > Guidelines (slanted) {#opt-doc-guides-slanted}

The **Guidelines** subpage contains the slanted guidelines. Changes to the list take effect with **OK**.

| Field | Effect | Default |
|---|---|---|
| **X:** / **Y:** | a point through which the guideline runs, in mm from the left or top edge of the page | |
| **Angle:** | angle of the guideline (−360 to 360 degrees, counterclockwise) | |
| **This page only** | the guideline applies only to the current page, otherwise to all pages | off |
| List | all slanted guidelines as "(x, y) angle°"; a click on an entry copies its values into the fields | |
| **Add**, **Move**, **Delete**, **Delete All** | as for [Horizontal](#opt-doc-guides-horizontal); **Delete All** removes all slanted guidelines | |

A guideline that lies horizontally or vertically appears in the **Horizontal** or **Vertical** list.

### Guidelines > Presets {#opt-doc-guides-presets}

Ready-made sets of guidelines for margins, columns, and grids.

| Field | Effect | Default |
|---|---|---|
| **Standard presets** / **User-defined presets** | whether the sets from the list apply or the values of the **Custom** group | Standard presets |
| List with checkboxes | **One-centimeter margins**: 10 mm inside each page edge; **Bleed area**: at the bleed distance outside the page (3.175 mm without bleed); **Page borders**: on the page edges; **Printable area**: 4.233 mm inside the page edges; **Three-column newsletter**: 12.7 mm margin and three columns with 6.35 mm spacing; **Basic grid**: every 25.4 mm in both directions; **Origin of the grid (upper left corner)**: one vertical and one horizontal guideline through the upper left corner of the page. With **User-defined presets**, only the **Basic grid** checkmark counts. | all off |
| **Custom** (group) | applies with **User-defined presets** | |
| **Margins:** | guidelines at this distance inside the page edges (0 = none) | 12.70 mm |
| **Columns:** | divides the area between the margins into this many columns (1–50) | 3 |
| **Gutter width:** | spacing between the columns | 5.00 mm |
| **Horizontal grid (with 'Basic grid'):** | only if **Basic grid** is checked: spacing of the vertical grid lines | 25.40 mm |
| **Vertical grid:** | also only with **Basic grid**: spacing of the horizontal grid lines | 25.40 mm |
| **Apply Preset** | inserts the guidelines of the selected preset into the lists, using the values on this page; they are created with **OK**, **Cancel** discards them | |

### Save {#opt-doc-save}

Intended for optimizing the saved file. All fields are grayed out.

| Field | Effect | Default |
|---|---|---|
| **Save presentation exchange (CMX)** | (no function yet) | off |
| **File optimization:** | | |
| **Use bitmap compression** | (no function yet) | on |
| **Use graphic object compression** | (no function yet) | on |
| **Fill patterns:** | **Save fill patterns with file** or **Rebuild fill patterns when opening the file** (no function yet) | Save fill patterns with file |
| **Blends and extrusions:** | **Save with the file** or **Rebuild when opening the file** (no function yet) | Rebuild when opening the file |

TANGENTA files (`.vek`) are ZIP archives; images are stored in them unchanged.

### HTML Export {#opt-doc-html}

Intended for **File > Publish to the Web: HTML …**. All fields are grayed out.

| Field | Effect | Default |
|---|---|---|
| **Position tolerance:** | (no function yet) | 0 |
| **Image white space:** | (no function yet) | 100 |
| **Position white space:** | (no function yet) | 4 |
| **Image map: client** | (no function yet) | on |
| **Image map: server** | (no function yet) | off |
| **NCSA** / **CERN** | (no function yet) | NCSA |

**Other pages of the Document area** are described in detail in other chapters:

- **Label**: [Labels](12-dateien.md#labels)
- **Grid**: [Grid](11-seiten-ebenen.md#grid)
- **Rulers**: [Rulers](11-seiten-ebenen.md#rulers)

## Global

Settings for the entire program. They are saved for your user.

### Print {#opt-print}

Defaults for **File > Print …** and **File > Print Preview …**.

| Field | Effect | Default |
|---|---|---|
| **Default print style:** | currently only one entry: **TANGENTA Default** | TANGENTA Default |
| **Print only the current page by default** | the Print dialog selects the current page from the start, and the print preview shows only the current page | off |

Labels (**Document > Label**) and layouts such as **Book** are distributed across the sheets when printing. More information: [Printing](12-dateien.md#dlg-print), [Printing on your own printer](18-ablaeufe.md#workflow-print).

### Print > Driver Compatibility {#opt-print-driver}

How the sheet is placed on the printer's paper.

| Field | Effect | Default |
|---|---|---|
| **All text as graphics** | (no function yet) | off |
| **Use software clipping for fills** | (no function yet) | off |
| **Output bitmaps in 64 KB chunks** | (no function yet) | off |
| **Send Bézier curves and lines to the driver** | (no function yet) | off |
| **Send bands to driver** | (no function yet) | off |
| **Printer can adjust document page sizes** | TANGENTA sets the printer's paper to the size of the sheet; when off, it centers the sheet on the selected paper and reduces it if necessary | off |

Text is always printed as curves; the other switches concern old Windows printer drivers and have no effect in TANGENTA.

### Bitmap Effects {#opt-bitmap-effects}

Defaults for the preview dialogs under **Effects > Adjust** and **Effects > Correction**.

| Field | Effect | Default |
|---|---|---|
| **Preview mode when opening:** | what the preview starts with: **Full Screen** and **Result Only** show the result, **Before/After** the original on the left and the result on the right, **Last used** the view you last chose in one of these dialogs | Last used |
| **Show last used values in the input fields** | the sliders of a dialog start with the values you last applied there with **OK** | off |

In each dialog, you can switch the preview below the image. More information: section "Preview dialogs" in the chapter [Bitmaps](08-bitmaps.md).

### Filters {#opt-filters}

Overview of the formats TANGENTA can import.

| Field | Effect | Default |
|---|---|---|
| **Reset** | (no function yet) | |

TANGENTA can import all Qt image formats (PNG, JPEG, 16-bit TIFF, WebP, GIF, BMP …) and camera raw data (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). More information: [File formats](12-dateien.md#formats).

### Filters > Associate {#opt-associate}

Which file types are associated with TANGENTA on Windows.

| Field | Effect | Default |
|---|---|---|
| List with checkboxes: **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (Nikon raw data)**, **PNG** | If you change the checkmarks, TANGENTA registers the file types anew with **OK**. VEK files then open in TANGENTA with a double-click; the other types appear in Explorer under "Open with" without replacing the current default program. | VEK only |

On macOS and Linux, the list is grayed out: there, the application bundle or the desktop file (`tangenta.desktop`) assigns the file types; on macOS, you choose other programs in the Finder under **Get Info > Open with**.

### Color {#opt-color}

Intended for spot colors. All fields are grayed out.

| Field | Effect | Default |
|---|---|---|
| **Default spot color palette:** | (no function yet) | None (RGB only) |
| **PANTONE colors:** | (no function yet) | None |
| **Show 'Select Color Palette' dialog box** | (no function yet) | on |

### Image Search {#opt-image-search}

API keys for the image search archives. Wikimedia Commons, Openverse, and Icons8 (small PNG) work without a key. An empty field means that the archive is not queried. The keys stay local in your user's settings and are hidden even while you type; the tooltip of a field tells you where to get the key.

| Field | Effect | Default |
|---|---|---|
| **Icons8:** | key from developers.icons8.com; with it, icons are available as SVG instead of only small PNG | empty |
| **Magnific / Flaticon:** | key from magnific.com/developers/dashboard; Flaticon uses the same key. Magnific bills the API separately from the subscription. | empty |
| **Pixabay:** | key from your Pixabay account under "Documentation → API" | empty |
| **Unsplash:** | "Access Key" of an application from unsplash.com/oauth/applications | empty |
| **Pexels:** | key from pexels.com/api | empty |
| **Adobe Stock:** | key from the Adobe Developer Console; only watermarked previews | empty |
| **Getty Images:** | key from developers.gettyimages.com; only watermarked previews | empty |
| **iStock:** | its own key, interface like Getty; only watermarked previews | empty |
| **Test** (next to each field) | checks the key in the field, even if it has not been saved yet, with a small test search, without downloading anything; the result appears below with ✔ or ✘ | |

More information: [Image Search](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

What the ray tracer uses to compute 3D objects.

| Field | Effect | Default |
|---|---|---|
| **Compute with:** | **Automatic** takes the fastest method that runs on this computer; the fixed choices are **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal**, and **CPU**. The CPU always works and computes the same image, only more slowly. | Automatic |
| **Check graphics cards** | shows below which compute methods TANGENTA finds on this computer | |

More information: [True 3D](07-effekte.md#docker-3d).

### Web Search {#opt-web-search}

What the AI Assistant uses to search the web.

| Field | Effect | Default |
|---|---|---|
| **Search service:** | **SearXNG (own server)**, a free metasearch engine on your own server, or **Brave Search API**, a service with its own key | SearXNG (own server) |
| **SearXNG address:** | address of your SearXNG server; in its `settings.yml`, the entry `json` must be listed under `search > formats` | `http://127.0.0.1:8888` |
| **SearXNG key (if required):** | only needed if your server requires one; hidden | empty |
| **Brave key:** | key from api-dashboard.search.brave.com (with a free quota); hidden | empty |
| **Test** | checks the selected search service with the values in the dialog, even if they have not been saved yet; the result appears below with ✔ or ✘ | |

More information: [AI Assistant](09-ki.md#docker-ai).

**Other pages of the Global area** are described in detail in other chapters:

- **Templates**: [Template folders](12-dateien.md#template-folders)
- **QR-bill**: [QR-bill](13-anpassen.md#dlg-options-qrbill)
- **AI**: [AI accounts](09-ki.md#dlg-ai-accounts)
- **MCP**: [MCP interface for external programs](09-ki.md#dlg-mcp)
