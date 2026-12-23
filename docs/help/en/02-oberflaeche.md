# The User Interface

This chapter shows where everything is in the main window: menus, bars, toolbox, color palette, dockers, status bar, and rulers. It also covers zoom and view modes, multiple document windows, and exchange via the clipboard.

This chapter describes the "Advanced" perspective with all tools. The "Simple" perspective shows a sidebar with templates, elements, text and photos, a slim context bar and the page strip instead; it has its own chapter: [Working in Simple](21-einfach.md). You can switch at any time with the button at the top right next to the menus, which shows the current perspective, or under **Window > Perspective**; the document stays as it is.

## The main window at a glance

![main window with labeled areas (menu bar, standard toolbar, property bar, toolbox, drawing area with rulers, page tabs, dockers, color palette, status bar)](img/main-window.png)

| Area | Location | Purpose |
|---|---|---|
| Menu bar | top | all commands, sorted by topic |
| Standard toolbar | below the menu bar | New, Open, Save, clipboard, Undo, Zoom Level, Snap To, AI Assistant |
| Property bar | below that | fields for the selected object or tool |
| Toolbox | left | drawing and editing tools |
| Drawing area | center | the page with rulers, the page tabs at the bottom |
| Dockers | right | Object Manager, Object Properties, and other windows as tabs |
| Color palette | far right | fill and outline color with one click |
| Status bar | bottom | mouse position, information about the selection, fill, and outline |

To choose which bars are visible, use **Tools > Options > Workspace > Customization > Command Bars**: Menu bar, Status bar, Standard, Property bar, Toolbox, and Rulers.

[Video: TANGENTA basics for beginners – all important tools in one course](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Menu bar

| Menu | Contents |
|---|---|
| File | New, Open, Close, Save, Import, Export, Share as PDF, Print, Print Preview, Imposition, Exit |
| Edit | Undo, Repeat, clipboard, Symbol, Duplicate, Clone, Step and Repeat, Select All, Find and Replace, Object Properties |
| Insert | Image from File, Image from Search, Generate Image with AI, Layout, Place Page, Create New Table, Chart, QR Code, Barcode, Swiss QR-bill, Labels, Mockup |
| View | view modes, Multi-Page View, Full-Screen Preview, Zoom, Rulers, Guidelines, Grid, Snap To, Interface Size, Language |
| Layout | insert, duplicate, rename, delete, move, and browse pages, switch orientation |
| Arrange | Transformations, Align and Distribute, Order, Group, Convert to Curves, Combine, Shaping, Lock, Mirror, Fill, Outline |
| Effects | Blur, Transparency, Adjust, Correction, Blend, Contour, Envelope, Extrude, Lens, Perspective, SuperClip, and more |
| Bitmaps | Image Search, Optimize Image with AI, Increase Resolution with AI, Expand Image with AI, Cutout Assistant (also with AI), tracing, bitmap effects |
| Text | Fit Text to Path, Bullets, Drop Cap, Paragraph Text Frames, Spell Check |
| Table | insert, select, delete, and distribute tables, merge cells |
| Tools | Options, AI Assistant, Scripts |
| Window | arrange and switch document windows, Dockers, Perspective |
| Help | Help Contents, TANGENTA on the Web, Check for Updates, Send feedback, About TANGENTA |

Most menu commands show an icon and, if available, the shortcut. When you right-click objects, TANGENTA shows a context menu: Group, Convert to Curves, Break Apart, Undo, Cut, Copy, Delete, Lock Object, and Order.

## Standard toolbar

From left to right, the standard toolbar contains:

- **New**, **Open**, **Save**
- **Cut**, **Copy**, **Paste**
- **Undo** and **Redo**
- the field **Zoom Level**: "Zoom to Page" or a fixed level from 10 % to 1600 %; you can also type a number and confirm with `Enter`
- the button **Snap To** with the same switches as **View > Snap To** (Guidelines, Objects, Page, Grid, Dynamic Guides, Alignment Guides, Baseline grid)
- the button **AI Assistant** with the AI commands in one place: **Create Content with AI …** opens the AI docker; **Generate Image with AI …**, **Optimize Image with AI …**, **Expand Image with AI …** and **Increase Resolution with AI …** are the same commands as in the **Bitmaps** menu. Commands that cannot be used right now, for example without a selected image, are greyed out.

## Property bar

The property bar adapts: it always shows the fields that belong to the active tool and the selection.

- **Nothing selected**: Paper size, page width and height, portrait or landscape, "All pages" or "Current page", Units, nudge distance for the arrow keys, and duplicate distance.
- **Object selected**: position, size, scale, rotation angle, mirror, outline width, line style, and arrowheads, plus fields depending on the object type (for example corner radii for a rectangle or font for text).
- **Tool active**: the settings of the tool, such as the number of points for the polygon.

Number fields calculate: type `297/2` or `(210-20)*0.5`. A decimal comma also works. `Enter` or leaving the field applies the value. With a unit after the number (`10 pt`, `2 in`, `3 cm`), TANGENTA converts the value.

<!-- Image: property bar with nothing selected and with a rectangle selected -->

## Toolbox

The toolbox on the left edge contains the tools. A click selects a tool; many also have a shortcut, which is shown in the tooltip.

- **Flyouts**: Buttons with a small triangle group related tools. Click the triangle or hold down the mouse button to open the flyout. The button then shows the most recently chosen tool.
- **Outline** and **Fill**: These two buttons open a list of commands, for example Outline Pen, Outline Color, Hairline or Uniform Fill, Fountain Fill, Pattern Fill.
- **Image Search**: at the very bottom; opens the search for free photos and icons.
- `Space` on the drawing area switches between the Pick tool and the most recently used tool.

The groups from top to bottom:

| Group | Tools |
|---|---|
| Pick | Pick |
| Shape | Shape, Smear, Twirl, Attract, Repel, Smudge, Roughen, Free Transform |
| Crop | Crop, Knife, Eraser, Delete Virtual Segment |
| Zoom | Zoom, Pan |
| Curves | Freehand, 2-Point Line, Bézier, Artistic Media, Smart Drawing, Pen, B-Spline, Polyline, 3-Point Curve |
| Rectangle | Rectangle, 3-Point Rectangle |
| Ellipse | Ellipse, 3-Point Ellipse |
| Polygon | Polygon, Star, Complex Star, Graph Paper, Spiral |
| Perfect Shapes | Basic Shapes, Arrow Shapes, Flowchart Shapes, Banner and Star Shapes, Callout Shapes |
| Text, Table | Text, Table |
| Dimension | Parallel Dimension, Horizontal or Vertical Dimension, Angular Dimension |
| Connector | Straight-Line Connector, Right-Angle Connector, Rounded Right-Angle Connector |
| Eyedropper | Color Eyedropper, Attributes Eyedropper |
| Interactive tools | Interactive Fill, Mesh Fill, Smart Fill, Blend, Contour, Distort, Drop Shadow, Block Shadow, Envelope, Extrude, Transparency, Blur |

Each tool is described in the chapter [Tools](03-werkzeuge.md).

## Color palette

The color palette is a narrow bar on the right edge of the window, to the right of the dockers.

- **Left-click** a color swatch: fill color of the selection.
- **Right-click** a color swatch: outline color of the selection.
- **Drag** a color swatch onto an object: fills this object, even if it is not selected.
- The button at the top of the palette expands it so that you can see more colors at once.
- With the interactive fill, a click on the palette colors the selected fountain fill node.

For more about colors, see the chapter [Fill and Outline](05-fuellung-kontur.md).

## Dockers

Dockers are working windows that dock to the right of the drawing area. Multiple dockers are stacked as tabs; the tabs run vertically along the right edge of the docking area. A click on a tab brings that window to the front.

To show or hide them: **Window > Dockers** and the desired item. A check mark shows which windows are open.

| Docker | Purpose | Help |
|---|---|---|
| Object Manager | pages, layers, and objects as a tree | [Object Manager](11-seiten-ebenen.md#docker-objects) |
| Shaping | weld, trim, intersect with preview | [Shaping docker](04-objekte.md#docker-shaping) |
| Object Properties | all properties of the selection (`Alt+Enter`) | [Object Properties](05-fuellung-kontur.md#docker-properties) |
| Symbol Manager | symbols of the document (`Ctrl+F3`) | [Symbols and clones](07-effekte.md#docker-symbols) |
| Transformations | Position, Rotate, Scale and Mirror, Size, Skew | [Transformations docker](04-objekte.md#docker-transform) |
| Scripts | script editor for JavaScript | [Scripts](14-skripte.md#docker-script) |
| Lens | lens effects (`Alt+F3`) | [Lens](07-effekte.md#docker-lens) |
| Envelope | envelopes with presets (`Ctrl+F7`) | [Envelope](07-effekte.md#docker-envelope) |
| Corners | fillet, scallop, or chamfer corners | [Corners docker](04-objekte.md#docker-corners) |
| Text properties | spacing, indents, columns and text wrap | [Text properties docker](06-text.md#docker-text) |
| Styles | paragraph, character, object and color styles | [Styles](06-text.md#docker-styles) |
| Path effects | path effects, symmetry and perspective drawing | [Path effects](07-effekte.md#docker-path-effects) |
| 3D | shape, material, light and scene of true 3D objects | [3D docker](07-effekte.md#docker-3d-settings) |
| Effects | bitmap effects of an object as a stack | [Bitmap effects on vector objects](07-effekte.md#docker-effects) |
| Adjustments | image corrections with sliders | [Adjustments](07-effekte.md#docker-adjustments) |
| Artistic Media | stroke library for brush and sprayer | [Artistic Media docker](03-werkzeuge.md#docker-artistic) |
| Pages | thumbnails of all pages | [Pages docker](11-seiten-ebenen.md#docker-pages) |
| AI | AI Assistant (`Ctrl+Alt+K`) | [AI Assistant](09-ki.md#docker-ai) |

The title bar of every docker has three small buttons on the right: **?** opens the help for this docker (like `F1` while you are working in it), next to it are the undock and close buttons.

Moving dockers:

- If you drag a docker by its title bar out of the docking area, it floats freely above the main window.
- If you drag it back to the right or left edge of the window, it docks again. If you release it over another docker, it becomes another tab there.

TANGENTA remembers the position and size of the dockers when you exit.

![docking area with vertical tabs, Object Manager in front](img/docker-objects.png)

## Drawing area, rulers, and page tabs

The drawing area shows the current page. The rulers are on the left and at the top, in the unit of measurement you have set.

- **Drag a guideline**: Drag from a ruler onto the drawing area. Dragging it back into the ruler or pressing `Del` removes the guideline (see [Pages and Layers](11-seiten-ebenen.md#guides)).
- **Move the origin**: Drag from the corner between the two rulers onto the drawing area. The new origin is then at that point.
- **Ruler settings**: Double-click the corner between the rulers. This opens **Tools > Options > Document > Rulers**.
- **Show or hide rulers**: **View > Rulers**.

Below the drawing area is the page bar:

- buttons "First Page", "Previous Page", "Next Page", "Last Page" as well as "Insert Page Before" and "Insert Page After"
- the page number display, for example "1 of 3"
- one tab per page: a click switches the page, dragging reorders the pages, a right-click opens the page commands

`Page Up` and `Page Down` go to the previous and next page.

## Status bar

The status bar at the bottom shows:

- on the left, the position of the mouse pointer on the page
- in the middle, information about the selection and short messages, such as "Saved: …" or hints from the active tool
- on the right, the fill and outline of the selection
- during longer work (opening, saving, importing, exporting, PDF, printing, print merge, tracing, effects), a spinning circle on the right, text with percentage and a blue progress bar; the mouse pointer turns into an hourglass (into an arrow with hourglass when TANGENTA keeps calculating in the background – then you can keep working)

## Zoom and view

### Zooming and panning

| Action | Effect |
|---|---|
| mouse wheel | zoom |
| `Ctrl` + mouse wheel, `Shift` + mouse wheel | pan the view |
| drag with the middle mouse button | pan the view |
| **View > Zoom In** (`Ctrl++`) | zoom in |
| **View > Zoom Out** (`F3`) | zoom out |
| **View > Zoom to Page** (`Shift+F4`) | show the whole page |
| **View > Zoom to selection** (`Shift+F2`) | the selection fills the window |
| **View > Zoom to all objects** (`F4`) | show all objects |
| Zoom tool (`Z`) | a click zooms in, `Shift`+click or right-click zooms out, a dragged rectangle fills the window |
| Pan tool (`H`) | pan the view with the mouse |

To choose whether the mouse wheel zooms or scrolls, use the field "Default mouse wheel action:" under **Tools > Options > Workspace > Display**. More zoom and pan settings are under **Tools > Options > Workspace > Toolbox > Zoom/Pan**.

### View modes

In the **View** menu, you choose how precisely TANGENTA draws:

| View | Display |
|---|---|
| Simple Wireframe | outlines only; bitmaps appear as frames |
| Wireframe | outlines only; bitmaps appear in grayscale |
| Draft | fills and outlines without anti-aliasing, without blur, transparency, and blend modes; bitmap effects hidden |
| Normal | like Draft, but with bitmap effects |
| Enhanced | full display with anti-aliasing (default) |
| Pixel | as the page would look as a pixel image at 96 dpi, enlarged without smoothing |

You can find the same setting under **Tools > Options > Document > General** in the field "View mode:".

More view commands:

- **View > Multi-Page View** shows all pages side by side and editable; **View > Zoom to All Pages** fits them all in the window.
- **View > Full-Screen Preview** (`F9`) shows the page without windows and bars. **View > Preview Selected Objects** shows only the selection.
- **View > Rulers**, **Guidelines**, **Grid**, and **Baseline grid** turn these aids on and off.
- **View > Snap To** sets what objects snap to while drawing and moving (see [Editing Objects](04-objekte.md#snapping)).
- **View > Display Color Depth …** shows how many bits per color channel your screens use.

## Multiple documents {#windows}

TANGENTA opens each document in its own document window inside the main window. Initially, the document window is maximized and fills the entire drawing area; new document windows adopt this state. After **Window > Cascade** or **Window > Tile**, you see several documents at the same time.

The **Window** menu contains:

| Command | Effect |
|---|---|
| Cascade | arranges the document windows in a staggered layout |
| Tile | divides the space among all document windows |
| Next Window (`Ctrl+F6`) | switches to the next document |
| Previous Window (`Ctrl+Shift+F6`) | switches to the previous document |
| Close (`Ctrl+F4`) | closes the current document |
| Close All | closes all documents |
| Dockers | shows and hides dockers |
| numbered list | all open documents; the active one has a check mark, a click brings a document to the front |

Tips:

- If the current document is empty, untitled, and unchanged, a newly opened document replaces it instead of opening another window.
- To copy objects from one document to another, use `Ctrl+C` and `Ctrl+V`.
- When you exit, TANGENTA brings each modified document to the front and asks whether to save it.

<!-- Image: two document windows side by side, Window menu open -->

## Clipboard and other programs {#clipboard}

TANGENTA exchanges content with other programs via the clipboard, in both directions.

### Copying from TANGENTA

**Edit > Copy** (`Ctrl+C`) and **Edit > Cut** (`Ctrl+X`) place the selection on the clipboard in several forms at once:

- as TANGENTA objects, for pasting into TANGENTA with all properties
- as SVG vector graphics, for example for Inkscape or office programs that accept SVG
- as PNG with transparency and as a bitmap, for image editing, word processing, and e-mail (at most 300 dpi and 4000 pixels on the long side)
- as text, if the selection contains text objects

Locked objects can be copied, but not cut.

### Pasting into TANGENTA

**Edit > Paste** (`Ctrl+V`) takes the best available format in this order:

1. TANGENTA objects
2. files (images, vector graphics), for example copied from the file manager
3. SVG vector graphics, pasted as editable objects
4. image (PNG, with transparency)
5. image (bitmap)
6. text, pasted as artistic text in the center of the page

TANGENTA scales large images, such as screenshots, down to the page size when pasting. Pasting and scaling together form one undo step.

If you want a specific format, choose **Edit > Paste Special …** and the desired format in the field "As:". This way you can, for example, paste text from a web page as text instead of as an image.

> **Tip:** You can also drag images directly from the file manager or the browser onto the drawing area.
