<#
.SYNOPSIS
    Runs the 7 servers of the leak check build (build.ps1 -LeakCheck), closes them normally and collects the CRT debug heap leak reports.

.DESCRIPTION
    The leak report of the debug CRT is written when a process EXITS NORMALLY, so the servers are closed with CloseMainWindow (WM_CLOSE),
    last started first, not killed. Each server writes <Out>\leaks-<name>.txt (FLYFF_LEAK_FILE, see LeakCheck.h); leaks.txt is a summary:
    per server the number of leaked blocks and bytes and the most frequent block sizes. A server that does not leave within -CloseWait
    seconds is killed and has no report (listed).
    Reading the result: the report has no call stacks. Long-lived data (tables, the world, singletons) is never freed at exit in this code
    base, so a big absolute number is normal; the use is DIFFERENCES: run twice (idle, then after load such as a client session or a
    longer -RunSeconds) and compare the size histograms, or check that a suspected object type is (not) in the dump.
    Takes the server lock (server-lock.ps1).

.PARAMETER RunSeconds  Time the servers run before they are closed, after the last one is up (default 30).
.PARAMETER CloseWait   Seconds a server gets to exit after WM_CLOSE (default 120).
#>
param([Parameter(Mandatory)][string]$Out, [int]$WorldWait = 60, [int]$RunSeconds = 30, [int]$CloseWait = 120)

$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$run = Join-Path $root 'Bins\Leak\Run'
$program = Join-Path $root 'Data\Program'
if (-not (Test-Path (Join-Path $run '7. World.exe'))) { throw "no leak check build in ${run}: run  build.ps1 -LeakCheck  first" }
New-Item -ItemType Directory -Force $Out | Out-Null
$Out = (Resolve-Path $Out).Path
Get-ChildItem $Out -Filter 'leaks*' -File -ErrorAction SilentlyContinue | Remove-Item -Force   # reports of an earlier run
. (Join-Path $PSScriptRoot 'server-lock.ps1')

$names = '1. Account', '2. Certifier', '3. Database', '4. Core', '5. Login', '6. Cache', '7. World'
$procs = @()
Enter-ServerLock 'leakcheck.ps1'
try {
    foreach ($n in $names) {
        $env:FLYFF_LEAK_FILE = Join-Path $Out ("leaks-" + ($n -replace '^\d\. ', '') + '.txt')
        $p = Start-Process -FilePath (Join-Path $run "$n.exe") -WorkingDirectory $program -PassThru
        $t0 = Get-Date
        while (-not $p.HasExited -and [string]::IsNullOrEmpty($p.MainWindowTitle) -and ((Get-Date) - $t0).TotalSeconds -lt 180) { Start-Sleep -Milliseconds 500; $p.Refresh() }
        Start-Sleep -Seconds $(if ($n -like '7*') { $WorldWait } else { 7 })
        $procs += [pscustomobject]@{ Name = $n; Process = $p }
    }
    Remove-Item Env:\FLYFF_LEAK_FILE -ErrorAction SilentlyContinue
    Start-Sleep -Seconds $RunSeconds
    $killed = @()
    foreach ($e in ($procs | Sort-Object { $names.IndexOf($_.Name) } -Descending)) {
        if ($e.Process.HasExited) { $killed += "$($e.Name) (had already exited: exit $($e.Process.ExitCode))"; continue }
        [void]$e.Process.CloseMainWindow()
        if (-not $e.Process.WaitForExit($CloseWait * 1000)) { $killed += "$($e.Name) (did not close in $CloseWait s, killed: no report)"; Stop-Process -Id $e.Process.Id -Force }
    }
} finally {
    foreach ($e in $procs) { try { if (-not $e.Process.HasExited) { Stop-Process -Id $e.Process.Id -Force } } catch {} }
    Exit-ServerLock
}

$sum = @()
foreach ($f in Get-ChildItem $Out -Filter 'leaks-*.txt') {
    $lines = [IO.File]::ReadAllLines($f.FullName, [Text.Encoding]::GetEncoding(28591))
    $blocks = @($lines | Where-Object { $_ -match 'block at 0x[0-9A-Fa-f]+, (\d+) bytes long' } | ForEach-Object { [int]$Matches[1] })
    $sum += "== $($f.BaseName): $($blocks.Count) leaked blocks, $(($blocks | Measure-Object -Sum).Sum) bytes"
    $sum += ($blocks | Group-Object | Sort-Object { $_.Count * [int]$_.Name } -Descending | Select-Object -First 12 | ForEach-Object { '    {0,8} x {1,8} bytes = {2,10}' -f $_.Count, $_.Name, ($_.Count * [int]$_.Name) })
}
if ($killed) { $sum += ''; $sum += 'NO REPORT: ' + ($killed -join '; ') }
$sum | Set-Content (Join-Path $Out 'leaks.txt')
$sum
