"""Verify implicit EventStream manager construction, including the installed vtables."""
from collections import defaultdict
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from handler_assembly import SLOTS, check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, compile_probe, eastl_flags, objdump, relocated_body

BASE = "GameCore::Cache::System::EventStream::IComponentManager"
PLT = 0x1e81950
METHODS = ("GetName", "GetLogFile", "LogStatus", "GetStatus", "CachingEventPlaybackComplete")


def managers(native):
    path = native.folder / "types.jsonl"
    require(digest(path) == TYPES, "wrong DWARF cache")
    records = {r["rva"]: r["implementation"]
               for r in read_tsv(ROOT / "docs/functions/event_manager_lifetimes.tsv")}
    result = {}
    imports = {PLT: symbol(BASE, "C2"), 0x1faf3a0: "_ZnwmiPKciii",
               0x1f1ca70: "_ZN8GameCore5Cache10Dispatcher8RegisterEPNS0_6System11EventStream17IComponentManagerE"}
    with path.open() as stream:
        for line in stream:
            if BASE not in line:
                continue
            t = json.loads(line)
            owner = t["name"]
            if owner != BASE and not any(b["name"] == BASE for b in t["bases"]):
                continue
            bases = [(b["decl"], b["offset"]) for b in t["bases"]]
            require(bases == ([] if owner == BASE else [("public " + BASE, 0)]), owner)
            fields = [m["name"] for m in t["members"] if m["kind"] == "field"]
            require(t["size"] == 8 and fields == (["_vptr$IComponentManager"] if owner == BASE else []),
                    f"{owner}: extra state")
            name = owner.split("::")[-1]
            ctor, = [m for m in t["members"] if m["decl"] == name + "();"]
            address = hex(ctor["rva"])
            require(ctor["artificial"] and ctor["linkage"] == symbol(owner, "C2")
                    and records[address] == owner + "::" + name, owner)
            result[owner] = address
            if owner != BASE:
                # The allocated word goes directly to C2 and then to Register.
                init, = [m for m in t["members"] if m["name"] == "Initialize"]
                body = native.body(hex(init["rva"]))
                call, = [i for i, line in enumerate(body) if f"<{owner}::Manager()@plt>" in line]
                require(body[call-8] == "mov edi,0x8" and body[call-3:call] == (
                    "call 1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>",
                    "mov rbx,rax", "mov rdi,rbx") and body[call+1:call+3] == (
                    "mov rdi,rbx", f"call 1f1ca70 <GameCore::Cache::Dispatcher::Register({BASE}*)@plt>"),
                    f"{owner}: changed allocation or registration")
                imports[int(body[call].split()[1], 16)] = ctor["linkage"]
    require(len(imports) == 47, "unexpected PLT aliases")
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    require(len(result) == 45 and set(result.values()) == records.keys(), "incomplete manager family")
    return result


def relocate(body, pc, table, got):
    """Resolve only the base call and the load of this class's vtable from the GOT."""
    offset = 0
    code = []
    for raw, instruction in body:
        if raw == b"\x48\x8b\x05" + bytes(4):
            require(instruction.endswith(f" {offset+3:x}: R_X86_64_REX_GOTPCRELX {table}-0x4"),
                    instruction)
            disp = got[table] - (pc + offset + 7)
            raw = raw[:3] + disp.to_bytes(4, "little", signed=True)
            instruction = ""
        code.append((raw, instruction))
        offset += len(raw)
    return relocated_body(code, {symbol(BASE, "C2"): PLT - pc})


def check_code(native, owners):
    source = "#include <new>\n"
    for owner, address in owners.items():
        source += f"""
#include "{owner.replace('::', '/')}.hpp"
static_assert(sizeof({owner}) == 8 && std::is_trivially_destructible_v<{owner}>);
extern "C" void make_{address}(void* p) {{ ::new (p) {owner}; }}
extern "C" void value_{address}(void* p) {{ ::new (p) {owner}(); }}
"""
    code = compile_probe(source, ROOT / "include", compiler="clang++-18", flags=("-fPIC", "-fno-inline"))
    got = {name: int(pc, 16) for pc, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(_ZTV\w+)$", objdump(native.image, "-R"), re.M)}
    with native.image.open("rb") as image:
        for owner, address in owners.items():
            entry = symbol(owner, "C2")
            table = "_ZTV" + entry[2:-4] + "E"
            pc = int(address, 16)
            image.seek(pc)
            size = 15 if owner == BASE else 25
            require(native.raw[address] == [(entry, size)], address)
            require(relocate(code[entry], pc, table, got) == image.read(size), address)
            # Value initialization zeroes the sole word before installing the vptr.
            for caller, prefix in (("make_", b""), ("value_", bytes.fromhex("48c70700000000"))):
                expected = prefix + b"\xe9" + bytes(4)
                require(relocated_body(code[caller + address], {entry: len(expected)}) == expected,
                        f"{address}: changed constructor caller")


def check_objects(native, owners):
    path = native.folder.parent / "graph/slots.tsv"
    require(digest(path) == SLOTS, "wrong vtable index")
    slots = defaultdict(list)
    for r in read_tsv(path):
        if r["owner"] in owners:
            slots[r["owner"]].append(r)
    source = "".join(f'#include "src/{owner.replace("::", "/")}.cpp"\n' for owner in owners)
    source += """
#include "src/XP2/Unimplemented.cpp"
#include "src/GameCore/Cache/System/EventStream/EntryStatus.cpp"
#include <cassert>
#include <cstring>
#include <dlfcn.h>
#include <string_view>
#include <typeinfo>

template<class T>
void check(std::initializer_list<std::string_view> expected) {
    T object;
    const GameCore::Cache::System::EventStream::IComponentManager* base = &object;
    assert(static_cast<const void*>(base) == &object && typeid(*base) == typeid(T));
    // Inspect dispatch targets without executing pending methods.
    const std::byte* table;
    std::memcpy(&table, static_cast<const void*>(base), sizeof(table));
    for (auto prefix : expected) {
        const void* target;
        std::memcpy(&target, table, sizeof(target));
        Dl_info info{};
        assert(dladdr(target, &info) && info.dli_saddr == target && info.dli_sname);
        assert(std::string_view(info.dli_sname).starts_with(prefix));
        table += sizeof(target);
    }
}
int main() {
"""
    exports = set()
    for owner in owners:
        rows = slots[owner]
        require(len(rows) == len(METHODS) and len({r["table"] for r in rows}) == 1, owner)
        targets = []
        for i, (row, method) in enumerate(zip(rows, METHODS)):
            target = owner if method in ("GetName", "GetStatus") else BASE
            prefix = "_ZNK" + symbol(target, "C2")[3:-4] + str(len(method)) + method + "E"
            # The status slot takes an EASTL list reference.
            if method != "GetStatus":
                prefix += "v"
            (name, _), = native.raw[row["target"]]
            require(row["slot"] == hex(i * 8) and row["subobject"] == "0" and row["rtti"] == owner
                    and name.startswith(prefix), f"{owner}: wrong {method} slot")
            exports.add(f"-Wl,--export-dynamic-symbol={prefix}*")
            targets.append(prefix)
        source += f'    check<{owner}>({{{", ".join(map(json.dumps, targets))}}});\n'
    with TemporaryDirectory(dir=ROOT / "target") as tmp:
        binary = Path(tmp) / "objects"
        subprocess.run(["clang++-18", "-std=c++20", *eastl_flags(), "-ffunction-sections",
                        "-Wl,--gc-sections", *sorted(exports), "-I", ROOT / "include",
                        "-I", ROOT, "-x", "c++", "-", "-ldl", "-o", binary],
                       input=source + "}\n", text=True, check=True)
        subprocess.run([binary], check=True)


if __name__ == "__main__":
    native = Native()
    owners = managers(native)
    check_code(native, owners)
    check_objects(native, owners)
    print(f"{len(owners)} implicit constructors, both caller forms and all five dispatch slots passed.")
