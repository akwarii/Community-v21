<#
.SYNOPSIS
    Starts the 7 servers and the client, logs in as test/test and enters the world (screenshot).

.DESCRIPTION
    The client must run with Data\Resource as working directory. The account field is prefilled from neuz.ini and the
    password field has the focus, so the login is keyboard only: type the password, Enter (login), Enter (default
    server and channel), Enter (leftmost character). The character PIN is off (FLFlyffConfig without config.ini; set
    FLYFF_2ND_PASSWORD=1 for the servers and the client to get the PIN pad back).
    -WorldWaitMs: wait after the last Enter before the screenshot; short (3500) to catch the area banner.

.EXAMPLE
    .\client-run.ps1 -Out C:\Temp\run          # writes C:\Temp\run-world.png
#>
param([string]$Out = (Join-Path $env:TEMP 'neuz'), [int]$WorldWaitMs = 35000)

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$program = Join-Path $root 'Data\Program'
$act = Join-Path $PSScriptRoot 'client-act.ps1'

Get-Process Neuz -ErrorAction SilentlyContinue | Stop-Process -Force
$servers = @()
foreach ($n in '1. Account.exe', '2. Certifier.exe', '3. Database.exe', '4. Core.exe', '5. Login.exe', '6. Cache.exe', '7. World.exe') {
    $p = Start-Process (Join-Path $program $n) -WorkingDirectory $program -PassThru
    $servers += [pscustomobject]@{ Name = $n; Process = $p }
    # a server sets its window title once it is ready (the database server loads all tables first, slower with test dumps):
    # wait for it, so the next server does not try to connect too early and give up
    $t0 = Get-Date
    while (-not $p.HasExited -and [string]::IsNullOrEmpty($p.MainWindowTitle) -and ((Get-Date) - $t0).TotalSeconds -lt 120) { Start-Sleep -Milliseconds 500; $p.Refresh() }
    Start-Sleep -Seconds $(if ($n -like '7*') { 40 } else { 6 })
}
$dead = @($servers | Where-Object { $_.Process.HasExited } | ForEach-Object { $_.Name })
if ($dead.Count -gt 0) { Write-Error "servers exited before the client start: $($dead -join ', ') (see Data\Program\Log)"; exit 1 }

# the login is keyboard only and relies on the account saved in the git-ignored Data\Resource\neuz.ini
# (a fresh checkout or worktree has none: copy it from the main checkout)
$ini = Join-Path $root 'Data\Resource\neuz.ini'
if (-not (Test-Path $ini) -or -not (Select-String -Path $ini -Pattern '^account "' -Quiet)) {
    Write-Warning "no saved account in ${ini}: the login will stop at the account field (copy neuz.ini from a checkout that has one)"
}

$p = Start-Process (Join-Path $root 'Client\Neuz.exe') -WorkingDirectory (Join-Path $root 'Data\Resource') -PassThru
$t = 0
while ($t -lt 60) {
    Start-Sleep -Seconds 1; $p.Refresh()
    if ($p.MainWindowHandle -ne 0 -and $p.MainWindowTitle -eq 'FLYFF') { break }
    $t++
}
Start-Sleep -Seconds 6

# password, login, default server, leftmost character
& $act -Steps "t:test;k:0D;w:2000;k:0D;w:2000;k:0D;w:$WorldWaitMs" -Out "$Out-world.png" -After 0 | Out-Null
"in world: $Out-world.png"
