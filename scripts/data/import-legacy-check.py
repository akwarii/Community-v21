"""Proof of import-legacy.py: export, save the way the ATools editors save, import into a copy of the data, compare.

usage: py -3 -I scripts/data/import-legacy-check.py [--assets DIR] [--keep DIR] [-v]

The GUIEditor (GUIEditor/DataManager.cpp: _loadDefine/_loadText/_loadScript, Save, AddNewWindow, GetNewText,
GetControlID, SetText, RemoveControl, RemoveWindow) and the world text part of the WorldEditor (Common/WorldFile.cpp
_loadTxtTxtFile, the region titles of _loadRgnFile/CRegion::ReadRegion, _setRegionTexts, _saveTxtTxtFile) are emulated
statement by statement, with the tokenizer port of export-legacy-check.py. Scenarios, each on a fresh copy of
Data/Resource (without Assets):

  A  GUIEditor: load the export and save it without edits; import. The copy must be byte-identical to the data.
  B  GUIEditor: load, edit (resize a window, retext and move a control, add a control with a new id and new texts,
     remove a control, add a window, remove a window), save, import. Closure: export the copy again and load it: the
     editor must hold exactly what it held when it saved. The file differences are listed.
  C  WorldEditor: for each world of the asset folder (--assets, default Data/Resource/Assets) with a .rgn: load the
     exported texts and the .rgn region keys, save (renumbering), import. Closure: every region's title and description
     read through the saved keys and the imported catalog is the text it had before. Worlds whose keys the save renames
     and worlds whose new keys collide (the import stops for them) are listed.

Exit code 1 when a scenario fails.
"""
import argparse
import filecmp
import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unicodedata

sys.stdout.reconfigure(encoding='utf-8')
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..'))
RES = os.path.join(REPO, 'Data', 'Resource')

spec = importlib.util.spec_from_file_location('elc', os.path.join(HERE, 'export-legacy-check.py'))
elc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(elc)
TextFile, END, ENDB = elc.TextFile, elc.END, elc.ENDB


def read(path):
    with open(path, 'rb') as f:
        return elc.decode(f.read())


def run(script, *args):
    r = subprocess.run([sys.executable, '-I', os.path.join(HERE, script)] + list(args), capture_output=True, text=True,
                       encoding='utf-8')
    if r.returncode != 0:
        print(r.stdout + r.stderr)
        raise SystemExit('%s failed' % script)
    return r.stdout


# ---------------------------------------------------------------- GUIEditor emulation

WTYPES = ['WTYPE_BASE', 'WTYPE_BUTTON', 'WTYPE_LISTBOX', 'WTYPE_LISTCTRL', 'WTYPE_STATIC', 'WTYPE_COMBOBOX',
          'WTYPE_SCROLLBAR', 'WTYPE_EDITCTRL', 'WTYPE_TREECTRL', 'WTYPE_TABCTRL', 'WTYPE_CUSTOM', 'WTYPE_MENU', 'WTYPE_TEXT']


class Gui:
    """CDataManager: m_windowIDs, m_newWindowIDs, m_controlIDs, m_texts, m_newTexts, m_windows (QMaps)."""

    def __init__(self, folder):
        self.style = {}
        elc.load_define(read(os.path.join(folder, 'WndStyle.h')), self.style)
        self.wtype_name = {self.style[n]: n for n in WTYPES if n in self.style}
        self.window_ids, self.control_ids = elc.gui_load_define(read(os.path.join(folder, 'resData.h')))
        self.new_window_ids = {}
        self.texts = elc.gui_load_text(read(os.path.join(folder, 'resData.txt.txt')))
        self.new_texts = {}
        self.windows = {}
        self._load_script(read(os.path.join(folder, 'resData.inc')))

    def _text(self, f):
        tid = f.get_string()
        if not tid.startswith('IDS'):
            return tid, ''
        return self.texts.setdefault(tid, ''), tid          # QMap::operator[] inserts the missing key

    def _load_script(self, text):
        f = TextFile(text, self.style, {})
        f.next()
        while True:
            w = {'define': f.token}
            w['ID'] = self.window_ids.get(w['define'], -1)
            w['texture'] = f.get_string()
            w['icon'] = f.get_string()
            w['tiles'] = f.get_bool()
            w['width'] = f.get_int()
            w['height'] = f.get_int()
            w['flags'] = f.get_int()
            w['format'] = f.get_int()
            f.next()
            w['title'], w['titleID'] = self._text(f)
            f.next()
            f.next()
            w['tooltip'], w['tooltipID'] = self._text(f)
            f.next()
            f.next()
            w['controls'] = []
            ctype = f.get_int()
            while f.type != ENDB:
                c = {'type': ctype, 'define': f.get_string()}
                c['ID'] = self.control_ids.get(c['define'], -1)
                c['texture'] = f.get_string()
                c['tiles'] = f.get_bool()
                c['rect'] = [f.get_int(), f.get_int(), f.get_int(), f.get_int()]
                c['flags'] = f.get_int()
                c['visible'] = f.get_bool()
                c['group'] = f.get_bool()
                c['disabled'] = f.get_bool()
                c['tabStop'] = f.get_bool()
                c['color'] = [min(255, max(0, f.get_int())) for _ in range(3)]
                f.next()
                c['text'], c['textID'] = self._text(f)
                f.next()
                f.next()
                c['tooltip'], c['tooltipID'] = self._text(f)
                f.next()
                w['controls'].append(c)
                ctype = f.get_int()
            self.windows[w['ID']] = w
            f.next()
            if f.type == END:
                break
        for w in self.windows.values():
            if not w['titleID']:
                w['titleID'] = self.get_new_text(w['title'])
            if not w['tooltipID']:
                w['tooltipID'] = self.get_new_text(w['tooltip'])
            for c in w['controls']:
                if not c['textID']:
                    c['textID'] = self.get_new_text(c['text'])
                if not c['tooltipID']:
                    c['tooltipID'] = self.get_new_text(c['tooltip'])

    # the editing calls of CDataManager
    def get_new_text(self, text):
        n = 0
        for k in list(self.texts) + list(self.new_texts):
            v, ok = elc.qt_to_int(k[-6:])
            n = max(n, v)
        key = 'IDS_RESDATA_INC_%06d' % (n + 1)
        self.new_texts[key] = text
        return key

    def set_text(self, key, text):
        if key in self.texts:
            self.texts[key] = text
        elif key in self.new_texts:
            self.new_texts[key] = text

    def get_control_id(self, define):
        if define not in self.control_ids:
            self.control_ids[define] = max(self.control_ids.values(), default=0) + 1
        return self.control_ids[define]

    def get_new_window_id(self):
        return max(list(self.window_ids.values()) + list(self.new_window_ids.values()), default=0) + 1

    def add_new_window(self, name, wid):
        self.new_window_ids[name] = wid
        w = {'ID': wid, 'define': name, 'format': 26, 'width': 320,                 # D3DFMT_A4R4G4B4 = 26
             'flags': 0x00010000 | 0x00400000 | 0x02000000,     # WBS_MOVE | WBS_SOUND | WBS_CAPTION (compiled-in values)
             'height': 320, 'texture': 'WndTile00.tga', 'icon': '', 'tiles': True, 'title': 'Nouvelle fenêtre',
             'tooltip': '', 'controls': []}
        w['titleID'] = self.get_new_text(w['title'])
        w['tooltipID'] = self.get_new_text(w['tooltip'])
        self.windows[wid] = w

    def remove_text(self, key):
        self.new_texts.pop(key, None)

    def remove_control(self, wid, cid):
        w = self.windows[wid]
        for c in [c for c in w['controls'] if c['ID'] == cid]:
            self.remove_text(c['textID'])
            self.remove_text(c['tooltipID'])
            w['controls'].remove(c)

    def remove_window(self, wid):
        w = self.windows.pop(wid)
        for c in w['controls']:
            self.remove_text(c['textID'])
            self.remove_text(c['tooltipID'])
        self.remove_text(w['titleID'])
        self.remove_text(w['tooltipID'])
        self.new_window_ids.pop(w['define'], None)

    # CDataManager::Save
    def save(self, folder):
        os.makedirs(folder, exist_ok=True)
        L = []
        L.append('// window resource script')
        for wid in sorted(self.windows):
            w = self.windows[wid]
            L.append('%s "%s" "%s" %d %d %d %s %d' % (w['define'], w['texture'], w['icon'], 1 if w['tiles'] else 0,
                                                      w['width'], w['height'], qt_hex(w['flags']), w['format']))
            L += ['{', '// Title String', w['titleID'], '}', '{', '// ToolTip', w['tooltipID'], '}', '{']
            for c in w['controls']:
                L.append('    %s %s "%s" %d %d %d %d %d %s %d %d %d %d %d %d %d' % (
                    self.wtype_name.get(c['type'], 'WTYPE_CUSTOM'), c['define'], c['texture'], 1 if c['tiles'] else 0,
                    *c['rect'], qt_hex(c['flags']), c['visible'], c['group'], c['disabled'], c['tabStop'], *c['color']))
                L += ['    {', '    // Title String', '    ' + c['textID'], '    }',
                      '    {', '    // ToolTip', '    ' + c['tooltipID'], '    }']
            L += ['', '}']
        qt_write(os.path.join(folder, 'resData.inc'), '\n'.join(L) + '\n', 'utf-16')
        items = sorted(self.texts.items()) + sorted(self.new_texts.items())
        qt_write(os.path.join(folder, 'resData.txt.txt'), '\n'.join('%s\t%s' % kv for kv in items), 'utf-16')
        sp = ' ' * 13
        H = ['#ifndef __RESOURCE_H', '#define __RESORUCE_H', '', '// Applet Id']
        H += ['#define %s%s%d' % (k, sp, v) for k, v in sorted(self.window_ids.items())]
        H += ['#define %s%s%d' % (k, sp, v) for k, v in sorted(self.new_window_ids.items())]
        H += ['', '// Control Id']
        H += ['#define %s%s%d' % (k, sp, v) for k, v in sorted(self.control_ids.items())]
        H += ['', '#endif']
        qt_write(os.path.join(folder, 'resData.h'), '\n'.join(H) + '\n', 'utf-8')

    def model(self):
        """What the editor shows, keyed by window name (ids, texts resolved, values as held)."""
        allt = dict(self.texts)
        allt.update(self.new_texts)
        m = {}
        for w in self.windows.values():
            m[w['define']] = (
                w['texture'], w['icon'], w['tiles'], w['width'], w['height'], w['flags'] & 0xFFFFFFFF, w['format'],
                w['titleID'], allt.get(w['titleID']), w['tooltipID'], allt.get(w['tooltipID']),
                tuple((c['type'], c['define'], c['texture'], c['tiles'], tuple(c['rect']), c['flags'] & 0xFFFFFFFF,
                       c['visible'], c['group'], c['disabled'], c['tabStop'], tuple(c['color']), c['textID'],
                       allt.get(c['textID']), c['tooltipID'], allt.get(c['tooltipID'])) for c in w['controls']))
        ids = dict(self.window_ids)
        ids.update(self.new_window_ids)
        return m, ids, dict(self.control_ids)


def qt_hex(v):
    """QTextStream << hex << "0x" << int: a negative int is written as 0x-<hex of its magnitude>."""
    return '0x-%x' % -v if v < 0 else '0x%x' % v


def qt_write(path, text, codec):
    """QFile Text mode (\\n -> \\r\\n), UTF-16LE with the BOM written by hand, or UTF-8 without BOM."""
    text = text.replace('\n', '\r\n')
    data = (b'\xff\xfe' + text.encode('utf-16-le')) if codec == 'utf-16' else text.encode('utf-8')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data)


# ---------------------------------------------------------------- WorldEditor emulation (region texts only)

RGN_TOKEN = re.compile(r'"[^"\r\n]*"|[^\s]+')


def rgn_regions(text):
    """[(title key or '', desc key or '')] of the region3 records in file order (CRegion::ReadRegion)."""
    text = re.sub(r'//[^\n]*', '', text)
    toks = RGN_TOKEN.findall(text)
    out = []
    i = 0
    while i < len(toks):
        if toks[i] != 'region3':
            i += 1
            continue
        j = i + 32                      # region3, type and the 30 fields of ReadRegion
        if toks[j] != 'title':
            raise SystemExit('rgn: "title" expected after region3 fields, got %r' % toks[j])
        title = desc = ''
        if toks[j + 1] != '0':
            title = toks[j + 3]
            j += 5
        else:
            j += 2
        if toks[j] != 'desc':
            raise SystemExit('rgn: "desc" expected, got %r' % toks[j])
        if toks[j + 1] != '0':
            desc = toks[j + 3]
            j += 5
        else:
            j += 2
        out.append((title, desc))
        i = j
    return out


def world_prefix(name):
    """CWorld::_setRegionTexts: upper case, spaces -> _, NFD, then everything but letters, spaces and _ removed."""
    pre = unicodedata.normalize('NFD', name.upper().replace(' ', '_'))
    pre = re.sub(r'[^a-zA-Z\s_]', '', pre)
    return 'IDS_' + pre + '_WLD_'


def world_load_texts(path):
    texts = {}
    if not os.path.exists(path):
        return texts
    f = TextFile(read(path), {}, {})
    f.next(False)
    while f.type != END:
        ident = f.token
        if len(ident) <= 9 or not ident.startswith('IDS'):
            f.next(False)
            continue
        texts[ident] = f.get_line()
        f.next(False)
    return texts


def world_save(name, regions, texts):
    """-> (saved texts in QMap order, [(title key, desc key)] as the saved .rgn names them, regions that lost a text)."""
    pre = world_prefix(name)
    new, keys, lost = {}, [], []
    n = 0
    for title_key, desc_key in regions:
        out = []
        for k in (title_key, desc_key):
            t = texts.get(k, '') if k else ''
            if t:
                nk = pre + '%06d' % n
                new[nk] = t
                n += 1
                out.append(nk)
            else:
                if k:
                    lost.append(k)
                out.append('')
        keys.append(tuple(out))
    return dict(sorted(new.items())), keys, lost


# ---------------------------------------------------------------- scenarios

def fresh_copy(base):
    dst = os.path.join(base, 'res')
    if os.path.exists(dst):
        shutil.rmtree(dst)
    shutil.copytree(RES, dst, ignore=lambda d, names: ['Assets'] if os.path.samefile(d, RES) else [])
    return dst


def diff_dirs(a, b):
    out = []
    for root, _, files in os.walk(b):
        for fn in files:
            pb = os.path.join(root, fn)
            rel = os.path.relpath(pb, b)
            pa = os.path.join(a, rel)
            if not os.path.exists(pa):
                out.append(('added', rel))
            elif not filecmp.cmp(pa, pb, shallow=False):
                out.append(('changed', rel))
    for root, dirs, files in os.walk(a):
        if os.path.samefile(root, a) and 'Assets' in dirs:
            dirs.remove('Assets')
        for fn in files:
            rel = os.path.relpath(os.path.join(root, fn), a)
            if not os.path.exists(os.path.join(b, rel)):
                out.append(('removed', rel))
    return out


def git_diff(a, b, rel):
    r = subprocess.run(['git', 'diff', '--no-index', '--no-color', '-U0', os.path.join(a, rel), os.path.join(b, rel)],
                       capture_output=True, text=True, encoding='utf-8')
    return [l for l in r.stdout.splitlines() if l[:1] in '+-' and not l.startswith(('+++', '---'))]


def scenario_a(base):
    res = fresh_copy(base)
    exp = os.path.join(base, 'expA')
    run('export-legacy.py', '--out', exp, '--res', res)
    gui = Gui(exp)
    saved = os.path.join(base, 'savedA')
    gui.save(saved)
    print(run('import-legacy.py', '--from', saved, '--res', res).rstrip())
    d = diff_dirs(RES, res)
    print('A  GUIEditor save without edits: %s' % ('copy identical to the data' if not d else 'DIFFERENCES %s' % d))
    return not d


def scenario_b(base, verbose):
    res = fresh_copy(base)
    exp = os.path.join(base, 'expB')
    run('export-legacy.py', '--out', exp, '--res', res)
    gui = Gui(exp)
    ids = sorted(gui.windows)
    w1 = gui.windows[ids[0]]
    w1['width'] += 16                                               # resize a window
    w2 = next(gui.windows[i] for i in ids if len(gui.windows[i]['controls']) >= 3)
    c = w2['controls'][0]
    gui.set_text(c['textID'], 'Import test: changed text')          # retext a control
    c['rect'] = [v + 5 for v in c['rect']]                          # and move it
    removed_ctrl = w2['controls'][1]['define']
    gui.remove_control(w2['ID'], w2['controls'][1]['ID'])           # remove a control
    nc = {'type': gui.style['WTYPE_BUTTON'], 'define': 'WIDC_IMPORT_TEST', 'texture': 'ButtNormal01.tga', 'tiles': False,
          'rect': [10, 10, 90, 30], 'flags': 0x220000, 'visible': True, 'group': False, 'disabled': False,
          'tabStop': True, 'color': [10, 20, 30]}
    nc['ID'] = gui.get_control_id(nc['define'])
    nc['text'] = 'Import test: new control'
    nc['textID'] = gui.get_new_text(nc['text'])
    nc['tooltip'] = ''
    nc['tooltipID'] = gui.get_new_text('')
    w2['controls'].append(nc)                                       # add a control (new id, new texts)
    gui.add_new_window('APP_IMPORT_TEST', gui.get_new_window_id())  # add a window
    gone = gui.windows[ids[-1]]['define']
    gui.remove_window(ids[-1])                                      # remove a window
    before = gui.model()
    saved = os.path.join(base, 'savedB')
    gui.save(saved)
    print(run('import-legacy.py', '--from', saved, '--res', res).rstrip())
    exp2 = os.path.join(base, 'expB2')
    run('export-legacy.py', '--out', exp2, '--res', res)
    after = Gui(exp2).model()
    ok = True
    names = ['windows', 'window ids', 'control ids']
    for i in range(3):
        a, b = before[i], after[i]
        if i == 0:
            b = {k: v for k, v in b.items()}
        bad = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
        if i == 1:
            bad = [k for k in bad if not (k == gone)]       # the removed window keeps its id (RemoveWindow keeps loaded ids)
        if bad:
            ok = False
            print('B  closure: %s differ: %s' % (names[i], bad[:10]))
            for k in bad[:3]:
                print('     editor  ', a.get(k))
                print('     reloaded', b.get(k))
    d = diff_dirs(RES, res)
    print('B  GUIEditor edits (%s resized, %s retexted+moved, %s removed, WIDC_IMPORT_TEST added, APP_IMPORT_TEST added, '
          '%s removed): closure %s; files changed: %s' % (w1['define'], c['define'], removed_ctrl, gone,
                                                         'exact' if ok else 'FAILED', ', '.join(r for _, r in d)))
    for _, rel in d:
        lines = git_diff(RES, res, rel)
        shown = lines if verbose else lines[:12]
        print('   %s: %d lines' % (rel.replace('\\', '/'), len(lines)))
        for l in shown:
            print('     ' + l[:150])
    return ok


def scenario_c(base, assets, verbose):
    world_root = os.path.join(assets, 'World')
    if not os.path.isdir(world_root):
        print('C  WorldEditor: no %s, skipped' % world_root)
        return True
    res = fresh_copy(base)
    exp = os.path.join(base, 'expC')
    run('export-legacy.py', '--out', exp, '--res', res)
    ok = True
    unchanged, renamed, stopped, lost_all = [], [], [], []
    checks = {}
    for name in sorted(os.listdir(world_root)):
        rgn = os.path.join(world_root, name, name + '.rgn')
        if not os.path.exists(rgn):
            continue
        regions = rgn_regions(read(rgn))
        texts = world_load_texts(os.path.join(exp, 'World', name, name + '.txt.txt'))
        new, keys, lost = world_save(name, regions, texts)
        if lost:
            lost_all.append((name, len(lost)))
        if not new and not texts:
            continue
        src = os.path.join(base, 'savedC', name)
        qt_write(os.path.join(src, 'World', name, name + '.txt.txt'), '\n'.join('%s\t%s' % kv for kv in new.items()) + '\n',
                 'utf-16')
        out = run('import-legacy.py', '--from', src, '--res', res)
        if 'import stopped' in out:
            stopped.append((name, out.strip().splitlines()[-1]))
            continue
        (renamed if list(new) != list(texts) else unchanged).append(name)
        checks[name] = (regions, texts, keys)
    # closure: read every region through the saved keys and the imported catalog
    for name, (regions, texts, keys) in checks.items():
        cat = {}
        p = os.path.join(res, 'Text', 'English', 'World', name + '.csv')
        if os.path.exists(p):
            import csv
            with open(p, encoding='utf-8') as f:
                for r in list(csv.reader(f))[1:]:
                    cat[r[0]] = r[1]
        for (t0, d0), (t1, d1) in zip(regions, keys):
            for k0, k1 in ((t0, t1), (d0, d1)):
                want = texts.get(k0, '').strip() if k0 else ''
                got = cat.get(k1, '').strip() if k1 else ''
                if want != got:
                    ok = False
                    print('C  closure %s: %s %r -> %s %r' % (name, k0, want, k1, got))
    print('C  WorldEditor saves of %d worlds with texts: closure %s; keys kept %d (%s); keys renamed by the save %d (%s)'
          % (len(checks) + len(stopped), 'exact' if ok else 'FAILED', len(unchanged), ', '.join(unchanged),
             len(renamed), ', '.join(renamed)))
    for name, why in stopped:
        print('   import stopped for %s: %s' % (name, why))
    if lost_all:
        print('   regions whose key has no text (the save writes them without one, as before): %s'
              % ', '.join('%s %d' % x for x in lost_all))
    if verbose:
        for _, rel in diff_dirs(RES, res):
            print('   changed %s' % rel)
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--assets', default=os.path.join(RES, 'Assets'))
    ap.add_argument('--keep', help='work folder to keep (default: a temporary folder, removed)')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    base = os.path.abspath(a.keep) if a.keep else tempfile.mkdtemp(prefix='import-legacy-check-')
    os.makedirs(base, exist_ok=True)
    try:
        ok = scenario_a(base)
        print()
        ok = scenario_b(base, a.v) and ok
        print()
        ok = scenario_c(base, a.assets, a.v) and ok
    finally:
        if not a.keep:
            shutil.rmtree(base, ignore_errors=True)
    print('\n' + ('all scenarios passed' if ok else 'FAILED'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
