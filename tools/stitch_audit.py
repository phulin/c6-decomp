"""Verify scaffold address coverage against the live C++ checkout.

The generated layout registry identifies addresses that were scaffolded. The
live docs registry keeps those addresses in scope after a scaffold is promoted.
"""
import argparse
import csv
from collections import Counter, defaultdict
from pathlib import Path
import re

from library_symbols import library_owner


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


def resolutions(root, problems):
    """Require one decision for each finding in the original import."""
    docs = root / "docs"
    baseline = read_rows(docs / "scaffold_import.tsv")
    groups = {
        "owners": ({"ambiguous-owner", "split-owner"}, "owner"),
        "tags": ({"multiple-tags"}, "rva"),
        "shared": ({"shared-native-body", "signature"}, "rva"),
        "outside": ({"outside-scaffold"}, "rva"),
    }
    decisions = {}
    for name, (categories, column) in groups.items():
        rows = read_rows(docs / f"scaffold_{name}.tsv")
        original = Counter(r["owner_or_rva"] for r in baseline if r["review"] in categories)
        current = Counter(r[column] for r in rows)
        if original != current or any(count != 1 for count in current.values()):
            problems.append(f"{name}: import decisions differ, missing {list(original-current)[:5]}, "
                            f"unexpected {list(current-original)[:5]}")
        decisions[name] = {r[column]: r for r in rows}
    if len(baseline) != sum(map(len, decisions.values())):
        problems.append("unclassified or duplicate import findings")
    for row in baseline:
        key = row["owner_or_rva"]
        if row["review"] == "outside-scaffold":
            recorded = decisions["outside"].get(key, {}).get("disposition")
            closure = any(marker in row["other_evidence"] for marker in ("::$_", "::{lambda"))
            symbol = row["other_evidence"].partition(" ")[2]
            if library_owner(symbol):
                if recorded != "library":
                    problems.append(f"{key}: library entry must be excluded")
            elif closure != (recorded == "lambda") or recorded == "library":
                problems.append(f"{key}: disposition disagrees with native symbol")
        if row["review"] in {"shared-native-body", "signature"}:
            canonical = decisions["shared"].get(key, {}).get("owner")
            if canonical not in row["other_evidence"].split(" | "):
                problems.append(f"{key}: owner absent from native evidence")
    return decisions


def check_owners(root, evidence, owners, shared, found, problems):
    if not owners:
        return
    from stitch_headers import _classes

    classes = {r["owner"]: r for r in read_rows(evidence / "classes.tsv")}
    methods = read_rows(evidence / "methods.tsv")
    if not methods:
        problems.append("missing native method inventory")
    grouped = defaultdict(dict)
    for name, row in owners.items():
        native = classes.get(name)
        if not native or row["dwarf"] != f"{Path(native['file']).name}:{native['line']}":
            problems.append(f"{name}: DWARF class location differs")
        grouped[row["module"]][name] = row["target"]

    # Check the actual enclosing class even for an owner whose methods have
    # already been promoted. Mask disabled blocks without shifting offsets.
    guard = re.compile(r"^#if 0 // XP2 scaffold\n// ([^\n]+)\n.*?^#endif // XP2 scaffold$", re.M | re.S)
    declarations = {}
    for mod, targets in grouped.items():
        path = root / "include/c6" / (mod + ".hpp")
        if not path.exists():
            problems.append(f"{mod}: missing owner header")
            continue
        text = path.read_text()
        active = guard.sub(lambda m: " " * len(m[0]), text)
        ends = {name: end for name, _, end in _classes(active, str(path))}
        for name, target in targets.items():
            if name != target and target not in ends:
                problems.append(f"{name}: missing simulator class {target} in {mod}")
        for match in guard.finditer(text):
            name = match[1]
            if name not in targets:
                continue
            target = targets[name]
            if target == name and target not in ends:
                if not re.search(r"^(?:class|struct|union) ", match[0], re.M):
                    problems.append(f"{name}: missing native type in {mod}")
            elif target not in ends or ends[target] < match.end() or active[match.end():ends[target]].strip():
                problems.append(f"{name}: declaration outside {target} in {mod}")
            for address in re.findall(r"// XP2 declaration (0x[0-9a-f]+)", match[0]):
                declarations[address] = name

    for row in methods:
        name, address = row["owner"], row["rva"]
        if name not in owners or not address:
            continue
        for role, _, mod, *_ in found.get(address, ()):
            if role != "declaration":
                continue
            # The two internal-linkage sparse tables share a single body.
            canonical = shared.get(address, {}).get("owner", name)
            if mod != owners[name]["module"] or declarations.get(address) != canonical:
                problems.append(f"{address}: expected declaration under {name} in {owners[name]['module']}")


def audit(root, evidence, output=None):
    root, evidence = Path(root), Path(evidence)
    scaffold, documented = expected_addresses(root, evidence)
    problems, rows = [], []
    decisions = resolutions(root, problems)
    for address, row in decisions["outside"].items():
        if row["disposition"] == "scaffold":
            scaffold.add(address)
        elif row["disposition"] not in {"lambda", "library"}:
            problems.append(f"{address}: unknown outside-scaffold disposition")
    expected, found = scaffold | set(documented), collect(root)
    check_owners(root, evidence, decisions["owners"], decisions["shared"], found, problems)
    if not scaffold:
        problems.append("missing scaffold evidence, check --evidence")
    parents = {}
    for address, row in decisions["outside"].items():
        if row["disposition"] != "lambda":
            continue
        path, _, parent = row["home"].partition("#")
        parents[address] = parent
        if address in expected or parent not in expected or not any(
                e[3] == path and e[0] in {"implementation", "pending"} for e in found.get(parent, ())):
            problems.append(f"{address}: missing or invalid lambda parent {row['home']}")
    libraries = {a: row["owner"] for a, row in decisions["outside"].items()
                 if row["disposition"] == "library"}
    if parents or libraries:
        # An RVA in the correct file can still be the wrong overload. The
        # compiler embeds the full enclosing signature in the closure name.
        symbols = defaultdict(set)
        wanted = set(parents) | set(parents.values()) | libraries.keys()
        symbol_file = evidence.parent / "graph/symbols.tsv"
        if not symbol_file.exists():
            problems.append("missing graph symbols for scaffold verification")
        else:
            with symbol_file.open(newline="") as stream:
                for row in csv.DictReader(stream, delimiter="\t"):
                    address = row["rva"]
                    if address in wanted:
                        symbols[address].add(row["symbol"])
                    if address in scaffold and address not in documented and library_owner(row["symbol"]):
                        problems.append(f"{address}: library function in pending scaffold")
            for address, owner in libraries.items():
                if not any(library_owner(name) == owner for name in symbols[address]):
                    problems.append(f"{address}: library owner differs from native symbol")
            for address, parent in parents.items():
                if not any(name + suffix in closure for name in symbols[parent]
                           for closure in symbols[address] for suffix in ("::$_", "::{lambda")):
                    problems.append(f"{address}: lambda parent signature differs at {parent}")
    for address, row in decisions["shared"].items():
        if address not in expected:
            problems.append(f"{address}: missing shared or signature address")
        elif address not in documented and not any(e[0] == "declaration" and e[3] == row["home"]
                                                   for e in found.get(address, ())):
            problems.append(f"{address}: missing canonical declaration in {row['home']}")
        if row["disposition"] == "signature-confirmed" and address not in documented:
            for role, _, _, rel, line in found.get(address, ()):
                if role == "pending":
                    following = (root / rel).read_text().splitlines()[line:line + 1]
                    if not following or following[0].lstrip().startswith("//"):
                        problems.append(f"{address}: missing source signature")
    for address in decisions["tags"].keys() - documented.keys():
        problems.append(f"{address}: no record for repeated implementation tags")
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
        if pending and decisions["outside"].get(address, {}).get("disposition") == "scaffold":
            source = decisions["outside"][address]["home"].partition("#")[0]
            if not any(e[3] == source for e in home):
                problems.append(f"{address}: expected pending source in {source}")
        if address in decisions["tags"]:
            tag = decisions["tags"][address]
            sites = [tag["primary"], *tag["other_sites"].split()]
            if Counter(e[3] for e in home) != Counter(sites):
                problems.append(f"{address}: implementation sites differ from the recorded primary and aliases")
            # Overloads sometimes share the same path and address tag.
            indices = [i for i, e in enumerate(home) if e[3] == tag["primary"]]
            ordinal = tag.get("primary_occurrence", "")
            occurrence = int(ordinal) if ordinal.isdecimal() else 0
            if not 1 <= occurrence <= len(indices):
                problems.append(f"{address}: invalid primary occurrence")
            else:
                home.insert(0, home.pop(indices[occurrence - 1]))
        test = by_role["test"]
        declaration = by_role["declaration"]
        def links(entries):
            return " ".join(f"{e[3]}:{e[4]}" for e in entries)
        state = "pending" if pending else documented.get(address, "implemented" if home else "missing")
        rows.append((address, links(home), links(test), links(declaration), state))
    # Make folded addresses discoverable by xp2.py without counting them as
    # independent function bodies or adding separate skeletons.
    if parents:
        homes = {r[0]: r[1] for r in rows}
        rows.extend((a, homes.get(parent, ""), "", "", "folded") for a, parent in parents.items())
        rows.sort(key=lambda row: int(row[0], 16))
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
            writer.writerow(("rva", "home", "test", "declaration", "status", "parent_rva"))
            writer.writerows((*row, parents.get(row[0], "")) for row in rows)
    counts = Counter(r[4] for r in rows)
    return {"expected": len(expected), "folded": len(parents),
            "decisions": sum(map(len, decisions.values())),
            "pending": counts["pending"], "implemented": counts["implemented"],
            "partial": counts["partial"], "problems": problems}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1], help="checkout containing docs/functions and C++ trees")
    parser.add_argument("--evidence", type=Path, help="directory containing layout/docs/functions; defaults to ROOT/target/classes")
    args = parser.parse_args()
    from xp2 import evidence as default_evidence
    evidence = args.evidence or default_evidence()
    result = audit(args.root, evidence, args.root / "target/classes/homes.tsv")
    print(f"checked {result['decisions']:,} import decisions, {result['folded']:,} folded addresses")
    print(f"audited {result['expected']:,} addresses: {result['implemented']:,} implemented, {result['partial']:,} partial, {result['pending']:,} pending, {len(result['problems']):,} problems")
    for problem in result["problems"][:100]:
        print(problem)
    if len(result["problems"]) > 100:
        print(f"... {len(result['problems']) - 100:,} more; see {args.root / 'target/classes/homes.tsv'}")
    raise SystemExit(bool(result["problems"]))


if __name__ == "__main__":
    main()
