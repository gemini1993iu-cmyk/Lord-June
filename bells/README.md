# The Legend of Lord June

## The Bells of Melior · Build 3 · Chapter I

[**Download the HTML launcher**](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) · [**Watch gameplay**](release/Nightwatch.mp4) · [**Watch the prologue**](release/Build3-Prologue.mp4) · [**Handoff, media and tests**](notes/BUILD3.md)

Save the HTML, open it in a browser and choose **Download Build 3**. The launcher verifies the unsigned Windows x64 executable. The game runs offline.

A messenger arrives barefoot at the castle. Two guards stand watch at the east gate, though the royal ledger records both men dead. In the village of Mondu a cow answers its bell from beneath the hill.

![Lord June in sun plate beside the royal coach](tools/art/sunplate.webp)

**I** opens the inventory. Armour, mantle, bow, shield and the weapon in June’s hand now appear on him. The smith accepts commissions. Armouries carry ready-made equipment. **Tab → Options → Controls** shows the illustrated key guide.

**E** lets June approach an animal. Greet the market cat or feed Thistle in the lower court. Buy portions at the feed crates. The animals respond to footsteps, feeding and greetings through the effects channel.

Read the four portraits in the High Gallery. Speak to Bess about the death roll. Come back to Orin, Linnet, Bess and Hobb after their first errands to build trust. **Tab → Journal** tracks the investigation.

![Queen Yseld of Ash](tools/art/yseld.webp)

### First morning in Aster

Walk south to the stairs and press **E**. Cross the upper gallery to the south flight and descend to floor II. The King waits through the west door. After the audience, find Sir Alden down the carpet and strike with Space, parry with F, then strike again. The next flight descends to the kitchen and forge. Take the south steps to market and follow the road east. Brann needs the writ. Hugh needs your word.

| Keys | Action |
|---|---|
| WASD or arrows | Walk or choose a reply |
| Shift | Run, or dodge in a duel |
| F | Time a parry or hold to block ordinary cuts with the shield |
| I | Open the inventory. Move with arrows or click a tile. Press E to equip, stow or consume |
| 1 to 7 or Tab in inventory | Choose an item group |
| B | Shoot an equipped bow when the highwayman leaves an opening |
| Space in inventory | Add an edge rune to a bought or forged weapon for six gold |
| P | Chapel bells. Use 1 through 0 to play, E for a rest and Space for playback |
| Backspace, Left, Right | Remove the last beat or change the tempo in the chapel |
| E or Enter | Talk, examine, use stairs, enter or leave |
| Space | Strike in combat, pause or resume the prologue |
| Q | Drink a cordial |
| Tab | Skip the prologue, pause during play, or resume from the menu |
| Left and Right | Previous and next reading in the prologue |
| Esc | Pause, back or quit from title |
| F6, F7, F8 | Music, ambience and effects levels |
| M / F11 | Mute / full screen |

Choose **Journal** in the pause menu for the chapter objective, errands and clues. Select a row with the mouse or the arrows and Enter. The **Save** screen has three manual slots. **Load** can restore a slot or the autosave. **Retry** replaces Save in combat. Use Esc to go back or Tab to resume.

Build 3 reads saves from 2.6 through 2.11.0 and records friends, rewards, discoveries, animal names and food. Both inns have two guest rooms beyond reception. Use E at the shop doors south of the main road in both towns. Entering Lorkarada fades back to the title. Continue resumes outside the cave.

### Using a repository checkout

From this folder, run `python3 tools/restore.py` to verify the release parts and reconstruct the EXE and embedded runtime assets. Run `python3 tools/page.py` for a self-contained offline page with both previews. The older three-part game remains available through `python3 restore.py`.

![Illustrated controls](tools/art/controls.webp)
