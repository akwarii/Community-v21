# Launcher

`Launcher.exe` is what players start: it brings the client folder up to date from a patch host, shows the news, edits
the graphics settings and starts `Neuz.exe`. Win32 C++ (WinHTTP, BCrypt SHA-256, toml++), static CRT, x64 build by
default (`build.ps1` copies it to `Client/`). It replaces the old `PatchClient_V2`, `Updater` and `ClientPatchList`.

## Publishing a client

1. Build (`build.ps1`), then make the package:

   ```
   py -3 -I scripts/data/make-manifest.py --out <folder> --base-url https://patch.example.com/flyff
   ```

   It copies the client files listed by `scripts/data/client-package.toml` (`Client/` and `Data/Resource/` merged into
   one folder; the player's `neuz.ini`, logs and other local files are left out) to `<folder>/files/`, writes
   `<folder>/manifest.txt` (`<sha256> <size> <path>` per file) and a `launcher.toml` for players that points at
   `--base-url`. Run it again after every build or data change: only changed files are copied. Review the exclude list
   before publishing: everything not excluded is downloadable by anyone; a new data file that only a server reads must be
   added to it.
2. Optional: put a `news.toml` in `<folder>`:

   ```toml
   [[news]]                       # newest first
   date = "2026-11-17"
   title = "Patch notes"
   text = """Several lines
   of text."""
   link = "https://example.com/patch-notes"   # optional, opened by the Open link button
   ```
3. Upload `<folder>` to any static HTTP(S) host (no server code needed; `Range` support lets interrupted downloads
   continue, gzip compression is used when the host offers it).
4. Players need only `Launcher.exe` and that `launcher.toml` in an empty folder: the first start downloads everything.

## What it does

- Downloads `manifest.txt`, compares every file (size, then SHA-256; `launcher.state` remembers the hash of files whose
  size and time did not change, so a normal start is quick) and downloads what differs, 4 files at a time, into
  `<file>.part`, checks the size and hash, then replaces the file. Files that are not in the manifest are never touched.
- **Check files** hashes everything again (repairs a file changed without a new time stamp).
- When the manifest has a different `Launcher.exe`, the launcher downloads it first, renames itself to
  `Launcher.old.exe`, starts the new one (which deletes the old one) and exits.
- Refuses to patch while the game runs (the `neuz` mutex of Neuz).
- **Graphics...** edits the graphics keys of `neuz.ini` in the game folder (resolution, full screen, texture, terrain and
  object detail, view distance, shadows; values as `Common/HwOption.cpp` reads them), keeping every other line.
- **Play** starts the game with the configured exe, working folder and arguments, then closes the launcher.

## launcher.toml

| Key | Default | Meaning |
|---|---|---|
| `[game] exe` | `Neuz.exe` | Game executable, relative to the launcher folder |
| `[game] working_dir` | `.` | Folder the game runs in (its data and `neuz.ini`), relative to the launcher folder |
| `[game] arguments` | empty | Command line arguments for the game |
| `[patch] base_url` | empty | URL of the package folder; empty: no patching |
| `[news] url` | empty | URL of `news.toml`; empty: no news |
| `[window] title` | `Flyff` | Window title |

The development copy (`launcher.toml` here, copied to `Client/` by `build.ps1` when missing) runs `Client/Neuz.exe` in
`Data/Resource` without patching.
