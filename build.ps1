<#
.SYNOPSIS
    Builds the Flyff libraries, servers, WorldDialog and client, then copies the binaries into
    Data\Program (servers) and Client (Neuz.exe + its DLLs).

.DESCRIPTION
    Run setup-server.ps1 first if you have not configured the database yet. The SQL login the servers use is
    compiled in: build.ps1 turns the DB_* values of the (git-ignored) .env file into
    Source\GameSource\all\DbSecrets.local.hpp, which Dekane.hpp includes.

    The projects ask for toolset v143. If it is not installed (e.g. Visual Studio 2026), the newest
    installed toolset is used instead, via /p:PlatformToolset - no project file is modified.

.PARAMETER Toolset
    Force a platform toolset (v143, v145, v142 ...). Default: first of v143, v145, v142, v141 that is installed.

.PARAMETER StopServers
    Stop any running server/client from Data\Program and Client before copying (copying over a running exe fails).

.PARAMETER MaxCpu
    Limit MSBuild's parallel project builds (/m:N). A full rebuild with unlimited /m can fail with C1090/C1041 PDB errors;
    rerun with -MaxCpu 2 then.

.PARAMETER NoCopy
    Build only; do not copy anything into Data\Program / Client.

.PARAMETER Asan
    Opt-in AddressSanitizer build (scripts\dev\Asan.targets): everything is instrumented and written to Output\Asan and Bins\Asan,
    nothing of the normal build or of Data\Program / Client is touched. The exes, WorldDialog.dll, the runtime DLLs and the ASan
    runtime are collected in Bins\Asan\Run (run them with scripts\dev\smoke-asan.ps1). Needs a Visual Studio with the ASan component.

.PARAMETER LeakCheck
    Opt-in leak check build (scripts\dev\Leak.targets): the Release code with the debug CRT heap, which writes a leak report when a
    server exits normally. Output\Leak and Bins\Leak, collected in Bins\Leak\Run (run them with scripts\dev\leakcheck.ps1). Cannot be combined with -Asan.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File .\build.ps1
#>
[CmdletBinding()]
param(
    [string]$Toolset,
    [switch]$StopServers,
    [switch]$NoCopy,
    [switch]$Asan,
    [switch]$LeakCheck,
    [int]$MaxCpu = 0
)

$ErrorActionPreference = 'Stop'
$root    = $PSScriptRoot
$logDir  = Join-Path $root 'Output\logs'
New-Item -ItemType Directory -Force $logDir | Out-Null

function Step($msg) { Write-Host "==> $msg" -ForegroundColor Cyan }
function Warn($msg) { Write-Host "WARNING: $msg" -ForegroundColor Yellow }

# ---------------------------------------------------------------- locate Visual Studio / MSBuild
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw 'vswhere.exe not found. Install Visual Studio with the "Desktop development with C++" workload.' }

$vsPath = & $vswhere -latest -prerelease -products * -requires Microsoft.Component.MSBuild -property installationPath | Select-Object -First 1
if (-not $vsPath) { throw 'No Visual Studio installation with MSBuild found.' }
$msbuild = Get-ChildItem (Join-Path $vsPath 'MSBuild') -Recurse -Filter MSBuild.exe -ErrorAction SilentlyContinue |
           Where-Object { $_.FullName -match '\\Bin\\MSBuild\.exe$' -and $_.FullName -notmatch 'amd64|arm64' } |
           Select-Object -First 1 -ExpandProperty FullName
if (-not $msbuild) { throw "MSBuild.exe not found under $vsPath" }

# ---------------------------------------------------------------- pick a toolset
$installed = Get-ChildItem (Join-Path $vsPath 'MSBuild\Microsoft\VC') -Recurse -Directory -ErrorAction SilentlyContinue |
             Where-Object { $_.FullName -match '\\Platforms\\Win32\\PlatformToolsets\\v\d+$' } |
             ForEach-Object { $_.Name } | Sort-Object -Unique
if (-not $Toolset) {
    foreach ($t in 'v143', 'v145', 'v142', 'v141') { if ($installed -contains $t) { $Toolset = $t; break } }
}
if (-not $Toolset) { throw "No usable C++ toolset found (installed: $($installed -join ', '))." }
Step "MSBuild: $msbuild"
Step "Toolset: $Toolset (installed: $($installed -join ', '))"

# ---------------------------------------------------------------- sanity checks
$logHeader = Join-Path $root 'Source\GameSource\CommonDefine\Log\FLItemLogStruct.h'
if (-not (Test-Path $logHeader)) {
    throw "Missing $logHeader (the repo's .gitignore '[Ll]og/' rule drops it). DatabaseServer and WorldServer cannot build without it."
}

# ---------------------------------------------------------------- DB secrets: .env -> git-ignored header
# The servers get their SQL login compiled in (Dekane.hpp -> dbf::server/username/password).
# Dekane.hpp includes DbSecrets.local.hpp when it exists, so the secret never touches a tracked file.
$envFile = Join-Path $root '.env'
if (-not (Test-Path $envFile)) { throw ".env not found. Run .\setup-server.ps1 first (it creates it), or copy .env.example to .env." }
$cfg = @{}
foreach ($line in Get-Content $envFile) {
    if ($line -match '^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*?)\s*$' -and $line -notmatch '^\s*#') { $cfg[$Matches[1]] = $Matches[2] }
}
foreach ($k in 'DB_SERVER', 'DB_USER', 'DB_PASSWORD') {
    if (-not $cfg[$k]) { throw "$k is missing or empty in .env (run .\setup-server.ps1 to fill it in)." }
}
function CppString([string]$s) { return '"' + $s.Replace('\', '\\').Replace('"', '\"') + '"' }
$secretsHeader = Join-Path $root 'Source\GameSource\all\DbSecrets.local.hpp'
$wanted = "// GENERATED by build.ps1 from .env - git-ignored, do not edit or commit.`r`n" +
          "#define FLYFF_DB_SERVER   $(CppString $cfg['DB_SERVER'])`r`n" +
          "#define FLYFF_DB_USER     $(CppString $cfg['DB_USER'])`r`n" +
          "#define FLYFF_DB_PASSWORD $(CppString $cfg['DB_PASSWORD'])`r`n"
$current = if (Test-Path $secretsHeader) { [IO.File]::ReadAllText($secretsHeader) } else { '' }
if ($current -ne $wanted) {
    [IO.File]::WriteAllText($secretsHeader, $wanted)      # only rewritten when it changes, so MSBuild keeps incremental builds
    Step 'DbSecrets.local.hpp updated from .env'
}

# ---------------------------------------------------------------- build
if ($Asan -and $LeakCheck) { throw '-Asan and -LeakCheck are separate builds: run them one after the other.' }
$flavor = if ($Asan) { 'Asan' } elseif ($LeakCheck) { 'Leak' } else { '' }
$flavorProps = @()
if ($Asan) { $flavorProps = @('/p:EnableASAN=true', "/p:ForceImportAfterCppTargets=$(Join-Path $root 'scripts\dev\Asan.targets')") }
if ($LeakCheck) { $flavorProps = @("/p:ForceImportAfterCppTargets=$(Join-Path $root 'scripts\dev\Leak.targets')") }
function Invoke-Build([string]$Solution, [string]$Configuration) {
    $name = [IO.Path]::GetFileNameWithoutExtension($Solution)
    $log  = Join-Path $logDir "$name$(if ($flavor) { '.' + $flavor.ToLower() }).log"
    Step "Building $name ($Configuration|Win32$(if ($flavor) { ', ' + $flavor }))"
    & $msbuild $Solution "/p:Configuration=$Configuration" '/p:Platform=Win32' "/p:PlatformToolset=$Toolset" $flavorProps $(if ($MaxCpu -gt 0) { "/m:$MaxCpu" } else { '/m' }) '/nologo' '/v:m' "/flp:logfile=$log;verbosity=normal" | Out-Null
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build FAILED: $name  (full log: $log)" -ForegroundColor Red
        Select-String -Path $log -Pattern ' error ' | Select-Object -First 15 | ForEach-Object { '  ' + $_.Line.Trim() }
        throw "Build failed: $name"
    }
    Write-Host "    ok ($log)"
}

Invoke-Build (Join-Path $root 'Source\LibrarySource\library80.sln')             'ReleaseDll'
Invoke-Build (Join-Path $root 'Source\GameSource\all\all80.sln')                'Release'
Invoke-Build (Join-Path $root 'Source\GameSource\WorldDialog\WorldDialog80.sln') 'Release'

if ($flavor) {
    # collect everything such a run needs in one folder (the servers read their ini/Data from the working directory, see smoke-asan.ps1)
    $run = Join-Path $root "Bins\$flavor\Run"
    New-Item -ItemType Directory -Force $run | Out-Null
    $map = Get-Content (Join-Path $root 'FlyffPath.json') -Raw | ConvertFrom-Json
    foreach ($f in $map.files) {
        if ($f.source -like '*Launcher*') { continue }
        $src = Join-Path $root ($f.source -replace '^Bins/', "Bins/$flavor/")
        Copy-Item $src (Join-Path $run (Split-Path $f.destination -Leaf)) -Force
        $pdb = Join-Path (Split-Path $src) (((Split-Path $src -Leaf) -replace '^\d\. ', '') -replace '\.exe$', '.pdb'); if (Test-Path $pdb) { Copy-Item $pdb $run -Force }
    }
    foreach ($d in "Bins\$flavor\ServerBins\Win32\Release\WorldDialog.dll", 'ThirdParty\BugTrap\libs\BugTrap.dll', 'ThirdParty\d3dx9\x86\D3DX9_43.dll', 'ThirdParty\d3dx9\x86\D3DCompiler_43.dll') {
        $p = Join-Path $root $d
        if (Test-Path $p) { Copy-Item $p $run -Force } else { Warn "$d not found" }
    }
    # the ASan runtime DLL of the toolset that built it (it must match the instrumented code)
    if ($Asan) {
    $vcTools = Get-ChildItem (Join-Path $vsPath 'VC\Tools\MSVC') -Directory | Sort-Object Name -Descending
    $dll = $vcTools | ForEach-Object { Get-ChildItem (Join-Path $_.FullName 'bin') -Recurse -Filter 'clang_rt.asan_dynamic-i386.dll' -ErrorAction SilentlyContinue | Where-Object { $_.FullName -match 'Hostx86' } } | Select-Object -First 1
    if ($dll) { Copy-Item $dll.FullName $run -Force; Copy-Item ([IO.Path]::ChangeExtension($dll.FullName, '.pdb')) $run -Force -ErrorAction SilentlyContinue } else { Warn 'clang_rt.asan_dynamic-i386.dll not found: install the "C++ AddressSanitizer" component' }
    }
    Step "$flavor build finished: $run"
    return
}
if ($NoCopy) { Step 'Build finished (copy skipped).'; return }

# ---------------------------------------------------------------- copy binaries
$program = Join-Path $root 'Data\Program'
$client  = Join-Path $root 'Client'

$running = Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.Path -and ($_.Path -like "$program\*" -or $_.Path -like "$client\*") }
if ($running) {
    if ($StopServers) { Step 'Stopping running servers/client'; $running | Stop-Process -Force; Start-Sleep 2 }
    else { throw "These are still running and would lock the files: $(($running | ForEach-Object Name) -join ', '). Close them or re-run with -StopServers." }
}

Step 'Copying binaries'
New-Item -ItemType Directory -Force $program, $client | Out-Null

# server + client exes, renamed as described in FlyffPath.json
$map = Get-Content (Join-Path $root 'FlyffPath.json') -Raw | ConvertFrom-Json
foreach ($f in $map.files) {
    $src = Join-Path $root $f.source
    $dst = Join-Path $root $f.destination
    New-Item -ItemType Directory -Force (Split-Path $dst) | Out-Null
    Copy-Item $src $dst -Force
    Write-Host ("    {0} -> {1}" -f (Split-Path $src -Leaf), $f.destination)
}

# runtime DLLs
$extras = @(
    @{ From = 'Bins\ServerBins\Win32\Release\WorldDialog.dll'; To = @($program) },
    @{ From = 'ThirdParty\BugTrap\libs\BugTrap.dll';           To = @($program, $client) },
    @{ From = 'Source\GameSource\Neuz\NeuzD.dll';               To = @($client) },
    # D3DX9 (Neuz, WorldServer) and the HLSL compiler it loads for the .fx effects: no DirectX End-User Runtime needed
    @{ From = 'ThirdParty\d3dx9\x86\D3DX9_43.dll';              To = @($program, $client) },
    @{ From = 'ThirdParty\d3dx9\x86\D3DCompiler_43.dll';        To = @($program, $client) }
)
foreach ($e in $extras) {
    foreach ($to in $e.To) {
        Copy-Item (Join-Path $root $e.From) $to -Force
        Write-Host ("    {0} -> {1}" -f (Split-Path $e.From -Leaf), $to.Replace("$root\", ''))
    }
}

# launcher settings for this layout (Client + Data\Resource); kept when it exists, it is the user's to edit
$launcherToml = Join-Path $client 'launcher.toml'
if (-not (Test-Path $launcherToml)) {
    Copy-Item (Join-Path $root 'Source\GameSource\Launcher\launcher.toml') $launcherToml
    Write-Host "    launcher.toml -> Client"
}

# runtime files of libraries that are gone (Miles: the music plays through miniaudio, linked into Neuz.exe)
foreach ($old in 'mss32.dll', 'mssogg.asi', 'mssmp3.asi') {
    $p = Join-Path $client $old
    if (Test-Path $p) { Remove-Item $p -Force; Write-Host "    removed old $old from Client" }
}

Step 'Done. Next: .\setup-server.ps1 -Start   (database + start servers), or start them yourself in numeric order.'
