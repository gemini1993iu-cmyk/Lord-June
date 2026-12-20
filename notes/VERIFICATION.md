# Verifying the archive

From the project root on a clean checkout, run the following commands.

```sh
sha256sum -c notes/SHA256SUMS
bash test.sh
bash build.sh
python3 tools/verify_release.py
```

The checksum list covers all tracked files except itself. The last command checks the original Windows executable and the exact 8,574,080-byte asset pack. It then searches for the same pack inside the original and rebuilt executables. Compiler outputs may differ. After intentional asset changes, use the reference comparison in an unchanged checkout.

| Check | What it covers |
| --- | --- |
| [run.c](../run.c) | Drives the game at 30 simulated frames per second. Covers the book, royal choices, bridge, road combat, respawn, shrine, herb, bell, witnesses, hoofprints, brewing, deferring the chief and all three outcomes. Some branches use direct state setup. |
| [verify.c](../verify.c) | Checks panel sizes for selected flag combinations and flood-fills each map with mission accepted and bridge open. The baseline has 16 reachable entries and a maximum panel height of 237 pixels. |
| [audit.c](../audit.c) | Reports story widths and mask values at object positions for manual review. |
| [Original run](original-playtest.log) | Saved output from the Build 1 playthrough. The final line records PASS at 123.2 simulated seconds. |
| [Preview log](original-preview.log) | The recorded preview stops at Kirodu's choice so it does not show the ending. |
| [Windows binary](original-windows-build.txt) | Original executable type and imported libraries. |

[Reachability](reachability.txt) · [Dialogue audit](dialogue-audit.txt) · [Collision sample](collision-grid.txt) · [Scene captures](captures/)

The native harness does not test Windows focus, disk saves, real audio hardware or presentation timing. Check these on Windows before shipping a revision. Confirm the dialogue is readable in windowed and full-screen modes. Walk both directions across every map border. Check foot placement behind foreground scenery and look for seams near the bridge, pens and cave. Resume after quitting at the shrine and after a completed chapter. Listen for clicks when pausing, entering dialogue and changing scenes.
