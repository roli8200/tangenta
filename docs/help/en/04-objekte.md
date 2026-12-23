# Editing Objects

This chapter shows how to select, move, scale, rotate, and order objects, how to align, group, and combine them into new shapes, and how to edit curves node by node.

## Selecting

Most commands act on the selection. You select with the [Pick](03-werkzeuge.md#tool-pick) tool.

| Action | Effect |
|---|---|
| click an object | selects it |
| `Shift`+click | adds an object to or removes it from the selection |
| drag in an empty area | selection marquee: selects the objects that lie completely inside it |
| `Shift`+drag in an empty area | adds to the selection with the marquee |
| `Ctrl+A` | **Edit > Select All > Select All** |
| `Esc` or click in an empty area | clears the selection |

Under **Edit > Select All**, there are also **Text** (all text objects) and **Nodes** (all nodes of the curve currently being edited with Shape). **Edit > Find and Replace > Find Objects …** selects objects by their properties.

The status bar shows what is selected. Locked objects show small locks instead of handles.

### Finding objects {#dlg-find-objects}

**Edit > Find and Replace > Find Objects …** selects all objects on the page that match the details:

| Field | Effect |
|---|---|
| **Type:** | **All types**, **Rectangles**, **Ellipses**, **Polygons and stars**, **Curves**, **Text**, **Images**, **Groups**, **Tables** or **Clones and symbols** |
| **Name contains:** | only objects whose name (Object Manager) contains this text; upper and lower case do not matter |
| **Same fill as the selected object** | only objects with exactly the same fill as the object selected first |
| **Same outline as the selected object** | the same for outline color and width |

**Select** replaces the selection with the matches; the status bar reports how many objects were found. For the two "Same …" conditions, select a sample object beforehand.

## Transforming

<!-- Image: selection in scale mode and in rotate/skew mode -->

### Moving

- Drag the object. `Ctrl` constrains the movement to horizontal or vertical.
- While you drag, the original stays in place and the new position appears as a blue outline. An undo step is created only when you release.
- While moving, the selection snaps to nodes, centers, edges, guidelines, and the page (see [Snapping](#snapping)).
- Type exact values into **Position x (center)** and **Position y (center)** in the property bar.

### Nudging with the arrow keys

| Key | Effect |
|---|---|
| arrow key | nudge by the page's nudge distance (default 0.1 mm) |
| `Shift`+arrow key | super nudge: a multiple of the distance |
| `Ctrl`+arrow key | micro nudge: a fraction of the distance |

Set the distance in the property bar when nothing is selected: **Nudge distance (arrow keys)**. Set the factors for super and micro nudge (default ×2 and ÷2) under **Tools > Options …**, page **Rulers**, in **Super nudge (Shift)** and **Micro nudge (Ctrl)**. The arrow keys only work when the drawing area has the focus.

### Scaling and stretching

- Drag a **corner handle**: scale proportionally.
- Drag a **side handle**: only wider/narrower or taller/shorter.
- `Shift`: from the center. `Ctrl`: in 100 % steps.
- Exact values: **Width**, **Height**, **Horizontal scale**, **Vertical scale** in the property bar. With **Lock aspect ratio**, both directions change together. A scale in percent is relative to the current size; afterwards the field returns to 100 %.

### Rotating and skewing

1. Click the selected object a second time. The handles become double arrows, and the center of rotation ⊙ appears in the middle.
2. Drag a **corner handle** to rotate (`Ctrl`: 15° steps), or a **side handle** to skew.
3. You can drag the center of rotation ⊙ to another position beforehand.

Another click switches back to scaling. You can also type the angle directly into **Rotation angle (counterclockwise)**. To rotate, mirror, scale, and skew freely around any point, use the [Free Transform](03-werkzeuge.md#tool-transform) tool.

### Mirroring

- Buttons **Mirror Horizontally** and **Mirror Vertically** in the property bar or in the **Arrange** menu.
- Or drag a handle with `Ctrl` past the opposite side (−100 %).

**Arrange > Clear Transformations** removes rotation, skew, and mirroring again.

### Copying while dragging

| Action | Effect |
|---|---|
| right-click while dragging (moving, scaling, rotating, skewing) | the original stays, a copy is created in the new position when you release (one undo step) |
| `Space` while dragging | immediately stamps a copy in the current position, and you keep dragging |
| drag with the right mouse button | when you release, a menu asks: **Move Here**, **Copy Here**, **Copy Fill Here**, **Copy Outline Here**, **Copy All Properties Here**, **SuperClip Inside** |

### Duplicating {#dlg-duplicate}

| Command | Key | Effect |
|---|---|---|
| **Edit > Duplicate** | `Ctrl+D` | copy offset by the duplicate distance |
| **Edit > Duplicate in Place** | numeric keypad `+` | copy without offset |
| **Edit > Step and Repeat …** | `Ctrl+Shift+D` | number of copies with horizontal and vertical offset |
| **Edit > Repeat** | `Ctrl+R` | repeats the last command on the current selection |

Set the duplicate distance in the property bar when nothing is selected (**Horizontal duplicate distance**, **Vertical duplicate distance**).

In the **Step and Repeat** dialog, enter **Number of copies:** as well as **Horizontal offset:** and **Vertical offset:**; each copy is offset by this amount from the previous one. For grids of many copies (tiles, patterns), [tiled clones](07-effekte.md#dlg-tiled-clones) are also suitable, and for business cards on a print sheet, [imposition](12-dateien.md#dlg-imposition).

[Video: The Pick tool – scale, mirror, rotate, skew, duplicate](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Transformations docker {#docker-transform}

The **Transformations** docker transforms the selection with exact values. Open it via **Arrange > Transformations** or directly with a shortcut:

| Page | Key | Fields |
|---|---|---|
| Position | `Alt+F7` | H, V in mm; **Relative Position** moves by these values instead of to this position |
| Rotate | `Alt+F8` | angle in degrees (counterclockwise) |
| Scale and Mirror | `Alt+F9` | H, V in %; **Mirror Horizontally**, **Mirror Vertically**, **Proportional** |
| Size | `Alt+F10` | W, H in mm; **Proportional** |
| Skew | – | H, V in degrees |

<!-- Image: Transformations docker, Rotate page with reference point -->

1. Choose the page at the top and enter the values.
2. In the 3×3 grid, choose the **Reference Point** on the bounding box of the selection (for example, the corner to rotate around).
3. Enter a number under **Copies** if you want copies to be created. Each copy is transformed relative to the previous one; this creates rows or rosettes, for example.
4. Click **Apply**.

## Order

Change the stacking order under **Arrange > Order** or in the context menu:

| Command | Key |
|---|---|
| To Front of Page | `Ctrl+Home` |
| To Back of Page | `Ctrl+End` |
| To Front of Layer | `Shift+Page Up` |
| To Back of Layer | `Shift+Page Down` |
| Forward One | `Ctrl+Page Up` |
| Back One | `Ctrl+Page Down` |
| In Front Of … / Behind … | then click the object in front of or behind which the selection is placed (`Esc` cancels) |
| Reverse Order | – |

**To Front of Layer** and **To Back of Layer** are also available as buttons in the property bar. The chapter [Pages and Layers](11-seiten-ebenen.md) describes layers and pages.

## Align and Distribute {#docker-align}

### Quick alignment

For the most common cases, there are commands under **Arrange > Align and Distribute** with a single key:

| Command | Key |
|---|---|
| Align Left / Align Right | `L` / `R` |
| Align Top / Align Bottom | `T` / `B` |
| Center Horizontally / Center Vertically | `E` / `C` |
| Center to Page | `P` |
| Center Horizontally to Page / Center Vertically to Page | – |

The reference is the **most recently selected object** (in the order in which you clicked). If you selected with a marquee, it is the top-left object. A single object aligns to the page.

### Align and Distribute dialog {#dlg-align}

**Arrange > Align and Distribute > Align and Distribute …** (`Ctrl+Shift+A`, also as a button in the property bar when several objects are selected) opens a window with two tabs. It stays open; **Apply** always acts on the current selection.

![Align and Distribute dialog, Align tab](img/dlg-align.png)

- **Align** tab: **Left**, **Center**, or **Right** and **Top**, **Middle**, or **Bottom**. Under **Align objects to:**, choose the reference: **Active Objects**, **Edge of Page**, **Center of Page**, **Grid**, or **Specified Point** (with x and y in mm). **For text:** is set to **Bounding Box**: text is aligned by its bounding box.
- **Distribute** tab: horizontally **Left**, **Center**, **Spacing**, **Right**, vertically **Top**, **Middle**, **Spacing**, **Bottom**. **Spacing** creates equal gaps between the objects. Under **Distribute To**, choose **Extent of Selection** (between the outermost objects) or **Extent of Page** (across the entire page).

## Grouping and combining

| Command (Arrange menu) | Key | Effect |
|---|---|---|
| Group | `Ctrl+G` | combines the selection into a group; the objects remain independent |
| Ungroup | `Ctrl+U` | dissolves the selected group |
| Ungroup All | – | also dissolves nested groups |
| Combine | `Ctrl+L` | turns several objects into one curve with several subpaths |
| Break Apart | `Ctrl+K` | splits a curve into its subpaths |

`Ctrl+K` also separates blend, contour, extrude, and block shadow from the source object. Artistic text splits into lines, a single line into words, a single word into characters; the text remains text and stays in place.

## Locking

- **Arrange > Lock Object**: The object can be selected, but no longer moved or changed. It shows small locks instead of handles.
- **Arrange > Unlock Object** removes the lock for the selection, **Unlock All Objects** for all objects.

The context menu always shows the matching one of the two items.

## Links and alt text {#links}

A **link** makes an object or a passage of text clickable in the PDF: a web page, an email address, a phone number or another page of the document. This way, an invitation leads straight to the registration, an offer to the shop. An **alt text** describes an image or a graphic in one sentence for people who cannot see what it shows; screen readers read it aloud.

| Where | Link | Alt text |
|---|---|---|
| Menu | **Edit > Link …** | **Edit > Alt Text …** |
| Context menu (right-click the object) | **Link …** | **Alt Text …** |
| While typing (right-click in the text) | **Link …** for the selected passage | – |
| Keyboard | `Ctrl+H` ("H" as in hyperlink), in both perspectives; while typing, for the selected passage | – |
| [Object Properties](05-fuellung-kontur.md#docker-properties) docker | **Link:** field | **Alt text:** field |

When you move the mouse over a linked object, the tooltip shows the address. While you type, linked passages are underlined with a fine blue dotted line; this line appears only on screen, not in print.

### Inserting a link {#dlg-link}

1. Select the object, or select the text while typing. Without a selection, TANGENTA takes the link under the cursor or the word at the cursor.
2. Choose **Link …** (or `Ctrl+H`).
3. Choose the type and enter the address, then click **OK**.

| Type | Input | Saved as |
|---|---|---|
| **Website** | `www.example.com` or a complete address | `https://www.example.com` (if `https://` is missing, TANGENTA adds it) |
| **Email** | `name@example.com` | `mailto:name@example.com` |
| **Phone** | `+41 71 123 45 67` (spaces, `-`, `/` and parentheses allowed) | `tel:+41711234567` |
| **Page in the Document** | the page from the list | jump to this page |

Below the field, you see what will be saved or, in red, why the input is not valid; **OK** only works with a valid address. If you type an email address or a phone number under **Website**, TANGENTA recognizes the right type by itself. TANGENTA never accepts other kinds of addresses (such as `javascript:` or `file:`).

For text, **Underline linked text** is preselected so that readers can see in the PDF where to click. If you keep typing at the end of a link, the new text no longer belongs to it.

**Remove Link** appears when a link already exists; for text, its underline disappears as well. Every change is one step for **Undo**.

With the [QuickCorrect](20-optionen.md#opt-text-quickcorrect) option **Hyperlink automatically**, web addresses (`www.…`, `https://…`) and email addresses become links as you type, as soon as a space or the end of a paragraph follows.

### Alt text {#dlg-alt-text}

1. Select the image or the graphic.
2. Choose **Alt Text …**.
3. Describe in one sentence what can be seen, and click **OK**.

On the left of the dialog, you see a preview of the selection. The counter below it recommends at most about 150 characters; line breaks become spaces. Pure decoration (lines, backgrounds) needs no alt text. An alt text on a group or an image frame also applies to the image inside it.

### What arrives in the output {#links-output}

| Output | Links | Alt text |
|---|---|---|
| **Share as PDF**, **PDF for sending** | clickable areas over the object or, line by line, over the text passage, also rotated and on every page; can be turned off with **Include hyperlinks** | as the description of the link, if the object has a link |
| **File > Export …** as PDF | clickable (also without Ghostscript) | as above |
| **SVG** and **HTML** | `<a>` over the object; in HTML, page links jump to the section of the page | `<title>` and `aria-label` with the role "image" |
| **PDF/X** and **PDF for the print shop** | dropped (the standard forbids clickable areas in the final format) | – |

> **Limit:** TANGENTA does not yet create a fully tagged, accessible PDF (PDF/UA) with a reading order and alt text on every image; Qt and Ghostscript write no structure for the page content. In the PDF, the alt text is therefore only present for linked objects. For web pages and SVG, it is complete.

On request, the [preflight](12-dateien.md#dlg-pdf) reports images without alt text: **Document** tab, **Report images without alt text**.

## Shaping: weld, trim, intersect

With the shaping commands, you combine several objects into new outlines. They are available under **Arrange > Shaping**, as buttons in the property bar (as soon as at least two objects are selected), and in the **Shaping** docker.

<!-- Image: result of Weld, Trim, and Intersect on two circles -->

| Command | Result |
|---|---|
| Weld | all objects are merged into one outline |
| Trim | the target loses what the other objects cover; the others remain |
| Intersect | new object from the common area; the originals remain |
| Simplify | each object loses what is covered by objects above it |
| Front Minus Back | the frontmost object minus all others; the others disappear |
| Back Minus Front | the backmost object minus all others; the others disappear |
| Boundary | new outline around everything, without holes and without fill, above the objects; the originals remain |

Via the menu and property bar, the **target** of Weld, Trim, and Intersect is the most recently selected object. The result takes on the style of the target. Open lines are kept as line segments as far as they lie within the area of the other object.

**With images:** when an image is involved, the result is not a curve but a SuperClip with a mask; the image and the
shape are kept. A cut-out image clips with its subject, not with the image rectangle: Trim cuts the subject out of the
target, Intersect keeps only the part of the target within the subject. Weld and Simplify do not work with images. See
[Images as masks](07-effekte.md).

**With a margin:** To the right of the Trim and Intersect buttons in the property bar, the **Margin** check box switches
on a margin; the slider (up to 20 mm) and the field (up to 1000 mm) set it. When **trimming**, the cutting object acts as
if it were larger by the margin: space remains all around the tool, the tool itself stays unchanged (e.g. text over an
area with 2 mm of space around the letters). The **intersection** is shrunk by the margin and so keeps its distance
from both originals. The corners of the margin are rounded as with the Contour tool. The margin also applies via the
menu; with images, the SuperClip frame becomes larger or smaller accordingly (if the tool itself is an image, it cuts
without a margin).

[Video: Designing a complete menu card – patterns, weld, photos, and typography](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Shaping docker {#docker-shaping}

**Arrange > Shaping > Shaping …** opens the **Shaping** docker. It shows a preview of the chosen operation and lets you decide what remains of the originals.

1. Select the source objects.
2. Choose the operation in the docker.
3. Set or clear **Leave Original Source Object** and **Leave Original Target Object**. Default: Trim keeps the source, Intersect keeps both.
4. Click **Weld To**, **Trim**, or **Intersect With**, and then click the target object. For the other operations, click **Apply**; they apply to the selection.

**Thick open lines as areas (from 0.5 mm outline width)** (on): open lines with a bold outline weld, trim and intersect with their visible width. This way you can, for example, cut lettering into stripes with thick strokes. Thinner lines, or with the option off: only the line itself, as before.

## Converting to curves

- **Arrange > Convert to Curves** (`Ctrl+Q`) turns a rectangle, ellipse, polygon, text, and other basic shapes into a curve whose nodes you can edit freely. Artistic media strokes are split up in the process. The properties of the basic shape (for example, corner radius) can no longer be changed afterwards.
- **Arrange > Convert Outline to Object** (`Ctrl+Shift+Q`) turns the outline into a filled area, for example for cutting plotters.
- **Arrange > Join Curves** joins end points of the selected open curves that lie close together. If the end meets its own start, the curve is closed.

## Editing nodes with Shape

Edit curves with the [Shape](03-werkzeuge.md#tool-shape) tool (`F10`). Select the curve and switch to Shape, or click the curve with Shape.

<!-- Image: curve with selected nodes, control points, and node menu -->

### Selecting and moving nodes

- A click on a node selects it, `Shift`+click adds to the selection, a marquee in an empty area selects several. **Edit > Select All > Nodes** (`Ctrl+Shift+Alt+A`) selects all.
- Dragging moves the selected nodes; `Ctrl` constrains to horizontal or vertical.
- A click on a segment selects its end node. Dragging a curve segment bends it.
- Selected nodes show the control points of the adjacent curve segments; drag them to change the curvature.

### Adding and deleting nodes

- Double-clicking the line adds a node there.
- Double-clicking a node deletes it, `Del` deletes all selected nodes.
- **Add Node** in the property bar adds a new node in the middle of the segment before each selected node.

### Node commands

The commands are in the property bar and in the node menu (right-click a node):

| Command | Effect |
|---|---|
| Add Node / Delete Node | see above |
| Convert to Line | the segment becomes straight |
| Convert to Curve | the segment gets control points and can be bent |
| Cusp Node | the control points are independent: a corner is created |
| Smooth Node | the control points lie on one line, but can have different lengths |
| Symmetrical Node | the control points lie on one line and have the same length |
| Close/Open Curve | connects start and end, or opens the curve |
| Reverse Direction | reverses the direction of the path (important for arrowheads, for example) |

Node types only exist for nodes with segments on both sides. To join separate curves, use **Arrange > Join Curves**; to separate subpaths, use **Break Apart** (`Ctrl+K`).

### Transforming several nodes

When several nodes are selected, **Stretch and Scale Nodes** or **Rotate or Skew Nodes** places a frame around them, and you transform them like objects (`Shift`: from the center, `Ctrl`: 15° steps when rotating). **Mirror Nodes Horizontally** and **Mirror Nodes Vertically** mirror the selected nodes.

[Video: Ornamental border from a square – rotating nodes with the Shape tool](https://www.youtube.com/watch?v=pE20JQipODE)

### Basic shapes without conversion

- **Rectangle:** dragging a corner node rounds the corners, even for rotated or skewed rectangles. If **Equal corners** is off, only that one corner.
- **Ellipse:** dragging the node inward creates a pie, dragging it outward an arc (`Ctrl`: 15° steps).
- **Polygon and star:** one node pulls all corresponding nodes with it. Dragging the corners creates a star; dragging the side midpoints creates a polygon with curved sides. `Ctrl` constrains to the radial direction.

## Corners docker {#docker-corners}

The **Corners** docker (**Window > Dockers > Corners**) edits the sharp corners of curves and basic shapes.

1. Select the objects. If only certain corners should change, select those nodes with Shape.
2. Choose **Fillet**, **Scallop**, or **Chamfer**.
3. Enter the **Radius** (for chamfer, the **Distance**) in mm.
4. Click **Apply**.

The note in the docker shows what it acts on: all sharp corners of the selection or only the selected nodes. Basic shapes are converted to curves in the process; position, style, and effects remain. The radius is in mm, even for scaled objects.

[Video: Cube pattern from hexagons – rounding corners and Smart Fill](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Snapping {#snapping}

When you draw, move, and scale, points snap to other objects, guidelines, the grid, and the page. A hint next to the snap location shows what it snapped to.

- **Proportional scaling** (dragging a corner): the dragged corner snaps and the aspect ratio is kept. If it snaps to a vertical or horizontal guideline, that line determines the new size.
- **Shape tool:** nodes and control points also snap while you drag them, including when you change the shape of an image.
- The snap range is given in screen pixels (**Snap radius**, see below). When zoomed out it therefore covers more millimetres on the page, when zoomed in fewer.

Turn snapping on and off under **View > Snap To**:

| Item | Key |
|---|---|
| Guidelines | – |
| Objects | `Alt+Z` |
| Page | – |
| Grid | `Ctrl+Y` |
| Dynamic Guides | `Alt+Shift+D` |
| Alignment Guides | `Alt+Shift+A` |
| Baseline grid | – |

**View > Snap To > Settings …** opens the **Snap to Objects** page in the options. There you set:

- **Snap radius** in pixels: how close the mouse must come.
- **Show snap location marks** and **Screen tip**.
- The snap types: **Node**, **Intersection**, **Midpoint**, **Quadrant**, **Tangent**, **Perpendicular**, **Edge**, **Center**, **Text baseline**.

**Dynamic Guides** show temporary lines through snap points while you draw (with an angle and distance screen tip). **Alignment Guides** show when edges or centers of the dragged object line up with other objects. Their settings are on the options pages of the same name. The chapter [Pages and Layers](11-seiten-ebenen.md#guides) describes guidelines, grid, and baseline grid.

### Equal spacing and page center {#equal-spacing}

When you move an object next to others, it snaps as soon as its distance to the neighbor is the same as the distance on the other side or as the distance between the next neighbors. Purple lines with the measurement in mm show the equal distances, horizontally in a row and vertically in a column. When moving, the object also snaps to the horizontal and vertical center of the page; a dashed line shows it. When you resize, TANGENTA also shows and snaps to equal distances.

This way you distribute three or more objects evenly without measuring. This works in both perspectives. You can turn it off under **Tools > Options > Workspace > Alignment Guides** with **Show equal spacing** (see [Alignment Guides](20-optionen.md#opt-ws-alignment-guides)).

## Charts {#charts}

A chart shows numbers as columns, bars, a line, an area, a pie, a donut or a progress indicator. It is an object of its own: the numbers stay stored in the document, and the chart redraws itself with every change. It is vector graphics and stays sharp at any size; the text uses the document's default font.

> **Workflow:** Step by step under [Creating a chart from an Excel or Calc table](18-ablaeufe.md#workflow-chart).

| Type | Used for | Special features |
|---|---|---|
| **Column Chart** | comparing values, for example revenue per quarter | also stacked |
| **Bar Chart** | like columns, but horizontal; good for long names | also stacked |
| **Line Chart** | development over time | smoothed, with points |
| **Area Chart** | development with a filled area | also stacked, smoothed |
| **Pie Chart** | shares of a whole | first series only |
| **Donut Chart** | like a pie, with a hole in the middle | first series only |
| **Progress Indicator** | one value out of a maximum, as a ring or bar, with a large number | first value only |

All types except the progress indicator are also available **in 3D**: columns and bars stand as cuboids, cylinders, cones or pyramids in front of a floor and a back wall with the gridlines, pie and donut are tilted and have a side wall, lines and areas lie one behind the other as ribbons. The solids are shaded in graded tones of the series color (light from the top left); axes, values and legend stay flat. In 3D, too, everything remains vector graphics.

### Inserting

- **Insert > Chart > Chart …** opens the [Chart data](#dlg-chart) dialog: choose the type, enter or paste the numbers, **Insert**.
- **Insert > Chart > Column Chart** (and the other types) inserts the chart right away with sample data in the middle of the visible page.
- In "Simple": **Elements** tab, **Charts** section with templates such as "100% Stacked Columns", "Half Donut" and "Gauge" (see [Charts in "Simple"](21-einfach.md#simple-elemente-charts)).

A new chart takes the colors of the document: the brand colors if a CI package is linked, otherwise the document palette's own colors, otherwise the default colors. Inserting is one undo step.

### Changing

- **Double-click** the chart or choose **Edit Chart Data …** in the context menu (right-click) to open the [Chart data](#dlg-chart) dialog with all settings.
- For a selected chart, the **property bar** shows position and size, **Chart type**, depending on the type **Stacked** (then also **100% (shares)**), **Smoothed**, **Show points** and **Semicircle** (pie, donut; for progress **Semicircle (gauge)**), the **Legend** (none, top, right, bottom), **Show values**, **3D** (when switched on, also **Body shape**, **Depth in percent** and **Tilt**), for pie and donut **Pull out slices in percent**, **Edit Chart Data …** and the colors (a click on the color swatch shows the color of each series to change it).
- In "Simple", the context bar shows **Type**, **Edit Data …**, **Colors**, **Legend**, show values stacked and **3D** (a menu: **3D view** on and off, body shape, tilt **Flat from the front**, **Slightly from above** or **Steeply from above**, for pie and donut **Pull out slices**; see [The context bar](21-einfach.md#simple-context)).
- Move, scale and rotate the chart like any other object. Set the font size of the labels in the dialog.

Every change to the data or settings is one undo step.

### Converting to shapes and text

**Arrange > Convert to Curves** (`Ctrl+Q`) turns the chart into an ordinary group of shapes and text, in "Simple" **More … > Convert to Shapes and Text**. Afterwards you can design each column and each label individually, but you can no longer change the numbers. This is one undo step.

### Output and limits

- On screen, in print, in PDF, in images and in SVG and EPS, the chart appears as vector graphics; labels remain real, searchable text in the PDF.
- Formats without a chart object of their own (for example CDR, AI and DXF) receive it as a group of curves and text.
- A chart has at most 100 categories and 12 series.
- Older versions of TANGENTA (up to 0.95) do not know charts and cannot open documents with charts. If someone has to open the document with an older version, convert the charts to shapes and text first.

## Chart data {#dlg-chart}

The dialog is called **Insert Chart** when inserting and **Edit Chart Data** when changing. At the top you choose the type, the data are on the left, the preview on the right and below it the **Appearance** and **Colors and Font** tabs. The preview shows every change immediately. **Insert** or **OK** applies everything in one undo step, **Cancel** discards it.

### Type

The buttons at the top show the seven types with a small picture in the chosen colors: **Column Chart**, **Bar Chart**, **Line Chart**, **Area Chart**, **Pie Chart**, **Donut Chart** and **Progress Indicator**. A click changes the type; the data are kept.

### Data

The table is organized like a spreadsheet:

- The **first row** contains the names of the series, for example "2025" and "2026".
- The **first column** contains the categories, for example "Q1" to "Q4" or the months.
- The other cells contain the numbers. Write them as usual; in English with a period as the decimal separator (`12.5`).

Below the table you see how many categories and series there are. Cells without a valid number are red and stay empty in the chart.

| Button | Effect |
|---|---|
| **Add category (row)** | new row at the end |
| **Remove selected rows** | deletes the selected categories |
| **Add series (column)** | new column at the end |
| **Remove selected series** | deletes the selected series |
| **Take the table from the clipboard (Excel, LibreOffice Calc)** | replaces the data with the copied table |
| **Import Table (CSV, Excel, Calc) …** | reads a file: `.csv`, `.tsv`, `.txt`, `.xlsx` or `.ods` |

**Pasting from Excel or Calc:** In the spreadsheet, select the cells including the headings, copy them (`Ctrl+C`), click into the table of the dialog and press `Ctrl+V`. TANGENTA detects by itself whether the first row contains names and the first column categories. If the imported file contains no table or no number, the dialog reports it.

If the first column holds only years such as "2020" to "2026", under a heading such as "Year" or an empty corner, they count as categories too. `Ctrl+V` pastes from the selected cell onwards, as in a spreadsheet; **Take the table from the clipboard** replaces all data instead.

### Appearance

| Field | Effect | Applies to |
|---|---|---|
| **Title:** | heading above the chart; empty = no title | all |
| **Legend:** | **None**, **Top**, **Right** or **Bottom** | all except progress |
| **Show values** | writes the number on each column, each point or each slice | all except progress |
| **Gridlines** | guide lines at the axis values, behind the columns and lines | columns, bars, line, area |
| **Stacked** | series on top of each other instead of side by side | columns, bars, area |
| **Smoothed** | round curves instead of corners | line, area |
| **Show points** | points at the values | line |
| **Unit:** | character after the numbers, for example %, CHF, € or kg; empty = none | all |
| **Decimal places:** | **Automatic** or 0 to 4 | all |
| **Starting angle:** | where the first slice begins (0 to 359 degrees) | pie, donut |
| **Hole size:** | size of the hole in percent | donut, progress as a ring |
| **Maximum:** | the value that corresponds to the full ring or bar (100 = percent) | progress |
| **Style:** | **Ring** or **Bar** | progress |
| **3D:** | Switch **3D view** on or off; **Depth** in percent (50% = columns as deep as wide, pie and donut one quarter of the radius thick) and **Tilt** in degrees (10 to 80: how steeply you look from above) | all except progress |
| **Body shape:** | **Cuboid**, **Cylinder**, **Cone** or **Pyramid**; stacked, cones and pyramids form a single solid per category with the tip at the sum | columns, bars in 3D |
| **Pull out:** | moves the slices outward by that many percent of the radius, **All slices** or just one (also flat) | pie, donut |

### Colors and Font

| Field | Effect |
|---|---|
| **Color scheme:** | **Brand colors (CI “…”)** if a CI package is linked, **Document colors**, **Default**, **Blues**, **Warm**, **Greens**, **Grayscale** or **Custom colors**. The "Default" scheme is chosen so that neighboring colors remain distinguishable even with color vision deficiency. |
| **Per series:** or **Per category:** | one color button per series, for pie and donut per category; a color of your own sets the color scheme to **Custom colors** |
| **Text:** | color of the labels |
| **Background:** | turn **Area behind the chart** on or off and choose its color |
| **Font size:** | size of the labels in points |
| **Column corners:** | rounded corners in mm (columns, bars) |
| **Line weight:** | weight of the line in mm (line, area) |
