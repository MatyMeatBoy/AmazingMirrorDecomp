# Set up a Kirby EU decomp workstation on another Windows PC.
# Usage (PowerShell):
#   .\setup.ps1 -Dest D:\kabi -ToolsZip E:\kabi-tools.zip -Rom E:\baserom_eu.gba
# ToolsZip comes from pack_tools.ps1 on the main PC (agbcc + built tool exes, not in git).
# Rom is your own B8KP dump (SHA1 6f478a455383a2a12378f292581dfd7300300700); never commit it.
param(
    [Parameter(Mandatory)] [string] $Dest,
    [Parameter(Mandatory)] [string] $ToolsZip,
    [Parameter(Mandatory)] [string] $Rom,
    [string] $Branch = 'main',
    [string] $Repo = 'https://github.com/MatyMeatBoy/AmazingMirrorDecomp.git'
)
$ErrorActionPreference = 'Stop'

function Need($cmd, $hint) {
    if (-not (Get-Command $cmd -ErrorAction SilentlyContinue)) { throw "Falta $cmd. $hint" }
}
Need git    'Instala Git for Windows: winget install Git.Git'
Need python 'Instala Python 3.12: winget install Python.Python.3.12'
Need gh     'Instala GitHub CLI: winget install GitHub.cli ; luego gh auth login con la cuenta MatyMeatBoy'

$who = (gh api user -q .login)
if ($who -ne 'MatyMeatBoy') { throw "gh esta con la cuenta '$who'. Usa: gh auth login (cuenta MatyMeatBoy)" }

if (-not (Test-Path C:\msys64\usr\bin\bash.exe)) {
    Write-Host 'Instalando MSYS2...'
    winget install --id MSYS2.MSYS2 -e --accept-source-agreements --accept-package-agreements
}
Write-Host 'Paquetes MSYS2 (binutils ARM, cpp, make)...'
& C:\msys64\usr\bin\bash.exe -lc 'pacman -S --needed --noconfirm make mingw-w64-ucrt-x86_64-arm-none-eabi-binutils mingw-w64-ucrt-x86_64-arm-none-eabi-gcc mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libpng'

if (-not (Test-Path $Dest)) { git clone $Repo $Dest }
Set-Location $Dest
git fetch origin
git switch $Branch
git config user.name 'MatyMeatBoy'

Write-Host 'Herramientas compiladas...'
Expand-Archive -Force $ToolsZip -DestinationPath $Dest
Copy-Item $Rom (Join-Path $Dest 'baserom_eu.gba') -Force
$sha = (Get-FileHash baserom_eu.gba -Algorithm SHA1).Hash.ToLower()
if ($sha -ne '6f478a455383a2a12378f292581dfd7300300700') { throw "ROM incorrecta: $sha" }

python -m venv .venv-kabi
.\.venv-kabi\Scripts\python -m pip install -q toml pynacl
if (-not (Test-Path tools\permuter)) {
    git clone --depth 1 https://github.com/simonlindholm/decomp-permuter tools\permuter
}

Write-Host 'Verificacion completa (tarda unos minutos)...'
& C:\msys64\usr\bin\bash.exe -lc "cd '$($Dest -replace '\\','/')' && sh toolkit/verify.sh"
Write-Host 'Listo. Lee toolkit\WORKERS.md y arranca workers.'
