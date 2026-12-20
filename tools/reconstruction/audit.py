"""Audit source definitions or generated declarations against pinned DWARF.
'exact' refers to compared facts only. No behavioral or ABI claims.
"""
import argparse
import csv
import json
import re
import sys
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import stitch_audit
import template_sites


def rows(path):
    with path.open() as stream:
        if path.suffix == ".tsv":
            yield from csv.DictReader(stream, delimiter="\t", quoting=csv.QUOTE_NONE)
        else:
            for line in stream:
                yield json.loads(line)


def write(stream, **row):
    print(json.dumps(row, separators=(",", ":")), file=stream)


@lru_cache(65536)
def norm(text):
    # Preserve token boundaries, cv placement and template arguments.
    text = re.sub(r"\b(?:class|struct|enum|union)\s+", "", text)
    return re.sub(r"\s*([*&<>,():\[\]])\s*", r"\1", " ".join(text.split())).removeprefix("::")


def family(name):
    # Hints only. Never infer a specialization from a primary template.
    while True:
        simpler = re.sub(r"<[^<>]*>", "", name)
        if simpler == name:
            return name
        name = simpler


# Global scalar typedefs from XP2 Platform_BaseTypes.h (DWARF aliases.jsonl).
# Keep signedness and platform widths distinct, and leave user namespaces alone.
SCALARS = {"int32": "int", "uint32": "unsigned int", "uint": "unsigned int",
           "int16": "short", "uint16": "unsigned short", "uint8": "unsigned char"}


def fixed_width(text):
    text = re.sub(r"(?<![\w:])(?:std::)?(u?int(?:8|16|32|64))(?:_t)?\b", r"\1", text)
    return SCALARS.get(text, text)


def declaration_type(text, libcxx):
    # Clang retains explicit global qualification after cv and inside templates.
    text = re.sub(r"(^|\bconst\s+|\bvolatile\s+|[<,(]\s*)::", r"\1", text)
    if libcxx:
        text = re.sub(r"(?<![\w:])std::__1::", "std::", text)
    # String_Basic.h:45 DWARF alias and SetRequiredSpawn's demangled parameter
    # both identify the allocator and encoding of this specific specialization.
    return re.sub(r"(?<![\w:])String::BasicT<String::BasicStringAlloc,ASCII>",
                  "String::BasicT<Platform::StaticHeapAllocator<5,0>,String::ASCII>", norm(text))


class DeclarationTypes:
    """Mechanical spelling evidence for generated declarations only."""
    def __init__(self, ast, aliases):
        namespaces = ast / "namespaces.jsonl"
        self.libcxx = namespaces.exists() and any(
            n["name"] == "std::__1" and n["inline"] for n in rows(namespaces))
        targets = defaultdict(set)
        if aliases.exists():
            for a in rows(aliases):
                if "<" in a["name"]:
                    targets[norm(a["name"])].add(a["type"])
        self.aliases = {k: next(iter(v)) for k, v in targets.items() if len(v) == 1}

    def matches(self, expected, actual):
        want = declaration_type(expected, self.libcxx)
        got = declaration_type(actual, self.libcxx)
        if want == got:
            return True
        # Expand only a complete instantiated typedef with its own DWARF row.
        # Keep any outer reference qualifier, including lvalue vs rvalue.
        name = want.rstrip("&")
        target = self.aliases.get(name)
        return bool(target and declaration_type(target, self.libcxx) + want[len(name):] == got)


def add_type(errors, label, expected, actual, spellings=None):
    want, got = norm(expected), norm(actual["type"])
    if want and want == got:
        return
    if want and (want == norm(actual.get("canonical", "")) or fixed_width(want) == fixed_width(got)):
        errors.append("canonical:" + label)
    elif want and spellings and spellings.matches(expected, actual["type"]):
        errors.append("canonical:" + label)
    else:
        errors.append("type:" + label)


def grade(errors):
    if not errors:
        return "exact"
    if all(e.startswith("canonical:") for e in errors):
        return "mechanical"
    return "mismatch"


def signature(owner, member, fn, spellings=None):
    errors = []
    if norm(owner) != norm(fn["owner"]):
        errors.append("owner")
    if norm(member["name"]) != norm(fn["name"]):
        errors.append("method")
    for key in ("static", "const", "virtual", "volatile", "variadic"):
        if member.get(key, False) != fn.get(key):
            errors.append(key)
    ref = re.search(r"(&&?)\s*;?\s*$", member["decl"])
    if (ref[1] if ref else "") != fn.get("ref"):
        errors.append("ref")
    if member["type"]:
        add_type(errors, "result", member["type"],
                 dict(type=fn["result"], canonical=fn.get("canonical_result", "")), spellings)
    elif fn["kind"] != ("dtor" if member["name"].startswith("~") else "ctor"):
        errors.append("special_member")
    if len(member["params"]) != len(fn["params"]):
        errors.append("arity")
    for i, (p, q) in enumerate(zip(member["params"], fn["params"])):
        add_type(errors, f"parameter[{i}]", p["type"], q, spellings)
    return grade(errors), errors


def compare(owner, member, candidates, overloads=False, spellings=None):
    if not candidates:
        return "missing", ["no_ast"], []
    checks = [signature(owner, member, f, spellings) for f in candidates]
    if overloads:
        for result in ("exact", "mechanical"):
            indices = [i for i, (s, _) in enumerate(checks) if s == result]
            if indices:
                candidates = [candidates[i] for i in indices]
                checks = [checks[i] for i in indices]
                break
    if len(candidates) == 1:
        return checks[0][0], checks[0][1], candidates
    return "ambiguous", ["multiple_ast"], candidates


def shape(native, actual):
    errors, layout = [], []
    if native.get("size") is None or actual.get("size") is None or actual["size"] < 0:
        layout.append("unknown:size")
    elif native["size"] != actual["size"]:
        layout.append("size")
    for group in ("bases", "fields"):
        source = native["members" if group == "fields" else group]
        target = actual[group]
        if len(source) != len(target):
            errors.append(group + ":count")
            layout.append("unknown:" + group)
        for i, (p, q) in enumerate(zip(source, target)):
            label = f"{group}[{i}]"
            if group == "fields":
                if p["name"] != q["name"]:
                    errors.append("name:" + label)
                if p.get("bit_size") != q.get("bit_size"):
                    errors.append("width:" + label)
            else:
                if p.get("access") != q.get("access"):
                    errors.append("access:" + label)
                if (" virtual " in p["decl"]) != q.get("virtual"):
                    errors.append("virtual:" + label)
            add_type(errors, label, p["name" if group == "bases" else "type"], q)
            bits = p.get("data_bit_offset")
            if bits is None and "offset" in p and "bit_size" not in p:
                bits = 8 * p["offset"]
            if bits is None or q.get("offset_bits") is None or q["offset_bits"] < 0:
                layout.append("unknown:" + label)
            elif bits != q["offset_bits"]:
                layout.append("offset:" + label)
    state = "exact"
    if layout:
        state = "unverified" if all(e.startswith("unknown:") for e in layout) else "mismatch"
    return grade(errors), state, errors + layout


def synthetic(facts):
    return any(f.get("simulation") or f.get("body_simulation") or
               f.get("owner", "").startswith("Simulation::") for f in facts)


def classes(args, counts):
    groups = defaultdict(list)
    for item in rows(args.ast / "classes.jsonl"):
        groups[norm(item["name"])].append(item)
    statuses = {}
    with (args.out / "classes.jsonl").open("w") as stream:
        for native in rows(args.classes / "types.jsonl"):
            owner = native["name"]
            native["members"] = [m for m in native["members"] if m["kind"] == "field"
                                 and not m["static"] and not m.get("artificial")]
            name = norm(owner)
            candidates = groups.get(name, [])
            if len(candidates) == 1:
                fields, layout, reasons = shape(native, candidates[0])
                state = fields
                if synthetic(candidates):
                    state = "synthetic"
                    reasons.append("simulation_dependency")
                elif "mismatch" in (fields, layout):
                    state = "needs_reconstruction"
                elif layout == "unverified":
                    state = "unverified"
            else:
                fields = layout = state = "ambiguous" if candidates else "missing"
                reasons = ["multiple_ast" if candidates else "no_ast"]
                if not candidates and family(name) in groups:
                    reasons.append("template_family_only")
                    state = "unverified"
            statuses[owner] = state
            counts["classes"][state] += 1
            counts["shape"][fields] += 1
            counts["layout"][layout] += 1
            write(stream, owner=owner, native=native, ast=candidates, shape=fields,
                  layout=layout, classification=state, reasons=reasons)
        extras = groups.keys() - {norm(k) for k in statuses}
        for name in sorted(extras):
            counts["classes"]["ast_only"] += 1
            write(stream, owner=name, native=None, ast=groups[name], shape="unverified",
                  layout="unverified", classification="ast_only", reasons=["no_native_class"])
    return statuses


def native_index(path):
    index = {}
    for c in rows(path / "types.jsonl"):
        for m in c["members"]:
            if m["kind"] != "method":
                continue
            m.pop("definitions", None)
            for addr in m.get("rvas") or [None]:
                key = c["name"], m["name"], str(m.get("line", "")), m["decl"], hex(addr) if addr else ""
                if key in index:
                    raise ValueError(f"duplicate DWARF key {key}")
                index[key] = m
    return index


def sources(root):
    problems = []
    found = stitch_audit.collect(root, problems)
    operations = template_sites.bindings(root, problems)
    sites = {addr: [dict(file=file, line=line) for _, file, line in group["implementation"]]
             for addr, group in found.items() if group["implementation"]}
    return sites, operations, problems


def definitions(ast, operations):
    tagged = defaultdict(list)
    declared = defaultdict(list)
    seen = set()
    bodies = {}
    for f in rows(ast / "functions.jsonl"):
        # In-class bodies and defaulted members also declare the method.
        location = (f["file"], f["start_byte"], f["name"], f["canonical"])
        if location not in seen and Path(f["file"]).suffix in (".hpp", ".h", ".inl"):
            declared[norm(f["owner"]), norm(f["name"])].append(f)
            seen.add(location)
        if f["rva"] is not None:
            tagged[hex(f["rva"])].append(f)
        elif f.get("operation") and f["operation"] != "-":
            # Clang can spell one primary constructor as both Allocator<T>
            # and Allocator<type-parameter-0-0> across translation units.
            # Retain all spellings, but count the source body only once.
            key = (f["file"], f["start_byte"], f.get("end_byte"), f["operation"])
            if key in bodies:
                bodies[key].setdefault("operation_variants", []).append(f)
            else:
                bodies[key] = f
                for addr in operations.get(f["operation"], []):
                    tagged[addr].append(f)
    if (ast / "declarations.jsonl").exists():
        for f in rows(ast / "declarations.jsonl"):
            declared[norm(f["owner"]), norm(f["name"])].append(f)
    return tagged, declared


def records(path):
    data = defaultdict(list)
    for file in sorted(path.glob("*.tsv")):
        for line, r in enumerate(rows(file), 2):
            data[hex(int(r["rva"], 16))].append(dict(r, file=file.name, line=line))
    if not data:
        raise ValueError(f"No function records under {path}")
    return data


def implementations(out, docs, tagged, native, symbols, counts, sites):
    with (out / "implementations.jsonl").open("w") as stream:
        for addr in sorted(docs.keys() | tagged.keys() | sites.keys(), key=lambda a: int(a, 16)):
            methods = native.get(addr, [])
            functions = tagged.get(addr, [])
            source = sites.get(addr, [])
            for record in docs.get(addr, [None]):
                matches = [f for f in functions if record and
                           norm(f["owner"] + "::" + f["name"]) == norm(record["implementation"])]
                reasons = []
                if not source:
                    reasons.append("no_source_marker")
                if not record:
                    reasons.append("no_record")
                if not methods:
                    reasons.append("no_native_method")
                if not functions:
                    reasons.append("no_tagged_definition")
                elif record and not matches:
                    reasons.append("record_name_unmatched")
                if len(matches) > 1 or len(methods) > 1 or (not matches and len(functions) > 1):
                    state = "ambiguous"
                    reasons.append("multiple_candidates")
                elif not functions:
                    state = "missing"
                elif not methods or not record:
                    state = "unverified"
                else:
                    state = methods[0]["classification"]
                    if not matches and state in ("exact", "mechanical"):
                        state = "unverified"
                counts["implementations" if record else "tags_without_record"][state] += 1
                write(stream, rva=addr, record=record, sites=source, ast=functions, native_methods=methods,
                      symbols=symbols.get(addr, []), classification=state, reasons=reasons)


def classify(sig, errors, facts, owner, name, owner_state):
    if sig in ("ambiguous", "compiler_generated", "template_instance"):
        return sig
    if synthetic(facts):
        errors.append("simulation_dependency")
        return "synthetic"
    if sig == "mismatch":
        if any("<" in s for s in (owner, name)) and (
                family(norm(owner)) == family(norm(facts[0]["owner"])) and
                family(norm(name)) == family(norm(facts[0]["name"]))):
            errors.append("template_specialization")
            return "unverified"
        return "needs_reconstruction"
    if sig == "missing":
        return sig
    if owner_state != "exact":
        errors.append("owner:" + owner_state)
        return owner_state if owner_state != "missing" else "unverified"
    return sig


def template_marker(owner, name, marked):
    """A marked family is evidence of coverage only, never signature parity."""
    base = re.sub(r"\(anonymous namespace in [^)]*\)", "(anonymous)", family(owner))
    for cls, method, kind in marked:
        if cls != base:
            continue
        if method == family(name):
            return True
        # Clang spells conversion operators with dependent destination types.
        arg = re.fullmatch(r"[^<>]+<([^<>,]+)>", owner)
        if kind == "conversion" and arg and method.replace("type-parameter-0-0", arg[1]) == name:
            return True
    return False


def audit(args):
    args.out.mkdir(exist_ok=True, parents=True)
    counts = defaultdict(Counter)
    owners = classes(args, counts)
    index = native_index(args.classes)
    sites, operations, problems = ({}, {}, [])
    if not args.declarations_only:
        sites, operations, problems = sources(args.records.resolve().parents[1])
    tagged, declared = definitions(args.ast, operations)
    spellings = None
    primary = defaultdict(set)
    if args.declarations_only:
        aliases = args.aliases or args.classes.parent / "reconstruction/aliases.jsonl"
        spellings = DeclarationTypes(args.ast, aliases)
        for (owner, name), declarations in declared.items():
            for f in declarations:
                for addr in f.get("declaration_rvas", []):
                    primary[hex(addr)].add((family(owner), family(name), f["kind"]))
    docs = records(args.records)
    symbols = defaultdict(list)
    for r in rows(args.graph / "symbols.tsv"):
        symbols[r["rva"]].append(r["symbol"])
    methods = list(rows(args.classes / "methods.tsv"))
    multiplicity = Counter(r["rva"] for r in methods if r["rva"])
    by_addr = defaultdict(list)
    accepted = {"exact"}
    if args.allow_mechanical:
        accepted.add("mechanical")
    failed = {o for o in args.require_owner if owners.get(o) not in accepted}
    with (args.out / "methods.jsonl").open("w") as stream:
        for r in methods:
            owner, name, addr = r["owner"], r["method"], r["rva"]
            m = index.pop((owner, name, r["line"], r["declaration"], addr))
            key = norm(owner), norm(name)
            decl, hints, candidates = compare(owner, m, declared.get(key, []), True, spellings)
            if args.declarations_only and decl not in ("exact", "mechanical"):
                # Implicit special members have no explicit source declaration.
                # Same-name overloads are not conflicting evidence.
                if m.get("artificial"):
                    decl, hints, candidates = "compiler_generated", ["dwarf_artificial"], []
                elif decl == "ambiguous" and addr:
                    marked = [f for f in candidates if int(addr, 16) in f.get("declaration_rvas", [])]
                    if len(marked) == 1:
                        decl, hints, candidates = compare(owner, m, marked, True, spellings)
                        hints.append("overload_by_marker")
                elif decl == "missing":
                    base = family(key[0]), family(key[1])
                    if base != key and template_marker(*key, primary.get(addr, ())):
                        decl, hints = "template_instance", ["template_family_marker_only"]
                    elif base != key:
                        hints.append("template_without_matching_marker" if addr else "template_no_address")
                    elif "(anonymous class in " in owner:
                        hints.append("anonymous_owner")
            check_decl = args.declarations_only or not addr
            if check_decl:
                sig, errors, facts = decl, hints, candidates
            else:
                sig, errors, facts = compare(owner, m, tagged.get(addr, []))
            state = classify(sig, errors, facts, owner, name, owners[owner])
            if not check_decl and multiplicity[addr] > 1:
                state = "ambiguous"
                errors.append("shared_native_address")
            if not check_decl and len(facts) == 1 and facts[0].get("operation"):
                sig = "unverified"
                errors.append("shared_template")
                if state in ("exact", "mechanical", "needs_reconstruction"):
                    state = "unverified"
            if not check_decl and addr not in docs:
                errors.append("no_record")
                if state in ("exact", "mechanical"):
                    state = "unverified"
            if not check_decl and addr in docs and state in ("exact", "mechanical"):
                target = norm(facts[0]["owner"] + "::" + facts[0]["name"])
                if not any(target == norm(record["implementation"]) for record in docs[addr]):
                    errors.append("record_name_unmatched")
                    state = "unverified"
                if not any(site["file"] == facts[0]["file"] for site in sites.get(addr, ())):
                    errors.append("source_marker_unmatched")
                    state = "unverified"
            if owner in args.require_owner and state not in accepted:
                failed.add(owner)
            if addr:
                by_addr[addr].append(dict(owner=owner, method=name, declaration=m["decl"],
                                          signature=sig, classification=state, reasons=errors))
            counts["methods"][state] += 1
            counts["signature"][sig] += 1
            if addr:
                counts["addressed_signature"][sig] += 1
            counts["declarations"][decl] += 1
            counts["addressed" if addr else "no_body"][state] += 1
            write(stream, **r, native=m, ast=facts if not check_decl else [], declarations=candidates,
                  declaration_match=decl, signature=sig, classification=state, reasons=errors,
                  records=docs.get(addr, []), symbols=symbols.get(addr, []))
    if index:
        raise ValueError(f"{len(index)} DWARF methods absent from methods.tsv")
    if not args.declarations_only:
        implementations(args.out, docs, tagged, by_addr, symbols, counts, sites)
    diagnostics = args.ast / "diagnostics.jsonl"
    errors = sum(d["severity"] >= 3 for d in rows(diagnostics)) if diagnostics.exists() else None
    if errors or problems:
        failed.update(args.require_owner)
    summary = dict(counts, ast_errors=errors, native_addresses=len(by_addr), record_addresses=len(docs),
                   tagged_addresses=len(tagged), failed_owners=sorted(failed),
                   source_addresses=len(sites), marker_problems=problems,
                   source_without_ast=len(sites.keys() - tagged.keys()),
                   declarations_only=args.declarations_only, behavior="not assessed")
    (args.out / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n")
    return summary


def parser():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--ast", type=Path, required=True)
    p.add_argument("--aliases", type=Path, help="DWARF aliases.jsonl for generated declarations")
    p.add_argument("--classes", type=Path, default=ROOT / "target/classes")
    p.add_argument("--graph", type=Path, default=ROOT / "target/graph")
    p.add_argument("--records", type=Path, default=ROOT / "docs/functions")
    p.add_argument("--out", type=Path, default=ROOT / "target/reconstruction/audit")
    p.add_argument("--require-owner", action="append", default=[])
    p.add_argument("--allow-mechanical", action="store_true")
    p.add_argument("--declarations-only", action="store_true")
    return p


if __name__ == "__main__":
    result = audit(parser().parse_args())
    print(json.dumps(result, indent=2, sort_keys=True))
    raise SystemExit(bool(result["failed_owners"]))
