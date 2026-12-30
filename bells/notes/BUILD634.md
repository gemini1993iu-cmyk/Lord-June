# June and the cast · The Soul Tithe 6.3.4

[Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.3.4-Launcher.zip) · [26-second silent gameplay reel](../release/June-6.3.4.mp4?raw=true) · [Earlier build](BUILD633.md)

Extract the ZIP, open **Lord-June-6.3.4.html** in Edge or Chrome, then choose **Download for Windows**. The launcher checks the files from GitHub and builds the unsigned Windows x64 executable. The game runs offline. The save layout, existing equipment and quest IDs are unchanged.

## Before and after

Open either frame to see it at the original 1152 × 648 resolution. The other speaker gives a fixed reference for the line weight, highlights and fabric.

| Build 6.3.3 | Build 6.3.4 |
| --- | --- |
| ![Perrin and June, previous](../tools/art/perrin633.webp) | ![Perrin and June, current](../tools/art/perrin634.webp) |
| ![June listening, previous](../tools/art/listen633.webp) | ![June listening, current](../tools/art/listen634.webp) |
| ![June answers Joren, previous](../tools/art/reply633.webp) | ![June answers Joren, current](../tools/art/reply634.webp) |
| ![Kirodu and June, previous](../tools/art/kirodu633.webp) | ![Kirodu and June, current](../tools/art/kirodu634.webp) |
| ![The door warden, previous](../tools/art/grief633.webp) | ![The door warden, current](../tools/art/grief634.webp) |
| ![The quay, previous](../tools/art/quay633.webp) | ![The quay, current](../tools/art/quay634.webp) |

## In motion

The [26-second silent reel](../release/June-6.3.4.mp4?raw=true) follows the exchange with Perrin, the quay, the audience with the King and the conversations with Kirodu and Joren. Watch June blink and keep his hand under his chin in the opening five seconds.

| Mid-blink | Giving his word |
| --- | --- |
| ![June blinks](../tools/art/blink634.webp) | ![The audience](../tools/art/oath634.webp) |
| **Varik’s account** | **With the lighterman** |
| ![Listening to Varik](../tools/art/varik634.webp) | ![A restrained smile](../tools/art/smile634.webp) |

## Artist and developer notes

This patch follows aee49487. It changes how June’s eight existing illustrations are rendered. The original paintings, poses, camera distances, dialogue, saves and map sprites are unchanged. See [the artwork and licence notes](BUILD632.md#art-source) and [the motion tests](BUILD633.md#renderer-handoff).

- June’s 627-pixel paintings held finer detail than the cast’s smaller busts. A separate colour blend also restored much of the original paint after the common treatment, especially on the cloak.
- [printJune](../june_pose.h) now resolves each cell on a 209-pixel grid, weighting colour by opacity. It strengthens the shadows in creases and adds a little texture to the midtones. The colour of the wool is set before the cast’s [ink and paper treatment](../folio.h). All eight cells pass through that same final function.
- Texture follows the garment in portrait space. The result returns to the original coordinate system for the fitted eyelids, the face in the battle display and the figure at the quay. Changing the print grid should never move a painted landmark.
- The [acting checks](../acting_test.c) cover eyelid closure and reopening, motion outside the eye sockets, both facing directions, all eight poses, 42 resident conversations and 48 journal reactions. Compare the first five seconds of both reels after changing the sampler.

### Checking the texture

[The texture check](../tools/test_portrait_texture.py) compares changes in brightness over one pixel with changes over four pixels in equal windows on both sides of the 42 reply frames. This measures the scale of the detail. It cannot judge whether the drawings look alike.

The middle half of the other speakers scored 0.320 to 0.357. June’s median went from 0.403 in 6.3.3 to 0.321 in this build. Use the frame pairs above to judge the actual result. The test accepts a directory of old stills as an optional argument.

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
python3 tools/test_portrait_texture.py
gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames
WEBP_STILLS=1 ./out/score_frames
bash tools/reel634.sh
python3 tools/music_page.py --package
python3 tools/launcher634.py
python3 tools/assemble570.py --latest
python3 tools/test_launcher634.py
python3 tools/test_automix.py
```

The launcher test opens the extracted HTML at a local address, checks all 27 previews and simulates a failed second update request before comparing the downloaded game with the compiled binary. A separate test exports a customised score. The Windows x64 smoke test uses Wine. Native Windows was unavailable.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.3.4.exe | `e07113f7a63c098fc1b5cba8c095fa073d32d9fbbfe7bce43741c79b7f837474` |
| release/June-6.3.4-1-1f4bd3d70f74.bin | `1f4bd3d70f740fb2d4fe04d34ac8125e6f82243d5d55774f304351e0d1d94d11` |
| release/June-6.3.4-2-c3772ed6f6f4.bin | `c3772ed6f6f46facf3b5c6a3411f0fa205c256bf34048583b84cba7066a06aa2` |
| release/June-6.3.4.mp4 | `4649afd8df08a455005c66ce5eabe8a118f128d1db440399f6db25490430d863` |
| release/Lord-June-6.3.4-Launcher.zip | `4c6e8ee20533bc8adc1aeac1729a78e8c3c9ee11fb8062f02ea03c6c26dcf073` |
| Download-Lord-June.html | `984731918098d83688b6290728a14043d7189921406acb44c87ca3583c31e554` |
