# Build 5.4.1: visual and input fixes

Baseline: `main` at 5b57531, The Descent 5.4.0. Work is on branch `build-5.4.1`.

**Status: built and packaged, not yet run on Windows.** Test it before merging
to `main`.

* EXE: `Lord-June-Build-5.4.1.exe`, unsigned Windows x64, size and hash in
  `release/manifest.json`.
* A single-file copy for direct download is at
  `release/Lord-June-Build-5.4.1.exe`. `tools/release.py` does not update it, so
  replace or delete it if you rebuild.
* Rebuild it from a checkout with `python3 tools/restore.py`; it lands in `out/`.
* `Download-Lord-June.html` fetches its parts from `main`, so the launcher on
  this branch **only works after the branch is merged**.

## Fixed

| What the player saw | Cause | Change |
| --- | --- | --- |
| Target box in a lair showed a green block or red smear | The crop was a thin magnified band | `battle_hud.h`: fit head and shoulders, keep proportions |
| White speckle round Orin, white patch and speckle round Linnet | `portrait()` draws the painted translucent glow as solid | `portrait.h`: `despeckle()` on faces 17 and 18 at load |
| Sir Alden lesson prompts covered June and Alden | Fixed screen positions | `main.c` `hud()`: prompts follow the fighters |
| Objective line under the place name overlapped the scenery | Drawn at y=66, scenery starts at y=70 | `main.c`: y=58 |
| June kept walking after a key was released with Alt down | `WM_SYSKEYUP` was ignored | `win.h` |
| Tapping Alt or F10 could swallow the next key | Window menu mode | `win.h`: ignore `SC_KEYMENU` |
| Leaving full screen lost the maximized state | Only the window rectangle was saved | `win.h`: `GetWindowPlacement` |

The title screen text in `main.c` already reads "Build 5.4.1".
No asset, save format or gameplay rule changed.

## Checks

* `bash test.sh` passed on the untouched 5.4.0 source and again with the fixes
  (the last edit, to `portrait.h`, was followed by a second run).
* The visual fixes were confirmed on rendered stills.
* 80 random-input sessions with AddressSanitizer and UBSan on the 5.4.0 source
  found no crash, memory error or invalid save state.
* `win.h` compiles, but nothing under `_WIN32` has been run. The Linux tests
  exclude it.
* `tools/restore.py` rebuilt an EXE identical to the one compiled, with 603
  packed assets verified.

## Toolchain

Earlier releases used Zig. It was not available for 5.4.1, so the EXE was built
with llvm-mingw 20240619 (UCRT):

```
PATH=/path/to/llvm-mingw/bin:$PATH bash build.sh
```

`build.sh` still uses Zig when it is on PATH. The llvm-mingw path links with
`-static` and `-Wl,--stack,16777216`. Keep the stack flag: the default is 1 MB,
5.4.0 had 16 MB, and `drawTrial`, `body` and `inventory` have frames of about
100 to 137 KB.

## Test on Windows before merging

1. Start a new game and continue an old save.
2. Alt, F10, F11, and F11 from a maximized window.
3. Release a movement key while holding Alt.
4. A Chapter II lair fight: check the target portrait.
5. Check the Sir Alden lesson, and Orin and Linnet in the High Gallery.

After a change: run `bash test.sh`, `bash build.sh`, `python3 tools/release.py`,
`python3 tools/page.py`, `python3 tools/repository_page.py`.

## Noticed, not changed (owner's call)

* The README says Retry replaces Save in combat, but `danger()` in `pause.h` does
  not count Chapter II lair fights, so Save stays available there. The comment
  above `Trial` in `trial.h` suggests mid-fight saves are intended.
* In the cave, pressing B on patrol with no bow does nothing and gives no message.
* Enemy name labels can sit over June's head when a patrol is close.
