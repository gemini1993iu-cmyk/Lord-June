# The bent wing · The Soul Tithe 6.2.0

[Get the Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.2.0-Launcher.zip) · [Dialogue reel](../release/June-6.2.0.mp4?raw=true) · [Controls](../README.md#controls) · [6.1.1](BUILD611.md)

Unzip the launcher and open **Lord-June-6.2.0.html** in Chrome or Edge. **Download for Windows** assembles the unsigned x64 game and verifies it before saving. It needs an internet connection the first time. The game then runs offline. This build keeps the previous save layout and 49 music cues.

![Perrin at the Brass Hart](../tools/art/perrin620.webp)

Perrin asks June to come closer to the lamp. Watch his eyes when he says where they found the body. To see the other account, use a manual save before starting the tale again. **Tab** skips the prologue.

| At the quay | Under the attic roof |
| --- | --- |
| ![The shroud](../tools/art/under620.webp) | ![A bent wing](../tools/art/wing620.webp) |
| **In the flooded passage** | **A little company** |
| ![Blue glass](../tools/art/glass620.webp) | ![The wood](../tools/art/paws620.webp) |

For a short walk, visit Mira in Aster market and Enya in the archives. In a conversation, **E** continues. After reading a discovery, **E** gives June a moment to respond. **J** opens the Book of Souls. You can revisit a discovery there without collecting the reward twice.

| Mira | Enya |
| --- | --- |
| ![Mira](../tools/art/mira620.webp) | ![Enya](../tools/art/enya620.webp) |

<details>
<summary>For the next writer · Story spoilers</summary>

Torven is the huntsman buried when June was six. Keep Iven the ferryman, Perrin the messenger and Torven distinct. The game never captions the apparition with a relationship or confirms who is inside Morada.

The bent wing caught on a coffin lid. Dran’s whistle, the mark on the doorpost, the black cord and the low third knock are things June can recognise. Ansel’s sketch puts Torven in two places at once. The watch roll repeats the same hand. The burial roll crosses out the child. The ink in the receipt still runs. June knows the shape of the T he learnt to write.

| The watch | Under the lining |
| --- | --- |
| ![A coffer and watch list](../tools/art/watch620.webp) | ![The attic register](../tools/art/roll620.webp) |

The optional route is still discoveries 0, 12, 32 and 46. Return to the attic hide after the east gate barricade, the bottles and the chest by the steps. Knock twice, wait for the sound to die, then knock once. Leave all three watch outcomes available. Preserve the distinction between what June remembers and what the river imitates.

</details>

| After the erased entry | Dran on the landing |
| --- | --- |
| ![One stroke](../tools/art/stroke620.webp) | ![A missed note](../tools/art/whistle620.webp) |

## Development notes

* Start in **bells**. The repository root still contains older sources. The release is based on commit `693a62e` with both the Drowned Reach and Undertow.
* **performance.h** registers pupils and mouths in packed source pixels. Zero entries hide a feature under a visor, beard or cloth. The renderer applies the shot’s expression, gaze, head angle and light before rendering the subtitle and choices. Keep the eyes clear of the choice area. In a new pose, check the listening side too. These are performed paintings with timed mouth movements. They have no recorded dialogue or phoneme track.
* **portrait.h**, **speech.h** and **ward.h** handle framing, visual cues and residents. The 42 wandering residents have distinct portrait IDs among themselves. Some fixed roles and shopkeepers share the underlying unit art. Tarin’s opening view is the double at the inn. He appears in the return shot.
* **confessions.h** and **secrets.h** retain the discovery ID for the reaction in both reading modes. Other reflections reset the ID. Direction, time and reaction state are transient. Use **witness.h** for an insert that needs readable evidence, including the watch and burial rolls.
* **acting_test.c** exercises every resident, response, discovery, all three ford choices and all eleven facial poses. **undertow_test.c** now guards against an invalid array index when advancing time between keystrokes. **tools/reel620.sh** records the native framebuffer at 20 frames per second.
* **pipeline/echoes.zip** contains 16 additional unit paintings, 12 memory settings and a handwriting atlas. [Source URLs and original hashes](Echoes.tsv) identify the actual downloads. Paintings come from [The Battle for Wesnoth](https://github.com/wesnoth/wesnoth/tree/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76) under the [project artwork licence](Portrait-license.txt). Jim Nightshade by Brian J. Bonislawsky is distributed under the [SIL Open Font License](JimNightshade-OFL.txt). Use `python3 pipeline/echoes.py` to refetch and verify the sources if regenerating the archive. No generated backgrounds, external music, private playlist or save files are included.

### Rebuilding

Use Zig 0.14.1, GCC, ImageMagick, Python with Pillow, and FFmpeg. The old numbered 5.6.0 parts supply the verified common data. The previous launcher remains available with `python3 tools/assemble570.py --611`. Use `--latest` for this build.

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
bash tools/reel620.sh
python3 tools/music_page.py --stage --package
python3 tools/launcher620.py
python3 tools/test_automix.py --stage
```

The release EXE is 98,777,600 bytes. Its SHA-256 is `bdc898e936bfdb1e81e6db5f605042008b3388b24f18ea6e203ff65a9e852355`.

The launcher ZIP SHA-256 is `fa1aba6b2c301e357bf32f75dc4eca80c19003ff50287af173b5c91d53927604`.

The GitHub launcher fetches nine immutable 5.6.0 base files and one **June-6.2.0-1ef2565a7b33.bin** data file when the player clicks the button. Keep those paths available. Each part and the final executable are checked before use. For offline recovery the file picker accepts a verified original 6.2.0 executable, or the original 5.6.0 executable together with the 6.2.0 data file. The owner page offers the complete Windows ZIP directly.
