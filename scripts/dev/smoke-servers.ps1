<#
.SYNOPSIS
    Starts the 7 servers from Data\Program, waits, collects the error lines of the new logs, stops them.

.DESCRIPTION
    Writes status.txt, logs.txt and errors.txt into -Out. Compare two runs with compare-errors.ps1.
    Takes about 100 seconds. The world server gets -WorldWait seconds (default 40) to start: late loaders (the scheduled event tables of Event/, after the core server connection) need about 90. Stop any running Neuz / server process first (they lock Data\Resource\Define\*.h).
    Build first with build.ps1 (it copies the binaries into Data\Program).
#>
param([Parameter(Mandatory)][string]$Out, [int]$WorldWait = 40, [string]$ExeDir = '')

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$program = Join-Path $root 'Data\Program'
# -ExeDir: run other builds of the exes (Bins\Asan\Run) with Data\Program as the working directory; a server writes its Log folder next to its exe
if (-not $ExeDir) { $ExeDir = $program }
$logDir = Join-Path $ExeDir 'Log'
New-Item -ItemType Directory -Force $Out | Out-Null

$before = @{}
Get-ChildItem $logDir -File -ErrorAction SilentlyContinue | ForEach-Object { $before[$_.Name] = $true }

$names = '1. Account.exe', '2. Certifier.exe', '3. Database.exe', '4. Core.exe', '5. Login.exe', '6. Cache.exe', '7. World.exe'
$procs = @(); $status = @()
foreach ($n in $names) {
    $p = Start-Process -FilePath (Join-Path $ExeDir $n) -WorkingDirectory $program -PassThru
    # a server sets its window title once it is ready (the database server loads all tables first, slower with test dumps):
    # wait for it, so the next server does not try to connect too early and give up
    $t0 = Get-Date
    while (-not $p.HasExited -and [string]::IsNullOrEmpty($p.MainWindowTitle) -and ((Get-Date) - $t0).TotalSeconds -lt 120) { Start-Sleep -Milliseconds 500; $p.Refresh() }
    Start-Sleep -Seconds $(if ($n -like '7*') { $WorldWait } else { 7 })
    $p.Refresh()
    $status += ('{0,-18} exited={1}  title={2}' -f $n, $p.HasExited, $p.MainWindowTitle)
    $procs += $p
}
Start-Sleep -Seconds 20
$status | Set-Content (Join-Path $Out 'status.txt')

$new = Get-ChildItem $logDir -File | Where-Object { -not $before.ContainsKey($_.Name) }
$report = @()
foreach ($f in $new) {
    $lines = Get-Content $f.FullName -ErrorAction SilentlyContinue
    $err = $lines | Where-Object { $_ -match '(?i)error|fail|exception|assert|cannot|can''t' }
    $report += '{0}  lines={1}  errorLines={2}' -f $f.Name, @($lines).Count, @($err).Count
    $err | Select-Object -First 40 | ForEach-Object { "    $($f.Name) :: $_" } | Add-Content (Join-Path $Out 'errors.txt')
}
$report | Set-Content (Join-Path $Out 'logs.txt')

foreach ($p in $procs) { try { if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force } } catch {} }
Start-Sleep -Seconds 3
"done: $($new.Count) new log files"
