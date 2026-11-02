<#
.SYNOPSIS
    Compares the error message SETS of two smoke-servers.ps1 outputs (or two client logs).

.DESCRIPTION
    Timestamps, log file names and "(NNN):" function line numbers are stripped, then the unique messages are
    compared. An empty result means no new and no vanished error. Counts are not compared on purpose.

.EXAMPLE
    .\compare-errors.ps1 smoke-before\errors.txt smoke-after\errors.txt
    .\compare-errors.ps1 Client\Log\Neuz_A.log Client\Log\Neuz_B.log -ClientLog
#>
param(
    [Parameter(Mandatory)][string]$Before,
    [Parameter(Mandatory)][string]$After,
    [switch]$ClientLog
)

function Normalize($path) {
    Get-Content $path | ForEach-Object {
        $l = $_
        if ($ClientLog) { if ($l -notmatch 'ERROR') { return } ; $l = $l -replace '^\[[^\]]*\]\s*', '' }
        else { $l = $l -replace '^\s*\S+\.Name :: \[[^\]]*\]\s*', '' -replace '^\s*\S+ :: \[[^\]]*\]\s*', '' }
        $l -replace '\(\d+\):', '():'
    } | Sort-Object -Unique
}

Compare-Object (Normalize $Before) (Normalize $After) | Out-String -Width 240
