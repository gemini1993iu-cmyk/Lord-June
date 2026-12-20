# The Bells of Melior · Build 2.7.0

Built on the GitHub 2.6.1 revision `5c44faa43f1e522d14546c6fc33d56be8db8a06f`. Continue in `bells/`. Leave the older game at the repository root and the original three June archive pieces intact.

## Player guide

* Press **I** to see the pack. Select the shield, sword or mantle and press **E** to stow or equip it. Stowing a shield removes the block and the sprite. The King gives a shield for the first oath. Both armouries sell one. A shield lost in the old version is not recreated.
* At the Brass Hart or the Bell, walk to either door in the north wall and press **E**. Each has two named guest rooms. Rest by a bed to restore health. Supper at the counter is another way to recover. All exits require an action.
* In the chapel press **P** before or after Linnet’s lesson. Number keys **1 through 0** play D, E, F sharp, G, A, B, C sharp and the upper D, E and F sharp. **E** inserts a rest, **Backspace** removes the last beat, and **Left** or **Right** shifts the tempo from 48 to 180 bpm. **Space** starts or stops playback. **P** or **Esc** closes and saves. The last 32-beat score remains in this save. When full, number keys still sound. The original listening puzzle uses the arrows.
* Alden teaches one strike, one timed parry and one return strike. On the road, dodge with **Shift** and a direction, or tap **F** at impact. The enemy recovers between openings. Holding **F** with a shield stops ordinary cuts. Heavy blows take two health and defeat a held shield. The last phase includes a false swing. A parry gives time for two clean blows. **Q** drinks a cordial.
* The encounter can be resolved peacefully. A violent victory leaves June to choose what to do with a wounded man. The outcome is saved in the journal. Showing mercy also unlocks a clue. Content includes blood, hunger, bereavement and the possible abandonment of a wounded prisoner.

## Engineering notes

* The EXE is built for Windows x64 and is unsigned. Save files live under `%LOCALAPPDATA%\The Legend of Lord June`. The new slot is `chapter1-bells27.sav`. On first load the game can import a valid version 260 record from `chapter1-bells26.sav`. The old slot is left intact. If scenery now occupies the old position, the nearest legal footing is selected.
* The first 148 bytes of Save retain the previous layout. Owned gear is the union of the equipped and stowed masks. Keep them disjoint. The bell arrangement uses ten pitches plus a rest byte. Pitch interpolation is per voice in the existing 24 kHz mixer. No additional sound downloads are needed.
* Rooms 14 through 23 retain their original trade indices. Rooms 24 through 27 are Stag, Rose, Loft and Pilgrim. Keep the merchant drawing loop bounded at 23. Guest interactions use 55, 60, 62 and 63. See doors.h, field.h, features.c and levels.c.
* Small interiors render to a complete scene surface before the HUD. Preserve the final opaque alpha pass when changing effects. Tall foreground props use per-pixel foot depth. Only June has a partial silhouette through intervening scenery. The east-facing walking staff uses ten measured palm positions. Inspect all orientations with the contact sheet produced by features.c.
* Rebuild the maps with `python3 pipeline/keep.py` after restoring assets. The wood and village inputs are the graded LPC outdoor scenery from 2.6.1. The village underlay is limited to its northern 528 rows. The brewer’s facade replaces the second farmhouse. Other new source sheets come from the [LPC workshop collection](https://opengameart.org/content/lpc-revised-workshop-tilesets) and the [revised object kit](https://opengameart.org/content/lpc-revised-base-object-kit). See RESEARCH.md and the artist lists in this folder. No generated world imagery was added.
* The building rule applies to the union of a structure’s exterior and every room it contains. The castle is one building. The gatehouse is separate. The two inns each include their two guest rooms. The two street circuits, actors, carried gear, common UI and terrain outside buildings are not structures. The compiler records source atlas regions before resize or tint, with explicit IDs for baked parts. It writes buildings.json and checks every pair. If a new object comes from a baked composite, register its components. This is an asset identity check, not a visual similarity score. Two different source tiles can still have a related art style.
* Movement uses a compact foot rectangle and a per-column silhouette for furniture. Do not restore full padded rectangles or draw a walkable mat over a solid object. Keep all steps and returns reversible. Active combat is deliberately confined to the encounter.
* duel.h handles warning, impact, recovery and phase changes. run.c uses combat inputs to win and also tests the peaceful and defeat paths. The saved decision has three outcomes. The cave still fades directly to the title.

## Build and verify

Run these commands from `bells/` with GCC, Python, Pillow, NumPy and Zig available.

```sh
python3 tools/restore.py
python3 pipeline/keep.py
bash test.sh frames
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
```

Build 2.7.0 passed the story route from summons to cave, return to title and Continue, castle errands, road branches, alternate counsel, 28 maps, 54 passages, 63 points of interaction, 10 purchases, gate restrictions, prologue controls, 24 footstep clips, shield mitigation, heavy strikes, dodge, three judgments, score playback and four beds. A Wine test of the Windows binary reached the high gallery, opened the inventory, saved and continued. No native Windows hardware was used.

For a new release, update the RC and build version, run `python3 tools/release.py` only after the binary is final, then capture with `bash video.sh game ./run movie`, `python3 tools/publish_capture.py` and `bash tools/screens.sh`. The full gameplay MP4 is split into three ordered chunks in release/footage. The smaller Road-to-Mondu.mp4 is for direct viewing. This recording includes the forge, inventory, guarded road, duel and surrender. The eight-leaf prologue is unchanged.

Generate delivery files with `python3 tools/download_page.py`, `python3 tools/portable.py` and `python3 tools/repository_page.py`. The repository launcher downloads verified parts from main. The standalone HTML embeds the media and executable. The portable ZIP holds an HTML page, media and art together. Use tools/test_download.py and tools/test_page.py to exercise the browser controls and verify file hashes.
