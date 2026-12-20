# The Legend of Lord June

## The Bells of Melior · Build 2.11.0 · Chapter I

[Build 2.11.0 changes and handoff](bells/notes/BUILD2110.md)

[**Download the HTML launcher**](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) · [**Player guide**](bells/README.md) · [**Prologue**](bells/release/Melior.mp4) · [**Gameplay**](bells/release/Road-to-Mondu.mp4)

Save the launcher and open it in a browser. Select **Download Build 2.11.0** for the offline Windows x64 game. The launcher verifies the EXE against its release hash. The EXE is unsigned.

[Watch the 46-second High Gallery tour](bells/release/High-Gallery.mp4)

Press **E** by the four portraits upstairs. After their first errands, return to Orin, Linnet, Bess and Hobb. **Tab → Journal** shows what each friend needs next. The King’s Hall has new candlelit tables, and five cargo wagons now stand along the route from the castle to Mondu.

![The Queen of the Loaves in the High Gallery](bells/tools/art/yseld.webp)

[Watch the 30-second animal and river preview](bells/release/Along-the-Leat.mp4)

Press **E** at the feed crates in the lower court, north Aster or south Mondu. Buy apple slices, cooked fish or grain for one gold each. Approach an animal and press **E** to feed it or give it a name. The two horses already have names. **I** opens the pack.

[Watch the pause menu](bells/release/Pause.mp4)

Press **Tab** or **Esc** during exploration or combat. Use the arrows and Enter or click a row. **Save** has three slots separate from the autosave. **Load** can restore any of the four. During a fight **Retry** returns to the safe checkpoint.

![Pause menu on the King’s Way](bells/tools/art/pause.webp)

This chapter follows teal-hooded June through three castle levels, Aster market, the east gate, the King’s Way and Mondu. Use E at doors and stairs in either direction.

The current source lives in [bells/](bells/). A local checkout also works offline. Run `python3 bells/tools/restore.py` for the EXE or `python3 bells/tools/page.py` for a single HTML file containing all five previews and the game.

[Developer handoff](bells/notes/HANDOFF.md) · [Test record](bells/notes/QA.md) · [Media notes](bells/notes/RESEARCH.md)

![June in his quarters](bells/notes/Teal-Hood.png)

### Bells 2.0 archive

The three `bells/June.part*` files and original manifest preserve the earlier game starting in the King’s Hall. `python3 bells/restore.py` restores that version to `bells/out/Bells-of-Melior.exe` and keeps its assets isolated in `bells/out/legacy/`. Archive-2.0.html and Archive-2.0.zip are the old network downloaders.

---

## Original archive

**Chapter I · Build 1 · Windows x64**

[Download the original game](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/release/LordJune-Chapter-I.exe) · [Watch the first look](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/release/Previews/First-Look-Compact.mp4) · [Developer handoff](notes/HANDOFF.md) · [Asset sources](notes/SOURCES.md)

Cattle vanish from the locked pens of Mondu. The king sends Lord June to question the villagers. A missing calf, a bell by the bridge and a frightened chief offer three ways into the mystery.

![June faces the king in the royal hall](release/Previews/Royal-Audience.png)

This archive preserves the first playable Windows release, its source, asset pipeline, tests and original previews. Later design requests are listed in the [handoff notes](notes/HANDOFF.md#next-build). The chapter ends when Chief Kirodu directs June to the Cave of Lorkarada.

## Play

Download [LordJune-Chapter-I.exe](release/LordJune-Chapter-I.exe) and run it on 64-bit Windows. The game contains its own artwork, fonts, music and sound. It runs offline. Press Enter to open the book, then advance each page or press Tab to skip. After the summons, walk north to speak with the king.

| Action | Keys |
| --- | --- |
| Walk or select a reply | WASD or arrow keys |
| Run | Hold Shift while moving |
| Speak, inspect, confirm | E, Enter or Z |
| Swing sword, turn a page or advance dialogue | Space or X |
| Drink a red cordial | Q |
| Open or close the journal | Tab or Esc during play |
| Mute or unmute | M |
| Toggle full screen | F11 |

Progress is saved to `%LOCALAPPDATA%\The Legend of Lord June\chapter1.sav`. Back it up before starting another game or testing changes to the save format.

[Storybook](release/Previews/Storybook.png) · [Mondu](release/Previews/Mondu.png) · [Bridge](notes/captures/testbridge.png) · [Journal](notes/captures/win.png)

## Build and test

From the root of the checkout on Linux or WSL, use Bash, Python 3, GNU coreutils, `file` and [Zig 0.13.0](https://ziglang.org/download/0.13.0/). The test harness also needs GCC and the C math library. Ensure `zig` is on PATH.

```sh
sha256sum -c notes/SHA256SUMS
bash build.sh
bash test.sh
```

The build produces `out/LordJune.exe`. The tests produce a playthrough log, dialogue measurements and reachability reports in `out/`. Both scripts work offline with the included release. They restore 18 missing game sounds from the verified EXE as data, then pack the assets. They leave existing sounds untouched. Keep the reference EXE in `release/` unchanged.

The original executable is preserved byte for byte. Recompilation can change the executable. The expected SHA-256 of the packed game data in `june.pak` is `3d287abecaed8a3fd2272c63e1c7471b9d19efeccce7bb690f1399214bebf232`.

To regenerate visuals or edit the mix, see [the asset workflow](notes/SOURCES.md). To record fresh previews, run `bash test.sh` first, then `bash shots.sh` for stills or `bash movie.sh` for `out/First-Look.mp4`. These optional tools use FFmpeg. The movie requires libx264 and AAC. The three screenshots are original exports.

### Original preview video

[First-Look-Compact.mp4](release/Previews/First-Look-Compact.mp4) plays directly and includes all 2,983 frames and the original audio. GitHub received the original 25,763,245-byte MP4 in three [lossless file parts](release/Previews/original/). Run `python3 tools/restore_preview.py` once from the project root to reassemble and verify `release/Previews/First-Look.mp4`. This step is optional for building and playing.

## For the next developer

Start with [the game and story handoff](notes/HANDOFF.md), then read [run.c](run.c) for an executable walkthrough. The [verification notes](notes/VERIFICATION.md) explain the scope of the tests. The archive includes third-party materials under their own terms. No project-wide reuse license has been added.
