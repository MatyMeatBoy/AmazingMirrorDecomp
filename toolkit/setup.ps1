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
    [string] $Repo = 'https://github.com/MatyMeatBoy/AmazingMirrorDecomp.git',
    [string] $MsysRoot = 'C:\msys64'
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

$bash = Join-Path $MsysRoot 'usr\bin\bash.exe'
if (-not (Test-Path $bash)) {
    if ($MsysRoot -ne 'C:\msys64') { throw "No se encuentra MSYS2 en $MsysRoot. Instálalo allí o indica otra ruta con -MsysRoot." }
    Write-Host 'Instalando MSYS2...'
    winget install --id MSYS2.MSYS2 -e --accept-source-agreements --accept-package-agreements
    if ($LASTEXITCODE -ne 0 -or -not (Test-Path $bash)) { throw "Falló la instalación de MSYS2 en $MsysRoot" }
}
Write-Host 'Paquetes MSYS2 (binutils ARM, cpp, make)...'
& $bash -lc 'pacman -S --needed --noconfirm make mingw-w64-ucrt-x86_64-arm-none-eabi-binutils mingw-w64-ucrt-x86_64-arm-none-eabi-gcc mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libpng'
if ($LASTEXITCODE -ne 0) { throw "Falló la instalación de paquetes MSYS2 ($LASTEXITCODE)" }

if (-not (Test-Path $Dest)) {
    git clone $Repo $Dest
    if ($LASTEXITCODE -ne 0) { throw "Falló git clone ($LASTEXITCODE)" }
}
Set-Location $Dest
git fetch origin
if ($LASTEXITCODE -ne 0) { throw "Falló git fetch ($LASTEXITCODE)" }
git switch $Branch
if ($LASTEXITCODE -ne 0) { throw "Falló git switch ($LASTEXITCODE)" }
git config user.name 'MatyMeatBoy'

Write-Host 'Herramientas compiladas...'
Expand-Archive -Force $ToolsZip -DestinationPath $Dest
if (-not (Test-Path 'tools\agbcc\.git' -PathType Container)) {
    throw 'Falta el checkout Git de agbcc en tools\agbcc. El paquete debe incluir el checkout independiente en la revisión 59b966ed1b8f371856dcf99f1546c2fe89c678ca; install.sh por sí solo no lo proporciona.'
}
$compilerRevision = git -C tools\agbcc rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $compilerRevision -ne '59b966ed1b8f371856dcf99f1546c2fe89c678ca') { throw 'El checkout de agbcc no está en la revisión requerida.' }
foreach ($required in @('bin', 'include', 'lib', 'libc', 'libgcc', 'ginclude')) {
    if (-not (Test-Path (Join-Path 'tools\agbcc' $required) -PathType Container)) { throw "Falta tools\agbcc\$required" }
}
Copy-Item $Rom (Join-Path $Dest 'baserom_eu.gba') -Force
$sha = (Get-FileHash baserom_eu.gba -Algorithm SHA1).Hash.ToLower()
if ($sha -ne '6f478a455383a2a12378f292581dfd7300300700') { throw "ROM incorrecta: $sha" }

python -m venv .venv-kabi
if ($LASTEXITCODE -ne 0) { throw "Falló la creación del entorno Python ($LASTEXITCODE)" }
.\.venv-kabi\Scripts\python -m pip install -q toml pynacl
if ($LASTEXITCODE -ne 0) { throw "Falló la instalación de dependencias Python ($LASTEXITCODE)" }
if (-not (Test-Path tools\permuter)) {
    git clone --depth 1 https://github.com/simonlindholm/decomp-permuter tools\permuter
    if ($LASTEXITCODE -ne 0) { throw "Falló la descarga de decomp-permuter ($LASTEXITCODE)" }
}

Write-Host 'Verificacion completa (tarda unos minutos)...'
$env:MSYS2_ROOT = (Resolve-Path $MsysRoot).Path
$env:KABI_VERIFY_ROOT = (Get-Location).Path
& $bash -lc 'cd "$(cygpath -u "$KABI_VERIFY_ROOT")" && sh toolkit/verify.sh'
if ($LASTEXITCODE -ne 0) { throw "Falló la verificación europea ($LASTEXITCODE)" }
Write-Host 'Listo. Lee toolkit\WORKERS.md y arranca workers.'
