# The Music Room · Build 5.8.0

This release continues [The Soul Tithe](BUILD570.md). It preserves the 5.7.0 story, room keys, permissions, and save layout. In conversation, the game now blurs the live scene before it draws either actor, the speaker’s name, choices and subtitles. The chapel prayer and merchant conversations use the same camera treatment.

## Personal music

Download [the HTML file](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) and open it in a current desktop browser. The HTML on GitHub fetches verified game data on download. In the hosted Music Room you can also choose **Save offline music room** to get a larger HTML with the game already included.

1. Choose a scene in **Music room**. Start with **Title screen** for the menu, **War of Melior** for the parchment prologue, or **June’s attic** for the first room.
2. Drop one track onto the scene or choose **Add track**. The audio player previews the converted loop. Repeat for other scenes. **My tracks** shows only the scenes you changed.
3. Choose **Download my game**. Run the resulting Windows x64 EXE. The game needs no separate music folder. Download again after changes. **Remove** restores the original cue. **Game & previews** always offers the original game.

The page stores the converted audio and file names in the current browser’s IndexedDB. They never go to the server. A local file, a different browser and the hosted page can have different storage. Private browsing and clearing site data may erase assignments. Keep the source recordings. A personalised EXE contains the audio, so treat it as private.

The audio decoder depends on the browser. Use WAV or MP3 if an import fails. Maximum input is 120 MB and ten minutes per track. Stereo at 24 kHz uses about 5.5 MiB per minute. The complete download is limited to 1 GiB.

## Scene guide

| Select | Where it plays |
| --- | --- |
| Title screen | The start menu |
| War of Melior | All eight illustrations, about 66 seconds at normal speed |
| Aster | Nine scenes including June’s attic, the Hart, the market, the public shops and the east gate |
| The castle | Nine rooms across three floors |
| The road | Separate cues for travel on the King’s Way and the stranger’s duel |
| Mondu | Eight scenes including the streets, Grey Mare, both rented rooms and four shops |
| Hidden rooms | Each of the six hidden locations |
| Lorkarada | The entrance and each of the six depths, including roaming hunters |
| Guardians | One track per guardian, including reinforcements and rematches |

Dialogue lowers the score. The spirit organ takes priority while June plays. F6 changes the music level, F7 ambience, F8 effects. The original score stays on all untouched scenes, including intentional silence. A custom cue on the Meluva Steps plays even though the original floor has no music.

## Reproducing the release

Run these commands from `bells/`. The unsigned Windows x64 game is 87,925,248 bytes. Its SHA-256 before customisation is `9ee7b1c4b8253b7181224b5fc6e29a31d313e8231f693f98ebe40231df4dcd7c`.

* `python3 tools/assemble570.py --latest` rebuilds the verified 5.8.0 executable from the checked-in page and the shared 5.6.0 parts. No network is needed. Omit the flag for the retained 5.7.0 executable.
* `python3 tools/restore.py` restores the base assets and verifies the immutable 5.6.0 executable. `bash build.sh` compiles the current source with Zig. The packer still overlays the files in `soul/`. Keep the shared manifest and releases intact.
* `NO_STILLS=1 bash test.sh` runs the native regression suite. For page assets, run `WEBP_STILLS=1 ./access_test`, then `gcc -I. -O2 -ffast-math -DCHECK_ATLAS score_frames.c out/codec.o -lm -o out/score_frames` and `WEBP_STILLS=1 ./out/score_frames`. These operations use ImageMagick. Unset NO_STILLS before taking captures.
* `python3 tools/music_page.py --package` uses Pillow to build the small launcher, the hosted page, Windows ZIP and offline HTML. Use `tools/download_server.py` to serve the hosted page and `python3 tools/test_music.py` to test it with Chromium, Playwright and FFmpeg. The older page generators belong to archived releases.
* The current checkout retains the 5.5.0 and 5.6.0 executable parts. The 5.7.0 launcher is now in `release/Launcher-5.7.0.html`. Earlier Windows releases, split binaries and the original archive were removed from active downloads. The original asset digests and the original cave mask are kept separately for verification and map generation. Source history and reference footage remain available.

## Audio format and tests

`soundtrack.h` reads a bounded, read-only Windows file mapping. The appended bytes are little-endian interleaved stereo signed 16-bit PCM at 24,000 Hz in ascending cue order. The footer contains 49 little-endian unsigned 32-bit byte lengths and the eight ASCII bytes `BELLPCM1`. Slots 0–39 are the map IDs. Slots 40–42 are title, prologue and duel. Slots 43–48 are guardians in depth order. A zero length keeps the stock cue. Validate all sizes before exposing any pointer to the mixer. File names and metadata are absent from the download. Preserve these IDs when extending the catalog.

The native suite checks 13 live dialogue backgrounds, music crossfades, cue selection, malformed data, mute, ducking, fallback, effects and the existing gameplay tests. Browser checks include imported WAV, MP3 and Ogg test signals, rejection of invalid audio, persistence, replacement, removal, the complete original executable and a personalised export. A Windows run under Wine with audio captured through ALSA confirmed 440 Hz on the title screen and 660 Hz in the attic, with the original prologue between them. No test signals are included in the release.
