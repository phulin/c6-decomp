"""Generate local C++ reference headers, review scaffolds and a method index."""
import argparse
import csv
import hashlib
import json
import re
import subprocess
from collections import Counter, defaultdict
from contextlib import ExitStack
from pathlib import Path

import accessors
from library_symbols import library_owner
import class_assembly as asm
from class_assembly import OUT, GRAPH, read_tsv
from inventory import ROOT, IMAGE, MODULE, lines, require, digest

TOOLS = ROOT / "tools"


def extract():
    flags = subprocess.check_output(
        ["llvm-config-18", "--cxxflags", "--ldflags", "--libs", "--system-libs"], text=True)
    binary = OUT / "class_types"
    subprocess.run(["c++", "-O2", TOOLS / "class_types.cpp", *flags.split(), "-std=c++20",
                    "-o", binary], check=True)
    path = OUT / "types.jsonl"
    with path.with_suffix(".tmp").open("w") as f:
        subprocess.run([binary, IMAGE, "--enums", OUT / "enums.jsonl",
                        "--incomplete", OUT / "incomplete.jsonl"], stdout=f, check=True)
    path.with_suffix(".tmp").replace(path)


def table(stack, name, columns):
    f = stack.enter_context((OUT / (name + ".tsv")).open("w", newline=""))
    writer = csv.writer(f, delimiter="\t", lineterminator="\n")
    writer.writerow(columns.split())
    return writer


def safe_name(name):
    stem = re.sub(r"[^a-zA-Z_0-9]+", "_", name).strip("_")
    if stem != name or len(stem) > 120:
        stem = stem[:100] + "_" + hashlib.sha256(name.encode()).hexdigest()[:16]
    return stem


def path_for(c):
    ns = c["namespace"]
    local = c["name"].removeprefix(ns + "::")
    return Path(*(safe_name(x) for x in ns.split("::")), safe_name(local) + ".hpp")


def escape(s):
    # C++ splices backslash-newline before recognizing comment delimiters.
    return s.replace("\\\n", "\\ \n").replace("*/", "* /").replace("/*", "/ *")


def bindings():
    result = defaultdict(list)
    for path in sorted((ROOT / "docs/functions").glob("*.tsv")):
        for r in read_tsv(path):
            result[int(r["rva"], 16)].append((r["status"], r["implementation"], r["test"], path.name))
    return result


def symbols():
    names = {}
    for row in read_tsv(GRAPH / "symbols.tsv"):
        names.setdefault(int(row["rva"], 16), row["symbol"])
    linkage = defaultdict(set)
    for row in lines("nm", "-n", "--defined-only"):
        parts = row.split(maxsplit=2)
        if len(parts) == 3 and parts[1] in ("T", "t", "W", "w"):
            linkage[parts[2].strip()].add(int(parts[0], 16))
    return names, linkage


def addresses(m, linkage, names):
    # No fuzzy name matching. Distinguish destructor variants and overloads.
    links = list(m.get("linkages", [])) + [m.get("linkage")]
    pcs = list(m.get("rvas", [])) + [m.get("rva")]
    for d in m.get("definitions", []):
        links.append(d.get("linkage"))
        pcs.append(d.get("rva"))
    result = {a for a in pcs if a in names}
    for key in links:
        if key and len(linkage.get(key, ())) == 1:
            result.update(linkage[key])
    return sorted(result)


def dependencies(selected):
    result = defaultdict(list)
    for name in ("direct", "indirect", "virtual", "callbacks", "members"):
        for r in read_tsv(GRAPH / (name + ".tsv")):
            src = int(r["source"], 16)
            if src not in selected:
                continue
            dest = r.get("target") or r.get("external") or r.get("operand", "?")
            kind = r.get("kind", name)
            if name == "indirect":
                kind = "indirect-" + kind
            if name == "virtual":
                kind = "possible-" + r["selection"]
            if name == "callbacks":
                kind = "registration-" + kind
            result[src].append((int(r["site"], 16), kind, dest))
    return result


def status(rows):
    if not rows:
        return "absent"
    return "partial" if any(row[0] == "partial" for row in rows) else "implemented"


def lambda_related(text):
    return bool(re.search(r"\$_[0-9]+|[(<{]lambda(?: at |\(|\b)|<lambda_", text))


def prototype(m, owner):
    # Review text only. Avoid inventing a return type for incomplete declarations.
    decl = m["decl"].strip().removesuffix(";")
    if not m["name"] or m["name"] + "(" not in decl or "= 0" in decl:
        return None
    decl = re.sub(r"^(?:virtual |static |explicit )+", "", decl)
    return decl.replace(m["name"] + "(", owner + "::" + m["name"] + "(", 1)


def templates(c, methods, path, deps):
    base = OUT / "scaffolds" / path
    if not methods:
        # A completed class must not leave the previous run's TODOs behind.
        for suffix in (".cpp.in", ".test.cpp.in"):
            base.with_suffix(suffix).unlink(missing_ok=True)
        return
    base.parent.mkdir(parents=True, exist_ok=True)
    with base.with_suffix(".cpp.in").open("w") as src, base.with_suffix(".test.cpp.in").open("w") as tests:
        src.write("// Review templates. Adapt native types and dependencies to the simulator.\n")
        tests.write("// Supply fixtures and expected state before enabling any test.\n")
        for m, a, state in methods:
            if state == "partial":
                src.write(f"// {a:#x} already partial. Extend the indexed definition.\n")
            else:
                for pc, kind, dst in sorted(deps.get(a, ())):
                    src.write(f"// {pc:#x} {kind} {dst}\n")
                decl = prototype(m, c["name"])
                if decl:
                    src.write(f'// Linux XP2 RVA {a:#x}\n{decl} {{\n    throw "TODO: reconstruct {a:#x}";\n}}\n\n')
                else:
                    src.write(f'// {a:#x} review signature {m["decl"]}\n')
            tests.write(f'\n// {m["decl"]}\nvoid test_{a:#x}() {{\n'
                        '    // Arrange a direct call, including rejected inputs when applicable.\n'
                        '    // Check return, state, ordered effects and RNG seed and count.\n'
                        f'    throw "TODO: verify {a:#x}";\n}}\n')


def emit_accessors(matched):
    # Use isolated owners, never generated writes against live simulator objects.
    entries = []
    rows = sorted(read_tsv(accessors.OUT / "candidates.tsv"), key=lambda r: int(r["rva"], 16))
    for r in rows:
        a = int(r["rva"], 16)
        c = accessors.Candidate(*(r[key] for key in accessors.Candidate._fields))
        if (c.owner, c.method, a) not in matched:
            continue
        owner = safe_name(c.owner)
        if re.fullmatch("[a-zA-Z_]\\w*", c.member):
            entries.append((hex(a), c, (owner, c.member)))
    require(entries, "no verified accessor bindings")
    path = OUT / "scalar_checks.cpp"
    path.write_text(accessors.emit(entries))
    binary = OUT / "scalar_checks"
    subprocess.run(["c++", "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", binary], check=True)
    subprocess.run([binary], check=True)
    return len(entries)


def types():
    with (OUT / "types.jsonl").open() as f:
        for line in f:
            yield json.loads(line)


def orphan_records(stack, records, seen, assembly, names):
    # Include evidence for tracked free functions, closure bodies and unmatched
    # methods without inferring a C++ owner from a demangled spelling.
    table_out = table(stack, "unbound", "rva header line status symbol")
    pending = records.keys() - seen
    for path in (OUT / "reference/unbound").glob("0x*.hpp"):
        if re.fullmatch(r"0x[0-9a-f]+", path.stem) and int(path.stem, 16) not in pending:
            if path.read_text().startswith(f"/* Linux XP2 RVA {path.stem}  "):
                path.unlink()
    for a in sorted(pending):
        state = status(records[a])
        header = Path("reference/unbound") / f"{a:#x}.hpp"
        path = OUT / header
        path.parent.mkdir(parents=True, exist_ok=True)
        evidence = [f"{impl} | {test} | docs/functions/{file}" for _, impl, test, file in records[a]]
        text = "\n".join([names[a], *evidence, assembly.body(a)])
        path.write_text(f"/* Linux XP2 RVA {a:#x}  {state}\n{escape(text)}*/\n")
        table_out.writerow((hex(a), header, 1, state, names[a]))


def render():
    asm.verify()
    names, linkage = symbols()
    records = bindings()
    selected, closures, libraries = set(), set(), set()
    for c in types():
        for m in c["members"]:
            if m["kind"] == "method":
                for a in addresses(m, linkage, names):
                    selected.add(a)
                    if lambda_related(m["decl"]) or lambda_related(names[a]):
                        closures.add(a)
                    if library_owner(names[a]):
                        libraries.add(a)
    skipped = closures | libraries
    require(selected, "no matched method bodies")
    deps = dependencies(selected - skipped)
    counts = Counter(classes=0, distinct_bodies=len(selected), lambda_related=len(closures),
                     library_bodies=len(libraries))
    with (OUT / "enums.jsonl").open() as enums, (OUT / "enums.hpp").open("w") as header:
        header.write("#pragma once\n// Namespace enums. Native typedefs may require adaptation.\n")
        for row in enums:
            enum = json.loads(row)
            header.write(f'namespace {enum["namespace"]} {{ {enum["decl"]} }}\n')
            counts["namespace_enums"] += 1
    paths, matched, seen = set(), set(), set()
    with ExitStack() as stack:
        assembly = asm.Assembly()
        stack.callback(assembly.file.close)
        classes = table(stack, "classes", "owner header kind size file line")
        index = table(stack, "methods", "rva owner method header line status declaration scaffold")
        for c in types():
            path = path_for(c)
            require(path not in paths, f"header collision {path}")
            paths.add(path)
            header = Path("reference") / path
            classes.writerow((c["name"], header, c["kind"], c["size"], c.get("file"), c.get("line")))
            counts["classes"] += 1
            ns = c["namespace"]
            local = c["name"].removeprefix(ns + "::")
            bases = ", ".join(b["decl"] for b in c["bases"])
            out = ["#pragma once", "// Local XP2 reference. Unresolved native types may need adaptation.",
                   f'// {c.get("file")}:{c.get("line")}  size {c["size"]}', ""]
            if ns:
                out.append(f"namespace {ns} {{")
            out.append(f'{c["kind"]} {local}' + (" : " + bases if bases else "") + " {")
            previous = None
            todo = []
            for m in c["members"]:
                kind = m["kind"]
                counts[kind] += 1
                access = m.get("access")
                if access and access != previous:
                    out.append(access + ":")
                    previous = access
                notes = []
                if m.get("offset") is not None:
                    notes.append(f'offset {m["offset"]:#x}')
                if m.get("slot") is not None:
                    notes.append(f'virtual slot {m["slot"]}')
                if m.get("line"):
                    notes.append(f'line {m["line"]}')
                decl = m["decl"].strip()
                if kind == "field" and m["name"].startswith("_vptr"):
                    decl = "// Compiler vptr: " + decl
                line = len(out) + 1
                out.extend(("    " + decl + ("  // " + ", ".join(notes) if notes else "")).splitlines())
                if kind != "method":
                    continue
                addrs = addresses(m, linkage, names)
                if not addrs:
                    counts["no_body"] += 1
                    index.writerow(("", c["name"], m["name"], header, line, "no-body", decl, "skip"))
                    out.append("    // No separate ELF body matched.")
                for a in addrs:
                    matched.add((c["name"], m["name"], a))
                    rows = records.get(a, ())
                    state = status(rows)
                    index.writerow((hex(a), c["name"], m["name"], header, line, state, decl,
                                    "skip" if a in skipped or state == "implemented" else "review"))
                    if a not in seen:
                        counts[state] += 1
                        seen.add(a)
                        if state != "implemented" and a not in skipped:
                            todo.append((m, a, state))
                    out.append(f"    /* Linux XP2 RVA {a:#x}  {state}")
                    for _, impl, test, file in rows:
                        out.extend(escape(f"    {impl} | {test} | docs/functions/{file}").splitlines())
                    out.extend(escape(assembly.body(a)).splitlines())
                    out.append("    */")
            out.append("};")
            if ns:
                out.append(f"}} // namespace {ns}")
            target = OUT / header
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text("\n".join(out) + "\n")
            templates(c, todo, path, deps)
        require(seen == selected, "missing method listings")
        orphan_records(stack, records, seen, assembly, names)
        counts["unbound_records"] = len(records.keys() - seen)
    counts["scalar_checks"] = emit_accessors(matched)
    counts["incomplete"] = len((OUT / "incomplete.jsonl").read_text().splitlines())
    report = dict(counts, sha256=MODULE, types_sha256=digest(OUT / "types.jsonl"))
    (OUT / "summary.json").write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--render-only", action="store_true", help="reuse the local DWARF, listing and scalar indexes")
    p.add_argument("--reference-only", action="store_true", help="skip the simulator layout step")
    args = p.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    if not args.render_only:
        asm.build()
        extract()
        accessors.OUT.mkdir(parents=True, exist_ok=True)
        accessors.scan(set())
    render()
    if not args.reference_only:
        import class_layout
        class_layout.main()


if __name__ == "__main__":
    main()
