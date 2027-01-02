"""Show how the newest compiled Windows functions differ from the 2024 DLL.

T marks instructions only in the DLL and O instructions only in our object. An object in focus/ replaces the
full build's copy when it is newer. These listings help find a difference. Only winfocus decides whether a
function matches.
"""
import argparse
import bisect
import collections
from concurrent.futures import ProcessPoolExecutor
import csv
import difflib
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import cmp
import pd

csv.field_size_limit(1 << 30)
REPORT = 'matches/current-report/coverage.csv'
REGISTER = re.compile(r'\b(r[a-ds][xpi]|e[a-ds][xpi]|[abcd][xl]|[sd]il?|r\d+[dwb]?|[re]bp|bpl|xmm\d+)\b')


def report():
    with open(REPORT, encoding='utf-8-sig') as stream:
        return {int(row['2024 RVA'], 16): row for row in csv.DictReader(stream)}


def newest(name, folders):
    found = [path for path in (Path(folder) / name for folder in folders) if path.exists()]
    return max(found, key=lambda path: path.stat().st_mtime, default=None)


def bodies(path):
    return {name: (code, refs) for name, code, refs, _ in cmp.objfuncs(str(path))[1]}


def disassemble(code):
    with tempfile.NamedTemporaryFile(suffix='.bin') as stream:
        stream.write(code)
        stream.flush()
        text = subprocess.check_output(['objdump', '-D', '-b', 'binary', '-mi386:x86-64', '-Mintel',
                                        '--no-show-raw-insn', stream.name], text=True)
    return [(int(at, 16), re.sub(r'\s+', ' ', body.split('#')[0]).strip())
            for at, body in re.findall(r'(?m)^\s*([0-9a-f]+):\t(.*)$', text)]


def named(code, refs):
    """Our instructions with the symbol each relocation refers to."""
    rows = disassemble(code)
    starts = [at for at, _ in rows]
    symbols = {bisect.bisect_right(starts, ref[0]) - 1: ref[2] for ref in refs}
    for index, symbol in symbols.items():
        at, text = rows[index]
        rows[index] = at, re.sub(r'\[rip[+-]0x\w+\]|(?<=call )0x\w+|(?<=jmp )0x\w+', lambda _: f'[{symbol}]', text)
    return rows


def plain(text):
    """Drop what moves with the layout: branch targets, callees and global addresses."""
    text = re.sub(r'\[(rip|[?_@$])[^\]]*\]', '[rip]', text)
    return re.sub(r'^(call|j\w+) (0x\w+|\[rip\])$', r'\1', text)


def differences(target, ours, context=0):
    matcher = difflib.SequenceMatcher(None, [plain(text) for _, text in target],
                                      [plain(text) for _, text in ours], autojunk=False)
    for tag, i, j, k, m in matcher.get_opcodes():
        if tag == 'equal':
            yield from ((' ', *row) for row in ours[max(k, m - context):m])
        else:
            yield from (('T', *row) for row in target[i:j])
            yield from (('O', *row) for row in ours[k:m])


def target_bytes(image, address, row):
    return bytes(image[address:address + int(row['DLL bytes before padding'])])


def string_at(image, address):
    text = bytes(image[address:address + 60]).split(b'\0')[0] if 0 < address < len(image) else b''
    return repr(text.decode()) if len(text) > 3 and text.isascii() and text.decode().isprintable() else ''


def listing(image, rows, address):
    code = target_bytes(image, address, rows[address])
    instructions = disassemble(code)
    ends = [at for at, _ in instructions[1:]] + [len(code)]
    for (at, text), end in zip(instructions, ends):
        note = ''
        if memory := re.search(r'rip([+-]0x\w+)', text):
            place = address + end + int(memory[1], 16)
            note = f'  ; {place:#x} {string_at(image, place)}'
        elif code[at] == 0xe8:
            place = address + end + int.from_bytes(code[at + 1:at + 5], 'little', signed=True)
            name = rows.get(place, {})
            note = f"  ; {place:#x} {name.get('MSVC symbol') or name.get('Name', '')}"[:110]
        print(f'{at:5x} {text}{note}')


def references(image, rows, address, code, refs):
    """List references whose DLL address has another name than our symbol, or none."""
    target = bytes(image[address:address + len(code)])
    left, right = bytearray(target), bytearray(code)
    for ref in refs:
        left[ref[0]:ref[0] + 4] = right[ref[0]:ref[0] + 4] = bytes(4)
    print('Other bytes are', 'equal' if left == right else 'different')
    shown = set()
    for ref in refs:
        at, symbol = ref[0], ref[2]
        place = address + at + 4 + struct.unpack_from('<i', target, at)[0]
        known = rows.get(place, {}).get('MSVC symbol', '')
        if known != symbol and (place, symbol) not in shown:
            shown.add((place, symbol))
            print(f'{at:5x} ours {symbol[:90]}\n      DLL  {place:#x} {known[:90]} {string_at(image, place)}')


def distances(job):
    path, functions = job
    compiled = bodies(path)
    for address, code, symbol in functions:
        if symbol not in compiled:
            yield 9999, address, 'not compiled', symbol
            continue
        changed = list(differences(disassemble(code), named(*compiled[symbol])))
        target, ours = ([REGISTER.sub('R', plain(text)) for side, _, text in changed if side == which]
                        for which in 'TO')
        kind = 'registers' if target == ours else 'order' if sorted(target) == sorted(ours) else ''
        yield max(len(target), len(ours)), address, kind, symbol


def rank_job(job):
    return [(distance, address, Path(job[0]).name, kind, symbol) for distance, address, kind, symbol in distances(job)]


def rank(image, rows, folders, limit):
    jobs = collections.defaultdict(list)
    for address, row in rows.items():
        path = row['Status'] != 'match' and row['MSVC symbol'] and row['Object'] and newest(row['Object'], folders)
        if path:
            jobs[path].append((address, target_bytes(image, address, row), row['MSVC symbol']))
    with ProcessPoolExecutor(max(1, os.cpu_count() - 2)) as pool:
        found = sorted(row for part in pool.map(rank_job, jobs.items()) for row in part)
    for distance, address, name, kind, symbol in found:
        if distance <= limit:
            print(f"{distance:4} {address:#x} {name.removesuffix('.cpp.obj')} {kind or '-'} {symbol[:100]}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('address', nargs='*', type=lambda value: int(value, 16), help='address in the 2024 DLL')
    parser.add_argument('--context', type=int, default=1, help='unchanged instructions before each difference')
    parser.add_argument('--folder', action='append', help='object folders to search (default: focus and obj6)')
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument('--listing', action='store_true', help='print the DLL function with names')
    modes.add_argument('--references', action='store_true', help='compare calls and data references by name')
    modes.add_argument('--rank', type=int, metavar='LIMIT',
                       help='list unmatched functions with at most LIMIT differing instructions')
    args = parser.parse_args()
    folders = args.folder or ['focus', 'obj6']
    rows = report()
    image = pd.load(Path(cmp.DLL['new']))[0]
    if args.rank is not None:
        rank(image, rows, folders, args.rank)
    for address in args.address:
        row = rows.get(address)
        if not row:
            parser.error(f'{address:#x} is not in {REPORT}.')
        print(f"{address:#x} {row['Object']} {row['MSVC symbol'] or row['Name']}"[:160])
        if args.listing:
            listing(image, rows, address)
            continue
        path = row['Object'] and newest(row['Object'], folders)
        body = bodies(path).get(row['MSVC symbol']) if path else None
        if not body:
            print('No compiled body was found.')
        elif args.references:
            references(image, rows, address, *body)
        else:
            for side, at, text in differences(disassemble(target_bytes(image, address, row)), named(*body),
                                              args.context):
                print(f'{side} {at:5x} {text[:120]}')


if __name__ == '__main__':
    main()
