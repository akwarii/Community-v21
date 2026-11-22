"""Read what the ATools editors saved back into today's data (the other half of export-legacy.py).

usage: py -3 -I scripts/data/import-legacy.py [--from DIR] [--language English] [--dry-run] [--res DIR]

ATools runs in the folder that holds the export of export-legacy.py next to the asset folders (by default
Data/Resource/Assets, see the README.txt the export writes). Two of its editors save files the game no longer reads:

- GUIEditor: resData.inc (window layouts), resData.txt.txt (their texts) and resData.h (window and control ids)
  -> Window/Windows.csv, Window/Controls.csv, Text/<language>/Tables/Windows.csv and Define/ResData.h.
- WorldEditor: World/<world>/<world>.txt.txt (the region titles and descriptions, saved with every world)
  -> Text/<language>/World/<world>.csv (+ a line in Text/<language>/index.csv for a world that had no texts).

Everything else ATools saves (.wld/.rgn/.dyo/.pat/.cnt/.lnd worlds, .o3d/.ani/.chr models, .sfx) is an asset that the
game reads as it is: copy it into Data/Resource/Assets, there is nothing to import.

Rules (so that a save without edits changes no byte of the data):
- A cell whose value did not change keeps its text (hex stays hex, "-842150451" in a 0/1 column stays). ATools stores the
  0/1 columns as bools and clamps the font colours to 0..255 when it loads: a saved 1 for a nonzero cell and a saved
  clamped colour are not changes.
- Rows keep the order of the CSV; a new window goes at the end, a control of a window follows the order of the saved
  window (the tab order). A window or control missing from the save is removed.
- A text that differs only by surrounding spaces is not a change (ATools trims every line it reads).
- The WorldEditor renumbers the region texts of a world when it saves it (IDS_<WORLD>_WLD_000000 ... in region order) and
  writes the new keys into the .rgn: the world's text file is replaced by the saved one, keys included. A saved key that
  another text file of the catalog already uses stops the import (the WorldEditor drops digits from the world name, so
  two worlds can get the same prefix).
- Nothing is written when anything fails to parse; --dry-run shows the changes without writing.

Proof: scripts/data/import-legacy-check.py (export, save the way the editors save, import, compare).
"""
import argparse
import csv
import io
import os
import re
import sys

sys.stdout.reconfigure(encoding='utf-8')
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
RES = os.path.join(REPO, 'Data', 'Resource')


class ImportError_(Exception):
    pass


# ---------------------------------------------------------------- files

def decode(data):
    """Text of a file ATools wrote: UTF-16LE with BOM (scripts, texts), UTF-8 (resData.h) or the ANSI code page."""
    if data[:2] == b'\xff\xfe':
        s = data[2:].decode('utf-16-le')
    elif data[:3] == b'\xef\xbb\xbf':
        s = data[3:].decode('utf-8')
    else:
        try:
            s = data.decode('utf-8')
        except UnicodeDecodeError:
            s = data.decode('cp949')
    return s.replace('\r\n', '\n').replace('\r', '\n')


def read_file(path):
    with open(path, 'rb') as f:
        return decode(f.read())


class Table:
    """A FLTable CSV kept as text: the leading comment lines, the header and the rows (lists of cells)."""

    def __init__(self, rel, header=None):
        self.rel = rel
        self.path = os.path.join(RES, rel)
        self.head = []
        self.exists = os.path.exists(self.path)
        if not self.exists:
            self.header = header
            self.rows = []
            self.original = None
            return
        with open(self.path, 'rb') as f:
            self.original = f.read()
        lines = self.original.decode('utf-8').split('\n')
        i = 0
        while i < len(lines) and (lines[i].startswith('//') or lines[i].startswith('#')):
            self.head.append(lines[i])
            i += 1
        body = list(csv.reader(io.StringIO('\n'.join(lines[i:]))))
        for r in body:
            if r and (r[0].startswith('//') or r[0].startswith('#')):
                raise ImportError_('%s: a comment line between the rows; this importer keeps only leading comments' % rel)
        self.header = body[0]
        self.rows = [r + [''] * (len(self.header) - len(r)) for r in body[1:]]

    def col(self, name):
        return self.header.index(name)

    def dicts(self):
        return [dict(zip(self.header, r)) for r in self.rows]

    def text(self):
        out = io.StringIO()
        csv.writer(out, lineterminator='\n').writerows([self.header] + self.rows)
        return (('\n'.join(self.head) + '\n') if self.head else '') + out.getvalue()


# ---------------------------------------------------------------- values

def parse_int(tok):
    """A number as ATools writes it: decimal, 0x hex (Qt writes a negative int in hex as 0x-...), empty = 0."""
    t = tok.strip()
    if t == '':
        return 0
    neg = False
    if t.lower().startswith('0x'):
        t = t[2:]
        if t.startswith('-'):
            neg, t = True, t[1:]
        v = int(t, 16)
    else:
        v = int(t, 10)
    return -v if neg else v


def keep(old, new_value, kind):
    """The cell text to write: the old text when it holds the same value, else the new value in the column's form."""
    if kind == 'str':
        return old if old == new_value else new_value
    try:
        o = parse_int(old)
    except ValueError:
        o = None
    if kind == 'bool':
        if o is not None and (o != 0) == (new_value != 0):
            return old
        return '1' if new_value else '0'
    if kind == 'color':
        if new_value is None:                       # saved by a GUIEditor without colours (__VER < 19)
            return old
        if o is not None and (o == new_value or min(255, max(0, o)) == new_value):
            return old
        return str(new_value)
    if kind == 'hex':
        if o is not None and (o & 0xFFFFFFFF) == (new_value & 0xFFFFFFFF):
            return old
        return '0x%x' % (new_value & 0xFFFFFFFF)
    if o is not None and o == new_value:
        return old
    return str(new_value)


def same_text(old, new):
    return old == new or old.strip() == new


# ---------------------------------------------------------------- GUIEditor files

TOKEN = re.compile(r'"([^"\n]*)"?|([{}])|([^\s{}"]+)')


def tokens(text):
    """Tokens of resData.inc: (kind, value), kind 's' quoted string, 'b' brace, 'w' word; // and /* */ comments skipped."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    out = []
    for m in TOKEN.finditer(text):
        if m.group(2):
            out.append(('b', m.group(2)))
        elif m.group(3) is not None:
            out.append(('w', m.group(3)))
        else:
            out.append(('s', m.group(1)))
    return out


def read_block(toks, i, where):
    """{ id } -> (id or '', next index)."""
    if toks[i] != ('b', '{'):
        raise ImportError_('resData.inc %s: "{" expected, got %r' % (where, toks[i][1]))
    i += 1
    vals = []
    while toks[i] != ('b', '}'):
        vals.append(toks[i][1])
        i += 1
    if len(vals) > 1:
        raise ImportError_('resData.inc %s: one text id expected in a block, got %r' % (where, vals))
    return (vals[0] if vals else ''), i + 1


def parse_resdata_inc(text, wtypes):
    """[(window dict, [control dict])] in file order."""
    toks = tokens(text) + [('end', '')]
    windows = []
    i = 0
    while toks[i][0] != 'end':
        if toks[i][0] != 'w':
            raise ImportError_('resData.inc: a window id expected, got %r' % (toks[i][1],))
        w = {'id': toks[i][1]}
        i += 1
        strings = []
        while toks[i][0] == 's':
            strings.append(toks[i][1])
            i += 1
        if len(strings) not in (1, 2):
            raise ImportError_('resData.inc %s: texture (and icon) expected' % w['id'])
        w['texture'] = strings[0]
        w['default_image'] = strings[1] if len(strings) == 2 else None
        nums = []
        while toks[i][0] == 'w':
            nums.append(toks[i][1])
            i += 1
        if len(nums) != 5:
            raise ImportError_('resData.inc %s: 5 numbers expected after the textures, got %r' % (w['id'], nums))
        w['tile'], w['width'], w['height'], w['style'], w['d3d_format'] = [parse_int(n) for n in nums]
        w['title'], i = read_block(toks, i, w['id'] + ' title')
        w['help'], i = read_block(toks, i, w['id'] + ' tooltip')
        if toks[i] != ('b', '{'):
            raise ImportError_('resData.inc %s: "{" of the controls expected' % w['id'])
        i += 1
        controls = []
        while toks[i] != ('b', '}'):
            where = '%s control %d' % (w['id'], len(controls) + 1)
            if toks[i][0] != 'w' or toks[i + 1][0] != 'w' or toks[i + 2][0] != 's':
                raise ImportError_('resData.inc %s: type, id and "texture" expected' % where)
            ctype = toks[i][1]
            if not ctype.startswith('WTYPE_'):
                v = parse_int(ctype)
                if v not in wtypes:
                    raise ImportError_('resData.inc %s: unknown control type %s' % (where, ctype))
                ctype = wtypes[v]
            c = {'type': ctype, 'id': toks[i + 1][1], 'texture': toks[i + 2][1]}
            i += 3
            nums = []
            while toks[i][0] == 'w':
                nums.append(toks[i][1])
                i += 1
            if len(nums) not in (10, 13):
                raise ImportError_('resData.inc %s (%s): 10 or 13 numbers expected, got %d' % (where, c['id'], len(nums)))
            v = [parse_int(n) for n in nums]
            (c['tile'], c['left'], c['top'], c['right'], c['bottom'], c['style'], c['visible'], c['group'], c['disabled'],
             c['tab_stop']) = v[:10]
            c['color_r'], c['color_g'], c['color_b'] = v[10:] if len(v) == 13 else (None, None, None)
            c['title'], i = read_block(toks, i, where + ' title')
            c['tooltip'], i = read_block(toks, i, where + ' tooltip')
            controls.append(c)
        i += 1
        windows.append((w, controls))
    return windows


def parse_text_file(text):
    """'IDS_x<tab or spaces>text' lines -> ordered dict (the way ATools reads them: the line after the key, trimmed)."""
    texts = {}
    for line in text.split('\n'):
        s = line.strip()
        if not s or s.startswith('//'):
            continue
        m = re.match(r'(\S+)\s*(.*)$', s)
        key = m.group(1)
        if not key.startswith('IDS'):
            raise ImportError_('text file: a line that does not start with an IDS_ key: %r' % s[:60])
        texts[key] = m.group(2).strip()
    return texts


def parse_defines(text):
    d = {}
    for m in re.finditer(r'^[ \t]*#define[ \t]+(\w+)[ \t]+(-?(?:0x[0-9A-Fa-f]+|\d+))\b', text, re.M):
        d[m.group(1)] = parse_int(m.group(2))
    return d


# ---------------------------------------------------------------- catalog

class Catalog:
    """The text files of one language and the English base."""

    def __init__(self, language):
        self.language = language
        self.index = {}
        for lang in ('English', language):
            rel = 'Text/%s/index.csv' % lang
            self.index[lang] = Table(rel, ['file', 'scope'])
        self.tables = {}

    def table(self, lang, file):
        key = (lang, file)
        if key not in self.tables:
            self.tables[key] = Table('Text/%s/%s' % (lang, file), ['key', 'text'])
        return self.tables[key]

    def files(self, lang):
        return [r[0] for r in self.index[lang].rows]

    def owner(self, lang, key):
        """The files of the language's index that hold the key."""
        found = []
        for f in self.files(lang):
            t = self.table(lang, f)
            if t.exists and any(r[0] == key for r in t.rows):
                found.append(f)
        return found

    def add_to_index(self, lang, file, scope):
        idx = self.index[lang]
        if file not in self.files(lang):
            idx.rows.append([file, scope])


# ---------------------------------------------------------------- the imports

class Changes:
    def __init__(self):
        self.files = {}         # rel -> new text
        self.log = []

    def put(self, table_or_rel, text=None):
        if isinstance(table_or_rel, Table):
            text = table_or_rel.text()
            rel, original = table_or_rel.rel, table_or_rel.original
        else:
            rel = table_or_rel
            p = os.path.join(RES, rel)
            original = open(p, 'rb').read() if os.path.exists(p) else None
        data = text.encode('utf-8')
        if data != original:
            self.files[rel] = data

    def note(self, s):
        self.log.append(s)


WINDOW_KINDS = {'texture': 'str', 'default_image': 'str', 'tile': 'bool', 'width': 'int', 'height': 'int', 'style': 'hex',
                'd3d_format': 'int', 'title': 'str', 'help': 'str'}
CONTROL_KINDS = {'type': 'str', 'texture': 'str', 'tile': 'bool', 'left': 'int', 'top': 'int', 'right': 'int',
                 'bottom': 'int', 'style': 'hex', 'visible': 'bool', 'group': 'bool', 'disabled': 'bool',
                 'tab_stop': 'bool', 'color_r': 'color', 'color_g': 'color', 'color_b': 'color', 'title': 'str',
                 'tooltip': 'str'}


def merge_row(table, old_row, new, kinds, fixed):
    """The row for new values: old cells kept where the value is the same. fixed: cells set as they are (key columns)."""
    row = list(old_row) if old_row is not None else [''] * len(table.header)
    for name, kind in kinds.items():
        if name not in table.header:
            continue
        i = table.col(name)
        v = new[name]
        if v is None and kind == 'str':         # field absent from the save (no icon field before __VER 19)
            continue
        if old_row is None:                     # a new row: every number column is required, so 0 when not saved
            if kind == 'str':
                row[i] = v
            elif kind == 'hex':
                row[i] = '0x%x' % (v & 0xFFFFFFFF)
            elif kind == 'bool':
                row[i] = '1' if v else '0'
            else:
                row[i] = str(v if v is not None else 0)
        else:
            row[i] = keep(old_row[i], v, kind)
    for name, v in fixed.items():
        row[table.col(name)] = v
    return row


def import_gui(src, cat, changes, wtypes):
    paths = {n: os.path.join(src, n) for n in ('resData.inc', 'resData.txt.txt', 'resData.h')}
    if not os.path.exists(paths['resData.inc']):
        changes.note('GUIEditor: no resData.inc in %s, nothing to import' % src)
        return
    for n, p in paths.items():
        if not os.path.exists(p):
            raise ImportError_('GUIEditor: %s is missing next to resData.inc (the GUIEditor saves the three together)' % n)
    saved = parse_resdata_inc(read_file(paths['resData.inc']), wtypes)
    saved_texts = parse_text_file(read_file(paths['resData.txt.txt']))
    saved_defs = parse_defines(read_file(paths['resData.h']))

    # windows
    wt = Table('Window/Windows.csv')
    ct = Table('Window/Controls.csv')
    old_w = {r[wt.col('id')]: r for r in wt.rows}
    old_c = {(r[ct.col('window')], r[ct.col('id')]): r for r in ct.rows}
    saved_by_id = {}
    for w, controls in saved:
        if w['id'] in saved_by_id:
            raise ImportError_('resData.inc: window %s appears twice' % w['id'])
        saved_by_id[w['id']] = (w, controls)
    order = [r[wt.col('id')] for r in wt.rows if r[wt.col('id')] in saved_by_id]
    order += [w['id'] for w, _ in saved if w['id'] not in old_w]
    removed = [i for i in old_w if i not in saved_by_id]
    new_wrows, new_crows = [], []
    nw_changed = nc_changed = nc_added = nc_removed = 0
    for wid in order:
        w, controls = saved_by_id[wid]
        row = merge_row(wt, old_w.get(wid), w, WINDOW_KINDS, {'id': wid})
        if wid in old_w and row != old_w[wid]:
            nw_changed += 1
        new_wrows.append(row)
        seen = set()
        for c in controls:
            if c['id'] in seen:
                raise ImportError_('resData.inc %s: control %s appears twice' % (wid, c['id']))
            seen.add(c['id'])
            old = old_c.get((wid, c['id']))
            crow = merge_row(ct, old, c, CONTROL_KINDS, {'window': wid, 'id': c['id']})
            if old is None:
                nc_added += 1
            elif crow != old:
                nc_changed += 1
            new_crows.append(crow)
        nc_removed += sum(1 for (cw, cid) in old_c if cw == wid and cid not in seen)
    nc_removed += sum(1 for (cw, _) in old_c if cw in removed)
    old_order = [(r[ct.col('window')], r[ct.col('id')]) for r in ct.rows]
    new_order = [(r[ct.col('window')], r[ct.col('id')]) for r in new_crows]
    wt.rows, ct.rows = new_wrows, new_crows
    changes.put(wt)
    changes.put(ct)
    changes.note('GUIEditor windows: %d changed, %d added, %d removed%s' % (
        nw_changed, len(order) - (len(old_w) - len(removed)), len(removed), (' (' + ', '.join(removed) + ')') if removed else ''))
    changes.note('GUIEditor controls: %d changed, %d added, %d removed%s' % (
        nc_changed, nc_added, nc_removed,
        ', order changed' if [k for k in new_order if k in set(old_order)] != [k for k in old_order if k in set(new_order)] else ''))

    # texts: every id the windows name must have a text
    used = {v for w, cs in saved for v in [w['title'], w['help']] + [x for c in cs for x in (c['title'], c['tooltip'])] if v}
    missing = sorted(k for k in used if k not in saved_texts and not cat_has(cat, k))
    if missing:
        raise ImportError_('resData.inc names text ids that are neither in resData.txt.txt nor in the catalog: %s' % missing[:10])
    import_texts(cat, changes, saved_texts, 'Tables/Windows.csv', 'GUIEditor texts')

    # ids
    import_defines(changes, saved_defs, used_windows=order, used_controls=sorted({c['id'] for _, cs in saved for c in cs}))


def cat_has(cat, key):
    return bool(cat.owner('English', key)) or (cat.language != 'English' and bool(cat.owner(cat.language, key)))


def import_texts(cat, changes, saved, file, label):
    """Texts of a table of the catalog: English is written in place (new keys appended), another language gets overrides."""
    eng = cat.table('English', file)
    base = {r[0]: r[1] for r in eng.rows}
    lang = cat.language
    target = eng if lang == 'English' else cat.table(lang, file)
    pos = {r[0]: i for i, r in enumerate(target.rows)}
    current = dict(base)
    if lang != 'English':
        current.update({r[0]: r[1] for r in target.rows})
    changed = added = 0
    for key, text in saved.items():
        if key in current and same_text(current[key], text):
            continue
        if key not in base:
            others = [f for f in cat.owner('English', key) if f != file]
            if others:
                raise ImportError_('%s: the new key %s is already used by Text/English/%s' % (label, key, others[0]))
            if lang != 'English':
                raise ImportError_('%s: new key %s: import the English texts first (a language only overrides English keys)'
                                   % (label, key))
        if key in base:
            changed += 1
        else:
            added += 1
        if key in pos:
            target.rows[pos[key]][1] = text
        else:
            target.rows.append([key, text])
            pos[key] = len(target.rows) - 1
    if lang != 'English' and target.rows and not target.exists:
        cat.add_to_index(lang, file, scope_of(cat, file))
        changes.put(cat.index[lang])
    changes.put(target)
    changes.note('%s (%s): %d changed, %d added' % (label, target.rel, changed, added))


def scope_of(cat, file):
    for r in cat.index['English'].rows:
        if r[0] == file:
            return r[1]
    return 'CLIENT'


DEFINE_LINE = re.compile(r'^(#define[ \t]+)(\w+)([ \t]+)(\S+)(.*)$')


def import_defines(changes, saved, used_windows, used_controls):
    rel = 'Define/ResData.h'
    with open(os.path.join(RES, rel), 'rb') as f:
        text = f.read().decode('utf-8')
    lines = text.split('\n')
    have = {}
    last = {'APP_': None, 'WIDC_': None}
    for i, l in enumerate(lines):
        m = DEFINE_LINE.match(l)
        if m:
            have[m.group(2)] = i
            for p in last:
                if m.group(2).startswith(p):
                    last[p] = i
    changed = []
    added = []
    for name, v in saved.items():
        if not (name.startswith('APP_') or name.startswith('WIDC_')):
            continue
        if name in have:
            m = DEFINE_LINE.match(lines[have[name]])
            if parse_int(m.group(4)) != v:
                lines[have[name]] = m.group(1) + name + m.group(3) + str(v) + m.group(5)
                changed.append(name)
        else:
            p = 'APP_' if name.startswith('APP_') else 'WIDC_'
            at = last[p]
            if at is None:
                raise ImportError_('%s: no %s line to add %s after' % (rel, p, name))
            m = DEFINE_LINE.match(lines[at])
            width = len(m.group(1)) + len(m.group(2)) + len(m.group(3))
            new = ('#define ' + name).ljust(width - 1) + ' ' + str(v)
            lines.insert(at + 1, new)
            for q in last:
                if last[q] is not None and last[q] > at:
                    last[q] += 1
            last[p] = at + 1
            have = {k: (i + 1 if i > at else i) for k, i in have.items()}
            have[name] = at + 1
            added.append(name)
    values = {}
    for name in have:
        m = DEFINE_LINE.match(lines[have[name]])
        if name.startswith('APP_'):
            values.setdefault(parse_int(m.group(4)), []).append(name)
    dup = [v for v in values.values() if len(v) > 1]
    if dup:
        raise ImportError_('%s: window ids with the same number: %s' % (rel, dup[:5]))
    nodef = [w for w in used_windows if w not in have]
    if nodef:
        raise ImportError_('windows without an id in resData.h: %s' % nodef[:10])
    changes.put(rel, '\n'.join(lines))
    changes.note('GUIEditor ids (%s): %d changed%s, %d added%s' % (
        rel, len(changed), (' (' + ', '.join(changed[:10]) + ')') if changed else '', len(added),
        (' (' + ', '.join(added[:10]) + ')') if added else ''))
    missing = [c for c in used_controls if c not in have]
    if missing:
        changes.note('  note: controls without an id in %s (the game reads them as id 0): %s' % (rel, ', '.join(missing[:10])))


def import_worlds(src, cat, changes):
    world_dir = os.path.join(src, 'World')
    found = []
    if os.path.isdir(world_dir):
        for name in sorted(os.listdir(world_dir)):
            p = os.path.join(world_dir, name, name + '.txt.txt')
            if os.path.exists(p):
                found.append((name, p))
    if not found:
        changes.note('WorldEditor: no World/<world>/<world>.txt.txt in %s, nothing to import' % src)
        return
    n_same = 0
    for name, p in found:
        saved = parse_text_file(read_file(p))
        file = 'World/%s.csv' % name
        eng = cat.table('English', file)
        old = {r[0]: r[1] for r in eng.rows}
        if list(old) == list(saved) and all(same_text(old[k], saved[k]) for k in saved):
            n_same += 1
            continue
        for key in saved:
            if key in old:
                continue
            others = [f for f in cat.owner('English', key) if f != file]
            if others:
                raise ImportError_('WorldEditor %s: key %s is already used by Text/English/%s (the WorldEditor names the keys '
                                   'after the world name without its digits)' % (name, key, others[0]))
        if cat.language != 'English':
            if set(saved) != set(old):
                raise ImportError_('WorldEditor %s: the keys were renumbered; import with --language English first' % name)
            import_texts(cat, changes, saved, file, 'WorldEditor %s' % name)
            continue
        renumbered = set(saved) != set(old)
        rows = [[k, (old[k] if k in old and same_text(old[k], v) else v)] for k, v in saved.items()]
        eng.rows = rows
        changes.put(eng)
        if not eng.exists:
            cat.add_to_index('English', file, 'CLIENT')
            changes.put(cat.index['English'])
        changes.note('WorldEditor %s (%s): %s, %d texts%s' % (
            name, eng.rel, 'new file' if not eng.exists else 'replaced', len(rows),
            ' (keys renumbered: the saved .rgn names the new keys)' if renumbered and eng.exists else ''))
    changes.note('WorldEditor: %d worlds, %d unchanged' % (len(found), n_same))


def read_wtypes():
    with open(os.path.join(RES, 'Define', 'defineWndStyle.h'), 'rb') as f:
        d = parse_defines(f.read().decode('cp949', 'replace'))
    return {v: k for k, v in sorted(d.items(), reverse=True) if k.startswith('WTYPE_')}


def main():
    global RES
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--from', dest='src', default=None, help='the folder ATools saved into (default Data/Resource/Assets)')
    ap.add_argument('--language', default='English')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--res', default=RES, help='the data folder to write (default Data/Resource; tests use a copy)')
    a = ap.parse_args()
    RES = os.path.abspath(a.res)
    src = os.path.abspath(a.src or os.path.join(RES, 'Assets'))
    changes = Changes()
    try:
        cat = Catalog(a.language)
        import_gui(src, cat, changes, read_wtypes())
        import_worlds(src, cat, changes)
    except ImportError_ as e:
        print('import stopped, nothing written: %s' % e)
        return 1
    for s in changes.log:
        print(s)
    if not changes.files:
        print('no file changes')
        return 0
    print('%s %d files:' % ('would write' if a.dry_run else 'wrote', len(changes.files)))
    for rel, data in sorted(changes.files.items()):
        print('  Data/Resource/' + rel.replace('\\', '/'))
        if not a.dry_run:
            p = os.path.join(RES, rel)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, 'wb') as f:
                f.write(data)
    return 0


if __name__ == '__main__':
    sys.exit(main())
