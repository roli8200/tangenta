# Effects

Effects change the appearance of objects without destroying the objects themselves: blends, contour lines, shadows, extrusions, envelopes, transparency, lenses, and more. Most effects remain adjustable until you break them apart or convert them. This chapter describes all effects, SuperClip, symbols and clones, as well as QR codes, barcodes and the Swiss QR-bill.

## Overview

You reach the effects through the **Effects** menu and through the flyout of the interactive tools in the toolbox (see [Tools](03-werkzeuge.md#tool-effects)). The property bar shows the settings of each effect.

| Effect | Menu / tool | Shortcut |
|---|---|---|
| Blend | **Effects > Blend** | |
| Blend along a path | **Effects > Blend along path …** | |
| Contour | **Effects > Contour** | `Ctrl+F9` |
| Envelope | **Effects > Envelope** | `Ctrl+F7` |
| Extrusion | **Effects > Extrude** | |
| True 3D | **Effects > 3D > Convert to 3D** | `Ctrl+Alt+3` |
| Distort | **Effects > Distort** | |
| Bevel | **Effects > Bevel …** | |
| Lens | **Effects > Lens …** | `Alt+F3` |
| Perspective | **Effects > Add Perspective** | |
| Transparency | **Effects > Transparency …** | |
| Blur | **Effects > Blur …** | |
| Drop shadow, inner shadow | **Drop Shadow** tool | |
| Block shadow | **Block Shadow** tool | |

For all effects:

- **Effects > Clear Effect** removes the effects of the selected objects.
- **Effects > Copy Effect > Effects From …** and **Effects > Clone Effect > Effects From …**: Select the target objects, choose the command, and click the object whose effects you want to apply.
- **Effects > Clone Effect > Linked to …** applies the effects in the same way but keeps them linked: when you later change the effects of the source, the effects of the targets change too. **Unlink** ends this; the effects stay as they are.
- **Arrange > Break Apart** (`Ctrl+K`) breaks blends, contours, extrusions, and block shadows apart into individual, ordinary objects.

## Blend

A blend creates a series of intermediate steps between two objects that gradually transform shape and color from one into the other.

1. Draw two objects, e.g. two stars in different colors.
2. Choose **Effects > Blend** (or the **Blend** tool).
3. Drag from the first object to the second.

When the blend is selected, the property bar shows:

| Field | Effect |
|---|---|
| **Blend Steps** | number of intermediate steps (1 to 999, default 20) |
| **Blend Direction (Rotation)** | additionally rotates the intermediate steps, in degrees |
| **New path: attach the blend to a path** | see below |
| **Reverse order (end at the bottom)** | moves the end object to the back |

If you then change one of the two end objects (shape, color, position), the blend follows.

<!-- Image: blend between two stars -->

### Blend along a path

1. Select the blend and a path (e.g. a curve or a circle) and choose **Effects > Blend along path …**.
2. If only the blend is selected, click the path after choosing the command.

When the blend is attached to a path, the property bar adds:

- **Detach from path**
- **Blend along full path**: distributes the steps along the entire length of the path.
- **Rotate all objects (along the path direction)**: aligns each step with the direction of the path.

[Video: Coil spring from two circles: blend along a path](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contour

The Contour effect creates evenly offset copies of the outline toward the inside or outside – like contour lines on a map.

1. Choose **Effects > Contour** (`Ctrl+F9`).
2. Drag on the object: away from the center for outward, toward the center for inward. The length of the drag determines the offset.

Settings in the property bar:

| Field | Effect |
|---|---|
| **To Center**, **Inside Contour**, **Outside Contour** | direction; **To Center** fills the object up to the center |
| **Contour steps** | number of lines |
| **Contour offset** | distance between the lines |
| **Fill color**, **Outline color** | color of the last step; the steps in between transition from the object's color to it |
| **Clear Contour** | removes the effect |

[Video: Designing a school flyer – radial gradient, blend, weld, SuperClip, contour](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distort

The **Distort** tool (**Effects > Distort**) deforms the outline of an object. Drag away from the object; the length of the drag determines the strength. The object becomes a curve in the process.

Choose the type in the property bar:

- **Push and Pull**: pulls the edges outward or inward (flower or star shapes).
- **Zipper**: adds zigzags to the outline. **Zipper frequency** sets their number. In addition: **Random** (the amplitude varies), **Smooth** (waves instead of zigzags), and **Local** (the amplitude decreases from the center outward).
- **Twister**: twists the outline in a spiral around the center.

## Drop shadow and inner shadow

The **Drop Shadow** tool (in the flyout of the interactive tools) places a soft shadow beneath the object or inside the object.

1. Choose the tool and drag on the object.
    - Drag from the center: a flat shadow, offset in the direction of the drag.
    - Drag from the bottom or top edge: a perspective shadow that looks as if cast on the ground.
2. Drag the end handle to change the shadow. The small slider on the line sets the opacity.

Settings in the property bar:

| Field | Effect |
|---|---|
| **Presets** | ready-made shadows, e.g. **Flat Bottom Right**, **Glow (Center)**, **Perspective Top**; for inner shadows **Inner Edge**, **Inner Glow**, **Inner Top Left**, etc. |
| **Shadow Type** | **Drop Shadow** (beneath the object) or **Inner Shadow** (inside the object, along the inner edges) |
| **Shadow angle**, **Shadow stretch** | slant and length of a perspective shadow |
| **Horizontal shadow offset** / **vertical** | offset of a flat shadow |
| **Shadow opacity** | how opaque the shadow is |
| **Shadow feathering** | how softly the edge fades out |
| **Shadow fade** | a perspective shadow becomes lighter toward its end |
| **Shadow color** | color of the shadow |
| **Shadow merge mode** | new shadows multiply with the background |
| **Clear Shadow** | removes the shadow |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Video: Lettering with a floral pattern and inner shadow – SuperClip in text](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Block shadow

The **Block Shadow** tool creates a solid vector shadow without a soft edge, like a block pushed into depth.

1. Choose the tool and drag from the object in the direction you want. With `Ctrl`, the direction snaps in 15° steps.
2. Drag the end handle to change direction and depth.

In the property bar: **Block shadow depth**, **Block shadow direction**, **Block shadow color**, **Expand block shadow**, **Simplify: omit the part under the object**, **Remove holes**, **Include the object's outline**, **Break Apart Block Shadow (Ctrl+K)**, and **Clear Block Shadow**.

## Envelope {#docker-envelope}

An envelope places a deformable frame around the object; the object adapts to the shape of the frame. Text remains editable as text.

1. Select the object and choose **Effects > Envelope** (`Ctrl+F7`). The **Envelope** docker opens.
2. Click **New Envelope**: a rectangular envelope appears around the object.
3. Drag the handles of the envelope to deform it.

In the docker and in the property bar:

- **Choose a preset:** ready-made shapes such as **Arc Up**, **Arc Down**, **Bulge**, **Waist**, **Flag**, **Perspective**, **Circle**, **Diamond**, **Pillow**, **Barrel**, **Shield**, **Heart**, or **Wave**.
- **Envelope from Object …**: uses the shape of another object as the envelope; then click that object.
- Modes for dragging the handles: **Straight Line Mode**, **Single Arc Mode**, **Double Arc Mode**, **Unconstrained Mode**.
- **Mapping:** how the object is mapped into the envelope: **Free**, **Horizontal**, **Original**, **Putty**, or **Vertical**.
- **Add New on Top of Existing Envelope**: a new envelope acts in addition to the existing one.
- **Clear Envelope**, **Apply**.

The same settings are available with the **Envelope** tool in the flyout of the interactive tools.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Video: Bending text into shape: envelope from object, gold gradient, and double contour](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusion

An extrusion extends the object into depth so that it looks three-dimensional.

1. Choose **Effects > Extrude** (or the **Extrude** tool).
2. Drag away from the object. The side faces extend to the mouse pointer.
3. Then drag the vanishing point handle to change direction and depth.

Settings in the property bar:

| Field | Effect |
|---|---|
| **Extrusion type** | **Small Back (Vanishing Point)**: the back gets smaller; **Parallel Back**: the back stays the same size |
| **Extrusion depth** | depth of the side faces |
| **Extrusion color** | color of the side faces |
| **Lighting (shading of the sides)** | shades the side faces lighter or darker depending on their direction |
| **Clear Extrusion** | removes the effect |

### Rotating the extrusion in space

Under **Rotate Extrusion**, you find a sphere: drag it to rotate the extrusion freely in space; with `Shift`, it rotates around the viewing axis. Enter exact values in the fields:

- **X:** rotation around the horizontal axis (tilt)
- **Y:** rotation around the vertical axis (pan)
- **Z:** rotation in the plane

**Reset Rotation** sets all angles to 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## True 3D {#docker-3d}

True 3D turns vector objects into bodies in space, which a ray tracer renders with light, material, shadows and reflections (on the graphics card, otherwise on the CPU).

- **Effects > 3D > Convert to 3D** (`Ctrl+Alt+3`) turns the selection into a 3D object; each object (a group as a whole) becomes a body of the same scene. **Convert to 3D individually** makes a separate 3D object for each object, and **Undo 3D** restores the original objects.
- **Insert primitive** (sphere, cube, cylinder, cone, torus, capsule), **Import 3D model (OBJ, STL)**, **Insert Flame** and **Flames from Body** are in the same menu.
- With the **Rotate in 3D** tool, you rotate the scene and bodies with the mouse and drag the lights as suns across the circle.

In the **3D** docker you set everything: **Shape** (depth, inflate, revolve, bevel, slices, position), **Material** (library, surface, pattern), **Light** and **Scene** (camera, environment, shadow on the page, quality, print and export). Every change is one undo step. All fields are described in the section [3D docker](#docker-3d-settings).

### 3D docker {#docker-3d-settings}

You open the docker via **Effects > 3D > 3D docker** or **Window > Dockers > 3D**; after **Effects > 3D > Convert to 3D** (`Ctrl+Alt+3`), **Insert primitive**, **Insert Flame** and **Import 3D model (OBJ, STL) …** it appears by itself. It shows the settings of the selected 3D object. Every change takes effect immediately and is a separate undo step. You can also calculate in the number fields, e.g. `120/4`.

**At the top of the docker**

- Title: the name of the 3D object (otherwise "3D object"). If no 3D object is selected, it says "No 3D object selected" with a hint, and the tabs are hidden.
- **Convert to 3D**: the selection becomes a 3D object; each object (a group as a whole) becomes a body of the same scene. The button only appears if the selection contains objects that are not 3D yet.
- **Individually**: each selected object becomes its own 3D object. Only appears if several objects are selected.
- **Undo 3D**: back to the objects the 3D object was created from. If it has been moved, rotated or scaled since, this also applies to the original objects. Only appears for converted 3D objects; primitives, flames and models have no original objects.
- **Body:** chooses which bodies the body-related fields apply to (the **Shape** tab without the **Entire Scene** group, and the **Material** tab):
    - **All bodies** (with only one body, the entry is called **Entire object**)
    - a single body, e.g. **Body 2** or **Body 2: Flame**; combined bodies carry the suffix "(welded)", "(trims)" or "(intersect)"

    The fields show the values of the selected body or of the first one; a change applies to all selected bodies. Fields that do not suit the kind of body are hidden, and so are groups without a matching field.
- Status line at the very bottom: "Rendering …", then "Rendering: … of … samples", at the end "Rendered with …: … samples, … s" with the rendering method (e.g. CPU or Vulkan) and any error message.

> **Tip:** A flame on a 3D object (**Insert Flame** with a 3D object selected, **Flames from Body**) is a separate body of the scene. Select it under **Body:** so that the **Fire** group appears.

**Shape tab**

| Field | Effect | Range (default) |
|---|---|---|
| **"Shape" group** | Form of the body | |
| **Type:** | How the outline becomes a body: **Extrude** pulls it straight into depth, **Inflate** bulges the surface forward, **Revolve** rotates the outline around a vertical axis. Only for bodies made from vector objects. | Extrude, Inflate, Revolve (Extrude) |
| **Primitive:** | Form of the primitive. Only for primitives. | Sphere, Cube, Cylinder, Cone, Torus, Capsule (as inserted) |
| **Depth:** | Extrude: depth of the body. Inflate: height of the bulge. Flames from a body: depth of the surface the flames rise from. | 0.1 to 2000 mm (when converting, 20% of the shorter side of the selection, 1 to 40 mm) |
| **Bulge depth inward:** | Only for Inflate: how far the bulge reaches inward from the edge, in % of the shape. | 1 to 100% (100%) |
| **Bulged front and back** | Only for Inflate: the back bulges as well. | on/off (off) |
| **Rotation axis:** | Only for Revolve: position of the axis across the width of the outline, 0% = left edge, 100% = right edge. | 0 to 100% (0%) |
| **Width:** | Only for primitives: width; for sphere, cylinder, cone and capsule the diameter, for the torus the outer diameter. | 0.1 to 5000 mm (40 mm) |
| **Height:** | Primitives except sphere and torus: height. | 0.1 to 5000 mm (40 mm) |
| **Depth:** | Only for cube and torus: for the cube the depth, for the torus the thickness of the tube. | 0.1 to 5000 mm (cube 40 mm, torus 12 mm) |
| **Round edges:** | Only for cube and cylinder: radius of the rounded edges; takes effect up to at most half the smallest dimension. | 0 to 1000 mm (0 mm) |
| **Top radius:** | Only for the cone: radius at the top in % of the base radius; 0% = pointed, 100% = as wide as at the bottom. | 0 to 100% (0%) |
| **Scale:** | Only for 3D models (OBJ, STL): size of the model. | 1 to 10000% (100%) |
| **"Fire" group** | Only for flames. Particles rise from the source, swirl, cool down and turn into smoke. | |
| **Flame height:** | How high the flames rise. | 0.5 to 5000 mm (four times the source width, inserted on its own 24 mm; flames from a body: 70% of the height of the outline) |
| **Source width:** | Diameter of the horizontal disc the flames rise from (like a wick). Only for inserted flames, not for flames from a body. | 0.1 to 5000 mm (inserted on its own 6 mm; on a 3D object 30% of the narrower dimension (width or depth) of the topmost body, 1 to 60 mm) |
| **Turbulence:** | How strongly the flames swirl. | 0 to 100% (30%; flames from a body 45%) |
| **Temperature:** | Temperature in the hottest part; the color comes from it. Hotter = brighter and whiter. Guide values: embers 1000 K, wood fire 1400 K, candle 1900 K, gas flame 2200 K. | 800 to 12000 K (1900 K; flames from a body 1500 K) |
| **Brightness:** | Luminosity of the flames. | 0 to 1000% (100%) |
| **Smoke:** | Smoke above the flames. | 0 to 100% (0%) |
| **Random seed:** | A different value gives a different flame. | 1 to 99999 (1) |
| **"Combination" group** | Only if a single body from the second one onward is selected under **Body:**, not for models and flames. **Arrange > Shaping** (Weld, Trim, Intersect) creates such combinations when you apply it to 3D objects. | |
| **With preceding bodies:** | How the body acts on what the preceding bodies produce since the last separate body: **Separate** (stands on its own), **Welded** (merges with them), **Trims** (cuts its shape out of them), **Intersect** (only the common part remains). For Trims and Intersect, the body is a tool and itself invisible. | Separate, Welded, Trims, Intersect (Separate) |
| **Smooth blend:** | Smooth transition between the combined bodies over this width; 0 = sharp edge. Not for **Separate**. | 0 to 1000 mm (0 mm) |
| **"Cut into Slices" group** | Not for models and flames. | |
| **Slices:** | Cuts the body into this many horizontal slices. | 1 to 64 (1 = **none**) |
| **Gap:** | Distance between the slices. From 2 slices. | 0 to 1000 mm (2 mm) |
| **Rotation per slice:** | Each slice is rotated this much further around the vertical axis. From 2 slices. | −180 to 180° (0°) |
| **Colors:** | **All the same**, **Rainbow** (starting from the base color) or **Darker toward the bottom**. From 2 slices. | All the same, Rainbow, Darker toward the bottom (All the same) |
| **"Bevel" group** | Only for the type **Extrude**. | |
| **Bevel:** | Shape of the front edge. | None, Flat, Round, Cove (None) |
| **Width:** | How far the bevel reaches into the surface. Not for **None**. | 0 to 500 mm (1 mm) |
| **Depth:** | How far the bevel reaches into the depth. Not for **None**. | 0 to 500 mm (1 mm) |
| **Same bevel on the back** | The back edge gets the same bevel as well. Not for **None**. | on/off (off) |
| **"Body Position" group** | Applies to the bodies selected under **Body:**. | |
| **Rotation x:** | Rotates the body around its own center; positive values tilt the top edge backward. | −360 to 360° (0°) |
| **Rotation y:** | Positive values turn the right side backward. | −360 to 360° (0°) |
| **Rotation z:** | Rotates in the plane; positive values clockwise. | −360 to 360° (0°) |
| **Offset x:** | Moves the body; positive = to the right. | −10000 to 10000 mm (0 mm) |
| **Offset y:** | Positive = downward, as on the page. | −10000 to 10000 mm (0 mm) |
| **Offset z:** | Positive = toward the camera. | −10000 to 10000 mm (0 mm) |
| **Casts shadows** | The body casts shadows. | on/off (on) |
| **Receives shadows** | Shadows appear on the body. | on/off (on) |
| **"Entire Scene" group** | Always applies to the whole 3D object. | |
| **Rotation x:** | Rotates the whole scene around its center, directions as above. | −360 to 360° (0°; primitives except the sphere −20°) |
| **Rotation y:** | as above | −360 to 360° (0°; primitives except the sphere 30°) |
| **Rotation z:** | as above | −360 to 360° (0°) |
| **Bodies cast shadows on each other** | The bodies shade each other. Only with several bodies. | on/off (on) |

Below the tab there is the hint: with the **Rotate in 3D** tool (**Effects > 3D > Rotate in 3D**) you rotate the scene and bodies directly with the mouse.

**Material tab**

The fields apply to the parts of the bodies selected under **Body:** and **Part:**. A part has its own shape and its own material: in a group each object becomes a part, in text each color, in 3D models each material group.

| Field | Effect | Range (default) |
|---|---|---|
| **Part:** | **All parts** or a single part (**Part 1**, **Part 2** … or its name). Can only be chosen if a single body with several parts is selected under **Body:**. | (All parts) |
| **"Library" group** | Ready-made materials: procedural ones (sharp at any size, previewed as a rendered sphere) and photo materials. | |
| Category (drop-down list) | Shows only one category, e.g. Wood, Stone, Wall, Floor, Metal, Fabric and Leather, Plastic and Paint, Nature, Other. | **All** and the available categories (All) |
| Search field **Search** | Filters by name, ID and source; with several words, all of them must occur. | (empty) |
| List | A click applies the material to the selected parts and replaces their entire material. The size of the pattern depends on the body: for photo materials 60% of its largest dimension (5 to 2000 mm), procedural patterns in proportion to that. Context menu: **Apply**, **Remove from Library** (downloaded ones only), source. The tooltip names source and license. | |
| **More Materials …** | Opens the **Download Materials** dialog (ambientCG, Poly Haven). | |
| Source note | Photo materials and HDRIs from ambientCG and Poly Haven, free to use (CC0); the links open the websites. | |
| **"Surface" group** | | |
| **Color:** | Base color; a click opens the color picker. If you give the 3D object a new fill color, all parts get this color. | color field (when converting, the fill color, without a fill the outline color; images white; primitives #c83c28, a red) |
| **Separate color for sides and bevel** | Sides and bevel get their own color; when switched on, a somewhat darker version of the color. | on/off (off; converted images on) |
| **Side color:** | Color of the sides and the bevel. Only if the field above is switched on. | color field (converted images #ebebeb, light gray) |
| **Highlights:** | Strength of the specular highlights. | 0 to 100% (60% when converting and for primitives; images 30%) |
| **Roughness:** | 0% = smooth, higher = more matte. In the library e.g. Chrome 2%, White Marble 6%, Concrete 85%. | 0 to 100% (20%) |
| **Metallic:** | 100% = metal; the color is then the color of the reflection (chrome, gold, copper). | 0 to 100% (0%) |
| **Reflection:** | Clear reflection on the surface; in the library e.g. Jade 5%, White Marble 8%. | 0 to 100% (0%) |
| **Transparency (glass):** | Makes the part transparent like glass; Clear Glass 95%, Diamond 100%. | 0 to 100% (0%) |
| **Refractive index:** | How strongly the transparent material refracts light: water 1.33, glass 1.5, crystal glass 1.6, diamond 2.42. Only with **Transparency** above 0. | 1.00 to 3.00 (1.50) |
| **Translucency:** | Light enters and scatters inside, as with marble, wax, jade or skin; Candle Wax 85%, Jade 80%. | 0 to 100% (0%) |
| **Light penetration:** | How far the light gets inside on average. Only with **Translucency** above 0. | 0.05 to 500 mm (3 mm) |
| **Glow:** | The part glows by itself. | 0 to 100% (0%) |
| **Brushed (directional sheen):** | Sheen in grooves as on brushed metal; the grooves run along the x direction of the body. | 0 to 100% (0%) |
| **Dispersion (fire):** | Splits the light in the transparent material into colors, the "fire" of a diamond; 100% corresponds to a difference in refractive index from blue to red of 0.1. Diamond 44%, Crystal Glass 15%. Only with **Transparency** above 0. | 0 to 100% (0%) |
| **"Pattern" group** | | |
| **Pattern:** | Image or procedural pattern on the surface: None, Image, Checker, Stripes, Wood, Marble, Noise, Brushed, Granite, Concrete, Bricks, Tiles, Hexagons, Terrazzo, Cork, Leather, Fabric, Carbon, Hammertone, Rust, Metallic Flakes, Floorboards, Diamond Plate, Plaster, Camouflage, Dots, Waves, Clouds, Lava, Scales, Herringbone, Wickerwork, Perforated Metal, Malachite. | 34 entries (None; converted images: Image) |
| **Projection:** | How the pattern is applied to the body: **Planar** (in the plane of the page; a converted image lies as before), **Cube**, **Cylinder**, **Sphere**, **UV (model)** (image coordinates of a 3D model). If you choose a procedural pattern, **UV (model)** changes to **Cube**. Not for **None**. | Planar, Cube, Cylinder, Sphere, UV (model) (Planar; from the library Cube) |
| **Size:** | Size of one repetition of the pattern. Not for **None**. | 0.1 to 10000 mm (10 mm; from the library according to the size of the body) |
| **Color 2:** | Second color of the procedural pattern. Only for procedural patterns (not **None** and **Image**). | color field (#3c3c3c) |
| **Color 3:** | Third color of the procedural pattern; not every pattern uses it. Only for procedural patterns. | color field (#141414) |
| **Bump:** | The pattern looks three-dimensional. Only for procedural patterns. | 0 to 100% (0%; Oak from the library 15%) |
| **Texture depth:** | Strength of the surface texture. Only for photo materials with a normal map. | 0 to 400% (100%) |

**Light tab**

At the very top is the list of lights, each line with a color field and e.g. "Light 1: Sun, 135°, elevation 50°, 90%" (kind, direction, elevation, strength). The kind is **Sun**, **Point Light**, **Spotlight**, **Tube** or **Panel**. A click selects the light for the fields below. A new scene has two lights: a key light (sun, direction 135°, elevation 50°, strength 90%, casts shadows) and a fill light (direction −40°, elevation 25°, strength 35%, without shadows).

| Field | Effect | Range (default) |
|---|---|---|
| **Add Light** | Adds a light and selects it: sun, direction 45°, elevation 35°, strength 50%. | |
| **Remove** | Removes the selected light. | |
| **"Selected Light" group** | Only if a light is selected. | |
| **Light type:** | Preset for the selected light (see below); sets type, size, distance, color temperature and strength, the sun presets also the sky. Afterwards the list shows **Choose Preset …** again. | Choose Preset …, Studio Spotlight, Softbox, Neon Tube, Indirect LED Light, Light Bulb, Direct Sunlight, Overcast Sunlight, Sun Behind Fog, Morning Light, Evening Light |
| **Direction:** | Where the light comes from: 0° = from the right, increasing counterclockwise. | −360 to 360° (135°) |
| **Height:** | 0° = grazing, 90° = from the front. | 0 to 90° (50°) |
| **Type:** | **Sun or point light**, **Tube** (neon tube) or **Panel** (softbox, indirect LED light). Tube and panel stand at the set distance from the center of the scene and face it. When switching to tube or panel, distance 0 becomes a distance of 500 mm; a tube whose diameter would be more than half its length gets 600 × 26 mm. | Sun or point light, Tube, Panel (Sun or point light) |
| **Offset:** | Distance from the center of the scene. 0 = **infinite (sun)**. A point light with a distance is a glowing sphere (light bulb). The strength applies at the center of the scene: farther away = equally bright there, but more parallel light and harder shadows. Tube and panel at least 10 mm. | 0 to 1000000 mm (0 = infinite) |
| **Diameter:** | Point light with a distance: diameter of the glowing sphere. | 1 to 100000 mm (60 mm) |
| **Length:** | Only for the tube: length. | 1 to 100000 mm (see **Type:**, typically 600 mm) |
| **Diameter:** | Only for the tube: diameter. | 1 to 10000 mm (see **Type:**, typically 26 mm) |
| **Width:** | Only for the panel: width. | 1 to 100000 mm (60 mm) |
| **Panel height:** | Only for the panel: height. | 1 to 100000 mm (60 mm) |
| **Beam angle:** | Point light with a distance: opening angle; above 0 it becomes a spotlight. | 0 to 179° (0 = **all around**) |
| **Soft cone edge:** | Over what % of the cone the light fades out. Only with **Beam angle** above 0. | 1 to 100% (30%) |
| **Color:** | Color of the light. | color field (#ffffff, white) |
| **Color temperature:** | Light color in kelvin, in addition to the color; 0 = **off (color only)**, values below 1000 K become 1000 K. Guide values: candlelight 1900 K, light bulb 2700 K, halogen 3200 K, neon 4000 K, midday sun 5500 K, overcast sky 6500 K. | 0 to 20000 K, step 100 K (off) |
| **Strength:** | Brightness of the light at the center of the scene. | 0 to 400% (90%) |
| **Casts shadows** | The light casts shadows. | on/off (on) |
| **Sun size:** | Only for the sun (point light without distance): size of the sun disc; larger = softer shadows. | 0 to 100% (25%) |
| **"Ambient Light" group** | | |
| **Fill light:** | How strongly the light of the surroundings (photo studio or sky) brightens the scene. | 0 to 100% (18%) |

The presets under **Light type:** set the color to white and **Casts shadows** on, plus:

- Lamps:
    - **Studio Spotlight**: point light, distance 700 mm, diameter 80 mm, beam angle 35°, edge 35%, 5600 K, strength 110%
    - **Softbox**: panel 500 × 500 mm, distance 600 mm, 5600 K, strength 95%
    - **Neon Tube**: tube 600 mm long, 26 mm diameter, distance 350 mm, 4300 K, strength 80%
    - **Indirect LED Light**: panel 1000 × 160 mm, distance 450 mm, 3200 K, strength 70%
    - **Light Bulb**: point light, distance 400 mm, diameter 60 mm, 2700 K, strength 85%
- Suns (they also set the environment to **Sky (position of the sun)** and remove an HDRI):
    - **Direct Sunlight**: sun size 2%, 5500 K, strength 120%; haze 2.5, cloud cover 0%
    - **Overcast Sunlight**: size 100%, 6500 K, strength 35%; haze 6, cloud cover 85%
    - **Sun Behind Fog**: size 40%, 5000 K, strength 60%; haze 9, cloud cover 45%
    - **Morning Light**: low from the left (direction 165°, elevation 30°), size 4%, 3600 K, strength 100%; haze 3, cloud cover 0%
    - **Evening Light**: low from the right (direction 15°, elevation 25°), size 5%, 2600 K, strength 90%; haze 4.5, cloud cover 5%

Below the tab there is the hint: with the **Rotate in 3D** tool you drag the lights as suns across the circle; hold down `Shift` to change their distance (all the way out = infinitely far, like the sun).

**Scene tab**

| Field | Effect | Range (default) |
|---|---|---|
| **"Camera" group** | | |
| **Offset:** | Distance of the camera from the target; closer = stronger perspective. Not with parallel projection. | 10 to 100000 mm (800 mm) |
| **Pan:** | Camera sideways around the target; positive = camera to the right. | −180 to 180° (0°) |
| **Tilt:** | Camera up and down; positive = camera upward. | −89 to 89° (0°) |
| **Parallel projection (no vanishing point)** | Image without a vanishing point: parallel edges stay parallel. | on/off (off) |
| **Aperture (depth of field):** | Aperture diameter; above 0 only the focal plane is sharp, in front of and behind it the image becomes blurred. Not with parallel projection. | 0 to 200 mm (0 = no depth of field) |
| **Focal plane:** | Position of the sharp plane in front of (−) or behind (+) the target. Only with **Aperture** above 0. | −5000 to 5000 mm (0 mm) |
| **Bloom:** | Bright spots glow into their surroundings. | 0 to 200% (20%) |
| **Star filter:** | Star-shaped rays on highlights. | 0 to 200% (0%) |
| **"Environment" group** | What is reflected in the scene and lights it from all around. | |
| **Without HDRI (photo studio or sky)** | Button: removes the HDRI; instead of an environment photo, a computed photo studio with softboxes or a sky for the position of the sun. | |
| Category, search field **Search**, list | HDRI environments (all-around photos); selection and search as in the **Material** tab, categories e.g. Studio, Outdoor, Indoor. A click sets the HDRI; it is reflected and lights the scene. | (no HDRI) |
| **More HDRIs …** | Opens the **Download HDRI Environments** dialog (Poly Haven). | |
| **Rotation:** | Rotates the HDRI around the axis perpendicular to the page. Only with an HDRI. | −360 to 360° (0°) |
| **Strength:** | Brightness of the HDRI. Only with an HDRI. | 0 to 1000% (100%) |
| **Without HDRI:** | **Photo Studio** or **Sky (position of the sun)**; the position of the sun comes from the first sun among the lights. Only without an HDRI. | Photo Studio, Sky (position of the sun) (Photo Studio) |
| **Haze:** | Only for the sky: 2 = clear, 10 = hazy. | 2.0 to 10.0 (3.0) |
| **Cloud cover:** | Only for the sky. | 0 to 100% (0%) |
| **Walls:** | Only for the photo studio: color of the walls. | color field (#70747e, gray) |
| **Floor:** | Only for the photo studio: color of the floor. | color field (#e2e5ec, light gray) |
| **"Page" group** | The page lies like a floor below the lowest point of the bodies. | |
| **Cast shadow onto the page** | The bodies cast a shadow onto the page. | on/off (on) |
| **Opacity:** | Opacity of this shadow. Only if the field above is switched on. | 0 to 100% (55%) |
| **Distance from page:** | The page lies this many mm below the lowest point. Only if **Cast shadow onto the page** is switched on. | 0 to 1000 mm (0 mm) |
| **"Rendering" group** | | |
| **Quality:** | **Draft**: 1 sample per pixel, 3 light bounces, without ambient occlusion. **Normal**: 16 samples, 6 light bounces. **High**: 64 samples, 10 light bounces. In the view, TANGENTA renders four times as many samples and refines the image step by step. | Draft, Normal, High (Normal) |
| **"Print and export" group** | See also [3D in print and export](#print-3d). | |
| **Output:** | **High-resolution raster**: the rendered image at output resolution. **Simplified vector**: flat areas shaded by the lights instead of an image, the shadow in steps; only for opaque, non-reflective scenes without glass, fire and depth of field, otherwise the image is output. | High-resolution raster, Simplified vector (High-resolution raster) |
| **Maximum resolution:** | PDF, SVG and EPS render the 3D image at this resolution, printers and images with fewer dpi at their own. At 600 dpi no pixels are visible in print. Only for **High-resolution raster**. | 72 to 2400 dpi, step 100 (600 dpi) |
| **Samples:** | Samples per pixel for print and export; more = smoother soft shadows and smoother glass, but slower. 0 = **as quality**. Only for **High-resolution raster**. | 0 to 4096, step 16 (as quality) |
| **Edges as vector path (sharp at any magnification)** | In PDF, SVG and print, the bodies are clipped with their outline as a vector path; shadows on the page and glow stay soft. Only for **High-resolution raster**. | on/off (on) |

Below the tab there is the hint: you choose the rendering method (graphics card or CPU) under **Tools > Options > Global > 3D**.

More information: [3D in print and export](#print-3d), [Download materials and environments](#dlg-material-download), [True 3D](#docker-3d).

### Download materials and environments {#dlg-material-download}

In the material library of the **3D** docker, **More Materials …** or **More HDRIs …** (for the environments) fetch additional surfaces from the internet. The dialog is called **Download Materials** or **Download HDRI Environments**.

| Field | Effect |
|---|---|
| **Source:** | **ambientCG** (materials only) or **Poly Haven**; all content may be used freely (CC0) |
| Search field and **Search** | search term in English, e.g. wood, marble, metal or studio, sunset, forest |
| List | the results with thumbnails; select one or more |
| **Load More** | fetches more results |
| **Resolution:** | **1K**, **2K** or **4K**: 1K is enough for most objects on the page, 4K for large areas in print |
| **Download** | downloads the selected entries and adds them to the library |

A bar shows the progress, and the result appears below it. In the library's context menu, **Remove from Library** removes a downloaded entry again; the source is shown in the tooltip.

### 3D in print and export {#print-3d}

On screen you see the 3D object at screen resolution. When printing and when exporting as PDF, SVG, EPS or image, TANGENTA renders it again, as finely as the output needs – no pixels are visible in print:

- **PDF, SVG and EPS** get the image at the scene's **Maximum resolution** (default 600 dpi). **Printers** and **images** (PNG, JPEG, TIFF …) get their own resolution, at most that of the scene.
- **Edges as vector path**: in PDF, SVG, EPS and in print, the bodies are clipped with their outline as a vector path. The edge against the page therefore stays sharp at any magnification. Shadows on the page, glow and flames are not part of the outline: they stay soft and are not cut off. With depth of field (aperture), the edges are intentionally blurred; then there is no clipping.
- Large images are rendered in tiles and written to the PDF as several images; this keeps memory use low, even at 1200 dpi and more. Very large objects are limited to at most 400 megapixels.
- While rendering, a window shows the progress; **Cancel** stops printing or exporting without writing half a file.
- The result is remembered: a second export of the same scene at the same resolution does not render it again.

You find the settings in the **3D** docker, **Scene** tab, **Print and export** group:

| Field | Effect |
|---|---|
| **Output** | **High-resolution raster**: the rendered image as above. **Simplified vector**: vector areas only, see below |
| **Maximum resolution** | resolution of the 3D image in PDF, SVG and EPS, upper limit for printers and images (72 to 2400 dpi) |
| **Samples** | samples per pixel for print and export; **as quality** uses the quality level of the scene. More samples make soft shadows and glass smoother, but take longer. |
| **Edges as vector path** | clip the bodies with their outline (off: the 3D image is output unchanged) |

Tip: For posters and large prints, 600 dpi is usually enough; the sharp edge comes from the vector path, not from the resolution.

**Simplified vector** outputs the 3D object without any image: the bodies are broken down into faces of the same orientation, each face is shaded in one color according to the lights of the scene, and neighboring faces of the same color are merged. Flat sides thus become one area each, curved parts become bands. The shadow on the page becomes three semi-transparent steps. This is suitable for cutting plotters, screen printing, logos and files that should stay small. Reflections, highlights, fine pattern details and shadows that bodies cast on each other are missing. Scenes with glass, reflection, fire or depth of field cannot be output as vectors; they are still output as an image. On screen, the rendered view remains.

## Perspective

**Effects > Add Perspective** places a quadrilateral with four corner handles over the selected object. Drag the corners to distort the object in perspective, e.g. so that it looks as if it were lying on an inclined surface. The object is converted to curves in the process. `Esc` ends the tool.

[Video: Grooved 3D lettering made of lines – perspective, distort, blend](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparency

**Effects > Transparency …** selects the **Transparency** tool. Drag across the object to create a transparency gradient. Choose the type in the property bar:

- **None**, **Uniform**, **Linear**, **Radial**, **Conical**, or **Pattern**
- **Start:** and **End:** transparency at the start and end of the gradient (for **Uniform**, only **Start:**)
- **Merge Mode**: see below
- for **Pattern**: **Choose transparency pattern …**

When you click a node of the gradient, a small window next to it shows the transparency of that node.

You can also set a simple, uniform transparency in the [Object Properties](05-fuellung-kontur.md#docker-properties) docker.

## Blur

**Effects > Blur …** selects the **Blur** tool. It works like the Transparency tool: uniformly or as a gradient dragged across the object. Blur works on any object, including groups, text, and images; the paths stay sharp and editable.

## Merge modes

The merge mode determines how an object is combined with everything beneath it. You set it in the property bar of the Transparency tool or in the **Object Properties** docker under **Merge mode:**.

The choices include **Normal**, **Multiply**, **Screen**, **Overlay**, **Soft Light**, **Hard Light**, **Color Dodge**, **Color Burn**, **Add**, **Subtract**, **Difference**, **Exclusion**, **If Lighter**, **If Darker**, **Hue**, **Saturation**, **Color**, **Luminosity**, and **Invert**.

> **Tip:** **Multiply** tints a photo without lightening the dark areas – for example, with a red rectangle over a black-and-white image.

[Video: Photo with a frayed frame and red tint – frame effect and multiply](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lens {#docker-lens}

A lens changes how everything beneath it looks – the lens object acts like a filter or a magnifying glass.

1. Draw a shape over the objects, e.g. a circle, and select it.
2. Choose **Effects > Lens …** (`Alt+F3`). The **Lens** docker opens.
3. Under **Type:**, choose the lens, set the values, and click **Apply**.

| Type | Effect |
|---|---|
| **Brighten** | lightens (or darkens) |
| **Color Add** | adds a color |
| **Color Limit** | lets only one color through |
| **Custom Color Map** | maps brightness to a range between two colors (**From:** / **To:**) |
| **Fish Eye** | bulges the image beneath the lens (**Rate:**) |
| **Heat Map** | false colors like a thermal camera (**Palette rotation:**) |
| **Invert** | inverts the colors |
| **Magnify** | magnifying glass (**Amount:**) |
| **Tinted Grayscale** | grayscale in one color |
| **Transparency** | makes the lens translucent |
| **Wireframe** | shows underlying objects only as outlines in their own outline and fill color |
| **Bitmap Effect** | applies a bitmap effect (**Effect:**) to the area beneath the lens |

More settings:

- **Frozen**: what the lens currently shows becomes separate objects that you can move.
- **Viewpoint**: the lens shows what lies around this point (**x:**, **y:**) instead of what lies directly beneath it.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Bevel {#dlg-bevel}

**Effects > Bevel …** gives the selected area a three-dimensionally lit edge.

| Field | Effect |
|---|---|
| **Style:** | **None**, **Soft Edge**, or **Emboss** |
| **Offset:** | **To center** or a fixed **Distance:** in mm from the edge |
| **Intensity:** | strength of light and shadow |
| **Light direction:** | the direction the light comes from (0 to 360°) |
| **Light elevation:** | how high the light is (1 to 89°) |

## SuperClip {#superclip}

With SuperClip, you place photos, patterns, or graphics inside a frame: in a shape, a circle, or even in text. Only what lies inside the frame is visible; the contents remain movable and replaceable.

**Placing contents inside a frame:**

1. Select the contents, e.g. a photo.
2. Choose **Effects > SuperClip > Place Inside Frame …**.
3. Click the frame.

Faster by dragging: drag the content over the frame with the Pick tool and press `W` before releasing – the content goes into the frame (added to existing content). With `R` instead of `W`, it replaces the existing content.

**More commands in the Effects > SuperClip menu:**

| Command | Effect |
|---|---|
| **Extract Contents** | takes the contents back out of the frame |
| **Edit SuperClip** | selects the contents so you can move, scale, or change them |
| **Finish Editing** | returns to the frame |
| **Create Empty SuperClip Frame** | turns the selected object into an empty frame for contents you add later |
| **Lock Contents to SuperClip** | the contents move along with the frame |
| **Show Outside (Cut Out Shape)** | shows the contents only outside the frame: the frame's shape becomes a hole |
| **Hide Frame (Mask Only)** | the frame itself is not shown and only acts as a mask |
| **Center Contents**, **Fit Contents Proportionally**, **Fill Frame Proportionally**, **Stretch Contents to Fit Frame** | fits the contents to the frame |

When a SuperClip is selected, a small bar appears above the drawing with **Edit SuperClip**, **Select SuperClip contents**, **Extract Contents**, **Lock Contents (moves with the frame)**, and **Fit Contents**. When editing, finish with **Done** or `Esc`.

### Images as masks

An image can be the frame as well. If it is cut out (see [Cutout Assistant](08-bitmaps.md)), it is not the image
rectangle that clips but the subject: where the image is opaque the contents show, where it is transparent they do
not. This lets you fill the silhouette of a person with a pattern or a second photo, for example.

**Show Outside (Cut Out Shape)** reverses this: the contents get a hole in the shape of the subject, such as lettering
with the silhouette cut out of it. **Hide Frame** no longer shows the image itself; it then only acts as a mask. You can
also switch both in the bar on the SuperClip. Everything stays non-destructive: **Extract Contents** brings the
originals back.

The quickest way is the shaping commands (chapter [Objects](04-objekte.md)): **Trim** with a cut-out image as the tool
cuts its subject out of the target, **Intersect** keeps only the part of the target that lies within the subject. It
also works the other way round: a photo can be trimmed with a vector shape without turning it into a curve.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Video: Designing a complete real estate flyer – photo frames, SuperClip, and typography](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Adjustments {#docker-adjustments}

The **Adjustments** docker (**Window > Dockers > Adjustments**) corrects images directly with sliders, without a dialog. It works on the selected object – images as well as vector objects, text and groups. The adjustments are added to the effect stack as live effects: the object itself stays unchanged and the values can be changed at any time.

| Section | Sliders |
|---|---|
| **White balance** | Temperature (cooler–warmer), Tint (green–magenta) |
| **Light** | Brightness, Contrast, Highlights, Shadows, Midtones |
| **Colour** | Hue, Saturation, Lightness |
| **Colour balance** | Cyan–Red, Magenta–Green, Yellow–Blue |

- Click a title to expand or collapse a section.
- The **check box** on the right switches a section off and on again – handy for comparing with the original.
- The **reset** arrow sets a section back to zero, **Reset all** at the bottom resets everything.
- **Presets** at the top sets several sliders at once (for example *Warmer*, *Lighten shadows*, *Vivid colours*, *Black and white*). Use **+** to save the current settings as your own preset.
- **Apply** converts the object with all its effects into an image; after that the adjustments can no longer be changed.

Releasing a slider creates one undo step. The sections also appear in the **Effects** docker, where they can be reordered.

## Bitmap effects on vector objects {#docker-effects}

The filters from the **Bitmaps** menu (blur, artistic effects, frames, etc.) also work on vector objects and text. There they do not change the objects but are attached as a **live effect**: the object remains editable, and the effect is recalculated with every change. On an image, by contrast, the filters change the pixels. The chapter [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) describes the individual filters.

The **Effects** docker (**Window > Dockers > Effects**) lists the live effects of the selected object, from top to bottom in the order in which they are applied.

| Control | Effect |
|---|---|
| Checkmark (eye) | turn the effect on or off |
| Double-click an effect, **Edit …** | open the effect's settings |
| **Move Up (apply earlier)** / **Move Down (apply later)** | change the order |
| **Delete Effect** | remove the effect |
| **Apply Effects** | converts the object together with its effects into a bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Video: Bitmap effects at a glance: 8 effects on one photo](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Path effects {#docker-path-effects}

Path effects change the shape of an object without destroying it: you keep editing the original shape (for example with the Shape tool), while the result is drawn and exported. The **Path effects** docker (**Window > Dockers > Path effects**) lists the effects of the selected object; they apply in order.

| Effect | Effect on the shape |
|---|---|
| **Roughen** | displaces the line randomly across its direction: **Spacing:** between points, **Strength:** of the displacement, **Random seed:** for a different pattern, **Smooth** for round instead of jagged transitions |
| **Round corners** | rounds all sharp corners with the **Radius:** |
| **Bend** | curves the shape along an arc; **Bend:** in % of a semicircle, negative bends downwards |
| **Pattern along path** | repeats a shape along the line (**Repeat**) or stretches it once over the whole length; **Spacing:** between repetitions, **Width:** across the line |
| **Mirror symmetry** | adds the mirror image across an axis through **Centre X:** / **Centre Y:** at the angle **Axis:** |
| **Rotational symmetry** | adds **Count:** rotated copies around the centre |

Choose the effect in the list at the top and click **Add**. For **Pattern along path**, select the line and the pattern shape together; the topmost selected object becomes the pattern. The check box in front of an effect turns it off and on, **Up** / **Down** change the order, and **Remove** deletes it. **Arrange > Convert to Curves** turns the result into a fixed curve.

### Symmetry drawing

With **Draw new shapes symmetrically**, all newly drawn curves, rectangles, ellipses and polygons automatically get a symmetry effect: **Mirror** across an axis (angle **Axis:**) or **Rotate** with **Count:** copies. Set the centre with **Page centre**, **Selection centre** or as numbers. While the mode is on, the drawing area shows the axis or the spokes as an orange dashed line.

### Perspective drawing

In the **Perspective drawing** area, switch on **Draw new shapes on the plane** and choose the **Plane:** **Floor**, **Left wall**, **Right wall** or **From selection**. For the last one, first select a quadrilateral, for example a curve with four nodes, and click **Use the selected quadrilateral**. The plane appears as a blue grid.

Whatever you now draw with the Rectangle, Ellipse, Polygon or curve tools lies on the plane: a rectangle becomes a trapezoid in the grid, a circle a perspective ellipse. The corners you drag stay where you dragged them. The shapes keep the **Perspective** path effect and remain editable flat; together with symmetry drawing, the copies are created on the plane.

## Symbols and clones {#docker-symbols}

Symbols and clones are references to an original: when you change the original, all references change with it. This saves work with logos, icons, or decorative elements that appear multiple times.

### Clones

1. Select an object.
2. Choose **Edit > Clone**.

You can move, scale, and rotate the clone. It takes its shape, color, and effects from the original.

### Tiled clones {#dlg-tiled-clones}

**Edit > Tiled clones …** creates a pattern of rows and columns from a selected object. The preview shows the result immediately.

| Setting | Effect |
|---|---|
| **Rows:** / **Columns:** | size of the grid; the original forms the top-left tile |
| **Symmetry:** | **Shift**, **Mirror columns**, **Mirror columns and rows**, **Rotate 180° alternately** or **Rotate by 90° (4-fold rosette)** |
| **Horizontal gap:** / **Vertical gap:** | gap between the tiles in % of the object size (negative: overlapping) |
| **Shift per row:** | shifts each row by % of the width, for example 50 % for a brick pattern |
| **Rotate:** / **Scale:** | rotation in degrees and size change in % that grows from column to column (left field) or row to row (right field) |
| **Linked clones (follow the original)** | the tiles are clones: change the original, and the whole pattern changes. Without this option, independent copies are created |
| **Hue (copies only):** | for copies, rotates the hue of fill and outline per column or row by the given angle |

The tiles are placed in a group "Tiled clones" next to the original.

### Symbols

1. Select one or more objects.
2. Choose **Edit > Symbol > New Symbol …** and enter a name.

The objects become the symbol definition; an instance of the symbol takes their place.

The **Symbol Manager** docker (**Edit > Symbol > Symbol Manager**, `Ctrl+F3`) lists all symbols in the document with the number of their instances:

- **Insert** (or double-click): places an instance in the center of the current page.
- **Rename …**: gives the symbol a new name.
- **Delete**: removes the symbol. This is only possible once no instance is in use.

### Back to ordinary objects

**Edit > Symbol > Convert Back to Objects** turns selected clones or symbol instances into independent objects that no longer follow the original.

## QR code {#dlg-qrcode}

**Edit > Insert QR code …** creates a QR code as a vector object. It remains editable: when a QR code is selected, **Edit QR code …** in the property bar opens the same dialog.

1. Under **Content:**, choose the type: **Text**, **Website**, **Email**, **Phone**, **SMS**, **Wi-Fi**, or **Business card**.
2. Fill in the fields, e.g. the web address or, for Wi-Fi, **Network name:**, **Password:**, and **Encryption:**.
3. Set the look under **Appearance** and click **OK**.

| Setting | Effect |
|---|---|
| **Error correction:** | **L – 7 %**, **M – 15 %**, **Q – 25 %**, or **H – 30 %**. Higher error correction reads even when dirty or with a logo in the center, but needs more modules |
| **Modules:** | **Squares** or **Dots** |
| **Quiet zone:** | blank margin around the code, in modules; the standard requires 4 |
| **Color:** | color of the modules |
| **Background:** | checkbox and color for a background |
| **Size:** | edge length in mm (only when inserting) |

Below the preview, the dialog shows the version, number of modules, and amount of data. If the modules become too small for printing, it warns you.

> **Tip:** Always test a QR code with a mobile phone before printing.

[Video: Company flyer with photo mosaic and QR code – rotated rectangles, SuperClip, merge mode](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Barcode {#barcode}

**Edit > Insert barcode** places a barcode in the centre of the page. It remains an editable object: in the property bar, choose the type (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** or **ITF (Interleaved 2 of 5)**), enter the content, and switch the human-readable text below the bars on or off.

- For EAN and UPC, the number without the check digit is enough; TANGENTA adds it. A wrong check digit is reported, and the code is then shown as an empty frame.
- Code 128 accepts letters, digits and punctuation (without umlauts); digit-only content of even length is encoded particularly compactly.
- The bars use the fill colour of the object. Scaling changes the module width and height; for printing, the EAN module width should not be below 0.26 mm (default size 0.33 mm).

## Swiss QR-bill {#dlg-qrbill}

**Edit > Swiss QR-bill …** places the payment part with receipt at the bottom edge of the page: 210 × 105 mm, receipt 62 mm, payment part 148 mm, Swiss QR Code 46 × 46 mm with Swiss cross, font sizes and headings exactly according to the SIX specifications (Implementation Guidelines 2.4, Style Guide 1.1). Everything is vector: the QR code stays sharp when printed, and the text in the PDF is real, searchable text. Double-clicking the QR-bill or **Edit QR-bill …** in the property bar opens the dialog again.

| Tab | Contents |
|---|---|
| **Creditor** | switch **Creditor from the options** with the buttons **Enter in the options …**, **Copy from the options** and **Save in the options** (see below); group **Account and address**: **IBAN:** (IBAN or QR-IBAN from Switzerland or Liechtenstein), name, street and number, postal code and town, country – exactly as the account is held at the bank |
| **Debtor** | group **Payable by**: address of the payer; leaving it empty gives a field to fill in by hand |
| **Amount and reference** | group **Amount and currency**: **Currency:** CHF or EUR, **Amount:** (leave it empty if the payer fills it in); group **Reference**: **Reference type:** and **Reference:** |
| **Message** | **Message:** (e.g. the invoice number), **Billing info:** (billing information for accounting, starts with `//`); group **Alternative schemes**: up to two (e.g. eBill) |
| **Appearance** | **Language:**, **Font:** (Arial, Helvetica, Frutiger or Liberation Sans), **Separator lines:**, white background |

On the right, the dialog shows the preview of the payment part and, below it, what is still missing or wrong. Each field is checked as you type: a wrong or missing field has a red frame and a red icon at its end whose tooltip gives the reason; a valid IBAN gets a green check mark. If the QR-bill is valid, the dialog names the version and size of the QR code.

### Creditor from the options

It is best to enter your company's account and address once under **Tools > Options > Global > QR-bill** (see [Options](13-anpassen.md#dlg-options-qrbill)). A QR-bill with **Creditor from the options** then shows and prints these details; in the dialog, the fields are blue and locked. If you change the options later (new address, different account), all these QR-bills follow immediately.

- Newly inserted QR-bills have the switch turned on as soon as an account or address is entered in the options. The bundled invoice template also uses the details from the options.
- If the options are empty, the QR-bill shows "Creditor missing – Tools › Options › Global › QR-bill" instead of the QR code. The status bar reports the same after the document is opened and as long as the QR-bill is selected. In the dialog, **Enter in the options …** opens the right page directly; afterwards the dialog shows the new details.
- The preview images of the bundled templates are created without your details: there, a gray **Specimen** appears in place of the QR code.
- **Copy from the options** inserts the details from the options as fixed details of this one QR-bill. The switch stays off, and later changes to the options do not apply to it.
- **Save in the options** stores the account and address of this QR-bill in the options and turns the switch on. The button is grayed out while the switch is on, while the details are incomplete or invalid ("First enter valid details") and when exactly these details are already in the options ("The options already contain these details"); the button's tooltip gives the reason in each case. Likewise, **Copy from the options** is grayed out as long as the options contain nothing.
- Turning the switch off: the QR-bill uses its own details again; if it had none, those from the options remain as its own. The switch is also available in the property bar.

**Passing documents on:** When saving, TANGENTA writes the details used into the file as a copy; PDF and print contain them anyway, in the payment part as well as in the QR code. If someone opens the `.vek` file on another computer, the following applies:

| On the other computer | The QR-bill shows |
|---|---|
| switch on, details are entered in the options there | the details from the options of **that** computer – they take priority |
| switch on, the options are empty there | the copy saved with the document, i.e. the same bill as at the sender |
| switch off | always the QR-bill's own details; the options do not count |

If a bill is to stay exactly as it is at the recipient (for example for an accounting office that writes QR-bills itself), turn off **Creditor from the options** before passing it on.

### Amount from a table {#dlg-qrbill-cell}

Next to each field there is a table icon (**From table …**). It opens an overview of the tables in the document; click the cell whose value goes into the QR-bill. For the amount, the bottom number of the right-hand column is already selected – usually the total. The field then shows in blue which table and cell the value comes from.

The **Value from Table** dialog shows the document's tables at the top under **Table:**, and below them the cells of the selected table. Click the cell; below the table you see its address and its value, for example "Cell D7: …". **OK** or a double-click takes it over. If the document contains no table, the dialog says so and **OK** stays grayed out.

If you then change a quantity or a price in the table, the table recalculates the total, and the amount and QR code follow immediately. The icon next to a linked field removes the link again. If the table is deleted, the QR-bill shows a warning instead of the QR code.

### Print merge and date fields

All fields may contain print merge fields such as `{Name}` or `{Amount}`. **File > Print merge …** fills in the values for each record – this gives every invoice its own QR code with the right amount and payer. Without a record, the QR-bill shows which fields do not have a value yet. Date fields such as `[YY][MM][DD]` are filled in by TANGENTA when you open a template, in the QR-bill as well.

### Rules that TANGENTA checks

- The IBAN must start with CH or LI and have 21 characters and the correct check digit.
- A **QR-IBAN** (institution 30000–31999) only works with the **QR reference** (QRR, 27 digits with check digit) and only in CHF. A regular IBAN works with the **Creditor Reference** (SCOR, starts with RF) or **without reference** (NON). **Add check digit** turns an invoice number into a valid reference.
- Addresses are structured: name, postal code, town and country are mandatory (name at most 70, town at most 35 characters).
- Message and billing information together have at most 140 characters; Latin letters with accents, digits and the usual punctuation marks are allowed, but not typographic quotation marks or dashes.
- The amount is between 0.01 and 999 999 999.99; 0.00 only together with the message "DO NOT USE FOR PAYMENT".

An invalid QR-bill shows a red frame with the reasons instead of the QR code, on screen as well as in print. **Share as PDF** reports it as a problem in the preflight, and a scaled QR-bill as well: it must be printed at its original size.

### Appearance

| Setting | Effect |
|---|---|
| **Language:** | **Language of the page** uses the language of the document or of the page's language version (otherwise that of the user interface); or a fixed language: German, French, Italian, English, Romansh |
| **Separator lines:** | **No separator lines** for pre-perforated paper; **with scissors** or **with the note "Separate before paying in"** if the invoice is sent as a PDF |
| **White background** | covers colors and images beneath the payment part |

Language, currency, separator lines, font and background can also be changed directly in the property bar, and so can a fixed amount.

> **Tip:** The bundled template **Invoice and quotation (Swiss QR bill)** (File > New from Template …, category Office) contains a QR-bill whose amount is linked to the total of the item table. The account and address come from the options; the payer is an example.

### Step by step: invoice with a QR payment part {#qrbill-steps}

1. **Fill in the options:** **Tools > Options …**, page **Global > QR-bill**. Enter the account (IBAN or QR-IBAN), name, street, building number, postal code, town and country – exactly as the account is held at the bank. TANGENTA checks each field immediately; "✔ Complete and valid" means everything is correct. Save with **OK**. You only need to do this once.
2. **Choose the template:** **File > New from Template …**, category **Office**, template **Invoice and quotation (Swiss QR bill)**. The payment part at the bottom of the invoice already shows your account and address. The letterhead, sender line and footer are ordinary text: replace the example there with your details.
3. **Payer and amount:** Double-click the payment part to open the dialog. On the **Debtor** tab, enter the customer's address, and under **Message** the invoice number. The amount is linked to the total of the item table: if you change quantities or prices in the table, the amount and QR code follow. With a QR-IBAN, choose the reference type **QR reference** under **Amount and reference** and turn the invoice number into a valid reference with **Add check digit**.
4. **Check:** "The QR-bill is valid" must appear below the preview. Red fields and the red icon at the end of a field tell you what is still missing or wrong.
5. **PDF or print:** **File > Share as PDF …** for sending by e-mail, **File > Print …** for paper. The preflight reports an invalid or scaled QR-bill.

> **Caution:**
>
> - **Perforation:** For pre-perforated paper, choose "No separator lines" under **Appearance**. For PDFs and printouts on ordinary paper, the separator lines belong on the bill ("with scissors" or "with note"), so that the payer can detach the payment part cleanly.
> - **Paper and printer:** Always print at original size (100%, not "Fit to page"), on white A4 paper; the payment part sits at the bottom edge of the page and must be neither moved nor scaled.
> - **QR-IBAN only with QR reference:** A QR-IBAN (institution 30000–31999) only works with the QR reference and only in CHF; a regular IBAN with the Creditor Reference or without a reference.

## Photo mosaic and pointillizer {#dlg-mosaic}

**Effects > Photo Mosaic …** rebuilds a selected image from the images in a folder, and **Effects > Pointillizer …** rebuilds it as a vector grid of circles, squares, or a second selected shape. The effects under **Effects > Adjust** and **Effects > Correction** work on images; they are described in the chapter [Bitmaps](08-bitmaps.md#dlg-color-corrections).

### Photo mosaic {#dlg-photo-mosaic}

**Effects > Photo Mosaic …** (an image selected):

| Field | Effect |
|---|---|
| **Image library:** | folder with the images for the tiles (**Browse …**); below it you see how many images were found |
| **Columns:**, **Rows:** | number of tiles; **Auto** for the rows gives square cells based on the aspect ratio |
| **Color matching:** | shifts the tiles toward the color of the source image |
| **Repetitions:** | the maximum number of times the same image may appear (**Unlimited** = no limit) |
| **No identical images side by side** | avoids identical tiles as neighbors |
| **Output:** | **Group of images** (each tile a separate image) or **Single image** |
| **Tile resolution:** | width of one tile in pixels |
| **Replace original** | the source image is replaced by the mosaic |

The preview shows the mosaic; it grows with the window. The more images the folder contains, and the more varied their colors, the more closely the mosaic matches the original.

### Pointillizer {#dlg-pointillize}

**Effects > Pointillizer …** (an image selected, for **Custom shape** also a second object):

| Field | Effect |
|---|---|
| **Shape:** | **Circle**, **Square** or **Custom shape** (select a second object together with the image; its shape is used) |
| **Method:** | **Color**, **Size by brightness** or **Color and size** |
| **Grid spacing:** | spacing of the dots (density) |
| **Scale:**, **Minimum size:** | size of the shapes in % of the grid spacing, or the smallest shape with size modulation |
| **Grid angle:**, **Shape rotation:** | angle of the grid and of the individual shapes |
| **Random offset:** | random offset of the dots in % of the grid spacing |
| **Limit colors:** | number of colors (**All** = no limit) |
| **Color:** | color of the shapes with the method **Size by brightness** |
| **Large shapes in light areas** | reverses the size modulation (not with the method **Color**) |
| **Result:** | **Individual objects**, **One group per color** or **One object per color** |
| **Keep original** | the image stays beneath the grid |
