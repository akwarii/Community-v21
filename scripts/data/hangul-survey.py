"""Count the data lines of Data/Resource that still contain Hangul (comments after // are not counted).

usage: py -3 -I scripts/data/hangul-survey.py [path-prefix]
Output: per file, data lines with Hangul. Korean that is meant to stay (Text/Korean word lists, Window/Credits.txt, Languages.toml
font names, LANG_KOR rows) shows up too: judge each file.
"""
import os
import re
import subprocess
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
prefix = sys.argv[1] if len(sys.argv) > 1 else ''
hangul = re.compile('[가-힣]')
rows = []
for f in subprocess.check_output(['git', '-C', repo, 'ls-files', 'Data/Resource'], text=True, encoding='utf-8').split('\n'):
    if not f or not f.startswith('Data/Resource/' + prefix):
        continue
    if not f.lower().endswith(('.txt', '.script', '.csv', '.strings', '.lua', '.h', '.ini', '.prj')):
        continue
    b = open(os.path.join(repo, f), 'rb').read()
    try:
        s = b.decode('utf-8-sig')               # the catalog and new data are UTF-8, with or without a BOM
    except UnicodeDecodeError:
        s = b.decode('cp949', 'replace')        # old data
    n = sum(1 for line in s.split('\n') if hangul.search(line.split('//')[0]))
    if n:
        rows.append((n, f))
for n, f in sorted(rows, reverse=True):
    print('%6d  %s' % (n, f))
print(sum(n for n, _ in rows), 'data lines with Hangul in', len(rows), 'files')
