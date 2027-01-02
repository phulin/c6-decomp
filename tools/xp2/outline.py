"""Show what the original source of a Linux function had on each line.

Each row is an original source line: the locals declared there with their types, then the calls, inlined
functions and tests, each after its column. A tab counts as one column.
"""
import argparse
import collections
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/reconstruction'))
import dwarf_locals

COMPARE = re.compile(r'(cmp|test|add|sub|imul|idiv|inc|dec|neg|or|and|xor)\b')


def run(*args, text=None):
    return subprocess.run(list(map(str, args)), input=text, capture_output=True, text=True,
                          errors='replace', check=True).stdout


def sizes(image):
    """Address to (size, symbol) for every function symbol."""
    table = {}
    for line in run('nm', '-S', '--defined-only', image).splitlines():
        fields = line.split()
        if len(fields) == 4 and fields[2] in 'tTwWuU':
            table.setdefault(int(fields[0], 16), (int(fields[1], 16), fields[3]))
    return table


def short(name):
    name = re.sub(r'\b(GameCore|std::__1|eastl|Types::LinearAlloc)::', '', name.removesuffix('@plt'))
    return re.sub(r'\(.*', '()', name)[:90]


def describe(text, inlined):
    call = re.match(r'(call|jmp)\s+\w+\s+<(.*)>', text)
    if call and not (call[1] == 'jmp' and '+0x' in call[2]):
        return short(call[2])
    if text.startswith('call'):
        return text[:45]
    if re.match(r'(j(?!mp)|set|cmov|ret)', text):
        return text.split()[0]
    if COMPARE.match(text) and not inlined and 'rsp' not in text:
        return re.sub(r'\s+', ' ', text)[:44]
    return ''


def lines(image, address, size):
    """(line, column) to the operations on it, in address order."""
    listing = run('objdump', '-d', '-C', '-Mintel', '--no-show-raw-insn',
                  f'--start-address={address:#x}', f'--stop-address={address + size:#x}', image)
    code = re.findall(r'(?m)^\s+([0-9a-f]+):\t(.*)$', listing)
    answers = run('llvm-symbolizer-18', f'--obj={image}', '--inlines', '--functions=short', '--output-style=JSON',
                  text=''.join(f'0x{at}\n' for at, _ in code)).splitlines()
    result = collections.OrderedDict()
    for (_, text), answer in zip(code, answers):
        frames = json.loads(answer).get('Symbol')
        if not frames or not frames[-1]['Line']:
            continue
        inlined = ' < '.join(short(frame['FunctionName']) for frame in reversed(frames[:-1]))
        operation = ' '.join(filter(None, (inlined, describe(text.strip(), inlined))))
        row = result.setdefault((frames[-1]['Line'], frames[-1]['Column']), collections.OrderedDict())
        if operation:
            row[operation] = True
    return result


def outline(image, address, size, symbol, width=420):
    print(f'{address:#x} {size} bytes', run('c++filt', symbol).strip()[:200])
    rows = collections.defaultdict(list)
    for line, depth, name, type_name in dwarf_locals.locals_at(image, address):
        if line != '-':
            rows[int(line)].append((0, '  ' * depth + f"{type_name.replace('GameCore::', '')} {name}"))
    for (line, column), operations in lines(image, address, size).items():
        rows[line].append((column, '; '.join(operations)[:160]))
    for line in sorted(rows):
        print(line, ' | '.join(f'{column}: {text}' if column else text
                               for column, text in sorted(rows[line], key=lambda row: row[0]))[:width])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('address', nargs='+', type=lambda value: int(value, 16), help='Linux address')
    args = parser.parse_args()
    image = dwarf_locals.default_image()
    table = sizes(image)
    for address in args.address:
        if address not in table:
            parser.error(f'No function starts at {address:#x}.')
        outline(image, address, *table[address])


if __name__ == '__main__':
    main()
