"""Verify scaffold address coverage against the live C++ checkout.

The generated layout registry identifies addresses that were scaffolded. The
live docs registry keeps those addresses in scope after a scaffold is promoted.
"""
import argparse
import csv
from collections import defaultdict
from pathlib import Path
import re


ADDR = re.compile(r"0x[0-9a-fA-F]+")
MARKERS = {
    "pending": re.compile(r"^\s*//\s*XP2 pending\s+(0x[0-9a-fA-F]+)\b"),
    "test": re.compile(r"^\s*//\s*XP2 test\s+(0x[0-9a-fA-F]+)\b"),
    "declaration": re.compile(r"^\s*//\s*XP2 declaration\s+(0x[0-9a-fA-F]+)\b"),
    "implementation": re.compile(r"^\s*//\s*Linux XP2 RVA\s+(.+?)\s*$"),
}


def read_rows(path):
    if not path.exists():
        return []
    with path.open(newline="", encoding="utf-8") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def module(path, folder):
    rel = path.relative_to(folder).as_posix()
    return rel[:-4] if rel.endswith((".hpp", ".cpp")) else rel


def expected_addresses(root, evidence):
    scaffold, documented = set(), {}
    for path in sorted((evidence / "layout/docs/functions").rglob("*.tsv")):
        for row in read_rows(path):
            if row.get("source_template", "").strip() or row.get("test_template", "").strip():
                scaffold.update(a.lower() for a in ADDR.findall(row.get("rva", "")))
    for path in sorted((root / "docs/functions").glob("*.tsv")):
        for row in read_rows(path):
            if row.get("status", "").strip().lower() in {"implemented", "partial"}:
                for address in ADDR.findall(row.get("rva", "")):
                    key = address.lower()
                    status = row.get("status", "").strip().lower()
                    if status == "partial" or key not in documented:
                        documented[key] = status
    return scaffold, documented


def collect(root):
    found = defaultdict(list)
    for folder_name, suffixes in (("include/c6", {".hpp"}), ("src", {".cpp"}), ("tests", {".cpp"})):
        folder = root / folder_name
        if not folder.exists():
            continue
        for path in sorted(p for p in folder.rglob("*") if p.suffix in suffixes):
            mod = module(path, folder)
            for lineno, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
                roles = ("declaration", "pending") if folder_name == "src" else ("declaration",) if folder_name == "include/c6" else ("test",)
                for role in roles:
                    match = MARKERS[role].match(line)
                    if match:
                        found[match[1].lower()].append((role, folder_name, mod, path.relative_to(root).as_posix(), lineno))
                if folder_name != "tests":
                    match = MARKERS["implementation"].match(line)
                    if match:
                        for address in ADDR.findall(match[1]):
                            found[address.lower()].append(("implementation", folder_name, mod, path.relative_to(root).as_posix(), lineno))
    return found


def audit(root, evidence, output=None):
    root, evidence = Path(root), Path(evidence)
    scaffold, documented = expected_addresses(root, evidence)
    expected, found = scaffold | set(documented), collect(root)
    problems, rows = [], []
    if not scaffold:
        problems.append("missing scaffold evidence, check --evidence")
    for address in sorted(expected, key=lambda x: int(x, 16)):
        entries = found.get(address, [])
        by_role = defaultdict(list)
        for entry in entries:
            by_role[entry[0]].append(entry)
        # An implementation is the final home. A still pending address must
        # retain matching test and declaration markers until it is promoted.
        # Scaffold-only addresses still need all three linked pending markers.
        # A documented implemented/partial row records promotion to a live home.
        pending = address in scaffold and address not in documented
        required = ("pending", "test", "declaration") if pending else ("implementation",)
        missing = [role for role in required if not by_role[role]]
        duplicates = [role for role in required if pending and len(by_role[role]) > 1]
        if missing:
            problems.append(f"{address}: missing {', '.join(missing)}")
        if duplicates:
            problems.append(f"{address}: duplicate {', '.join(duplicates)}")
        if pending and not missing:
            locations = [by_role[r][0] for r in required]
            if len({x[2] for x in locations}) != 1:
                problems.append(f"{address}: pending, test, and declaration modules differ")
        if pending and by_role["implementation"]:
            problems.append(f"{address}: mixed pending/implemented evidence")
        if not pending and (by_role["pending"] or by_role["test"] or by_role["declaration"]):
            problems.append(f"{address}: mixed pending/implemented evidence")
        # Multiple Linux RVA tags are often repeated for declaration/definition
        # or overload records. They are evidence sites, not competing homes.
        home = by_role["implementation"] or by_role["pending"]
        test = by_role["test"]
        declaration = by_role["declaration"]
        def links(entries):
            return " ".join(f"{e[3]}:{e[4]}" for e in entries)
        state = "pending" if pending else documented.get(address, "implemented" if home else "missing")
        rows.append((address, links(home), links(test), links(declaration), state))
    # Markers are authoritative audit signals. Catch stale or misspelled scope
    # changes instead of letting an out-of-inventory marker pass unnoticed.
    marker_roles = {"pending", "test", "declaration"}
    for address, entries in found.items():
        if address not in expected and any(entry[0] in marker_roles for entry in entries):
            problems.append(f"{address}: marker address is outside the expected inventory")
    if output is not None:
        output = Path(output)
        output.parent.mkdir(parents=True, exist_ok=True)
        with output.open("w", newline="", encoding="utf-8") as stream:
            writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
            writer.writerow(("rva", "home", "test", "declaration", "status"))
            writer.writerows(rows)
    return {"expected": len(expected), "pending": sum(r[4] == "pending" for r in rows), "implemented": sum(r[4] == "implemented" for r in rows), "partial": sum(r[4] == "partial" for r in rows), "problems": problems}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1], help="checkout containing docs/functions and C++ trees")
    parser.add_argument("--evidence", type=Path, help="directory containing layout/docs/functions; defaults to ROOT/target/classes")
    args = parser.parse_args()
    from xp2 import evidence as default_evidence
    evidence = args.evidence or default_evidence()
    result = audit(args.root, evidence, args.root / "target/classes/homes.tsv")
    print(f"audited {result['expected']:,} addresses: {result['implemented']:,} implemented, {result['partial']:,} partial, {result['pending']:,} pending, {len(result['problems']):,} problems")
    for problem in result["problems"][:100]:
        print(problem)
    if len(result["problems"]) > 100:
        print(f"... {len(result['problems']) - 100:,} more; see {args.root / 'target/classes/homes.tsv'}")
    raise SystemExit(bool(result["problems"]))


if __name__ == "__main__":
    main()
