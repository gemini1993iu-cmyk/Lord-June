# A Day’s Pay · Build 5.5.0

[Windows launcher](../Download-Lord-June.html) · [Gameplay with sound](../release/Guild.mp4) · [Windows checksums](../release/manifest.json) · [Previous build](BUILD540.md)

![A morning at the Brass Hart](../tools/art/tavern550.webp)

## June’s first morning

Start Chapter I with **Begin the tale**. June works as a tracker. Three days on the road earned him three silver. Ansel has taken four copper for a night at the Brass Hart. June wakes with **2 silver and 8 copper**. Read the bill at the clock, rest beside the bed or examine the fur rug. The rug keeps its discoveries and the last knock from the prior build.

Take the south stairs to reception. The rented attic is the left door upstairs. Go out to Aster, walk north to the main road and head west. Climb one flight from the lower court. The King waits behind the west door and pays a silver in advance when June accepts his commission. In the High Gallery, the old west door now leads to an infirmary. The castle has no private room for June.

Outside the Brass Hart in Aster, speak to Ansel and pay **4 copper**. At the Bell Inn in Mondu, Nell charges **2 copper**. A payment admits June until he leaves the inn. Walking between the taproom and bedrooms or loading a paid indoor save costs nothing. Cancellation and insufficient funds leave June outside. A new visit requires payment. This is a per-visit rule, with no hidden real-time timer.

## The purse and the road

The purse shows gold, silver and copper. A silver changes for twelve copper. Twenty silver make a gold. The game makes change automatically. The scrip on the trade boards reads 1g, 1s or 1c. A gold represents twenty days of paid work.

Shopkeepers quote a service or open a ledger. For a weapon to wield, choose the smith’s commission or the armourer’s equipment service. A sealed shipment is merchandise. June cannot fight with a customer’s order.

| At the counter | Action |
| --- | --- |
| Ask for paid work | Carry a sealed parcel to a named merchant in the same town. Choose Discuss the parcel at the destination for one silver. Returning it to its sender cancels the job. No bond is required. |
| Browse trade goods | Use arrows or the mouse. The number keys 1 to 4 jump between the four pages of sixteen items. E shows the choice to confirm and E again pays. Esc cancels. |
| Sell or return goods | At the original shop, return an unused lot for a full refund. At its partner across the forest, collect the quoted price. Tab switches between goods and bag. |
| I then P | Check the eight straps, the parcel destination and signed jobs. Use food, herbs or a tincture outside combat for one heart. Return to equipment with P. |

Aster and Mondu pair their apothecaries, forges, clothiers, inns and armouries. Each merchant has 64 exclusive lines. The delivery circuit avoids both paid thresholds so an empty purse cannot lock June out of lodging. Parcels use their own slot. The maximum purse is 9,999 copper. A sale or delivery exceeding the limit leaves the goods with June.

![A counter conversation](../tools/art/counter550.webp)
![Ledger for the West Armoury](../tools/art/shield550.webp)

## Research and artwork

* The [Royal Mint Museum’s account of pounds, shillings and pence](https://www.royalmintmuseum.org.uk/journal/history/pounds-shillings-and-pence/) describes 12 pence to the shilling and 20 shillings to the pound. Melior borrows the divisors. The three metals, the tracker’s wages and the amounts charged in town are design choices.
* [Kenneth Hodges’ Medieval Price List, hosted by UC Davis](https://medieval.ucdavis.edu/120D/Money.html) gives a master carpenter 3d a day and a mason 4d in 1351. Its account of travel in 1331 distinguishes beds, fuel and food, with higher bed rates in London. A capital room here takes a third of a day’s wage. Mondu costs half as much. The records span different years and places, so they provide relative scale.
* [Trade in Medieval Europe](https://www.worldhistory.org/article/1301/trade-in-medieval-europe/) distinguishes local produce from goods transported between towns and describes the role of specialist traders. The Bell buys local meat and vegetables. The Hart sells baking, dairy goods and orchard produce. More costly goods reward taking the forest road.
* [Dungeon Crawl 32×32 tiles](https://opengameart.org/content/dungeon-crawl-32x32-tiles) on OpenGameArt, CC0. Use [the full ZIP](https://opengameart.org/sites/default/files/Dungeon%20Crawl%20Stone%20Soup%20Full_0.zip). Selected generic item sprites cover arms, metals, textiles, bottles, bindings and jewellery.
* [LPC Food](https://opengameart.org/content/lpc-food) by bluecarrot16 and contributors, [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/). See [complete artist and source list](LPC-FOOD.txt) and [the v2 archive](https://opengameart.org/sites/default/files/lpc-food-v2.zip). The sprites are isolated, padded and scaled for display. Stock derived from these sheets and the adapted LPC room art retain CC BY-SA 3.0. The room pass also uses the existing LPC furnishing sheets. See [room sources](keep-media.txt), [additional attribution](lpc-extra.txt) and [original sources](../SOURCES.md).
* [Animated Coins](https://opengameart.org/content/animated-coins) by Clint Bellanger, [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). Original sheets [gold](https://opengameart.org/sites/default/files/coin_gold.png), [silver](https://opengameart.org/sites/default/files/coin_silver.png) and [copper](https://opengameart.org/sites/default/files/coin_copper.png) are indexed as coin0.png through coin2.png. The renderer selects each spinning frame above its ground shadow.
* [Item provenance](../pipeline/goods.tsv) records each stable ID, location, label and archive member or sheet coordinate. [Stock importer](../pipeline/guild.py) verifies both source archives. [Room pass](../pipeline/shoprooms.py) places displays, counter goods and furniture with floor blockers and per-pixel occlusion. Individual sellers still share the common interface, wall materials and equipment systems.

## Reproducing the release

Run the following from bells with Python 3, Pillow, GCC and Zig 0.13.0 installed. Use a separate checkout for testing an older release.

```sh
python3 tools/restore.py
python3 tools/audit_guild.py
python3 tools/verify_bells.py
bash build.sh
python3 tools/check_release.py
python3 tools/repository_page.py
```

The EXE contains all the art and audio. The restore tool joins the release parts and unpacks the assets. The audit compares the two shipping packs. No network access is necessary after checkout. For art changes, restore 5.4.0 at commit 5b57531 into a separate directory, then run the following with the two ZIPs above.

```sh
python3 pipeline/guild.py /path/to/stock.zip /path/to/lpc-food-v2.zip
python3 pipeline/shoprooms.py /path/to/5.4.0/bells/assets
python3 pack.py
```

Keep the goods ID order stable when changing the shop roster. The first 580 bytes of Save retain the old field layout. One previous purse unit converts to one copper to preserve the scale of everyday purchases. A version 5500 record takes 600 bytes and includes eight cargo IDs, a parcel ID, the drop counter and completed job count. Old builds cannot read the new record. Back up local saves before switching versions.

[Counter logic](../counter.h) and [drawing](../counter_art.h) use the same choices for mouse and keyboard. [Purse](../purse.h) displays exact integer change. [Routes](../doors.h) swap the attic and infirmary links. [Replay](../guild_demo.c) uses real input, movement and audio with camera cuts between shops. With out/codec.o built, compile the replay and record it using the existing video script.

```sh
gcc -O1 -ffast-math -DCHECK_ATLAS guild_demo.c out/codec.o -lm -o out/demo
MAX_RATE=1140k bash video.sh out/guild out/demo
```

## Verification

* The prior release contained 603 packed files. This one has 1,246. The distinct PNG count after cropping transparent borders went from 401 to 1,044. All 640 stock images are distinct from each other and from the previous pack’s standalone PNGs. This metric does not count individual frames inside a sprite sheet.
* Thirteen native test programs passed with sprite bounds checking. They ran as forked processes using one initialized asset pack. [Guild tests](../guild_test.c) exercised the two exterior tolls, ten courier routes, all 640 purchase and sale pairs, save migration, cancellation and consumption. The route replay walked from the inn to the castle and on to Lorkarada. Other tests covered both chapters, reachable thresholds, the disclosures and endings, equipment, bosses, travel and input.
* Render review covered the stock sheet, all ten shops, the keeper and ledger screens, the lodging quote, the paper receipt and the new hand positions behind counters. Counter heights now vary with the top of the furniture. Extra room furnishings have distinct collision and image masks.
* The x64 PE and embedded media verified against the manifest. [Windows smoke test](../tools/windows_smoke.c) ran under Wine 10 with an isolated profile, wrote automatic and manual 600-byte saves and exercised loading. The test machine lacks /run/user. A temporary Wine installation used a private runtime path. The game binary was unchanged.
* Chromium verified the EXE and three video downloads from the self-contained page, gallery navigation and the 390-pixel layout. The direct-link page also passed ZIP and offline HTML checks. The guided recording runs 60 seconds at 1152 by 648 with sound.
* Native Windows hardware and every possible combination of pre-existing save flags remain untested. Scripted coverage cannot rule out all glitches.
