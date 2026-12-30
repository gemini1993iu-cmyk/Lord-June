# A breath between lines · The Soul Tithe 6.3.3

[Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.3.3-Launcher.zip) · [26-second silent gameplay reel](../release/June-6.3.3.mp4?raw=true) · [Earlier build](BUILD632.md)

Extract the ZIP, open **Lord-June-6.3.3.html** in Edge or Chrome, then choose **Download for Windows**. The launcher checks the files from GitHub and builds the unsigned Windows x64 executable. The game runs offline. The save layout, existing equipment and quest IDs are unchanged.

## See the difference

Leave the first question unanswered for five seconds. Watch the rim of June’s hood against the window, then the folds on his shoulder. His hand should stay against his chin. The [silent gameplay capture](../release/June-6.3.3.mp4?raw=true) also holds on Joren from 14 seconds and shows June’s reply at 18 seconds.

| 6.3.2 | 6.3.3 |
| --- | --- |
| ![Perrin, earlier framing](../tools/art/perrin632.webp) | ![Perrin, wider view](../tools/art/perrin633.webp) |
| ![Joren, earlier framing](../tools/art/anger632.webp) | ![Joren, wider view](../tools/art/reply633.webp) |
| ![The quay, earlier framing](../tools/art/quay632.webp) | ![The quay, wider view](../tools/art/quay633.webp) |
| ![The door warden, earlier framing](../tools/art/grief632.webp) | ![The door warden, wider view](../tools/art/grief633.webp) |

| An audience with the King | Kirodu’s three choices |
| --- | --- |
| ![King and June](../tools/art/king633.webp) | ![Kirodu and June](../tools/art/kirodu633.webp) |

## Renderer handoff

This patch follows ff6fad5a. It keeps the eight existing illustrations, their eye animation and the [6.3.2 source and licence information](BUILD632.md#art-source). The changes are in [dialogue staging](../performance.h). Gameplay, the walking sprite and save files are unchanged.

- The former camera calculated June’s size from the full painted height. Several listening shots used a larger crop than the speaker. Now **juneDistance** uses a separate range for listening and speaking, with a per-pose correction and clearance above the hood. The King, Perrin and Kirodu have individual framing adjustments.
- **juneMotion** uses the running game clock for the breath. Advancing a line resets only the immediate reaction. The shoulders lead the head, the chest expands into the folds and the lower edge settles. The face stays rigid down to the fingertips in the chin pose. The river body stays still.
- **checkBreath** in [acting_test.c](../acting_test.c) holds the line clock fixed and checks the hood and shoulders away from the eyes. The tests cover both directions, speaking and listening, every mood and the original eyelid checks.
- In the first 140 sampled frames after the opening 0.2 seconds, the brow and hand each travelled about 3.6 pixels vertically at 1152 × 648. Their relative vertical displacement varied by less than a tenth of a pixel. The [26-second reel](../acting_reel.c) has 780 frames at 30 fps.

## Build and verification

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
bash tools/reel633.sh
python3 tools/music_page.py --package
python3 tools/launcher633.py
python3 tools/assemble570.py --latest
python3 tools/test_launcher633.py
python3 tools/test_automix.py
```

The launcher test opens the extracted HTML at a local address, checks all 27 previews and simulates a failed second update request before comparing the downloaded game with the compiled binary. A separate test exports a customised score. The Windows x64 smoke test uses Wine. Native Windows was unavailable.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.3.3.exe | `06d94f59e98e16084fdf2c4ddfb1c99e3053264261dd7515b3098653376a0eee` |
| release/June-6.3.3-1-9393368e49cc.bin | `9393368e49cce627c175a8e50e46ec372f682089a09cce421fd480663b028d35` |
| release/June-6.3.3-2-e692cbdbc38e.bin | `e692cbdbc38ef7ccffac156bba82bab236d0b8c4b7e6a498e93aee03e11ca348` |
| release/June-6.3.3.mp4 | `67c13eca041404942cf9e117ed078da7b309aea7647b6b9aaa21cc8e91552616` |
| release/Lord-June-6.3.3-Launcher.zip | `e81c337de3979bdde94dbf4a102b1299e05c6affc591e1877c288bf8b7844766` |
| Download-Lord-June.html | `bda39d08369848331a5252c19c95b2332583a0a375e88cbaf8f301e947e0de2b` |
