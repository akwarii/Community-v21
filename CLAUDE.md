# Flyff v21 community source

C++ game (MSBuild, Visual Studio 2022 toolset), seven servers (Account, Certifier, Database, Core, Login, Cache, World), the
Neuz client, tools under `Source/ToolSource` (not buildable here; the content editors are ATools, an upstream copy in `ToolSource/ATools`), data under `Data/Resource`, SQL Server 2019 database.
The working branch is `main`. `CHANGELOG.md` is the high-level record of what changed. The state of the long running cleanup and its to-do list is in `CLEANUP_PLAN.md`
(local file, git-excluded): read it first when asked to continue the cleanup.

## Layout

- `Source/GameSource/<Project>`: server/client code; `Common` is shared; `Launcher` is the player launcher/patcher. `Source/LibrarySource`, `ThirdParty`.
- `Data/Resource`: all game data, one folder per feature. The root holds `Project.toml` (the load manifest), the settings `Combat.toml`, `GameConstants.toml`,
  `ClientOptionsDefault.ini`, `resource.txt` (the client pack manifest; the packer is not in the repo) and `GameGuard.des` (disabled switch). Folders:
  `Define/` (the define headers + `DefineList.csv`), `Character/` (jobs, titles, PK, start items; `Exp/` the experience tables), `NPC/` (`Npcs.csv` + `Npc*.csv`, the dialog script `NpcDialogScript.txt`),
  `Mover/` (monsters `propMover.csv`, AI, summons, `AggroSets.toml`), `Skill/`, `Quest/`, `DropItem/`, `Pet/`, `Couple/`, `Guild/` (guild combat, siege, houses, tender), `Lord/`, `Tax/`,
  `Dungeon/` (party dungeons), `SecretRoom/`, `PlayerMarket/`, `Minigame/`, `Event/` (+ `MadrigalGift/`), `World/` (world tables), `Model/` (`Models.csv`, `Terrains.csv`, motions),
  `Item/` (`Spec_Item.csv`, refine, sets, exchanges, gift boxes; `Upgrade/` the upgrade chances, `Collecting/`, `Costume/`, `Ultimate/`, `FlyffPiece/`),
  `Window/` (`Windows.csv` + `Controls.csv` the window layouts, tooltips, the guide/help/tips/FAQ/tutorial tables (`DIR_CLIENT`); `Info/`: the plain window info texts, UTF-8 `.txt` read with `CScanner::LoadUtf8Text`),
  `Shader/`, `Audio/` (`Sounds.csv`, `Music.csv`),
  `Text/` (`Languages.toml`: languages and fonts; `<language>/`: the text catalog, the `ChatFilter.txt`/`ForbiddenNames.txt` word lists and `Letters.toml`).
  `Assets/` holds the git-ignored downloaded asset folders (`Icon`, `Item`, `Model`, `Music`, `SFX`, `Skill`, `Sound`, `Theme`, `Weather`, `World`; `Common/path.h` `DIR_*`);
  `migrate-assets.ps1` moves an old flat download there. `Data/Program` holds the server binaries and all seven server ini files (+ `AllowedIPs.ini`).
- `scripts/dev` (PowerShell: smoke test, client driver, error comparison; `parity/`: the before/after dump tools for data migrations), `scripts/data` (Python: move-data, translate, the checks, `make-manifest.py` + `client-package.toml` (the player package), `export-legacy.py`: the old formats ATools reads, into `Output/atools/`; `import-legacy.py`: what the GUIEditor and the WorldEditor save, back into the tables and the catalog).
- Root scripts: `build.ps1` (builds everything and copies the binaries), `setup-server.ps1` (database/logins/start),
  `check-resources.ps1` (every referenced resource file exists), `migrate-assets.ps1`.
- `.claude/skills`: `verify-change`, `drive-client`, `move-resources`, `translate-data`, `data-file-edits`.

## Verify every change

Build, 7-server smoke test, compare the error SET with the previous run, and for anything the client shows a client world
session. See the `verify-change` skill. A green build proves little for data; a passing smoke test proves little for the client.

## Bug-finding tools (opt-in, `scripts/dev`; none changes the default build or the game)

- `build.ps1 -Asan` builds everything with AddressSanitizer (`scripts/dev/Asan.targets`, outputs in `Output/Asan`, `Bins/Asan`; the exes and runtime DLLs in `Bins/Asan/Run`);
  `scripts/dev/smoke-asan.ps1 -Out <dir>` runs the 7-server smoke test on it and writes `asan.txt` (report per crashed server; a heap error ends that process:
  fix or list it in `scripts/dev/asan-known.txt`, rerun for the next). Leak detection does not exist on Windows ASan.
- `build.ps1 -LeakCheck` + `scripts/dev/leakcheck.ps1 -Out <dir>`: the Release code on the debug CRT heap (`Leak.targets`, `LeakCheck.h` force-included),
  the servers are closed with WM_CLOSE and write a leak list at exit. No call stacks; use it to compare runs, not as an absolute count. A Debug configuration
  cannot be linked (`CMover::GetSkillLevel( SKILL* )` is called from `_DEBUG` code and defined nowhere).
- `scripts/dev/static-analysis.ps1`: clang-tidy (bugprone + analyzer) over `compile_commands.json` (made on first use by a full ASan-flavour rebuild, about 4 min), findings
  reduced to `file | check | message` and compared with `Output/analysis/baseline.txt` (git-ignored): a new finding exits 1, `-UpdateBaseline` accepts the current state.
  Translation units that rely on the precompiled header give clang parse errors (`StdAfx.h`, `g_Neuz` ...): they are only partly analyzed.
- `scripts/dev/soak.ps1 -Minutes 10 [-Asan] [-Client]`: starts the servers, samples working set, private bytes and handles per process and prints the growth per hour after a warm-up.
- `smoke-asan.ps1`, `leakcheck.ps1` and `soak.ps1` take `Output/smoke/servers.lock` of the main checkout (`server-lock.ps1`, shared by all worktrees); the older scripts (`smoke-servers.ps1`, `client-run.ps1`) do not, so other sessions agree to use the same lock file by hand before starting servers or the client.

## Rules that are easy to break

- Do not touch `#if __VER` blocks. Never-defined macros that are commented-out or documented switches are not dead code.
- Encodings: C++ sources and old data are CP949; translated/new text is UTF-8 (data CSVs and the text catalog without BOM); world `.rgn/.wld` are UTF-16.
  Edit CP949/mixed files byte-safe with Python (latin1 round trip) or `scripts/data/*`; do not use the Edit tool on them.
  Line endings: the repository stores and checks out LF (`.gitattributes`: `* text=auto eol=lf`, CRLF only for `.sln/.bat/.cmd/.rc`).
  The scanner ends lines at `\r`, so `CScanner::Read` expands LF-only text to CRLF in memory (`NormalizeLineEndings`); a buffer that already
  contains a CR is left alone. Three tables with bare LFs inside strings (`Text/{Chinese,Thailand,Taiwan}/ForbiddenNames.txt`)
  keep their CRLF line ends and are marked `-text`: never convert them.
- Do not translate runtime keys (Korean chat aliases in `FuncTextCmd.cpp`, `HwOption.cpp` keywords, font glyph strings,
  console commands such as `/텔레`, `SendGMSay("건의")`).
- Tables are typed CSV files read by `FLTable` (`Common/FLTable.h`): a header row names the columns, the loader declares name/type/required, the reader validates the whole file (missing or unknown column, bad number, unknown define symbol, duplicate key) and logs `file row N column: message`; `//` and `#` lines are comments (a remark about a row goes in a `note` column, which the loader declares and does not read), an empty cell means not set (`=` is still read the same but is not written any more), booleans are 0/1, a probability column names its scale (`prob_100`, `prob_1k`, `prob_10k`, `prob_1m`, `prob_1b`, `prob_3b` = the value meaning 100%), times are `YYYY-MM-DD HH:MM[:SS]`, a `SYMBOLS` column holds a space separated list (`Item/LanguageOverrides.csv` `languages`); `ToSeries` reads level-indexed series. Every big uniform table is CSV (`Item/Spec_Item.csv`, `Mover/propMover.csv`, `Skill/propSkill*.csv`, the drop, quest, NPC and pet tables ...); a few files keep their own format on purpose (`NPC/NpcDialogScript.txt`, a dialog script; `Event/DonationEvent.script`, empty); no data table is read token by token with `CScanner` any more. The quests are `Quest/quest.csv` (one row per quest, in adding order) + the linked `Quest/quest*.csv` tables (`CProject::LoadPropQuests`). A column whose old `=` meant NULL_ID is read with that default (`kRow.Symbol( col, static_cast<int>( NULL_ID ) )`); read a SYMBOL column with `Symbol()`, never `UInt()`/`Int()` (they parse the raw text). A cell in an integer column with a decimal or a thousands comma is reported at load. Prove each migration by dumping what the old and the new loader parsed (temporary dump code in the loader, compare, remove; tools and steps in `scripts/dev/parity/`). There is no script language: values are data files, logic is C++ (Lua was removed).
- Small, sectioned or per-language data (settings, schedules, named sets, records with lists) is TOML, read by `FLToml` (`Common/FLToml.h`, toml++ in `ThirdParty/tomlplusplus`, snake_case keys, UTF-8): typed accessors with defaults, `Need()` for required keys, `ReportUnused()` flags typo keys, errors are logged as `[ TOML file line N section.key: message ]`. A TOML table is sorted by key: where the file order matters use an array of tables (`[[aggro]]`). Examples: `{Combat,GameConstants}.toml`, `Character/Pk.toml`, `Item/Refine.toml`, `Minigame/RainbowRace.toml`, `PlayerMarket/Settings.toml`, `Item/FlyffPiece/DailyPayment.toml`, `Event/Events.toml`, `Item/{ItemSets,NpcExchanges}.toml`, `Minigame/*.toml`. CSV stays for big uniform tables.
- A language without its own `Text/<language>/<name>.txt` (or `Letters.toml`, the allowed name and shop title characters) falls back to the `Text/English/` file (`GetLangFileName`); `FLYFF_LANGUAGE`/`FLYFF_CODEPAGE` env vars select another language when there is no config.ini (tests).
- The player package (`scripts/data/make-manifest.py`) ships `Data/Resource` minus the exclude list of `scripts/data/client-package.toml`:
  a new table that only a server reads goes on that list.
- Data tables are loaded by name: move or rename them with the `move-resources` skill (`scripts/data/move-data.py`), grep the old stem, then run `check-resources.ps1`.
- The v21 client runs the new UI (`CT_NEWUI_19 = CS_VER2`): `Data/Resource/Assets/Theme/English` must be the new-UI theme (`scripts/dev/build-english-theme.ps1`);
  the old light English theme gives white-on-white text. Asset folders are git-ignored downloads.
- Texts live in the CSV catalog `Data/Resource/Text/<language>/*.csv` (`key,text`, UTF-8, listed in `index.csv`; English is the base, another language
  only overrides). `FLTextCatalog` loads it into `CScript::m_mapString`; there is no `PreLoadText.txt` or `.strings` table for those texts any more
  (`textClient.script`, the quest/patrol destination and alphabet tables are merged into it; only the disabled GameGuard table stays direct). Validate with `scripts/data/text-check.py` and
  `scripts/data/ids-check.py`. `FLYFF_TEXT_DUMP=<file>` dumps the
  loaded string map per program (parity tests).
- A missing text makes the client print the raw `IDS_...`/`TID_...` id. NPC dialog texts are `Text/<language>/dialog.csv`
  (`DLG_<n>` = the number a script gives to `Say(n)`; read by `WorldDialog.dll`, not by the catalog index); its 46 key lines must stay unique.
  `textClient.csv` has a third column `color` for its `TID_` keys (the numbered client texts; numbers come from `defineText.h`; empty = white, else `0xaarrggbb` in lower case).
- The define headers live in `Data/Resource/Define/` (`define*.h`, `ResData.h`; the projects add that folder to the include path, the loaders
  read the headers named in `Define/DefineList.csv`). Stop all Neuz/server processes before scripted edits of them (they hold them open).
- Formatting: `.clang-format` is plain LLVM (only `SortIncludes: Never` and `LineEnding: DeriveCRLF` differ). New and rewritten code follows it
  (`clang-format.exe`: `C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\Llvm\x64\bin`); do not mass-reformat old code (tabs, Allman).
- Say plainly when a mistake of mine caused a problem, fix it, and note the lesson in the plan.

## Working style

Work autonomously through the plan: commit each verified step (small, one topic, message explains the why), ask only for real
decisions. A change a user of the source would notice (new format, moved/renamed files, removed content, new script, behaviour fix)
also gets one line under `## Unreleased` in `CHANGELOG.md`, in the same commit; mark setup-breaking changes with **Breaking:**. Do not claim something works that was not run; say what was not verified (e.g. tools that cannot be built here).
Use subagents for bulk translation (see `translate-data`), not for searches you can do directly.

## Machine gotchas (Windows, git-bash + PowerShell)

- Python: `py -3 -I <file.py>`; the `python` command is a Store stub. Never pipe a heredoc into python (`py -3 -I -` hangs): write a file first.
  Heredocs in bash eat backslashes: avoid `\\` in inline Python, use the Write tool for scripts.
- `Start-Sleep N` followed by other commands in one call can be blocked: put waits inside script files.
- A full rebuild can fail with `C1090`/`C1041` (PDB) errors after mass file changes: delete the git-ignored `Output\Win32` and run `build.ps1 -MaxCpu 4`.
- Long commands (> 2 min) get moved to the background: use `timeout` on the tool call or run in the background and wait for the notification.
- Console output of Korean needs `sys.stdout.reconfigure(encoding='utf-8')` in Python.
- clangd is the IDE language server: `Source/GenCompileCommands.py` regenerates `compile_commands.json`; do not hand-edit `.clangd`.
- Commit trailer required by the harness: `Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>` (use the one in the current system reminder).
