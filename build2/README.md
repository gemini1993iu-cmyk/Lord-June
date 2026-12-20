# The Legend of Lord June

**Chapter I · The Missing Herd · Build 2.3.0 for Windows x64**

[Download the HTML launcher (ZIP)](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/build2/Download-Page.zip) · [Prologue MP4](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/build2/release/Melior.mp4) · [Gameplay MP4](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/build2/release/Chapter-One.mp4) · [Developer handoff](notes/HANDOFF.md)

![June and the King in the throne room](tools/art/audience.webp)

Extract the ZIP, open **Lord-June-Download.html** in Edge or Chrome, and select **Download Build 2**. The page joins and verifies the four GitHub files for you. Run the resulting 35,394,560-byte EXE. It is unsigned, runs offline, and needs no installer. The game contains fantasy combat, blood and battlefield casualties.

The bell that once saved Mondu has fallen silent. Begin in June’s quarters, answer the King’s summons, explore the castle, train with Sir Alden, cross Aster and speak with both watchmen at the east gate. Choose how to get past a hungry man in the wood. The evidence you bring to Chief Kirodu changes his testimony. Chapter I ends at the mouth of Lorkarada.

| Input | Action |
|---|---|
| Arrows or WASD | Walk, select a reply, play the chapel tune |
| Shift | Run |
| Enter or E | Speak, examine, confirm, enter a gallery door |
| Space | Practise or strike, pause the prologue |
| Q | Drink a cordial |
| Tab or Escape | Journal and save menu during exploration |
| F6, F7, F8 | Cycle music, ambience and effects levels separately |
| F11, M | Toggle full screen or mute |
| Left, Enter, Tab in the prologue | Previous shot, next shot, skip |

The save is under `%LOCALAPPDATA%\The Legend of Lord June\chapter1-expanded.sav`. Back it up before starting anew. Build 1 has its own save.

### Use a local checkout

Run from this directory. Python 3.11 or newer suffices to restore the shipped game and make a fully offline copy of the download page. These operations require no web access.

```sh
python3 tools/restore.py
python3 tools/page.py --offline
```

Open `out/Lord-June-Download.html` or launch `out/Lord-June-Build-2.3.exe`. For the C source build, run `bash build.sh` with Zig 0.13.0 on Linux. Run `bash test.sh` with GCC for the route simulation. See [test results and commands](notes/QA.md), [sources and research](notes/RESEARCH.md) and [media notices](notes/MEDIA.txt).

The original Windows [Build 1](../README.md) remains at the repository root.

### Serve a local preview

After restoring the release and generating the offline HTML, run `python3 tools/preview.py` and serve only `out/site/` with a static web server. For example, `python3 -m http.server 3000 --bind 127.0.0.1 --directory out/site` makes the game, two videos, screenshots, and the self-contained offline HTML available at http://127.0.0.1:3000/. The site directory uses hard links on supported filesystems. Regenerate it after updating any release file.
