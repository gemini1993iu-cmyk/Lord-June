Current release · [Build 5.2.0 encounters, art, research and QA](BUILD520.md) · [Previous release](BUILD512.md)

# Build 2.5 art and sound sources

## The game

The original Bells archive is preserved in June.part00 through June.part02. [The original inventory](../SOURCES.md) describes those files. The player’s movement, blade and battle sheets retain the teal hood. [The release comparison](bells-identity.txt) lists the matching original assets. The game opens on its original landscape. The narrative uses the eight full-size JPEG plates supplied by the game owner, in reverse of upload order. The camera stays fixed and the lamp casts a warm penumbra over each print. The old cinematic model data is excluded from this build.

## Interiors and roads

The maps use downloaded Liberated Pixel Cup art. The 32-pixel source grids under pipeline/sheets/ can be inspected alongside pipeline/keep.py. No generative image service was used for the new scenes, character costumes or transitions. The tea-coloured light, shadow under the furnishings, changes in floor material and framing are part of the level composition.

- [Castle interior](https://opengameart.org/content/lpc-interior-castle-tiles), [Castle Mega Pack](https://opengameart.org/content/lpc-castle-mega-pack) and [Castle](https://opengameart.org/content/lpc-castle) supply flat masonry, border returns, steps, door arches and glass. The three landings reflect different uses of the same building.
- [Revised object kit](https://opengameart.org/content/lpc-revised-base-object-kit), [City Inside](https://opengameart.org/content/lpc-city-inside), [House interior](https://opengameart.org/content/lpc-house-interior-and-decorations) and [Tavern](https://opengameart.org/content/lpc-tavern) supply the chamber, shelves, furnishings, altar objects, hanging pot and ovens. The [revised workshop](https://opengameart.org/content/lpc-revised-workshop-tilesets) supplies the smithy.
- [City Outside](https://opengameart.org/content/lpc-city-outside), [Medieval Village Decorations](https://opengameart.org/content/lpc-medieval-village-decorations) and [seasonal terrain and buildings](https://opengameart.org/content/lpc-revised-fully-configured-4-seasons-tilesets-for-tiled-map-editor) supply the market, shopfronts, vehicles, stalls and stonework. Edrin stands beside the wagon and spare wheel. The game keeps poultry in the village.
- [Detailed tile and character records](keep-media.txt), [original media notes](MEDIA.txt), [market sources](decoration_medieval.txt) and [additional LPC credits](lpc-extra.txt) accompany the release. These files include historical material from earlier builds. Licence terms belong to the respective media.

## Cast and type

The [Universal LPC generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/5062450da9533a28e24c80fb5da959af3c225b82/spritesheets) provides bodies, hair, beards, footwear, armour, robes and accessories. The new recipes use the portraits as wardrobe references. Battle and idle frames use the same feet anchor. The dialogue uses antialiased [Spectral](https://fonts.google.com/specimen/Spectral), with [Cinzel](https://fonts.google.com/specimen/Cinzel) for display text. Both fonts and OFL terms are in tools/art.

- Close-ups come from generic unit paintings in [the Wesnoth art library](https://github.com/wesnoth/wesnoth/tree/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76/data/core/images/portraits). The [download manifest](portraits.tsv) records all 20 upstream URLs, IDs and SHA-256 values, including the hooded human mage for June. See the [licence](Portrait-license.txt) and [upstream contributor list](https://github.com/wesnoth/wesnoth/blob/a9a40567cd237ca0ce6f1842ebb06d9a6b23da76/data/core/about.cfg). The game selects the crop, mirrors June, dyes the hood, reduces colour levels and displays in two-pixel steps. They are adaptations of painted busts, with a different finish from the supplied hand-pixelled example.

## Sound

[Footsteps on different surfaces](https://opengameart.org/content/footsteps-on-different-surfaces) supplies four strikes per surface, converted to mono, trimmed and normalised before use. [Footstep records](footsteps.txt) list the contributing recordists and licences. The mixers layer these over the location’s ambience with an alternating stereo offset. The first reading of the battle uses crossing blades. The split earth has a heavy impact and a quieter aftermath. The final answering bell hangs over a reduced music bed.

- pipeline/music.py defines the score, cue lists, instruments, timing and effect conversions. The original score uses [FluidR3 GM samples by Frank Wen](https://github.com/gleitz/midi-js-soundfonts) with ocarina, strings, harp, winds, choir and percussion. Nine arrangements occupy IDs 0–4 and 35–38. For an audio rebake, pipeline/mix.py makes the initial clips, then music.py replaces the first five and adds the other pieces. Effect and ambience suppliers include [Mixkit](https://mixkit.co/license/) and OpenGameArt. These scripts require original recordings, the soundfont instrument JS files, NumPy and FFmpeg. Compile into a game before distribution and review original permissions for standalone use.

## Design research

- The [Bayeux Museum's continuous battle narrative](https://www.bayeuxmuseum.com/en/the-bayeux-tapestry/discover-the-bayeux-tapestry/) informed the progression from ordinary life to invasion, fighting and loss. The opening bell returns after the flood. The ford is repeated as a memory in the brass plate, market verse, marked tree and loaf.
- [The Met on medieval books](https://www.metmuseum.org/essays/the-art-of-the-book-in-the-middle-ages) informed the restrained gold text divisions and chapter markers. The film keeps its captions clear of the battle instead of obscuring the combatants.
- [Nintendo's sound interview](https://iwataasks.nintendo.com/interviews/3ds/zelda-ocarina-of-time/0/2/) informed distance, decay and the way a short musical phrase becomes playable. D–F♯–A–E returns as the chapel exercise. The mixer crossfades between areas, changes the stereo delay in stone rooms and the woods, ducks music under conversations and leaves space around the prayer. No art or recordings from these research references were imported.
