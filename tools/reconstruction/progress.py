"""Reconcile native source coverage and emitted symbols with the XP2 function records."""
import argparse
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from inventory import IMAGE, MODULE, digest
import template_sites

ADDRESS = re.compile(r"^\s*// Linux XP2 RVA (0x[0-9a-f]+)\b")
INSTANTIATION = re.compile(r"template\s+[^<\s]")
FIELDS = ("rva", "output", "evidence", "linkage")


def records(path):
    with path.open() as f:
        yield from csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE)


def function_tables(root):
    """Read the full set of original and supplemental XP2 function notes."""
    folder = root / "docs/functions"
    return sorted(folder.glob("*.tsv")) + sorted((folder / "native").glob("*.tsv"))


def sites(root):
    """Treat related template and direct markers as one covered address.

    A template definition and its explicit instantiation may share an address.
    """
    direct, operations = {}, {}
    instantiated = {}
    for path in sorted((root / "src").rglob("*")):
        if path.suffix not in {".hpp", ".inl", ".cpp"}:
            continue
        lines = path.read_text().splitlines()
        for number, line in enumerate(lines):
            for pattern, index in ((ADDRESS, direct), (template_sites.MARKER, operations)):
                m = pattern.match(line)
                if m:
                    code = next((text for text in lines[number + 1:]
                                 if text and not text.startswith("//")), "")
                    explicit = bool(INSTANTIATION.match(code))
                    if m[1] in index:
                        if pattern is not ADDRESS or instantiated[m[1]] in (None, explicit):
                            raise ValueError(f"duplicate native marker {m[1]} in {path} and {index[m[1]]}")
                        instantiated[m[1]] = None  # A third marker is always a duplicate.
                        if explicit:
                            continue
                    elif pattern is ADDRESS:
                        instantiated[m[1]] = explicit
                    index[m[1]] = str(path.relative_to(root))
    problems = []
    by_file = defaultdict(list)
    for address, path in direct.items():
        by_file[path].append(address)
    singletons = {(op, addr) for op, path in operations.items() for addr in by_file[path]}
    groups = template_sites.bindings(root, problems, singleton_sites=singletons)
    if problems:
        raise ValueError(problems[0])
    unknown = operations.keys() - groups.keys()
    if unknown:
        raise ValueError(f"unknown native operations {sorted(unknown)}")
    shared = {rva: operations[op] for op in operations for rva in groups[op]}
    return direct, shared, len(operations)


def original_symbols():
    if digest(IMAGE) != MODULE:
        raise ValueError("wrong XP2 image")
    original = defaultdict(set)
    for line in subprocess.check_output(["objdump", "-t", IMAGE], text=True).splitlines():
        fields = line.split()
        if len(fields) == 6 and fields[2:4] == ["F", ".text"]:
            original[hex(int(fields[0], 16))].add(fields[5])
    return original


def symbols(archive):
    original = original_symbols()
    strong = Counter()
    weak = set()
    for line in subprocess.check_output(["nm", "-g", "--defined-only", archive], text=True).splitlines():
        fields = line.split()
        if len(fields) == 3:
            if fields[1] == "T":
                strong[fields[2]] += 1
            if fields[1] == "W":
                weak.add(fields[2])
    duplicates = [k for k, n in strong.items() if n > 1]
    if duplicates:
        raise ValueError(f"duplicate strong definition {duplicates[0]}")
    return original, strong.keys(), weak


def destructor_pairs(direct, original, strong):
    # Require a single already tagged definition for the same mangled owner.
    # Demangled destructor names lose the deleting vs. base distinction.
    prefix = re.compile(r"(_ZN\w+)D([012])Ev")
    tags = defaultdict(set)
    for addr in direct:
        for name in original.get(addr, ()):
            m = prefix.fullmatch(name)
            if m and name in strong:
                tags[m[1]].add(addr)
    for addr, names in original.items():
        if addr in direct:
            continue
        owners = {m[1] for name in names if name in strong and (m := prefix.fullmatch(name))}
        if len(owners) != 1:
            continue
        known = tags[next(iter(owners))]
        if len(known) == 1:
            yield addr, next(iter(known))


def annotate(root, direct, original, strong):
    changed = {}
    for addr, tagged in destructor_pairs(direct, original, strong):
        file = root / direct[tagged]
        text = changed[file] if file in changed else file.read_text()
        marker = "// Linux XP2 RVA " + tagged + "\n"
        if text.count(marker) == 1:
            changed[file] = text.replace(marker, marker + "// Linux XP2 RVA " + addr + "\n")
    for file, text in changed.items():
        file.write_text(text)


def register(root, direct, original, strong, install, weak=()):
    """Keep the compiler manifest limited to actually emitted, unambiguous symbols."""
    table = root / "data/ports.tsv"
    rows = {row["rva"]: row for row in records(table)}
    for rva, row in rows.items():
        inline = row["evidence"] in {"inline", "source-inline"}
        marker = str(Path(row["output"]).with_suffix(".inl")) if inline else row["output"]
        if inline and not (root / marker).is_file():
            # When only a consumer emits the symbol, the body still belongs
            # to the generated header it includes, e.g. PlotCoord.hpp.
            owner = Path(direct.get(rva, ""))
            if owner.suffix != ".inl":
                raise ValueError(f"{rva} missing inline body for {row['output']}")
            header = owner.relative_to("src").with_suffix(".hpp")
            if f'#include "{header}"' not in (root / row["output"]).read_text().splitlines():
                raise ValueError(f"{rva} missing inline owner {header} in {row['output']}")
            marker = str(owner)
        if row["evidence"] == "included":
            # A consumer can emit a weak function defined in a separate,
            # explicitly included inline file, e.g. Territory/Instance.inl.
            inline = True
            marker = direct.get(rva, "")
            include = marker.removeprefix("src/")
            if (not marker.startswith("src/") or not marker.endswith(".inl")
                    or f'#include "{include}"' not in (root / row["output"]).read_text().splitlines()):
                raise ValueError(f"{rva} missing direct inline include in {row['output']}")
        if marker != direct.get(rva):
            raise ValueError(f"{rva} marker missing from {row['output']}")
        emitted = weak if inline or row["evidence"] == "defaulted" else strong
        if row["linkage"] not in original[rva] or row["linkage"] not in emitted:
            raise ValueError(f"{rva} has incorrect linkage {row['linkage']}")
    before = len(rows)
    known = {row["linkage"] for row in rows.values()}
    for rva, path in direct.items():
        if rva in rows or not path.endswith(".cpp"):
            continue
        names = original[rva] & strong
        if not names:
            continue
        # Constructor/destructor aliases can share the same native address.
        # Use the base variant if the original also exposes a complete alias.
        if len(names) > 1:
            names = {s for s in names if re.search(r"[CD]2E", s)}
        if len(names) == 1 and names.isdisjoint(known):
            name, = names
            rows[rva] = dict(rva=rva, output=path, evidence="native", linkage=name)
            known.add(name)
    if install:
        with table.open("w") as f:
            w = csv.DictWriter(f, FIELDS, delimiter="\t", lineterminator="\n")
            w.writeheader()
            w.writerows(sorted(rows.values(), key=lambda r: int(r["rva"], 16)))
    return len(rows) - before


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--register", action="store_true", help="record new strong native symbols in data/ports.tsv")
    p.add_argument("--pair-destructors", action="store_true", help="annotate confirmed destructor variants")
    args = p.parse_args()
    base = ROOT / "target/reconstruction"
    out = base / "progress"
    out.mkdir(exist_ok=True)
    direct, shared, operations = sites(ROOT)
    original, strong, weak = symbols(ROOT / "target/cpp/reconstruction/libxp2.a")
    if args.pair_destructors:
        annotate(ROOT, direct, original, strong)
        direct, shared, operations = sites(ROOT)
    added = register(ROOT, direct, original, strong, args.register, weak)
    print(f"{added} new strong symbols " + ("registered" if args.register else "available"))
    catalog = {}
    for path in function_tables(ROOT):
        for row in records(path):
            if row["rva"] in catalog:
                previous = catalog[row["rva"]]
                if previous["status"] != row["status"]:
                    raise ValueError(f"inconsistent function status {row['rva']}")
                row["implementation"] = previous["implementation"] + " | " + row["implementation"]
            catalog[row["rva"]] = row
    remaining = catalog.keys() - direct.keys() - shared.keys()
    reasons = {}
    native_names = defaultdict(set)
    headers = defaultdict(set)
    generated = base / "generated"
    with (generated / "coverage.jsonl").open() as f:
        homes = {r["name"]: r["header"] for r in map(json.loads, f) if r["header"]}
    with (generated / "free-functions.jsonl").open() as f:
        for row in map(json.loads, f):
            for rva in row.get("rvas", ()):
                addr = hex(rva)
                if row["linkage"] in original.get(addr, ()):
                    native_names[addr].add(row["name"])
                    if row["header"]:
                        headers[addr].add(row["header"])
    implicit = defaultdict(set)
    with (base / "native-audit/methods.jsonl").open() as f:
        for line in f:
            r = json.loads(line)
            addr = r["rva"]
            if addr not in catalog:
                continue
            native_names[addr].add(r["owner"] + "::" + r["method"])
            if r["owner"] in homes:
                headers[addr].add(homes[r["owner"]])
            if addr not in remaining:
                continue
            if r["native"].get("artificial"):
                # Only an emitted linkage matching the exact original address
                # and a generated owner can be attributed to an implicit member.
                names = set(r["native"].get("linkages", ())) | {r["native"].get("linkage")}
                if r["owner"] in homes:
                    implicit[addr].update(names & original[addr] & weak)
                reason = "compiler_generated"
            else:
                reason = r["signature"]
            reasons[addr] = reason
    implicit = {a: v for a, v in implicit.items() if v and len(native_names[a]) == 1}
    statuses = Counter()
    counts = Counter()
    with (out / "addresses.tsv").open("w") as all_rows, (out / "remaining.tsv").open("w") as work:
        for stream in (all_rows, work):
            print("rva\tstatus\tsource\tsymbol\tpath\treason\timplementation\tnative\theader\timplicit_linkage", file=stream)
        for addr in sorted(catalog, key=lambda a: int(a, 16)):
            row = catalog[addr]
            state = "direct" if addr in direct else "template" if addr in shared else "remaining"
            symbol = "strong" if original[addr] & strong else "weak" if original[addr] & weak else "absent"
            counts[state, symbol] += 1
            statuses[row["status"]] += 1
            fields = [addr, row["status"], state, symbol, direct.get(addr, shared.get(addr, "")),
                      reasons.get(addr, "no_method" if state == "remaining" else ""), row["implementation"],
                      " | ".join(sorted(native_names[addr])), " | ".join(sorted(headers[addr])),
                      " | ".join(sorted(implicit.get(addr, ())))]
            print(*fields, sep="\t", file=all_rows)
            if state == "remaining":
                print(*fields, sep="\t", file=work)
    summary = dict(records=len(catalog), statuses=statuses, source=len(catalog) - len(remaining),
                   remaining=len(remaining), template_operations=operations,
                   implicit_emitted=len(implicit),
                   markers_outside_catalog=len((direct.keys() | shared.keys()) - catalog.keys()),
                   emitted={k: {s: counts[k, s] for s in ("strong", "weak", "absent")}
                            for k in ("direct", "template", "remaining")},
                   reasons=Counter(reasons.get(a, "no_method") for a in remaining))
    (out / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n")
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
