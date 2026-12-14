"""Check XP2 return values, literal bytes and base deal ID writes without constructing pending owners.

Run with python3 -B tools/constant_returns.py after configuring EASTL in target/cpp.
The shared object is only for resolving RIP-relative references during disassembly.
"""
from collections import Counter
import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, eastl_flags, objdump


DECLARATIONS = {
    "GetName": "virtual const char * GetName() const;",
    "GetTypeName": "virtual const char * GetTypeName() const;",
    "GetOperationHash": "static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();",
    "SupportsRemove": "virtual bool SupportsRemove() const;",
    "IsStreamingCollection": "virtual bool IsStreamingCollection() const;",
    "GetItems": "virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);",
    "Remove": "virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);",
}
DEAL = "GameCore::Diplomacy::Deal::Item::Instance"
for name in ("GetSubTypeID", "GetSubTypeNameID", "GetValueTypeID", "GetValueTypeNameID"):
    suffix = " const" if name.startswith("GetSub") else ""
    DECLARATIONS[name] = f"virtual const char * {name}(char * pszBuffer, size_t uiBufferSize){suffix};"


def emitted(path):
    # GNU ld places the loadable sections of this small shared object at their file offsets.
    for section in (".text", ".rodata"):
        row = next(line.split() for line in objdump(path, "-h").splitlines()
                   if line.split()[1:2] == [section])
        require(int(row[3], 16) == int(row[5], 16), section)
    entries = {}
    for line in objdump(path, "-tC").splitlines():
        parts = line.split(maxsplit=5)
        if len(parts) == 6 and parts[2:4] == ["F", ".text"]:
            address, size = int(parts[0], 16), int(parts[4], 16)
            entries[parts[5]] = (address, size)
    return entries


def result(image, address, size, method):
    code = image[address:address + size]
    if method.startswith(("GetSubType", "GetValueType")):
        # XP2 moves RSI to RAX after the conditional store. Clang hoists that
        # move and addresses the same byte through RAX. Both ignore RDX.
        require(code in (bytes.fromhex("48 85 f6 74 03 c6 06 00 48 89 f0 c3"),
                         bytes.fromhex("48 89 f0 48 85 f6 74 03 c6 00 00 c3")), code.hex())
        return "clear first byte if non-null"
    if method in ("GetTypeName", "GetName"):
        require(size == 8 and code[:3] == b"\x48\x8d\x05" and code[-1] == 0xc3, code.hex())
        offset = address + 7 + struct.unpack_from("<i", code, 3)[0]
        require(0 <= offset < len(image), offset)
        return image[offset:image.index(b"\0", offset)]
    if method == "GetOperationHash":
        if code == bytes.fromhex("31 c0 c3"):
            return 0
        require(size == 6 and code[0] == 0xb8 and code[-1] == 0xc3, code.hex())
        return struct.unpack_from("<I", code, 1)[0]
    return {bytes.fromhex("31 c0 c3"): False, bytes.fromhex("b0 01 c3"): True}[code]


def verify():
    native = Native()
    rows = list(read_tsv(ROOT / "docs/functions/constant_returns.tsv"))
    rows += [r for r in read_tsv(ROOT / "docs/functions/deals.tsv")
             if r["rva"] in ("0x2c72520", "0x2c72530", "0x2c72540", "0x2c72550")]
    methods = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv")}
    sources = {"src/GameCore/Diplomacy/Deal/Instance.cpp"}
    for row in rows:
        method = methods[row["rva"]]
        owner, name = method["owner"], method["method"]
        require(method["declaration"] == DECLARATIONS[name], method)
        if owner != DEAL:
            sources.add("src/" + owner.replace("::", "/") + ".cpp")
        local = "c6::deals::Item" if owner == DEAL else owner
        require(row["implementation"] == local + "::" + name, row)

    with TemporaryDirectory() as tmp:
        obj = Path(tmp) / "returns.o"
        so = Path(tmp) / "returns.so"
        run = Path(tmp) / "hashes"
        flags = ["clang++-18", "-std=c++20", "-O2", "-fPIC", "-ffunction-sections", "-fdata-sections",
                 "-Wno-inconsistent-missing-override", "-I.", "-Iinclude", "-Isrc", *eastl_flags()]
        source = "".join(f'#include "{p}"\n' for p in sorted(sources))
        subprocess.run([*flags, "-x", "c++", "-c", "-", "-o", obj], cwd=ROOT,
                       input=source, text=True, check=True)
        subprocess.run(["ld", "-shared", obj, "-o", so], check=True)
        entries = emitted(so)
        compiled = so.read_bytes()
        original = native.image.read_bytes()
        counts = Counter()
        managers = []
        for row in rows:
            a = row["rva"]
            method = methods[a]["method"]
            symbol, = native.symbols[a]
            require(symbol.startswith(methods[a]["owner"] + "::" + method + "("), a)
            local = symbol.replace(DEAL + "::", "c6::deals::Item::").replace("std::__1::", "std::")
            if method == "GetItems" or (method == "Remove" and local not in entries):
                # Reconstructed methods accept simulator objects. Require a unique overload.
                local, = (key for key in entries if key.startswith(row["implementation"] + "("))
            _, size = native.raw[a][0]
            expected = result(original, int(a, 16), size, method)
            actual = result(compiled, *entries[local], method)
            require(actual == expected, f"{a} {local}: {actual!r} != {expected!r}")
            if method == "GetName":
                managers.append((methods[a]["owner"], json.dumps(expected.decode())))
            counts[method] += 1
        subprocess.run([*flags, "tests/GameCore/Unit/Operations/OperationHashes.cpp", obj,
                        "-Wl,--gc-sections", "-o", run], cwd=ROOT, check=True)
        subprocess.run([run], check=True)
        # Exercise virtual dispatch on each available manager, including the
        # terrain manager whose native literal is shared with player diplomacy.
        probe = "".join(f'#include "{owner.replace("::", "/")}.hpp"\n' for owner, _ in managers)
        probe += """
#include <stdexcept>
#include <string_view>

void check(const GameCore::Cache::System::EventStream::IComponentManager& manager,
           std::string_view expected) {
    if (manager.GetName() != expected) throw std::runtime_error(manager.GetName());
}

int main() {
"""
        probe += "".join(f"    check({owner}{{}}, {literal});\n" for owner, literal in managers)
        probe += "}\n"
        subprocess.run([*flags, obj, "src/XP2/Unimplemented.cpp", "-x", "c++", "-",
                        "-Wl,--gc-sections", "-o", run], cwd=ROOT, input=probe, text=True, check=True)
        subprocess.run([run], check=True)
        print(f"{len(rows)} XP2 bodies checked", dict(counts))


if __name__ == "__main__":
    verify()
