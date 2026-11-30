# Fork sweep, 2026-11-30

AI-assisted research for MatyMeatBoy. Baseline: `upstream/master` `8d621a1e3e` (this branch, `claude/forks-nov30`). Previous sweep: [REPOSITORY_AUDIT.md](REPOSITORY_AUDIT.md) / [eu_fork_search.json](eu_fork_search.json), snapshot 2026-11-12.

## Method

`gh api repos/jiangzhengwenjz/katam/forks --paginate` listed 25 forks (24 + this repository). Every branch of the 13 forks with activity in 2026 (soiryl-pas, sh1ftmaker, DissoluteVoid, toweroflondon1090-droid, jackmgaller, Crazycolbster/katam_kommented, plemulabs, EliasXbox, Jenna1337, BlameMateo, zalo, ultra-azu) was fetched and each head compared with the head recorded in `eu_fork_search.json` and with `upstream/master` (`git rev-list --count upstream/master..BRANCH`). The closed upstream PR #412 head was also fetched.

## Changes since the 2026-11-12 snapshot

| Ref | Change | Outcome |
|---|---|---|
| soiryl-pas/master | advanced to `8d621a1e3e` | identical to upstream master; nothing new |
| sh1ftmaker/master, zalo/master | advanced to upstream ancestors | nothing ahead |
| sh1ftmaker/decomp-0802B4A8, decomp-flamer | rewritten | 0 commits ahead; merged upstream as PRs #397, #398 |
| DissoluteVoid/katam (`master`, `jzw`) | new fork | 0 commits ahead of upstream master |
| sh1ftmaker `multisio-union`, `multiboot-payload`, `mb-subgames-msu`, `mb-payload-libs` | new branches | heads of open upstream PRs #414-#417; excluded (handled separately) |
| jackmgaller `todo-match-half` | unchanged | open upstream PR #413; excluded |

All other branch heads are byte-identical to the 2026-11-12 snapshot, so their findings in REPOSITORY_AUDIT.md, NAMING_AND_DRAFTS.md, PRESERVED_DRAFTS.md and RECOVERY_CANDIDATES.md still apply. Every jackmgaller naming branch except `naming-symbols` (PR #371, closed) is already merged upstream.

## Remaining assembly functions

- `sub_0811AB74` (shotzo): the only C anywhere in the forks is sh1ftmaker/all-work `src/shotzo.c` (commit `39caf09e`, 2026-08-04), which keeps it as a NAKED wrapper and labels the C "functionally equivalent; remaining diff is register allocation". Already recorded in RECOVERY_CANDIDATES.md. PR #412 covers `sub_0811B3E4`-`sub_0811B48C` only.
- `sub_0800F044`: only the known NONMATCHING drafts (`src/code_0800ECAC.c` everywhere; sh1ftmaker/all-work `src/sub_0800F044.c`; zalo/buddy-extraction `buddy/world.c`). Already recorded in PRESERVED_DRAFTS.md; zero matching bytes.

## Not integrated

- Crazycolbster/colby-comments: only Doxygen comments in `big_waddle_dee.c` and `moonlight_mansion_1.c`, marked "(Guess)" or describing unknowns, plus editor files. No names or data conversions. AGENTS.md does not allow integrating guesses.
- PR #371 corpus (jackmgaller/naming-symbols): unchanged; still awaiting per-name evidence review (see NAMING_AND_DRAFTS.md).

## Result

No new decompiled function, evidence-backed symbol name or data conversion was found outside the excluded PRs #413-#417. No source changes were made in this sweep.
