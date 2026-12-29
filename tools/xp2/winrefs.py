"""Audit the COFF references in a cmp2 result without changing the match count.

The Windows map predates the current DLL. An anchor comes from aligning runs
of function sizes, not a debug symbol in the DLL. Treat even the strongest
tier here as evidence, not as proof of the function's identity.
"""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import pickle
import re
import struct
import sys

import cmp
from cmp2 import lits


def imports(path, image):
    """Map named PE imports to their IAT slots. Leave ordinal imports unresolved."""
    with path.open("rb") as f:
        header = f.read(4096)
    pe, = struct.unpack_from('<I', header, 0x3c)
    descriptor, = struct.unpack_from('<I', header, pe + 24 + 112 + 8)
    slots = defaultdict(set)
    while descriptor:
        lookup, _, _, dll, table = struct.unpack_from('<5I', image, descriptor)
        if not dll:
            break
        offset = 0
        while True:
            entry, = struct.unpack_from('<Q', image, (lookup or table) + offset)
            if not entry:
                break
            if entry < 1 << 63:
                name = image[entry + 2:image.index(b'\0', entry + 2)].decode('ascii')
                slots['__imp_' + name].add(table + offset)
            offset += 8
        descriptor += 20
    return slots


def check_body(image, start, code, relocs, literals, targets):
    """Check every REL32 operand, including its COFF addend and trailing bytes."""
    end = start + len(code)
    if start < 0 or end > len(image) or not code:
        return [('code', '')]
    issues = []
    relocated = bytearray(code)
    for offset, kind, symbol, _, _ in relocs:
        if not 4 <= kind <= 9 or offset < 0 or offset + 4 > len(code):
            issues.append(('unsupported', symbol))
            continue
        addend, = struct.unpack_from('<i', code, offset)
        displacement, = struct.unpack_from('<i', image, start + offset)
        # REL32 through REL32_5 encode 0 to 5 trailing instruction bytes.
        base = start + offset + kind - addend
        actual = base + displacement
        if symbol in literals:
            data = literals[symbol]
            if not data or actual < 0 or image[actual:actual+len(data)] != data:
                issues.append(('literal', symbol))
                continue
            expected = actual
        elif len(targets.get(symbol, ())) == 1:
            expected, = targets[symbol]
            if expected != actual:
                issues.append(('target', symbol))
                continue
        else:
            issues.append(('unresolved', symbol))
            continue
        struct.pack_into('<i', relocated, offset, expected - base)
    if not issues and image[start:end] != relocated:
        issues.append(('code', ''))
    return issues


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('result', type=Path, help='cmp2 pickle with corresponding object files still available')
    parser.add_argument('--dll', choices=cmp.DLL, default='new')
    parser.add_argument('--show', type=re.compile, help='print details for matching decorated function names')
    args = parser.parse_args()
    with args.result.open('rb') as f:
        result = pickle.load(f)
    audit(result, args.dll, args.show)


def audit(result, which, show=None):
    statuses = {}
    dll = cmp.DLL[which]
    sys.path.insert(0, cmp.S)
    import pd
    image = result.get('img')
    if image is None:
        image, _, _ = pd.load(dll)
    targets = imports(Path(dll), image)
    addresses, _, _ = cmp.loadmap()
    # Discard collisions where different map addresses share an inferred start.
    starts = Counter(result['strong'].values())
    anchors = {r: a for r, a in result['strong'].items() if starts[a] == 1}
    for name, rvas in addresses.items():
        if len(rvas) == 1:
            rva, = rvas
            if rva in anchors:
                targets[name].add(anchors[rva])

    by_file = defaultdict(list)
    for rva, (start, name, code, relocs, path, _) in result['found'].items():
        by_file[path].append((rva, start, name, code, relocs))
    totals = Counter()
    problems = Counter()
    for path, bodies in by_file.items():
        literals = lits(path)
        for rva, start, name, code, relocs in bodies:
            anchored = anchors.get(rva) == start and addresses.get(name) == {rva}
            issues = check_body(image, start, code, relocs, literals, targets)
            problems.update({kind for kind, _ in issues})
            if issues:
                status = 'reference or byte discrepancy' if any(
                    kind in ('target', 'literal', 'code') for kind, _ in issues) else 'unresolved references'
            elif not anchored:
                status = 'references checked, identity uncertain'
            else:
                status = 'anchored, references checked' if relocs else 'anchored, no relocations'
            totals[status] += 1
            statuses[rva] = ('discrepancy' if status.startswith('reference or byte')
                             else 'unresolved' if issues else 'anchored' if anchored else 'uncertain')
            if show and show.search(name):
                print(hex(start), name, status)
                for kind, symbol in dict.fromkeys(issues):
                    print('  ', kind, symbol)
    print(which, 'candidate bodies', totals.total())
    for label, count in sorted(totals.items()):
        print(f'{count:6} {label}')
    print('issues by body (overlapping)', dict(problems))
    return statuses


if __name__ == '__main__':
    main()
