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

# Asset names with a space at the edge of a name part ("Obj_ AzriaThicket01.o3d", "mvr_PetOwl .dds") lose the space; the tables
# and the code name them without it. An .o3d stores its own file name (a length byte + the name XOR 0xCD) and the names of its
# textures (an int32 length + the name, null included): those strings are rewritten in place, padded with nulls to the same
# length, so nothing else in the file moves. A target that already exists with other content is left alone (reported).
$latin1 = [System.Text.Encoding]::GetEncoding(28591)
$spaced = [ordered]@{
    'Model\Obj_ AzriaThicket01.o3d' = 'Obj_AzriaThicket01.o3d'; 'Model\Obj_ AzriaThicket02.o3d' = 'Obj_AzriaThicket02.o3d'
    'Model\Obj_ AzriaThicket03.o3d' = 'Obj_AzriaThicket03.o3d'; 'Model\Obj_ AzriaThicket04.o3d' = 'Obj_AzriaThicket04.o3d'
    'Model\Texture\Obj_ AzriaThicket01.dds' = 'Obj_AzriaThicket01.dds'; 'Model\Texture\Obj_ AzriaThicket011.dds' = 'Obj_AzriaThicket011.dds'
    'Model\Texture\Obj_ AzriaThicket012.dds' = 'Obj_AzriaThicket012.dds'; 'Model\Texture\Obj_ AzriaThicket04.dds' = 'Obj_AzriaThicket04.dds'
    'Model\Texture\mvr_PetOwl .dds' = 'mvr_PetOwl.dds'; 'Model\Texture\Obj_MaCoPrGr07-02 .dds' = 'Obj_MaCoPrGr07-02.dds'
    'Model\Texture\Part_mVag03Foot .dds' = 'Part_mVag03Foot.dds'; 'Theme\Default\BuffpetStatusBg .tga' = 'BuffpetStatusBg.tga'
    'Theme\English\APP_NEWCOLOSTART .tga' = 'APP_NEWCOLOSTART.tga'; 'Theme\English\MapLoading_ herneos.tga' = 'MapLoading_herneos.tga'
    'Theme\English\BuffpetStatusBg .tga' = 'BuffpetStatusBg.tga'; 'Theme\English\WORLD_Rartesia .dds' = 'WORLD_Rartesia.dds'
}
$textureRenames = @{}
foreach ($rel in $spaced.Keys) {
    $old = Join-Path $assets $rel
    if (-not (Test-Path -LiteralPath $old)) { continue }
    $new = Join-Path (Split-Path $old) $spaced[$rel]
    if (Test-Path -LiteralPath $new) { "kept $rel : $($spaced[$rel]) exists already with other content (the game uses that one)"; continue }
    if ($rel -like '*.o3d') {
        # the header name
        $b = [System.IO.File]::ReadAllBytes($old)
        $len = $b[0]
        $stored = -join ($b[1..$len] | ForEach-Object { [char]($_ -bxor 0xCD) })
        $target = $spaced[$rel]
        if ($stored -ine (Split-Path $rel -Leaf)) { throw "$rel stores the name '$stored', not its file name" }
        if ($target.Length -gt $len) { throw "$target is longer than the stored name of $rel" }
        for ($i = 0; $i -lt $len; $i++) { $c = if ($i -lt $target.Length) { [byte][char]$target[$i] } else { 0 }; $b[1 + $i] = $c -bxor 0xCD }
        [System.IO.File]::WriteAllBytes($old, $b)
    }
    Rename-Item -LiteralPath $old -NewName $spaced[$rel]
    "renamed $rel -> $($spaced[$rel])"
    if ($rel -like 'Model\Texture\*') { $textureRenames[(Split-Path $rel -Leaf)] = $spaced[$rel] }
}
if ($textureRenames.Count) {
    # the .o3d files that name a renamed texture
    $n = 0
    foreach ($f in Get-ChildItem -LiteralPath (Join-Path $assets 'Model') -Filter *.o3d -File) {
        $b = [System.IO.File]::ReadAllBytes($f.FullName)
        $text = $latin1.GetString($b).ToLowerInvariant()
        $changed = $false
        foreach ($old in $textureRenames.Keys) {
            $needle = $old.ToLowerInvariant() + [char]0
            $at = $text.IndexOf($needle, [System.StringComparison]::Ordinal)
            while ($at -ge 4) {
                $stored = [System.BitConverter]::ToInt32($b, $at - 4)
                if ($stored -eq $needle.Length) {
                    $target = $textureRenames[$old]
                    for ($i = 0; $i -lt $needle.Length; $i++) { $b[$at + $i] = if ($i -lt $target.Length) { [byte][char]$target[$i] } else { 0 } }
                    $changed = $true
                }
                $at = $text.IndexOf($needle, $at + 1, [System.StringComparison]::Ordinal)
            }
        }
        if ($changed) { [System.IO.File]::WriteAllBytes($f.FullName, $b); $n++ }
    }
    "updated the texture names in $n model file(s)"
}
