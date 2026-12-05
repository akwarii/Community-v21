---
name: translate-data
description: Translate leftover Korean game data (strings, titles, dialogs, notices) to English with agents, validate the answers and write them back safely. Use when text shows as mojibake or when `hangul-survey.py` lists user-visible Korean.
---

# Translate data

1. **Survey**: `py -3 -I scripts/data/hangul-survey.py [path-prefix]` lists the tracked data lines of `Data/Resource` with Hangul per file. Decide per file:
   user visible (translate), identifier/label that code looks up by value (translate with care, see below), real Korean content that stays
   (`Text/Korean/{ChatFilter,ForbiddenNames}.txt`, `Window/Credits.txt`, `Text/Languages.toml` font names, `LANG_KOR` rows, staff names), dead data (delete instead).
2. **Text catalog tables (`Text/<language>/*.csv`, UTF-8 without BOM) and other line based files** (the script reads a `.csv` as a catalog table, key in column 1 and text in column 2; any other file must be CP949 or UTF-8 with BOM, so a UTF-8 file without BOM such as `Window/Info/*.txt` or a data table is edited directly):
   - `py -3 -I scripts/data/translate-rows.py extract <work-dir> <chunks> <file...>` (files relative to `Data/Resource`)
   - give each agent one `chunk_N.json` (about 200 rows; model `sonnet`) with the instructions: return the SAME whole line with only the Korean
     translated, keep ids/tabs/quotes/`\n`/`%s`/`%d`; write `{"<id>": "<line>"}` to `<work-dir>/out_N.json`; verify with a script file run as `py -3 -I`.
     Give context (game: Flyff, currency Penya, official names) and the file names of each row.
   - `py -3 -I scripts/data/translate-rows.py apply <work-dir>` validates (no Hangul, same tab/quote/`\n`/`%s`/`%d` counts, same `IDS_` id), then
     again with `--apply` to write; files keep encoding and line endings.
3. **Reuse official English first**: `C:\Users\gaelh\Downloads\Resource` (English release) and the older tables in `Data/Resource` often
   contain the official wording; use it as a reference column for the agents (it can be shifted by a line, truncated or a placeholder such as "test 12").
4. **Lookup-by-value tables need extra checks**:
   - `Text/English/dialog.csv` (NPC dialogs, read by `WorldDialog.dll`): key `DLG_<n>` = the number given to `Say(n)` (the old line number, never renumber), the 46 key lines (`g_nKeys` in `Source/GameSource/WorldDialog/NpcScript.cpp`)
     must stay unique, `[button]` tags in dialog lines must equal the key labels, text must fit Windows-1252 (no `♪`, curly quotes). `text-check.py` checks keys, key lines and the code page.
     Another language is `Text/<Language>/dialog.csv` with only the changed `DLG_<n>` rows (the DLL falls back to English).
   - `textClient.csv` rows are `TID_x,text[,color]` (the optional `color` is `0xaarrggbb` in lower case; empty = white); the TID_ must exist in `Define/defineText.h`.
   - World region tables `Text/English/World/<world>.csv`: ids must match what the world's `.rgn/.wld` reference (`ids-check.py --world`); one table may need two id sets.
   - A second language is a folder `Text/<Language>/` with the same `key,text` tables; keys it lacks fall back to English; `text-check.py` compares the format specifiers.
   - Model/terrain group labels are dropped by the loaders and safe to translate; character/NPC names are looked up by id.
5. **Verify**: `text-check.py`, `ids-check.py`, then `verify-change` (smoke + client). Check the text in the client where it is shown; a raw `IDS_...` on screen means a missing/undefined id.
6. Encoding: keep each file's encoding (catalog and data tables: UTF-8 without BOM; `translate-rows.py` writes `.csv` as UTF-8 LF and keeps the BOM state of other files); replace characters the code page cannot display (`♪` -> `~`, smart quotes -> ASCII).
