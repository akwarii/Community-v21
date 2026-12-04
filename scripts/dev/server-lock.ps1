<#
.SYNOPSIS
    Dot-source helper: the lock that keeps parallel sessions from starting the servers (fixed ports, one SQL database) at the same time.

.DESCRIPTION
    The lock is Output\smoke\servers.lock of the MAIN checkout (found through git, so it is the same file from every worktree);
    its content is one line: "<who>, <time>: <what> (pid N)". Enter-ServerLock waits for a free lock (and for no server process
    left running), Exit-ServerLock releases it. A lock older than -StaleHours is treated as left over and taken over.
    Use:  . (Join-Path $PSScriptRoot 'server-lock.ps1'); Enter-ServerLock 'what I do'; try { ... } finally { Exit-ServerLock }
#>
function Get-ServerLockPath {
    $common = (& git -C $PSScriptRoot rev-parse --path-format=absolute --git-common-dir).Trim()
    $main = Split-Path ($common -replace '/', '\') -Parent
    Join-Path $main 'Output\smoke\servers.lock'
}
function Enter-ServerLock {
    param([Parameter(Mandatory)][string]$What, [int]$WaitMinutes = 30, [double]$StaleHours = 3)
    $script:ServerLockPath = Get-ServerLockPath
    New-Item -ItemType Directory -Force (Split-Path $script:ServerLockPath) | Out-Null
    $deadline = (Get-Date).AddMinutes($WaitMinutes)
    while ($true) {
        $held = Test-Path $script:ServerLockPath
        if ($held -and ((Get-Date) - (Get-Item $script:ServerLockPath).LastWriteTime).TotalHours -gt $StaleHours) {
            Write-Warning "taking over a stale lock: $(Get-Content $script:ServerLockPath -Raw)"; $held = $false
        }
        # a run of someone who did not take the lock also shows as running servers
        $busy = @(Get-Process -ErrorAction SilentlyContinue | Where-Object { $_.Name -match '^[1-7]\. (Account|Certifier|Database|Core|Login|Cache|World)$' }).Count -gt 0
        if (-not $held -and -not $busy) { break }
        if ((Get-Date) -gt $deadline) {
            throw "server lock still held after $WaitMinutes min: $(if ($held) { Get-Content $script:ServerLockPath -Raw } else { 'server processes are running' })"
        }
        Write-Host "waiting for the server lock ($(if ($held) { (Get-Content $script:ServerLockPath -Raw).Trim() } else { 'servers running' }))"
        Start-Sleep -Seconds 20
    }
    "$What, $(Get-Date -Format s) (pid $PID)" | Set-Content $script:ServerLockPath -Encoding UTF8
}
function Exit-ServerLock {
    if ($script:ServerLockPath -and (Test-Path $script:ServerLockPath) -and ((Get-Content $script:ServerLockPath -Raw) -match "pid $PID\)")) {
        Remove-Item $script:ServerLockPath -Force
    }
}
