# Build 5.4.1 (in progress): visual and input fixes

Baseline: `main` at 5b57531, The Descent 5.4.0.

**Status: source fixes only. There is no 5.4.1 executable yet.** The published
download and `release/` are still 5.4.0.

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
* **`win.h` has never been compiled.** The Linux tests exclude everything under
  `_WIN32`. Compile it and try Alt, F10, F11 and a maximized window on Windows.

## Left to finish 5.4.1

1. Set 5.4.1 in `june.rc`, `build.sh`, `tools/release.py`, `tools/page.in.html`
   and `tools/download_page.py`.
2. Build the Windows x64 EXE. `build.sh` expects Zig. The session that made these
   fixes had none, and its permission system blocked a build with a substitute
   toolchain, so ask the owner how to build.
3. Run `python3 tools/release.py`, then `python3 tools/page.py` and
   `python3 tools/repository_page.py`. Update both READMEs.

## Noticed, not changed (owner's call)

* The README says Retry replaces Save in combat, but `danger()` in `pause.h` does
  not count Chapter II lair fights, so Save stays available there. The comment
  above `Trial` in `trial.h` suggests mid-fight saves are intended.
* In the cave, pressing B on patrol with no bow does nothing and gives no message.
* Enemy name labels can sit over June's head when a patrol is close.
