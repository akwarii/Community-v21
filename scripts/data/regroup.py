"""Move resource files of Data/Resource into a sub folder and rewrite every reference to them.

usage: py -3 -I scripts/data/regroup.py <Folder> <file> [<file> ...] [--apply]

 - Without --apply it only lists the files that would change (dry run).
 - A reference is a whole file name in Source/, Data/Resource, Data/Setup, Data/Program, *.ps1, *.md that is not already
   preceded by a path character. It becomes '<Folder>/<name>' (case-insensitive match, canonical case of the file).
 - Byte safe (latin1 round trip): CP949 sources and data are not damaged. Line endings are untouched.
 - Afterwards: run check-resources.ps1, build, smoke test, and look for references this script cannot see
   (names built at run time: grep the stem of the file name without extension; wildcards in resource.txt such as
   "propQuest*.script" must be edited by hand).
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
if len(args) < 2:
    sys.exit(__doc__)
folder, names = args[0], args[1:]
for n in names:
    if not os.path.isfile(os.path.join(res, n)):
        sys.exit('not a file in Data/Resource: ' + n)

names_rx = '|'.join(re.escape(n) for n in sorted(names, key=lambda s: -len(s)))
rx = re.compile(r'(?<![A-Za-z0-9_\-./\\])(' + names_rx + r')(?![A-Za-z0-9_])', re.I)
canon = {n.lower(): n for n in names}

files = subprocess.check_output(['git', '-C', repo, 'ls-files', 'Source', 'Data/Resource', 'Data/Setup', 'Data/Program', '*.ps1', '*.md'],
                                text=True, encoding='utf-8', errors='replace').split('\n')
ext = ('.cpp', '.h', '.hpp', '.c', '.inl', '.inc', '.txt', '.ini', '.lua', '.csv', '.ps1', '.md', '.script', '.strings', '.prj', '.vcproj', '.vcxproj', '.filters', '.rc', '.json')
count = collections.Counter()
seen = set()
for f in files:
    if not f or f in seen or not f.lower().endswith(ext) or f.startswith('Data/Resource/Sheets/') or f.startswith('Data/Resource/Text/') or f.startswith('Source/ThirdParty'):
        continue
    seen.add(f)
    p = os.path.join(repo, f)
    if not os.path.isfile(p) or os.path.getsize(p) > 20_000_000:
        continue
    b = open(p, 'rb').read().decode('latin1')

    def rep(m):
        n = canon[m.group(1).lower()]
        count[n] += 1
        return folder + '/' + n

    nb = rx.sub(rep, b)
    if nb != b:
        print(f)
        if apply:
            tmp = p + '.tmp'
            open(tmp, 'wb').write(nb.encode('latin1'))
            os.replace(tmp, p)
print(dict(count))
if apply:
    os.makedirs(os.path.join(res, folder), exist_ok=True)
    for n in names:
        subprocess.check_call(['git', '-C', repo, 'mv', 'Data/Resource/' + n, 'Data/Resource/%s/%s' % (folder, n)])
    print('moved', len(names), 'files to Data/Resource/' + folder)
else:
    print('dry run: add --apply')
