"""Convert an old brace script (`Name { numbers/symbols }`) to a Lua data file (`return { Name = { ... } }`).

usage: py -3 -I scripts/data/script2lua.py <in.script> <out.lua> <name>=<shape> [<name>=<shape> ...] [--scalar <name> ...]

shape:  list    one value per token:          Name = { 1, 2, 3 }
        rows    one row per line:             Name = { { "II_X", 1 }, { "II_Y", 2 } }
        keyed   `<key>` line + `{ rows }`:    Name = { [2] = { { ... } } }
`--scalar name` converts `name = value` (or `name value`) to `name = value,`.
Comments (`//`) become Lua comments, blank lines stay. Symbols (II_xxx, SEX_MALE ...) become strings: the loader resolves them
through the define*.h tables (FLLuaTable::Int). Only the shapes of the small keyed tables are handled; anything else raises.
"""
import re
import sys

NUM = re.compile(r'^-?\d+(\.\d+)?$')


def tok(t):
    return t if NUM.match(t) else '"%s"' % t.replace('"', '\\"')


def split(line):
    code, sep, comment = line.partition('//')
    return code.split(), (' -- ' + comment.strip()) if comment.strip() else ''


def main():
    args = sys.argv[1:]
    src, dst = args[0], args[1]
    shapes, scalars = {}, set()
    i = 2
    while i < len(args):
        if args[i] == '--scalar':
            scalars.add(args[i + 1])
            i += 2
        else:
            n, s = args[i].split('=')
            shapes[n] = s
            i += 1
    text = open(src, 'rb').read().decode('utf-8-sig').replace('\r', '')
    out = ['return {']
    lines = text.split('\n')
    n = 0
    block = None
    key = None
    depth = 0
    while n < len(lines):
        line = lines[n]
        n += 1
        stripped = line.strip()
        if block is None:
            if not stripped:
                out.append('')
                continue
            if stripped.startswith('//'):
                out.append('\t-- ' + stripped[2:].strip())
                continue
            toks, comment = split(line)
            if toks[0] in scalars:
                val = toks[-1]
                out.append('\t%s = %s,%s' % (toks[0], tok(val), comment))
                continue
            if toks[0] in shapes:
                block = toks[0]
                # the brace may follow on a later line
                while lines[n].strip() in ('',) or lines[n].strip().startswith('//'):
                    n += 1
                assert lines[n].strip().startswith('{'), 'expected { after ' + block
                n += 1
                out.append('\t%s = {%s' % (block, comment))
                depth = 1
                key = None
                continue
            raise SystemExit('unknown top level line: ' + line)
        shape = shapes[block]
        if not stripped:
            out.append('')
            continue
        if stripped.startswith('//'):
            out.append('\t' * (depth + 1) + '-- ' + stripped[2:].strip())
            continue
        toks, comment = split(line)
        if toks == ['}']:
            depth -= 1
            out.append('\t' * (depth + 1) + '},' + comment)
            if depth == 0:
                block = None
            continue
        if toks == ['{']:
            assert shape == 'keyed' and key is not None
            out.append('\t' * (depth + 1) + '[%s] = {%s' % (key[0], key[1]))
            key = None
            depth += 1
            continue
        if shape == 'keyed' and depth == 1:
            key = (toks[0], comment)
            continue
        ind = '\t' * (depth + 1)
        if shape == 'list':
            out.append(ind + ', '.join(tok(t) for t in toks) + ',' + comment)
        else:
            out.append(ind + '{ ' + ', '.join(tok(t) for t in toks) + ' },' + comment)
    out.append('}')
    open(dst, 'wb').write(('\n'.join(out) + '\n').encode('utf-8'))
    print('wrote', dst)


main()
