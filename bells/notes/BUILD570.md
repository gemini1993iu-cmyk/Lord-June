# The Soul Tithe · Build 5.7.0

This revision is based on [the 5.6.0 source and release data](https://github.com/gemini1993iu-cmyk/Lord-June/tree/0138367790d243bb0e90d55e47750217af10dda1). The historical directory name and save filenames remain unchanged so updates can find existing data.

## Playing

[Download page and screenshots](../Download-Lord-June.html) · [Guide](../README.md)

Choose **Begin the tale** to hear the new summons. June rents a bed in an attic above a public house. The scene uses the inn’s plasterwork and floorboards, a single cot, a washstand, a chest, the wage slip, a traveller’s bag and a writing table. Warm candlelight meets cold light from the window. The access checks, objects, collision and depth layers are independent of the artwork.

The Crown has been taking a share of its subjects’ souls. An obligation imposed on the dead connects the porter, the missing herd and the crossing at Mondu. Discovered testimony goes into the Book of Souls. There are no empty slots, completion totals or numbered warrants in the player interface. The dead speak through the chapel organ. The old road evidence is now a bloodied byre key. The combat command is Soul of Amina.

## Access and continuity

* The first night is paid out of three days’ wages. After that each public house quotes for two rooms at its street entrance. A confirmed choice deducts the price and issues one key. Declining, backing out, or being short of money leaves June outside. The key is surrendered only after exiting to the street. Reception, the hidden room and save restoration check the same entitlement.
* Perrin’s letter can be shown to Vasren. He grants access to the lower court. Veyran’s first accepted warrant admits June to the kitchen and Crown stair. He grants access to the forge, chapel, gallery, infirmary, archives and hall as work is signed off. The job record keeps these permissions when June returns to the street.
* The save record is 608 bytes, version 5700. The original 604 bytes are unchanged in layout. A key and an admission flag follow. An old 5.5 or 5.6 save inside an inn carries over the occupied room or its cheaper room when saved in reception. Older saves without proof of payment resume outside. Previously authorised warrant holders retain their access. A restricted position without the required authority relocates to the lower court or the public street. Existing discovery flags, relationships and ford decisions carry over. Keep a separate backup before using an older executable again.
* The scene behind the speakers comes from the same rendered frame as the interaction. No stand-in locations, camera jumps or cached actors are needed. The portraits and conversational framing are retained.

<details>
<summary>Story and implementation spoilers for the next developer</summary>

The hidden testimony lives in <code>whispers.h</code>. The trial outcomes and the discovery-only journal are in <code>secrets.h</code>. The new family route uses a moth in the attic hide, a watchman’s signal at the east gate, a child in the sluice and the white thread. Those memories now suffice for the return to the rented attic. June must regain the key first. June can reach this scene without collecting unrelated items. An impatient knock resets the sequence. The organ prayer is encoded on the bed frame. Binding the spirits, severing the threads and sharing the watch lead to different accounts at the ford and in subsequent conversations.

The doorway and restoration rules live in <code>doors.h</code>, <code>counter.h</code>, <code>court.h</code>, <code>main.c</code> and <code>save.h</code>. Keep the admission check in front of scene changes and release keys before the transition saves. The account at the inn is independent of the castle writ.

</details>

## Build and verification

From the repository’s game directory run the following commands as needed.

* <code>python3 tools/assemble570.py</code> reconstructs the exact verified executable in <code>out/</code> from the launcher and the shared release parts, without a network connection.
* <code>bash build.sh</code> builds from source using Zig and Python. <code>tools/restore.py</code> verifies and restores the unchanged base pack. <code>pack.py</code> applies the assets in <code>soul/</code> when packing. The base manifest intentionally describes the shared 5.6.0 data.
* <code>NO_STILLS=1 bash test.sh</code> runs the native regression suite with source rectangle checks. The added <code>access_test.c</code> covers mouse choices, payment, wrong keys, checkout, admission, permission boundaries, migration, journal navigation, the family route, text fitting and background samples in 13 environments.
* To regenerate room art, run <code>python3 tools/restore.py</code>, <code>python3 pack.py</code> and <code>bash attic.sh</code> with the original LPC sheets and ImageMagick available. Prebuilt map layers are included.
* To regenerate the HTML after compilation, run <code>env -u NO_STILLS WEBP_STILLS=1 ./access_test</code> and <code>python3 tools/launcher570.py</code>. The launcher embeds the previews and changed executable bytes. It checks each shared part, the complete base and the final executable before saving. Original assets referenced by the base commit stay pinned to that commit.

The unsigned Windows x64 build is 87,924,224 bytes. SHA-256 is <code>da7372614f526151b4685bb9818fac232e0fee1e7de4cf7f555012833afaf6fc</code>.

## Asset sources

The room uses Liberated Pixel Cup interior, tavern, furniture and clutter sheets from the project’s [source directory](../pipeline/sheets), including work by Lanea Zimmerman, Eliza Wyatt, Hyptosis and bluecarrot16. See [the project art ledger](Art28.txt), [furniture](Furniture-sources.txt) and [decorations](Decoration-sources.txt) for source details. The adapted room artwork is available under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).

The organ uses [Fs4 and A4 from nbrosowsky’s tonejs-instruments](https://github.com/nbrosowsky/tonejs-instruments/tree/master/samples/organ) under [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). The notes were transposed, trimmed, filtered, faded and converted to 24 kHz mono Ogg Vorbis. Source and licence details are also embedded in the audio files.
