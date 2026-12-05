---
name: drive-client
description: Start the servers and the Neuz client, log in, reach the world and take screenshots or click around. Use to see what the client really shows (text, UI, models, NPC dialogs).
---

# Drive the client

Prerequisites: a successful `build.ps1` (binaries copied), the SQL Server database set up (`setup-server.ps1`), the git-ignored asset folders in
`Data\Resource\Assets`. Test account `test` / `test`, character `Tester`. The client needs `Data\Resource` as working directory.

1. `scripts\dev\client-run.ps1 -Out <prefix>` stops old processes, starts the 7 servers (about 80 s), starts `Client\Neuz.exe` and logs in
   with the keyboard only: type the password (the account is prefilled from `neuz.ini`, the password field has the focus), Enter, wait 2 s,
   Enter (default server and channel), wait 2 s, Enter (leftmost character): the client enters the world if the servers work.
   It writes `<prefix>-world.png` after `-WorldWaitMs` (default 35000; use 3500 to catch the short lived area banner).
   **Read the screenshot** (Read tool on the PNG): "Cannot connect" or a message box means a server problem, see `Data\Program\Log`.
   The character PIN (second password) is off: `FLFlyffConfig` without `config.ini` disables it. To test the PIN pad, set
   `FLYFF_2ND_PASSWORD=1` for the servers and the client (both must agree); the pad is shuffled, click the digit buttons (PIN of `Tester` is 7777).
2. In the world: `scripts\dev\client-act.ps1 -Steps 'c:850,640;w:3000' -Out x.png` clicks the NPC next to the spawn (Public Official of Flarine).
   Steps: `c:X,Y` click, `t:text` type, `k:HEX` key, `w:MS` wait. A screenshot is taken after `-After` seconds (default 4).
   Click coordinates assume the 1600x1200 window of this machine (`Data\Resource\neuz.ini`); without `neuz.ini` the client starts at 1024x768.
   `neuz.ini` and `regInfo.dat` are git-ignored runtime state: a fresh checkout or worktree has none (the login then stops at the empty account field), copy both from a checkout that has them.
3. Read `Client\Log\Neuz_*.log` (newest) for errors; compare with the previous session using `scripts\dev\compare-errors.ps1 ... -ClientLog`.
4. Finish with `Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force`.

Assets: `Data\Resource\Assets\Theme\English` must be the new-UI theme (`scripts\dev\build-english-theme.ps1`); with the old light English theme text is white on white and the NPC Conversation window is blank.
Known leftovers: Korean images in the theme (title screen rating badges), missing icons and `char\char_Rhine.tga` (see `MISSING_ASSETS.md`).
If a screenshot step fails with "parameter is not valid" the window is gone: the client crashed or was closed; check the log.
Contrast problem: pure white text on a white background cannot be revealed by amplifying the screenshot.
