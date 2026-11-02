<#
.SYNOPSIS
    Builds Data\Resource\Theme\English from the FlyffPC5 Korean theme (the new "NEWUI_19" art the v21 code expects).

.DESCRIPTION
    The v21 client runs with CT_NEWUI_19 = CS_VER2 (FLContentSwitch.cpp): dark windows with WHITE text and the new inventory
    textures. The English themes shipped in the old packages (FlyffPC5 English, Downloads English/Default) are the old light UI:
    white edit boxes, text colors that are white on white, no APP_INVENTORY_* art. Symptoms: unreadable text fields, a blank
    NPC conversation window, misplaced widgets on the character selection screen.

    This script keeps the current folder as Theme\English.old, then fills Theme\English with the files of the old English
    folder and puts the Korean set on top. The result is the correct UI generation. Still Korean in some images (rating badges
    on the title screen, a few captions); replace them with real English v21 art when it is available.
    The Theme folder is git-ignored (downloaded assets), nothing here is committed.

.PARAMETER Source
    The Korean theme folder, default C:\Users\gaelh\Downloads\FlyffPCSource\FlyffPC5\Resource\Theme\Korean.
#>
param([string]$Source = 'C:\Users\gaelh\Downloads\FlyffPCSource\FlyffPC5\Resource\Theme\Korean')

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$theme = Join-Path $root 'Data\Resource\Theme'
$en = Join-Path $theme 'English'
$old = Join-Path $theme 'English.old'

if (-not (Test-Path $Source)) { throw "Korean theme not found: $Source" }
if (-not (Test-Path $old)) { Rename-Item $en 'English.old' } else { Remove-Item -Recurse -Force $en -ErrorAction SilentlyContinue }
New-Item -ItemType Directory $en | Out-Null
Copy-Item (Join-Path $old '*') $en -Recurse -Force
Copy-Item (Join-Path $Source '*') $en -Recurse -Force
'Theme\English now has {0} files (old set kept in Theme\English.old)' -f (Get-ChildItem $en -File).Count
