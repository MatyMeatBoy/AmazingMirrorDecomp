# Workers: terminar el decomp EU de Kirby & the Amazing Mirror

Repo: https://github.com/MatyMeatBoy/AmazingMirrorDecomp (cuenta **MatyMeatBoy** siempre).
Lo que queda está partido en ~1450 shards pequeños e independientes (`toolkit/shards.json`).
Las reservas se comparten entre PCs en la rama `claims` del repo, así nadie pisa a nadie.

## Montar un PC nuevo

1. En el PC principal: `.\toolkit\pack_tools.ps1 -Out D:\kabi-tools.zip` y copia el zip + tu `baserom_eu.gba`.
2. En el PC nuevo (PowerShell), con `gh auth login` hecho como MatyMeatBoy:
   `.\setup.ps1 -Dest D:\kabi -ToolsZip E:\kabi-tools.zip -Rom E:\baserom_eu.gba`
3. Debe terminar con `rom_match_verified: true`. Si no, no arranques workers.

## Un worker = una copia de trabajo

Cada worker trabaja en su propio worktree para no chocar:

    git worktree add ..\kabi-w1 -b worker/w1 origin/main

Copia `tools\agbcc`, los `.exe` de `tools\` y `baserom_eu.gba` dentro (los ignora git).
Abre Claude Code en esa carpeta y pégale `toolkit/WORKER_PROMPT.md` cambiando el nombre (w1, w2...).
Modelo recomendado para workers: Sonnet, esfuerzo bajo/medio.

## Ciclo de un shard

    python toolkit/claim.py next            # o: next name / next data / next match
    python toolkit/claim.py take w1 <shard>
    ... trabajar ...
    sh toolkit/verify.sh                    # obligatorio: rom_match_verified true
    git push origin HEAD:worker/w1/<shard>
    python toolkit/claim.py land <shard> worker/w1/<shard>

Si no sale: `python toolkit/claim.py fail <shard> "motivo"` y coge otro.
Coordinador: `claim.py status`, `claim.py stale 6` (liberar reservas viejas primero),
fusionar las ramas `worker/*` en `main` tras verificar, y `python toolkit/gen_shards.py` para regenerar.

## Qué hacer en cada tipo

**name** (nombres): leer cada función, sus llamadas y quién la llama. Renombrar solo con evidencia
clara (comportamiento, tablas de callbacks, objetos que crea). Renombrar en todo el repo
(`git grep -l sub_XXXX | xargs sed -i ...`). Sin evidencia: dejar `sub_` (AGENTS.md: no adivinar).

**data**: convertir los `.incbin` del rango del shard (de `first` a `last` en ese `data/*.s`)
a datos C tipados o assets (`graphics/`, `.bin` con regla), manteniendo orden y alineación.
Si una etiqueta la usa código, tipar según su uso. El ROM debe seguir idéntico.

**match**: `sub_0811AB74` (shotzo) y `sub_0800F044`. Shards `-permNN`: correr decomp-permuter
con `--seed NN` durante 2h+ y subir la mejor salida como borrador si mejora. Shard `-manual`:
reescritura estructural. Ver docs/research/SHOTZO_AIMING_AUDIT.md y TERRAIN_*.md.

## Reglas

- Nunca subir la ROM ni archivos de `build/`.
- Un shard = una rama = un commit coherente. Mensaje en inglés, autor MatyMeatBoy.
- Sin `rom_match_verified: true` no se hace `land`.
