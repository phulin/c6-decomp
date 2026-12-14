"""Check GameEffects factory groups against the pinned DWARF and GNU objdump cache."""
from collections import Counter
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, eastl_flags, objdump

INDEX = ROOT / "docs/templates/factories"
FACTORY = re.compile(r"GameEffects::Factories::(\w+Factory)<(GameEffects::\w+::\w+)>")
CLOSURE = "::ExtendArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&) const::{lambda"


def listing(native, address):
    pos, size = native.index[address]
    locations = re.findall(rb"^    0x([0-9a-f]+): ", native.data[pos:pos + size], re.M)
    return dict(zip((x.decode() for x in locations), native.body(address), strict=True))


def normalized(code, product):
    """Keep every instruction, including error cleanup, target names and branch topology."""
    indices = {pc: i for i, pc in enumerate(code)}
    result = []
    for line in code.values():
        if "[rip" in line:
            line = re.sub(r"\[rip[+-]0x\w+\] # \w+ <.*>", "[rip]", line)
        elif branch := re.fullmatch(r"(j\w+) ([0-9a-f]+)", line):
            line = f"{branch[1]} loc_{indices[branch[2]]}"
        else:
            line = re.sub(r"^(call|jmp) [0-9a-f]+ <", r"\1 <", line)
        result.append(line.replace(product, "T"))
    return tuple(result)


def check_success(native, address):
    """At every normal exit AL must be set to true with no alternate path into the epilogue."""
    code = listing(native, address)
    targets = {op.split()[1] for op in code.values() if op.startswith("j")}
    require(targets <= code.keys() and "ret" in code.values(), f"{address}: unresolved exit")
    pcs = list(code)
    for i, pc in enumerate(pcs):
        if code[pc] != "ret":
            continue
        j = i - 1
        while j >= 0 and re.fullmatch(r"pop (rbp|rbx|r1[2-5])|add rsp,0x\w+", code[pcs[j]]):
            j -= 1
        require(j >= 0 and code[pcs[j]] == "mov al,0x1" and targets.isdisjoint(pcs[j+1:i+1]),
                f"{address}: cannot prove success at {pc}")


def literal(code):
    return next(re.search(r"# (\w+) <", op)[1] for op in code if op.startswith("lea ") and "[rip" in op)


def check_abstract_destructors(native):
    """Clang emits one UD2 for each unreachable deleting destructor of an abstract base."""
    classes = {}
    for row in read_tsv(ROOT / "docs/functions/game_effects_factories.tsv"):
        address = row["rva"]
        if native.body(address) != ("ud2",):
            continue
        owner = row["implementation"].split("::")[1]
        symbol = f"_ZN11GameEffects{len(owner)}{owner}D0Ev"
        require(native.raw[address] == [(symbol, 2)], f"{address}: wrong deleting destructor symbol")
        classes[owner] = symbol
    require(len(classes) == 10, "unexpected abstract deleting destructor count")
    source = "".join(f'#include "GameEffects/{name}.cpp"\n' for name in classes)
    with TemporaryDirectory() as directory:
        path = Path(directory) / "abstract.o"
        subprocess.run(["clang++-18", "-std=c++20", "-O2", "-ffunction-sections",
                        *eastl_flags(), "-I", ROOT / "src", "-I", ROOT / "include", "-x", "c++",
                        "-c", "-o", path, "-"], input=source, text=True, check=True)
        assembly = objdump(path, "-drw")
    for symbol in classes.values():
        require(re.search(rf"<{symbol}>:\n\s+0:\s+0f 0b\s+ud2\n(?:\n|$)", assembly),
                f"{symbol}: expected a two-byte trap")


def main():
    native = Native()
    check_abstract_destructors(native)
    symbols = {name: addr for addr, names in native.symbols.items() for name in names
               if name.startswith("GameEffects::")}
    slots = {r["owner"]: r["target"] for r in read_tsv(native.folder.parent / "graph/slots.tsv")
             if r["subobject"] == "0" and r["slot"] == "0x0" and r["owner"].startswith("GameEffects::Effects::")}
    groups = {r["archetype"]: r for r in read_tsv(INDEX / "archetypes.tsv")}
    members = {r["rva"]: r["archetype"] for r in read_tsv(INDEX / "addresses.tsv")}
    reviewed = {}
    shapes = {}

    def verify(address, family, method, product):
        code = listing(native, address)
        key = members[address]
        group = groups[key]
        require((group["family"], group["method"]) == (family, method), f"{address}: wrong group")
        shape = normalized(code, product)
        require(shape == shapes.setdefault(key, shape), f"{address}: unexpected instructions for {key}")
        require(address not in reviewed, f"{address}: duplicate member")
        reviewed[address] = key
        return tuple(code.values())

    for row in read_tsv(native.folder / "methods.tsv"):
        owner = row["owner"]
        match = FACTORY.fullmatch(owner)
        if not match or not row["rva"]:
            continue
        family, product = match.groups()
        address, method = row["rva"], row["method"]
        code = verify(address, family, method, product)
        if method == "GetTypeName" or any("MakeHash(" in op for op in code):
            getter = symbols[product + "::GetTypeName()"]
            require(literal(code) == literal(native.body(getter)), f"{address}: wrong product name")
        if method == "GetTypeInfo":
            getter = symbols[product + "::GetTypeInfo(GameEffects::TypeInfo&)"]
            require((code == ("ret",)) == (native.body(getter) == ("ret",)),
                    f"{address}: inconsistent metadata dispatch")
        if method == "ExtendArguments":
            name = next(op.split("<", 1)[1].removesuffix("@plt>") for op in code if CLOSURE in op)
            require(name.startswith(owner + CLOSURE), f"{address}: wrong predicate")
            verify(symbols[name], family, "MatchesName", product)
        if method == "Create" and "test al,al" not in code:
            if family == "RequirementSetFactory":
                init = symbols["GameEffects::RequirementSets::SimpleRequirementSet::Initialize("
                               "GameEffects::RequirementSetParameters const&)"]
            else:
                init = slots[product]
            if any("::Initialize(" in op for op in code):
                require(any(f"<{name}@plt>" in op for name in native.symbols[init] for op in code),
                        f"{address}: wrong initialization call")
            else:
                require(native.body(init) == ("mov al,0x1", "ret"), f"{address}: elided initialization")
            check_success(native, init)

    require(reviewed == members and shapes.keys() == groups.keys(), "factory coverage changed")
    counts = Counter(reviewed.values())
    for key, row in groups.items():
        require(int(row["count"]) == counts[key] and reviewed[row["example"]] == key,
                f"{key}: inconsistent count or example")
    print(f"{len(reviewed):,} factory addresses match {len(shapes)} GNU objdump groups")


if __name__ == "__main__":
    main()
