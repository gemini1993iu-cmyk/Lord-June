# The Drowned Reach · Build 6.1.0

[Save the launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/build-6.1.0-the-drowned-reach/bells/release/Lord-June-6.1.0-Launcher.zip), extract the HTML from the ZIP, open it in Chrome or Edge and choose **Download for Windows**. The launcher includes twelve in-game previews and the Music Room. It fetches the verified 5.6 base parts on the first download. The resulting game runs offline. The original x64 EXE is unsigned, 90,882,560 bytes, SHA-256 `bc7d70fcf34f358b3288c49d2398236cdf00407360830745d945fe38666661de`.

## Play

The King's Way now leads through the Drowned Reach to Mondu. On the west bank of the Reach, walk up to the double doors and press **E**. Maud buys monster trophies at the weighing desk. Choose a grade with **Up / Down**, a quantity with **Left / Right**, or the whole stack with **Space**. Press **E** twice to sell. **Esc** cancels a quote before leaving the room. Sales use the existing purse, with twelve copper to a silver and twenty silver to a gold. A full purse blocks a sale without taking the goods.

![The crossing](../tools/art/bridge610.webp)

After training, look for four hunting grounds on each stretch. The King's Way has levels 1–3, the river levels 3–4 and the climb beyond Mondu levels 4–7. Walk clear of the creatures to avoid a fight. Running draws their attention. **Space** strikes, **F** guards or parries, **B** shoots a fitted bow and **C** cycles targets. A kill earns 3 + twice the monster's level in XP and one trophy. Every 100 XP advances June's level. Blade, haft, archery and guard practice still improve through use. Damage stays capped at six per base strike. Creatures return after 40–64 seconds of active travel above ground once June has moved more than 210 map units from their den. Pausing, trading or reloading does not advance the timer.

Use **I** for gear, **C** to turn, **Shift** to preview a selection and **E** to equip or stow. Click a worn piece to stow it. The ash staff is June's fallback. A shop grid click selects an item. Use the labelled action to purchase it. **I**, then **V**, shows trophy stacks and prices anywhere. **P** still opens the separate trade bag.

## Trophy odds

One roll per outdoor monster, cave patrol or defeated guardian. The guardian's existing pack remains available. Reinforcements in the arena still award the existing bounded bounty. The top grade is deliberately exceptional. Even a guardian awards it only once per 2,000 victories on average. There is no guaranteed streak reward.

| Enemy | Common | Uncommon | Rare | Legendary | Godlevel |
|---|---:|---:|---:|---:|---:|
| Level 1–2 | 83% | 15.2% | 1.75% | 0.0499% | 0.0001% |
| Level 3–5 | 75.2% | 21.5% | 3.15% | 0.1495% | 0.0005% |
| Level 6+ | 69% | 25.4% | 5.2% | 0.398% | 0.002% |
| Guardian | 30% | 42.2% | 26% | 1.75% | 0.05% |
| Copper per trophy | 1 | 3 | 10 | 68 | 480 |

## Handover

Based on [6.0.0](https://github.com/gemini1993iu-cmyk/Lord-June/tree/5aee5abc47996b06a67411128abd9310df754236). Keep a spare manual save before upgrading. New writes use version 6100. The 608-byte 5700 prefix used through 6.0 remains readable, with zero-initialised hunt progress. Older versions cannot read new saves. The original 49 music slots retain their numbering. The river shares the King's Way override and the guild shares the Grey Mare override. Each has its own ambience.

- `landscape.h` builds zones 40 and 41. `doors.h` defines both directions. Use `underground(z)` for depths 34–39. A higher zone number may be a surface location.
- `hunts.h` names the twelve persistent den slots. `patrol.h` shares the on-map combat loop with the caves. `trophies.h` owns the million-point probability table and sales. `reach_art.h` renders water, lights, location labels, the trophy bag and the guild.
- `main.c` draws the equipped kit for all four facings. `inventory.h` draws the fitting preview from a temporary loadout and restores the live save. `night_test.c` checks for hidden weapons. `ward_test.c` checks worn slots, refitting and gifts.
- `morada.h` builds two moving leaves with a split relief, chains, weeping eye sockets and a breathing seam. Both vows and the earlier personal discoveries still affect the ending. The bridge, Harl's warning, Maud's son, Kirodu's confession and the voice at the gate share the theme of the drowned borrowing the living's names.

## Rebuild from the repository

From the bells directory, run `python3 tools/assemble570.py --latest` to reconstruct the exact executable from the verified release parts. For a fresh build run `bash build.sh` with Zig on PATH. The source build reads the existing LPC forest archive and the new relief mask in addition to the 6.0 assets. The original 6.0 launcher is available in the parent commit.

Run `NO_STILLS=1 bash test.sh` with GCC and Python 3. The new reach test enumerates all four million probability outcomes and checks the den locations, melee, bow damage, XP, respawns, save migration, trade confirmation, full purse protection, preview isolation and gate access. To regenerate the launcher with Pillow and ImageMagick, use the following after the build and tests.

```sh
WEBP_STILLS=1 ./reach_test
gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames
WEBP_STILLS=1 ./out/score_frames
python3 tools/music_page.py
```
