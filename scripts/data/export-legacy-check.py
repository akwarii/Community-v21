"""Parity proof of export-legacy.py: read the written files and the legacy originals from git history the way ATools does.

usage: py -3 -I scripts/data/export-legacy-check.py [--out DIR] [-v]

The ATools text tokenizer (Common/TextFile.cpp CTextFile) and its readers (Common/Project.cpp CProject::Load, _loadModel,
_loadTerrain, _loadPropMover, _loadPropItem, _loadCharacter, CTextFile::LoadDefine/LoadText, GUIEditor/DataManager.cpp
CDataManager::_loadDefine/_loadText/_loadScript, Common/SoundMng.cpp CSoundMng::LoadScript) are ported below statement by
statement, so the comparison is between what ATools would hold in memory after reading the old file and after reading
the new one. Records are keyed by the raw symbol of their id (MI_x, II_x ...), so an id whose define is gone since
still lines up. Every difference is listed; run export-legacy.py first. Exit code 0 when the check ran (differences are
reported, not failed: they are explained in the commit and in PROPOSAL_SCRIPTS.md section 8).
"""
import argparse
import collections
import os
import re
import subprocess
import sys

sys.stdout.reconfigure(encoding='utf-8')
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))

# The legacy originals: the last version of each old file before the commit that converted (or removed) it.
LEGACY = {
    'prj': ['e7bf41a0^:Data/Resource/Masquerade.prj'],
    'model': ['a2c263fb^:Data/Resource/Model/mdlObj.script', 'a2c263fb^:Data/Resource/Model/mdlDyna.script'],
    'terrain': ['1fdfca61^:Data/Resource/Model/Terrain.script'],
    'propMover': ['13ae8a11^:Data/Resource/Mover/propMover.txt'],
    'propItem': ['172415fa^:Data/Resource/ItemData/Spec_Item.txt'],
    'propItemTwin': ['1bb4c3e6^:Data/Resource/ItemData/propItem.txt'],
    'character': ['0920efa5^:Data/Resource/Character/character.script',
                  '0920efa5^:Data/Resource/Character/character-etc.script',
                  '0920efa5^:Data/Resource/Character/character-school.script'],
    'resdata': ['d9374376^:Data/Resource/Window/resdata.script'],
    'restext': ['eb848f38^:Data/Resource/resData.strings'],
    'sound': ['3772c949^:Data/Resource/Audio/sound.inc'],
}

# ---------------------------------------------------------------- CTextFile port

END, STRING, NUMBER, HEX, START, ENDB, DELIM, DEFINE, IDENT, TEMP = range(10)
DELIMS = ' !:;,+-<>\'/*%^=()&|"{}\n\t\r'
RUN = re.compile('[^' + re.escape(DELIMS) + '\0]*')
SPACE = re.compile(r'\s*')
INT_RE = re.compile(r'\s*([+-]?)([0-9]+)\s*$')
HEX_RE = re.compile(r'\s*([+-]?)([0-9A-Fa-f]+)\s*$')
MAX_TOKEN = 2048


def qt_to_int(s, base=10, unsigned=False):
    """QString::toInt / toUInt: (value, ok); out of range or not a number -> not ok."""
    m = (INT_RE if base == 10 else HEX_RE).match(s)
    if not m:
        return 0, False
    v = int(m.group(2), base) * (-1 if m.group(1) == '-' else 1)
    lo, hi = (0, 0xFFFFFFFF) if unsigned else (-0x80000000, 0x7FFFFFFF)
    return (v, True) if lo <= v <= hi else (0, False)


def qt_to_float(s):
    try:
        if re.fullmatch(r'\s*[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?\s*', s):
            return float(s), True
    except ValueError:
        pass
    return 0.0, False


class TextFile:
    def __init__(self, text, defines, texts, warn=None):
        self.b = text + '\0\0\0'
        self.cur = 0
        self.token = ''
        self.type = TEMP
        self.value = -1
        self.mark = None
        self.defines = defines
        self.texts = texts
        self.warn = warn if warn is not None else collections.Counter()

    def _get(self, number=False, ids=True):
        b = self.b
        self.value = -1
        self.type = TEMP
        tok = ''
        loop = True
        while loop:
            loop = False
            self.cur = SPACE.match(b, self.cur).end()
            while b[self.cur] == '/':
                self.cur += 1
                if b[self.cur] == '/':
                    self.cur += 1
                    while b[self.cur] not in '\r\0':
                        self.cur += 1
                    if b[self.cur] == '\r':
                        self.cur += 2
                elif b[self.cur] == '*':
                    self.cur += 1
                    while True:
                        while b[self.cur] not in '*\0':
                            self.cur += 1
                        if b[self.cur] == '\0':
                            self.type = END
                            self.token = ''
                            return
                        self.cur += 1
                        if b[self.cur] == '/':
                            break
                    self.cur += 1
                    self.cur = SPACE.match(b, self.cur).end()
                else:
                    self.cur -= 1
                    break
                loop = True
        c = b[self.cur]
        if c == '\0':
            self.type = END
        elif c == '"':
            self.cur += 1
            start = self.cur
            while b[self.cur] not in '"\r\0' and self.cur - start < MAX_TOKEN:
                self.cur += 1
            tok = b[start:self.cur]
            self.cur += 1
            self.type = STRING
            if b[self.cur - 1] != '"' and b[self.cur - 1] == '\0':
                self.cur -= 1
        elif c in DELIMS:
            self.type = START if c == '{' else ENDB if c == '}' else DELIM
            tok = c
            self.cur += 1
            if b[self.cur] in '=&|':
                tok += b[self.cur]
                self.cur += 1
        elif c == '0' and b[self.cur + 1] == 'x':
            self.cur += 2
            e = RUN.match(b, self.cur).end()
            tok = b[self.cur:e]
            self.cur = e
            self.type = HEX
        else:
            e = RUN.match(b, self.cur).end()
            tok = b[self.cur:e]
            self.cur = e
            if c.isdigit():
                self.type = NUMBER
        if self.type == TEMP:
            if len(tok) > 3:
                if tok == '#define':
                    self.type = DEFINE
                elif tok.startswith('IDS'):
                    if ids:
                        if tok in self.texts:
                            tok = self.texts[tok]
                            self.type = STRING
                    else:
                        self.type = STRING
            if self.type == TEMP:
                if tok in self.defines:
                    if number:
                        self.value = self.defines[tok]
                    else:
                        tok = str(self.defines[tok])
                    self.type = NUMBER
                else:
                    if number and tok and tok[0] not in '=-+':
                        self.warn['not found: ' + tok] += 1
                    self.type = IDENT
        self.token = tok

    # the public helpers of TextFile.h
    def next(self, ids=True):
        self._get(False, ids)

    def get_string(self, ids=True):
        self._get(False, ids)
        return self.token

    def set_mark(self):
        self.mark = self.cur

    def go_mark(self):
        if self.mark is not None:
            self.cur = self.mark

    def get_int(self):
        self._get(True)
        self.raw = self.token
        if self.type == HEX:
            return qt_to_int(self.token, 16)[0]
        if self.token == '':
            return 0
        if self.token[0] == '=':
            return -1
        if self.token[0] == '-':
            self._get(True)
            if self.value != -1:
                return -self.value
            v, ok = qt_to_int(self.token)
            return -v if ok else 0
        if self.token[0] == '+':
            self._get(True)
        if self.value != -1:
            return self.value
        return qt_to_int(self.token)[0]

    def get_uint(self):
        self._get(True)
        self.raw = self.token
        if self.type == HEX:
            return qt_to_int(self.token, 16, unsigned=True)[0]
        return 0

    def get_bool(self):
        return self.get_int() != 0

    def get_float(self):
        self._get(True)
        if self.token == '':
            return 0.0
        if self.token[0] == '=':
            return -1.0
        if self.token[0] == '-':
            self._get(True)
            if self.value != -1:
                return float(-self.value)
            v, ok = qt_to_float(self.token.replace('f', ''))
            return -v if ok else 0.0
        if self.token[0] == '+':
            self._get(True)
        if self.value != -1:
            return float(self.value)
        return qt_to_float(self.token.replace('f', ''))[0]

    def get_line(self):
        b = self.b
        while b[self.cur].isspace() and b[self.cur] not in '\0\r':
            self.cur += 1
        start = self.cur
        while b[self.cur] not in '\0\r':
            self.cur += 1
        s = b[start:self.cur].rstrip()
        self.token = s
        return s


def load_define(text, defines):
    """CTextFile::LoadDefine."""
    f = TextFile(text, defines, {})
    f.next()
    while True:
        if f.type == DEFINE:
            ident = f.get_string()
            f.set_mark()
            tok = f.get_string()
            if f.type == NUMBER:
                defines[ident] = qt_to_int(tok)[0]
            elif f.type == HEX:
                defines[ident] = qt_to_int(tok, 16)[0]
            else:
                f.go_mark()
                f.next()
                continue
        f.next()
        if f.type == END:
            break


def load_text(text, texts):
    """CTextFile::LoadText (WorldEditor string file)."""
    f = TextFile(text, {}, texts)
    f.next()
    while f.type != END:
        ident = f.token
        if len(ident) <= 3 or not ident.startswith('IDS'):
            f.next()
            continue
        texts[ident] = f.get_line()
        f.next()


# ---------------------------------------------------------------- CProject readers

def read_prj(text):
    f = TextFile(text, {}, {})
    keys = ['project', 'define', 'localdef', 'string', 'model', 'terrain', 'propmover', 'propitem', 'character']
    got = []
    f.next()
    while f.type != END:
        tok = f.token.lower()
        if tok in keys:
            got.append((tok if tok != 'localdef' else 'define', f.get_string()))
        else:
            f.next()
        f.next()
    return got


def read_models(text, d, models, tree, warn):
    f = TextFile(text, d, {}, warn)
    f.next()
    while f.type != END:
        folders = {1: (f.token,)}
        typ = f.get_int() & 0xFF
        f.next()
        f.next()
        brace = 1
        while brace:
            if f.type == END:
                warn['model: unexpected end of file'] += 1
                return
            if f.type == ENDB:
                brace -= 1
                if brace > 0:
                    f.next()
                    continue
                if brace == 0:
                    continue
            filename = f.token
            f.set_mark()
            f.next()
            if f.type == START:
                brace += 1
                folders[brace] = folders[brace - 1] + (filename,)
                f.next()
                continue
            f.go_mark()
            ident = f.get_int()
            raw = f.raw
            p = (filename, f.get_int() & 0xFF, f.get_string(), f.get_bool(), f.get_int() & 0xFF, f.get_bool(),
                 round(f.get_float(), 5), f.get_bool(), f.get_bool(), f.get_int() & 0xFF, f.get_bool())
            f.next()
            motions = None
            if f.type == START:
                f.set_mark()
                f.next()
                mx = 0
                while f.type not in (ENDB, END):
                    mx = max(mx, f.get_int())
                    f.next()
                mx += 1
                f.go_mark()
                f.next()
                motions = {}
                while f.type not in (ENDB, END):
                    name = f.token
                    m = f.get_int()
                    f.next()
                    motions[m] = name
                f.next()
                motions = (mx, tuple(sorted(motions.items())))
            k = (typ, raw)
            if k in models:
                warn['model: duplicate %s %s' % k] += 1
            models[k] = (ident,) + p + (motions,)
            tree.append((typ, folders[brace][1:], filename, raw))
        f.next()


def read_terrain(text, d, warn):
    f = TextFile(text, d, {}, warn)
    terrains, tree, water = {}, [], []
    brace = 1
    f.set_mark()
    i = f.get_int()
    tok = f.token
    frames = f.get_int()
    image = 0
    ids = 0
    if frames:
        water = [['', []] for _ in range(frames)]
    folders = {1: ()}
    guard = 0
    while brace:
        guard += 1
        if guard > 10000000:
            warn['terrain: no progress'] += 1
            break
        if f.type in (ENDB, END):
            brace -= 1
            if brace > 0:
                f.set_mark()
                i = f.get_int()
                tok = f.token
                frames = f.get_int()
                ids = 0
                if frames:
                    if brace == 1:
                        water = [['', []] for _ in range(frames)]
                        image = 0
                    elif brace == 2:
                        if image < len(water):
                            water[image] = [tok, [0] * frames]
                        image += 1
            continue
        f.next()
        if f.type == START:
            brace += 1
            f.set_mark()
            i = f.get_int()
            tok2 = f.token
            frames = f.get_int()
            if i == 0 and brace == 2 and frames:
                if image < len(water):
                    water[image] = [tok2, [0] * frames]
                image += 1
            name = water[image - 1][0] if brace == 3 and 0 < image <= len(water) else tok
            folders[brace] = folders[brace - 1] + (name,)
            continue
        f.go_mark()
        i = f.get_int()
        frames = f.get_int()
        if brace == 3:
            if 0 < image <= len(water) and ids < len(water[image - 1][1]):
                water[image - 1][1][ids] = i
            else:
                warn['terrain: water frame out of range'] += 1
            ids += 1
        terrains[i] = f.get_string()
        f.next()
        f.next()
        tree.append((folders[brace], i))
        f.set_mark()
        i = f.get_int()
    return terrains, tree, [(n, tuple(l)) for n, l in water]


def read_prop_mover(text, d, warn):
    f = TextFile(text, d, {}, warn)
    props = {}
    while True:
        ident = f.get_int()
        raw = f.raw
        name = f.get_string()
        ai = f.get_int() & 0xFFFFFFFF
        for _ in range(7):
            f.get_int()
        bell = f.get_int() & 0xFFFFFFFF
        for _ in range(35):
            f.next()
        fly = f.get_bool()
        f.get_line()
        props[raw] = (ident, name, ai, bell, fly)
        if f.type == END:
            break
    return props


def read_prop_item(text, d, warn):
    f = TextFile(text, d, {}, warn)
    props = {}
    while True:
        f.get_int()
        ident = f.get_int()
        raw = f.raw
        name = f.get_string()
        for _ in range(15):
            f.next()
        part = f.get_int()
        f.get_line()
        props[raw] = (ident, name, part)
        if f.type == END:
            break
    return props


CHAR_SKIP = {'SetMusic': 2, 'm_nStructure': 2, 'm_szChar': 4, 'm_szDialog': 2, 'm_szDlgQuest': 2, 'SetImage': 4,
             'AddMenu': 3, 'AddVenderSlot': 5, 'AddVendorSlot': 6, 'AddVenderItem': 13, 'AddVendorItem': 13,
             'AddVenderItem2': 5, 'AddVendorItem2': 5, 'SetVenderType': 3, 'SetBuffSkill': 11, 'SetLang': 4,
             'SetOutput': 3, 'AddTeleport': 5}
CHAR_LANG = {'AddMenuLang': 5, 'AddVendorSlotLang': 8, 'AddVendorItemLang': 15}


def read_characters(text, d, warn, chars):
    f = TextFile(text, d, {}, warn)
    while True:
        cid = f.get_string()
        key = cid.lower()
        f.next()
        c = {'name': '', 'mover': 0, 'hair': 0, 'color': 0, 'head': 0, 'parts': []}
        block = 1
        while block and f.type != END:
            f.next()
            if f.type == START:
                block += 1
            elif f.type == ENDB:
                block -= 1
            else:
                tok = f.token
                if tok == 'randomItem':
                    f.next()
                    f.next()
                    while f.type not in (ENDB, END):
                        f.next()
                elif tok == 'SetEquip':
                    f.next()
                    while f.token != ')' and f.type != END:
                        part = f.get_int() & 0xFFFFFFFF
                        if len(c['parts']) < 31:
                            c['parts'].append(part)
                        f.next()
                elif tok == 'm_szName':
                    f.next()
                    c['name'] = f.get_string()
                elif tok == 'SetFigure':
                    f.next()
                    c['mover'] = f.get_int()
                    f.next()
                    c['hair'] = f.get_int()
                    f.next()
                    c['color'] = f.get_uint()
                    f.next()
                    c['head'] = f.get_int()
                elif tok == 'SetName':
                    f.next()
                    c['name'] = f.get_string()
                    f.next()
                    f.next()
                elif tok in CHAR_SKIP:
                    for _ in range(CHAR_SKIP[tok]):
                        f.next()
                elif tok in CHAR_LANG:
                    for _ in range(CHAR_LANG[tok]):
                        f.next()
                    if f.type != DELIM or f.token != ';':
                        f.next()
                        f.next()
        if key:
            c['parts'] = tuple(c['parts'])
            chars[key] = tuple(sorted(c.items()))
        if f.type == END:
            break


# ---------------------------------------------------------------- GUIEditor / ModelEditor readers

def gui_load_define(text):
    f = TextFile(text, {}, {})
    wnd, ctl = {}, {}
    f.next()
    while True:
        if f.type == DEFINE:
            ident = f.get_string()
            tok = f.get_string()
            if f.type in (NUMBER, HEX):
                v = qt_to_int(tok, 10 if f.type == NUMBER else 16)[0]
                if ident.startswith('APP_'):
                    wnd[ident] = v
                elif ident.startswith('WIDC_'):
                    ctl[ident] = v
            else:
                f.cur -= len(f.token) + (2 if f.type == STRING else 0)      # PutBack
                f.next()
                continue
        f.next()
        if f.type == END:
            break
    return wnd, ctl


def gui_load_text(text):
    f = TextFile(text, {}, {})
    texts = {}
    f.next()
    while f.type != END:
        ident = f.token
        if not ident.startswith('IDS'):
            f.next()
            continue
        texts[ident] = f.get_line()
        f.next()
    return texts


def gui_load_script(text, d, wnd_ids, texts, warn):
    f = TextFile(text, d, {}, warn)
    windows = {}
    f.next()
    while True:
        define = f.token
        w = [define, f.get_string(), f.get_string(), f.get_bool(), f.get_int(), f.get_int(), f.get_int() & 0xFFFFFFFF, f.get_int()]
        f.next()
        title = f.get_string()
        f.next()
        f.next()
        tip = f.get_string()
        f.next()
        f.next()
        w += [title, tip]
        ctrls = []
        ctype = f.get_int()
        while f.type not in (ENDB, END):
            c = [ctype, f.get_string(), f.get_string(), f.get_bool(), f.get_int(), f.get_int(), f.get_int(), f.get_int(),
                 f.get_int() & 0xFFFFFFFF, f.get_bool(), f.get_bool(), f.get_bool(), f.get_bool()]
            c += [min(255, max(0, f.get_int())) for _ in range(3)]
            f.next()
            ct = f.get_string()
            f.next()
            f.next()
            ctip = f.get_string()
            f.next()
            c += [ct, ctip]
            ctrls.append(tuple(c))
            ctype = f.get_int()
        w.append(tuple(ctrls))
        wid = wnd_ids.get(define, -1)
        if wid in windows:
            warn['resdata: window id used twice %s' % define] += 1
        windows[define] = tuple(w)
        f.next()
        if f.type == END:
            break
    return windows


def read_sound(text, d, warn):
    f = TextFile(text, d, {}, warn)
    sounds = {}
    ident = f.get_int()
    raw = f.raw
    while f.type != END:
        sounds[raw] = (ident, f.get_string())
        ident = f.get_int()
        raw = f.raw
    return sounds


# ---------------------------------------------------------------- comparison helpers

def decode(data):
    if data[:2] == b'\xff\xfe':
        s = data[2:].decode('utf-16-le')
    elif data[:3] == b'\xef\xbb\xbf':
        s = data[3:].decode('utf-8')
    else:
        try:
            s = data.decode('utf-8')
        except UnicodeDecodeError:
            s = data.decode('cp949', 'replace')
    return s.replace('\r\n', '\n').replace('\r', '\n').replace('\n', '\r\n')     # git stores LF: ATools needs CRLF


def git_text(spec):
    return decode(subprocess.run(['git', '-C', REPO, 'show', spec], capture_output=True, check=True).stdout)


def out_text(out, name):
    with open(os.path.join(out, name), 'rb') as f:
        data = f.read()
    if data[:2] != b'\xff\xfe' and data[:3] != b'\xef\xbb\xbf':
        return data.decode('cp949', 'replace').replace('\r\n', '\n').replace('\n', '\r\n')
    return decode(data)


results = []


def compare(title, old, new, verbose, describe=None, limit=12):
    """old/new: dicts. Prints added / removed / changed keys; returns the counts."""
    removed = [k for k in old if k not in new]
    added = [k for k in new if k not in old]
    changed = [k for k in old if k in new and old[k] != new[k]]
    status = 'identical' if not (removed or added or changed) else 'differs'
    print('\n== %s: %s (old %d, new %d; removed %d, added %d, changed %d)' % (title, status, len(old), len(new), len(removed), len(added), len(changed)))
    n = len(removed) + len(added) + len(changed) if verbose else limit
    for k in removed[:n]:
        print('   - %s %s' % (k, describe(old[k]) if describe else old[k]))
    for k in added[:n]:
        print('   + %s %s' % (k, describe(new[k]) if describe else new[k]))
    for k in changed[:n]:
        print('   ~ %s\n       old %s\n       new %s' % (k, old[k], new[k]))
    results.append((title, status, len(removed), len(added), len(changed)))
    return removed, added, changed


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--out', default=os.path.join(REPO, 'Output', 'atools'))
    ap.add_argument('-v', '--verbose', action='store_true', help='list every difference (default: the first 12 of each kind)')
    a = ap.parse_args()
    out = os.path.abspath(a.out)
    v = a.verbose

    # Masquerade.prj: the files it names exist; the define set it loads
    prj = read_prj(out_text(out, 'Masquerade.prj'))
    missing = [p for _, p in prj[1:] if not os.path.exists(os.path.join(out, p))]
    old_prj = read_prj(git_text(LEGACY['prj'][0]))
    print('== Masquerade.prj: %d entries, missing files: %s' % (len(prj), missing or 'none'))
    print('   old keys %s' % sorted(collections.Counter(k for k, _ in old_prj).items()))
    print('   new keys %s' % sorted(collections.Counter(k for k, _ in prj).items()))
    results.append(('Masquerade.prj', 'ok' if not missing else 'missing files', 0, 0, len(missing)))

    defines = {}
    for k, p in prj:
        if k == 'define':
            load_define(out_text(out, p), defines)
    texts = {}
    for k, p in prj:
        if k == 'string':
            load_text(out_text(out, p), texts)
    print('   defines loaded: %d, texts loaded: %d' % (len(defines), len(texts)))

    # strings.txt against the catalog it was written from
    sys.path.insert(0, os.path.dirname(__file__))
    import importlib.util
    spec = importlib.util.spec_from_file_location('export_legacy', os.path.join(os.path.dirname(__file__), 'export-legacy.py'))
    ex = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(ex)
    catalog = {k: t.strip() for k, t in ex.read_catalog('English').items() if len(k) > 3 and k.startswith('IDS')}
    compare('strings.txt vs the catalog (IDS_ keys)', catalog, texts, v)

    # models
    for label, files, names in (('mdlObj.inc + mdlDyna.inc', LEGACY['model'], ['mdlObj.inc', 'mdlDyna.inc']),):
        wo, wn = collections.Counter(), collections.Counter()
        om, ot, nm, nt = {}, [], {}, []
        for s in files:
            read_models(git_text(s), defines, om, ot, wo)
        for n in names:
            read_models(out_text(out, n), defines, nm, nt, wn)
        compare(label + ': models (type, id) -> fields + motions', om, nm, v)
        compare(label + ': tree (type, folders, name, id)', collections.Counter(ot), collections.Counter(nt), v)
        common = set((t, i) for t, _, _, i in ot) & set((t, i) for t, _, _, i in nt)
        oo = [(t, f, i) for t, f, _, i in ot if (t, i) in common]
        no = [(t, f, i) for t, f, _, i in nt if (t, i) in common]
        print('   tree order (folders and order of the models both have): %s' % ('identical' if oo == no else 'differs'))
        report_warn(wo, wn)

    # terrain
    wo, wn = collections.Counter(), collections.Counter()
    ot, otree, ow = read_terrain(git_text(LEGACY['terrain'][0]), defines, wo)
    nt, ntree, nw = read_terrain(out_text(out, 'Terrain.inc'), defines, wn)
    compare('Terrain.inc: terrains id -> texture', ot, nt, v)
    compare('Terrain.inc: tree (folders, id)', collections.Counter(otree), collections.Counter(ntree), v)
    compare('Terrain.inc: water lists', dict(enumerate(ow)), dict(enumerate(nw)), v)
    report_warn(wo, wn)

    # propMover
    wo, wn = collections.Counter(), collections.Counter()
    om = read_prop_mover(git_text(LEGACY['propMover'][0]), defines, wo)
    nm = read_prop_mover(out_text(out, 'propMover.txt'), defines, wn)
    compare('propMover.txt: id -> (value, name, AI, belligerence, fly)', om, nm, v)
    report_warn(wo, wn)

    # propItem (the real Spec_Item.txt; the stale propItem.txt twin is shown for information)
    wn = collections.Counter()
    ni = read_prop_item(out_text(out, 'propItem.txt'), defines, wn)
    for key in ('propItem', 'propItemTwin'):
        wo = collections.Counter()
        oi = read_prop_item(git_text(LEGACY[key][0]), defines, wo)
        compare('propItem.txt vs %s: id -> (value, name, part)' % LEGACY[key][0], oi, ni, v)
        report_warn(wo, wn)

    # characters
    wo, wn = collections.Counter(), collections.Counter()
    oc, nc = {}, {}
    for s in LEGACY['character']:
        read_characters(git_text(s), defines, wo, oc)
    read_characters(out_text(out, 'character.inc'), defines, wn, nc)
    compare('character.inc: key -> (name, figure, equipment)', oc, nc, v)
    report_warn(wo, wn)

    # names resolve through strings.txt (what the WorldEditor shows)
    unresolved = [k for k, p in list(nm.items()) + list(ni.items()) if k and p[1] not in texts]
    print('\n== names of movers and items that do not resolve through strings.txt: %d %s' % (len(unresolved), unresolved[:10]))

    # GUIEditor: resData.h, WndStyle.h, resData.txt.txt, resData.inc
    wnd, _ = gui_load_define(out_text(out, 'resData.h'))
    gdef = {}
    load_define(out_text(out, 'WndStyle.h'), gdef)
    wo, wn = collections.Counter(), collections.Counter()
    otx = gui_load_text(git_text(LEGACY['restext'][0]))
    ntx = gui_load_text(out_text(out, 'resData.txt.txt'))
    ow = gui_load_script(git_text(LEGACY['resdata'][0]), gdef, wnd, otx, wo)
    nw = gui_load_script(out_text(out, 'resData.inc'), gdef, wnd, ntx, wn)
    compare('resData.inc: window -> fields, controls (v19 shape)', ow, nw, v)
    compare('resData.txt.txt: text id -> text', otx, ntx, v)
    # the text a control shows (an empty legacy text dropped from the catalog is no difference)
    def shown(ws, tx):
        d = {}
        for w in ws.values():
            d[(w[0], 'title')] = tx.get(w[8], '')
            d[(w[0], 'help')] = tx.get(w[9], '')
            for c in w[10]:
                d[(w[0], c[1], 'title')] = tx.get(c[16], '')
                d[(w[0], c[1], 'tooltip')] = tx.get(c[17], '')
        return d
    compare('resData: the text each window and control shows', shown(ow, otx), shown(nw, ntx), v)
    report_warn(wo, wn)

    # ModelEditor sound list
    sdef = {}
    load_define(out_text(out, 'defineSound.h'), sdef)
    wo, wn = collections.Counter(), collections.Counter()
    compare('Client/sound.inc: id -> file', read_sound(git_text(LEGACY['sound'][0]), sdef, wo),
            read_sound(out_text(out, os.path.join('Client', 'sound.inc')), sdef, wn), v)
    report_warn(wo, wn)

    print('\n== summary')
    for t, s, r, ad, c in results:
        print('   %-70s %-10s -%d +%d ~%d' % (t, s, r, ad, c))


def report_warn(wo, wn):
    """'X not found' (an id the define headers do not know) and parser warnings, old vs new."""
    if wo or wn:
        print('   parser notes old: %d %s' % (sum(wo.values()), wo.most_common(5)))
        print('   parser notes new: %d %s' % (sum(wn.values()), wn.most_common(5)))


if __name__ == '__main__':
    main()
