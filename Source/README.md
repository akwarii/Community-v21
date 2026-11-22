# Source layout

Build everything with `build.ps1` at the repo root (libraries -> servers + client -> WorldDialog).
Solutions actually used: `LibrarySource/library80.sln`, `GameSource/all/all80.sln`, `GameSource/WorldDialog/WorldDialog80.sln`.

## LibrarySource — static/shared libraries
`common`, `crypto`, `dump`, `logging` (the log macros, written by spdlog from `ThirdParty/spdlog`), `memory`, `network`, `thread`, `ui` (the message loop and status text of the server windows),
`bugtrap` (wrapper of the prebuilt BugTrap in
`ThirdParty/BugTrap`, linked but not installed today).

## GameSource — game code
| Folder | Role |
|---|---|
| `AccountServer`, `Certifier`, `DatabaseServer`, `CoreServer`, `LoginServer`, `CacheServer`, `WorldServer` | Server executables, numbered 1–7 in start order |
| `Neuz` | Game client |
| `Launcher` | Player launcher and patcher (`Launcher.exe`, see `Launcher/README.md`) |
| `WorldDialog` | DLL loaded by the World server (NPC dialog) |
| `Common`, `CommonDefine`, `AIInterface`, `Database`, `Network` | Code shared by servers and client |
| `Interface`, `DirectX`, `Multimedia` | Client-only UI, rendering, sound |
| `UnhandledException` | Crash handling |
| `all` | Aggregate solution and `Dekane.hpp` (global config/includes) |

## ToolSource — content editors, patch and support tools
`ATools/` holds the content editors: [ATools](https://github.com/Trobiun/ATools) (WorldEditor, ModelEditor, SfxEditor,
GUIEditor, GUIEditor_v19, ResEditor), which replaces the old Beast, Cola, SfxEditor and Daisy; Miranda (the text/item property
editor) has no replacement, the data is plain CSV/TOML now. It is an unmodified copy of upstream commit `36a3433` (2026-08-29),
public domain (`ATools/LICENSE`); line endings normalised to LF like the rest of the repository. Build it with its own
`ATools.sln`: Visual Studio 2019 or later, Qt 5.13.1 with the Qt VS add-in, the DirectX SDK and Assimp (see `ATools/README.md`);
it is not part of `build.ps1` and is not built here. ATools reads the original resource formats: `scripts/data/export-legacy.py`
writes them from this tree's tables, and `scripts/data/import-legacy.py` brings back what the GUIEditor (windows) and the
WorldEditor (region texts) save; the README.txt of the export explains the setup.
Other tools kept: `FileEncryption_MFC` (encrypts the config files Neuz decrypts with `CommonDefine/FLFileEncryption`),
`Des3Encrypter` (encrypted database passwords, read by `Database/Query.cpp`).
Removed as obsolete: the old patch pipeline (`PatchClient_V2`, `Updater`, `ClientPatchList`, replaced by `GameSource/Launcher`
and `scripts/data/make-manifest.py`), the server watchdog `Launcher` (`setup-server.ps1` starts the servers), the 3ds Max
exporters, PatchClient v1, `Document/` (the original Korean manuals), `Flyff Update Tool`
(third-party executables only), `st`, `sExt`, `merge2`, `ScriptConvert` (tools for the old text/script formats),
`FileEncryption_API` and `ProfileView` (VS2005 projects only), plus all VS2003/VS2005 `.vcproj`/`.dsp` and `*71.sln` files.
Everything removed is recoverable from git history.
