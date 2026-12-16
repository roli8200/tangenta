# Tools

This chapter describes all tools in the **Toolbox** on the left edge of the window: what they do, how you operate them with the mouse and modifier keys, and which settings the property bar offers for them.

[Video: TANGENTA basics for beginners – all important tools in one course](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## The toolbox

<!-- Image: toolbox with an open flyout -->

- A button with a small triangle is a **flyout**: click the triangle or hold down the mouse button to see the other tools in the group. The button then shows the most recently chosen tool.
- Most tools have a shortcut (see table). You can assign more shortcuts under **Tools > Options …** in the commands of the "Toolbox" group.
- On the drawing area, `Space` switches between **Pick** and the most recently used drawing tool (Rectangle, Ellipse, Polygon, Star, Complex Star, Spiral, Graph Paper, Freehand, 2-Point Line, Bézier, Artistic Media).
- The **property bar** at the top adapts to the active tool and the selection. Most settings apply to new objects and, if something is selected, also to the selection.
- At the very bottom of the toolbox, the **Image Search** button opens the search for free photos and icons (see [Image Search](10-bildersuche.md)). It is not a tool.

| Tool | Key |
|---|---|
| Pick | `Space` (toggle) |
| Shape | `F10` |
| Eraser | `X` |
| Zoom / Pan | `Z` / `H` |
| Freehand | `F5` |
| Artistic Media | `I` |
| Smart Drawing | `Shift+S` |
| Rectangle / Ellipse | `F6` / `F7` |
| Polygon / Graph Paper / Spiral | `Y` / `D` / `A` |
| Text | `F8` |
| Interactive Fill / Mesh Fill | `G` / `M` |

## Pick {#tool-pick}

Use the **Pick** tool to select, move, scale, rotate, and skew objects.

- **Click** an object to select it; `Shift`+click adds it to or removes it from the selection.
- `Ctrl`+click selects a single object inside a group without ungrouping it (not with the "Windows standard" key assignment, where `Ctrl` duplicates while dragging).
- **Dragging in an empty area** draws a selection marquee. Only objects that lie completely inside the marquee are selected. With `Shift`, they are added to the existing selection.
- **Dragging an object** moves the selection. While you drag, the original stays in place and the new position appears as a blue outline.
- **Corner handles** scale proportionally, **side handles** in one direction only.
- A **second click** on the selection switches to rotate and skew mode: corner handles rotate around the center of rotation ⊙ (movable), side handles skew.
- `Esc` clears the selection. Double-clicking text opens it with the Text tool.

| Modifier | Effect |
|---|---|
| `Ctrl` while moving | only horizontally or vertically |
| `Shift` while scaling | from the center |
| `Ctrl` while scaling | in 100 % steps (dragged across the opposite side: mirror) |
| `Ctrl` while rotating | in 15° steps |
| right-click while dragging | the original stays, a copy is created when you release |
| `Space` while dragging | stamps a copy immediately and keeps dragging |

Click an object with the **right mouse button** to open the context menu. If you instead drag with the right mouse button held down, a menu appears when you release: **Move Here**, **Copy Here**, **Copy Fill Here**, **Copy Outline Here**, **Copy All Properties Here**, **SuperClip Inside**, or **Cancel**.

With nothing selected, the property bar shows the page (paper size, orientation, units, nudge and duplicate distance); with a selection, it shows position, size, scale, rotation angle, mirror, and the fields of the object type. Everything else about selecting and transforming is in the chapter [Objects](04-objekte.md).

> **Tip:** Under **Tools > Options …**, page **Workspace > Toolbox > Pick Tool**, you can change the behavior of `Ctrl` and `Shift`: "Classic" (`Ctrl` = constrain, `Shift` = from the center) or "Windows standard" (`Ctrl` = duplicate original, `Shift` = constrain, `Alt` = from the center). There you also find the cross hair cursor and "Treat all objects as filled".

[Video: The Pick tool – scale, mirror, rotate, skew, duplicate](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Shape and shaping tools {#tool-shape}

### Shape

The **Shape** tool (`F10`) edits the nodes of a curve. Select a curve and switch to Shape, or click an object directly with Shape.

<!-- Image: Shape tool with nodes and control points -->

- Click and drag a node to move it; `Shift` adds to the selection, a marquee in an empty area selects several nodes. `Ctrl` constrains to horizontal/vertical.
- Selected nodes show their control points; drag them to shape the curve.
- Dragging a segment bends it; a straight segment becomes a curve. This also works for the outline of an image: double-click the edge to add a node, drag the edge to crop the image along a wave or an arc.
- Double-clicking the line adds a node, double-clicking a node deletes it. `Del` deletes the selected nodes.
- Right-clicking a node opens the node menu.
- **Edit > Select All > Nodes** (`Ctrl+Shift+Alt+A`) selects all nodes of the curve.

The property bar shows the node commands: **Add Node**, **Delete Node**, **Convert to Line**, **Convert to Curve**, **Cusp Node**, **Smooth Node**, **Symmetrical Node**, **Close/Open Curve**, **Reverse Direction**, plus **Stretch and Scale Nodes**, **Rotate or Skew Nodes**, **Mirror Nodes Horizontally**, and **Mirror Nodes Vertically**, as well as the display "… of … nodes selected".

Shape edits basic shapes directly, without converting them to curves:

- **Rectangle:** dragging a corner node rounds the corners (all of them, or only one if "Equal corners" is off).
- **Ellipse:** dragging the node inward creates a pie, dragging it outward an arc (`Ctrl`: 15° steps).
- **Polygon and star:** dragging one node moves all corresponding nodes with it.

For an image, Shape edits the frame of the image; this crops the image. Details are in the chapter [Objects](04-objekte.md), section "Editing nodes with Shape".

[Video: Ornamental border from a square – rotating nodes with the Shape tool](https://www.youtube.com/watch?v=pE20JQipODE)

### Smear, Twirl, Attract, Repel, Smudge, Roughen

These tools in the Shape flyout deform the selected objects with a round nib as long as you drag or hold down the mouse button. Without a selection, they act on the object under the mouse. Basic shapes and text become curves in the process.

| Tool | Effect |
|---|---|
| Smear | the outline follows the mouse movement, tapering off softly |
| Smudge | like Smear, but with a hard nib: pulls out bulges |
| Twirl | twists the outline under the nib as long as you hold the button |
| Attract | pulls the outline toward the center of the nib |
| Repel | pushes the outline away from the center of the nib |
| Roughen | makes the edge under the nib jagged |

In the property bar, set **Nib size (radius)** in mm and **Strength** in %. Each stroke is one undo step.

## Free Transform {#tool-transform}

**Free Transform** is also in the Shape flyout. Select the objects first. A click sets the center of rotation, dragging transforms the selection around this point. Choose the mode in the property bar:

- **Free Rotate**
- **Free Mirror** – across the line through the center of rotation in the drag direction
- **Free Scale**
- **Free Skew**

## Crop, Knife, Eraser {#tool-crop}

### Crop

1. Select the objects you want to crop (without a selection, it applies to everything on the page).
2. Drag a rectangle with **Crop**. Move it or change it with the handles; the area outside is darkened.
3. Double-click inside the rectangle or press `Enter`. Everything that lies completely outside disappears.

`Esc` removes the rectangle. The property bar shows the position and size of the crop marquee and the button **Clear Crop Marquee**.

### Knife

**Knife** splits objects along a line: click, click cuts straight, dragging cuts freely. Every object the line crosses (with a selection, only the selected ones) falls into two parts. Under **Tools > Options …**, page **Knife**, you set whether the parts are kept with **Leave as one object** and whether the tool should **Automatically close object**.

### Eraser

**Eraser** (`X`) removes everything under the nib along the mouse path from the selected objects (without a selection, from all objects it touches). Areas remain one object. In the property bar: **Eraser thickness**, **Round Nib**, **Square Nib**. The options (page **Eraser Tool**) also offer **Automatically reduce nodes of resulting objects**.

### Delete Virtual Segment

Clicking a line segment deletes it up to the nearest intersections with other objects or with itself. A dragged marquee deletes all segments that lie completely inside it. The tool works on lines and areas made of nodes, not on groups, images, or text.

[Video: Pinwheel logo from a circle and pills – Delete Virtual Segment and Smart Fill](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom and Pan {#tool-zoom}

- **Zoom** (`Z`): a click zooms in, `Shift`+click or right-click zooms out, a dragged rectangle zooms to that area.
- **Pan** (`H`): dragging moves the view.

Regardless of the tool, the mouse wheel zooms and the middle mouse button pans the view. Under **Tools > Options …**, page **Zoom/Pan**, you set whether the right mouse button zooms out or shows a context menu (**Zoom In**, **Zoom Out**, **Zoom to Page**, **Zoom 100%**). For more about the view, see the chapter [User Interface](02-oberflaeche.md).

## Drawing curves {#tool-curve}

The flyout with **Freehand** contains all tools for lines and curves. You edit finished curves with [Shape](#tool-shape).

### Freehand

**Freehand** (`F5`):

- Click, click draws a straight line from the first to the second point.
- Dragging draws a free line following the mouse.
- A double-click at the end of a line immediately starts the next segment.
- A click on one end of the selected curve continues it; if the continuation ends on the other end, the curve closes.
- `Ctrl` snaps the direction in 15° steps, `Esc` cancels.

Set smoothing and thresholds under **Tools > Options …**, page **Freehand/Bézier**: **Freehand smoothing**, **Corner threshold**, **Straight line threshold**, **Auto-join**.

[Video: Smooth freehand lines with one setting – Freehand smoothing](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### 2-Point Line

Dragging draws a straight line segment. `Ctrl` snaps in 15° steps. As with Freehand, a click on one end of the selected curve continues it.

### LiveSketch {#tool-livesketch}

Draw as with a pencil, in several strokes. A stroke drawn within about four seconds close to the last line improves it: drawing over it averages the line between the old and the new stroke, and drawing on from one end extends it. After a pause, or far away from the last line, a new curve begins. Every improvement is its own undo step.

### Bézier

**Bézier** places nodes one by one:

- A click places a cusp node; the segment to it is straight.
- Click and drag places a symmetrical node; the segment becomes a curve.
- A click on the first node closes the curve.
- Double-click, `Enter`, or switching tools finishes the curve, `Esc` discards it. `Space` finishes the curve and switches to Pick.
- If the first click starts on one end of the selected curve, the curve is continued.

[Video: Logo design: lotus drop with the Bézier tool and fountain fills](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Pen

**Pen** works like Bézier, but shows the line being created while you draw, in the color and width of the default outline.

### Smart Drawing

**Smart Drawing** (`Shift+S`) recognizes shapes: draw freely. After a short delay, the stroke becomes a recognized basic shape (line, rectangle, ellipse, triangle, quadrilateral) or a smoothed curve. As long as the delay is running, you can keep drawing. Set the delay under **Tools > Options …**, page **Shape Recognition**.

### B-Spline

Clicks place control points; the curve runs smoothly past them. Double-click or `Enter` finishes, a click on the first point closes, `Esc` discards.

[Video: Designing a travel flyer – ribbon from B-splines, Smart Fill, photo in SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polyline

Clicks place straight segments, dragging draws freely in between. Double-click or `Enter` finishes, a click on the start closes, `Esc` discards.

### 3-Point Curve

1. Drag a line from the start to the end of the curve (`Ctrl`: 15° steps).
2. Move the mouse to set the curvature, and click.

## Artistic Media {#tool-artistic}

**Artistic Media** (`I`, in the Freehand flyout) draws a smoothed stroke with variable width. The curve remains editable with Shape, and the stroke follows it. The settings apply to new strokes and to selected media strokes.

<!-- Image: Artistic Media property bar with brush selection -->

Choose the type in the property bar:

| Type | Effect |
|---|---|
| Preset | stroke with a width profile; shape under **Stroke shape** |
| Brush | an artwork is stretched along the path (**Brushstroke**, **Repeat the artwork instead of stretching it**) |
| Sprayer | objects are sprayed along the path (**Spray list**, **Size variation**, **Spacing of the dabs**, **Objects per dab**, **Rotate randomly (otherwise along the path)**, **Offset across the path**, **Order of the objects**) |
| Calligraphic | fixed nib with **Nib angle** |
| Pressure | width according to the pressure of the graphics pen; with the mouse, you change the width while drawing with the up/down arrow keys |

All types have **Freehand smoothing** and **Stroke width** (for the sprayer, **Object size**).

`Ctrl+K` (**Break Apart**) splits a brush or spray stroke into the colored parts and the path.

### Artistic Media docker {#docker-artistic}

**Window > Dockers > Artistic Media** shows the stroke library with thumbnails.

| Part | Effect |
|---|---|
| List at the top | **Recently used**, **Presets**, **Brushes**, **Spray lists** or **Custom strokes** |
| List | a click applies the stroke to the selected objects; the status bar names it |
| **Apply** | like a click on the highlighted stroke |
| **Delete** | deletes a custom stroke from the library |
| **Save selected objects as:** | **Brushstroke** (the objects are stretched along the path) or **Spray list** (the objects are sprayed along the path), with **Name** and **Save**; the objects need a fill or outline for this |

Custom strokes then appear under **Custom strokes** and in the property bar of the tool.

## Rectangle {#tool-rectangle}

- **Rectangle** (`F6`): Drag the rectangle. `Ctrl` creates a square, `Shift` draws from the center. Start and end points snap. Afterwards, the Pick tool is active again and the new rectangle is selected.
- **3-Point Rectangle**: First drag a base side (`Ctrl`: 15° steps), then set the height with the mouse and click. This also lets you create rotated rectangles.

For a selected rectangle, the property bar shows **Corner Type** (Round Corner, Scalloped Corner, or Chamfered Corner), the four corner radii, and **Equal corners**. Set defaults for new rectangles under **Tools > Options …**, page **Rectangle Tool** (corner type, rectangle corners, scale corners).

## Ellipse {#tool-ellipse}

- **Ellipse** (`F7`): Drag as with the rectangle; `Ctrl` creates a circle, `Shift` draws from the center.
- **3-Point Ellipse**: First drag an axis through the center, then set half of the other axis and click.

With nothing selected, set the type of new ellipses in the property bar: **Ellipse**, **Pie**, or **Arc**, plus **Start angle**, **End angle**, and **Change direction (clockwise)**. The same fields appear for a selected ellipse.

## Polygon, Star, Spiral, Graph Paper {#tool-polygon}

You drag all tools in this flyout like a rectangle (`Ctrl` = equal width and height, `Shift` = from the center). As with Rectangle and Ellipse, the Pick tool is active again afterwards; `Space` takes you back to the drawing tool. Without a selection, the settings in the property bar apply to new objects.

| Tool | What is created | Property bar |
|---|---|---|
| Polygon (`Y`) | regular polygon | Points or sides of the polygon |
| Star | alternating points and indentations | Points of the star, Sharpness of the points |
| Complex Star | star polygon: each corner is connected to a more distant one | Points of the star, Sharpness of the points |
| Graph Paper (`D`) | group of cells (rectangles) | Columns, Rows |
| Spiral (`A`) | spiral that fills the dragged rectangle | Spiral revolutions, Symmetrical Spiral, Logarithmic Spiral, Spiral expansion (logarithmic) |

Polygons and stars remain polygons even after scaling. With [Shape](#tool-shape), you can pull a star or a polygon with curved sides out of a polygon.

## Perfect Shapes {#tool-shapes}

Five tools create ready-made shapes that you can adjust afterwards:

| Tool | Shapes |
|---|---|
| Basic Shapes | Parallelogram, Trapezoid, Triangle, Right Triangle, Diamond, Hexagon, Octagon, Cross, Ring, Cylinder, Cube, Heart, Lightning Bolt, Frame |
| Arrow Shapes | arrows to the right, left, up, down, double arrows, quad arrow |
| Flowchart Shapes | Process, Alternate Process, Decision, Data, Predefined Process, Document, Terminator, Preparation, Manual Input, Connector, Database, Off-Page Connector |
| Banner and Star Shapes | Ribbon, Wave Ribbon, stars with 5 and 8 points, Explosion, Seal |
| Callout Shapes | Rectangular, Rounded, and Oval Callout, Thought Bubble |

1. Choose the tool and the shape in the property bar.
2. Drag the shape.
3. Drag the red handle to change it (indent, thickness, callout tip, etc.).

If you choose a different shape from the list while a shape is selected, the shape is replaced.

## Text {#tool-text}

The **Text** tool (`F8`):

- **Click** places artistic text; the baseline of the first line is at the click point.
- **Drag** draws a frame for paragraph text.
- **Click in existing text** edits it at that position.

`Esc`, a click outside, or switching tools ends editing; only then is an undo step created. The property bar shows font, font size, bold, italic, underline, and alignment. Everything else, including linking frames, is in the chapter [Text](06-text.md).

## Table {#tool-table}

- Drag a table with **Table**. Rows and columns come from **Tools > Options …**, page **Table Tool**.
- A click in a cell starts editing; type the text. With the Pick tool, a double-click in the cell is enough. The text cursor is placed at the end of the content, and what you type is added to it.
- `Ctrl+A` selects the entire content of the cell; the next input replaces it, `Backspace` or `Del` empties the cell, and an arrow key removes the selection.
- Depending on the option, `Tab` jumps to the next cell or inserts a tab character; `Shift+Tab` jumps back. The arrow keys switch cells if the cell is empty.
- `Shift`+click or dragging across cells selects a range.
- A palette color (left-click) colors the background of the current cell.
- `Esc` or a click outside ends editing.
- **Table Style** in the property bar designs the whole table from one accent color: style (Lines, Banded, Rounded, Frame, Grid, Header Line Only, Plain), title, header and total row, first column and **Accent Color …**. New rows take on the style; your own cell colors take precedence (see [Tables in "Simple"](21-einfach.md#simple-elemente-tables)).

### Paste from Excel or Calc {#table-paste}

Copy cells in Excel or LibreOffice Calc and paste them into TANGENTA with `Ctrl+V`:

- **Nothing selected:** TANGENTA recognizes the cells as a table (not as an image) and opens **Import Table**; there you choose the visible area.
- **A table selected:** only the values are replaced, starting at the first cell. Font, colors, borders, and column widths stay; missing rows or columns are added in the format of the last one. This way you bring a nicely designed table up to date with new numbers.
- **Table being edited:** the values start at the current cell; afterwards, the pasted range is selected.
- A single cell without a selected table becomes text. **Edit > Paste Special …** also offers **Table (Excel, Calc)** or **Image** to choose from.

### Create New Table {#dlg-new-table}

**Table > Create New Table …** creates a table in the middle of the current page without dragging it out.

| Field | Effect | Default |
|---|---|---|
| **Rows:** | number of rows (1 to 200) | as under **Tools > Options … > Workspace > Toolbox > Table Tool** |
| **Columns:** | number of columns (1 to 200) | likewise |
| **Height:** | height of the whole table in mm; the rows share it equally | 60 mm |
| **Width:** | width of the whole table in mm; the columns share it equally | 120 mm |

The fields can calculate (`297/2`). **OK** creates the table as one undo step.

### Import table {#dlg-table-import}

The **Import table** dialog appears when you paste cells from Excel or Calc (`Ctrl+V`, nothing selected), choose a spreadsheet file with **Table > Import table (CSV, Excel, Calc) …** or open one with **File > Import …**. At the top it says what is inserted ("Insert … as a table.").

| Field | Effect |
|---|---|
| **Worksheet:** | only for files with several sheets: which sheet |
| **Import: a copy of the data, independent of the file** | (default) the values are copied into the document once |
| **Link: when the file changes, TANGENTA applies the changes automatically** | the table stays connected to the file. This choice is only available when importing a file, not from the clipboard |
| **Visible area** | which part of the table is visible on the page, see [Set visible area](#dlg-table-window) |

**Insert** creates the table.

### Set visible area {#dlg-table-window}

A large table does not have to fit on the page in full: the visible area determines which rows and columns are shown. You set it when importing (**Visible area** section) or later for a selected table with **Table > Visible area > Set visible area …** (also in the table's context menu). Both show the same:

- **Preview** as in a spreadsheet, with column letters and row numbers. Drag with the mouse over the range that should be visible. The range is a frame with handles: dragging corners and edges changes it, dragging inside moves it, dragging outside selects a new range. Clicking column letters or row numbers selects whole columns or rows.
- **Visible from** … **to** …: the same range as cell addresses, for example `A1` to `P34`.
- **Show all**: the whole table.
- **Fixed header rows:** and **Fixed columns on the left:** stay in place when scrolling (highlighted in blue in the preview), for example the heading row.
- Below, a summary, such as "Visible: Rows 1–20 of 300, plus header row 1; all 6 columns." If not everything is visible, scroll on the page with the mouse wheel, `Shift`+mouse wheel or the table's scroll bars.

**Apply** (or **Insert** when importing) sets the visible area.

In the **Table** menu, you find **Create New Table …**, **Convert Text to Table …**, inserting, selecting, and deleting rows and columns, **Distribute Rows Evenly**, **Distribute Columns Evenly**, and **Merge Cells** (`Ctrl+M`).

## Dimension {#tool-dimension}

Three tools in the flyout: **Parallel Dimension**, **Horizontal or Vertical Dimension**, and **Angular Dimension**.

1. Click the first and the second point (for the angular dimension, the vertex and the two legs). The points snap.
2. Set the position of the dimension line with the mouse and click. For the horizontal or vertical dimension, the direction you drag decides between horizontal and vertical.

`Esc` cancels. Set the style, precision, units, prefix, and suffix of the dimension text under **Tools > Options …**, pages **Dimension** and **Angular Dimension**. The font matches the default for artistic text.

## Connector {#tool-connector}

**Straight-Line Connector**, **Right-Angle Connector**, and **Rounded Right-Angle Connector** connect two objects, for example in flowcharts.

- Drag from the first to the second object. The ends snap to corners, side midpoints, and the center. Outside of objects, an end remains free.
- If you move the objects later, the connector follows.
- **Arrange > Break Connector** (also in the context menu) detaches the connector from the objects.

Under **Tools > Options …**, page **Connector Tool**, turn on **Use geometric anchor points as snap points** (then the ends also snap to nodes) and set the **Line distance from objects**.

## Eyedroppers {#tool-eyedropper}

### Color Eyedropper

1. Click a point in the drawing. The color is picked up as it is drawn (including background and transparency).
2. Then click inside an object to set its fill, or on its edge (or with `Shift`) to set the outline color.
3. `Ctrl`+click or `Esc` picks up a new color.

In the property bar: **Pick from Desktop** (pick up a color anywhere on the screen) and **Add to Palette**.

### Attributes Eyedropper

A click on an object picks up its attributes; after that, each click applies them to the clicked object (`Ctrl` = pick up again, `Esc`). In the property bar, choose what is applied: **Properties (fill, outline, text)**, **Transformations (size, rotation)**, **Effects (transparency, blur)**.

## Outline and Fill {#tool-outline}

The two buttons **Outline** and **Fill** are not tools, but flyouts with commands for the selection. The same commands are under **Arrange > Outline** and **Arrange > Fill**.

| Outline | Fill |
|---|---|
| Outline Pen … (`F12`) | Uniform Fill … (`Shift+F11`) |
| Outline Color … (`Shift+F12`) | Fountain Fill … (`F11`) |
| No Outline | Pattern Fill … |
| Hairline, 0.25 mm, 0.5 mm, 1 mm, 2 mm | Texture Fill … |
| | No Fill |

It is often easier with the color palette: left-click sets the fill, right-click the outline. More in the chapter [Fill and Outline](05-fuellung-kontur.md).

## Interactive Fill {#tool-fill}

**Interactive Fill** (`G`) is in the last flyout of the toolbox and creates fountain fills directly on the object.

<!-- Image: Interactive Fill with gradient line and node window -->

- Drag across an object: a fountain fill from the start point to the end point is created. You can move the end points afterwards. `Ctrl` snaps the angle in 15° steps.
- Click a node: a small window with color, eyedropper, transparency, and position appears next to the node. A click on a palette color colors the selected node.
- Double-clicking the gradient line adds a node, right-clicking an intermediate node removes it.
- Drag a palette color onto a node or onto the line to color it or to add a node.

In the property bar: **Fill type** (No Fill, Uniform, Linear, Radial, Conical), **Start color**, **End color**, **Gradient angle**, **Edge pad**, and **Edit Fountain Fill … (F11)**.

## Mesh Fill {#tool-mesh}

**Mesh Fill** (`M`) colors an object using a grid of nodes.

1. Select an object and click inside it with the tool. A mesh is created with the columns and rows from the options (page **Mesh Fill**).
2. Click nodes (`Shift` adds, a marquee selects several) and drag them.
3. Click a palette color: it colors the selected nodes (without a selection, all of them).

`Ctrl+A` selects all nodes, `Del` deletes the mesh, `Esc` clears the node selection. In the property bar: **Number of mesh columns**, **Number of mesh rows** (the colors are kept), and **Clear Mesh Fill**.

## Smart Fill {#tool-smartfill}

**Smart Fill** turns an enclosed area into a separate object. Click inside an area enclosed by any lines: closed shapes, open lines and curves, even in groups. TANGENTA creates a new closed curve object in exactly this shape, on top. The originals remain.

In the property bar:

- **Fill:** Default, Specify (with fill color), or None.
- **Outline:** Default, Specify (with outline width and outline color), or None.
- **Gap:** gaps up to this width count as closed.
- **Inside outlines** (button): the new area ends at the visible inner edge of thick lines instead of their centre line – useful for logos made of bold strokes.

[Video: Letter T as a folded ribbon – Smart Fill and fountain fill](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Four-color ring monogram: Smart Fill with open guide lines](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Interactive effect tools {#tool-effects}

The effect tools are in the same flyout as Interactive Fill. They act on the object where you start dragging. The chapter [Effects](07-effekte.md) describes the effects themselves.

### Blend

Drag from one object to another. Intermediate steps are created in between that evenly blend shape, fill, and outline. If you change the start or end, the steps follow. In the property bar: **Blend Steps**, **Blend Direction (Rotation)**, **New path: attach the blend to a path**, **Reverse order (end at the bottom)**; for a blend on a path also **Detach from path**, **Blend along full path**, and **Rotate all objects (along the path direction)**.

[Video: Coil spring from two circles: blend along a path](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Contour

Drag from the edge of the object outward or inward. In the property bar: **To Center**, **Inside Contour**, **Outside Contour**, **Contour steps**, **Contour offset**, **Contour fill color**, **Contour outline color**, and **Clear Contour**.

### Distort

Drag away from the object; the length of the drag determines the strength. Choose the type in the property bar:

- **Push and Pull** – dragged outward, the outline bulges outward; dragged inward, it bulges inward.
- **Zipper** – with **Zipper frequency** and the options **Random**, **Smooth** (waves instead of zigzags), and **Local** (the amplitude decreases from the center outward).
- **Twister**

[Video: Grooved 3D lettering from lines – Perspective, Distort, Blend](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Drop Shadow

Drag away from the object: a flat shadow with this offset is created. If you start at the bottom or top edge, a perspective shadow is created. Existing shadows show a start and an end handle; you can move the end handle. In the property bar: **Presets** (for example Flat Bottom Right, Glow (Center), Perspective Top, Inner Edge, Inner Glow), **Shadow Type** (Drop Shadow or Inner Shadow), angle, stretch, fade, offset, **Shadow opacity**, **Shadow feathering**, **Shadow color**, **Shadow merge mode**, and **Clear Shadow**.

### Block Shadow

Drag from the object in one direction: a solid, flat shadow is created. You can move the end handle to change direction and depth. In the property bar: **Block shadow depth**, **Block shadow direction**, **Block shadow color**, **Expand block shadow**, **Simplify: omit the part under the object**, **Remove holes**, **Include the object's outline**, **Break Apart Block Shadow (Ctrl+K)**, and **Clear Block Shadow**.

### Envelope

Eight handles (corners and side midpoints) deform the envelope of the object. The object itself is preserved; text remains text. In the property bar: **Presets** (Arc Up, Bulge, Flag, Perspective, Circle, Heart, Wave …), the modes **Straight Line Mode**, **Single Arc Mode**, **Double Arc Mode**, **Unconstrained Mode**, the **Mapping mode** (Free, Horizontal, Original, Putty, Vertical), as well as **Add New Envelope**, **Create Envelope from Object**, and **Clear Envelope**.

[Video: Bending text into shape: envelope from object, gold gradient, and double outline](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Extrude

Drag from the object toward the vanishing point. For an existing extrusion, move the vanishing point (cross). In the property bar: **Extrusion type** (Small Back (Vanishing Point) or Parallel Back), **Extrusion depth**, **Extrusion color**, **Lighting (shading of the sides)**, **Rotate Extrusion** (drag the sphere, with `Shift` around the viewing axis, or enter the angles X, Y, Z), **Reset Rotation**, and **Clear Extrusion**.

### Transparency and Blur

**Transparency** and **Blur** work the same way: drag across an object to create a linear gradient (opaque to transparent or sharp to blurred). You can move the end points afterwards; `Ctrl` snaps the angle in 15° steps. A click on an end point of the transparency shows a window with its value.

In the property bar, choose the type (None, Uniform, Linear, Radial, Conical, and for transparency also Pattern), the values **Start** and **End**, and for transparency the **Merge mode**.

> **Tip:** **Effects > Add Perspective** starts another interactive tool: four corner handles distort the object in perspective. The object is converted to curves for this; `Esc` finishes.
