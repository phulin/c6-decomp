"""Stage straight-line stream operators whose field types and offsets agree with XP2."""
import argparse
from collections import defaultdict
import csv
import json
from pathlib import Path
import re
import struct
import subprocess
import sys

from check import ROOT, update
from migrate import publish
from port import Native, QUALIFIED, rows
from progress import IMAGE, sites

BASE = ROOT / "target/reconstruction"


def normalize(name, aliases):
    visited = set()
    while name in aliases and name not in visited:
        visited.add(name)
        name = aliases[name]
    if "String::BasicT<" in name:
        for encoding in ("ASCII", "UTF8", "UTF16", "UTF32", "WIDE_CHAR"):
            token = "String::" + encoding
            name = name.replace(token + ">", aliases.get(token, token) + ">")
    return re.sub(r"([0-9]+)(?:ul|u)(?=[>,])", r"\1", name).replace(" ", "")


def instructions(code, write, constants):
    """Follow pointers to the stream, object, version and return value."""
    reg = {"rdi": ("stream", 0), "rsi": ("object", 0)}
    stack = {}
    saved = []
    calls = []
    if code[-1:] != ("ret",):
        return
    for insn in code[:-1]:
        if insn in ("add rsp,0x8", "sub rsp,0x8"):
            if insn == "add rsp,0x8":
                if not saved or saved.pop() not in ("rax", "local"):
                    return
            else:
                saved.append("local")
        elif m := re.fullmatch(r"push (rax|rbx|r1[2-5]|rbp)", insn):
            saved.append(m[1])
        elif m := re.fullmatch(r"pop (\w+)", insn):
            if not saved or saved.pop() != m[1]:
                return
        elif m := re.fullmatch(r"mov (\w+),(\w+)", insn):
            if m[2] not in reg:
                return
            reg[m[1]] = reg[m[2]]
        elif m := re.fullmatch(r"mov DWORD PTR \[(rsp(?:\+0x\w+)?)\],(0x\w+)", insn):
            stack[m[1]] = int(m[2], 16)
        elif m := re.fullmatch(r"lea rsi,\[(rsp(?:\+0x\w+)?)\]", insn):
            if write and m[1] not in stack:
                return
            reg["rsi"] = ("version", stack.get(m[1]))
        elif m := re.fullmatch(r"lea rsi,\[rip\+0x\w+\] # ([0-9a-f]+) <Serialization::\w+>", insn):
            offset = int(m[1], 16)
            if not write or not 0x2df9fe0 <= offset <= 0x2df9fe0 + 0x1a3836 - 4:
                return
            reg["rsi"] = ("version", struct.unpack_from("<i", constants, offset)[0])
        elif m := re.fullmatch(r"lea (\w+),\[(\w+)\+(0x\w+)\]", insn):
            kind, offset = reg.get(m[2], (None, 0))
            if kind != "object":
                return
            reg[m[1]] = (kind, offset + int(m[3], 16))
        elif m := re.fullmatch(r"add (rbx|rsi|r1[2-5]),(0x\w+)", insn):
            kind, offset = reg.get(m[1], (None, 0))
            if kind != "object":
                return
            reg[m[1]] = (kind, offset + int(m[2], 16))
        elif m := re.fullmatch(r"call \w+ <(.*)@plt>", insn):
            if "rsi" not in reg or "rdi" not in reg:
                return
            calls.append((reg.pop("rdi"), reg.pop("rsi"), m[1]))
            reg.pop("rax", None)
        else:
            return
    if not saved and reg.get("rax") == ("stream", 0) and calls:
        return calls


def field_transfer(kind, target, write, expression):
    """Match the complete demangled XP2 callee, including template arguments."""
    stream = "Serialization::" + ("OStream" if write else "IStream")
    op = "<<" if write else ">>"
    param = kind + ("const&" if write else "&")
    enum = "EnumToStream" if write else "EnumFromStream"
    if target == f"voidSerialization::{enum}<{kind}>({stream}&,{param})":
        return f"{enum}(stream, {expression});"
    outer, _, arguments = kind.partition("<")
    if not arguments.endswith(">"):
        return
    arguments = arguments[:-1]
    if outer == "eastl::vector" and arguments.endswith(",eastl::allocator"):
        arguments = arguments.removesuffix(",eastl::allocator")
    elif outer not in ("FAutoVariable", "RecycledIDContainer", "Types::Vector", "Types::StaticArray",
                       "String::BasicT"):
        return
    namespace = "" if outer == "FAutoVariable" else "Serialization::"
    expected = f"{stream}&{namespace}operator{op}<{arguments}>({stream}&,{param})"
    if target == expected:
        return f"stream {op} {expression};"


def statements(calls, write, owner, fields, aliases):
    stream = "OStream" if write else "IStream"
    op = "<<" if write else ">>"
    method = "Write" if write else "Read"
    qualify = " const" if write else ""
    key = f"Serialization::{stream}"
    if calls == [(("object", 0), ("stream", 0), f"{owner}::{method}({key}&){qualify}")]:
        return [f"value.{method}(stream);"]
    output = []
    for first, (base, offset), target in calls:
        if first != ("stream", 0):
            return
        if base == "version" and not output:
            kind = "unsigned int" if "<unsigned int>" in target else "int"
            if write:
                if offset is None or not 0 <= offset <= 0x7fffffff:
                    return
                output.append(f"const {kind} version = {offset};")
            else:
                output.append(f"{kind} version;")
            expression = "version"
        elif base == "object" and len(fields.get(offset, ())) == 1:
            field, = fields[offset]
            kind = field["type"]
            expression = "value." + field["name"]
        else:
            return
        kind = normalize(kind, aliases)
        if base == "object":
            transfer = field_transfer(kind, normalize(target, {}), write, expression)
            if transfer:
                output.append(transfer)
                continue
        member = f"{key}& {key}::operator{op}<{kind}>({kind}{qualify}&)"
        free = f"Serialization::operator{op}({key}&, {kind}{qualify}&)"
        if normalize(target, {}) not in (normalize(member, {}), normalize(free, {})):
            return
        output.append(f"stream {op} {expression};")
    if output:
        return output


UINT_READ = "call 1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>"
UINT_WRITE = "call 1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>"


def indexed_enum(code, owner, write):
    """Check the getter and its concrete collection before emitting either transfer."""
    if len(code) != (15 if write else 20):
        return
    getter = code[5 if write else 9]
    match = re.fullmatch(r"call [0-9a-f]+ <GameCore::Definitions::Get(\w+)Definitions\(\)@plt>", getter)
    if not match:
        return
    row = match[1]
    definitions = f"GameCore::Definitions::Get{row}Definitions()"
    collection = f"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::{row}>"
    helper = code[9 if write else 12]
    if write:
        target = f"void Serialization::WriteIndexToHash<{collection} >(Serialization::OStream&, unsigned int, {collection} const&)"
        expected = ("push rbp", "push rbx", "push rax", "mov rbx,rdi", "mov ebp,DWORD PTR [rsi]", getter,
                    "mov rdi,rbx", "mov esi,ebp", "mov rdx,rax", helper, "mov rax,rbx", "add rsp,0x8",
                    "pop rbx", "pop rbp", "ret")
        body = [f"WriteIndexToHash(stream, static_cast<unsigned int>(value), {definitions});"]
    else:
        target = f"int Serialization::HashToIndex<{collection} >(unsigned int, {collection} const&)"
        expected = ("push rbp", "push r14", "push rbx", "sub rsp,0x10", "mov r14,rsi", "mov rbx,rdi",
                    "lea rsi,[rsp+0xc]", UINT_READ, "mov ebp,DWORD PTR [rsp+0xc]", getter, "mov edi,ebp",
                    "mov rsi,rax", helper, "mov DWORD PTR [r14],eax", "mov rax,rbx", "add rsp,0x10",
                    "pop rbx", "pop r14", "pop rbp", "ret")
        body = ["unsigned int hash;", "stream >> hash;",
                f"value = static_cast<{owner}>(HashToIndex(hash, {definitions}));"]
    if code == expected and re.fullmatch(r"call [0-9a-f]+ <" + re.escape(target) + "@plt>", helper):
        return body


def enum_body(code, owner, write):
    # XP2 streams signed and unsigned temporaries through distinct overloads.
    if write:
        expected = ("push rbx", "sub rsp,0x10", "mov rbx,rdi", "mov eax,DWORD PTR [rsi]",
                    "mov DWORD PTR [rsp+0xc],eax", "lea rsi,[rsp+0xc]",
                    "call 1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>",
                    "mov rax,rbx", "add rsp,0x10", "pop rbx", "ret")
        if code == expected:
            return ["const int raw = static_cast<int>(value);", "stream << raw;"]
        if code == expected[:6] + (UINT_WRITE,) + expected[7:]:
            return ["const unsigned int raw = static_cast<unsigned int>(value);", "stream << raw;"]
    else:
        expected = ("push r14", "push rbx", "push rax", "mov r14,rsi", "mov rbx,rdi", "lea rsi,[rsp+0x4]",
                    "call 1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>",
                    "mov eax,DWORD PTR [rsp+0x4]", "mov DWORD PTR [r14],eax", "mov rax,rbx",
                    "add rsp,0x8", "pop rbx", "pop r14", "ret")
        if code == expected:
            return ["int raw;", "stream >> raw;", f"value = static_cast<{owner}>(raw);"]

        if code == expected[:6] + (UINT_READ,) + expected[7:]:
            return ["unsigned int raw;", "stream >> raw;", f"value = static_cast<{owner}>(raw);"]
    return indexed_enum(code, owner, write)


def candidates(base, native):
    aliases = {a["name"]: a["type"] for a in rows(base / "aliases.jsonl")}
    # The demangler renders enum arguments numerically.
    for item in rows(base / "enums.jsonl"):
        if item["name"] == "String::Encoding":
            for name, value in re.findall(r"(\w+) = (\d+)", item["decl"]):
                aliases[f"String::{name}"] = f"(String::Encoding){value}"
    tree = base / "generated"
    homes = {r["name"]: r["header"] for r in rows(tree / "coverage.jsonl") if r["header"]}
    direct, shared, _ = sites(ROOT)
    pending = set()
    for path in (ROOT / "docs/functions").glob("*.tsv"):
        with path.open() as f:
            pending.update(r["rva"] for r in csv.DictReader(f, delimiter="\t")
                           if r["status"] == "implemented")
    pending.difference_update(direct, shared)
    members = defaultdict(lambda: defaultdict(list))
    private = defaultdict(set)
    bases = {}
    enums = {r["name"] for r in rows(base / "enums.jsonl") if r.get("size") == 4}
    for item in rows(base / "types.jsonl"):
        if len(item.get("bases", [])) == 1:
            parent = item["bases"][0]
            if parent.get("offset") == 0 and parent.get("access") == "public":
                bases[item["name"]] = parent["name"]
        for field in item["members"]:
            if field["kind"] == "typedef" and field.get("type"):
                aliases.setdefault(item["name"] + "::" + field["name"], field["type"])
            if field.get("access") != "public" and field["kind"] in ("method", "field"):
                private[item["name"]].add(field["name"])
            if (field["kind"] == "field" and "offset" in field and "bit_size" not in field
                    and not field.get("static") and not field.get("artificial")
                    and re.fullmatch(r"\w+", field["name"])):
                members[item["name"]][field["offset"]].append(field)
    for child, parent in bases.items():
        for offset, data in members[parent].items():
            if all(f["name"] not in private[parent] for f in data):
                members[child][offset].extend(data)
    for name in enums:
        path = name.replace("::", "/") + ".hpp"
        if (tree / "include" / path).is_file():
            homes[name] = path
    constants = IMAGE.read_bytes()
    for row in rows(tree / "free-functions.jsonl"):
        if row["header"] != "Serialization/Functions.hpp" or len(row["params"]) != 2:
            continue
        if row["short_name"] not in ("operator<<", "operator>>") or len(row["rvas"]) != 1:
            continue
        addr = hex(row["rvas"][0])
        if addr not in pending or addr not in native.index:
            continue
        if row["linkage"] not in {n for n, size in native.raw[addr] if size}:
            continue
        write = row["short_name"] == "operator<<"
        stream = "OStream" if write else "IStream"
        if row["type"] != f"Serialization::{stream} &" or row["params"][0]["type"] != row["type"]:
            continue
        second = row["params"][1]["type"]
        owner = second.removeprefix("const ").removesuffix(" &")
        arg = ("const " if write else "") + owner + " &"
        if owner.startswith("GameCore::AI::"):
            continue
        if not re.fullmatch(QUALIFIED, owner) or owner not in homes or second != arg:
            continue
        code = native.body(addr)
        if owner in enums:
            body = enum_body(code, owner, write)
        else:
            calls = instructions(code, write, constants)
            if not calls:
                continue
            body = statements(calls, write, owner, members[owner], aliases)
        if not body:
            continue
        if owner.replace("::", "/") + ".hpp" != homes[owner]:
            continue
        friends = sorted(private[owner] & set(re.findall(r"value\.(\w+)", "\n".join(body))))
        # Preserve file-local version objects when XP2 passed their addresses.
        # A stack temporary is a different object, even if its value agrees.
        version = None
        if write and (match := re.search(r"<Serialization::(\w*CurrentVersion)>", " ".join(code))):
            if not body[0].startswith("const ") or body[1] != "stream << version;":
                continue
            version = "static " + body[0].replace(" version =", " " + match[1] + " =")
            body[:2] = [f"stream << {match[1]};"]
        output = "src/Serialization/" + str(Path(homes[owner]).with_suffix(".cpp"))
        signature = f'{stream}& {row["short_name"]}({stream}& stream, {arg[:-2]}& value)'
        yield dict(rva=addr, owner=owner, friends=friends, output=output, header=homes[owner], linkage=row["linkage"],
                   status="staged", evidence="stream", signature=signature, body=body, version=version,
                   archived_enum=any("EnumToStream<FAutoVariable<" in inst for inst in code))


def emit(out, items):
    groups = defaultdict(list)
    for row in items:
        groups[row["output"]].append(row)
    for name, group in groups.items():
        includes = {"Serialization/FieldStreams.inl", *(r["header"] for r in group)}
        if any("EnumToStream(" in line or "EnumFromStream(" in line for row in group for line in row["body"]):
            includes.add("Serialization/Enum.inl")
            if any(row["archived_enum"] for row in group):
                includes.add("FAutoVariableAccess.inl")
        for row in group:
            for getter in re.findall(r"GameCore::Definitions::Get(\w+)Definitions\(\)", " ".join(row["body"])):
                includes.update(("GameCore/Definitions/Functions.hpp", f"GameCore/Definition/{getter}.hpp",
                                 "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"))
        lines = [f'#include "{header}"' for header in sorted(includes)]
        lines.extend(["", "namespace Serialization {"])
        for version in sorted({r["version"] for r in group if r["version"]}):
            lines.extend(["", version])
        for row in sorted(group, key=lambda r: int(r["rva"], 16)):
            lines.extend(["", "// Linux XP2 RVA " + row["rva"], row["signature"] + " {"])
            lines.extend("    " + s for s in row["body"])
            lines.extend(["    return stream;", "}"])
        lines.extend(["", "} // namespace Serialization", ""])
        path = out / name
        path.parent.mkdir(parents=True, exist_ok=True)
        update(path, "\n".join(lines))
    update(out / "ports.jsonl", "".join(json.dumps(item) + "\n" for item in items))


def install(out, dest, items):
    # The standalone comparison needs the version object. When appending
    # to an existing source, share its verified declaration.
    for row in items:
        version = row.get("version")
        target = dest / row["output"]
        if version and target.exists():
            prefix = version.partition(" = ")[0] + " = "
            for line in target.read_text().splitlines():
                if line.startswith(prefix):
                    if line != version:
                        raise ValueError(f"conflicting version in {target}")
                    staged = out / row["output"]
                    update(staged, staged.read_text().replace(version + "\n\n", ""))
    publish(out, dest)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--install", action="store_true")
    p.add_argument("--infer-friends", action="store_true",
                   help="stage required friend declarations for review before regenerating headers")
    p.add_argument("-j", type=int, default=3)
    args = p.parse_args()
    out = BASE / "stream-operators"
    out.mkdir(exist_ok=True)
    items = list(candidates(BASE, Native()))
    print(f"Recovered {len(items)} stream operators", flush=True)
    emit(out, items)
    if args.infer_friends:
        facts = sorted(f'{r["rva"]}\t{r["owner"]}\t{",".join(r["friends"])}\n'
                       for r in items if r["friends"])
        update(out / "friends.tsv", "".join(facts))
        return
    if not items:
        return
    subprocess.run([sys.executable, "-B", Path(__file__).with_name("check.py"),
                    "--ports", out, "-j", str(args.j)], cwd=ROOT, check=True)
    if args.install:
        install(out, ROOT / "native", items)


if __name__ == "__main__":
    main()
