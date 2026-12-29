# The Soul Tithe · 6.1.1

[Windows launcher with 15 previews](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.1.1-Launcher.zip) · [Controls](../README.md#controls) · [Artwork sources](Undertow.tsv)

Unzip the launcher, open **Lord-June-6.1.1.html** in Edge or Chrome and choose **Download for Windows**. This needs internet access the first time it assembles the game. The unsigned Windows x64 executable runs offline.

To play the opening from the beginning, save your current game to a manual slot before choosing **Begin the tale**. **Left** and **Right** turn the pages. **Space** pauses the prologue. **Tab** skips to June’s room. **E** continues the conversation.

## What changed

The two 6.1.0 branches shared a base. This release keeps the [Undertow scenes and bestiary](BUILD610.md) together with the [Drowned Reach, trophy trade and equipment](DROWNED_REACH_610.md). Those documents describe the earlier drafts. Use the continuity notes below for new writing.

![Perrin at the inn](../tools/art/perrin611.webp)

<details>
<summary>Story continuity and clues for the next writer · Spoilers</summary>

June’s father, a huntsman, was buried years before the first playable morning. Iven is the ferryman in the founding story of Mondu. Perrin is the living messenger who brings Veyran’s pass. Neither man is June’s father.

Perrin asks for light before he hands over the pass. One reply cuts to the sound beneath the boards. The other shows a stain returning to the dead man’s lip. Either reply leads to the same pass. Neither gives June an account of his childhood.

| The boards | The stain |
| --- | --- |
| ![Two knocks](../tools/art/quay611.webp) | ![The blood comes back](../tools/art/lip611.webp) |

The bent moth pin in the attic ties the burial to the present. Ansel’s sketch and the figure in the bottle leave the identity of the thing in the river open. The vision at the ford depends on the player’s decision about the watch. The shape there has no spoken lines. A copied cough at Morada is evidence of imitation. Keep the distinction between a memory, a spirit and a living witness.

The optional route uses discoveries 0, 12, 32 and 46. Inspect the attic hide, the east gate barricade, the blue bottles and the coffer beside the steps. Return to the hide. Knock twice, let the sound die, then knock once. The entry beneath the lining replaces the old signed letter. Leave the discovery optional.

![The page under the lining](../tools/art/register611.webp)

The player can still keep the door shut or give a name. The closed door stays shut throughout. The open ending remembers the chosen watchword.

</details>

## Developer handover

Work in the **bells** directory. The repository root also contains older game sources. The shared music data still uses 49 cues. Map 40 uses the King’s Way cue. Map 41 uses the Grey Mare cue. Existing save formats 5700 and 6100 are handled by `save.h`. The latter retains trophies and hunting experience. No save reset is required.

- `overture.h` contains the 17 timed readings. `filmtest.c` checks both lines against the text width and exercises pause, paging, skipping and natural completion.
- `tales.h`, `quests.h`, `main.c` and `witness.h` handle the summons. The same two beat times drive the sound and the disturbance in the water. `next()` resets the timer.
- `whispers.h`, `secrets.h`, `confessions.h` and `witness.h` handle discoveries and June’s responses. `deep_art.h` and `morada.h` handle the final choice.
- `undertow_test.c` uses 2300-series captures. `reach_test.c` uses 2400-series captures to avoid overwriting the other branch’s frames.

### Reproduce the published game

From a full checkout, run `python3 tools/assemble570.py --latest`. This reads the checked-in launcher and base parts, checks the digest and writes `out/Lord-June-Build-6.1.1.exe`.

| File | SHA-256 |
| --- | --- |
| Windows executable, 94,378,496 bytes | `8ab3342ffa3c115245ef62e4a82963193e63b6dfdf3eb11dfdcd81c504dd3918` |
| Launcher ZIP | `beca0f14f705173a833201d9917e0e41d8426e9fc9d653d25c2dfa574b147f97` |

### Rebuild from source

Use Zig 0.14.1, GCC, Python with Pillow, and ImageMagick. Keep both branches’ asset archives and the reach directory. To generate a fresh launcher, restore the original 5.6.0 game from the numbered parts as well.

```sh
python3 tools/restore.py
bash build.sh
NO_STILLS=1 bash test.sh
WEBP_STILLS=1 ./ward_test
WEBP_STILLS=1 ./undertow_test
WEBP_STILLS=1 ./reach_test
gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames
WEBP_STILLS=1 ./out/score_frames
cat release/Lord-June-Build-5.6.0.exe.0? > out/Lord-June-Build-5.6.0.exe
python3 tools/music_page.py
```
