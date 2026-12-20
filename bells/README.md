# The Legend of Lord June
## The Bells of Melior · Chapter I · Build 2.6.1

[Markets, controls and 2.6.1 handoff](notes/BUILD261.md)

For twelve generations Mondu’s bell called the herd home. Last night the twelfth cow answered from under the hill.

[Download the HTML launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) and open the saved file in a browser. Choose **Download Build 2.6.1** and run the unsigned Windows x64 EXE. The launcher fetches the build from this repository and verifies the file. The game itself works offline.

[Watch the prologue](release/Melior.mp4) · [Watch the walk to Mondu](release/Road-to-Mondu.mp4) · [Developer handoff](notes/HANDOFF.md) · [Tests](notes/QA.md) · [Asset sources](notes/RESEARCH.md)

![June and Perrin](notes/Summons.png)

### First morning in Aster

Walk south to the stairs and press **E**. Cross the upper gallery to the south flight and descend to floor II. The King waits through the west door. After the audience, find Sir Alden down the carpet and strike his guard twice with Space. The next flight descends to the kitchen and forge. Take the south steps to market and follow the road east. Brann needs the writ. Hugh needs your word.

| Keys | Action |
|---|---|
| WASD or arrows | Walk or choose a reply |
| Shift | Run |
| E or Enter | Talk, examine, use stairs, enter or leave |
| Space | Strike in combat, pause or resume the prologue |
| Q | Drink a cordial |
| Tab | Skip the prologue or open the journal |
| Left and Right | Previous and next reading in the prologue |
| Esc | Journal, back or quit from title |
| F6, F7, F8 | Music, ambience and effects levels |
| M / F11 | Mute / full screen |

Build 2.6.1 keeps your 2.6 save. Use E at the shop doors south of the main road in both towns. Entering Lorkarada fades back to the title. Continue resumes outside the cave.

### Using a repository checkout

From this folder, run `python3 tools/restore.py` to verify the six parts and reconstruct the EXE and embedded runtime assets. Run `python3 tools/page.py` for a self-contained offline page with both full previews. It joins the original gameplay capture from `release/footage/`. The older three-part game remains available through `python3 restore.py`.

![The throne dais](tools/art/audience.webp)
