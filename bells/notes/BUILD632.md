# June’s eyes and gestures · The Soul Tithe 6.3.2

[Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.3.2-Launcher.zip) · [25-second silent gameplay reel](../release/June-6.3.2.mp4?raw=true) · [Earlier build](BUILD631.md)

Extract the ZIP, open **Lord-June-6.3.2.html** in Edge or Chrome, then choose **Download for Windows**. The launcher checks the files from GitHub and builds the unsigned Windows x64 executable. The game runs offline. The save layout, existing equipment and quest IDs are unchanged.

## The first blink

Let the first question hang at the Brass Hart. Watch the shadow under the hood as June blinks. Then take either answer and follow his hand to the clasp when he sees the body.

| Listening to Perrin | The same shot during a blink |
| --- | --- |
| ![June with a hand at his chin](../tools/art/perrin632.webp) | ![June closes his eyes](../tools/art/blink632.webp) |

![At the south quay](../tools/art/quay632.webp)

## Eight poses from the game

| Giving his word | Calming Kirodu |
| --- | --- |
| ![Hand over his heart](../tools/art/oath632.webp) | ![June holds out an open palm](../tools/art/kirodu632.webp) |
| **Hearing the door warden’s story** | **Confronting the drover** |
| ![June bows his head](../tools/art/grief632.webp) | ![June loses his temper](../tools/art/anger632.webp) |
| **With the lighterman** | **Listening to Varik** |
| ![A quiet smile](../tools/art/smile632.webp) | ![June at rest](../tools/art/listen632.webp) |

## Handoff

This revision follows [6.3.1](BUILD631.md) at 4bbe5874. Save data, quests and equipment carry over.

- [June’s portrait](../june_pose.h) now loads eight complete 627 × 627 illustrations from [the first sheet](../pipeline/june-dialogue.png) and [the second sheet](../pipeline/june-emotion.png). Each cell includes the face, hood, shoulders, arms and clothing as one painting. The pack omits the original face and the separate iris texture. The old blue eye source remains in the repository for earlier builds.
- [The eye animation](../expressions.h) uses separate lid contours for the near and far eye. At rest the painted eyes pass through the scene’s colour grade. During a blink the eyelid samples the fold and cheek from the same face. A bowed head stays closed. If the drawings change, refit the eye corners and the anchor of that cell, then run [the acting tests](../acting_test.c).
- [Dialogue staging](../performance.h) maps eleven moods to eight poses and cuts between them at line changes. The gestures are illustrated poses with animated blinks and subtle breathing. The King’s audience and Kirodu’s three-choice reply have separate framing to clear the answers. [The quay](../witness.h) uses the bowed pose for the dead man. [The battle display](../battle_hud.h) follows the new face position.

## Art source

The poses are AI-assisted edits of [the original mage portrait](https://raw.githubusercontent.com/wesnoth/wesnoth/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76/data/core/images/portraits/humans/mage.webp) from The Battle for Wesnoth. The edits remove the wand and book and change the expression, gaze, hood, hands and drapery together for each gesture. Both transparent sheets are supplied here under the [portrait licence](Portrait-license.txt). See the [original art contributors](https://github.com/wesnoth/wesnoth/blob/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76/data/core/about.cfg), [source record 0](portraits.tsv) and [cast notes](BUILD630.md#art-sources).

## Verification

The acting tests cover 85 NPCs, 42 resident exchanges and replies, 48 journal reactions, eleven moods and both portrait directions. They check each open eye against the painting before and after a blink. The 25-second silent reel uses 750 frames rendered at 1152 × 648.

Use the tools listed in [6.3.0](BUILD630.md#build-and-verify). Build from the bells directory.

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
bash tools/reel632.sh
python3 tools/music_page.py --package
python3 tools/launcher632.py
python3 tools/assemble570.py --latest
python3 tools/test_launcher632.py
python3 tools/test_automix.py
```

The launcher test runs the extracted HTML in Chromium at a local address. It supplies the release files from disk, simulates one failed request for the second update, decodes all 27 previews and compares the downloaded executable with the build. The separate reconstruction script checks part sizes and hashes. Recompile score_test whenever the asset pack changes before testing a customised score.

A Wine run on the Windows x64 build covered the title, intro skip, Perrin’s second answer, the quay, return to the inn, inventory and normal exit. Native Windows was unavailable.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.3.2.exe | `4a849e7b455dc955f8ccc05bdaa6143a5153d7a143976f45667a7ccb0ea1825e` |
| pipeline/june-dialogue.png | `4ae2527b41800d966525781bdcbbfe82a194bdae122ade94888ac7d5ddd62bce` |
| pipeline/june-emotion.png | `a16a82aa6c521ebf1fed85a9bc0ac698234235a039c536f5b932ea227bc7ee5a` |
| release/June-6.3.2-1-1a8e8fd66425.bin | `1a8e8fd664256217856ba8a22a4026de76ece5b02493ee5ba63837a3b5c41f42` |
| release/June-6.3.2-2-a5c3420b727b.bin | `a5c3420b727b0c48bfb8f782ae3774a4b702c65a3aefbd0741e691175564b148` |
| release/June-6.3.2.mp4 | `c4395efe027d058b96cb001ca6b2077f136e7c196a2e56207ce4bafee46f6148` |
| release/Lord-June-6.3.2-Launcher.zip | `05f04fd4b5c92a12d766571c35780607bd45b923a97aae733aee14727e01b14d` |
| Download-Lord-June.html | `d2e74dcb8e79eca75d5239b6950fc317a95f382e37c8f61ff0b8fd2dc07f6f2a` |
