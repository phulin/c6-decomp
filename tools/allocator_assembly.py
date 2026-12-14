"""Verify every XP2 GameEffects allocator RVA and the shared C++20 bodies."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import re

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, compare_callers, compile_probe, objdump, require_return

MODULE = "GameEffects/Memory/Allocator"
FAMILY = "GameEffects::Memory::Allocator"
FILE = b"../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
MALLOC = "jmp 1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>"
FREE = "jmp 1ecaec0 <Platform::Free(void*)@plt>"
META = ("mov edx,0x39", "mov ecx,0x33", "mov r8d,0x7ad33f55")
PREFIX = "_ZN11GameEffects6Memory9AllocatorI"
LIFETIMES = {
    "default": r"C2Ev",
    "copy": r"C2ERKS\w*_",
    "convert": r"C2I\w+EERKNS1_IT_EE",
    "destructor": r"D2Ev",
}


def allocation_width(body):
    """Recognize the entire instruction stream. No extra memory accesses or branches."""
    def file_arg(instruction, reg):
        return re.fullmatch(rf"lea {reg},\[rip\+0x[0-9a-f]+\] # 2e16ebe <[^>]+>", instruction)

    require(body and body[-1] == MALLOC, "unexpected allocation target")
    if len(body) == 8 and body[2:5] == META and body[5:7] == ("mov rdi,rsi", "mov rsi,rax"):
        shift = re.fullmatch(r"shl rsi,0x([0-9a-f]+)", body[0])
        require(shift and file_arg(body[1], "rax"), "unknown power-of-two allocation")
        return 1 << int(shift[1], 16)
    require(len(body) in (6, 7) and body[-4:-1] == META and file_arg(body[-5], "rsi"),
            "unexpected allocation arguments")
    if len(body) == 6:
        if scale := re.fullmatch(r"lea rdi,\[rsi\*([48])\+0x0\]", body[0]):
            return int(scale[1])
        multiply = re.fullmatch(r"imul rdi,rsi,0x([0-9a-f]+)", body[0])
        require(multiply, "unknown allocation multiplication")
        return int(multiply[1], 16)
    shift = re.fullmatch(r"shl rsi,0x([0-9a-f]+)", body[0])
    scale = re.fullmatch(r"lea rdi,\[rsi\+rsi\*([248])\]", body[1])
    require(shift and scale, "unknown allocation scale")
    return (1 + int(scale[1])) << int(shift[1], 16)


def verify_imports(native):
    relocations = objdump(native.image, "-R").splitlines()
    for stub, slot, name in [(0x1e125d0, 0x3b2c1d0, "_ZN8Platform6MallocEmPKciii"),
                             (0x1ecaec0, 0x3b88648, "_ZN8Platform4FreeEPv")]:
        code = objdump(native.image, "-d", "-Mintel", f"--start-address={stub}", f"--stop-address={stub+6}")
        require(re.search(rf"jmp\s+QWORD PTR \[rip\+0x\w+\]\s+# {slot:x}\b", code)
                and any(row.split() == [f"{slot:016x}", "R_X86_64_JUMP_SLOT", name] for row in relocations),
                f"unresolved platform import for {name}")
    with native.image.open("rb") as image:
        image.seek(0x2e16ebe)
        require(image.read(len(FILE) + 1) == FILE + b"\0", "bad allocation source argument")


def groups(native):
    expected = {row["rva"] for row in read_tsv(ROOT / "docs/scaffold_inventory.tsv")
                if row["module"] == MODULE}
    sizes = {r["owner"]: r["size"] for r in read_tsv(native.folder / "classes.tsv")}
    methods = [r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in expected]
    require(len(methods) == len(expected) and {r["rva"] for r in methods} == expected,
            "missing or ambiguous allocator ownership")
    result = {}
    for row in methods:
        address = row["rva"]
        require(row["owner"].startswith(FAMILY + "<") and sizes[row["owner"]] == "1",
                f"{address}: owner differs")
        require(len(native.raw[address]) == len(native.symbols[address]) == 1,
                f"{address}: unresolved aliases")
        symbol, _ = native.raw[address][0]
        require(symbol.startswith(PREFIX), f"{address}: unexpected ELF owner")
        method = row["method"].split("<", 1)[0]
        body = native.body(address)
        key = operation = method
        if method in ("Allocator", "~Allocator"):
            variants = native.variant(address)
            matches = [kind for kind, suffix in LIFETIMES.items() if re.search(suffix + "$", symbol)]
            require(len(matches) == 1 and variants == (("D2",) if method == "~Allocator" else ("C2",)),
                    f"{address}: unexpected lifetime ABI")
            key = operation = matches[0]
        elif method == "allocate":
            key = f"allocate-{allocation_width(body)}"
        elif method == "deallocate":
            require(body == ("mov rdi,rsi", FREE), f"{address}: invalid free")
        else:
            require(method in ("construct", "destroy"), f"{address}: unknown method")
            # Keep all offsets, jumps, ownership operations and unwind paths.
            key = method + "-" + sha256("\n".join(body).encode()).hexdigest()[:16]
        result[address] = key, method, operation
    return result


# The reference models just the verified nontrivial, one-byte, empty lifetimes.
# It is independent of the candidate header. Argument passing and return values
# must also agree when the compiler elides every lifetime call.
REFERENCE = """
#include <cstddef>
#include <new>
namespace GameEffects::Memory {
template<class T> class Allocator {
public:
    Allocator() noexcept {}
    Allocator(const Allocator&) noexcept {}
    template<class U> Allocator(const Allocator<U>&) noexcept {}
    ~Allocator() {}
};
}
"""
HEADER = '#include "GameEffects/Memory/Allocator.hpp"\n'
CALLERS = """
using GameEffects::Memory::Allocator;
using A = Allocator<int>;
template class GameEffects::Memory::Allocator<int>;
template A::Allocator(const Allocator<long>&);
extern "C" void sink(A);
extern "C" void pass(A x) { sink(x); }
extern "C" A give(const A& x) { return x; }
extern "C" void init(void* p) { ::new (p) A; }
extern "C" void value_init(void* p) { ::new (p) A(); }
extern "C" void copy_init(void* p, const A& x) { ::new (p) A(x); }
extern "C" void move_init(void* p, A&& x) { ::new (p) A(static_cast<A&&>(x)); }
extern "C" void rebind(void* p, const Allocator<long>& x) { ::new (p) A(x); }
extern "C" void destruct(A* p) { p->~A(); }
"""


def check_lifetimes(include):
    reference = compile_probe(REFERENCE + CALLERS, include)
    actual = compile_probe(HEADER + CALLERS, include)
    probes = ("init", "value_init", "copy_init", "move_init", "rebind", "destruct")
    compare_callers(reference, actual, (*probes, "pass", "give"))
    for name in probes:
        require_return(actual[name], name)
    for kind, suffix in LIFETIMES.items():
        matches = [s for s in actual if s.startswith(PREFIX) and re.search(suffix + "$", s)]
        require(len(matches) == 1, f"{kind}: missing or ambiguous emitted entry")
        base = matches[0]
        complete = base.replace("C2", "C1").replace("D2", "D1")
        for name in (base, complete):
            require(name in actual and name in reference, f"{name}: missing ABI variant")
            require_return(actual[name], name)


def check_memory(widths, include):
    # Compile independent calls with the decoded byte multiplier and arguments.
    # Compare whole sections including the PLT32 and PC32 targets and addends.
    expected = """#include <cstddef>
namespace Platform {
void* Malloc(std::size_t, const char*, int, int, int);
void Free(void*) noexcept;
}
extern "C" void release(void*, void* ptr, std::size_t) { Platform::Free(ptr); }
"""
    actual = HEADER + """
using GameEffects::Memory::Allocator;
extern "C" void release(Allocator<int>* a, int* ptr, std::size_t n) { a->deallocate(ptr, n); }
"""
    for width in sorted(widths):
        expected += f'extern "C" void* alloc_{width}(void*, std::size_t n, const void*) ' \
                    f'{{return Platform::Malloc(n * {width}, "{FILE.decode()}", 57, 51, 0x7ad33f55);}}\n'
        actual += f'extern "C" void* alloc_{width}(Allocator<char[{width}]>* a, std::size_t n, const void* p) ' \
                  f'{{return a->allocate(n, p);}}\n'
    reference = compile_probe(expected, include, literal=FILE)
    candidate = compile_probe(actual, include, literal=FILE)
    compare_callers(reference, candidate, ["release", *(f"alloc_{n}" for n in widths)])


def tables(entries):
    members = defaultdict(list)
    addresses = ["rva\tarchetype"]
    records = ["rva\timplementation\ttest\tstatus\tlimits"]
    for address, (key, method, operation) in sorted(entries.items()):
        members[key, method, operation].append(address)
        addresses.append(f"{address}\t{key}")
        test = {"allocate": "storage", "deallocate": "storage", "construct": "elements",
                "destroy": "elements"}.get(method, "lifetimes")
        limit = {"storage": "Host heap.", "elements": "C++20 forwarding.", "lifetimes": "Return only."}[test]
        records.append(f"{address}\t{FAMILY}::{method}\ttests/{MODULE}.cpp {test}\timplemented\t{limit}")
    archetypes = ["archetype\tfamily\tmethod\tcount\texample\toperation"]
    for (key, method, operation), sites in sorted(members.items()):
        archetypes.append(f"{key}\tAllocator\t{method}\t{len(sites)}\t{sites[0]}\tAllocator.{operation}")
    return {"templates/allocator/addresses.tsv": addresses, "templates/allocator/archetypes.tsv": archetypes,
            "functions/allocator.tsv": records}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="refresh reviewed address tables after checks")
    args = parser.parse_args()
    native = Native()
    verify_imports(native)
    entries = groups(native)
    widths = {int(key.split("-")[1]) for key, method, _ in entries.values() if method == "allocate"}
    check_lifetimes(ROOT / "include")
    check_memory(widths, ROOT / "include")
    for name, lines in tables(entries).items():
        path = ROOT / "docs" / name
        text = "\n".join(lines) + "\n"
        if args.write:
            path.parent.mkdir(exist_ok=True, parents=True)
            path.write_text(text)
        require(path.read_text() == text, f"stale allocator evidence in {name}")
    print(f"Verified {len(entries):,} allocator RVAs, {len(widths)} element widths")
    print(dict(Counter(op for _, _, op in entries.values())))


if __name__ == "__main__":
    main()
