"""Check the conventions of the data tables (CLAUDE.md, "Tables are typed CSV files"):

 - the header names are snake_case (lower case, digits, underscores);
 - a column named like a probability (`prob`, `chance`) ends in its scale: _prob_100, _prob_1k, _prob_10k, _prob_1m, _prob_1b, _prob_3b
   (or is that scale alone, e.g. `prob_10k`);
 - no cell is `=` (an empty cell means not set);
 - no file starts with a UTF-8 BOM;
 - no comment line ends in a run of commas (a spreadsheet leftover).

usage: py -3 -I scripts/data/convention-check.py      (exit 1 when something is reported)
The text catalog (Text/) is checked by text-check.py. The big tables named in LEGACY_HEADERS keep the struct member names
of their loaders until they are renamed.
"""
import csv
import glob
import io
import os
import re
import sys

repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')

LEGACY_HEADERS = {'Item/Spec_Item.csv', 'Mover/propMover.csv', 'Skill/propSkill.csv', 'Skill/propSkillAdd.csv', 'Skill/propTroupeSkill.csv'}
SNAKE = re.compile(r'^[a-z0-9]+(_[a-z0-9]+)*$')
SCALE = re.compile(r'(^|_)prob_(100|1k|10k|1m|1b|3b)$')
PROBLIKE = re.compile(r'(^|_)(prob|probability|chance)(_|$)')
NOT_A_PROBABILITY = {'Mover/MonsterSkills.csv:ignore_prob'}     # 0/1 flags named after a probability

problems = 0


def report(path, where, message):
    global problems
    problems += 1
    print('%s %s: %s' % (path, where, message))


for path in sorted(glob.glob(os.path.join(res, '**', '*.csv'), recursive=True)):
    rel = os.path.relpath(path, res).replace('\\', '/')
    if rel.startswith('Text/') or rel.startswith('Assets/'):
        continue
    raw = open(path, 'rb').read()
    if raw.startswith(b'\xef\xbb\xbf'):
        report(rel, 'line 1', 'UTF-8 BOM')
        raw = raw[3:]
    text = raw.decode('utf-8', errors='replace')
    data_lines = []
    for n, line in enumerate(text.split('\n'), 1):
        s = line.strip()
        if s.startswith('//') or s.startswith('#'):
            if re.search(r',,\s*$', s):
                report(rel, 'line %d' % n, 'comment line ends in a comma run')
            continue
        if s:
            data_lines.append((n, line.rstrip('\r')))
    if not data_lines:
        continue
    rows = list(csv.reader(io.StringIO('\n'.join(l for _, l in data_lines))))
    header = rows[0]
    if rel not in LEGACY_HEADERS:
        for name in header:
            if not SNAKE.match(name):
                report(rel, 'header', 'column %r is not snake_case' % name)
            elif PROBLIKE.search(name) and not SCALE.search(name) and rel + ':' + name not in NOT_A_PROBABILITY:
                report(rel, 'header', 'probability column %r does not name its scale (_prob_10k ...)' % name)
    for (n, _), row in zip(data_lines[1:], rows[1:]):
        for c, cell in enumerate(row):
            if cell.strip() == '=':
                report(rel, 'line %d column %s' % (n, header[c] if c < len(header) else c), "'=' cell (leave it empty)")

print('%d problem(s)' % problems)
sys.exit(1 if problems else 0)
