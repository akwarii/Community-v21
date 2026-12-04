<#
.SYNOPSIS
    Runs the 7-server smoke test with the AddressSanitizer build (build.ps1 -Asan) and collects the ASan reports.

.DESCRIPTION
    Same as smoke-servers.ps1 (status.txt, logs.txt, errors.txt in -Out), plus:
      asan.<pid>   the raw reports (ASAN_OPTIONS log_path), one file per process that hit an error
      asan.txt     one block per report: error kind, the first frames, the process; "no ASan report" when clean.
    ASan on Windows stops the process at the first error (no continue-on-error), so a report means that server is
    gone: fix or suppress it (scripts\dev\asan-known.txt) and run again to reach the next one. Leak detection does not exist
    on Windows (no LeakSanitizer); see the leak check notes in CLAUDE.md.
    Known, accepted reports (asan-known.txt: one regex per line on the "kind + top frame" line) are listed separately and
    do not make the script exit 1; any other report does.
    Takes the server lock (server-lock.ps1). The ASan exes are slower: the world server needs about twice the start-up time (-WorldWait 100).

.EXAMPLE
    .\build.ps1 -Asan -MaxCpu 4
    .\scripts\dev\smoke-asan.ps1 -Out Output\smoke\asan-1
#>
param([Parameter(Mandatory)][string]$Out, [int]$WorldWait = 100)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$run = Join-Path $root 'Bins\Asan\Run'
if (-not (Test-Path (Join-Path $run '7. World.exe'))) { throw "no ASan build in ${run}: run  build.ps1 -Asan  first" }
if (-not (Test-Path $Out)) { New-Item -ItemType Directory -Force $Out | Out-Null }
$Out = (Resolve-Path $Out).Path
. (Join-Path $PSScriptRoot 'server-lock.ps1')

Enter-ServerLock 'smoke-asan.ps1'
try {
    # log_path: one file per process (asan.<pid>); symbolize with the pdb next to the exes. Defaults otherwise.
    $env:ASAN_OPTIONS = "log_path='$Out\asan' print_summary=1 symbolize=1"   # space separated + quoted: ':' would clash with the drive letter
    Get-ChildItem $Out -File -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^asan\.(\d+|txt)$' } | Remove-Item -Force   # reports of an earlier run
    & (Join-Path $PSScriptRoot 'smoke-servers.ps1') -Out $Out -WorldWait $WorldWait -ExeDir $run
} finally {
    # smoke-servers.ps1 stops its servers itself; after an error in it some may still run: leave none behind
    Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.Path -and $_.Path -like "$run\*" } | Stop-Process -Force -ErrorAction SilentlyContinue
    Remove-Item Env:\ASAN_OPTIONS -ErrorAction SilentlyContinue
    Exit-ServerLock
}

$known = @()
$knownFile = Join-Path $PSScriptRoot 'asan-known.txt'
if (Test-Path $knownFile) { $known = @(Get-Content $knownFile | Where-Object { $_ -and $_ -notmatch '^\s*#' }) }
$blocks = @(); $unknown = 0
foreach ($f in Get-ChildItem $Out -File -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^asan\.\d+$' }) {
    $lines = @(Get-Content $f.FullName)
    $i = ($lines | Select-String -Pattern 'ERROR: AddressSanitizer' | Select-Object -First 1)
    if (-not $i) { continue }
    $head = $lines[($i.LineNumber - 1)..([Math]::Min($i.LineNumber + 9, $lines.Count - 1))]
    $frame = ($lines | Where-Object { $_ -match '^\s+#0 ' } | Select-Object -First 1)
    $key = ($head[0] -replace '==\d+==', '' -replace '0x[0-9a-f]+', '0x') + ' @ ' + ($frame -replace '^\s*#0 0x[0-9a-f]+ ', '')
    $isKnown = $false; foreach ($k in $known) { if ($key -match $k) { $isKnown = $true; break } }
    if (-not $isKnown) { $unknown++ }
    $blocks += "---- $($f.Name)  $(if ($isKnown) { '[known]' } else { '[NEW]' })`r`n$key`r`n" + ($head -join "`r`n")
}
$summary = if ($blocks) { $blocks -join "`r`n`r`n" } else { 'no ASan report' }
$summary | Set-Content (Join-Path $Out 'asan.txt')
$summary
if ($unknown -gt 0) { Write-Host "$unknown ASan report(s) not in asan-known.txt" -ForegroundColor Red; exit 1 }
