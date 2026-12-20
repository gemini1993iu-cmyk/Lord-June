# Build 2.6 • Markets of Melior

Start a fresh game. Saves use a separate slot from 2.5. In Aster and Mondu, take the southern lanes and approach a counter from below. Press E, select Buy or Leave and confirm. June begins with 36 gold. A cordial costs 4, a sword 14, a mantle 6, a night's rest 3 and a shield 9. The shield absorbs one hit. The compass highlights June's facing direction.

## Next developer

Use a clean checkout. Back up local asset edits before moving any old assets folder aside. The restore script preserves existing files, so mixing versions can retain old maps. Run `python3 tools/restore.py`, `bash test.sh`, `bash build.sh` and `python3 tools/check_release.py` from bells. The authoritative Windows hash lives in release/manifest.json. The HTML launcher comes from tools/repository_page.py. Run tools/page.py for the standalone edition.

* pipeline/keep.py handles tile placement, backing terrain, occlusion and walk masks. Keep the entire lamp assembly off the path and leave space at the canopy. Check approaches from each direction after changing stalls.
* market.h implements sales. Keep the two sets of five counters in the same order. field.h draws documents, equipment receipts and the HUD. market_test.c checks approach, selection and debit at each counter. The inns and shops are outdoor service points.
* Preserve the LPC sprites and illustrated portraits. main.c adds equipment and feature details at sprite scale. These are approximations. pipeline/icons26.py records the item sources. See Tiles26.txt for RLTiles.
* overture.h retains the eight illustrated leaves. Cool moving light, blue motes, stereo responses and a quieter ambient mix frame the story.
* QA covered 14 maps, 26 directed transitions, 51 interaction points, shop purchases, the scripted quest route and captured scenes. Verified Windows package consistency and browser EXE, ZIP, movie and gallery controls. Physical Windows playback and exhaustive visual checks remain open. The prior QA and handoff files describe earlier builds.

## Research applied

[Tiled layers](https://doc.mapeditor.org/en/stable/manual/layers/) and [tilesets](https://doc.mapeditor.org/en/stable/manual/editing-tilesets/) informed the separation of visible bounds and collision. [Red Blob Games](https://www.redblobgames.com/pathfinding/a-star/introduction.html) explains reachability checks. [Universal LPC](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator) describes compatible equipment layers. [RLTiles in Crawl](https://github.com/crawl/crawl/tree/master/crawl-ref/source/rltiles) supplied item art. [Contrast guidance](https://www.w3.org/WAI/WCAG22/Understanding/contrast-minimum.html) informed the dark backing for HUD text. [Iwata Asks](https://iwataasks.nintendo.com/interviews/3ds/zelda-ocarina-of-time/0/2/) provided context for using echo to suggest distance.
