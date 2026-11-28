# Pages, Layers, and Guides

A document can have many pages, plus a master page for everything that should appear on every page. This chapter shows how to add, arrange, and resize pages, how to work with layers and the Object Manager, and how guidelines, grids, and rulers help you place objects precisely.

## Pages {#pages}

### Switching pages

- Click the tab of a page at the bottom of the document window.
- Press `Page Up` / `Page Down`, or choose **Layout > Previous Page** / **Layout > Next Page**.
- Double-click a thumbnail in the [Pages](#docker-pages) docker.

### Inserting, deleting, and arranging pages

You find the page commands in the **Layout** menu, in the context menu of a page tab (right-click), and in the **Pages** docker:

| Command | Effect |
|---|---|
| **Insert Page** | opens the **Insert Pages** dialog: **Number of pages:**, **Insert:** **Before** or **After**, relative to **Page:** |
| **Insert Page Before** / **Insert Page After** | an empty page directly next to the current one (context menu) |
| **Duplicate Page …** | copies the page; you choose **Before the selected page** or **After the selected page** and **Copy layers only** (empty page with the same layers) or **Copy layers and contents** |
| **Rename Page …** | a custom **Page name:**; if the field stays at "Page n", the page keeps its automatic name |
| **Move Page …** | moves the page to a **New position:** |
| **Delete Page** | removes the current page including its contents |
| **Switch Page Orientation** | switches between portrait and landscape |

The quickest way to reorder pages is to drag a page tab to a new position.

> **Tip:** If you deleted a page by mistake, **Edit > Undo** brings it back.

### Page size

When nothing is selected, the property bar of the Pick tool shows the page settings:

| Field | Effect |
|---|---|
| **Paper size** | a standard size such as A4, or **Custom** |
| **Page width**, **Page height** | custom dimensions |
| **Portrait**, **Landscape** | orientation |
| **All pages** / **Current page** | whether the size applies to all pages or only to the current one |
| **Units:** | unit of measurement for rulers and all numeric fields |
| **Nudge distance (arrow keys)** | how far one press of an arrow key moves an object |
| **Horizontal duplicate distance** / **Vertical duplicate distance** | offset when duplicating |

For more options, go to **Tools > Options … > Document > Page Size** (`Ctrl+J`), including **Apply size to current page only**, **Show page border**, and **Bleed:**.

In the multi-page view, you can also resize a page with the mouse (see below).

[Video: Managing multiple pages – Pages docker and multi-page view](https://www.youtube.com/watch?v=snarzYb2rqY)

## Pages docker {#docker-pages}

The **Pages** docker (**Window > Dockers > Pages**) shows all pages as thumbnails.

- **Search**: filters the pages by name.
- **Add Page**: inserts an empty page after the current page.
- **Delete Page**: deletes the current page.
- **Multi-Page View**: turns the multi-page view on and off.
- **Multi-Page View Settings** (gear icon): **Layout:** **Grid**, **Horizontal**, or **Vertical**, plus **Columns:** and **Spacing:**.
- **Options**: all page commands as a menu.
- At the bottom, choose **List View** or **Grid View**, and use the slider to set the **Thumbnail Size**.

Drag a thumbnail to another position to move the page; a blue line shows the insertion point. Double-click a thumbnail to display the page.

![Pages docker in grid view with six thumbnails](img/docker-pages.png)

## Multi-page view

**View > Multi-Page View** shows all pages side by side; all of them remain editable. **View > Zoom to All Pages** zooms so that all pages are visible.

- Click inside a page to make it the current page.
- Drag objects from one page to another.
- Click the name of a page to select the page; right-click it to show the page commands.
- When a page is selected, drag its handles to make it larger or smaller. Hold `Shift` to keep it centered.

You set the arrangement in the **Pages** docker under the gear icon.

<!-- Image: Multi-page view with four pages in a grid, one page selected -->

## Master page

The master page contains everything that should appear on **every** page, such as a logo, header, background, or page border.

- **Arrange > Move to Master Page** moves the selected objects to the master page. They then appear on all pages.
- **Arrange > Move to Current Page** moves them back to the current page.

When an object on the master page is selected, the status bar shows the suffix "(Master Page)". In the [Object Manager](#docker-objects), the master page is at the top.

## Layers {#layers}

Each page contains objects in layers. In a new document, each page has the layer "Layer 1", and the master page has the layer "Master Layer 1". Files from other programs, such as CDR files, bring their own layers.

You manage layers in the [Object Manager](#docker-objects):

- **Active layer**: click the name of a layer to make it the active layer (bold). New objects go into this layer.
- **New layer** creates a layer above the active one; **New master layer (on all pages)** creates a master page layer whose content appears on every page.
- **Rename**: double-click the name. This works for objects too.
- The three icons on the right switch the layer between **visible/hidden**, **printed/not printed** and **locked/editable**. Objects on hidden or locked layers cannot be selected; non-printing layers are left out when printing and exporting.
- **Move layer up** / **Move layer down** change the order of the layers.
- **Move selection to the active layer** puts the selected objects into the active (or the clicked) layer.
- **Delete layer** removes the layer together with its content. The last layer of a page remains.

The same commands are available in the context menu (right-click) of the Object Manager.

Within a layer, you arrange objects with **Arrange > Order**:

| Command | Shortcut |
|---|---|
| **To Front of Page** | `Ctrl+Home` |
| **To Back of Page** | `Ctrl+End` |
| **To Front of Layer** | `Shift+Page Up` |
| **To Back of Layer** | `Shift+Page Down` |
| **Forward One** | `Ctrl+Page Up` |
| **Back One** | `Ctrl+Page Down` |

## Object Manager {#docker-objects}

The **Object Manager** (**Window > Dockers > Object Manager**) shows the structure of the document as a tree: the **Master Page** at the top, then the pages, the layers within each page, and the objects within the layers. The frontmost object is always at the top.

- The current page is shown in bold and expanded.
- Groups can be expanded ("Group of 3 Objects").
- Objects with a custom name appear under that name. You assign the name in the [Object Properties](05-fuellung-kontur.md#docker-properties) docker.
- Hidden layers appear grayed out, the active layer in bold.
- The bar above the tree contains the commands for [layers](#layers).

Click an entry to select the object; use `Ctrl`+click or `Shift`+click to select several. If the object is on another page, TANGENTA switches to that page. Conversely, the Object Manager always highlights whatever you select on the drawing area – useful for finding a hidden object.

![Object Manager with master page, two pages, and an expanded group](img/docker-objects.png)

## Page numbers {#page-numbers}

**Layout > Insert page number** adds automatically numbered page numbers:

- **On all pages** places the page number at the bottom centre on the master layer "Page numbers". Each page shows its own number.
- **On the active layer** places it on the current page only.
- **Page number as text field** and **Page count as text field** insert a field at the cursor while you edit a text, for example "Page # of #".

While you edit, a field appears as "#"; otherwise it shows the page number. Fields can be formatted like other text, and they are correct when printing, exporting and in the multi-page view.

## Guidelines {#guides}

Guidelines are lines you use to align objects. They are neither printed nor exported.

### Creating and changing guidelines

1. Show the rulers (**View > Rulers**).
2. Drag a horizontal guideline from the top ruler or a vertical guideline from the left ruler onto the page.

- **Move**: Click the guideline and drag it.
- **Delete**: Drag it back into the ruler, or select it and press `Del`.
- **Rotate**: Click the guideline twice. Rotation handles appear at the ends; you can move the center of rotation ⊙ freely, even off the line.

When a guideline is selected, the property bar shows:

| Field | Effect |
|---|---|
| **Anchor point x** / **Anchor point y** | position of the guideline |
| **Guideline angle (counterclockwise)** | slanted guidelines |
| **Make Horizontal** / **Make Vertical** | sets the angle to 0° or 90° |
| **Guideline on All Pages** / **Guideline on This Page Only** | whether the guideline applies to all pages (default) or only to the current one |

### Showing and snapping

- **View > Guidelines** shows and hides the guidelines.
- **View > Snap To > Guidelines** makes objects snap to guidelines when you move them.
- **View > Snap To > Dynamic Guides** (`Alt+Shift+D`) shows temporary guidelines derived from the points of other objects while you draw and move.
- **View > Snap To > Alignment Guides** (`Alt+Shift+A`) shows lines as soon as the edges or centers of two objects line up.

### Entering guidelines precisely

Under **Tools > Options … > Document > Guidelines**, you create guidelines with numbers:

- **Horizontal** and **Vertical**: enter a position and click **Add**; **Move** or **Delete** selected entries, or **Delete All**. **On This Page Only** restricts a new guideline to the current page.
- **Guidelines**: slanted guidelines with a point and an **Angle:**.
- **Presets**: ready-made sets such as **One-centimeter margins**, **Bleed area**, **Page borders**, **Printable area**, **Three-column newsletter**, or **Basic grid**. Under **User-defined presets**, you set **Margins:**, **Columns:**, **Gutter width:**, and grid yourself. **Apply Preset** creates the guidelines.

On the top-level **Guidelines** page, you set **Show guidelines**, **Snap to guidelines**, and the colors.

<!-- Image: Page with guidelines from the "Three-column newsletter" preset -->

[Video: Designing a book cover with a drop shape – Smart Fill and guidelines](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Grid

The document grid is a regular grid over the page.

- **View > Grid** shows and hides it.
- **View > Snap To > Grid** (`Ctrl+Y`) makes objects snap to the grid.

Settings under **Tools > Options … > Document > Grid**:

| Setting | Effect |
|---|---|
| **Specify:** | **Grid lines per millimeter** or **Spacing in millimeters** |
| **Horizontal:** / **Vertical:** | density or spacing in both directions |
| **Snap to grid**, **Show grid** | same as in the **View** menu |
| **As lines** / **As dots** | how the grid is displayed |

On the same page, you set the [Baseline grid](06-text.md#baseline-grid) for paragraph text and the **Pixel grid**. The pixel grid only appears at 800% magnification or more; **Snap to pixels** makes objects snap to whole pixels.

## Rulers

**View > Rulers** shows and hides the rulers at the top and left. They show measurements in the document's unit and the mouse position.

- **Move the origin**: Drag from the corner between the two rulers onto the drawing area. The origin is then placed there.
- **Ruler options**: Double-click the corner between the rulers.
- **Change the unit**: With nothing selected, choose the unit in the property bar under **Units:**. You can also type a different unit into numeric fields, such as `10 pt` or `3 cm`; TANGENTA converts it.

Under **Tools > Options … > Document > Rulers**:

| Setting | Effect |
|---|---|
| **Nudge distance:** | movement per press of an arrow key |
| **Super nudge (Shift): ×** / **Micro nudge (Ctrl): ÷** | factor for arrow keys with `Shift` or `Ctrl` |
| **Units** – **Horizontal:** / **Vertical:** | units of measurement for the rulers |
| **Origin** – **Horizontal:** / **Vertical:** | position of the origin |
| **Tick divisions per unit:** | tick marks on the rulers |
| **Show rulers** | same as **View > Rulers** |
| **Drawing scale** – **1 mm on the page equals (mm):** | for scale drawings: at 100, the rulers and status bar show real-world dimensions for 1:100 |

When you edit paragraph text, you set tabs in the top ruler; see [Text](06-text.md).
