# Run on the main PC: zips the git-ignored compiled tools (agbcc + tool exes) for other PCs.
# Usage: .\toolkit\pack_tools.ps1 -Out D:\kabi-tools.zip
param([string] $Out = 'D:\kabi-tools.zip')
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path $PSScriptRoot)
$items = @('tools\agbcc') + (git status --ignored --short tools | Where-Object { $_ -match '\.exe$' } | ForEach-Object { $_.Substring(3) })
Compress-Archive -Force -Path $items -DestinationPath $Out
Write-Host "Herramientas empaquetadas en $Out"
