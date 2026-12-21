Current release · [Build 5.2.0 encounters, art, research and QA](BUILD520.md) · [Previous release](BUILD512.md)

The older notes below document Build 2.5.

# Continuing The Bells of Melior

Work in **bells/**. The original game at the repository root and the three `June.part*` archive files predate this revision. Current version 2.5.0 targets Windows x64. This release contains the owner's eight supplied illustrations, sourced world tiles, a portrait-matched LPC cast, in-game music and recorded effects. The game has no external runtime dependencies.

## Restore and verify

1. From this directory run `python3 tools/restore.py`. It verifies the release parts and the embedded asset pack, writes the original EXE into out/ and restores missing runtime assets in assets/. Use a clean checkout for byte matching. It preserves existing asset edits.
2. With GCC, Python 3 and Bash available, run `bash test.sh frames`. The harnesses share the actual C game update, collision, dialogue, audio and render functions. The codec sources live one level above this directory in raw/.
3. Run `bash build.sh` with Zig 0.13.0 on PATH. This cross-compiles the Windows executable. `python3 tools/check_release.py` compares the rebuilt game to the pinned one while allowing the PE timestamp to differ. `python3 tools/verify_bells.py` checks canonical assets against the archived Bells release.
4. To update a release deliberately, run `python3 tools/release.py` after building. Refresh the manifest, video parts, art, HTML, hashes and documentation together. Preserve the original Bells archive.

## World

| Zone | Place | Purpose |
|---|---|---|
| 4 | Quarters | Perrin’s summons, writing desk note, south steps to III |
| 5 | High gallery, III | West quarters, east archives, steward, memorial, south to II |
| 6 | Archives | Orin’s lost charter and the child king’s decree |
| 12 | Crown landing, II | North to III, west audience, east chapel, south to I |
| 0 | King’s Hall | Oath, writ and Alden’s two practice strikes |
| 7 | Chapel | Antiphonary and Linnet’s four-note prayer |
| 13 | Lower court, I | North to II, kitchen west, forge east, market south |
| 8 | Kitchen | Pie with the missing charter leaf, bread and ledger |
| 9 | Smithy | Wheel pin and miniature sword |
| 10 | Aster | Bread stall, Sabine’s ballad, Edrin’s wagon, Rafe and the broken clapper |
| 11 | East gate | Brann inspects the writ after training. Hugh takes the road word. |
| 1 | King’s Way | Spring, cart bell, highwayman and eastern road |
| 2 | Mondu | Kirodu, testimony, shed, well, villagers and the route up the hill |
| 3 | Lorkarada | Entry choice, blackout, automatic title and an exterior checkpoint |

All 26 directed connections live in doors.h. Keep arrivals off the opposite trigger. E and Enter use an action edge, including reverse journeys. The highwayman interrupts movement once. Training and combat use the same collision solver as exploration. The castle stairways change maps and the player may return across the floors.

pipeline/keep.py rebuilds all fourteen location textures and masks using the original three-part Bells archive and the sheets in pipeline/sheets. It needs Pillow and NumPy. Shape and material are written with the artwork. A pixel value of 255 blocks June’s whole 20 by 10 foot area. Values 1 through 6 select tile, wood, muffled boots on cloth, gravel, grass or metal. Keep hand-placed scenery and its obstacle in the same call. After changing a prop, inspect the map at full scale and rerun the navigation tests. Shared masonry, furniture sets and heraldry connect related spaces. The room layouts, destinations and work areas are individually placed.

## Characters and story

June’s teal hood and moving combat figures come from the canonical people.png. cast.h dresses eighteen actors over the same LPC grid using each portrait’s silhouette, headwear and colours. Portraits are the 20 previous painted busts. The speech renderer in speech.h draws dark speech bubbles with antialiased Spectral at 29 and 25 px. Use the advance widths for line wrapping. The portrait art and pixel sprites have different proportions.

The opening uses only the eight unmodified, owner-supplied 2688 by 1512 JPEG leaves. The embedded names leaf0 through leaf7 are in narrative order. The first shows Hagaraga reaching for Melior. Invasion, prayer, armies, sundering, Amina, chains and rebuilding follow. overture.h filters each print to 896 by 504 on load. It holds the border, adds warm falloff and changes leaves under the shadow. The last page has three readings. Space pauses both lighting and the page clock. The old model pipeline and unused historical headers have no runtime role. pack.py omits all 3D payloads.

The war destroyed two thirds of the world. Omnia sealed Hagaraga and his host in Hell using the Force of Amina. The ferryman’s seven survivors founded Mondu. The missing cattle and a bell below the hill connect that story to June. Let the mystery continue inside Lorkarada when writing the next chapter.

Quest text lives in tales.h and main.c. State transitions live in quests.h and next(). The charter travels from the kitchen back to Orin, the wheel pin goes to Edrin, and Brann takes bread. The ledger or Sabine’s true ballad enables the eighth loaf for the well. Linnet’s prayer uses Up, Left, Right, Down. The stranger can speak, take a cordial or fight. The village council accepts evidence, reassurance or a request for more time.

Save version 250 writes to %LOCALAPPDATA%\\The Legend of Lord June\\chapter1-bells25.sav. The older version 240 has different coordinates and is left intact. Keep the version gate when changing the map graph. Entering the cave stores the exterior checkpoint. Continue returns there.

## Capture, sound and delivery

- Footfalls use actual distance travelled. Each material cycles four clips, alternating stereo position. No repeated footfalls while pushing into a wall. The mixer runs at 24 kHz stereo. F6, F7 and F8 control score, ambient beds and effects. For a foley rebake, unpack the linked footsteps archive under out/art before running pipeline/steps.py.
- Run `bash video.sh intro ./testintro export` and `bash video.sh game ./run movie` after the harness build. These render the game and mixer at 24 fps. Copy intro.mp4 to release/Melior.mp4. Preserve game.mp4 in release/footage/ as ordered 8,500,000-byte parts named Chapter-One.mp4.00 onward and put the whole-file SHA-256 in footage/sha256. tools/footage.py recreates release/Chapter-One.mp4 when needed. Replace that ignored file on recapture. The smaller Road-to-Mondu.mp4 streams directly on GitHub. Update page durations when the timeline changes.
- `bash tools/screens.sh` exports stills. `python3 tools/repository_page.py` builds both the all-in-one offline page and the smaller repository launcher. The repository edition needs the public main branch for its verified media. If the repository becomes private, use the self-contained or portable edition.
- Run `python3 tools/download_page.py` then `python3 tools/portable.py`. The server exposes only explicit routes for the static page, images, fonts, EXE, ZIP and videos. There is no upload route. tools/test_download.py tests the portable edition or accepts a server URL. tools/test_page.py exercises the single-file edition with network access disabled after load.
