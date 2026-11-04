"""Move / rename files of Data/Resource and rewrite every reference to them.

usage: py -3 -I scripts/data/move-data.py <mapping file> [--apply]

The mapping file has one move per line: `<old path> <new path>`, both relative to Data/Resource (`#` comments).
A file of the text catalog is given with its Text/English/ path; its index.csv row is rewritten too.

 - Without --apply it prints the references it would change (dry run).
 - A reference is the whole old path, with / or \\ (or \\\\ inside a C string) as separator, not preceded by a path
   character: "Character/character.csv" in code is rewritten, "Text/English/Character/character.csv" is not.
   The match ignores case; the new path is written as given.
 - Searched: Source/GameSource (not the unbuilt Source/ToolSource), Data/Resource (manifests, Lua dofile, scripts),
   scripts/, the root *.ps1, CLAUDE.md, .claude/skills. Byte safe (latin-1 round trip): CP949 files keep their bytes.
 - Not seen: names built at run time (a folder joined with a name, a printf pattern), wildcards in resource.txt.
   Grep the stem of every moved file afterwards, then run check-resources.ps1, build, smoke.
"""
import collections
import os
import re
import subprocess
import sys

repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')
args = [a for a in sys.argv[1:] if not a.startswith('--')]
apply = '--apply' in sys.argv
if len(args) != 1:
    sys.exit(__doc__)

moves = []
for line in open(args[0], encoding='utf-8'):
    line = line.split('#', 1)[0].strip()
    if line:
        old, new = line.split()
        if not os.path.isfile(os.path.join(res, old)):
            sys.exit('not a file in Data/Resource: ' + old)
        moves.append((old, new))

catalog = 'Text/English/'
code_moves = [(o, n) for o, n in moves if not o.startswith(catalog)]
cat_moves = [(o[len(catalog):], n[len(catalog):]) for o, n in moves if o.startswith(catalog)]


def path_rx(path):
    parts = [re.escape(p) for p in path.split('/')]
    return r'(?:\\\\|\\|/)'.join(parts)


rx = None
if code_moves:
    alts = sorted(code_moves, key=lambda m: -len(m[0]))
    rx = re.compile(r'(?<![A-Za-z0-9_\-./\\])(' + '|'.join('(%s)' % path_rx(o) for o, _ in alts) + r')(?![A-Za-z0-9_])', re.I)


def replacement(m):
    text = m.group(0)
    for i, (o, n) in enumerate(sorted(code_moves, key=lambda m: -len(m[0])), 2):
        if m.group(i):
            sep = '\\\\' if '\\\\' in text else '\\' if '\\' in text else '/'
            return n.replace('/', sep)
    return text


files = subprocess.check_output(['git', '-C', repo, 'ls-files', 'Source/GameSource', 'Data/Resource', 'Data/Program', 'scripts', '*.ps1',
                                 'CLAUDE.md', '.claude/skills'], text=True, encoding='utf-8', errors='replace').split('\n')
ext = ('.cpp', '.h', '.hpp', '.c', '.inl', '.inc', '.txt', '.ini', '.lua', '.ps1', '.md', '.script', '.prj', '.py', '.toml', '.csv')
count = collections.Counter()
for f in files:
    if not f or not f.lower().endswith(ext) or f.startswith('Data/Resource/Text/') or f == 'scripts/data/move-data.py':
        continue
    if f.endswith('.csv') and not f.startswith('scripts/'):
        continue                                   # data tables do not name other files
    path = os.path.join(repo, f)
    if not os.path.isfile(path) or rx is None:
        continue
    s = open(path, encoding='latin-1').read()
    ns, n = rx.subn(replacement, s)
    if n:
        count[f] += n
        if apply:
            open(path, 'w', encoding='latin-1', newline='').write(ns)

# catalog index rows
for lang_index in [os.path.join(res, 'Text', d, 'index.csv') for d in os.listdir(os.path.join(res, 'Text'))]:
    if not cat_moves or not os.path.exists(lang_index):
        continue
    s = open(lang_index, encoding='utf-8').read()
    ns = s
    for o, n in cat_moves:
        ns = re.sub(r'(?m)^%s,' % re.escape(o), n + ',', ns, flags=re.I)
    if ns != s:
        count[os.path.relpath(lang_index, repo).replace('\\', '/')] += 1
        if apply:
            open(lang_index, 'w', encoding='utf-8', newline='').write(ns)

for f, n in sorted(count.items()):
    print('%4d  %s' % (n, f))
if apply:
    for o, n in moves:
        os.makedirs(os.path.dirname(os.path.join(res, n)) or res, exist_ok=True)
        tmp = n + '.moving'
        subprocess.run(['git', '-C', res, 'mv', o, tmp], check=True)       # two steps: case-only renames on NTFS
        subprocess.run(['git', '-C', res, 'mv', tmp, n], check=True)
    print('moved', len(moves), 'files')
else:
    print('dry run: add --apply')
