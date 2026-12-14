"""Compare emitted export vtables and Unit lifetime callers to the pinned Linux XP2 image."""
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inline_assembly import Listings
from inventory import MODULE, ROOT, digest, require
from special_members import eastl_flags, objdump
from xp2 import evidence


def build(path, source):
    subprocess.run(['clang++-18', '-std=c++20', '-O2', '-fno-inline', '-fPIC',
                    '-ffunction-sections', '-fdata-sections', *eastl_flags(),
                    '-I', ROOT / 'include', '-I', ROOT / 'src', '-c', '-x', 'c++',
                    '-', '-o', path], input=source, text=True, check=True)


def relocations(image, native):
    # Keep the mangled targets to distinguish D1, D0 and secondary thunks.
    tables = {}
    current = None
    with subprocess.Popen(['readelf', '-Wr', image], text=True, stdout=subprocess.PIPE) as proc:
        for line in proc.stdout:
            if line.startswith('Relocation section'):
                name = re.search(r'_ZTVN8GameCore7Exports\d+(\w+)E\x27', line)
                current = name[1] if name else None
            if 'R_X86_64_64' not in line or '8GameCore7Exports' not in line:
                continue
            address, _, _, _, target, *_ = line.split()
            if native or current:
                tables.setdefault(current, {})[int(address, 16)] = target
    require(proc.returncode == 0, 'readelf failed')
    return tables


def slot(symbol):
    # Opaque arguments in pending signatures need not have native manglings.
    # Preserve the entire identity of ownership slots and destructor variants.
    symbol = symbol.replace('D2Ev', 'D1Ev')  # The two symbols alias the same entry.
    if any(s in symbol for s in ('QueryInterface', 'Destroy', 'D0Ev', 'D1Ev', '_ZTI')):
        return symbol
    name = re.match(r'_Z(?:Thn8_)?NK?8GameCore7Exports(\d+)', symbol)
    require(name, symbol)
    end = name.end() + int(name[1])
    length = re.match(r'\d+', symbol[end:])
    require(length, symbol)
    return symbol[:end + length.end() + int(length[0])]


def check_tables(image, objects, names):
    original = relocations(image, True)[None]
    compiled = {}
    for obj in objects:
        compiled.update(relocations(obj, False))
    require(set(compiled) == names, 'unexpected export vtables')
    count = 0
    for line in subprocess.check_output(['nm', '-DSC', image], text=True).splitlines():
        if ' vtable for GameCore::Exports::' not in line:
            continue
        name = line.split('::')[-1]
        if name not in names:
            continue
        address, size = (int(x, 16) for x in line.split()[:2])
        expected = {i: slot(original[address+i]) for i in range(0, size, 8) if address+i in original}
        actual = {i: slot(s) for i, s in compiled.pop(name).items()}
        require(expected == actual, f'{name}: vtable slot mismatch')
        count += len(actual)
    require(not compiled, 'missing native vtables')
    print(f'{len(names)} vtables, {count} function and RTTI relocations verified')


def check_unit(main, unit, listings):
    def body(address):
        pos, size = listings.index[address]
        return listings.data[pos:pos+size].decode()

    def emitted(obj, symbol):
        return objdump(obj, '-dr', '-j', '.text.' + symbol)

    for i, base, deleting in [(1, '0x2c93da0', '0x2c93db0'), (2, '0x2c93dc0', '0x2c93dd0')]:
        prefix = f'_ZN8GameCore10Interfaces6IUnit{i}'
        for address, variant, opcode, mnemonic in [(base, 'D2', 'c3', 'ret'), (deleting, 'D0', '0f 0b', 'ud2')]:
            code = emitted(main, prefix + variant + 'Ev')
            require(body(address).strip() == f'{address}: {mnemonic}' and
                    re.search(r'\n\s*0:\s+' + opcode + r'\s+' + mnemonic + r'\s*$', code), address)
    # Compile separately so Clang cannot elide the two out-of-line base calls.
    prefix = '_ZN8GameCore7Exports4Unit'
    for address, variant, targets in [
        ('0x2c93730', 'D2Ev', ['_ZN8GameCore10Interfaces6IUnit2D2Ev', '_ZN8GameCore10Interfaces6IUnit1D2Ev']),
        ('0x2c93760', 'D0Ev', [prefix + 'D1Ev', prefix + 'dlEPv']),
    ]:
        calls = re.findall(r'R_X86_64_PLT32\s+(\w+)-0x4', emitted(unit, prefix + variant))
        require(calls == targets, address)
        original = re.findall(r'<([^<>]+)@plt>', body(address))
        require(original == subprocess.check_output(['c++filt', *calls], text=True).splitlines(), address)
    require('call   QWORD PTR [rax+0x18]' in body('0x2c93d50') and
            '*0x18(%rax)' in emitted(unit, prefix + '18DecrementReferenceEv'), 'Unit deletion slot')
    print('Unit base and deleting entries, base call order and final release verified')


def verify():
    folder = evidence()
    image = folder.parents[2] / 'c6-assets-linux/libGameCore_XP2.so'
    require(digest(image) == MODULE, 'wrong Linux XP2 module')
    owners = {r['implementation'].rsplit('::', 1)[0]
              for r in read_tsv(ROOT / 'docs/functions/export_lifetimes.tsv')
              if r['implementation'].startswith('GameCore::')}
    names = {o.split('::')[-1] for o in owners if o.startswith('GameCore::Exports::')}
    sizes = {r['owner']: r['size'] for r in read_tsv(folder / 'classes.tsv')}
    with TemporaryDirectory(dir=ROOT / 'target') as work:
        main, unit = Path(work) / 'exports.o', Path(work) / 'unit.o'
        source = []
        for owner in sorted(owners):
            include = '#include "' + owner.replace('::', '/') + '.cpp"'
            check = f'static_assert(sizeof({owner}) == {sizes[owner]});'
            if owner == 'GameCore::Exports::Unit':
                build(unit, include + '\n' + check)
            else:
                source += [include, check]
        build(main, '\n'.join(source))
        check_tables(image, [main, unit], names)
        check_unit(main, unit, Listings(folder))


if __name__ == '__main__':
    verify()
