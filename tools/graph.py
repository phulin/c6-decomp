"""Offline, whole-image XP2 graph. See docs/graph.md for evidence and limits."""
import csv
import json
import re
import sqlite3
import struct
import subprocess
from collections import Counter, defaultdict, deque

import inventory as inv
import prior_re
from inventory import IMAGE, MODULE, ROOT, lines, require

OUT = ROOT / "target/graph"
REGISTERS = "rax rdx rcx rbx rsi rdi rbp rsp r8 r9 r10 r11 r12 r13 r14 r15".split()
REGISTER = re.compile(r"%r(?:[abcd]x|[sb]p|[sd]i|[89]|1[0-5])$")
MEM = re.compile(r"(0x[\da-f]+)?\((%r\w+)\)$")


def table(name, columns, rows):
    with (OUT / (name + ".tsv")).open("w", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(columns.split())
        writer.writerows(rows)


def read(name, folder=OUT):
    with (folder / (name + ".tsv")).open(newline="") as f:
        yield from csv.DictReader(f, delimiter="\t")


def image_symbols(image):
    """All defined XP2 code addresses, including aliases and size-less CRT entries."""
    aliases, sizes, tables, types = defaultdict(list), {}, {}, {}
    for row in lines("nm", "-nCS", "--defined-only", image=image):
        fields = row.strip().split(maxsplit=3)
        if len(fields) < 3:
            continue
        addr = int(fields[0], 16)
        if fields[1] in ("t", "T", "W", "w"):
            # Seven size-less CRT symbols. End at next entry or section end.
            aliases[addr].append(row.strip().split(maxsplit=2)[2])
            sizes[addr] = 0
        elif len(fields) == 4 and len(fields[1]) == 16:
            _, size, kind, name = fields
            if kind in ("t", "T", "W", "w"):
                aliases[addr].append(name)
                sizes[addr] = max(sizes.get(addr, 0), int(size, 16))
            elif name.startswith(("vtable for ", "construction vtable for ")):
                tables[addr] = (name.removeprefix("vtable for "), int(size, 16))
            elif name.startswith("typeinfo for "):
                types[addr] = name[13:]
    starts = sorted(sizes)
    for a, end in zip(starts, starts[1:] + [0x2df9fdd]):
        if not sizes[a]:
            sizes[a] = 14 if a == 0x1dfe238 else end - a
        require(a + sizes[a] <= end, f"overlap {a:#x}")
    require(len(starts) == 178442, "unexpected XP2 entry count")
    return aliases, sizes, tables, types


def symbols():
    aliases, sizes, tables, types = image_symbols(IMAGE)
    starts = sorted(sizes)
    table("symbols", "rva size symbol", ((hex(a), sizes[a], n) for a in starts for n in aliases[a]))
    return {a: aliases[a][0] for a in starts}, sizes, tables, types


def relocations():
    relocs, ext, plt, got = {}, {}, {}, {}
    for row in lines("readelf", "-Wr"):
        fields = row.split()
        if len(fields) < 4 or not fields[2].startswith("R_X86_64_"):
            continue
        ptr, kind, value = int(fields[0], 16), fields[2], int(fields[3], 16)
        if kind == "R_X86_64_JUMP_SLOT":
            got[0x1dfe260 + len(got) * 16] = ptr
        if value == 0 and len(fields) > 4:
            ext[ptr] = fields[4]
        relocs[ptr] = value + (int(fields[6], 16) if len(fields) > 6 and fields[5] == "+" else 0)
    require(len(got) == 0x1ba55, "unexpected PLT")
    for row in lines("objdump", "-d", "-j", ".plt.got", "--no-show-raw-insn"):
        if "\tjmp " in row:
            got[int(row.split(":")[0], 16)] = int(row.split("# ")[1].split()[0], 16)
    for stub, ptr in got.items():
        plt[stub] = relocs[ptr]
    table("plt", "stub got target external", ((hex(s), hex(p), hex(plt[s]), ext.get(p, "")) for s, p in got.items()))
    return relocs, ext, plt, got


def layout(names, tables, types, relocs, ext):
    # Itanium ABI. Decode direct bases, including non-primary base offsets.
    data = IMAGE.read_bytes()
    def word(at):
        require(0x3a031f0 <= at < 0x3b05a48, "outside .data.rel.ro")
        return struct.unpack_from("<q", data, at - 0x200000)[0]

    parents = defaultdict(list)
    for ptr, owner in types.items():
        kind = ext.get(ptr, "")
        if "__si_class_type_info" in kind:
            parents[owner].append((types.get(relocs.get(ptr + 16), ""), 0, False))
        if "__vmi_class_type_info" in kind:
            for i in range(word(ptr + 16) >> 32):
                base = ptr + 24 + i * 16
                flags = word(base + 8)
                parents[owner].append((types.get(relocs.get(base), ""), flags >> 8, bool(flags & 1)))
    table("bases", "derived base offset virtual",
          ((d, b, off, int(v)) for d in parents for b, off, v in parents[d]))
    by_type, slots, points, rows = defaultdict(list), {}, {}, []
    headers_out = []
    for start, (owner, size) in tables.items():
        headers = [(p + 8, -word(p - 8), types.get(relocs[p], ext.get(p)))
                   for p in range(start + 8, start + size, 8)
                   if relocs.get(p) in types or ext.get(p, "").startswith("_ZTI")]
        require(headers, f"missing RTTI {start:#x}")
        for i, (ap, off, dynamic) in enumerate(headers):
            headers_out.append((hex(start), owner, dynamic, off, hex(ap)))
            points[ap] = owner
            end = headers[i + 1][0] - 16 if i + 1 < len(headers) else start + size
            for p in range(ap, end, 8):
                target = relocs.get(p)
                if target in names:
                    slots[ap, p - ap] = target
                rows.append((hex(start), owner, dynamic, off, hex(ap), hex(p - ap),
                             hex(target) if target in names else "", ext.get(p, ""), word(p)))
            if dynamic != owner:  # construction table
                continue
            todo = [(owner, 0)]
            while todo:
                base, delta = todo.pop()
                if base and delta == off:
                    by_type[base].append(ap)
                todo.extend((b, delta + adj) for b, adj, virtual in parents.get(base, ()) if not virtual)
    table("slots", "table owner rtti subobject address_point slot target external raw", rows)
    table("points", "table owner rtti subobject address_point", headers_out)
    return by_type, slots, points


def debug_info():
    flags = subprocess.check_output(["llvm-config-18", "--cxxflags", "--ldflags", "--libs",
                                     "--system-libs"], text=True).split()
    exe = OUT / "types"
    subprocess.run(["g++", ROOT / "tools/graph_types.cpp", *flags, "-O2", "-o", exe], check=True)
    with (OUT / "types.tsv").open("w") as f:
        subprocess.run([exe, IMAGE], stdout=f, check=True)
    returns, registers = defaultdict(set), defaultdict(set)
    for r in read("types"):
        a, loc, name = int(r["function"]), r["location"], r["type"]
        if loc == "return":
            returns[a].add(name)
        else:
            registers[a, "%" + REGISTERS[int(loc)]].add((int(r["start"]), int(r["end"]), name))
    return returns, registers


def receiver(src, arg, block, returns, registers):
    # Trace a memory slot or a register loaded from one, back to a vptr load.
    # Linear scan only. Stops on explicit branches but can cross incoming
    # branch targets or miss partial register writes. Candidate evidence only.
    slot = None
    if match := MEM.fullmatch(arg):
        slot, arg = int(match[1] or "0", 16), match[2]
    if not REGISTER.fullmatch(arg):
        return None, "", ""
    obj = False
    for pc, op, args, target in reversed(block):
        if op.startswith("j") or op in ("ret", "leave"):
            break
        if op == "call":
            if obj and arg == "%rax" and len(returns.get(target, ())) == 1:
                return slot, next(iter(returns[target])), "return@" + hex(pc)
            break
        value, _, dest = args.rpartition(",")
        if dest != arg and dest != "%e" + arg[2:] and dest != arg + "d":
            continue
        if op.startswith(("test", "cmp", "push")):
            continue
        if op != "mov" or dest != arg:
            break
        if REGISTER.fullmatch(value):
            arg = value
            continue
        match = MEM.fullmatch(value)
        if not match or obj:
            break
        offset, arg = int(match[1] or "0", 16), match[2]
        if slot is None:
            slot = offset
        elif not offset and slot % 8 == 0:
            obj = True
            types = {n for lo, hi, n in registers.get((src, arg), ()) if lo <= pc < hi}
            if len(types) == 1:
                return slot, types.pop(), "location@" + hex(pc) + arg
        else:
            break
    return slot, "", ""


def scan(names, sizes, tables, relocs, ext, plt, got, debug, by_type, slots):
    members = []
    edges, pointers = defaultdict(list), defaultdict(list)
    refs, sites, direct, next_pc = [], {}, [], {}
    starts = deque(names)
    src = 0
    block = deque(maxlen=24)
    for row in lines("objdump", "-d", "-j", ".init", "-j", ".text", "-j", ".fini", "--no-show-raw-insn"):
        if ":\t" not in row:
            continue
        pc, ins = row.split(":\t", 1)
        pc = int(pc, 16)
        if block and block[-1][1] == "call" and block[-1][0] in sites:
            next_pc[pc] = block[-1][0]
        while starts and pc >= starts[0]:
            src = starts.popleft()
            block.clear()
        op, *args = ins.split(maxsplit=2)
        arg = args[0] if args else ""
        dest = None
        if op == "call" or op.startswith("j"):
            require(pc < src + sizes[src], f"unattributed branch {pc:#x}")
            if arg.startswith("*"):
                slot, owner, evidence = receiver(src, arg[1:], block, *debug)
                sites[pc] = (src, op, arg, slot, owner, evidence)
            else:
                addr = int(arg, 16)
                dest = plt.get(addr, addr)
                if dest in names and "GameCore::Message::Slot<" in names[dest]:
                    owner = names[dest].split("GameCore::Message::Slot<")[1].partition(",")[0]
                    # Itanium virtual member pointer {slot + 1, this adjustment}.
                    # Hidden return buffer, receiver, %rdx, %rcx.
                    zero = False
                    for loc, opcode, operand, _ in reversed(block):
                        if opcode == "call" or opcode.startswith("j"):
                            break
                        if operand.endswith((",%ecx", ",%rcx")):
                            zero = opcode == "xor" and operand == "%ecx,%ecx"
                        if operand.endswith((",%edx", ",%rdx")):
                            if zero and opcode == "mov" and operand.startswith("$0x"):
                                offset = int(operand[1:].split(",")[0], 16) - 1
                                for ap in by_type.get(owner, ()):
                                    if (ap, offset) in slots:
                                        members.append((hex(src), hex(pc), hex(slots[ap, offset]),
                                                        owner, hex(ap), hex(offset), hex(loc)))
                            break
                if op == "call" or not src <= dest < src + sizes[src]:
                    if dest in names:
                        edges[src].append((pc, op, dest))
                    direct.append((hex(src), hex(pc), op, hex(addr), hex(dest) if dest in names else "",
                                   ext.get(got.get(addr), ""), "" if dest in names or not dest else hex(dest)))
        elif "# " in ins:
            ptr = int(ins.split("# ")[1].split()[0], 16)
            dst = relocs.get(ptr, ptr)
            if dst in names:
                pointers[src].append((pc, dst))
            if dst in names or dst in tables:
                refs.append((hex(src), hex(pc), op, hex(ptr), hex(dst), "function" if dst in names else "table"))
        block.append((pc, op, arg, dest))
    table("members", "source site target receiver address_point slot load", members)
    table("direct", "source site kind operand target external unknown", direct)
    table("references", "source site kind operand target role", refs)
    table("pointers", "storage target", ((hex(p), hex(d)) for p, d in relocs.items() if d in names and not 0x3b22000 <= p < 0x3bff2c0))
    require((0x2a0c76c, "call", 0x2b5aa00) in edges[0x2a0c750], "PLT mismatch")
    require(any(row[2] == "0x2bd68e0" for row in members), "virtual member decoding failed")
    require(all(row[4] or row[5] for row in direct), "unresolved direct site")
    return edges, pointers, sites, next_pc


def registrations(names, tables, relocs, edges, pointers):
    vtables = {n: (p, size) for p, (n, size) in tables.items()}
    active = prior_re.registry(MODULE, names, vtables, relocs, edges)
    rules, missing = prior_re.effects(IMAGE, names)
    db = prior_re.STUDY / "artifacts/linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    con = sqlite3.connect(db.as_uri() + "?immutable=1&mode=ro", uri=True)
    try:
        commands = {r[0].removeprefix("UNITCOMMAND_").replace("_", "").lower(): r[0]
                    for r in con.execute("SELECT * FROM UnitCommands")}
    finally:
        con.close()
    registered = {}
    for a in (0x2d77d80, 0x2d7bed0, 0x2d23910):
        for pc, _, dst in edges[a]:
            owner, _, method = names[dst].partition("(")[0].rpartition("::")
            if method == "Register" or (a == 0x2d23910 and owner.endswith("::" + method)):
                registered[owner] = pc
    for pc, dst in pointers[0x2b56990]:
        if names[dst].startswith("GameCore::Player::Operations::") and "::Create(" in names[dst]:
            registered[names[dst].partition("(")[0].rpartition("::")[0]] = pc
    require(active.keys() <= registered.keys(), "missing operation registration")
    rows, used = [], set()
    for owner, pc in registered.items():
        token = ""
        if owner.startswith("GameCore::Unit::Operations::"):
            token = active.get(owner, "")
        elif owner.startswith("GameCore::Unit::Commands::"):
            key = owner.split("::")[-1].lower()
            token = commands.get("movejump" if key == "jump" else key, "")
            used.add(token)
        rows.append((owner, hex(pc), token))
    rows.extend((owner, "", token) for owner, token in sorted(rules.items()))
    table("registrations", "class site id", rows)
    return registered, active, rules, {owner for owner, _, token in rows if token != ""}, {
        "unmatched_rules": missing, "unmatched_commands": sorted(set(commands.values()) - used),
        "active_operations": len(active), "configured_rules": len(rules)}


def dispatch(names, sites, by_type, slots, points, registry):
    registered, active, rules, configured, _ = registry
    overrides = {n.replace("GameCore::XP2::", "GameCore::") for n in points.values()
                 if n.startswith("GameCore::XP2::")}
    checked = {(int(r["site"], 16), r["class"], int(r["target"], 16)) for r in read("dispatch", inv.OUT)}
    rows, witnessed = [], set()
    for pc, (src, op, arg, slot, owner, evidence) in sites.items():
        if pc == 0x2c12191:
            # The value survives ParentPtr::edit in callee-saved rbp.
            require(src == 0x2c120f0 and arg == "*%rbp" and slots[0x3ab3140, 0x70] == 0x26af000,
                    "archaeology manager changed")
            slot, owner, evidence = 0x70, "GameCore::Unit::Manager", "saved-rbp@0x2c1217a"
        elif pc == 0x2c1c7e3:
            # GetLocationLayer selects Map::GetInstance or Cache::Map::GetInstance.
            # Both return in rax at the join. The linear scan sees only the latter.
            require(src == 0x2c1c790 and slot == 0xc0 and evidence == "return@0x2c1c7d8",
                    "map receiver join changed")
            owner, evidence = "GameCore::Map::IInstance", "return-join@0x2c1c7d1,0x2c1c7d8"
        elif pc == 0x2d24679:
            owner, evidence = "GameCore::Messages::BaseMessage", "message-registry"
        elif pc == 0x2bec35b:
            require(src == 0x2bec330 and slot == 0x28, "rules initialization changed")
            owner, evidence = "GameCore::Rules::IInstance", "rule-registry"
        sites[pc] = (src, op, arg, slot, owner, evidence)
        for ap in by_type.get(owner, ()):
            if (ap, slot) not in slots:
                continue
            candidate, target = points[ap], slots[ap, slot]
            reason = "compatible"
            if candidate in overrides or candidate.startswith("GameCore::Cache::"):
                reason = "base-or-cache"
            elif ap in by_type["GameCore::Unit::Operations::BaseHandler"]:
                reason = "active" if candidate in active else "inactive"
            elif ap in by_type["GameCore::Unit::Commands::BaseHandler"]:
                reason = "command" if candidate in configured else "inactive"
            elif any(ap in by_type["GameCore::" + family] for family in (
                    "City::Operations::BaseHandler", "City::Commands::BaseHandler",
                    "Player::Operations::BaseHandler", "Messages::BaseMessage")):
                reason = "registered" if candidate in registered else "unregistered"
            elif candidate.startswith(("GameEffects::Requirements::", "GameEffects::Collections::",
                                       "GameEffects::Effects::")):
                reason = "configured" if candidate in rules else "unconfigured"
            checked_edge = (pc, candidate, target) in checked
            if checked_edge:
                witnessed.add((pc, candidate, target))
            rows.append((hex(src), hex(pc), hex(target), owner, evidence, hex(slot), hex(ap),
                         candidate, reason, int(checked_edge)))
    require(witnessed == checked, f"lost checked dispatch {sorted(checked - witnessed)[:3]}")
    table("virtual", "source site target receiver evidence slot address_point class selection old", rows)
    return {(int(r[1], 16), int(r[2], 16)) for r in rows}


def callbacks(names, edges, pointers):
    inv.callbacks(names, edges, pointers)
    rows = {(hex(src), hex(pc), k, hex(dst)) for src, items in edges.items() for pc, k, dst in items
            if k in ("factory", "signal", "delegate", "callback")}
    for src, items in pointers.items():
        for pc, dst in items:
            if not names[dst].startswith(("GameCore::", "GameEffects::")) or "::~" in names[dst]:
                continue
            if any(pc < loc <= pc + 64 and "GameCore::Message::Slot<" in names[t]
                   for loc, _, t in edges[src]):
                rows.add((hex(src), hex(pc), "slot", hex(dst)))
            if src in (0x29f7180, 0x2a00b40) and dst == 0x1fe5240:
                require(any(t == 0x203b980 for _, _, t in edges[src]), "missing RNG delegate")
                rows.add((hex(src), hex(pc), "rng-delegate", hex(dst)))
            if src == 0x2d1a4e0 and dst in (0x2d1a730, 0x2d1a770, 0x2d1a830):
                rows.add((hex(src), hex(pc), "delegate", hex(dst)))
            if src == 0x23de2b0 and names[dst].startswith("GameEffects::GameEventHandler::On"):
                rows.add((hex(src), hex(pc), "slot", hex(dst)))
            if src == 0x2b56990 and "::Create(" in names[dst]:
                rows.add((hex(src), hex(pc), "factory", hex(dst)))
    table("callbacks", "source site kind target", sorted(rows))


def observations(sites, next_pc, virtual):
    # Adjacent XP2 frames only. perf reports the return PC minus one for an
    # indirect call. Tail calls can make the sampled frame a deeper descendant.
    profile_info = json.loads((inv.OUT / "summary.json").read_text())["profiles"]
    counts = Counter()
    aliases = {(int(r["rva"], 16), r["symbol"]): int(r["size"]) for r in read("symbols")}
    for profile, digest in inv.PROFILES.items():
        path = inv.ARENA / profile / "perf-script.txt"
        require(inv.digest(path) == digest, "profile changed")
        base = int(profile_info[profile]["load_base"], 16)
        child = None
        for row in path.read_text().splitlines():
            m = inv.FRAME.match(row)
            if not m:
                child = None
                continue
            pc, off = int(m[1], 16) - base, int(m[3], 16)
            src = pc - off
            if off >= aliases.get((src, m[2]), 0):
                child = None
                continue
            site = next_pc.get(pc + 1)
            if child and site and sites[site][0] == src:
                counts[profile, hex(src), hex(site), hex(child), int((site, child) in virtual)] += 1
            child = src
    table("observed", "profile source site child compatible samples", ((*k, v) for k, v in sorted(counts.items())))
    require(any(k[2:4] == ("0x2da1ffe", "0x2da4380") and k[4] for k in counts), "lost MoveTo sample")


def main():
    require(inv.digest(IMAGE) == MODULE, "incorrect XP2 image")
    OUT.mkdir(parents=True, exist_ok=True)
    names, sizes, tables, types = symbols()
    relocs, ext, plt, got = relocations()
    by_type, slots, points = layout(names, tables, types, relocs, ext)
    edges, pointers, sites, next_pc = scan(names, sizes, tables, relocs, ext, plt, got, debug_info(), by_type, slots)
    registry = registrations(names, tables, relocs, edges, pointers)
    virtual = dispatch(names, sites, by_type, slots, points, registry)
    callbacks(names, edges, pointers)
    observations(sites, next_pc, virtual)
    typed = Counter(pc for pc, _ in virtual)
    table("indirect", "source site kind operand displacement receiver evidence candidate_targets", (
        (hex(src), hex(pc), op, arg, hex(slot) if slot is not None else "", owner, evidence, typed[pc])
        for pc, (src, op, arg, slot, owner, evidence) in sites.items()))
    summary = dict(sha256=MODULE, entries=len(names), tables=len(tables), address_points=len(points),
                   slots=len(slots), indirect=len(sites), typed=len(typed), virtual_pairs=len(virtual),
                   direct=Counter((r["kind"] if r["target"] else "external-" + r["kind"]) for r in read("direct")),
                   callbacks=Counter(r["kind"] for r in read("callbacks")), **registry[-1])
    report = json.dumps(summary, indent=2, sort_keys=True)
    (OUT / "summary.json").write_text(report + "\n")
    print(report)


if __name__ == "__main__":
    main()
