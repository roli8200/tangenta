# Bitmap effects in detail

This chapter describes every effect dialog from the **Bitmaps** and **Effects** menus with all fields, their ranges, defaults, and effects. You find an overview of the groups under [Bitmap effects](08-bitmaps.md#dlg-bitmap-effects).

## How the dialogs work

All effect dialogs have the same layout (see also [Preview dialogs](08-bitmaps.md)):

- The preview is on the left, the fields are on the right, and below them is a histogram of the result. Below the preview, you switch between **Result Only** and **Before/After**. In Before/After, the left side shows the original; you can drag the dividing line or move it with a click in the image. **−**, **+**, and **Whole Image** zoom, as does the mouse wheel; when zoomed in, you pan the view by dragging, and a double-click shows the whole image again.
- Slider and number field belong together: drag the slider or type in the value. Fields with "(1/0)" in their name are switches: 1 = on, 0 = off. Dialogs with many sliders show them in a scroll area.
- Clicking a color field opens the [color dialog](05-fuellung-kontur.md#dlg-color).
- **Reset** restores the defaults from the tables below. Only the **Cylinder** and **Page Curl** dialogs do not have this button.
- **OK** applies the effect, **Cancel** discards it.
- **Applied to an image**, the effect changes the pixels at full resolution. This is a single undo step (`Ctrl+Z`). Complex effects compute in the background; if it takes longer, a progress window with **Cancel** appears.
- **Applied to a vector object, a text, or a group**, the effect is attached as a live effect; the object remains editable. In the **Effects** docker, you reopen it with a double-click, turn it off, change the order, or delete it (see [Effects](07-effekte.md#docker-effects)).
- **Values in pixels** (marked "pixels" in the range column of the tables): on an image, they mean pixels of that image. For live effects, they refer to 300 dpi, that is, about 12 pixels per millimetre. If TANGENTA rasterizes finer or coarser depending on the zoom or the output, it converts these values accordingly so that the effect stays the same size.
- Effects with randomness (for example Add noise, Diffuse, Wind, Tile, Crystallize) always produce the same pattern with the same values.
- Under **Tools > Options > Global > Bitmap Effects**, you specify which preview the dialogs open with (**Preview mode when opening**) and whether they show the most recently used values.

## Mode {#fx-group-mode}

Under **Bitmaps > Mode**, you convert the colors of an image. **Grayscale (8-bit)** and **Grayscale (16-bit)** work without a dialog: each pixel becomes gray according to its brightness, rounded to 256 levels with 8 bits.

### Black and White {#fx-mode-bw}

**Bitmaps > Mode > Black and White (1-bit) …**

Turns the image into pure black and white. Transparent areas stay transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Threshold:** | 0 to 255 (128) | Pixels whose brightness reaches this value become white, all others black. Higher = more black. |

If fine dark lines get lost, raise the threshold; if the image becomes too dark, lower it.

### Duotone {#fx-mode-duotone}

**Bitmaps > Mode > Duotone (8-bit) …** and **Bitmaps > Mode > Duotone (16-bit) …**

Renders the image according to its brightness in two printing inks on white paper; the colors overlap as in print. Color 1 carries the shadows, color 2 the midtones. Both menu items open the same dialog: with 8 bits, the result is rounded to 256 levels per channel; with 16 bits, it keeps the full depth.

| Field | Range (default) | Effect |
|---|---|---|
| **Color 1 (shadows):** | color field (#000000, black) | color of the dark tones |
| **Color 2:** | color field (#965f28, a brown) | color of the midtones |
| **Color 2 weight:** | 0 to 100 (50) | Higher = color 2 becomes stronger and reaches further into the light tones, color 1 retreats into the deepest tones. Lower = more color 1. |

## Adjust and Correction {#fx-group-adjust}

**Effects > Adjust** and **Effects > Correction** contain color and tonal corrections. A brief overview is under [More color corrections](08-bitmaps.md#dlg-color-corrections). These work without a dialog:

- **Contrast Enhancement**: stretches the brightness values for all channels together to the full range; the colors stay.
- **Desaturate**: converts the image to grayscale.
- **Invert** (under **Effects > Correction**): makes a negative.

**Tone Curve …** is described in the section [Tone curve](08-bitmaps.md#dlg-tone-curve).

### Local Equalization {#fx-adjust-localequalize}

**Effects > Adjust > Local Equalization …**

Evens out the brightness area by area: TANGENTA divides the image into windows of the set size, redistributes the brightness values in each window, and blends smoothly between the windows. This gives flat parts of the image more contrast. The amplification is limited so that noise does not stand out. The colors only become lighter or darker; transparent pixels stay untouched.

| Field | Range (default) | Effect |
|---|---|---|
| **Width (pixels):** | 4 to 2000 pixels (100) | width of a window |
| **Height (pixels):** | 4 to 2000 pixels (100) | height of a window |

Small windows act very locally; a window as large as the image equalizes the whole image together.

### Sample/Target Balance {#fx-adjust-sampletarget}

**Effects > Adjust > Sample/Target Balance …**

Corrects color casts and tonal values using three color pairs: for shadows, midtones, and highlights, you take one **Sample** each from the image and specify which color it should have in the result (**Target**). TANGENTA fits a curve through the three pairs for each color channel. For each channel, whatever is darker than the shadow sample gets the value of the shadow target, and whatever is lighter than the highlight sample gets the value of the highlight target.

| Field | Range (default) | Effect |
|---|---|---|
| **Shadows:** Sample, Target | color fields (#000000 and #000000) | Sample: color of a dark spot in the image; Target: the color it should get |
| **Midtones:** Sample, Target | color fields (#808080 and #808080) | the same for a middle tone |
| **Highlights:** Sample, Target | color fields (#ffffff and #ffffff) | the same for a light spot |
| **Eyedropper** (per row) | button | Turn on the eyedropper and click in the preview: the color there becomes the sample. For the midtones, the eyedropper also sets the target to the neutral gray of the same brightness. |

> **Tip:** With the midtones eyedropper, click a spot that should be gray, such as a wall or a road. This removes a color cast in one step.

### Brightness/Contrast/Intensity {#fx-adjust-bci}

**Effects > Adjust > Brightness/Contrast/Intensity …** (`Ctrl+B`)

| Field | Range (default) | Effect |
|---|---|---|
| **Brightness:** | −100 to 100 (0) | shifts all tonal values evenly lighter (+) or darker (−) |
| **Contrast:** | −100 to 100 (0) | + spreads the tones around middle gray (dark areas darker, light areas lighter), − makes the image flatter |
| **Intensity:** | −100 to 100 (0) | brightens (+) or darkens (−) the midtones; the ends of the tonal scale stay |

When you are editing text, `Ctrl+B` applies bold instead.

### Color Balance {#fx-adjust-colorbalance}

**Effects > Adjust > Color Balance …** (`Ctrl+Shift+B`)

Shifts the colors between complementary colors, mainly in the midtones; shadows and highlights change less. Use it to correct color casts.

| Field | Range (default) | Effect |
|---|---|---|
| **Cyan – Red:** | −100 to 100 (0) | + more red, − more cyan |
| **Magenta – Green:** | −100 to 100 (0) | + more green, − more magenta |
| **Yellow – Blue:** | −100 to 100 (0) | + more blue, − more yellow |

If a photo has a yellow cast, drag **Yellow – Blue** slightly into the plus range.

### Gamma {#fx-adjust-gamma}

**Effects > Adjust > Gamma …**

| Field | Range (default) | Effect |
|---|---|---|
| **Gamma value (×100):** | 10 to 500 (100) | the gamma value times 100. 100 (= 1.0) leaves the image unchanged, higher values brighten the midtones, lower values darken them. Black and white stay. |

### Hue/Saturation/Brightness {#fx-adjust-hsl}

**Effects > Adjust > Hue/Saturation/Brightness …** (`Ctrl+Shift+U`)

| Field | Range (default) | Effect |
|---|---|---|
| **Hue:** | −180 to 180 (0) | rotates all colors around the color wheel by that many degrees; gray stays gray. ±180 gives the complementary colors. |
| **Saturation:** | −100 to 100 (0) | − paler, completely gray at −100; + stronger |
| **Brightness:** | −100 to 100 (0) | + toward white, − toward black; ±100 gives pure white or pure black |

### Selective Color {#fx-adjust-selectivecolor}

**Effects > Adjust > Selective Color …**

Changes only one color range, for example the reds, via the proportions of the printing inks cyan, magenta, yellow, and black. The sliders apply per color range: choose the range at the top, set the sliders, and then switch to the next range. All ranges act together. The more clearly a pixel shows a hue, the more strongly it counts toward that color range; whites are the light pixels, blacks the dark ones, and neutrals the medium, barely colored pixels.

| Field | Range (default) | Effect |
|---|---|---|
| **Colors:** | Reds, Yellows, Greens, Cyans, Blues, Magentas, Whites, Neutrals, Blacks (Reds) | which range is edited; the sliders show its values |
| **Cyan (%):** | −100 to 100 (0) | + more cyan (less red), − less cyan |
| **Magenta (%):** | −100 to 100 (0) | + more magenta (less green), − less magenta |
| **Yellow (%):** | −100 to 100 (0) | + more yellow (less blue), − less yellow |
| **Black (%):** | −100 to 100 (0) | + darker, − lighter; acts on all three color channels |
| **Method:** | Relative, Absolute (Relative) | Relative: the change depends on the amount of color present. Absolute: the change is a fixed amount. |

### Replace Colors {#fx-adjust-replacecolors}

**Effects > Adjust > Replace Colors …**

Replaces a color together with similar colors by another color. Shading is preserved: TANGENTA shifts the hue, saturation, and brightness of the affected pixels by the difference between the old and the new color. If the old color is a gray, the pixels get the hue of the new color.

| Field | Range (default) | Effect |
|---|---|---|
| **Old color:** | color field (#ff0000, red) with **Eyedropper** button | the color that is replaced; with the eyedropper, you click it in the preview |
| **New color:** | color field (#0000ff, blue) | the color that takes its place |
| **Range:** | 0 to 100 (30) | how similar a color must be to the old color to be replaced as well. In the inner half of the range, it is replaced fully; toward the outside, the replacement fades out softly; 0 = only exactly this color. |
| **Hue:** | −180 to 180 (0) | additionally rotates the hue of the replaced pixels (degrees) |
| **Saturation:** | −100 to 100 (0) | additionally makes the replaced pixels paler (−) or stronger (+) |
| **Brightness:** | −100 to 100 (0) | additionally makes the replaced pixels darker (−) or lighter (+) |

### Channel Mixer {#fx-adjust-channelmixer}

**Effects > Adjust > Channel Mixer …**

Rebuilds each color channel of the result from proportions of the three input channels. Choose the **Output channel** at the top and set its mix; each output channel keeps its own values. The output channel is red × red proportion + green × green proportion + blue × blue proportion + constant, divided by 100.

| Field | Range (default) | Effect |
|---|---|---|
| **Output channel:** | Red, Green, Blue (Red) | which channel of the result is being set |
| **Red (%):** | −200 to 200 (100 for the Red output channel, otherwise 0) | proportion of the red input channel |
| **Green (%):** | −200 to 200 (100 for the Green output channel, otherwise 0) | proportion of the green input channel |
| **Blue (%):** | −200 to 200 (100 for the Blue output channel, otherwise 0) | proportion of the blue input channel |
| **Constant (%):** | −100 to 100 (0) | raises (+) or lowers (−) the output channel by a fixed proportion of the full value |

> **Tip:** For a grayscale image, set the same mix for all three output channels, for example Red 30, Green 59, Blue 11. **Desaturate** uses the same weighting.

### Posterize {#fx-correction-posterize}

**Effects > Correction > Posterize …**

Reduces the number of tone levels; gradients become steps.

| Field | Range (default) | Effect |
|---|---|---|
| **Levels:** | 2 to 32 (4) | number of tone levels per color channel; fewer levels = coarser areas |

**Bitmaps > Art Strokes > Posterize …** works similarly (default 6 levels).

## 3D Effects {#fx-group-3d}

**Bitmaps > 3D Effects** distorts the image as if it were lying in space or on a curved surface. The result keeps the size of the image.

### 3D Rotate {#fx-3d-rotate}

**Bitmaps > 3D Effects > 3D Rotate …**

Rotates the image like a card in space, with perspective foreshortening. The rotated image is fitted into the previous format; the remaining areas become transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Vertical (degrees):** | −75 to 75 (20) | tilts the image around the horizontal axis |
| **Horizontal (degrees):** | −75 to 75 (20) | rotates the image around the vertical axis |

### Perspective {#fx-3d-perspective}

**Bitmaps > 3D Effects > Perspective …**

Shortens one edge of the image so that it seems to recede at an angle into the depth. The distorted image is fitted into the previous format; the remaining areas become transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Horizontal (%):** | −100 to 100 (40) | + shortens the right edge, − the left one |
| **Vertical (%):** | −100 to 100 (0) | + shortens the top edge, − the bottom one |

At 100, the shortened edge is only one tenth as long as the opposite edge.

### Sphere {#fx-3d-sphere}

**Bitmaps > 3D Effects > Sphere …**

Bulges the center of the image forward like a sphere: in a circle around the center of the image whose diameter equals the shorter side of the image, the center is enlarged and the edge compressed. Outside the circle, the image stays unchanged.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 0 to 100 (60) | 0 = no bulge, 100 = full sphere |

### Cylinder {#fx-3d-cylinder}

**Bitmaps > 3D Effects > Cylinder …**

Curves the image in one direction, as if it were wrapped around a cylinder.

| Field | Range (default) | Effect |
|---|---|---|
| **Mode:** | Horizontal, Vertical (Horizontal) | Horizontal: the image curves across its width (vertical axis). Vertical: it curves across its height (horizontal axis). |
| **Percent:** | −100 to 100 (40) | + outward: center enlarged, edges compressed; − inward: center compressed; 0 = unchanged |

### Page Curl {#fx-3d-pagecurl}

**Bitmaps > 3D Effects > Page Curl …**

Curls one corner of the image like a sheet of paper. The curl is shaded and casts a shadow on the image; the background appears under the curled corner.

| Field | Range (default) | Effect |
|---|---|---|
| **Corner:** | four buttons: top left, top right, bottom right, bottom left (bottom right) | which corner curls |
| **Direction:** | Vertical, Horizontal (Vertical) | Vertical: the corner curls upward or downward. Horizontal: it curls sideways. |
| **Paper:** | Opaque, Transparent (Opaque) | Opaque: the back shows the curl color. Transparent: the image shows through mirror-inverted, lightened with the curl color. |
| **Curl color:** | color field (#ffffff, white) | color of the back of the paper |
| **Background color:** | color field (#ffffff, white) and **Transparent** switch (off) | what becomes visible under the curled corner; with **Transparent**, the area stays transparent |
| **Width (%):** | 1 to 100 (50) | how far the curled area reaches into the image width |
| **Height (%):** | 1 to 100 (50) | how far the curled area reaches into the image height |

### Emboss {#fx-3d-emboss}

**Bitmaps > 3D Effects > Emboss …**

Makes the image look embossed: differences in brightness become edges with a light and a dark side. The borders of opaque areas also get an edge; transparent areas stay transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Other color:** | color field (#c8a03c, a gold tone) | base color of the relief when **Color** is set to 3 |
| **Depth:** | 1 to 100 (20) | how strongly the edges stand out |
| **Direction (degrees):** | 0 to 359 (135) | direction of the relief: determines which side of an edge becomes light and which becomes dark |
| **Color (0 original, 1 gray, 2 black, 3 other):** | 0 to 3 (0) | base color: 0 = colors of the image, 1 = medium gray, 2 = black, 3 = **Other color** |

### Pinch/Punch {#fx-3d-pinch}

**Bitmaps > 3D Effects > Pinch/Punch …**

Bulges the center of the image outward or pulls it inward. The effect works in a circle around the center of the image whose diameter equals the shorter side of the image; outside it, the image stays unchanged.

| Field | Range (default) | Effect |
|---|---|---|
| **Amount (− pinch, + punch):** | −100 to 100 (50) | + bulges the center outward (enlarges), − pulls it inward (shrinks) |

## Art Strokes {#fx-group-art}

**Bitmaps > Art Strokes** turns the image into a drawing or painting. How **Sketch pad**, **Charcoal**, **Watercolor**, and **Impressionist** proceed is described in the chapter [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) in the section "Drawing and painting as if by hand". These effects take longer to compute; meanwhile, a progress bar runs below the preview. At the end of the menu is **Draw with AI …**, see [Draw with AI](08-bitmaps.md#dlg-ai-art).

**Drawing models:** For **Sketch pad**, **Charcoal**, and **Watercolor**, the dialog shows a note at the top with the **Download Drawing Models** button if the "Informative Drawings" models (lines as if drawn by hand) or the depth model "Depth Anything V2" (what lies in front and what lies in the distance) are missing. The note states the size, source, and storage location. The models are downloaded and verified once; after that, the note disappears, and the preview shows the lines of the models. Without the models, TANGENTA computes the lines itself. The note appears only if ONNX Runtime is present.

### Posterize {#fx-art-posterize}

**Bitmaps > Art Strokes > Posterize …**

Reduces the number of color levels and makes the image bold and flat, like a poster. Transparent areas stay transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Levels:** | 2 to 32 (6) | number of levels per color channel; fewer levels = larger, uniform color areas |

### Charcoal {#fx-art-charcoal}

**Bitmaps > Art Strokes > Charcoal …**

Draws the image as a charcoal drawing on light paper: few tonal levels in broad strokes, strong outlines, paper grain. Transparent areas stay transparent. For the drawing models, see above.

| Field | Range (default) | Effect |
|---|---|---|
| **Size:** | 1 to 20 pixels (3) | width of the charcoal: outlines, broad strokes, and grain become coarser |
| **Edge:** | 0 to 100 (50) | strength of the outlines |
| **Detail (sparse – rich):** | 0 to 100 (40) | on the left only the large shapes, on the right every detail |
| **Looseness (clean – gestural):** | 0 to 100 (65) | on the left clean outlines, on the right loose, gestural strokes |
| **Charcoal on Areas:** | 0 to 100 (60) | how much charcoal the areas get (strokes with the side of the charcoal) |
| **Smudge:** | 0 to 100 (50) | rubbed with the finger in the direction of the strokes; 0 = not smudged |
| **Erase Highlights:** | 0 to 100 (50) | light strokes lifted out with the eraser in the highlights; 0 = none |
| **Paper Texture:** | 0 to 100 (50) | strength of the paper grain; the charcoal only sticks to the raised parts |
| **Hand Angle (Degrees):** | −90 to 90 (−55) | basic direction of the strokes as the hand guides them; on clear shapes, they partly follow the shape |
| **Open Edge:** | 0 to 100 (0) | the drawing fades irregularly into the paper toward the edge of the image; 0 = drawn up to the edge |

### Impressionist {#fx-art-impressionism}

**Bitmaps > Art Strokes > Impressionist …**

Repaints the image with brushstrokes in the manner of a painter. The **Style** list is at the top of the dialog. With **Monet**, TANGENTA additionally paints the prepared image by style transfer with the brushwork of Monet's "Impression, Sunrise"; this requires the included style transfer models and ONNX Runtime, otherwise **Brushwork of the model** has no effect. On a photo, the effect can take a while to compute.

| Field | Range (default) | Effect |
|---|---|---|
| **Style:** | No Model; Monet – impression, light and haze; Renoir – soft and warm; Pissarro – dense, crossed strokes; Sisley – light and cool; Van Gogh – sweeping brushstrokes; Seurat – dots of pure color; Cézanne – color planes and outlines (Monet) | way of painting: stroke length, stroke direction, color harmony, shadows, outlines, and canvas after the model |
| **Stroke size (pixels):** | 3 to 100 pixels (16) | size of the brushstrokes |
| **Coloration:** | 0 to 100 (30) | how colorful and broken the strokes become |
| **Brightness:** | −100 to 100 (0) | lighter or darker |
| **Resolution (detailed – loose):** | 0 to 100 (40) | on the left, the shapes stay legible with fine strokes; on the right, the details dissolve into larger strokes and haze |
| **Stroke Length (short – long):** | 0 to 100 (50) | 50 = as in the chosen style, to the left shorter, to the right longer; no effect with Seurat (dots) |
| **Colored Shadows:** | 0 to 100 (50) | shadows toward blue-violet; 50 = as in the style. No effect with "No Model" and Monet. |
| **Canvas Showing:** | 0 to 100 (0) | light canvas shows through between the strokes (in addition to the style) |
| **Outlines:** | 0 to 100 (0) | dark outlines in addition to the style; no effect with Monet |
| **Brushwork of the model:** | 0 to 100 (80) | only with Monet: how strongly the style transfer acts; 0 = off |
| **Colours (photo – model):** | 0 to 100 (0) | only with Monet: on the left the colors of the photo remain, on the right the image takes on Monet's color harmony |

### Watercolor {#fx-art-watercolor}

**Bitmaps > Art Strokes > Watercolor …**

Paints the image as a watercolor: washes from light to dark, bleeding edges, granulation in the paper, optionally with a pencil underdrawing. White paper shows through. For the drawing models, see above.

| Field | Range (default) | Effect |
|---|---|---|
| **Brush size:** | 1 to 50 pixels (5) | size of the washes |
| **Granularity:** | 0 to 100 (50) | paint collects in the pores of the paper |
| **Water amount:** | 0 to 100 (50) | how far the paint bleeds and how clearly the edges of the washes show |
| **Brightness:** | −100 to 100 (0) | lighter or darker |
| **Resolution (detailed – loose):** | 0 to 100 (40) | on the left more and finer washes, on the right larger, loose areas |
| **Detail (sparse – rich):** | 0 to 100 (50) | on the left calm color areas instead of small clutter, on the right every detail |
| **Pencil Underdrawing:** | 0 to 100 (30) | light pencil lines that show through the washes; 0 = none |
| **Reserve Highlights:** | 0 to 100 (30) | very light areas stay white paper |
| **Color Strength:** | 0 to 100 (50) | 50 = colors as in the image, to the left paler, to the right stronger |
| **Open Edge:** | 0 to 100 (0) | the watercolor fades into the paper toward the edge of the image; 0 = painted up to the edge |

### Scraperboard {#fx-art-scraperboard}

**Bitmaps > Art Strokes > Scraperboard …**

Builds the image from light, diagonal lines on black, as on a scraperboard: the lighter a spot, the wider the lines. Transparent areas stay transparent.

| Field | Range (default) | Effect |
|---|---|---|
| **Density:** | 1 to 100 (50) | spacing of the lines; higher = denser lines |
| **Stroke width:** | 1 to 100 (50) | how wide the lines become in light areas |
| **Color (1/0):** | 0 to 1 (0) | 0 = white lines, 1 = lines in the colors of the image |

### Wavy Paper {#fx-art-wavypaper}

**Bitmaps > Art Strokes > Wavy Paper …**

Puts the image on wavy paper with a fiber texture: irregular waves shift and shade the image slightly, and light and dark fibers take on the color differently. The wavelength depends on the image size.

| Field | Range (default) | Effect |
|---|---|---|
| **Brush pressure:** | 0 to 100 (50) | strength of the waves and the paper texture |
| **Color (1/0):** | 0 to 1 (1) | 1 = colors of the image, 0 = grayscale |

### Sketch pad {#fx-art-sketch}

**Bitmaps > Art Strokes > Sketch pad …**

Draws the image as a pencil sketch on paper: outlines with varying pressure, hatching in groups of strokes, slightly smudged graphite, plenty of white paper in the light areas. Transparent areas stay transparent. For the drawing models, see above.

| Field | Range (default) | Effect |
|---|---|---|
| **Stroke width (pixels):** | 1 to 20 pixels (3) | width of the pencil; also determines the width and spacing of the hatching strokes |
| **Detail (sparse – rich):** | 0 to 100 (50) | on the left a quick sketch of the large shapes, on the right every detail |
| **Lines:** | 0 to 100 (70) | strength of the outlines; 0 = no outlines |
| **Looseness (clean – sketchy):** | 0 to 100 (40) | on the left clean, continuous lines, on the right loose sketch strokes with small gaps |
| **Hatching:** | 0 to 100 (60) | tone through hatching; 0 = lines only |
| **Hatch Spacing (tight – wide):** | 0 to 100 (50) | spacing of the hatching strokes |
| **Direction (form – hand):** | 0 to 100 (25) | on the left, the hatching follows the form more closely; on the right, it always runs at the hand angle |
| **Hand Angle (Degrees):** | −90 to 90 (−50) | direction of the hatching as it comes from the hand |
| **Cross-Hatching:** | 0 to 100 (50) | additional hatching laid crosswise in the shadows; 0 = none |
| **Leave Highlights:** | 0 to 100 (50) | how much of the light areas stays white paper |
| **Pencil (H – 6B):** | 0 to 100 (50) | hardness of the pencil: on the left H (light and fine), on the right 6B (soft and dark) |
| **Paper Texture:** | 0 to 100 (50) | strength of the paper texture; white remains in the valleys of the paper |
| **Open Edge:** | 0 to 100 (0) | the drawing fades irregularly into the paper toward the edge of the image; 0 = drawn up to the edge |

### Oil paint {#fx-art-oilpaint}

**Bitmaps > Art Strokes > Oil paint …**

Combines neighboring pixels into patches of color like brushstrokes in oil: each pixel gets the average color of the most frequent brightness level in its surroundings.

| Field | Range (default) | Effect |
|---|---|---|
| **Brush size:** | 1 to 8 (3) | radius of the surroundings in pixels of the rasterized image (not converted for live effects); larger = coarser patches |
| **Color levels:** | 2 to 64 (20) | into how many brightness levels the surroundings are divided; fewer = larger, calmer areas |

## Blur {#fx-group-blur}

### Smooth {#fx-blur-smooth}

**Bitmaps > Blur > Smooth …**

Smooths the image with a small averaging filter (3 × 3 pixels), several times in succession depending on the strength.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (40) | number of passes: below 40 one, from 40 two, from 60 three, from 80 four, at 100 five. Values within one step have the same effect. |

### Soften {#fx-blur-soften}

**Bitmaps > Blur > Soften …**

Mixes a slightly blurred version into the image. The opacity remains that of the original; only the colors become softer.

| Field | Range (default) | Effect |
|---|---|---|
| **Percent:** | 1 to 100 (50) | how strongly the soft version is mixed in |

Even at 100, the effect remains gentle. For a clear blur, use **Gaussian blur**.

### Gaussian blur {#fx-blur-gaussian}

**Bitmaps > Blur > Gaussian blur …**

Blurs the image evenly. For live effects, the rasterized area grows accordingly so that the soft edge is not cut off.

| Field | Range (default) | Effect |
|---|---|---|
| **Radius (pixels):** | 1 to 200 pixels (10) | strength of the blur; it spreads out about 1.5 times as far as the radius |

For slight softening, 2 to 5 pixels are enough; large values smear the subject heavily.

### Motion blur {#fx-blur-motion}

**Bitmaps > Blur > Motion blur …**

Smears the image in one direction, as if the subject or the camera had moved.

| Field | Range (default) | Effect |
|---|---|---|
| **Distance (pixels):** | 1 to 200 pixels (20) | length of the smear |
| **Direction (degrees):** | 0 to 359 (0) | 0 = horizontal, 90 = vertical. The smear extends equally far to both sides; 0 and 180 therefore have the same effect. |

### Radial blur {#fx-blur-radial}

**Bitmaps > Blur > Radial blur …**

Smears the image in a rotation around the center of the image; the further out, the stronger.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (20) | rotation angle of the smear; 100 corresponds to 30 degrees |

### Zoom blur {#fx-blur-zoom}

**Bitmaps > Blur > Zoom blur …**

Smears the image in rays toward the center of the image; the center stays sharp, and the blur increases toward the outside.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (30) | length of the smear; at 100, it reaches a quarter of the way to the center of the image |

## Color transform {#fx-group-color}

### Solarize {#fx-color-solarize}

**Bitmaps > Color transform > Solarize …**

In each color channel, inverts the values above the level (like a negative); the values below it stay.

| Field | Range (default) | Effect |
|---|---|---|
| **Level:** | 0 to 255 (128) | from which value on the values are inverted; 255 = no change, 0 = almost complete negative |

### Psychedelic {#fx-color-psychedelic}

**Bitmaps > Color transform > Psychedelic …**

Triples the color values and lets them overflow: gradients become garish, repeated color bands.

| Field | Range (default) | Effect |
|---|---|---|
| **Level:** | 0 to 255 (60) | shifts the color bands; other values give other colors |

### Halftone {#fx-color-halftone}

**Bitmaps > Color transform > Halftone …**

Converts the image into a screen of black dots on white: the darker a spot, the larger the dot. The colors are lost. Transparent areas stay transparent; semi-transparent ones keep their opacity.

| Field | Range (default) | Effect |
|---|---|---|
| **Cell size (pixels):** | 2 to 100 pixels (8) | spacing of the screen dots; larger = coarser screen |

## Contour {#fx-group-contour}

The effects under **Bitmaps > Contour** produce an opaque grayscale image; the colors and the transparency of the original are lost.

### Find edges {#fx-contour-findedges}

**Bitmaps > Contour > Find edges …**

Draws the edges of the image dark on white.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (50) | higher = darker edges; weak edges also become visible |

### Edge detect {#fx-contour-detectedges}

**Bitmaps > Contour > Edge detect …**

Draws the edges of the image light on black.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (50) | higher = lighter edges; weak edges also become visible |

### Trace contour {#fx-contour-trace}

**Bitmaps > Contour > Trace contour …**

Draws thin black lines on white wherever the brightness rises above or falls below the threshold.

| Field | Range (default) | Effect |
|---|---|---|
| **Threshold:** | 0 to 255 (128) | brightness at whose boundary the lines appear |

## Creative {#fx-group-creative}

### Fabric {#fx-creative-fabric}

**Bitmaps > Creative > Fabric …**

Weaves the image as a plain weave: the threads run alternately over and under the cross threads and take on the colors of the image.

| Field | Range (default) | Effect |
|---|---|---|
| **Size (pixels):** | 3 to 200 pixels (16) | width of a thread |
| **Complexity:** | 0 to 100 (50) | more yarns per thread (up to four), more twisted and more irregular |
| **Brightness:** | −100 to 100 (0) | lighter or darker |
| **Rotation (degrees):** | −90 to 90 (0) | rotates the thread direction |

### Glass Block {#fx-creative-glassblock}

**Bitmaps > Creative > Glass Block …**

Shows the image through glass blocks: each block enlarges its section slightly and distorts it with fine waves; dark joints and bevels with a light and a dark side separate the blocks.

| Field | Range (default) | Effect |
|---|---|---|
| **Block width (pixels):** | 4 to 2000 pixels (60) | width of a block |
| **Block height (pixels):** | 4 to 2000 pixels (60) | height of a block |

### Frame {#fx-creative-frame}

**Bitmaps > Creative > Frame …**

Puts a decorative border around the image. The templates are calculated and scale with the image; the result does not depend on the resolution.

| Field | Range (default) | Effect |
|---|---|---|
| **Frame template:** | Torn Paper, Brushstroke, Soft Edge, Postage Stamp, Splatter, Wave, Oval, Pinking Shears (Torn Paper) | shape of the edge; the list shows a preview image for each template |
| **Mode:** | Mask (transparent edge), Colored edge (Mask) | Mask: the edge becomes transparent. Colored edge: the edge is painted over the image in the frame color; the opacity of the image stays. |
| **Frame color:** | color field (#ffffff, white) | color of the edge, only in **Colored edge** mode |
| **Border width (%):** | 1 to 50 (12) | width of the edge as a percentage of the shorter side of the image |
| **Opacity (%):** | 0 to 100 (100) | how strongly the edge acts; below 100, the image remains partly visible in the edge |
| **Softness (%):** | 0 to 100 (10) | softness of the transition between image and edge |
| **Scale (%):** | 10 to 300 (100) | size of the frame relative to the image; whatever lies outside a reduced frame belongs to the edge |
| **Rotation (degrees):** | −180 to 180 (0) | rotates the frame around the center of the image |
| **Variation:** | 1 to 100 (1) | another random shape for **Torn Paper**, **Brushstroke**, and **Splatter** |

[Video: Photo with a frayed frame and red tint – frame effect and multiply](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Smoked Glass {#fx-creative-smokedglass}

**Bitmaps > Creative > Smoked Glass …**

Shows the image as if behind tinted, frosted glass: the glass color filters and veils, the frosting scatters and blurs; in addition, there is a fine grain and a faint shimmer of light at the top left.

| Field | Range (default) | Effect |
|---|---|---|
| **Color:** | color field (#202020, dark gray) | color of the glass |
| **Tint (%):** | 0 to 100 (50) | how strongly the glass tints; 0 = no tint |
| **Blur (%):** | 0 to 100 (20) | strength of the frosting; it depends on the image size (at 100, about 2 % of the longer side). 0 = clear glass |

### Crystallize {#fx-creative-crystallize}

**Bitmaps > Creative > Crystallize …**

Breaks the image up into irregular, polygonal cells; each cell gets the color at its nucleus.

| Field | Range (default) | Effect |
|---|---|---|
| **Cell size (pixels):** | 2 to 200 pixels (16) | approximate size of a cell |

### Mosaic {#fx-creative-mosaic}

**Bitmaps > Creative > Mosaic …**

Builds the image from square tiles in their average color, separated by light joints.

| Field | Range (default) | Effect |
|---|---|---|
| **Tile size (pixels):** | 2 to 200 pixels (12) | edge length of a tile |

### Vignette {#fx-creative-vignette}

**Bitmaps > Creative > Vignette …**

Fades the edge of the image toward the chosen color; the center stays untouched. The shape follows the aspect ratio of the image.

| Field | Range (default) | Effect |
|---|---|---|
| **Color:** | color field (#000000, black) | color toward which the edge fades |
| **Amount (%):** | 0 to 100 (60) | coverage of the color in the corners; 100 = corners entirely in the color |
| **Inner area (%):** | 5 to 100 (50) | size of the untouched center; larger = the vignette starts further out |

## Distort {#fx-group-distort}

### Pixelate {#fx-distort-pixelate}

**Bitmaps > Distort > Pixelate …**

Builds the image from coarse, square blocks; each block gets the average color of its pixels.

| Field | Range (default) | Effect |
|---|---|---|
| **Pixel size:** | 1 to 200 pixels (10) | edge length of a block |

### Ripple {#fx-distort-ripple}

**Bitmaps > Distort > Ripple …**

Shifts the image in waves, horizontally and vertically at the same time.

| Field | Range (default) | Effect |
|---|---|---|
| **Amplitude (pixels):** | 0 to 200 pixels (8) | how far the pixels are displaced |
| **Period (pixels):** | 2 to 1000 pixels (60) | wavelength |

### Swirl {#fx-distort-swirl}

**Bitmaps > Distort > Swirl …**

Rotates the image most strongly in the center; toward the corners, the rotation decreases to zero.

| Field | Range (default) | Effect |
|---|---|---|
| **Whole rotations:** | −10 to 10 (0) | full turns of 360 degrees each |
| **Additional degrees:** | −359 to 359 (120) | angle that is added |

The rotation angle in the center is rotations × 360 + degrees; negative values rotate in the other direction.

### Wind {#fx-distort-wind}

**Bitmaps > Distort > Wind …**

Draws streaks from the pixels to the right, as if blown by the wind; light pixels draw longer streaks than dark ones.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 200 pixels (30) | maximum length of the streaks |

### Tile {#fx-distort-tiles}

**Bitmaps > Distort > Tile …**

Cuts the image into tiles of equal size and shifts them randomly against each other; any space that becomes free is white.

| Field | Range (default) | Effect |
|---|---|---|
| **Tiles per row:** | 1 to 100 (8) | number of tiles side by side; the same number are stacked vertically |
| **Offset (%):** | 0 to 100 (20) | how far the tiles are shifted at random; 0 = not shifted |

### Diffuse {#fx-distort-diffuse}

**Bitmaps > Distort > Diffuse …**

Replaces each pixel with a random pixel from its surroundings; areas become grainy, edges frayed.

| Field | Range (default) | Effect |
|---|---|---|
| **Distance (pixels):** | 1 to 50 pixels (4) | maximum distance of the replacement pixel |

## Noise {#fx-group-noise}

### Add noise {#fx-noise-add}

**Bitmaps > Noise > Add noise …**

Lays random grain over the image. Transparent areas stay clear.

| Field | Range (default) | Effect |
|---|---|---|
| **Amount (%):** | 0 to 100 (25) | how far the color values deviate at random; 0 = no noise |
| **Monochrome (1/0):** | 0 to 1 (0) | 1 = same deviation in all channels (gray grain), 0 = each channel separately (colored noise) |

### Remove noise {#fx-noise-median}

**Bitmaps > Noise > Remove noise …**

Replaces each color value with the middle value (median) of its surroundings. Isolated outliers such as dust or stray pixels disappear.

| Field | Range (default) | Effect |
|---|---|---|
| **Radius (pixels):** | 1 to 10 (2) | size of the surroundings: 1 = 3 × 3 pixels, 2 = 5 × 5 pixels, and so on. The value applies in pixels of the rasterized image and is not converted for live effects. |

For isolated stray pixels, 1 or 2 is enough; larger values also smooth away fine details.

## Sharpen {#fx-group-sharpen}

### Sharpen {#fx-sharpen-sharpen}

**Bitmaps > Sharpen > Sharpen …**

Enhances the edges of the image. The effect corresponds to **Unsharp mask** with double the strength as the percentage, a radius of 1.5 pixels, and a threshold of 0.

| Field | Range (default) | Effect |
|---|---|---|
| **Strength:** | 1 to 100 (40) | how strongly the edges are enhanced; 40 corresponds to 80 % in Unsharp mask |

### Unsharp mask {#fx-sharpen-unsharp}

**Bitmaps > Sharpen > Unsharp mask …**

Sharpens by amplifying the difference between the image and a blurred version of it. With the three sliders, you can control sharpening more precisely than with **Sharpen**.

| Field | Range (default) | Effect |
|---|---|---|
| **Percent:** | 1 to 500 (100) | strength; at 100, the difference is added once |
| **Radius (pixels):** | 1 to 50 pixels (2) | radius of the blur used for the comparison; small = fine edges, large = wider contrast halos |
| **Threshold:** | 0 to 255 (0) | differences below this value stay untouched; 0 = everything is sharpened |

If noise appears in smooth areas when sharpening, increase the **Threshold**.
