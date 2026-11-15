<#
.SYNOPSIS
    Moves the downloaded asset files of Data\Resource into Data\Resource\Assets (the layout the code expects since the
    data/asset split). Run it once after copying an asset package (or an older checkout's assets) into Data\Resource.

.DESCRIPTION
    Asset folders: Icon, Item, Model, Music, SFX, Skill, Sound, Theme, Weather, World (and Effect, Font, Texture when present).
    Item, Model, Skill and World are also the names of tracked data folders: in a folder that holds files tracked by git
    only the untracked files (the downloaded art) move; the tracked tables stay. A folder without tracked files moves whole.
    A folder that already exists in Assets is merged (files of the flat folder win).
    Data\Resource\Music\default.bgm, if an old checkout left it there, is not an asset: it is deleted (the list is Audio\Music.csv now).
    Also renames the four Obj_ AzriaThicket0N.o3d model files (no space after Obj_).
    Needs git (to tell tracked data from downloads). Stop the servers and the client first (they hold files open). Safe to run twice.
#>
param([string]$Resource = (Join-Path $PSScriptRoot 'Data\Resource'))
$ErrorActionPreference = 'Stop'
$Resource = (Resolve-Path $Resource).Path
$assets = Join-Path $Resource 'Assets'
New-Item -ItemType Directory -Force $assets | Out-Null
git -C $Resource rev-parse --is-inside-work-tree *> $null
if ($LASTEXITCODE -ne 0) { throw "$Resource is not in a git checkout: cannot tell tracked data from downloaded assets" }

$moved = 0
foreach ($name in 'Icon', 'Item', 'Model', 'Music', 'SFX', 'Skill', 'Sound', 'Theme', 'Weather', 'World', 'Effect', 'Font', 'Texture') {
    $src = Join-Path $Resource $name
    if (-not (Test-Path -LiteralPath $src)) { continue }
    $dst = Join-Path $assets $name
    $old = Join-Path $src 'default.bgm'
    if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old }   # tracked music list of an old checkout
    $tracked = @(git -C $src ls-files) | ForEach-Object { $_ -replace '/', '\' }
    if ($tracked.Count -eq 0) {
        if (-not (Test-Path -LiteralPath $dst)) {
            Move-Item -LiteralPath $src -Destination $dst
        } else {
            # merge: robocopy moves the files and removes the emptied source folders (exit codes below 8 are success)
            robocopy $src $dst /E /MOVE /NFL /NDL /NJH /NJS /NP | Out-Null
            if ($LASTEXITCODE -ge 8) { throw "robocopy failed for $name ($LASTEXITCODE)" }
            if (Test-Path -LiteralPath $src) { Remove-Item -LiteralPath $src -Recurse -Force }
        }
        "moved $name"
        $moved++
        continue
    }
    # a tracked data folder: move only the untracked files
    $keep = @{}
    foreach ($t in $tracked) { $keep[$t.ToLowerInvariant()] = $true }
    $n = 0
    foreach ($f in Get-ChildItem -LiteralPath $src -Recurse -File) {
        $rel = $f.FullName.Substring($src.Length + 1)
        if ($keep.ContainsKey($rel.ToLowerInvariant())) { continue }
        $to = Join-Path $dst $rel
        New-Item -ItemType Directory -Force (Split-Path $to) | Out-Null
        Move-Item -LiteralPath $f.FullName -Destination $to -Force
        $n++
    }
    # remove the folders the move emptied (never one that still holds a tracked file)
    Get-ChildItem -LiteralPath $src -Recurse -Directory | Sort-Object { $_.FullName.Length } -Descending | ForEach-Object {
        if (-not (Get-ChildItem -LiteralPath $_.FullName -Force)) { Remove-Item -LiteralPath $_.FullName }
    }
    if ($n) { "moved $n downloaded file(s) of $name (its tracked tables stay)"; $moved++ }
}
"$moved folder(s) moved into $assets"
# four model files whose name starts with a space (the model table cannot hold a leading space): Obj_ AzriaThicket0N.o3d
foreach ($n in 1..4) {
    $old = Join-Path $assets "Model\Obj_ AzriaThicket0$n.o3d"
    if (Test-Path -LiteralPath $old) { Rename-Item -LiteralPath $old -NewName "Obj_AzriaThicket0$n.o3d"; "renamed Obj_ AzriaThicket0$n.o3d" }
}
