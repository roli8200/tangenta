# Fill and Outline

Every object has a fill (the area) and an outline (the border line). This chapter shows how to choose colors, create fountain fills, patterns, and mesh fills, and set outlines with width, line style, corners, and arrowheads.

## Overview

You can reach fill and outline in several ways:

- **Color palette** on the right edge of the window: left-click fills, right-click colors the outline.
- **Arrange > Fill** and **Arrange > Outline** with all fill types and outline commands. The same commands are in the **Fill** and **Outline** flyouts of the toolbox.
- **Property bar**: outline width, line style, and arrowheads of the selected object.
- **Object Properties docker** (`Alt+Enter`): fill, outline, transparency, and merge mode at a glance.

| Command | Shortcut |
|---|---|
| Uniform Fill … | `Shift+F11` |
| Fountain Fill … | `F11` |
| Outline Pen … | `F12` |
| Outline Color … | `Shift+F12` |
| Interactive Fill (tool) | `G` |
| Mesh Fill (tool) | `M` |
| Object Properties | `Alt+Enter` |

> **Tip:** If nothing is selected when you choose a color, it becomes the default for the objects you draw afterwards.

## Color palette

The color palette shows the standard colors as color swatches. The **None** swatch (crossed out) removes the fill or outline.

- **Left-click** a color swatch: fill of the selected objects.
- **Right-click** a color swatch: outline color of the selected objects.
- **Drag a color**: If you drag a color swatch with the left mouse button onto an object, that object gets the color as its fill – even if it is not selected. With the **Interactive Fill** tool, a dragged color colors a fountain fill node or adds a new node on the gradient line.
- The button at the top of the palette (**Expand color palette**) shows all colors in columns side by side.
- If not all colors fit in the bar, scroll with the arrows or the mouse wheel.
- When you move the mouse over a color swatch, the tooltip shows the name, RGB values, and hex value of the color.

You add your own colors with the **Color Eyedropper** (see "Picking up colors with the eyedropper" below).

<!-- Image: color palette, expanded on the right, with a tooltip over a color swatch -->

## Document palette

The **document palette** is the colour bar at the bottom above the status bar (**Window > Document palette**). It belongs to the document and is saved with it.

- At the front are **+** (new colour) and the **none** field, followed by your **own colours**. After a thin line, all other colours used in the document appear automatically (fills, gradient colours, outlines, text colours).
- **Left-click** colours the fill of the selection, **right-click** the outline. A swatch can be dragged onto the drawing area just like in the colour palette.
- **New colour**: click **+** to open the colour dialog.
- **Take colours from the colour palette**: drag a swatch from the colour palette on the right (or from the colour dialog) into the document palette.
- **Menu**: right-click an empty spot, or hold the right mouse button on a swatch. It offers **New colour …**, **Add colours of the selection**, for own colours **Edit colour …** and **Remove from palette**, and for used colours **Keep colour in palette**.

Changes to the document palette can be undone.

## Choosing a color {#dlg-color}

The color dialog appears wherever you set a single color: with **Arrange > Fill > Uniform Fill …** (`Shift+F11`), **Arrange > Outline > Outline Color …** (`Shift+F12`), and with every color field in other dialogs.

The dialog has two tabs:

- **Models**: Under **Model:**, choose between RGB and HSB. In the large field, you set saturation and brightness; in the vertical strip next to it, the hue.
- **Palettes**: the **Default RGB Palette** as a grid. With the **Tint:** slider, you lighten the chosen color (100 = full color).

On the right side of the dialog:

- **Eyedropper** (icon at the top left): Click it and then anywhere on the screen to pick up a color – even outside TANGENTA.
- **Preview**: the previous color at the top, the new color at the bottom.
- **Hex**: the color value as a hex number, for example `1F5FAE`. You can type it directly.
- Three number fields with the values of the chosen model (R, G, B or H, S, B).
- **Name:** Choose a named color from the standard palette.

Confirm with **OK**.

## Uniform fill

A uniform fill is a single color.

1. Select the object.
2. Click a color in the palette – or choose **Arrange > Fill > Uniform Fill …** (`Shift+F11`) and set the color in the [color dialog](#dlg-color).

**Arrange > Fill > No Fill** makes the inside of the object transparent; only the outline remains visible.

## Fountain fill {#dlg-gradient}

A fountain fill changes from one color to another, through any number of intermediate colors. Open the dialog with **Arrange > Fill > Fountain Fill …** (`F11`). If the object does not have a fountain fill yet, the dialog starts with a linear fill from the previous fill color to white.

Settings in the **Fountain Fill** dialog:

| Field | Effect |
|---|---|
| **Type:** | **Linear** (straight), **Radial** (circular from the center), or **Conical** (around the center point) |
| **Center Offset** – **Horizontal:** / **Vertical:** | moves the center of radial and conical fills, in percent of the object size |
| **Angle:** | direction of the fill in degrees |
| **Edge pad:** | portion at the start and end that shows the end color unchanged (0 to 49 %) |

Under **Color Blend**, choose:

- **Two Color**: **From:** and **To:** set the start and end color; the **Midpoint:** slider moves the point where both colors are mixed half and half.
- **Custom**: On the color bar, you add as many color stops as you like. A click selects a color stop, dragging moves it, a double-click adds a new one, `Del` deletes the selected one. For the selected stop, set **Position:** (in %) and **Color:**.

The preview shows the fill in the proportions of the object.

![Fountain Fill dialog with a custom fill made of three color stops](img/dlg-gradient.png)

### Editing the fill directly in the object

With the **Interactive Fill** tool (`G`), you create fountain fills directly on the drawing area; see also [Tools](03-werkzeuge.md#tool-fill).

1. Select the object and press `G`.
2. Drag across the object: a linear fill from the previous fill color to white is created along the dragged line.
3. Drag the end points to change direction and length.

More actions:

- **Click a node**: a small window appears next to the node with the color, eyedropper, transparency of the node, and – for intermediate nodes – its position.
- **Double-click the gradient line**: adds a node there with the color at that point.
- **Right-click an intermediate node** or press `Del`: removes it.
- **Click a palette color** while a node is selected: colors the node.
- **Drag a palette color onto a node or the line**: colors the node or adds a new node in this color.
- With two colors, move the midpoint with the slider in the middle of the line.

In the property bar, you set **Fill type** (No Fill, Uniform, Linear, Radial, Conical), **Start color**, **End color**, **Gradient angle**, and **Edge pad**. **Fountain Fill …** opens the dialog.

[Video: Letter T as a folded ribbon – Smart Fill and fountain fill](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Video: Infographic with folded paper ribbons – fountain fills, highlight, and hue](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Video: Logo design: lotus drop with the Bézier tool and fountain fills](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Pattern and texture fill {#dlg-pattern}

**Arrange > Fill > Pattern Fill …** and **Arrange > Fill > Texture Fill …** open the **Pattern and Texture Fill** dialog. At the top, choose the type:

- **Two-Color**: a pattern from the list in two colors. **Foreground:** and **Background:** set the colors.
- **Bitmap**: an image is tiled. With **Load Image …**, choose your own image file (PNG, JPEG, BMP, GIF, TIFF).
- **Texture**: a generated structure from the list in two colors (**Color 1:**, **Color 2:**). **Randomize** creates a new variant of the same texture.

**Tile:** sets the size of a pattern tile in millimeters. The preview on the right shows the result.

<!-- Image: Pattern and Texture Fill dialog with a texture selected -->

## Mesh fill

A mesh fill places a grid of nodes over the object; each node has its own color, and the colors blend smoothly in between. This creates color transitions in several directions, for example for highlights or fabric.

1. Choose the **Mesh Fill** tool (`M`); see also [Tools](03-werkzeuge.md#tool-mesh).
2. Click inside the object. The mesh is created with the previous fill color.
3. Click a node and then a color in the palette.

More actions:

- **Drag nodes**: moves the selected nodes.
- `Shift`+click: add nodes to or remove them from the selection.
- Drag inside the object next to the nodes: selection marquee over several nodes.
- In the property bar, set the **Number of mesh columns** and the **Number of mesh rows**. **Clear Mesh** turns it back into a uniform fill.

The default for new meshes is under **Tools > Options … > Workspace > Toolbox > Mesh Fill**.

<!-- Image: ellipse with mesh fill, mesh with selected nodes -->

## Outline

The outline is the line that borders an object or that forms an open line.

The quick way:

- **Right-click** a palette color: outline color.
- **Arrange > Outline**: **Hairline**, **0.25 mm**, **0.5 mm**, **1 mm**, **2 mm** set the width directly; **No Outline** removes it.
- **Property bar**: the **Outline Width** field and the **Line Style** list. For lines with open ends, **Arrowhead at start** and **Arrowhead at end** are added.

If you want to keep editing the outline as a separate, fillable object, choose **Arrange > Convert Outline to Object** (`Ctrl+Shift+Q`).

### Outline Pen {#dlg-outline-pen}

You find all outline settings in the **Outline Pen** dialog: **Arrange > Outline > Outline Pen …** (`F12`).

| Setting | Effect |
|---|---|
| **Color:** | outline color; **No Outline** removes the outline |
| **Width:** | line width in mm |
| **Style:** | solid or dashed/dotted |
| **Corners** | **Miter**, **Round**, or **Bevel** |
| **Line Caps** | **Flat**, **Round**, or **Square** |
| **Outline Position** | **Centered** on the path, completely **Inside**, or completely **Outside** |
| **Arrowheads** – **Start:** / **End:** | arrowhead at the line ends, for example Open Arrow, Triangle, Barbed, Circle, Square, Diamond, Bar, Double Arrow, Dot |
| **Behind Fill** | the outline lies behind the fill; of wide outlines, only the outer half remains visible |
| **Scale with Object** | the outline width grows and shrinks when you scale the object |
| **Calligraphy** – **Stretch:** / **Angle:** | shapes the nib into an ellipse: below 100 %, the nib becomes flatter, and the angle rotates it. This makes the line thicker or thinner depending on its direction. **Default** resets to 100 % and 0° |
| **Variable width** | the width changes along the line: presets such as **Tapered at both ends**, **Tapered at the end**, **Bulging**, **Pinched** or **Brush stroke**. In the profile below, drag the points (width as a multiple of the outline width); double-click adds a point, right-click removes it |

The **Preview:** on the right shows an area and an open line with the current settings.

![Outline Pen dialog with arrowheads and calligraphy nib](img/dlg-outline-pen.png)

[Video: Bending text into shape: envelope from object, gold gradient, and double outline](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Object Properties {#docker-properties}

The **Object Properties** docker shows the most important properties of the selection and lets you change them directly. Open it with **Edit > Object Properties** (`Alt+Enter`) or **Window > Dockers > Object Properties**.

The top shows what is selected (one object with its type, or the number of objects). Below that:

| Field | Effect |
|---|---|
| **Name:** | custom name of the object; it appears in the Object Manager and in the status bar (only for a single object) |
| **Fill:** | shows the fill type or color; a click opens the color dialog for a uniform fill |
| **Outline:** | shows the outline color; a click opens the color dialog |
| **Outline width:** | width in mm |
| **Line style:** | **Solid** or one of the dash styles |
| **Transparency:** | uniform transparency in percent |
| **Merge mode:** | how the object is combined with what lies beneath it; see [Effects](07-effekte.md) |
| **Blur:** | Gaussian blur in mm |
| **Locked** | locks the object against selection and changes |
| **Link:** | web address, email address, phone number or `#seite-N` (a page of the document); invalid addresses stay outlined in red and change nothing. **…** opens the dialog for [inserting a link](04-objekte.md#dlg-link) |
| **Alt text:** | short description for screen readers; **…** opens the [Alt text](04-objekte.md#dlg-alt-text) dialog |

## Picking up colors with the eyedropper

The eyedroppers share a flyout in the toolbox; see also [Tools](03-werkzeuge.md#tool-eyedropper).

### Color Eyedropper

1. Choose the **Color Eyedropper**.
2. Click a point in the drawing. The color is picked up and shown as a color swatch next to the mouse pointer; the pointer becomes a paint bucket.
3. Click inside an object to fill it with the color. A click on the edge of the object (or with the `Shift` key held down) sets the outline color instead.

- `Ctrl`+click picks up a new color, `Esc` discards the picked-up color.
- **Pick from Desktop** in the property bar: pick up a color anywhere on the screen, even in another program.
- **Add to Palette**: the picked-up color appears as a custom color in the color palette.

### Attributes Eyedropper

The **Attributes Eyedropper** transfers entire properties from one object to others.

1. In the property bar, choose what is transferred: **Properties (fill, outline, text)**, **Transformations (size, rotation)**, and/or **Effects (transparency, blur)**.
2. Click the source object.
3. Click the objects that should receive the properties, one after the other.

`Ctrl`+click picks up a new source object, `Esc` finishes.

### Copying properties {#dlg-copy-properties}

**Edit > Copy Properties From …** transfers properties specifically to the selected objects: check **Outline pen (width, line style, arrows)**, **Outline color**, **Fill**, and/or **Text properties**, and then click the object the properties come from.
