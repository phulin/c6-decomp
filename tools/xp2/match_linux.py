"""Compare individual ELF definitions, counting each original address once."""
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
import hashlib
import json
import multiprocessing
from pathlib import Path
import subprocess
import tempfile

from build_linux import BUILD
import xp2scope
from linmatch import (Image, Object, compare, linked_aliases, host_symbols, IMAGE,
                      MODULE, EXECUTABLE_SHA256, tools)

from extended_elf import ExtendedObject

CACHE = BUILD / 'comparison'
KINDS = {2: 'local', 18: 'strong', 34: 'weak'}
RANK = ['missing', 'ambiguous', 'binding', 'different', 'unresolved', 'relocated', 'exact']
_image = _aliases = None


def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def read_object(path):
    # Avoid materializing hundreds of MB of DWARF relocations in Python.
    with tempfile.TemporaryDirectory(dir=CACHE) as tmp:
        code = Path(tmp) / 'code.o'
        subprocess.run(['objcopy', '--strip-debug', '--keep-file-symbols', path, code], check=True)
        with code.open('rb') as f:
            extended = f.read(64)[60:62] == b'\0\0'
        obj = ExtendedObject(code) if extended else Object(code)
    return obj


def inspect(path):
    obj = read_object(path)
    rows = []
    for name, copies in obj.functions.items():
        targets = _image.functions.get(name)
        if not targets:
            continue
        symbol = copies[0]
        if len(copies) != 1 or len(targets) != 1:
            status = 'ambiguous'
        elif symbol.info != targets[0].info:
            status = 'binding'
        elif symbol.size != targets[0].size:
            status = 'different'
        else:
            status = compare(_image, targets[0], obj, symbol, _aliases).status
        rows.append((name, symbol.info, status))
    return rows


def cached(task):
    path, key = task
    cache = CACHE / (key + '.json')
    if not cache.exists():
        rows = inspect(path)
        with tempfile.NamedTemporaryFile(mode='w', dir=CACHE, delete=False) as f:
            json.dump(rows, f)
        Path(f.name).replace(cache)
        return rows
    return json.loads(cache.read_bytes())


def select(copies):
    # Shared weak functions use link order. An external definition overrides
    # weak copies. Repeated locals have no cross-object identity.
    strong = [row for row in copies if row[0] == 18]
    if len(strong) == 1:
        return strong[0][1:]
    if len(copies) > 1 and any(row[0] != 34 for row in copies):
        return 'ambiguous', copies[0][2]
    return copies[0][1:]


def aggregate(functions, candidates):
    # Constructor/destructor aliases can refer to a single body.
    result = {}
    for name, symbols in functions.items():
        copies = candidates.get(name)
        status, owner = select(copies) if copies else ('missing', '')
        for target in symbols:
            if target.info not in KINDS or target.value in xp2scope.LINUX:
                continue
            addr = f'{target.value:08x}'
            if addr not in result or RANK.index(status) > RANK.index(result[addr][0]):
                result[addr] = [status, name, owner, KINDS[target.info]]
    return result


def measure(paths, jobs):
    global _image, _aliases
    CACHE.mkdir(parents=True, exist_ok=True)
    _image = Image(IMAGE, MODULE, BUILD / 'units')
    _aliases = linked_aliases(_image, host_symbols(IMAGE.parent / 'Civ6', EXECUTABLE_SHA256))
    version = MODULE + EXECUTABLE_SHA256 + sha(Path(__file__)) + sha(Path('extended_elf.py'))
    version += sha(tools / 'reconstruction/match_elf.py')
    tasks = [(p, hashlib.sha256((version + sha(p)).encode()).hexdigest()) for p in paths]
    candidates = defaultdict(list)
    # Each child inherits the same pinned, read-only ELF image.
    with ProcessPoolExecutor(jobs, mp_context=multiprocessing.get_context('fork')) as pool:
        for path, rows in zip(paths, pool.map(cached, tasks)):
            for name, info, status in rows:
                candidates[name].append((info, status, path.name))
    result = aggregate(_image.functions, candidates)
    for kind in KINDS.values():
        print(kind, Counter(row[0] for row in result.values() if row[3] == kind), flush=True)
    print('Linux', len(result), Counter(row[0] for row in result.values()), flush=True)
    return result
