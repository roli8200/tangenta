# Step by Step

Some tasks need several commands in the right order: printing a booklet, creating a PDF for the print shop, publishing a document in several languages. This chapter takes you through these workflows from start to finish. Each workflow states the goal, the steps with the exact menu commands and typical mistakes; the linked sections explain the settings in detail.

## Overview {#workflows}

| You want to … | Workflow |
|---|---|
| print a document on your printer | [Printing on your own printer](#workflow-print) |
| send a PDF to a print shop | [Print-ready PDF for the print shop](#workflow-print-pdf) |
| distribute pages on larger sheets for printing | [Imposition: which layout for what](#workflow-imposition) |
| print a stapled booklet or brochure | [Saddle-stitched booklet](#workflow-booklet) |
| put eight pages on one sheet and fold it | [8-page signature](#workflow-signature) |
| print business cards or labels | [Business cards and labels on one sheet](#workflow-step-repeat) |
| label folders or boxes, every label different | [Labeling folder spines](#workflow-label-spines) |
| publish a document in several languages | [Multilingual documents](#workflow-languages) |
| print letters, cards or signs with changing names | [Print merge](#workflow-print-merge) |
| create a template for yourself or your company | [Creating and sharing a template](#workflow-template) |
| design a book, a report or a magazine | [Books and long documents](#workflow-book) |
| remove the background of a photo | [Cutting out an image](#workflow-cutout) |
| turn a scanned logo into vectors | [Tracing a logo or sketch](#workflow-trace) |
| gather all files for a print shop or colleagues | [Collecting files for handover](#workflow-collect) |
| create images for a website or social media | [Exporting for the web and social media](#workflow-web) |
| design a flyer quickly, without the many tools | [Designing a flyer in "Simple"](#workflow-flyer-simple) |
| make photos that are too small sharper for printing | [Upscaling images for print](#workflow-upscale) |
| show numbers from Excel or Calc as a chart | [Creating a chart from an Excel or Calc table](#workflow-chart) |

## Printing on your own printer {#workflow-print}

You want to print a document on your office or home printer, all of it or individual pages, single-sided or double-sided.

1. Choose **File > Print …** (`Ctrl+P`). The print dialog opens; on the right, the preview shows the sheet as it will appear on paper.
2. Under **General**, choose the **Printer**. The **Paper** follows the page: with **Page: Match Orientation** (the default), landscape pages go onto landscape paper, even if portrait and landscape alternate in the same job.
3. Choose the **Print Range**: **All Pages**, the **Current Page**, the **Selection** or **Pages:** with an entry such as `1-3, 5`. With **Odd Only** and **Even Only** you print double-sided by hand.
4. Set the **Copies** and, if the printer can do it, **Duplex:** on the **Layout** tab (**Long Edge** for portrait pages, **Short Edge** for landscape).
5. On the **Color** tab, choose **Color**, **Grayscale** or **Black and White**. The **Problems** tab warns you if, for example, a page is larger than the paper and would be cut off; a click shows the spot in the document.
6. Click **Print**. **Print Preview** shows the large preview beforehand; **Apply** remembers the settings without printing.

**Paper and page size:** By default, TANGENTA prints at actual size (100%), centered on the paper. If the page is larger than the paper, choose **Fit to Paper** (reduces it) or a larger paper under **Paper:** (**Layout** tab). If you usually print only the current page, check **Print only the current page by default** under **Tools > Options … > Global > Print**. You save recurring settings at the bottom as a **Print style**.

**Colors:** TANGENTA passes the colors of the document (RGB) to the printer driver; you set color adjustments such as economy mode under **Printer Settings …**. TANGENTA converts grayscale and black and white itself. Bright screen colors often look duller on paper.

**Labels and folded cards:** If a label sheet is selected under **Tools > Options … > Document > Label**, each page goes onto the next label. A layout under **Document > Layout** (**Book**, **Booklet**, **Tent Card**, **Side-Fold**, **Top-Fold**, **Parallel Fold**) distributes several pages on one sheet. See [Labels](12-dateien.md#labels).

More information: [Printing](12-dateien.md#dlg-print).

## Print-ready PDF for the print shop {#workflow-print-pdf}

You want to have a poster, a flyer or a calendar printed professionally. Print shops usually require a PDF in the **final format plus bleed**: whatever is meant to reach the edge is printed a few millimeters larger all around and trimmed off afterwards. This way no white sliver remains at the edge.

**Preparing the document**

1. Create the document in the **final format** right away (for example A4 or 85 x 55 mm), with **File > New** or in the property bar with no object selected.
2. Ask the print shop for the **bleed** (often 2 or 3 mm). Enter it under **Tools > Options … > Document > Page Size** in **Bleed:** and turn on **Show bleed area**: a dashed red line now shows how far images and areas must extend beyond the page edge.
3. Drag background images and color areas that should reach the edge **up to the dashed line**. Important text and logos, on the other hand, keep a few millimeters away from the page edge.
4. Check the images: for print they need about 300 dpi at the printed size. An image that you enlarge a lot becomes blurred. Upscale images that are too small as described in [Upscaling images for print](#workflow-upscale).

**Writing the PDF**

There are two ways; ask the print shop what it requires.

- **Final format + bleed** (imposition; in CMYK or as PDF/X if required):
    1. Open **File > Imposition …** and choose **Prepare for print (final format + bleed)** under **Layout:**.
    2. Set **Bleed:** (suggested 2 mm) and leave **Size:** at **Original size (100 %)** if the document was created in the final format.
    3. Leave **Fill missing bleed (mirror the page edge)** turned on: where an image or area ends exactly at the page edge, TANGENTA mirrors the outermost edge into the bleed.
    4. **Save as PDF …**; the suggested name is "… – print-ready.pdf". Each page becomes a separate PDF sheet with the final format (TrimBox) and bleed (BleedBox), without crop marks. If the print shop requires CMYK or PDF/X, choose **Prepress** or **PDF/X-3** under **PDF preset:** in the save window; **Settings …** opens the remaining PDF settings.
- **CMYK or PDF/X** (if the print shop explicitly requires it):
    1. **File > Share as PDF …**, under **PDF preset:** choose **Prepress**, **PDF/X-1a** or **PDF/X-3** and open **Settings …**.
    2. **Prepress** tab: turn on **Bleed limit:** and enter the bleed; **Crop marks** and the other **Printer's Marks** only if the print shop wants them.
    3. **Color** tab: **Output colors as:** **CMYK**.
    4. **Objects** tab: leave **Embed fonts in document** turned on (or **Export all text as curves** if the print shop does not want fonts).
    5. Last tab (**No Issues** or **Issues**): preflight reports, for example, images below 150 dpi, hairlines below 0.1 mm, the conversion from RGB to CMYK or a missing Ghostscript. Fix what you can and click **OK**.

> **Caution:** CMYK, PDF/X, bookmarks and passwords require Ghostscript. If it is missing, TANGENTA still writes the PDF, but without these parts; preflight tells you beforehand.

**Checking before sending**

- Open the PDF in a PDF program and check every page: do images reach into the bleed? Is anything important too close to the edge?
- Are the page count and order correct? Print shops want single pages, not an imposed booklet, unless agreed otherwise.
- If you will need the open file again later, or someone else will continue working on it, put everything in one folder with [Collecting files for handover](#workflow-collect).

More information: [Prepare for print](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Imposition: which layout for what {#workflow-imposition}

Imposition means distributing the pages on larger printing sheets so that printing, folding and trimming produce the desired product. Everything happens under **File > Imposition …**; the document itself stays unchanged.

| Layout | Purpose | Workflow |
|---|---|---|
| **Prepare for print (final format + bleed)** | PDF for the print shop, each page separately | [Print-ready PDF](#workflow-print-pdf) |
| **Booklet – saddle stitching (2 pages per sheet side)** | booklet, brochure, program booklet: nest the sheets, fold them in the middle and staple them | [Booklet](#workflow-booklet) |
| **8-page signature – right-angle fold (4 pages per sheet side)** | small formats (A6 from A4, A5 from A3): one sheet is folded twice | [Signature](#workflow-signature) |
| **Multiple-up (pages in sequence)** | several different pages on one sheet, e.g. four A6 cards on A4 | choose columns and rows, print, cut |
| **Repeat the layout (e.g. business cards)** | the same page as many times as possible on one sheet | [Business cards](#workflow-step-repeat) |
| **Single pages (with bleed and marks)** | each page on a larger sheet with crop marks, for trimming yourself | choose paper larger than the page |

For every layout:

1. **Paper:** the sheet size in the printer (for example **A4** or **SRA3**). TANGENTA chooses portrait or landscape itself.
2. **Pages:** from … **to** … – which pages of the document.
3. **Size:** **Original size (100 %)**, **Fit to paper**, a target format such as **To A5 (148 x 210 mm)** or **Custom**. If the pages do not fit, TANGENTA offers a button to reduce them.
4. The preview on the right shows each sheet; **Back** and **Next** (or `Page Up`/`Page Down`) page through the sheets, with front and back for double-sided layouts. Below it you see how many sheets result and how to process them further.
5. **Print …** sends the sheets to the printer, **Save as PDF …** writes them to a file.

> **Tip:** Print one sheet as a test on ordinary paper, fold it and check the order and position before you print the whole run.

More information: [Imposition](12-dateien.md#dlg-imposition).

## Saddle-stitched booklet {#workflow-booklet}

You want to print a stapled booklet, for example an A5 program booklet on A4 paper: four pages on each sheet, the sheets nested inside each other, folded in the middle and stapled.

1. **Page count:** A booklet always has a multiple of 4 pages (4, 8, 12 …), because each sheet carries four pages. If pages are missing, TANGENTA adds blank pages at the end; it is better to plan yourself where blank pages should go (for example on the inside of the cover).
2. **Format:** Create the pages in the final format, here A5. A finished A4 document can also be reduced (step 5). With [Book view](11-seiten-ebenen.md#book-view) you see the spreads as in the finished booklet.
3. Open **File > Imposition …** and choose **Booklet – saddle stitching (2 pages per sheet side)** under **Layout:**.
4. **Paper:** **A4 (210 x 297 mm)**. TANGENTA places the two A5 pages side by side on landscape A4.
5. **Size:** **Original size (100 %)** for A5 pages; for A4 pages choose **To A5 (148 x 210 mm)**.
6. **Duplex flip:** **on the short edge** – this is how a printer turns landscape A4 in double-sided printing. TANGENTA sets the printer accordingly when printing.
7. **Creep:** In thick booklets (many sheets or heavy paper), the inner sheets push outward after folding. A creep of a few tenths of a millimeter moves the pages of the inner sheets toward the spine. For thin booklets, leave it at 0.
8. Check the front and back of each sheet in the preview. Below the preview you see, for example, "2 sheets, double-sided" and the instructions for gathering the sheets.
9. **Print …** (double-sided) or **Save as PDF …**.
10. After printing, **nest the sheets inside each other in the printed order**, fold them in the middle and staple them in the fold.

> **Caution:** If your printer cannot print double-sided, save the sheets as a PDF. In the PDF, each front is followed by its back; from a PDF program, first print the odd pages, put the stack back in turned over and print the even pages. Try out turning the stack with one sheet.

> **Tip:** Do not send an imposed booklet to a print shop, but a [print-ready PDF](#workflow-print-pdf) with single pages; the print shop does the imposition.

## 8-page signature {#workflow-signature}

You want to print small pages economically, for example an A6 booklet on A4 or an A5 booklet on A3: one sheet carries four pages on each side and is folded twice (right-angle fold).

1. Create the document in the final format; the page count is a multiple of 8 (TANGENTA adds missing pages as blank pages).
2. **File > Imposition …**, **Layout:** **8-page signature – right-angle fold (4 pages per sheet side)**, **Paper:** for example **A4 (210 x 297 mm)** for A6 pages.
3. **Signatures:** **nested (saddle stitch)** if several signatures are inserted into each other and stapled, or **stacked (perfect binding)** if they are stacked and bound.
4. **Spacing:** for a signature, this is the head trim that is cut off after folding.
5. **Duplex flip:** the way your printer turns the sheet; **Creep** as for the booklet.
6. **Print …** or **Save as PDF …**.
7. Fold each sheet first crosswise (heads together), then lengthwise. Depending on your choice, insert several signatures into each other and staple them, or stack them in order and bind them, then trim them at the head and fore edge.

> **Caution:** Some pages are upside down on the sheet; that is correct. Do not change the rotation, but check the order on a folded test sheet.

## Business cards and labels on one sheet {#workflow-step-repeat}

You want to print a business card, a name badge or a label several times on one sheet.

**On normal paper or card, cut afterwards**

1. Create the document in the final format, for example 85 x 55 mm. For a back side, create a second page.
2. **File > Imposition …**, **Layout:** **Repeat the layout (e.g. business cards)**.
3. **Paper:** for example **A4 (210 x 297 mm)** or **SRA3**. With **Columns / rows:** at **auto**, TANGENTA fits as many cards as possible; otherwise enter the number yourself.
4. **Spacing:** between the cards; **Bleed:** if the card is colored up to the edge.
5. **Marks:** **Crop Marks** show where to cut.
6. Each page fills its own sheet: sheet 1 is the front, sheet 2 the back. Print the back onto the back of the same sheet and first check the position with a test print held against the light.
7. **Print …** or **Save as PDF …**, then cut along the crop marks.

**On a label sheet**

1. Under **Tools > Options … > Document > Label**, choose **Labels** and look for your sheet in the **Label types** tree, for example with the article number from the package ("L7160") or the size ("70 x 37"). If it is missing, enter the dimensions with **Customize Label …** and save them as a custom label. With **OK**, the pages become the size of one label.
2. Design one page for each label. If all labels are to be the same, set **Each page:** to **fills the whole sheet** under **When Printing**; otherwise each page yields one label.
3. If the sheet has already been started, enter the first free label under **Start at label no.:**.
4. **File > Print …**: each page goes onto its label. As a file: **File > Export …** as PDF, **Label Sheets (for Printing)**.
For addresses from a table: [Print merge](12-dateien.md#dlg-print-merge); each record goes onto the next label. The easiest way is **File > New Labels …** (in "Simple" and "Advanced"): choose the purpose **Addresses**, then **Import …** in the **Labels** tab or docker, or under **Tools > Labels > Import List …**; in the dialog you check the column headings, and the columns appear as placeholders in the label, see [Labels](21-einfach.md#simple-labels).

> **Caution:** First print on ordinary paper and hold it against the light on top of a label sheet. If the printer prints offset, correct **Left margin** and **Top margin** under **Customize Label …**. For the test print, turn on **Print label borders too**.

More information: [Labels](12-dateien.md#labels), [Imposition](12-dateien.md#dlg-imposition).

## Labeling folder spines {#workflow-label-spines}

You want to label ten folder spines: each has a different title, one has a different color, all have the same year. In "Simple" you do this label by label in the **Labels** tab; in the other perspectives, the same applies in the **Labels** docker.

1. **Create the labels:** Choose **File > New Labels …**, the purpose **Folder Spines**, the sheet (type the number from the package into the search field) and **Create**. Under **3  Design**, **Applies to** is already set to **Only This One**.
2. **Write label 1:** Type "Invoices" and "2027" on the label. The list in the **Labels** tab fills itself.
3. **Change something for all:** For the year, choose **All** under **Applies to**; then it applies to all folders. Afterwards choose **Only This One** again.
4. **More labels:** Press `Ctrl+Enter` (or the **New Label** icon above the table) and type "Receipts" over the selected text. Continue like this up to label 10. You can paste several titles at once into the list with `Ctrl+V`.
5. **Make one label different:** Page with **‹ ›** above the list (or click in the sheet) to "Taxes", choose red and type "2026". The label then has a dot in the sheet; **Like the Others** takes back the own color; the typed year belongs to the data of the list and stays there (change it in the list if needed).
6. **Partly used sheet:** Under **4  Print**, click the pencil next to **Used Positions**. The button stays pressed in blue and a blue info bar appears: click the positions that already have labels on them and finish with **Done**. Afterwards it shows how many positions are already used, for example "Used positions: 2".
7. **Print:** First **Test Print** on ordinary paper, then **Print …**. With ten labels and 7 per sheet, you get 2 sheets (7 and 3 labels); the rest stays free.

> **Tip:** If other labels have their own color and you change the color with **All**, they keep their own and TANGENTA names them under the section **3  Design**; the label you change from joins the new color. **Change there too** applies the new color there as well.

More information: [Labels in "Simple"](21-einfach.md#simple-labels), [Section 3 "Design"](21-einfach.md#simple-labels-strip), [Labels](12-dateien.md#labels).

## Multilingual documents {#workflow-languages}

You want to publish a brochure, a menu or instructions in several languages, with a shared layout and one PDF per language.

1. **Finish the original:** First design the document completely in the original language. Paragraph styles and linked text frames help, because translated texts are often longer.
2. **Create a language:** **Layout > Languages > New Language …**. The first time, choose the language of the original under **Document language:**, then the target language under **New language:**.
3. **Have it translated:** With **Translate all pages with AI right away**, TANGENTA translates all pages immediately; this requires an AI account under **Tools > Options … > Global > AI**. Without the check mark, copies of the original are created, which you translate yourself or later with **Translate page** or **Translate all pages** (in the language bar above the ruler or under **Layout > Languages**).
4. **Check:** Switch between the languages with the tabs of the language bar. A green dot means translated, gray not translated yet, orange out of date. **Languages Side by Side** shows the original and the translation next to each other. Watch out for overfull text frames, hyphenation and line breaks; make corrections directly on the page of the respective language.
5. **Change later:** If you then change the original, the translation is marked as out of date and the changed spots are framed. **Translate changes** takes over only these spots; your corrections in the translation are kept.
6. **Output:** For multilingual documents, **File > Share as PDF …** asks: **All languages (one PDF each)** writes, for example, `brochure-de-CH.pdf` and `brochure-en-US.pdf`, **Only …** only the language shown. Printing and exporting use the language shown.

> **Caution:** New, deleted and moved pages apply to all languages, as do the master page and the page size. So set up the page structure completely before you translate.

> **Tip:** Have the AI translation proofread by someone who knows the language well, especially for advertising copy and technical terms.

More information: [Multilingual documents](11-seiten-ebenen.md#languages).

## Print merge {#workflow-print-merge}

You want to print the same document several times with changing details, for example invitations with names, name badges or numbered vouchers.

1. **Prepare the data:** Create a table in a spreadsheet: the field names in the first row (for example FirstName, Name, Company), and one record per row below. Save it as a **CSV file**.
2. **Insert placeholders:** In the texts of the document, write the field names in curly braces, for example "Dear {FirstName} {Name}". The spelling must match the first row of the table exactly.
3. Open **File > Print merge …** and choose **Open data table …**.
4. **Check:** The dialog lists the placeholders in the document and reports those for which there is no column. With **Preview record:** or a click in the table, you see a record on the drawing area; watch out for long names that do not fit in the frame. **Show placeholders** shows the fields again.
5. **Selection:** If needed, limit the output under **Records:**, for example "1-3, 7"; empty means all.
6. **Output:** **Save as PDF …** writes all records into one PDF (each record with all pages), **Print …** sends them to the printer.

> **Caution:** Print merge outputs each page on a separate sheet. For several name badges or addresses on one sheet, first choose the [label sheet](12-dateien.md#labels) under **Document > Label**: then each record goes onto the next label.

More information: [Print merge](12-dateien.md#dlg-print-merge).

## Creating and sharing a template {#workflow-template}

You want to use a letterhead, a flyer or an invoice again and again, for yourself or for everyone in the company.

1. **Design:** Set up the document the way every new document should start: page size, master page (logo, footer), styles, placeholder texts.
2. **Date fields:** Where the current date should appear, write fields in square brackets, for example "London, [D] [MMM] [YYYY]". TANGENTA fills in today's date when the template is opened.
3. **Save:** **File > Save as Template …** suggests your own template folder. If you put the template in a subfolder, it appears in the template dialog under this category (for example "Letters"). TANGENTA saves a preview image of the first page with it; the open document keeps its name.
4. **Try it out:** **File > New from Template …** opens the template dialog. A double-click creates a new, untitled document; the template stays unchanged.
5. **For everyone in the company:** Copy the `.vte` file into the **global template folder** (the folder under **Tools > Options … > Global > Templates**, on Windows by default `C:\ProgramData\Tangenta\Vorlagen`; only administrators have write access there). If your account may write there, the save dialog of **Save as Template …** names the folder in its title, and you save directly into it. IT can instead specify a network folder for all computers, see [Template folders](12-dateien.md#template-folders).
6. **Languages:** In the global folder, the bundled templates have language folders (`de`, `en`, `fr`, `it`); a subfolder inside them only appears with that interface language. A category folder directly in the template folder appears with all languages.
7. **Change:** Create a document from the template, adjust it and save it with **Save as Template …** under the same name.

> **Caution:** A document created from a template is a new document. **File > Save** therefore asks for a name and writes an ordinary `.vek` file; the template itself only changes with **Save as Template …**.

More information: [Templates](12-dateien.md#templates).

## Books and long documents {#workflow-book}

You want to design a report, a magazine or a book with many pages, with page numbers, headers and a table of contents.

1. **Create:** **File > New** with the "Create a New Document" dialog (if necessary, turn on "Show 'New Document' dialog box" under **Tools > Options … > Workspace > General**): page format, **Number of pages:** and **Page view:** **Book view (book, booklet)**. For a stapled booklet, choose a page count divisible by 4.
2. **Styles:** In the **Styles** docker (**Window > Dockers > Styles**), create paragraph styles, for example "Heading 1", "Heading 2" and "Body text". If you use styles, you can later change the entire design in one place.
3. **Master page:** Place what should appear on every page (header, logo, frame) on the page and move it to the master page with **Arrange > Move to Master Page**.
4. **Page numbers:** **Layout > Insert page number > On all pages** adds a running page number. You place a running head (the current chapter heading) on the master page as a variable with **Text > Insert**.
5. **Body text:** Long texts flow from page to page through linked paragraph text frames (see [Linking paragraph text frames](06-text.md)); a **baseline grid** keeps the lines of neighboring columns at the same height.
6. **Table of contents:** On the desired page, choose **Layout > Table of contents …**, check the paragraph styles of the headings and choose the levels. The page numbers stay up to date by themselves; after headings have changed, **Layout > Update tables of contents** fetches the new texts.
7. **References:** Insert "see page 12" with **Text > Insert > Cross-reference …**; the page number follows the target.
8. **Check:** **View > Book View** shows the spreads as in the printed book, and [spell checking](06-text.md#dlg-spell) checks the whole document.
9. **Output:** as a [print-ready PDF](#workflow-print-pdf) for the print shop, or print it yourself as a [booklet](#workflow-booklet).

> **Tip:** In book view, objects may extend across the gutter (the middle), for example an image across two pages. For text across the gutter, leave a small gap in the middle.

More information: [Book view](11-seiten-ebenen.md#book-view), [Text variables](11-seiten-ebenen.md#text-variables), [Table of contents](11-seiten-ebenen.md#toc), [Styles](06-text.md#docker-styles).

## Cutting out an image {#workflow-cutout}

You want to separate a person or an object from a photo so that the background disappears, for example for a flyer.

1. Select the image and open **Bitmaps > Cutout Assistant …**.
2. **With AI:** At the top, choose the **Method** (**Local, pixel-accurate (offline)** on your computer or via OpenAI) and click **Cut Out with AI**. The first time you cut out locally, TANGENTA downloads the model once.
3. **Check:** Under **Background**, switch between a light and a dark background and zoom in on the edges. Hair and fine edges show errors best on **Black** and **White**.
4. **Touch up:** If something is missing or background has remained, paint a band over the edge with **Draw Edge**, remove too much with the **Eraser** and fill again with **Fill**. Without AI you proceed the same way: a band over the whole edge, fill the inside, **Preview**.
5. **Edges:** **Remove color fringe** against remnants of the old background in hair, **Shift edge** against light or dark fringes.
6. **Result:** **Cutout** replaces the image with the subject, **Cutout and original image** places the subject over the unchanged photo. **OK**.

> **Caution:** If the painted edge has a gap, **Fill** fills almost the whole image. Undo the step (`Ctrl+Z`), close the gap and fill again.

More information: [Cutout Assistant](08-bitmaps.md#dlg-cutout-assistant).

## Tracing a logo or sketch {#workflow-trace}

You have a logo only as an image (scan, photo, small PNG file) or a hand sketch and want to turn it into vectors that can be enlarged and edited at will.

1. **Import the image** (**File > Import …**) and select it. The larger and cleaner the scan, the better the result; straighten a crookedly scanned sheet beforehand with **Bitmaps > Straighten Image …**.
2. **Areas (logo):** **Bitmaps > Outline Trace > Logo** (for fine details **Detailed Logo**). In the **SuperTrace** dialog:
    - Turn on **Remove background** so that the white background does not become an area.
    - Use **Detail** and **Smoothing** to balance accuracy against smooth shapes; on the **Colors** tab, set the **Number of colors** to the colors of the logo and **Merge** similar colors.
    - **Group objects by color** helps with recoloring later.
    - **OK** creates the curves as a group.
3. **Lines (sketch, plan, signature):** **Bitmaps > Centerline Trace …** turns strokes into open lines with the measured stroke width; in the **SuperTrace** dialog there is also the **Trace type** **Centerline (strokes)** for this.
4. **Quickly without a dialog:** **Bitmaps > Quick Trace** uses the preset from **Tools > Options … > Workspace > SuperTrace**.
5. **Finishing:** Move the result next to the original and compare. Edit individual curves with the [Shape](04-objekte.md) tool; delete the image when you no longer need it (or turn on **Delete original image** in the dialog).

> **Tip:** For cutting plotters and lasers, choose **Contour lines (outlines only)** as the **Trace type**.

More information: [SuperTrace](08-bitmaps.md#dlg-trace), [Centerline trace](08-bitmaps.md#trace-centerline).

## Collecting files for handover {#workflow-collect}

You want to give a document to a print shop, an agency or another computer, with everything that belongs to it.

1. Save the document.
2. Choose **File > Collect for output …** and a target folder. TANGENTA creates the folder "‹Name› – Output" in it.
3. It contains: a copy of the document (`.vek`), a PDF of all pages, the folders "Fonts" (all font files used), "Images" (the images in their original form), "Linked documents" for placed pages, and the report "Output-Info.txt".
4. Read the message at the end: it names fonts for which no font file could be found and images with low resolution (below 200 dpi). Replace such images, upscale them as described in [Upscaling images for print](#workflow-upscale) or clarify this with the recipient.
5. Pack the folder (for example as a ZIP file) and send it.

> **Caution:** Check the license of the fonts before you pass on font files. A PDF without font files is often enough: in the [print-ready PDF](#workflow-print-pdf), the fonts are embedded.

More information: [Collect for output](12-dateien.md#collect-output).

## Exporting for the web and social media {#workflow-web}

You want to create a graphic, a post or a banner as an image for a website or social media.

1. **Set up the format:** Create the page in the aspect ratio the platform requires, for example square for an image of 1080 x 1080 pixels. In the property bar (nothing selected), you can also choose **Pixels** under **Units:**.
2. **Design:** Keep important text a little away from the edge; some platforms crop the edges or place buttons over them.
3. **Export:** **File > Export …** (`Ctrl+E`), choose the file type:
    - **PNG** for graphics, logos and text, also with **Transparent Background**;
    - **JPEG** for photos, **Quality** around 80–90%;
    - **WebP** for websites (small, also with transparency);
    - **SVG** for logos and symbols on websites that should scale sharply.
4. In the **Export – …** dialog, enter the required number of pixels under **Width**; **Height** and **Resolution** adjust, and the aspect ratio is kept. **Selected Objects Only** outputs only the selection, for example a single logo.
5. **Color mode:** **RGB Color (24-bit)** for screens.

> **Tip:** **File > Publish to the Web: HTML …** writes several pages as a small website.

> **Tip:** In "Simple" it is quicker: **Resize …** turns a poster into an Instagram post (1080 × 1350 px), for example, and **File > Download … > PNG image** writes each page with exactly these pixels. See [Resize](21-einfach.md#simple-resize) and [Download](21-einfach.md#simple-download).

More information: [Exporting](12-dateien.md#dlg-export).

## Designing a flyer in "Simple" {#workflow-flyer-simple}

You want to design a flyer quickly, for example for a club party, and send it to the print shop as a PDF. All you need is the "Simple" perspective.

1. **Get started:** Click the button with the current perspective at the top right next to the menus and choose **Simple**. If no document is open, you see the start page; otherwise **Home** in the top bar opens it.
2. **Choose a template or format:** Type "flyer" into the search field of the start page. Click a template you like, or the **Flyer A5** format for an empty page. If TANGENTA asks how you would like to work, click **Simple**.
3. **Put a template on an empty page (if you started empty):** Open the **Templates** tab on the left, click a template and choose **Apply to This Page**.
4. **Change the texts:** Double-click a text of the template and type your text. Change font, size, color and alignment at the top in the context bar. Insert another text in the **Text** tab or with the `T` key.
5. **Insert photos:** Open the **Photos** tab, search for a subject and drag the photo onto a photo frame of the template or to a free spot. Drag your own photos from File Explorer onto the page or get them with **Insert Image …**. A double-click on the frame selects the photo inside it; move or enlarge it until the section is right.
6. **Decorate (if you like):** In the **Elements** tab you find stickers such as "New" or "Grand Opening", icons and backgrounds. One click inserts; change the color in the context bar.
7. **Check the bleed:** Click an empty spot next to the page so that nothing is selected. The context bar shows **Bleed:**; enter the print shop's value (usually 3 mm). Backgrounds and photos that go up to the edge must extend beyond the page edge.
8. **Download:** Choose **File > Download …**, then **PDF for the print shop**. Leave **All** pages selected and click **Download**. Save the file; TANGENTA suggests "Name – print-ready.pdf".
9. **Save:** Also save the flyer with **File > Save** (`Ctrl+S`) as a `.vek` file. Only then can you change it later.

> **Caution:** Important text and logos need a few millimeters of distance from the page edge; otherwise the print shop may cut into them.

> **Caution:** For printing, photos need about 300 dpi at the printed size. Upscale photos that are too small as described in [Upscaling images for print](#workflow-upscale). Many free photos require attribution: put the credit on the flyer in small print.

More information: [Working in Simple](21-einfach.md), [The start page](21-einfach.md#simple-start), [Download](21-einfach.md#simple-download), [Print-ready PDF for the print shop](#workflow-print-pdf).

## Upscaling images for print {#workflow-upscale}

You want to have a document printed, but some photos have too few pixels for their size on the page. In print they would be blurry. With the AI you upscale all photos that are too small at once, without changing the layout.

1. **Find images that are too small:** Choose **File > Share as PDF …**, under **PDF preset:** choose **Prepress** and click **Settings …**. The last tab (**No Issues** or **Issues**) reports, for example, "2 bitmaps below 150 dpi" and states the lowest resolution. **File > Collect for output …** names the images below 200 dpi in its report. The dialog in the next step gives the exact overview.
2. **Open the dialog:** Select any photo of the document and open **Bitmaps > Increase Resolution with AI …**. In "Simple", click **Increase Resolution** in the context bar.
3. **Choose the target:** Leave **For print: 300 dpi**. For large prints that are viewed from close up, choose **For large prints: 400 dpi**.
4. **All images that are too small:** Under **Images:**, choose **All images below 300 dpi**. The dialog states how many images there are (all pages, master page and languages) and about how large the files will be afterwards.
5. **Choose the quality:** With a dedicated graphics card, **Best quality (photos)** is preselected, otherwise **Fast**. The line below states the approximate duration. Look at the preview on the left to see what the AI makes of the center of the image (left without, right with AI).
6. **Start:** Click **Increase Resolution**. If the models are missing, download them first with **Download Models** (once). While TANGENTA computes, a window shows the status; **Cancel** leaves all images as they were.
7. **Check and save:** Zoom to 100% and check the photos, especially faces and text in the image. If you do not like something, `Ctrl+Z` takes back all images in one step. Save the document and write the PDF for the print shop (see [Print-ready PDF for the print shop](#workflow-print-pdf)); the preflight no longer reports the images.

> **Caution:** If you have the photos in a better resolution (for example the original from the camera instead of a reduced image from an email), use those first. The AI adds details that it invents; a real larger photo is always better.

> **Tip:** On the processor, "Best quality" takes a long time for large photos. Compute with **Fast** first and check the result; it is enough for most print jobs. You set a graphics card under [Graphics card for AI models](09-ki.md#ai-gpu).

More information: [Increase Resolution with AI](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Collect for output](12-dateien.md#collect-output).

## Creating a chart from an Excel or Calc table {#workflow-chart}

You have numbers in Microsoft Excel or LibreOffice Calc, for example the revenue per quarter, and want to turn them into a chart for a report or a poster.

1. **Prepare the table:** Write the names of the series in the first row (for example "2025", "2026") and the categories in the first column (for example "Q1" to "Q4"). The cells contain only numbers, without a unit such as "CHF".
2. **Copy:** In Excel or Calc, select the whole table including the first row and first column and copy it (`Ctrl+C`).
3. **Open the dialog:** In TANGENTA, choose **Insert > Chart > Chart …**. In "Simple", insert a type in the **Elements** tab under **Charts** and then click **Edit Data …** in the context bar.
4. **Choose the type:** Click the type at the top, for example **Column Chart**.
5. **Paste:** Click into the table of the dialog and press `Ctrl+V` (or the button **Take the table from the clipboard (Excel, LibreOffice Calc)**). The preview shows the chart immediately. Below the table you see how many categories and series were detected. Red cells contain no number.
6. **Instead of copying: read a file:** **Import Table (CSV, Excel, Calc) …** reads an `.xlsx`, `.ods` or `.csv` file directly.
7. **Design:** In the **Appearance** tab, enter the **Title:**, choose the **Legend:** and turn on **Show values**; under **Unit:** choose, for example, CHF or %. In the **Colors and Font** tab, choose the **Color scheme:**; if a CI package is linked, the brand colors are offered there.
8. **Insert:** Click **Insert** (or **OK**). Move and scale the chart like any object.

> **Caution:** The chart takes over the numbers; it does not stay linked to the Excel or Calc file. If the numbers change, double-click the chart and paste the table again.

> **Caution:** Pie and donut charts show only the first series. To compare several years, use columns or bars.

> **Tip:** If the document should also open in an older version of TANGENTA (up to 0.95), or if you want to design individual columns freely, convert the chart into shapes and text at the end with **Arrange > Convert to Curves** (`Ctrl+Q`).

More information: [Charts](04-objekte.md#charts), [Chart data](04-objekte.md#dlg-chart).

## More workflows {#workflow-more}

- **Creating a QR-bill:** How to create an invoice with a Swiss QR payment part and link it to a table is described under [Swiss QR-bill](07-effekte.md#dlg-qrbill).
- **CI and projects:** How to set up a company's colors, fonts and logos as a CI and use them in documents is described in the chapter [CI projects](17-ci-projekte.md).
