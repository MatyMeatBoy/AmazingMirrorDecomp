#!/bin/sh
# Full European gate: rebuild, 16 MiB byte compare, SHA1, multiboot payloads, report.
# Must print rom_match_verified true before any shard is landed.
set -e
cd "$(dirname "$0")/.."
# MSYS2_ROOT may be an MSYS or Windows path (as passed by setup.ps1).
MSYS2_ROOT=${MSYS2_ROOT:-/c/msys64}
if command -v cygpath >/dev/null 2>&1; then
    MSYS2_ROOT=$(cygpath -u "$MSYS2_ROOT")
fi
msys_root_unix=$MSYS2_ROOT
export PATH="$msys_root_unix/ucrt64/bin:$msys_root_unix/usr/bin:$PATH"
if command -v cygpath >/dev/null 2>&1; then
    MSYS2_ROOT=$(cygpath -w "$msys_root_unix")
fi
export MSYS2_ROOT
mkdir -p build/tmp
export TMP="$(pwd)/build/tmp" TEMP="$(pwd)/build/tmp" TMPDIR="$(pwd)/build/tmp"
PY=${PYTHON:-python}
python_os=$("$PY" -c 'import os; print(os.name)')
bash_path=$msys_root_unix/usr/bin/bash.exe
if [ "$python_os" = nt ] && command -v cygpath >/dev/null 2>&1; then
    bash_path=$(cygpath -w "$bash_path")
fi
"$PY" tools/progress/metadata_build.py --jobs "${JOBS:-4}" --bash "$bash_path"
"$PY" tools/progress/library_metadata.py
"$PY" tools/progress/eu_build.py --rom baserom_eu.gba
"$PY" tools/progress/eu_report.py --receipt build/eu/receipt.json
