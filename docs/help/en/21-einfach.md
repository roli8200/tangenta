# Working in Simple

TANGENTA has two ways of working. In "Simple" you design flyers, posters, cards and social media posts with a few clicks: templates, shapes, text and photos are in a bar on the left; you click them or drag them onto the page. "Advanced" is the full user interface with all tools, menus and dockers. This chapter explains "Simple" step by step.

> **Workflow:** A flyer from the start page to the PDF for the print shop is shown in [Designing a flyer in "Simple"](18-ablaeufe.md#workflow-flyer-simple).

## Two ways of working: Simple and Advanced {#simple-perspectives}

A **perspective** is a saved working environment. It only determines what you see in the window: bars, menus and dockers. It never changes the document.

| Perspective | For whom | What you see |
|---|---|---|
| **Simple** | beginners, schools, clubs, quick designs | a sidebar with templates, elements, text and photos, a slim context bar, the page strip and **File > Download …**; short menus |
| **Advanced** | everyone who works with classic vector graphics | all tools, menus, dockers and the color palette as before |

Both perspectives work on the same document. The selection, the undo steps and the options are kept when you switch. So you can switch in the middle of your work, for example for a single command, and then switch back.

In addition, there are the **Adobe® Illustrator®** and **Adobe® InDesign®** perspectives for switchers: all commands of "Advanced", arranged and with shortcuts as in the familiar program (see [For Switchers](#perspective-adobe)).

### Switching

- **At the top right next to the menus**, a button shows the perspective you are currently in, for example **Advanced**. A click opens the list of all perspectives: **Simple**, **Advanced**, under **For Switchers** the perspectives [Adobe® Illustrator® and Adobe® InDesign®](#perspective-adobe), your custom perspectives and the commands for saving, resetting and deleting. A click on a perspective switches to it.
- **Window > Perspective** contains the same list.
- In "Simple", every menu ends with **All commands: switch to “Advanced”**.

Each perspective remembers its own arrangement of bars and dockers. What you set up in "Advanced" stays there, even if you work in "Simple" in between.

### The question when creating and opening

When you create or open a document, TANGENTA asks in the **Choose Perspective** window: "How would you like to work on “Name”?". This applies to **File > New**, **New from Template …**, **Open …**, the recently opened files, the start page and files you drag into the window.

1. Click **Simple** or **Advanced**. The perspective you are currently in is preselected; `Enter` confirms it.
2. If you no longer want to see the question, check **Don’t ask again** first. TANGENTA then always opens in the current perspective.

Below the two buttons is the link **Coming from Adobe Illustrator or InDesign? …**. It expands two more buttons: **Adobe® Illustrator®** and **Adobe® InDesign®**. If one of them is the current perspective, they are already expanded.

There is no question when you import into an open document, during print merge and when recovering after a crash.

Under **Tools > Options > Workspace > General**, group **Perspective**:

| Field | Effect | Default |
|---|---|---|
| **Perspective at startup:** | **Simple**, **Advanced**, **Last used**, **Adobe® Illustrator®** or **Adobe® InDesign®** | Last used |
| **Ask for the perspective when creating and opening** | turns the question back on after you have chosen "Don’t ask again" | on |

If you start TANGENTA for the first time or come from an older version, you begin in "Advanced", unless the computer's default says otherwise (see below).

### Custom perspectives

You can save the arrangement of bars and dockers under a name of your own, for example "Advanced" with the Object Manager open under the name "Photos".

| Command under **Window > Perspective** | Effect |
|---|---|
| **Save Perspective As …** | saves the current arrangement under a name; it is based on the current perspective (Simple, Advanced, Adobe® Illustrator® or Adobe® InDesign®) |
| Name of a custom perspective | switches to it |
| **Reset Perspective** | restores the bars and dockers of the current perspective to their factory state |
| **Delete Custom Perspective …** | deletes a custom perspective |

Custom perspectives appear in the list of the button at the top right and under **Window > Perspective**. If a custom perspective is chosen, the button shows its name (very long names are shortened); its tooltip names the perspective it is based on.

### Default for all users of a computer

Schools, clubs and companies can specify the perspective in which TANGENTA starts for new users and whether it asks when creating and opening.

| Value | Meaning |
|---|---|
| `DefaultPerspective` | `Simple`, `Advanced`, `Illustrator` (Adobe® Illustrator®) or `InDesign` (Adobe® InDesign®): applies to every user who has not used a perspective yet (with "Perspective at startup: Last used", the default) |
| `AskPerspective` | `1` or `0`: default for "Ask for the perspective when creating and opening"; every user can change it in the options |

- **Windows:** During installation with `PERSPECTIVE=Simple` and `ASKPERSPECTIVE=0`, for example `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. The setup writes the values to `HKLM\Software\TANGENTA` (see [Installation](01-erste-schritte.md#setup-silent)).
- **Linux:** In the file `/etc/tangenta/tangenta.ini`, section `[Perspective]`; the Flatpak reads the same file of the computer.
- **macOS:** With the same keys in `/Library/Preferences/ch.tangenta.Tangenta.plist` or in a configuration profile.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## For Switchers: Adobe® Illustrator® and Adobe® InDesign® {#perspective-adobe}

If you have been working with Adobe Illustrator or Adobe InDesign, you will find your way around the **Adobe® Illustrator®** and **Adobe® InDesign®** perspectives right away: bars and dockers are where they are in the familiar program, and the familiar shortcuts apply. Both perspectives have all the commands and menus of "Advanced"; only the arrangement and the shortcuts are different.

| Perspective | For whom | What is different from "Advanced" |
|---|---|---|
| **Adobe® Illustrator®** | anyone who has designed illustrations, logos and graphics with Illustrator | tools on the left in one column, the property bar at the top as the control panel, panels on the right, shortcuts as in Illustrator |
| **Adobe® InDesign®** | anyone who has laid out brochures, magazines and multi-page documents with InDesign | pages and layers at the top right, styles and text properties below them, shortcuts as in InDesign |

### Switching {#perspective-adobe-switch}

- **At the top right next to the menus:** The button with the current perspective opens the list of perspectives; under **For Switchers** you find **Adobe® Illustrator®** and **Adobe® InDesign®**. If one of them is chosen, the button shows its name.
- **Window > Perspective** contains the same list.
- In the question when creating and opening, the link **Coming from Adobe Illustrator or InDesign? …** expands the two perspectives as two more buttons.
- Under **Tools > Options > Workspace > General**, you can also choose **Adobe® Illustrator®** or **Adobe® InDesign®** for **Perspective at startup:**.

The document, the selection and the undo steps are kept when you switch. Each perspective remembers its own arrangement of bars and dockers; **Window > Perspective > Reset Perspective** restores the factory arrangement. **Save Perspective As …** creates a custom perspective based on Illustrator or InDesign; it has the same shortcuts.

### Shortcuts {#perspective-adobe-keys}

The default Windows shortcuts of the familiar program apply wherever TANGENTA has a command that does the same. The complete tables are in the chapter Shortcuts under [For Switchers](15-tastenkuerzel.md#keys-switchers).

- If the familiar program assigns a key that TANGENTA otherwise uses for something else, the key of the familiar program applies, but only in this perspective. Example: in "Advanced", `F6` selects the rectangle; in "Adobe® Illustrator®", it opens the fill color, and you get the rectangle with `M`.
- All other TANGENTA shortcuts keep working, for example `F10` for the Shape tool.
- The menus and the tooltips of the tools show the shortcuts that currently apply.
- Single letters such as `V`, `A`, `P`, `T` or `M` never act while you are typing text or an input field has the cursor.
- The shortcuts follow Adobe's overview for Windows with a US keyboard. Characters such as `[`, `]`, `;` or `'` are in different places on German and Swiss keyboards; if you cannot reach a shortcut, choose the command from the menu.

### Adobe® Illustrator® {#perspective-illustrator}

| Area | Position | Corresponds in Illustrator to |
|---|---|---|
| Menu bar | top | all menus of "Advanced" |
| Property bar | below the menus, across the full width | Control panel |
| Toolbox | left, one column | Toolbar |
| Dockers at the top right | **Object Properties**, **Object Manager**, **Pages** | Properties, Layers, Artboards |
| Dockers at the bottom right | **Transformations**, **Shaping**, **Symbol Manager** | Transform, Pathfinder, Symbols |
| Color palette | far right | Swatches |
| Pages and status bar | bottom | Status bar |

The standard toolbar and the document palette are hidden, as in the familiar program. **Window > Document palette** shows the document palette; a right-click on a bar shows the standard toolbar.

This is what the familiar commands are called in TANGENTA:

| In Illustrator | In TANGENTA |
|---|---|
| Make Clipping Mask (`Ctrl+7`) | **Effects > SuperClip > Place Inside Frame …**: then click the frame |
| Compound Path (`Ctrl+8`) | **Arrange > Combine** |
| Create Outlines (`Ctrl+Shift+O`) | **Arrange > Convert to Curves** |
| Transform Again (`Ctrl+D`) | **Edit > Repeat** |
| Outline view (`Ctrl+Y`) | **View > Wireframe** on and off again |
| Artboards | pages (**Pages** docker) |
| Align (`Shift+F7`) | dialog **Arrange > Align and Distribute > Align and Distribute …** |
| Place (`Ctrl+Shift+P`) | **File > Import …** |
| Package | **File > Collect for output …** |

### Adobe® InDesign® {#perspective-indesign}

| Area | Position | Corresponds in InDesign to |
|---|---|---|
| Menu bar | top | all menus of "Advanced" |
| Property bar | below the menus, across the full width | Control panel |
| Toolbox | left, one column | Toolbar |
| Dockers at the top right | **Pages**, **Object Manager** (with the master page at the top) | Pages with parent pages, Layers |
| Dockers at the bottom right | **Styles**, **Text properties**, **Object Properties** | Paragraph and character styles; Character, Paragraph and Text Wrap; Stroke and Color |
| Rulers and guidelines | at the edge of the drawing area | Rulers and guides (`Ctrl+R`, `Ctrl+;`) |
| Color palette | far right | Swatches |
| Pages and status bar | bottom | Page navigation |

Rulers and guidelines are turned on by default; **View > Rulers** and **View > Guidelines** work the same in all perspectives.

| In InDesign | In TANGENTA |
|---|---|
| Place (`Ctrl+D`) | **File > Import …** |
| Step and Repeat (`Ctrl+Alt+U`) | **Edit > Step and Repeat …** |
| Paragraph and character styles (`F11`, `Shift+F11`) | **Styles** docker |
| Text Wrap (`Ctrl+Alt+W`) | **Text properties** docker, **Text wrap** group |
| Add Page (`Ctrl+Shift+P`) | **Layout > Insert Page** |
| Parent pages (formerly master pages) | the master page, at the top of the **Object Manager** docker; **Arrange > Move to Master Page** |
| Package (`Ctrl+Shift+Alt+P`) | **File > Collect for output …** |

### Trademark notice {#perspective-adobe-trademarks}

Adobe, Illustrator and InDesign are trademarks of Adobe Inc. TANGENTA is not affiliated with Adobe.

## The window in "Simple" {#simple-window}

| Area | Position | Purpose |
|---|---|---|
| Menu bar | top | short menus with the most important commands; on the right, switching the perspective |
| [Top bar](#simple-topbar) | below it | start page, undo, name and format of the document, **Resize …**, **Search**, **Options** (gear) |
| [Context bar](#simple-context) | below it | color, font, size and more for whatever is selected; plus the short [context menu](#simple-contextmenu) with the right mouse button |
| [Sidebar](#simple-sidebar) | left | templates, brand, layouts, elements, text, photos, image search, AI, labels and layers |
| Drawing area | center | the page |
| [Page strip](#simple-pages) | right (or bottom) | all pages as thumbnails, new pages, zoom |
| Status bar | very bottom | mouse position, information about the selection, messages |

### Menus and shortcuts {#simple-menus}

The menus in "Simple" show only the most important commands:

| Menu | Commands |
|---|---|
| **File** | New, New from Template, Open, Open Recent, Save, Save As, Save as Template, **Resize …**, **Download …**, **Check Before Printing …**, Share as PDF, Export, Print, Exit |
| **Edit** | Undo, Redo, Cut, Copy, Paste, Duplicate, Delete, Select All, **Link …** (`Ctrl+H`), **Alt Text …** |
| **Insert** | Image from File, Image from Search, Generate Image with AI, Create New Table, Chart, QR Code, Barcode, Swiss QR-bill, Labels, Mockup |
| **View** | Zoom In, Zoom Out, Zoom to Page, Book View, **Pages right** or **Pages below**, **Show Safety Margin**, Guidelines, **Columns and Margins …**, Language |
| **Arrange** | forward and backward, Group, Ungroup |
| **Window** | Perspective, **Options …** (`Ctrl+J`) |
| **Help** | as in "Advanced" (at the top, **Command Search …**), plus **Show Hints Again** |

All shortcuts work in both perspectives, including those of commands that are missing from the short menus: `Ctrl+Z` undoes, `F6` selects the Rectangle tool, `Ctrl+Q` converts to curves. In "Simple" there are also the [letters T, R, C and L](#simple-letters).

Whatever the short menus do not show, you find with the [Command Search](#simple-command-search): press `/` or `Ctrl+F` and type what you want to do.

## The start page {#simple-start}

The start page helps you get started: it asks "What would you like to design?" and shows formats and templates to click. It appears in both perspectives when no document is open (for example after closing the last document or when starting with **Welcome Screen**). In "Simple", the **Home** button in the top bar opens it over the document at any time; a second click takes you back.

**Search:** Type what you want to design into the search field, for example "summer party poster", "voucher" or "business card". The search finds formats and templates by name, category and keyword; accents and umlauts do not matter ("cafe" also finds "café"). The results appear as you type. `Enter` opens the first result, the Down arrow key jumps into the results.

**Formats:** One click creates an empty document in this size. For the formats in pixels, the rulers show pixels.

| Format | Size |
|---|---|
| Poster A3 | 297 × 420 mm |
| Flyer A5 | 148 × 210 mm |
| Business card | 85 × 55 mm |
| Invitation A6 | 105 × 148 mm |
| Calendar A3 landscape | 420 × 297 mm |
| Instagram post | 1080 × 1350 px |
| Presentation 16:9 | 1920 × 1080 px |
| Labels | sheet with labels, see [Labels](#simple-labels) |

**Empty page:** The calmer row below creates an empty document in a paper size: **A3**, **A4**, **A5** and **A6**; if Windows is set to the USA or Canada, also **Letter** and **Legal**. The **Portrait | Landscape** switch turns the preview of the tiles and the new page (A4 landscape = 297 × 210 mm); TANGENTA remembers your choice. **Custom Size …** at the end of the row opens the dialog [Create a New Document](01-erste-schritte.md#dlg-new-document). The search also finds these formats ("A4", "empty").

**On the left** are **New Document …**, **New from Template …** and **Open …**, below them the recently opened files and the help (**Getting Started**, **Tutorial Videos**). You can also simply drag files onto the start page.

**Templates** are on the right, with their number:

- The category buttons (**All**, Flyers, Cards, Calendars … and **My templates**) show only this category.
- Under **Color:**, choose a main color (Red, Orange, Yellow, Green, Blue, Violet, Dark, Light). The templates whose thumbnail mainly has this color remain. A second click removes the filter.
- A click on a template opens it as a new, untitled document. The template itself stays unchanged.
- Multi-page templates flip through their pages when you hover over them ("2 of 4").
- The star at the top right of a template adds it to the favorites; the **Favorites** button next to **All** shows only these (the same favorites as in the [Templates](#simple-vorlagen) tab).
- If no templates are installed, this area shows where TANGENTA looked, with **Choose Folder …** and **Install Templates with Setup …**.

> **Tip:** Where your templates are stored and how to create your own is described under [Templates](12-dateien.md#templates).

## The top bar {#simple-topbar}

The top bar exists only in "Simple". From left to right:

| Part | Effect |
|---|---|
| **Home** | shows the [start page](#simple-start) over the document; a second click takes you back |
| Undo, Redo | like `Ctrl+Z` and `Ctrl+Shift+Z` |
| **Select**, **Edit Path** | the two tools: **Select** (arrow) marks, moves, resizes, rotates and stretches; **Edit Path** changes the points and curves of a shape or line (like the Shape tool `F10` in "Advanced"). After writing, a click beside the text or `Esc` takes you back to Select |
| Name and format | name of the document and format of the current page, for example "A3 Portrait · 297 × 420 mm" |
| **Resize …** | the same document in a different format, see [Resize](#simple-resize) |
| **Resize …** | in a [label document](#simple-labels) also the size of all labels; you change the sheet in the **Labels** tab under **1  Sheet** (**Change Sheet …**), **Insert Field** is under **3  Design** |
| **Search** | opens the [Command Search](#simple-command-search): find every command and the help, also with `/` |
| **Options** (gear, far right) | opens the [Options](20-optionen.md): settings for the program and document. **Window > Options …** (`Ctrl+J`) does the same; the Command Search also finds "Options" |

## The sidebar {#simple-sidebar}

The sidebar on the left contains everything you put on the page. It consists of a narrow column with ten tabs and the panel next to it, which shows the chosen tab. If the window is low, the buttons of the column become smaller and in the end show only their icon; the name is then in the tooltip.

| Tab | Contents |
|---|---|
| [Templates](#simple-vorlagen) | ready-made designs for the page, as a new page or as a new document |
| [Brand](#simple-marke) | brand colors, fonts, logos and paragraph styles from the CI package; [Brandings, colors and fonts](#simple-marke-styles) for the whole document |
| [Layouts](#simple-layouts) | basic layouts with photo fields, texts and color areas for the current page |
| [Elements](#simple-elemente) | shapes, lines, icons, stickers, photo frames, grids, charts, backgrounds, table, QR code |
| [Text](#simple-text) | heading, subtitle, body text, the document's paragraph styles and ready-made [font combinations](#simple-text-combos) |
| [Photos](#simple-fotos) | your own images and the images that are already in the document |
| [Image Search](#simple-bildersuche) | free photos and icons from the internet, with author and license |
| [AI](#simple-ki) | draw images with AI, enhance, expand, cut out, translate texts |
| [Labels](#simple-labels) | sheet, list, design and printing of a label document; otherwise **Create Labels …** |
| [Layers](#simple-ebenen) | the objects on the page as a list: select, order, hide, lock |

How to work with the sidebar:

- **Clicking** inserts an element in the middle of the visible page and selects it.
- **Dragging** places it exactly where you release the mouse button.
- A click on the tab that is already open collapses the panel. The page then gets more space.
- The **?** button at the top of the panel opens the help for this tab.

Each insertion is a single undo step. You then change color, font and size at the top in the [context bar](#simple-context).

## Templates {#simple-vorlagen}

The **Templates** tab shows the templates from the template folders as thumbnails.

- **Search templates**: the search field finds the same templates as the search on the start page.
- The category buttons narrow down the list; **All** shows everything again.
- At the top, under **Suitable for …**, are the templates in the format of the current page; below, under **More templates**, the others.
- **Favorites:** Move the mouse over a template and click the star at the top right. The template then appears at the top under **Favorites**; a second click on the star removes it again.
- **Recently Used** shows the templates you have most recently applied, inserted or opened.
- If a template has several pages, it flips through its pages while the mouse rests on it; at the bottom left you see, for example, "2 of 4".

A click on a template opens a menu:

| Command | Effect |
|---|---|
| **Apply to This Page** | replaces the objects on the current page with a page of the template. If there are several pages, choose the page (for example the back of a flyer) in the submenu. If the template has a different size, it is fitted and centered |
| **Insert as New Page** | inserts a chosen page or **All … pages** of the template after the current page, in the page size of your document |
| **Replace All Pages with These … …** | only for multi-page templates: the document gets all pages of the template, and the previous pages are removed. TANGENTA asks first (with **Don’t ask again**) |
| **Open as New Document** | opens the template as a new, untitled document |
| **All Pages and Similar Templates …** | opens the [detail view](#simple-vorlagen-details) |
| **Add to Favorites** | like the star on the tile |

Applying, inserting and replacing are one undo step each.

**No templates found:** If no templates are installed yet, the tab shows the folder in which TANGENTA looked instead of an empty list. **Choose Folder …** sets the template folder like **Tools > Options > Global > Templates** (see [Template folders](12-dateien.md#template-folders)); on Windows, **Install Templates with Setup …** opens the installed setup with **Change**, where you add the templates, otherwise the download page on tangenta.ch. The same appears on the [start page](#simple-start).

### Pages and similar templates {#simple-vorlagen-details}

The detail view shows a template in a large size, with all its pages:

1. Under **Pages**, click the page you need. The large preview shows it.
2. Choose the command: **Apply Page … to This Page**, **Insert Page … as New Page**, **Insert All … Pages**, **Replace All Pages with These … …** or **Open as New Document**.
3. The star at the top right adds the template to the favorites.

Under **Similar Templates** are templates of the same category, with the same main color or in the same format; a click shows their details. **‹ Templates** takes you back to the list.

> **Tip:** You can already see in the list what a multi-page template contains: let the mouse pointer rest on the tile, and it flips through its pages ("2 of 8").

## Layouts {#simple-layouts}

The **Layouts** tab sets up the current page with a basic layout: photo fields, texts and color areas, matching the portrait, landscape or square format of the page. The thumbnails show each layout in the format of your page and in the colors and fonts of the document; the gray fields with a gradient stand for photos.

- **Clicking** sets up the current page, and so does **dragging** onto the page. This is a single undo step.
- If there is already something on the page, TANGENTA asks: **Add Layout** keeps the existing objects, **Replace Page** removes them (a locked [background](#simple-elemente-backgrounds) stays), **Cancel** changes nothing. With **Don’t ask again**, your answer applies from then on; **Ask Again** at the bottom of the tab turns the question back on.
- **Inserting photos:** Drag a photo from [Photos](#simple-fotos), [Image Search](#simple-bildersuche) or File Explorer onto a field with "Drag a photo here". A double-click moves the photo within the field.
- **Changing texts:** The texts are sample texts in the document's fonts (with a CI package, in its paragraph styles). A double-click selects the text; then simply start typing.
- **Search:** The field at the top finds layouts by name, kind and occasion, for example "3 photos", "full-bleed", "quote", "business card" or "QR-bill".
- The star on a tile adds a layout to the **Favorites**; **Recently Used** shows the layouts you applied most recently.

Each group shows the most important layouts; **Show all ›** opens the whole group, **‹ Layouts** takes you back. "Full-bleed" means that the photo extends to the edge of the sheet (into the bleed), so no white edge remains after trimming.

### Layouts in “Advanced” {#dlg-insert-layout}

In “Advanced” and in the perspectives for switchers, **Insert > Layout …** opens the same layouts in the **Insert Layout** dialog: search, groups, favourites and “Recently used” as in the tab. A click places the layout on the current page and closes the dialog; if the page already contains something, TANGENTA asks as described above. **Close** ends the dialog without changes. To fill a photo field, select it and choose **Insert > Image from File …**. The layout also places green guidelines on the edges of its fields: photos, texts and your own objects snap to them with **Snap To > Guidelines**, even after you have moved or deleted a field. The lines belong to the layout: when a new layout replaces the page, they go with it, and **Undo** takes back the layout and its lines together. Your own guidelines stay.

### Photo Collage and Grid {#simple-layouts-photos}

One to sixteen photo fields: one large photo, two side by side or one above the other, a large one on the left or right with two next to it, three columns, a large photo with a strip or small photos around it, a mosaic, a pinwheel of five fields, a staircase of three photos, two offset portrait photos, three round photos, grids with four to sixteen fields and three or four tilted Polaroids. Many are also available full-bleed. The gap between the fields is the same everywhere.

### Photo and Text {#simple-layouts-phototext}

A photo with a title and text: photo at the top and text below, photo on the left and text on the right, a full-page photo with a title box, a photo with a caption, two photos with a title, three photos each with a text, a round photo with text, a magazine page with two text columns, a Swiss grid with a side column, a portrait with a round photo, a Polaroid with text, a gallery photo with lots of white space, a photo strip, an offset title box on the photo and text between two photos. Also a wide photo with two text columns, two photos side by side with text below, a photo bleeding off the right edge, three photos one above the other, a round photo with centered text, two photos with a caption, a photo bleeding off the bottom edge, a photo with a quote, a photo with a bulleted list and two photos diagonally with texts.

### Text {#simple-layouts-text}

Pages with text only: title and subtitle, title and text, title with two or three columns, a quote, a list and a program with times (a tab between the time and the program item). Also asymmetric pages with a side column, large type, questions and answers, three numbered steps, two articles one above the other, two lists compared and a title at the bottom with lots of white space. New are a title with four columns, a notice with date and place, a chapter opening with a large initial, an information sheet with a box, questions on the left and answers on the right, a poem in a narrow column, a table of contents, three sections with subheadings, a weekly plan and a contact sheet with four fields.

### With Color Block {#simple-layouts-color}

Layouts with an area in the main color of the document (with a CI package, its brand color): color band at the top, photo with a color band at the bottom, half photo and half color, color area on the left, an invitation card on a softly tinted background, a photo on a color area, a quote between two photos, a photo on an offset color area, a narrow color stripe, a title box in the middle of the photo, a colored frame, a color corner, a checkerboard of photos and color areas, three color cards, a color label and a color band across the photo. Also a staircase of color areas over the photo, a grid of photos and color, a color column between two photos, a frame of color bars, three color bands at the top, a dark area with a photo, two photos above a color area, two color areas next to the photo, a small photo on a large color area, a title box at the top left on the photo, a photo between two color areas, three photos above a color stripe, a quote on color, four color stripes at the edge and a dark area with two text columns. The texts on the color area are light. You change the color as for any object in the [context bar](#simple-context).

### Layouts by Occasion {#simple-layouts-occasions}

Further categories set up a page for a specific purpose: **Flyer**, **Poster**, **Invitation**, **Greeting Card**, **Business Card**, **Letter**, **Invoice and Quote**, **Menu**, **Social Media** and **Presentation**. They are arrangements of placeholders, not finished templates: photo fields, sample texts, lines and color areas within the type area, with a margin to the edge. Each category offers 18 to 31 different arrangements, for example Swiss grid, magazine title, split pages, color frames, Polaroids and round photos, price lists, programs with times, voucher, invoice by time spent, payment reminder, delivery note, festive menu, team and timeline slides, folded cards, cards with a photo pocket, business cards with a photo or a color corner, letters with a logo field or a side column, key figure, milestone and package slides.

- Each layout is meant for certain formats, such as "Business card 85 × 55 mm" or "Slide 16:9 or 4:3"; the tooltip of the tile names them. The layouts for the orientation of your page (portrait, landscape, square) come first in each category. They still adapt to other formats.
- **Letter** and **Invoice and Quote** place the address according to the Swiss standard (SN 010130) on the right in the window of a C5/C6 envelope: 118 mm from the left and 50 mm from the top edge. **Invoice with QR-bill** adds the payment part with receipt at the bottom (210 × 105 mm), with payee, currency and language from **Tools › Options › Global › QR-bill**; the other fields end above it. On a page smaller than A4 portrait, the payment part is left out.
- Colors and fonts follow the document style (color roles in the **Brand** tab) or the CI package.
- All texts are marked as sample text: [Check Before Printing](#simple-print-check) reports them until you change them.

## Elements {#simple-elemente}

The **Elements** tab contains everything you need for designing. At the top is a search field, followed by the sections **Shapes**, **Lines**, **Strokes and Accents**, **Graphics**, **AI Images** (see [Generate Image with AI](#simple-elemente-ai)), **Icons**, **Badges and Stickers**, **Frames and Grids**, **Tables**, **Charts**, **Backgrounds**, **Mockups** and **More**. Each section shows the most important elements; **Show all ›** opens the whole section, **‹ Elements** takes you back to the overview.

Click an element and it goes in the middle of the visible page; drag it and it goes where you release it. The colors follow the document: if a CI package is linked, TANGENTA uses its main color. Change the color afterwards in the [context bar](#simple-context).

**Favorites and recently used:** The star that appears at the top right of a tile when you hover over it adds the element to the **Favorites**; they are at the top of the tab. Below them, **Recently Used** shows the elements you inserted most recently.

**Search:** Type into the field **Search shapes, icons, stickers …**. The results are sorted by kind, the best first. The names are searched in English and German, also without umlauts: "phone", "Telefon", "arrow", "heart" or "sale". In an open section, the field **Search in “…”** searches only there. If the search finds nothing, the tab suggests **Generate Image with AI: “…”**: a click opens the dialog with the search term as the description (see [Generate Image with AI](#simple-elemente-ai)).

### Shapes {#simple-elemente-shapes}

About 290 shapes in 16 groups: **Basic Shapes**, **Polygons** (pentagon to dodecagon, also rounded), **Stars and Seals** (4 to 24 points, bursts, scalloped and wavy seals, rosettes), **Arrows** (block, angled, curved, circular and U-turn arrows), **Flowchart**, **Speech Bubbles**, **Clouds**, **Hearts**, **Banners and Ribbons**, **Drops**, **Gears**, **Asterisks**, **Flowers and Organic Shapes**, **Abstract Shapes**, **Crosses and Plus Signs** and **Outline Shapes**.

**Show all ›** shows each group in a row; **All … ›** next to the group name opens the whole group, **‹ Shapes** takes you back to all groups. The search finds shapes in English and German, also by the name of the group: "gear", "Zahnrad", "cloud", "seal", "flowchart".

Shapes remain editable. Polygons and stars keep their corners and points, rectangles their corners (**Corners** in the context bar), speech bubbles and arrows from the perfect shapes their handle; all others are curves. Every shape comes in the main color of the document; change the color in the context bar under **Fill**, all other properties under **More …**. You also find the perfect shapes in the [Perfect Shapes](03-werkzeuge.md#tool-shapes) tool.

### Lines {#simple-elemente-lines}

| Group | Elements |
|---|---|
| **Lines** | solid, dashed (short, long), dotted, dash-dot, thick, hairline, double line |
| **Lines with Arrows** | filled and open heads, slim head, barbed head, double head, half head, dashed and dotted arrows |
| **Line Ends** | dots, rings, squares and diamonds (filled and open), dimension line, dot and arrow |
| **Curved and Angled** | curved line and curved arrow, arc, elbow and step arrow, wavy and zigzag line, loop arrow |
| **Hand-Drawn Lines** | brush underlines, fine hairlines, pencil and chalk strokes, squiggle lines, upswing strokes, staggered strokes, swooshes, dividers and ornamental lines (also with a loop in the middle) |

The hand-drawn lines are the same as under [Strokes and Accents](#simple-elemente-strokes); the overview of lines shows four of them in the second row.

If a line is selected, the [context bar](#simple-context) shows the **Dash Type** and **Line Ends** buttons next to **Color** and **Width**. At the top, **Line Ends** offers the quick choice (no arrow, arrow at the end, at the start, at both ends), below it all line ends for **Start** and **End** separately: open and filled arrows, circle, ring, square, diamond (filled and open), bar and dot. This applies to every line, including one you have drawn yourself.

### Strokes and Accents {#simple-elemente-strokes}

About 135 strokes that look as if drawn by hand: **Underlines** (including fine hairlines, squiggle lines, upswing strokes and staggered strokes), **Brush Strokes and Swooshes**, **Dividers and Ornamental Lines**, **Hand-Drawn Arrows**, **Circles and Marks** (circled, checked, exclamation marks, sparks) and **Brackets and Frames**. Plus the brush strokes with an artistic stroke: Brush Stroke, Underline, Swoosh, Circled, Highlighter and Brush Wave.

A stroke is a filled area: you recolor it in the context bar under **Fill**, and it grows along when you enlarge it.

> **Tip:** "Circled" and "Highlighter" make a word stand out on a poster: drag the stroke over the word and put it behind the text with **Position > Send Backward** (or with the right mouse button: **Layer > Send Backward**).

### Graphics {#simple-elemente-graphics}

More than 9000 colorful graphics from three free collections: smileys, hearts, people and gestures, animals, plants, food and drinks, vehicles, music, office and technology, symbols, flags and the logos of well-known brands. **Show all ›** shows them sorted by theme, each with a row of examples and its own **Show all ›**. In addition, there are themes for occasions: **Holidays and Celebrations**, **Christmas and Winter**, **Easter and Spring**, **Carnival and Party**, **Switzerland and Swiss National Day** and **School and Learning**.

In a theme, choose the style at the top:

| Style | Look | Collection |
|---|---|---|
| **3D** | soft gradients, light and shadow | Microsoft Fluent Emoji (MIT license) |
| **Drawn** | clear colors with a black outline, as if drawn | OpenMoji (CC BY-SA 4.0) |
| **Flat** | clear colors without an outline | Microsoft Fluent Emoji (MIT license) |
| **Logos** | logos of social media and brands in the brand color | Simple Icons (CC0) |

Search in English or German for what the graphic shows: "heart", "cat", "pizza", "gift", "Christmas tree", "Hund" or "Switzerland" for the Swiss flag. You find logos by the name of the brand, such as "Instagram", "WhatsApp" or "YouTube".

A graphic is placed on the page as vector objects with its own colors: it stays sharp when enlarged and prints cleanly. Outlines and soft highlights grow along when you insert it. A logo is a single shape in the color of the brand; change it like any shape with **Fill**.

#### Changing colors {#simple-graphics-colors}

If you select a multicolored graphic, the context bar shows the **Change Colors** button with the main colors of the graphic instead of **Fill**. A click opens the individual colors; click one and choose the new color. Lighter and darker shades of the same color (shading and gradients) change along with it; the other colors stay. You can take back every change with **Undo**. This also applies to other groups made of several colors.

> **Note on the licenses:** You may use the graphics freely, also for printed matter you sell. Anyone who passes on a graphic from OpenMoji names the source, for example "Graphic: OpenMoji, CC BY-SA 4.0". Logos are trademarks of their owners: use them only where the brand is meant (such as "Follow us on Instagram") and observe the brand's guidelines. The license texts are included with the program (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

The graphics are stored in a separate file next to the program (graphics/graphics.pack, about 11 MB). If it is missing, the section shows a note; then repair the installation.

### Generate Image with AI {#simple-elemente-ai}

If there is no suitable photo and no graphic, an AI paints an image from your description: a photo, an illustration, a watercolor or a flat graphic.

How to open the **Generate Image with AI** dialog:

| Where | What |
|---|---|
| **Elements** tab, **AI Images** section (after the graphics) | the large **Generate Image with AI …** button; the two examples below it open the dialog with that sentence |
| Search in the **Elements** tab or [Image Search](#simple-bildersuche) without results | **Generate Image with AI: “…”** with the search term as the description |
| [AI](#simple-ki) tab | **Generate Image with AI** |
| [Context bar](#simple-context) of an empty photo frame | **AI Image …**: the image is created right away in the aspect ratio of the frame |

1. Describe what the image should show, for example "mountain lake with an Alpine panorama in autumn".
2. Click a **Style**: **Photo**, **Illustration**, **Watercolor**, **Flat**, **3D**, **Drawing**, **Oil Painting** or **Comic**.
3. The **Aspect ratio** is already chosen to fit: like the selected photo frame, like the selected image, otherwise like the page. Under **Variants**, choose 1, 2, 3 or 4 images.
4. Click **Generate Images** and then the best variant.
5. **Insert** places it in the middle of the page (filling the page in the aspect ratio of the page), **Place in Frame** puts it into the selected photo frame, **Replace Image** puts it in place of the selected image. This is one undo step.

Above the button, the dialog says which provider your description goes to; billing is by usage there, and each variant is a separate image. This needs AI access to OpenAI or Google Gemini with an API key; if it is missing, **Set Up AI …** leads to the options.

> **For print:** An image from the AI has about 1000 to 1500 pixels, about 125 dpi on an A4 flyer. Leave **Then increase the resolution for print** checked: after inserting, [Increase Resolution](08-bitmaps.md#dlg-ai-upscale) opens with the new image and upscales it to 300 dpi on your computer at no cost.

Origin and description are then in the name of the image (**Layers** tab), the description also as alt text. All settings in detail: [Generate Image with AI](08-bitmaps.md#dlg-ai-generate).

### Icons {#simple-elemente-icons}

More than 5000 icons from the free collection **Tabler Icons** (MIT license): phone, mail, location, clock, calendar, person, house, car, heart, arrows and many more. In **Show all ›**, choose **Outline** (lines) or **Filled** at the top and a category under **All categories**.

An icon is placed on the page as vector curves, in the text color of the document or the CI color. If you enlarge an outline icon, the stroke width grows with it, so the icon keeps its look.

> **Tip:** Search for what the icon shows, not for its purpose: "phone" instead of "contact", "map pin" or "map" for an address.

### Badges and stickers {#simple-elemente-stickers}

Around 90 ready-made eye-catchers for posters and flyers, sorted into groups: **Seals and quality** ("New", "Guarantee", "Tested", "Premium", "Organic"), **Ribbons and corners** (swallowtail ribbon, arched ribbon, pennant, bookmark), **Labels and tags** (price tag, gift tag, name tag, ticket), **Notices and signs**, **Stamps** ("Paid", "Done", "Original", "Sample", "Draft"), **Prices and promotions** ("Sale", "−30%", "2 for 1", "Black Week", "Free Shipping"), **Speech bubbles and social** ("Hello!", "Like", "Live", "Subscribe"), **Occasions and seasons** (anniversary 10, 25 and 50 years, New Year, Easter, autumn, winter, Christmas, "Newly Opened") and **Ratings and awards** (5 stars, medals for 1st to 3rd place, trophy, "Winner", "Test Winner").

A sticker is a group of shapes and text. Change the text with a double-click and the color in the context bar. The texts appear in the language of the user interface.

### Frames and grids {#simple-elemente-frames}

**Photo frames** are empty frames for a photo, about 340 in eleven groups:

| Group | Frames |
|---|---|
| **Basic Shapes** | circle, square, rounded, oval, arch, hexagon, star, heart, triangle, diamond, capsule, drop, cloud, speech bubble, seal, shield, ticket; also squircle, soft shapes, arch and double arch with a border, pennant, slanted, wave at the top, pebble and bean … |
| **Film and Photo** | Polaroid, instant photo landscape and stacked, film strip, negative, slide, photo strip, print with a white border, photo corners, postage stamp, contact sheet, mat, wooden picture frame, ID card, photo on a clip |
| **Devices** | phone (also landscape and with a button), tablet, laptop, monitor, monitor with a chin, watch, browser window, TV: the screen is the frame, handheld console, digital camera, tablet with a keyboard, screen on a tripod |
| **Paper** | torn paper, paper strip, photo with tape, curled corner, dog-ear, note with a pin, paper stack, deckle edge, paper with a wavy and a zigzag edge, photo with a pushpin, photo in an envelope |
| **Flowers**, **Paint Splashes** | blossoms, cloverleaf, quatrefoil; organic shapes with a splash of paint in the main or secondary color behind them |
| **Retro** | ornamental frames, oval and with arches, Art Deco, double frame, cartouche, window arch, dot wreath, vintage label, rays, wavy edge, rainbow, stripes, checkerboard, TV, camera and cassette |
| **Celebrations and occasions** | Christmas bauble, spiked star, heart with a border, double heart, Easter egg, gift tag, wreath, balloon, bunting, Christmas tree, bow |
| **Collages** | several photo frames in one shape: diagonally split, circles, honeycomb, row of arches, mixed shapes, triangles, magazine and staircase |
| **Letters**, **Numbers** | A to Z and 0 to 9 in a bold font: the photo fills the character |

Ornaments, paint splashes and device colors are part of the frame: select it and change the color in the context bar. An empty frame shows "Drag a photo here".

**Grids and Collages** divide the page into 2 to 25 fields, about 165 arrangements sorted by the number of fields: even grids, one large field with small ones next to it, mosaics and pinwheels, for example "Grid: 2 × 2" or "Grid: 5 Cells, Variant 3". The grid fills the page within the margins, with a small gap between the fields. Each field is a photo frame. You find whole pages with text and images under [Templates](#simple-vorlagen).

How a photo gets into the frame:

- Drag a photo from the **Photos** tab, from File Explorer or from the desktop onto the frame.
- Or select the frame and then click a photo in the **Photos** tab.

The photo fills the frame and is centered. A double-click on the frame selects the photo inside it: now move or enlarge it until the right section is visible. Technically, the frame is a [SuperClip](07-effekte.md#superclip).

### Tables {#simple-elemente-tables}

Almost 60 ready-designed tables, sorted by purpose. Each has a colored header, many also have stripes, colored labels, merged cells across several rows or columns, a header on two levels or a highlighted total row. Simply replace the sample texts with your own.

| Group | Tables |
|---|---|
| **Basics** | empty tables in six styles: Header and Lines, Banded, Plain, Title and Header, Rounded, With Border |
| **Tracking** | Inventory (with images), Contact List, Leads, Orders, Member List |
| **Calculation** | Budget, Cost Table, Invoice Items (with VAT), Savings Plan, Expense Report, Quote with Discount, Quarterly Report, Annual Budget, Club Treasury, Inventory with Value, Key Figures with Previous Year, Logbook, Membership Fees, Time Tracking, Timesheet, Payslip, Target vs. Actual |
| **Tasks** | Task Tracker, Checklist, Project Plan, Plan an Event |
| **Planning** | Weekly Plan, Daily Schedule, Timetable, Meal Plan, Shift Schedule, Monthly Calendar, Assignment Plan with Blocks, Schedule with Bars, Conference Program, Timetable with Double Lessons |
| **Education** | Attendance List, Grade List, Homework, Report Card with Average |
| **Pricing** | Price List, Compare Plans, Drinks Menu, Packages, Price List with Groups, Comparison with Checkmarks |
| **Styled** | Ranking, Nutrition Facts, Project Costs by Phase, Key Figure Cards, Utilization (color scale), Game Night |

- **Changing text:** Double-click in a cell and type, as with any [table](03-werkzeuge.md#tool-table).
- **Merged cells:** Quarterly Report, Timesheet and Target vs. Actual have a header on two levels; Annual Budget, Report Card and Project Costs group rows together; Timetable, Assignment Plan and Schedule show double lessons, shifts and bars as one cell. You merge further cells as in any [table](03-werkzeuge.md#tool-table) with **Merge Cells** in the **Table** menu.
- **Totals calculate themselves:** Budget, Cost Table, Invoice Items, Quote (discount, VAT 8.1% and total), Quarterly Report, Inventory, Key Figures, Time Tracking, Payslip, Ranking, Savings Plan, Expense Report and Grade List contain formulas such as `=SUMME(B3:B7)` or `=MITTELWERT(B3:D3)` (the German names of SUM and AVERAGE). If you change a number, the total is correct right away. Amounts appear as currency, for example "CHF 2’000.00". Numbers and currency follow the Windows region settings, not the user interface language: with the region set to Germany, the same amount reads "2.000,00 €". The currency is the euro or the US dollar where the region uses it, otherwise Swiss francs.
- **Labels:** Statuses such as "Done", "In Progress" or "Open" and categories are on a colored tag. Type the text as usual; the color of the tag is the fill color of the cell.
- **Image cells:** In the Inventory, the **Image** column shows empty image fields. Drag a photo onto one, or select the table and click a photo in the **Photos** tab: it fills the next empty field.

**Changing the style:** If a table is selected, the [context bar](#simple-context) shows **Style**, **Color** and **Lines**.

| Button | Effect |
|---|---|
| **Style** | **Lines**, **Banded**, **Bands and Lines**, **Rounded**, **Frame**, **Grid**, **Header Line Only** or **Plain (No Color)**; below them, turn **Title Row**, **Header Row**, **Banded Rows**, **Total Row**, **Highlight First Column** and **Round corners** on and off; **Accent Color …** |
| **Color** | the accent color: title and header strong, stripes and total row lightly tinted |
| **Lines** | color of the lines between the rows |

A different style only changes the look; title, header and total row stay. New rows take on the style right away. A color of your own that you give a cell takes precedence over the style. If a CI package is linked, new tables come in the main color of the CI. In "Advanced", you find the same menu under **Table Style** in the property bar.

### Charts {#simple-elemente-charts}

A gallery with templates in six groups. Each template is a real chart with matching sample data:

| Group | Templates |
|---|---|
| **Columns and Bars** | Column, Bar, Clustered Columns, Clustered Bars, Stacked Columns, Stacked Bars, 100% Stacked Columns, 100% Stacked Bars |
| **Lines** | Line, Line with Dots, Multiple Lines, Smooth Lines |
| **Pie and Donut** | Pie, Donut, Half Donut, Semicircle |
| **Areas** | Area, Stacked Areas, Smooth Area |
| **Progress** | Progress, Progress Bar, Gauge |
| **3D** | 31 templates: Columns 3D (single, clustered, stacked, 100%), Cylinders (single, clustered, stacked), Cones and Pyramids (single, stacked), Bars 3D (single, clustered, stacked, 100%), Bars as Cylinders, Cones or Pyramids, Pie 3D (also pulled out and highlighted), Donut 3D (also pulled out), Half Donut 3D, Semicircle 3D, Areas 3D (one behind the other, stacked, 100%, smooth), Lines 3D (also smooth) |

- A click inserts the chart in the middle of the visible page; dragging places it where you release it.
- **Add Data** (at the top in **Show all ›**) opens [Chart data](04-objekte.md#dlg-chart): choose the type and type in your own numbers or paste them from Excel and Calc.
- Change the numbers of an inserted chart with **Edit Data …** in the context bar or by double-clicking the chart.
- **100%** shows the shares per category: every column reaches 100%. **Half Donut**, **Semicircle** and **Gauge** draw only half of the circle, from the left over the top to the right.
- **3D** shows columns and bars as solids in front of a floor and a back wall, pie and donut tilted with a side wall, areas and lines as ribbons one behind the other. The labels stay flat and easy to read. Any chart (except progress) can also be shown in 3D afterwards with **3D** in the context bar: there you also choose the body shape (cuboid, cylinder, cone, pyramid), the tilt and, for pie and donut, **Pull out slices**.

Everything else is described under [Charts](04-objekte.md#charts) and [Chart data](04-objekte.md#dlg-chart).

### Backgrounds {#simple-elemente-backgrounds}

One click puts a background on the current page: **Colors** (first the colors of the document or the CI, then 66 light, medium and dark base tones), **Gradients** (including "Gradient in the main color" and "Main and secondary color gradient", plus over 70 coordinated gradients and radial glows) and 36 **Patterns** such as dots, stripes, checks, diamonds and waves: some subtle in the main color of the document, others in fixed color worlds such as Sand, Sage, Sky, Rosé, Night or Chalk.

- The background covers the whole page including the bleed.
- It lies at the very bottom on the layer "Background" and is locked. This way you do not move it by accident when you click on the page.
- Another background replaces the previous one. The tile of the current background is marked as long as you have not changed it.
- **Remove Background** (first entry) takes it away again.

**Adjusting the background:** Click a spot on the page where only the background lies. It is then selected: a colored frame around the page shows it. It stays locked: the arrow keys do not move it, and dragging draws a selection frame as usual. The [context bar](#simple-context) now shows the **Background** group:

| Button | Effect |
|---|---|
| **Color** | for a color: the color of the background; under **Gradients** also a gradient |
| **Color 1**, **Color 2**, **Direction** | for a gradient: its two colors and the direction (**From top**, **Diagonal**, **From left**, **Radial**); under **Gradients** another gradient |
| **Pattern**, **Base**, **Size** | for a pattern: the color of the pattern, the base color behind it and the size of the tile |
| **Transparency** | as for other objects, 0 % = opaque |
| **Change …** | opens **Elements › Backgrounds**; a click on a tile replaces it, and it stays selected |
| **Detach** | turns it into an ordinary object in the same place, at the very bottom of the page. Afterwards it can be moved, scaled and rotated |
| **Remove** | takes it away (also with `Del`) |

Every change is an undo step. `Esc` or a click on another object ends the selection. The [context menu](#simple-contextmenu) of an empty spot also offers **Edit Background** and **Remove Background**. Recoloring via the [Brand](#simple-marke-styles) still works.

### Mockups {#simple-elemente-mockups}

A **mockup** shows your design on a photo: the flyer in two hands, the business card between fingers, the poster in a frame on the wall, the website on the laptop, the label on the mug. This way you and your customers see how the printed result will look before it goes to the print shop.

The photos are sorted into groups:

| Group | Photos |
|---|---|
| **Print** (27) | flyer in hands, in front of a light wall, on the desk, in the old town, as a stack and on the pinboard; A4 sheet; postcards; business cards between fingers, upright, as a stack and front and back; greeting card; invitation with envelope; book; magazine; brochure; notebook; menu; letterhead with envelope; wall calendar; round and square stickers; admission ticket; instant photo |
| **Devices** (17) | laptop, smartphone (in the hand, with a thumb, landscape, on the desk, two side by side), tablet, monitor, TV, smartwatch, laptop and smartphone together |
| **Clothing and Bags** (12) | T-shirt (white, black, on a hanger, worn), hoodie, sweatshirt, tote bag, paper bag, apron |
| **Packaging** (15) | mug, mug in hands, honey jar, wine bottle, cosmetics bottle, can, candle jar, coffee cup (the design follows the curve); coffee bag, shipping box, product box (front and side), pizza box, gift box, label on the lid, tube |
| **Wall and Frames** (16) | poster in a frame, with tape, on a brick wall and with wooden hangers; picture frame; canvas; three frames; billboard; bus stop; shop window; roll-up; sidewalk sign; door sign |

**Inserting:** Click a photo. After the current page, TANGENTA creates a new page "Mockup" in the size of the photo and places the photo on it. Your page lies in the area of the photo, distorted in perspective and with the light of the photo: shadows and highlights stay, fingers and tape lie over the design. If the photo has several areas (for example the front and back of two business cards), the second area shows the next page.

- If objects are selected when you click, the mockup shows only these objects, for example a logo.
- If you drag a photo onto the page, it goes to that spot on the current page instead of onto a new page.
- If a mockup is selected, a click on another photo only changes the photo; what it shows stays. If the mockup is alone on its page, the page takes the proportions of the new photo (same long side); otherwise the new photo fits into the area of the old one.

**It stays live:** If you change your page, the mockup changes along with it right away. A mockup is saved with the document and is included in full resolution when you download as PDF or image. The quickest way to get an image of the mockup is to download the "Mockup" page as PNG or JPG.

In the context bar of a mockup:

| Button | Effect |
|---|---|
| **Shows: page …** | which page lies in the area (with several areas, the first one; the others show the following pages) |
| **Fill** / **Show Whole** | Fill covers the area completely and cuts off what extends beyond it; Show Whole shows the whole page with a white border |
| **Change Photo** | another photo, same page |
| **Convert to Image** | the mockup becomes an ordinary photo and no longer changes with the design |

> **Tip:** If the page format matches the photo (A5 portrait for the flyer, 85 × 55 mm for the business card), the design is shown without a border and without bleed. Otherwise, choose **Show Whole**.

The photos were created for TANGENTA with an image AI; they show no real people and no brands. They are stored in the file "mockups.tgm" next to the program. If it is missing, the section shows a note; mockups you have already inserted are kept, because the photo and the areas are stored in the document.

#### Insert Mockup (Advanced) {#dlg-mockup}

In "Advanced", **Insert > Mockup …** opens the same catalog as a dialog: at the top the group and a search field, below them the photos. Under **The mockup shows:**, choose a page or the selected objects; with **On a new page after the current one (in the size of the photo)**, you decide whether the mockup gets its own page or goes in the middle of the current page. A double-click on a photo inserts it right away.

In the property bar of a mockup, you find the same settings as in the context bar of "Simple": which page each area shows, **Fill** or **Show Whole**, **Change Photo …** and **Convert to Image**. Like any object, a mockup can be moved, scaled, rotated and given transparency or a shadow.

### More {#simple-elemente-more}

The four elements appear as tiles with a real preview and their name below. A click works as follows:

| Element | Effect |
|---|---|
| **Table** | 3 × 3 cells in the middle of the page, see [Table](03-werkzeuge.md#tool-table) |
| **QR code** | web address, contact or text as a QR code, see [QR code](07-effekte.md#dlg-qrcode) |
| **QR-bill** | Swiss payment slip with QR code, see [Swiss QR-bill](07-effekte.md#dlg-qrbill) |
| **Barcode** | EAN-13 and others; change the content in the context bar, see [Barcode](07-effekte.md#barcode) |

## Text {#simple-text}

| Button | Effect |
|---|---|
| **Add a Heading** | large title |
| **Add a Subtitle** | medium size |
| **Add Body Text** | normal text for further details |

The new text goes in the middle of the page as a **text field** and is selected. Double-click the text to edit it. Change font, size, color and alignment in the [context bar](#simple-context).

### The text field {#simple-textfeld}

A text field wraps the text at its width, like a paragraph in a letter:

- **Typing:** If a line gets too long, the text wraps and the field becomes taller. If you delete text, it becomes shorter again.
- **Changing the width:** Drag the handle on the left or right. The text wraps anew; the letters stay as they are.
- **Larger or smaller:** Drag a corner handle. The field grows together with the font, without being distorted.
- **Rotating:** Drag the round [rotation handle](#simple-handles) below the field.

A new text field is as wide as its sample text; with the letter `T`, it is at least half as wide as the page. If your text gets longer, drag the field wider by its side handle.

Texts from older documents and from some templates do not wrap (artistic text): each line is as long as its text. If you drag a side handle there, the text becomes a text field of this width, with the same font and size. A double-click edits both kinds in the same way.

Other templates have text frames with a fixed height. If you change their text in "Simple", the frame becomes a text field and grows along with the text; this way no text disappears at the bottom of the frame. Frames with several columns and linked frames keep their fixed height.

> **Tip:** In "Advanced", a text field is a paragraph text frame whose height follows the text, see [Text fields with automatic height](06-text.md#text-autoheight).

If the document has a CI package, the texts take its paragraph styles (title, subtitle, body text). Under **Document paragraph styles**, all paragraph styles are shown as samples: a click gives the selected text this style; if no text is selected, it inserts a new text in this style.

> **Tip:** The `T` key inserts a text right away, see [Letters T, R, C and L](#simple-letters).

### Font Combinations {#simple-text-combos}

Under **Font Combinations** are about 100 ready-made text designs. Each one is a group of texts in two or three matching fonts, sometimes with a line, a frame, a label or a color band. They are sorted into categories; each category shows four designs, **Show all ›** shows the whole category and **‹ All Combinations** goes back.

| Category | Examples |
|---|---|
| **Titles and Subheadings** | Headline with Subheading, Title with Bar, Tag or Highlighter, Chapter, big number |
| **Sales and Discounts** | Triple Sale, Big Percent, Sale Button, Sale Ribbon, Black Week, Clearance, Discount Tag |
| **Prices and promotions** | Price, Price Tag, Price in a Circle, 2 for 1, New Collection, Free Delivery, Voucher |
| **Occasions and Events** | Summer Party, Festival, Opening, Concert, Farmers’ Market, Pool Party, Game Night, Book Reading |
| **Invitations and Save the Date** | Invitation, You’re Invited, Save the Date with frame or date, dinner, birthday, Wedding |
| **Quotes and Notices** | Quote, Framed Quote, Saying, Did you know?, Fact in Numbers, Important Notice, Handwritten Note |
| **Menus** | Today’s Menu, Coffee Menu, Dishes with Prices, Lunch Menu, Brunch, Happy Hour, Pizza, Desserts |
| **Opening Hours and Info** | Opening Hours (also as a table), Open, Closed for Vacation, Contact, Address, Reservation, Wi-Fi, We’re Hiring |
| **Labels** | Homemade, Jar Label, Natural Seal, Handmade, New, Craft Label, Limited, Gift Tag, Vegan |
| **Greetings and Holidays** | Welcome, Thank you, Merry Christmas, Happy New Year |

All texts are sample texts: as long as you do not change one, [Check Before Printing](#simple-print-check) reports it.

- **Clicking** inserts the design in the middle of the page, at most three fifths as wide as the page. **Dragging** places it where you release it. Both are one undo step.
- **Changing text:** Double-click a text in the group and type your own.
- **Colors:** The designs come in the colors of the document (CI package or [color palette](#simple-marke-styles)); change them afterwards with **Change Colors** in the context bar.
- **Fonts:** By default, each design uses free fonts that come with TANGENTA. If the document has a CI package or a [branding](#simple-marke-brandings), the **In the CI fonts** or **In the document fonts** switch appears above the designs: when it is on, titles come in the title font and the other texts in the text font. If the CI does not allow other fonts, the switch is always on.

If one of the intended fonts is missing on your computer, TANGENTA uses a similar one that is installed. Under **Tools > Install fonts …**, you add the fonts included with TANGENTA.

## Photos {#simple-fotos}

The **Photos** tab is for your own images:

- **Insert Image …** chooses an image file on your computer. If a photo frame is selected, the image goes into that frame; if nothing is selected and the page has exactly one empty photo frame, it goes there.
- Drag images from File Explorer onto the field **Drag your own images here or directly onto the page**, or straight onto the page or onto a photo frame.
- **Images in the Document** shows the images that are already in the document (those of the current page first). A click inserts an image again; dragging places it at that spot or into a photo frame. If a photo frame is selected, the image goes into the frame.
- **Search Images on the Internet ›** opens the [Image Search](#simple-bildersuche) tab.

## Image Search {#simple-bildersuche}

The **Image Search** tab contains the complete [Image Search](10-bildersuche.md#dlg-image-search): free photos and icons from Wikimedia Commons, Openverse and other archives, with author and license.

1. Type what the photo should show into the search field, for example "sunflower", and click **Search**.
2. Click a photo: it goes in the middle of the page. Or drag it to the desired place or onto a photo frame.
3. If a photo frame is selected, the clicked photo goes into the frame. A double-click shows the photo in a large view.

If the search finds nothing, **Generate Image with AI: “…”** appears below the note: the AI paints what you searched for (see [Generate Image with AI](#simple-elemente-ai)).

Under **Photos and Icons**, choose what to search for; **Sources and Licenses** shows the archives, the **free to use only** switch and the keys. **Show:** hides the results of individual archives, **Load More** fetches more results, **Resolution:** determines which version is inserted. Author and license are then in the name of the image (**Layers** tab or Object Manager) and briefly in the status bar. Some archives need a key; how to enter it is described under [Image Search](10-bildersuche.md#dlg-image-search).

> **Caution:** Many free licenses require attribution. Put the credit on your finished work as the license requires.

## Brand {#simple-marke}

The **Brand** tab shows the corporate design of your company or club from the [CI package](17-ci-projekte.md#ci-overview) the document is linked to:

| Part | Effect |
|---|---|
| **Brand colors** | One click colors the selected object. The color stays linked to the CI: if the brand color changes in the CI, it follows in the document. |
| **Fonts** | the allowed fonts; one click gives them to the selected text |
| **Logos** | one click inserts the logo |
| **Paragraph styles** | the styles of the CI, as in the Text tab |

Without a CI package, the tab begins with the **Current Style** card (see below). Below it are the colors **used in the document**: a click on a color opens the color selection, and the chosen color replaces it in the whole document, on all pages, in one undo step (like [Change Color Everywhere](#simple-color-replace)). Then come the brandings, and at the very bottom the line **Link CI Package …** (see [Linking a document to a CI](17-ci-projekte.md#dlg-ci-link)). With a CI package, its card is at the top and the **Current Style** card below it.

### Document Style {#simple-marke-styles}

The **Current Style** card shows at a glance what applies in the document: at the top the name of the branding (or **Custom Style**, with **(customized)** if you have changed a color or font afterwards), below it the five color roles and the title and text fonts, and at the bottom a small preview. With the card you change colors and fonts for the whole document at once: all pages, one click, one undo step. This way you bring a template into the colors of your club or company in seconds, even without a CI package.

The style is a state of the document and is saved with it, even if the document is still empty: if you choose a branding, a color or a font, new elements, layouts and texts come in this style right away. Older documents without a saved style show the colors and fonts that TANGENTA finds in their objects.

#### Color Roles {#simple-marke-roles}

The style has five color roles, shown as round swatches with the name below (the color value is in the tooltip):

| Role | Below the swatch | What belongs to it |
|---|---|---|
| **Primary Color** | Main | the colorful color with the largest area, for example a color band or the title |
| **Secondary Color** | Second | the next colorful color |
| **Accent** | Accent | the strongest remaining color, often small eye-catchers |
| **Background** | Back | the background color of the pages or the [background](#simple-elemente-backgrounds) |
| **Text** | Text | the color of most of the text |

A click on a swatch opens the color selection (with **More Colors …**); the new color replaces the role in the whole document. Lighter and darker shades of the same color change along with it: a soft tint of the main color becomes a soft tint of the new one. Even if no objects in the document have this role, the color applies immediately: for the background it sets the background color of the pages, for the other roles new elements, layouts and texts come in this color. A document without a style shows a calm basic color for missing roles.

#### Document Fonts {#simple-marke-fonts}

Below the color roles are the **Title font** (the largest font in the document) and the **Text font** (the font with the most characters), each written in its own font; without text in the document, the style's saved font applies. A click opens a list with a search field; the chosen font applies to all titles or to all the remaining text, the paragraph styles change along with it, in one undo step. Titles are texts that are clearly larger than the body text (at least a quarter), paragraphs with a title style and the texts "Heading" and "Subtitle" from the Text tab.

#### Brandings {#simple-marke-brandings}

A **branding** is a set of colors and fonts: a color palette of five colors, one for each role, and a font pair of title font and text font. There are about 100 brandings, sorted by category: **Professional**, **Modern**, **Elegant**, **Brochure**, **Warm**, **Cool**, **Nature**, **Playful**, **Spring**, **Summer**, **Autumn**, **Winter**, **Retro** and **Festive**. Each category shows a row of three examples; **Show all ›** shows the whole category, **‹ All Brandings** leads back. The tiles show a small page in the colors of the branding with a title in the title font.

If you hold the mouse over a branding for a moment, a large sample page appears next to the page strip: title and subtitle in the title font, a paragraph in the text font, the colored areas in the main, secondary and accent color, the background color as the page and a photo field as a placeholder. This way you see colors and fonts exactly without changing anything. The preview disappears as soon as the mouse leaves the tile.

A click applies the branding to the whole document, in one undo step. The colors recolor the document: fills, gradients, patterns, outlines, text, block shadows, tables and charts, plus the paragraph styles, the [document palette](05-fuellung-kontur.md) and the background color of the pages. If the document does not have a background yet and the background color of the palette is not white, the pages get it as their background color, so that, for example, the light text of a dark palette stays legible. If, on the other hand, the background is dark or strongly colored (such as a red poster with white text) and the palette is light, light and dark stay as they are: the background takes the main color of the palette (or its dark text color), the text takes its light background color. The fonts: all titles come in the title font, the remaining text in the text font. What counts as a title is decided by the font size on each page separately: a menu with long price lists in small type does not turn the body text of a flyer on another page into a title.

The text stays readable: if a text hardly stands out from its background after recoloring (say, a title in a light second color on white paper), it keeps its hue and becomes darker or lighter until it reads well; neutral text takes the text or background color of the palette. On a gradient, the color where the text sits counts. Light text stays light and dark text stays dark; it only switches when not even white or black is enough on its side and the other side reads clearly better. Otherwise it stays as it is, and so do text on photos and the house colors of a CI. Apart from that, **Check Before Printing …** reports no weak contrast after a branding.

The chosen branding then counts as the style of the document and is saved with it: new shapes, stickers, layouts, texts and font combinations come in its colors and fonts. The chosen branding is outlined as long as you have not customized it. A tile shown in gray needs a font that is missing on your computer; its tooltip and the note above lead to **Install fonts …**.

#### What stays {#simple-marke-keep}

Locked objects and layers keep their colors and fonts (the locked background on the layer "Background" is recolored along with the rest), and so do photos and mockups. Colors that are linked to a brand color of the CI stay connected to the CI.

With a CI package, the **CI** comes first as a branding (brand colors and fonts of the CI). If the CI does not allow other colors and fonts, only this one is offered; if it allows only one of the two, the brandings change only the permitted part.

### Colors from Photos {#simple-photo-colors}

If the document has photos, the **Colors from Photos** section shows their main colors (the photos of the current page first). A click on a color colors the selected object. **Apply as Color Palette** turns them into a palette: the strongest colors become the primary and secondary color, the lightest (lightened) becomes the background, the darkest the text color. The same photo colors are in the color selection of the context bar under **Photo colors**. To use the colors of a single photo, right-click the photo: **Use Photo Colors**.

### Change Color Everywhere {#simple-color-replace}

Replace a color of the document with another one on all pages:

1. In the **Brand** tab, click **Change Color Everywhere …**.
2. Under **Which color to replace?**, choose a color of the document.
3. Choose the new color.

Exactly this color is replaced, wherever it occurs: fills, gradient stops, patterns, outlines, text, effects and styles. The opacity stays. Locked objects and photos stay as they are. The whole change is one undo step.

It is quicker from the context bar: with an object selected, open the color selection, turn on **Change Everywhere** at the bottom and click the new color. Then not only the object gets the new color, but every place in the document that had the previous color.

If objects carry the color as a linked brand color of the CI, TANGENTA asks in the **Change Color Everywhere** window: these objects stay connected to the CI and keep their color; **Change the Rest** replaces the color everywhere else.

## AI {#simple-ki}

The **AI** tab brings the AI functions together in large buttons. A button is gray as long as nothing suitable is selected; its tooltip gives the reason.

| Button | Effect | Needs |
|---|---|---|
| **Generate Image with AI** | a new image from your description, 1 to 4 variants (see [Generate Image with AI](#simple-elemente-ai)) | AI access with an image model |
| **Draw with AI** | an image model draws the photo as a pencil, charcoal or watercolor picture | AI access with an image model |
| **Enhance Image** | optimize colors and light with AI | AI access with an image model |
| **Expand Image** | fills in the missing image up to the page edge with bleed | AI access with an image model |
| **Increase Resolution** | more pixels for printing; the size on the page stays the same | only this computer |
| **Cut Out** | removes the background, on this computer without upload | only this computer |
| **Art Strokes** | pencil, charcoal, watercolor and painting styles like Monet or Van Gogh, without the cloud | only this computer |
| **Translate Text** | translates the pages of a multilingual document (see [Multilingual documents](11-seiten-ebenen.md#languages)) | AI access |
| **AI Assistant** | work with the AI in the document: ask, change, design (see [AI Assistant](09-ki.md#docker-ai)) | AI access |

The image buttons open the simple versions of the image tools, see [Editing images](#simple-image). If no AI access is set up yet, **Set Up AI …** leads to **Tools > Options > Global > AI** (see [AI accounts](09-ki.md#dlg-ai-accounts)). For images, you need access to OpenAI or Google Gemini with an API key; the provider bills by usage. Cut Out, Increase Resolution and Art Strokes compute on your computer and cost nothing.

## Layers {#simple-ebenen}

The **Layers** tab lists the objects on the current page. The top is in front.

- **Click** an entry to select the object.
- **Drag** in the list to change the order: what you drag upwards is then in front of the other objects.
- The **eye** hides an object and shows it again. Hidden objects appear neither on screen nor in print nor in PDFs and images.
- The **lock** locks an object: it can no longer be moved or changed. This way you protect a background, for example.

If there is nothing on the page yet, the tab says so. The [Object Manager](11-seiten-ebenen.md#docker-objects) in "Advanced" offers more options.

## Letters T, R, C and L {#simple-letters}

In "Simple", a single letter immediately inserts an object in the middle of the visible page and selects it:

| Key | Inserts |
|---|---|
| `T` | a [text field](#simple-textfeld); you can start typing right away |
| `R` | a rectangle |
| `C` | a circle |
| `L` | a line |

The letters only work when you are not editing text and no input field has the cursor. When you type into a text or a field, they write as usual. In "Advanced", these letters have no such effect.

## Command Search {#simple-command-search}

The **Command Search** finds every command of TANGENTA, including those missing from the short menus of "Simple", together with the matching sections of the help. This way you get to "Fit Text to Path", "Print merge" or "Imposition", for example, without switching to "Advanced".

How to open it:

- press `/` (only in "Simple", not while you are typing into a text or a field),
- press `Ctrl+F` (in every perspective except "Adobe® InDesign®": there `Ctrl+F` searches text as usual),
- click **Search** in the [top bar](#simple-topbar) or
- choose **Help > Command Search …**.

Type what you want to do, for example "curves", "bleed" or "insert page". The results already appear as you type; accents and umlauts do not matter.

| Part of the list | Meaning |
|---|---|
| **Commands** | the name of the command, below it its menu (for example **Bitmaps**), on the right the shortcut; switches show **on** or **off** |
| gray commands | not available right now; below them is the reason, for example "Select an image first." |
| **Help** | sections of the help; a click opens the help at this spot |
| **Search the entire help: “…”** | opens the help with all pages that contain these words |

Without a search term, the list shows **Recently Used** and **Suggestions** matching the selection, for an image for example **Increase Resolution with AI …**.

Use `↑` and `↓` to choose a result, `Enter` runs it, `Esc` closes the search; a click on a result works like `Enter`. The command works exactly as it does from the menu, with its own undo step. The Command Search is also available in "Advanced" (`Ctrl+F`, **Help > Command Search …**).

## The context bar {#simple-context}

The context bar at the top shows only the essentials for what you have selected. It is the property bar of "Advanced" in a short form with large buttons.

| Selected | Buttons |
|---|---|
| nothing | **Page format** (with **Custom size**), width and height, **Portrait** and **Landscape**, **Background** (color of the pages), **Bleed:** |
| Text | **Font**, **Smaller**, font size, **Larger**, **Color**, **Bold**, **Italic**, **Alignment** (left, centered, right, justified), **Underline**, **Strikethrough**, **Capitalization**, **List**, **Spacing**, **Effects**, **Transparency**, see [Formatting text](#simple-context-text) and [Text effects](#simple-text-effects) |
| Shape, group, photo frame | **Fill**, **Outline** (width and color, **No Outline**), **Corners** (for rectangles), **Transparency**, **Mirror**; for an empty photo frame, first **AI Image …** (see [Generate Image with AI](#simple-elemente-ai)) |
| Graphic (multicolored) | **Change Colors** instead of **Fill**, see [Changing colors](#simple-graphics-colors), plus **Outline**, **Transparency** and **Mirror** |
| Line | **Color**, **Width**, **Dash Type**, **Line Ends** (also **Start** and **End** separately, see [Lines](#simple-elemente-lines)), **Transparency**, **Mirror** |
| Image | the image tools, see [Editing images](#simple-image); plus **Border**, **Transparency** and **Mirror** |
| Chart | **Type**, **Edit Data …**, **Colors**, **Legend**, show values, stacked, **3D**, **Transparency** |
| Table | **Style**, **Color**, **Lines**, **Transparency**, see [Tables](#simple-elemente-tables) |
| Page background | **Color** or **Color 1**, **Color 2** and **Direction** or **Pattern**, **Base** and **Size**, plus **Transparency**, **Change …**, **Detach** and **Remove**, see [Backgrounds](#simple-elemente-backgrounds) |

For every selection (except the background) there are also: **Position** (forward and backward, align to the page, see [Position](#simple-position)), **Format Painter** (see [Format Painter](#simple-format-painter)), **Duplicate** (`Ctrl+D`), **Delete** (`Del`), **Lock** or **Unlock** and **More …**.

If the window is narrow, the buttons show only their icon (the name is then in the tooltip), and the font field becomes narrower.

**More …** opens the full dialogs as in "Advanced", depending on the selection for example **Character and Paragraph …**, **Styles …**, **Fill …**, **Fountain Fill …**, **Outline Pen …**, **Corners …**, **Transform …** and **Object Properties …**. With nothing selected, it offers **Page Setup …**, **Background …** and **Manage Pages …**; for an image, all commands of the **Bitmaps** menu.

**Choosing colors:** A color button opens a selection with the CI's **Brand colors**, the **Document colors**, the **Photo colors** (main colors of the photos in the document, see [Colors from Photos](#simple-photo-colors)) and the **Basic colors** (40 colors: gray tones, then one hue per column in the steps light, strong, deep and dark); **None** removes the color, **More Colors …** opens the full color dialog. A brand color stays linked to the CI. For a **fill** (not for outline and text), the **Gradients** follow as under [Backgrounds](#simple-elemente-backgrounds), the first two from the colors of the document; **Show all** shows all of them. A click fills the selected objects with the gradient; its direction depends on the object. The current gradient is marked. If the previous color also occurs elsewhere in the document, the **Change Everywhere** switch appears at the bottom: when it is on, the chosen color replaces the previous one on all pages, see [Change Color Everywhere](#simple-color-replace).

**Bleed:** How far backgrounds and images may extend beyond the page edge. Print shops usually require 3 mm. The value also applies to **PDF for the print shop**.

### Formatting text {#simple-context-text}

While you are editing a text, the buttons apply to the selection or to the paragraph containing the cursor; if the text is only selected, they apply to the entire text.

| Button | Effect |
|---|---|
| **Underline**, **Strikethrough** | a line under or through the text; a second click removes it |
| **Capitalization** (aA) | **As Typed**, **UPPERCASE**, **lowercase** or **Small Caps**. Only the display changes: if you choose **As Typed** again, the text appears as you typed it |
| **List** | **No List**, **Bullets** (•) or **Numbering** (1., 2., 3. …). The numbers count across consecutive numbered paragraphs; each paragraph (`Enter`) is one item of the list |
| **Spacing** | **Letter spacing** (in thousandths of the font size, −200 to 800; 0 = normal) and **Line spacing** (50 to 300%; 100% = normal), each with a slider. You see the effect while you drag; the whole change is one undo step |
| **Transparency** | as for shapes, 0% = opaque |

### Text effects {#simple-text-effects}

For a selected text, **Effects** in the context bar opens a selection with thumbnails: each tile shows the first characters of your text in its font and color with the effect. A click applies the effect to all selected texts; below, the **Intensity** slider sets how strongly it works.

| Group | Effect | What it does |
|---|---|---|
| **Style** | **None** | removes the style effect; hollow text is filled again |
| | **Shadow** | shadow at an angle below the text; Intensity = distance and softness |
| | **Lift** | soft shadow directly below: the text floats above the page |
| | **Hollow** | only the outline of the letters in the text color; Intensity = stroke width |
| | **Outline** | colored edge around the letters, the fill stays; Intensity = edge width |
| | **Glow** | soft glow in the color of the text (for black or gray text, in the main color of the document) |
| | **Splice** | hollow letters over an offset color area |
| | **Background** | color area behind the text for emphasis; Intensity = how far it extends beyond the text |
| | **Block** | solid shadow as if cut from a block |
| **Shape** | **Straight** | removes the distortion |
| | **Arch** | text in an arch; slider to the right = around the top, to the left = around the bottom |
| | **Wave** | text in a wave |
| | **Bulge** | text higher in the middle |
| | **Perspective** | text recedes into the distance |

- A style and a shape can be combined, for example **Shadow** with **Arch**. The slider acts on the effect you clicked last; the label to its left names it.
- Each click is one undo step, and so is each drag of the slider.
- Outline, Background, Splice and Block use a color of the document that clearly stands out from the text (usually the secondary color).
- The text stays text: you keep editing it with a double-click. If you then change the text or its width a lot, click the shape again so that it fits again.
- The effects are those of "Advanced": [Drop shadow and block shadow](07-effekte.md), the outline of the text and [Envelope](07-effekte.md#docker-envelope). There you set color, direction and everything else precisely. In the PDF and in print, they look the same as on the page.

### Lines, border and mirroring {#simple-context-lines}

| Button | Effect |
|---|---|
| **Dash Type** (for lines) | solid, dashed, dotted and other line styles |
| **Line Ends** (for lines) | **No Arrow**, **Arrow at End**, **Arrow at Start**, **Arrows at Both Ends** |
| **Border** (for images) | a frame around the image: **No Border**, a width (an image without a border gets a dark gray one) and **Border Color …** |
| **Mirror** | **Mirror Horizontally** (swap left and right) or **Mirror Vertically** (swap top and bottom) |

### Position {#simple-position}

**Position** opens a pop-up with two parts. It stays open until you click next to it, so you can try out several positions one after another.

| Part | Buttons |
|---|---|
| **Layer** | **Bring to Front**, **Bring Forward**, **Send Backward**, **Send to Back**. A locked background always stays at the very bottom |
| **Align to Page** | **Left**, **Center**, **Right**, **Top**, **Middle**, **Bottom**: moves the selection to the edge of the page or to the middle of the page |

If several objects are selected, **Align to Page** moves them as a whole; their positions relative to each other stay the same. Each click is one undo step. If you want to align objects to each other or place them exactly in millimeters, switch to "Advanced" for this step (**Arrange > Align and Distribute**) or use **More … > Transform …**.

### Format Painter {#simple-format-painter}

**Format Painter** (the paint roller) gives an object the look of another one:

1. Select the object that already looks the way you want.
2. Click **Format Painter** in the context bar (or in the [context menu](#simple-contextmenu)). The mouse pointer becomes a paint roller.
3. Click the object that should get this formatting. `Esc` cancels.

| From → to | What is transferred |
|---|---|
| Text → text | font, size, color, bold, italic and the other character formats, the paragraph format (alignment, spacing), outline and transparency; the text itself stays |
| Shape → shape | fill, outline (color, width, dash type, line ends) and transparency |
| Text → shape, shape → text | the color (the text color becomes the fill and vice versa), outline and transparency |
| from or to an image | border and transparency |

Transferring is one undo step; afterwards the target is selected.

## Handles: resizing and rotating {#simple-handles}

A selected object shows round handles at the corners, bars on the sides and, below it, the **rotation handle**, a round button with an arrow.

| Handle | Effect |
|---|---|
| Corner | changes the size evenly; nothing is distorted; a text grows together with its font |
| Side | changes only the width or height of a shape or an image. A text has only the handles on the left and right: they change the width of the [text field](#simple-textfeld), and the letters stay as they are. A text frame with a fixed height also has the handles at the top and bottom for its height; a rotated text has only the corners |
| Rotation handle | rotates around the center of the selection. It snaps at 0°, 45°, 90° …; with `Shift` or `Ctrl` it rotates in steps of the [constrain angle](20-optionen.md#opt-ws-edit) (default 15°). The angle is shown next to the mouse pointer, counted clockwise (a quarter turn to the right shows 90°) |

- If several objects are selected or a group contains text, there are only the corners and the rotation handle, so that no font is distorted.
- Holding `Shift` while dragging a handle changes the size from the center.
- If the rotation handle would lie below the window, it appears above the object.

In "Advanced", the usual handles apply: a second click on the selection shows the handles for rotating and skewing.

## The context menu {#simple-contextmenu}

In "Simple", a right-click on an object opens a short menu:

| Entry | Effect |
|---|---|
| **Edit Chart Data …** | only for a chart, at the top: opens the [Chart data](04-objekte.md#dlg-chart) dialog |
| **Copy**, **Paste**, **Duplicate**, **Delete** | like `Ctrl+C`, `Ctrl+V`, `Ctrl+D` and `Del` |
| **Format Painter** | see [Format Painter](#simple-format-painter) |
| **Align to Page ›** | **Left**, **Center**, **Right**, **Top**, **Middle**, **Bottom**, as under [Position](#simple-position) |
| **Layer ›** | **Bring to Front**, **Bring Forward**, **Send Backward**, **Send to Back** |
| **Link …**, **Alt Text …** | a link or a description for screen readers on the object |
| **Use Photo Colors** | only for a photo: its main colors as a color palette for the whole document, see [Colors from Photos](#simple-photo-colors) |
| **Lock Object** or **Unlock Object** | a locked object can no longer be moved or changed |
| **Group** or **Ungroup** | combines several selected objects into a group or dissolves it again |
| **All Commands …** | opens the full context menu as in "Advanced" at the same spot |

A right-click on an empty spot offers **Paste**, **Select All** and **All Commands …**; if the page has a [background](#simple-elemente-backgrounds), also **Edit Background** (selects it, the context bar shows its buttons) and **Remove Background**.

## Editing images {#simple-image}

When you select an image, the context bar shows the image tools. They offer the image functions of "Advanced" in a simple form: one click or a few suggestions with a preview, at most a **Strength** slider, then **Apply**. **More …** opens the full dialog with all settings in each case. Each **Apply** is one undo step.

| Button | Effect |
|---|---|
| **Enhance** | optimize the image with AI: colors, light and sharpness |
| **Expand** | expand the image with AI, for example to the page edge with bleed |
| **Cut Out** | remove the background with one click; the arrow next to it opens the **Cutout Assistant …** |
| **Effects** | art strokes, photo filters, creative and 3D effects with previews |
| **Crop** | drag a frame around the image and crop |
| **Straighten** | straighten a tilted horizon with a slider |
| **Trace** | convert to vectors (SuperTrace) |
| **Increase Resolution** | more pixels with AI for printing; the size on the page stays the same |

If a button is gray, its tooltip gives the reason, for example "The image is locked. Unlock it first to edit it.".

### Enhance {#simple-image-improve}

The **Enhance Image** dialog offers the suggestions **Natural**, **Vivid**, **Warm**, **Cool** and **Bright**.

- **Enhance with AI** sends the image to the configured AI provider. The AI usually needs half a minute to two minutes. Each request gives one variant; **Apply** takes it, **Another Variant** asks again.
- **Adjust automatically without AI** balances tones and colors right in TANGENTA, without AI and at no cost.

If there is no AI access with an image model, **Set Up AI …** leads to the options. More information: [Optimize Image with AI](08-bitmaps.md#dlg-ai-image).

### Expand {#simple-image-expand}

The **Expand Image** dialog lets the AI paint the missing image at the edges. Suggestions:

| Suggestion | Effect |
|---|---|
| **To the page edge with bleed** | the image then reaches beyond the page edge |
| **Aspect ratio …** | extends the image to a different aspect ratio |
| **Fill frame** | fills the photo frame completely |
| **Free (mm per side) …** | your own measurements per side |

The preview shows the new size in pixels and the checkered border that the AI paints. **Expand with AI** starts. More information: [Expand Image with AI](08-bitmaps.md#dlg-ai-expand).

### Cut Out

**Cut Out** removes the background with one click. The AI model computes on this computer; no image is uploaded. A window shows the steps **Load model**, **AI finds the subject** and **Compute edges**. For difficult images (hair, glass, similar colors), the arrow next to the button opens the [Cutout Assistant](08-bitmaps.md#dlg-cutout-assistant).

### Effects {#simple-image-effects}

The **Effects** dialog shows thumbnails of your photo on the left, sorted into groups:

| Group | Effects |
|---|---|
| **Art Strokes** | Pencil, Charcoal, Watercolor, Oil Paint and the painting styles Monet, Renoir, Van Gogh, Seurat and Cézanne |
| **Photo Filters** | Auto, Warmer, Cooler, Brighter, More vivid, Black and white, Duotone, Blur, Sharper |
| **Creative** | Vignette, Frame, Mosaic, Crystals, Glass Block, Halftone, Poster, Solarize, Smoked Glass |
| **3D** | Emboss, Sphere, Bulge, Pinch, Rotate, Perspective, Cylinder, Page Curl |

1. Click a thumbnail. The large preview appears on the right.
2. Use **Strength:** to set how strongly the effect works.
3. **Compare before and after** shows the original for comparison.
4. Click **Apply**.

**More …** opens the full dialog of this effect, see [Bitmap effects](08-bitmaps.md#dlg-bitmap-effects).

### Crop

**Crop** places a frame with handles over the image. Drag the handles until only the desired section lies within the frame, and double-click inside the frame or press `Enter`.

### Straighten {#simple-image-straighten}

Drag the **Rotate:** slider until the horizon or edges are parallel to the guidelines. The border is then cropped so that no empty corners remain. **0°** resets the slider. More information: [Straighten Image](08-bitmaps.md#dlg-straighten).

### Trace {#simple-image-trace}

Tracing turns the image into vector areas that can be enlarged and recolored without loss of quality. Choose a suggestion:

| Suggestion | For |
|---|---|
| **Logo** | few clear color areas with smooth edges |
| **Detailed photo** | many colors and fine details |
| **Line drawing** | dark lines on a light background, for example a sketch |

More information: [SuperTrace](08-bitmaps.md#dlg-trace).

### Increase Resolution

**Increase Resolution** opens the dialog [Increase Resolution with AI](08-bitmaps.md#dlg-ai-upscale). It upscales photos that are too small for printing, on request all images of the document at once.

### Draw with AI {#simple-image-draw}

Choose a style (**Pencil**, **Charcoal**, **Ink**, **Watercolor**, **Impressionist**) and, if you like, add what you want, for example "soft stroke" or "more color". **Draw** sends the image to the image model. More information: [Draw with AI](08-bitmaps.md#dlg-ai-art).

## Pages: the page strip {#simple-pages}

The page strip to the right of the page shows all pages as small thumbnails one below the other. The current page is highlighted.

| Part | Effect |
|---|---|
| Click a page thumbnail | switches to this page |
| Double-click a page thumbnail | switches to this page and fits it in the window |
| Arrow keys | to the next or previous page |
| Drag a page thumbnail | reorders the pages (one undo step) |
| Right-click a page thumbnail | **Duplicate** or **Delete** the page, plus **Pages right** and **Pages below** |
| Right-click next to it | **Pages right** and **Pages below** |
| **+** | inserts a page of the same size after the current page |
| **Grid View** | shows all pages side by side (Multi-Page View); you can also edit them there |
| Zoom | **Zoom to Page** or a fixed level from 25% to 400% |

### Right or bottom {#simple-pages-placement}

Widescreens (16:9) have little height, and portrait formats such as flyers, posters and letters follow the height. That is why the strip is on the right from the start: the page becomes larger. If you mostly work in landscape, you may prefer it below the page.

- **View › Pages below**: the strip lies horizontally below the page, the thumbnails side by side.
- **View › Pages right**: vertical on the right again.

The same two commands are in the context menu of the strip. TANGENTA remembers your choice for the next start. If you open a docking window such as **Object Properties** via **More …**, it sits to the left of the strip; the strip keeps its width.

### Size of the strip {#simple-pages-size}

Drag the strip by its edge toward the page to make it wider or narrower (at the bottom, higher or lower): the thumbnails grow and shrink with it and stay sharp. With a very narrow strip, the page number is shown in the thumbnail. TANGENTA remembers the size separately for right and below.

In a small window the strip becomes more compact: the thumbnails get smaller and carry their own number. On the right this happens in a narrow window (less than 1400 pixels wide), below in a low one (less than 900 pixels high). This leaves more space for the page.

## Resize {#simple-resize}

**Resize …** in the top bar or in the **File** menu turns your document into the same design in a different format, for example an A4 poster into an Instagram post.

1. Choose a format from the list:
    - **Paper**: A0 to A6, Letter, Legal, Business card
    - **Screen and social media**: Instagram post, Instagram square, Instagram story, Facebook post, YouTube thumbnail, Presentation 16:9 (in pixels)
    - **Custom Size …**: width and height in mm or px
2. For paper formats, choose the **Orientation:** **Portrait** or **Landscape**. Below the list you can see how large the page will be. With **Custom Size …** the orientation swaps width and height (Landscape: the width is the longer side).
3. Decide whether a copy is created or this document is changed (see below).
4. Click **Create Copy** or **Resize**.

| Setting | Effect |
|---|---|
| **Change this document** turned off (default) | TANGENTA creates a copy in the new format, for example "Poster (A4 Portrait)". Your document stays as it is. |
| **Change this document** turned on | changes the format of this document; one undo step |

The content is scaled proportionally and centered; nothing is distorted. If the aspect ratio does not match, space remains at the edge. For a photo, **Expand** (Expand Image with AI) fills it in up to the edge. If the page format is locked by the CI, TANGENTA reports this and changes nothing.

> **Tip:** TANGENTA converts pixel formats to mm at 96 dpi. When you download as an image, the image is created with exactly these pixels.

## Labels {#simple-labels}

For senders, addresses, captions, jars, folder spines, name badges and round labels, the [start page](#simple-start) has the **Labels** tile. The search also finds it with "sticker", "address label" or "label". You can start the same thing at any time with **File > New Labels …**, in "Simple" as in "Advanced"; there you also have the **Tools > Labels** menu (see [Labels](12-dateien.md#labels)).

**Two steps:** First the dialog asks **What do you need labels for?** Each tile shows a small example: **Sender**, **Addresses**, **Labeling** (boxes, compartments, filing), **Jars and Gifts**, **Folder Spines**, **Name Badges**, **Inventory** (numbers), **Round and CD/DVD** and **Custom** (empty). Then it asks **Which sheet?** Type the number from the package into the search field (for example "3474" or "L7160"), or choose one of the tiles. At the top are the sheets you used last, below them those that suit your purpose. **All manufacturers** opens the whole list of about 1500 sheets. **Create** creates the document: the page is one label, already designed, in the colors and fonts of the document.

In a label document, the top bar shows the size as "Label 70 × 37 mm (Avery Zweckform 3474)" and next to it **Resize …**. You choose a different sheet in the **Labels** tab under **1  Sheet** with the link **Change Sheet …** (it opens only the second step). Both change the size of all labels on the sheet at the same time.

**The "Labels" tab:** When you open a label document, the **Labels** tab opens on the left in the sidebar (a second click on the tab closes it, as with the others). It is wider than the others and follows the workflow from top to bottom: **1  Sheet**, **2  List**, **3  Design**, **4  Print**. For an ordinary document it shows "This document has no labels" and the **Create Labels …** card (the same as **File > New Labels …**).

**Each label individually:** With the section **3  Design**, you edit each label on its own without losing the shared design. It appears for every label document with one page, including older ones; you do not have to switch anything on. Old multi-page documents do not have it. See [Section 3 "Design"](#simple-labels-strip).

**2  List:** The list is a table with the columns of the purpose (for example First Name, Last Name, Street, ZIP, City) and the **Quantity** column (default 1; **whole sheet** fills all free positions). You edit cells directly; below the last row, the list grows by itself. The selected row is the current label. Above the table is a toolbar row with icons (the name is in the tooltip), and on the right the paging **‹ 4 of 7 ›**:

- **Import …** (sheet with arrow; with text and blue as long as the list is empty) gets a list from Excel, Calc or a CSV file (with several sheets, TANGENTA asks for the sheet). Then you check in the [Import List](#simple-labels-import) dialog whether the first row holds column headings and what the columns are called. If the list already contains rows, it asks: replace or append.
- **New Label** (rows with a plus, `Ctrl+Enter`) creates a new label after the selected one. You paste cells copied from Excel or a list of lines with `Ctrl+V`; they create rows.
- **Delete Row** (rows with a cross, or `Del`) deletes the selected rows; you select several with the mouse. **Undo** brings them back.
- **Columns** (menu) adds columns, renames them (also by double-clicking the column heading) or deletes them; the same menu contains **Generate Numbers …**. When you rename, the placeholders in the label move along; if you delete a column that the label still needs, the list reports it below the table.
- Rows whose text does not fit on the label even when reduced appear in orange in the list.

**Placeholders in the label:** The columns appear visibly as **{First Name}**, **{Last Name}** and so on in the label, with a subtle background (only on screen, not in the printout). You simply write your own text next to them, for example "Sender: {First Name} {Last Name}". A note band after importing explains this once. You set more fields like this:

- Click a **column heading** of the list, or
- **Insert Field** (under **3  Design**): puts the field at the text cursor, or as a new line in the label if there is no cursor.

Empty fields do not produce an empty line: a line that consists only of empty fields is dropped. The label shows the values of the selected label; a tooltip shows what a field is called when you hover over it. If you want to see the names instead of the values to rebuild the template, choose **Placeholders** under **Display** in **3  Design**; with **Data** you see the values again.

**4  Print:** The section shows the whole current sheet with the real data as paper (Sheet 1, Sheet 2 …). A click on a label in the sheet takes you to that label: the large label jumps there. The frame in the sheet shows the current label, an orange dot a label with its own values. A click on a free position creates a new label; the note "Click: edit label · free position: new label" says so. Above it is a toolbar row: on the left **Used Positions** with the pencil button behind it, on the right "Sheet 1 of 2" with **‹ ›** for paging (also with the mouse wheel over the paper). A click on the pencil (or on **Used Positions**) switches marking on: the button stays pressed in blue, a narrow blue info bar shows "Click the positions that already have labels stuck on.", the area around the sheet gets a blue border, and a click on a position in the first sheet marks it as **already used** (a second click frees it again). **Done** in the info bar or a second click on the pencil ends it; afterwards it shows for example "Used positions: 9". This is how you continue printing on a partly used sheet. At the bottom right, **Test Print** prints on ordinary paper with the borders of all labels, and **Print …** (blue) prints the sheets; both wait while you are marking.

### Section 3 "Design" {#simple-labels-strip}

The section **3  Design** is in the **Labels** tab, and in the other perspectives in the **Labels** docker ([Labels](12-dateien.md#labels-dock)). It contains only what concerns the look of the label: a toolbar row at the top, below it three rows with the label on the left and the choice on the right:

- **Insert Field** (menu): puts a field of the list into the label, for example {First Name}.
- **Like the Others:** takes back all own values the current label got with **Only This One**: own color, font, size and position, added or deleted objects, an own design and own text (bold in the list). The label then looks exactly like the others. The data in the list always stay as they are (address, name, also a value corrected there), and so do the quantity and the chosen **Design**. The button is active only if the label has own values; **Undo** brings everything back in one step.
- **Display:** **Data** shows the values of the list on the label (the default), **Placeholders** the fields as {Name} with a subtle background (only on screen). In **Placeholders**, the Text tool edits the template directly. The choice applies to the document and is kept when saving.
- **Applies to:** **All** or **Only This One**, see below.
- **Design:** the choice for a mixed sheet, see below.

Paging belongs to the list: **‹ 4 of 12 ›** is on the right of the toolbar row directly above the table. You can also type the number to jump there. `Page Up` and `Page Down` page through as well; clicking a row in the list or a label in the sheet also takes you there. How often a label is printed is in the **Quantity** column of the table (**whole sheet** fills all free positions). **New Label** above the table (`Ctrl+Enter`, also while writing) creates a new label after the current one and switches to **Only This One**: the fields of the list (address, name) stay empty, the first cell is open for writing right away; fixed texts of the design are kept. A click on a free position in the sheet does the same. A document without a list (for example a sender) shows the **Quantity** row and gets the list with the link **Create List**. After `Ctrl+Enter` the focus stays in the list: you keep typing in the next row. As long as the focus is in an input or control of the labels area, single letters do not trigger tool shortcuts.

**The list fills itself:** If you write your own text on a label with **Only This One**, the list automatically gets a column for it, named like the text field (for example "Title"), and the text in the row of this label. Conversely, a cell of the list changes the label of this row. In the list, an own value of the label is shown in **bold**, a text it inherits from the design ("like all") in **gray**. You paste several lines from Excel, an email or notes into the list with `Ctrl+V`: each line becomes a label and, as with **New Label**, takes over the other columns of the row above (for example the year of the folder spines). You get a CSV file as before with **Import …**.

**Field values on the label:** The label shows the values instead of the placeholders. If you write into a value, you change the value of this label, for example a typo in an address; the placeholder stays for all the others. Letters and digits at the end of a value belong to the value. Text that you insert at the beginning of a value or finish with a space or punctuation becomes fixed text and not part of the value. If a selection spanning two fields is replaced, both fields are kept and the new text is fixed text. If you delete a value completely (or a selection that covers it completely), you remove the field from the label: with **All** from the design, with **Only This One** from the template of this label. The data in the list stays, in all rows; the note line says so ("Field {Street} removed from the label (for all). The data in the list is kept."). The same applies to a deleted {placeholder} in the **Placeholders** view. You empty a cell and delete a column only in the list (**Columns › Delete Column**, also right-click on the column heading; if the column has data, TANGENTA asks).

**Typing new placeholders:** If you simply write {Street} into a text (field text, bound text or fixed text) in the **Data** or **Placeholders** view, it becomes a placeholder; upper and lower case do not matter. If the column exists, **Data** shows the values right away. If it does not, TANGENTA creates the empty column in the list if the list is empty or was typed by hand ("New column “Street” in the list: enter the values there.", with the link **Undo**); if you made a typo and correct the placeholder, TANGENTA removes the empty column again by itself. TANGENTA never removes columns with data or from an import by itself. With an imported list (CSV or Excel), no new column is created: the placeholder stays in the label as an unknown field (warning color on screen) and prints empty; the note line names the existing columns. No placeholder is lost silently.

**Applies to:** **All** or **Only This One** says what a change applies to:

| You change | **All** | **Only This One** |
|---|---|---|
| Write text | applies to all that have no own text at this place | applies only here |
| Color, font, size, position | all without own color, font etc. | only here; the label gets a dot in the sheet |
| Replace image or icon, add, move, delete, show and hide an object | all | only here (for example a star only on "Important") |
| Field from the list ({First Name}) | the placeholder applies to all | correct the value of this row |

If individual labels have an own value with **All**, they keep it, and below the section you see for example "Labels 4 and 7 keep their own color · **Change there too**". The link applies the change there too (one undo step). The note disappears after a few seconds or at the next switch. With more than three labels the note gives only the number ("12 labels keep their own color"). The label you change from always joins the change and loses its own value of that property for it, likewise for font, size, position and text. **Like the Others** takes back everything own of a label; a right-click on an object with own values offers **Like All** for this object only.

**Default of "Applies to":** It depends on the purpose. For **Labeling**, **Folder Spines**, **Jars and Gifts**, **Round and CD/DVD** and **Custom**, it is **Only This One**, because there every label is different. For **Sender**, **Addresses**, **Name Badges** and **Inventory**, it is **All**, because there the difference comes from the list. Your choice is saved in the document.

**Undo:** Switching the label and the change afterwards are together one undo step; a switch alone is the step **Switch Label**.

**Designs (mixed sheet):** All labels on a sheet have the same size, but not always the same design: for example a sender and several boxes on the same sheet. The **Design** choice opens the menu: you choose a design (the menu jumps to its first label), create a new one with **+ New Design (copy of the current one)** or **+ New Design (empty)** (with a first label after it), rename it with **Rename Design …** or delete it with **Delete Design**. You can delete only if no label needs the design any more. **All** then applies to the labels of the design of the current label. Printing, PDF and the sheet preview mix the designs in the order of the list. If you change the size of the label (**Resize …** or **Change Sheet …**), it applies to all designs at once, in one undo step.

### The List and the Sheets {#simple-labels-list}

The **Labels** tab follows the workflow **1  Sheet, 2  List, 3  Design, 4  Print**; the sections are stacked, and the tab scrolls when there is not enough room. Each header names a quiet summary on the right (size and number per sheet, rows and file, labels and sheets). Commands are flat icons in a toolbar row each, choices are rows with a label; framed buttons exist only for **Test Print** and **Print …**. Each command appears exactly once. In "Advanced", the same column is in the **Labels** docker with a title bar (closable, movable, also floating), where the sections can be opened and closed; see [Labels](12-dateien.md#labels-dock).

### Import List {#simple-labels-import}

After you choose the file, the **Import List** dialog shows the first rows of the table before anything is accepted:

- **First row contains the column headings:** TANGENTA suggests the check mark; you can switch it. The preview shows right away whether the first row is a heading or already an address. What you chose for a column (also **(do not import)**) stays when you switch it; TANGENTA reassigns only columns you have not touched.
- **Field:** Above each column is the name of the field. It comes from the heading; without a heading, TANGENTA guesses it from the content (four or five digits give **ZIP**, the text after it **City**, text with a house number **Street**, with @ **Email**), otherwise the column is called "Column A", "Column B" and so on. You choose a known name (First Name, Last Name, Company, Street, ZIP, City, Country …) or type your own. **(do not import)** leaves the column out.
- The names become the columns of the list and with that the placeholders in the label, for example {ZIP}.
- If the file has more columns than fit in the dialog, scroll the preview sideways. The dialog opens wide enough for about eight columns (never wider than the screen), and the column width follows the content.
- Below the preview are the file, for CSV the detected delimiter and the character set, and the number of addresses.

**Import** accepts the list and adapts the label to its columns: an unchanged address block is rebuilt from the columns of the list (one line per column; first name and last name or ZIP and city in one line); in a text you edited yourself, the placeholders are switched to the columns and placeholders without a column are removed from the label; a note above the label says what was removed or is still missing. The whole thing can be undone in one step. **Cancel** leaves everything as it was. If you clicked **Later** when creating the labels, you get the list with **Import …** in the **Labels** tab (in "Advanced" in the docker) or under **Tools > Labels > Import List …**.

### My Address for Sender Labels {#simple-labels-address}

With the first sender label, TANGENTA asks once for name, street, ZIP and city. With **Remember**, they apply to all further labels; you can change them under **Options > Global > My Address**.

### Generate Numbers {#simple-labels-numbers}

**Generate Numbers …** creates consecutive numbers in the list: prefix (for example "INV-"), from, to and digits.

### The Three Common Cases {#simple-labels-cases}

**A sheet of sender labels:** Purpose **Sender**, choose the sheet, **Create**. Your address is already on the label: from **Options > Global > My Address**, otherwise from the creditor of the QR-bill; if nothing is stored, TANGENTA asks once. The same label is on all positions of the sheet; the **Quantity** determines how often it is printed. **Print** outputs the sheet.

**Recipient labels from an address list:** Purpose **Addresses**, choose the sheet, **Create**, then **Import …** and choose the CSV or Excel file. The label contains the columns as placeholders and shows the values of the current label; if the label already contains a sample address from your list, TANGENTA turns it into placeholders. With **‹ ›** above the list, you page through the labels. You delete rows you do not need. If the sheet has been started, switch on marking with the pencil next to **Used Positions** and click the used positions in the sheet. **Print …** outputs all sheets.

**Names for storage boxes from a typed list:** Purpose **Labeling**, choose the sheet, **Create**. Type the names into the **Text** column of the list, one per line. The text on the label gets smaller for long names and stays large for short ones. For consecutive numbers (for example INV-001 to INV-120), the purpose **Inventory** has the **Generate Numbers …** button: prefix, from, to and digits.

**Ten folder spines, each different:** Purpose **Folder Spines**, choose the sheet, **Create**. **Applies to** is already set to **Only This One**. Type "Invoices" and "2027" on label 1; choose **All** for the year, then it applies to all folders. With `Ctrl+Enter` you create the next label and type "Receipts" over it. Continue like this up to label 10. On "Taxes" you choose red and type "2026" (only this label). **Print …** outputs 2 sheets (7 and 3 labels); the rest stays free.

**Jam jars:** Purpose **Jars and Gifts**, choose the sheet. Label 1: "Strawberry" and the picture of a strawberry. `Ctrl+Enter`, "Apricot", replace the picture, the band color orange (only this one). With **All**, you put "July 2027" into the date; it applies to all varieties. Set the **Quantity** per variety to 6 and print.

**Storage boxes:** Purpose **Labeling**, choose the sheet. Copy the names from your notes and paste them into the list: each line becomes a label. Add the lightning icon to "Batteries" (only this label). If the sheet has been started, click the pencil next to **Used Positions** under **4  Print**, click the used positions and finish with **Done**. Then you print.

**Download:** For a label document, **PDF for the Print Shop** and **PDF for Sending** produce the label sheets for printing, with all rows times quantity and without the used positions. Images (PNG, JPG) and SVG remain one file per label.

> **Tip:** First print with **Test Print** on ordinary paper and hold it against the light on top of the label sheet. More in "Advanced": [Labels](12-dateien.md#labels).

## Download {#simple-download}

**File > Download …** does not ask for file formats but for the purpose:

| Purpose | Result |
|---|---|
| **PDF for the print shop** | trim size with bleed (value from the context bar, otherwise 3 mm), missing bleed mirrored, Prepress preset (CMYK); each page is its own sheet with trim size (TrimBox) and bleed (BleedBox) |
| **PDF for sending** | small PDF, fonts embedded, text searchable, [links](04-objekte.md#links) clickable |
| **PNG image** | for screen and web, one image per page |
| **JPG image** | for photos and email, small files, one image per page |
| **SVG** | vector graphics for the web, one file per page |

1. Choose **File > Download …** and then the purpose.
2. Under **Pages:**, choose **All** or **Only** and enter the pages, for example `1-3, 5`.
3. Click **Download** and choose the folder and file name. For the print shop, TANGENTA suggests "Name – print-ready.pdf".

The status bar then reports where the file is. Images of several pages get a number in the name, for example `Poster-1.png`, `Poster-2.png`. Paper formats are written as images at 150 dpi, screen formats with exactly their pixels.

Before a **PDF for the print shop**, TANGENTA checks the selected pages, see [Check Before Printing](#simple-print-check); this includes the rules of a linked CI. Before a **PDF for sending**, it only checks the rules of the CI, as with **Share as PDF**. CMYK needs Ghostscript; if it is missing, the PDF is still created, and the status bar states what is missing.

> **Caution:** For printing, photos need about 300 dpi at the printed size. How to find photos that are too small and upscale them is shown in [Upscaling images for print](18-ablaeufe.md#workflow-upscale).

More information: [Prepare for print](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exporting](12-dateien.md#dlg-export).

### Check Before Printing {#simple-print-check}

Before TANGENTA writes a **PDF for the print shop**, it checks the selected pages for the most common printing mistakes. If it finds nothing, it downloads right away. Otherwise it shows the **Check Before Printing** list:

- Each item names the problem, the page and what to do.
- **Go to** shows the page and selects the object. The download is then not carried out; correct the object and then click **Download** again.
- **Fix** corrects the problem with one click where possible; TANGENTA then checks again. Each **Fix** is one undo step.
- **Download Anyway** writes the PDF as it is; **Cancel** writes nothing.

You can also open the list without downloading: **Check Before Printing …** in the pop-up of **File > Download …** under **PDF for the print shop**, or **File > Check Before Printing …**. There, **Download PDF for the print shop …** then downloads without any further check.

| What is checked | Why | **Fix** |
|---|---|---|
| text, QR code, barcode, table or chart within the [safety margin](#simple-guides) (4 mm from the trim) | the print shop trims to within about 1 mm; anything this close to the edge looks crooked or gets cut off | moves it into the safe area if it fits |
| text that extends beyond the page edge | part of it is lost when trimming | moves it into the safe area |
| small shapes and images close to the edge | as with text | moves them inward |
| areas, photos and frames that reach the edge but not fully into the bleed, or that end just short of it | after trimming, a white strip remains, or the mirrored bleed is noticeable | extends them to the edge of the bleed: areas are stretched, photos, frames and groups are enlarged proportionally |
| images below 300 dpi at the printed size | they look blurry in print | opens [Increase Resolution with AI](08-bitmaps.md#dlg-ai-upscale) for this image (on request for all images) |
| empty photo frames ("Drag a photo here") and empty image cells of tables | they stay empty in print | removes the empty photo frame |
| sample text from the layouts and the **Text** tab, for example "Title", "Your text goes here …" or "Lorem ipsum" | it would be printed as it is | deletes the sample text |
| text below 6 pt | hard to read in print | enlarges the small parts to 6 pt |
| low contrast between text and background (below 3:1) | in print the text looks even paler | sets the text to black or white, whichever is easier to read |
| colors and fonts that do not belong to the linked CI | the corporate design is not right | – (choose a brand color or a font in the [Brand](#simple-marke) tab) |
| further items of the PDF preflight: missing fonts, invalid QR-bill, hairlines, RGB colors … | see [PDF](12-dateien.md#dlg-pdf) | – |

Red items are errors, orange ones are warnings. Items with a blue **i** are notes and do not hold up the download. For example, for a single-color area that reaches exactly to the edge, TANGENTA adds the bleed by mirroring when downloading; you cannot see the difference.

> **Tip:** At the top of the list, check **Show safety margin on the page**. Then you already see the line inside which text and important content should be while you design.

## Safety margin, guidelines and columns {#simple-guides}

The **View** menu of "Simple" has three aids for neat alignment. They appear only on screen, never in print, in PDFs or in images.

| Command | Effect |
|---|---|
| **Show Safety Margin** | an orange dashed line 4 mm inside the page edge. Text, logos and everything important belong inside this line; whatever extends beyond it can get cut off when trimming. A second click hides it |
| **Guidelines** | shows and hides the guidelines |
| **Columns and Margins …** | sets guidelines for a margin all around and columns of equal width, see [Columns and Margins](#simple-columns) |

The red dashed line outside the page is the bleed: this is how far full-bleed photos and areas should extend beyond the edge. You set it in the [context bar](#simple-context) under **Bleed:**.

### Columns and Margins {#simple-columns}

1. Choose **View > Columns and Margins …**.
2. Set **Margin:**, **Columns:** and **Gap between columns:**. The preview on the right shows the page with the columns.
3. With **On all pages**, the lines go on every page, otherwise only on the current one.
4. Click **Set Guidelines**.

The lines appear in the color from the options (green). Clicking **Set Guidelines** again replaces them, **Remove Columns and Margins** takes them away again; guidelines you have dragged yourself stay. Both are one undo step. More options (grid, individual lines, colors) are offered by the [guidelines](11-seiten-ebenen.md#guides) in "Advanced".

## Hints the first time {#simple-hinweise}

The first time you work in "Simple", TANGENTA shows three short hints with an arrow:

1. **Everything to insert** points to the sidebar.
2. **Edit** points to the context bar.
3. **Done?** points to the menu bar and names **File > Download …**.

**Next** goes to the next hint, **Done** closes the last one, **Skip** closes all of them. The hints appear only when a document is open, never over the start page and never together with the question about the perspective. They do not block anything: you can keep working next to them.

TANGENTA shows the hints only once. **Help > Show Hints Again** (only in "Simple") shows them once more.
