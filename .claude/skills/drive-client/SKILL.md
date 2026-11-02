---
name: drive-client
description: Start the servers and the Neuz client, log in, pass the shuffled PIN pad, reach the world and take screenshots or click around. Use to see what the client really shows (text, UI, models, NPC dialogs).
---

# Drive the client

Prerequisites: a successful `build.ps1` (binaries copied), the SQL Server database set up (`setup-server.ps1`), the git-ignored asset folders in
`Data\Resource`. Test account `test` / `test`, character `Tester`, PIN `7777`. The client needs `Data\Resource` as working directory.

1. `scripts\dev\client-run.ps1 -Out <prefix>` stops old processes, starts the 7 servers (about 80 s), starts `Client\Neuz.exe`, logs in
   (the account is prefilled from `neuz.ini`; the password field, server, channel and leftmost character are preselected, so it only types the password and clicks the OK / Accept buttons).
   It writes `<prefix>-pin.png` at the PIN pad. The click coordinates assume the 1600x1200 window of this machine (`Data\Resource\neuz.ini`);
   without `neuz.ini` the client starts at 1024x768 and they are wrong.
2. **Read the screenshot** (Read tool on the PNG). The PIN pad is shuffled for every try and after every failed try: find the button labelled
   `7`, then run `scripts\dev\client-act.ps1 -Steps 'c:X,Y;w:300;c:X,Y;w:300;c:X,Y;w:300;c:X,Y;w:300;c:886,616;w:35000' -Out <prefix>-world.png`
   (X,Y = centre of the 7 button; `886,616` is the arrow button that confirms). Fewer than 4 correct clicks or a wrong digit shows a message
   box and reshuffles: start over with step 1.
3. In the world: `client-act.ps1 -Steps 'c:850,640;w:3000' -Out x.png` clicks the NPC next to the spawn (Public Official of Flarine).
   Steps: `c:X,Y` click, `t:text` type, `k:HEX` key, `w:MS` wait. A screenshot is taken after `-After` seconds (default 4).
   Short lived messages (area banner right after loading) need a short wait: use `w:3500` after the confirm click, not 35 s.
4. Read `Client\Log\Neuz_*.log` (newest) for errors; compare with the previous session using `scripts\dev\compare-errors.ps1 ... -ClientLog`.
5. Finish with `Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force`.

Assets: `Data\Resource\Theme\English` must be the new-UI theme (`scripts\dev\build-english-theme.ps1`); with the old light English theme text is white on white and the NPC Conversation window is blank.
Known leftovers: Korean images in the theme (title screen rating badges), missing icons and `char\char_Rhine.tga` (see `MISSING_ASSETS.md`).
If a screenshot step fails with "parameter is not valid" the window is gone: the client crashed or was closed; check the log.
Contrast problem: pure white text on a white background cannot be revealed by amplifying the screenshot.
