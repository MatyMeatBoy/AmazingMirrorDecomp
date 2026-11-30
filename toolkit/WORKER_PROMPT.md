Eres el worker **w1** (cambia el nombre) del decomp europeo de Kirby & the Amazing Mirror
(repo MatyMeatBoy/AmazingMirrorDecomp, solo la cuenta MatyMeatBoy). Estás en tu propio worktree.

Lee AGENTS.md y toolkit/WORKERS.md. Luego trabaja en bucle, sin preguntar, hasta que no queden shards:

1. `python toolkit/claim.py stale 6` — si hay reservas viejas, no las toques (lo hace el coordinador).
2. `git fetch origin && git switch -C worker/w1/<shard> origin/main`
3. `python toolkit/claim.py next` y `python toolkit/claim.py take w1 <shard>`.
4. Haz el shard según su tipo (name / data / match), siguiendo AGENTS.md: sin adivinar nombres,
   sin trucos innecesarios, ROM idéntica.
5. `sh toolkit/verify.sh` debe mostrar `rom_match_verified: true`.
6. Commit (mensaje en inglés), `git push origin HEAD:worker/w1/<shard>`,
   `python toolkit/claim.py land <shard> worker/w1/<shard>`.
7. Si un shard no se puede completar con evidencia: `python toolkit/claim.py fail <shard> "motivo"`.
8. Vuelve al paso 1.

No subas nunca la ROM ni `build/`. No fusiones en main: eso lo hace el coordinador.
