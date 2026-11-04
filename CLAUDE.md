# Flyff v21 community source

C++ game (MSBuild, Visual Studio 2022 toolset), seven servers (Account, Certifier, Database, Core, Login, Cache, World), the
Neuz client, tools under `Source/ToolSource` (not buildable here), data under `Data/Resource`, SQL Server 2019 database.
The working branch is `main`. The state of the long running cleanup and its to-do list is in `CLEANUP_PLAN.md`
(local file, git-excluded): read it first when asked to continue the cleanup.

## Layout

- `Source/GameSource/<Project>`: server/client code; `Common` is shared. `Source/LibrarySource`, `ThirdParty`.
- `Data/Resource`: all game data, one folder per feature: `Define/` (the define headers + `DefineList.txt`), `Settings/` (`Combat.toml`, `GameConstants.toml`),
  `Character/` (jobs, motions, titles, PK, `Exp/`), `NPC/` (the NPC tables `Npcs.csv` + `Npc*.csv`, the dialog script), `Pet/`, `Mover/` (monsters, AI, ctrl objects),
  `ItemData/` (+ `Collecting/`, `Costume/`, `Ultimate/`, `FlyffPiece/`), `DropItem/`, `SkillData/`, `Quest/`, `Event/`, `Guild/`, `Lord/`, `Couple/`, `Minigame/` (+ `RainbowRace/`),
  `WorldData/`, `ModelData/`, `Window/` (resdata, tooltips, window texts), `Language/`, `Shader/`, `Lua/` (+`Func/`), `Client/` (window texts and help structure *.inc),
  `Text/<language>/` (the text catalog); asset folders (`Model`, `Icon`, `Item`, `Theme`, `World` binaries...) are git-ignored downloads. `Data/Program` holds the
  server binaries and all seven server ini files.
- `scripts/dev` (PowerShell: smoke test, client driver, error comparison), `scripts/data` (Python: move-data, translate, checks).
- Root scripts: `build.ps1` (builds everything and copies the binaries), `setup-server.ps1` (database/logins/start),
  `check-resources.ps1` (every referenced resource file exists), `migrate-assets.ps1`.
- `.claude/skills`: `verify-change`, `drive-client`, `move-resources`, `translate-data`, `data-file-edits`.

## Verify every change

Build, 7-server smoke test, compare the error SET with the previous run, and for anything the client shows a client world
session. See the `verify-change` skill. A green build proves little for data; a passing smoke test proves little for the client.

## Rules that are easy to break

- Do not touch `#if __VER` blocks. Never-defined macros that are commented-out or documented switches are not dead code.
- Encodings: C++ sources and old data are CP949; translated/new data is UTF-8 with BOM; world `.rgn/.wld` are UTF-16.
  Edit CP949/mixed files byte-safe with Python (latin1 round trip) or `scripts/data/*`; do not use the Edit tool on them.
  Line endings: the repository stores and checks out LF (`.gitattributes`: `* text=auto eol=lf`, CRLF only for `.sln/.bat/.cmd/.rc`).
  The scanner ends lines at `\r`, so `CScanner::Read` expands LF-only text to CRLF in memory (`NormalizeLineEndings`); a buffer that already
  contains a CR is left alone. Three tables with bare LFs inside strings (`Language/InvalidName_CHI/THA/TWN.txt`)
  keep their CRLF line ends and are marked `-text`: never convert them.
- Do not translate runtime keys (Korean chat aliases in `FuncTextCmd.cpp`, `HwOption.cpp` keywords, font glyph strings,
  console commands such as `/텔레`, `SendGMSay("건의")`).
- Data tables are being moved from the old brace scripts (`CScanner` token loops) to typed CSV tables read by `FLTable`/`FLSettings` (`Common/FLTable.h`): a header row names the columns, the loader declares name/type/required, the reader validates the whole file (missing or unknown column, bad number, unknown define symbol, duplicate key) and logs `file row N column: message`; `//` and `#` lines are comments, `=` or empty means not set; `ToSeries` reads level-indexed series. Done: `collecting*.csv`, `Couple/*.csv`, `Probability/*.csv`, `Character/{DiePenalty,PKSetting,PKPropensity,PKLevelExp,propMotion,propJob,honorList}.csv`, `ItemData/{EnchantLimit,EnchantScale,Spec_Item,Costume_GemAbility,Ultimate_*,ItemMergeRandomOption}.csv`, `Character/{jobEquip,jobItem,Pet_*}.csv`, `Character/Exp/*.csv` (the experience tables), `Mover/{propCtrl,propMover}.csv`, `SkillData/{propSkill,propTroupeSkill,propSkillAdd}.csv`, `WorldData/{PaidWorldSet,PaidWorldTicket}.csv`, `ItemData/{except,propMediation,propFlyffpiece,TreasureItem,TreasureCombine,VisGroupList,VisCheckList,teleportscroll,PiercingAvail,propGiftbox,propPackItem}.csv`, `DropItem/{propDropMonsterName,propDropMonsterLevel,propDropMonsterLevelSetLang,propDropLevelPenalty,propDropPenyaIconSet}.csv` (in the two hierarchical drop tables an empty cell is "not set"; they wrote `-`), `Event/{FlyffPieceDailyPaymentEvent,MadrigalGiftItem}.csv`, `Window/propMapComboBoxData.csv`, `Quest/quest*.csv` (the quests: `quest.csv` has one row per quest in the order they are added, the linked tables `questNpc/Previous/Complete/Job/BeginItem/BeginNotItem/AddItem/EndOneItem/EndItem/Kill/RemoveItem/RewardItem/Drop/Dialog/State` hold their rows by quest; `CProject::LoadPropQuests` builds every `QuestProp` from them; there are no `propQuest*.script` files any more; a `questJob.csv` row names a job or a group of `questJobGroup.csv`; the separator typos of the old calls are fixed), `WorldData/{layer,school,World}.csv` (World.csv: id, folder, name text id; read by CWorldMng and by the database server), `ItemData/FlyffPiece/Exchange.csv`, `DropItem/propDropEvent.csv` (not loaded while CT_DROP_ITEM_REFORM is CS_VER1), `Window/textEmotion.csv`, `ConsignmentMarket/VendibleWorldList.csv`, `Mover/propMoverEx{,Helper,Summon,Drop}.csv`, `Character/character{,Equip,Menu,Lang,Teleport,VendorSlot,VendorItem,VendorFixed,Buff}.csv` (linked by the `npc` key). A column whose old `=` meant NULL_ID is read with that default (`kRow.Symbol( col, static_cast<int>( NULL_ID ) )`); read a SYMBOL column with `Symbol()`, never `UInt()`/`Int()` (they parse the raw text). The big ones (propMover, Spec_Item, propSkill) were converted with a generator that reads the old loader: the loader text and the CSV header come from the same list of reads, and the parity dump is a hash of the raw struct bytes of every row. A cell in an integer column that carries a decimal or a thousands comma is reported at load; the old scanner silently truncated it (`atoi`). Prove each migration by dumping what the old and the new loader parsed (temporary dump code in the loader, compare, remove). Lua stays for real logic only. Plan and design: `PROPOSAL_SCRIPTS.md`.
- Small, sectioned or per-language data (settings, schedules, named sets, records with lists) is TOML, read by `FLToml` (`Common/FLToml.h`, toml++ in `ThirdParty/tomlplusplus`, `.toml` files, snake_case keys, UTF-8): typed accessors with defaults, `Need()` for required keys, `ReportUnused()` flags typo keys, errors are logged as `[ TOML file line N section.key: message ]` and `Ok()` tells the loader. A TOML table is sorted by key: where the file order matters (ids by position) use an array of tables (`[[aggro]]`). Done: `Settings/GameConstants.toml`, `Settings/Combat.toml` (attack speed bonus, charge multiplier, experience reduction by level gap; read by world server and client), `Mover/propAggro.toml`, `Lord/{election,lordevent}.toml`, `Minigame/MiniGame_*.toml`, `Guild/GuildCombat.toml`, `Event/RecurringSpawns.toml`, `Event/propEvent.toml`, `Quest/prop{Guild,Party}Quest.toml`, `Event/randomEventMonster.toml` (monsters with their positions; was two linked CSVs), `Event/EventArena.toml` (the old 7 Arena lists in one file; world server arena channel only), `ItemData/{SetItem,RandomOptItem,accessory,Exchange_Script}.toml` (records with nested lists: `[[set_item]]` with `elements`/`avail`, `[[menu]]` with `[[menu.set]]`), `Mover/CreateMonster.toml` (was `Lua/CreateMonster.lua` + the dead `Mover/CreateMonster.txt`). CSV stays for big uniform tables. Which files fit which format: `PROPOSAL_SCRIPTS.md` section 9.
- A language without its own `Language/<name>_<LANG>.txt` falls back to the English file (`GetLangFileName`); `FLYFF_LANGUAGE`/`FLYFF_CODEPAGE` env vars select another language when there is no config.ini (tests).
- Data tables are loaded by name: after moving/renaming a file grep the file name AND its stem, update the tools in
  `Source/ToolSource` (they carry copies of the loaders), `resource.txt`, `Masquerade.prj`, then run `check-resources.ps1`.
- The v21 client runs the new UI (`CT_NEWUI_19 = CS_VER2`): `Data/Resource/Theme/English` must be the new-UI theme (`scripts/dev/build-english-theme.ps1`);
  the old light English theme gives white-on-white text. Asset folders are git-ignored downloads.
- Texts live in the CSV catalog `Data/Resource/Text/<language>/*.csv` (`key,text`, UTF-8, listed in `index.csv`; English is the base, another language
  only overrides). `FLTextCatalog` loads it into `CScript::m_mapString`; there is no `PreLoadText.txt` or `.strings` table for those texts any more
  (`textClient.script`, the quest/patrol destination and alphabet tables are merged into it; only the disabled GameGuard table stays direct). Validate with `scripts/data/text-check.py` and
  `scripts/data/ids-check.py`; `scripts/data/text-export.py` regenerates the catalog from imported asset tables. `FLYFF_TEXT_DUMP=<file>` dumps the
  loaded string map per program (parity tests).
- A missing text makes the client print the raw `IDS_...`/`TID_...` id. NPC dialog texts are `Text/<language>/dialog.csv`
  (`DLG_<n>` = the number a script gives to `Say(n)`; read by `WorldDialog.dll`, not by the catalog index); its 46 key lines must stay unique.
  `textClient.csv` has a third column `color` for its `TID_` keys (the numbered client texts; numbers come from `defineText.h`).
- The define headers live in `Data/Resource/Define/` (`define*.h`, `ResData.h`; the projects add that folder to the include path, the loaders
  read the headers named in `Define/DefineList.txt`). Stop all Neuz/server processes before scripted edits of them (they hold them open).
- Formatting: `.clang-format` is plain LLVM (only `SortIncludes: Never` and `LineEnding: DeriveCRLF` differ). New and rewritten code follows it
  (`clang-format.exe` is in `C:\Program Files\Microsoft Visual Studio8\Community\VC\Tools\Llvmdin`); do not mass-reformat old code (tabs, Allman).
- Say plainly when a mistake of mine caused a problem, fix it, and note the lesson in the plan.

## Working style

Work autonomously through the plan: commit each verified step (small, one topic, message explains the why), ask only for real
decisions. Do not claim something works that was not run; say what was not verified (e.g. tools that cannot be built here).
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
