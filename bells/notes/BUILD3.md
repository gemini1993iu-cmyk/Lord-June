# The Bells of Melior · Build 3

[Windows launcher](../Download-Lord-June.html) · [Gameplay](../release/Nightwatch.mp4) · [Prologue](../release/Build3-Prologue.mp4) · [Previous build](BUILD2110.md)

Two guards have been reported dead. Both still stand watch. The King orders the crossing sealed at dusk and every missing name recorded.

## Playing the chapter

The opening summons remains in June's quarters. Go down one floor, turn west to the King's Hall and speak to the King and Sir Alden. The lower court connects to the capital, the east gate and the road to Mondu. The chapter closes at the cave.

* In the kitchen, Bess asks June to take a sealed warning to Captain Brann. Come back after delivering it for **The False Muster**. Compare the death roll on the west table of the hall with the charred seal at the hearth. Bring Bess your findings to earn her trust and payment.
* Read the four portrait frames from west to east. Yseld's missing fingers and the words of the household oath now share a history. At the kitchen ledger, read the ferryman's burial entry. Find the silver token between the two lamps in Aster and carry it to the well in Mondu. Sabine's forbidden song has a second clue in June's quarters.
* Press **I** to equip a weapon, armour, bow, shield or mantle. The same outfit appears in the inventory and in the world. Try the west armoury in the capital and Oak and Iron in Mondu. The gameplay capture uses a prepared inventory to show several outfits in quick succession. New games keep their normal starting gear.
* **Tab → Options → Controls** shows the illustrated key guide. **E** opens an animal's panel. Greet the cat at the memorial table to hear its purr. Buy fish, grain or apples at the feed crates. Stand a few steps away to hear animals move. The mare stands in the lower court and the gelding walks near Edrin.
* The royal coach carries the court standard. Edrin has a high-sided dray for slow freight. A porter has brought split wood to guild street. A wagon lies at an angle by the broken wheel in the forest. A hay cart serves the croft. The five drawings and their contact masks are separate.

## Developer handoff

The starting commit was 0b20dd1acb26cb3a4e6491be057330251ab5ba14. Work in bells. The root game and historical downloads remain archives. The release manifest here selects the seven Windows parts. Save records retain version 2110. The integer formerly used for the kitchen delivery is now warningSent. Its three values retain the original progression. The two pieces of evidence, the signet and the token reuse the corresponding discovery bits. Old saves retain their original choices and rewards.

* **armour.h** registers the eight wardrobe variants to the original 64-pixel LPC cells. It samples the selected weapon at 24 measured wrist poses during a cut. **main.c** uses the same depth-tested sprite path for June, his carried equipment and the preview. **pipeline/outfit.py** builds garb.png from the archived layer inputs. The inherited people.png stays available to other actors.
* **animal_audio.h**, **pasture.h** and **tending.h** handle distance, stereo placement, hoof or paw contacts, vocal reactions and food. The fourteen profiles use effects volume. Contact distance accumulates only on successful movement. A nearby call has a cooldown. Feeding, ordinary footsteps and greeting have separate cues. The game uses recordings and edited Foley. Small paws and pecks use scaled surface and feeding recordings. The two horses use different hoof samples.
* **overture.h** uses music and discrete cues in place of long outdoor recordings and alternating paper bursts. **main.c** tapers loop edges and filters harsh transients before reverb. **win.h** queues six 576-frame blocks at 24 kHz. The PCM checks below measure rendered output. Device noise and driver underruns still require listening on the target PC.
* **pipeline/keep.py** owns the five source rectangles, cargo, lighting, memorial table and inspection art. It checks that every vehicle is used once. The earlier rendered models in pipeline/wains are historical. The maps use the LPC sheet directly. **tales.h**, **bonds.h**, **gallery.h**, **field.h**, **quests.h** and **speech.h** share the story and evidence, with journal entries in **pause_art.h**.
* The 54-second tour and the 68-second prologue are engine captures. To record them, run the following in bells after installing Zig, GCC, Python, ImageMagick and FFmpeg. The map and outfit compilers additionally need Pillow and NumPy. The published EXE already contains the runtime assets.

```sh
python3 tools/restore.py
WEBP_STILLS=1 bash test.sh
bash build.sh
python3 tools/check_release.py
python3 tools/verify_bells.py
WEBP_STILLS=1 bash video.sh intro ./testintro capture
bash video.sh night ./night_test demo
cp intro.mp4 release/Build3-Prologue.mp4
cp night.mp4 release/Nightwatch.mp4
bash tools/build3_stills.sh
python3 tools/repository_page.py
python3 tools/download_page.py
python3 tools/test_page.py
```

To make a new release after changing code, update the target in build.sh, june.rc and tools/release.py. Run the release splitter after compilation and before checking the new manifest. Preserve the 3.x baseline as a migration source when the asset set changes. A fresh unpack of the current release and an upgrade from the verified 2.11.0 release both reconstructed 490 identical entries. The restore script preserves local changes to existing entries.

## Sources and editing

* [Universal LPC character generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator). Source and attribution details per layer are in [MEDIA.txt](MEDIA.txt). The archived input names in pipeline/garb.zip use these IDs in sequence from 0 to 18, with 3 omitted. Body, head, messy hair, unused, chainmail, plate, leather, pauldrons, pants, plate legs, boots, plate feet, scarf, hood, cape back, cape front, bracers, belt, gloves. The pipeline layers and dyes the idle, walk and slash sheets.
* [LPC Medieval Village Decorations](https://opengameart.org/content/lpc-medieval-village-decorations) by bluecarrot16 and LPC contributors, [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). Vehicle cutouts, scales, cargo, standard, tilt and colour changes are under the same licence. See [the complete asset ledger](MEDIA.txt) and [keep sources](keep-media.txt) for underlying art including the furniture, royal standard and the token.
* [Cat Purr & Meow](https://opengameart.org/content/cat-purr-meow) by Kerzoven, [Sheep Baa](https://opengameart.org/content/sheep-baa) by mikewest and AntumDeluge, and [Rabbit Eating](https://opengameart.org/content/rabbit-eating) by Voltiment555, all CC0. In the sound cache use cat-purr-meow3.wav for the active purr, cat-purr-meow4.wav for the sleepy purr, cat-purr-meow5.wav for the soft mew, sheep-baa1.ogg and rabbit-eating0.wav.
* [Mixkit animal effects](https://mixkit.co/free-sound-effects/animals/) and [feeding effects](https://mixkit.co/free-sound-effects/eating/) under the [Mixkit sound effects licence](https://mixkit.co/license/). WAV identifiers are 1, 17, 27, 52, 75, 78, 80, 81, 316, 1748, 1753, 1762, 1767, 1769, 1772, 2241 and 2246. The runtime includes trimmed, filtered and mixed game effects. Original Mixkit source files are excluded. For editing, obtain the numbered WAVs as ID.wav in a local cache. Run python3 pipeline/sound3.py CACHE with NumPy, SciPy and FFmpeg. The packed effects are sufficient for a rebuild.

## Verification

The native suite covers the chapter, alternate paths, combat, inventory, all 27 smithing recipes, 54 passages, 96 targets, 28 maps, the ten businesses, grants, legacy saves and friendship outcomes. night_test.c checks calls, feeding, distance attenuation, contact suppression while eating, all eight suits, both visible stowage and changes between axe and sword in every facing and frame. The map compiler also compared 231 building pairs.

The final 24 kHz stereo prologue peaks at 0.512 full scale. The maximum sample-to-sample step fell from 1.176 in the first mix to 0.282 in the final render. The gameplay tour peaks at 0.619. Neither capture hit full scale.

The unsigned 64-bit Windows EXE started under Wine in a temporary profile. The smoke test exercised autosave and manual slot I. Chromium verified the linked downloads and offline HTML, both videos, gallery navigation and a 390-pixel viewport. Native Windows audio hardware was unavailable.

Windows file SHA-256

`754d6300167f228dab81cc822e5cd8d7f2ada84866580af272443ffbf836d353`
