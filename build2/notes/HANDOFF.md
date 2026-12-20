# Handoff for the next developer

Work inside **build2/**. The repository root contains the separate first release. All paths below start in build2. See [the controls and installation guide](../README.md), [QA](QA.md) and [sources](RESEARCH.md).

## Start here

1. From a clean checkout run `python3 tools/restore.py`. The EXE and every one of the 202 runtime files can be recovered locally. Existing individual assets are preserved. The restored EXE in out/ is replaced by the release version on each explicit restore.
2. Use `bash test.sh frames` to build the Linux harnesses and write inspection frames. Use `bash build.sh` to create the Windows program. The runtime needs no Python, resource folders, network or secondary libraries. Its image and audio decoders are compiled into the binary from the repository's raw/ folder.
3. Edit the C headers with main.c open. They form one translation unit. Use a separate clone for experiments with raw assets. Release art and audio are already baked, while lighting, mesh posing, depth testing, faces, dialogue and camera movement happen at runtime.
4. To publish a deliberately selected new EXE, update the version, file names and page metadata together. Run `python3 tools/release.py` after building and before `python3 tools/page.py --offline`. The former replaces the release parts. Review obsolete parts if a new build is smaller. Recompute checksums and run the page and route tests. Keep the working release until its replacement passes.

## Story rules

The invasion is ancient history. Hagaraga wanted all of Melior. Omnia answered a mother's prayer, fought for nine days, then saw the cost of the war. Two thirds of the world lay ruined. The Force of Amina bound Hagaraga and his entire host in Hell. The seal is intact. Seven people escaped over a bridge while a ferryman held the ford. Their village is Mondu. The bell, the silver coin, Sabine's verse, the charter and the custom of an eighth loaf carry the same story into play.

The modern danger is a mystery. The stranger on the road is human. Avoid deciding that the seal broke merely to add combat. June can use the bell as evidence, give up a cordial or win a duel. The King, road encounter, witnesses and Kirodu all have conditional branches. Kirodu realizes even the predators shun the village. Mara's testimony can change the last line at the cave. Entering the cave interior belongs to a later chapter.

## Map and quest connections

| Zone | Purpose and exit |
|---|---|
| 4 | June’s quarters. Perrin calls after a short delay. A note is beside the writing desk. Walk south. |
| 5 | Gallery. Six north doors lead west to east to zones 4, 6, 0, 7, 8 and 9. The stair south of the central carpet leads to Aster. |
| 6 | Master Orin is missing a charter leaf. Search the pie in the kitchen, then return it. The decree is on the desk. |
| 0 | The King gives the writ. Sir Alden teaches distance and timing before June can pass the east gate. |
| 7 | Sister Linnet demonstrates four notes. Answer with Up, Left, Right, Down. The written tune on the altar is a clue. |
| 8 | Bess sends bread to the brothers on watch. Check the ledger and the paper beneath the pie. |
| 9 | Hobb has a wheel pin for the market wagon and a miniature sword beneath his tools. |
| 10 | Cross Aster west to east. Sabine knows two verses. Edrin waits by the damaged cart. Rafe reports a frightened horse. |
| 11 | Captain Brann checks the writ. Hugh asks for a return word. The road opens when both checks are done. |
| 1 | Omnia’s spring, the lost bell by a cart and the toll encounter. Retreat is possible. |
| 2 | Mondu. Ask Mara and Oswin, study the straw, visit the well and question Chief Kirodu. The eastern track leads to the cave. |
| 3 | Walk north, inspect the cave and confirm to end Chapter I. Escape on the closing screen resumes exploration. |

## Code map

- **main.c** holds state, input, audio, main dialogue, combat, collision, HUD and journal. The Windows shell is **win.h**. Binary save version 226 is independent of product version 2.3.0. If changing Save fields, add a migration or change the save file and checks in **save.h**. Files are replaced by a temporary write and rename.
- **overture.h** holds captions, time, cue and sound IDs. Page zero is the menu and pages 1–28 tell the story. **saga.h** drives the cameras, actors, full 3D sets, battle inserts, flood, blood particles and grading. Legacy Cut framing fields are unused by these new cameras. Update the shot loop in **frames.c** if the count changes.
- **puppet.h** is a CPU renderer. It decodes cast.bin, skinned vertices, 87 material textures, joint pivots and blend weights. NPC meshes are shared between the walk cycle and close-ups. IDs 0–8 and 16–26 are the 20 speaking humans including June. IDs 27–29 are Omnia, Hagaraga and the host. IDs 9–15 are interaction indices. IDs above 29 also address set pieces in the renderer. Keep the material index order in **pipeline/models/tx** stable or update material-specific rendering.
- **speech.h** lays out the opposing busts and text. **tales.h** is the extra dialogue. **quests.h** applies choices. **doors.h** connects the castle, city and gate and handles the playable ocarina. The main route and original dialogue remain in main.c. Keep dialogue in printable ASCII for the raster font.
- **pack.py** writes a 24-byte name, little-endian 32-bit length, payload and four-byte alignment per asset, then a zero header. Only use simple filenames shorter than 24 bytes. **embedded.s** puts that file in the executable. The build includes the pack hash in the generated assembly to invalidate stale Zig cache entries.
- **pipeline/** preserves the asset preparation scripts for future edits. The original multi-gigabyte third-party authoring caches and unused experiments are excluded. These scripts require their source packs and are separate from the tested path to rebuild the playable game. Look up the original suppliers in RESEARCH.md and MEDIA.txt.
- **tools/page.in.html**, **tools/art/** and **tools/page.py** produce the HTML. The connected version fetches from the public main branch. Keep filenames stable or publish immutable versions in new directories before updating the page. The offline version embeds the same binary and videos. Its 77 MiB of generated duplicate data can be recovered without a connection.

## Remaining art and testing work

The two facing, stepped-shade portraits are real projected 3D meshes. They differ from the hand-authored pixel reference in silhouette, garment detail and facial rendering. The top-down game mixes these with flat LPC environments. The prologue uses stylized models with procedural poses and captions. There is no spoken narration or motion capture. Some hair, shoulder and weapon intersections may remain at oblique angles. The castle has free backtracking between linked rooms, with story locks at the gate. No fully continuous exterior world is implemented.

For the next art pass, inspect **proof.c** and the mid-strike frames at different times, especially around Omnia's staff. Check clipping when tuning hair materials. Playtest in Windows with physical audio and display hardware, check lower-end CPU frame pacing and ask a new player to find each quest unprompted. Keep the no-credit-roll presentation. Preserve the external licence records.
