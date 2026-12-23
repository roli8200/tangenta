# Image Search

With Image Search, you find free photos and icons in several online archives and insert them directly into the document, with the author and license in the object name.

## Image Search {#dlg-image-search}

Open the search with **Insert > Image from Search …** or **Bitmaps > Image Search …**.

<!-- Image: Image Search with tiles, author and license below the images -->

### Searching

1. Describe the subject in the search field, not the purpose. Two or three words are enough, for example "server rack". English terms often return more results.
2. Choose whether you are searching for **Photos and Icons**, **Photos Only**, or **Icons Only**.
3. Check the archives you want to query.
4. Click **Search** or press `Enter`. **Load More** retrieves more results.

If **free to use only** is checked, only images that you are allowed to insert appear. Without the checkmark, the search also shows previews from Getty, iStock, Adobe Stock, and premium results: these help you find a subject, but you cannot insert them.

After a search across several archives, you can narrow the display to individual archives under **Show**; **All** shows everything again. The search itself does not change.

### Viewing results

- Clicking a tile shows the title, archive, **Author**, **License**, size, and the license terms below it, as well as a **Page at provider** link.
- Double-clicking opens a larger view, see below.

### Large view {#dlg-image-viewer}

Double-clicking a tile opens the image in a window of its own; the image adapts to the window size. Below it is the same information as under the tiles (title, archive, author, license).

| Button | Effect |
|---|---|
| **◀**, **▶** | previous or next result (also with the left and right arrow keys) |
| **Open in Browser** | shows the image's page at the provider |
| **Insert** | inserts the image into the document, like **Insert** in the image search |
| **Close** | closes the view (also `Esc`) |

### Inserting and resolution

1. Choose a tile.
2. Under **Resolution**, choose which version is inserted. The original is the best but also the largest file; depending on the archive, smaller levels are available. Some icons are available as **SVG (vector)**: these come into the document as editable curves.
3. Click **Insert**.

### Credit in the object name

TANGENTA writes the credit into the name of the inserted object, for example "Matterhorn by Max Muster (Wikimedia Commons, CC BY-SA 4.0)". You find it in the Object Manager. After inserting, the status bar also shows the license terms.

> **Caution:** Many free licenses require attribution. Include the credit in your finished work as the license requires.

[Video: Image Search: finding free photos and icons, setting up API keys](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Archives and keys

Some archives work without a key; for the others, you enter an API key for each under **Tools > Options > Global > Image Search**. The **Keys …** button in the search dialog takes you there directly. Archives without a key are grayed out in the search dialog; the tooltip tells you where to get the key.

| Archive | Key | Note |
|---|---|---|
| **Wikimedia Commons** | not required | free images, usually with attribution required |
| **Openverse** | not required | collects free images from many archives, including Flickr; without a key, 20 searches per minute, 200 per day |
| **Icons8** | optional | without a key, only small PNGs (100 pixels) with a mandatory link to icons8.com; with a key (developers.icons8.com) as SVG |
| **Flaticon** | Magnific key | runs via the Magnific interface; free icons as SVG with attribution |
| **Magnific (formerly Freepik)** | magnific.com/developers/dashboard | the largest catalog; the interface is billed separately from the subscription |
| **Pixabay** | in your Pixabay account under "Documentation → API" | |
| **Unsplash** | "Access Key" of an application from unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | watermarked previews only |
| **Getty Images** | developers.gettyimages.com | watermarked previews only |
| **iStock** | separate key, same interface as Getty | watermarked previews only |

Next to each key field, **Test** checks the key with a small test search without downloading anything. Empty fields mean: the archive is not queried. The keys remain local in your settings and are hidden even while you type.

> **Tip:** The [AI Assistant](09-ki.md#docker-ai) also uses Image Search when you ask it for a photo.
