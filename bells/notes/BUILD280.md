# The Bells of Melior · Build 2.8.0

Continue in `bells/` from GitHub build 2.7.0 at `c591d641b754ddb5c530d542269b687e5429d578`. Keep the older releases for save migration and recovery. The castle, guest rooms, chapel music, player art, prologue and story progression are carried forward.

## Play

Open the [HTML launcher](../Download-Lord-June.html) after saving it locally. The launcher fetches the EXE or a chosen preview from the repository and checks the download. Run the unsigned Windows x64 EXE offline.

* Walk down from the main market at Aster. The Royal Forge is second on the south road. West Armoury is at the far eastern end. The Village Forge and Oak & Iron occupy separate rooms on the southern lane in Mondu. Hobb in the castle still makes the wheel pin for Edrin.
* At the smith, select a sword, hammer or axe, then iron, steel or sun ore and a flame, gale or tide rune. Arrows move between rows and change a choice. Press E to commission. Replacing an existing commission takes a second E and keeps the paid edge rune. All 27 designs have calculated combat stats. The nine metal and form combinations have individual icons. Runes change the glyph and stats.
* Aster offers nine ready-made items. Mondu has seven others. Purchase equips the item. Prices range from five to seventeen gold. Stock and purchases persist. The king can give June an oak shield, so check the pack before buying one.
* Press I to open the pack. E equips, stows or consumes a selection. Click a tile to select it and again to act. Use Tab or 1 to 7 for categories. Q or the question mark shows help. Esc closes. Green diamonds mark equipped gear. Green ticks compare the current weapon with the selected one. Space adds an edge rune for six gold. The three rune positions show commission, edge and ember effects. The full catalogue screenshot uses a test character with extra funds. A fresh character starts with 36 gold.
* Try the pear by the north market crates, the castle kitchen cheese and the grapes opposite Mondu's inn. June can carry three of each. The six new animal and water prompts are for exploration. They do not advance the cattle mystery.
* During an opening, B fires an equipped bow and Space strikes in close. Press F at impact or dodge with Shift. A shield blocks ordinary cuts when F is held. Plate and mail reduce heavy damage. The base animation for a close strike is still the original LPC attack sequence. Armour is represented by the slot and gameplay effects. There are no new character body sheets for the armours.

## Source and verification

* Run `python3 tools/restore.py` in this directory for a clean checkout. It verifies each release part, reconstructs the Windows build and unpacks the assets. The executable hash and asset offsets live in [the manifest](../release/manifest.json). Back up local edits before regenerating art.
* To regenerate, use Python with Pillow and NumPy. Run `python3 pipeline/wares.py`, then `python3 pipeline/keep.py`. Include the supplied `pipeline/field` sheets and copy `notes/Art28.txt` to `assets/credits28.txt` if the notices change. The generated life.h must match the packed life strips. Regenerating maps starts from the original archive and woodland and village backdrops.
* `kit.h` defines stock, ownership, recipes, equipment and bonuses. `inventory.h` handles UI, purchase and commissions. The last two shop types use dialogue IDs 38 and 43 for smiths and 41 and 46 for equipment. Potion, clothing and inn transactions still use market.h. The equipped or stowed masks carry old gear, including the old tempered sword. The 2.8 save file is `%LOCALAPPDATA%\The Legend of Lord June\chapter1-bells28.sav`. The loader tries the 2.7 and 2.6 slots when the newer file is absent. Older files are left intact.
* Run `bash test.sh` for the route, encounter, film, shop, equipment and music suites. `kit_test.c` tests all recipes, all stock, payment, filters, scroll, rune upgrades, food and a ranged hit. `levels.c` checks movement from all 54 directed doorways and access to the 72 interaction targets in 28 zones.
* Run `bash build.sh` with Zig and then `python3 tools/check_release.py` to compare against this release. For a new release bump the resource and filenames and run `python3 tools/release.py` before checking. `python3 tools/verify_bells.py` compares core assets to the original archive.
* After testing, run `bash tools/screens.sh`. To record gameplay run `bash video.sh game ./run movie` and `python3 tools/publish_capture.py`. The small Road-to-Mondu MP4 is a separate 768 by 432 transcode. Run `python3 tools/repository_page.py` and `python3 tools/download_page.py` to regenerate launcher and hosted pages.

## Art and placement

The [art ledger](Art28.txt) lists sources and licenses. The [placement list](placements.json) records 218 placements using 199 distinct source entries. These are sprite regions and animated strips, including plant and food variations. A repeated tile within one place can form a row of seats, symmetrical lighting or a crop bed.

The map compiler checks at most one shared tracked source per pair in two inventories. [Building sources](buildings.json) covers the 22 holdings including their facades. [Room furnishings](furnishings.json) covers props in all 28 zones. Structural stair posts, shared terrain, actors, UI, and details already baked into old backgrounds are outside the furnishing comparison. The audit uses source sheet regions before colour or size transforms. It cannot establish that visually similar crops from two different sheets are unrelated.

* The [LPC object kit](https://opengameart.org/content/lpc-revised-base-object-kit) uses different cell heights for different seats and lamps. Use the original row boundaries. Object depth follows the support plane, with the actor and weapon sharing a foot depth. The [Tiled layers guide](https://doc.mapeditor.org/en/stable/manual/layers/) describes object and tile layers. This engine bakes its own depth and walk masks.
* The [LPC food set](https://opengameart.org/content/lpc-food) supplies produce, meat and bakery goods. Check crates from the path at door height. The south bank keeps its coping above the water. The carter's horse stands by the hay and bucket beside the wagon. The village livestock stay clear of the well and straw inspection.
* The [Met overview of medieval arms](https://www.metmuseum.org/essays/arms-and-armor-in-medieval-europe) informs the equipment types. The [W3C grid keyboard pattern](https://www.w3.org/WAI/ARIA/apg/patterns/grid/) informed movement within the pack. The native C implementation uses a scrolling three-column selection and separate category controls.

## Release checks

The packaged EXE is 59,661,312 bytes. Its SHA-256 is `be1c7995e9834bb3a897523ffb54aa161df7fac7dec31996301fa8d3bbf13b19`. The binary was launched with Wine on a private virtual display at 1152 by 648. The route and combat tests ran as native C harnesses against the same packed game content. Testing on physical Windows hardware remains outstanding.

The full preview runs 192 seconds and shows the royal commission and the West Armoury purchase. Both the hosted download page and the self-contained offline HTML passed their Chromium checks for file integrity, video playback, gallery controls and phone width. The public repository launcher uses GitHub rather than an embedded payload, so it requires a network connection until the download is complete.
