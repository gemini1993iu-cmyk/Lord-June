# The Bells of Melior · Build 2.11.0

[Download the Windows game](../Download-Lord-June.html) · [Watch the 46-second tour](../release/High-Gallery.mp4) · [Player guide](../README.md) · [Previous release](BUILD2100.md)

This release continues the teal-hooded June branch in `bells/`. The starting point was GitHub main at `48882bc9e0ce20a41d25fe33190672f491b370cc`. Animal names, food, feeding history, the stream mix and manual save slots carry forward.

## A walk through the keep

Leave June's quarters and walk up to the four portraits along the north wall of the High Gallery. Press **E** to read each frame. Each sitter has a connection to the crossing at Mondu, the custom of the eighth loaf or the sound beneath the well. Read in any order. The archive puzzle asks for the words from west to east.

The King's Hall is on the middle floor through the west door. The west table serves the poor. The east table holds the King's game. The raised seat, paired candelabra, royal hangings and tracery frame the throne. The central carpet stays clear for Sir Alden's lesson. There are no municipal lamps on the pillars.

Speak again to each of the four people below after the first errand. You can decline and come back. **Tab → Journal** shows a page for each friend, the next step and the benefit earned. The first completed errand changes Acquaintance to Friend. Take the full purse to become a Trusted friend or leave half for Mondu to become a Sworn friend. The player keeps the odd coin. Both choices unlock the same permanent benefit. The relationship, evidence, choice and rewards persist in autosave and all three manual slots.

| Friend | First errand | Return errand | Full purse | Benefit |
| --- | --- | --- | --- | --- |
| Master Orin | Return the charter leaf | The Fourth Lock | 12 gold | The ferry tally and a seal for the gallery mystery |
| Sister Linnet | Learn the silver reed prayer | The Returning Air | 8 gold | Cordials restore three health |
| Bess | Deliver bread to Captain Brann | A Crust for Two | 7 gold | Kitchen cheese costs one gold |
| Hobb | Deliver the pin to Edrin | The Crooked Mile | 10 gold | Both forges charge three gold less |

These are four authored sequels. A finished quest stays finished. Each friend remembers the result on later visits. Four new secrets join the five earlier secrets on the Journal's Castle Errands page. Portraits have their own counter.

<details><summary>Solutions and test route · spoilers</summary>

- Read Oren, Yseld, Nerys and Talven in the High Gallery. At the small chest by the rug in the archives, choose “Bread before the crown.” The locks and the portrait discovery flags work even before Orin asks.
- The chapel lute stands to the east of the altar. Reverse the prayer with Down, Right, Left, Up. The arrow sequence is accepted one key at a time. A wrong note offers a retry. Esc leaves the instrument.
- Inspect the west loaf in the King's Hall, then match the two boots at the kitchen oven. Compare Edrin's loose wheel in the north market with the wain in the east of the lower court. The wheel and axle can be visited in either order.
- Let the pawn cross on the east board to receive four gold. Lift the false bottom in June's sea chest for a callback to Sabine's comic song. The fourth lock, the board, the hidden shoe and the ferryman's final seal are the four new secrets.
- Once all four friends have paid, turn the coin at the central gallery plate. Revisiting the roll cannot pay out the twenty gold twice.

</details>

## Research and art

Historic Royal Palaces describes the [throne and painted furnishings of the Wakefield Tower](https://www.hrp.org.uk/tower-of-london/whats-on/medieval-palace/) and the [great hall hangings at Hampton Court](https://www.hrp.org.uk/hampton-court-palace/whats-on/great-hall/). Its [Great Watching Chamber](https://www.hrp.org.uk/hampton-court-palace/whats-on/great-watching-chamber/) uses heraldry to mark royal authority. The Tudor rooms informed colour and ceremony. The [World History Encyclopedia account of medieval castle dining](https://www.worldhistory.org/article/1229/food-in-an-english-medieval-castle/) informed the long boards at the sides of the hall. Aster is a fictional court.

The [LPC Castle Mega Pack](https://opengameart.org/content/lpc-castle-mega-pack), [Castle Interior](https://opengameart.org/content/lpc-interior-castle-tiles), [Tavern](https://opengameart.org/content/lpc-tavern), [Revised Base Object Kit](https://opengameart.org/content/lpc-revised-base-object-kit) and [Workshop](https://opengameart.org/content/lpc-revised-workshop-tilesets) supply windows, throne, curtain, arms, lamps, tableware, paintings, lute, plants and furniture. See the existing [source record](RESEARCH.md) and the licensing files in this repository.

**New carriage art** comes from [Medieval Cart Prop](https://opengameart.org/content/medieval-cart-prop) by [Bleed's Game Art](https://www.patreon.com/bleed), licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Five angles of the same four-wheeled cargo wagon were adapted from the [isometric sheet archive](https://opengameart.org/sites/default/files/cart_isometric_0.zip). The importer resizes the views, thresholds alpha and reduces the palette. The map compiler grades the wood and tilts the forest wagon. Each view uses a distinct direction. The broken cart inspection uses the same art as the encounter. The route still has a loose wheel, Clover's bell and the highwayman. The wagons are stationary scenery.

## Engineering handoff

- `pipeline/keep.py` and `pipeline/district.py` place the full porcelain topiary, crop complete produce boxes, fix the kitchen oven, remove the clipped lower-court barrel and stage the five wagons. The general town camera resolves 768 by 384 world pixels below the status bar. The HUD uses the same projection. Walk up to an object to bring it within view. Outdoor maps scroll at the edges.
- The old forest and village vehicles were already baked into the backgrounds. The replacement plates are committed as `pipeline/wood.png` and `pipeline/village.png`. Only rebuilding those base plates requires the original raw/ref LPC workspace and `python3 pipeline/carts261.py /path/to/workspace`. The five converted views live under `pipeline/wains/`. To reimport the downloaded ZIP run `python3 pipeline/wains/import.py /path/to/cart_isometric_0.zip`.
- `main.c` owns 12 new objects. Their map IDs start at 85. They enter a separate dialogue range starting at 900 so the summons and the animal menu keep their existing IDs. `bonds.h` handles clues, return visits, rewards and the lute. `gallery.h` shows the full paintings, their inscriptions and the other inspection objects. `pause.h` and `pause_art.h` supply the four journal entries.
- Disk format 2110 is 504 bytes. It extends the 496-byte 2100 record with a 32-bit discovery field and four relationship bytes. Old slot prefixes are validated before migration. Keep a copy of earlier saves if you plan to downgrade. A previous executable cannot load a newly written 2110 record.
- From `bells/`, run `python3 tools/restore.py`, `python3 pipeline/keep.py`, `bash test.sh`, then `bash build.sh` with the toolchain described in [the earlier build notes](BUILD290.md). `NO_STILLS=1` skips screenshots. `WEBP_STILLS=1` writes compressed captures to `out/` using ImageMagick. With the default PPM output, run `bash tools/screens.sh` to refresh gallery art. Run `bash video.sh lore ./lore_test demo` to rebuild the 1,100-frame tour. Copy the movie to `release/High-Gallery.mp4`.
- `python3 tools/release.py` splits the Windows EXE and updates the manifest. `python3 tools/repository_page.py` generates the offline page plus the lighter GitHub launcher. `python3 tools/download_page.py` builds the hosted layout. The older animal, menu and road recordings retain their earlier scenes. The new stills and High Gallery film show this revision.

## Verification

The native suite passed the chapter walk, alternate route, 54 passages across 28 maps, all 96 interaction targets, ten businesses, inventory, crafting, animal care, sound, menu and saves. The furnishing audit compares all 231 pairs of tracked properties. The new `lore_test.c` also exercises decline and retry, both reward choices, one-time payout, the live forge and kitchen prices, the reversed tune and 2100 record migration. Its isolated tour uses preset first-quest flags and moves between test locations.

The unsigned x64 build started under Wine with a separate profile and wrote its own autosave and manual slot. The hosted EXE and ZIP passed download hash checks. Chromium played all five clips, loaded the gallery at desktop and phone widths and downloaded the same game from the self-contained page with networking disabled. Actual Windows hardware was not tested.

The executable is 60,040,192 bytes. SHA-256 is `8350655f9856a4504758b4348e58ac003d4a81eab78aa2b06cc053fb8087f791`.
