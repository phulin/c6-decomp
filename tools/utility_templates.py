"""Group XP2 utility methods and compare emitted implicit and defaulted callers."""
from collections import defaultdict
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, compile_probe

HEADERS = ("CachedValue", "InitializeOnUse", "AI/BoostSupport", "AI/TriggeredTreeInfo",
           "AI/CitySiteEvaluation", "AI/Lists/Handler")
HANDLER = "GameCore::AI::Lists::Handler<"


def review(native):
    path = native.folder / "types.jsonl"
    require(digest(path) == TYPES, "wrong DWARF cache")
    addresses = {r["rva"] for r in read_tsv(ROOT / "docs/functions/utility_templates.tsv")}
    addresses.update(re.findall(r"// XP2 pending (0x\w+)",
                                (ROOT / "src/GameCore/AI/Lists/Handler.cpp").read_text()))
    groups = defaultdict(list)
    owners = set()
    artificial = set()
    with path.open() as stream:
        for line in stream:
            if not any(module.split("/")[-1] in line for module in (*HEADERS, "NodeVector")):
                continue
            row = json.loads(line)
            name = row["name"]
            if name.split("<")[0] not in {"GameCore::" + m.replace("/", "::")
                                           for m in (*HEADERS, "Pathfinder/NodeVector")}:
                continue
            if name.startswith(HANDLER):
                owners.add(name)
                fields = [m for m in row["members"] if m["kind"] == "field"]
                require([m["offset"] for m in fields] == [0, 8, 16, 24, 32, 80, 128, 176, 224, 272, 320],
                        f"{name}: query/function/value layout")
                require(any(m["decl"].startswith("using LIST = Types::Vector<") for m in row["members"]), name)
            if "NodeVector" in name:
                require(row["size"] == 24 and row["bases"][0]["decl"] == "public Types::LinearAlloc::Default<1, 0>", name)
            for m in row["members"]:
                address = hex(m.get("rva") or 0)
                if address not in addresses:
                    continue
                if m.get("artificial"):
                    artificial.add(address)
                # Strip code locations only. Preserve offsets, constants and virtual slots.
                assembly = tuple(re.sub(r"^(j\w+|call) [0-9a-f]+(?: <.*>)?$", r"\1", ins)
                                 for ins in native.body(address))
                op = m["name"].split("<")[0]
                groups[name.split("<")[0], op, assembly].append(address)
                addresses.remove(address)
    require(not addresses and len(owners) == 8, f"unmatched utilities: {addresses}")
    require(len(artificial) == 21, f"implicit lifetimes: {artificial}")
    for (_, op, body), sites in groups.items():
        if op == "Uninitialize":
            require(len(sites) == 6 and body.count("call") == 2 and body.count("jmp") == 1, sites)
        if op == "GetIndexRow":
            require(len(sites) == 2 and body[-2:] == ("xor esi,esi", "jmp rax"), sites)
    print(f"{sum(map(len, groups.values()))} DWARF addresses in {len(groups)} instruction groups")


def compare(native):
    # Use the same pinned include roots as the offline CMake build.
    ea = native.folder.parent / "ea"
    flags = ("-DEASTL_OPENSOURCE=1", "-DEASTL_DLL=1", "-isystem", ea / "EASTL-3.27.01/include",
             "-isystem", ea / "EABase-0699a15efdfd20b6cecf02153bfa5663decb653c/include/Common",
             "-I", ROOT / "include")
    source = "".join(f'#include "GameCore/{h}.hpp"\n' for h in HEADERS)
    source += "using namespace GameCore; using namespace GameCore::AI;\n"
    for i, value in enumerate(("int", "bool", "c6::FixedPointT<8>", "std::string", "BoostSupport",
                               "TriggeredTreeInfo", "DiplomaticPreference", "CitySiteEvaluation")):
        source += f"using H{i} = Lists::Handler<{value}>; void release{i}(H{i}* p) {{ p->~H{i}(); }}\n"
    source += "using Lazy = InitializeOnUse<int>; void release(Lazy* p) { p->~Lazy(); }\n"
    source += "void site(CitySiteEvaluation* p) { p->~CitySiteEvaluation(); }\n"
    for i, value in enumerate(("CachedValue<c6::FixedPointT<8>>", "BoostSupport", "TriggeredTreeInfo")):
        source += f"""using V{i} = {value};
void copy{i}(V{i}* p, const V{i}& v) {{ new (p) V{i}(v); }}
void move{i}(V{i}* p, V{i}&& v) {{ new (p) V{i}(std::move(v)); }}
void assign{i}(V{i}* p, const V{i}& v) {{ *p = v; }}
"""
        if i:
            source += f"void dispose{i}(V{i}* p) {{ p->~V{i}(); }}\n"
    actual = compile_probe(source, ROOT / "include", flags=flags)
    with TemporaryDirectory(dir=ROOT / "target") as tmp:
        for header in HEADERS:
            name = header.split("/")[-1]
            relative = Path("GameCore") / (header + ".hpp")
            text = (ROOT / "include" / relative).read_text()
            explicit = "" if name == "CachedValue" else f"~{name}() = default;"
            if name in ("CachedValue", "BoostSupport", "TriggeredTreeInfo"):
                explicit += f"""
    {name}(const {name}&) = default;
    {name}({name}&&) = default;
    {name}& operator=(const {name}&) = default;"""
            target = Path(tmp) / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(text.replace("public:", "public:\n    " + explicit, 1))
        expected = compile_probe(source, tmp, flags=flags)
        require(len(actual) >= 21 and actual == expected, "changed caller bytes or relocations")
    print("21 implicit lifetimes matched explicit defaults in emitted callers")


if __name__ == "__main__":
    native = Native()
    review(native)
    compare(native)
