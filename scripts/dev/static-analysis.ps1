<#
.SYNOPSIS
    Runs clang-tidy over the translation units of compile_commands.json and compares the findings with a saved baseline.

.DESCRIPTION
    Findings are reduced to "relative file | check | message" (no line numbers, so edits that only move code do not
    show up) with a count per key. A key whose count rose, or a key that is not in the baseline, is NEW and makes the
    script exit 1; keys that vanished are listed as FIXED. Same idea as compare-errors.ps1, for the static analysis.

    The baseline is Output\analysis\baseline.txt (Output\ is git-ignored, not %TEMP%). Create it once with -UpdateBaseline
    on a known state, accept a reviewed change with -UpdateBaseline again.

    compile_commands.json is made by Source\GenCompileCommands.py from MSBuild logs. When it is missing or empty the
    script makes the logs itself (MSBuild /p:SkipCompilerExecution=true: command lines only, nothing is compiled). The clang-tidy that ships with Visual Studio is used; the MSVC include environment
    (INCLUDE) comes from vcvars32.bat.

.PARAMETER Out
    Where this run's raw output and findings.txt go (default Output\analysis\run-<time>).

.PARAMETER Filter
    Regex on the source file path; only matching translation units are analyzed (default: everything). Example: 'Source\\LibrarySource'.

.PARAMETER Checks
    clang-tidy -checks value. Default: bug finding only (clang-analyzer-*, a bugprone-* subset without the style noise).

.PARAMETER ExtraArgs
    Compiler arguments added to every translation unit (default: -Wno-everything, so only the checks count). For a survey of compiler warnings:
    -Checks '-*,bugprone-lambda-function-name,clang-diagnostic-*' -ExtraArgs '-Wformat','-Wparentheses','-Wdangling-else'  (clang-tidy needs one real check enabled).

.PARAMETER Jobs
    Parallel clang-tidy processes (default 4; the machine is shared with builds and servers).

.PARAMETER UpdateBaseline
    Write this run's findings as the new baseline instead of comparing.

.EXAMPLE
    .\scripts\dev\static-analysis.ps1 -UpdateBaseline     # first run: record what is there today
    .\scripts\dev\static-analysis.ps1                     # later: exit 1 and list NEW findings
    .\scripts\dev\static-analysis.ps1 -Filter 'LibrarySource' -Jobs 2
#>
[CmdletBinding()]
param(
    [string]$Out,
    [string]$Filter = '',
    [string]$Checks = '-*,clang-analyzer-*,-clang-analyzer-optin.performance.Padding,-clang-analyzer-security.insecureAPI.*,bugprone-*,-bugprone-easily-swappable-parameters,-bugprone-derived-method-shadowing-base-method,-bugprone-reserved-identifier,-bugprone-macro-parentheses,-bugprone-narrowing-conversions,-bugprone-implicit-widening-of-multiplication-result,-bugprone-branch-clone,-bugprone-multi-level-implicit-pointer-conversion,-bugprone-switch-missing-default-case,-bugprone-empty-catch,-bugprone-unchecked-optional-access',
    [int]$Jobs = 4,
    [string[]]$ExtraArgs = @('-Wno-everything'),
    [switch]$UpdateBaseline
)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$anDir = Join-Path $root 'Output\analysis'
$baselineFile = Join-Path $anDir 'baseline.txt'
if (-not $Out) { $Out = Join-Path $anDir ('run-' + (Get-Date -Format 'yyyyMMdd-HHmmss')) }
New-Item -ItemType Directory -Force $Out | Out-Null

# ------------------------------------------------------------------ tools
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vsPath = & $vswhere -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | Select-Object -First 1
$tidy = Get-ChildItem (Join-Path $vsPath 'VC\Tools\Llvm') -Recurse -Filter clang-tidy.exe -ErrorAction SilentlyContinue |
        Where-Object { $_.FullName -match 'x64|x86' -and $_.FullName -notmatch 'ARM' } | Select-Object -First 1 -ExpandProperty FullName
if (-not $tidy) { $tidy = (Get-Command clang-tidy.exe -ErrorAction SilentlyContinue).Source }
if (-not $tidy) { throw 'clang-tidy.exe not found (Visual Studio "C++ Clang tools" component, or put it on PATH).' }

# ------------------------------------------------------------------ compile database
$db = Join-Path $root 'compile_commands.json'
$entries = @()
if (Test-Path $db) { $entries = @(Get-Content $db -Raw | ConvertFrom-Json | ForEach-Object { $_ }) }
if ($entries.Count -eq 0) {
    # Source\GenCompileCommands.py reads the CL.exe command lines of detailed MSBuild logs, so the code has to be compiled once:
    # a full Rebuild with scripts\dev\Asan.targets, which keeps all outputs in Output\Asan / Bins\Asan (the normal Release
    # build and Data\Program are not touched). About 4 minutes; the database stays until you delete compile_commands.json.
    $msbuild = Get-ChildItem (Join-Path $vsPath 'MSBuild') -Recurse -Filter MSBuild.exe -ErrorAction SilentlyContinue |
               Where-Object { $_.FullName -match '\\Bin\\MSBuild\.exe$' -and $_.FullName -notmatch 'amd64|arm64' } | Select-Object -First 1 -ExpandProperty FullName
    $installed = Get-ChildItem (Join-Path $vsPath 'MSBuild\Microsoft\VC') -Recurse -Directory -ErrorAction SilentlyContinue |
                 Where-Object { $_.FullName -match '\\Platforms\\Win32\\PlatformToolsets\\v\d+$' } | ForEach-Object { $_.Name }
    $toolset = @('v143', 'v145', 'v142', 'v141') | Where-Object { $installed -contains $_ } | Select-Object -First 1
    $cdbDir = Join-Path $anDir 'cdb'; New-Item -ItemType Directory -Force $cdbDir | Out-Null
    $slns = @(@{ F = 'Source\LibrarySource\library80.sln'; C = 'ReleaseDll' }, @{ F = 'Source\GameSource\all\all80.sln'; C = 'Release' }, @{ F = 'Source\GameSource\WorldDialog\WorldDialog80.sln'; C = 'Release' })
    Write-Host 'Making compile_commands.json: full rebuild into Output\Asan (about 4 minutes)'
    $logs = @()
    foreach ($sl in $slns) {
        $log = Join-Path $cdbDir ([IO.Path]::GetFileNameWithoutExtension($sl.F) + '.log')
        & $msbuild (Join-Path $root $sl.F) '/t:Rebuild' "/p:Configuration=$($sl.C)" '/p:Platform=Win32' "/p:PlatformToolset=$toolset" '/p:EnableASAN=true' "/p:ForceImportAfterCppTargets=$(Join-Path $root 'scripts\dev\Asan.targets')" '/m:4' '/nologo' '/v:q' "/flp:logfile=$log;verbosity=detailed" | Out-Null
        if (Test-Path $log) { $logs += $log }
    }
    & py -3 -I (Join-Path $root 'Source\GenCompileCommands.py') @logs | Out-Host
    $entries = @(Get-Content $db -Raw | ConvertFrom-Json | ForEach-Object { $_ })
    if ($entries.Count -eq 0) { throw 'compile_commands.json is still empty (see the logs in Output\analysis\cdb).' }
}
$files = foreach ($e in $entries) {
    $p = [IO.Path]::GetFullPath((Join-Path $e.directory $e.file))
    if ($p.StartsWith($root, [StringComparison]::OrdinalIgnoreCase) -and ($p -match 'GameSource|LibrarySource') -and ($p -notmatch '\\ToolSource\\') -and (-not $Filter -or $p -match $Filter)) { $p }
}
$files = @($files | Sort-Object -Unique)
if ($files.Count -eq 0) { throw 'No translation unit matches (are the paths of compile_commands.json from this checkout? delete it to regenerate).' }
Write-Host "clang-tidy: $($files.Count) translation units, $Jobs jobs, output $Out"

# the MSVC include environment (MFC/ATL, Windows SDK) comes from vcvars32
$vcvars = Join-Path $vsPath 'VC\Auxiliary\Build\vcvars32.bat'
$env:PATH += ';' + (Split-Path $vswhere)      # vcvars32.bat calls vswhere
$envText = & cmd /c "`"$vcvars`" >nul && set"
foreach ($l in $envText) { if ($l -match '^(INCLUDE|LIB|LIBPATH|PATH)=(.*)$') { Set-Item "env:$($Matches[1])" $Matches[2] } }

# ------------------------------------------------------------------ run in chunks, $Jobs at a time
$chunks = @(); $per = [Math]::Max(1, [Math]::Ceiling($files.Count / ($Jobs * 6)))
for ($i = 0; $i -lt $files.Count; $i += $per) { $chunks += , @($files[$i..([Math]::Min($i + $per, $files.Count) - 1)]) }
$running = @(); $n = 0; $t0 = Get-Date
function Reap { param($Limit)
    while (@($script:running | Where-Object { -not $_.HasExited }).Count -ge $Limit) { Start-Sleep -Milliseconds 400 }
}
foreach ($c in $chunks) {
    Reap $Jobs
    $n++
    $list = Join-Path $Out ("chunk{0:D3}.files" -f $n)
    $c | Set-Content $list -Encoding ASCII
    $tidyArgs = @('-p', "`"$root`"", "`"-checks=$Checks`"", '--quiet', '"--header-filter=.*[\\/](GameSource|LibrarySource)[\\/].*"', ($ExtraArgs | ForEach-Object { "--extra-arg=$_" })) + ($c | ForEach-Object { "`"$_`"" })
    $running += Start-Process -FilePath $tidy -ArgumentList $tidyArgs -WorkingDirectory $root -NoNewWindow -PassThru `
        -RedirectStandardOutput (Join-Path $Out ("chunk{0:D3}.out" -f $n)) -RedirectStandardError (Join-Path $Out ("chunk{0:D3}.err" -f $n))
}
Reap 1
$running | ForEach-Object { $_.WaitForExit() }
Write-Host ("clang-tidy finished in {0:N0} s" -f ((Get-Date) - $t0).TotalSeconds)

# ------------------------------------------------------------------ reduce to keys
$latin1 = [Text.Encoding]::GetEncoding(28591)
$counts = @{}; $errors = 0
$rootFwd = $root.Replace('\', '/').TrimEnd('/') + '/'
foreach ($f in Get-ChildItem $Out -Filter 'chunk*.out') {
    foreach ($l in [IO.File]::ReadAllLines($f.FullName, $latin1)) {
        if ($l -match '^(.+?):(\d+):(\d+): (warning|error): (.*) \[([^\]]+)\]$') {
            $file = $Matches[1].Replace('\', '/'); if ($file.StartsWith($rootFwd, [StringComparison]::OrdinalIgnoreCase)) { $file = $file.Substring($rootFwd.Length) }
            if ($Matches[4] -eq 'error') { $errors++; continue }
            if ($file -match 'ThirdParty/') { continue }      # vendored code: not ours to fix
            $msg = $Matches[5] -replace "'[^']*\d{3,}[^']*'", "'N'"
            $k = "$file | $($Matches[6]) | $msg"
            $counts[$k] = 1 + [int]$counts[$k]
        } elseif ($l -match ': error: ') { $errors++ }
    }
}
$lines = $counts.GetEnumerator() | Sort-Object Name | ForEach-Object { "{0}`t{1}" -f $_.Value, $_.Name }
$findings = Join-Path $Out 'findings.txt'
$lines | Set-Content $findings -Encoding UTF8
Write-Host "$($counts.Count) distinct findings ($errors compile errors in the analyzed units were not counted) -> $findings"

# ------------------------------------------------------------------ baseline
if ($UpdateBaseline) {
    New-Item -ItemType Directory -Force $anDir | Out-Null
    Copy-Item $findings $baselineFile -Force
    Write-Host "Baseline written: $baselineFile"
    return
}
if (-not (Test-Path $baselineFile)) { Write-Host "No baseline yet ($baselineFile): run once with -UpdateBaseline."; exit 2 }
$base = @{}
foreach ($l in [IO.File]::ReadAllLines($baselineFile, [Text.Encoding]::UTF8)) { $p = $l.Split("`t", 2); if ($p.Count -eq 2) { $base[$p[1]] = [int]$p[0] } }
$new = @(); $fixed = @()
foreach ($k in $counts.Keys) { if ($counts[$k] -gt [int]$base[$k]) { $new += "NEW    $k  ($([int]$base[$k]) -> $($counts[$k]))" } }
foreach ($k in $base.Keys) {
    if (-not $counts.ContainsKey($k)) { if (-not $Filter -or $k -match $Filter.Replace('\\', '/')) { $fixed += "FIXED  $k" } }
}
$new | Sort-Object
if ($fixed) { Write-Host "$($fixed.Count) baseline findings are gone (update the baseline to keep that):"; $fixed | Sort-Object | Select-Object -First 20 }
if ($new) { Write-Host "$($new.Count) new findings" -ForegroundColor Red; exit 1 }
Write-Host 'No new findings.' -ForegroundColor Green
