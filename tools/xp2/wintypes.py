"""Recover original MSVC closure symbols for std::function relocations."""
from bisect import bisect_left
from collections import ChainMap, Counter, defaultdict
from difflib import SequenceMatcher
import hashlib
from pathlib import Path
import pickle

import cmp
import winbindings
import wincross
import winnames
import winreplay
import winstartup


def sections(image, headers):
    ranges = {n:(a, size) for n, a, size, *_ in headers}
    return ranges, set(winstartup.base_relocations(image, *ranges[b'.reloc']))


def patterns(image, starts, fields, slots):
    """Index only copy, move and invocation, excluding type getter bytes."""
    starts = sorted(set(starts).union(*slots.values()))
    ends = dict(zip(starts, starts[1:]))
    sites = sorted(fields)

    def body(a):
        end = ends[a]
        code = bytearray(image[a:end])
        for pos in range(bisect_left(sites, a), bisect_left(sites, end)):
            lo, hi, _, dest = fields[sites[pos]]
            if hi > end:
                raise ValueError(f'instruction crosses callback boundary at {a:#x}')
            if not a <= dest < end:
                code[lo-a:lo-a+4] = bytes(4)
        return bytes(code.rstrip(b'\xcc'))

    return [tuple(body(a) for a in methods[:3]) for methods in slots.values()]


def aligned(before, after):
    """Pair equal runs and bracketed gaps with unchanged capture handling."""
    for op, x, end, y, stop in SequenceMatcher(None, before, after, autojunk=False).get_opcodes():
        if op == 'equal':
            yield from zip(range(x, end), range(y, stop))
        elif (op == 'replace' and x and y and end < len(before) and stop < len(after)
              and end-x == stop-y):
            for a, b in zip(range(x, end), range(y, stop)):
                if before[a][:2] == after[b][:2]:
                    yield a, b


def bracketed(current, descriptors, anchors):
    """Predict missing names between independently named callback tables.

    Within a run, MSVC emits six-pointer tables in reverse order to the
    64-byte type descriptors. Require both boundaries, every intervening
    table and unique descriptor, and no competing claim on any address.
    This step does not read the getter being tested.
    """
    names = {addr: name for name, addr in descriptors.items()}
    boundaries = sorted(anchors)
    claimed = {d for _, _, d in anchors.values()}
    proposals = {}
    for left, right in zip(boundaries, boundaries[1:]):
        count, rem = divmod(right - left, 48)
        start = anchors[left][2]
        if rem or count < 2 or start - anchors[right][2] != count * 64:
            continue
        gap = [(left + 48*i, start - 64*i) for i in range(1, count)]
        if all(p in current and d in names and d not in claimed for p, d in gap):
            proposals.update(gap)
    uses = Counter(proposals.values())
    return {p: (current[p], names[d], d) for p, d in proposals.items() if uses[d] == 1}


def ordered_getters(current, descriptors, anchors, installed):
    """Predict closure names without reading any type getter instructions.

    MSVC groups type getters at 16-byte intervals. Within each group the
    lambda getters form a contiguous subsequence in lexical symbol order.
    Descriptor groups have the same order in .data, but names within each
    group can be permuted. Use complete groups as boundaries.
    """
    tables = defaultdict(set)
    for p, slots in current.items():
        tables[slots[3]].add(p)
    groups = []
    for a in sorted(tables):
        if not groups or a != groups[-1][-1] + 16:
            groups.append([])
        groups[-1].append(a)
    types = sorted((d, name) for name, d in descriptors.items())
    indices = {d:i for i,(d, _) in enumerate(types)}
    if len(indices) != len(types):
        return {}
    fixed = {}
    for a, places in tables.items():
        claimed = {anchors[p][2] for p in places if p in anchors}
        if len(claimed) == 1:
            fixed[a], = claimed
        elif claimed:
            return {}
    bounds = [(-1, 0, 0)]
    for i, group in enumerate(groups):
        if not all(fixed.get(a) in indices for a in group):
            continue
        pos = [indices[fixed[a]] for a in group]
        if sorted(pos) != list(range(min(pos), min(pos)+len(group))):
            continue
        tags = [types[j][1] for j in pos]
        if tags == sorted(tags):
            bounds.append((i, min(pos), max(pos)+1))
    bounds.append((len(groups), len(types), len(types)))

    claimed_by = defaultdict(set)
    for a, d in fixed.items():
        claimed_by[d].add(a)
    result = {}
    used = Counter()
    for (left, _, lo), (right, hi, _) in zip(bounds, bounds[1:]):
        if right == left+1 or hi <= lo:
            continue
        gap = groups[left+1:right]
        if sum(map(len, gap)) == hi-lo:
            # Every getter in the interval must be a lambda.
            blocks = gap
        else:
            # Named or independently installed callback tables give the
            # smallest possible contiguous blocks. Reject any spare names.
            blocks = []
            for group in gap:
                positions = [i for i,a in enumerate(group) if a in fixed or tables[a] & installed]
                if positions:
                    blocks.append(group[positions[0]:positions[-1]+1])
            if sum(map(len, blocks)) != hi-lo:
                continue
        proposed = {}
        for block in blocks:
            for a, (d, tag) in zip(block, sorted(types[lo:lo+len(block)], key=lambda item:item[1])):
                proposed[a] = tag, d
            lo += len(block)
        if any(not claimed_by[d].issubset(proposed) for _, d in proposed.values()):
            continue
        # A previously aligned 2020 name can be shifted by an insertion.
        # Correct a conflict only between two agreeing anchors on each
        # side in the same group. Never use the getter as a tiebreaker.
        for block in blocks:
            conflicts = [a for a in block if a in fixed and fixed[a] != proposed[a][1]]
            if conflicts:
                stable = [a for a in block if fixed.get(a) == proposed[a][1]]
                if (sum(a < conflicts[0] for a in stable) < 2 or
                        sum(a > conflicts[-1] for a in stable) < 2):
                    proposed.clear()
                    break
        for a, (tag, d) in proposed.items():
            used[d] += 1
            if len(tables[a]) == 1:
                p, = tables[a]
                if p not in anchors or anchors[p][2] != d:
                    result[p] = current[p], tag, d
    return {p:v for p,v in result.items() if used[v[2]] == 1}


def predict(image, headers, base, mapping, fields, known, layout, local):
    """Predict a type descriptor by its original name before reading the getter.

    The historical DLL identifies the closure types by name. Table order
    only proposes correspondences. The predicted name must exist uniquely
    in the current DLL, and the linked getter must reach that exact address.
    """
    path = Path(cmp.DLL['old'])
    old, _, old_headers = winnames.we.reg.pd.load(path)
    old_fields = wincross.decoded(path, old, hashlib.sha256(path.read_bytes()).hexdigest())
    with Path('al2.pkl').open('rb') as f:
        old_starts = pickle.load(f)[2]
    ranges, fixups = sections(old, old_headers)
    history = list(winnames.lambda_tables(old, ranges, base, fixups))
    previous = {p:s for p, _, _, _, s in history}
    labels = [t for _, t, _, _, _ in history]
    counts = Counter(labels)
    ranges, fixups = sections(image, headers)
    current = {p:s for p, _, s in winnames.callback_slots(image, ranges, base, fixups)}
    addresses = defaultdict(set)
    for d, tag in winnames.lambda_descriptors(image, ranges, fixups).items():
        addresses[tag].add(d)
    descriptors = winbindings.unique(addresses)
    before = patterns(old, old_starts, old_fields, previous)
    after = patterns(image, mapping, fields, current)
    order = list(current)
    result = {}
    for x, y in aligned(before, after):
        tag, p = labels[x], order[y]
        if counts[tag] == 1 and tag in descriptors:
            result[p] = current[p], tag, descriptors[tag]
    result.update(bracketed(current, descriptors, result))
    # The table writes establish which slots implement lambdas, independent
    # of the original name and descriptor address being predicted.
    installed = {p for n, p in known.items() if n.startswith(winnames.FUNC) and n not in layout}
    installed.update(p for (_, n), refs in local.items() if n.startswith('?_Move@')
                     for t, p in refs.items() if t.startswith(winnames.FUNC))
    result.update(ordered_getters(current, descriptors, result, installed))
    return result


def verified_table_bindings(proposed, installs, known, layout):
    """Return unique table aliases backed by an independent installed slot."""
    candidates = {}
    for table, addresses in proposed.items():
        if table in known or table in layout or len(addresses) != 1:
            continue
        p, = addresses
        if installs.get(table) == {p}:
            candidates[table] = p
    by_address = defaultdict(set)
    for table, p in candidates.items():
        by_address[p].add(table)
    result = {}
    for table, p in candidates.items():
        if len(by_address[p]) != 1:
            continue
        if any(name.startswith(winnames.FUNC) and address == p
               for name, address in known.items() if name != table):
            continue
        result[table] = p
    return result


def resolve(image, tls, mapping, funcs, pools, tables, known, layout, local, predictions,
            check_body, table_bindings=None):
    """Link the unmodified getter through a one-to-one closure name map.

    Require all five other virtual methods to match, including destinations.
    Each compiled getter must refer to its own closure type. The original
    symbol is a linker input, never derived from the getter being checked.
    """
    ends = dict(zip(mapping, list(mapping)[1:] + [len(image)]))
    moves = {slots[1]:p for p, (slots, _, _) in predictions.items()}
    getters = Counter(slots[3] for slots, _, _ in predictions.values())
    installs = defaultdict(set)
    for (a, n), refs in local.items():
        if a in moves and n.startswith('?_Move@'):
            for table, p in refs.items():
                if table.startswith(winnames.FUNC) and p == moves[a]:
                    installs[table].add(p)
    candidates = defaultdict(list)
    for table, entries in tables.items():
        if not table.startswith(winnames.FUNC) or len(entries) != 6:
            continue
        if not all(off == 8*j and n.startswith('?' + winnames.METHODS[j] + '@')
                   for j, (off, n) in enumerate(entries)):
            continue
        places = installs[table].copy()
        if table in known and table not in layout:
            places.add(known[table])
        if len(places) != 1:
            continue
        p, = places
        if p not in predictions:
            continue
        slots, original, desc = predictions[p]
        if any(a not in mapping for a in slots) or mapping[slots[3]][2]:
            continue
        tag = winnames.LAMBDA.search(table)
        if not tag:
            continue
        tag = tag[0]
        for j in (0, 1, 2, 4, 5):
            a, n = slots[j], entries[j][1]
            if len(funcs.get(n, ())) != 1 or tag not in n:
                break
            if n in known and n not in layout and known[n] != a:
                break
            (code, refs), obj = next(iter(funcs[n].items()))
            if j == 1 and not any(r[2] == table for r in refs):
                break
            targets = ChainMap({table:p}, known, local.get((a, n), {}))
            if check_body(image, a, mapping[a][-1], ends[a], n, code, refs,
                          pools[obj], targets, tls)[0] != 'match':
                break
        else:
            n = entries[3][1]
            if len(funcs.get(n, ())) == 1 and tag in n:
                candidates[p].append((tag, n, table, p))
    occurrences = Counter(tag for options in candidates.values() for tag, _, _, _ in options)
    hits = {}
    proposed_bindings = defaultdict(set)
    for p, options in candidates.items():
        if len(options) != 1:
            continue
        tag, n, table, p = options[0]
        slots, original, desc = predictions[p]
        a = slots[3]
        if getters[a] != 1 or occurrences[tag] != 1 or known.get(n, a) != a or tag == original:
            continue
        (code, refs), obj = next(iter(funcs[n].items()))
        symbol = '??_R0?AV' + tag + '@@@8'
        if known.get(symbol, desc) != desc:
            continue
        if refs != ((3, 4, symbol, 0, False),) or mapping[a][-1] != len(code):
            continue
        # Reapply the original COFF record unchanged. The address comes
        # from the independent name lookup, never the instruction operand.
        expected = b'.?AV' + original.encode('ascii') + b'@@\0'
        if (image[desc+16:desc+16+len(expected)] == expected and
                winreplay.bind(code, refs, a, tls, {symbol:desc}) == image[a:a+len(code)]):
            hits[a] = obj, n, len(code), len(refs), p, original, desc
            # The target's installed _Move slot independently anchors this
            # table. Do not bootstrap the binding from an existing name map.
            if table_bindings is not None:
                proposed_bindings[table].add(p)
    if table_bindings is not None:
        table_bindings.update(verified_table_bindings(proposed_bindings, installs, known, layout))
    return hits


def records(hits):
    for a, (obj, n, _, _, p, tag, desc) in sorted(hits.items()):
        yield hex(a), obj, hex(p), winnames.LAMBDA.search(n)[0], tag, hex(desc)


HEADER = ['2024 RVA', 'Object', 'Table', 'Compiled closure', 'Original closure', 'Descriptor']
