"""Compares two parity dumps (before/after a data migration): the lines as a multiset, CR stripped, order ignored.
Usage: py -3 -I compare_dumps.py <before.txt> <after.txt> [--show N]
Prints the counts and up to N (default 20) lines found only before and only after; exit code 1 when they differ.
A dump cut off by a killed process can end with a few lines of the last table: check those by hand."""
import argparse
import collections
import sys


def lines(path):
    with open(path, 'rb') as f:
        data = f.read().replace(b'\r', b'')
    return collections.Counter(data.decode('utf-8', 'surrogateescape').split('\n')) - collections.Counter({'': 10 ** 9})


def main():
    sys.stdout.reconfigure(encoding='utf-8', errors='backslashreplace')
    ap = argparse.ArgumentParser()
    ap.add_argument('before')
    ap.add_argument('after')
    ap.add_argument('--show', type=int, default=20)
    a = ap.parse_args()
    b, c = lines(a.before), lines(a.after)
    only_b, only_a = b - c, c - b
    print('before %d lines, after %d lines, only before %d, only after %d' % (
        sum(b.values()), sum(c.values()), sum(only_b.values()), sum(only_a.values())))
    for title, d in (('only before', only_b), ('only after', only_a)):
        for line in sorted(d.elements())[:a.show]:
            print('%s: %s' % (title, line))
    print('SAME' if not only_b and not only_a else 'DIFFERENT')
    return 0 if not only_b and not only_a else 1


if __name__ == '__main__':
    sys.exit(main())
