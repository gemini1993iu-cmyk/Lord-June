# The Legend of Lord June

[Build 5.6.0 research, artwork and sources](notes/BUILD560.md) · [Camera views](notes/views.tsv) · [Portraits](notes/portraits.tsv)

[Build 5.5.0 stock, lodging and coin sources](notes/BUILD550.md) · [Per-item source table](pipeline/goods.tsv)

## Chapter I · Original Bells 2.0 asset sources

For the current 2.5 prologue, score, portraits and expanded world see [the media and research notes](notes/RESEARCH.md). This inventory documents the preserved three-part archive.

The Windows build stores all game media locally. The following links identify the artist libraries and source files used for this revision. No download, account or network connection is required to play.

### Characters and motion

The [Universal LPC spritesheet library](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/master/spritesheets) supplied the bodies, heads, clothing, armour and movement frames. June's teal hood, the court's blue and the stranger's red use coordinated palette changes. Kirodu's vest was widened. The [arming sword](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/master/spritesheets/weapon/sword/arming) uses front and rear layers, four directions and the six-frame slash sequence.

### Places

- The King's Hall uses the [castle mega pack](https://opengameart.org/content/lpc-castle-mega-pack), [castle interior](https://opengameart.org/content/lpc-interior-castle-tiles), [castle banners](https://opengameart.org/content/lpc-castle) and [animated torches](https://opengameart.org/content/lpc-animated-torch).
- The King's Way uses [trees](https://opengameart.org/content/lpc-trees), [plants and fallen timber](https://opengameart.org/content/lpc-flowers-plants-fungi-wood), [terrain](https://opengameart.org/content/lpc-terrains) and [seasonal scenery](https://opengameart.org/content/lpc-revised-fully-configured-4-seasons-tilesets-for-tiled-map-editor).
- Mondu uses [farm tiles](https://opengameart.org/content/lpc-farm), [village decorations](https://opengameart.org/content/lpc-medieval-village-decorations), [cottages](https://opengameart.org/content/lpc-thatched-roof-cottage) and [farm animals](https://opengameart.org/content/lpc-style-farm-animals).
- Lorkarada uses [mountains and caves](https://opengameart.org/content/lpc-mountains), forest scenery and castle stonework.

The maps were composed for this chapter from these tiles. The game supplies collision boundaries, colour grading, torchlight, moving dust and mist.

### Prologue

[Poly Haven](https://polyhaven.com/license) supplied the textured models and photographic panoramas. The game projects the environments into cinematic views and renders the models with a moving camera, animated objects and lighting.

| Scene | Material |
|---|---|
| Gates of Hell | [Large Castle Door](https://polyhaven.com/a/large_castle_door) and [Zavelstein cellar](https://polyhaven.com/a/castle_zavelstein_cellar) |
| Prayer | [Brass Candleholders](https://polyhaven.com/a/brass_candleholders) and [Bellapais cloister](https://polyhaven.com/a/bellapais_abbey_cloister) |
| Omnia | [Gothic Statue](https://polyhaven.com/a/gothic_statue) and [Bellapais ruins](https://polyhaven.com/a/bellapais_abbey_ruins) |
| The war | [Kite Shield](https://polyhaven.com/a/kite_shield) and [Monkstown Castle](https://polyhaven.com/a/monkstown_castle) |
| The Force of Amina | [Ornate Medieval Dagger](https://polyhaven.com/a/ornate_medieval_dagger) and [Kiara at dusk](https://polyhaven.com/a/kiara_9_dusk) |

The other locations come from [Autumn Hill View](https://polyhaven.com/a/autumn_hill_view), [Teutonic Castle Moat](https://polyhaven.com/a/teutonic_castle_moat), [Roofless Ruins](https://polyhaven.com/a/roofless_ruins), [Mossy Forest](https://polyhaven.com/a/mossy_forest), [Drakensberg](https://polyhaven.com/a/drakensberg_solitary_mountain), [Farm Sunset](https://polyhaven.com/a/farm_sunset) and [Forest Cave](https://polyhaven.com/a/forest_cave).

### Sound and type

The score uses [Laments of the War](https://opengameart.org/content/laments-of-the-war), [OSARE Unrest](https://opengameart.org/content/osare-unrest-theme), [The Field of Dreams](https://opengameart.org/content/the-field-of-dreams), [Town Theme](https://opengameart.org/content/town-theme-rpg) and [Town in Ruins](https://opengameart.org/content/town-in-ruins-loop).

Foley comes from [Tinysized SFX](https://opengameart.org/content/fantasy-sound-effects-tinysized-sfx), [RPG Sound Pack](https://opengameart.org/content/rpg-sound-pack), [Footsteps on Different Surfaces](https://opengameart.org/content/footsteps-on-different-surfaces), [Forest Ambience](https://opengameart.org/content/forest-ambience) and [Mixkit](https://mixkit.co/free-sound-effects/). Mixkit sound IDs are 603, 623, 1329, 1331 and 1743. The recordings were trimmed, levelled and mixed in the engine.

[Cinzel](https://fonts.google.com/specimen/Cinzel) is used for titles and [Spectral](https://fonts.google.com/specimen/Spectral) for narrative, dialogue and controls.


## The Drowned Reach

The river and moorings use the existing [LPC Forest](https://opengameart.org/content/lpc-forest) sheet in `pipeline/shadows/LPC_forest_0.zip`. Its credits and licence are in `LPC_forest/credits.txt` within that archive. The road, counting house, LPC clothing layers, patrols, soundtrack and ambient recordings come from the repository's existing collections.

The [Horned Skull by Lorc](https://game-icons.net/1x1/lorc/horned-skull.html) is available under [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/). The [source SVG](https://github.com/game-icons/icons/blob/master/lorc/horned-skull.svg) is preserved in `reach/horned-skull.svg`. Inkscape rasterised a 256 px mask. The game derives a distressed metal relief from it and divides it between the two leaves of Morada.
