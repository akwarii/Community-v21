# Parity dumps

Every data migration (old format -> CSV/TOML) is proven by dumping what the old loader parsed and what the new one parses,
and comparing the two. A green build or a passing smoke test does not show that a value changed.

1. Before changing the loader, add the hook: `#include "<repo>/scripts/dev/parity/TDumpStruct.h"` in the loader's .cpp (after
   `#include "StdAfx.h"`: lines before the precompiled header are skipped), and one
   `TDumpStruct( "%s|%d|...", ... )` call per parsed record with every field the game uses (names, numbers, flags, lists).
2. Build and dump: `scripts\dev\parity\tdump_run.ps1 -Out Output\parity\before -Build`
   (servers + client into the world; each program writes `dump_struct_<exe>.txt`).
3. Convert the data, rewrite the loader, keep the same `TDumpStruct` calls (same format, same order of fields).
4. `scripts\dev\parity\tdump_run.ps1 -Out Output\parity\after -Build`
5. `py -3 -I scripts\dev\parity\compare_dumps.py Output\parity\before\dump_struct_Neuz.exe.txt Output\parity\after\dump_struct_Neuz.exe.txt`
   (and the same for each server). Must print `SAME`; lines only before/after are the changes to explain. A program killed while
   it still loads cuts its dump: a few lines of the last table may differ for that reason only.
6. Remove the include and the calls, build again.

Text catalog changes: `textdump_run.ps1 -Out ...` sets `FLYFF_TEXT_DUMP` (the loaded string map of World and Neuz); compare the same way.

Lua data scripts: `luacalls.py` reads the top-level calls of a Lua file (`calls(path)` -> `[(name, [args])]`, comments removed)
for a conversion script. Remember Lua semantics: a bare identifier is nil, a missing argument reads as 0 in the C++ bindings.

`Output\` is git-ignored: keep dumps and smoke baselines there (e.g. `scripts\dev\smoke-servers.ps1 -Out Output\smoke\<name>`),
not in `%TEMP%`, which gets cleaned.

Several sessions may share this checkout: ask before starting the servers or the client.
