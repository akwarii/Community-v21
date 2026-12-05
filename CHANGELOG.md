# Changelog

A high-level record of what changed in this source tree, for people who run it or build on it. It says *what* changed
and what that means for you; the commit history has the details. Newest first.

Entries are grouped by area: **Build & tooling**, **Code**, **Data**, **Text & translation**, **Content**, **Server setup**.
Mark anything that breaks an existing setup (renamed files, new formats, removed content) with **Breaking:**.

## Unreleased

Only high and medium level changes are listed while the cleanup is in progress; the commit history has the rest.

### Data
- **Breaking:** Lua is gone; its data is TOML/CSV (scheduled events, item upgrades, dungeons, tax, secret room, guild combat and house tender, small scripts). `/event reload` replaces `/lua event`.
- **Breaking:** the big tables (`Spec_Item`, `propMover`, `propSkill*` and 16 more) have snake_case columns, no empty or constant columns and named probability scales; `convention-check.py` checks them.
- **Breaking:** the last script formats are tables: window layouts, models, terrain, guide and help, sound and music, `Project.toml` (was `Masquerade.prj`).
- **Breaking:** folders moved: no `Data` suffix (`Item/`, `Skill/`, `Model/`, `World/`), `Client/` into `Window/`, `Language/` into `Text/`, `Settings/` into the data root, `PlayerMarket/`.
- Hard-coded lists moved into data: worlds (teleport, battle music, revival), monster flags, angel summon rates, hair colours, buff groups, event drop hours.
- About 7,000 unused texts removed from the catalog; world region tables and `TID_` texts are kept.
- `Item/ScrollGroups.csv`: the smelting, protection and amplification scroll lists of the client and the world server (was copied in ten places).
- **Breaking:** `daily_keep_connect` is gone from `Event/ScheduledEvents.toml` (nothing used it; the daily play-time gifts are `FlyffPiece/DailyPayment.toml`): a file that still has the key logs "unknown key" and the whole file fails to load, so delete the key.

### Content
- Fixed: gold drop penalty by level, card combination, event notice times, guild house quest type, 1:1 guild combat win message. Its durations are still unset (0): set them before use.
- Background music plays again and skips a missing file; the guide character is called Pang everywhere.
- Fixed: the long English teleport destination names (e.g. Catacombs of Anguish) were cut at 32 characters; the teleport map packets grew by 32 bytes per point, so rebuild servers and client together.

### Build & tooling
- **Breaking:** downloaded asset folders live in `Data/Resource/Assets/`; run `migrate-assets.ps1` once on an existing download.
- **Breaking:** the old editors (Beast, Cola, Daisy, Miranda, SfxEditor) are removed; use ATools (`Source/ToolSource/ATools`), with `export-legacy.py` / `import-legacy.py` converting to and from the tables.
- **Breaking:** a new player launcher (`Source/GameSource/Launcher`) replaces the old patcher; `make-manifest.py` builds the package without server-only data.
- **Breaking:** library replacements: Lua removed, miniaudio instead of Miles, D3DX9 as a package instead of `ThirdParty/directX`, spdlog logging, Windows CNG crypto, std locks, dead pools and Win9x sockets removed.
- Log messages have real levels; servers log start, stop and network links.
- `scripts/dev/parity/` proves a data migration changes nothing.
- New plans, nothing done yet: `PROPOSAL_SECURITY.md` (login and secrets), `PROPOSAL_64BIT.md` (x64).
- Opt-in bug-finding tools in `scripts/dev`: AddressSanitizer build, leak check, clang-tidy baseline, soak test (see CLAUDE.md); the default build is unchanged.

### Server setup
- The character PIN is off without a `config.ini`; set `FLYFF_2ND_PASSWORD=1` to turn it on.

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
