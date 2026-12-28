# The Legend of Lord June

## Fifteen Seals · Build 5.6.0 · Chapters I and II

[**Download the HTML launcher**](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) · [**Watch gameplay**](bells/release/Service.mp4) · [**Watch the prologue**](bells/release/Build3-Prologue.mp4) · [**Handoff, media and tests**](bells/notes/BUILD560.md)

Save the HTML, open it in a browser and choose **Download Build 5.6.0**. The launcher verifies the unsigned Windows x64 executable. The game runs offline.

**Begin the tale** to start as June, a tracker renting the attic at the Brass Hart. Read the wage slip by his desk. The first night is paid. On later visits, pay four copper at the street door in Aster or two at the Bell in Mondu. Take the south stairs through the taproom, then go north to the main road and head west to the castle. Look left of the broad stair for Chamberlain Veyran. Take his first warrant, question Bess in the kitchen and report back for your first seal. Complete fifteen warrants to earn a royal audience.

**Money and work** · Twelve copper make one silver. Twenty silver make one gold. Ask a shopkeeper for work and deliver the sealed parcel to the named counter for a silver. Press **I**, then **P** for your trade bag. Each shop has 64 distinct lots. Use **1–4** to browse, **E** to confirm and **Tab** to switch to your goods. Sell at the corresponding shop in the other town. For usable gear, choose the smith or armourer’s equipment service.

[Player guide and developer handoff](bells/notes/BUILD560.md) · [Previous combat preview](bells/release/Ember.mp4)

![Veyran offers June the first warrant](bells/tools/art/veyran560.webp)

**Chapter II** · Follow the missing cattle into Lorkarada. Six depths lie between June and a gate carved with the signs of a vanished language.

Continue a Chapter I save and choose **Descend** at the cave above Mondu. To start directly, select **Chapter II** at the title. The shortcut gives June a sword, shield, bow and two cordials. It replaces Continue after confirmation. Protect your current run in one of the three manual slots first.

**J** opens the cave chart. Look for the amber glow of evidence and the coloured wall script. Use **E** to inspect both. Space strikes, F parries and Shift with a direction evades. Each descent asks you to infer one word from the two clues. Find all six hidden caches for a different final exchange.

**The lower passages** · Patrols cross the approach to every guardian. Search the side chambers for twelve scraps of oilcloth. Walk, run, fight or slip past. There are 17 patrols at the entrance and 32 at the deepest level. A kill earns two XP. Cleared patrols stay down across saves and return trips.

**Martial training** · The castle lesson gives a foundation in Blades and Guard. Successful attacks train the weapon in use. A timed parry trains Guard. Press **J** in the cave for all four ranks and the next thresholds. Each weapon rank trims recovery by 3%. A Guard rank adds 9 milliseconds to a timed parry in the cave. Each school caps at rank III.

**Guardian fights** · Press **I** to change gear. **Space** uses the weapon in June’s hand. **B** fires the equipped bow. Click a creature or press **C** to choose a target. Hold **V** for focus or **R** to retreat. The six command rows are clickable. Hold **V** to identify the flanker, hunter and guards. Watch the gravel when Goramad dives. The pack can field five escorts at once.

**Chains** · Link strikes and arrows. Every third hit strengthens a melee finisher and every fifth restores one AP. A miss, an injury or a gap of 2.65 seconds breaks the chain. The bell costs three AP. Sound it with **E**.

**Chart** · Press **J** to read the six new cutaway maps. Each shows the paths of one floor projected onto a tiered stone cutaway. Small red diamonds reveal nearby patrols in sight. The blue-green star marks June. Four of the twelve coffers now contain weapons as well as the notes.

**Loot and rematches** · Press **E** over the fallen guardian’s pack for gear, copper and a cordial if you have room. Each minion you kill adds two copper, up to twelve. Leave and return to reset the guardian encounter. Press **E** by its den to fight again. You keep solved doors and earn the experience for each guardian once.

![June faces Agaroth in Lorkarada](bells/tools/art/chain540.webp)

### Chapter I · The Bells of Melior

A guard knows every street in Aster. He has the key to his house, yet he cannot find his door. When a bell rings beneath the hill, he starts walking towards it.

**J** opens the Book of Lost Things. Six hidden doors and 48 keepsakes tell the story of the price Melior paid for safe passage. Listen to the smith. Look for six petals in the archives. Speak to the people you helped after your decision at the ford.

![June in the Hushwood](bells/tools/art/hushwood.webp)

**I** opens the inventory. Armour, mantle, bow, shield and the weapon in June’s hand now appear on him. The smith accepts commissions. Armouries carry ready-made equipment. **Tab → Options → Controls** shows the illustrated key guide.

**E** lets June approach an animal. Greet the market cat or feed Thistle in the lower court. Buy portions at the feed crates. The animals respond to footsteps, feeding and greetings through the effects channel.

Read the four portraits in the High Gallery. Speak to Bess about the death roll. Come back to Orin, Linnet, Bess and Hobb after their first errands to build trust. **Tab → Journal** tracks the investigation.

![Queen Yseld of Ash](bells/tools/art/yseld.webp)

[Player guide](bells/README.md) · [Source](bells/) · [Build notes](bells/notes/BUILD560.md)

Run `python3 bells/tools/restore.py` to recover the Windows game and 1,246 packed assets. Run `python3 bells/tools/page.py` for the self-contained HTML with all three previews.

### Bells 2.0 archive

The three `bells/June.part*` files and original manifest preserve the earlier game starting in the King’s Hall. `python3 bells/restore.py` restores that version to `bells/out/Bells-of-Melior.exe` and keeps its assets isolated in `bells/out/legacy/`. Archive-2.0.html and Archive-2.0.zip are the old network downloaders.

---

## Original archive

**Chapter I · Build 1 · Windows x64**

[Download the original game](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/release/LordJune-Chapter-I.exe) · [Watch the first look](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/release/Previews/First-Look-Compact.mp4) · [Developer handoff](notes/HANDOFF.md) · [Asset sources](notes/SOURCES.md)

Cattle vanish from the locked pens of Mondu. The king sends Lord June to question the villagers. A missing calf, a bell by the bridge and a frightened chief offer three ways into the mystery.

**Martial training** · The castle lesson gives a foundation in Blades and Guard. Successful attacks train the weapon in use. A timed parry trains Guard. Press **J** in the cave for all four ranks and the next thresholds. Each weapon rank trims recovery by 3%. A Guard rank adds 9 milliseconds to a timed parry in the cave. Each school caps at rank III.

**Guardian fights** · The pallid bat begins at level 2. At the Horn Gate, a level 12 blind drake hunts with three wyrmlings. Watch the marked ground and the bar above it. Parry light blows with **F**. Dodge heavy blows with **Shift**. Strike in the opening. At three charges use **E** to ring the bell and break an attack. Hold **R** to retreat.

**Loot and rematches** · Press **E** over the fallen guardian’s pack for gear, copper and a cordial if you have room. Each minion you kill adds two copper, up to twelve. Leave and return to reset the guardian encounter. Press **E** by its den to fight again. You keep solved doors and earn the experience for each guardian once.

![June faces the king in the royal hall](release/Previews/Royal-Audience.png)

This archive preserves the first playable Windows release, its source, asset pipeline, tests and original previews. Later design requests are listed in the [handoff notes](notes/HANDOFF.md#next-build). The chapter ends when Chief Kirodu directs June to the Cave of Lorkarada.

## Play

Download [LordJune-Chapter-I.exe](release/LordJune-Chapter-I.exe) and run it on 64-bit Windows. The game contains its own artwork, fonts, music and sound. It runs offline. Press Enter to open the book, then advance each page or press Tab to skip. After the summons, walk north to speak with the king.

| Action | Keys |
| --- | --- |
| Walk or select a reply | WASD or arrow keys |
| Run | Hold Shift while moving |
| Speak, inspect, confirm | E, Enter or Z |
| Swing sword, turn a page or advance dialogue | Space or X |
| Drink a red cordial | Q |
| Open or close the journal | Tab or Esc during play |
| Mute or unmute | M |
| Toggle full screen | F11 |

Progress is saved to `%LOCALAPPDATA%\The Legend of Lord June\chapter1.sav`. Back it up before starting another game or testing changes to the save format.

[Storybook](release/Previews/Storybook.png) · [Mondu](release/Previews/Mondu.png) · [Bridge](notes/captures/testbridge.png) · [Journal](notes/captures/win.png)

## Build and test

From the root of the checkout on Linux or WSL, use Bash, Python 3, GNU coreutils, `file` and [Zig 0.13.0](https://ziglang.org/download/0.13.0/). The test harness also needs GCC and the C math library. Ensure `zig` is on PATH.

```sh
sha256sum -c notes/SHA256SUMS
bash build.sh
bash test.sh
```

The build produces `out/LordJune.exe`. The tests produce a playthrough log, dialogue measurements and reachability reports in `out/`. Both scripts work offline with the included release. They restore 18 missing game sounds from the verified EXE as data, then pack the assets. They leave existing sounds untouched. Keep the reference EXE in `release/` unchanged.

The original executable is preserved byte for byte. Recompilation can change the executable. The expected SHA-256 of the packed game data in `june.pak` is `3d287abecaed8a3fd2272c63e1c7471b9d19efeccce7bb690f1399214bebf232`.

To regenerate visuals or edit the mix, see [the asset workflow](notes/SOURCES.md). To record fresh previews, run `bash test.sh` first, then `bash shots.sh` for stills or `bash movie.sh` for `out/First-Look.mp4`. These optional tools use FFmpeg. The movie requires libx264 and AAC. The three screenshots are original exports.

### Original preview video

[First-Look-Compact.mp4](release/Previews/First-Look-Compact.mp4) plays directly and includes all 2,983 frames and the original audio. GitHub received the original 25,763,245-byte MP4 in three [lossless file parts](release/Previews/original/). Run `python3 tools/restore_preview.py` once from the project root to reassemble and verify `release/Previews/First-Look.mp4`. This step is optional for building and playing.

## For the next developer

Start with [the game and story handoff](notes/HANDOFF.md), then read [run.c](run.c) for an executable walkthrough. The [verification notes](notes/VERIFICATION.md) explain the scope of the tests. The archive includes third-party materials under their own terms. No project-wide reuse license has been added.
