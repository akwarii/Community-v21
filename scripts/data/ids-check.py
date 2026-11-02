"""List IDS_* names that are referenced in the data / source but defined in no .strings file.

usage: py -3 -I scripts/data/ids-check.py [--world]
  --world  instead check the ids a world's .rgn/.wld/.dyo file refers to (Data/Resource/World/*)
Run with -I (isolated) and never pipe a heredoc into python on this machine (it hangs): use files.
"""
import collections
import csv
import glob
import os
import re
import subprocess
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')


def parse_strings(path):
    b = open(path, 'rb').read()
    if b[:2] == b'\xff\xfe':
        s = b.decode('utf-16')
    else:
        try:
            s = b.decode('utf-8-sig')
        except UnicodeDecodeError:
            s = b.decode('cp949', 'replace')
    d = {}
    for line in s.replace('\r', '').split('\n'):
        m = re.match(r'(IDS_\w+)\s*(.*)$', line)      # "ID<tab>text", "ID text" (no tab) or a bare ID (empty text)
        if m:
            d[m.group(1)] = m.group(2)
    return d


defined = {}
for f in glob.glob(res + '/**/*.strings', recursive=True):      # tables that are still *.strings (QuestDestination, MiniGame_Alphabet, ...)
    defined.update(parse_strings(f))
for f in glob.glob(res + '/Text/**/*.csv', recursive=True):                 # the text catalog
    if os.path.basename(f) == 'index.csv':
        continue
    with open(f, encoding='utf-8', newline='') as fh:
        for row in csv.reader(fh):
            if row and row[0].startswith('IDS'):
                defined[row[0]] = row[1] if len(row) > 1 else ''
print(len(defined), 'ids defined')

if '--world' in sys.argv:
    rx16 = re.compile(rb'I\x00D\x00S\x00_\x00(?:[A-Za-z0-9_]\x00)+')
    rx8 = re.compile(rb'IDS_[A-Za-z0-9_]+')
    for d in sorted(glob.glob(res + '/World/*')):
        if not os.path.isdir(d) or d.endswith('-bkp'):
            continue
        refs = set()
        for f in glob.glob(d + '/*.rgn') + glob.glob(d + '/*.wld') + glob.glob(d + '/*.dyo'):
            b = open(f, 'rb').read()
            refs |= {x.decode('utf-16-le') for x in rx16.findall(b)} | {x.decode() for x in rx8.findall(b)}
        miss = sorted(r for r in refs if r not in defined)
        if miss:
            print('%-24s refs %3d missing %3d  %s' % (os.path.basename(d), len(refs), len(miss), miss[:2]))
    sys.exit(0)

tok = re.compile(rb'\bIDS_[A-Z0-9_]+_\d+\b')      # game text ids end in a number (MFC ones such as IDS_APP_TITLE do not)
refs = collections.defaultdict(list)
files = subprocess.check_output(['git', '-C', repo, 'ls-files', 'Data/Resource', 'Source/GameSource'], text=True, encoding='utf-8').split('\n')
for f in files:
    if not f or f.startswith(('Data/Resource/Sheets/', 'Data/Resource/Text/')) or not f.lower().endswith(('.script', '.txt', '.csv', '.lua', '.h', '.cpp')):
        continue
    p = os.path.join(repo, f)
    if os.path.isfile(p) and os.path.getsize(p) < 30_000_000:
        for i, line in enumerate(open(p, 'rb').read().split(b'\n')):
            for m in tok.finditer(line):
                refs[m.group(0).decode()].append((f, i + 1))
missing = {k: v for k, v in refs.items() if k not in defined}
print(len(refs), 'referenced,', len(missing), 'referenced but not defined')
by_file = collections.Counter(f for v in missing.values() for f, _ in v)
for f, n in by_file.most_common(15):
    print('%5d %s' % (n, f))
for k, v in sorted(missing.items())[:30]:
    print(k, v[:2])
