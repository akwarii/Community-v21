---
name: move-resources
description: Move or rename files of Data/Resource and fix every reference (code, manifests, scripts, docs). Use when grouping resource files into folders or renaming them.
---

# Move resource files

1. **Decide the place and the name.** One folder per feature (see the layout in `CLAUDE.md`); the file name says what it holds (PascalCase, no
   `prop` prefix, no folder name repeated). The downloaded art lives in `Data/Resource/Assets/`; `Item`, `Model`, `Skill` and `World` are also data folders (`migrate-assets.ps1` moves only the untracked files out of them), so keep
   those four names for data and do not give a new data folder the name of another asset folder (`Icon`, `Music`, `SFX`, `Sound`, `Theme`, `Weather`). Check who loads the file: `git grep -n -i "<name>" -- Source/GameSource Data` and also the stem without
   extension (names built at run time, language suffixes). A file with no reference anywhere is a candidate for deletion instead of a move
   (prove it with the smoke test and a client session).
2. **Mapping file**: one `<old path> <new path>` per line, relative to `Data/Resource` (a text catalog table with its `Text/English/` path: its
   `index.csv` row follows).
3. **Dry run**: `py -3 -I scripts/data/move-data.py <mapping>` lists the files whose references would change: loader strings in `Source/GameSource`,
   `Data/Resource/{resource.txt,Project.toml,Define/DefineList.csv}`, server ini files, scripts, `CLAUDE.md`, the skills, `scripts/data/client-package.toml` (the player package exclude list).
   Every moved file should appear at least once; one that does not is opened by a name built at run time.
4. **Apply**: same command with `--apply` (byte safe, `git mv` in two steps so case-only renames work). Then fix by hand what it cannot see:
   wildcards in `resource.txt`, names assembled in code (`GetLangFileName` prefixes, `os.path.join(folder, name)` in scripts), comments that name
   the bare file name, brace lists in `CLAUDE.md`. Grep the old stems afterwards.
5. **Client packed files** (listed in `resource.txt`) can move too: the client looks files up by relative path in `.res` archives and falls
   back to the disk. The packer is not in the repo and reads `resource.txt` by that name; keep manifest entries and paths in sync.
6. **Verify**: `check-resources.ps1`, build, smoke test + compare, client session (see `verify-change`). A loader that cannot find its file often
   logs nothing, so also look at the window or value that uses it in the client.
7. Commit with the list of moves. The content editors are ATools (`Source/ToolSource/ATools`, upstream copy: do not edit it for a move); ATools reads the old formats (`Masquerade.prj`, the model/terrain scripts,
   `resdata.script`, `propMover`, `Spec_Item`, `propSkill*`): this tree has `Project.toml`, `Model/*.csv`, `Window/Windows.csv` + `Controls.csv` instead,
   so ATools opens the output of `scripts/data/export-legacy.py` (it knows the current table names: a move or rename of a table it exports needs the script fixed too; `export-legacy-check.py` and `import-legacy-check.py` test it).

The define headers are in `Data/Resource/Define/` (on the include path of the 9 projects and read at run time through `Define/DefineList.csv` and
`WorldDialog/FLDefinesToString.cpp`): a rename there needs the `#include` lines too.
After a rename, re-read every script that acts on names (not only the loaders): `migrate-assets.ps1` and `check-resources.ps1` both know folder names.
