# Source layout

Build everything with `build.ps1` at the repo root (libraries -> servers + client -> WorldDialog).
Solutions actually used: `LibrarySource/library80.sln`, `GameSource/all/all80.sln`, `GameSource/WorldDialog/WorldDialog80.sln`.

## LibrarySource — static/shared libraries
`common`, `crypto`, `database`, `dump`, `logging`, `memory`, `network`, `thread`, `ui`, `bugtrap`.
`resource` holds the legacy resource DLL projects (VS2005 format only, not part of `library80.sln`).

## GameSource — game code
| Folder | Role |
|---|---|
| `AccountServer`, `CERTIFIER`, `databaseserver`, `CORESERVER`, `LOGINSERVER`, `CACHESERVER`, `WORLDSERVER` | Server executables, numbered 1–7 in start order |
| `Neuz` | Game client |
| `WorldDialog` | DLL loaded by the World server (NPC dialog) |
| `_Common`, `_CommonDefine`, `_AIInterface`, `_Database`, `_Network` | Code shared by servers and client |
| `_Interface`, `_DirectX`, `_Multimedia` | Client-only UI, rendering, sound |
| `_UnhandledException` | Crash handling |
| `all` | Aggregate solution and `Dekane.hpp` (global config/includes) |

## ToolSource — content and patch tools
Only tools with a modern `.vcxproj` or an actively useful editor are kept. `Document/` holds the original (Korean) manuals.
Removed as obsolete: Max5/8/9 exporters (Max2009 kept) and PatchClient v1 (superseded by `PatchClient_V2`),
plus all VS2003/VS2005 `.vcproj` and `*71.sln` files that have a `.vcxproj` replacement.
Everything removed is recoverable from git history.
