# Proposal: building the servers and the client as 64-bit (x64)

Status (2026-12-05): the dependency groundwork is merged, the port itself has not started (no step 0-2 or 4-6 work: the servers, Neuz and WorldDialog have no x64 configuration; only the Launcher has one).
The text below is the plan of 2026-11-15; its figures come from a grep survey of `Source/GameSource` and `Source/LibrarySource`
(650 `.cpp`, ~590k lines with headers), not from a 64-bit compile: step 0 replaces them with real compiler counts.

Merged into main since the draft (the ThirdParty/LibrarySource cleanup, section 2.1 and step 3 say which blockers it took):
Lua removed entirely, D3DX as a package (`ThirdParty/d3dx9`, x86 + x64), miniaudio instead of Miles/FMOD, the new launcher (`Source/GameSource/Launcher`),
locks on `std::recursive_mutex` (`LibrarySource/thread`), logging on spdlog, crypto on CNG (`LibrarySource/crypto/FLCng.h`),
and the dead `LibrarySource` code removed (`memory/`, unused `common/` helpers, the Windows 9x socket path, the log window).
Also new, Win32 only: an opt-in AddressSanitizer build (`build.ps1 -Asan`, `CLAUDE.md`), which helps step 2.

Still open: step 0 (measure; `Source/GenCompileCommands.py` still targets i686), step 1 (`/LARGEADDRESSAWARE`: only `WorldServer80.vcxproj` has it, not `Neuz80.vcxproj`),
step 2 (fixed-width wire format; `_USE_32BIT_TIME_T` is still in 9 game projects), step 3 (only the Bugslayer crash handler: `Neuz80.vcxproj` still links `neuzd.lib`, `build.ps1` still copies `NeuzD.dll` and the x86 D3DX DLLs),
steps 4-6 (x64 platform, servers and client on x64, dropping Win32).

## 1. Why, and the cheaper alternative

What 64-bit buys:
- Address space. A 32-bit process gets 2 GB, or 4 GB with `/LARGEADDRESSAWARE` on 64-bit Windows. WorldServer already links with
  `LargeAddressAware`; **Neuz does not**. The world server is the only program here that could plausibly outgrow 4 GB (many channels, maps, users).
- Modern dependencies: current vcpkg/NuGet packages, sanitizers (ASan x64 is the mature one), debuggers and profilers are x64-first; Windows
  security mitigations (high-entropy ASLR, CFG) are stronger.
- Long-term health: Microsoft no longer ships new 32-bit-only things, but it still supports Win32 builds fully in VS 2022, so nothing forces this.

What it does not buy: speed (Flyff is not compute bound; x64 code is about as fast, memory use grows ~10-30% from pointer sizes).

**Cheap alternative, one line:** add `/LARGEADDRESSAWARE` to `Neuz80.vcxproj` (client gets 4 GB on 64-bit Windows). That covers the realistic
memory need of the client today. Recommendation: do this now, independently of the rest.

## 2. What blocks an x64 build today

### 2.1 Binary-only 32-bit dependencies (the hard blockers: no source, no x64 version in the repo)

| Dependency | Used by | x64 path |
|---|---|---|
| Miles Sound System `ThirdParty/miles/mss32.lib/.dll` (`Common/Music.cpp`, `Music2.cpp`) | Neuz music | No x64 binary here (Miles x64 is commercial). Replace the music backend: XAudio2/DirectSound already linked, or a small vendored library (miniaudio, header-only). ~1 module. |
| `UnhandledException/neuzd.lib` + `Client/NeuzD.dll` (Bugslayer crash handler, `DiagAssert`, `CreateCurrentProcessMiniDump`) | Neuz | No source. Replace with BugTrap (repo has `BugTrap-x64.lib`) or plain `MiniDumpWriteDump` (dbghelp). |
| `UnhandledException/CrashHandlerLib6.lib` | (check which project) | Same as above. |
| DirectX SDK (June 2010) libs `ThirdParty/directX/win32/lib` (d3d9, **d3dx9** 2,463 `D3DX*` calls, dxerr9, d3dxof, dsound) | Neuz, WorldServer (math) | The June 2010 SDK has x64 libs: add `ThirdParty/directX/x64/lib`. Keeping D3DX9 is fine for the port; leaving D3DX is a separate, much bigger project. |
| Lua `ThirdParty/Lua/lib/win32/lua53.lib` | servers, Neuz | Source is vendored (`ThirdParty/Lua/src`): build an x64 lib (or compile Lua into the projects). |
| `Lua.lib`, `Sqlite3.lib`, `wxsqlite3.lib`, `Public.lib`, `hook.lib` in `ThirdParty/directX/win32/lib` | check if anything links them | Probably dead: remove rather than port. |
| GameGuard `ggsrv30lib_x86_*`, X-Trap, nProtect (`Neuz/NPGameLib.h`, `_emit` asm) | behind `__gameguard`, `_xtrap`, nProtect switches | Not defined in this build. They are documented switches (rule: keep them), so they stay 32-bit only: guard them with `#error "not available on x64"` under `_WIN64`. |
| fmod (`fmodvc.lib`) | behind `__USE_SOUND_LIB_FMOD` (commented out) | Same as above. |

**Update 2026-11-15: the ThirdParty cleanup session takes most of this table** (approved by the user, branch `thirdparty-cleanup`):
- Phase 1 removes the dead libs (Lua, Sqlite3, wxsqlite3, Public, hook).
- Phase 2 replaces `ThirdParty/directX` with the Windows SDK plus the Microsoft.DXSDK.D3DX package in `ThirdParty/d3dx9/{include,x86,x64}`. `D3DX9_43.dll` is shipped next to the exes and dxerr9 is dropped, so no `directX/x64` folder is needed.
- Phase 3 moves to Lua 5.5.1, built from `ThirdParty/Lua/src` by `LibrarySource/lua/lua80.vcxproj` (x64 listed first, Win32 too). The output is `Bins\LibraryBins\$(Platform)\$(Configuration)\FLLua.lib`, linked from `Common/LuaBase.h`. `lua53.lib` and `ThirdParty/Lua/Include` are gone, so the port needs no Lua work.
  Update 2026-11-17: Lua is removed entirely (every script became TOML/CSV data; the client effect scripts never shipped), so the x64 port has no Lua dependency.
- DirectX (user decision): first the x64 port, then the DirectX upgrade. For the port, only the Microsoft.DXSDK.D3DX 9.29.952.8 package is vendored, with no D3DX changes. After the port, as separate projects: D3DX math -> DirectXMath, then D3D9 -> D3D11. Neither is part of this plan.
- Phase 4 replaces Miles with miniaudio (`mss32` removed; the FMOD switch is kept).
- BugTrap's `libs/` (with the x64 lib) and the x64 configurations of `LibrarySource` are kept.

**State 2026-11-17: phases 1-4 are merged into main** (checked):
- `ThirdParty/directX` and `ThirdParty/miles` are gone.
- `ThirdParty/d3dx9/x64` holds `d3dx9.lib`, `D3DX9_43.dll` and `D3DCompiler_43.dll`. The projects use `ThirdParty\d3dx9\$(PlatformTarget)`, so the x64 configurations need nothing more.
- Music plays through miniaudio (`Common/FLMiniaudio.cpp`, `FLMusicPlayer.cpp`). The FMOD backend is removed, so its switch is no longer a 32-bit-only item.

Left for step 3:
- The Bugslayer handler: `Neuz80.vcxproj` still links `UnhandledException/neuzd.lib`, and `NeuzD.dll` ships with the client. `CrashHandlerLib6.lib` is not linked by any project. When the crash handler moves to BugTrap, fix the old studio report server and e-mail that `FLBugTrapper::Install` hardcodes.
- `build.ps1` copies the x86 D3DX DLLs (lines 147-148): switch it to x64 in step 4.

The cleanup session is now writing a new launcher/patcher (`Source/GameSource/Launcher`, x64 primary). After that it moves `LibrarySource/thread` to `std::mutex`.

State 2026-12-04: `thread` is header-only (`std::recursive_mutex`); `LibrarySource/memory` is removed (fec63128); `logging` sits on spdlog
(`ThirdParty/spdlog`, header-only, x86 + x64); `ui` is only `FLUIMessageLoop` + `FLMyTrace`. The library projects left for step 4:
`bugtrap`, `common`, `crypto`, `dump`, `logging`, `network`, `ui`.

### 2.2 Code that assumes 32-bit

| Hazard | Count (grep) | Notes |
|---|---|---|
| `_USE_32BIT_TIME_T` in every server project | 9 projects | **Not allowed on x64** (CRT `#error`). Removing it makes `time_t` 8 bytes, which changes the wire format and saved data, see 2.3. |
| `CAr` serializes with `sizeof(value)` (`LibrarySource/network/FLAr.h`) | every packet | Any type whose size differs between x86 and x64 changes the protocol: `time_t`, `size_t`, pointers, `*_PTR`, structs containing them or with different padding. `long`/`DWORD` stay 4 bytes on Windows (LLP64). |
| `ar << / >>` on time values | ~90 sites | e.g. `buff.cpp:233 ar << tmTotal`, `Certifier/dpaccountclient.cpp:66`. |
| `ar << x.size()` (size_t) | ~75 sites | Must become a fixed `u_long`/`uint32_t` on the wire. |
| `ar.Write(&struct, sizeof(struct))` / raw struct reads | ~63 + ~80 | Each struct must be checked for pointers, `size_t`, `time_t`, padding. Model/SFX loaders read field by field (`D3DXVECTOR3`, `FLOAT`, `WORD`, enums): safe. |
| Pointer to `DWORD`/`int` casts | ~240 (70 `(DWORD)this`/`(DWORD)pX`) | Many are harmless (logging `%u` of `this`), some may store pointers in DWORD ids, `lParam`s or map keys: real truncation bugs. |
| `(LPDWORD)&lpCompletionKey` in IOCP loops | ~6 (Account, Certifier DB managers) | The cast hides the `PULONG_PTR` type; correct only if the variable is pointer-sized. Fix the type, drop the cast. |
| `Set/GetWindowLong`, `GWL_WNDPROC` | 9 + 1 | → `Set/GetWindowLongPtr`, `GWLP_*`. |
| ODBC `SQLBindCol/SQLBindParameter` | 31 calls, 5 `SQLLEN` | Length/indicator arguments must be `SQLLEN*` (8 bytes on x64): writing into an `SQLINTEGER`/`long` corrupts the stack. Silent, high impact (database server). |
| Inline asm | 3 real (`__asm int 3` in `Project.h`, `DiagAssert.h`; `_emit` in `NPGameLib.h`) | x64 MSVC has no inline asm: `__debugbreak()`; NPGameLib is behind its switch. |
| `printf` formats `%d/%u` for `size_t`/pointers | unknown | `%zu`, `%p`; the clang format warnings find them. |
| `--target=i686-pc-windows-msvc` in `Source/GenCompileCommands.py` | 1 | Parameterize: this is also how step 0 measures the work. |

### 2.3 Wire format and stored data (the design decision)

Because `CAr` writes `sizeof(T)`, x86 and x64 builds of the same code speak **different protocols** as soon as one `time_t`/`size_t`/pointer-sized
value is in a packet. Two ways:

- **A. Fixed-width wire (recommended).** Make the protocol independent of the platform: `CAr` gets explicit overloads/static_asserts so only
  fixed-size types are accepted (`static_assert(std::is_trivially_copyable_v<T> && !std::is_pointer_v<T>)`, deleted overloads for `time_t`,
  `size_t`, `long`; callers write `static_cast<uint32_t>(…)` / `int64_t`). Then a 32-bit client can talk to 64-bit servers and vice versa,
  servers can be moved one by one, and the change can be **verified on the 32-bit build first** (same bytes on the wire as today if the chosen
  widths keep 32-bit time values; or a single deliberate protocol bump to 64-bit times, which also fixes the year-2038 limit).
- B. Switch everything at once and accept that x86 and x64 do not interoperate. Simpler code change, but every server and the client must flip
  together and nothing can be tested in pieces. Not recommended.

Stored data: check the database for binary columns filled from structs (inventory/buff/mail blobs written with `ar.Write`) and the client's
local binary files (`neuz.ini` is text; check `regInfo.dat`, caches). If a blob contains `time_t`, option A with 32-bit time keeps it
readable; a 64-bit time needs a one-time DB conversion.

## 3. Plan, in steps (each one ends with build + 7-server smoke + error-set compare, client world session where the client is touched)

0. **Measure (0.5 day).** `GenCompileCommands.py --target x64` (`x86_64-pc-windows-msvc`, `_WIN64`, no `_USE_32BIT_TIME_T`) and a clang-tidy run
   with `-Wshorten-64-to-32 -Wpointer-to-int-cast -Wint-to-pointer-cast -Wformat` over all TUs; plus a `static_assert` probe on every type that
   goes through `CAr`. Output: the real list, which replaces the grep counts above and fixes the estimate.
1. **Neuz `/LARGEADDRESSAWARE`** (independent, 1 hour).
2. **Platform-neutral fixes on the 32-bit build** (bulk of the work): `CAr` fixed-width (option A), `size_t`/`time_t` on the wire, ODBC
   `SQLLEN`, IOCP key types, `*LongPtr`, pointer casts, `__debugbreak`, printf formats. All of these compile and run on Win32 and must not
   change today's behaviour: prove the wire bytes with a packet dump before/after (same method as the data parity dumps).
3. **Dependencies:** done by the ThirdParty cleanup (D3DX x64, miniaudio, dead libs; Lua was removed) except the Bugslayer handler: replace it with
   BugTrap or `MiniDumpWriteDump`, first on Win32.
4. **Add the x64 platform** to the `.vcxproj` and the solutions (the library projects already list x64 configurations, except
   `bugtrap80.vcxproj`; the 9 game projects do not), `build.ps1 -Platform x64`, output to `Bins/*/x64/`, smoke scripts and `setup-server.ps1` paths parameterized.
5. **Servers on x64** one at a time (World last), mixed with 32-bit peers thanks to step 2; then the client.
6. **Drop Win32 (user decision 2026-11-15: no legacy 32-bit build once the port is finished).** Win32 is only kept as long as steps 2-5
   need it (to prove the wire bytes and to mix 32/64-bit peers). Once every server and the client run on x64:
   - Remove the Win32 configurations from all `.vcxproj`/`.sln`, including the launcher.
   - Remove the x86 libraries (BugTrap x86, `ThirdParty/d3dx9/x86`) and the `Win32` paths in `build.ps1`, the smoke and client scripts and the skills.
   - Switch `GenCompileCommands.py` to x64 only.
   - Add a CHANGELOG **Breaking:** line.
   Consequence: the 32-bit-only switches (GameGuard `__gameguard`, X-Trap `_xtrap`, nProtect; FMOD is already removed) can no longer be
   built. They stay in the code as documented switches (rule: not dead code), guarded with `#error "32-bit only"` under `_WIN64`; the user decides
   later whether to remove them.

## 4. Effort (rough, before step 0)

| Part | Estimate |
|---|---|
| Step 0 measurement | 0.5 day |
| Step 2 code fixes (wire format is the bulk; ~400-800 sites to look at, most mechanical) | 4-8 days |
| Step 3 dependencies: now only the crash handler (the rest is in the ThirdParty cleanup) | ~1 day |
| Step 4 projects/build/scripts | 1-2 days |
| Step 6 Win32 removal (projects, libs, scripts, docs) | ~1 day |
| Step 5 bring-up and debugging (stack corruption from ODBC/IOCP/serialization shows only at run time; client rendering paths) | 3-6 days |
| **Total** | **~2-3 weeks of focused sessions** (after the ThirdParty cleanup) |

Risk is concentrated in silent run-time bugs (packet desync, ODBC length writes, truncated pointers in ids), not in compile errors; the
per-step smoke test and a packet byte dump are what keep it safe. Not verifiable here: the 64-bit behaviour of the removed anti-cheat switches.

## 5. Interaction with the other ongoing work

| Session / work | Effect |
|---|---|
| **ToolSource, LibrarySource, ThirdParty cleanup** | Agreed (see the update in 2.1). Its phases 1-4 (dead libs, D3DX package with x64, miniaudio; Lua later removed entirely) do most of step 3. Its phase 5 (a new launcher/patcher) and phase 6 (`thread/` -> `std::mutex`) are built Win32 + x64 from the start. |
| **Data directory audit / data rework** (FLTable/FLToml/catalog) | Little overlap: the loaders are new, modern C++. Only point: keep new code free of `size_t`→`int` truncation and of `sizeof`-based binary dumps. New wire messages must use fixed widths (add the rule to `CLAUDE.md` once step 2 lands). |
| **ATools migration** | ATools is a separate tool chain; it reads the data files, not the game binaries. No effect, except that it may itself be 32-bit only (check its project before planning a shared library). |
| **Game client login simplification** | Touches the same packet code (`DPClient`, login/certifier packets) that step 2 rewrites for fixed widths: sequence them, not in parallel. |
| **Clang warning long tail** (plan item 7) | Step 0's warnings feed the same list; doing step 2 also closes many of those warnings. |
| `Output/`, `Bins/` paths in `build.ps1`, `smoke-servers.ps1`, `client-run.ps1`, `verify-change` skill | Step 4 adds a platform parameter: tell the other sessions before it lands, their scripts will keep using Win32 by default. |

Recommended order relative to the others: do step 1 now; step 0 any time (read-only); start step 2 after the login simplification has merged and
the ThirdParty cleanup has settled; steps 3-5 after the data rework stops touching the server projects heavily, so no session rebases across
project-file changes.
