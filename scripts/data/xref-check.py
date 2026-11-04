"""Cross-table reference check: every id a data file names must exist where the game looks it up.

usage: py -3 -I scripts/data/xref-check.py [--unused] [--all]
  --unused  also list ids that are defined but that no data file or source file names (information only)
  --all     ignore the baseline of known gaps (scripts/data/xref-known.txt)

Checked (all CSV/TOML/Lua under Data/Resource except the text catalog itself):
  II_    item ids       -> rows of ItemData/Spec_Item.csv
  MI_    mover ids      -> rows of Mover/propMover.csv
  QUEST_ quest ids      -> rows of Quest/quest.csv, or a define of Define/defineQuest.h (quest folders, removed quests in old saves)
  IDS_   text ids       -> keys of the text catalog (Text/English)
  TID_   client texts   -> keys of the text catalog
  WI_    world ids      -> defines of Define/defineWorld.h
  JOB_   job ids        -> defines of Define/defineJob.h
  NPC keys in the npc / character columns -> keys of NPC/Npcs.csv (the game compares them without case,
                         but a different case is reported: it breaks greps and the tools)
Exit code 1 when a reference does not resolve. Run with -I; write files, never pipe a heredoc into python here.
"""
import csv
import glob
import io
import os
import re
import sys
import tomllib

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')
show_unused = '--unused' in sys.argv

TOKEN = re.compile(r'\b(II|MI|QUEST|IDS|TID|WI|JOB)_[A-Za-z0-9_]+\b')
NPC_COLUMNS = {'npc', 'character', 'end_character', 'dialog_char'}


def rel(path):
    return os.path.relpath(path, res).replace('\\', '/')


def read_rows(path):
    """CSV rows as dicts (comment lines // and # skipped), with the line number of each row."""
    text = open(path, encoding='utf-8-sig').read()
    lines = [(n, l) for n, l in enumerate(text.split('\n'), 1) if l.strip() and not l.lstrip().startswith(('//', '#'))]
    if not lines:
        return [], []
    reader = csv.reader(io.StringIO('\n'.join(l for _, l in lines)))
    rows = list(reader)
    header = [h.strip() for h in rows[0]]
    return header, [(lines[i][0], r) for i, r in enumerate(rows[1:], 1)]


def defines(header):
    names = set()
    for line in open(os.path.join(res, header), encoding='latin-1'):
        m = re.match(r'\s*#define\s+(\w+)', line)
        if m:
            names.add(m.group(1))
    return names


def column(path, name):
    header, rows = read_rows(os.path.join(res, path))
    i = header.index(name)
    return {r[i].strip() for _, r in rows if len(r) > i and r[i].strip()}


# --- what exists ---------------------------------------------------------------------------------------------
items = column('ItemData/Spec_Item.csv', 'id')
movers = column('Mover/propMover.csv', 'id')
quests = column('Quest/quest.csv', 'quest') | defines('Define/defineQuest.h')
worlds = defines('Define/defineWorld.h')
jobs = defines('Define/defineJob.h')
npcs = column('NPC/Npcs.csv', 'key')
npcs_lower = {n.lower(): n for n in npcs}
texts = set()
for f in glob.glob(os.path.join(res, 'Text', 'English', '**', '*.csv'), recursive=True):
    with open(f, encoding='utf-8-sig') as fh:
        for row in csv.reader(fh):
            if row and row[0] not in ('key', 'file'):
                texts.add(row[0].strip())
known = {'II': items, 'MI': movers, 'QUEST': quests, 'IDS': texts, 'TID': texts, 'WI': worlds, 'JOB': jobs}
where = {'II': 'ItemData/Spec_Item.csv', 'MI': 'Mover/propMover.csv', 'QUEST': 'Quest/quest.csv / defineQuest.h',
         'IDS': 'the text catalog', 'TID': 'the text catalog', 'WI': 'defineWorld.h', 'JOB': 'defineJob.h'}
# column values that look like an id but are not one (prefix words of other kinds of value)
not_ids = {'JOB_MAX'}

# known gaps that are not fixed yet (one id per line, # comments): reported only with --all
baseline = set()
baseline_file = os.path.join(os.path.dirname(__file__), 'xref-known.txt')
if os.path.exists(baseline_file) and '--all' not in sys.argv:
    for line in open(baseline_file, encoding='utf-8'):
        line = line.split('#', 1)[0].strip()
        if line:
            baseline.add(line)

problems = []
used = {k: set() for k in known}


def check_token(src, tok):
    kind = tok.split('_', 1)[0]
    used[kind].add(tok)
    if tok in not_ids or tok in known[kind]:
        return
    if kind == 'QUEST' and tok in texts:      # QUEST_DESTINATION_ID_* / QUEST_PATROL_* are text keys
        return
    if tok in baseline:
        return
    problems.append(f'{src}: {tok} is not in {where[kind]}')


def check_npc(src, value):
    if value in ('', '=', '-', '*') or value in npcs:
        return
    if value.lower() in npcs_lower:
        problems.append(f'{src}: NPC key {value} differs in case from {npcs_lower[value.lower()]} (NPC/Npcs.csv)')
    else:
        problems.append(f'{src}: NPC key {value} is not in NPC/Npcs.csv')


# --- what is referenced ----------------------------------------------------------------------------------------
data_files = [f for f in glob.glob(os.path.join(res, '**', '*.*'), recursive=True)
              if f.lower().endswith(('.csv', '.toml', '.lua'))
              and not rel(f).startswith(('Text/', 'Model/', 'World/', 'Theme/', 'SFX/'))]
for f in sorted(data_files):
    name = rel(f)
    if f.endswith('.csv'):
        header, rows = read_rows(f)
        for line, row in rows:
            for col, cell in zip(header, row):
                cell = cell.strip()
                if col == 'note':      # free text (history of the row), not a reference
                    continue
                if col in NPC_COLUMNS and not TOKEN.fullmatch(cell):
                    if not re.fullmatch(r'-?\d+', cell):
                        check_npc(f'{name}:{line} {col}', cell)
                    continue
                for m in TOKEN.finditer(cell):
                    check_token(f'{name}:{line} {col}', m.group(0))
    elif f.endswith('.toml'):
        def walk(node, path):
            if isinstance(node, dict):
                for k, v in node.items():
                    walk(v, f'{path}.{k}' if path else k)
            elif isinstance(node, list):
                for i, v in enumerate(node):
                    walk(v, f'{path}[{i}]')
            elif isinstance(node, str):
                key = path.rsplit('.', 1)[-1].split('[')[0]
                if key == 'npc' and not TOKEN.fullmatch(node):      # EventArena `character` = a player name
                    check_npc(f'{name} {path}', node)
                    return
                for m in TOKEN.finditer(node):
                    check_token(f'{name} {path}', m.group(0))
        with open(f, 'rb') as fh:
            walk(tomllib.load(fh), '')
    else:  # Lua: only quoted strings are ids (identifiers are Lua variables)
        for n, line in enumerate(open(f, encoding='utf-8-sig', errors='replace'), 1):
            code = line.split('--', 1)[0]
            for s in re.findall(r'"([^"]*)"', code):
                for m in TOKEN.finditer(s):
                    if m.group(0) == s:
                        check_token(f'{name}:{n}', s)

for p in problems:
    print(p)
print(f'{len(problems)} unresolved references in {len(data_files)} files')

if show_unused:
    src = ''
    for f in glob.glob(os.path.join(repo, 'Source', 'GameSource', '**', '*.*'), recursive=True):
        if f.endswith(('.cpp', '.h')):
            src += open(f, encoding='latin-1').read()
    src_ids = set(TOKEN.findall(src) and (m.group(0) for m in TOKEN.finditer(src)))
    for kind in ('II', 'MI', 'QUEST'):
        unused = sorted(known[kind] - used[kind] - src_ids)
        print(f'info: {len(unused)} {kind}_ ids are named by no data file and no source file')

sys.exit(1 if problems else 0)
