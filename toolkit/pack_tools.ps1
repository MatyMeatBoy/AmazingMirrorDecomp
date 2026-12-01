# Run on the main PC: zips the git-ignored compiled tools (agbcc + tool exes) for other PCs.
# Usage: .\toolkit\pack_tools.ps1 -Out D:\kabi-tools.zip
param([string] $Out = 'D:\kabi-tools.zip')
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$outPath = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Out)
$compiler = Join-Path $root 'tools\agbcc'
if (-not (Test-Path $compiler -PathType Container)) { throw "Falta $compiler" }
if (-not (Test-Path (Join-Path $compiler '.git') -PathType Container)) { throw 'tools\agbcc debe ser un checkout Git independiente, no solo una instalación de agbcc.' }
$revision = git -C $compiler rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $revision -ne '59b966ed1b8f371856dcf99f1546c2fe89c678ca') { throw 'El checkout de agbcc no está en la revisión requerida.' }
foreach ($required in @('bin', 'include', 'lib', 'libc', 'libgcc', 'ginclude')) {
    if (-not (Test-Path (Join-Path $compiler $required) -PathType Container)) { throw "Falta tools\agbcc\$required" }
}

# Preserve paths relative to the repository: setup extracts at the repository root.
$stage = Join-Path ([IO.Path]::GetTempPath()) ("kabi-tools-" + [guid]::NewGuid())
try {
    New-Item -ItemType Directory -Path (Join-Path $stage 'tools') -Force | Out-Null
    Copy-Item $compiler (Join-Path $stage 'tools\agbcc') -Recurse -Force
    Get-ChildItem (Join-Path $root 'tools') -Filter '*.exe' -File -Recurse | ForEach-Object {
        $relative = $_.FullName.Substring($root.Length).TrimStart('\', '/')
        $target = Join-Path $stage $relative
        New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
        Copy-Item $_.FullName $target -Force
    }
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    if (Test-Path $outPath) { Remove-Item -LiteralPath $outPath -Force }
    [IO.Compression.ZipFile]::CreateFromDirectory($stage, $outPath)
    Write-Host "Herramientas empaquetadas en $outPath"
} finally {
    if (Test-Path $stage) { Remove-Item -LiteralPath $stage -Recurse -Force }
}
