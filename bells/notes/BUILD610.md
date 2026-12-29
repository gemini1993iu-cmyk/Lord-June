# The last lamp · Build 6.1.0

[Download the launcher](../Download-Lord-June.html?raw=true) · [Controls](../README.md#controls) · [Artwork sources](Undertow.tsv) · [Previous release](BUILD600.md)

## A face on the quay

Choose **Begin the tale** for Perrin’s visit. Ask him what happened to the body or how he recognised June. Both answers show the man at the quay. Perrin hands over Veyran’s writ before he leaves. The night porter at the Brass Hart has another account of that night.

![Perrin remembers the quay](../tools/art/quay610.webp)

## The west bench

Look to the left of the red carpet in the King’s Hall. The roll tied with red ribbon rests under the doll. Press **E** to inspect it. Press **Esc** to leave it untouched or **E** again to break the seal. Read the last line before asking June what he sees.

| On the bench | In June’s hands |
| --- | --- |
| ![Doll and scroll](../tools/art/heir610.webp) | ![Talven’s petition](../tools/art/petition610.webp) |

Use **J** to find the petition in the Book of Souls. You can read it again for June’s response. Opening it again never pays twice.

## At the water

The living keep the lamps on their own bank. The dead cross alone. A voice that calls from the woods may know your name. Listen to how long it waits between knocks.

Ansel’s note, the bottle in the sluice and the letter under the hide lead back to the night June was pulled out. The oath in the Hollow Choir decides what happens to the watch. At Morada, the second figure only comes through if you open the door.

![June and his father at the last lamp](../tools/art/ford610.webp)

## Under the hill

Press **J** on a cave floor, then **C**. Use the arrows or choose one of the four small portraits. Each entry tracks the surviving creatures on this floor. **C** returns to the chart. **J** closes the book.

![The toll reaper in June’s field journal](../tools/art/bestiary610.webp)

| Depth | Roaming creatures |
| --- | --- |
| I | Tallow rat, glass sting, hide eater, marl husk |
| II | Glass sting, well tongue, weir eel, marl husk |
| III | Well tongue, weir eel, hide eater, hush |
| IV | Marl husk, hide eater, night flenser, cinder lung |
| V | Night flenser, hush, toll reaper, hide eater |
| VI | Toll reaper, night flenser, cinder lung, hush |

The patrols have their own sprites and attacks. Guardian escorts retain their original animations. A hush can cry through a held shield. A timed parry still works.

## Art and source

The 147 added images come from [The Battle for Wesnoth](https://github.com/wesnoth/wesnoth/tree/00f01278c5c60cae560cfe9bf857c5c0b330d42f) at the July 2017 revision linked here. They include 102 creature frames, 11 portraits, 32 objects and fire frames, and two landscapes. The archive contains the original files with short internal names plus the contributors, license and source paths. [Undertow.tsv](Undertow.tsv) records the SHA-256 of each original. The packer carries those notices into the game. No AI-generated images were added.

The twin, the boy in the glass and the man on the quay use June’s existing portrait. The doll, rolled parchment, writing surface, room and music also come from the existing game. The new shots use the game renderer. All five images on this page are captures from the native game harness.

## Building from the repository

This update is based on commit `5aee5abc47996b06a67411128abd9310df754236`. Run these commands from the bells directory.

1. `python3 tools/assemble570.py --latest` reconstructs the exact 6.1.0 Windows executable from the saved launcher and the 5.6.0 release parts. For 6.0.0 use `--600` with the archived launcher.
2. `python3 tools/restore.py` restores the shared assets. Run `bash build.sh` with Zig 0.14.1 on PATH for a fresh Windows x64 build. Keep both art archives in pipeline.
3. `NO_STILLS=1 bash test.sh` runs the native suite. The new undertow_test checks the two replies, the writ, leaving the seal untouched, opening it, recall, the evidence screens and the bestiary.
4. Run `WEBP_STILLS=1 ./ward_test` and `WEBP_STILLS=1 ./undertow_test`. Compile `gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames`, then run `WEBP_STILLS=1 ./out/score_frames`.
5. Run `python3 tools/music_page.py --stage --package` to build the launcher, ZIP and offline Music Room. Run `python3 tools/test_automix.py --stage` with Chromium and Playwright available.

The original 6.1.0 executable is 94,039,552 bytes. Its SHA-256 is `f65b1310075ce667a7908bd5f92606ed39a2bed2f074246f29cc84090a1843da`. Adding your own music changes the checksum. The save format is unchanged.
