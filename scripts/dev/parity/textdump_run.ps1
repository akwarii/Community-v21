<#
.SYNOPSIS
    Starts World.exe and Neuz.exe alone with FLYFF_TEXT_DUMP=<Out>\text, waits until they have loaded the text catalog
    (75 s), stops them and lists the dumps (one per program).
.EXAMPLE
    .\textdump_run.ps1 -Out Output\parity\text-before
#>
param([Parameter(Mandatory)][string]$Out, [int]$WaitSeconds = 75)
$root = Resolve-Path (Join-Path $PSScriptRoot '..\..\..')
Set-Location $root
New-Item -ItemType Directory -Force $Out | Out-Null
$Out = Resolve-Path $Out
Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force
Remove-Item "$Out\text*" -EA 0
$env:FLYFF_TEXT_DUMP = "$Out\text"
Start-Process 'Data\Program\7. World.exe' -WorkingDirectory 'Data\Program' | Out-Null
Start-Process 'Client\Neuz.exe' -WorkingDirectory 'Data\Resource' | Out-Null
Start-Sleep -Seconds $WaitSeconds
Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force
Remove-Item Env:FLYFF_TEXT_DUMP
Get-ChildItem "$Out" | ForEach-Object { "{0} {1:N0} bytes" -f $_.Name, $_.Length }
