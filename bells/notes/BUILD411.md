# Build 4.1.1 · Names in stone

Based on 5966f3a. [Chapter guide and LPC art provenance](BUILD410.md) · [Windows manifest](../release/manifest.json) · [New preview](../release/Inscriptions.mp4)

Use E beside a gold diamond. Aster's spring honours Iven and Dame Nerys. The two gauges in the Drowned Sluice remember Senna and Olan. The four knights of the Hollow Choir are Cael, Anwen, Ruan and Esme. The Tongue Eater is a warning to the Crown's collectors. All nine have individual inscriptions in monuments.h. They leave the 48 keepsakes, rewards and save layout intact. The journal names contacts and June's relationship with them. The HUD identifies June separately from the highwayman. Cordials include both healing bonuses.

The book keeps its place within a room. Click clues, page arrows, dialogue choices, music keys or trial answers. Right-click backs out of inspections. The binding table tracks physical keys separately and clears on focus loss. The choice of law still requires confirmation. Use F7 or Options to adjust ambience independently. The choir changes with the law.

## Handoff

From bells run `python3 tools/restore.py` using the current manifest. The 4.1.0 recovery path updates only byte-identical prior assets. Save version 4100 remains unchanged. Use `python3 pipeline/keep.py` then `python3 pipeline/hollows.py` to regenerate rooms, depth masks, tokens and stones from the committed sheets. Corrections include the spinning wheel layers, copper still, office shelves, sluice banks, tree hollow, beds, choir gateway and the join at the market. The title print and world depth image have separate handles.

The 13 beds and seven accents use Mixkit [free sound effects](https://mixkit.co/free-sound-effects/) under the [Mixkit Sound Effects Free License](https://mixkit.co/license/). Source IDs are 360, 364, 492, 587, 657, 664, 870, 1172, 1177, 1213, 1224, 1329, 1729, 1736, 1789, 2014, 2298, 2483, 2500, 2584, 2628, 2629, 2630 and 2658. To rebuild run `python3 pipeline/sound411.py out/mix-cache` with FFmpeg, requests, NumPy and SciPy. The script records source URLs, edits, levels and loop joins. It caches source recordings outside release files. soundscape.h assigns each of 34 locations a bed, gain and optional distant cue. The game mixes water separately and reduces ambience under dialogue and playable music.

## Verification

Run `WEBP_STILLS=1 bash test.sh` with ImageMagick or set NO_STILLS=1. The tests cover the chapter, gates, combat, shops, pause, records, animals, equipment and older saves. CHECK_ATLAS guards source bounds. secrets_test.c walks the interaction map for 48 keepsakes, six thresholds and nine inscriptions. It checks the 34 beds, sample joins, held aliases, music input, mouse choices and oath confirmation. For a fresh tour run `WEBP_STILLS=1 bash video.sh watch ./secrets_test watch`. The tour stages June near each entrance. Its 24 kHz stereo PCM peaked at 26082 of 32768. The other two videos are archival.

Run `bash build.sh` with Zig, then `python3 tools/check_release.py` and `python3 tools/verify_bells.py`. Only run tools/release.py when intentionally replacing the manifest. Generate the launcher with tools/repository_page.py and the direct site with tools/download_page.py. The unsigned x64 executable was smoke-tested via Wine in a separate profile. Native Windows hardware and individual speakers were not tested.
