"""Builds the client package the launcher patches from: <out>/manifest.txt, <out>/files/<path> and <out>/launcher.toml.

Usage: py -3 -I scripts/data/make-manifest.py --out <folder> [--base-url URL] [--news-url URL] [--config FILE]

The files listed by scripts/data/client-package.toml (Client/ and Data/Resource/ by default) are copied to <out>/files/
with their path inside the package; the manifest lists each with its SHA-256 and size. Upload the whole <out> folder
to any static HTTP(S) host and put its URL in --base-url: the launcher reads <base_url>/manifest.txt and downloads
<base_url>/files/<path>. Run it again after a build or a data change: only changed files are copied; files that left
the package are removed from <out>/files. Hashes are cached in <out>/.hashcache (path, size, mtime).

manifest.txt (UTF-8, LF):
    # comment lines
    version <n>                    format version (1)
    <sha256 hex> <size> <path>     one line per file, path relative to the package root, '/' separated, may hold spaces
"""
import argparse, fnmatch, hashlib, json, os, shutil, sys, tomllib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FORMAT_VERSION = 1


def excluded(rel, patterns):
    for p in patterns:
        if p.endswith('/'):
            if rel == p[:-1] or rel.startswith(p) or ('/' + p) in ('/' + rel):
                return True
        elif fnmatch.fnmatchcase(rel.lower(), p.lower()) or fnmatch.fnmatchcase(rel.rsplit('/', 1)[-1].lower(), p.lower()):
            return True
    return False


def collect(config):
    files = {}  # package path -> source path
    for src in config['source']:
        base = os.path.join(ROOT, src['from'])
        if not os.path.isdir(base):
            sys.exit(f'source folder not found: {base}')
        to = src.get('to', '').strip('/')
        patterns = src.get('exclude', [])
        for dirpath, dirnames, filenames in os.walk(base):
            reldir = os.path.relpath(dirpath, base).replace(os.sep, '/')
            reldir = '' if reldir == '.' else reldir
            dirnames[:] = [d for d in dirnames if not excluded(f'{reldir}/{d}/'.lstrip('/'), patterns)]
            for name in filenames:
                rel = f'{reldir}/{name}'.lstrip('/')
                if excluded(rel, patterns):
                    continue
                path = f'{to}/{rel}'.lstrip('/')
                key = path.lower()
                if key in files:
                    sys.exit(f'two sources give the package path {path}: {files[key][1]} and {os.path.join(dirpath, name)}')
                files[key] = (path, os.path.join(dirpath, name))
    return sorted(files.values(), key=lambda e: e[0].lower())


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest()


def launcher_toml(base_url, news_url):
    return (
        '# Written by scripts/data/make-manifest.py. The launcher reads it from its own folder.\n'
        '[game]\n'
        'exe = "Neuz.exe"\n'
        'working_dir = "."\n'
        'arguments = ""\n'
        '\n'
        '[patch]\n'
        f'base_url = {json.dumps(base_url)}\n'
        '\n'
        '[news]\n'
        f'url = {json.dumps(news_url)}\n'
    )


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True, help='package folder (created; reused on the next run)')
    ap.add_argument('--base-url', default='', help='URL the package folder is served from')
    ap.add_argument('--news-url', default='', help='URL of the news file (default: <base-url>/news.toml)')
    ap.add_argument('--config', default=os.path.join(ROOT, 'scripts', 'data', 'client-package.toml'))
    args = ap.parse_args()

    with open(args.config, 'rb') as f:
        config = tomllib.load(f)
    base_url = args.base_url.rstrip('/')
    news_url = args.news_url or (base_url + '/news.toml' if base_url else '')

    out = os.path.abspath(args.out)
    files_dir = os.path.join(out, 'files')
    os.makedirs(files_dir, exist_ok=True)

    # launcher.toml is part of the package (the operator can move the host by publishing a new one)
    gen_dir = os.path.join(out, 'generated')
    os.makedirs(gen_dir, exist_ok=True)
    gen_toml = os.path.join(gen_dir, 'launcher.toml')
    content = launcher_toml(base_url, news_url).encode('utf-8')
    try:
        unchanged = open(gen_toml, 'rb').read() == content
    except OSError:
        unchanged = False
    if not unchanged:  # rewritten only when it changes (its time stamp decides whether it is copied again)
        with open(gen_toml, 'wb') as f:
            f.write(content)

    entries = collect(config) + [('launcher.toml', gen_toml)]

    cache_path = os.path.join(out, '.hashcache')
    try:
        with open(cache_path, encoding='utf-8') as f:
            cache = json.load(f)
    except (OSError, ValueError):
        cache = {}
    new_cache = {}

    lines = ['# Flyff client manifest, written by scripts/data/make-manifest.py', f'version {FORMAT_VERSION}']
    copied = total = 0
    for path, src in entries:
        st = os.stat(src)
        key = f'{st.st_size}:{st.st_mtime_ns}'
        cached = cache.get(path)
        digest = cached[1] if cached and cached[0] == key else sha256(src)
        new_cache[path] = [key, digest]
        dst = os.path.join(files_dir, *path.split('/'))
        if not (cached and cached[0] == key and os.path.isfile(dst) and os.path.getsize(dst) == st.st_size):
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy2(src, dst)
            copied += 1
        lines.append(f'{digest} {st.st_size} {path}')
        total += st.st_size

    # files that left the package
    keep = {os.path.normcase(os.path.join(files_dir, *p.split('/'))) for p, _ in entries}
    removed = 0
    for dirpath, _, filenames in os.walk(files_dir, topdown=False):
        for name in filenames:
            p = os.path.join(dirpath, name)
            if os.path.normcase(p) not in keep:
                os.remove(p)
                removed += 1
        if dirpath != files_dir and not os.listdir(dirpath):
            os.rmdir(dirpath)

    tmp = os.path.join(out, 'manifest.txt.tmp')
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    os.replace(tmp, os.path.join(out, 'manifest.txt'))
    with open(cache_path, 'w', encoding='utf-8') as f:
        json.dump(new_cache, f)

    print(f'{len(entries)} files, {total / 1048576:.1f} MB; {copied} copied, {removed} removed -> {out}')
    if not base_url:
        print('note: no --base-url: launcher.toml has an empty base_url, the launcher will not patch')


if __name__ == '__main__':
    main()
