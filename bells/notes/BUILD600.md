# The second knock · Build 6.0.0

[Download the launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) and open the saved file in Edge or Chrome. **Game & previews** shows twelve captures from this build. **Download for Windows** creates a single unsigned x64 executable. The browser verifies the original release data before joining it to the update. After download, the game plays offline.

The original executable is 90,695,680 bytes. Its SHA-256 is `ca25b1a17c1536b12f9229111f67b55b7f7555b95e9aa66c11f95bccc565850d`. A personal music export will have a different hash.

## Player notes

**Music**. Your opening theme, scene assignments and fallback playlist still use the [Music Room](BUILD590.md). A chosen scene pauses the playlist. Use F6 for the score, F7 for the surroundings and F8 for effects. Each key cycles through five levels.

**Gear**. Open I and press C or click June to see him from another side. Press E on a filled inventory tile to equip or stow it. Click a worn piece on the left to stow it directly. The staff stays available as the default. The training sword enters the pack even if you already carry a better weapon. A royal gift respects a shield you bought or deliberately stowed.

**Fittings**. From I, press P to open the trade bag. If an item can be refitted, the panel names the resulting piece. E asks for confirmation. Press E again to break the seal, consume that lot and equip the piece. Esc cancels. A duplicate stays available to trade. The 225 compatible lots map onto existing combat gear. Other goods keep their trade or food use.

**Reading**. Press E to see June speak after a find. Esc lets you leave. In the Book of Souls, J opens and closes the book, the arrows select a discovered entry and E brings up June's response. Return to the same page without paying out the find twice. His words can change with the thread at the ford, the moth letter or the cat's trust.

**The descent**. Use C to switch bow targets on the approach to a guardian. A living target stays selected while it remains visible and within bow range. Read the wall, study the evidence and survive the guardian before interpreting a descent. On the final floor, stand between the pillars at the central door. Arrows select a response, E lets June speak and Esc lets you reconsider. Press E again to commit. Continue after the closing passage to fade to the title. Loading the save returns to the landing by the door, where either outcome can be revisited.

![The gate seen after deciphering the six signs](../tools/art/gate600.webp)

## Engineering handoff

The starting revision was `33538e5b1f70af1c903ae3df3450d888219b5ea5` in `bells/`. Save records remain 608 bytes on Windows. The original sealed ending maps to 1. An open door uses 2, which older builds reject. Keep a copy of a 5.9.0 save before playing if you intend to switch back. The final answer is only committed after all six seals have been read. Save validation still rejects inconsistent evidence masks.

The mixer applies an independent stereo gain to effects and a gentler level to ambient beds. Only effects feed the short stereo delay and the longer cave reflections. A shared gain per stereo pair preserves direction. A fast attack, a slower release and a soft knee reduce overlapping steel strikes. In a one-second test at 24 kHz using six simultaneous sets of clips 11, 12 and 41, the peak went from 30,789 to 10,993 and RMS from 11,022 to 3,307. With the same sequence the following music peak changed from 6,402 to 6,394. These are sample measurements for the test, not a loudness guarantee for every imported track.

The 5.9.0 pack contained 1,273 entries. The new pack contains 2,128 entries, an increase of 855 or 67.2%. The new material consists of 42 residents with four resting directions and sixteen walking frames per person, 14 additional dialogue paintings and one replacement door layer. Frames count individually. The residents share a pool of portrait paintings. There are no new locations in this build.

The walk segments live in `ward.h`. Every position uses the floor mask. Fixed interactions, thresholds and clues keep priority. The actors are depth sorted with June and the animals. Residents stop and turn at conversational distance. The 42 trades have individual conversations. The three-part composition used for June's reactions keeps the world optically blurred behind his portrait and leaves type sharp. `confessions.h` contains 48 trace responses plus variants, 9 inscriptions, gallery and field discoveries, 18 depth findings and 12 coffer scraps.

### Asset provenance

* [LPC character generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/5062450da9533a28e24c80fb5da959af3c225b82) supplies the walking layers. See [the per-layer author, license and source ledger](ward-layers.csv). The adapted clothing palettes, layered bodies and frame cuts are distributed under the applicable attribution and share-alike terms. The source path list is in `pipeline/residents.txt`.
* [Generic unit portraits](ward-portraits.txt) come from the Battle for Wesnoth project, revision `a9a40567cd237ca0ce6f1842ebb06d9a6b23da76`. See [portrait license](Portrait-license.txt). The additional paintings were scaled and converted to PNG. Earlier portraits are listed in [the existing manifest](portraits.tsv).
* The hinged relief combines [Castle Door](https://opengameart.org/content/castle-door) by Tuomo Untinen (Reemax), CC BY 3.0, and [Aurochs Bas-Relief](https://opengameart.org/content/aurochs-bas-relief-heightmap) by Meireille at You're Perfect Studio, CC BY 4.0. The build uses a dark wood palette, a cropped bronze relief and separate movement for each leaf. Original source files remain in `pipeline/deep/lorkarada.zip`.
* The update uses existing recordings. No personal audio, saves or generated test tones are included.

### Rebuild and verify

1. From `bells/`, run `python3 tools/assemble570.py --latest` for the verified 6.0.0 EXE. Use `--590` for 5.9.0. Leave the immutable base parts and previous HTML launchers intact.
2. For a source build, use `bash build.sh` with Zig on PATH. The offline input `pipeline/ward.zip` is committed. To regenerate it from the pinned sources, use `python3 pipeline/ward.py` with Pillow, NumPy and SciPy. The packer replaces the finished pack atomically so a running capture cannot load a partial archive.
3. Run `NO_STILLS=1 bash test.sh`. The native harness uses separate in-memory saves. `ward_test.c` walks the population routes, checks dialogue, refits, clicks, legacy gifts, new discoveries and the gate. `deep_test.c` covers wrong readings, choices, both answers, Continue, six ascents, patrols and guardian combat. `score_test.c` checks audio isolation and playlist priority.
4. Generate previews with `WEBP_STILLS=1 ./ward_test`, `WEBP_STILLS=1 ./access_test` and `gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames && WEBP_STILLS=1 ./out/score_frames`. Run `python3 tools/music_page.py --stage --package` and `python3 tools/test_automix.py --stage`. To prepare local downloads use `python3 tools/music_page.py --package` and serve with `python3 tools/download_server.py`. Use `python3 tools/test_music.py` for the hosted page and offline exports.

The release was exercised using the native test harness, Chromium for downloads and music export, and Wine for the actual x64 title, opening dialogue, room, sound output and save. The Wine check did not cover a full playthrough on Windows hardware.
