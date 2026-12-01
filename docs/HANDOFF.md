# Handoff — Kirby & the Amazing Mirror EU decomp (updated 2026-12-01)

Repo: https://github.com/MatyMeatBoy/AmazingMirrorDecomp (branch `main`). Everything goes under
the **MatyMeatBoy** account. Upstream USA: https://github.com/jiangzhengwenjz/katam (remote `upstream`).
Main local copy: `D:\01Claude\GBA\AmazingMirrorDecomp`.

## Where things stand

| Area | Status |
|---|---|
| Main-program C | 99.234% (1,416,104 / 1,427,032 executable bytes); 5,644 / 5,646 game functions |
| Multiboot (4 programs) | 44 C functions, 8,514 bytes verified against the EU ROM (reported separately) |
| Function names | 629 / 5,646 game functions (11%); 763 / 5,791 total |
| Data | 185,410 bytes source-backed; ~9.57 MB still raw `.incbin` (mostly data_8.s, data_23.s, data_1.s) |
| Not decompilable | 64 SDK/startup routines (m4a, BIOS syscalls, MultiSio IRQ, crt0) were hand-written asm |

Integrated up to 2026-11-30: upstream master 8d621a1 (PRs 397, 398, 403, 411), open upstream PRs
413-417, EU multiboot verification. Fork sweep of all 25 forks: nothing new (docs/research/FORK_SWEEP_2026-11-30.md).

## Build and verify (Windows)

Use Git Bash or MSYS2 bash, **not WSL** (WSL lacks libpng for gbagfx). From the repo root:

    sh toolkit/verify.sh

It must print `rom_match_verified: true` and `multiboot_verified: true`. Notes:
- `C:/msys64/ucrt64/bin` must be on PATH (at the END), or `arm-none-eabi-cpp` silently outputs nothing.
- C: is almost full: keep TMP/TEMP on D: (verify.sh uses `build/tmp`).
- git-ignored files needed in every new worktree: `tools/agbcc/`, `tools/**/*.exe`, `baserom_eu.gba`.
  `toolkit/pack_tools.ps1` zips the tools (last pack: `D:\kabi-tools.zip`).
- The progress bot pushes `progress: update [skip ci]` commits to main; fetch and merge before pushing.

## Parallel workers (toolkit/)

- `toolkit/gen_shards.py` → `toolkit/shards.json`: 1,458 shards (26 match, 730 data, 702 name).
- `toolkit/claim.py` keeps claims on the `claims` branch (works across PCs): `next`, `take`, `land`,
  `fail`, `release`, `stale`, `status`. Release stale claims before handing out new shards.
- `toolkit/setup.ps1` sets up another PC; `toolkit/WORKERS.md` and `toolkit/WORKER_PROMPT.md` explain the loop.
- Workers: Sonnet with low effort. Each worker gets its own worktree and pushes `worker/<name>/<shard>`;
  the coordinator merges into main after `verify.sh`.
- Subagents won't accept the user's authorization when it is relayed: quote the user's exact words.

## The two functions that still don't match

### sub_0811AB74 (src/shotzo.c, NONMATCHING draft, asm fallback in asm/nonmatching/)
- Existing draft: 177 differing instruction lines. docs/research/SHOTZO_AIMING_AUDIT.md describes the
  agbcc cross-jump (jump.c, post-reload) that merges the second `unk83 == 3` read in case 9/10.
- Also differ (allocation happens before the cross-jump): r1/r2 swapped in case 13/14 for the unk83 copy and
  the flag test; case 0/15 reaches unk85 with `adds r1,#2` from &unk83; the `rot:` block owns the shared
  `unk83++`.
- In the target, every increment and the 7/8 and 9/10 decrements funnel into ONE `strb r0,[r3]; b clear85`.
- Already tried and worse: `u8 *p` everywhere (342), shared `clear:` label (215), `store:` goto + temp
  (188-270), per-case `u8 v` temp (205), unk85=0 before the store (205-207), asm("") barrier (201),
  64 goto combinations into shared tails (177-220), 6,000 local random mutations (no gain).
- decomp-permuter (~1 h, -j8): score 5250 → **4170**. Best candidate:
  `docs/research/permuter/sub_0811AB74_best4170.c`. Not applied to the source; check it with the c.sh flow.
- Ideas left: switch vs if-else chain over the angle bin, grouping `(bin+1)>>1`, inline helper, a long
  permuter run with different seeds (shards match-sub_0811AB74-permNN).

### sub_0800F044 (asm/sub_0800F044.s, 3596 bytes, 0x3C frame)
- Drafts: docs/research/drafts/sub_0800F044.c (5x5 grid view, inline bounds; 714 differing lines,
  213 register-normalized), sub_0800F044_defined.c + _cfg.patch + terrain_layout.patch.
  docs/research/TERRAIN_*.md lists 15+ failed experiments.
- Main problem: the shared `a1+0x26` row pointer (r5) is spilled to `[sp,#40]` (extra slot → wrong
  frame); the target keeps it in registers. The target also computes `a1+38` after `ldrh array[0]`.
- A reported "694" was a bad measurement (commit a6604f5c, reverted in 773c1ffa): recompile twice before
  believing any improvement.
- decomp-permuter (~1 h, -j6): 22310 → **20565**. Best candidate:
  `docs/research/permuter/sub_0800F044_best20565.c`. Not applied.

### decomp-permuter on Windows
- Clone into its own folder and run it from a venv with `toml` and `pynacl`.
- `settings.toml`: `compiler_type = "gcc"`, `objdump_command = "arm-none-eabi-objdump -drz"` (without
  `-drz`, objdump exits with code 2).
- compile.sh: agbcc + arm-none-eabi-as, with mktemp on D: and a `trap` cleanup (otherwise failed compiles
  fill C:). Copies are in docs/research/permuter/*_compile.sh and *_settings.toml.
- target.o: assemble the .inc with `.syntax unified` and a `.thumb_func` label.

## Pending on GitHub

- Make the repo private: it is a fork of a public repo, so GitHub blocks it until it leaves the fork
  network (Settings → Danger Zone → Leave fork network, or GitHub Support).
- `MatyMeatBoy/AmazingMirrorDecomp-private` is an empty repo created by mistake: delete it once the user confirms.
- Local worktrees under `.worktrees/` (shotzo, f044, prs, forks, mb) are already integrated or recorded;
  their branches can be deleted.
