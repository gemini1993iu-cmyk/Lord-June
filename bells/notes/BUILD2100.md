# The Bells of Melior · Build 2.10.0

[Download page](../Download-Lord-June.html) · [Animal care and the river](../release/Along-the-Leat.mp4) · [Controls](../README.md) · [Previous build](BUILD290.md)

This Windows x64 release builds on 2.9.0 at `7c56c56f0685ff653cf86bdd441698bda12c9dfa`. The game lives in `bells/`. The older game at the root has a different hero.

## A first visit

The lower court has feed crates by the kitchen door. Aster sells feed in the north row, and Mondu has a feed stall south of the houses. Each portion costs one gold. Press **E** at the crates, use arrows and **E** or click a row. Check the provisions tab with **I**. The pouch holds nine of each.

| Food | Animals |
| --- | --- |
| Apple slices | Thistle in the lower court, Bracken by the carter, the ewe, cow and pig |
| Cooked fish | The mill hound and the stray cat near the bread board |
| Grain | Hens, robin, crow, jay and dove |

Walk near an animal and press **E**. Feeding spends one matching portion. The animal pauses and faces June. Let it finish before offering another. Select the second row to name or rename it. Type up to 15 English letters, spaces, apostrophes or hyphens. **Enter** keeps the name and **Esc** cancels. Clear the field and confirm to restore the horse’s original name or a generic animal label. Only the horses start with personal names.

## What changed

* The renderer fits indoor rooms into the space below the HUD. Outdoor maps still scroll. Shelves, shop counters and desks carry their surface items at the depth of the furniture. The kitchen wall fruit was removed, the pantry restocked and the scribe’s quill, light and papers seated on the writing surface. Table footprints extend through their tops. Weapons use upright grips, the held shaft aligns to the hand and its width follows the source proportions. The original LPC melee attack strip still supplies the sweeping strike.
* The map compiler checks atlas bounds, complete on-map objects, the 231 pairs in the building ledger and the furnishing inventories. It allows at most one shared tracked key per pair in each audit. These audits measure the registered source regions and exclude common engine elements. They do not judge visual similarity.
* The main road and south bank have separate sound levels. The mill stream at the south edge of Aster grows louder on approach. The fountains and forest spring use a lower gain. F7 controls ambience. Music and effects retain their own controls. The hot indoor recording and harsh looping hearth are out of the mix, ambience is filtered, one-shots are faded at their boundaries and a soft limiter handles loud overlaps.
* The animal strips are assembled from LPC assets in `pipeline/field` and the chapter’s original cow and chicken sheets. Fourteen animals have short, bounded horizontal paths, turnarounds and rests. The horse strips include walking and grazing. The smaller farm animals use the available pecking and grazing cycles. Collision and the E prompt follow the animal. Quest speakers get priority at close range.
* Names, meal counts and provisions are stored in autosave and all manual slots. Locations along a patrol reset on load. The Windows loader accepts the previous record lengths and validates a 2100 disk tag on new records. The working state keeps the compatible 280 prefix. **Older builds cannot read a newly saved 2.10 record.** Keep a copy of old saves if rolling back.

## Build and verify

Use the existing toolchain described in the [previous notes](BUILD290.md). From `bells/`, run `python3 tools/restore.py` first. A fresh restore has all the runtime assets. For asset edits, run `python3 pipeline/wares.py`, `python3 pipeline/keep.py` and `python3 pipeline/mill.py` in that order. Run `bash test.sh` before `bash build.sh`. Compare a rebuild to the published game with `python3 tools/check_release.py`. Only when preparing a new release, regenerate the manifest and chunks with `python3 tools/release.py`. Then run `python3 tools/verify_bells.py`.

* `tend_test.c` covers the feed counter, food consumption for every animal, movement, name editing, slot state, old and truncated records, furniture contact and the river gain. In the 24 kHz mix with music and effects muted, the Aster road at y=316 measured a sample peak of 2050 and zero river gain. At y=813 the peak was 13595 and river gain 0.52. This is a digital test. It cannot predict noise from someone's audio driver or speakers.
* `levels.c` checks 28 maps, 54 directed passages, 84 interactions, six surface classes and 24 footstep clips. `run.c` uses normal movement and may replan when an animal crosses the route. The story test checks the return to the title from the cave and Continue. The other tests cover dialogue, trading, combat, music, prologue, inventory, pause and slots.
* For the 30-second staged preview, compile `gcc -O2 field_demo.c out/codec.o -lm -o out/demo`, run `bash video.sh pasture ./out/demo` and copy `pasture.mp4` to `release/Along-the-Leat.mp4`. The kitchen, archive, armoury and river shots use separate starting positions. The controls, motion and sound come from the engine. For the longer walk use `bash video.sh game ./run movie` and `python3 tools/publish_capture.py`. Keep individual MP4 chunks below the repository transport limit. Regenerate stills with `bash tools/screens.sh`.
* Run `python3 tools/download_page.py`, `python3 tools/portable.py` and `python3 tools/repository_page.py`. Test the buttons and media with `python3 tools/test_download.py` and `python3 tools/test_page.py`. The repository HTML downloads the verified parts from GitHub. The standalone HTML in out includes all four videos and the game. Windows may warn about the unsigned EXE.

## Audio and artwork sources

[Stream Sounds by kurt](https://opengameart.org/content/stream-sounds), [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). The original stream1.ogg from [the source ZIP](https://opengameart.org/sites/default/files/stream-waterfall.zip) is in pipeline/field. The game and capture use a filtered, resampled, level-adjusted loop with a crossfaded seam. The new provisions use the [LPC food set](https://opengameart.org/content/lpc-food). [Build 2.8 sources](BUILD280.md) and [research](RESEARCH.md) cover the remaining supplied and sourced artwork and the original audio. No newly generated background art is used.

## Release check

The x64 executable is 59,927,552 bytes. Its SHA-256 is `5819374e45fcbc6e35f2cf782b62dc63ce8dd2d4d11d969576336e13fbe4a4bb`. A Wine smoke test opened the title, resumed the older test record and displayed the gallery, pack and pause screen. The test save migrated to 496 bytes. Chromium verified the EXE and four MP4 downloads on the standalone and portable pages, and also the ZIP on the hosted page. All videos advanced, the gallery changed scenes and a 390-pixel viewport had no horizontal overflow.

The pause recording harness now writes both channels for every frame. The regenerated Pause.mp4 has 16.708 seconds of audio for 16.708 seconds of video. This corrects a separate preview-only discontinuity. The largest transients in the chapter recording occur at the steel clashes. None of the four raw stereo mixes reached full scale.
