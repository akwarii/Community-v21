<#
.SYNOPSIS
    Builds Data\Resource\Assets\Theme\English from the FlyffPC5 Korean theme (the new "NEWUI_19" art the v21 code expects).

.DESCRIPTION
    The v21 client runs with CT_NEWUI_19 = CS_VER2 (FLContentSwitch.cpp): dark windows with WHITE text and the new inventory
    textures. The English themes shipped in the old packages (FlyffPC5 English, Downloads English/Default) are the old light UI:
    white edit boxes, text colors that are white on white, no APP_INVENTORY_* art. Symptoms: unreadable text fields, a blank
    NPC conversation window, misplaced widgets on the character selection screen.

    This script fills Theme\English with the files of the old English set (-Base) and puts the Korean set on top.
    The result is the correct UI generation. Still Korean in some images (rating badges
    on the title screen, a few captions); replace them with real English v21 art when it is available.
    The Theme folder is git-ignored (downloaded assets), nothing here is committed.

.PARAMETER Source
    The Korean theme folder, default C:\Users\gaelh\Downloads\FlyffPCSource\FlyffPC5\Resource\Theme\Korean.

.PARAMETER Base
    The old English set (the former Theme\English.old, kept outside the repository and outside the client folder),
    default ..\AssetSources\Theme-English-base next to the repository.
#>
param([string]$Source = 'C:\Users\gaelh\Downloads\FlyffPCSource\FlyffPC5\Resource\Theme\Korean',
      [string]$Base = (Join-Path $PSScriptRoot '..\..\..\AssetSources\Theme-English-base'))

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$theme = Join-Path $root 'Data\Resource\Assets\Theme'
$en = Join-Path $theme 'English'
$skip = 'Daisy_Log.txt', 'ResData.txt.txt'   # editor leftovers of the Korean package, not theme files

if (-not (Test-Path $Source)) { throw "Korean theme not found: $Source" }
if (-not (Test-Path $Base)) { throw "English base set not found: $Base" }
Remove-Item -Recurse -Force $en -ErrorAction SilentlyContinue
New-Item -ItemType Directory $en | Out-Null
Copy-Item (Join-Path $Base '*') $en -Recurse -Force -Exclude $skip
Copy-Item (Join-Path $Source '*') $en -Recurse -Force -Exclude $skip
'Theme\English now has {0} files' -f (Get-ChildItem $en -File).Count
