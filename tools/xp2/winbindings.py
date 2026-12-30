"""Resolve additional Windows addresses from the compiled objects and DLL tables."""
from bisect import bisect_left, bisect_right
from collections import defaultdict
from pathlib import Path
import sqlite3
import struct

import winnames
from winreview import read


def weak_externals(data):
    """Read weak external defaults from COFF and bigobj auxiliary records."""
    if data[:4] == b'\0\0\xff\xff':
        start, count = struct.unpack_from('<II', data, 48)
        width = 20
    else:
        start, count = struct.unpack_from('<II', data, 8)
        width = 18
    strings = start + count*width

    def name(index):
        pos = start + index*width
        if data[pos:pos+4] != bytes(4):
            return data[pos:pos+8].rstrip(b'\0').decode('latin1')
        off = strings + struct.unpack_from('<I', data, pos+4)[0]
        return data[off:data.index(b'\0', off)].decode('latin1')

    i = 0
    while i < count:
        aux = start + (i+1)*width
        extra = data[aux-1]
        if data[aux-2] == 105 and extra == 1:
            index, search = struct.unpack_from('<II', data, aux)
            if search in (1, 2, 3) and index < count:
                yield name(i), name(index)
        i += 1+extra


def fallbacks(paths, funcs):
    targets = defaultdict(set)
    for p in paths:
        for n, other in weak_externals(p.read_bytes()):
            targets[n].add(other)
    return {n:other for n,values in targets.items() if len(values)==1 and n not in funcs
            for other in values if other in funcs}


def unique(items):
    return {n:next(iter(v)) for n,v in items.items() if len(v)==1}


def reviewed_targets(folder, funcs):
    """Slot and callback corrections override the earlier guesses."""
    values = defaultdict(set)
    for a, _, _, _, n in read(folder, 'corrections.csv'):
        values[n].add(int(a,16))
    for a, _, n, _ in read(folder, 'estimate-changes.csv'):
        # Only revisions with an actual compiled symbol can bind operands.
        if n in funcs:
            values[n].add(int(a,16))
    handles = {n.split('@@',1)[0][1:]:n for n in
               {r[2] for s in funcs if s.startswith('??__Eg_On')
                for _,rs in funcs[s] for r in rs if r[2].startswith('?g_On')}}
    for a, h, *_, n in read(folder, 'signals.csv'):
        values[n].add(int(a,16))
        key = n[5:].split('@@',1)[0]
        if key in handles:
            values[handles[key]].add(int(h,16))
    return unique(values)


def unambiguous_tables(methods, tables):
    """One DLL lambda descriptor cannot represent two distinct closure types.

    Several identical constructor bodies can suggest the same table. Leave
    those candidates to the installer and callback checks. Ordinary virtual
    tables can still fold to a shared address.
    """
    records = list(methods)
    owners = defaultdict(set)
    for p, table, slot, name, _ in records:
        if table.startswith(winnames.FUNC) and (slot*8, name) in tables.get(table, ()):
            owners[p].add(table)
    for row in records:
        p, table = row[:2]
        if not table.startswith(winnames.FUNC) or len(owners[p]) == 1:
            yield row


def additional(folder, digest, funcs, tables):
    """Use literal and table evidence before considering linker order."""
    values = defaultdict(set)
    with sqlite3.connect(winnames.DB.resolve().as_uri()+'?mode=ro', uri=True) as db:
        if dict(db.execute('SELECT * FROM metadata'))['sha256'] != digest:
            raise ValueError('different DLL in Windows names database')
        for n, a in db.execute("SELECT name,rva FROM labels WHERE method='strings'"):
            values[n].add(a)
        methods = db.execute('SELECT vtable,table_name,slot,symbol,rva FROM methods')
        for p, t, i, n, a in unambiguous_tables(methods, tables):
            if (8*i,n) in tables.get(t, ()):
                values[n].add(a)
                values[t].add(p)
    result = unique(values)
    result.update(reviewed_targets(folder, funcs))
    return result


def unchanged_methods(image, mapping, names, known, layout):
    """Correct a displaced layout estimate without consulting callers.

    Require the same two independently located neighbours in the map and
    current DLL, a unique unchanged body in both DLLs and a second existing
    nomination at the corrected address. Never promote one result into a
    witness for another.
    """
    import cmp

    competing = {n for a, candidates in names.items() for n in candidates
                 if n in layout and n in known and known[n] != a}
    if not competing:
        return {}
    _, strong, _, old, starts = cmp.locate('old')
    addresses, _, records = cmp.loadmap()
    keys = sorted(records)
    current = sorted(mapping)
    result = {}
    for i, key in enumerate(keys[1:-1], 1):
        if len(records[key]) != 1 or records[key][0][0] not in competing:
            continue
        left, right = keys[i-1], keys[i+1]
        if len(records[left]) != 1 or len(records[right]) != 1:
            continue
        (first, owner), (name, middle), (last, end) = (
            records[k][0] for k in (left, key, right))
        if owner != middle or owner != end or first in layout or last in layout:
            continue
        if any(len(addresses[n]) != 1 for n in (first, name, last)):
            continue
        a, c = known.get(first), known.get(last)
        if a is None or c is None or c-a != right-left:
            continue
        b = a + (key-left)
        j = bisect_left(current, a)
        if current[j:j+3] != [a,b,c] or any(mapping[k][2] for k in (a,b,c)):
            continue
        if name not in names.get(b, ()) or known[name] == b:
            continue
        p = strong.get(left)
        if p is None:
            continue
        q, r = p + (key-left), p + (right-left)
        j = bisect_left(starts, p)
        if (strong.get(key) != q or strong.get(right) != r
                or starts[j:j+3] != [p,q,r]):
            continue
        # Check the whole interval including padding. Require a unique
        # occurrence of the unpadded body even at non-entry offsets.
        code = image[b:c].rstrip(b'\xcc')
        if len(code) < 16 or old[q:r] != image[b:c]:
            continue
        if any(buf.find(code) != pos or buf.find(code, pos+1) != -1
               for buf, pos in ((old,q), (image,b))):
            continue
        result[name] = b
    return result


def direction_tables(image):
    """Identify the two six-element coordinate tables used by the map.

    The cache has its own copy of these offsets. Distinguish the game
    tables using the indexed loads in IInstance::GetAdjacentPlotIndex.
    """
    code = image[0x60d810:0x60d810+218]
    offsets = (0,1,1,0,-1,-1,1,0,-1,-1,0,1)
    if image[0xb61670:0xb616a0] != struct.pack('<12i', *offsets):
        return {}
    loads = bytes.fromhex('44 8b 84 8a 70 16 b6 00 8b 8c 8a 88 16 b6 00')
    if loads not in code:
        return {}
    return {'?ms_iHexDirectionX@Direction@Hexspace@Map@GameCore@@0PAHA':0xb61670,
            '?ms_iHexDirectionY@Direction@Hexspace@Map@GameCore@@0PAHA':0xb61688}


def adjacent_plot_index(image, funcs):
    """Recognize the index conversion from its grid arithmetic and two tables.

    Keep this check independent of the callers. The body itself still has to
    compile and pass the regular byte comparison to earn a match.
    """
    a = 0x60d810
    code = image[a:a+218]
    if (not code.startswith(bytes.fromhex('48 83 ec 08 4c 8b d9 8b c2 41 83 f8 ff'))
            or bytes.fromhex('44 8b 49 28 99 41 f7 f9') not in code
            or not code.endswith(bytes.fromhex('41 0f af c1 41 03 c0 48 83 c4 08 c3'))):
        return {}
    if not direction_tables(image) or a+0x3d+struct.unpack_from('<i',code,0x39)[0]!=0:
        return {}
    return {n:a for n in funcs if n=='?GetAdjacentPlotIndex@IInstance@Map@GameCore@@QEBAHHW4DirectionTypes@3@@Z'}


def reviewed_methods(mapping, funcs, names):
    """Offer ordinary methods by fully qualified name, including overloads.

    The review records use C++ spelling. A name here only nominates a
    compiled body for comparison, and never establishes a callee address.
    """
    import re
    wanted = defaultdict(set)
    for a,(label,source,area,_) in mapping.items():
        if area:
            continue
        # Reviewed global lifetimes use C++ names. MSVC generates a
        # separate initializer (E) and destructor (F) for each object.
        if source in ('manual review','startup cleanup') and label.startswith(('initialize ', 'destroy ')):
            action,qualified = label.split(' ',1)
            if re.fullmatch(r'(?:\w+::)+\w+',qualified):
                prefix = '??__E' if action=='initialize' else '??__F'
                symbol = prefix+'@'.join(reversed(qualified.split('::')))+'@@YAXXZ'
                if symbol in funcs:
                    names[a].add(symbol)
        if source not in ('manual review','reviewed helper'):
            continue
        name = label.partition('(')[0].strip()
        if re.fullmatch(r'(?:\w+::)+~?\w+',name):
            wanted[name].add(a)
    for n in funcs:
        if not n.startswith('?'):
            continue
        m = re.match(r'^\?(?:\?([01]))?(\w+(?:@\w+)*)@@',n)
        if not m:
            continue
        parts = m[2].split('@')
        name = '::'.join(reversed(parts))
        if m[1]:
            name += ('::~' if m[1]=='1' else '::')+parts[0]
        for a in wanted.get(name,()):
            names[a].add(n)


def closure_candidates(mapping, funcs, names, known, layout):
    """Propose other methods of a uniquely paired closure, never an address.

    The compiler can change the hash in every member of a lambda together.
    Pair identifiers only through an independently located method. Retain
    the entire decorated signature apart from that one identifier.
    """
    tag = winnames.LAMBDA
    pairs = defaultdict(set)
    reverse = defaultdict(set)
    for symbol, a in known.items():
        if symbol in layout or symbol not in funcs or a not in mapping or mapping[a][2]:
            continue
        current = set(tag.findall(symbol))
        original = set(tag.findall(mapping[a][0]))
        if len(current) == len(original) == 1:
            new, = current
            old, = original
            if symbol.replace(new, old) in names.get(a, ()):
                pairs[old].add(new)
                reverse[new].add(old)
    changes = {old: new for old, new in unique(pairs).items()
               if len(reverse[new]) == 1 and old != new}
    for a, candidates in names.items():
        if a not in mapping or mapping[a][2]:
            continue
        for symbol in list(candidates):
            if '<lambda_' not in symbol:
                continue
            tags = set(tag.findall(symbol))
            if len(tags) == 1:
                old, = tags
                if old in changes:
                    candidate = symbol.replace(old, changes[old])
                    if candidate in funcs:
                        candidates.add(candidate)


def body_addresses(image, tls, mapping, funcs, literals, names, known, layout, *, verify_layout=False):
    """Locate callees using their code, without reading the caller's displacement.

    Many instantiations of vector<T*>::_Reallocate, for example, share one
    implementation. Keep all aliases with a single fit, but count the address
    only once. Look at the whole function, including unaligned entry points.
    """
    import cmp
    import winsymbols

    stop = dict(zip(mapping, list(mapping)[1:]+[len(image)]))
    by_prefix = defaultdict(list)
    for a in mapping:
        by_prefix[image[a:a+3]].append(a)
    patterns = {}

    def searchable(code, rs):
        return len(code) >= 3 and all(r[0] >= 3 and r[1] in (3,4,5,6,7,8,9,11) for r in rs)

    def places(code, rs):
        if not searchable(code, rs):
            return ()
        mask = cmp.mask(code,rs)
        key = mask, tuple(r[0] for r in rs)
        if key not in patterns:
            length = len(code)
            prefix = code[:min((r[0] for r in rs), default=length)]
            patterns[key] = tuple(a for a in by_prefix[code[:3]]
                                  if mapping[a][-1] <= length <= stop[a]-a
                                  and image.startswith(prefix,a)
                                  and cmp.mask(image[a:a+length],rs) == mask)
        return patterns[key]

    if verify_layout:
        # Virtual and folded methods can have no direct callers. Recheck
        # predictions against every start, including excluded addresses.
        requested = set(layout)
        requested.update(n for candidates in names.values() for n in candidates
                         if len(funcs.get(n, ())) > 1)
    else:
        # A callback can have a unique compiled destination even when the
        # generated lambda ID changed and the callback itself has no name yet.
        requested = {r[2] for n,bodies in funcs.items() if n.startswith('?_Do_call@?$_Func_impl@')
                     for _,rs in bodies for r in rs}
        for a in mapping:
            for n in names.get(a, ()):
                for c,rs in funcs.get(n, ()):
                    requested.update(r[2] for r in rs)
    pending = {}
    # A caller can require an entire chain of folded template bodies.
    # Follow only dependencies of callees with an actual candidate in XP2.
    queue = list(requested)
    while queue:
        n = queue.pop()
        if n in known and n not in layout or n not in funcs:
            continue
        bodies = funcs[n]
        if len(bodies) > 1 and verify_layout:
            # Different objects can emit different code for one inline
            # function. Require that just one variant fits anywhere in the
            # DLL, then verify all its references as for a single definition.
            if any(not searchable(c, refs) for c, refs in bodies):
                continue
            bodies = {key: obj for key, obj in bodies.items() if places(*key)}
        if len(bodies) != 1:
            continue
        (code,rs),obj = next(iter(bodies.items()))
        loc = places(code,rs)
        if not loc:
            continue
        # Several hundred static cleanup functions can share a twelve-byte
        # body. Preselect on a resolved global, then check every field below.
        if len(loc)>256:
            reliable = [r for r in rs if r[2] in known and r[2] not in layout
                        and not r[4] and not winsymbols.literal(r[2], literals[obj])]
            if reliable:
                r = reliable[0]
                loc = [a for a in loc if winsymbols.decode(image,a,code,r,tls).address == known[r[2]]]
            elif not any(not r[4] and winsymbols.literal(r[2], literals[obj]) for r in rs):
                continue
            # A short getter can instead be unique by its complete string
            # literal. Check all its candidates in the normal loop below.
        if not loc:
            continue
        pending[n] = code,rs,literals[obj],loc
        for _,_,dep,_,_ in rs:
            if not verify_layout and dep in funcs and dep not in requested:
                requested.add(dep)
                queue.append(dep)

    # Revisit ambiguous bodies after another round has resolved their targets.
    # Never use a layout prediction to disambiguate an operand here.
    while pending:
        found = {}
        for n,(code,rs,pool,loc) in pending.items():
            candidates = []
            for a in loc:
                missing = False
                for r in rs:
                    op = winsymbols.decode(image,a,code,r,tls)
                    data = winsymbols.literal(op.name,pool)
                    if op.local is not None:
                        expected = op.local
                    elif op.name == n:
                        expected = a
                    elif data is not None:
                        if winsymbols.literal_status(image,op.address,op.name,data) != 'literal':
                            break
                        continue
                    elif op.name in known and op.name not in layout:
                        expected = known[op.name]
                    else:
                        missing = True
                        continue
                    if expected != op.address:
                        break
                else:
                    candidates.append((a,missing))
                    if len(candidates)>1:
                        break
            if len(candidates)!=1:
                continue
            a, missing = candidates[0]
            # Replacing a layout estimate requires the complete linked
            # body. No prediction may serve as evidence for another.
            if verify_layout and (missing or len(code)-4*len(rs)<12):
                continue
            supported = n in names.get(a,())
            if missing and (not supported or len(code)-4*len(rs)<16 or known.get(n,a)!=a):
                continue
            if not supported and len(code)-4*len(rs)<12:
                continue
            found[n] = a
        if not found:
            break
        for n,a in found.items():
            del pending[n]
            known[n] = a
            layout.discard(n)
            names[a].add(n)


def folded_stubs(image, mapping, funcs, names, known, layout):
    """MSVC folds empty methods and constructors across unrelated classes.

    Require one actual function of that length and content in all of XP2,
    including excluded areas, and at least two named compiled implementations
    at that location. Neither the code nor the aliases may contain a fixup.
    """
    sites = defaultdict(set)
    for a,(_,_,_,size) in mapping.items():
        if size in (3,4):
            code = image[a:a+size]
            if code in (b'\xc2\0\0', b'\x48\x8b\xc1\xc3'):
                sites[code].add(a)
    anchors = {}
    for c,a in unique(sites).items():
        named = {n for n in names.get(a,()) if known.get(n)==a and n not in layout
                 and len(funcs.get(n,()))==1 and (c,()) in funcs[n]}
        if len(named)>=2:
            anchors[c] = a
    aliases = {}
    for n,variants in funcs.items():
        if n in known or len(variants)!=1:
            continue
        code,rs = next(iter(variants))
        if not rs and code in anchors:
            aliases[n] = anchors[code]
    return aliases


def getter_aliases(image, mapping, funcs, known, verified):
    """Bind folded field getters independently of any incoming call.

    Only accept a single mov eax,[rcx+offset] followed by ret. Search the
    entire inventory, including excluded code, and require a separately
    verified implementation at the unique address.
    """
    sites = defaultdict(set)
    for a,(_,_,_,length) in mapping.items():
        if length not in (4,7):
            continue
        code = bytes(image[a:a+length])
        if code[-1:] == b'\xc3' and code[:2] == (b'\x8bA' if length==4 else b'\x8b\x81'):
            sites[code].add(a)
    anchors = {code:a for code,a in unique(sites).items() if a in verified}
    result = {}
    for n,bodies in funcs.items():
        if n in known or len(bodies)!=1 or not n.startswith('?Get'):
            continue
        code,rs = next(iter(bodies))
        if not rs and code in anchors:
            result[n] = anchors[code]
    return result


def forwarding_aliases(image, mapping, funcs, names, known, layout=()):
    """Identify folded tail jumps from the independently resolved destination.

    Require a single jump to the target in the image and a named implementation
    with exactly the same COFF body and relocation. Never infer a destination
    from the caller that needs the alias. A layout prediction can be
    replaced only with a separately identified, identical forwarder.
    """
    sites = defaultdict(set)
    for a,(_,_,_,length) in mapping.items():
        if length==5 and image[a]==0xe9:
            sites[a+5+struct.unpack_from('<i',image,a+1)[0]].add(a)
    jumps = unique(sites)
    result = {}
    for n,variants in funcs.items():
        if (n in known and n not in layout) or len(variants)!=1:
            continue
        c,rs = next(iter(variants))
        if c!=b'\xe9\0\0\0\0' or len(rs)!=1:
            continue
        target = rs[0][2]
        if rs[0]!=(1,4,target,0,False):
            continue
        if target in layout:
            continue
        a = jumps.get(known.get(target))
        if a is None:
            continue
        for other in names.get(a, ()):
            if other == n or other in layout or (c,rs) not in funcs.get(other, ()):
                continue
            if n in layout and (known.get(other) != a or len(funcs[other]) != 1):
                continue
            result[n] = a
            break
    return result


def mutual_calls(image, tls, mapping, funcs, literals, names, known, layout, check_body):
    """Identify an inline variant by a pair of reciprocal direct calls.

    An independently identified caller and its callee must come from the
    same object. Locate the callee by its own complete body, including its
    call back, before reading the caller's displacement.
    """
    from collections import ChainMap

    def calls(code, refs):
        return {n for off, kind, n, _, local in refs if not local and kind == 4
                and off and code[off-1] == 0xe8 and code[off:off+4] == bytes(4)}

    reliable = {n:a for n,a in known.items() if n not in layout}
    ends = dict(zip(mapping, list(mapping)[1:]+[len(image)]))
    starts = defaultdict(list)
    for a in mapping:
        starts[image[a:a+3]].append(a)
    proposals = defaultdict(set)
    for n, bodies in funcs.items():
        if n in known or len(bodies) < 2:
            continue
        for (code, refs), obj in bodies.items():
            for caller in calls(code, refs):
                a = reliable.get(caller)
                if a not in mapping or mapping[a][2] or len(funcs.get(caller, ())) != 1:
                    continue
                (outer, operands), owner = next(iter(funcs[caller].items()))
                if owner != obj or n not in calls(outer, operands):
                    continue
                candidates = starts[code[:3]] if all(r[0] >= 3 for r in refs) else mapping
                for b in candidates:
                    if check_body(image, b, mapping[b][-1], ends[b], n, code, refs,
                                  literals[obj], reliable, tls)[0] == 'match':
                        proposals[n].add((b, caller))
    for n, (b, caller) in unique(proposals).items():
        a = reliable[caller]
        (code, refs), obj = next(iter(funcs[caller].items()))
        if a != b and n in names.get(b, ()) and check_body(
                image, a, mapping[a][-1], ends[a], caller, code, refs, literals[obj],
                ChainMap({n:b}, reliable), tls)[0] == 'match':
            known[n] = b


def shared_references(image, tls, mapping, funcs, literals, names, known):
    """Require agreement from different DLL bodies. One vote per caller address."""
    import cmp
    import winsymbols
    sites = defaultdict(lambda:defaultdict(set))
    for a, end in zip(mapping, list(mapping)[1:]+[len(image)]):
        for n in names.get(a, ()):
            if known.get(n) != a or n not in funcs:
                continue
            # A template may have different inline expansions across objects.
            # Select the caller by its instructions alone, before examining
            # any target. Two plausible variants cannot supply evidence.
            fits = [(code, refs, obj) for (code, refs), obj in funcs[n].items()
                    if mapping[a][-1] <= len(code) <= end-a
                    and cmp.mask(code, refs) == cmp.mask(image[a:a+len(code)], refs)]
            if len(fits) != 1:
                continue
            code, rs, obj = fits[0]
            proposed = {}
            for r in rs:
                op = winsymbols.decode(image,a,code,r,tls)
                if not 0 <= op.address < len(image):
                    break
                data = winsymbols.literal(op.name,literals[obj])
                if data is not None:
                    if winsymbols.literal_status(image,op.address,op.name,data) != 'literal':
                        break
                elif op.local is not None:
                    if op.address != op.local:
                        break
                elif op.name in known:
                    if op.address != known[op.name]:
                        break
                elif op.name.startswith('$') or proposed.setdefault(op.name,op.address)!=op.address:
                    break
            else:
                for target,b in proposed.items():
                    if b!=a:
                        sites[target][b].add(a)
    for target,refs in sites.items():
        if len(refs)==1:
            b, = refs
            if len(refs[b])>=2:
                known[target] = b


def control_blocks(image, base, tls, rdata, mapping, funcs, tables, aliases, known,
                   names=None, layout=None):
    """Find complete shared_ptr control tables independently of the factory.

    Slot three is the inherited _Get_deleter. Only accept a unique table
    matching *all four* compiled slots after linkage. This also covers folded
    tables where multiple unrelated types have the same allocation size.
    """
    import winreplay
    getter = '?_Get_deleter@_Ref_count_base@std@@UEBAPEAXAEBVtype_info@@@Z'
    if getter not in known:
        return {}
    lo,hi = rdata
    bounds = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    pointers = {}
    value = struct.pack('<Q',base+known[getter])
    p = lo+24
    while (p := image.find(value,p,hi)) >= 0:
        slots = tuple(ptr-base for ptr in struct.unpack_from('<4Q',image,p-24))
        if p%8==0 and all(t in mapping for t in slots):
            pointers[p-24] = slots
        p += 1
    indexed = [defaultdict(set) for i in range(4)]
    for p,slots in pointers.items():
        for i,t in enumerate(slots):
            indexed[i][t].add(p)
    cache = {}
    found = {}
    methods = defaultdict(set)
    for table,rows in tables.items():
        if not table.startswith('??_7?$_Ref_count_obj_alloc@') or len(rows)!=4:
            continue
        if rows[3]!=(24,getter) or any(off!=8*i for i,(off,_) in enumerate(rows)):
            continue
        remaining = None
        for i in (1,2,3,0):
            symbol = rows[i][1]
            symbol = aliases.get(symbol,symbol)
            variants = funcs.get(symbol,{})
            if len(variants)!=1:
                break
            code,rs = next(iter(variants))
            key = i,code,rs
            if key not in cache:
                fits = set()
                for a,sites in indexed[i].items():
                    if not mapping[a][-1] <= len(code) <= bounds[a]-a:
                        continue
                    if winreplay.bind(code,rs,a,tls,known)==image[a:a+len(code)]:
                        fits.update(sites)
                cache[key] = fits
            remaining = cache[key] if remaining is None else remaining & cache[key]
            if not remaining:
                break
        else:
            if len(remaining)==1:
                p, = remaining
                # Older compilations may have shared a single virtual
                # destructor. Replace a stale binding only if the DLL also
                # identifies this exact type at the newly verified slot.
                destroy = rows[0][1]
                addr = pointers[p][0]
                label = mapping[addr][0]
                path = table.split('@@', 1)[0].split('@')[1:]
                path[0] = path[0][1:]  # VClass or UStruct
                qualified = '::'.join(reversed(path))
                identified = (names is not None and destroy.startswith('?_Destroy@')
                              and (label in (f'std::_Ref_count_obj_alloc<{path[0]}>::_Destroy',
                                             f'std::_Ref_count_obj_alloc<{qualified}>::_Destroy')
                                   or (f'_Ref_count_obj_alloc<class {qualified},' in label
                                       and '::_Destroy(' in label)))
                if known.get(table,p) != p and not identified:
                    continue
                found[table] = p
                if names is not None and (identified or known.get(destroy,addr) == addr):
                    methods[destroy].add(addr)
    # Resolve after the scan so an inferred slot cannot establish the
    # reference used in its own proof.
    for destroy, addr in unique(methods).items():
        names.setdefault(addr, set()).add(destroy)
        known[destroy] = addr
        if layout is not None:
            layout.discard(destroy)
    return found


def notification_pools(image, tls, mapping, paths, names, known, literals, check_body, layout):
    """Resolve file-local notification pools without merging identical COFF names.

    Require the factory and unregister routine in the same object to agree.
    Recover cleanup from its references to this pool, then the initializer
    from its call to atexit. Keep each comparison tied to the original object.
    """
    from collections import ChainMap
    import cmp
    import winreplay
    import winsymbols

    pool = '?ms_InstancePool@Notification@Reporting@GameCore@@3VPoolType@123@A'
    cleanup = '??__Fms_InstancePool@Notification@Reporting@GameCore@@YAXXZ'
    init = '??__Ems_InstancePool@Notification@Reporting@GameCore@@YAXXZ'
    # A proposed address based on object order can be one notification
    # off. Verify the factory's own allocation callback and all other
    # targets without using any of those estimates to establish the pool.
    reliable = {n:a for n,a in known.items() if n not in layout}
    bounds = dict(zip(mapping, list(mapping)[1:]+[len(image)]))
    by_symbol = defaultdict(set)
    by_size = defaultdict(set)
    for a, (_, _, _, length) in mapping.items():
        if mapping[a][2]:
            continue
        by_size[length].add(a)
        for n in names.get(a, ()):
            if n.startswith(('?Create@','?Unregister@','?UnregisterDefault@')) and '@Notification@Reporting@' in n:
                by_symbol[n].add(a)
    proposals = defaultdict(list)
    for path in paths:
        if not path.name.startswith('Notification_'):
            continue
        records = {}
        sites = defaultdict(set)
        for n, c, rs, _ in cmp.objfuncs(path)[1]:
            if n == cleanup or n == init:
                records[n] = c, rs
                continue
            refs = [r for r in rs if r[2] == pool]
            if not refs or n not in by_symbol:
                continue
            for a in by_symbol[n]:
                if reliable.get(n,a) != a or not mapping[a][-1] <= len(c) <= bounds[a]-a:
                    continue
                p = winsymbols.decode(image,a,c,refs[0],tls).address
                if p % 8 or not 0 < p < len(image):
                    continue
                # The default factory also references its source path.
                # Verify it in the same object as the pool and the teardown.
                if check_body(image, a, mapping[a][-1], bounds[a], n, c, rs,
                              literals[path.name], ChainMap({pool:p}, reliable), tls)[0] == 'match':
                    sites[p].add((a,n,len(c),len(rs)))
        # An unregister routine only clears the pool. Several estimates
        # can fit its instructions, but only one can share the factory's
        # pool. Require exactly one complete pair in the defining object.
        pairs = []
        for p, matches in sites.items():
            roles = {n.split('@',1)[0] for _,n,_,_ in matches}
            if len(matches) == 2 and '?Create' in roles and roles & {'?Unregister','?UnregisterDefault'}:
                pairs.append(p)
        if len(pairs) == 1 and cleanup in records and init in records:
            p, = pairs
            proposals[p].append((path.name, sites[p], records))
    results = {}
    for p, options in proposals.items():
        if len(options) != 1:
            continue
        obj, matches, records = options[0]
        targets = ChainMap({pool:p}, reliable)
        for n in (cleanup, init):
            c, rs = records[n]
            valid = [a for a in by_size[len(c)]
                     if winreplay.bind(c,rs,a,tls,targets) == image[a:a+len(c)]]
            if len(valid) != 1:
                break
            targets[n] = valid[0]
            matches.add((valid[0],n,len(c),len(rs)))
        if any(n == init for _,n,_,_ in matches):
            # Only the methods have external linkage. The pool, initializer
            # and cleanup symbols are spelled identically across objects.
            for a,n,length,fields in matches:
                if a in results:
                    raise ValueError(f'ambiguous notification pool at {a:#x}')
                results[a] = obj,n,length,fields
                if n not in (cleanup,init):
                    known[n] = a
                    layout.discard(n)
    return results


def callback_owners(image, tls, mapping, funcs, names, known, literals=None):
    """Check table installations outside the callback's own methods.

    Never take a table from a copy/move helper or a partial function. Every
    other reference in the installing function must agree with a known target.
    """
    import winreplay
    import winsymbols

    refs = defaultdict(set)
    owners = defaultdict(set)
    for a,end in zip(mapping,list(mapping)[1:]+[len(image)]):
        for n in names.get(a,()):
            if known.get(n)!=a or '?$_Func_impl@' in n or len(funcs.get(n,()))!=1:
                continue
            (code,rs),obj = next(iter(funcs[n].items()))
            if len(code)-4*len(rs)<16 or not mapping[a][-1] <= len(code) <= end-a:
                continue
            tables = [r for r in rs if r[2].startswith(winnames.FUNC)]
            if not tables:
                continue
            targets = {r[2]:known[r[2]] for r in rs if r[2] in known}
            pool = literals[obj] if literals else {}
            for r in rs:
                data = winsymbols.literal(r[2],pool)
                if not r[2].startswith(winnames.FUNC) and data is None:
                    continue
                op = winsymbols.decode(image,a,code,r,tls)
                if data is not None and winsymbols.literal_status(
                        image,op.address,op.name,data)!='literal':
                    break
                if op.addend or targets.setdefault(op.name,op.address)!=op.address:
                    break
            else:
                if winreplay.bind(code,rs,a,tls,targets)!=image[a:a+len(code)]:
                    continue
                for r in tables:
                    refs[r[2]].add(targets[r[2]])
                    owners[targets[r[2]]].add(r[2])
    return {t:p for t,p in unique(refs).items() if len(owners[p])==1}


def reference_sequences(fields, mapping):
    starts = list(mapping)
    references = defaultdict(list)
    for site, (_, _, op, target) in sorted(fields.items()):
        if site < starts[0]:
            continue
        a = starts[bisect_right(starts, site) - 1]
        if site < a + mapping[a][-1] and not a <= target < a + mapping[a][-1]:
            references[a].append((op, target))
    return references


def other_references(image, fields, mapping, funcs, literals, names, known, layout, local):
    """Use an identified caller to predict references in a different function.

    The caller can have different code between calls. Require the full
    sequence of calls, jumps and data accesses to agree, including at
    least three independent addresses. Never use the caller's own vote
    to check it, or feed these predictions back into address discovery.
    """
    import winsymbols

    votes = defaultdict(lambda: defaultdict(set))
    for a, sequence in reference_sequences(fields, mapping).items():
        if len(sequence) < 4:
            continue
        for n in names.get(a, ()):
            if known.get(n) != a or n in layout or len(funcs.get(n, ())) != 1:
                continue
            (code, refs), obj = next(iter(funcs[n].items()))
            if len(refs) != len(sequence):
                continue
            fixed = set()
            proposed = {}
            for (off, kind, target, _, same), (op, dest) in zip(sorted(refs), sequence):
                if same or not 4 <= kind <= 9 or not off:
                    break
                expected = {0xe8:'call', 0xe9:'jmp'}.get(code[off-1], 'rip') if kind == 4 else 'rip'
                if expected != op:
                    break
                base = dest - struct.unpack_from('<i', code, off)[0]
                data = winsymbols.literal(target, literals[obj])
                if data is not None:
                    if winsymbols.literal_status(image, base, target, data) != 'literal':
                        break
                elif target in known:
                    if known[target] != base:
                        break
                    if target not in layout:
                        fixed.add(base)
                elif (target.startswith('$') or not 0 <= base < len(image)
                      or proposed.setdefault(target, base) != base):
                    break
            else:
                if len(fixed) >= 3:
                    for target, base in proposed.items():
                        votes[target][base].add(a)

    unique_targets = {t:(b, sites) for t, choices in votes.items() if len(choices) == 1
                      for b, sites in choices.items()}
    for a, candidates in names.items():
        for n in candidates:
            for _, refs in funcs.get(n, ()):
                for _, _, target, _, _ in refs:
                    if target in unique_targets:
                        base, sites = unique_targets[target]
                        if len(sites) > 1 or a not in sites:
                            local.setdefault((a, n), {}).setdefault(target, base)


def named_references(fields, mapping, funcs, names, known, layout):
    """Identify a named callee by its own sequence of calls and data accesses.

    A body can differ in the instructions between references. Only use it
    to locate the callee, never as a match for the callee itself. Require
    a unique sequence in the entire DLL and an independent name at that
    address. Ignore caller displacements and layout predictions.
    """
    references = reference_sequences(fields, mapping)
    locations = defaultdict(set)
    for a, refs in references.items():
        if len(refs) >= 3:
            locations[tuple(refs)].add(a)
    places = unique(locations)
    candidates = defaultdict(set)
    for n, bodies in funcs.items():
        if len(bodies) != 1 or (n in known and n not in layout):
            continue
        code, refs = next(iter(bodies))
        if len(refs) < 3:
            continue
        sequence = []
        bases = set()
        for off, kind, target, _, same in sorted(refs):
            if same or not 4 <= kind <= 9 or target not in known or target in layout:
                break
            op = {0xe8:'call', 0xe9:'jmp'}.get(code[off-1], 'rip') if off and kind == 4 else 'rip'
            bases.add(known[target])
            sequence.append((op, known[target] + struct.unpack_from('<i', code, off)[0]))
        else:
            if len(bases) < 3:
                continue
            a = places.get(tuple(sequence))
            if a is not None and n in names.get(a, ()) and not mapping[a][2]:
                candidates[a].add(n)
    return {n:a for a,n in unique(candidates).items()}


def call_sequences(fields, mapping, funcs, known, layout, *, allow_unknown=False):
    """Predict callees from their own outgoing calls, ignoring inbound edges.

    Compare every external direct call and tail jump in order. Require a
    unique sequence both in the DLL and in the objects. These predictions
    need separate name or callback evidence before use as addresses.

    In the later pass, retain the position and repetition pattern of calls
    without names. They never count toward the three independent destinations
    and never establish a binding for the unknown functions themselves.
    """
    from bisect import bisect_right

    starts = list(mapping)
    sites = defaultdict(list)
    for site, (_, _, op, target) in sorted(fields.items()):
        if op == 'rip' or site < starts[0]:
            continue
        a = starts[bisect_right(starts,site)-1]
        if site < a + mapping[a][-1] and target != a and target in mapping:
            sites[a].append((op,target))
    fixed = {v for n, v in known.items() if n not in layout and v in mapping}

    def pattern(calls):
        if not allow_unknown:
            return tuple(calls)
        unknown = {}
        return tuple((op, v if v in fixed else unknown.setdefault(v, -1-len(unknown)))
                     for op, v in calls)

    by_calls = defaultdict(set)
    for a,calls in sites.items():
        by_calls[pattern(calls)].add(a)
    places = unique(by_calls)
    possible = defaultdict(set)
    for n,bodies in funcs.items():
        if len(bodies)!=1:
            continue
        code,rs = next(iter(bodies))
        if len(rs)<3:
            continue
        calls = []
        for off,kind,t,_,same in sorted(rs):
            if (kind!=4 or not off or code[off-1] not in (0xe8,0xe9)
                    or t==n or same):
                continue
            if code[off:off+4] != bytes(4):
                break
            if t in layout or known.get(t) not in mapping:
                if not allow_unknown:
                    break
                dest = t
            else:
                dest = known[t]
            calls.append(('call' if code[off-1]==0xe8 else 'jmp', dest))
        else:
            if len({v for _, v in calls if v in fixed}) < 3:
                continue
            a = places.get(pattern(calls))
            if a is not None:
                possible[a].add(n)
    result = {}
    for a,n in unique(possible).items():
        code,_ = next(iter(funcs[n]))
        size = mapping[a][-1]
        if 10*abs(len(code)-size)<=size and (n not in known or n in layout):
            result[n] = a
    return result


def callback_sequences(fields, mapping, funcs, names, known, layout, addresses):
    """Locate installations between known calls, without using any table method.

    Only consider independently named owners. Keep every external call and
    jump, including repetitions, plus the exact position of each installation
    among them. Reject inconsistent bindings in either direction.
    """
    from bisect import bisect_left
    sites = sorted(fields)
    refs = defaultdict(set)
    owners = defaultdict(set)
    for a,(_,_,area,size) in mapping.items():
        if area:
            continue
        observed = []
        pointers = []
        for k in sites[bisect_left(sites,a):bisect_left(sites,a+size)]:
            _,_,op,dest = fields[k]
            if op == 'rip':
                if dest in addresses:
                    observed.append(('table',None))
                    pointers.append(dest)
            elif dest in mapping and dest != a:
                observed.append((op,dest))
        if not pointers or len({t for _,t in observed if t is not None}) < 3:
            continue
        for n in names.get(a,()):
            if (known.get(n)!=a or n in layout or '?$_Func_impl@' in n
                    or len(funcs.get(n,()))!=1):
                continue
            c,rs = next(iter(funcs[n]))
            if 10*abs(len(c)-size)>size:
                continue
            expected = []
            tables = []
            for off,kind,t,_,same in sorted(rs):
                if t.startswith(winnames.FUNC):
                    if kind!=4 or same or c[off:off+4]!=bytes(4):
                        break
                    tables.append(t)
                    expected.append(('table',None))
                elif (kind==4 and off and c[off-1] in (0xe8,0xe9)
                      and t!=n and not same):
                    if c[off:off+4]!=bytes(4) or t in layout or known.get(t) not in mapping:
                        break
                    expected.append(('call' if c[off-1]==0xe8 else 'jmp',known[t]))
            else:
                if expected != observed or any(known.get(t,p)!=p for t,p in zip(tables,pointers)):
                    continue
                for t,p in zip(tables,pointers):
                    refs[t].add(p)
                    owners[p].add(t)
    return {t:p for t,p in unique(refs).items() if len(owners[p])==1}


def callback_groups(fields, mapping, funcs, names, known, layout, addresses, callees=None):
    """Locate groups of subscriptions by their owner's complete sequence of calls.

    Match the order of every direct call, tail jump and table installation.
    Unknown callees must recur consistently but supply no address evidence.
    Require a unique owner in both directions before using these predictions
    locally in the callback methods. Never bind the installer or its callees.
    """
    from bisect import bisect_right
    starts = list(mapping)
    observed = defaultdict(list)
    for k,(_,_,op,dest) in sorted(fields.items()):
        if k < starts[0] or (op=='rip' and dest not in addresses):
            continue
        a = starts[bisect_right(starts,k)-1]
        if k >= a + mapping[a][-1]:
            continue
        if op=='rip' or (dest in mapping and dest!=a):
            observed[a].append((op,dest))
    groups = defaultdict(list)
    for a,events in observed.items():
        ops = tuple(op for op,_ in events)
        if ops.count('rip')>=2:
            groups[ops].append(a)
    candidates = defaultdict(set)
    owners = defaultdict(set)
    pairs = {}
    for n,bodies in funcs.items():
        if len(bodies)!=1 or '?$_Func_impl@' in n:
            continue
        code,rs = next(iter(bodies))
        if len(rs)<7 or not any(r[2].startswith(winnames.FUNC) for r in rs):
            continue
        expected = []
        for off,kind,t,_,same in sorted(rs):
            if t.startswith(winnames.FUNC):
                op = 'rip'
            elif kind==4 and off and code[off-1] in (0xe8,0xe9) and not same and t!=n:
                op = 'call' if code[off-1]==0xe8 else 'jmp'
            else:
                continue
            if kind!=4 or same or code[off:off+4]!=bytes(4):
                break
            expected.append((op,t))
        else:
            if len({known[t] for op,t in expected if op!='rip' and t in known and t not in layout})<5:
                continue
            for a in groups.get(tuple(op for op,_ in expected),()):
                size = mapping[a][-1]
                if 10*abs(len(code)-size)>size:
                    continue
                bindings = {}
                tables = {}
                for (op,t),(_,p) in zip(expected,observed[a]):
                    if op!='rip' and t not in layout and known.get(t,p)!=p:
                        break
                    if bindings.setdefault(t,p)!=p:
                        break
                    if op=='rip' and tables.setdefault(p,t)!=t:
                        break
                else:
                    if len(tables)<2:
                        continue
                    candidates[n].add(a)
                    owners[a].add(n)
                    pairs[n,a] = tables,bindings
    calls = defaultdict(set)
    refs = defaultdict(set)
    back = defaultdict(set)
    for n,a in unique(candidates).items():
        if len(owners[a])!=1 or mapping[a][2] or n not in names.get(a,()):
            continue
        if n not in layout and known.get(n,a)!=a:
            continue
        tables,bindings = pairs[n,a]
        for t,b in bindings.items():
            if b in mapping and not mapping[b][2] and not t.startswith(winnames.FUNC):
                calls[t].add(b)
        for p,t in tables.items():
            refs[t].add(p)
            back[p].add(t)
    if callees is not None:
        callees.update(unique(calls))
    return {t:p for t,p in unique(refs).items() if len(back[p])==1 and known.get(t,p)==p}


def callback_constructors(image, tls, mapping, funcs, names, known, callees, addresses):
    """Follow a unique subscription sequence through a separate constructor.

    Only a single table reference may be unresolved. The constructor
    nominates the table for its methods, never for the constructor itself.
    """
    import winsymbols
    import winreplay

    refs = defaultdict(set)
    owners = defaultdict(set)
    for n,a in callees.items():
        if (not n.startswith(('??$?0V<lambda_', '??$_Reset@V<lambda_', '??$Slot@'))
                or known.get(n,a)!=a or len(funcs.get(n,()))!=1):
            continue
        code,rs = next(iter(funcs[n]))
        if len(code)!=mapping[a][-1] or len(code)<20 or len(rs)!=1:
            continue
        off,kind,t,_,same = rs[0]
        if not t.startswith(winnames.FUNC) or same or kind!=4 or code[off:off+4]!=bytes(4):
            continue
        p = winsymbols.decode(image,a,code,rs[0],tls).address
        if p not in addresses or known.get(t,p)!=p:
            continue
        if winreplay.bind(code,rs,a,tls,{t:p})!=image[a:a+len(code)]:
            continue
        refs[t].add(p)
        owners[p].add(t)
        names[a].add(n)
    return {t:p for t,p in unique(refs).items() if len(owners[p])==1}


def handler_candidates(mapping, names):
    """Keep unambiguous class and method names from the independent inventory."""
    options = defaultdict(set)
    for a,(label,_,_,_) in mapping.items():
        for n in names.get(a,()):
            if not n.startswith('?') or n.startswith('??'):
                continue
            parts = n[1:].split('@@',1)[0].split('@')
            if len(parts)>=2 and '::'.join(reversed(parts))+'(' in label:
                options[n].add(a)
    return unique(options)


def callback_handler(code, rs, known, layout, handlers, sequences):
    """Predict a terminal jump without reading its displacement in the DLL."""
    if len(rs)!=1 or not code.endswith(b'\xe9'+bytes(4)):
        return None
    target = rs[0][2]
    if rs[0]!=(len(code)-4,4,target,0,False) or target in known and target not in layout:
        return None
    choices = {d[target] for d in (handlers,sequences) if target in d}
    if len(choices)==1:
        return target,choices.pop()


def callback_tables(image, base, tls, sections, mapping, funcs, tables, names, known,
                    layout, sequences, literals, fields=None):
    """Identify std::function tables by behavior, independently of lambda IDs.

    Start from the actual six-slot tables in the image. Use the linked call
    operator, including its call destinations, to index possible owners.
    Both copy and move must write the same table back. Never substitute a
    generated type descriptor when checking _Target_type itself.
    """
    from collections import ChainMap
    import winreplay
    import winstartup

    ranges = {n:(a,size) for n,a,size,*_ in sections}
    fixups = set(winstartup.base_relocations(image,*ranges[b'.reloc']))
    bounds = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    by_size = defaultdict(list)
    by_address = {}
    for p, _, _, _, slots in winnames.lambda_tables(image,ranges,base,fixups):
        if all(a in mapping for a in slots):
            by_size[mapping[slots[2]][-1]].append((p,slots))
            by_address[p] = slots
    # If an installer identifies a different table, it cannot be a
    # competing owner here. Filter before checking uniqueness both ways.
    installed = callback_owners(image,tls,mapping,funcs,names,known,literals)
    traced = callback_sequences(fields or {},mapping,funcs,names,known,layout,by_address)
    callees = {}
    groups = callback_groups(fields or {},mapping,funcs,names,known,layout,by_address,callees)
    constructors = callback_constructors(image,tls,mapping,funcs,names,known,callees,by_address)
    direct = {p:t for t,p in groups.items()}
    for t,p in constructors.items():
        if direct.get(p,t)==t:
            groups.setdefault(t,p)
    by_length = defaultdict(list)
    for a,row in mapping.items():
        by_length[row[-1]].append(a)
    # Direct installation evidence takes precedence. A prediction from the
    # sequence alone may only resolve references inside the copy/move pair.
    reverse = {p:t for t,p in installed.items()}
    reserved = {p:t for t,p in traced.items()}
    local_tables = {}
    handlers = handler_candidates(mapping,names)
    verified = {}
    candidates = defaultdict(set)
    owners = defaultdict(set)
    for table, rows in tables.items():
        if not table.startswith(winnames.FUNC) or len(rows) != 6:
            continue
        if not all(off==8*i and n.startswith('?'+winnames.METHODS[i]+'@')
                   for i,(off,n) in enumerate(rows)):
            continue
        # A known table supplies candidate names for each of its methods.
        # Each still has to pass the independent comparison in check_body.
        if known.get(table) in by_address:
            for (_,n),a in zip(rows,by_address[known[table]]):
                names[a].add(n)
        if any(len(funcs.get(n,())) != 1 for _,n in rows):
            continue
        bodies = [next(iter(funcs[n])) for _,n in rows]
        if not any(r[2]==table for r in bodies[1][1]):
            continue
        clone = None
        if not any(r[2]==table for r in bodies[0][1]):
            # Larger captures put their table write in a separate _Clone.
            c,rs = bodies[0]
            if (len(rs)!=1 or rs[0][:2]!=(len(c)-4,4) or not c.endswith(b'\xe9'+bytes(4))
                    or not rs[0][2].startswith('??$_Clone@') or len(funcs.get(rs[0][2],()))!=1):
                continue
            clone = rs[0][2]
        # An installer outside this table can independently identify its
        # copy and move methods even when the gameplay handler differs.
        # Restrict these bindings to the methods themselves. The installer
        # must never use its own reference to verify its code.
        p = installed.get(table)
        if p is None and reverse.get(traced.get(table),table)==table:
            p = traced.get(table)
        if p is None and table not in traced and table in groups:
            # An installer can have unknown calls. In that case require the
            # invocation code to agree as well as the other four methods.
            group = groups[table]
            if reverse.get(group,table)==reserved.get(group,table)==table:
                import cmp
                a = by_address[group][2]
                c,rs = bodies[2]
                if (mapping[a][-1] <= len(c) <= bounds[a]-a and
                        cmp.mask(c,rs)==cmp.mask(image[a:a+len(c)],rs)):
                    p = group
        if p in by_address and known.get(table,p)==p:
            slots = by_address[p]
            targets = ChainMap({table:p},known)
            if clone:
                c,rs = next(iter(funcs[clone]))
                if len(rs)!=1 or rs[0][2]!=table:
                    continue
                # Search for the linked clone without inspecting the jump in
                # _Copy. Only the independently predicted table may bind it.
                fits = [a for a in by_length[len(c)]
                        if winreplay.bind(c,rs,a,tls,targets)==image[a:a+len(c)]]
                if len(fits)!=1 or known.get(clone,fits[0])!=fits[0]:
                    continue
                targets[clone] = fits[0]
            for i in (0,1,4,5):
                a = slots[i]
                c,rs = bodies[i]
                if (not mapping[a][-1] <= len(c) <= bounds[a]-a
                        or winreplay.bind(c,rs,a,tls,targets) != image[a:a+len(c)]):
                    break
            else:
                for (_,n),a in zip(rows,slots):
                    names[a].add(n)
                # A captured object may restore its table during deletion too.
                # Keep the address local to the fully checked table methods.
                for i in (0,1,4):
                    local_tables[slots[i],rows[i][1]] = targets.maps[0]
                if clone:
                    names[targets[clone]].add(clone)
                    local_tables[targets[clone],clone] = {table:p}
        if clone:
            continue
        for p,slots in by_size[len(bodies[2][0])]:
            if known.get(table,p) != p or installed.get(table,p) != p:
                continue
            # An independently located installer fixes the table. The
            # handler's own name or unique outgoing calls predict its RVA.
            # Check that prediction together with all four other methods.
            handler = None
            if (installed.get(table)==p or constructors.get(table)==p
                    or traced.get(table)==p or groups.get(table)==p):
                handler = callback_handler(*bodies[2],known,layout,handlers,sequences)
            targets = ChainMap({table:p},known)
            if handler:
                targets[handler[0]] = handler[1]
            for i in (2,0,1,5,4):
                a = slots[i]
                c,rs = bodies[i]
                if not mapping[a][-1] <= len(c) <= bounds[a]-a:
                    break
                if winreplay.bind(c,rs,a,tls,targets) != image[a:a+len(c)]:
                    break
            else:
                if handler:
                    verified[table] = handler
                candidates[table].add((p,slots))
                owners[p].add(table)
    # Some events share the same signature and callback implementation.
    # Only break a tie with an independent installation and a unique reverse
    # association. The five complete linked methods are still mandatory.
    result = {}
    for table,(p,slots) in unique(candidates).items():
        if len(owners[p])!=1 and installed.get(table)!=p:
            continue
        result[table] = p
        if table in verified:
            target,a = verified[table]
            known[target] = a
            layout.discard(target)
            names[a].add(target)
        for (_,n),a in zip(tables[table],slots):
            names[a].add(n)
    return result, local_tables


def scoped_initializers(image, tls, mapping, funcs, literals, names, known):
    """Pair Lua registration and cleanup by the unique_ptr each one accesses.

    MSVC gives the atexit wrapper and the destructor the same decorated
    spelling in these COMDATs. Only the second one deletes the instance.
    """
    from collections import ChainMap
    import cmp
    import winreplay
    import winsymbols

    prefixes = ('?ms_pkInitializer@?$ScopedVirtualInstance@',
                '?ms_pkInitializer@?$StaticVirtualInstance@')
    bounds = dict(zip(mapping, list(mapping)[1:]+[len(image)]))
    sites = defaultdict(set)
    destructors = defaultdict(set)
    for a, (_, _, _, length) in mapping.items():
        for n in names.get(a, ()):
            if n.startswith(tuple('??__F'+prefix for prefix in prefixes)):
                destructors[n].add(a)
            if not n.startswith('?Register@') or '@Lua@' not in n or known.get(n,a) != a:
                continue
            for (c,rs),obj in funcs.get(n,{}).items():
                refs = [r for r in rs if r[2].startswith(prefixes)]
                if len(refs)<2 or len({r[2] for r in refs})!=1:
                    continue
                if not length <= len(c) <= bounds[a]-a:
                    continue
                if cmp.mask(c,rs)!=cmp.mask(image[a:a+len(c)],rs):
                    continue
                var = refs[0][2]
                p = winsymbols.decode(image,a,c,refs[0],tls).address
                if p%8 or not 0<p<len(image) or known.get(var,p)!=p:
                    continue
                # A path spelling difference is useful for identifying the
                # owner. The Register body still needs a byte-exact literal
                # in wincoverage.check_body to count as a match.
                targets = {var:p}
                for r in rs:
                    op = winsymbols.decode(image,a,c,r,tls)
                    literal = winsymbols.literal(op.name,literals[obj])
                    if literal is not None:
                        status = winsymbols.literal_status(image,op.address,op.name,literal)
                        if status not in ('literal','source path differs'):
                            break
                        targets[op.name] = op.address
                else:
                    if winreplay.bind(c,rs,a,tls,ChainMap(targets,known))==image[a:a+len(c)]:
                        sites[var].add(p)
    wrappers = defaultdict(set)
    for a,(label,source,_,size) in mapping.items():
        if source=='atexit' and size==12 and label.startswith('register cleanup for '):
            wrappers[label.removeprefix('register cleanup for ')].add(a)
    verified = {}
    for var,p in unique(sites).items():
        name = '??__F'+var+'@@YAXXZ'
        defs = funcs.get(name,{})
        if len(defs)!=2 or len(destructors[name])!=1:
            continue
        a, = destructors[name]
        body = [(c,rs,obj) for (c,rs),obj in defs.items() if any(r[2]==var for r in rs)]
        if len(body)!=1:
            continue
        c,rs,obj = body[0]
        if not mapping[a][-1] <= len(c) <= bounds[a]-a:
            continue
        if winreplay.bind(c,rs,a,tls,ChainMap({var:p},known))!=image[a:a+len(c)]:
            continue
        known[var] = p
        for (c,rs),owner in defs.items():
            if obj!=owner or len(c)!=12 or [r[2] for r in rs]!=[name,'atexit']:
                continue
            for b in wrappers[name]:
                if winreplay.bind(c,rs,b,tls,ChainMap({name:a},known))==image[b:b+len(c)]:
                    verified[b] = obj,name,len(c),len(rs)
    return verified


def relocated_pointers(image, base, sections):
    """Index read-only pointers marked for rebasing by the PE loader."""
    import winstartup

    ranges = {n:(a,size) for n,a,size,*_ in sections}
    lo,size = ranges[b'.rdata']
    sites = defaultdict(set)
    for p in winstartup.base_relocations(image,*ranges[b'.reloc']):
        if lo <= p <= lo+size-8 and p%8==0:
            sites[struct.unpack_from('<Q',image,p)[0]-base].add(p)
    return sites


def compiled_slots(image, base, sections, mapping, tables, names, known, layout):
    """Offer the compiled method at each relocated slot of a known vtable.

    An identified table can cover methods missing from the historical map.
    These are candidates only. Never infer call destinations from the slot.
    """
    pointers = relocated_pointers(image, base, sections)
    for table, slots in tables.items():
        if table not in known or table in layout:
            continue
        p = known[table]
        for i, (off, method) in enumerate(slots):
            if off != 8*i or not 0 <= p+off <= len(image)-8:
                break
            a = struct.unpack_from('<Q', image, p+off)[0] - base
            if a not in mapping or p+off not in pointers.get(a, ()):
                break
            if not mapping[a][2] and known.get(method, a) == a:
                names[a].add(method)


def folded_destructors(image, tls, mapping, funcs, literals, names, known, layout, check_body):
    """Find shared FAutoVariable destructors by their complete linked code.

    The old map can name one specialization at a folded address while the
    new DLL uses another. Search every start, including excluded areas.
    Offer only a unique address in the same family, with all references
    already known independently of layout. Do not assign a type to the RVA.
    """
    bounds = dict(zip(mapping, list(mapping)[1:] + [len(image)]))
    candidates = defaultdict(list)
    for n, bodies in funcs.items():
        if not n.startswith('??_G?$FAutoVariable@') or n in known or len(bodies) != 1:
            continue
        (code, refs), obj = next(iter(bodies.items()))
        if not refs or len(code) - 4*len(refs) < 12 or any(
                off < 3 or target in layout for off, _, target, _, _ in refs):
            continue
        candidates[code[:3], len(code)].append((n, code, refs, obj))

    lengths = defaultdict(list)
    for prefix, length in sorted(candidates):
        lengths[prefix].append(length)
    places = defaultdict(list)
    for a, (_, _, _, size) in mapping.items():
        prefix = image[a:a+3]
        sizes = lengths.get(prefix, ())
        for length in sizes[bisect_left(sizes, size):bisect_right(sizes, bounds[a]-a)]:
            places[prefix, length].append(a)

    for key, bodies in candidates.items():
        if not places[key]:
            continue
        for n, code, refs, obj in bodies:
            fits = []
            for a in places[key]:
                if check_body(image, a, mapping[a][-1], bounds[a], n, code, refs,
                              literals[obj], known, tls)[0] == 'match':
                    fits.append(a)
                    if len(fits) > 1:
                        break
            if len(fits) == 1:
                a, = fits
                label, _, area, _ = mapping[a]
                if not area and 'FAutoVariable<' in label and 'deleting d' in label:
                    names[a].add(n)


def archive_methods(image, tls, mapping, funcs, names, known, layout, tables, base, sections):
    """Check both methods of a named archive with their common ID and guard.

    The constructor identifies the class and the two slots. The C++ object
    must supply the matching specialization. Names here are only candidates
    until both linked bodies agree on both data locations and all calls.
    """
    from collections import ChainMap
    import re
    import winreplay
    import winsymbols

    pointers = relocated_pointers(image,base,sections)
    found = defaultdict(set)
    for a,(label,how,area,_) in mapping.items():
        if area or how not in ('archive constructor','manual review'):
            continue
        m = re.fullmatch(r'FAutoArchiveClassContainerBase<([\w:]+)>::(getVariableName|setVariableName)',label)
        if not m:
            continue
        owner = '?$FAutoArchiveClassContainerBase@V'+'@'.join(reversed(m[1].split('::')))+'@@@@'
        slots = dict(tables.get('??_7'+owner+'6B@',()))
        pair = slots.get(8,''),slots.get(16,'')
        if not all(n.startswith('?'+method+'@'+owner) and len(funcs.get(n,()))==1
                   for n,method in zip(pair,('getVariableName','setVariableName'))):
            continue
        for off in pointers.get(a,()):
            p = off if m[2]=='getVariableName' else off-8
            sites = tuple(t-base for t in struct.unpack_from('<QQ',image,p))
            if all(t in mapping and p+8*i in pointers[t] for i,t in enumerate(sites)):
                found[pair].add(sites)
    for pair,sites in unique(found).items():
        if sites[0]==sites[1]:
            continue
        locations = {}
        for n,a in zip(pair,sites):
            c,rs = next(iter(funcs[n]))
            if len(c)!=mapping[a][-1] or (known.get(n,a)!=a and n not in layout):
                break
            uses = defaultdict(list)
            for r in rs:
                if r[2].startswith(('?sNameMapID@?1??getNames@','?$TSS0@?1??getNames@')):
                    uses[r[2]].append(winsymbols.decode(image,a,c,r,tls).address)
            if len(uses)!=2 or sorted(map(len,uses.values()))!=[2,4]:
                break
            values = unique({k:set(v) for k,v in uses.items()})
            if len(set(values.values()))!=2 or locations and locations!=values:
                break
            if max(values.values())-min(values.values())!=4:
                break
            locations = values
            if any(known.get(k,p)!=p for k,p in values.items()):
                break
            if winreplay.bind(c,rs,a,tls,ChainMap(values,known))!=image[a:a+len(c)]:
                break
        else:
            known.update(locations)
            for n,a in zip(pair,sites):
                names[a].add(n)
                known[n] = a
                layout.discard(n)


def component_storage(image, tls, sections, mapping, funcs, names, known, component_ids):
    """Predict the write-only component ID from its class's archive storage.

    XP2 can place a component's four-byte global in .bss immediately
    before its name map ID and guard. Require both archive methods
    to agree first. The component index lives in initialized data and must
    agree with a separate accessor, even if RegisterComponent is identical
    to another class's method once the addresses are removed.
    """
    from collections import ChainMap
    import winreplay
    import winsymbols

    data,end = next((a,a+size) for n,a,size,*_ in sections if n==b'.data')
    archives = defaultdict(dict)
    regs = defaultdict(set)
    accessors = defaultdict(set)
    for a,(_,_,area,size) in mapping.items():
        if area:
            continue
        for n in names.get(a,()):
            if len(funcs.get(n,()))!=1 or known.get(n,a)!=a:
                continue
            if n.startswith(('?getVariableName@?$FAutoArchiveClassContainerBase@V',
                             '?setVariableName@?$FAutoArchiveClassContainerBase@V')):
                c,rs = next(iter(funcs[n]))
                if len(c)!=size or winreplay.bind(c,rs,a,tls,known)!=image[a:a+size]:
                    continue
                ids = {r[2] for r in rs if r[2].startswith('?sNameMapID@?1??getNames@')}
                guards = {r[2] for r in rs if r[2].startswith('?$TSS0@?1??getNames@')}
                if len(ids)!=1 or len(guards)!=1:
                    continue
                key = n.split('ContainerBase@V',1)[1].split('@@@@',1)[0]
                p = known[next(iter(ids))]
                if known[next(iter(guards))]==p+4:
                    archives[key].setdefault(n.split('@',1)[0],set()).add(p)
            elif n.startswith('?RegisterComponent@'):
                regs[n.split('@',1)[1].split('@@',1)[0]].add((a,n))
            elif n.startswith(('?Get@','?Edit@')):
                accessors[n.split('@',1)[1].split('@@',1)[0]].add((a,n))

    result = {}
    for key,(a,n) in unique(regs).items():
        words = archives.get(key,{})
        if len(words)!=2 or len(set.union(*words.values()))!=1:
            continue
        dest = next(iter(words['?getVariableName']))-4
        if dest%4 or not data<=dest<=end-12 or image[dest:dest+12]!=bytes(12):
            continue
        ident = '?ms_uiComponentID@'+key+'@@1IA'
        index = '?ms_uiComponentIndex@'+key+'@@1IA'
        if ident in known:
            continue
        code,rs = next(iter(funcs[n]))
        if len(code)!=mapping[a][-1] or ident not in component_ids:
            continue
        if [r[2] for r in sorted(rs) if r[2].startswith('?ms_uiComponent')] != [index,ident]:
            continue
        if not any(r[2]=='?MakeHash@Utilities@GameCore@@YAIPEBD@Z' for r in rs):
            continue
        for b,method in accessors[key]:
            c,refs = next(iter(funcs[method]))
            loads = [r for r in refs if r[2]==index]
            if len(c)!=mapping[b][-1] or len(loads)!=1 or len(refs)!=2:
                continue
            pos = winsymbols.decode(image,b,c,loads[0],tls).address
            if pos%4 or not data<=pos<=end-4 or image[pos:pos+4]!=b'\xff'*4:
                continue
            bindings = {ident:dest,index:pos}
            targets = ChainMap(known,bindings)
            if known.get(index,pos)!=pos or winreplay.bind(c,refs,b,tls,targets)!=image[b:b+len(c)]:
                continue
            if winreplay.bind(code,rs,a,tls,targets)==image[a:a+len(code)]:
                result.update(bindings)
    return result


def definition_tables(image, base, tls, sections, mapping, funcs, tables, aliases, names, known):
    """Match one-slot definition tables, allowing identical folded destructors.

    A table may only be assigned if exactly one relocated pointer refers to
    a complete match of the deleting destructor, including all of its calls.
    """
    import winreplay

    sites = relocated_pointers(image, base, sections)
    starts = defaultdict(list)
    for a,end in zip(mapping,list(mapping)[1:]+[len(image)]):
        if a in sites:
            starts[bytes(image[a:a+3])].append((a,end))
    result = {}
    cache = {}
    for table,rows in tables.items():
        if not (table.startswith('??_7') and table.endswith('@Definition@GameCore@@6B@')
                and len(rows)==1 and rows[0][0]==0):
            continue
        slot = rows[0][1]
        n = aliases.get(slot,slot)
        if not n.startswith('??_G') or len(funcs.get(n,()))!=1:
            continue
        code,rs = next(iter(funcs[n]))
        if (code,rs) not in cache:
            fits = set()
            for a,end in starts[code[:3]]:
                if mapping[a][-1] <= len(code) <= end-a:
                    if winreplay.bind(code,rs,a,tls,known)==image[a:a+len(code)]:
                        fits.update((a,p) for p in sites[a])
            cache[code,rs] = fits
        fits = cache[code,rs]
        if len(fits)==1:
            (a,p), = fits
            if known.get(table,p)==p and known.get(n,a)==a and known.get(slot,a)==a:
                names[a].add(n)
                result[table] = p
    return result


def interface_tables(image, base, tls, sections, mapping, funcs, literals, tables,
                     aliases, names, known, layout, check_body):
    """Find tables for already compiled callers by checking every virtual slot.

    Search every rebased pointer in read-only data. A slot needs either an
    independently identified method or the complete compiled body including
    all its references. Tables may fold, so multiple C++ names can use one
    address. Reject multiple fitting addresses for a single C++ name.
    """
    from collections import ChainMap
    import cmp

    requested = set()
    for a,(_,_,area,size) in mapping.items():
        if area:
            continue
        for n in names.get(a,()):
            for c,rs in funcs.get(n,()):
                if len(c)!=size:
                    continue
                need = [r[2] for r in rs if r[2].startswith('??_7')
                        and r[2] not in known and r[2] in tables]
                if need and cmp.mask(c,rs)==cmp.mask(image[a:a+size],rs):
                    requested.update(need)
    sites = relocated_pointers(image,base,sections)
    ends = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    starts = defaultdict(list)
    for a in sites:
        if a in mapping:
            starts[image[a:a+3]].append(a)
    reliable = {n:a for n,a in known.items() if n not in layout}
    cache = {}

    helper_addresses = defaultdict(set)
    for a, (label, how, _, _) in mapping.items():
        if how in ('reviewed helper', 'manual review') and label.endswith(' deleting destructor'):
            helper_addresses[label].add(a)
    helpers = unique(helper_addresses)

    def pointers(slot, table):
        n = aliases.get(slot,slot)
        # An independently identified slot is sufficient even for a
        # destructor. Its own body is compared separately against the
        # resulting table, just like any other virtual method.
        if n in reliable:
            return sites.get(reliable[n],())
        # A deleting destructor can write its own table. In that case
        # try each relocated pointer to the method and link the body
        # back to the very same pointer. Check every other slot too.
        if table and n.startswith('??_G') and len(funcs.get(n, ())) == 1:
            (code, refs), obj = next(iter(funcs[n].items()))
            if any(r[2] == table for r in refs):
                qualified = '::'.join(reversed(table[4:].split('@@')[0].split('@')))
                reviewed = helpers.get(qualified + ' deleting destructor')
                possible = set()
                for a in starts[code[:3]]:
                    if (reviewed is not None and a != reviewed) or reliable.get(n, a) != a:
                        continue
                    if not mapping[a][-1] <= len(code) <= ends[a] - a:
                        continue
                    for p in sites[a]:
                        targets = ChainMap({table: p}, reliable)
                        if check_body(image, a, mapping[a][-1], ends[a], n, code, refs,
                                      literals[obj], targets, tls)[0] == 'match':
                            possible.add(p)
                return possible
        if len(funcs.get(n,()))!=1:
            return ()
        (c,rs),obj = next(iter(funcs[n].items()))
        if n not in cache:
            cache[n] = set()
            # Most code starts with three fixed bytes. A short tail jump
            # can have a displacement at offset one, so search all starts.
            anchored = len(c)>=3 and all(r[0]>=3 for r in rs)
            for a in starts[c[:3]] if anchored else sites.keys() & mapping.keys():
                if mapping[a][-1]<=len(c)<=ends[a]-a and check_body(
                        image,a,mapping[a][-1],ends[a],n,c,rs,literals[obj],reliable,tls)[0]=='match':
                    cache[n].update(sites[a])
        return cache[n]

    result = {}
    owners = defaultdict(set)
    for t in requested:
        if t.startswith((winnames.FUNC,'??_7?$_Ref_count_obj_alloc@')):
            continue
        fits = None
        for i,(off,n) in enumerate(tables[t]):
            if off!=i*8:
                break
            places = {p-off for p in pointers(n, t if not off else None)}
            fits = places if fits is None else fits & places
            if not fits:
                break
        else:
            if fits and len(fits)==1:
                result[t], = fits
                first = tables[t][0][1]
                method = aliases.get(first, first)
                if method.startswith('??_G') and len(funcs.get(method, ())) == 1:
                    _, refs = next(iter(funcs[method]))
                    if any(r[2] == t for r in refs):
                        target = struct.unpack_from('<Q', image, result[t])[0] - base
                        owners[method].add(target)
    for method, target in unique(owners).items():
        names.setdefault(target, set()).add(method)
        known[method] = target
        layout.discard(method)

    return result


def lua_tables(image, base, sections, tables, known):
    """Find single-method Lua interface tables using only relocated pointers."""
    sites = relocated_pointers(image, base, sections)
    result = {}
    for table,rows in tables.items():
        if len(rows)!=1 or '@Lua@' not in table or not table.startswith('??_7'):
            continue
        (off,n), = rows
        if off or not n.startswith(('?PushMethods@','?RegisterMembers@')) or n not in known:
            continue
        locations = sites.get(known[n], ())
        if len(locations)==1:
            p, = locations
            if known.get(table,p)==p:
                result[table] = p
    return result


def callable_bases(image, base, tls, mapping, funcs, tables, known):
    """Check the folded std::_Func_base tables through their deleting methods.

    The derived _Delete_this installs its own abstract base table before
    releasing the object. Several unrelated classes also have six pure virtual
    slots, so the six pointers alone would be ambiguous.
    """
    from collections import ChainMap
    import winsymbols
    import winreplay

    if '_purecall' not in known:
        return {}
    abstract = tuple((8*i,'_purecall') for i in range(6))
    pointers = struct.pack('<Q',base+known['_purecall'])*6
    locations = defaultdict(set)
    for n,a in known.items():
        if not n.startswith('?_Delete_this@?$_Func_impl@') or a not in mapping:
            continue
        if len(funcs.get(n,())) != 1:
            continue
        c,rs = next(iter(funcs[n]))
        refs = [r for r in rs if r[2].startswith('??_7?$_Func_base@')]
        if len(refs)!=1 or len(c)!=mapping[a][-1]:
            continue
        table = refs[0][2]
        if tables.get(table)!=abstract:
            continue
        p = winsymbols.decode(image,a,c,refs[0],tls).address
        if p%8 or not 0<p<len(image) or not image.startswith(pointers,p):
            continue
        targets = ChainMap({table:p},known)
        if winreplay.bind(c,rs,a,tls,targets)==image[a:a+len(c)]:
            locations[table].add(p)
    # Empty deleters for many distinct signatures are folded by link.exe.
    # Match the compiled method, including every relocation except for the
    # spelling of the six-entry pure virtual table. Require multiple named
    # signatures to agree on one table and one deleting method in the DLL.
    groups = defaultdict(set)
    for n,bodies in funcs.items():
        if not n.startswith('?_Delete_this@?$_Func_impl@') or len(bodies)!=1:
            continue
        c,rs = next(iter(bodies))
        refs = [r for r in rs if r[2].startswith('??_7?$_Func_base@')]
        if len(refs)!=1 or tables.get(refs[0][2])!=abstract:
            continue
        table = refs[0][2]
        key = c,tuple((off,k,None if t==table else t,v,s) for off,k,t,v,s in rs)
        groups[key].add((n,table))
    for group in groups.values():
        anchored = {(known[n],p,t) for n,t in group if n in known for p in locations.get(t,())}
        fits = {(a,p) for a,p,t in anchored}
        if len(fits)!=1 or len({t for _,_,t in anchored})<2:
            continue
        (a,p), = fits
        for n,t in group:
            if known.get(n,a)==a:
                c,rs = next(iter(funcs[n]))
                if winreplay.bind(c,rs,a,tls,ChainMap({t:p},known))==image[a:a+len(c)]:
                    locations[t].add(p)
    return {t:p for t,p in unique(locations).items() if known.get(t,p)==p}


def bss_symbols(data, private=None):
    """Read offsets in indivisible COFF .bss sections, excluding COMDATs."""
    if data[:4] == b'\0\0\xff\xff':
        count, start, total = struct.unpack_from('<III',data,44)
        first, width, number = 56,20,'<i'
    else:
        _, count, _, start, total, extra, _ = struct.unpack_from('<HHIIIHH',data)
        first, width, number = 20+extra,18,'<h'
    sections = set()
    for i in range(count):
        pos = first+i*40
        if data[pos:pos+8] != b'.bss\0\0\0\0':
            continue
        flags, = struct.unpack_from('<I',data,pos+36)
        if flags & 0x1080 == 0x80:
            sections.add(i+1)
    if not sections:
        return
    strings = start+total*width
    i = 0
    while i<total:
        pos = start+i*width
        section, = struct.unpack_from(number,data,pos+12)
        if section in sections and data[pos+width-2] in (2,3) and data[pos:pos+4] == bytes(4):
            index,offset = struct.unpack_from('<II',data,pos+4)
            name = data[strings+index:data.index(b'\0',strings+index)].decode('latin1')
            if name.startswith('?'):
                if private is not None and data[pos+width-2] == 3:
                    private.add(name)
                yield section,name,offset
        i += 1+data[pos+width-1]


def section_addresses(groups, known, data_range):
    """Require two distinct known offsets and reject any conflicting anchor."""
    lo,hi = data_range
    uses = defaultdict(set)
    for group,items in groups.items():
        for name,offset in items:
            uses[name].add((group,offset))
    result = {}
    for items in groups.values():
        unique_items = [(n,o) for n,o in items if len(uses[n])==1]
        anchors = [(known[n],o) for n,o in unique_items if n in known]
        if len({o for a,o in anchors})<2:
            continue
        bases = {a-o for a,o in anchors}
        if len(bases)!=1:
            continue
        base, = bases
        if not lo<=base or any(base+o>=hi for _,o in items):
            continue
        result.update((n,base+o) for n,o in unique_items if n not in known)
    return result


def globals_by_section(paths, known, sections, component_ids=None, private=None):
    groups = defaultdict(list)
    for path in paths:
        static = private.setdefault(path.name, set()) if private is not None else None
        for section,n,offset in bss_symbols(path.read_bytes(), static):
            groups[path,section].append((n,offset))
    if component_ids is not None:
        # The registration can be emitted by an entirely different object
        # than the one defining the component's private static storage.
        from collections import Counter
        counts = Counter(n for items in groups.values() for n,_ in items
                         if n.startswith('?ms_uiComponentID@') and n.endswith('@@1IA'))
        component_ids.update(n for n,count in counts.items() if count==1)
    data = next((a,a+size) for n,a,size,*_ in sections if n==b'.data')
    return section_addresses(groups,known,data)


def host_caches(image, fields, sections, paths, mapping, funcs, literals, known, layout, local, check_body):
    """Pair a private cache with the host export that initializes it.

    The wrapper must read the slot, resolve the exact export name, and store
    back to that same slot. Account for all DLL references, including any
    getter exported by GameCore under the same name. These bindings apply
    only to the checked methods of the defining object.
    """
    import winsymbols

    lookup = '?GetProcAddress@Platform@@YAP6AXXZPEBD@Z'
    if lookup not in known or lookup in layout:
        return
    lo, hi = next((a+raw, a+size) for n,a,size,_,raw in sections if n == b'.data')
    objects = {p.name:p for p in paths}
    private = {}
    candidates = {}
    lookups = {}
    for n, variants in funcs.items():
        if len(variants) != 1 or n not in known:
            continue
        (code, refs), obj = next(iter(variants.items()))
        if len(refs) not in (4, 5) or refs[2][2] != lookup:
            continue
        target = refs[0][2]
        label = literals[obj].get(refs[1][2], b'')
        if not label.endswith(b'\0') or not label.isascii() or not label[:-1].decode('ascii').isidentifier():
            continue
        if obj not in private:
            private[obj] = set()
            list(bss_symbols(objects[obj].read_bytes(), private[obj]))
        if target not in private[obj] or target in known:
            continue
        a = known[n]
        if a not in mapping or mapping[a][2] or mapping[a][3] != len(code):
            continue
        if any(kind != 4 or same or code[off:off+4] != bytes(4)
               for off,kind,_,_,same in refs):
            continue
        cache = (refs[0], *refs[3:])
        ops = [code[r[0]-3:r[0]] for r in cache]
        load, store = b'\x48\x8b\x05', b'\x48\x89\x05'
        if ops not in ([load, store], [load, store, load]) or any(r[2] != target for r in cache):
            continue
        slot = winsymbols.decode(image, a, code, refs[0], None).address
        if slot % 8 or not lo <= slot <= hi-8 or image[slot:slot+8] != bytes(8):
            continue
        bindings = {lookup:known[lookup], target:slot}
        if check_body(image,a,len(code),a+len(code),n,code,refs,literals[obj],bindings,None)[0] != 'match':
            continue
        offsets = {a+r[0] for r in cache}
        owners = [(a,n)]
        export = label[:-1].decode('ascii')
        if export in known:
            b = known[export]
            getter = load + bytes(4) + b'\xc3'
            read = ((3,4,target,refs[0][3],False),)
            if (export in layout or b not in mapping or mapping[b][2:] != ('', len(getter))
                    or funcs.get(export) != {(getter,read):obj}
                    or check_body(image,b,len(getter),b+len(getter),export,getter,read,
                                  literals[obj],bindings,None)[0] != 'match'):
                continue
            offsets.add(b+3)
            owners.append((b,export))
        if n in layout:
            # A position inferred from object order must be independently
            # identifiable by the unique use of this exact export name.
            start = image.find(label)
            if start < 0 or image.find(label, start + 1) >= 0:
                continue
            if winsymbols.decode(image, a, code, refs[1], None).address != start:
                continue
            lookups[slot] = start, a + refs[1][0]
        candidates[slot] = target, offsets, owners

    if candidates:
        labels = {address: set() for address, _ in lookups.values()}
        uses = defaultdict(set)
        for off, _, op, dest in fields.values():
            if op == 'rip' and dest in labels:
                labels[dest].add(off)
            if op == 'rip' and (dest & ~7) in candidates:
                uses[dest & ~7].add(off)
        for slot, (target, offsets, owners) in candidates.items():
            if slot in lookups:
                address, site = lookups[slot]
                if labels[address] != {site}:
                    continue
            if uses[slot] == offsets:
                for key in owners:
                    local.setdefault(key, {}).setdefault(target, slot)


def private_references(image, tls, sections, mapping, funcs, literals, names, known,
                       layout, private, local, check_body):
    """Check references to COFF static storage within its defining object.

    Local names can repeat across objects. Two independently located methods
    must agree on the storage address, with every other operand verified.
    Keep the result local to those methods, never in the global symbol map.
    """
    from collections import ChainMap
    import winsymbols

    lo, hi = next((a, a+size) for n, a, size, *_ in sections if n == b'.data')
    reliable = {n:a for n,a in known.items() if n not in layout}
    sites = defaultdict(lambda: defaultdict(set))
    for a, end in zip(mapping, list(mapping)[1:] + [len(image)]):
        if mapping[a][2]:
            continue
        for n in names.get(a, ()):
            if reliable.get(n) != a or len(funcs.get(n, ())) != 1:
                continue
            (code, refs), obj = next(iter(funcs[n].items()))
            if not mapping[a][-1] <= len(code) <= end-a:
                continue
            storage = private.get(obj, ())
            for ref in refs:
                target = ref[2]
                if target not in storage or target in known or ref[4]:
                    continue
                dest = winsymbols.decode(image, a, code, ref, tls).address
                if not lo <= dest < hi:
                    continue
                addresses = ChainMap({target: dest}, reliable)
                if check_body(image, a, mapping[a][-1], end, n, code, refs,
                              literals[obj], addresses, tls)[0] == 'match':
                    sites[obj, target][dest].add((a, n))
                break
    confirmed = defaultdict(dict)
    for (obj, target), choices in sites.items():
        if len(choices) != 1:
            continue
        (dest, methods), = choices.items()
        if len({a for a, n in methods}) >= 2:
            confirmed[obj][target] = dest
            for key in methods:
                local.setdefault(key, {}).setdefault(target, dest)
    return confirmed


def private_cleanups(image, tls, mapping, paths, literals, known, layout, confirmed, check_body):
    """Pair a private object's teardown with the initializer registering it.

    Identical names and unlinked instructions can occur in several objects.
    Read both definitions from the object that proved the storage address.
    Require unique linked bodies across the entire DLL, including exclusions.
    """
    from collections import ChainMap
    import cmp

    reliable = {n:a for n,a in known.items() if n not in layout}
    by_size = defaultdict(list)
    for a in mapping:
        by_size[mapping[a][-1]].append(a)

    def locate(n, code, refs, targets):
        fits = [a for a in by_size[len(code)]
                if check_body(image, a, len(code), a+len(code), n, code, refs,
                              literals[obj], targets, tls)[0] == 'match']
        if len(fits) == 1 and reliable.get(n, fits[0]) == fits[0]:
            return fits[0]

    pairs = defaultdict(set)
    for path in paths:
        obj = path.name
        if obj not in confirmed:
            continue
        targets = ChainMap(confirmed[obj], reliable)
        records = defaultdict(list)
        for n, code, refs, _ in cmp.objfuncs(path)[1]:
            if n.startswith(('??__E', '??__F')):
                records[n].append((code, refs))
        for cleanup, bodies in records.items():
            if not cleanup.startswith('??__F') or len(bodies) != 1:
                continue
            init = '??__E' + cleanup[5:]
            if len(records.get(init, ())) != 1:
                continue
            code, refs = bodies[0]
            wrapper, calls = records[init][0]
            if ([r[2] for r in calls] != [cleanup, 'atexit']
                    or not any(r[2] in confirmed[obj] and not r[4] for r in refs)):
                continue
            a = locate(cleanup, code, refs, targets)
            if a is None:
                continue
            b = locate(init, wrapper, calls, targets.new_child({cleanup:a}))
            if b is None or b == a:
                continue
            pairs[a].add((obj, cleanup, len(code), len(refs)))
            pairs[b].add((obj, init, len(wrapper), len(calls)))
    return unique(pairs)


def key_initializers(mapping, funcs, literals, names):
    """A unique key literal proposes the initializer, not its write address."""
    candidates = defaultdict(set)
    for name,defs in funcs.items():
        if not name.startswith('??__EKey_') or '@Configuration@GameCore@@' not in name:
            continue
        for (_,rs),obj in defs.items():
            for _,_,n,_,_ in rs:
                value = literals[obj].get(n)
                if value:
                    candidates[value].add(name)
    keys = unique(candidates)
    for a,(label,source,_,_) in mapping.items():
        if label=='initialize GameCore::Configuration::Player::Key_Players':
            names[a].add('??__EKey_Players@Player@Configuration@GameCore@@YAXXZ')
        if source=='key string' and label.startswith('initialize configuration key '):
            value = label.split()[-1].encode()+bytes(1)
            if value in keys:
                names[a].add(keys[value])


def static_guards(image, tls, sections, mapping, funcs, names, known, runtime):
    """Identify MSVC guard words from the thread-safe initialization protocol.

    The CRT takes a pointer to a private guard, writes -1 while initializing
    and publishes the new epoch through the same pointer. Only use this
    protocol after verifying both runtime implementations against the image.
    """
    import cmp
    import winsymbols

    crt = {n:a for a,(_,n,_,_) in runtime.items() if n in ('_Init_thread_header','_Init_thread_footer')}
    if len(crt)!=2 or any(known.get(n,a)!=a for n,a in crt.items()):
        return {}
    lo,hi = next((a,a+size) for n,a,size,*_ in sections if n==b'.data')
    proposals = defaultdict(set)
    owners = defaultdict(set)
    for a,(_,_,area,length) in mapping.items():
        if area:
            continue
        for n in names.get(a,()):
            if known.get(n,a)!=a or len(funcs.get(n,()))!=1:
                continue
            c,rs = next(iter(funcs[n]))
            guards = {r[2] for r in rs if r[2].startswith('?$TSS')}
            if not guards or len(c)!=length or cmp.mask(c,rs)!=cmp.mask(image[a:a+length],rs):
                continue
            ops = [winsymbols.decode(image,a,c,r,tls) for r in rs]
            if not any(op.name=='_Init_thread_epoch' and op.address==known.get(op.name) for op in ops):
                continue
            for guard in guards:
                refs = [op for op in ops if op.name==guard]
                if len(refs)!=4 or len({op.address for op in refs})!=1:
                    continue
                p = refs[0].address
                if p%4 or not lo<=p<=hi-4 or image[p:p+4]!=bytes(4):
                    continue
                # lea rcx,[guard]; call _Init_thread_header; cmp [guard],-1
                off = refs[1].offset
                if (c[off-3:off]!=b'\x48\x8d\x0d' or c[off+4]!=0xe8 or
                        c[off+9:off+11]!=b'\x83\x3d' or refs[2].offset!=off+11 or
                        c[off+15:off+16]!=b'\xff'):
                    continue
                if not any(op.offset==off+5 and op.name=='_Init_thread_header' and
                           op.address==crt[op.name] for op in ops):
                    continue
                off = refs[3].offset
                if c[off-3:off]!=b'\x48\x8d\x0d':
                    continue
                if not any(off+5<=op.offset<=off+40 and op.name=='_Init_thread_footer'
                           and op.address==crt[op.name] and c[op.offset-1]==0xe8 for op in ops):
                    continue
                proposals[guard].add(p)
                owners[p].add(guard)
    return {**crt, **{n:p for n,p in unique(proposals).items()
                      if len(owners[p])==1 and known.get(n,p)==p}}


def guarded_constants(image, tls, sections, mapping, fields, funcs, literals, known,
                      layout, guards, local, check_body):
    """Check a private constant stored immediately before its initialization guard.

    Predict its address from the independently checked guard. Require the
    same function to store the initializer result and compare the constant,
    and account for every reference to that word in the DLL.
    """
    from collections import ChainMap
    lo, hi = next((a+raw, a+size) for n,a,size,_,raw in sections if n == b'.data')
    proposals = defaultdict(set)
    for n, bodies in funcs.items():
        a = known.get(n)
        if a not in mapping or n in layout or mapping[a][2] or len(bodies) != 1:
            continue
        (code, refs), obj = next(iter(bodies.items()))
        if len(code) != mapping[a][-1]:
            continue
        states = {r[2] for r in refs if r[2].startswith('?$TSS') and r[2] in guards}
        if len(states) != 1:
            continue
        guard, = states
        slot = guards[guard] - 4
        if slot % 4 or not lo <= slot <= hi-8 or image[slot:slot+4] != bytes(4):
            continue
        scope = guard.partition('@')[2][:-2]
        variables = {r[2] for r in refs if r[2].partition('@')[2] in (scope+'IB', scope+'HB')}
        if len(variables) != 1:
            continue
        var, = variables
        uses = [r for r in refs if r[2] == var]
        if var in known or any(r[1] != 4 or r[4] for r in uses):
            continue
        if [code[r[0]-2:r[0]] for r in uses] != [b'\x3b\x05', b'\x89\x05']:
            continue
        if check_body(image,a,len(code),a+len(code),n,code,refs,literals[obj],
                      ChainMap({var:slot}, known),tls)[0] != 'match':
            continue
        proposals[slot].add((a,n,var,frozenset(a+r[0] for r in uses)))
    if proposals:
        references = defaultdict(set)
        for off, _, op, dest in fields.values():
            if op == 'rip' and (dest & ~3) in proposals:
                references[dest & ~3].add(off)
        for slot, (a,n,var,uses) in unique(proposals).items():
            if references[slot] == uses:
                local.setdefault((a,n), {}).setdefault(var,slot)


def cleanup_scope(name):
    """A local static's block number is assigned by the C++ compiler."""
    import re
    match = re.fullmatch(r'(\?\?__F\w+@)\?(?:[0-9]|[A-P]+@)(\?\?.+@YAXXZ)', name)
    if match:
        return match.groups()


def local_cleanups(image, tls, sections, mapping, funcs, literals, names, known, guards, check_body):
    """Cross-check the storage of a local static with its registered cleanup."""
    from collections import ChainMap
    import cmp
    import winsymbols

    lo,hi = next((a,a+size) for n,a,size,*_ in sections if n==b'.data')
    bounds = dict(zip(mapping,list(mapping)[1:]+[len(image)]))
    proposals = defaultdict(set)
    for a,(_,_,area,length) in mapping.items():
        if area:
            continue
        for n in names.get(a,()):
            if known.get(n,a)!=a or len(funcs.get(n,()))!=1:
                continue
            (c,rs),obj = next(iter(funcs[n].items()))
            if not any(r[2].startswith('?$TSS') and r[2] in guards for r in rs):
                continue
            if not any(r[2]=='atexit' for r in rs) or not length<=len(c)<=bounds[a]-a:
                continue
            if cmp.mask(c,rs)!=cmp.mask(image[a:a+len(c)],rs):
                continue
            for r in rs:
                cleanup = r[2]
                if not cleanup.startswith('??__F') or len(funcs.get(cleanup,()))!=1:
                    continue
                b = winsymbols.decode(image,a,c,r,tls).address
                if b==a or b not in mapping or known.get(cleanup,b)!=b:
                    continue
                candidates = names.get(b, ())
                if cleanup not in candidates:
                    # Reconstructed blocks need not have the original number.
                    # Require the exact variable and enclosing signature, plus
                    # the owner's verified guard in this particular block.
                    scope = cleanup_scope(cleanup)
                    if not scope or known.get(n) != a or mapping[b][2]:
                        continue
                    if not any(cleanup_scope(other) == scope for other in candidates):
                        continue
                (d,dr),other = next(iter(funcs[cleanup].items()))
                if not mapping[b][-1]<=len(d)<=bounds[b]-b:
                    continue
                refs = {t[2] for t in rs} & {t[2] for t in dr}
                shared = [s for s in refs if s.startswith('?') and '@?' in s and '@4' in s]
                if len(shared)!=1:
                    continue
                var, = shared
                if cleanup not in candidates:
                    # The variable and guard share the exact encoded block and
                    # owner. The cleanup has different MSVC type backreferences.
                    block = var.partition('@')[2]
                    if not any(t[2].startswith('?$TSS') and t[2] in guards
                               and t[2].endswith('@4HA') and block.startswith(t[2].partition('@')[2][:-2])
                               for t in rs):
                        continue
                addresses = {winsymbols.decode(image,a,c,x,tls).address for x in rs if x[2]==var}
                external = {winsymbols.decode(image,b,d,x,tls).address for x in dr if x[2]==var}
                if len(addresses)!=1 or addresses!=external:
                    continue
                p, = addresses
                if not lo<=p<hi or known.get(var,p)!=p:
                    continue
                targets = ChainMap({cleanup:b,var:p},known)
                if check_body(image,b,mapping[b][-1],bounds[b],cleanup,d,dr,literals[other],targets,tls)[0]!='match':
                    continue
                if check_body(image,a,length,bounds[a],n,c,rs,literals[obj],targets,tls)[0]!='match':
                    continue
                proposals[var].add(p)
                proposals[cleanup].add(b)
    result = unique(proposals)
    for symbol, addr in result.items():
        if symbol.startswith('??__F'):
            names[addr].add(symbol)
    return result


def history_registrations(image, base, tls, sections, mapping, funcs, tables, literals, names, known):
    """Bind each historic moment to its own startup entry via the dispatcher.

    The 2024 registry added dispatchers in the middle of the object. Identify
    each vtable by Initialize and the inherited Shutdown, then look for the
    complete linked registration and its unique startup jump in either order.
    """
    import winstartup
    import winreplay

    path = Path('obj6/Game_History_MomentHandlers.cpp.obj')
    initializers, _ = winstartup.object_pointers(path, {})
    sites = relocated_pointers(image, base, sections)
    shutdown = '?Shutdown@IHistoricMomentDispatcher@History@Game@GameCore@@UEAAXXZ'
    by_init = defaultdict(set)
    for end in sites.get(known.get(shutdown),()):
        init = struct.unpack_from('<Q',image,end-8)[0]-base
        dtor = struct.unpack_from('<Q',image,end-16)[0]-base
        if end-8 in sites.get(init,()) and end-16 in sites.get(dtor,()) and dtor in mapping and init in mapping:
            by_init[init].add(end-16)

    # The three-slot classes use inline lambdas instead of an OnSignal slot.
    # Their distinct definition keys are independent of the Register calls.
    keys = {}
    for a in by_init:
        values = set()
        for off in range(a,a+mapping[a][-1]-6):
            if image.startswith(b'\x48\x8d\x0d',off):
                p = off+7+struct.unpack_from('<i',image,off+3)[0]
                if 0 < p < len(image):
                    end = image.find(b'\0',p,p+128)
                    if end>p:
                        values.add(image[p:end+1])
        keys[a] = values

    by_length = defaultdict(list)
    for a,(_,_,_,length) in mapping.items():
        by_length[length].append(a)
    result = {}
    for init,(_,_,addend) in initializers.items():
        if not init.startswith('??__Eautoreg') or addend or len(funcs.get(init,()))!=1:
            continue
        jump,refs = next(iter(funcs[init]))
        if len(jump)!=5 or jump[0]!=0xe9 or len(refs)!=1:
            continue
        register = refs[0][2]
        if not register.startswith('??$Register@V') or len(funcs.get(register,()))!=1:
            continue
        code,rs = next(iter(funcs[register]))
        vptrs = [n for _,_,n,_,_ in rs if n.startswith('??_7') and n.endswith('@History@Game@GameCore@@6B@')]
        if len(vptrs)!=1:
            continue
        table, = vptrs
        slots = tables.get(table,())
        if len(slots) not in (3,4) or slots[2]!=(16,shutdown) or slots[1][0]!=8:
            continue
        method = slots[1][1]
        if len(slots)==3:
            if len(funcs.get(method,()))!=1:
                continue
            ((_,fields),obj), = funcs[method].items()
            needed = {literals[obj][n] for _,_,n,_,_ in fields if n.startswith('??_C') and n in literals[obj]}
            hits = [a for a,values in keys.items() if needed and needed <= values]
            if len(hits)!=1:
                continue
            a, = hits
        else:
            a = known.get(method)
        if len(by_init.get(a,()))!=1:
            continue
        p, = by_init[a]
        if known.get(table,p)!=p or known.get(method,a)!=a:
            continue
        targets = {n:known[n] for _,_,n,_,_ in rs if n in known}
        targets[table] = p
        matches = [b for b in by_length[len(code)]
                   if winreplay.bind(code,rs,b,tls,targets)==image[b:b+len(code)]]
        if len(matches)!=1:
            continue
        b, = matches
        starts = [s for s in by_length[5] if len(sites.get(s,()))==1 and
                  winreplay.bind(jump,refs,s,tls,{register:b})==image[s:s+5]]
        if len(starts)!=1:
            continue
        s, = starts
        result.update({table:p,method:a,register:b,init:s})
        names[a].add(method)
        names[b].add(register)
        names[s].add(init)
    return result


def history_listeners(image, base, tls, sections, mapping, funcs, literals, tables, names,
                      known, history, check_body):
    """Follow a registered Initialize through Listen to the callback it installs.

    Require a complete setup function, a single direct subscription call, and
    all other references in the subscription to be independently resolved.
    Validate the table by its four management methods and dispatcher shape.
    The callback and its target still need their own address checks.
    """
    import cmp
    import winreplay
    import winstartup
    import winsymbols
    from collections import ChainMap

    ranges = {n:(a,size) for n,a,size,*_ in sections}
    fixups = set(winstartup.base_relocations(image,*ranges[b'.reloc']))
    slots = {p:s for p,_,_,_,s in winnames.lambda_tables(image,ranges,base,fixups)}
    proposed = defaultdict(set)
    owners = defaultdict(set)
    for n,a in history.items():
        if not n.startswith('?Initialize@') or len(funcs.get(n,()))!=1:
            continue
        ((code,rs),obj), = funcs[n].items()
        calls = [r for r in rs if r[2].startswith('??$Listen@') and r[1]==4 and
                 code[r[0]-1:r[0]]==b'\xe8']
        if len(calls)!=1 or len(code)!=mapping[a][-1]:
            continue
        op = winsymbols.decode(image,a,code,calls[0],tls)
        listen,b = op.name,op.address
        if b not in mapping or known.get(listen,b)!=b or len(funcs.get(listen,()))!=1:
            continue
        expected = ChainMap({listen:b},known)
        if check_body(image,a,len(code),a+len(code),n,code,rs,literals[obj],expected,tls)[0]!='match':
            continue
        body,refs = next(iter(funcs[listen]))
        stores = [r for r in refs if r[2].startswith(winnames.FUNC)]
        if len(stores)!=1 or len(body)!=mapping[b][-1]:
            continue
        op = winsymbols.decode(image,b,body,stores[0],tls)
        table,p = op.name,op.address
        if p not in slots or len(tables.get(table,()))!=6 or known.get(table,p)!=p:
            continue
        targets = ChainMap({table:p},known)
        if winreplay.bind(body,refs,b,tls,targets)!=image[b:b+len(body)]:
            continue
        for i in (0,1,4,5,2):
            addr = slots[p][i]
            off,member = tables[table][i]
            if off!=8*i or len(funcs.get(member,()))!=1 or addr not in mapping:
                break
            c,fields = next(iter(funcs[member]))
            if len(c)!=mapping[addr][-1]:
                break
            actual = image[addr:addr+len(c)]
            if i==2:
                if cmp.mask(c,fields)!=cmp.mask(actual,fields):
                    break
            elif winreplay.bind(c,fields,addr,tls,targets)!=actual:
                break
        else:
            proposed[table].add((p,listen,b))
            owners[p].add(table)
    found = {}
    for table,(p,listen,b) in unique(proposed).items():
        if len(owners[p])==1:
            found[table] = p
            found[listen] = b
            names[b].add(listen)
    return found


def xml_tables(image, base, tables, aliases, names):
    """Check each Windows XML table against all its compiled slots.

    The allocator lives immediately after the MemoryOStream table. Its
    unique instance points at a separate pair of Allocate and Free slots.
    The two XML readers are folded between Attribute and Element.
    """
    result = {}
    for table, address, slots in [
        ('??_7?$HeapAllocator@$05$0A@@Platform@@6B@', 0xabff68, (0x9aa440, 0x36e20)),
        ('??_7Document@XML@@6B@', 0xabff78, (0x9ac910,)),
        ('??_7Attribute@XML@@6B@', 0xabff80, (0x9acfc0, 0x9ad000, 0x9ad040, 0x9ad130, 0x9ac8e0)),
        ('??_7Element@XML@@6B@', 0xabffa8, (0x9acfc0, 0x9ad000, 0x9ad0c0, 0x9ad1b0, 0x9ac980)),
        ('??_7Traverser@XML@@6B@', 0xac09d0, (0x9acfc0, 0x9ad000, 0x9ad0c0, 0x9ad1b0, 0x9ad840)),
    ]:
        compiled = tables.get(table, ())
        if [offset for offset,_ in compiled] != list(range(0,8*len(slots),8)):
            continue
        if any(struct.unpack_from('<Q',image,address+offset)[0] != base+a
               for (offset,_),a in zip(compiled,slots)):
            continue
        result[table] = address
        for (_,symbol),a in zip(compiled,slots):
            n = aliases.get(symbol,symbol)
            names[a].add(n)
            result[n] = a
        if address == 0xabff68:
            pointer = struct.pack('<Q',base+address)
            if image.count(pointer)==1 and image.find(pointer)==0xb6e8e8:
                result['?g_xmlAllocator@XML@@3V?$HeapAllocator@$05$0A@@Platform@@A'] = 0xb6e8e8
    return result


def reviewed_slots(records, image, base, tls, mapping, funcs, literals, tables,
                   known, layout, check_body):
    """Replace an order estimate only when the compiled slot and code agree.

    In PlayerStats most methods consist of an identical load and a jump.
    Check the destination of that jump before accepting a table entry.
    Ambiguous tables and names with stronger evidence stay untouched.
    """
    import re
    candidates = defaultdict(set)
    for addr, _, how, proof, _, name in records:
        if how != 'compiled vtable' or name not in layout:
            continue
        match = re.fullmatch(r'(.+) at (0x[0-9a-f]+) \+ (0x[0-9a-f]+), \d+ matching entries', proof)
        if not match:
            continue
        table, start, offset = match.groups()
        start, offset, a = int(start,16), int(offset,16), int(addr,16)
        if (offset,name) not in tables.get(table, ()):
            continue
        if not 0 <= start+offset <= len(image)-8:
            continue
        if struct.unpack_from('<Q',image,start+offset)[0] != base+a:
            continue
        candidates[name].add(a)
    result = {}
    for name,a in unique(candidates).items():
        if known.get(name)==a or a not in mapping or len(funcs.get(name,()))!=1:
            continue
        (code,rs),obj = next(iter(funcs[name].items()))
        size = mapping[a][-1]
        status,_ = check_body(image,a,size,a+size,name,code,rs,literals[obj],known,tls)
        if status == 'match':
            result[name] = a
    return result


def cleanup_registrations(image, tls, mapping, funcs, literals, names, known, check_body):
    """Replay atexit registrations whose cleanup already matches independently.

    The local registration and destructor can have the same COFF spelling.
    Bind the wrapper to the verified body from its own object, never to itself.
    """
    from collections import ChainMap
    import winreplay

    wrappers = defaultdict(set)
    for a,(label,how,area,size) in mapping.items():
        if not area and how=='atexit' and size==12 and label.startswith('register cleanup for ??__F'):
            wrappers[label.removeprefix('register cleanup for ')].add(a)
    destinations = defaultdict(set)
    for a,labels in names.items():
        for n in wrappers.keys() & labels:
            if a not in mapping or a in wrappers[n]:
                continue
            size = mapping[a][-1]
            for (code,rs),obj in funcs.get(n,{}).items():
                if not rs or any(r[2] in (n,'atexit') for r in rs):
                    continue
                status,_ = check_body(image,a,size,a+size,n,code,rs,literals[obj],known,tls)
                if status=='match':
                    destinations[n,obj].add(a)
    verified = {}
    for (n,obj),a in unique(destinations).items():
        for (code,rs),owner in funcs[n].items():
            if owner!=obj or len(code)!=12 or [r[2] for r in rs]!=[n,'atexit']:
                continue
            for b in wrappers[n]:
                if winreplay.bind(code,rs,b,tls,ChainMap({n:a},known))==image[b:b+12]:
                    verified[b] = obj,n,len(code),len(rs)
    return verified


def xml_parsers(image, funcs, names):
    """Check the four XML option combinations and their shared helpers.

    Document::Parse dispatches on two bits. Each parse routine calls its
    own node reader. Each node reader jumps to the corresponding element
    reader, which calls the shared attribute parser and its own content
    reader. Verify all four chains before using any folded names.
    """
    def branch(start, offset):
        pos = start+offset
        if image[pos-1] not in (0xe8,0xe9) and image[pos-2:pos] != b'\x0f\x85':
            return None
        return pos+4+struct.unpack_from('<i',image,pos)[0]

    if len(image)<0x9ad540:
        return {}
    groups = [
        ('EAE',0x75,0x9aa610,0x9ab170,0x9aac70,0x9aba10),
        ('EAF',0x89,0x9aa700,0x9ab320,0x9aadb0,0x9abb70),
        ('EEE',0x6e,0x9aa7f0,0x9ab4e0,0x9aaef0,0x9abd40),
        ('EEF',0x82,0x9aa8e0,0x9ab670,0x9ab030,0x9abea0),
    ]
    for _,off,parse,node,element,contents in groups:
        if (branch(0x9ad490,off)!=parse or branch(parse,0x7f)!=node
                or branch(node,0x16)!=element or branch(element,0xcf)!=0x9ab820
                or branch(element,0xee)!=contents):
            return {}
    if (branch(0x9ad400,0x68)!=0x9aa700 or branch(0x9ab820,0x16b)!=0x9ac2b0
            or branch(0x9ab820,0x172)!=0x9ac070
            or any(branch(a,0x1e9)!=0x9aa530 for a in (0x9ac070,0x9ac2b0,0x9ac4f0))):
        return {}
    markers = {
        '??$insert_coded_character@':0x9aa530,
        '??$parse_doctype@':0x9aac00,
        '??$parse_node_attributes@':0x9ab820,
        '??$skip_and_expand_character_refs@U?$lookup@$06@':0x9ac070,
        '??$skip_and_expand_character_refs@U?$lookup@$04@':0x9ac2b0,
        '??$skip_and_expand_character_refs@Utext_pred@':0x9ac4f0,
    }
    for flags,_,parse,node,element,contents in groups:
        for method,a in [('parse',parse),('parse_node',node),('parse_element',element),
                         ('parse_node_contents',contents)]:
            markers[f'??${method}@$0{flags}@@'] = a
        if flags.endswith('E'):
            markers[f'??$parse_cdata@$0{flags}@@'] = 0x9aaae0
            markers[f'??$parse_and_append_data@$0{flags}@@'] = 0x9aa9d0
        if flags.startswith('EE'):
            markers[f'??$parse_comment@$0{flags}@@'] = 0x9aab70
    methods = {}
    for n in funcs:
        if '@?$xml_document@D@rapidxml@@' not in n:
            continue
        for prefix,a in markers.items():
            if n.startswith(prefix):
                names[a].add(n)
                methods[n] = a
    return methods
