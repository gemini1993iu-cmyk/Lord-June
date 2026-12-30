# Under the hood · The Soul Tithe 6.3.1

[Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.3.1-Launcher.zip) · [25-second silent gameplay reel](../release/June-6.3.1.mp4?raw=true) · [Earlier build](BUILD630.md)

Extract the ZIP, open **Lord-June-6.3.1.html** in Edge or Chrome, then choose **Download for Windows**. The launcher checks the files from GitHub and builds the unsigned Windows x64 executable. The game runs offline. The save layout, existing equipment and quest IDs are unchanged.

## First conversation

| Waiting for Perrin | Mid-blink |
| --- | --- |
| ![June waits](../tools/art/perrin631.webp) | ![June closes his eyes](../tools/art/blink631.webp) |

Choose either response. June watches the body at the quay. His eyes move with his reaction while the body’s eyes stay closed. The second response now establishes where the body was found before Perrin describes the blood.

| At court | In Mondu |
| --- | --- |
| ![June asks the King about the herders](../tools/art/king631.webp) | ![June questions Kirodu](../tools/art/kirodu631.webp) |

## Handoff

This release follows main at 6d5f6b85. Work in the bells directory.

- [June’s rig](../june_pose.h) builds four hand and robe layers at load time. The original staff, its glow and the book are covered with folds from June’s robe before fitting the hands. The unanimated body and reflection use the resting plate. Keep the actor’s blue-green hood and clasp in register across shots.
- [Facial expressions](../expressions.h) maps eleven reactions to gaze, aperture, brows, mouth, posture and a gesture. The pose changes on a line cut. The portrait is a layered illustration with facial animation. There is no phoneme-based lip sync. The two eye fits use the same twice-size coordinate system as the cast in [eyelids.h](../eyelids.h).
- [Staging](../performance.h) limits a head turn to the initial reaction. Once the line settles, only the collar rises with the breath and the lids blink. The reverse of the King’s shot leaves the sceptre out of frame. The answer column is clear of June’s face. Long headings wrap. The [prologue](../puppet.h) also avoids the repeating sideways head roll.
- [Map sprites](../armour.h) hold their footing with a one-pixel breath above the belt. [Battle](../battle_art.h) and [inventory](../inventory.h) use the registered rest cell. The former inventory also floated the entire preview. June keeps the starting ash staff as a usable weapon. It is stowed in safe areas until explicitly equipped. The dialogue wand was part of the old painting and has no inventory slot.
- [Dialogue flow](../main.c) uses kiroduLead to return a choice and its matching reply together. Test Mara’s account, hoofprints, the charter, the well token, both cart stories, the key and no evidence. A general clue flag alone no longer implies a cart sighting. Refusing Mara a key she has already discussed keeps it in June’s possession. Returning it after her testimony no longer triggers the same recollection twice. The King introduces the herder before June discusses the cattle.
- Keep the old launcher ZIP and supplemental file available. The [reconstruction script](../tools/assemble570.py) reads the current launcher when passed --latest. Run it in the same checkout as the corresponding update data.

## Sources

[Eyeballs by sunburn](https://opengameart.org/content/eyeballs) · [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/) · [Original blue image](https://opengameart.org/sites/default/files/blue_fullsize_0.png). The unmodified file is stored in pipeline/blue.png. The game samples the iris, scales it to each eye, darkens it under the hood and adds eyelid shadow and catchlight.

The robe and hand details use the existing licensed portrait set, indices 0, 25 and 104. For the art contributors, upstream files, licence and sprite sources see the [6.3.0 source notes](BUILD630.md#art-sources), [Folios](Folios.tsv) and [portrait licence](Portrait-license.txt).

## Verification

The acting checks cover the cast, both gaze directions, the blink closing and reopening, fixed facial registration on a held line, every stance, 42 exchanges and replies, 48 journal reactions and the evidence branches. The access tests compare dialogue backgrounds with the rendered rooms in 13 locations. Review the generated 2600–2641 and 2700–2741 stills together when changing the camera. The reel comes directly from the renderer at 30 fps.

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
bash tools/reel631.sh
python3 tools/music_page.py --package
python3 tools/launcher631.py
python3 tools/assemble570.py --latest
python3 tools/test_automix.py
```

Chromium decoded all 24 previews in the extracted launcher and produced a download identical to the compiled executable. The test served the HTML over localhost and supplied the same verified release parts locally because the managed browser blocks direct file navigation. The independent reconstruction script produced the same bytes. A fresh Wine run covered the title, intro skip, Perrin’s second response, the writ, return to the room, inventory, autosave and normal exit. Native Windows was not available.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.3.1.exe | `02a89b4dd11eb1d06a79877c0d0ac2e5d2d86fb5c49f79ac5d7cc3c3f5440a25` |
| Download-Lord-June.html | `d8cdbf7b3afd60607c9f132744a60f983e0a5f15ce50f8e18b123b2516a89745` |
| release/June-6.3.1-499eadc0cd63.bin | `499eadc0cd63741f838cd2885a4b6c2acf65c2aa92d2c70d816202c2ebd46fdb` |
| release/June-6.3.1.mp4 | `2188064a02daa2f840bfc907b596521f03173f99651bf16643b6819031820012` |
| release/Lord-June-6.3.1-Launcher.zip | `d1f85f1e4062b0f073f18bfbaaf00b8de495f53e7026311e3a09f1a7db0c9ba1` |
| pipeline/blue.png | `b21fd012db649b87c61e2f0e9e5437505d410cafbc7505d4c45668b12ba33bc3` |
