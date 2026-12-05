---
name: verify-change
description: Build, smoke-test the 7 servers, compare error sets and (when the client shows the change) run a client world session. Use after any change to C++ code or to files under Data/Resource.
---

# Verify a change

Run from the repo root. Servers and the client are shared machine state (ports, SQL databases, locked files): other sessions may hold them: the lock is `Output/smoke/servers.lock` of the main checkout (`scripts/dev/server-lock.ps1`, see CLAUDE.md); `smoke-servers.ps1` and `client-run.ps1` do not take it, so run them only while nobody holds it. Stop old processes first: `Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force` (they lock `Data\Resource\Define\*.h`).

1. **Build** (about 3-5 min, run in the background or with a long timeout):
   `powershell -ExecutionPolicy Bypass -File build.ps1 *> $env:TEMP\build.txt; Get-Content $env:TEMP\build.txt -Tail 2`
   `-NoCopy` builds without copying binaries. The normal run also copies `WorldDialog.dll` and the exes to `Data\Program` / `Client`.
   Look for ` error ` lines (`Select-String -Path ... -Pattern ' error '`).
2. **Static data checks** when data files or their references changed: `powershell -File check-resources.ps1` (exit 1 = something missing);
   `py -3 -I scripts/data/text-check.py` (catalog format), `py -3 -I scripts/data/ids-check.py` (undefined `IDS_`), `py -3 -I scripts/data/ids-check.py --world` (world region tables),
   `py -3 -I scripts/data/xref-check.py` (every `II_ MI_ QUEST_ IDS_ TID_ WI_ JOB_` id and NPC key a CSV/TOML file names exists; known gaps in
   `scripts/data/xref-known.txt`, `--all` ignores them), `py -3 -I scripts/data/define-check.py` (no macro defined twice, no shared number in an id family), `py -3 -I scripts/data/convention-check.py` (snake_case headers, probability columns name their scale, no `=` cells, no BOM).
   `check-resources.ps1 -Assets` also lists the files of the asset (download) folders the code names but that are missing (not the icons named by `Item/Spec_Item.csv`).
   The checks need no server: run them from a worktree too (the asset checks need the downloads, which a worktree lacks).
3. **Smoke test** (about 100 s): `scripts\dev\smoke-servers.ps1 -Out <dir>` starts the 7 servers in order, collects error lines of the new logs
   in `Data\Program\Log`, stops them. Keep the output of the last good run (name dirs after the step).
4. **Compare**: `scripts\dev\compare-errors.ps1 <old>\errors.txt <new>\errors.txt`. Empty output = same error SET. Known noise that
   is fine: Gigaka model errors (present only while the game clock is between 18:00 and 06:00: the NPC of
   `Event/RecurringSpawns.toml`, so a run without them is not a fix), `CooperativeContributions` load failure, time-of-day alarms.
   Any new message needs an explanation before committing.
5. **Client session** when the client shows the result (UI text, models, shaders, quests, dialogs): see the `drive-client` skill.
   Compare the client log the same way: `compare-errors.ps1 Client\Log\Neuz_A.log Client\Log\Neuz_B.log -ClientLog`.
   Expected leftovers: missing icons listed in `MISSING_ASSETS.md`, `char\char_Rhine.tga`, `Models.csv objtype=3 index=1000`.
   The client's start-up progress lines (`InitDeviceObjects OK`, `Creat BEGIN`, the GPU and CPU names, the `CNetwork::OnEvent`
   login steps) are INFO/TRACE since the log message cleanup (Nov 2026): compare against a client log written after it.
   The network logs (`*Network_*.log`) have INFO lines for each listen/connect and an ERROR when a server loses its link to another.
   A full rebuild after mass changes may fail with `C1090`/`C1041` PDB errors: delete the ignored `Output\Win32`, then `build.ps1 -MaxCpu 4`.
6. **Memory and static checks** (opt-in, for C++ changes that touch memory, containers, string buffers or lifetimes; see "Bug-finding tools" in CLAUDE.md):
   `build.ps1 -Asan` + `scripts\dev\smoke-asan.ps1 -Out <dir>` (a report = a real heap error, or add it to `scripts/dev/asan-known.txt`),
   `scripts\dev\static-analysis.ps1` (exit 1 = new clang-tidy findings against `Output/analysis/baseline.txt`), `scripts\dev\soak.ps1 -Minutes 10` (growth per process).
   The ones that start servers (`smoke-asan`, `leakcheck`, `soak`) take the shared `Output/smoke/servers.lock` (see CLAUDE.md); `static-analysis` starts none.
7. **Commit** only verified work; the message states what changed and why, and what was not verified.

Tool projects (`Source/ToolSource`) cannot be built here: say so in the commit message when they were edited.
For a temporary trace of file accesses add `#ifdef __CLIENT` code to `CFileIO::Open` (file.cpp), write to `C:/Temp`, and revert it before committing.
