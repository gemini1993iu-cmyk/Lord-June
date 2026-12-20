# Release checks

## Results

- The release rebuild passed on Linux with Zig 0.13.0 targeting x86_64-windows-gnu. A second link differed at only two bytes of the COFF timestamp. All 202 asset files repacked to the same 34,960,168 bytes and SHA-256. The game executable is a Windows PE32+ GUI program.
- The packaged EXE was launched on an isolated display with Wine. The menu loaded, the saved-game option appeared, Down and Enter started a new tale, and Tab led to the summons and both choices. See [actual window captures](Wine.jpg). This was a compatibility smoke test. A physical Windows PC and its output device were unavailable. The Wine environment reported an unavailable PulseAudio configuration directory.
- The native test harness uses the same C runtime and simulated input. [The route log](route.log) covers play from the summons through the closing screen, the training exercise, chapel notes, bread delivery, charter retrieval, wheel pin, both guards, evidence, alternative answers, a lost duel with recovery, a won duel and six eastbound cave approaches and return trips. The last line of the test should contain “Duel passed”. Several alternate-branch checks deliberately set up the required state directly.
- Inspected rendered sequences and close-ups of the speaking cast. A barrel initially blocked the kitchen paper. Moving it clear restored access. Staff and hair overlap prompted camera and fit adjustments. Some detail remains coarse on smaller faces. The contacts and videos are from the game renderer.
- Both H.264 previews use 1152 × 648 at 24 frames per second with AAC stereo. The full prologue including title runs 104.67 seconds. The edited gameplay capture runs 95.54 seconds. The underlying 24 kHz stereo mixes peaked at −5.01 and −2.49 dBFS respectively with no samples at the output clamp. Levels measured before AAC encoding, with default game volume. Music, ambient beds and effects have separate controls.
- The offline HTML passed in Chromium using a loopback server. After the HTML loaded, network access was disabled for the test tab. All three download events matched SHA-256, the two players advanced and paused each other, and the lightbox and mobile viewport checks passed. Checked layouts at 1340 and 390 pixels. The managed browser blocks direct file URLs, so the local file association on a Windows desktop is untested.

## Reproduce

From build2 use the following sequence on Linux. The optional page test uses Python 3.11+, Playwright and Chromium. A new source change will intentionally fail a comparison against the previous release.

```sh
sha256sum -c notes/SHA256SUMS
python3 tools/restore.py
python3 tools/page.py --offline
python3 tools/test_page.py
bash test.sh
bash build.sh
python3 tools/check_release.py
```

To capture video after `bash test.sh`, use FFmpeg with libx264 and AAC. These commands replace local scratch recordings only. They do not update the release folder.

```sh
bash video.sh intro ./testintro record
bash video.sh game ./run record
```

The capture harness runs at fixed time steps. It cannot benchmark frame pacing on another CPU. Allow several hundred megabytes of scratch space for frame exports. The previews in release/ and the file integrity manifest are the publication source of truth.

### Published files

The public GitHub ZIP was downloaded, unzipped and compared with Download.html. The connected download page returned the exact EXE and two MP4 hashes and the players advanced. The local automated browser did not trust the environment's outbound HTTPS proxy certificate. A test-only browser context allowed the proxy for that pass. The delivered files retain normal browser security settings. The hosted variant was also tested over plain local HTTP with the standard browser context. All four downloads, including the complete offline HTML file, matched. The test reached the server directly on this machine. A personal preview also requires its owner's authenticated Cloud session.
