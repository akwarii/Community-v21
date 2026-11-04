---
name: move-resources
description: Move or rename files of Data/Resource and fix every reference (code, tools, manifests). Use when grouping resource files into folders or renaming them.
---

# Move resource files

1. **Decide the group.** Folder names must not collide with the asset folders (`Icon`, `Item`, `Model`, `Music`, `SFX`, `Skill`, `Sound`,
   `Theme`, `Weather`, `World`, `Client`). Check who loads the file: `git grep -n -i "<name>" -- Source Data` and also the stem without extension
   (names built at run time, language suffixes, text tables are in `Text/`). Files with no reference anywhere are candidates for deletion
   instead of a move (prove it with the smoke test and a client session).
2. **Dry run**: `py -3 -I scripts/data/regroup.py <Folder> <file> [<file> ...]` lists the files whose references would change.
   Read the list: loader strings in `Source/GameSource`, the tool copies in `Source/ToolSource/*` (Beast, Cola, Daisy, Miranda, SfxEditor),
   `Data/Resource/{resource.txt,Masquerade.prj,Define/DefineList.txt}`, Lua `dofile`, setup scripts.
3. **Apply**: same command with `--apply` (byte safe, `git mv`). Then edit by hand what the script cannot see:
   wildcards in `resource.txt` (`"propQuest*.script"` -> `"Quest/propQuest*.script"`), names assembled in code (e.g. `GetLangFileName` gets a prefix),
   comments that name the file.
4. **Client packed files** (listed in `resource.txt`) can move too: the client looks files up by relative path in `.res` archives and falls
   back to the disk. The packer is not in the repo; keep manifest entries and paths in sync.
5. **Verify**: `check-resources.ps1`, build, smoke test + compare, client session (see `verify-change`). A loader that cannot find its file usually
   logs nothing, so also prove loading with a trace or a known value in the client.
6. Commit with the list of loaders changed; mention that tools were edited but not built.

The define headers stay in `Data/Resource/Define/` (on the include path of the 9 projects and read at run time through `Define/DefineList.txt` and
`WorldDialog/FLDefinesToString.cpp`): a rename there needs the `#include` lines too. Do not move files that tools read from fixed locations, or world asset folders.
Dead-file candidates still open and the remaining root groups: `CLEANUP_PLAN.md`.
