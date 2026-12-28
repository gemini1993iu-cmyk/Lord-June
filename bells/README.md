**Archived source** · Downloads before 5.5.0 were retired. See the [current game](https://github.com/gemini1993iu-cmyk/Lord-June/tree/main/bells). The original development notes follow.

# The Legend of Lord June

## The Descent · Build 5.4.1 · Chapters I and II

[**Download the HTML launcher**](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) · [**Watch gameplay**](release/Ember.mp4) · [**Watch the prologue**](release/Build3-Prologue.mp4) · [**Handoff, media and tests**](notes/BUILD541.md)

Save the HTML, open it in a browser and choose **Download Build 5.4.1**. The launcher verifies the unsigned Windows x64 executable. The game runs offline.

**Build 5.4.1** fixes portraits, the lair target box, HUD text placement and three window and keyboard problems. It was cross-compiled with llvm-mingw and has not yet been run on Windows. See the [5.4.1 notes](notes/BUILD541.md).

**Chapter II** · Follow the missing cattle into Lorkarada. Six depths lie between June and a gate carved with the signs of a vanished language.

Continue a Chapter I save and choose **Descend** at the cave above Mondu. To start directly, select **Chapter II** at the title. The shortcut gives June a sword, shield, bow and two cordials. It replaces Continue after confirmation. Protect your current run in one of the three manual slots first.

**J** opens the cave chart. Look for the amber glow of evidence and the coloured wall script. Use **E** to inspect both. Space strikes, F parries and Shift with a direction evades. Each descent asks you to infer one word from the two clues. Find all six hidden caches for a different final exchange.

**The lower passages** · Patrols cross the approach to every guardian. Search the side chambers for twelve scraps of oilcloth. Walk, run, fight or slip past. There are 17 patrols at the entrance and 32 at the deepest level. A kill earns two XP. Cleared patrols stay down across saves and return trips.

**Martial training** · The castle lesson gives a foundation in Blades and Guard. Successful attacks train the weapon in use. A timed parry trains Guard. Press **J** in the cave for all four ranks and the next thresholds. Each weapon rank trims recovery by 3%. A Guard rank adds 9 milliseconds to a timed parry in the cave. Each school caps at rank III.

**Guardian fights** · Press **I** to change gear. **Space** uses the weapon in June’s hand. **B** fires the equipped bow. Click a creature or press **C** to choose a target. Hold **V** for focus or **R** to retreat. The six command rows are clickable. Hold **V** to identify the flanker, hunter and guards. Watch the gravel when Goramad dives. The pack can field five escorts at once.

**Chains** · Link strikes and arrows. Every third hit strengthens a melee finisher and every fifth restores one AP. A miss, an injury or a gap of 2.65 seconds breaks the chain. The bell costs three AP. Sound it with **E**.

**Chart** · Press **J** to read the six new cutaway maps. Each shows the paths of one floor projected onto a tiered stone cutaway. Small red diamonds reveal nearby patrols in sight. The blue-green star marks June. Four of the twelve coffers now contain weapons as well as the notes.

**Loot and rematches** · Press **E** over the fallen guardian’s pack for gear, gold and a cordial if you have room. Each minion you kill adds two gold, up to twelve. Leave and return to reset the guardian encounter. Press **E** by its den to fight again. You keep solved doors and earn the experience for each guardian once.

![June faces Agaroth in Lorkarada](tools/art/chain540.webp)

### Chapter I · The Bells of Melior

A guard knows every street in Aster. He has the key to his house, yet he cannot find his door. When a bell rings beneath the hill, he starts walking towards it.

**J** opens the Book of Lost Things. Six hidden doors and 48 keepsakes tell the story of the price Melior paid for safe passage. Listen to the smith. Look for six petals in the archives. Speak to the people you helped after your decision at the ford.

![June in the Hushwood](tools/art/hushwood.webp)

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
| B | Fire an equipped bow. In a lair you can select a target with C or the mouse |
| Space in inventory | Add an edge rune to a bought or forged weapon for six gold |
| P | Chapel bells. Use 1 through 0 to play, E for a rest and Space for playback |
| Backspace, Left, Right | Remove the last beat or change the tempo in the chapel |
| E or Enter | Talk, examine, use stairs, enter or leave |
| J | Cave chart below Mondu. In Chapter I, Book of Lost Things. Left and Right change the page. Up and Down select a clue. |
| Space | Strike in combat, pause or resume the prologue |
| Q | Drink a cordial |
| Tab | Skip the prologue, pause during play, or resume from the menu |
| Left and Right | Previous and next reading in the prologue |
| Esc | Pause, back or quit from title |
| F6, F7, F8 | Music, ambience and effects levels |
| M / F11 | Mute / full screen |

Choose **Journal** in the pause menu for the chapter objective, errands and clues. Select a row with the mouse or the arrows and Enter. The **Save** screen has three manual slots. **Load** can restore a slot or the autosave. **Retry** replaces Save in combat. Use Esc to go back or Tab to resume.

Builds 5.4.0 and 5.4.1 read saves from 2.6 onwards and record friends, rewards, discoveries, animal names and food. Both inns have two guest rooms beyond reception. Use E at the shop doors south of the main road in both towns. Entering Lorkarada starts Chapter II. The southern landing returns you to the previous floor. Keep a backup before upgrading. Earlier builds cannot read new 5.2.0 saves.

### Using a repository checkout

From this folder, run `python3 tools/restore.py` to verify the release parts and reconstruct the EXE and embedded runtime assets. Run `python3 tools/page.py` for a self-contained offline page with all three previews. The older three-part game remains available through `python3 restore.py`.

![Illustrated controls](tools/art/controls.webp)
