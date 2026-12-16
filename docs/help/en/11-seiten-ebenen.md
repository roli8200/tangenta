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

### Insert pages {#dlg-insert-pages}

**Layout > Insert Page** (also **Insert Pages …** in the context menu of a page tab or in the Pages docker):

| Field | Effect | Default |
|---|---|---|
| **Number of pages:** | how many empty pages (1 to 999) | 1 |
| **Insert:** | **Before** or **After** | After |
| **Page:** | before or after which page | the current one |

In a multilingual document, the new pages are created in all languages.

### Duplicate page {#dlg-duplicate-page}

**Layout > Duplicate Page …** copies the current page:

| Field | Effect | Default |
|---|---|---|
| **Insert new page:** | **Before the selected page** or **After the selected page** | After |
| **Copy layers only** | an empty page with the same layers | |
| **Copy layers and contents** | a complete copy with all objects | on |

### Move page {#dlg-move-page}

**Layout > Move Page …** moves a page to another position:

| Field | Effect | Default |
|---|---|---|
| **Page:** | which page (number) | the current one |
| **New position:** | where it goes; the other pages move up accordingly | the current one |

It is quicker to drag the page tab or the thumbnail in the Pages docker to the new position.

> **Tip:** If you deleted a page by mistake, **Edit > Undo** brings it back.

### Page size

When nothing is selected, the property bar of the Pick tool shows the page settings:

| Field | Effect |
|---|---|
| **Paper size** | a standard size such as A4, or **Custom** |
| **Page width**, **Page height** | custom dimensions; the page grows or shrinks equally on all sides and the content stays in the middle |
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
- **Multi-Page View Settings** (gear icon): **Arrangement:** **Grid**, **Horizontal**, or **Vertical**, plus **Columns:** and **Spacing:**.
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

## Book view {#book-view}

> **Workflows:** Step by step under [Books and long documents](18-ablaeufe.md#workflow-book) and [Saddle-stitched booklet](18-ablaeufe.md#workflow-booklet).

**View > Book View** shows the document like a booklet lying in front of you on the table. At first you see only the cover; the edge on the right shows the pages still to come. After that, two pages always lie open side by side: 2 and 3, 4 and 5 … The last page (back cover) lies alone on the left.

- **Turning pages:** click the dog-ear at the bottom right; it lifts when the mouse is over it. The sheet turns around the spine, then the next spread lies in front of you. The dog-ear at the bottom left turns back. `Page Down` and `Page Up` turn pages too.
- **Designing:** both pages of the spread can be edited; a click on the other page acts there right away. Objects may reach across the gutter (the middle), for example an image across both pages: it appears on both pages, in the PDF and in print as well.
- **Gutter:** the shadow in the middle and the page edges are shown on screen only.
- **Other views:** an object belongs to the page on which you created it. If you turn the book view off, the document still remains a book: whatever reaches across the gutter is also shown on the neighbouring page, and PDF and print output it on both pages – each single page with its part, cut at the gutter. You edit the object on its own page. You can turn this off under **Tools > Options … > Document > Layout** (with the book view off) with **Book: output objects across the gutter on both pages**.
- **Text across the gutter:** a headline may run across both pages; leave a small gap in the middle so that no letter disappears into the fold.
- **Languages:** the language tabs switch the language of the whole book; **Side by side** places the spread of the second language below (see [Multilingual documents](#languages)).

To create a new book, use **New Document …** on the start page or **File > New** with the view **Book view (book, booklet)**. If **File > New** creates a document right away without asking, turn on "Show 'New Document' dialog box" under **Tools > Options … > Workspace > General**. For stapled booklets choose a page count divisible by 4. The book view is saved with the document.

## Master page

The master page contains everything that should appear on **every** page, such as a logo, header, background, or page border.

- **Arrange > Move to Master Page** moves the selected objects to the master page. They then appear on all pages.
- **Arrange > Move to Current Page** moves them back to the current page.

When an object on the master page is selected, the status bar shows the suffix "(Master Page)". In the [Object Manager](#docker-objects), the master page is at the top.

A page of this or another document can also be placed on another page as a linked object, for example an advertisement in a magazine or a flyer reduced in size in an overview: see [Place Page](12-dateien.md#dlg-place-page).

## Multilingual documents {#languages}

> **Workflow:** Step by step under [Multilingual documents](18-ablaeufe.md#workflow-languages).

A document can exist in several languages, for example a brochure in German, English and French. Each page then exists in every language as a page of its own: texts, images and layout can be changed freely per language, the page structure stays shared.

### Adding a language {#dlg-new-language}

1. Choose **Layout > Languages > New Language …** (or "+" in the language bar). At the top, the **New Language** dialog explains: every page is created as a copy in the new language; texts, images and layout can then be changed freely per language, and new pages exist automatically in all languages.
2. **Document language:** The first time, choose the language the document is written in (for example "Deutsch (Schweiz)"); after that it is only displayed. **New language:** choose the target language; the list suggests a language that does not exist in the document yet.
3. With **Translate all pages with AI right away**, TANGENTA translates all pages using the AI account from **Tools > Options > Global > AI** (see [AI](09-ki.md)). Without it, every page is created as a copy; you translate page by page later or by hand.

### Switching languages

- **Language bar above the ruler:** one tab per language. The dot on the tab shows the state of the current page: green translated, grey not translated yet (copy of the original), orange out of date. "+" adds another language.
- **Quick switch next to the page tabs:** the code of the active language, for example "EN"; a click shows all languages and the commands.
- The page stays the same when you switch. In a translated language, the page tabs carry the same coloured dot.

### Translating

- **Translate page** (on the right of the language bar) translates the current page from the original. Formatting inside a paragraph (bold, italic, colour) is kept, so are page numbers; table cells with text are translated as well.
- **Translate all pages** (menu "⋯" or **Layout > Languages**) works through all pages that are not translated or out of date. You can keep working meanwhile; **Cancel** stops.
- If you change the original page afterwards, the translation is marked **out of date**. In the translated view every changed spot is **framed**: orange "text changed" or "changed" (position, size, format, image), green dashed "new in the original", red dashed "deleted in the original". Point at a frame with the mouse to see the comparison word by word: removed words red and struck through, new words green.
- **Translate changes** takes over only these spots from the original and translates only the changed and new texts. Everything else on the page, including your own corrections, stays. One Undo reverts both.
- **Translate whole page again** (menu "⋯") replaces the page with a fresh translation of the original. For documents from older versions that did not yet remember the state at translation time, the button is called **Translate again** and does this.
- **Copy page anew from the original** resets the page to the original without translating.

Each of these steps can be undone with `Ctrl+Z`.

### Languages side by side {#languages-compare}

**Side by side** in the language bar shows the same page in a second language next to it; the arrow chooses the language. With **Facing pages**, the spread of the second language lies below, row by row. A click on the second language switches to it.

### What applies per language

- **Pages:** new, deleted, moved and duplicated pages apply to all languages. The page size is the same in all languages.
- **Linked text frames** flow through the same chain in each language on their own; overflow shows only in the affected language.
- **Hyphenation** follows the language of the page (German, English, French, Italian, Spanish, Portuguese).
- **Spell checking** switches with the language shown (dictionaries for German, English, French, Italian, Spanish and Portuguese are included).
- **Master page:** it is shared by all languages.
- **Share as PDF** asks for multilingual documents: **All languages (one PDF each)** writes for example `brochure-de-CH.pdf` and `brochure-en-US.pdf`. Printing and exporting use the language shown.
- **Remove language** (menu "⋯") deletes a language with all its pages; the original language always stays.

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
- The bar above the tree contains the commands for [layers](#layers):

| Button | Effect |
|---|---|
| **New layer** | creates a new layer above the active layer |
| **New master layer (on all pages)** | creates a layer of the master page; its contents appear on all pages |
| **Delete layer** | removes the layer with its contents (the last layer of a page remains) |
| **Move layer up**, **Move layer down** | change the order of the layers |
| **Move selection to the active layer** | puts the selected objects on the active layer |

To the right of each layer, three icons switch between **Visible**/**Hidden**, **Printed and exported**/**Not printed** and **Editable**/**Locked**. Clicking the name makes a layer the active layer (new objects go there); double-clicking renames layers and objects.

Click an entry to select the object; use `Ctrl`+click or `Shift`+click to select several. If the object is on another page, TANGENTA switches to that page. Conversely, the Object Manager always highlights whatever you select on the drawing area – useful for finding a hidden object.

![Object Manager with master page, two pages, and an expanded group](img/docker-objects.png)

## Page numbers {#page-numbers}

**Layout > Insert page number** adds automatically numbered page numbers:

- **On all pages** places the page number at the bottom centre on the master layer "Page numbers". Each page shows its own number.
- **On the active layer** places it on the current page only.
- **Page number as text field** and **Page count as text field** insert a field at the cursor while you edit a text, for example "Page # of #".

While you edit, a field appears as "#"; otherwise it shows the page number. Fields can be formatted like other text, and they are correct when printing, exporting and in the multi-page view.

## Text variables {#text-variables}

**Text > Insert** (or **right-click > Insert** while you type) inserts a variable whose value TANGENTA fills in per page: at
the cursor while you type, otherwise at the end of the selected text; with nothing selected, page number, "Page x of y",
date, file name and running header create a new text at the bottom centre of the page. **Page number on all pages** and
**Table of contents …** are here too:

| Variable | Value |
|---|---|
| **"Page x of y"** | inserts "Page # of #" with the two page number fields |
| **Running header (paragraph of a style)** | the text of the first or last paragraph with the chosen paragraph style on the page, e.g. the chapter heading. If the page has none, the last one before it is used. |
| **Date (today)** | today's date when displaying, printing and exporting |
| **File name** | the name of the file without its extension |
| **Footnote …** | a footnote: a superscript number in the text (numbered through the whole document), and at the bottom of the paragraph text frame a short rule and the footnote text in a smaller size; the text above moves up accordingly. To change it, delete the footnote and insert it again. |
| **Cross-reference …** | a reference to a paragraph with a paragraph style (e.g. a heading), see [Cross-reference](#dlg-cross-reference) |

While you edit, a variable appears as a tag, e.g. "‹Running header: Heading 1›", otherwise as its value. A running header
usually belongs on the master page (page header): every page then shows the chapter it is in, and it follows at once when
you change a heading. Unlike the date fields in templates ([DD], [MMM] …), which are filled in once when the template is
opened, text variables stay live. They are kept when a page is translated.

### Cross-reference {#dlg-cross-reference}

**Text > Insert > Cross-reference …** (also in the context menu while you type) inserts a reference to another paragraph at the cursor. The **Cross-reference** dialog lists the possible targets: all paragraphs with a paragraph style, such as headings, each as "p. 3 · Heading 1 · Directions" (page, style, text).

| Field | Effect |
|---|---|
| List | the target; a double-click takes it over right away |
| **Shape:** | **see page 12**, **Page number: 12** (the number only), **Text of the target** or **“Text”, page 12** |

Page and text stay up to date even if the target moves or is renamed; if the target is missing, "??" appears. If there is no paragraph with a paragraph style, **OK** is grayed out: first create headings with a [paragraph style](06-text.md#docker-styles).

## Table of contents {#toc}

**Layout > Table of contents …** creates a table of contents from all paragraphs with certain paragraph styles
(Window > Dockers > Styles), e.g. "Heading 1" and "Heading 2":

1. In the dialog, tick the paragraph styles and choose a **Level** for each (level 2 and deeper are indented, level 1 is
   bold). Styles with "Heading", "Chapter" or "Title" in their name are suggested.
2. **Title:** heading of the table (empty = none).
3. **Leader:** dots, line, dashes or none between entry and page number; **Page numbers right-aligned** puts the page
   number at the right edge.

The table is created as paragraph text on the current page and can be moved, resized, linked and formatted like any
text. **The page numbers stay up to date by themselves**, even when pages are added. If you change the text of a
heading, **Layout > Update tables of contents** fetches the new entries. With a table selected, **Layout > Table of
contents …** opens its settings for changing.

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

## Grid {#grid}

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

## Rulers {#rulers}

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

### Calibrating the rulers {#dlg-calibrate-rulers}

To make 100% zoom match the actual size, compare the on-screen ruler once with a real ruler: **Tools > Options … > Workspace > Toolbox > Zoom/Pan**, button **Calibrate Rulers …**. Hold a ruler against the screen and set the size in percent so that the centimeters of the drawn ruler match the real one. **OK** applies the value; it is valid for all documents.
