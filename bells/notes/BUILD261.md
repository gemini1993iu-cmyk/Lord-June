# The Bells of Melior • 2.6.1

This patch replaces the outdoor service counters in 2.6. Aster and Mondu each have five shop rooms. Take a south lane, stand at a marked door and press E. Use E at the merchant or at the room's highlighted object. Leave by the southern steps. The two towns have different keepers, stock displays, furnishing details and inspection text. They share five floor plans and a price list. The pre-existing 2.6 save slot remains active. If a saved street position is blocked, the game moves June onto the road.

## Code and art

* Maps 14–23 are shop interiors. Keep the order in doors.h, main.c, market.h and pipeline/keep.py aligned. IDs 37–46 trade and 52–61 inspect room props. The passage from the village shops no longer advances the main story.
* Depth maps encode an object's foot row in green and blue. The sprite renderer checks that row per pixel for the actor and both equipment passes. This covers the mapped prop silhouettes. Some outdoor scenery remains baked into the background. A world sprite can naturally leave the view at the edge of the camera.
* Idle and travel weapons have individual source sprites. Different shield widths and render passes reflect the wearer's facing. The animation is a sprite rig. Combat retains the original attack poses and uses variants of the native weapon layers. June's oak shield and tempered sword use their inventory art.
* field.h handles the heading-up compass and the full-screen inspection views. The case and rose turn under a stationary index. The face letters move with the rim and remain upright. The pendulum moves in the clock view. The assets and font licences are in ART261.txt, Tiles26.txt and the Windows pack.
* Hugh triggers the stereo gate mechanism once at quest step 825. Crossing the gate uses a metal footstep. The 4.4 second mix combines latch, chain-like lock recordings, low timber, metal impacts and short stereo reflections. See pipeline/gate.py.
* Source links and processing are recorded in pipeline/materials261.py, bindery.py, carts261.py, maps.py and keep.py. The separate optional source bake requires the extracted LPC raw and ref folders described in earlier research. Run materials261.py with a scratch directory and the ref folder. Pass that scratch directory to bindery.py. Run carts261.py with the folder holding raw and ref, then keep.py. Run gate.py with the ref folder. These authoring steps are unnecessary to build from the bundled release.

## Verification

Use a clean checkout in bells. Run `python3 tools/restore.py`, `bash test.sh`, `bash build.sh`, `python3 tools/check_release.py` and `python3 tools/verify_bells.py`. Old unmodified 2.6 assets can be upgraded in place. Back up local edits first. The restore script preserves locally changed assets.

The route harness walked through the forge, bought an upgrade, inspected the anvil, left and completed the chapter. Branch tests covered combat, the peaceful route, the vigil and side quests. The flood-fill checks reached 61 interaction points and 46 directed passages on 24 maps. market_test.c exercised purchases and cancellations, the ten object views, blocked save recovery, compass heading and a four-direction pixel test behind a column.

Run `bash video.sh game ./run record` and `python3 tools/publish_capture.py` to record and split the gameplay movie. The smaller Road-to-Mondu.mp4 is a separate lower-bitrate export. For screenshots, run the tests and ./frames, then bash tools/screens.sh. The 68-second opening is unchanged. The standalone offline launcher comes from tools/page.py. The smaller repository launcher comes from tools/repository_page.py.

The unsigned Windows x64 game was cross-compiled. The engine tests and recording ran on Linux. Chromium verified the EXE, ZIP, both MP4 downloads, playback, gallery navigation and mobile page width. Native Windows play and exhaustive graphical coverage remain unverified.
