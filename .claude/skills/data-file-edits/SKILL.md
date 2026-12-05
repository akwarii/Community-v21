---
name: data-file-edits
description: Byte-safe, encoding-aware ways to edit CP949/UTF-8/UTF-16 source and data files here (Python patterns, line endings, git quirks). Use before scripted edits of Data/Resource or C++ files with Korean bytes.
---

# Editing data and source files safely

- **Find the encoding first**: BOM `EF BB BF` = UTF-8, `FF FE` = UTF-16 LE (world `.rgn/.wld`), otherwise try a strict UTF-8 decode (all data tables, TOML and the text catalog are UTF-8), then CP949 (C++ sources, the old files left). `file` is not reliable here; test with a decode.
- **CP949 files**: read bytes, `decode('latin1')`, edit with regex, `encode('latin1')`, write bytes. Or decode `cp949` and encode back when the
  edit adds only ASCII. Never use the Edit tool or a text-mode write on them (it re-encodes and CRLF/LF changes sneak in).
- **UTF-8 tables** (data CSVs, TOML, the text catalog `Text/*/*.csv`: UTF-8 **without** BOM, LF; `convention-check.py` reports a BOM; the catalog is written with Python's csv module, `lineterminator='\n'`): read with `bytes.decode('utf-8')`, write `text.encode('utf-8')`. `open(..., encoding='utf-8-sig')` for WRITING adds a BOM: read with `utf-8-sig` if you must, but write back with the file's own BOM state (most word lists `Text/*/ChatFilter.txt`, `ForbiddenNames.txt` still have one: check the first bytes).
- **Line endings**: LF in the repository and the working tree (`.gitattributes`), CRLF only for `.sln/.bat/.cmd/.rc`. The scanner expands LF-only
  text to CRLF in memory, so write LF. Exceptions that must keep CRLF line ends with bare LFs inside strings (marked `-text`): `Text/{Chinese,Thailand,Taiwan}/ForbiddenNames.txt`. When editing an existing file keep what it has (split on `'\n'`, keep a trailing `\r` if present).
  `git diff --stat` after the edit must show only the lines you meant (a whole-file diff = line endings or encoding broke).
- **Scripts, not heredocs**: write the Python to a file (Write tool) and run `py -3 -I file.py`; `py -3 -I -` and heredocs hang or eat backslashes.
  Use `chr(92)` or raw bytes for backslashes in generated scripts. Print with `sys.stdout.reconfigure(encoding='utf-8')`.
- **Regex on the scanner formats that are left** (`NPC/NpcDialogScript.txt`, the define headers; `Event/DonationEvent.script` is empty): strings are `"..."` that cannot span lines; `//` comments end at `\r`; `/* */` is supported; ids like `II_...` resolve through
  `Data/Resource/Define/define*.h`. Count `{`/`}` with a scanner that skips strings and comments instead of naive counting. Tables are CSV/TOML: parse them with `csv` / `tomllib` (`//` and `#` lines are comments).
- **Removing entries** (items, quests): touch every place: table row, `Define/defineXXX.h`, `Model/Models.csv` model row (+ `ModelMotions.csv`), the text catalog rows (`Text/English/*.csv`; `ids-check.py` and `text-check.py`), `Item/ItemSets.toml`, `Item/NpcExchanges.toml` and the other
  tables that name it, `World/PaidWorldTickets.csv`, quests that reward it. `scripts/data/xref-check.py` lists the ids a table still names that no longer exist. Stop servers/client first (the `.h` files are locked), build and smoke test after.
- **Commits**: stage explicit paths (`git add -A <folder>`), check `git status --short` for stray files, then commit; a failed `git add` pathspec stages nothing.
