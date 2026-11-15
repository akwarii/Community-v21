<#
.SYNOPSIS
    Moves the downloaded asset folders of Data\Resource into Data\Resource\Assets (the layout the code expects since the
    data/asset split). Run it once after copying an asset package (or an older checkout's assets) into Data\Resource.

.DESCRIPTION
    Asset folders: Icon, Item, Model, Music, SFX, Skill, Sound, Theme, Weather, World (and Effect, Font, Texture when present).
    A folder that already exists in Assets is merged (files of the flat folder win) and the flat folder removed.
    Data\Resource\Music\default.bgm, if an old checkout left it there, is not an asset: it is skipped (the list is Audio\default.bgm now).
    Also renames the four Obj_ AzriaThicket0N.o3d model files (no space after Obj_).
    Stop the servers and the client first (they hold files open). Safe to run twice.
#>
param([string]$Resource = (Join-Path $PSScriptRoot 'Data\Resource'))
$ErrorActionPreference = 'Stop'
$assets = Join-Path $Resource 'Assets'
New-Item -ItemType Directory -Force $assets | Out-Null
$moved = 0
foreach ($name in 'Icon', 'Item', 'Model', 'Music', 'SFX', 'Skill', 'Sound', 'Theme', 'Weather', 'World', 'Effect', 'Font', 'Texture') {
    $src = Join-Path $Resource $name
    if (-not (Test-Path -LiteralPath $src)) { continue }
    $dst = Join-Path $assets $name
    $old = Join-Path $src 'default.bgm'
    if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old }   # tracked music list of an old checkout (Audio\default.bgm now)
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
}
"$moved folder(s) moved into $assets"
# four model files whose name starts with a space (the model table cannot hold a leading space): Obj_ AzriaThicket0N.o3d
foreach ($n in 1..4) {
    $old = Join-Path $assets "Model\Obj_ AzriaThicket0$n.o3d"
    if (Test-Path -LiteralPath $old) { Rename-Item -LiteralPath $old -NewName "Obj_AzriaThicket0$n.o3d"; "renamed Obj_ AzriaThicket0$n.o3d" }
}
