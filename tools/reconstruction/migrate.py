"""Transfer audited XP2 definitions and record Clang 6 diagnostics for rejected bodies."""
import argparse
import csv
from bisect import bisect_right
from collections import Counter, defaultdict
from functools import lru_cache
import json
from pathlib import Path
import re
import subprocess
import sys

from check import ROOT, update
from generate import IDENT, Spellings
from port import rows
from progress import original_symbols

BASE = ROOT / "target/reconstruction"
TAG = re.compile(r"// Linux XP2 RVA (0x[0-9a-f]+)")
DIAGNOSTIC = re.compile(r"^(.*\.cpp):(\d+):\d+: (?:(?:fatal )?error: |warning: |note: in instantiation of )(.*)$")
INCLUDE = re.compile(r'^#include "([^"]+\.hpp)"', re.M)


@lru_cache(maxsize=512)
def contents(path):
    return path.read_bytes()


def reserved(root):
    return {rva for f in root.rglob("*") if f.suffix in (".inl", ".cpp", ".hpp")
            for rva in TAG.findall(f.read_text())}


def transplant(row, body):
    """Translate narrow legacy idioms whose native return types are known."""
    n = row["native"]
    a, = row["ast"]
    owner = row["owner"]
    if a["name"] != n["name"] or a["owner"] != owner:
        return None
    if a["kind"] == "method" and a["static"] != n["static"]:
        return None
    if a["body_simulation"]:
        if not owner.startswith("GameCore::AI::") or n["name"] != "InitializeData":
            return None
        match = re.fullmatch(
            r"\{\s*return Simulation::YieldAnalysis::Initialize(Amount)?\("
            r"(\w+),\s*&(\w+)::(\w+)(?:,\s*&\3::(\w+))?\);\s*\}", body)
        if not match or (match[1] and match[5]):
            return None
        simple, args, data, amount, field = match.groups()
        lines = ["{", f"    const GameEffects::ArgumentProcessor processor({args}, {{}});",
                 '    const int amount = processor.GetNumericValue("Amount", 0).AsInt();']
        if simple:
            lines.append("    if (!amount) return nullptr;")
        else:
            lines.extend(['    const auto yield = processor.GetDefinitionIndex(',
                          '        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);',
                          '    if (!amount || yield == UINT32_MAX) return nullptr;'])
        lines.extend([f"    auto* data = new {data}();", f"    data->{amount} = amount;"])
        if not simple:
            lines.append(f"    data->{field or 'm_yield'} = static_cast<YieldTypes>(yield);")
        return "\n".join(lines + ["    return data;", "}"])
    if row.get("signature") != "mismatch":
        return body
    if a["kind"] != "method" or a["params"] or n["params"]:
        return None
    if n["name"] == "GetTypeName" and n["type"] == "const char *" and re.fullmatch(
            r'\{\s*return "[A-Z0-9_]+";\s*\}', body):
        return body
    if n["name"] == "Create" and n["type"] == owner + " *":
        cls = owner.split("::")[-1]
        if re.fullmatch(r"\{\s*return std::make_unique<" + re.escape(cls) + r">\(\);\s*\}", body):
            return "{ return new " + cls + "(); }"


def definition(row, spell, header):
    """Use the native signature and source parameter names referenced in the body."""
    a, = row["ast"]
    m = row["native"]
    name, owner, rva = m["name"], row["owner"], row["rva"]
    if a.get("operation") or a["simulation"]:
        return None
    if a["variadic"] or a["ref"] or a["volatile"] or a["kind"] not in ("method", "ctor", "dtor", "function"):
        return None
    if (owner and not IDENT.fullmatch(owner)) or not re.fullmatch(r"~?\w+|operator(?: new| delete|\[\]|[=+*/!<>-]{1,2})", name):
        return None
    if not m.get("linkage") or m.get("artificial") or not a["body_start_byte"]:
        return None
    if a["file"].split("/")[0] not in {"src", "include"} or a["rva"] != int(rva, 16):
        return None
    source = contents(ROOT / a["file"])
    begin, start, end = a["start_byte"], a["body_start_byte"], a["body_end_byte"]
    if not (0 <= begin < start < end == a["end_byte"] <= len(source)):
        return None
    if rva not in TAG.findall(source[max(0, begin-320):begin].decode(errors="replace")):
        return None
    if a["kind"] in ("ctor", "dtor") and re.match(rb"\s*=\s*default\s*;", source[end:end+32]):
        body = "= default;"
    else:
        body = transplant(row, source[start:end].decode())
        if not body:
            return None
    if (body != "= default;" and not (body.startswith("{") and body.endswith("}"))) or re.search(r"#|\bSimulation\b|std::destroying_delete_t", body):
        return None
    if a["kind"] == "ctor" and body != "= default;":
        prefix = source[begin:start].decode()
        initializer = re.search(r"(?<!:):(?!:)", prefix)
        if initializer:
            body = "\n    " + prefix[initializer.start():].strip() + " " + body
    if any(re.search(r"\[|\(\*", p["type"]) for p in m["params"]):
        return None
    return method_definition(row, body, spell, header)


def method_definition(row, body, spell, header):
    """Keep the source parameter names while restoring the original signature."""
    a, = row["ast"]
    m, owner, name = row["native"], row["owner"], row["native"]["name"]
    args = ", ".join((spell(p["type"]) + " " + q["name"]).strip()
                     for p, q in zip(m["params"], a["params"], strict=True))
    result = spell(m["type"]) + " " if m["type"] else ""
    ns = header.rpartition("/")[0].replace("/", "::")
    relative = owner.removeprefix(ns + "::")
    prefix = "" if a["kind"] == "function" else relative + "::"
    sig = f"{result}{prefix}{name}({args})" + (" const" if m["const"] else "")
    declaration = contents(BASE / "generated/include" / header).decode()
    for field in re.findall(r"GameCore::Optional<[^;]+> (m_\w+);", declaration):
        body = body.replace(field + ".reset()", field + ".Clear()")
        body = body.replace(field + "->c_str()", field + ".Get().c_str()")
    body = body.replace("Database::Null", "Database::ColumnTypes::COLTYPE_NULL")
    return sig + ("" if body.startswith("\n") else " ") + body


def unique_by_address(entries):
    """Discard every candidate for an address with multiple observations."""
    unique = {}
    for addr, entry in entries:
        unique[addr] = entry if addr not in unique else None
    return {addr: entry for addr, entry in unique.items() if entry is not None}


def linkage_at(method, names):
    """The DWARF primary linkage may describe a different destructor entry."""
    choices = set(method.get("linkages", ())) | {method.get("linkage")}
    found = names & choices
    if len(found) == 1:
        return next(iter(found))
    return method.get("linkage") if method.get("linkage") in found else None


def collect(audit, tree, ports, source_ast):
    manual = reserved(ROOT / "src")
    original = original_symbols()
    headers = {r["header"] for r in rows(tree / "declarations.jsonl")}
    homes = {r["name"]: r["header"] for r in rows(tree / "coverage.jsonl") if r["header"]}
    spell = Spellings(list(rows(BASE / "aliases.jsonl")))
    candidates = {}
    for r in rows(ports / "ports.jsonl"):
        if r["status"] != "staged" or r["rva"] in manual:
            continue
        path = ports / r["output"]
        body = contents(path).decode().split("// Linux XP2 RVA " + r["rva"] + "\n", 1)[1].split("\n// Linux XP2 RVA ", 1)[0]
        candidates[r["rva"]] = dict(r, body=body.strip(), evidence="instructions",
                                    header=Path(r["output"]).relative_to("src").with_suffix(".hpp").as_posix())
    for row in rows(audit / "methods.jsonl"):
        rva = row["rva"]
        if not rva or rva in manual or rva in candidates or row["status"] != "implemented":
            continue
        if row["signature"] not in ("exact", "mechanical", "mismatch") or len(row["ast"]) != 1:
            continue
        if len(row["native"]["params"]) != len(row["ast"][0]["params"]):
            continue
        if len(row["records"]) != 1 or row["records"][0]["status"] != "implemented":
            continue
        header = homes.get(row["owner"])
        if header not in headers or f"// XP2 declaration {rva}\n" not in contents(tree / "include" / header).decode():
            continue
        linkage = linkage_at(row["native"], original[rva])
        if not linkage:
            continue
        body = definition(row, spell, header)
        if body:
            path = "src/" + header[:-4] + ".cpp"
            candidates[rva] = dict(rva=rva, owner=row["owner"], method=row["method"], header=header,
                                   linkage=linkage, evidence="source",
                                   source=row["ast"][0]["file"], output=path, body=body, status="staged")
    # Namespace functions are separate DWARF subprograms. Require one
    # implemented record and an unambiguous source definition at the same RVA.
    free = unique_by_address((hex(addr), m) for m in rows(tree / "free-functions.jsonl")
                             if m["header"] for addr in m["rvas"])
    implemented = Counter()
    for path in (ROOT / "docs/functions").glob("*.tsv"):
        with path.open() as stream:
            implemented.update(r["rva"] for r in csv.DictReader(stream, delimiter="\t")
                               if r["status"] == "implemented")
    definitions = unique_by_address((hex(a["rva"]), a) for a in rows(source_ast / "functions.jsonl")
                                    if a["rva"] and a["kind"] == "function")
    for rva, a in definitions.items():
        if rva in manual or rva in candidates or implemented[rva] != 1:
            continue
        f = free.get(rva)
        if not f or a["owner"] != f["namespace"] or a["name"] != f["short_name"]:
            continue
        if f["linkage"] not in original[rva]:
            continue
        if len(a["params"]) != len(f["params"]):
            continue
        row = dict(ast=[a], native=dict(f, name=f["short_name"]), owner=a["owner"], rva=rva)
        body = definition(row, spell, f["header"])
        if body:
            candidates[rva] = dict(rva=rva, owner=row["owner"], method=a["name"], header=f["header"],
                                   linkage=f["linkage"], evidence="source", source=a["file"],
                                   output=(a["file"] if a["file"].startswith("src/GameCore/Definition/Repository/")
                                           else "src/" + f["header"][:-4] + ".cpp"), body=body, status="staged")
    duplicates = Counter(r["linkage"] for r in candidates.values())
    for r in candidates.values():
        if duplicates[r["linkage"]] > 1:
            r.update(status="rejected", reason="shared native symbol")
    return candidates, headers


def emit(out, candidates, headers):
    complete = {}
    for row in rows(BASE / "generated/declarations.jsonl"):
        complete[row["header"]] = {f.replace("::", "/") + ".hpp" for f in row["forward"]
                                   if f.replace("::", "/") + ".hpp" in headers}
    files = defaultdict(list)
    for row in candidates.values():
        if row["status"] == "staged":
            files[row["output"]].append(row)
    locations = {}
    for path, group in sorted(files.items()):
        group.sort(key=lambda r: (r["evidence"], int(r["rva"], 16)))
        header = group[0]["header"]
        ns = header.rpartition("/")[0].replace("/", "::")
        deps = set()
        for row in group:
            if row["evidence"] == "source":
                deps.update(INCLUDE.findall(contents(ROOT / row["source"]).decode()))
        deps.intersection_update(headers)
        for row in group:
            deps.update(row.get("includes", ()))
        text = "\n".join(r["body"] for r in group)
        if path.startswith("src/GameCore/Definition/Repository/"):
            for collection in re.findall(r"GameCore::Definition::(\w+Collection)\b", text):
                deps.update(complete.get("GameCore/Definition/" + collection + ".hpp", ()))
            for template in ("ScalerPropertyBuilder", "CollectionPropertyBuilder",
                             "DefinitionCollection", "DefinitionCollectionWithTypeIndex",
                             "DefinitionReferenceCollection"):
                deps.add(f"GameCore/Definition/{template}.inl")
        if "Definitions::Get" in text:
            deps.add("GameCore/Definitions/Functions.hpp")
        if "MakeHash(" in text:
            deps.add("GameCore/Utilities/Functions.hpp")
        # Destructors and library templates can require complete objects.
        if any(r["evidence"] != "transform" for r in group):
            deps.update(complete.get(header, ()))
        if header.startswith("GameCore/WorldBuilder/"):
            deps.add("GameCore/WorldBuilder/Mod/LocalizationPair.hpp")
            deps.add("GameCore/WorldBuilder/ChangedObjectEntry.hpp")
            deps.add("GameCore/WorldBuilder/ValueChangedEntry.hpp")
        for cls in ("IDatabaseQuery1", "IDatabaseConnection1"):
            if cls in text:
                deps.add(f"Database/{cls}.hpp")
        if header == "GameCore/AI/GlobalAi.hpp":
            deps.add("Database/IDatabaseQuery1.hpp")
        if "GUID" in text:
            deps.update(("Types/guid_t.hpp", "Types/Functions.hpp"))
        if "Context::Allocate(" in text or "Context::Free(" in text:
            deps.add("GameCore/Exports/Context.hpp")
        if "Platform::Malloc(" in text or "Platform::Free(" in text:
            deps.add("Platform/Memory.hpp")
        if "ArgumentProcessor" in text:
            deps.add("GameEffects/ArgumentProcessor.inl")
        if "GetNumericValue(" in text:
            deps.add("FixedPointT.inl")
        if "GetDefinitionIndex(" in text:
            deps.add("GameCore/Definition/DefinitionCollectionWithTypeIndex.inl")
            deps.add("GameCore/Definition/DefinitionCollection.inl")
            for name in re.findall(r"Get(\w+)Definitions\(", text):
                dep = "GameCore/Definition/" + name + ".hpp"
                if dep in headers:
                    deps.add(dep)
        if "GameEffects/TypeInfo.hpp" in deps:
            deps.add("GameEffects/TypeInfoArgument.hpp")
        deps.discard(header)
        lines = [f'#include "{header}"'] + [f'#include "{d}"' for d in sorted(deps)]
        refs = {}
        opened = False
        for r in group:
            if ns and r["evidence"] in {"source", "transform"} and not opened:
                lines.extend(["", f"namespace {ns} {{"])
                opened = True
            lines.append("")
            refs[len(lines)+1] = r["rva"]
            lines.append("// Linux XP2 RVA " + r["rva"])
            lines.extend(r["body"].splitlines())
        if opened:
            lines.extend(["", f"}} // namespace {ns}"])
        file = out / path
        file.parent.mkdir(parents=True, exist_ok=True)
        update(file, "\n".join(lines) + "\n")
        locations[str(file.resolve())] = refs
    update(out / "ports.jsonl", "".join(json.dumps({k:v for k,v in r.items() if k != "body"}, sort_keys=True)
                                          + "\n" for r in candidates.values()))
    return locations


def rejected(log, locations):
    failures = {}
    for line in log.splitlines():
        match = DIAGNOSTIC.match(line)
        if match and match[1] in locations:
            refs = locations[match[1]]
            index = bisect_right(list(refs), int(match[2])) - 1
            if index >= 0:
                failures.setdefault(list(refs.values())[index], match[3])
    return failures



def publish(out, dest):
    """Install only verified, currently listed definitions and preserve existing edits."""
    by_path = defaultdict(list)
    table = dest / "data/ports.tsv"
    previous = []
    if table.exists():
        with table.open() as stream:
            previous = list(csv.DictReader(stream, delimiter="\t"))
    for r in rows(out / "ports.jsonl"):
        if r["status"] == "staged":
            by_path[r["output"]].append(r)
    files = {}
    fields = ("rva", "output", "evidence", "linkage")
    seen = reserved(dest / "src")
    for file, records in by_path.items():
        target = dest / file
        if not target.resolve().is_relative_to((dest / "src").resolve()) or target.suffix != ".cpp":
            raise ValueError(f"invalid destination {file}")
        text = (out / file).read_text()
        addresses = {r["rva"] for r in records}
        markers = [match[1] for line in text.splitlines() if (match := TAG.match(line))]
        if addresses & seen or Counter(markers) != Counter(addresses):
            raise ValueError(f"unexpected or duplicate addresses in {file}")
        seen.update(addresses)
        previous.extend({key:r[key] for key in fields} for r in records)
        if target.exists():
            original = target.read_text()
            prelude, body = text.split("\n\n", 1)
            extra = [line for line in prelude.splitlines() if line not in original.splitlines()]
            text = "\n".join(extra + [original.rstrip(), "", body])
        files[target] = text
    if not files:
        raise ValueError("nothing to install")
    for target, text in files.items():
        target.parent.mkdir(parents=True, exist_ok=True)
        update(target, text)
    table.parent.mkdir(parents=True, exist_ok=True)
    with table.open("w") as stream:
        writer = csv.DictWriter(stream, fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(sorted(previous, key=lambda r: int(r["rva"], 16)))

def migrate(jobs, reuse=False, install=False, owners=None, source_ast=BASE / "source-ast"):
    tree = BASE / "generated"
    out = BASE / ("migration" if owners is None else "filtered")
    out.mkdir(exist_ok=True)
    candidates, headers = collect(BASE / "audit", tree, BASE / "ports", source_ast)
    if owners is not None:
        candidates = {k:r for k,r in candidates.items() if re.match(owners, r["owner"])}
    if reuse:
        if not (out / "ports.jsonl").is_file():
            raise SystemExit(f"Missing previous decisions in {out}, run without --reuse-rejections first")
        for old in rows(out / "ports.jsonl"):
            r = candidates.get(old["rva"])
            if r and old["status"] == "rejected" and r["evidence"] == "source":
                r.update(status="rejected", reason=old["reason"])
    print(f"Checking {len(candidates)} definitions", flush=True)
    for attempt in range(1, 10):
        locations = emit(out, candidates, headers)
        if not locations:
            print("No additional transferable definitions")
            return
        log = out / f"check-{attempt}.log"
        with log.open("w") as stream:
            result = subprocess.run([sys.executable, "-B", Path(__file__).with_name("check.py"),
                                     "--ports", out, "-j", str(jobs)], cwd=ROOT,
                                    stdout=stream, stderr=subprocess.STDOUT)
        if result.returncode == 0:
            if install:
                publish(out, ROOT)
            print(Counter(r["evidence"] if r["status"] == "staged" else r["status"]
                          for r in candidates.values()))
            return
        failures = rejected(log.read_text(), locations)
        if not failures:
            raise SystemExit(f"Cannot attribute compiler errors. See {log}")
        for rva, reason in failures.items():
            if candidates[rva]["evidence"] == "instructions":
                raise SystemExit(f"Verified leaf {rva} failed. See {log}")
            candidates[rva].update(status="rejected", reason=reason)
        print(f"Set aside {len(failures)} definitions for manual porting, see {log}", flush=True)
    raise SystemExit("Multiple rounds of dependent failures. Inspect migration logs.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-j", type=int, default=3)
    parser.add_argument("--reuse-rejections", action="store_true",
                        help="do not retry previously rejected addresses")
    parser.add_argument("--install", action="store_true", help="write accepted definitions to src")
    parser.add_argument("--owners", help="restrict to a native owner regex and stage under filtered/")
    parser.add_argument("--source-ast", type=Path, default=BASE / "source-ast")
    args = parser.parse_args()
    migrate(args.j, args.reuse_rejections, args.install, args.owners, args.source_ast)
