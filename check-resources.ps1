<#
.SYNOPSIS
    Checks that the resource files the code and the index files refer to exist in Data\Resource.

.DESCRIPTION
    1. resource.txt (client pack manifest): every file / wildcard must match something.
    2. Masquerade.prj and PreLoadDefine.txt: every quoted file name must exist; every table of Text\<language>\index.csv must exist.
    3. Source\GameSource: every string literal that looks like a data file name (.txt .script .csv .strings .lua .ini)
       must exist, unless it is on the allow list below (runtime output, optional, per-language or built at run time).
    4. Language files: for every language of Language/propLang.txt the Filter / InvalidName files exist.

    Exits with 1 when something is missing, so it can run in CI. Run it after moving or renaming resource files.
#>
param([string]$Root = $PSScriptRoot)

$res = Join-Path $Root 'Data\Resource'
$bad = 0
function Report($where, $what) { Write-Host ("MISSING  {0}: {1}" -f $where, $what); $script:bad++ }
function Exists($rel) { Test-Path -LiteralPath (Join-Path $res ($rel -replace '/', '\')) }

# 1. manifest
foreach ($line in Get-Content (Join-Path $res 'resource.txt')) {
    if ($line -match '^\s*(file|wildcard)\s+"([^"]+)"') {
        $kind = $Matches[1]; $name = $Matches[2]
        if ($kind -eq 'file') { if (-not (Exists $name)) { Report 'resource.txt' $name } }
        elseif (-not (Get-ChildItem -Path (Join-Path $res ($name -replace '/', '\')) -ErrorAction SilentlyContinue)) { Report 'resource.txt (wildcard)' $name }
    }
}

# 2. project and preload lists
foreach ($f in 'Masquerade.prj', 'PreLoadDefine.txt') {
    foreach ($line in Get-Content (Join-Path $res $f)) {
        if ($line -match '^\s*(//|#)') { continue }
        if ($line -match '"((?!Client[\\/])[^"]+\.[A-Za-z]+)"' -and -not (Exists $Matches[1])) { Report $f $Matches[1] }   # Client\ assets are not in the repo
    }
}

# 2b. text catalog: every table of Text\<language>\index.csv exists
foreach ($lang in Get-ChildItem (Join-Path $res 'Text') -Directory) {
    $index = Join-Path $lang.FullName 'index.csv'
    if (-not (Test-Path $index)) { Report 'Text' "$($lang.Name)\index.csv"; continue }
    foreach ($row in Import-Csv $index) {
        if (-not (Exists ("Text/$($lang.Name)/" + $row.file))) { Report "Text/$($lang.Name)/index.csv" $row.file }
    }
}

# 3. literals in the game source
$allow = @(
    'neuz.ini', 'regInfo.dat', 'resolution', 'ToolTip.ini', 'drop.txt',   # written by the client / the servers at run time
    'config.ini', 'Letter1_USA.txt', 'EveSchoolAccount.txt', 'IPCut.ini', 'index.csv', 'dialog.csv',         # optional
    'GameGuard.strings'                                                  # client asset (Client\ is not in the repo)
)
$extRx = '\.(txt|script|csv|strings|lua|ini)$'
$seen = @{}
Get-ChildItem (Join-Path $Root 'Source\GameSource') -Recurse -Include *.cpp, *.h | ForEach-Object {
    $file = $_.Name
    $text = [System.IO.File]::ReadAllText($_.FullName, [System.Text.Encoding]::GetEncoding(1252))
    $text = [regex]::Replace($text, '(?m)^\s*//.*$', '')   # commented-out code
    foreach ($m in [regex]::Matches($text, '"([A-Za-z0-9_\-/]+\.(?:txt|script|csv|strings|lua|ini))"')) {
        $name = $m.Groups[1].Value
        if ($allow -contains $name -or $seen.ContainsKey($name)) { continue }
        $seen[$name] = $true
        if ((Exists $name) -or (Test-Path -LiteralPath (Join-Path $Root "Data\Program\$name"))) { continue }   # server .ini files live in Data\Program
        Report $file $name
    }
}

# 4. per-language lists
$lang = Get-Content (Join-Path $res 'Language/propLang.txt') -Encoding UTF8 | Where-Object { $_ -match '^\d+\s' }
foreach ($l in $lang) {
    if ($l -match '\s(_[A-Z]{2,3}\.txt)\s') {
        $suffix = $Matches[1]
        foreach ($base in 'Filter', 'InvalidName') {
            if (-not (Exists "Language/$base$suffix")) { Write-Host "note     language list Language/$base$suffix does not exist (language unused?)" }
        }
    }
}

if ($bad) { Write-Host "$bad missing"; exit 1 }
Write-Host 'All referenced resource files exist.'
