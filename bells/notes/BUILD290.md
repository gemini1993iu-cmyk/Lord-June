# The Bells of Melior · Build 2.9.0

[Download the launcher](../Download-Lord-June.html) · [Watch the pause menu](../release/Pause.mp4) · [Player guide](../README.md) · [Previous build](BUILD280.md)

This release continues the 2.8.0 game at `a57671b48e2863b79f28805eafd8560da18c2896`. Work under `bells/`. The original game at repository root is an archive.

## Playing

Press **Tab** or **Esc** when walking or fighting. Move with W and S or the arrow keys. Select with Enter, E or a left click. A right click or Esc goes back. Tab resumes from the pause pages. The inventory still uses Tab to filter, and the prologue still uses Tab to skip. Finish active conversations or close shop and music screens first.

* **Resume** unfreezes movement and combat. The menu keeps the current room behind the arc. The travelling ring, amber light and drifting sparks continue while movement and attack timers are paused.
* **Inventory** opens the existing grid. Its close button returns to the menu when opened here. I still opens the grid directly in play.
* **Journal** shows the chapter objective, current location hints, castle errands, secrets and clues. The field journal in the inventory opens this page too.
* **Save** writes to one of three independent slots. Replacing a filled slot requires confirmation. **Load** includes the current autosave and all manual slots. Loading makes that state the current journey. **Retry** takes the place of Save during training and combat. It reloads the last safe checkpoint.
* **Options** controls music, ambience, effects, mute and full screen. Use Left and Right for a slider or click the row to cycle it. Settings last until the game closes. Highlight Controls for a short guide.
* **Title Screen** and **Quit Game** both ask for confirmation. During a duel they preserve the safe checkpoint. In ordinary play they save current progress. Cancel starts selected.

## Engineering

The release keeps the 244-byte 2.8 save layout. Windows stores the autosave in `%LOCALAPPDATA%\The Legend of Lord June\chapter1-bells28.sav` and manual saves in the same folder as `chapter1-book1.sav`, `chapter1-book2.sav` and `chapter1-book3.sav`. A save uses a temporary file and atomic replacement. Manual reads validate the complete record before assigning the active character. The older 2.7 and 2.6 slots are fallback sources for the autosave only. The Linux test harness keeps its records in memory.

* `pause.h` owns the menu states, navigation, save selection and confirmations. `pause_art.h` captures the depth-tested world once per opening and renders the arc, glow, indicators and panels. `win.h` maps pointer coordinates into the letterboxed 1152 by 648 viewport.
* The reference guided the composition. The backdrop uses the current scene in Melior. Cinzel and Spectral come from the existing OFL files under `tools/art`. Run `python3 pipeline/pause_type.py` with Pillow to regenerate the five font atlases and license file.
* On a fresh checkout run `python3 tools/restore.py` to verify and join the release and restore assets. Run `bash test.sh`, then `bash build.sh` with Zig for the Windows x64 executable. Check with `python3 tools/check_release.py` and `python3 tools/verify_bells.py`.
* Run `bash video.sh pause ./pause_test demo` and copy `pause.mp4` to `release/Pause.mp4` when changing the menu demo. It uses the game renderer, audio mixer and simulated input with a staged save on the King's Way. Use `bash tools/screens.sh` for stills. The earlier prologue and chapter walkthrough are retained from 2.8.0.
* Run `python3 tools/repository_page.py` for the GitHub launcher and the self-contained file in out. The former needs network access to fetch the game or a video. The latter works offline. Run `python3 tools/download_page.py` to build the hosted page and Windows ZIP.

## Checks

The 59,826,176-byte Windows build is unsigned. Its SHA-256 is `a739729ffb393655ea38bfcb4659f1b2608e6c5fdae8d99e9c79e4ac5b946fa9`.

The route suite passed all 28 maps, 54 directed passages and 72 interactions. The menu harness exercised navigation, inventory and journal return paths, sound controls, three slots, cancellation, overwrite, invalid data rejection, checkpoint retry, a frozen attack, return to title and quit. A separate Wine run of the packaged EXE used keyboard and mouse events and wrote both an autosave and a manual slot in an isolated profile. Physical Windows hardware remains untested.
