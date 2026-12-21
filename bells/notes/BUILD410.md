# The Bells of Melior · Build 4.1.0

[Windows launcher](../Download-Lord-June.html) · [Six hidden doors](../release/Hidden-Doors.mp4) · [Build 3](BUILD3.md) · [Player controls](../README.md)

A voice led a boat home through thick fog. Now that same voice is calling a calf out of a locked shed. The question facing June is who gets to decide when the bell rings.

## First steps

Start in June’s quarters. Speak with Perrin. Press **J** to open the Book of Lost Things. Left and Right change doors. Up and Down choose a clue or reread a find. Close with J, Esc or E. A green glint means a keepsake is near. Look for a six-petal mark at the edge of a room or path. Press **E** beside it. Use **E** at the south steps to return.

The main road still leads from the gallery down to the King, Sir Alden, the lower court, Aster, the east gate, the King’s Way, Mondu and Lorkarada. You can finish the chapter without solving the mystery. You can also turn back at the cave. Entering fades to black and returns to the title. Continue brings you back outside.

The chapter journal under Tab still covers royal errands and the death roll. The six-page book under J keeps the optional story separate. There are four clues outside each door, three inside and a trial. Make a manual save before the last oath if you want to try different choices.

## Reading behind the story

* [Dark fantasy](https://en.wikipedia.org/wiki/Dark_fantasy) and [Britannica on the Gothic novel](https://www.britannica.com/art/Gothic-novel) informed the use of the uncanny in familiar places. A child’s safety sign becomes a door. The king’s office is where a family’s welcome becomes an order anyone can use.
* [Historic England on ritual protection marks](https://historicengland.org.uk/whats-new/features/discovering-witches-marks/what-are-witches-marks/) describes six-lobed daisy wheels near thresholds. People may also have cut them for practice or decoration. The doors and their magic belong to Melior.
* [The Monkey’s Paw by W. W. Jacobs](https://www.gutenberg.org/files/12122/12122-h/12122-h.htm) puts the price of a wish at an ordinary front door. [Grimm’s Fairy Tales](https://www.gutenberg.org/files/2591/2591-h/2591-h.htm), particularly Rumpelstiltskin, suggested giving a private name real power. The bell takes the words of welcome first, then the memories that gave them meaning.
* [Plain language research](https://www.nngroup.com/articles/plain-language-experts/) informed the short scenes. The miller remembers his wife but cannot enter their house. His wet boots on a clean floor tell us he is home again.

## Art

All new environments use downloaded Liberated Pixel Cup art. The eight original downloads are checked into [pipeline/shadows](../pipeline/shadows). The ZIPs contain the authors’ complete source lists and credits. [hollows.py](../pipeline/hollows.py) selects the regions, resizes individual objects, builds the room layouts, adds contact shadows and light falloff, and emits depth and walk masks. These six scenes use 100 distinct source crops after deduplication plus 48 keepsake cells. The count includes structural tiles. The script checks for a maximum of two shared crops between any pair of new rooms. This check does not compare motifs or artwork from older builds.

* [Cavern and ruin tiles](https://opengameart.org/content/lpc-cavern-and-ruin-tiles), [Forest tiles](https://opengameart.org/content/lpc-forest-tiles) and [Items and game effects](https://opengameart.org/content/lpc-items-and-game-effects) by Tuomo Untinen (Reemax) and contributors. CC BY-SA 3.0. See credits.txt inside each archive for the underlying work.
* [Dungeon elements](https://opengameart.org/content/lpc-dungeon-elements) by Lanea Zimmerman (Sharm), contributed by William Thompson. CC BY 3.0. [Caves](https://opengameart.org/content/lpc-caves) by Sharm, CC0. [Cave stairs](https://opengameart.org/content/lpc-cave-stairs) by makrohn, CC BY-SA 3.0.
* [Alchemy](https://opengameart.org/content/lpc-alchemy) by bluecarrot16, Lanea Zimmerman, PriorBlue, Jerom and Wolthera van Hövell tot Westerflier. Commissioned by MedicineStorm. [Containers](https://opengameart.org/content/lpc-containers) by bluecarrot16, Lanea Zimmerman, William Thompson, Tuomo Untinen, Evert, Buch, Blarumyrran, n2liquid, Jetrel, Guido Bos, Hyptosis, Bonsaiheldin, NaRNeRZz, PriorBlue, Jerom, 7Soul and Wolthera van Hövell tot Westerflier. CC BY-SA 4.0. See CREDITS-alchemy.txt and CREDITS-container.txt.
* [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/) · [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/) · [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). New adapted room artwork and keepsake sheet are shared under CC BY-SA 4.0. The original files retain their own terms.
* Existing score, recordings, fonts, the eight parchment panels and sprites carry over from [the previous build](BUILD3.md). The sluice uses the existing river sample. The organ uses the chapel samples. The final oath changes the ambient bell.

## Developer handoff

Base commit was ac8b385f47b8e4a6860c446c00edd8ba988e5d34. Run the following in bells with Python, Pillow, NumPy, GCC, Zig, ImageMagick and FFmpeg available.

```sh
python3 tools/restore.py
python3 pipeline/hollows.py
NO_STILLS=1 bash test.sh
WEBP_STILLS=1 ./secrets_test
WEBP_STILLS=1 bash video.sh hollow ./secrets_test demo
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
```

For a new version, regenerate release parts with tools/release.py after building. Copy the tour into release/Hidden-Doors.mp4 and refresh tools/art from the shots in secrets_test.c. For this release the captures in gallery order are 914, 903, 910, 906, 905, 908, 907, 911 and 915. Run tools/download_page.py, tools/portable.py, tools/repository_page.py, tools/test_download.py and tools/test_page.py with Python. Chromium and Playwright are needed for page tests.

* whispers.h owns the locations and prose. secrets.h owns the book, interaction priority, trials, gifts and decisions. The first 24 bits are outer finds. The last 24 are grouped in fours by hidden map. The last bit in each group records success. These indices are part of the save format.
* Six new maps use IDs 28 through 33. Entry marks double as safe return points. Hidden travel has its own E handler. The original 54 passage directions still have priority. The native suite checks paths from actual scene entrances and sends interaction keys at the resulting points. The recorded tour cuts between prepared positions.
* The 516-byte record has disk version 4100. Save slots and the previous prefix stay in place. Older 2110 records are extended with zeroes. A new save cannot be read by Build 3. Keep a copy of old slots if you plan to go back.
* The native route, alternate choices, gear, combat, animals, shops, prologue, menu, legacy saves, hidden trials, three decisions and completion reward passed. The unsigned Windows x64 EXE started under Wine on an isolated display, wrote an autosave and opened the book with J. No playback device was available in Wine. The captured preview has a measured peak of -4.1 dB. The HTML tests verified the Windows download and all three videos on the standalone and hosted pages, and checked the 390-pixel layout. See [release manifest](../release/manifest.json) for checksums.

<details>
<summary>Hidden route and rewards · spoilers</summary>

| Where to search | Trial | What changes |
| --- | --- | --- |
| Archive east shelves | Find who gave the first voices | Clock glass extends the range of the marks |
| Cold anvil in the castle forge | Two blows, a pause, one blow | Parry window grows by 75 ms |
| South quay in Aster between the Silk House and Brass Hart | Send the water back to the first home | Survive one fatal hit with one heart |
| South edge of the road just east of the gate | Let the hound smell June’s hand | Faster sprint outside combat |
| Pilgrim chamber bookcase in the Bell Inn | Play 1, 3, 2, 1 at the organ | Cordials heal an extra heart |
| West edge of the Lorkarada climb | Decide the price of safe passage | New lines from the King, chief and Mara, a changed bell and a different cave approach |

Win all five gifts and find the white thread to share the watch. The game asks again before recording the oath. Mara needs to have told June what she heard. Feeding the stray cat changes a memory in the wood. The cat keeps any name the player gave it.

Each set of four outer finds pays eight gold. Each trial pays twelve. All 48 restore health and cordials and grant 48 more gold. Return to the white rug, knock twice with E, let the second knock fade and knock once more. A letter explains why June heard his father in the fog. The green moth follows him, and the cave answers differently.

</details>
