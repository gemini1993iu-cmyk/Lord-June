# Under the broken arch · Build 5.4.0

[Launcher](../Download-Lord-June.html) · [Gameplay with sound](../release/Ember.mp4) · [Windows manifest](../release/manifest.json) · [Previous release](BUILD530.md)

![June in the last lair](../tools/art/chain540.webp)

## Before descending

The baseline is main at dda08aa, The Descent 5.3.0. Choose Chapter II from the title for a trained starting character. Keep a manual save before confirming the shortcut. The PC game is unsigned and runs offline. To use the GitHub launcher, download the HTML, open it locally and click **Download Build 5.4.0**. The launcher retrieves nine versioned parts and checks the complete executable before saving it. Keep the 5.3 launcher if you want to run the prior version.

**Space** strikes with the current hand weapon. **B** uses the bow slot. Open **I**, select a weapon and press **E** to equip. You can do this inside a lair. A strike in flight retains its weapon, reach and force. An edge rune and a ruby can help a weaker weapon reach the six-point base power cap. A stronger weapon still trades recovery for reach. Direction, exposure, cover, armour and combo finishers affect the final hit.

**Blades** covers swords, sabres and rapiers. **Hafts** covers the staff, glaive, axes and hammers. A commission counts by its form. **Archery** covers both bows. **Guard** improves through timed parries. Alden's lesson establishes rank I in Blades and Guard. The shortcut and a migrated trained character receive the same foundation. A connecting patrol or highwayman strike gives two practice XP. A lair swing or arrow earns one, even when it hits several enemies. A parry earns one against an escort or two against a guardian, highwayman or patrol. A miss, an ordinary block or ringing the bell earns none.

Ranks start at 8, 26 and 54 practice XP. Rank III caps weapon recovery reduction at 9% and parry extension at 27 ms. The attack animation still has to finish. The chapter level counts clues, first guardian victories and two XP per unique patrol kill. It no longer stacks a damage bonus on every attack. The bell uses three AP, damages exposed guards for four and deals four to six to a guardian. It cannot interrupt a submerged worm.

## Field notes

![Meluva Steps and the training ledger](../tools/art/chart540.webp)

The six cutaways use each floor's real walk mask with inked tile courses, a circular lair, arches, cyan wells and three stair bands. The stairs express elevation on the chart. A flight is a map symbol for a whole crossing. The room itself remains a continuous walkable surface. A teal marker follows June, red pips show nearby visible patrols and the journal tracks four practice bars. The lower right retains the next objective.

| Depth | Roaming | Guardian | Skills and responses |
| --- | ---: | --- | --- |
| Meluva Steps | 17 | Vesara | Sidestep Hook Dive. Stay inside the quiet centre of Hollow Cry. Break sight to stop Blood Tithe. |
| Weir of Siora | 20 | Nimora | Slip between the threads of Spindle. Time a parry against Shear. Take cover against Reel. |
| Namaru Deep | 23 | Goramad | Leave the stirring gravel before Undertow erupts. Counter Stone Maw. Move diagonally between the two arms of Fault. |
| Omina Grove | 26 | Olinara | Avoid sprouting Briar. Sap Feast uses the sentries as additional mouths. Close in during Pollen Veil. |
| Vault of Kharun | 29 | Toragund | Leave the darkening shadow of Skybreaker. Parry Axe Wheel. Put masonry between June and Iron March. |
| Gate of Morada | 32 | Agaroth | Break sight against Cinder Breath. Escape Gale. Parry Talon Fall before it delays the next dodge. |

A phase change carries unspent attacks forward. Each guardian draws from its own three-move set. Staggered reinforcements fill vacant positions to a maximum of five living escorts. Existing survivors retain injuries. The final guardian gets another rally at a quarter of its health. An escort screen can intercept a locked bow shot and peel back to defend a healing cantor. One hunter enters while the wings split to guard escape routes. Shooters and hunters share an attack interval. A committed strike resolves before the next guardian wind-up. Hold **V** to see roles, **C** to cycle targets or click a fighter. Interrupt a cantor with a hit or cut off its line of sight. **R** held down withdraws.

![The worm surfaces](../tools/art/worm540.webp)

Goramad leaves the compass while burrowed. Watch moving grit where the ground will open. A hit costs a heart, swallows June briefly and spits him back toward the court. Build 5.3 already contained all eighteen named attacks. The changes here concern timing, avoiding skipped skills, the summon ceiling, readable effects, interception and coordination.

## Art and research

The [Flare assets and licence](BUILD520.md#art-provenance) supply the environment and directional fighters. [Additional pinned downloads](../pipeline/underkeep/vanguard.py) bring in goblin elite, hobgoblin, fire ant and hobgoblin archer by the [Flare artists](../pipeline/underkeep/FLARE-CREDITS.txt). The sheets are cropped, graded and packed with the authored pivots under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). See the [LPC provenance](BUILD5.md#media-provenance) for June and the early guardians. Their sprites use relief shading derived from their original silhouettes and colour values. The player remains a pixel character. All six courts use a cooler overhead key, tungsten torch falloff, short cast shadows, contact shadows and directional fill. The HUD fades locally where bodies overlap the commands.

The following references informed the design. The game uses its own characters and encounters.

* The official [Solo Leveling manhwa](https://www.tappytoon.com/en/book/solo-leveling-official), [first volume](https://yenpress.com/titles/9781975319434-solo-leveling-vol-1-comic) and anime episodes [17](https://sololeveling-anime.net/story/?id=17), [18](https://sololeveling-anime.net/story/?id=18), [23](https://sololeveling-anime.net/story/?id=23) and [24](https://sololeveling-anime.net/story/?id=24) informed the switch from an isolated duel to a group ambush, escalating reserve pressure and a vulnerable support character.
* The [DanMachi IV episode guide](https://danmachi.com/danmachi4/story/) includes a party protecting a smith and mounting lower-floor pressure. It informed the cantor screen and the depth progression. The [Dungeon Meshi episode guide](https://delicious-in-dungeon.com/) informed the use of physical obstacles to break attacks.
* [The Advanced Player of the Tutorial Tower](https://www.webtoons.com/en/action/the-advanced-player-of-the-tutorial-tower/list?title_no=2409) informed progression by actual practice. The [Level Design Book on combat](https://book.leveldesignbook.com/process/combat) helped translate spectacle into attack timing, separate roles and opportunities to recover.
* The owner's sketch guided the stacked isometric projection, shape of the cutaway arena, warm off-white surfaces, stair flights, dark line work and sparse colour accents.

## Developer handoff

Work in bells. Run `python3 tools/restore.py` from a clean checkout before building. It unpacks the verified media and reference executable. To regenerate the additions after obtaining the **5.3** source art, run `python3 pipeline/underkeep/vanguard.py`, `python3 pipeline/vow/routes.py`, `python3 pipeline/vow/atlas.py` and `python3 pipeline/vow/relight.py`. Use Python with NumPy, SciPy and Pillow. The relighting script caches its inputs in out/clean. Running it on already graded 5.4 art would apply the grade twice. Keep the projection constants in deep_art.h in step with atlas.py.

Run `bash test.sh` for native checks, `bash build.sh` for x64 Windows using Zig and `python3 tools/check_release.py` to compare a rebuild. Only regenerate the release manifest for a new release. Use `python3 tools/page.py` for the self-contained offline HTML. The repository launcher is generated by `python3 tools/repository_page.py`. The preview uses the scripted input tour in deep_test.c, including hard cuts between rooms, inventory setup and automatic play. It contains spoilers.

Save revision 5400 adds four practice counters and one patrol mask per floor. A 5200 record from 5.2 or 5.3 imports the active floor's mask. Earlier builds did not store which patrols were killed on other floors. Old files can be read in the new build. Older binaries cannot read a newly saved 5400 slot.

## Release checks

The Windows x64 PE contains 603 packed files and is 83,926,528 bytes. Its SHA-256 is `d7d36362fd62aca04f36f0443134d0f75fa50d86cc181f5da2048625a7fd8d72`. The nine-part release reassembled to the same bytes. The archive check confirmed the original June sheet, swords, fonts, title artwork, cattle, 40 maps, six courts, twelve directional sheets and 163 audio clips. The EXE started under Wine on a virtual display. Tests used an isolated LOCALAPPDATA folder. The first fast click sequence missed the manual save. The keyboard run, with time for input between frames, produced both an automatic and a slot I save with version 5400, zone 34 and 580 bytes.

All twelve native test groups ran with atlas checks enabled. To avoid decoding the art twelve times in the test environment, the final run compiled their test bodies into one harness, loaded the assets once and forked a fresh process per group. Chapter I story, connectivity, film, shops, features, inventory, pause, animals, lore, night and secrets passed. Chapter II traversed all floors, returned to Mondu and exercised saves, defeat, retreat, chain interruptions, loot and rematches. The original per-file entry points remain in test.sh.

* [Equipment and combat](../vow_test.h) exercises all 18 moves, 36 equipment cases including every custom recipe, mid-strike changes, targeting, the worm's capture and release, menu commands and chain expiry.
* [Formation and saves](../formation_test.h) checks 147 patrol starts, persistent kills including bit 31, the five-escort limit, separate sentry and hunter, one escort wind-up at a time, rotation across phases, a blocked bow shot, mastery bounds, legacy migration and rejection of invalid practice.
* [Pressure test](../pressure_test.c) runs six attack cadences on each floor, without dodging or parrying. It won five of six attempts on floor I and none on II through VI. The test that times defensive actions cleared every floor. These deterministic inputs measure specific cases. They do not estimate player win rates.
* The new preview runs 84.875 seconds at 1152 by 648, 24 fps, with AAC sound. A Chromium test verified the hosted EXE, ZIP contents, standalone HTML and all three movies. All three videos played. The gallery and mobile layout passed.

This is scripted coverage plus visual review and a Wine smoke test. Native Windows hardware, all combinations of existing saves and extended human play are still useful follow-up checks.
