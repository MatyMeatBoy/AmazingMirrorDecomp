# AmazingMirrorDecomp Europe (B8KP)

Verified C: **0.000%** (0 / 1,427,032 executable bytes).

ROM rebuild: **unverified; no C credit**.
Expected SHA1: `6f478a455383a2a12378f292581dfd7300300700`.

Mapped C function spans: 0; existing names: 0. The total European function count is unknown; raw gaps are pending code.

Current source evidence does not establish a verified multilingual ROM rebuild. Language-specific gameplay testing is separate.

Cartridge header: 188 excluded bytes. Data-format recovery is not measured. USA source metrics are a separate reference.

Verified source-backed local data: 0 unique bytes. C initializers and included assets remain distinct from audited semantic formats.

Owned local full-ROM rebuild receipt; CI validates current source evidence and does not obtain the ROM.

## Programas multiboot auxiliares (C EU verificado)

C multiboot verificado: **44 funciones, 8,514 bytes** (fila aparte; no suma al porcentaje del programa principal).

| Programa | Objetivo | Funciones C | Bytes C | Copias EU comparadas |
|---|---|---:|---:|---:|
| Speed Eaters loader payload | `multi_boot/subgame_loaders/payload` | 23 | 7,752 | 5 (0xD782E0, 0xD9AE7C, 0xDBD908, 0xDE0564, 0xE03248) |
| Speed Eaters sub-game | `multi_boot/unk_8D94B9C` | 7 | 254 | 5 (0xD7C410, 0xD9EE9C, 0xDC1AF0, 0xDE47C0, 0xE07290) |
| Crackity Hack sub-game | `multi_boot/unk_8E1FE28` | 7 | 254 | 1 (0xE2A0CC) |
| Wave Ride sub-game | `multi_boot/unk_8E8490C` | 7 | 254 | 5 (0xE63DB4, 0xE90D68, 0xEBDCA4, 0xEEAC00, 0xF17A94) |

Cada objeto C se compila con el perfil europeo, se reubica y se compara byte a byte con cada copia de la imagen en la ROM EU; ensamblador y datos siguen siendo bytes originales.

## Funciones por categoría

| Categoría | Total | C EU verificado | C pendiente EU | Borrador C | ASM pendiente | ASM conservado |
|---|---:|---:|---:|---:|---:|---:|
| Juego y motor | 5,646 | 0 | 5,644 | 1 | 1 | 0 |
| SDK / bibliotecas | 143 | 0 | 81 | 0 | 0 | 62 |
| Arranque | 2 | 0 | 0 | 0 | 0 | 2 |
| Total | 5,791 | 0 | 5,725 | 1 | 1 | 64 |

| Nombrado | Total | Nombre existente | Sin nombre descriptivo |
|---|---:|---:|---:|
| Juego y motor | 5,646 | 629 | 5,017 |
| SDK / bibliotecas | 143 | 132 | 11 |
| Arranque | 2 | 2 | 0 |
| Total | 5,791 | 763 | 5,028 |

Inventario de fuentes principales: excluye archivos de biblioteca del compilador (libc/libgcc) y programas multiboot auxiliares. No es el total definitivo de funciones de la ROM europea.
Borrador C significa definición alternativa legible; no recibe crédito C verificado. Los nombres existentes no equivalen a nombres auditados.
SDK agrupa SRAM, m4a, MultiSio, MultiBoot, Sio32MultiLoad y wrappers BIOS. Los adaptadores específicos del juego permanecen en juego/motor. Arranque contiene crt0.
Inventario completo: [functions.json](functions.json).


Complete source inventory or fingerprints changed
Source inputs changed or missing
