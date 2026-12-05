<#
.SYNOPSIS
    Dot-source helper: the lock that keeps parallel sessions from starting the servers (fixed ports, one SQL database) at the same time.

.DESCRIPTION
    The lock is Output\smoke\servers.lock of the MAIN checkout (found through git, so it is the same file from every worktree);
    its content is one line: "<who>, <time> (pid N)". Enter-ServerLock waits for a free lock (and for no server process left
    running) and creates the file exclusively, so two waiters cannot both get it; Exit-ServerLock releases it.
    A lock is treated as left over (and taken over) when the pid it names is gone, or - for a lock written by something that names
    no pid - when it is older than -StaleHours. smoke-asan.ps1, leakcheck.ps1 and soak.ps1 use it; the older scripts
    (smoke-servers.ps1, client-run.ps1, setup-server.ps1) do not, so run those only while nobody else holds the lock.
    Use:  . (Join-Path $PSScriptRoot 'server-lock.ps1'); Enter-ServerLock 'what I do'; try { ... } finally { Exit-ServerLock }
#>
function Get-ServerLockPath {
    $common = (& git -C $PSScriptRoot rev-parse --path-format=absolute --git-common-dir).Trim()
    $main = Split-Path ($common -replace '/', '\') -Parent
    Join-Path $main 'Output\smoke\servers.lock'
}
function Test-ServerLockStale([string]$Path, [double]$StaleHours) {
    $text = ''
    try { $text = [IO.File]::ReadAllText($Path) } catch { return $false }
    $age = ((Get-Date) - (Get-Item $Path -ErrorAction SilentlyContinue).LastWriteTime).TotalHours
    if ($text -match '\(pid (\d+)\)') {
        # a holder that is gone (give a fresh file a moment: the pid is written right after the create)
        return (-not (Get-Process -Id ([int]$Matches[1]) -ErrorAction SilentlyContinue)) -and ($age * 60 -gt 1)
    }
    return $age -gt $StaleHours
}
function Enter-ServerLock {
    param([Parameter(Mandatory)][string]$What, [int]$WaitMinutes = 30, [double]$StaleHours = 3)
    $script:ServerLockPath = Get-ServerLockPath
    New-Item -ItemType Directory -Force (Split-Path $script:ServerLockPath) | Out-Null
    $deadline = (Get-Date).AddMinutes($WaitMinutes)
    while ($true) {
        if ((Test-Path $script:ServerLockPath) -and (Test-ServerLockStale $script:ServerLockPath $StaleHours)) {
            Write-Warning "taking over a stale lock: $([IO.File]::ReadAllText($script:ServerLockPath).Trim())"
            Remove-Item $script:ServerLockPath -Force -ErrorAction SilentlyContinue
        }
        # a run of someone who did not take the lock also shows as running servers
        $busy = @(Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^[1-7]\. (Account|Certifier|Database|Core|Login|Cache|World)$' }).Count -gt 0
        if (-not $busy) {
            try {
                $fs = [IO.File]::Open($script:ServerLockPath, [IO.FileMode]::CreateNew, [IO.FileAccess]::Write, [IO.FileShare]::Read)   # fails when it exists
                $bytes = [Text.Encoding]::UTF8.GetBytes("$What, $(Get-Date -Format s) (pid $PID)")
                $fs.Write($bytes, 0, $bytes.Length); $fs.Close()
                return
            } catch [IO.IOException] { }
        }
        if ((Get-Date) -gt $deadline) {
            throw "server lock still held after $WaitMinutes min: $(if (Test-Path $script:ServerLockPath) { [IO.File]::ReadAllText($script:ServerLockPath) } else { 'server processes are running' })"
        }
        Write-Host "waiting for the server lock ($(if (Test-Path $script:ServerLockPath) { ([IO.File]::ReadAllText($script:ServerLockPath)).Trim() } else { 'servers running' }))"
        Start-Sleep -Seconds 20
    }
}
function Exit-ServerLock {
    if ($script:ServerLockPath -and (Test-Path $script:ServerLockPath) -and (([IO.File]::ReadAllText($script:ServerLockPath)) -match "pid $PID\)")) {
        Remove-Item $script:ServerLockPath -Force
    }
}
