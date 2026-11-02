# Brings an asset folder taken from an older package in line with the renamed resource tables.
# The string tables of the world folders used to be called <name>.txt.txt and are now <name>.strings
# (the names listed in Data/Resource/PreLoadText.txt). Run it once on Data/Resource after copying the assets in.
param([string]$Resource = (Join-Path $PSScriptRoot 'Data\Resource'))
$n = 0
Get-ChildItem (Join-Path $Resource 'World') -Recurse -File -Filter '*.txt.txt' | ForEach-Object {
  $new = $_.Name -replace '\.txt\.txt$', '.strings'
  Rename-Item -LiteralPath $_.FullName -NewName $new
  $n++
}
"renamed $n string table(s)"
