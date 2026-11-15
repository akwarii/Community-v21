"""Write the client texts the NPC exchange menus name but that have no text, generated from the exchange itself.

usage: py -3 -I scripts/data/exchange-texts.py [--write]

ItemData/NpcExchanges.toml names a text id (TID_) for the menu description, for every list entry and for the
success / failure message of each exchange. About 1,150 of them have no text in the catalog, so the client shows
empty list entries. The texts are generated in the wording of the existing ones:
  entry   "30,000 Happy Money : 1 Syila Hoverbike"
  success "As a reward, 1 Syila Hoverbike was added to your inventory."
  failure "You do not have 30,000 Happy Money. Check your items and try again when you have enough."
Item names come from the catalog (the name text of the item in Spec_Item.csv). Output: Text/English/textExchange.csv
(key,text,color), listed in the catalog index; a text written by hand in textClient.csv always wins (the generator
only writes ids no other table has). A text that would name an item without a name is left out. Without --write the counts and a sample are printed.
"""
import csv
import glob
import io
import os
import sys
import tomllib

sys.stdout.reconfigure(encoding='utf-8')
repo = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
res = os.path.join(repo, 'Data', 'Resource')
eng = os.path.join(res, 'Text', 'English')
OUT = 'textExchange.csv'
WHITE = ''		# the catalog default colour


def rows(path):
    text = open(path, encoding='utf-8-sig').read()
    lines = [l for l in text.split('\n') if l.strip() and not l.lstrip().startswith(('//', '#'))]
    return list(csv.reader(io.StringIO('\n'.join(lines))))


catalog = {}
for f in glob.glob(os.path.join(eng, '**', '*.csv'), recursive=True):
    if os.path.basename(f) in (OUT, 'index.csv'):
        continue
    for r in csv.reader(open(f, encoding='utf-8-sig')):
        if len(r) > 1 and r[0] not in ('key', 'file'):
            catalog[r[0]] = r[1]
spec = rows(os.path.join(res, 'ItemData', 'Spec_Item.csv'))
hdr = spec[0]
iid, iname = hdr.index('id'), hdr.index('name')
item_name = {r[iid]: catalog.get(r[iname], '') for r in spec[1:] if len(r) > iname}

missing_names = set()


def name(item):
    n = item_name.get(item, '')
    if not n:
        missing_names.add(item)
        return item
    return n


def items(lst):
    return ', '.join('%s %s' % (format(e.get('count', 1), ','), name(e['item'])) for e in lst)


def pay_text(pay):
    if len(pay) == 1:
        return items(pay)
    return 'one of ' + ' / '.join('%s %s' % (format(e.get('count', 1), ','), name(e['item'])) for e in pay)


menus = tomllib.load(open(os.path.join(res, 'ItemData', 'NpcExchanges.toml'), 'rb'))['menu']
out = {}


skipped = set()


def put(tid, text, entries=()):
    if not isinstance(tid, str) or tid in catalog or tid in out:   # -1 = no text id (TIDs still to be written)
        return
    if any(not item_name.get(e['item']) for e in entries):   # an item without a name: the text would show its id
        skipped.add(tid)
        return
    out[tid] = text


for m in menus:
    for i, tid in enumerate(m.get('description', [])):
        put(tid, 'Choose the exchange you want from the list.' if i == 0 else 'Make sure you have room in your inventory before you exchange.')
    for s in m.get('set', []):
        cond, pay = s.get('condition', []), s.get('pay', [])
        if s.get('kind') == 'enchant_move':
            entry = 'Move the refine of %s' % items(cond)
            ok = 'The refine was moved.'
        else:
            entry = '%s : %s' % (items(cond), pay_text(pay))
            ok = 'As a reward, %s was added to your inventory.' % (items(pay) if len(pay) == 1 else 'the item')
        put(s.get('text'), entry, cond + pay)
        res_ids = s.get('result', [])
        if len(res_ids) > 0:
            put(res_ids[0], ok, pay if len(pay) == 1 else ())
        if len(res_ids) > 1:
            put(res_ids[1], 'You do not have %s. Check your items and try again when you have enough.' % items(cond), cond)

print(len(out), 'texts generated;', len(skipped), 'left out because an item of the exchange has no name;',
      len(missing_names), 'items without a name:', sorted(missing_names)[:10])
for k in list(out)[:6]:
    print(' ', k, '=', out[k])
if '--write' in sys.argv:
    with open(os.path.join(eng, OUT), 'w', encoding='utf-8', newline='\n') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['key', 'text', 'color'])
        for k in sorted(out):
            w.writerow([k, out[k], WHITE])
    print('wrote Text/English/' + OUT)
