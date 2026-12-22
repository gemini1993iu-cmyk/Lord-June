# The watch below Mondu · Build 5.3.0

[Download page](../Download-Lord-June.html) · [Gameplay with sound](../release/Vow.mp4) · [Windows manifest](../release/manifest.json) · [Prior release](BUILD520.md)

![June chains a great sword strike against Agaroth](../tools/art/chain530.webp)

This is the Windows x64 release of both chapters. The unsigned executable is 82,705,920 bytes. Its SHA-256 is `c9459a1ead4271c2dc86023dbf137c795f0722b6e07bbcbb7adf20798208d7c3`. The numbered files in release are transport parts. The launcher joins and verifies them. The game runs offline.

## Playing

Choose Chapter II or descend from Mondu. Press I to change gear, Space for the equipped hand weapon and B for the equipped bow. E sounds the bell for three AP. F parries, Shift evades and Q uses a cordial. C cycles between automatic targeting, the guardian and living escorts. Clicking a creature locks on to it. V slows time while held. R held for a moment withdraws from the lair. Each of the six command rows is clickable and fades if a combatant is behind it.

The red name and portrait belong to the current target. Information describes June’s command or the moving guardian’s action. The morale needle shows the balance of both sides’ remaining health and June’s current momentum. It is a readout. The chain counts successful attacks, at most once per swing even when several bodies are hit. A miss, an injury or 2.65 seconds without a hit breaks it. A third hit can finish a melee combination. Every fifth hit earns one AP, as do a parry and an evasion through danger. The bell spends three AP.

Four previously unopened oilcloth coffers now grant a boarding axe, river sabre, thorn rapier or great sword. This gives a player starting directly in Chapter II a route to other hand weapons. Existing saves retain claimed coffers. No previously claimed reward is issued again. Equipment from Chapter I still carries over on a normal descent.

![A gridded cutaway with the first floor’s field journal](../tools/art/chart530.webp)

The J chart derives six projections from the actual walk masks. The terraces and connecting stair drawings express depth on paper. They do not introduce new collision or change the direction of movement. The chart samples the floor at 48 world units and is approximate at narrow edges. The projection constants in [projection.h](../projection.h) keep the live position and discoveries aligned. Undiscovered secret locations stay hidden.

## Encounter notes for the next developer

These are spoilers. The game never paints attack reach on the floor. The following names were chosen for this build.

| Depth | Guardian | First art | Second art | Third art |
|---|---|---|---|---|
| Meluva Steps | Vesara | Hook Dive crosses a lane | Hollow Cry drains resolve at a distance | Blood Tithe steals life |
| Weir of Siora | Nimora | Spindle snares across three patches | Shear crosses two strands and slows recovery | Reel pulls June back |
| Namaru Deep | Goramad | Undertow burrows, swallows and expels | Stone Maw knocks back at close range | Fault splits the floor on two axes |
| Omina Grove | Olinara | Briar roots around June | Sap Feast draws health through nearby guards | Pollen Veil slows the outer court |
| Vault of Kharun | Toragund | Skybreaker leaps to a crush | Axe Wheel sweeps the flank | Iron March drives through a lane and staggers |
| Gate of Morada | Agaroth | Cinder Breath fans out behind cover breaks | Gale scatters those too close | Talon Fall suppresses the next dodge |

The six escort kinds are Duraki, Kharu, Oradan, Velkar, Meradu and Sivana. Front guards screen arrows. Wings separate and rotate the right to close. Ranged enemies keep distance and Sivana can restore a wounded guardian. A shared order timer staggers strikes. An escort can finish an attack already under way during a boss windup. Each guardian starts with one to three escorts and calls three more at half health. Survivors retain wounds. Agaroth can refill lost reinforcement slots again at 30 HP. The cap is six escorts at once.

The worm commits to June’s position before the rumble. Loose gravel marks only a small patch there. It cannot be struck with an ordinary weapon while submerged. A caught June vanishes briefly, then lands back on the floor. Cover, contact, release and damage are separate from drawing. The radar shows actors rather than damage zones.

[Trial](../trial.h) handles timing and hits. [Retinue](../brood.h) assigns escort families. [Combat presentation](../battle_art.h) and [lighting](../battle_light.h) handle depth, shadows, particles and exposure. [Armour](../armour.h) integrates 18 prior wrist positions from the actual grip texture. The short tapered highlight uses continuous polar sampling. [Battle interface](../battle_hud.h) and [pointer input](../controls.h) share command locations. The game holds the chosen attack ID through a bag change. Combat state is transient. The save format remains 552 bytes, version 5200. Continuing a saved encounter restores the recorded guardian health with a new formation.

## Research and art

* [Tappytoon’s official Solo Leveling comic synopsis](https://www.tappytoon.com/en/book/solo-leveling-official) describes an overmatched party and a progression in strength. June gains tactical options from equipment found on the approach.
* The anime’s official summaries for [episode 17](https://sololeveling-anime.net/story/?id=17) and [episode 18](https://sololeveling-anime.net/story/?id=18) describe an ambush, a sealed escape and the intervention of summoned troops. The change in numbers informed the separate reserve wave, staggered entrances and relief of the forward line. [Episodes 23](https://sololeveling-anime.net/story/?id=23) and [24](https://sololeveling-anime.net/story/?id=24) show the reversal of a hunt and a threat returning after a rescue. Agaroth gets a late rally.
* [Delicious in Dungeon’s official episode guide](https://delicious-in-dungeon.com/) has a party deduce a protective purpose from the armour’s movements in episode 3. The collapsing-building tactic in episode 11 changes the terms of a dragon fight. Here, interceptors visibly move between June and their lord, and pillars break sight lines. These references are narrative research. No show frames, character designs, music or game UI art were imported.
* The player’s screenshots informed the layout, palette and perspective. The new work uses the existing [Flare sources and licenses](BUILD520.md#art-provenance), [LPC and earlier art](BUILD5.md#media-provenance), the original June outfit and portrait, existing vellum and real cave masks. The 192-pixel Flare frames retain partial alpha. The LPC sheets use FFmpeg’s xBR filter with coverage restored from the originals. The elevated ruin tiles in the grove now account for their 235-pixel pivot. The existing Spectral and Cinzel faces are joined by [Spectral SemiBold Italic](https://github.com/google/fonts/tree/main/ofl/spectral) under the [SIL Open Font License](../tools/art/Spectral-OFL.txt).
* The battle uses the existing sound library, including a pitched, panned rumble at the worm’s destination. The preview uses scripted input with cuts and selected loadouts, followed by a complete final encounter. Its measured mix is −21.3 LUFS integrated with a −3.4 dB true peak. The Wine host has no working audio device. Output on physical Windows speakers remains untested.

## Reproduction and verification

Run in bells. The asset restoration step reads the checked-in release. It can upgrade unmodified media from the prior build without replacing independent edits.

```sh
python3 tools/restore.py
NO_STILLS=1 bash test.sh
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
WEBP_STILLS=1 MAX_RATE=813k bash video.sh vow ./deep_test preview
gcc -O2 -ffast-math -DCHECK_ATLAS pressure_test.c out/codec.o -lm -o out/pressure
out/pressure
```

To regenerate art from masters after restoration, run the following with Python, NumPy, Pillow, FFmpeg and the existing source bundle. Rebuild the chart after changing the floor masks or props.

```sh
python3 pipeline/underkeep/source.py
python3 pipeline/underkeep/actors.py
python3 pipeline/underkeep/native.py
python3 pipeline/underkeep/courts.py
python3 pipeline/vow/atlas.py
```

The full test suite passed, including both chapters, six traversals and returns, loot, save migration and earlier content. [Additional checks](../vow_test.h) cover all 18 skills, three reserve arrivals on each floor, swallowing and release, six clickable commands, hand and bow changes through the inventory, and 36 configurations including every forge recipe. They also cover a six-hit run, damage, miss and timeout. The timed test can inspect internal hit geometry. It beat all six guardians. A separate approach-and-attack test without parries or rolls won six of six attempts on the first floor and none of thirty on the other five. These controlled tests do not estimate human win rates.

The PE launched under Wine. Title, chapter entry, travel, chart, inventory and a new 552-byte save were checked. Chromium verified the downloads and playback from both the embedded HTML and live owner page, including gallery navigation and a 390-pixel layout. Use `python3 tools/download_page.py`, `python3 tools/repository_page.py` and `python3 tools/test_page.py` to regenerate and check the launchers. Use `python3 tools/test_download.py http://127.0.0.1:3000/` for the served page.
