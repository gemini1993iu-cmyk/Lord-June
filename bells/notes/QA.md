Current release · [Build 5.2.0 encounters, art, research and QA](BUILD520.md) · [Previous release](BUILD512.md)

The older notes below document Build 2.5.

# Build 2.5 verification

The Windows x64 executable is 55,150,592 bytes. Its SHA-256 is `e0e6a961dde5763e878113ed027c543a3d36562e26fd31a9289909ed12ba99ed`. The [release manifest](../release/manifest.json) records hashes for the parts and embedded data.

## Game tests

- [Route log](route.log) covers the main story using movement keys and actions, the four castle errands, the vigil, alternate replies, sword combat, defeat, the cave choice, full blackout, automatic title and Continue.
- The map tests flood-fill traversable positions from each destination. They check all 26 directed passages, 36 interactions, gate locks, blocked stall and cart positions, wall stops and all six materials. The transition test holds a key without generating a press, then issues a fresh action. The prologue test verifies pause, next, back, skip and normal finish.
- The [new executable](Windows.jpg) was run under Wine on an isolated virtual display. The title, first illuminated leaf, summons, manual exit, upper gallery, save and Continue were inspected. The Linux environment has no physical Windows audio device. The recorded mixer output and sample peaks were tested. Physical Windows sound output remains unverified.
- The [asset check](bells-identity.txt) compares the original teal-hood sprite sheet, swords, cave art, title landscape, cow and selected font data directly against the release. The pack contains eight leaves, 20 faces, 14 maps, 99 audio clips and no model or 3D texture payload.

## Download tests

Chromium downloaded and hashed the EXE, opened the ZIP and checked the inner executable, played both previews, navigated the still gallery and checked the 390-pixel viewport. The server, portable page and offline single-file edition passed. The temporary upload route was retired.

The full prologue runs 68 seconds. The original gameplay capture runs 131.917 seconds. Both are 1152 by 648, 24 fps with stereo AAC. FFmpeg measured peak levels of −2.7 dB and −0.6 dB respectively. The 24 footstep files were checked for non-silent samples after normalisation.

The executable is unsigned. The tests cover the routes above and representative visual captures. They do not exhaust every input sequence, playback device or display scale.
