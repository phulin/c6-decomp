"""Compare real GameEffects product metadata with the pinned XP2 instruction streams."""
import argparse
import os
import re
import struct
import subprocess
import uuid
from pathlib import Path
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, eastl_flags

RECORDS = ROOT / "docs/functions/effect_metadata.tsv"
SIGNATURES = {"GetTypeName": "static const char * GetTypeName();",
              "GetTypeInfo": "static void GetTypeInfo(GameEffects::TypeInfo & info);"}


def literal(image, op):
    # The pinned ELF maps .rodata at its file offset.
    offset = int(re.search(r" # ([0-9a-f]+) <", op)[1], 16)
    require(0x2df9fe0 <= offset < 0x2f9d816, f"not in XP2 .rodata: {op}")
    return image[offset:image.index(b"\0", offset, 0x2f9d816)].decode()


def calls(image, code):
    """Follow the receiver and literal registers through the straight-line builder calls."""
    regs = {"rdi": "TypeInfo"}
    stack = []
    for index, op in enumerate(code):
        if op.startswith("push "):
            stack.append(op[5:])
        elif op.startswith("pop ") or op == "add rsp,0x8":
            reg = op[4:] if op.startswith("pop ") else "rax"
            require(stack.pop() == reg, op)
            regs.pop(reg, None)
        elif op == "mov rbx,rdi" or re.fullmatch(r"mov rdi,(rbx|rax)|mov rsi,r1[245]", op):
            dst, src = op[4:].split(",")
            regs[dst] = regs[src]
        elif op == "xor esi,esi":
            regs["rsi"] = None
        elif match := re.fullmatch(r"lea (rsi|r1[245]),\[rip\+0x\w+\] # .*", op):
            regs[match[1]] = literal(image, op)
        elif match := re.fullmatch(r"(call|jmp) \w+ <(?:GameEffects::TypeInfo& )?GameEffects::"
                                   r"(TypeInfo(?:Argument)?)::(\w+)(?:<(GameEffects::\w+)>)?"
                                   r"\((char const\*)?\)@plt>", op):
            branch, owner, method, interface, param = match.groups()
            require(regs.pop("rdi") == owner and (branch == "jmp") == (index == len(code) - 1), op)
            value = regs["rsi"] if param else interface
            yield owner, method, value
            regs.pop("rsi", None)
            regs["rax"] = "TypeInfoArgument" if method == "Argument" else owner
        else:
            require(op == "ret" and index == len(code) - 1, op)
    require(not stack and (code[-1] == "ret" or code[-1].startswith("jmp ")), "invalid metadata exit")


def decode(native, image, row):
    address, owner, method = row["rva"], row["owner"], row["method"]
    require(re.fullmatch(r"GameEffects::(Effects|Collections|Requirements|RequirementSets)::\w+", owner)
            and row["declaration"] == SIGNATURES[method], str(row))
    params = "()" if method == "GetTypeName" else "(GameEffects::TypeInfo&)"
    require(native.symbols[address] == [owner + "::" + method + params], address)
    code = native.body(address)
    if method == "GetTypeName":
        require(len(code) == 2 and re.fullmatch(r"lea rax,\[rip\+0x\w+\] # .*", code[0])
                and code[1] == "ret", address)
        return literal(image, code[0])
    return list(calls(image, code))


def guid(native, address):
    code = native.body(address)
    require(len(code) == 3 and code[-1] == "ret", address)
    words = [int(re.fullmatch(f"movabs {reg},0x([0-9a-f]+)", op)[1], 16)
             for reg, op in zip(("rax", "rdx"), code)]
    return "{" + str(uuid.UUID(bytes_le=struct.pack("<QQ", *words))).upper() + "}"


def expected(native, interfaces, actions, prefill):
    fields = ("CommonName", "Description", "Tag", "GameCapability", "ContextInterface", "SubjectInterface")
    arg_fields = ("CommonName", "Description", "ArgumentType", "DefaultValue", "MinValue", "MaxValue", "DatabaseKind")
    info = dict.fromkeys(fields, "old" if prefill else "")
    arguments = {"Amount": {"DefaultValue": "old"}} if prefill else {}
    for owner, method, value in actions:
        if owner == "TypeInfoArgument":
            argument[method] = "1" if method == "IsRequired" else value or ""
        elif method == "Argument":
            argument = arguments.setdefault(value, {})
        elif method in ("CommonName", "Description"):
            info[method] = value or ""
        else:
            if method.endswith("Interface"):
                value = guid(native, interfaces[value])
            info[method] += ("," if info[method] else "") + value
    result = list(info.values())
    for name, arg in arguments.items():
        result.extend([name, *(arg.get(key, "") for key in arg_fields), arg.get("IsRequired", "0")])
    return result


def verify(native, image, rows, library):
    modules = {r["rva"]: r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv")}
    interfaces = {r["owner"]: r["rva"] for r in read_tsv(native.folder / "methods.tsv")
                  if r["method"] == "GetInterfaceTypeId" and r["owner"].startswith("GameEffects::")}
    headers = sorted({modules[a] for a in rows})
    source = [f'#include "{module}.hpp"' for module in headers]
    source.extend(['#include "effect_metadata_test.cpp"', 'int main() {'])
    results = []
    for address, row in rows.items():
        name = row["owner"] + "::" + row["method"]
        value = decode(native, image, row)
        if row["method"] == "GetTypeName":
            source.append(f'CheckName("{address}", {name}());')
            results.append([address, value])
        else:
            source.append(f'CheckInfo("{address}", &{name});')
            for prefill in (False, True):
                results.append([address, *expected(native, interfaces, value, prefill)])
    source.append("}")
    with TemporaryDirectory(dir=ROOT / "target") as work:
        path = Path(work) / "products"
        eastl = library.with_name("libEASTL.a")
        dependencies = [eastl, "-l:libsqlite3.so.0"] if eastl.exists() else []
        subprocess.run(["clang++-18", "-std=c++20", "-I", ROOT / "tools", "-I", ROOT / "include",
                        *eastl_flags(), "-x", "c++", "-", "-x", "none", library, *dependencies, "-Wl,--gc-sections", "-o", path],
                       input="\n".join(source), text=True, check=True)
        lines = subprocess.check_output([path], text=True).splitlines()
    for wanted, line in zip(results, lines, strict=True):
        require(line.split("\t") == wanted, f"expected {wanted}, got {line!r}")
    print(f"Matched {len(rows)} product methods across {len(lines)} direct calls")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    build = ROOT / os.environ.get("C6_BUILD", "target/cpp")
    parser.add_argument("library", type=Path, nargs="?", default=build / "libc6.a")
    args = parser.parse_args()
    native = Native()
    records = {r["rva"]: r["implementation"] for r in read_tsv(RECORDS)}
    rows = {r["rva"]: r for r in read_tsv(native.folder / "methods.tsv") if r["rva"] in records}
    require(len(records) == 2044 and records == {a: r["owner"] + "::" + r["method"] for a, r in rows.items()},
            "metadata record mismatch")
    verify(native, native.image.read_bytes(), rows, args.library)


if __name__ == "__main__":
    main()
