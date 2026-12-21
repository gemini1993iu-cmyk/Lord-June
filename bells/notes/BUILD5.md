# Chapter II · The Descent

[Launcher](../Download-Lord-June.html) · [63-second walkthrough with spoilers](../release/Descent.mp4) · [Previous release](BUILD411.md)

Build 5.0.0 ships both chapters in a single unsigned Windows x64 executable. Its SHA-256 is `3e42fd97fc9edd9dd0b54689a93d9e3faa851778560210f97b7576b454fb2bb3`. The seven pieces listed in [the release manifest](../release/manifest.json) form this one file. The launcher assembles these pieces and verifies the result. It needs a connection for the first download. The game itself has no online dependency.

## Player guide

At the cave above Mondu, press E and choose the descent. The new title option starts an independent Chapter II run in Continue after confirmation. It grants basic gear. For a personal loadout, enter from Chapter I. Save an existing campaign in one of the three manual slots before using the shortcut. Progress written by Build 5 cannot be read in previous builds.

The landing marked with the up chevron takes June back. Press J to see the routes and marks on this floor. E examines, Space strikes, F parries, B uses a fitted bow, Shift and a direction evade, Q uses a cordial and I opens inventory. Clear the red circle before it fills or time a parry to counter. A failed reading offers another attempt. The six cache locations stay off the chart until found.

## Spoilers and implementation

| Zone | Depth | Evidence | Guardian | Inference |
|---|---|---|---|---|
| 34 | Chalk Throat | Brindle's ear and the whistle | Pallid bat | Call |
| 35 | The Silk Weir | The bull's tied legs | Spindle widow | Bind |
| 36 | Blind River | Gutter under the skull | Sump worm | Drain |
| 37 | Root Chapel | A knife in a living root | Thorn maw | Feed |
| 38 | The Violet Pit | The ringing cage | Slate sentinel | Wake |
| 39 | The Horn Gate | The horned watchman's bolt | Blind drake | Keep |

Omnia's seal remains intact. The creatures are native to the caverns. Leave the voice's identity and the source of the wax unresolved. The sixth floor ends at a closed door. Players who find all six caches know the watchman's oath. The door can be inspected again after returning for missed caches.

* `pipeline/descent.py` owns the hand-placed routes, occlusion, collision, cropped monster frames, inspection atlas and six sets of points. It writes `deep_plan.h`. Edit the plans in Python to keep art and interactions aligned.
* `descent.h` owns story, combat, transitions and rewards. `deep_art.h` draws effects, attack indicators, clues and the chart. The masks use the same footprint checks as the overworld. `controls.h` handles click input. The camera fits a larger vertical span in the last approach.
* Experience is derived from five six-bit masks. Clues yield 10 XP each, a cache 20, a guardian 50 and a reading 30. Each 100 XP grants a level. Every second level gained adds one attack point. There are 720 XP available. Cache payments and kills cannot repeat. Death returns June to the same landing with notes intact. Saving preserves guardian health. Reloading restores the guardian to its den and resets its attack timing.
* The 516-byte 4.1 record is the prefix of the new 544-byte record, disk version 5000. Keep the offset assertion. `save.h` zero-fills new fields when reading older releases. Existing filenames stay unchanged in the local app data folder.
* The walkthrough uses the real game's update, audio and render functions. The test harness moves between sites for the short edit. The full connectivity check traverses a three-pixel grid in all six maps. The field tests are separate from the Windows launch check.

## Build and QA

From `bells/`, run `python3 tools/restore.py` to restore packed assets from the checked-in release, then `WEBP_STILLS=1 bash test.sh` and `bash build.sh`. Use `python3 tools/check_release.py` to compare the built PE and pack, or `python3 tools/verify_bells.py` to verify the media count and legacy art. For a new release, pin the rebuilt EXE with `python3 tools/release.py` only after QA. Run `python3 tools/repository_page.py` and `python3 tools/download_page.py` to generate the launcher and direct-download page. Test the self-contained HTML via `python3 tools/test_page.py`.

To rebuild the new art from the retained source sheets, run `python3 pipeline/descent.py` with Pillow, NumPy and SciPy. For audio run `python3 pipeline/sound5.py /path/to/cache` with FFmpeg, requests, NumPy and SciPy, then `python3 pack.py`. The FLAC cache can be empty. No individual Mixkit source recordings are checked in. Run `bash video.sh deep ./deep_test demo` to regenerate the walkthrough after compiling the tests.

Testing covered actual sprite bounds, all 36 landmark centres, the six-floor round trip, failed and successful readings, repeat rewards, gear and pause navigation, a saved wounded creature, parrying, the bow, a potion, death and the final gate. The native tests use isolated save slots. An additional Wine launch loaded the Windows executable in a new profile and verified both 544-byte autosave and manual files at zone 34. A native Windows machine and all possible equipment permutations have not been tested.

## Research used before implementation

* [National Park Service on solution caves](https://www.nps.gov/subjects/caves/solution-caves.htm) and [karst landscapes](https://www.nps.gov/subjects/caves/karst-landscapes.htm) informed the split channels, dry bypasses and lower river.
* [Cave formations](https://www.nps.gov/subjects/caves/speleothems.htm) informed the difference between hanging deposits, floor outcrops and mineral bands.
* [Mammoth Cave fossil record](https://www.nps.gov/maca/learn/nature/fossils.htm) informed the contrast between older bones and recent remains in the riverbed. The cattle plot and its explanation are fictional.
* [Wayfinding](https://book.leveldesignbook.com/process/blockout/wayfinding) and [flow](https://book.leveldesignbook.com/process/layout/flow) informed contrasting landmarks, pooled light and route tests. [Xandering the Dungeon](https://thealexandrian.net/wordpress/13085/roleplaying-games/jaquaying-the-dungeon) informed loop routes and backtracking. The overall story advances in order.

## Media provenance

[Original source sheets](../pipeline/deep/lorkarada.zip) are named by the file identifiers below. Selected sprites were cropped, tinted, composited and resampled. The adapted visual sheets and cave artwork that include ShareAlike material are offered under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). The original sources retain their listed terms. This applies to the artwork independently of game code. Other terms include [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/), [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), [OGA BY 3.0](https://opengameart.org/content/oga-by-30-faq) and [CC0](https://creativecommons.org/publicdomain/zero/1.0/).

| Original work | Author and collaborators | Terms | Source files |
|---|---|---|---|
| [Aurochs Bas-Relief / Heightmap](https://opengameart.org/content/aurochs-bas-relief-heightmap) | Meireille @ You're Perfect Studio | CC-BY 4.0 | a7 |
| [Bat (Rework)](https://opengameart.org/content/bat-rework) | bagzie, reworked by AntumDeluge | CC-BY 3.0 | a9 |
| [Castle Door](https://opengameart.org/content/castle-door) | Tuomo Untinen (Reemax) | CC-BY 3.0 | a20 |
| [Cave Tileset](https://opengameart.org/content/cave-tileset) | Clint Bellanger | CC-BY 3.0 | a26 |
| [Cave tileset](https://opengameart.org/content/cave-tileset-0) | MrBeast, commissioned by OpenGameArt.org | CC-BY 3.0 | a30 |
| [Cave Tileset](https://opengameart.org/content/cave-tileset-2) | yewt | CC0 | a33 |
| [Cow Attack Basic Action Set](https://opengameart.org/content/cow-attack-basic-action-set) | Yoann Sculo and Iwan Gabovitch (qubodup) | CC-BY 3.0 | a46 |
| [DB32 Cave tileset](https://opengameart.org/content/db32-cave-tileset) | Buch | CC0 | a73 |
| [Idylwild's Runic Codex](https://opengameart.org/content/idylwilds-runic-codex) | Idylwild | CC0 | a156 |
| [Low Poly Cow Skull](https://opengameart.org/content/low-poly-cow-skull) | Amstrad | CC-BY-SA 3.0 | a165 |
| [LPC bull](https://opengameart.org/content/lpc-bull) | Evert, [Daniel Eddeland](https://opengameart.org/content/lpc-style-farm-animals) and [Nila122](https://opengameart.org/content/lpc-lizard-headgear) | CC-BY-SA 3.0 | a171 |
| [[LPC] Golem](https://opengameart.org/content/lpc-golem) | Stephen “Redshrike” Challener (graphic artist) and William.Thompsonj (contributor) | CC-BY 3.0 | a177 |
| [[LPC] Monsters](https://opengameart.org/content/lpc-monsters) | Charles Sanchez (CharlesGabriel), bagzie and bluecarrot16, [LPC base](https://opengameart.org/content/liberated-pixel-cup-lpc-base-assets-sprites-map-tiles) | CC-BY-SA 3.0 | a207, a209 |
| [2D Spider Webs](https://opengameart.org/content/2d-spider-webs) | electronsandsuch | CC0 | b1, b2 |
| [Blood splats](https://opengameart.org/content/blood-splats) | PWL | CC-BY 3.0 | b14, b15, b16 |
| [free isometric cave-extras](https://opengameart.org/content/free-isometric-cave-extras) | rubberduck | CC0 | b86, b87, b88, b89, b90 |
| [isometric crystals](https://opengameart.org/content/isometric-crystals) | rubberduck | CC0 | b99, b101, b103, b107, b112, b115, b121 |
| [Isometric rocks](https://opengameart.org/content/isometric-rocks) | Game Developer Studio | CC-BY 3.0 | b135, b136, b137, b138 |
| [Mythical Ruins Tileset](https://opengameart.org/content/mythical-ruins-tileset) | voec | CC0 | b185 |
| [Pixel Art Objects for RPG Dungeon Asset Pack](https://opengameart.org/content/pixel-art-objects-for-rpg-dungeon-asset-pack) | CraftPix.net 2D Game Assets | OGA-BY 3.0 | b202 |
| [Whispers of Avalon: Dragon NPC](https://opengameart.org/content/whispers-of-avalon-dragon-npc) | Leonard Pabin | CC-BY 3.0 | wyrm |
| [[LPC] Spider](https://opengameart.org/content/lpc-spider) | Stephen “Redshrike” Challener (graphic artist) and William.Thompsonj (contributor) | CC-BY 3.0 | spider |
| [32x32 Topdown Cave Terrain Tileset](https://opengameart.org/content/32x32-topdown-cave-terrain-tileset) | onlyjb | CC0 | ash |
| [Lots of free 2d tiles and sprites by Hyptosis](https://opengameart.org/content/lots-of-free-2d-tiles-and-sprites-by-hyptosis) | Hyptosis and Zabin | CC-BY 3.0 | tree |
| [Misc. Dark Fantasy Scenery Sprites](https://opengameart.org/content/misc-dark-fantasy-scenery-sprites) | ETTiNGRiNDER | CC0 | misc |
| [Damp Cavern](https://opengameart.org/content/damp-cavern) | tcarisland | CC-BY 4.0 | music.json |
| [Dark Cavern Ambient](https://opengameart.org/content/dark-cavern-ambient) | Paul Wortmann | CC0 | music.json |
| [Caves of Sorrow](https://opengameart.org/content/caves-of-sorrow) | [Alexandr Zhelanov](https://soundcloud.com/alexandr-zhelanov) | CC-BY 3.0 | music.json |
| [Loopable Dungeon Ambience](https://opengameart.org/content/loopable-dungeon-ambience) | JaggedStone | CC0 | music.json |
| [The Ice Cavern](https://opengameart.org/content/the-ice-cavern) | Peter Eastman | CC-BY 3.0 | music.json |

[Mixkit sound effects](https://mixkit.co/license/) used in the soundtrack under the Mixkit Sound Effects Free License include 12, 13, 14, 16, 1728, 1737, 1271, 1272, 1528, 3179 and 1301. The game uses processed cuts, gain shaping, filtering, stereo positioning and room reflections. The six scored or ambient beds are s146 through s151 with overlapping loop seams. The sources and numbered cue order are in [the sound pipeline](../pipeline/sound5.py). Across both chapters the pack holds 40 maps and 163 audio clips.
