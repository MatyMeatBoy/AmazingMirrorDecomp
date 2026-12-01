#!/bin/bash
B=/c/msys64/ucrt64/bin
export PATH=$B:$PATH
D=$(mktemp -d -p /d/tmpperm); trap "rm -rf $D" EXIT
/d/01Claude/GBA/AmazingMirrorDecomp/.worktrees/shotzo/tools/agbcc/bin/agbcc.exe -mthumb-interwork -O2 -fhex-asm -f2003-patch -ffix-debug-line -o $D/o.s "$1" || exit 1
{ cat $D/o.s; printf '\n.text\n.align 2, 0\n'; } | arm-none-eabi-as -mcpu=arm7tdmi --defsym REVISION=0 --defsym ENGLISH=1 -o "$3" - || exit 1
rm -rf $D
