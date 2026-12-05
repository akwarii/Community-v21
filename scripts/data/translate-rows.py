"""Row based translation of data lines: extract the lines with Hangul, let agents translate them, validate, write back.

usage:
  py -3 -I scripts/data/translate-rows.py extract <work-dir> <chunks> <file> [<file> ...]
  py -3 -I scripts/data/translate-rows.py apply   <work-dir> [--apply]

 extract  files are paths relative to Data/Resource (line based tables or catalog tables Text/<language>/*.csv: for those the row is
          the text cell and the key column is passed along as `key`). Writes <work-dir>/rows.json and chunk_N.json
          ({id, file, line, text}: one whole data line each). Give every agent one chunk_N.json and ask for
          <work-dir>/out_N*.json = {"<id>": "<the same whole line with only the Korean translated>"}.
 apply    validates every answer, then (with --apply) replaces the lines. Files keep their encoding (UTF-8 BOM or
          CP949), line endings and every other line. Checks per line: no Hangul left, the same number of tabs,
          double quotes, literal \\n, %s and %d, and an unchanged leading IDS_ id.

Line level translation keeps ids, tabs and quoting intact. For tables where texts are looked up by value (the key lines of
Text/<language>/dialog.csv, see the translate-data skill) use a dedicated script instead.
"""
import csv
import glob
import io
import json
import os
import re
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')
hangul = re.compile('[가-힣]')


def read(path):
    b = open(path, 'rb').read()
    bom = b.startswith(b'\xef\xbb\xbf')
    return (b.decode('utf-8') if bom else b.decode('cp949')), ('utf-8' if bom else 'cp949')


if len(sys.argv) < 3 or sys.argv[1] not in ('extract', 'apply'):
    sys.exit(__doc__)
work = sys.argv[2]
os.makedirs(work, exist_ok=True)

if sys.argv[1] == 'extract':
    chunks = int(sys.argv[3])
    rows = []
    for f in sys.argv[4:]:
        path = os.path.join(res, f.replace('/', os.sep))
        if f.lower().endswith('.csv'):
            # catalog table: the row is the text cell, the key stays untouched
            with open(path, encoding='utf-8', newline='') as fh:
                for i, row in enumerate(csv.reader(fh)):
                    if len(row) >= 2 and hangul.search(row[1]):
                        rows.append({'id': len(rows), 'file': f, 'line': i, 'key': row[0], 'text': row[1]})
            continue
        s, _ = read(path)
        for i, line in enumerate(s.split('\n')):
            line = line.rstrip('\r')
            if hangul.search(line):
                rows.append({'id': len(rows), 'file': f, 'line': i, 'text': line})
    json.dump(rows, open(os.path.join(work, 'rows.json'), 'w', encoding='utf-8'), ensure_ascii=False)
    per = (len(rows) + chunks - 1) // chunks
    for c in range(chunks):
        json.dump(rows[c * per:(c + 1) * per], open(os.path.join(work, 'chunk_%d.json' % c), 'w', encoding='utf-8'), ensure_ascii=False, indent=0)
    print(len(rows), 'rows,', chunks, 'chunks of', per)
    sys.exit(0)

rows = json.load(open(os.path.join(work, 'rows.json'), encoding='utf-8'))
answers = {}
for f in sorted(glob.glob(os.path.join(work, 'out_*.json'))):
    for k, v in json.load(open(f, encoding='utf-8')).items():
        answers[int(k)] = v
print('rows', len(rows), 'answers', len(answers))
problems = []
by_file = {}
smart = {'’': "'", '‘': "'", '“': '"', '”': '"', '…': '...', '—': '-', '–': '-', '♪': '~'}
for r in rows:
    t = answers.get(r['id'])
    if t is None:
        problems.append((r['id'], 'missing'))
        continue
    for a, b in smart.items():
        t = t.replace(a, b)
    src = r['text']
    if hangul.search(t):
        problems.append((r['id'], 'Hangul left: ' + t))
    for tok in ('\t', '"', '\\n', '%s', '%d'):
        if src.count(tok) != t.count(tok):
            problems.append((r['id'], 'count of %r differs: %s | %s' % (tok, src[:60], t[:60])))
            break
    m = re.match(r'^(IDS_\w+)\t', src)
    if m and not t.startswith(m.group(0)):
        problems.append((r['id'], 'id prefix changed'))
    by_file.setdefault(r['file'], []).append((r['line'], t))
for p in problems[:40]:
    print('PROBLEM', p)
print(len(problems), 'problems')
if '--apply' in sys.argv and not problems:
    for f, lst in by_file.items():
        p = os.path.join(res, f.replace('/', os.sep))
        if f.lower().endswith('.csv'):
            with open(p, encoding='utf-8', newline='') as fh:
                table = list(csv.reader(fh))
            for ln, t in lst:
                table[ln][1] = t
            buf = io.StringIO()
            csv.writer(buf, lineterminator='\n').writerows(table)
            open(p, 'wb').write(buf.getvalue().encode('utf-8'))
            print('wrote', f, len(lst))
            continue
        s, enc = read(p)
        lines = s.split('\n')
        for ln, t in lst:
            lines[ln] = t + ('\r' if lines[ln].endswith('\r') else '')
        open(p, 'wb').write(('\n'.join(lines)).encode(enc))
        print('wrote', f, len(lst))
