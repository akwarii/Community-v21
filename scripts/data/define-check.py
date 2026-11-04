"""Check the define headers of Data/Resource: a symbol is defined once, and two symbols of one id family never share a number.

usage: py -3 -I scripts/data/define-check.py

The loaders resolve the symbols of these headers at run time (PreLoadDefine.txt), and many tables are stored by number
(TID_ texts in CProject::m_colorText, quests, sounds), so a second definition or a shared number silently replaces data.
Checked:
  - a macro defined more than once (any header; same or different value)
  - two names of the same family (TID_, QUEST_, SND_, WI_, II_, MI_, SI_, CI_, MOT_, JOB_) with the same number
Aliases that are meant (a LAST_/MAX_ marker, a documented second name) go in ALIASES below.
Exit code 1 on a problem. Run with -I.
"""
import collections
import glob
import os
import re
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')

FAMILIES = ('TID', 'QUEST', 'SND', 'WI', 'II', 'MI', 'SI', 'CI', 'MOT', 'JOB')
# name -> reason: a second name for a number on purpose
ALIASES = {
    # guild and party quests (Quest/prop{Guild,Party}Quest.toml) have their own id space, starting at 1 like the normal quests
    'QUEST_WARMON_LV1': 'guild quest id', 'QUEST_BOSS_LV1': 'party quest id', 'QUEST_BOSS_LV2': 'party quest id',
    'QUEST_BOSS_LV3': 'party quest id',
    # end markers of a world id range
    'WI_INSTANCE_LAST_ID': 'range end', 'WI_DUNGEON_SECRET_L': 'range end', 'WI_WORLD_GUILDWAR1TO1_L': 'range end',
}

headers = sorted(set(glob.glob(os.path.join(res, 'define*.h')) + glob.glob(os.path.join(res, 'Define', '*.h'))
                     + [os.path.join(res, n) for n in ('lang.h', 'ContinentDef.h', 'WndStyle.h', 'ResData.h')]))
DEFINE = re.compile(r'^\s*#define\s+(\w+)\s+(.+?)\s*(?://.*)?$')

defs = collections.defaultdict(list)          # name -> [(file, line, value)]
for path in headers:
    if not os.path.exists(path):
        continue
    name = os.path.relpath(path, res).replace('\\', '/')
    for n, line in enumerate(open(path, encoding='latin-1'), 1):
        m = DEFINE.match(line)
        if m:
            defs[m.group(1)].append((name, n, m.group(2).strip()))


def number(value, seen=()):
    """The integer value of a define (decimal, hex, a parenthesised number or another define), else None."""
    v = value.strip().strip('()').strip()
    if re.fullmatch(r'-?\d+', v):
        return int(v)
    if re.fullmatch(r'0[xX][0-9a-fA-F]+', v):
        return int(v, 16)
    if v in defs and v not in seen:
        return number(defs[v][-1][2], seen + (v,))
    return None


problems = []
for sym, places in sorted(defs.items()):
    if len(places) > 1:
        values = {p[2] for p in places}
        kind = 'with different values' if len(values) > 1 else 'twice with the same value'
        where = ', '.join(f'{f}:{n} = {v}' for f, n, v in places)
        problems.append(f'{sym} is defined {kind}: {where}')

by_number = collections.defaultdict(list)     # (family, number) -> [names]
for sym, places in defs.items():
    family = sym.split('_', 1)[0]
    if family not in FAMILIES or sym in ALIASES:
        continue
    value = places[-1][2]
    if re.fullmatch(r'[A-Za-z_]\w*', value.strip('() ')):  # an alias of another name is a second name on purpose
        continue
    num = number(value)
    if num is not None:
        by_number[(family, num)].append(sym)
for (family, num), names in sorted(by_number.items()):
    if len(names) > 1:
        problems.append(f'{family}_ number {num} is shared by ' + ', '.join(sorted(names)))

for p in problems:
    print(p)
print(f'{len(problems)} problems in {len(headers)} headers')
sys.exit(1 if problems else 0)
