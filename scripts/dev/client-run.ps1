<#
.SYNOPSIS
    Starts the 7 servers and the client, logs in as test/test and stops at the character PIN pad (screenshot).

.DESCRIPTION
    The client must run with Data\Resource as working directory. The account field is prefilled from neuz.ini, so
    only the password is typed. The PIN pad is shuffled: read <Out>-pin.png, find the digit button and click it with
    client-act.ps1 (PIN of the test character 'Tester' is 7777; press the button with the arrow at the end to enter).
    Needs the 1600x1200 client window of this machine's neuz.ini; the click coordinates below assume it.

.EXAMPLE
    .\client-run.ps1 -Out C:\Temp\run          # writes C:\Temp\run-pin.png
#>
param([string]$Out = (Join-Path $env:TEMP 'neuz'))

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$program = Join-Path $root 'Data\Program'
$act = Join-Path $PSScriptRoot 'client-act.ps1'

Get-Process Neuz -ErrorAction SilentlyContinue | Stop-Process -Force
foreach ($n in '1. Account.exe', '2. Certifier.exe', '3. Database.exe', '4. Core.exe', '5. Login.exe', '6. Cache.exe', '7. World.exe') {
    Start-Process (Join-Path $program $n) -WorkingDirectory $program
    Start-Sleep -Seconds $(if ($n -like '7*') { 40 } else { 6 })
}

$p = Start-Process (Join-Path $root 'Client\Neuz.exe') -WorkingDirectory (Join-Path $root 'Data\Resource') -PassThru
$t = 0
while ($t -lt 60) {
    Start-Sleep -Seconds 1; $p.Refresh()
    if ($p.MainWindowHandle -ne 0 -and $p.MainWindowTitle -eq 'FLYFF') { break }
    $t++
}
Start-Sleep -Seconds 6

# password field, login button, then the server / character screens
& $act -Steps 'c:830,551;t:test;c:797,614;w:9000;c:645,493;c:860,493;c:856,732;w:9000;c:615,650;w:1000;c:972,767;w:3000' -Out "$Out-pin.png" -After 2 | Out-Null
"at pin pad: $Out-pin.png"
