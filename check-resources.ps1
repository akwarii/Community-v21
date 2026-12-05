<#
.SYNOPSIS
    Checks that the resource files the code and the index files refer to exist in Data\Resource.

.DESCRIPTION
    1. resource.txt (client pack manifest): every file / wildcard must match something.
    2. Project.toml and Define/DefineList.csv (paths relative to Define/): every quoted file name must exist; every table of Text\<language>\index.csv must exist.
    3. Source\GameSource: every string literal that looks like a data file name (.txt .script .csv .strings .ini .toml ...)
       must exist, unless it is on the allow list below (runtime output, optional, per-language or built at run time).
       The Launcher sources are skipped: they name files next to Launcher.exe (launcher.toml, news.toml, manifest.txt), not Data\Resource files.
    4. Language files: for every language of Text/Languages.toml the ChatFilter / ForbiddenNames files exist.

    Exits with 1 when something is missing, so it can run in CI. Run it after moving or renaming resource files.
#>
param([string]$Root = $PSScriptRoot, [switch]$Assets)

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
foreach ($f in 'Project.toml') {
    $base = if ($f -like 'Define/*') { 'Define/' } else { '' }
    foreach ($line in Get-Content (Join-Path $res $f)) {
        if ($line -match '^\s*(//|#)') { continue }
        if ($line -match '"((?!Client[\\/])[^"]+\.[A-Za-z]+)"' -and -not (Exists ($base + $Matches[1]))) { Report $f $Matches[1] }   # Client\ assets are not in the repo
    }
}

foreach ($row in (Get-Content (Join-Path $res 'Define/DefineList.csv') | Where-Object { $_ -notmatch '^\s*(//|#)' } | ConvertFrom-Csv)) {
    if (-not (Exists ('Define/' + $row.file))) { Report 'Define/DefineList.csv' $row.file }
}

# 2b. text catalog: every table of Text\<language>\index.csv exists (a language folder without index.csv holds only word lists)
foreach ($lang in Get-ChildItem (Join-Path $res 'Text') -Directory) {
    $index = Join-Path $lang.FullName 'index.csv'
    if (-not (Test-Path $index)) { if ($lang.Name -eq 'English') { Report 'Text' 'English\index.csv' }; continue }
    foreach ($row in Import-Csv $index) {
        if (-not (Exists ("Text/$($lang.Name)/" + $row.file))) { Report "Text/$($lang.Name)/index.csv" $row.file }
    }
}

# 3. literals in the game source
$allow = @(
    'neuz.ini', 'regInfo.dat', 'resolution', 'ToolTip.ini', 'drop.txt',   # written by the client / the servers at run time
    'config.ini', 'EveSchoolAccount.txt', 'IPCut.ini', 'index.csv', 'dialog.csv',         # optional
    '/Letters.toml',                                                     # Text/<language>/Letters.toml, folder joined at run time
    'GameGuard.strings',                                                 # GameGuard asset (GameGuard is off), in no package
    'readme.txt',                                                        # DirectX sample helper (dxutil.cpp), not a resource
    # Rainbow Race minigame descriptions: bare names joined to DIR_INFO (Window/Info/) at run time
    'RRMinigameKawiBawiBo.txt', 'RRMinigameDice.txt', 'RRMinigameArithmetic.txt', 'RRMinigameStopwatch.txt', 'RRMinigameTyping.txt',
    'RRMinigameCard.txt', 'RRMinigameLadder.txt',
    # window descriptions of the Baruna / costume jewel and mix windows: in no package (MISSING_ASSETS.md), the window stays empty
    'Window/Info/SmeltJewelBaruna.txt', 'Window/Info/SmeltJewelCostume.txt', 'Window/Info/SmeltMixCostume.txt', 'Window/Info/SmeltMixMaterial.txt',
    'Window/Info/SmeltRemoveJewelBaruna.txt', 'Window/Info/SmeltRemoveJewelCostume.txt'
)
$dataExt = 'txt|script|csv|strings|ini|toml|inc|fx|vsh|bgm|des'
$assetExt = 'bmp|tga|dds|jpg|png|o3d|ani|chr|sfx|wav|ogg|mp3|lnd|wld|rgn|dyo'
# folders that are downloads (git-excluded): a missing file there is an asset gap, not a broken reference
$assetDirs = @('Assets')   # Data\Resource\Assets holds the downloaded asset folders
# DIR_* resource folders, as Common\path.h defines them
$dirs = @{}
foreach ($m in [regex]::Matches([System.IO.File]::ReadAllText((Join-Path $Root 'Source\GameSource\Common\path.h')), '#define\s+(DIR_\w+)\s+_T\(\s*"([^"]*)"\s*\)')) {
    $dirs[$m.Groups[1].Value] = $m.Groups[2].Value -replace '\\\\', '/'
}
$seen = @{}
$assetMissing = [System.Collections.Generic.List[string]]::new()
function Check-Literal($file, $name) {
    if ($allow -contains $name -or $allow -contains (Split-Path $name -Leaf) -or $seen.ContainsKey($name)) { return }
    $script:seen[$name] = $true
    if ((Exists $name) -or (Test-Path -LiteralPath (Join-Path $Root "Data\Program\$name"))) { return }   # server .ini files live in Data\Program
    $top = ($name -split '/')[0]
    if ($assetDirs -contains $top -or $name -match "\.($assetExt)$") { $script:assetMissing.Add("${file}: $name"); return }
    Report $file $name
}
Get-ChildItem (Join-Path $Root 'Source\GameSource') -Recurse -Include *.cpp, *.h | Where-Object { $_.FullName -notmatch '\\Launcher\\' } | ForEach-Object {
    $file = $_.Name
    $text = [System.IO.File]::ReadAllText($_.FullName, [System.Text.Encoding]::GetEncoding(1252))
    $text = [regex]::Replace($text, '(?m)^\s*//.*$', '')   # commented-out code
    $text = [regex]::Replace($text, '(?s)/\*.*?\*/', '')    # and commented-out blocks
    # MakePath( DIR_X, "name" ) and MakePath( DIR_THEME, <language>, "name" ): the language is English (the only theme in use)
    $makePathRx = 'MakePath\(\s*(?:_T\(\s*)?(DIR_\w+)\s*\)?\s*,\s*(?:(g_xFlyffConfig->GetMainLanguage\(\s*\))\s*,\s*)?(?:_T\(\s*)?"([^"]+)"'
    foreach ($m in [regex]::Matches($text, $makePathRx)) {
        $dir = $dirs[$m.Groups[1].Value]
        if ($null -eq $dir) { continue }
        $lang = if ($m.Groups[2].Success) { 'English/' } else { '' }
        $name = $m.Groups[3].Value -replace '\\\\', '/'
        if ($name -notmatch "\.($dataExt|$assetExt)$") { continue }
        Check-Literal $file ($dir + $lang + $name)
    }
    $text = [regex]::Replace($text, $makePathRx, '')
    # plain literals: "Folder/name.ext" or "Folder\\name.ext"; a bare name of the newer extensions is joined to a folder
    # elsewhere (a variable, a ternary), so only bare names of the classic table extensions are checked at the root
    foreach ($m in [regex]::Matches($text, "`"([A-Za-z0-9_\-/\\]+\.(?:$dataExt))`"")) {
        $name = $m.Groups[1].Value -replace '\\\\', '/'
        if ($name -notmatch '/' -and $name -notmatch '\.(txt|script|csv|strings|ini|toml)$') { continue }
        Check-Literal $file $name
    }
}
if ($assetMissing.Count) {
    Write-Host ("note     {0} files of the asset folders are referenced but missing (downloads; -Assets lists them)" -f $assetMissing.Count)
    if ($Assets) { $assetMissing | Sort-Object | ForEach-Object { Write-Host "ASSET    $_" } }
}

# 4. per-language lists
$lang = Get-Content (Join-Path $res 'Text/Languages.toml') -Encoding UTF8 | Where-Object { $_ -match '^path\s*=' }
foreach ($l in $lang) {
    if ($l -match '"(\w+)') {
        $folder = $Matches[1]
        foreach ($base in 'ChatFilter', 'ForbiddenNames') {
            if (-not (Exists "Text/$folder/$base.txt")) { Write-Host "note     language list Text/$folder/$base.txt does not exist (the English one is used)" }
        }
    }
}

if ($bad) { Write-Host "$bad missing"; exit 1 }
Write-Host 'All referenced resource files exist.'
