<#
.SYNOPSIS
    Starts the 7 servers (optionally the client at its login screen), samples memory and handles of every process for N minutes
    and prints the growth per process. A leak shows as a working set / private bytes / handle count that keeps rising.

.DESCRIPTION
    Samples every -IntervalSec seconds into <Out>\samples.csv (minute, process, working set, private bytes, handles, threads) and prints
    a table: value after the warm-up (-WarmupMinutes: start-up loading is not growth), value at the end and the growth per hour
    (least squares slope after the warm-up, so one spike does not decide). Servers start from Data\Program (normal build), or from
    Bins\Asan\Run with -Asan (slower; a heap error ends the process and its report goes to <Out>\asan.*).
    Takes the server lock (server-lock.ps1) and releases it; stops everything it started.

.PARAMETER Minutes        Length of the sampling phase after the servers are up (default 10).
.PARAMETER IntervalSec    Sample interval (default 15).
.PARAMETER WarmupMinutes  Samples before this are not used for the growth (default 2).
.PARAMETER Client         Also start Client\Neuz.exe (login screen only, nobody logs in) and sample it.
.PARAMETER Asan           Use the AddressSanitizer build (build.ps1 -Asan).
#>
param(
    [int]$Minutes = 10, [int]$IntervalSec = 15, [double]$WarmupMinutes = 2,
    [string]$Out = '', [switch]$Client, [switch]$Asan, [int]$WorldWait = 40
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$program = Join-Path $root 'Data\Program'
if (-not $Out) { $Out = Join-Path $root ('Output\soak\' + (Get-Date -Format 'yyyyMMdd-HHmmss')) }
New-Item -ItemType Directory -Force $Out | Out-Null
$exeDir = if ($Asan) { Join-Path $root 'Bins\Asan\Run' } else { $program }
. (Join-Path $PSScriptRoot 'server-lock.ps1')

function Get-Slope($pts) {      # growth per hour: least squares over (minute, value)
    $n = $pts.Count; if ($n -lt 3) { return [double]::NaN }
    $sx = ($pts | Measure-Object M -Sum).Sum; $sy = ($pts | Measure-Object V -Sum).Sum
    $sxx = ($pts | ForEach-Object { $_.M * $_.M } | Measure-Object -Sum).Sum
    $sxy = ($pts | ForEach-Object { $_.M * $_.V } | Measure-Object -Sum).Sum
    $d = $n * $sxx - $sx * $sx; if ($d -eq 0) { return [double]::NaN }
    60 * ($n * $sxy - $sx * $sy) / $d
}
function Get-Series($rows, $name, $prop) { @($rows | Where-Object { $_.Name -eq $name -and $_.M -ge $WarmupMinutes } | ForEach-Object { [pscustomobject]@{ M = $_.M; V = $_.$prop } }) }

Enter-ServerLock 'soak.ps1'
$procs = @()
try {
    if ($Asan) { $env:ASAN_OPTIONS = "log_path='$Out\asan'"; if ($WorldWait -lt 100) { $WorldWait = 100 } }
    foreach ($n in '1. Account.exe', '2. Certifier.exe', '3. Database.exe', '4. Core.exe', '5. Login.exe', '6. Cache.exe', '7. World.exe') {
        $p = Start-Process -FilePath (Join-Path $exeDir $n) -WorkingDirectory $program -PassThru
        $t0 = Get-Date
        while (-not $p.HasExited -and [string]::IsNullOrEmpty($p.MainWindowTitle) -and ((Get-Date) - $t0).TotalSeconds -lt 180) { Start-Sleep -Milliseconds 500; $p.Refresh() }
        Start-Sleep -Seconds $(if ($n -like '7*') { $WorldWait } else { 7 })
        $procs += [pscustomobject]@{ Name = $n -replace '\.exe$', ''; Process = $p }
    }
    if ($Client) {
        $p = Start-Process -FilePath (Join-Path $root 'Client\Neuz.exe') -WorkingDirectory (Join-Path $root 'Data\Resource') -PassThru
        $procs += [pscustomobject]@{ Name = 'Neuz'; Process = $p }
        Start-Sleep -Seconds 20
    }
    $csv = Join-Path $Out 'samples.csv'
    Write-Host "servers up; sampling $Minutes min every $IntervalSec s -> $csv"
    'minute,process,working_set_mb,private_mb,handles,threads' | Set-Content $csv
    $start = Get-Date; $rows = New-Object System.Collections.ArrayList
    while (((Get-Date) - $start).TotalMinutes -lt $Minutes) {
        $m = ((Get-Date) - $start).TotalMinutes
        foreach ($e in $procs) {
            $e.Process.Refresh()
            if ($e.Process.HasExited) { continue }
            $r = [pscustomobject]@{ M = $m; Name = $e.Name; WS = $e.Process.WorkingSet64 / 1MB; Priv = $e.Process.PrivateMemorySize64 / 1MB; H = $e.Process.HandleCount; T = $e.Process.Threads.Count }
            [void]$rows.Add($r)
            ('{0:N2},{1},{2:N1},{3:N1},{4},{5}' -f $r.M, $r.Name, $r.WS, $r.Priv, $r.H, $r.T) | Add-Content $csv
        }
        Start-Sleep -Seconds $IntervalSec
    }
    $died = @($procs | Where-Object { $_.Process.HasExited } | ForEach-Object { "$($_.Name) (exit $($_.Process.ExitCode))" })
    $report = foreach ($e in $procs) {
        $priv = Get-Series $rows $e.Name 'Priv'
        if ($priv.Count -lt 3) { [pscustomobject]@{ Process = $e.Name; 'priv MB start' = 'too few'; 'priv MB end' = 'samples'; 'priv MB/h' = '(exited?)'; 'ws MB/h' = $null; 'handles start' = $null; 'handles end' = $null; 'handles/h' = $null; 'threads end' = $null }; continue }
        $hnd = Get-Series $rows $e.Name 'H'
        [pscustomobject]@{
            Process = $e.Name
            'priv MB start' = [math]::Round($priv[0].V, 1); 'priv MB end' = [math]::Round($priv[-1].V, 1)
            'priv MB/h' = [math]::Round((Get-Slope $priv), 1); 'ws MB/h' = [math]::Round((Get-Slope (Get-Series $rows $e.Name 'WS')), 1)
            'handles start' = $hnd[0].V; 'handles end' = $hnd[-1].V; 'handles/h' = [math]::Round((Get-Slope $hnd), 1)
            'threads end' = ($rows | Where-Object { $_.Name -eq $e.Name } | Select-Object -Last 1).T
        }
    }
    $text = $report | Format-Table -AutoSize | Out-String -Width 220
    $text | Set-Content (Join-Path $Out 'growth.txt')
    $text
    if ($died) { Write-Host "EXITED during the run: $($died -join ', ')" -ForegroundColor Red }
    Write-Host "Growth is measured after a $WarmupMinutes min warm-up. A few MB/h is allocator and log noise; steady tens of MB/h or rising handles are worth chasing."
} finally {
    foreach ($e in $procs) { try { if (-not $e.Process.HasExited) { Stop-Process -Id $e.Process.Id -Force } } catch {} }
    Remove-Item Env:\ASAN_OPTIONS -ErrorAction SilentlyContinue
    Start-Sleep -Seconds 3
    Exit-ServerLock
}
