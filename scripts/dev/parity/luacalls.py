"""Parity helper for Lua -> CSV/TOML conversions: reads the top level function calls of a data Lua script: [(name, [args])], comments removed.
An argument is a str (quoted), int/float, bool, or the raw text of anything else (MIN(10), ATK_MELEE)."""
import re

def strip_comments(t):
    t = re.sub(r'--\[(=*)\[.*?\]\1\]', '', t, flags=re.S)
    out = []
    for line in t.split('\n'):
        # a -- outside a string starts a comment
        q, i = None, 0
        while i < len(line):
            c = line[i]
            if q:
                if c == '\\':
                    i += 1
                elif c == q:
                    q = None
            elif c in '"\'':
                q = c
            elif line.startswith('--', i):
                line = line[:i]
                break
            i += 1
        out.append(line)
    return '\n'.join(out)

def split_args(s):
    args, depth, cur, q = [], 0, '', None
    for c in s:
        if q:
            cur += c
            if c == q:
                q = None
            continue
        if c in '"\'':
            q = c
        elif c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif c == ',' and depth == 0:
            args.append(cur.strip())
            cur = ''
            continue
        cur += c
    if cur.strip():
        args.append(cur.strip())
    return [value(a) for a in args]

def value(a):
    if len(a) >= 2 and a[0] == a[-1] and a[0] in '"\'':
        return a[1:-1]
    if a in ('true', 'false'):
        return a == 'true'
    if re.fullmatch(r'-?\d+', a):
        return int(a)
    if re.fullmatch(r'-?\d*\.\d+(e-?\d+)?', a):
        return float(a)
    return a

def calls(path, names=None):
    t = strip_comments(open(path, encoding='latin-1').read())
    res = []
    i = 0
    pat = re.compile(r'(?m)^\s*([A-Za-z_]\w*)\s*\(')
    while True:
        m = pat.search(t, i)
        if not m:
            break
        depth, j = 1, m.end()
        while depth:
            if t[j] == '(':
                depth += 1
            elif t[j] == ')':
                depth -= 1
            j += 1
        name = m.group(1)
        if names is None or name in names:
            res.append((name, split_args(t[m.end():j - 1])))
        i = j
    return res
