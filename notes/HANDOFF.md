# Chapter I handoff

## Current baseline

This is Build 1 of **The Legend of Lord June**, a keyboard-driven Windows action RPG. Keep the original executable and previews in `release/` as reference material. Create a working branch for changes. The root scripts add a reproducible build path and diagnostics around the original game source. No later game implementation is included.

The opening has five illustrated pop-up spreads. Hagaraga invades Melior to take the mortal realm. Its people pray to Omnia. Her war against Hagaraga and his forces ruins two thirds of the world. She uses the Force of Amina to seal the demon and his whole host in Hell. That seal is a continuity constraint for future encounters.

## Playthrough and choices

1. **The King's Hall.** Sir Alden announces the summons. Approach the king to the north. Three responses at dialogue 102 set `g.mission`. Pledging the sword adds a heart, asking who brought word opens a lead about Mara, and requesting provisions gives a red cordial. The guards have optional advice. Leave through the south gate after accepting the charge.
2. **The King's Way.** Follow the road east. The northern detour leads to sunwort and Omnia's shrine. A first prayer adds a heart and heals June. Cut the thorns at the bridge with Space. Evade or strike the three shades on the far side. The path south of the road beyond the bridge leads to Clover's bell. Continue east to Mondu.
3. **Mondu.** Speak with Mara by the pen. Returning the bell and asking about the voice reveal testimony. The hoofprints in the pen provide another clue. Dame Elsin brews sunwort into cordial. The well and signs provide additional interactions.
4. **Chief Kirodu.** Find the nervous chief beneath the blue banners. The village blamed wild beasts for the disappearances until even the wolves began avoiding Mondu. At dialogue 603, choose a line of inquiry, encourage the chief, or ask for time to investigate. Postponing leaves the conversation open for a later visit.
5. **The Cave of Lorkarada.** Kirodu identifies the cave as the place to start. The ending card offers a return to Mondu or the book. The cave interior lies beyond the playable chapter.

| `g.outcome` | Trigger | Closing detail |
| --- | --- | --- |
| 1 | Ask what he saw without evidence | A bell rings in the dark |
| 2 | Encourage Kirodu to rally the villagers | His people shelter in the hall |
| 3 | Present evidence | A voice whispers June's name |

For the evidence response, testimony takes precedence over the bell, and the bell over tracks. Flags include `g.witness`, `g.bell` (0 absent, 1 carried, 2 returned), `g.tracks`, `g.shrine`, `g.herb`, `g.thanks`, `g.cut` and `g.fallen`. The last is a bit field. See `lines()` for wording and `next()` for side effects and transitions.

## Where to change things

| File | Responsibility |
| --- | --- |
| [main.c](../main.c) | 960 × 540 framebuffer, Win32 window, GDI display, input, audio mixing, scene state, saves, collisions, combat, dialogue and UI |
| [book.h](../book.h) | Intro text, page turns, software rendering and placement of the 3D scenes |
| [codec.c](../codec.c) | PNG and Vorbis decoders compiled once from the included stb headers |
| [art.py](../art.py) | Map painting, matching collision masks, cave ending image |
| [objects.py](../objects.py) and [bookart.py](../bookart.py) | Sprite sheets, icons, seal, book cover, paper and desk |
| [prepare.py](../prepare.py) | GLB conversion, Omnia geometry, glyph atlases, width tables and font licenses |
| [music.py](../music.py) | Music patterns, synthesized cues, field recordings, gain and fades |
| [pack.py](../pack.py), [embedded.s](../embedded.s), [june.rc](../june.rc) | Asset packing, embedding and Windows resources |
| [run.c](../run.c), [verify.c](../verify.c), [audit.c](../audit.c) | Native playthrough, reachable interactions, panel sizing and diagnostic output |

The game switches among `BOOK`, `GAME` and `ENDING`. The three map indices are hall (0), road (1) and Mondu (2). Map images are `keep.png`, `way.png` and `town.png`. A matching file with an extra `m` before the extension carries each collision mask. Inspect `solid()`, `nearest()` and the object table when moving an NPC or rerouting a path. Review both transitions and occlusion on screen after any map change.

Windows writes the C `Save` structure directly, version 107. The loader checks version, location and several value ranges. A layout change needs a migration or a version change. The Linux harness bypasses disk saves. It exercises game logic in the same translation unit by including `main.c`.

The mixer decodes mono 24 kHz Vorbis into memory and feeds Windows waveOut. Look at the `files` table and the loop volumes in `update()` before renaming audio. Dialogue lowers the score. River ambience depends on distance from the bridge.

## Next build

These are the owner's requested changes for the next developer. They remain open in this archive.

- Replace the pop-up treatment. Give the prologue more story beats with shorter holds. Show Hagaraga, Omnia, the invasion, the prayers, both armies fighting, the human cost, the devastated world and the sealing. Give the shots foreground, middle distance and a readable background. Keep the language simple, with a medieval cadence.
- Prototype one real rigged character before producing the cast. Test an animated, pixel-rendered 3D close-up against the walking sprite. Use grounded proportions, natural movement, expressive faces and two speakers flanking the dialogue. Avoid flat portrait cutouts and anime styling. Kirodu is stout and nervous.
- Enlarge the route. Start in June's quarters, deliver the summons, allow free exploration of castle rooms, introduce side quests, secrets and additional NPCs, then cross the capital, speak to the gate guards and walk through the forest to Mondu. Give every prop a purpose. Keep the investigation and the cave lead as the chapter boundary.
- Teach movement and sword use safely before danger. Review sword grip, facing, wind-up, contact, recovery and hit timing frame by frame. The host is sealed. Choose a threat consistent with the lore or let the mystery carry this stretch.
- Research downloadable assets with documented rights. Favor a cohesive medieval palette, readable period lettering, layered forest lighting and distinctive architecture. Check the farm and cave approaches for seams and incorrect overlap. Inspect actual captures at game resolution.
- Aim for an original, melodic adventure score with memorable location themes, responsive musical cues, environmental space and restrained foley. The owner cited Ocarina of Time for musical direction. Keep the project's melodies, recordings and models independent.
- Deliver a Windows executable and gameplay previews with a simple HTML download page. Test the links, new game, save/resume, branching dialogue and chapter completion on Windows.

A useful first review would show June receiving the summons, walking into a second room, conversing in close-up and practicing a sword strike. Compare that slice with the requested visual direction before expanding the map.
