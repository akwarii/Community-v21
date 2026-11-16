"""Validate the text catalog Data/Resource/Text/<language>/.

usage: py -3 -I scripts/data/text-check.py [language ...]       (default: every language folder)

Checks per language: the index lists only existing tables, every table has the header `key,text` (`key,text,color` for textClient.csv: its TID_ keys exist in defineText.h; an empty colour is white), no duplicate key (within a
language, across tables), no control characters, no leading/trailing white space (a no-break space counts), no tab. For a
language other than English it also compares with English: missing keys, keys that English does not have, and different
format specifiers (%s %d %u %x %f %c, %%) or `\\n` counts. Exit code 1 when something is wrong.
Run `scripts/data/ids-check.py` as well: it checks that every id a table or script refers to is defined.
"""
import csv
import os
import re
import sys

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
root = os.path.join(repo, 'Data', 'Resource', 'Text')
spec = re.compile(r'%%|%[-+ #0]*\d*(?:\.\d+)?[sdiuxXfcp]')
problems = 0
tids = set(re.findall(r'#define\s+(TID_\w+)\s', open(os.path.join(repo, 'Data', 'Resource', 'Define', 'defineText.h'), encoding='latin1').read()))


def report(lang, where, msg):
    global problems
    problems += 1
    if problems <= 60:
        print('%s: %s: %s' % (lang, where, msg))


def load(lang):
    base = os.path.join(root, lang)
    texts = {}
    index = os.path.join(base, 'index.csv')
    if not os.path.isfile(index):
        report(lang, 'index.csv', 'missing')
        return texts
    with open(index, encoding='utf-8', newline='') as fh:
        rows = list(csv.DictReader(fh))
    for r in rows:
        path = os.path.join(base, r['file'].replace('/', os.sep))
        if r['scope'] not in ('COMMON', 'CLIENT', 'SERVER'):
            report(lang, r['file'], 'bad scope %r' % r['scope'])
        if not os.path.isfile(path):
            report(lang, r['file'], 'listed in index.csv but missing')
            continue
        with open(path, encoding='utf-8', newline='') as fh:
            reader = csv.reader(fh)
            header = next(reader, None)
            if header not in (['key', 'text'], ['key', 'text', 'color']):
                report(lang, r['file'], 'header is %r, expected [key, text] or [key, text, color]' % header)
                continue
            for n, row in enumerate(reader, 2):
                if len(row) != len(header):
                    report(lang, '%s:%d' % (r['file'], n), 'expected %d columns, got %d' % (len(header), len(row)))
                    continue
                key, text = row[0], row[1]
                if key.startswith('TID_'):
                    if len(row) > 2 and row[2] != '' and not re.fullmatch(r'0x[0-9a-f]{8}', row[2]):
                        report(lang, '%s:%d' % (r['file'], n), 'TID row %s: the colour must be empty (white) or 0xaarrggbb in lower case' % key)
                    if key not in tids:
                        report(lang, '%s:%d' % (r['file'], n), '%s is not defined in defineText.h' % key)
                elif len(row) > 2 and row[2]:
                    report(lang, '%s:%d' % (r['file'], n), 'colour on a non TID key %s' % key)
                if key in texts:
                    report(lang, '%s:%d' % (r['file'], n), 'duplicate key %s (first in %s)' % (key, texts[key][0]))
                    continue
                if re.search(r'[\x00-\x08\x0b-\x1f\x7f]', text) or '\t' in text:
                    report(lang, '%s:%d' % (r['file'], n), 'control character or tab in %s' % key)
                if text != text.strip(' \t 　'):
                    report(lang, '%s:%d' % (r['file'], n), 'leading/trailing white space in %s: %r' % (key, text[:40] + '...' + text[-6:]))
                texts[key] = (r['file'], text)
    return texts


# a language folder without index.csv holds only the word lists (ChatFilter/ForbiddenNames), no catalog
languages = sys.argv[1:] or sorted(d for d in os.listdir(root) if os.path.isfile(os.path.join(root, d, 'index.csv')))
data = {lang: load(lang) for lang in languages}
for lang in languages:
    print('%s: %d texts' % (lang, len(data[lang])))
if 'English' in data:
    en = data['English']
    for lang in languages:
        if lang == 'English':
            continue
        t = data[lang]
        miss = [k for k in en if k not in t]
        extra = [k for k in t if k not in en]
        print('%s: %d keys missing (fallback to English), %d keys English does not have' % (lang, len(miss), len(extra)))
        for k in extra[:5]:
            report(lang, k, 'not in English')
        for k, (f, text) in t.items():
            if k in en:
                a, b = spec.findall(en[k][1]), spec.findall(text)
                if sorted(a) != sorted(b) or en[k][1].count('\\n') != text.count('\\n'):
                    report(lang, '%s' % k, 'format specifiers or \\n differ from English: %r vs %r' % (a, b))


def check_dialog(lang):
    """Text/<language>/dialog.csv (read by WorldDialog.dll): keys DLG_<line>, the key lines of NpcScript.cpp must be present and unique."""
    path = os.path.join(root, lang, 'dialog.csv')
    if not os.path.isfile(path):
        return
    texts = {}
    with open(path, encoding='utf-8', newline='') as fh:
        reader = csv.reader(fh)
        if next(reader, None) != ['key', 'text']:
            report(lang, 'dialog.csv', 'header must be key,text')
            return
        for n, row in enumerate(reader, 2):
            if len(row) != 2 or not re.fullmatch(r'DLG_\d+', row[0]):
                report(lang, 'dialog.csv:%d' % n, 'bad row %r' % row[:2])
                continue
            if int(row[0][4:]) in texts:
                report(lang, 'dialog.csv:%d' % n, 'duplicate key %s' % row[0])
            texts[int(row[0][4:])] = row[1]
            try:
                row[1].encode('cp1252' if lang in ('English', 'German', 'Spanish', 'French', 'Portuguese', 'Philippines', 'Indonesia') else 'utf-8')
            except UnicodeEncodeError:
                report(lang, 'dialog.csv:%d' % n, '%s has characters outside the code page' % row[0])
    if lang == 'English':
        src = open(os.path.join(repo, 'Source', 'GameSource', 'WorldDialog', 'NpcScript.cpp'), encoding='latin1').read()
        keys = [int(k) for k in re.findall(r'^\t(\d+),$', src.split('int g_nKeys[]')[1].split('};')[0], re.M)]
        seen = {}
        for k in keys:
            t = texts.get(k, '')
            if not t:
                report(lang, 'dialog.csv', 'key line DLG_%d is empty' % k)
            elif t in seen:
                report(lang, 'dialog.csv', 'key lines DLG_%d and DLG_%d have the same text %r' % (seen[t], k, t))
            seen[t] = k
    print('%s: dialog.csv %d texts' % (lang, len(texts)))


for lang in languages:
    check_dialog(lang)
print('OK' if problems == 0 else '%d problems' % problems)
sys.exit(1 if problems else 0)
