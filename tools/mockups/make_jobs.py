"""Auftragsliste der Mockup-Fotos (jobs.json): Kennung, Abschnitt, Format, Flächen, Beschreibung der Szene."""
import json
import os

HERE = os.environ.get("MOCKUP_WORK") or os.path.dirname(os.path.abspath(__file__))  # Arbeitsordner (Fotos, Zwischenstände)
HANDS = "only hands and forearms are visible, no face, no head, "
A = 0.7071  # A-Formate hoch
J = []


def job(name, section, size, prompt, surfaces=None, order="x"):
    J.append({"name": name, "section": section, "size": size, "prompt": prompt,
              "surfaces": surfaces or [{"kind": "flat"}], "order": order})


def flat(aspect=None):
    return {"kind": "flat", **({"aspect": aspect} if aspect else {})}


def screen(aspect):
    return {"kind": "screen", "aspect": aspect}


def cyl(aspect=None):
    return {"kind": "cyl", **({"aspect": aspect} if aspect else {})}


# --- Print ------------------------------------------------------------------------------------------------------------
job("print-flyer-hands", "print", "portrait", "(reused pilot)", [flat(A)])
job("print-flyer-wall", "print", "portrait", "(reused pilot, flat placeholder)", [flat(A)])
job("print-card-fingers", "print", "landscape", "(reused pilot)", [flat(1.545)])
job("print-flyer-desk-top", "print", "portrait",
    "Top-down flat lay of a single portrait A5 flyer sheet lying on a light oak desk, next to a black pen, a cup of coffee on a "
    "saucer and round glasses, morning sunlight from the upper left casting soft shadows. The flyer sheet is the printable area.",
    [flat(A)])
job("print-a4-marble", "print", "landscape",
    "A single portrait A4 sheet of paper lying on a white marble table, seen at a low three-quarter angle with strong "
    "perspective, a croissant on a small plate and a glass of water nearby, bright window light. The sheet is the printable area.",
    [flat(A)])
job("print-flyer-stack", "print", "landscape",
    "A neat stack of portrait A5 flyers lying on a light grey linen table seen from a slight angle, the top sheet slightly "
    "rotated, a few loose flyers fanned out underneath with plain white backs, eucalyptus twig beside. Only the front of the "
    "top sheet is the printable area.", [flat(A)])
job("print-flyer-street", "print", "portrait",
    "One hand (" + HANDS + ") holding a portrait A5 flyer upright in front of a blurred old-town street with warm evening "
    "light, the flyer slightly turned. The front of the flyer is the printable area.", [flat(A)])
job("print-postcard-cafe", "print", "landscape",
    "One hand (" + HANDS + ") holding a landscape postcard above a round café table with a cappuccino cup, blurred café "
    "interior. The front of the postcard is the printable area.", [flat(1.41)])
job("print-postcard-linen", "print", "portrait",
    "Top-down view of a portrait postcard lying on crumpled natural linen fabric with a few dried flowers and a small brass "
    "key, soft diffuse daylight. The postcard is the printable area.", [flat(A)])
job("print-cards-slate", "print", "landscape",
    "Two landscape business cards lying side by side on a dark slate surface, well separated with a gap, the right one "
    "slightly rotated, soft studio light from the left, a metal pen at the bottom edge. The fronts of both cards are the "
    "printable areas; the two cards do not touch.", [flat(1.545), flat(1.545)], "x")
job("print-cards-stack", "print", "landscape",
    "A small stack of landscape business cards on a walnut desk seen at an angle, beside a leather notebook and a fountain pen, "
    "warm light. Only the front of the top card is the printable area.", [flat(1.545)])
job("print-card-portrait", "print", "portrait",
    "One hand (" + HANDS + ") holding a single portrait business card between thumb and fingers against a plain warm "
    "light grey wall. The front of the card is the printable area.",
    [flat(0.647)])
job("print-greeting-card", "print", "landscape",
    "A folded portrait greeting card standing upright on a wooden table, front cover facing the camera at a slight angle, "
    "a lit candle in a glass and a small wrapped gift with twine nearby, cozy warm light. The front cover of the card is the "
    "printable area.", [flat(A)])
job("print-invitation", "print", "portrait",
    "Top-down flat lay of a portrait invitation card resting on an open kraft paper envelope, with a eucalyptus sprig and a "
    "silk ribbon on a soft beige background. The invitation card is the printable area.", [flat(A)])
job("print-book-table", "print", "landscape",
    "A closed hardcover book lying on a light wooden table seen at an angle, a pair of reading glasses and a mug beside it, "
    "warm afternoon light. The front cover of the book is the printable area; the spine and page edges are white.",
    [flat(0.68)])
job("print-book-standing", "print", "portrait",
    "A hardcover book standing upright on a white shelf, front cover facing the camera at a slight angle, a small plant and "
    "two stacked books beside it. The front cover is the printable area; spine and page edges are white.", [flat(0.68)])
job("print-magazine-hands", "print", "portrait",
    "Two hands (" + HANDS + ") holding a closed magazine upright in front of a blurred bright living room, cover facing the "
    "camera, slightly bent. The magazine cover is the printable area.", [flat(0.75)])
job("print-brochure", "print", "landscape",
    "A closed bi-fold brochure in portrait format lying on a white desk at an angle beside a laptop edge, a smartphone and a "
    "pen, clean office light. The front cover of the brochure is the printable area.", [flat(A)])
job("print-notebook", "print", "landscape",
    "An A5 notebook lying on a desk at an angle, with a pencil, paper clips and a small cactus, soft daylight. The front cover "
    "of the notebook is the printable area.", [flat(A)])
job("print-menu", "print", "portrait",
    "A tall narrow menu card standing in a wooden holder on a restaurant table set with a wine glass, cutlery and a candle, "
    "blurred warm restaurant interior. The front of the menu card is the printable area.", [flat(0.47)])
job("print-letterhead", "print", "landscape",
    "Top-down view of a portrait A4 letter sheet and a separate long landscape DL envelope lying side by side on a light grey "
    "desk, clearly apart, with a pen and a small plant. Both the letter sheet and the front of the envelope are printable "
    "areas; they do not touch.", [flat(A), flat(2.0)], "x")
job("print-calendar", "print", "portrait",
    "A wall calendar hanging on a nail on a white wall above a desk, portrait format with the upper half as the printable "
    "picture area and the lower half showing a plain white date grid without any numbers or letters. The upper picture half "
    "is the printable area.", [flat(1.41)])
job("print-flyer-corkboard", "print", "landscape",
    "A portrait A5 flyer pinned with four red push pins at its corners on a cork board, with a few small plain paper notes "
    "around it, seen slightly from the side. The flyer is the printable area; the pins sit on top of it.", [flat(A)])
job("print-sticker-laptop", "print", "landscape",
    "Close-up of a round vinyl sticker stuck on the lid of a closed silver laptop without any logo, lying on a desk, angled "
    "view. The round sticker is the printable area.", [{"kind": "flat", "aspect": 1.0, "round": True}])
job("print-sticker-peel", "print", "square",
    "A square vinyl sticker with one corner slightly peeled up, showing the white back, lying on a pastel pink background, "
    "top-down view with soft shadow. The front of the square sticker is the printable area.", [flat(1.0)])
job("print-ticket", "print", "landscape",
    "One hand (" + HANDS + ") holding a long event ticket with a perforated stub against a blurred concert hall with warm "
    "stage lights. The main part of the ticket is the printable area.", [flat(2.4)])
job("print-photo-print", "print", "square",
    "One hand (" + HANDS + ") holding a square instant photo print with a white border (wider at the bottom) above a blurred "
    "picnic blanket in a summer park. The square picture area inside the white border is the printable area.", [flat(1.0)])

# --- Geräte -----------------------------------------------------------------------------------------------------------
job("dev-laptop-desk", "devices", "landscape", "(reused pilot)", [screen(1.6)])
job("dev-laptop-cafe", "devices", "landscape",
    "A modern thin silver laptop without any logo open on a wooden café table, seen from a three-quarter side angle, a latte "
    "glass and a phone beside it, blurred café background. The laptop screen inside the bezel is the display area.", [screen(1.6)])
job("dev-laptop-front", "devices", "landscape",
    "A modern dark grey laptop without any logo open on a white desk, seen straight from the front at eye level, minimal "
    "studio with a soft grey wall. The laptop screen inside the black bezel is the display area.", [screen(1.6)])
job("dev-phone-street", "devices", "portrait",
    "One hand (" + HANDS + ") holding a modern smartphone with thin bezels and rounded corners, no logo, upright, in front of "
    "a blurred city street at golden hour. The phone screen is the display area.", [screen(0.4615)])
job("dev-phone-sofa", "devices", "portrait",
    "One hand (" + HANDS + ") holding a modern black smartphone with thin bezels, no logo, slightly tilted, over a cozy "
    "blurred sofa with a knitted blanket. The phone screen is the display area.", [screen(0.4615)])
job("dev-phone-desk", "devices", "landscape",
    "Top-down view of a modern smartphone with thin bezels, no logo, lying on a light desk beside an open notebook, a pen and "
    "a small plant. The phone screen is the display area.", [screen(0.4615)])
job("dev-phone-thumb", "devices", "portrait",
    "Close-up of a hand (" + HANDS + ") holding a modern smartphone at an angle, the thumb touching the lower part of the "
    "screen, blurred bright office background. The phone screen is the display area; the thumb is in front of it.",
    [screen(0.4615)])
job("dev-phone-landscape", "devices", "landscape",
    "Two hands (" + HANDS + ") holding a modern smartphone horizontally in landscape orientation, no logo, blurred living "
    "room background. The phone screen is the display area.", [screen(2.1667)])
job("dev-tablet-hands", "devices", "landscape",
    "Two hands (" + HANDS + ") holding a modern tablet with thin bezels, no logo, in landscape orientation over a wooden "
    "table with a coffee cup. The tablet screen is the display area.", [screen(1.3333)])
job("dev-tablet-desk", "devices", "portrait",
    "Top-down view of a modern tablet with thin bezels, no logo, lying in portrait orientation on a light grey desk with a "
    "stylus, glasses and a notebook. The tablet screen is the display area.", [screen(0.75)])
job("dev-tablet-kitchen", "devices", "landscape",
    "A modern tablet on a small stand on a bright kitchen counter, landscape orientation, with fresh vegetables and a "
    "cutting board blurred around it. The tablet screen is the display area.", [screen(1.3333)])
job("dev-monitor-desk", "devices", "landscape",
    "A thin-bezel desktop monitor without any logo on a tidy home-office desk with a keyboard, a mouse, a lamp and a plant, "
    "seen at a slight angle. The monitor screen is the display area.", [screen(1.7778)])
job("dev-monitor-front", "devices", "landscape",
    "A large thin-bezel monitor without any logo seen straight from the front on a white desk against a soft beige wall, "
    "minimal styling with a vase. The monitor screen is the display area.", [screen(1.7778)])
job("dev-tv-living", "devices", "landscape",
    "A large flat TV mounted on a light wall above a low wooden sideboard in a modern living room, seen slightly from the "
    "side. The TV screen is the display area.", [screen(1.7778)])
job("dev-watch", "devices", "square",
    "Close-up of a wrist (" + HANDS + ") wearing a modern smartwatch with a square screen and a fabric strap, no logo, "
    "resting on a wooden table. The watch screen is the display area.", [screen(0.82)])
job("dev-phones-two", "devices", "landscape",
    "Two identical modern smartphones with thin bezels, no logo, lying side by side on a light concrete surface with a clear "
    "gap between them, top-down view. Both phone screens are display areas; they do not touch.",
    [screen(0.4615), screen(0.4615)], "x")
job("dev-laptop-phone", "devices", "landscape",
    "A modern silver laptop without logo open on a white desk and a smartphone standing upright on a small stand to its right, "
    "clearly separated, both facing the camera, soft daylight. The laptop screen and the phone screen are display areas; they "
    "do not touch.", [screen(1.6), screen(0.4615)], "x")

# --- Kleidung und Taschen -------------------------------------------------------------------------------------------
job("wear-tshirt-flat", "apparel", "square",
    "Top-down flat lay of a plain white cotton T-shirt on light wooden floorboards with natural creases, soft daylight. A "
    "rectangular print area on the chest of the T-shirt is the printable area, following the fabric folds.", [flat(0.8)])
job("wear-tshirt-hanger", "apparel", "portrait",
    "A plain white T-shirt on a wooden hanger hanging on a white brick wall, soft light from the side. A rectangular print "
    "area on the chest of the T-shirt is the printable area, following the fabric.", [flat(0.8)])
job("wear-tshirt-black", "apparel", "square",
    "Top-down flat lay of a plain black cotton T-shirt on a light concrete floor with natural creases. A rectangular print "
    "area on the chest of the T-shirt is the printable area, following the fabric.", [flat(0.8)])
job("wear-hoodie", "apparel", "portrait",
    "A plain light grey hoodie on a wooden hanger hanging on a clothing rail against a warm white wall. A rectangular print "
    "area on the chest of the hoodie is the printable area, following the fabric.", [flat(0.9)])
job("wear-tshirt-person", "apparel", "portrait",
    "A person wearing a plain white T-shirt, cropped from just below the chin to the hips so that no face is visible, standing "
    "relaxed in front of a light beige wall, hands in jeans pockets. A rectangular print area on the chest of the T-shirt is "
    "the printable area, following the fabric.", [flat(0.85)])
job("wear-tote-hook", "apparel", "portrait",
    "A natural beige canvas tote bag hanging on a wooden wall hook against a white plaster wall, with a plant nearby. A large "
    "rectangular print area on the front of the bag is the printable area.", [flat(0.85)])
job("wear-tote-shoulder", "apparel", "portrait",
    "A natural canvas tote bag carried on the shoulder of a person in a light sweater, cropped so that no face is visible, "
    "walking in a sunny street. A rectangular print area on the front of the bag is the printable area.", [flat(0.85)])
job("wear-tote-flat", "apparel", "square",
    "Top-down flat lay of a natural canvas tote bag with its handles laid out, on a light sand-coloured background with a "
    "straw hat and sunglasses. A large rectangular print area on the bag is the printable area.", [flat(0.9)])
job("wear-paper-bag", "apparel", "portrait",
    "A kraft paper shopping bag with twisted paper handles standing on a white table, front panel facing the camera at a "
    "slight angle, plain background. The front panel of the bag is the printable area.", [flat(0.8)])
job("wear-paper-bag-hand", "apparel", "portrait",
    "One hand (" + HANDS + ") holding a white paper shopping bag by its rope handles in front of a blurred shopping street. "
    "The front panel of the bag is the printable area.", [flat(0.8)])
job("wear-apron", "apparel", "portrait",
    "A plain natural linen apron hanging on a hook in a bright modern kitchen. A rectangular print area on the chest panel of "
    "the apron is the printable area.", [flat(1.0)])
job("wear-sweatshirt-flat", "apparel", "square",
    "Top-down flat lay of a plain sand-coloured sweatshirt with folded sleeves on a white surface with a pair of sneakers "
    "beside it. A rectangular print area on the chest is the printable area, following the fabric.", [flat(0.9)])

# --- Verpackung -------------------------------------------------------------------------------------------------------
job("pack-mug", "packaging", "square", "(reused pilot)", [{"kind": "cyl", "arc": 0.84}])
job("pack-mug-hands", "packaging", "square",
    "Two hands (" + HANDS + ") holding a white ceramic mug of hot cocoa, cozy knitted sleeves, blurred warm living room. A "
    "rectangular wrap label area on the front of the mug body is the printable area, following the curved surface; fingers "
    "partly in front of it.", [cyl()])
job("pack-jar", "packaging", "square",
    "A glass jar of golden honey with a metal lid standing on a wooden kitchen counter, honey dipper beside it, soft window "
    "light. A rectangular label wrapped around the front of the jar is the printable area, following the curved glass.",
    [cyl()])
job("pack-wine", "packaging", "portrait",
    "A dark amber glass wine bottle standing on a wooden table beside a wine glass and grapes, dim warm "
    "light. A rectangular front label on the bottle is the printable area, following the curved bottle.", [cyl()])
job("pack-cosmetic", "packaging", "portrait",
    "A white cosmetic pump bottle standing on a bathroom shelf with a towel and a small plant, soft bright light. A "
    "rectangular label on the front of the bottle is the printable area, following the curved surface.", [cyl()])
job("pack-can", "packaging", "portrait",
    "A plain aluminium beverage can standing on a light stone surface with water droplets, studio light. The wide band "
    "around the body of the can between top and bottom rims is the printable area, following the cylinder.", [cyl()])
job("pack-coffee-pouch", "packaging", "portrait",
    "A matte white stand-up pouch coffee bag standing on a wooden counter beside scattered coffee beans and a cup. A large "
    "rectangular area on the front of the pouch is the printable area.", [flat(0.75)])
job("pack-shipping-box", "packaging", "landscape",
    "A closed brown cardboard shipping box on a light floor, seen from above at an angle. A square area on the top lid is the "
    "printable area.", [flat(1.0)])
job("pack-product-box", "packaging", "square",
    "A white product box standing upright on a light surface, seen from a corner so that the front face and the right side "
    "face are visible, studio lighting. The front face and the right side face are two separate printable areas, divided by "
    "the white box edge.", [flat(0.75), flat(0.3)], "x")
job("pack-pizza-box", "packaging", "square",
    "Top-down view of a closed square white pizza box on a rustic wooden table with basil leaves and tomatoes around it. The "
    "square top lid is the printable area, inside a narrow white border.", [flat(1.0)])
job("pack-candle", "packaging", "square",
    "A lit candle in a clear glass jar on a wooden tray with dried flowers, cozy evening light. A rectangular label on the "
    "front of the glass jar is the printable area, following the curved glass.", [cyl()])
job("pack-gift-box", "packaging", "square",
    "A square kraft-brown gift box with a lid standing on a light table, seen slightly from above, with a small bow of "
    "twine beside the box (not on it). Only the flat top face of the lid is the printable area; the lid's sides and the box "
    "below stay kraft brown.", [flat(1.0)])
job("pack-jar-lid", "packaging", "square",
    "Top-down view of a glass jar with a round metal lid on a linen cloth, with fruit around it. A round sticker on top of the "
    "lid is the printable area.", [{"kind": "flat", "aspect": 1.0, "round": True}])
job("pack-coffee-cup", "packaging", "portrait",
    "A white paper takeaway coffee cup with a white plastic lid held in a hand (" + HANDS + ") in front of a blurred café. A "
    "wide band around the cup body is the printable area, following the conical cup.", [cyl()])
job("pack-tube", "packaging", "landscape",
    "A white cosmetic tube lying diagonally on a pale pink surface with a few water drops and a flower. A rectangular label "
    "area on the tube is the printable area.", [flat(2.5)])

# --- Wand und Rahmen ---------------------------------------------------------------------------------------------------
job("wall-poster-frame", "wall", "portrait", "(reused pilot)", [flat()])
job("wall-poster-taped", "wall", "portrait",
    "A portrait poster taped to a bare concrete wall with four pieces of white masking tape at the corners, soft daylight "
    "from the left. The poster is the printable area; the tape pieces lie on top of its corners.", [flat(A)])
job("wall-poster-street", "wall", "portrait",
    "A portrait poster pasted on an old red brick wall in a street, slightly wrinkled paper, afternoon sun. The poster is the "
    "printable area.", [flat(A)])
job("wall-frame-sofa", "wall", "landscape",
    "A large landscape framed print with a thin oak frame and white mat hanging above a beige sofa with cushions in a bright "
    "Scandinavian living room. The picture area inside the mat is the printable area.", [flat()])
job("wall-frame-desk", "wall", "portrait",
    "A small portrait picture frame with a black frame standing on a wooden desk next to a lamp and a stack of books, seen at "
    "a slight angle. The picture area inside the frame is the printable area.", [flat()])
job("wall-frame-leaning", "wall", "portrait",
    "A large portrait frame with a thin black frame leaning against a white wall on a wooden floor, a potted plant and a "
    "stool beside it. The picture area inside the frame is the printable area.", [flat()])
job("wall-canvas", "wall", "landscape",
    "A landscape gallery-wrapped canvas print hanging on a light grey wall above a wooden console table with a vase, seen at "
    "a slight angle so the canvas depth is visible. The front of the canvas is the printable area.", [flat()])
job("wall-gallery-three", "wall", "landscape",
    "Three equal portrait frames with thin black frames hanging in a row on a white wall above a sideboard, evenly spaced. "
    "The picture area inside each of the three frames is a separate printable area.", [flat(), flat(), flat()], "x")
job("wall-billboard", "wall", "landscape",
    "A large outdoor billboard on a steel structure above a quiet street at dusk, with a few trees. The billboard panel is "
    "the printable area.", [flat()])
job("wall-bus-shelter", "wall", "portrait",
    "A lit city-light advertising poster box in a modern glass bus shelter on a city sidewalk in the evening. The poster "
    "inside the glass case is the display area.", [screen(A)])
job("wall-shop-window", "wall", "landscape",
    "A boutique shop front with a large glass window, seen from the sidewalk at an angle; a large portrait poster hangs "
    "inside the window behind the glass. The poster is the printable area.", [flat()])
job("wall-rollup", "wall", "portrait",
    "A roll-up banner stand in a bright modern office lobby with a plant and a reception desk in the background. The banner "
    "surface is the printable area.", [flat(0.4)])
job("wall-aboard", "wall", "portrait",
    "A wooden A-frame sidewalk sign standing in front of a café with plants. The large panel on the front of the sign is the "
    "printable area.", [flat()])
job("wall-door-sign", "wall", "landscape",
    "A rectangular acrylic sign mounted with four metal standoffs on a light wall next to a glass office door, seen at an "
    "angle. The sign surface is the printable area; the standoff caps sit on top of it.", [flat()])
job("wall-frame-square", "wall", "square",
    "A square frame with a natural wood frame and white mat hanging on a warm white wall above a "
    "console table with a ceramic vase and a book. The picture area inside the mat is the printable area.", [flat(1.0)])
job("wall-poster-hanger", "wall", "portrait",
    "A portrait poster hanging from a wooden magnetic poster hanger rail at the top and a matching rail at the bottom on a "
    "white wall, a plant nearby. The poster between the rails is the printable area.", [flat()])

if __name__ == "__main__":
    json.dump(J, open(os.path.join(HERE, "jobs.json"), "w", encoding="utf-8"), indent=1, ensure_ascii=False)
    from collections import Counter
    print(len(J), Counter(j["section"] for j in J))
