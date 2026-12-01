# Workers: terminar el decomp EU de Kirby & the Amazing Mirror

Repo: https://github.com/MatyMeatBoy/AmazingMirrorDecomp (cuenta **MatyMeatBoy** siempre).
`toolkit/shards.json` es un inventario de candidatos, no una lista necesariamente actualizada
ni una garantía de que los rangos sean independientes. Comprueba cada candidato contra el árbol
actual. La asignación y el seguimiento entre PCs son manuales; este toolkit no ofrece reservas
compartidas ni un mecanismo automático para regenerar el inventario.

## Montar un PC nuevo

1. En el PC principal: `.\toolkit\pack_tools.ps1 -Out D:\kabi-tools.zip` y copia el zip + tu `baserom_eu.gba`.
2. En el PC nuevo (PowerShell), con `gh auth login` hecho como MatyMeatBoy:
   `.\setup.ps1 -Dest D:\kabi -ToolsZip E:\kabi-tools.zip -Rom E:\baserom_eu.gba`
3. Debe terminar con `rom_match_verified: true`. Si no, no arranques workers.

Si MSYS2 ya está instalado en otra ruta, añade `-MsysRoot D:\01Claude\kabi\msys64`
al comando de instalación. Al ejecutar `verify.sh` por separado, indica la misma ruta
con `MSYS2_ROOT`, por ejemplo `MSYS2_ROOT=/d/01Claude/kabi/msys64 sh toolkit/verify.sh`.
La verificación requiere además un checkout Git independiente en `tools/agbcc`, en la
revisión `59b966ed1b8f371856dcf99f1546c2fe89c678ca`; los archivos instalados por
`agbcc/install.sh` no incluyen ese checkout. `pack_tools.ps1` comprueba la revisión y
los directorios necesarios, y empaqueta el checkout completo incluido `.git`.

## Un worker = una copia de trabajo

Cada worker trabaja en su propio worktree para no chocar:

    git worktree add ..\kabi-w1 -b worker/w1 origin/main

Copia `tools\agbcc`, los `.exe` de `tools\` y `baserom_eu.gba` dentro (los ignora git).
Abre Claude Code en esa carpeta y pégale `toolkit/WORKER_PROMPT.md` cambiando el nombre (w1, w2...).
Modelo recomendado para workers: Sonnet, esfuerzo bajo/medio.

## Ciclo de un shard

1. El coordinador asigna manualmente un candidato y comprueba que no se solape con otro trabajo.
2. Trabaja en una rama propia y comprueba el contexto y la vigencia del candidato.
3. Ejecuta `sh toolkit/verify.sh` y confirma que muestre `rom_match_verified: true`.
4. Comunica al coordinador la rama, las verificaciones y cualquier limitación. Si no se puede
   completar, comunica el motivo para que actualice el seguimiento manual.
5. El coordinador revisa y verifica los cambios antes de fusionarlos.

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
- Sin `rom_match_verified: true` no se fusiona el cambio.
