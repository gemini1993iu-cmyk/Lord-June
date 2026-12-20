# Build 1 materials and tools

The Windows release carries all runtime resources. The original inputs and their preparation scripts are included where available. The original assets mix downloaded work, procedural art and a generated portrait sheet. Those choices are documented here to guide replacements.

## Art and 3D

[art.py](../art.py) paints the maps and collision masks, starting with random seed 256. [objects.py](../objects.py) draws the people, UI icons, icon file and seal. [bookart.py](../bookart.py) produces the book textures. Both use drawing helpers from the beginning of art.py. Preserve the `def palace` split point or refactor those imports together.

[faces.png](../assets/faces.png) is the complete AI-generated portrait sheet from this release. It is the sole source for those portraits. The dialogue renderer crops the sheet. The next version calls for actual animated models. [prepare.py](../prepare.py) constructs Omnia procedurally and imports ten GLB files for the book. A mesh stores three XYZ positions and a packed RGB color per triangle as little-endian `<9fI`. It does not preserve a GLB's animation or skeleton. Start from the files in `raw/` for rigging work.

The following Poly Pizza listings were identified in the original CC0 search results. The IDs link to the source listings. The GLBs retain their working filenames.

| Source file | Model |
| --- | --- |
| d2.glb | [Evil Wizard](https://poly.pizza/m/bdxawstqtq) |
| d3.glb | [Blue Demon](https://poly.pizza/m/S7jYW6Amye) |
| cottage3.glb | [Small Farm](https://poly.pizza/m/nELNHkk0Uh) |
| windmill1.glb | [Windmill](https://poly.pizza/m/WUbU1Nct2W) |
| villager0.glb | [Farmer](https://poly.pizza/m/7pn3R6hPvE) |
| mountain2.glb | [Mountain](https://poly.pizza/m/7HYR2s9JVi) |
| skeleton0.glb | [Skeleton](https://poly.pizza/m/wODZYCgX5Z) |

Three additional Poly Pizza inputs are the pine (`ppt.glb`, node `Pine_5`), large building (`ppc.glb`, node `Wonder_SecondAge_Level2`) and winged demon (`ppd.glb`). The precise listing links for these three are unconfirmed. Recheck their author and terms before reusing them separately.

## Text and codecs

- Google Fonts supplied [Almendra Bold](https://fonts.google.com/specimen/Almendra), [Jacquard 24](https://fonts.google.com/specimen/Jacquard+24) and [Jersey 10](https://fonts.google.com/specimen/Jersey+10). Their inputs are `alm.ttf`, `j.ttf` and `j10.ttf`. SIL Open Font License notices are in [license0.txt](../assets/license0.txt), [license1.txt](../assets/license1.txt) and [license2.txt](../assets/license2.txt), respectively.
- [stb](https://github.com/nothings/stb) supplies stb_image 2.34 in `raw/stbi.h` and stb_vorbis 1.25 in `raw/stb.h`. The source headers contain their own license text.

## Music and effects

[music.py](../music.py) synthesizes the music (`fable`, `hearth`, `lane`) and five short cues. The remaining 18 sounds are edited [Mixkit](https://mixkit.co/free-sound-effects/) recordings. See [license terms](https://mixkit.co/license/) and [audio.tsv](audio.tsv) for IDs and SHA-256 hashes of the original WAV inputs and game OGGs. The final loop in music.py specifies offsets, lengths and fades.

The recordings are embedded in the game. The Git tree omits standalone copies of the Mixkit effects. [restore.py](../tools/restore.py) checks the original EXE, reads the packed data and restores only missing effects to the local working folder. A normal build needs no network. To edit the mix, the optional [fetch_audio.py](../tools/fetch_audio.py) downloads the original WAVs from Mixkit and verifies each before use. Third-party URLs may change.

## Optional asset regeneration

Work from the project root on a branch or a separate copy. These commands overwrite outputs. Python 3.12 with the versions in [requirements-art.txt](../requirements-art.txt) was used for the art tools. Run just the stages needed.

```sh
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -r requirements-art.txt
python3 art.py
python3 objects.py
python3 bookart.py
python3 prepare.py
# Only for sound editing, with FFmpeg and libvorbis available
python3 tools/fetch_audio.py
python3 music.py
bash build.sh
bash test.sh
```

An encoder or library version change can alter output hashes. The reference release and its packed assets are the baseline for comparisons. Never place scratch files in `assets/`. The packer includes every visible entry in lexical order, with a 24-byte name, 32-bit length, payload padded to four bytes and a final 28-byte zero record. Use short ASCII filenames and a little-endian host.

Historical helpers in `tools/` include research scripts for local HTML snapshots, a download utility, a test input helper for an isolated X11 session and the original shell wrappers. They rely on the original working environment, including files outside the project. Use the root scripts for current builds. Browsing caches, compiler binaries, operating-system packages, personal saves and later builds are excluded.
