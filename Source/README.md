# Source layout

Build everything with `build.ps1` at the repo root (libraries -> servers + client -> WorldDialog).
Solutions actually used: `LibrarySource/library80.sln`, `GameSource/all/all80.sln`, `GameSource/WorldDialog/WorldDialog80.sln`.

## LibrarySource — static/shared libraries
`common`, `crypto`, `database`, `dump`, `logging`, `memory`, `network`, `thread`, `ui`, `bugtrap`.
`resource` holds the legacy resource DLL projects (VS2005 format only, not part of `library80.sln`).

## GameSource — game code
| Folder | Role |
|---|---|
| `AccountServer`, `Certifier`, `DatabaseServer`, `CoreServer`, `LoginServer`, `CacheServer`, `WorldServer` | Server executables, numbered 1–7 in start order |
| `Neuz` | Game client |
| `WorldDialog` | DLL loaded by the World server (NPC dialog) |
| `Common`, `CommonDefine`, `AIInterface`, `Database`, `Network` | Code shared by servers and client |
| `Interface`, `DirectX`, `Multimedia` | Client-only UI, rendering, sound |
| `UnhandledException` | Crash handling |
| `all` | Aggregate solution and `Dekane.hpp` (global config/includes) |

## ToolSource — patch and support tools
The content editors are not here: world, model, SFX and window editing is done with [ATools](https://github.com/Trobiun/ATools)
(WorldEditor, ModelEditor, SfxEditor, GUIEditor), which replaces the old Beast, Cola, SfxEditor and Daisy; Miranda (the
text/item property editor) has no replacement, the data is plain CSV/TOML now. ATools reads the original resource formats: a
conversion between those and this tree's tables comes after the data rework. Until then ATools cannot open this tree's data.
Only tools with a modern `.vcxproj` or an actively useful editor are kept. `Document/` holds the original (Korean) manuals,
including those of the removed editors (ATools works the same way).
Removed as obsolete: Max5/8/9 exporters (Max2009 kept) and PatchClient v1 (superseded by `PatchClient_V2`),
plus all VS2003/VS2005 `.vcproj` and `*71.sln` files that have a `.vcxproj` replacement.
Everything removed is recoverable from git history.
