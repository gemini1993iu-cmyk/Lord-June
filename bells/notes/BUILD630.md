# Faces in the lamplight · The Soul Tithe 6.3.0

[Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.3.0-Launcher.zip) · [25-second silent preview](../release/June-6.3.0.mp4?raw=true) · [85 portraits with their walking sprites](../tools/art/company630.webp)

Extract the ZIP and open **Lord-June-6.3.0.html** in Edge or Chrome. Choose **Download for Windows**. The launcher needs internet access to assemble and verify the unsigned x64 game. The game runs offline. Existing saves retain their character and story indices. Keep a manual save before starting over.

## What to watch

Choose **Begin the tale**. Wait a few seconds before answering Perrin. His eyes close briefly and reopen at a different speed. June listens with his head bowed. Select the second response and watch June take the next line. In the castle, compare Adra’s hesitation in the kitchen with Ivara’s look in the high gallery. Wait at a feed counter and the seller stays in motion while the rest of the world pauses.

| The Brass Hart | Lower court |
| --- | --- |
| ![Perrin and June](../tools/art/perrin630.webp) | ![Veyran](../tools/art/veyran630.webp) |
| ![Maid Adra](../tools/art/adra630.webp) | ![Maid Ivara](../tools/art/ivara630.webp) |

## Handoff

Work in **bells/**. This build follows [6.2.1](BUILD621.md) at `fde013e4`. The map, quests, music selections and save structure carry over. All 85 speaking NPCs have distinct portraits. June has his own slot, number zero.

- [The roster](../pipeline/company.txt) links sprite slots to face indices and wardrobe layers. Keep those two indices distinct. Regenerate the offline archive and **company.h** with **python3 pipeline/ensemble.py** after any changes. The networked import needs Pillow, NumPy and ImageMagick. Ordinary builds read **pipeline/ensemble.zip**.
- [folio.h](../folio.h) applies the same shadow, ink, colour and grain treatment once at import. All faces now come from one open illustration collection. Several artists contributed, so brushwork still varies. The characters retain the individual features and expressions of the paintings.
- [performance.h](../performance.h) handles posing, framing and motion. The speaker and listener breathe and react on separate beats. The neck turns with the head while the shoulders follow the breath. The 77 portraits with visible open eyes use [individual eyelid coordinates](../eyelids.h). Each blink uses local skin samples, a short closure and a slower release. The mood changes its duration. Visors, hidden and lowered eyes keep their original artwork. June’s brow tightens or lifts. There is no mouth loop or simulated lip sync.
- When changing a crop, check the nose anchor and the eye coordinates together. Review a full blink from each side, especially profiles. Keep the feed vendor clock in [tending.h](../tending.h) running while the world clock pauses. [acting_test.c](../acting_test.c) checks identities, movement and the placement of visible eyes. The comparison sheet and reel use the game renderer.
- All 29 portraits that used the second art set have been replaced. The castle staff are human. Orek uses face 38 and Risan uses 99. Check the apron, hat, hair and silhouette against the map sprite after any reassignment.

## Art sources

The painted portraits are adaptations of [The Battle for Wesnoth artwork](https://github.com/wesnoth/wesnoth/tree/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76). See the [upstream contributors](https://github.com/wesnoth/wesnoth/blob/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76/data/core/about.cfg) and [GPL license](Portrait-license.txt). The [29 replacement imports](Folios.tsv) include original image URLs and SHA-256 hashes. Earlier sources are recorded in [portraits](portraits.tsv), [the ward](ward-portraits.txt) and [Echoes](Echoes.tsv). In-game adaptations include framing, palette, costume matching and animated expressions.

The [Universal LPC character generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/5062450da9533a28e24c80fb5da959af3c225b82) supplied sprite layers. Keep the [authors and licenses](Company-LPC.csv) and [source checksums](Company.tsv) with the project.

## Build and verify

Use Zig 0.14.1, GCC, Python, Pillow, ImageMagick and FFmpeg. The browser tests use Playwright and Chromium. To reconstruct just the shipped executable from a checkout, run **python3 tools/assemble570.py --latest**. Pass **--621** to reconstruct 6.2.1. Keep the nine 5.6.0 base parts, versioned update files and archived launchers available.

To build from source and refresh the previews, run these commands from **bells/**.

```sh
python3 tools/restore.py
bash build.sh
NO_STILLS=1 bash test.sh
WEBP_STILLS=1 ./ward_test
WEBP_STILLS=1 ./undertow_test
WEBP_STILLS=1 ./reach_test
WEBP_STILLS=1 ./acting_test
gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames
WEBP_STILLS=1 ./out/score_frames
bash tools/lineup630.sh
bash tools/reel630.sh
python3 tools/music_page.py --package
python3 tools/launcher630.py
python3 tools/assemble570.py --latest
python3 tools/test_automix.py
```

Checks for this release covered all 86 actors, 42 residents, 48 journal reactions, 11 poses, trade, court access, map transitions, audio, both cave extensions and a failed download request followed by a successful retry. The Windows executable was exercised under Wine through Perrin’s choice, the attic, autosave and a normal exit. Native Windows remains untested.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.3.0.exe (102,443,520 bytes) | `7c86c8e6e7a2a2c8f57ecd53ef8300acb49803db574a494e4792fd4bd3351d08` |
| Lord-June-6.3.0-Launcher.zip | `aa4dd79536fd3bd7dd60e920a5466b95a57de47ada6197c2696256c5fbbf45ed` |
| June-6.3.0-7eb6ce514a3b.bin | `7eb6ce514a3bacee2f04ec98417b392dd25d772b3072d76bb369fe5b8586d6cf` |
| June-6.3.0.mp4 | `9d099ed52bf6c94ecff9e5db74cf28c9442f50bc34ca726ee73798be5cb2fbe2` |
