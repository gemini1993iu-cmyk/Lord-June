# The Legend of Lord June
## The Bells of Melior · Chapter I · Build 2.11.0

[The High Gallery, royal household and 2.11.0 handoff](notes/BUILD2110.md)

For twelve generations Mondu’s bell called the herd home. Last night the twelfth cow answered from under the hill.

[Download the HTML launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) and open the saved file in a browser. Choose **Download Build 2.11.0** and run the unsigned Windows x64 EXE. The launcher fetches the build from this repository and verifies the file. The game itself works offline.

[Watch the 46-second High Gallery tour](release/High-Gallery.mp4)

Press **E** by the four portraits upstairs. After their first errands, return to Orin, Linnet, Bess and Hobb. **Tab → Journal** shows what each friend needs next. The King’s Hall has new candlelit tables, and five cargo wagons now stand along the route from the castle to Mondu.

![The Queen of the Loaves in the High Gallery](tools/art/yseld.webp)

[Watch the 30-second animal and river preview](release/Along-the-Leat.mp4)

Press **E** at the feed crates in the lower court, north Aster or south Mondu. Buy apple slices, cooked fish or grain for one gold each. Approach an animal and press **E** to feed it or give it a name. The two horses already have names. **I** opens the pack.

[Watch the prologue](release/Melior.mp4) · [Watch the walk to Mondu](release/Road-to-Mondu.mp4) · [Developer handoff](notes/HANDOFF.md) · [Tests](notes/QA.md) · [Asset sources](notes/RESEARCH.md)

[Watch the new pause menu](release/Pause.mp4) · [Inventory and forges](notes/BUILD280.md)

![Pause menu in the hall](tools/art/hallmenu.webp)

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

Build 2.11.0 reads saves from 2.6 through 2.10 and records friends, rewards, discoveries, animal names and food. Both inns have two guest rooms beyond reception. Use E at the shop doors south of the main road in both towns. Entering Lorkarada fades back to the title. Continue resumes outside the cave.

### Using a repository checkout

From this folder, run `python3 tools/restore.py` to verify the release parts and reconstruct the EXE and embedded runtime assets. Run `python3 tools/page.py` for a self-contained offline page with all five previews. It joins the original gameplay capture from `release/footage/`. The older three-part game remains available through `python3 restore.py`.

![The throne dais](tools/art/audience.webp)
