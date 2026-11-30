#!/bin/sh
# Full European gate: rebuild, 16 MiB byte compare, SHA1, multiboot payloads, report.
# Must print rom_match_verified true before any shard is landed.
set -e
cd "$(dirname "$0")/.."
export PATH="$PATH:/c/msys64/ucrt64/bin:/c/msys64/usr/bin"
mkdir -p build/tmp
export TMP="$(pwd)/build/tmp" TEMP="$(pwd)/build/tmp" TMPDIR="$(pwd)/build/tmp"
PY=${PYTHON:-python}
$PY tools/progress/metadata_build.py --jobs ${JOBS:-4}
$PY tools/progress/library_metadata.py
$PY tools/progress/eu_build.py --rom baserom_eu.gba
$PY tools/progress/eu_report.py --receipt build/eu/receipt.json
