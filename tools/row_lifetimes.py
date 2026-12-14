"""Check Definition row RAII against the pinned XP2 DWARF, ELF and GNU listings."""
import json
import re

from class_assembly import read_tsv
from handler_assembly import SLOTS, check_slots, symbol
from inventory import ROOT, digest, require
from special_members import Native, compile_probe, objdump, relocated_body

TYPES = "178e9ccdddce658f58fc0c273646bad8eeb43882a25b8a09580ff2c89791561e"
BASE = "GameCore::Definition::IProperties"
BASIC = "String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>"
OPTIONAL_STRING = "GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"


def members(fields):
    """Yield the native constructor and, where nontrivial, destructor calls."""
    yield 0, BASE + "::IProperties()", BASE + "::~IProperties()"
    for field in fields:
        t = field["type"]
        if t in ("uint32", "int32", "bool") or t.endswith(" *"):
            continue
        if t == "String::Basic":
            t, name = BASIC, "BasicT"
        elif t == OPTIONAL_STRING:
            t, name = f"GameCore::Optional<{BASIC} >", "Optional"
        elif t in ("GameCore::Optional<int>", "GameCore::Optional<bool>", "GameCore::Optional<float>"):
            yield field["offset"], t + "::Optional()", None
            continue
        else:
            name = "DefinitionReferenceCollection"
            require(t.endswith("ReferenceCollection"), t)
            t = f"GameCore::Definition::{name}<{t.removesuffix('ReferenceCollection')}>"
        yield field["offset"], f"{t}::{name}()", f"{t}::~{name}()"


def declaration(field):
    t = field["type"].removeprefix("GameCore::Definition::")
    t = {
        "String::Basic": "std::string",
        OPTIONAL_STRING: "std::optional<std::string>",
        "GameCore::Optional<int>": "std::optional<std::int32_t>",
        "GameCore::Optional<float>": "std::optional<float>",
        "GameCore::Optional<bool>": "std::optional<bool>",
        "int32": "std::int32_t",
        "uint32": "std::uint32_t",
    }.get(t, t.replace("const GameCore::Definition::", "const ").replace(" *", "*"))
    return f'{t} {field["name"]};'


def trace(native, address, owner, got):
    """Follow straight-line calls, tail jumps and all the constructor landing pads.

    Registers here hold offsets from the incoming this pointer. Track saved
    member pointers at call sites to account for spill/reuse during unwinding.
    """
    pos, length = native.index[address]
    lines = native.data[pos:pos + length].decode().splitlines()
    ips = [int(line.split(":")[0], 16) for line in lines]
    body = native.body(address)
    regs = {"rdi": 0}
    saved = []
    visited = set()

    def walk(start, state, unwind):
        calls = []
        i = start
        while True:
            visited.add(i)
            line = body[i]
            i += 1
            if re.fullmatch(r"(push|pop) r\w+|(?:add|sub) rsp,0x\w+", line):
                continue
            if match := re.fullmatch(r"mov rax,QWORD PTR \[rip\+0x\w+\] # (\w+) <vtable for (.*)\+0x\w+>", line):
                require(match[2] == owner and got[int(match[1], 16)] == "_ZTV" + symbol(owner, "C2")[2:-4] + "E"
                        and body[i:i+2] == ("add rax,0x10", "mov QWORD PTR [rbx],rax")
                        and state["rbx"] == 0, address)
                visited.update((i, i + 1))
                i += 2
                calls.append((0, "vptr"))
            elif match := re.fullmatch(r"lea (\w+),\[rbx\+(0x\w+)\]", line):
                state[match[1]] = state["rbx"] + int(match[2], 16)
            elif match := re.fullmatch(r"(add|sub) (rdi|rbx),(0x\w+)", line):
                delta = int(match[3], 16)
                state[match[2]] += delta if match[1] == "add" else 2**64 - delta
            elif match := re.fullmatch(r"mov (r\w+|QWORD PTR \[rsp(?:\+0x\w+)?\]),(.+)", line):
                state[match[1]] = state[match[2]]
            elif match := re.fullmatch(r"(call|jmp) \w+ <(.*)@plt>", line):
                calls.append((state.pop("rdi"), match[2]))
                if match[1] == "jmp" or match[2] == "_Unwind_Resume":
                    return calls, i
                if not unwind:
                    saved.append(state.copy())
            elif unwind and re.fullmatch(r"jmp [0-9a-f]+", line):
                i = ips.index(int(line.split()[1], 16))
            elif line == "ret" and not unwind:
                return calls, i
            else:
                raise ValueError(f"{address}: unexpected instruction {line}")

    events, cursor = walk(0, regs, False)
    cleanup = []
    for start in range(cursor, len(body)):
        if start in visited:
            continue
        # Every cleanup starts by saving the exception object. A later call
        # may reuse registers, so pair the pad with an actual call snapshot.
        require(body[start].endswith(",rax"), address)
        candidates = set()
        for snapshot in saved[1:]:
            try:
                calls, _ = walk(start, dict(snapshot, rax="exception"), True)
                candidates.add(tuple(calls))
            except KeyError:
                continue
        cleanup.append(candidates)
    return events, cleanup


def verify(native):
    slots = native.folder.parent / "graph/slots.tsv"
    types = native.folder / "types.jsonl"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "unexpected XP2 evidence")
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    records = {r["rva"]: r["implementation"] for r in read_tsv(ROOT / "docs/functions/definition_row_lifetimes.tsv")}
    modules = {r["rva"]: r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv")}
    tables = {name.rsplit("::", 1)[0]: [] for name in records.values()}
    for r in read_tsv(slots):
        if r["owner"] in tables:
            tables[r["owner"]].append(r)
    found = {}
    callers = []
    for line in types.open():
        if BASE not in line:
            continue
        row = json.loads(line)
        owner, name = row["name"], row["short_name"]
        if owner not in tables:
            continue
        require([(b["decl"], b["offset"]) for b in row["bases"]] == [("public " + BASE, 0)], owner)
        variants = {}
        for m in row["members"]:
            if m["kind"] != "method" or m["decl"] not in (name + "();", "virtual ~" + name + "();"):
                continue
            for d in m["definitions"]:
                addr = hex(d["rva"])
                variant = d["linkage"][-4:-2]
                require(d["linkage"] == symbol(owner, variant) and
                        [s for s, _ in native.raw[addr]] == [d["linkage"]], addr)
                variants[variant] = addr
                found[addr] = owner + "::" + m["name"]
        ctor, dtor, deleting = variants["C2"], variants.get("D2"), variants["D0"]
        check_slots(tables[owner], dtor or "0x26411f0", deleting)
        fields = [m for m in row["members"] if m["kind"] == "field"]
        calls = list(members(fields))
        expected = [(off, c) for off, c, _ in calls]
        expected.insert(1, (0, "vptr"))
        events, pads = trace(native, ctor, owner, got)
        require(events == expected, f"{ctor} {events} != {expected}")
        reverse = [(off, d) for off, _, d in reversed(calls) if d]
        # Only strings and optional strings have throwing member calls here.
        cleanup = [tuple(reverse[i:] + [("exception", "_Unwind_Resume")])
                   for i, (_, callee) in enumerate(reverse, 1) if BASIC in callee]
        for seq in cleanup:
            match = next((p for p in pads if seq in p), None)
            require(match is not None, f"{ctor}: missing unwind {seq}, {pads}")
            pads.remove(match)
        require(not pads, f"{ctor}: extra unwind blocks")
        if dtor:
            require(trace(native, dtor, owner, got) == ([(0, "vptr")] + reverse, []), dtor)
        else:
            require(reverse == [(0, BASE + "::~IProperties()")], owner)
        release = owner + "::~" + name + "()" if dtor else BASE + "::~IProperties()"
        require(trace(native, deleting, owner, got) == ([(0, release), (0, "operator delete(void*)")], []),
                deleting)
        module = modules[ctor]
        header = (ROOT / f"include/{module}.hpp").read_text()
        require(re.findall(r"\b(m_\w+);", header.split("private:")[-1]) == [m["name"] for m in fields], owner)
        require(all(declaration(m) in header for m in fields), f"{owner}: changed field lifetime")
        source = (ROOT / f"src/{module}.cpp").read_text()
        require(f"// Linux XP2 RVA {ctor}\n{name}::{name}() = default;" in source and
                f"// Linux XP2 RVA {deleting}\n{name}::~{name}() = default;" in source, owner)
        callers.append(f'''#include "{module}.hpp"
extern "C" void destroy_{name}({owner}* p) {{ p->~{name}(); }}
extern "C" void delete_{name}({owner}* p) {{ delete p; }}
extern "C" void create_{name}({owner}* p) {{ ::new(p) {owner}; }}''')
    require(found == records and len(tables) == 86 and len(records) == 255, "incomplete lifetimes")
    code = compile_probe("\n".join(callers), ROOT / "include", compiler="clang++-18")
    for owner in tables:
        name = owner.split("::")[-1]
        require(relocated_body(code["destroy_" + name], {}) == bytes.fromhex("488b07ff20"), owner)
        require(relocated_body(code["delete_" + name], {}) == bytes.fromhex("4885ff7406488b07ff6008c3"), owner)
        require(relocated_body(code["create_" + name], {symbol(owner, "C1"): 5}) == b"\xe9" + bytes(4), owner)
    print(f"Verified {len(records)} native lifetimes and {len(callers) * 3} Clang row callers")


if __name__ == "__main__":
    verify(Native())
