"""Index definitions, layouts and Simulation dependencies via libclang 18.

Run at repository root with --out target/ast. Default input is the configured
Ninja production build with unity files. --file uses C++20 library flags.
--umbrella parses a generated translation unit under C++17 and indexes its
parent and --include roots. Set C6_CLANG6_ROOT for isolated libc++ 6 headers
(default target/clang6/root if present). No compilation or linking is performed.

Each output is JSONL. File offsets are bytes, end exclusive. Negative layout
values are Clang layout errors (e.g. dependent types). Each explicit definition
gets one functions row per adjacent Linux XP2 RVA or a single untagged row.
Pending markers and tags on classes or lambdas are not implementation evidence.
No indirect call traversal is attempted. A shared header is indexed once per
worker, assuming the same active declarations across production units.
"""
import argparse
import ctypes as ct
import functools
import json
import os
from contextlib import ExitStack
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import re
import shlex
import subprocess
import sys

from eastl_flags import INCLUDE as EASTL_INCLUDE, eastl_flags

P, I, U, S = ct.c_void_p, ct.c_int, ct.c_uint, ct.c_char_p


class Cursor(ct.Structure):
    _fields_ = [('kind', I), ('data', I), ('ptr', P * 3)]


class Type(ct.Structure):
    _fields_ = [('kind', I), ('ptr', P * 2)]


class Location(ct.Structure):
    _fields_ = [('ptr', P * 2), ('data', U)]


class Range(ct.Structure):
    _fields_ = [('ptr', P * 2), ('begin', U), ('end', U)]


class String(ct.Structure):
    _fields_ = [('ptr', P), ('flags', U)]


Visitor = ct.CFUNCTYPE(U, Cursor, Cursor, P)
FieldVisitor = ct.CFUNCTYPE(U, Cursor, P)


def bind(path):
    c = ct.CDLL(path)

    def api(name, result, *args):
        f = getattr(c, 'clang_' + name)
        f.argtypes = args
        f.restype = result
        setattr(c, name, f)

    api('createIndex', P, I, I)
    api('disposeIndex', None, P)
    api('parseTranslationUnit', P, P, S, ct.POINTER(S), I, P, U, U)
    api('disposeTranslationUnit', None, P)
    api('getTranslationUnitCursor', Cursor, P)
    api('getNumDiagnostics', U, P)
    api('getDiagnostic', P, P, U)
    api('getDiagnosticSeverity', U, P)
    api('formatDiagnostic', String, P, U)
    api('disposeDiagnostic', None, P)
    api('getCString', S, String)
    api('disposeString', None, String)
    api('visitChildren', U, Cursor, Visitor, P)
    api('getCursorExtent', Range, Cursor)
    api('getRangeStart', Location, Range)
    api('getRangeEnd', Location, Range)
    api('getExpansionLocation', None, Location, ct.POINTER(P), ct.POINTER(U), P, ct.POINTER(U))
    api('getFileName', String, P)
    api('getCursorSemanticParent', Cursor, Cursor)
    api('getCursorReferenced', Cursor, Cursor)
    api('getCursorSpelling', String, Cursor)
    api('getCursorType', Type, Cursor)
    api('Cursor_getNumArguments', I, Cursor)
    api('Cursor_getArgument', Cursor, Cursor, U)
    api('Cursor_isInlineNamespace', U, Cursor)
    api('getCursorResultType', Type, Cursor)
    api('getCanonicalType', Type, Type)
    api('getTypeSpelling', String, Type)
    api('Type_getCXXRefQualifier', U, Type)
    api('Type_getSizeOf', ct.c_longlong, Type)
    api('Type_getAlignOf', ct.c_longlong, Type)
    api('Cursor_getOffsetOfField', ct.c_longlong, Cursor)
    api('Type_visitFields', U, Type, FieldVisitor, P)
    api('Cursor_isAnonymousRecordDecl', U, Cursor)
    api('getFieldDeclBitWidth', I, Cursor)
    for name in ('isCursorDefinition', 'CXXMethod_isDefaulted', 'CXXMethod_isDeleted',
                 'CXXMethod_isStatic', 'CXXMethod_isVirtual', 'CXXMethod_isConst',
                 'Cursor_isVariadic', 'isVirtualBase', 'getCXXAccessSpecifier'):
        api(name, U, Cursor)
    return c


def string(value):
    s = (lib.getCString(value) or b'').decode(errors='replace')
    lib.disposeString(value)
    return s


def spelling(node):
    return string(lib.getCursorSpelling(node))


def qualified(node):
    parts = []
    while 1 <= node.kind <= 39:
        parts.append(spelling(node) or '(anonymous)')
        node = lib.getCursorSemanticParent(node)
    return '::'.join(reversed(parts))


def children(node, recurse=False):
    result = []

    def visit(child, parent, data):
        result.append(child)
        return 2 if recurse else 1

    lib.visitChildren(node, Visitor(visit), None)
    return result


def type_pair(t):
    return dict(type=string(lib.getTypeSpelling(t)),
                canonical=string(lib.getTypeSpelling(lib.getCanonicalType(t))))


def typed(node):
    return dict(name=spelling(node), **type_pair(lib.getCursorType(node)))


SIM = re.compile(r'\bSimulation\b')


def simulation(*values):
    return sorted({v for v in values if SIM.search(v)})


def body_refs(nodes):
    refs = set()
    for node in nodes:
        if node.kind in (10, 27, 28, 29) or node.kind >= 400:
            continue
        for item in [node, *children(node, True)]:
            if item.kind in (43, 45, 46, 49, 101, 102, 103):
                refs.add(qualified(lib.getCursorReferenced(item)))
            if item.kind in (9, 43, 101, 102, 103, 132):
                refs.update(type_pair(lib.getCursorType(item)).values())
    return simulation(*refs)


@functools.lru_cache(None)
def markers(path, operations=False, prefix='// Linux XP2 RVA '):
    by_line = {}
    tags = []
    for i, line in enumerate(Path(path).read_text().splitlines(), 1):
        stripped = line.strip()
        if operations and stripped.startswith('// Linux XP2 template '):
            tags = stripped.split()[4:5]
        elif not operations and stripped.startswith(prefix):
            for word in stripped[len(prefix):].replace(',', ' ').split():
                if not re.fullmatch(r'0x[0-9a-fA-F]+', word):
                    break
                tags.append(int(word, 16))
        elif tags and stripped and not stripped.startswith('//'):
            by_line[i] = tags
            if not stripped.startswith('[[') or not stripped.endswith(']]'):
                tags = []
    return by_line


# CXCursorKind values from clang-c/Index.h
FUNCTIONS = {8: 'function', 21: 'method', 24: 'ctor', 25: 'dtor', 26: 'conversion', 30: 'template'}
RECORDS = {2, 3, 4, 31, 32}


def addresses(row):
    tags = markers(row['file'])
    line = row['line']
    if line in tags:
        return tags[line]
    # Template parameter lists sometimes precede the marker.
    if row['kind'] == 'template' and row['body_start_byte'] is not None:
        for i in range(line + 1, row['end_line'] + 1):
            if i in tags:
                prefix = Path(row['file']).read_bytes()[row['start_byte']:row['body_start_byte']]
                if i <= line + prefix.count(b'\n'):
                    return tags[i]
                break
    return [None]


def function(node, loc):
    t = lib.getCursorType(node)
    sig = type_pair(t)
    parts = children(node)
    # Direct children can include ParmDecls nested in a function return
    # type. libclang exposes argument cursors except on function templates.
    nargs = lib.Cursor_getNumArguments(node)
    params = ([typed(lib.Cursor_getArgument(node, i)) for i in range(nargs)]
              if nargs >= 0 else [typed(p) for p in parts if p.kind == 10])
    result = type_pair(lib.getCursorResultType(node))
    owner = qualified(lib.getCursorSemanticParent(node))
    definition = bool(lib.isCursorDefinition(node) or lib.CXXMethod_isDefaulted(node))
    body = next((lib.getCursorExtent(p) for p in parts if p.kind == 202), None)
    row = dict(**loc, owner=owner, name=spelling(node), kind=FUNCTIONS[node.kind],
               signature=sig['type'], canonical=sig['canonical'], params=params,
               result=result['type'], canonical_result=result['canonical'],
               body_start_byte=position(lib.getRangeStart(body))[2] if body else None,
               body_end_byte=position(lib.getRangeEnd(body))[2] if body else None,
               static=bool(lib.CXXMethod_isStatic(node)),
               virtual=bool(lib.CXXMethod_isVirtual(node)), const=bool(lib.CXXMethod_isConst(node)),
               volatile=bool(re.search(r'\)\s*(?:const\s+)?volatile\b', sig['type'])),
               variadic=bool(lib.Cursor_isVariadic(node)),
               ref=['', '&', '&&'][lib.Type_getCXXRefQualifier(t)],
               simulation=simulation(owner, *sig.values(), *result.values(),
                                     *(p[k] for p in params for k in ('type', 'canonical'))),
               body_simulation=body_refs(parts) if definition else [])
    declarations = markers(loc['file'], prefix='// XP2 declaration ').get(loc['line'])
    if declarations:
        row['declaration_rvas'] = declarations
    tags = addresses(row) if definition else [None]
    if definition:
        row['operation'] = markers(loc['file'], True).get(loc['line'], [''])[0]
    return [('functions' if definition else 'declarations', dict(**row, rva=rva))
            for rva in tags]


def record(node, loc):
    t = lib.getCursorType(node)
    fields, bases = [], []
    parts = children(node)
    # The ordinary cursor walk skips implicit fields for anonymous unions.
    # Ask the record type for its actual ordered fields in that case.
    if any(c.kind in (2, 3) and lib.Cursor_isAnonymousRecordDecl(c) for c in parts):
        direct = []
        lib.Type_visitFields(t, FieldVisitor(lambda c, _: direct.append(c) or 1), None)
        if direct:
            parts = [p for p in parts if p.kind != 6] + direct
    for child in parts:
        if child.kind == 6:
            width = lib.getFieldDeclBitWidth(child)
            field = typed(child)
            if re.search(r'\(anonymous (?:union|struct) at ', field['name']):
                field['name'] = ''
            fields.append(dict(**field, offset_bits=lib.Cursor_getOffsetOfField(child),
                               bit_size=width if width >= 0 else None))
        elif child.kind == 44:
            bases.append(dict(**type_pair(lib.getCursorType(child)),
                              access=['', 'public', 'protected', 'private'][lib.getCXXAccessSpecifier(child)],
                              virtual=bool(lib.isVirtualBase(child))))
    name = qualified(node)
    return dict(**loc, name=name, rvas=markers(loc['file']).get(loc['line'], []),
                size=lib.Type_getSizeOf(t), align=lib.Type_getAlignOf(t),
                fields=fields, bases=bases,
                simulation=simulation(name, *(v[k] for v in fields + bases for k in ('type', 'canonical'))))


def position(location):
    f, line, offset = P(), U(), U()
    lib.getExpansionLocation(location, ct.byref(f), ct.byref(line), None, ct.byref(offset))
    return f.value, line.value, offset.value


def walk(unit):
    files = {}

    def path_for(f):
        if f not in files:
            path = Path(string(lib.getFileName(f))).resolve()
            relative = str(path.relative_to(Path.cwd())) if path.is_relative_to(Path.cwd()) else str(path)
            files[f] = relative if any(path.is_relative_to(r) for r in roots) else None
        return files[f]

    found_libcxx = False

    def visit(parent):
        nonlocal found_libcxx
        for node in children(parent):
            if node.kind not in FUNCTIONS and node.kind not in RECORDS | {22, 23, 1}:
                continue
            # Record the actual inline ABI namespace, even in system headers.
            # Clang elides it in type spellings. A different STL is not evidence.
            if (not found_libcxx and node.kind == 22 and spelling(node) == 'std'
                    and parent.kind == 350):
                for child in children(node):
                    if (child.kind == 22 and lib.Cursor_isInlineNamespace(child)
                            and spelling(child) == '__1'):
                        found_libcxx = True
                        yield 'namespaces', dict(name='std::__1', inline=True)
                        break
            extent = lib.getCursorExtent(node)
            f, line, start = position(lib.getRangeStart(extent))
            path = path_for(f) if f else None
            if not path or path in seen:
                continue
            _, end_line, end = position(lib.getRangeEnd(extent))
            loc = dict(file=path, line=line, end_line=end_line, start_byte=start, end_byte=end)
            if node.kind in FUNCTIONS:
                if not lib.CXXMethod_isDeleted(node):
                    yield from function(node, loc)
            elif node.kind in RECORDS:
                if lib.isCursorDefinition(node):
                    yield 'classes', record(node, loc)
                    yield from visit(node)
            else:
                yield from visit(node)
    yield from visit(lib.getTranslationUnitCursor(unit))
    seen.update(files.values())


def init(library, directories):
    global lib, roots, seen
    lib, roots, seen = bind(library), directories, set()


def parse(job):
    path, flags = job
    args = (S * len(flags))(*(v.encode() for v in flags))
    index = lib.createIndex(0, 0)
    unit = lib.parseTranslationUnit(index, path.encode(), args, len(flags), None, 0, 0)
    try:
        if not unit:
            return [('diagnostics', dict(file=path, severity=4, message='parse failed'))]
        rows = []
        for i in range(lib.getNumDiagnostics(unit)):
            diag = lib.getDiagnostic(unit, i)
            rows.append(('diagnostics', dict(file=path, severity=lib.getDiagnosticSeverity(diag),
                                              message=string(lib.formatDiagnostic(diag, 3)))))
            lib.disposeDiagnostic(diag)
        if not any(row['severity'] >= 3 for _, row in rows):
            rows.extend(walk(unit))
        return rows
    finally:
        if unit:
            lib.disposeTranslationUnit(unit)
        lib.disposeIndex(index)


def production():
    commands = subprocess.check_output(['ninja', '-C', 'target/cpp', '-t', 'commands', 'c6-decomp'], text=True)
    covered = set()
    library_flags = None
    for line in commands.splitlines():
        if ' -c ' in line and re.search(r'CMakeFiles/c6(?:_lua|-decomp)?\.dir/', line):
            parts = shlex.split(line)
            path = Path(parts[-1])
            # GCC accepts narrowing initializers with a warning in this build.
            flags = parts[1:parts.index('-MD')] + ['-Wno-error=c++11-narrowing']
            if '/c6.dir/' in str(path):
                library_flags = flags
            if path.parent.name == 'Unity':
                covered.update(Path(f) for f in re.findall(r'#include "(.+)"', path.read_text()))
            else:
                covered.add(path)
            yield str(path), flags

    # New files after a branch switch may not yet be listed by Ninja.
    if not library_flags:
        raise ValueError('Missing c6 target in target/cpp')
    for path in sorted(set((Path.cwd() / 'src').rglob('*.cpp')) - covered):
        print(f'Using library flags for unlisted source {path}', file=sys.stderr)
        yield str(path), library_flags


def emit(out, results):
    """Deduplicate shared headers by location, including inferred noexcept variants."""
    keys = set()
    errors = 0
    for path, rows in results:
        for kind, row in rows:
            if kind == 'diagnostics':
                errors += row['severity'] >= 3
            elif kind != 'namespaces':
                key = kind, row['file'], row['start_byte'], row['name'], row.get('owner'), row.get('rva')
                if key in keys:
                    continue
                keys.add(key)
            print(json.dumps(row), file=out[kind])
        print(f'{path} ({errors} errors)', file=sys.stderr)
    return int(errors != 0)


def uncovered_headers(indexed):
    # Some templates are exercised only by checks or have no active callers.
    for path in sorted(Path('include').rglob('*.hpp')):
        if str(path) not in indexed and '// Linux XP2 ' in path.read_text():
            yield path


def results(pool, jobs, supplement):
    indexed = set()
    for i, rows in enumerate(pool.map(parse, jobs), 1):
        indexed.update(row['file'] for kind, row in rows if kind not in ('diagnostics', 'namespaces'))
        yield f'{i}/{len(jobs)} {jobs[i - 1][0]}', rows
    if supplement:
        flags = next(flags for path, flags in jobs if '/c6.dir/' in path)
        headers = [(str(path.resolve()), ['-x', 'c++', *flags]) for path in uncovered_headers(indexed)]
        for job, rows in zip(headers, pool.map(parse, headers)):
            yield job[0], rows


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out', type=Path, required=True)
    p.add_argument('--libclang', default='/usr/lib/llvm-18/lib/libclang.so.1')
    p.add_argument('-j', type=int, default=4)
    group = p.add_mutually_exclusive_group()
    group.add_argument('--file', action='append', type=Path)
    group.add_argument('--umbrella', type=Path)
    p.add_argument('--include', action='append', type=Path, default=[])
    a = p.parse_args()
    directories = [r.resolve() for r in a.include]
    if a.umbrella:
        directories.append(a.umbrella.resolve().parent)
        flags = ['-x', 'c++', '-std=c++17']
        flags.append('-I' + str(a.umbrella.resolve().parent))
        eastl = Path('target/cpp/eastl-probe-flags.txt')
        if eastl.is_file() and EASTL_INCLUDE.is_dir():
            flags.extend(eastl_flags(eastl.parent))
        root = Path(os.environ.get('C6_CLANG6_ROOT', 'target/clang6/root')).resolve()
        if root.exists() or 'C6_CLANG6_ROOT' in os.environ:
            libcxx = root / 'usr/include/c++/v1'
            if not libcxx.is_dir():
                p.error(f'Missing Clang 6 libc++ headers at {libcxx}')
            flags += [f'--sysroot={root}', '-nostdinc++', '-isystem', str(libcxx)]
        jobs = [(str(a.umbrella.resolve()), flags)]
    else:
        directories.extend([Path.cwd() / 'src', Path.cwd() / 'include'])
        jobs = list(production())
        if a.file:
            flags = next(flags for path, flags in jobs if '/c6.dir/' in path)
            directories.extend(f.resolve().parent for f in a.file)
            jobs = [(str(f.resolve()), ['-x', 'c++', *flags]) for f in a.file]
    extra = ['-I' + str(d) for d in a.include] + ['-ferror-limit=0']
    jobs = [(path, flags + extra) for path, flags in jobs]
    a.out.mkdir(parents=True, exist_ok=True)
    with ExitStack() as stack:
        outputs = {k: stack.enter_context((a.out / (k + '.jsonl')).open('w'))
                   for k in ('functions', 'classes', 'diagnostics', 'declarations', 'namespaces')}
        with ProcessPoolExecutor(min(a.j, len(jobs)), initializer=init,
                                 initargs=(a.libclang, directories)) as pool:
            return emit(outputs, results(pool, jobs, not (a.file or a.umbrella)))


if __name__ == '__main__':
    sys.exit(main())
