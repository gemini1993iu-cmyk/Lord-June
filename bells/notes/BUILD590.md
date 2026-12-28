# The Music Room · Build 5.9.0

The Windows game can now carry a personal opening theme, scene tracks and an ordered playlist in one file. This update keeps the [5.8.0](BUILD580.md) save format, story, dialogue camera, effects and ambience. A new download has no personal music until you add it.

## Set your music

1. Open the [Music Room HTML](https://github.com/gemini1993iu-cmyk/Lord-June/raw/refs/heads/main/bells/Download-Lord-June.html) in Edge or Chrome. On the hosted page you can also use **Save offline music room** to keep a copy with the game included.
2. In **Opening & scenes**, choose **Add opening track**. It covers the whole War of Melior prologue, roughly 66 seconds at normal speed. The title screen has its own slot. Choose a room, location, duel or guardian if you want a particular track there.
3. Open **Playlist** and select **Add songs** or drop multiple files onto the list. Use the arrows to change the order. Choose a song to listen to it and **Preview transition** to hear it blend into the next. The last song blends back into the first. A playlist of one loops into itself.
4. Choose **Download my game**. Run that EXE on Windows. Download again after changing music. **Game & previews** always offers the original version.

![Playlist and crossfade controls](../tools/art/playlist590.webp)

## What you will hear

A scene assignment always wins. The playlist fades out and waits when June enters a scene with a chosen track. It resumes after leaving, including when interrupted during a transition. Between unassigned scenes the same song continues without restarting. Remove a scene assignment to hear the playlist there. If you leave the playlist empty, those scenes keep their original music or silence.

The default crossfade is four seconds. You can choose one, two, four, six or eight seconds. Very short songs use at most a quarter of the shorter recording so the incoming and outgoing blends stay separate. Playlist imports trim silent padding and balance the levels with room for both tracks during the blend. Dedicated scene tracks retain their own timing and levels. F6 adjusts music, F7 ambience and F8 effects.

## Storage and privacy

The editor uses the same browser storage as 5.8.0. Existing scene assignments carry over on the same site and browser profile. The local HTML and the hosted page can have separate storage. Keep the original recordings. Clearing site data can erase your choices. The editor never sends audio to the server. Your downloaded EXE contains your music, so keep it private.

Audio format support depends on your browser. Try WAV or MP3 if a file fails to decode. The limits are 128 playlist entries, ten minutes and 120 MiB per input file, and 1 GiB for the game with all music. Each minute adds about 5.5 MiB. A batch with an unreadable file leaves the previous playlist intact.

## Build and verification

The unsigned Windows x64 executable before customisation is 87,927,296 bytes. SHA-256 is `cd2137f0da3197cf7a3f67085ccf87f2e68b305779afd917070924eb8a90d926`.

From the game directory run `python3 tools/assemble570.py --latest` to reconstruct and verify 5.9.0. Use `--580` to reconstruct 5.8.0 or no flag for 5.7.0. The page carries the changes against the verified 5.6.0 shared assets. The [5.8.0 source build instructions](BUILD580.md#reproducing-the-release) still apply with the new version number. The small page fetches those parts when opened without the hosted game. No music files or personal exports belong in the repository.

Use `NO_STILLS=1 bash test.sh` for native checks. After generating the stills and running `python3 tools/music_page.py --package`, use `python3 tools/test_automix.py` for playlist checks and `python3 tools/test_music.py` with the download server running for the full browser tests. The optional `--stage` argument on the page builder and playlist test uses the staging directory instead of updating live downloads.

The native mixer reads both the previous BELLPCM1 format and BELLPCM2. The latter stores scene audio followed by the ordered songs, 49 scene byte lengths, one byte length per song, song count, overlap in frames, then the eight ASCII bytes BELLPCM2. Integers are unsigned 32-bit little-endian. Audio is signed 16-bit stereo PCM at 24 kHz. The mixer validates the whole table before installing the read-only pointers. It keeps one queue playhead and overlaps adjacent samples with cosine and sine gains. The incoming playhead advances during the blend. The preview uses the same overlap calculation. No audio is loaded onto the effects bus.

A Windows run under Wine captured the actual device output with test tones. Two playlist signals alternated and overlapped on the title screen. Separate opening and attic signals then played in sequence. Native tests also check the paused playhead, wraparound, a single song, short inputs, malformed data and an empty playlist.
