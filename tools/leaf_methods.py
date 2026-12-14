"""Generate reviewed XP2 member functions and check their emitted instructions."""
import argparse
from collections import Counter
import json
import re
import subprocess

from class_assembly import read_tsv
from inventory import ROOT, digest, require
from special_members import Native, compile_probe

RECORDS = ROOT / "docs/functions/leaf_methods.tsv"
# Local type homes for methods that never use the receiver.
LOCAL = {
    "GameEffects/Effects/Production": "c6::production_modifiers",
    "GameEffects/Effects/Combat": "c6::combat",
    "GameEffects/Effects/Research": "c6::research_effects",
    "GameEffects/Effects/Attachment": "c6::modifiers",
    "GameEffects/Modifiers/DynamicModifier": "c6::modifiers",
    "GameCore/Game/StartingGrants": "c6::initialization",
    "GameCore/Barbarian/Manager": "c6",
    "GameCore/Map/Instance": "c6::map",
    "GameCore/Map/Region/RegionSplitter": "c6::regions",
    "GameCore/Rules/Appeal/Instance": "c6::appeal",
    "GameCore/Player/Religion": "c6::religion",
}
RENAMED = {
    "GameCore::Unit::Instance": "StartingUnit",
    "GameCore::FreeCities::Instance": "FreeCity",
    "GameCore::City::Religion": "CityReligion",
}
MEMORY = re.compile(r"(?:BYTE|DWORD|QWORD) PTR \[rdi(?:\+(0x[0-9a-f]+))?\]")
CONSTANTS = {
    ("void", ("ret",)): "",
    ("bool", ("xor eax,eax", "ret")): "return false;",
    ("bool", ("mov al,0x1", "ret")): "return true;",
    ("int", ("xor eax,eax", "ret")): "return 0;",
}


def dwarf(native, selected):
    folder = native.folder
    require(digest(folder / "types.jsonl") == json.loads(
        (folder / "summary.json").read_text())["types_sha256"], "stale DWARF types")
    with (folder / "enums.jsonl").open() as stream:
        enums = {e["name"] for e in map(json.loads, stream) if e["size"] == 4}
    entries = {}
    with (folder / "types.jsonl").open() as stream:
        for owner in map(json.loads, stream):
            for m in owner["members"]:
                if m["kind"] != "method":
                    continue
                for a in map(hex, m.get("rvas", [])):
                    if a not in selected:
                        continue
                    require(a not in entries and len(native.raw[a]) == len(native.symbols[a]) == 1, a)
                    linkage, size = native.raw[a][0]
                    require(any(d["rva"] == int(a, 16) and d["linkage"] == linkage
                                for d in m["definitions"]), a)
                    require(native.symbols[a][0].startswith(owner["name"] + "::" + m["name"] + "(")
                            and not m["static"] and not m["volatile"] and m["type"]
                            and re.fullmatch(r"\w+", m["name"]), a)
                    entries[a] = owner, m, linkage, size
    require(entries.keys() == selected, selected - entries.keys())
    return entries, enums


def translate(owner, method, code, enums):
    result, params = method["type"], method["params"]
    if (result, code) in CONSTANTS:
        return CONSTANTS[result, code], None
    if len(code) != 2 or code[1] != "ret" or not (mem := MEMORY.search(code[0])):
        return
    offset = int(mem[1] or "0", 16)
    matches = [m for m in owner["members"] if m["kind"] == "field"
               and not m["static"] and m.get("offset") == offset]
    if len(matches) != 1:
        return
    field, = matches
    t, name = field["type"], field["name"]
    if field["decl"] != f"{t} {name};":
        return
    if t == "bool":
        op, width, read, write = "mov", "BYTE", "al", "sil"
    elif t in {"int", "uint", "unsigned int"} or t in enums:
        op, width, read, write = "mov", "DWORD", "eax", "esi"
    elif t == "float":
        op, width, read, write = "movss", "DWORD", "xmm0", "xmm0"
    elif re.fullmatch(r"(?:const )?\w+(?:::\w+)* \*", t):
        op, width, read, write = "mov", "QWORD", "rax", "rsi"
    else:
        return
    where = f"{width} PTR [rdi" + (f"+{offset:#x}" if offset else "") + "]"
    if (not params and method["const"] and (t == result or t.endswith(" *") and result == "const " + t)
            and code[0] == f"{op} {read},{where}"):
        return f"return {name};", field
    if (result == "void" and len(params) == 1 and params[0]["type"] == t and params[0]["name"]
            and not method["const"] and code[0] == f"{op} {where},{write}"):
        return f"this->{name} = {params[0]['name']};", field


def local(text):
    return re.sub(r"\buint\b", "unsigned int", text.replace("std::__1::", "std::"))


def verify(probe, checks):
    # Compile the exact tagged definitions against their production headers. Offset probes
    # use the C++ layout only to validate emitted displacements, never for simulation.
    emitted = compile_probe(probe, ROOT / "include", compiler="clang++-18",
                            flags=("-fno-access-control", "-Wno-invalid-offsetof",
                                   "-Wno-inconsistent-missing-override"))
    names = subprocess.check_output(["c++filt"], input="\n".join(emitted), text=True).splitlines()
    demangled = dict(zip(emitted, names, strict=True))
    used = set()
    for a, linkage, impl, method, field, expected in checks:
        if impl.startswith("c6::"):
            matches = [sym for sym, name in demangled.items() if name.startswith(impl + "(")]
            if method["name"] == "GetMetaDataValue":
                numeric = method["params"][-1]["type"] == "GameCore::FixedPoint &"
                matches = [s for s in matches if ("GameCore::FixedPoint&" in demangled[s]) == numeric]
            linkage, = matches
        elif method["params"]:
            # The simulator uses aliases for these existing parameter types.
            alias = {
                "const GameCore::AI::Economic &": "c6::ai_cities::EconomicAI const&",
                "const GameCore::AI::Religious &": "c6::religion::ReligiousAI const&",
                "const GameCore::Map::Plot::Instance *": "c6::plot_views::Instance const*",
                "GameCore::City::Instance *": "c6::found_city::Record*",
                "const GameEffects::PlayerReference &": "GameEffects::PlayerReference const&, int",
            }.get(method["params"][0]["type"])
            if alias:
                linkage, = [s for s, name in demangled.items() if name == f"{impl}({alias})"]
        require(linkage in emitted and linkage not in used, a)
        used.add(linkage)
        actual = tuple(op for _, op in emitted[linkage])
        if field:
            offset = b"".join(raw for raw, _ in emitted["offset_" + a])
            require(offset == b"\x31\xc0\xc3" or len(offset) == 6 and offset[0] == 184
                    and offset[-1] == 195, a)
            local_offset = int.from_bytes(offset[1:-1], "little") if len(offset) == 6 else 0
            memory = "[rdi" + (f"+{local_offset:#x}" if local_offset else "") + "]"
            # Only AL carries a bool result. Clang may zero the high bits too.
            if method["type"] == "bool" and actual[0].startswith("movzx eax,BYTE PTR "):
                actual = (actual[0].replace("movzx eax,", "mov al,"), *actual[1:])
            expected = (re.sub(r"\[rdi[^]]*\]", memory, expected[0]), "ret")
        require(actual == expected, f"{a} {impl}: {actual} != {expected}")


def generate(add):
    previous = {r["rva"] for r in read_tsv(RECORDS)} if RECORDS.exists() else set()
    selected = previous | add
    homes = {r["rva"]: r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv")}
    native = Native()
    entries, enums = dwarf(native, selected)
    edits, checks, includes, probe = {}, [], set(), []
    counts = Counter()
    records = ["rva\timplementation\ttest\tstatus\tlimits\n"]

    def edit(path, pattern, replacement):
        text = edits.setdefault(path, path.read_text())
        require(len(re.findall(pattern, text, re.M)) == 1, f"{a} {path}: unmatched scaffold")
        edits[path] = re.sub(pattern, lambda _: replacement, text, flags=re.M)

    for a in sorted(selected):
        owner, method, linkage, size = entries[a]
        code = native.body(a)
        translated = translate(owner, method, code, enums)
        if not translated:
            require(a not in previous, a)
            print("Skipped", a, native.symbols[a][0])
            continue
        pos, length = native.index[a]
        listing = native.data[pos:pos + length].decode()
        require(listing.splitlines()[-1].strip() == f"{int(a, 16) + size - 1:#x}: ret", a)
        statement, field = translated
        if field:
            counts["get" if method["const"] else "set"] += 1
        else:
            counts["constant" if statement else "empty"] += 1
        module = homes[a]
        namespace = LOCAL.get(module, owner["namespace"])
        cls = RENAMED.get(owner["name"], owner["short_name"])
        require((module in LOCAL and not field) or module == owner["name"].replace("::", "/"), a)
        impl = f"{namespace}::{cls}::{method['name']}"
        header = ROOT / f"include/{module}.hpp"
        source = ROOT / f"src/{module}.cpp"
        test = ROOT / f"tests/{module}.cpp"
        decl = local(method["decl"]).removeprefix("virtual ").removesuffix(";")
        signature = decl.replace(method["name"] + "(", cls + "::" + method["name"] + "(", 1)
        head = signature
        if not field:
            for param in method["params"]:
                if param["name"]:
                    head = re.sub(r" " + param["name"] + r"(?=[,)])", "", head)
        body = head + (" { " + statement + " }" if statement else " {}")
        tagged = f"// Linux XP2 RVA {a}\n{body}\n"
        if a in previous:
            require(source.read_text().count(tagged) == 1, f"{a}: definition differs")
        else:
            old = f"// XP2 pending {a}\n{signature} {{\n    /* XP2 assembly\n{listing}    */\n"
            edit(source, "^" + re.escape(old) + rf"    (?:::)?xp2::unimplemented\({a}\);\n\}}\n", tagged)
            edit(header, rf"^    // XP2 declaration {a}\n(?:    // DWARF: [^\n]+\n)?"
                 + rf"(?=    (?:virtual )?{re.escape(decl)};\n)", "")
            edit(test, rf"^// XP2 test {a} {owner['short_name']}::{method['name']}\n", "")
        if field:
            require(local(field["decl"]) in header.read_text(), f"{a}: field declaration differs")
        includes.add(f'#include "{module}.hpp"\n')
        probe.append(f"namespace {namespace} {{ {body} }}\n")
        if field:
            probe.append(f'extern "C" unsigned offset_{a}() {{ return __builtin_offsetof('
                         f'{owner["name"]}, {field["name"]}); }}\n')
            limit = f"Direct {field['name']} at XP2 +{field['offset']:#x}. Local layout checked separately."
        else:
            limit = "No state access. Dispatch and caller behavior outside this check."
        records.append(f"{a}\t{impl}\ttools/leaf_methods.py verify\timplemented\t{limit}\n")
        checks.append((a, linkage, impl, method, field, code))
    verify("".join(sorted(includes) + probe), checks)
    if add:
        for path, text in edits.items():
            path.write_text(text.rstrip() + "\n" if path.parent.is_relative_to(ROOT / "tests") else text)
        RECORDS.write_text("".join(records))
    else:
        require(RECORDS.read_text() == "".join(records), "stale records")
    print("Checked", len(checks), counts)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--add", nargs="+", default=[], help="reviewed pending XP2 method RVAs")
    generate(set(parser.parse_args().add))
