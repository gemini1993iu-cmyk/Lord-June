# Fifteen Seals · Build 5.6.0

[Windows download page](../Download-Lord-June.html) · [Watch the new preview](../release/Service.mp4) · [Release hashes](../release/manifest.json)

![Chamberlain Veyran offers June a warrant](../tools/art/veyran560.webp)

## Getting started

Choose **Begin the tale** to play the new opening. June earns a silver a day tracking livestock. Three days on the road paid thirty-six copper. Ansel kept four for the attic and the fire. June has thirty-two left for meals, tools or a little trade. Read the wage slip by his desk. Try the chest and look under the white rug.

Perrin brings word of paid work. Go down the south stairs, leave the Brass Hart and walk north to the main road. Turn west for the keep. Veyran wears a blue coat just to the left of the stairs in the lower court. Press **E** to talk, move the gold arrow with the direction keys and use **E** or **Enter** to answer. Clicking an answer also works. In the chapel, **P** opens the bell arrangement desk.

Accept one warrant at a time. The line beneath the location and the pause journal give the current lead. Investigate the named object first if the warrant requires evidence. Visit the witness, decide what June will do and return to Veyran. Sign the report to collect a wage and one seal. You can defer signing or refuse the next job without losing progress. Only a signed household report counts. The parcel trade, animal care, friendship errands and secret rooms are separate.

The forge opens at two seals, the chapel at four, the high gallery at six, the infirmary at eight and the archives at ten. Only at **fifteen** can June go up one flight and take the west door into the King's Hall. Hear the King out to receive the Mondu assignment. Sir Alden still checks June's sword work before the east gate opens. The direct Chapter II option on the title screen is a separate start and replaces Continue after confirmation.

## Handing the game on

This build starts from the 5.5.0 main commit 2ea093865edb7ac28f0cd47bd36a3d6284fed712. Keep the 600-byte save prefix intact. The four new bytes are jobs, duty and a 16-bit choice history. Duty 0 means available, 1 means investigating, 3 means proof acquired, and 2 means report due. The signed report alone advances the count. The second reply earns a copper more and sets that warrant's bit. The report reflects that decision. A majority of first replies changes Veyran's final assessment, and the final coat decision changes the King's first line.

Build 5.6.0 writes 604-byte records with disk version 5600. Older saves with the King's mission or training already underway retain their access. Older pre-audience records inside gated rooms return to the lower court. Keep backups before upgrading. Older executables cannot read the new format.

* Court content and progression live in court.h. Actor IDs 97 through 104 are object indices, separate from dialogue numbers. The work dialogue range begins at 960. Use serve before ordinary relic handling and keep needSeal and rankOf shared by loading, doors and prompts.
* Speech, witness conversations, shop greetings, jobs, paid entry and service offers use the same conversation renderer in speech.h. The foreground changes when June speaks. Books, evidence exhibits, the stock grid, equipment selection, music input and puzzle displays have their own controls. Compose the shot from the atlas photographs and unit portraits, then draw the subtitles and the same reply rectangles used for input. The actors are illustrated 2D layers. The game has no 3D dialogue or facial capture.
* Main room rendering sorts characters and animals by foot position. The camera uses a wider 896 by 448 market view. The cave uses its own projection. The full room resolves from double resolution at pixel centres. The compass moves when June approaches its usual position. Scrolling maps still show partial scenery at the viewport edge.
* The original 5.5 shop furnishing script also painted zone 4. Run **python3 pipeline/service.py** last if rebuilding those environments. It owns the attic colour, depth and walk masks. The original white rug remains a secret location.
* Run **python3 tools/restore.py** in bells to verify and unpack the nine parts. **bash build.sh** builds with Zig and **python3 tools/check_release.py** checks the rebuilt executable. **NO_STILLS=1 bash test.sh** runs the native tests. **python3 tools/page.py** builds the self-contained local HTML. The smaller checked-in launcher retrieves and verifies the parts from GitHub.
* To record the new reel, compile court_demo.c against out/codec.o with libm. Run **WEBP_STILLS=1 MAX_RATE=805k bash video.sh service ./court_demo**. The video is a cut tour. The first two warrants use game actions. The final audience uses a completed checkpoint. The full playable route is tested independently by run.c.

## Sources and design decisions

* Mark Cartwright's [The Household Staff in an English Medieval Castle](https://www.worldhistory.org/article/1234/the-household-staff-in-an-english-medieval-castle/) distinguishes the chamberlain's household and wardrobe duties from the usher's control over entry. This informed Veyran's investigation, the guards' role at the doors and the linen workers' evidence. The seals and supernatural case are fictional.
* [Kenneth Hodges' Medieval Price List](https://medieval.ucdavis.edu/120D/Money.html) separates wages from food, shelter and light. June keeps the established Aster pay scale. His tools, clean single bed, storage and work desk signal a steady income.
* [Xbox Accessibility Guideline 104](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/104) informed the speaker identifier, outlined text and placement away from the choices. The player's reference informed the side framing, gold arrow and unboxed replies.
* [The portrait source list](portraits.tsv) pins all 38 paintings from the existing Wesnoth unit collection by revision and checksum. See [the portrait license](Portrait-license.txt) and [the existing asset register](../SOURCES.md). The court sprites use layered LPC clothing. The attic uses the existing LPC sheets. No generated world imagery was added.
* [Poly Haven](https://polyhaven.com/license) supplies the CC0 panoramas. The [file list](views.tsv) records each original URL and SHA-256. The perspective views in pipeline/views.py come from those panoramas. The packed release needs no network to play.

## Test coverage and limits

The full input route uses movement and interaction controls to complete all fifteen warrants, the audience, training and the journey to the cave. The court regression exercises both sides of all six locks, old records, the second choice in all fifteen jobs, deferred signatures, payments, captured pointer regions and rendering. A separate native run enabled address, undefined-behaviour and bounds checks on the court test. The existing tests cover the shops, combat, secrets, controls, save slots, pets, cave progression and audio. The executable was launched under Wine with a separate profile. It wrote a 604-byte save. Title, chart and inventory captures were checked. No Windows sound device was available there. The 83-second preview includes the game mix and was checked separately. Neither these checks nor visual inspection of the maps can rule out every possible frame, device or input combination.

The feed sellers also use this conversation system. A click buys the item on that exact row. Leave closes the shop without spending. Greeting, naming and feeding the animals themselves remain separate animal care actions. Each portion costs one copper.
