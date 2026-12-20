# The Legend of Lord June
## The Bells of Melior · Chapter I · Build 2.7.0

[Inventory, chapel music, combat and 2.7.0 handoff](notes/BUILD270.md)

For twelve generations Mondu’s bell called the herd home. Last night the twelfth cow answered from under the hill.

[Download the HTML launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) and open the saved file in a browser. Choose **Download Build 2.7.0** and run the unsigned Windows x64 EXE. The launcher fetches the build from this repository and verifies the file. The game itself works offline.

[Watch the prologue](release/Melior.mp4) · [Watch the walk to Mondu](release/Road-to-Mondu.mp4) · [Developer handoff](notes/HANDOFF.md) · [Tests](notes/QA.md) · [Asset sources](notes/RESEARCH.md)

![June and Perrin](notes/Summons.png)

### First morning in Aster

Walk south to the stairs and press **E**. Cross the upper gallery to the south flight and descend to floor II. The King waits through the west door. After the audience, find Sir Alden down the carpet and strike with Space, parry with F, then strike again. The next flight descends to the kitchen and forge. Take the south steps to market and follow the road east. Brann needs the writ. Hugh needs your word.

| Keys | Action |
|---|---|
| WASD or arrows | Walk or choose a reply |
| Shift | Run, or dodge in a duel |
| F | Time a parry or hold to block ordinary cuts with the shield |
| I | Inventory. Select gear and press E to equip or stow |
| P | Chapel bells. Use 1 through 0 to play, E for a rest and Space for playback |
| Backspace, Left, Right | Remove the last beat or change the tempo in the chapel |
| E or Enter | Talk, examine, use stairs, enter or leave |
| Space | Strike in combat, pause or resume the prologue |
| Q | Drink a cordial |
| Tab | Skip the prologue or open the journal |
| Left and Right | Previous and next reading in the prologue |
| Esc | Journal, back or quit from title |
| F6, F7, F8 | Music, ambience and effects levels |
| M / F11 | Mute / full screen |

Build 2.7.0 imports a valid 2.6 or 2.6.1 save into its own slot. Both inns have two guest rooms beyond reception. Use E at the shop doors south of the main road in both towns. Entering Lorkarada fades back to the title. Continue resumes outside the cave.

### Using a repository checkout

From this folder, run `python3 tools/restore.py` to verify the release parts and reconstruct the EXE and embedded runtime assets. Run `python3 tools/page.py` for a self-contained offline page with both full previews. It joins the original gameplay capture from `release/footage/`. The older three-part game remains available through `python3 restore.py`.

![The throne dais](tools/art/audience.webp)
