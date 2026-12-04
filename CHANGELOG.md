# Changelog

A high-level record of what changed in this source tree, for people who run it or build on it. It says *what* changed
and what that means for you; the commit history has the details. Newest first.

Entries are grouped by area: **Build & tooling**, **Code**, **Data**, **Text & translation**, **Content**, **Server setup**.
Mark anything that breaks an existing setup (renamed files, new formats, removed content) with **Breaking:**.

## Unreleased

### Data
- `World/Worlds.csv` has the optional column `teleport` (0 = a player there cannot be teleported to or summoned by the lord skills): the list of arenas, dungeons and secret rooms moves out of `FLWSUser::IsTeleportable`.
- 1,407 `IDS_` texts that nothing names are removed from the English catalog (1,210 old propMover comment ids in
  `Tables/Movers.csv`, 181 unused region texts in `World/WdMadrigal.csv`, a few world, FAQ, guide and tutorial texts).
  `TID_` texts and the texts of worlds whose files are not in the asset download are kept.
- **Breaking:** `Item/Spec_Item.csv` has snake_case columns (`pack_max`, `item_kind1`, `parts`, `item_level`, `dest_param0`,
  `adj_param_val0`, `hit_skill_prob_10k`, `min_level`, `grade`, `description`, `icon` ...); `dwNum`, `nItemResistWind` and
  `nItemResistEarth` (one value in every row) are gone and the loader no longer accepts the 31 columns no row has.
  `export-legacy.py` still writes the old Spec_Item.txt order and names for ATools.
  `convention-check.py` now checks every data table (no table keeps the struct member names).
- **Breaking:** `Skill/propSkill.csv`, `Skill/propTroupeSkill.csv` and `Skill/propSkillAdd.csv` have snake_case columns (`skill_kind1`,
  `req_level`, `skill_ready`, `use_when`, `description`, `apply_prob_100` ...); the item leftover columns that hold one value in
  every row (`dwNum_`, `dwPackMax_`, `wItemEatk_`, `dwParry_`, `dwblockRating_`, the five `nItemResist*_`, `dwExpertLV_`,
  `dwQuestId_`) are gone (the loader sets that value) and the loaders no longer accept the 55 columns no file has.
- **Breaking:** `Mover/propMover.csv` has snake_case columns (`ai`, `hit_rate`, `evasion_rate`, `rank`, `attack_item1`, `add_hp`,
  `exp`, `mark_file` ...); the 22 columns empty in every row (`dwRace`, `dwSize`, `dwThrustRate`, `dwSndAtk1` ...) are gone and
  `comment` (a text id nothing read) is `note`, a plain remark. `export-legacy.py` still writes the old column order for ATools.
- **Breaking:** the scheduled events are `Event/ScheduledEvents.toml` (rates, drops, gifts, spawns, keep-connect rewards;
  shipped without events, an example in its header) and the automatic notices `Event/Notices.toml` (was `Lua/Event.lua` +
  `Lua/Func/EventFunc.lua`, now gone with the `Lua/` folder); the drops use `hour_weights` of `Event/DailyEventDrop.toml`.
  `/event reload` (was `/lua event`) reloads them.
- **Breaking:** the item upgrade chances are `Item/Upgrade/PiercingChance.csv`, `RefineChance.csv`, `AttributeRefine.csv` and
  `BarunaRefine.csv` (was `Lua/ItemUpgrade.lua`); `/ReloadConstant` reloads them on the world server.
- **Breaking:** the party dungeons are `Dungeon/PartyDungeons.toml` + `Dungeon/PartyDungeonMonsters.csv` (was `Lua/PartyDungeon.lua`).
- **Breaking:** the tax settings are `Tax/Tax.toml` (was `Lua/Tax.lua` + `Lua/Func/TaxFunc.lua`); the payout and rate change
  times are `[pay]` / `[rate_change]` `day` + `time`.
- **Breaking:** the secret room is `SecretRoom/SecretRoom.toml` + `SecretRoom/Monsters.csv` (was `Lua/SecretRoom.lua` +
  `Lua/Func/SecretRoomFunc.lua`).
- **Breaking:** the 1:1 guild combat is `Guild/Combat1to1.toml` (was `Lua/GuildCombat1TO1.lua`); the open times are
  `[[open]]` `day` + `time`.
- **Breaking:** the guild house tender is `Guild/HouseTender.toml` + `Guild/Houses.csv` + `Guild/HouseQuests.csv` (was
  `Lua/GuildHouseTender.lua` + `Lua/Func/GuildHouseFunc.lua`).
- **Breaking:** the columns of 16 tables are snake_case and name their scale: e.g. `DropItem/ByMonster.csv` `gold_min`, `count_max`,
  `Character/Exp/Character.csv` `stat_points`, `max_exp_gain`, `DropItem/DropRefineChance.csv` `luck0_prob_3b` (3,000,000,000 = 100%),
  `Pet/LevelUpChance.csv` `p1_prob_10k`, `DropItem/LevelPenalty.csv` `level_difference`, `item_factor`, `gold_factor` (multipliers).
  Comment lines lost their spreadsheet comma runs. `scripts/data/convention-check.py` checks the table conventions.
- **Breaking:** the data folder `ConsignmentMarket/` is renamed `PlayerMarket/` (`CategoryTree.csv`, `Settings.toml`).
- **Breaking:** `Language/` is merged into `Text/`: `Text/Languages.toml`, and per language folder `Text/<language>/ChatFilter.txt`,
  `ForbiddenNames.txt`, `Letters.toml` (was `Language/ChatFilter_USA.txt`, `Letters_USA.toml`, ...); the `file` suffix key of
  `Languages.toml` is gone. `Settings/` is dropped: `Combat.toml`, `GameConstants.toml`, `ClientOptionsDefault.ini` sit in
  `Data/Resource` next to `Project.toml`.
- **Breaking:** asset files whose name had a space at the edge of a name part (`Obj_ AzriaThicket01.o3d`, `mvr_PetOwl .dds`,
  `MapLoading_ herneos.tga`, ...) lose the space; `migrate-assets.ps1` renames them in a download and rewrites the names a
  model file stores (its own and its textures'). The `Theme/Default/BuffpetStatusBg.tga` pet window background now loads.
- **Breaking:** the window layouts are `Window/Windows.csv` + `Window/Controls.csv` (one row per window / control, in order)
  instead of `Window/resdata.script`.
- **Breaking:** the models are `Model/Models.csv` (type, index, file name, flags) and `Model/ModelMotions.csv` instead of
  `mdlObj.script` / `mdlDyna.script`.
- **Breaking:** the terrain textures are `Model/Terrains.csv` (group,id,texture,block,sound,water) instead of
  `Model/Terrain.script`; the water animation frames are the rows of a `water` list.
- **Breaking:** `Masquerade.prj` is `Project.toml`: the table paths the project loaders read (models, worlds, terrain,
  movers, skills, skill levels, characters, help); the load order is fixed in the code, the unused entries are gone.
- **Breaking:** the list of define headers is `Define/DefineList.csv` (scope,file) instead of `DefineList.txt`.
- **Breaking:** the languages (folder, file suffix, code page, fonts) are `Language/Languages.toml` instead of
  `Language/propLang.txt`.
- **Breaking:** the guide (Pang) steps are `Window/Guide.csv` (one row per step or event guide) instead of `Guide.inc`.
- **Breaking:** the sound and music lists are `Audio/Sounds.csv` and `Audio/Music.csv` (id,file,note) instead of
  `sound.inc` / `default.bgm`.
- **Breaking:** the help texts and the help tree are `Window/Help.csv` (keyword,text: one row per paragraph) and
  `Window/HelpTree.csv` (level,keyword) instead of `help.inc` / `treeHelp.inc`.
- **Breaking:** the help tips, FAQ, tutorial pages and instant help are `Window/{Tips,Faq,Tutorial,InstantHelp}.csv` (text ids)
  instead of `*.inc`; the tutorial no longer adds an empty page after the last one.
- **Breaking:** the 42 plain window info texts (refine, piercing, Rainbow Race, secret room, lord, pet windows ...) are
  `Window/Info/<Name>.txt`, UTF-8 without BOM, instead of `Client/<Name>.inc`; `ServerTransferInfo.txt` joined them (was CP949).
- **Breaking:** `Client/` (window info texts, help, guide, tutorial) is merged into `Window/`; the sound list is in `Audio/`,
  `ClientOptionsDefault.ini` is in `Settings/`.
- **Breaking:** the data folders lost their `Data` suffix now that the assets live in `Assets/`: `ItemData/` -> `Item/`,
  `SkillData/` -> `Skill/`, `ModelData/` -> `Model/`, `WorldData/` -> `World/` (older entries below use the old names).
- Quest items are one `Quest/questItem.csv` with a `role` column instead of five item tables.
- The data-only Lua scripts (PC bang, master/pupil, event monsters, quiz event) are TOML/CSV now; Lua stays for real logic only.
- **Breaking:** `Lua/ItemExtract.lua`, `Lua/BarunaNpc.lua` and `Lua/MonsterSkill.lua` are replaced by `ItemData/ExtractChance.csv`,
  `ItemData/BarunaNpcLevels.csv` + `BarunaNpcExp.csv` and `Mover/MonsterSkills.csv`; the Baruna NPC levels are no longer repeated in `Lua/ItemUpgrade.lua`.
- **Breaking:** the six `Lua/ItemUpgrade<Module>.lua` scripts (accessory, general, Baruna, costume, system pet, eat pet) are one set of tables in
  `ItemData/Upgrade/` (refine groups and levels, piercing, random options and their stat values, combination), each row naming its module.
- The item drops of `Event/Events.toml` share their drops over the hours by `hour_weights` of `Event/DailyEventDrop.toml`
  (was a copy of the same 24 numbers in the code); every hour weight must be above 0.
- `Item/BuffGroups.csv`: the EXP amplification scroll families (a buff of a member scroll is shown and saved as its group
  scroll) and the EXP scroll buffs that share one buff icon (was three lists in the client and database server code).
- `Mover/propMover.csv` has a last column `flags` (`MPF_FORCE_DROP`, `MPF_SHARED_EXP`, `MPF_STEAL_FREE`, `Define/define.h`): the
  Colosseum/event monsters without a level drop penalty, the dungeon bosses that share their EXP, the event monsters anyone may
  fight (were monster lists in the code). The Thailand-only rule for `MI_MRPUMPKIN5` stays in the code.
- `World/Worlds.csv` has the optional columns `battle_bgm` (0 = no battle music, client) and `revival_world`, `revival_x/y/z`
  (a fixed revival position, before the revival region of the world file): the boss dungeons and the guild war world were
  world ids in the code.
- `Item/AngelSummon.toml`: the angel creation materials (Orichalcum, Moonstone), the result angels and their percent per
  material (was code in the world server).
- `Character/HairColors.csv`: the default hair colour of each sex and hair mesh, shown for a white hair colour (was two arrays
  in the code).

### Content
- Automatic notices (`Lua/Event.lua`, off by default): the maintenance notice "Thu 8:50" never matched the clock text
  "Thu 08:50" and never ran; an "Any HH:MM" notice compared digit strings ("23".."0" <= "9".."5") and was often first
  shown a day or a week late. Both fixed.
- The guild house quests (`Guild/HouseQuests.csv`) keep their house type (it was always read as 0; nothing uses it yet).
- The 1:1 guild combat win message names the 1 chip a winner gets (`win_chips = 1`; it said 0). Its waits and fight time
  (`entrance_wait_seconds`, `war_wait_seconds`, `war_seconds`, `war_close_wait_seconds` in `Guild/Combat1to1.toml`)
  were never set and are still 0, so every fight ends at once as a draw: set them before using it.
- The gold drop penalty by level difference (`DropItem/LevelPenalty.csv` `gold_factor`) applies: a reversed comparison
  always used the first row (factor 1), so killing far weaker monsters never reduced the dropped Penya.
- Background music plays again: Miles loads its OGG/MP3 plugins from the client folder, where they never were;
  `mssogg.asi`/`mssmp3.asi` moved from `Data/Resource` to `ThirdParty/miles` and `build.ps1` copies them next to `Neuz.exe`.
  (The asset move had also left the music list without its folder in the loader that v21 compiles; fixed.)
- Card combination works again for its one card, `II_GEN_MAT_ELE_LIGHTING3`: the old Lua named it without quotes, so the item id was 0
  and nothing ever matched.
- `textClient.csv`: the colour column is optional (empty = white); the 68 plain strings moved to their own tables.
- The client buff bar now treats the scrolls A3/A4, B3/B4 and S3/S4 like the rest of their family (one EXP icon and tooltip, the
  group scroll's icon), as the database server already did when it loads a saved buff (`Item/BuffGroups.csv`).
- `/ReloadConstant` also reloads `Item/AngelSummon.toml` and `DropItem/LevelPenalty.csv` on the world server (the level
  penalty rows are replaced, no longer appended to on a second load).

### Text & translation
- 5,778 catalog texts that nothing names any more (texts of removed windows, items and quests, the old patch client) were removed;
  the world region tables are kept whole, because their texts are named by world files that may not be downloaded.
- The guide character is called Pang everywhere (three guide and help texts still said "Infopang").

### Build & tooling
- New `scripts/data/export-legacy.py`: writes the old formats the ATools editors read (`Masquerade.prj`, model, terrain and
  character scripts, positional `propMover.txt`/`propItem.txt`, an `IDS_` string file, `resData.inc`/`resData.txt.txt`,
  `Client/sound.inc`, the define headers) from today's CSV/TOML data into `Output/atools/` (see its `README.txt`);
  `export-legacy-check.py` reads them the way ATools does and compares with the originals from git history.
- New `scripts/data/import-legacy.py`: brings what the ATools editors save back into the data: GUIEditor windows
  (`resData.inc`/`resData.txt.txt`/`resData.h` -> `Window/Windows.csv`, `Controls.csv`, the window texts, `Define/ResData.h`)
  and the WorldEditor's region texts (`World/<w>/<w>.txt.txt` -> `Text/<language>/World/<w>.csv`). The export now also writes
  those `.txt.txt` files: without them a WorldEditor save wrote every region without its title. A save without edits imports
  as no change; `import-legacy-check.py` proves it by emulating the editors' saves.
- The scheduled event manager is named after what it does, not after Lua: `Common/ScheduledEventMng.{h,cpp}` (`CScheduledEventMng`,
  was `EventLua.{h,cpp}` / `CEventLua`); the switches are `__SCHEDULED_EVENT_GIFT/CHEEREXP/SPAWN/KEEPCONNECT` (were `__EVENTLUA_*`).
  The GM command is `/event reload` (was `/lua event`).
- Lua is gone: every script was data and is a TOML/CSV table now (`Lua/` is gone), and the client's per-model effect
  scripts (`__BS_EFFECT_LUA`, `Assets/SFX/Scripts/<model>.lua`, none ever shipped) are removed with `Common/LuaBase.*`,
  the `lua` library project and `ThirdParty/Lua`.
- **Breaking:** the downloaded asset folders (Icon, Item, Model, Music, SFX, Skill, Sound, Theme, Weather, World) live in
  `Data/Resource/Assets/`; everything else in `Data/Resource` is tracked data. Run `migrate-assets.ps1` once on an existing
  download. The music list moved to `Audio/` and names bare file names.
- `scripts/dev/parity/`: the before/after dump tools that prove a data migration changes nothing (hook header, run scripts,
  `compare_dumps.py`, Lua call reader), with the steps in its README.
- **Breaking:** the old content editors (Beast, Cola, Daisy, Miranda, SfxEditor in `Source/ToolSource`) are removed; use ATools
  (WorldEditor, ModelEditor, GUIEditor, SfxEditor). ATools reads the original resource formats: `export-legacy.py` writes them
  from this tree's tables and `import-legacy.py` reads the edits back.
- The ATools source is in `Source/ToolSource/ATools` (upstream commit `36a3433`, public domain), built separately with its own
  `ATools.sln` (Qt 5.13, DirectX SDK, Assimp).
- Dead tools, libraries and binaries removed: `ToolSource` `Document/`, `Flyff Update Tool`, `Max2009Exporter`, `st`, `sExt`,
  `merge2`, `ScriptConvert`, `FileEncryption_API`, `ProfileView`; `LibrarySource/database`, `resource`, `ui/FLCmdOption`; the
  unbuilt BugTrap source (headers and prebuilt x86/x64 libs kept); five unused libs in `ThirdParty/directX`; `Flyff File Mover.exe`
  and `Newtonsoft.Json.dll` (`build.ps1` does the copy); stale VS2005 project files and include/library paths to missing folders.
- Lua 5.5.1 (was 5.3.4 with a prebuilt `lua53.lib`): built from `ThirdParty/Lua/src` by `Source/LibrarySource/lua` into
  `FLLua.lib`, for x64 and Win32. Lua 5.5 makes `for` loop variables read-only: `GetTimeToNumber` in
  `Lua/Func/EventFunc.lua` and `GuildHouseFunc.lua` no longer assigns to its loop variable (same result).
- **Breaking:** the background music plays through miniaudio 0.11.26 (`ThirdParty/miniaudio`, linked into `Neuz.exe`) instead
  of the Miles Sound System: `mss32.dll` and the `.asi` codec plugins are gone (`build.ps1` removes old copies from `Client`).
  One player (`Common/Music.cpp`, `Music2.cpp` merged into it) serves every version; before `__VER 15` it keeps its
  fade-out between tracks. The unused FMOD backend and its `__USE_SOUND_LIB_FMOD` switch are removed.
- A music file that cannot be opened is skipped (logged once) and the current track keeps playing; before, one missing
  file turned the music off for the whole session.
- **Breaking:** the 39 MB DirectX SDK copy `ThirdParty/directX` is gone: d3d9, DirectSound and DirectShow come from the
  Windows SDK, D3DX9 from Microsoft's `Microsoft.DXSDK.D3DX` package (`ThirdParty/d3dx9`, x86 and x64). `build.ps1` copies
  `D3DX9_43.dll` and `D3DCompiler_43.dll` next to `Neuz.exe` and the servers, so the DirectX End-User Runtime is no longer
  needed. Direct3D error logs show the HRESULT in hex instead of its name (`dxerr9` is gone).
- **Breaking:** a new player launcher (`Source/GameSource/Launcher`, `Client/Launcher.exe` + `launcher.toml`) replaces the
  old patch pipeline (`ToolSource/PatchClient_V2`, `Updater`, `ClientPatchList`, removed with the server watchdog
  `ToolSource/Launcher`): it patches from a static HTTP(S) host (SHA-256 manifest, resumable parallel downloads,
  self-update), shows news from a `news.toml`, edits the graphics settings of `neuz.ini` and starts the game.
  `scripts/data/make-manifest.py` builds the package to upload (see `Source/GameSource/Launcher/README.md`).
  The package leaves out the server-only data (`scripts/data/client-package.toml`: drop and upgrade chances, event, dungeon,
  tax, guild siege and house settings, NPC dialogs): players never get the files only the World/Database servers read.
- The lock of the servers and the client (`LibrarySource/thread` `CMclCritSec`/`CMclAutoLock`) is a `std::recursive_mutex` /
  `std::lock_guard` instead of a Win32 `CRITICAL_SECTION` wrapper; same names, still recursive, usable with the std lock types.
- The logs of the servers and the client are written by spdlog 1.17 (`ThirdParty/spdlog`, header-only) instead of the old
  `LibrarySource/logging` writer thread and file classes: same `FLERROR_LOG`/`FLINFO_LOG` macros, file names and line
  format; warnings and errors reach the file at once (a crash or a killed server no longer loses its last lines).
- Log messages: the client's start-up progress lines, its GPU/CPU lines and the login steps are INFO/TRACE instead of ERROR
  (the client error log now holds real problems only); every server logs `started`/`stopping` (or `start failed`), and
  its network log names each listen and connection (`CDPCoreSrvr listening on 127.0.0.1:4000`) and reports a lost link to
  another server as an ERROR; about 50 messages that said nothing (`""`, `aa`, `Error`, `range over`, `Lock failed` ...) now
  give the values. The CPU name is no longer used as a printf format.
- `LibrarySource/logging` is only the log macros over spdlog now (3 files): the debug-build log window, which needed an
  `FLResCommon.dll` that nothing builds, is removed with the Win32 dialog, list and combo box classes of `LibrarySource/ui`;
  `FLMyTrace` (the status text of the server windows) moved from `logging/` to `ui/`.
- `LibrarySource/memory` is removed: its object pools (`MEMPOOLER_*` macros, `FLMemPooler`, `FLLowBufferPool`) were switched off
  long ago and only called `new`/`delete`; the code allocates directly now (the network buffers were freed with `delete`
  instead of `delete[]`, fixed). One project less in `library80.sln` and `FLMemory.lib` is no longer linked.
- `LibrarySource/crypto`: Triple DES, the login password's AES-128 ("Rijndael") and MD5 are done by Windows CNG (bcrypt)
  instead of ~1,900 lines of hand-written ciphers; same functions, same bytes (proven on test vectors: the game keys,
  random keys and data, chained CBC calls). The single-key DES and the unused Rijndael modes are gone. CRC32 and XOR stay.
- `PROPOSAL_SECURITY.md`: how the login, the stored passwords and the server secrets are protected today (weakly: the
  stored value is what the client sends, built-in keys, the hash re-sent in clear, no guessing limit, shared SQL passwords)
  and a step plan to fix it; nothing changed yet.
- `LibrarySource/common` trimmed: `FLArray`, `FLFileUtil`, `FLFindFile` and the unused string helpers (`FLTokenize`,
  `FLTrim*`, `FLTimeToString`, `FLEnumStringsIntoCharBuffer`, `FLMultiByteToWideCharWithAlloc`) are removed; nothing called them.
- `LibrarySource/network`: the Windows 95/98 socket path (event-select sockets `FLClientSockE`/`FLServerSockE`, chosen
  when `FLIsWindows9x()` was true) is removed; servers and client always use the I/O completion port sockets, as before.

### Server setup
- The servers no longer read `MoveScript.inc` (a Release-only file mover that deleted the script after moving the listed
  files; the file never existed). The notice and the guild combat board texts are looked up in `Text/<language>/` (the code
  put `Window\` in front of that path, so they could never load); the files are in no package (`MISSING_ASSETS.md`).
- The character PIN (second password after the character selection) is off when there is no `config.ini`; set
  `FLYFF_2ND_PASSWORD=1` for the servers and the client to turn it on. `scripts/dev/client-run.ps1` now logs in with the keyboard and enters the world.

## 2026-11-04: Data conventions and feature folders

### Data
- **Breaking:** `Data/Resource` is grouped by feature (`Settings/`, `Character/`, `NPC/`, `Pet/`, `Mover/`, `ItemData/`, `Quest/`, ...)
  and the tables are renamed to say what they hold. The define headers live in `Data/Resource/Define/`.
  Use `scripts/data/move-data.py` for further moves.
- Every data table is read by the typed CSV reader (`FLTable`) or the TOML reader (`FLToml`); no table is parsed token by token any more.
- One set of CSV conventions: empty cell = not set, 0/1 booleans, ISO times, no BOM, the probability scale in the column name, remarks in a `note` column.
- Small key/value settings are TOML (`Settings/Combat.toml`, `Settings/GameConstants.toml`, consignment market, Flyff piece daily payment, ...).
  Combat constants (attack speed bonus, charge multiplier, experience reduction) moved out of the code into `Combat.toml`.
- `WorldData/World.csv` replaces `World.script` for the world, client and database servers.
- Unused columns were dropped from the big tables (193 columns in 10 CSVs); `questJob.csv` names job groups (708 KB to 36 KB).

### Text & translation
- The text catalog is split by subject; allowed name letters are one `Language/Letters_<LANG>.toml` per language (the shop title rule works again).
- The 50 missing `Client/*.inc` window text files were recovered and the help catalog translated.
- Exchange menus: the 913 missing list and result texts were generated.

### Content
- Items: names and descriptions for the 479 that showed their raw id; 190 items whose icon exists in no package were removed.
- Fixes for text/sound id collisions, bad NPC keys, wrong item kinds.

### Build & tooling
- Data checks (`scripts/data/*-check.py`): every resource literal exists, cross-table ids resolve, no define collisions.
- Start scripts wait until each server is ready before starting the next.

## 2026-11-03: Typed tables, TOML and quests from tables

### Data
- **Breaking:** the big tables are typed CSV: `Mover/propMover.csv` (1,224 monsters/NPCs), `ItemData/Spec_Item.csv` (14,282 items),
  `SkillData/propSkill*.csv`, jobs, motions, experience tables, pets, costumes, ultimate weapons, drops and ~30 more. Each migration was
  proved by comparing what the old and new loaders parsed.
- **Breaking:** quests are built from tables (`Quest/quest.csv` + linked `quest*.csv`); the `propQuest` scripts and their loader are gone.
  Guild and party quests are TOML.
- TOML for sectioned settings: aggro, lord election and events, minigames, guild combat, period events, arena lists.
- Data fixes found by the migration: RABBIT03 clothes price, the Mafl_Demianz vendor stock, two quest separator typos.

### Code
- `WorldDialog`: the compiled NPC engine (34.6k lines) was removed; dialogs run from the dialog script.
- Real defects from the clang baseline fixed (delete of `void*`, `delete`/`new[]` mismatches, `sizeof(pointer)`, format strings).
- `ThirdParty/boost` and `ThirdParty/json` removed (std equivalents); the unused AI_Script experiment dropped.

## 2026-11-02: Cleanup, translation and the text catalog

### Text & translation
- Korean comments, string literals, data lines and NPC dialogs were translated to English.
- **Breaking:** texts live in the CSV catalog `Data/Resource/Text/<language>/*.csv` (English is the base). The `*.strings` tables,
  `PreLoadText.txt` and `textClient.script` are gone; NPC dialogs are `Text/English/dialog.csv` (`DLG_<n>`).
- UTF-16 data files are UTF-8; the scanner reads UTF-8.

### Code
- Dead preprocessor blocks, commented-out code and unused files removed (optional build switches and `#if __VER` blocks kept).
- clang errors and mechanical warnings fixed (CString through varargs, address of temporaries, include case, virtual destructors).

### Build & tooling
- **Breaking:** the repository stores LF line endings (`.gitattributes`); the scanner expands LF to CRLF in memory.
- `.clang-format` is plain LLVM; `CLAUDE.md`, the project skills and the `scripts/dev` / `scripts/data` scripts added.
- `check-resources.ps1` checks that every referenced resource file exists; `migrate-assets.ps1` updates an old asset package.
- `build-english-theme.ps1` builds the new-UI English theme (the old light theme gives white-on-white text).

### Data & content
- Resource files grouped into domain folders; `.inc` became `.script`/`.txt`; tab-separated tables became CSV.
- About 330 cosmetic, event and Taiwan items without icons removed with their sets, accessory and exchange entries.
- The client's runtime state files (`neuz.ini`, `regInfo.dat`) are no longer tracked.

## 2026-11-01: Project setup

### Build & tooling
- **Breaking:** source folders renamed to consistent PascalCase.
- `build.ps1` builds everything and copies the binaries; `setup-server.ps1` sets up the database, logins and starts the servers.
- **Breaking:** database credentials moved to `.env`.
- Obsolete project files, superseded tools and dead source files removed.

## 2025-10-13: Initial import

- The Flyff v21 community source as released.
