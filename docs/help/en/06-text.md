# Text

TANGENTA has two kinds of text: artistic text for titles, lettering, and short labels, and paragraph text for longer text in frames. This chapter shows you how to type text, format it, fit it to a path, flow it across several frames, align it to the baseline grid, and check its spelling.

## Typing text

Choose the **Text** tool (`F8`), see also [Tools](03-werkzeuge.md#tool-text).

- **Artistic text**: Click on the drawing area and start typing. The baseline of the first line sits at the click point. Artistic text has no frame; you start each new line with `Enter`.
- **Paragraph text**: Drag out a frame and type. The text wraps automatically at the edge of the frame.

To edit existing text, click it with the Text tool. `Esc` ends editing. Text from which you have deleted all characters disappears when you end editing.

While you type, these keys apply:

| Key | Effect |
|---|---|
| `Enter` | new paragraph |
| `Tab` | insert a tab |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | one word back / forward |
| `Home` / `End` | start of line / end of line |
| `Ctrl+Home` / `Ctrl+End` | start of text / end of text |
| `Ctrl+Backspace` / `Ctrl+Del` | delete word to the left / right |
| `Shift`+click or drag | select text |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | bold / italic / underline |
| `Esc` | end editing |

> **Tip:** While you are typing, all keys belong to the text. Letter shortcuts such as `F` or `T` do not switch tools then.

<!-- Image: artistic text and paragraph text with a dashed frame side by side -->

## Formatting characters and paragraphs

With the Text tool and with text selected, the property bar shows:

| Field | Effect |
|---|---|
| **Font** | choose or search for a font (see below) |
| **Font size** | size in points |
| **Bold**, **Italic**, **Underline** | style of the selected characters |
| **Align Left**, **Center**, **Align Right**, **Justify** | alignment of the paragraphs |
| **Use hyphenation** | paragraph text only: hyphenates words at the end of a line |
| **Snap to baseline grid** | paragraph text only, see [Baseline grid](#baseline-grid) |

While you type, font, size, and style apply to the selected characters or to what you type next. If the text object is only selected (not being edited), the settings apply to the entire text.

You choose the **text color** as for any object: left-click a palette color to fill the letters, right-click to give them an outline. For more, see [Fill and outline](05-fuellung-kontur.md).

### Searching for a font

In the **Font** field, type part of the name, e.g. `pop`. The list shows all fonts that contain this text anywhere in their name; upper and lower case do not matter. If several fonts match, the list of matches stays open and you pick one. If you type a complete name and press `Enter`, that font is selected. Recently used fonts appear at the top of the list.

You set which fonts the list shows under **Tools > Options … > Workspace > Text > Fonts**.

### Tabs

When you edit paragraph text, the top ruler highlights the frame.

- Click in the ruler above the frame to set a tab.
- Drag a tab sideways to move it.
- Drag it down out of the ruler to remove it.

`Tab` moves the text to the next tab stop.

### Bullets and drop caps

In the **Text** menu, you turn two paragraph formats on and off:

- **Text > Bullets**: puts a bullet in front of the paragraph.
- **Text > Drop Cap**: enlarges the first letter of the paragraph across three lines.

While you type, both commands apply to the paragraph containing the cursor or to all selected paragraphs; if a text object is only selected, they apply to the entire text.

<!-- Image: paragraph with a drop cap across three lines and a bulleted list -->

### Breaking apart artistic text and converting it to curves

- **Arrange > Break Apart** (`Ctrl+K`) splits artistic text: multi-line text into lines, one line into words, one word into individual characters. The parts remain text and stay in the same place.
- **Arrange > Convert to Curves** (`Ctrl+Q`) turns text into curves. After that, you can no longer edit the text, but you can reshape each letter with the Shape tool.

### Finding and replacing text

- **Edit > Select All > Text** selects all text objects.
- **Edit > Find and Replace > Replace Text …** replaces a text in the entire document.

[Video: Designing a complete real estate flyer – photo frames, SuperClip, and typography](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Spacing, indents and columns {#docker-text}

The **Text properties** docker (**Window > Dockers > Text properties**) sets spacing and columns. While you edit with the Text tool, it acts on the selected characters or the paragraphs containing the cursor; otherwise it acts on the whole selected texts.

| Setting | Effect |
|---|---|
| **Character** – **Letter spacing:** | space between letters in thousandths of the font size (‰ em); negative values move letters closer |
| **Paragraph** – **Line spacing:** | distance between lines in % of the normal line height |
| **Space before:** / **Space after:** | space before or after the paragraph in points (no space is added before the first paragraph of a frame) |
| **Left indent:** / **Right indent:** | distance of the paragraph from the frame edge in mm |
| **First line:** | additional indent of the first line; negative values give a hanging indent |
| **Frame** – **Columns:** / **Column gap:** | divides a paragraph text frame into columns of equal width; text flows from column to column and then into linked frames |

### Text wrap

Paragraph text can flow around other objects. Select the object (image, shape, curve) and set the **Text wrap** area of the docker:

- **Wrap:** **None**, **Contour** (the text follows the shape of the object) or **Rectangle** (the text avoids the surrounding rectangle).
- **Offset:** space between the object and the text in mm.

The wrap affects all paragraph text on the same page; objects on the master page affect all pages. When you move the object, the text reflows immediately. A line takes the first free space next to the object that is wide enough.

## Styles {#docker-styles}

Styles store formatting under a name. When you change a style, every object that uses it changes too. The **Styles** docker (**Window > Dockers > Styles**) manages four kinds:

- **Paragraph styles**: font, alignment, spacing and indents of a paragraph.
- **Character styles**: font, size, style, colour and letter spacing of individual characters. A character style takes precedence over the paragraph style.
- **Object styles**: fill and outline of a shape.
- **Colour styles**: a named colour for fill or outline.

How to work with styles:

1. Format an object or a text the way the style should look and select it.
2. Choose the kind at the top and click **New …**. Enter a name. The style is created and applied to the selected object at once.
3. Apply the style to other objects by double-clicking it in the list or with **Apply**. In the Text tool, this affects only the selected characters or paragraphs.
4. To change a style, reformat an object that uses it, select it and click **Redefine**. All objects with this style follow.

For colour styles, **New …** sets the colour in the colour dialog; **As fill** and **As outline** apply it, and **Change colour …** changes it for all objects. **Rename …** and **Delete** exist for all kinds; after deleting, objects keep their look but are no longer linked to the style. Styles are saved in the document, and every change can be undone.

## Linking paragraph text frames

If a text does not fit in its frame, let it flow into additional frames. Linked frames form a chain; the text runs from one frame into the next.

**With the tab on the frame:**

1. Edit the paragraph text with the Text tool.
2. Click the tab at the bottom edge of the frame.
3. Drag out a new frame – or click an existing paragraph text frame. Clicking an empty area creates a new frame the size of the current one.

**With the menu:**

1. Select the frames in the order you want (the first one first, more with `Shift`+click).
2. Choose **Text > Paragraph Text Frames > Link**.

**Text > Paragraph Text Frames > Unlink** breaks the chain; each frame keeps the text it currently contains.

Under **Tools > Options … > Workspace > Text > Paragraph Text Frames**, you turn **Show text frame linking** and **Show text frames** on or off.

<!-- Image: two linked paragraph text frames with a connecting arrow -->

## Text on a path

Text can follow a line or the outline of an object, such as a circle.

1. Select the text and the path (`Shift`+click) and choose **Text > Fit Text to Path**.
2. Alternatively: Select only the text, choose **Text > Fit Text to Path**, and then click the object whose outline the text should follow.

When text on a path is selected, the property bar shows:

| Field | Effect |
|---|---|
| **Distance from path** | lifts the text off the path (in mm) |
| **Offset along path** | moves the start of the text along the path |
| **Mirror Side (text on the other side)** | puts the text on the other side of the path |
| **Straighten Text** | detaches the text from the path again |
| **Convert to Curves (Ctrl+Q)** | turns the text into curves |

**Text > Straighten Text** also detaches the text from the path.

<!-- Image: lettering running around the top of a circle -->

## Checking spelling {#dlg-spell}

### While typing

If automatic checking is on, TANGENTA underlines unknown words in red. The word directly before the cursor is checked only once you continue typing.

Right-click a word underlined in red:

- A suggestion (bold) replaces the word.
- **Ignore All** skips the word in the entire document.
- **Add to Dictionary** adds the word to your own dictionary.

### Checking the entire document

**Text > Spell Check …** (`Ctrl+F12`) checks all texts one after another. If a text is selected, the check starts there.

| Field / button | Effect |
|---|---|
| **Not in dictionary:** | the word found, in its context |
| **Replace with:** | the replacement; clicking a suggestion in the list puts it here, double-clicking replaces immediately |
| **Replace** | replaces the word and continues searching |
| **Ignore** | skips this occurrence |
| **Ignore All** | skips the word everywhere |
| **Add** | adds the word to your own dictionary |

When the check finds nothing more, it reports "Spell check complete.".

### Settings

Under **Tools > Options … > Workspace > Text > Spell Check**:

- **Perform automatic spell checking**
- **Error visibility:** in all text frames or only in the selected one
- **Show (spelling suggestions):** number of suggestions in the context menu
- **Add corrections to QuickCorrect**: When you choose a suggestion in the context menu, the correction is added to QuickCorrect as replacement text and applied automatically as you type from then on.
- **Show ignored errors**

The dictionary follows the language you set under **QuickCorrect**.

## QuickCorrect

QuickCorrect improves text as you type. You set it up under **Tools > Options … > Workspace > Text > QuickCorrect**:

| Setting | Effect |
|---|---|
| **Capitalize first letter of sentences** | capitalizes the first letter after the end of a sentence |
| **Correct two initial, consecutive capitals** | "TAngenta" becomes "Tangenta" |
| **Capitalize names of days** | days of the week start with a capital letter |
| **Language:** | German (Switzerland), German (Germany), English, or French; also determines the spell check dictionary |
| **Change straight quotes to typographic quotes** | replaces `"` and `'` as you type with the characters under **Single: Open** / **Close** and **Double: Open** / **Close** |
| **Use straight quotes after numbers** | keeps inch and minute marks straight after numbers |
| **Replace text while typing** | replaces abbreviations with the replacement text |
| **Replacement text:** | entries of the form `old=new`, separated by semicolons or new lines, e.g. `eg=e.g.;br=Best regards` |

## Font substitution when opening {#dlg-font-match}

When you open or import a file from another program (e.g. CDR or PDF) whose fonts are not installed on your computer, the **Font Substitution** dialog appears. For each missing font, it lists:

| Column | Content |
|---|---|
| **Font in the file** | name and style (bold, italic), and whether the outlines are embedded in the file |
| **As in the file** | text sample as it looks in the file (if embedded) |
| **Replace With** | the substitute font |
| **As Imported** | text sample with the selected substitute font |

Under **Replace With**, you can choose:

- similar installed fonts, with a percentage showing how well they match. The text remains editable.
- **As curves – exactly as in the file**: only with embedded outlines. The text looks exactly like the original but can no longer be edited as text.
- **Other Font …**: any installed font.

**Get Font** opens the font on Google Fonts (if it is available there), free alternatives, or a web search for the name. If you have installed a font in the meantime, click **Reload Fonts**: TANGENTA loads the new fonts and compares again.

Click **Import** to open the file with these substitutions, or **Cancel**.

<!-- Image: Font Substitution dialog with two missing fonts -->

## Baseline grid {#baseline-grid}

The baseline grid is a set of evenly spaced horizontal lines across the page. Paragraph text can place its lines on it, so lines in adjacent columns and frames sit at exactly the same height.

### Showing and setting up

- **View > Baseline grid** shows and hides the grid.
- **View > Snap To > Baseline grid** makes objects snap to the lines when you move them.
- You set the values under **Tools > Options … > Document > Grid** in the **Baseline grid** section:

| Setting | Effect |
|---|---|
| **Top line (from top):** | distance of the first line from the top edge of the page |
| **Line spacing:** | distance from line to line (in mm) |
| **Bottom line (from bottom):** | minimum distance of the last line from the bottom edge of the page |
| **Color:** | color of the lines |
| **Snap to grid** | snapping to the lines (as in the **View > Snap To** menu) |
| **Show grid** | grid visible (as with **View > Baseline grid**) |
| **Snap paragraph text to grid** | allows paragraph text to place its lines on the grid |
| **Reset moved lines (n)** | returns all individually moved lines to their places |

### Aligning paragraph text to the grid

1. Under **Tools > Options … > Document > Grid**, turn on **Snap paragraph text to grid**.
2. Select a paragraph text frame or edit it with the Text tool.
3. In the property bar, click **Snap to baseline grid**.

The lines of the frame now sit on the lines of the grid. For linked frames, the setting applies to the entire chain. The button is only active for paragraph text and only if the document allows snapping to the grid.

### Editing lines with the mouse

When the grid is shown, handles appear on the lines beside the page. Drag them with the Pick tool:

| Handle | Effect |
|---|---|
| drag the first or last line | stretches or compresses the grid; the other end line stays put |
| drag any other line | moves only this line, e.g. for titles and subtitles |
| `Ctrl`+drag | moves only the dragged line (including the first or last) |
| `Shift`+drag | moves the entire grid |
| double-click a handle | resets a moved line |
| right-click a handle | menu with **Reset baseline**, **Reset all baselines**, and **Set up baseline grid …** |

A moved line keeps its offset even if you later change the spacing or the top line of the grid.

<!-- Image: page with baseline grid, handles at the page edge, two columns of paragraph text on the lines -->
