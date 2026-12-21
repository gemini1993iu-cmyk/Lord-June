# The lower passages · Build 5.2.0

[Launcher](../Download-Lord-June.html) · [Gameplay and audio](../release/Underkeep.mp4) · [Windows manifest](../release/manifest.json) · [Previous build](BUILD512.md)

The latest release includes both chapters. The launcher verifies an unsigned Windows x64 executable of 78,741,504 bytes. Its SHA-256 is `bb1bc04304001502cb674a035d1e22fabe9e87bcd765f23404f5107fbcb3d4a0`. Choose Chapter II from the title or descend from Mondu. Back up your existing campaign in a manual slot first. The shortcut replaces Continue after confirmation.

![The Violet Pit](../tools/art/sentinel520.webp)

## Player changes

The old steps now lead into a network of lower passages. Each floor has a new approach, branching paths and two coffers with supplies and scraps of writing. Crossing between floors repopulates the patrols. A saved kill stays cleared on a reload of the same visit. Guardians return on a later visit and can be challenged again with E. The six original words, caches, door states and first-clear XP are preserved.

Movement and attacks work directly on the route. During a guardian fight, hold V to slow the action to one fifth speed. Press C to cycle targets or click a creature. Space swings, B shoots, F guards or parries, Shift evades, E rings the bell, Q drinks and holding R withdraws. No combat prompt chooses a defence for the player.

| Floor | Guardian | Level | Enemies on approach | Reachable samples in 5.1.2 | Reachable samples in 5.2.0 |
|---|---|---:|---:|---:|---:|
| Chalk Throat | Pallid bat | 2 | 12 | 32,402 | 108,438 |
| Silk Weir | Spindle widow | 4 | 13 | 32,992 | 123,338 |
| Blind River | Sump worm | 6 | 14 | 32,036 | 122,096 |
| Root Chapel | Thorn maw | 8 | 15 | 40,303 | 125,015 |
| Violet Pit | Slate sentinel | 10 | 16 | 39,106 | 127,182 |
| Horn Gate | Blind drake | 12 | 17 | 47,562 | 132,747 |
| Total | | | 87 | 224,401 | 738,816 |

The flood test samples a three-pixel grid using June's actual collision footprint. It measures 3.29 times the reachable floor area across the campaign. Travel time depends on the route. The counts exclude the guardian fights and reinforcements.

## Design research

* [Clint Bellanger on isometric math](https://clintbellanger.net/articles/isometric_math/) describes half-tile offsets along two diagonal axes. The rooms use authored diamond tiles, interleaved rows and a continuous floor. Camera motion follows the midpoint between June and the guardian. The projection keeps input screen-relative and sorts figures by ground contact. The scene remains a 2D composition with an oblique view.
* [Xandering the Dungeon](https://thealexandrian.net/wordpress/13085/roleplaying-games/jaquaying-the-dungeon) and [The Level Design Book on encounters](https://book.leveldesignbook.com/process/combat/encounter) informed the bypasses, return loops, visible patrols and the choice to press on or explore a secondary passage. The old investigation sites remain accessible.
* [Enemy design](https://book.leveldesignbook.com/process/combat/enemy) distinguishes pursuit, melee, ranged pressure and support roles. [Cover](https://book.leveldesignbook.com/process/combat/cover) explains why hard cover changes movement. The cantor channels a recovery effect. The archer keeps its distance. Cover interrupts sightlines and intercepts projectiles. A locked guardian attack can catch members of its own pack. A committed swing exposes a flank.
* [Riot on combat clarity](https://www.leagueoflegends.com/en-us/news/dev/clarity-in-league/) informed the separation between silhouette, anticipation and impact. Creatures use separate art from the guardian. Ground effects and attack poses show intent. June and the guardian have labelled health displays. Focus and target selection expose the smaller health bars without filling the scene with text.

## Art provenance

The new sprites and environments use [Flare Game assets at 962c99a](https://github.com/flareteam/flare-game/tree/962c99a5bb213235b8abf00068e8f199ca1d6592), by Clint Bellanger, Justin Jacobs and the [credited Flare artists](../pipeline/underkeep/FLARE-CREDITS.txt). The source art and these adaptations are available under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). See the [licence](../pipeline/underkeep/FLARE-LICENSE.txt) and [pinned download paths](../pipeline/underkeep/source.py). The build samples, scales, recolours, outlines, projects, lights and composites the art. Animation pivots and directional rows come from the upstream frame definitions. The pike thief, chitin hound, husk, oathbreaker, bone archer, cantor, slate sentinel and blind drake use goblin, antlion, zombie, skeleton, skeleton archer, skeleton mage, minotaur and air wyvern art respectively.

The other four guardians use the existing [Lorkarada source sheets and credits](BUILD5.md#media-provenance). Native art rows are registered against fixed source pivots to stop the feet and wings jumping as the silhouette changes. Earlier art and music credits remain in [Build 5](BUILD5.md) and [Build 4.1](BUILD410.md#art). The combat type uses the campaign fonts. No generated world images were added.

## Development notes

* [Route graph](../pipeline/underkeep/routes.py) and [world pipeline](../pipeline/descent.py) write the maps, collision, occlusion and [site coordinates](../deep_plan.h). [Patrol logic](../patrol.h) uses the same footprint and tests visibility before sighting and attacks. [Drawing](../hunt_art.h) uses the authored animation pivots and distance-based travel clips.
* [Trial logic](../trial.h), [retinues](../brood.h) and [battle rendering](../battle_art.h) own guardian behaviour. Draw and hit tests share the cover check. Ranged allies use a locked shot, so June can leave the line of fire. C targets cycle through automatic selection, guardian and surviving allies. The camera remains orthographic. V scales the simulation clock. It leaves menu input at full speed.
* The [save format](../save.h) is now 552 bytes, version 5200. The old 544-byte prefix is unchanged. Two 32-bit masks record current visit kills and permanent oilcloth finds. Version 5000 and 5120 records initialise both fields on import. Earlier builds cannot open a 5200 record. A previous save may already be beyond the new entry area. Return to the landing to explore it.
* Keep the guard's oath, the unanswered voice and the unopened door intact. The scraps tell a second story about the people who supplied the mine. Finding them does not gate the main story.

## Reproduction

From the bells directory use the following commands. The restoration step verifies the checked-in release and reconstructs the assets without requiring a fresh art download.

```sh
python3 tools/restore.py
NO_STILLS=1 bash test.sh
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
WEBP_STILLS=1 bash video.sh underkeep ./deep_test preview
```

To regenerate the new art, run the following after restoring the old media and before testing. Python needs Pillow, NumPy and SciPy. The archive of pre-existing cave art is in pipeline/deep. The Flare download is pinned to its source revision.

```sh
python3 pipeline/underkeep/source.py
python3 pipeline/underkeep/actors.py
python3 pipeline/underkeep/native.py
python3 pipeline/underkeep/courts.py
python3 pipeline/descent.py
```

The preview uses scripted inputs and jumps between locations for the short edit. It shows route encounters and all six rooms, including a complete drake fight. The preview mix has 2 dB of additional headroom before AAC encoding. The measured peak was −2.6 dBFS.

[Regression tests](../deep_test.c) cover the 36 original sites, 87 patrol starts, 12 coffers, physical boundaries, clearing and revisiting a floor, save migration, mouse selection, focus timing, interrupted healing, cover, rematches, damage and loot. The chart, inventory and title were also checked in Wine. The Windows test environment lacked a default audio device. Audio was checked through the recorded game mixer. A native Windows playthrough, every movement and gear combination, and human difficulty calibration remain unverified.
