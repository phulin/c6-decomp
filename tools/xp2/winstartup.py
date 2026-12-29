"""XP2 startup pointers and vtable slots in the object and the loaded image."""
from collections import defaultdict
import struct

from winregistrations import INTERFACES


def object_pointers(path, tables):
    """Read the actual ADDR64 relocations, including the 8-byte addends."""
    d = path.read_bytes()
    big = d.startswith(b'\0\0\xff\xff')
    if big:
        count, syms, total = struct.unpack_from('<III', d, 44)
        first, stride = 56, 20
    else:
        _, count, _, syms, total, extra, _ = struct.unpack_from('<HHIIIHH', d)
        first, stride = 20+extra, 18
    strings = syms + total*stride

    def name(i):
        start = syms+i*stride
        offset, = struct.unpack_from('<I', d, start+4)
        if not d.startswith(bytes(4), start):
            return d[start:start+8].rstrip(b'\0').decode('latin1')
        pos = strings+offset
        return d[pos:d.index(b'\0', pos)].decode('latin1')

    def pointers(section, offset):
        header = first+40*(section-1)
        data, rel = struct.unpack_from('<II', d, header+20)
        n, = struct.unpack_from('<H', d, header+32)
        for j in range(n):
            pos, sym, kind = struct.unpack_from('<IIH', d, rel+j*10)
            if pos >= offset:
                if kind != 1:
                    raise ValueError('expected an AMD64 ADDR64 pointer')
                addend, = struct.unpack_from('<q', d, data+pos)
                yield pos-offset, name(sym), addend

    initializers = {}
    slots = {}
    for i in range(count):
        if d.startswith(b'.CRT$XCU', first+i*40):
            for offset, target, addend in pointers(i+1, 0):
                if target in initializers:
                    raise ValueError(f'duplicate initializer {target}')
                initializers[target] = i+1, offset, addend
    i = 0
    while i < total:
        start = syms+i*stride
        section, = struct.unpack_from('<i' if big else '<h', d, start+12)
        if section > 0 and d.startswith(bytes(4), start):
            table = name(i)
            if table in tables:
                offset, = struct.unpack_from('<I', d, start+8)
                for off, target, addend in pointers(section, offset):
                    slots[table, off] = target, addend
        i += 1+d[start+stride-1]
    return initializers, slots


def base_relocations(image, start, length):
    end = start+length
    while start < end:
        page, size = struct.unpack_from('<II', image, start)
        if size < 8 or start+size > end:
            raise ValueError('invalid XP2 base relocation block')
        for entry, in struct.iter_unpack('<H', image[start+8:start+size]):
            if entry >> 12 == 10:  # IMAGE_REL_BASED_DIR64
                yield page+(entry & 4095)
        start += size


def record(db, ev, obj):
    starts, slots = object_pointers(obj, ev.catalog.tables)
    image = ev.image
    sections = {n:(a, size) for n, a, size, *_ in ev.sections}
    fixups = set(base_relocations(image, *sections[b'.reloc']))
    data, length = sections[b'.rdata']
    locations = defaultdict(list)
    for p in fixups:
        if data <= p <= data+length-8:
            target = struct.unpack_from('<Q', image, p)[0]-ev.base
            locations[target].append(p)
    names = {r.label:r.name for r in ev.roots if r.source == 'startup jump'}
    for label, entry in ev.catalog.entries.items():
        site, = locations[entry.initializer]
        symbol = names.get(label)
        section, off, addend = starts[symbol] if symbol else (None, None, None)
        if addend or ev.relative(entry.initializer+1) != entry.register:
            raise ValueError(f'inconsistent initializer for {label}')
        if ev.relative(entry.register+31) != entry.factory:
            raise ValueError(f'inconsistent factory for {label}')
        getter_slot, create_slot = INTERFACES[label.split('_')[0]]
        getter = struct.unpack_from('<Q', image, entry.factory+getter_slot*8)[0]-ev.base
        literal = ev.relative(getter+3)
        if not image.startswith(label.encode()+b'\0', literal):
            raise ValueError(f'inconsistent type name for {label}')
        db.execute('INSERT INTO startup VALUES(?,?,?,?,?,?,?,?,?,?)',
                   (label, site, symbol, section, off, addend, getter_slot, getter, literal, create_slot))
    for m in ev.catalog.methods:
        site = m.address + 8*m.slot
        target, addend = slots[m.table, m.slot*8]
        if (site not in fixups or target != m.symbol or addend or
                struct.unpack_from('<Q', image, site)[0] != ev.base+m.target+addend):
            raise ValueError(f'inconsistent slot {m.table}+{8*m.slot}')
        db.execute('INSERT INTO vtables VALUES(?,?,?,?,?,?,?,?,?)',
                   (m.label, m.role, m.table, m.address, m.slot, site, m.symbol, m.target, addend))


SCHEMA = """
CREATE TABLE startup(label TEXT PRIMARY KEY REFERENCES registrations(label),
                     crt_site INTEGER, initializer_symbol TEXT, crt_section INTEGER,
                     crt_offset INTEGER, addend INTEGER, getter_slot INTEGER, getter_rva INTEGER,
                     label_rva INTEGER, create_slot INTEGER);
CREATE TABLE vtables(label TEXT REFERENCES registrations(label), role TEXT, table_symbol TEXT,
                     table_rva INTEGER, slot INTEGER, site INTEGER, symbol TEXT, rva INTEGER,
                     addend INTEGER, PRIMARY KEY(label,role,slot));
CREATE VIEW startup_methods AS
 SELECT r.label,s.crt_site,r.initializer,r.register_rva,r.factory,s.getter_slot,s.getter_rva,
        s.label_rva,s.create_slot,r.create_rva,r.instance,r.source,v.role,v.table_symbol,
        v.table_rva,v.slot,v.site,v.symbol,v.rva,f.cpp,f.status
 FROM registrations r JOIN startup s USING(label) LEFT JOIN vtables v USING(label)
 LEFT JOIN functions f ON (f.symbol,f.rva)=(v.symbol,v.rva);
"""


def trace(db, label):
    rows = db.execute('SELECT * FROM startup_methods WHERE label=? ORDER BY role,slot',
                      (label.upper(),))
    first = True
    for r in rows:
        if first:
            print(f"{r['label']}  startup {r['crt_site']:#x} -> {r['initializer']:#x} "
                  f"-> register {r['register_rva']:#x} -> factory {r['factory']:#x}")
            print(f"  name at {r['label_rva']:#x} via slot {r['getter_slot']}  "
                  f"Create {r['create_rva']:#x} via slot {r['create_slot']}  "
                  f"instance {r['instance']:#x} [{r['source']}]")
            first = False
        if r['symbol']:
            print(f"  {r['role']:8} slot {r['slot']:2} at {r['site']:#x} -> {r['rva']:#x}  "
                  f"{r['cpp']}  [{r['status']}]")
    if first:
        raise SystemExit(f'No registration for {label}')
