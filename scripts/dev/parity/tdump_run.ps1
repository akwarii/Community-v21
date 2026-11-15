<#
.SYNOPSIS
    Runs the 7 servers and the client into the world with FLYFF_TABLE_DUMP=<Out>\dump, so every loader with a TDumpStruct hook
    writes <Out>\dump_struct_<exe>.txt. Lists the dump files at the end.
.EXAMPLE
    .\tdump_run.ps1 -Out Output\parity\before -Build
#>
param([Parameter(Mandatory)][string]$Out, [switch]$Build)
$ErrorActionPreference = 'Continue'
$root = Resolve-Path (Join-Path $PSScriptRoot '..\..\..')
Set-Location $root
New-Item -ItemType Directory -Force $Out | Out-Null
$Out = Resolve-Path $Out
if ($Build) {
    .\build.ps1 -StopServers *> "$Out\build.txt"
    $e = (Select-String -Path "$Out\build.txt" -Pattern 'error C|error LNK|error MSB').Count
    "build errors: $e"
    if ($e -gt 0) { exit 1 }
}
Remove-Item "$Out\dump_*" -EA 0
$env:FLYFF_TABLE_DUMP = "$Out\dump"
# no smoke step: the dump slows the database server down
& .\scripts\dev\client-run.ps1 -Out "$Out\client" *> "$Out\client.txt"
Get-Process Neuz,'?. *' -EA 0 | Stop-Process -Force
Remove-Item Env:FLYFF_TABLE_DUMP
Get-Content "$Out\client.txt"
Get-ChildItem "$Out\dump_*" | ForEach-Object { "{0} {1:N0} bytes" -f $_.Name, $_.Length }
