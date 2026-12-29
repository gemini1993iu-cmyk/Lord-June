# The porter’s coat · The Soul Tithe 6.2.1

[Download the Windows launcher](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/release/Lord-June-6.2.1-Launcher.zip) · [Watch four encounters](../release/June-6.2.1.mp4?raw=true) · [Compare all 85 speakers](../tools/art/company621.webp)

Extract the ZIP and open **Lord-June-6.2.1.html** in Edge or Chrome. Click **Download for Windows**. The launcher uses an internet connection to verify and assemble the unsigned x64 executable. Play offline once it downloads. Existing saves and music assignments use the same formats.

## A short walk through the castle

Look for the feather in Veyran’s cap in the lower court. Press **E** beside him. The chamberlain handles petitions and grants access to the higher floors. The cook’s fire is to the west. Adra keeps the linen there. Later, up in the high gallery, ask Ivara where the name goes on a porter’s coat.

| On the floor | In conversation |
| --- | --- |
| ![Veyran in the lower court](../tools/art/barracks621.webp) | ![Chamberlain Veyran](../tools/art/veyran621.webp) |
| ![Adra in the kitchen](../tools/art/kitchen621.webp) | ![Adra remembers her brother](../tools/art/adra621.webp) |
| ![Ivara in the gallery](../tools/art/gallery621.webp) | ![Ivara checks the coats](../tools/art/ivara621.webp) |

The royal household is human. Ivara wears a white collar and has short dark hair. The woodland folk have business elsewhere. Iona trades cloth, her sister Irna buys wool and Vara has come down from the pines looking for a bed. Tamra watches the road. Sela works in the castle. Risan holds the cold room key.

## For the next developer

Work under **bells/**, starting from this release. The parent was `a8b4bf9`. For the story behind Perrin, Torven and the bent wing, see [the previous notes](BUILD620.md). The portrait system described there has changed.

- [The roster](../pipeline/company.txt) pairs a map slot with a painting, body and costume. **company.h** is generated. Keep existing slot numbers and save indices stable. There are 27 fixed speakers, 10 shopkeepers, 6 stall attendants and 42 walkers. Maud has a map sprite and a guild menu. She is outside the dialogue count.
- [The sprite loader](../cast.h) reads a sheet per person. Walkers use nine frames in each of four directions. Fixed posts use four standing views. Hair, hoods, armour, skin tones and uniforms carry across the change of scale. Painted faces and tiny pixel sprites have different levels of detail. A returning character keeps their own face.
- **speech.h** selects the actor for the current line. **performance.h** uses the bridge of the nose or the visor as a framing anchor. Eleven poses change the angle, light, distance and focus. A pose settles and holds. Keep eyes and lips in the painting. There is no procedural blink, moving pupil, painted mouth overlay or lip sync.
- Fenn, Ludas, Merel, Arven, Kelvan and Dasro staff the produce and feed counters. Ludas handles the cheese in the castle kitchen. Merel stands by the grape baskets, clear of the Mondu inn threshold. When moving a stand, check the speaker, contact point, purchase menu, collision and nearby doors together.
- **acting_test.c** checks the roster, front views, settled faces, both sides of conversations, reaction shots and speaker changes. **tools/lineup.c** draws the comparison sheet from the loaded game assets. Review it at full size when changing an outfit. Distinct IDs alone cannot establish a visual match.

## Art sources

The [source manifest](Company.tsv) records the 114 pinned downloads and their SHA-256 values. [Flare](https://github.com/flareteam/flare-game/tree/86e46ac1dd408b2dd5333d68073923e098e8bb3f/mods/fantasycore/images/portraits) supplied 29 human portraits. Keep the [artists’ credits](Flare-art.txt) and [CC BY-SA 3.0 terms](Flare-CC-BY-SA-3.txt) with them. Existing painted fantasy portraits remain in the project. See also [Echoes](Echoes.tsv).

The [Universal LPC generator](https://github.com/LiberatedPixelCup/Universal-LPC-Spritesheet-Character-Generator/tree/5062450da9533a28e24c80fb5da959af3c225b82) supplied the body and wardrobe layers. The [per-layer record](Company-LPC.csv) includes authors, source links and licensing options. Layers were combined and recoloured for the cast. Keep these records when redistributing. No generated illustrations or personal music are included in this update.

## Rebuild and inspect

Use Zig 0.14.1, GCC, Python with Pillow, ImageMagick and FFmpeg. The checked-in **pipeline/ensemble.zip** is sufficient to build the cast offline. To change the roster, edit **pipeline/company.txt** and run **python3 pipeline/ensemble.py** with NumPy and Pillow first. This verifies any needed downloads against the manifest. Review the regenerated credits, archive and header together.

```sh
python3 tools/restore.py
bash build.sh
NO_STILLS=1 bash test.sh
WEBP_STILLS=1 ./ward_test
WEBP_STILLS=1 ./undertow_test
WEBP_STILLS=1 ./reach_test
WEBP_STILLS=1 ./acting_test
gcc -O1 -DCHECK_ATLAS -ffast-math score_frames.c out/codec.o -lm -o out/score_frames
WEBP_STILLS=1 ./out/score_frames
bash tools/lineup.sh
bash tools/reel621.sh
python3 tools/music_page.py --package
python3 tools/launcher621.py
python3 tools/assemble570.py --latest
python3 tools/test_automix.py
```

Recompile **score_test** along with the game before testing music exports. A stale executable looks for retired ward sheets. With the download server running locally on port 3000, **python3 tools/test_music.py** checks browser exports. Both browser tests use synthetic tones in isolated sessions.

The release checks covered 85 speaker identities, all 42 wandering residents, 58 directed passages, 104 interaction points, court permissions, shops, equipment, animals, saves, journal responses, the guild and the two cave extensions. The Windows opening, dialogue choices and return to the attic were exercised under Wine. Native Windows was unavailable.

## Release files

The HTML launcher uses nine immutable 5.6.0 base parts and one [6.2.1 update](../release/June-6.2.1-7a643e0c0a06.bin). Preserve these paths. Use **python3 tools/assemble570.py --620** to reconstruct the prior build.

| File | SHA-256 |
| --- | --- |
| Lord-June-Build-6.2.1.exe (100,365,312 bytes) | `28968821791b0bfa8ff181aa694bded05bbf12340c4c637bf97a34d98c515e7d` |
| Lord-June-6.2.1-Launcher.zip | `8e00bbfb0e729760dac85c31457587a4b27658fc57598da1506b72d6cf5b1ffa` |
| June-6.2.1-7a643e0c0a06.bin | `7a643e0c0a06c497294226565144a671518d6c0d4a7253b6dfc08dc042544fc8` |
