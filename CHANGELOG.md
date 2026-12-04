# Changelog

A high-level record of what changed in this source tree, for people who run it or build on it. It says *what* changed
and what that means for you; the commit history has the details. Newest first.

Entries are grouped by area: **Build & tooling**, **Code**, **Data**, **Text & translation**, **Content**, **Server setup**.
Mark anything that breaks an existing setup (renamed files, new formats, removed content) with **Breaking:**.

## Unreleased

Only high and medium level changes are listed while the cleanup is in progress; the commit history has the rest.

### Data
- **Breaking:** the Lua scripts are gone and their data is TOML/CSV: scheduled events (`Event/ScheduledEvents.toml`, `Event/Notices.toml`;
  `/event reload` replaces `/lua event`), item upgrade chances (`Item/Upgrade/*.csv`; `/ReloadConstant` reloads them), party dungeons
  (`Dungeon/`), tax (`Tax/Tax.toml`), secret room (`SecretRoom/`), 1:1 guild combat (`Guild/Combat1to1.toml`), guild house tender
  (`Guild/`), and the smaller scripts (extract chances, Baruna NPC, monster skills, PC bang, master/pupil, quiz event).
- **Breaking:** the big tables have snake_case columns, the columns that are empty or constant in every row are gone, and probability
  columns name their scale: `Item/Spec_Item.csv`, `Skill/propSkill*.csv`, `Mover/propMover.csv` and 16 smaller tables.
  `scripts/data/convention-check.py` checks every table; `export-legacy.py` still writes the old layout for ATools.
- **Breaking:** the remaining script formats are tables: window layouts (`Window/Windows.csv` + `Controls.csv`), models
  (`Model/Models.csv`, `ModelMotions.csv`), terrain (`Model/Terrains.csv`), the guide, help, tips, FAQ and tutorial
  (`Window/*.csv`), the sound and music lists (`Audio/`), the define header list, the languages (`Text/Languages.toml`) and
  `Masquerade.prj` (now `Project.toml`). The 42 window info texts are UTF-8 `Window/Info/*.txt`.
- **Breaking:** folders moved: the `Data` suffix is dropped (`Item/`, `Skill/`, `Model/`, `World/`), `Client/` is merged into `Window/`,
  `Language/` into `Text/` (`ChatFilter.txt`, `ForbiddenNames.txt`, `Letters.toml` per language), `Settings/` into the data root,
  `ConsignmentMarket/` is `PlayerMarket/`. Asset names lost their edge spaces (`migrate-assets.ps1` renames them in a download).
- Hard-coded lists moved into data: the worlds without teleport, battle music and revival positions (`World/Worlds.csv`),
  monster flags (`Mover/propMover.csv`), angel summon rates (`Item/AngelSummon.toml`), default hair colours
  (`Character/HairColors.csv`), buff groups (`Item/BuffGroups.csv`), the hourly event drop weights (`Event/DailyEventDrop.toml`).
- Unused texts were removed from the catalog (1,407 `IDS_` texts, 5,778 texts of removed windows, items and quests); the world
  region tables and the `TID_` texts are kept whole.

### Content
- Fixed: the gold drop penalty by level difference never applied; card combination for `II_GEN_MAT_ELE_LIGHTING3` never matched;
  the maintenance and "Any HH:MM" event notices were never or late; the guild house quest house type; the 1:1 guild combat
  win message. The 1:1 guild combat durations are still unset (0, every fight ends as a draw): set them before using it.
- Background music plays again, a missing music file is skipped instead of turning the music off, and the client buff bar
  groups the EXP scrolls like the database server does. The guide character is called Pang everywhere.

### Build & tooling
- **Breaking:** the downloaded asset folders (Icon, Item, Model, Music, SFX, Skill, Sound, Theme, Weather, World) live in
  `Data/Resource/Assets/`; run `migrate-assets.ps1` once on an existing download.
- **Breaking:** the old content editors in `Source/ToolSource` (Beast, Cola, Daisy, Miranda, SfxEditor) are removed; use ATools
  (`Source/ToolSource/ATools`, built separately). `scripts/data/export-legacy.py` writes the old formats it reads from the tables
  and `import-legacy.py` brings its edits (GUIEditor windows, WorldEditor region texts) back.
- **Breaking:** a new player launcher (`Source/GameSource/Launcher`) replaces the old patch pipeline: patches from a static
  HTTP(S) host, shows news, edits graphics settings. `scripts/data/make-manifest.py` builds the package; server-only data is
  left out of it (`scripts/data/client-package.toml`).
- **Breaking:** third-party and library replacements: Lua is removed, music plays through miniaudio instead of Miles (and FMOD),
  D3DX9 comes from a package (`ThirdParty/d3dx9`, x86 and x64) instead of the 39 MB `ThirdParty/directX`, logging is spdlog,
  crypto is Windows CNG, the lock is a `std::recursive_mutex`, the dead memory pools, Win9x sockets and unused helpers are removed.
  Log messages carry real levels, every server logs start and stop and its network links.
- `scripts/dev/parity/` holds the before/after dump tools that prove a data migration changes nothing.
- New `PROPOSAL_SECURITY.md`: how the login, stored passwords and server secrets are protected today (weakly) and a step plan.
  `PROPOSAL_64BIT.md` is the x64 plan. Nothing in either is done yet.

### Server setup
- The character PIN is off when there is no `config.ini`; set `FLYFF_2ND_PASSWORD=1` for the servers and the client to turn it on.
  `scripts/dev/client-run.ps1` logs in with the keyboard and enters the world.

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
