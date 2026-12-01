"""Compile multiboot C sources and byte-compare them with the owned EU ROM payloads.

The European cartridge embeds multiboot images for each sub-game and language.
Images are located by the cartridge header copy at their start (Nintendo logo,
title ``AGB KIRBY AM`` and game code ``B8KP``).  Loader images carry the
LZ77-compressed loader payload at image offset 0x2B0 (``data/payload.gba.lz``),
loaded at 0x02038000; sub-game images are executed from 0x02000000.

For every image listed below, each C object of the matching target is compiled
with the European preprocessing profile, its .text is located uniquely inside
the image, relocated (internal symbols, local sections, and external bindings
inferred consistently from the image) and compared byte for byte.  Referenced
local sections (.rodata) are compared too.  Only the compiled C functions are
reported; assembly, data and the complete images remain raw ROM bytes, and
none of this changes the main-game C percentage.
"""
import hashlib
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

from eu_match import Elf, relocation_mask, thumb_displacement, thumb_target

LOGO_START = 4
LOGO_END = 160
EWRAM_END = 0x02040000

# Image start offsets in baserom_eu.gba (each verified to begin with a B8KP header copy).
SPEED_EATERS_LOADERS = (0xD782E0, 0xD9AE7C, 0xDBD908, 0xDE0564, 0xE03248)
SPEED_EATERS_GAMES = (0xD7C410, 0xD9EE9C, 0xDC1AF0, 0xDE47C0, 0xE07290)
CRACKITY_HACK_GAMES = (0xE2A0CC,)
WAVE_RIDE_GAMES = (0xE63DB4, 0xE90D68, 0xEBDCA4, 0xEEAC00, 0xF17A94)

TARGETS = (
    dict(target='multi_boot/subgame_loaders/payload', program='Speed Eaters loader payload',
         o_level=0, images=SPEED_EATERS_LOADERS, container='lz', lz_offset=0x2B0, load=0x02038000),
    dict(target='multi_boot/unk_8D94B9C', program='Speed Eaters sub-game',
         o_level=2, images=SPEED_EATERS_GAMES, container='image', load=0x02000000),
    dict(target='multi_boot/unk_8E1FE28', program='Crackity Hack sub-game',
         o_level=2, images=CRACKITY_HACK_GAMES, container='image', load=0x02000000),
    dict(target='multi_boot/unk_8E8490C', program='Wave Ride sub-game',
         o_level=2, images=WAVE_RIDE_GAMES, container='image', load=0x02000000),
)

CFLAGS = '-mthumb-interwork -Wimplicit -Wparentheses -Werror -O{level} -fhex-asm -f2003-patch -ffix-debug-line -g'
CPPFLAGS = '-iquote include -Wno-trigraphs -DMODERN=0 -I {root}/tools/agbcc/include -I {root}/tools/agbcc -nostdinc -iquote include -DREVISION=0 -DENGLISH -DREGION_EU'


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def lz77(data, offset):
    if data[offset] != 0x10:
        raise ValueError('expected LZ77 stream')
    size = int.from_bytes(data[offset+1:offset+4], 'little')
    out = bytearray(); p = offset+4
    while len(out) < size:
        flags = data[p]; p += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                pair = data[p] << 8 | data[p+1]; p += 2
                distance = (pair & 0xFFF)+1
                if distance > len(out):
                    raise ValueError('LZ77 reference before start')
                for _ in range((pair >> 12)+3):
                    out.append(out[-distance])
            else:
                out.append(data[p]); p += 1
    return bytes(out)


def image_headers(rom):
    logo = rom[LOGO_START:LOGO_END]
    found = []; pos = rom.find(logo, LOGO_END)
    while pos != -1:
        found.append(pos-LOGO_START); pos = rom.find(logo, pos+1)
    return found


def tools():
    if os.name == 'nt':
        msys = Path(os.environ.get('MSYS2_ROOT', 'C:/msys64'))
        base = msys/'ucrt64/bin'
        return base/'arm-none-eabi-cpp.exe', base/'arm-none-eabi-as.exe', {'PATH': str(base)+os.pathsep+str(msys/'usr/bin')+os.pathsep+os.environ.get('PATH', '')}
    return Path(shutil.which('arm-none-eabi-cpp') or 'arm-none-eabi-cpp'), Path(shutil.which('arm-none-eabi-as') or 'arm-none-eabi-as'), {}


def c_sources(root, target):
    """C objects named by the target's linker script, in link order."""
    linker = (root/target/'linker.ld').read_text()
    names = []
    for name in re.findall(r'(?<![:\w])(src/[\w/]+)\.o\(\.text\)', linker):
        if (root/target/(name+'.c')).is_file() and name not in names:
            names.append(name)
    return [target+'/'+name+'.c' for name in names]


def compile_c(root, source, level, out):
    cpp, asm, env_extra = tools()
    env = dict(os.environ, **env_extra)
    target = root/source.split('/src/')[0]
    relative = 'src/'+source.split('/src/', 1)[1]
    exe = '.exe' if os.name == 'nt' else ''
    def run(args, data=None):
        p = subprocess.run([str(a) for a in args], input=data, stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=target, env=env)
        if p.returncode:
            raise ValueError(source+': '+p.stderr.decode(errors='replace'))
        return p.stdout
    pre = run([cpp, *CPPFLAGS.format(root=root.as_posix()).split(), relative])
    pre = run([root/('tools/preproc/preproc'+exe), '-i', relative], pre)
    code = run([root/('tools/agbcc/bin/agbcc'+exe), *CFLAGS.format(level=level).split(), '-o', '-', '-'], pre)
    run([asm, '-mcpu=arm7tdmi', '--defsym', 'REVISION=0', '--defsym', 'ENGLISH=1', '-o', out, '-'], code+b'\n.text\n\t.align\t2, 0\n')
    return Elf(out), sha256(pre)


def functions(elf):
    starts = sorted({(s['value'] & ~1, s['name'], s['size']) for s in elf.symbols
                     if s['section'] == elf.text_index and s['info'] & 15 == 2})
    result = []
    for i, (value, name, size) in enumerate(starts):
        if not size:
            size = (starts[i+1][0] if i+1 < len(starts) else len(elf.text))-value
        result.append(dict(name=name, offset=value, size=size))
    return result


def locate(text, mask, image):
    fixed = [i for i, m in enumerate(mask) if m]
    run = max(re.finditer(b'\xff+', mask), key=lambda m: m.end()-m.start())
    a, b = run.span(); sites = []
    pos = image.find(text[a:b])
    while pos >= 0:
        start = pos-a
        if start >= 0 and start % 4 == 0 and start+len(text) <= len(image) and all(image[start+i] == text[i] for i in fixed):
            sites.append(start)
        pos = image.find(text[a:b], pos+1)
    return sites


def section_reloc_list(elf, index):
    result = []
    for section in elf.sections:
        if section[1] == 9 and section[7] == index:
            for off in range(section[4], section[4]+section[5], section[9]):
                site, info = struct.unpack_from('<II', elf.raw, off)
                result.append(dict(offset=site, type=info & 255, symbol=elf.symbols[info >> 8]))
    return result


def apply(data, relocs, address, bases, bindings):
    out = bytearray(data)
    for r in relocs:
        kind, off, symbol = r['type'], r['offset'], r['symbol']
        if kind == 40:
            continue
        if symbol['section'] == 0:
            value = bindings[symbol['name']]
        elif symbol['section'] == 0xFFF1:
            value = symbol['value']
        else:
            value = bases[symbol['section']]+symbol['value']
        if kind == 2:
            struct.pack_into('<I', out, off, (value+struct.unpack_from('<I', data, off)[0]) & 0xFFFFFFFF)
        elif kind == 10:
            displacement = (value & ~1)+thumb_displacement(data, off)-(address+off)
            if displacement % 2 or not -(1 << 22) <= displacement < (1 << 22):
                raise ValueError('Thumb BL target out of range')
            struct.pack_into('<HH', out, off, 0xF000 | ((displacement >> 12) & 0x7FF), 0xF800 | ((displacement >> 1) & 0x7FF))
        else:
            raise ValueError('unsupported multiboot relocation type %d' % kind)
    return bytes(out)


def infer(elf, relocs, data, start, address, bases, bindings, image, load):
    # Relocations here are .text relocations; addends come from the object's .text.
    """Infer external bindings and local section bases from the image bytes."""
    for r in relocs:
        kind, off, symbol = r['type'], r['offset'], r['symbol']
        if kind == 40:
            continue
        word = data[start+off:start+off+4]
        if kind == 2:
            value = (struct.unpack('<I', word)[0]-struct.unpack_from('<I', elf.text, off)[0]) & 0xFFFFFFFF
        elif kind == 10:
            value = thumb_target(word, 0, address+off) | 1
        else:
            raise ValueError('unsupported multiboot relocation type %d' % kind)
        if symbol['section'] == 0:
            if bindings.setdefault(symbol['name'], value) != value:
                raise ValueError('conflicting external binding: '+symbol['name'])
        elif symbol['section'] not in (0xFFF1, elf.text_index) and kind == 2:
            base = (value-symbol['value']) & 0xFFFFFFFF
            if bases.setdefault(symbol['section'], base) != base:
                raise ValueError('conflicting local section mapping')
            if not (load <= base and base+elf.sections[symbol['section']][5] <= load+len(image)):
                raise ValueError('local section outside image')


def verify_target(root, rom, spec, workdir, headers):
    root = Path(root)
    objects = []
    for source in c_sources(root, spec['target']):
        out = workdir/(source.replace('/', '-')+'.o')
        elf, pre = compile_c(root, source, spec['o_level'], out)
        objects.append(dict(source=source, elf=elf, preprocessed_sha256=pre, object_sha256=sha256(out.read_bytes())))
    copies = []
    for offset in spec['images']:
        if offset not in headers or rom[offset+0xA0:offset+0xB0] != b'AGB KIRBY AMB8KP':
            raise ValueError('expected B8KP multiboot image header at 0x%X' % offset)
        following = [h for h in headers if h > offset]
        end = min(following[0] if following else len(rom), offset+(EWRAM_END-0x02000000), len(rom))
        image = lz77(rom, offset+spec['lz_offset']) if spec['container'] == 'lz' else rom[offset:end]
        if len(image) > EWRAM_END-spec['load']:
            raise ValueError('multiboot image exceeds EWRAM')
        bindings, located, records = {}, {}, []
        for obj in objects:
            elf = obj['elf']
            sites = locate(elf.text, relocation_mask(elf.text, elf.relocs), image)
            if len(sites) != 1:
                raise ValueError('%s: expected one site in image 0x%X, found %d' % (obj['source'], offset, len(sites)))
            located[obj['source']] = sites[0]
        defined = {}
        for obj in objects:
            elf = obj['elf']; address = spec['load']+located[obj['source']]
            for s in elf.symbols:
                if s['section'] == elf.text_index and s['info'] >> 4 == 1 and s['name']:
                    defined[s['name']] = address+s['value'] | (1 if s['info'] & 15 == 2 else 0)
        for obj in objects:
            elf = obj['elf']; start = located[obj['source']]; address = spec['load']+start
            bases = {elf.text_index: address}
            infer(elf, elf.relocs, image, start, address, bases, bindings, image, spec['load'])
            emitted = apply(elf.text, elf.relocs, address, bases, bindings)
            if emitted != image[start:start+len(emitted)]:
                raise ValueError('%s: relocated text differs in image 0x%X' % (obj['source'], offset))
            # Initialized read-only sections not addressed from .text (for example
            # tables referenced by assembly) are located by a unique exact match
            # of their relocated contents within the image.
            for index, section in enumerate(elf.sections):
                if index in bases or not elf.names[index].startswith('.rodata') or section[1] != 1 or not section[5]:
                    continue
                data = elf.data(section); relocs = section_reloc_list(elf, index)
                if any(r['type'] != 2 or r['symbol']['section'] not in bases and r['symbol']['section'] not in (0, 0xFFF1) for r in relocs):
                    raise ValueError('unsupported reference from unaddressed local data')
                fixed = [i for i in range(len(data)) if not any(r['offset'] <= i < r['offset']+4 for r in relocs)]
                found = []
                for pos in range(0, len(image)-len(data)+1, 4):
                    if any(image[pos+i] != data[i] for i in fixed):
                        continue
                    trial = dict(bindings)
                    try:
                        for r in relocs:
                            if r['symbol']['section'] == 0:
                                value = (struct.unpack_from('<I', image, pos+r['offset'])[0]-struct.unpack_from('<I', data, r['offset'])[0]) & 0xFFFFFFFF
                                if trial.setdefault(r['symbol']['name'], value) != value:
                                    raise ValueError('conflict')
                    except ValueError:
                        continue
                    if image[pos:pos+len(data)] == apply(data, relocs, spec['load']+pos, bases, trial):
                        found.append((pos, trial))
                if len(found) != 1:
                    raise ValueError('%s: %s not uniquely located in image 0x%X' % (obj['source'], elf.names[index], offset))
                bindings.update(found[0][1])
                found = [found[0][0]]
                bases[index] = spec['load']+found[0]
            sections = []
            for index, base in sorted(bases.items()):
                if index == elf.text_index:
                    continue
                section = elf.sections[index]
                if section[1] != 1 or not section[2] & 2:
                    raise ValueError('referenced section is not allocated file data')
                local = base-spec['load']; data = elf.data(section)
                relocs = section_reloc_list(elf, index)
                if any(r['symbol']['section'] not in bases and r['symbol']['section'] not in (0, 0xFFF1) for r in relocs):
                    raise ValueError('unmapped section referenced from local data')
                emitted_data = apply(data, relocs, base, bases, bindings)
                if local < 0 or emitted_data != image[local:local+len(data)]:
                    raise ValueError('%s: local section %s differs in image 0x%X' % (obj['source'], elf.names[index], offset))
                sections.append(dict(name=elf.names[index], address=base, size=len(data), sha256=sha256(emitted_data)))
            records.append(dict(source=obj['source'], address=address, text_size=len(emitted), emitted_text_sha256=sha256(emitted), sections=sections))
        for name, value in bindings.items():
            if name in defined and defined[name] != value:
                raise ValueError('cross-object binding differs: '+name)
        copies.append(dict(image_offset=offset, container=spec['container'], load_address=spec['load'],
                           image_sha256=sha256(image), objects=records))
    sources = []
    for obj in objects:
        funcs = functions(obj['elf'])
        sources.append(dict(source=obj['source'], object_sha256=obj['object_sha256'], preprocessed_sha256=obj['preprocessed_sha256'],
                            text_size=len(obj['elf'].text), functions=funcs, function_count=len(funcs),
                            function_bytes=sum(f['size'] for f in funcs)))
    return dict(target=spec['target'], program=spec['program'], o_level=spec['o_level'], verified=True,
                sources=sources, copies=copies, copy_count=len(copies),
                function_count=sum(s['function_count'] for s in sources),
                function_bytes=sum(s['function_bytes'] for s in sources))


def verify(root, rom):
    root = Path(root).resolve()
    headers = image_headers(rom)
    with tempfile.TemporaryDirectory(prefix='kirby-eu-multiboot-') as temp:
        targets = [verify_target(root, rom, spec, Path(temp), headers) for spec in TARGETS]
    return dict(schema_version=1, scope='Compiled multiboot C functions relocated and byte-compared with every listed EU image copy; auxiliary, not main-game credit.',
                cflags=CFLAGS, cppflags=CPPFLAGS.replace('{root}', '<root>'), image_headers=len(headers), targets=targets,
                function_count=sum(t['function_count'] for t in targets),
                function_bytes=sum(t['function_bytes'] for t in targets))


if __name__ == '__main__':
    import argparse, json
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--rom', type=Path, default=Path('baserom_eu.gba'))
    args = parser.parse_args()
    result = verify(Path(__file__).resolve().parents[2], args.rom.read_bytes())
    print(json.dumps({t['target']: dict(copies=t['copy_count'], functions=t['function_count'], bytes=t['function_bytes']) for t in result['targets']}, indent=2))
