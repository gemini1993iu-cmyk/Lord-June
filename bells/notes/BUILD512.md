# Build 5.1.2 · The guardians of Lorkarada

[Windows launcher](../Download-Lord-June.html) · [Gameplay with sound](../release/Vigil.mp4) · [Chapter II maps and media credits](BUILD5.md) · [Release manifest](../release/manifest.json)

The download is an unsigned Windows x64 executable, 68,623,872 bytes. Its SHA-256 is `961b460a1ede4cec69633e88495b61cf4ea07599321062da1c52464e7aa10ca8`. The GitHub launcher joins seven files and checks that hash. After download the game runs offline.

## Playing the descent

Choose Chapter II to begin at the Chalk Throat with a basic kit. This replaces Continue after confirmation. Keep the old campaign in a manual slot first. Alternatively, take your own equipment through the cave above Mondu. Use J for the chart. Listen at the well and look at the cattle. You will need both a carving and a piece of evidence to read the way down.

The guardian attacks on your first approach. Move with WASD or the arrows. The ground marks show where a blow will land. Look at the **end of the bar** for its timing. F parries a light blow. The word **Dodge** warns of a heavy one. Use Shift and a direction or tap Shift alone to step sideways. A shield can catch an ordinary strike while F is held, then needs time to recover.

* Press Space in reach. A third cut in quick succession hits harder during an opening. Try to catch a minion in the same swing. B fires at the nearest target with an equipped bow. Enraged guardians in the last three lairs deflect arrows until they leave an opening.
* A timed guardian parry charges two diamonds. A timed evade or a minion parry charges one. At three, E rings the bell. It interrupts the guardian and strikes the pack. Save it for a crowded floor.
* Q drinks a cordial. I opens inventory and pauses the fight. Hold R for just over 0.9 seconds to return to the landing. Retreat or defeat resets the guardian and costs you the unclaimed bounty. June keeps his notes.
* Press E over the sack after victory. Leaving the floor collects it too. Return to a cleared floor and the guardian and its brood will be back. The chart reads **Returned**. E by the den starts a rematch. You can cross that floor in peace if you prefer.

![The drake marks three lanes of fire](../tools/art/vigil.webp)

## Encounter and reward table

| Floor | Guardian | Level | HP | Minions per wave | Minion level | Equipment |
|---|---|---:|---:|---|---:|---|
| Chalk Throat | Pallid bat | 2 | 26 | 1 fledgling | 1 | Ember ruby |
| Silk Weir | Spindle widow | 4 | 38 | 1 spiderling | 3 | Sun buckler |
| Blind River | Sump worm | 6 | 54 | 2 leeches | 5 | Ash longbow |
| Root Chapel | Thorn maw | 8 | 70 | 2 briar buds | 7 | Jade leaf |
| Violet Pit | Slate sentinel | 10 | 91 | 3 stone shards | 9 | Sun plate |
| Horn Gate | Blind drake | 12 | 120 | 3 wyrmlings | 11 | Militia glaive |

The guardian changes tactics at half health. The last three lairs replenish the pack at that point. At 30 HP the drake enters a third phase with fresh wyrmlings. Minion HP rises from 3 to 8. Slain minions add two gold each, capped at twelve for a victory. The guardian adds four to nine gold by depth and a cordial up to the carry limit of three. Owned gear pays its shop value instead. The first clear awards 50 XP. The six first clears, clues, caches and readings still total 720 XP. Rematches pay loot and preserve solved doors. Respawn is triggered by a floor visit, with no real-time timer.

## Implementation handoff

* [The expedition](../descent.h) owns persistent progress and the transition at each den. The chart distinguishes outstanding loot, a cleared lair and a returned pack. [Brood and loot](../brood.h) owns levels, pack sizes and reward settlement. [Combat](../trial.h) owns attack sequences, movement, timing, damage and phase changes. Use the same distance function for ground marks and damage when adding attacks. The fight uses local coordinates so the expedition save position stays on legal ground.
* [Arena drawing](../battle_art.h) projects the fight onto the floor. Depth sorting, contact shadows, hit pauses, floating damage, stance and movement effects share a frame with the two named health bars. [Lighting and sound](../cavern.h) reads the wall mask to stop lantern light at obstacles. Each cave has a first echo, its own mix and different reflections. River level changes as June approaches the water.
* [Save handling](../save.h) retains the 544-byte record with disk version 5120. The old slain mask records first victories. Two spare bytes now keep the pending sack and bounty. New saves persist an uncollected reward. Loading 5000 converts a wounded guardian's health proportionally, rounding up. Combat timing, minion state and bell charge are transient. Keep an older copy if you may return to 5.0.0.
* [Art pipeline](../pipeline/vigil.py) samples, projects, recolours and layers existing source sheets from the retained Lorkarada archive. Consult the [individual artists, licences and source links](BUILD5.md#media-provenance) and [LPC provenance](BUILD410.md#art). The cave sheets retain the [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/) terms documented there. The LPC adaptations remain available under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). The arena captions use [Bangers by the Bangers Project Authors](https://github.com/google/fonts/tree/main/ofl/bangers) under the [SIL Open Font License 1.1](../pipeline/vigil/OFL.txt). The art pipeline builds an atlas from the included font. No generated world images or copied reference graphics were added.
* Preserve the mystery in the existing six readings. The horned figure was guarding a shut gate. The voice has learned a familiar whistle. The final carving leaves the prisoner's identity uncertain. Omnia's seal is still intact.

## Design research and application

[Lessons on horror from Frictional Games](https://frictionalgames.com/2019-10-9-years-9-lessons-on-horror/) informed the sequence of a familiar sound, an unexplained response and a physical clue. The player can decide when to look closer. The cattle evidence leaves a human choice to investigate. The [National Park Service on karst](https://www.nps.gov/subjects/caves/karst-landscapes.htm) describes drainage that disappears below ground. Blind River gives the player an audible watercourse to follow and a separate gutter to question.

The Level Design Book covers [pacing](https://book.leveldesignbook.com/process/preproduction/pacing), [encounters](https://book.leveldesignbook.com/process/combat/encounter) and [lighting](https://book.leveldesignbook.com/process/lighting). Time to inspect evidence alternates with pressure at the den. The player can walk back through solved rooms without fighting again. Shadows break sightlines, while illuminated points of interest and the chart preserve a route. The stationary maw controls space, the worm disappears and the drake splits the ground into lanes.

[Riot’s clarity guide](https://www.leagueoflegends.com/en-us/news/dev/clarity-in-league/) guided visual priority. The move name, defence prompt and floor geometry take priority over floating numbers. [Celeste and Forgiveness](https://www.maddymakesgames.com/articles/celeste_and_forgiveness/index.html) informed the 170 ms action buffer. The [colour guidance for games](https://gameaccessibilityguidelines.com/ensure-no-essential-information-is-conveyed-by-a-colour-alone/) and [W3C flash guidance](https://www.w3.org/WAI/WCAG22/Understanding/three-flashes-or-below-threshold.html) informed labels, shape cues and local hit effects. No formal accessibility certification or flash analysis was performed.

The [NPS sound primer](https://www.nps.gov/subjects/sound/understandingsound.htm), [OpenAL Soft room presets](https://github.com/kcat/openal-soft/blob/master/include/AL/efx-presets.h), [MDN delay reference](https://developer.mozilla.org/en-US/docs/Web/API/DelayNode) and [Unity mixer documentation](https://docs.unity3d.com/Manual/AudioMixerInspectors.html) informed the custom [C mixer](../main.c). At 24 kHz, four damped delay lines of 719, 1103, 1657 and 2131 samples scatter reflections across stereo. Only effects feed that return. Music and ambience fall to 53% of target gain during windup. Calls fade before replacement. Stone impacts, wing strikes and bites use different cues. The measured preview peak after AAC encoding was −0.9 dBFS with a mean of −21.5 dBFS. These statistics measure samples in this recording. Integrated loudness was not measured.

## Reproduction and test limits

Run these commands from the bells directory. Restore the checked-in release first. Regeneration of the arena art with Python, Pillow and NumPy is optional. Building the Windows executable requires Zig. The native tests use GCC.

```sh
python3 tools/restore.py
python3 pipeline/vigil.py
NO_STILLS=1 bash test.sh
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
WEBP_STILLS=1 bash video.sh vigil ./deep_test preview
```

For a new version, review the recording, copy the approved video into release and pin the reviewed executable with tools/release.py. Generate the server page with tools/download_page.py, then the portable ZIP with tools/portable.py and the GitHub launcher with tools/repository_page.py. The last step also writes the single-file offline HTML. Run tools/test_download.py and tools/test_page.py with Playwright and Chromium. Pass a server URL to test_download.py to check a live download page.

The [automated run](../deep_test.c) reached all 36 sites on a three-pixel grid, cleared and ascended all six floors, tested wrong readings, bow, potion, parry, death, retreat, old records, loot on reload and a rematch without duplicate XP. A repeated-attack strategy died against the drake. A precisely timed controller won in 10.46, 13.42, 15.58, 25.17, 24.12 and 26.29 seconds respectively. These are regression measurements. Human difficulty still needs player feedback. The 63-second preview uses the actual update, rendering and mixing code with scripted input and jumps between lairs. It shows the complete drake fight.

Atlas checks, screenshots, release verification, a Wine launch and save check, and Chromium download and playback checks passed. Wine had no default playback device. Audio review used the game mixer recording. Native Windows hardware, every loadout and all possible movement paths remain untested.
