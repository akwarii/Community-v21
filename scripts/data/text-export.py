"""Export the string tables listed in PreLoadText.txt to the CSV text catalog Data/Resource/Text/<language>/.

usage: py -3 -I scripts/data/text-export.py [--language English] [--check]

Each `.strings` table becomes `<language>/<same relative path>.csv` with the header `key,text` (UTF-8, LF, standard CSV
quoting). `<language>/index.csv` (`file,scope`) replaces PreLoadText.txt: scope is COMMON, CLIENT or SERVER as before and the
rows keep the load order (the first definition of a key wins, like CScript::LoadString).

The rules of the old loader are reproduced exactly: a line is `ID<whitespace>text`, the text is the rest of the line without
leading and trailing white space, `//` lines and blank lines are skipped, the text keeps its literal `\\n` sequences.
Encoding: UTF-16 (BOM FFFE), UTF-8 with BOM, otherwise Windows-1252 (the code page the scanner uses for plain files).
--check prints statistics and duplicates without writing anything.
"""
import csv
import io
import os
import re
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')
language = 'English'
if '--language' in sys.argv:
    language = sys.argv[sys.argv.index('--language') + 1]
check = '--check' in sys.argv
out_root = os.path.join(res, 'Text', language)


def read_text(path):
    b = open(path, 'rb').read()
    if b[:2] == b'\xff\xfe':
        return b.decode('utf-16')
    if b[:3] == b'\xef\xbb\xbf':
        return b[3:].decode('utf-8')
    return b.decode('cp1252', 'replace')


def parse_table(path):
    rows = []
    for line in read_text(path).replace('\r', '').split('\n'):
        s = line.strip(' 	')      # the scanner only trims spaces and tabs (a trailing no-break space stays)
        if not s or s.startswith('//'):
            continue
        m = re.match(r'^(IDS\w*)(?:[ \t]+(.*))?$', s)
        if not m:
            print('  skipped line (no IDS id):', path, repr(line[:60]))
            continue
        rows.append((m.group(1), (m.group(2) or '').strip(' 	')))
    return rows


# the load list
index = []
for line in open(os.path.join(res, 'PreLoadText.txt'), 'rb').read().decode('utf-8-sig').replace('\r', '').split('\n'):
    m = re.match(r'^\s*(COMMON|CLIENT|SERVER)\s+"([^"]+)"', line)
    if m:
        index.append((m.group(1), m.group(2).replace('\\', '/')))
print(len(index), 'tables in PreLoadText.txt')

seen = {}
total = 0
dups = 0
for scope, rel in index:
    p = os.path.join(res, rel.replace('/', os.sep))
    if not os.path.isfile(p):
        print('  MISSING table', rel)
        continue
    rows = parse_table(p)
    total += len(rows)
    for k, _ in rows:
        if k in seen:
            dups += 1
            if dups <= 10:
                print('  duplicate key', k, 'in', rel, 'first in', seen[k])
        else:
            seen[k] = rel
    if not check:
        target = os.path.join(out_root, os.path.splitext(rel)[0].replace('/', os.sep) + '.csv')
        os.makedirs(os.path.dirname(target), exist_ok=True)
        buf = io.StringIO()
        w = csv.writer(buf, lineterminator='\n')
        w.writerow(['key', 'text'])
        for k, t in rows:
            w.writerow([k, t])
        open(target, 'wb').write(buf.getvalue().encode('utf-8'))
print(total, 'rows,', len(seen), 'distinct keys,', dups, 'duplicates')
if not check:
    buf = io.StringIO()
    w = csv.writer(buf, lineterminator='\n')
    w.writerow(['file', 'scope'])
    for scope, rel in index:
        w.writerow([os.path.splitext(rel)[0] + '.csv', scope])
    open(os.path.join(out_root, 'index.csv'), 'wb').write(buf.getvalue().encode('utf-8'))
    print('written to', out_root)
