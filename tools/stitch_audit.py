"""Audit the live C++ tree and classify every address in the XP2 image."""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re

import classification
import template_sites
from class_assembly import read_tsv
from inventory import ROOT, require
from library_symbols import library_owner
from xp2 import evidence as default_evidence

MARKER = re.compile(r"^\s*//\s*(XP2 (pending|test|declaration)|Linux XP2 RVA)\s+(.+)")
ROLES = {"include": ("declaration", "implementation"),
         "src": ("pending", "implementation"), "tests": ("test",)}


def read_rows(path):
    return list(read_tsv(path)) if path.exists() else []


def expected_addresses(root, problems):
    scaffold, documented = {}, {}
    for row in read_rows(root / "docs/scaffold_inventory.tsv"):
        address = row["rva"]
        if address in scaffold or not row["module"]:
            problems.append(f"{address}: duplicate or incomplete inventory entry")
        scaffold[address] = row["module"]
    for path in sorted((root / "docs/functions").glob("*.tsv")):
        for row in read_tsv(path):
            address = row["rva"].lower()
            status = row["status"]
            if status not in ("implemented", "partial"):
                problems.append(f"{address}: invalid status in {path}")
            if documented.get(address) != "partial":
                documented[address] = status
    return scaffold, documented


def collect(root, problems):
    found = defaultdict(lambda: defaultdict(list))
    sites = defaultdict(list)
    for folder_name, roles in ROLES.items():
        folder = root / folder_name
        for path in sorted(folder.rglob("*.hpp" if folder_name == "include" else "*.cpp")):
            rel = path.relative_to(root).as_posix()
            mod = path.relative_to(folder).with_suffix("").as_posix()
            text = path.read_text()
            if re.search(r"^\s*#\s*if\s+0\b", text, re.M) and ("// XP2 " in text or "// Linux XP2 " in text):
                problems.append(f"{rel}: disabled guard in tagged file")
            for line, content in enumerate(text.splitlines(), 1):
                if "XP2 " not in content:
                    continue
                if entry := template_sites.MARKER.match(content):
                    if "implementation" not in roles or entry[1] == "-":
                        problems.append(f"{rel}:{line}: invalid template marker")
                    sites[entry[1]].append((mod, rel, line))
                    continue
                match = MARKER.match(content)
                if not match or (match[2] and not match[3].startswith("0x")):
                    continue
                role = match[2] or "implementation"
                if role == "declaration" and not re.fullmatch(
                        r"0x[0-9a-fA-F]+(?:\s+\([^()\n]*\))?", match[3].strip()):
                    problems.append(f"{rel}:{line}: invalid declaration marker")
                    continue
                addresses = re.findall(r"0x[0-9a-fA-F]+", match[3])
                if role not in roles or not addresses:
                    problems.append(f"{rel}:{line}: invalid {role} marker")
                if role != "implementation":
                    addresses = addresses[:1]
                for address in addresses:
                    found[address.lower()][role].append((mod, rel, line))
    template_sites.expand(root, sites, found, problems)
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


def check_owners(root, evidence, owners, scaffold, documented, problems):
    # Source and test modules retain their inventory paths. A declaration may
    # move to the native owner's header independently of those two files.
    splits = {}
    for row in read_rows(root / "docs/scaffold_declarations.tsv"):
        key = row["module"], row["owner"]
        if key in splits or not row["header"]:
            problems.append(f"{key}: duplicate or incomplete declaration mapping")
        splits[key] = row["header"]
    headers = scaffold.copy()
    used = set()
    classes = {r["owner"]: r for r in read_rows(evidence / "classes.tsv")}
    modules = defaultdict(set)
    targets = defaultdict(dict)
    methods = evidence / "methods.tsv"
    if (owners or splits) and not methods.is_file():
        problems.append("missing method evidence for scaffold ownership")
    for method in read_tsv(methods) if methods.is_file() else ():
        address = method["rva"]
        if address in scaffold:
            name = method["owner"]
            modules[name].add(scaffold[address])
            key = scaffold[address], name
            if key in splits:
                headers[address] = splits[key]
                used.add(key)
            if name in owners and address not in documented:
                targets[scaffold[address]][address] = owners[name]["target"].split("::")[-1]
    for key in sorted(splits.keys() - used):
        problems.append(f"{key}: declaration mapping without scaffold method")
    for name, row in owners.items():
        native = classes.get(name)
        if not native or row["dwarf"] != f"{Path(native['file']).name}:{native['line']}":
            problems.append(f"{name}: DWARF class location differs")
        if modules[name] != set(row["module"].split()):
            problems.append(f"{name}: declaration module differs from ownership table")

    # For split native classes, require the selected simulator type in
    # the header and its qualifier in each pending definition.
    by_header = defaultdict(set)
    for names in targets.values():
        for address, name in names.items():
            by_header[headers[address]].add(name)
    for module, names in by_header.items():
        header = root / "include" / (module + ".hpp")
        if not header.exists():
            problems.append(f"{module}: missing owner header")
            continue
        declarations = set(re.findall(r"\b(?:struct|class|union)\s+(?:\w+::)*(\w+)", header.read_text()))
        for name in names - declarations:
            problems.append(f"{module}: missing owner class {name}")
    for module, names in targets.items():
        source = root / "src" / (module + ".cpp")
        if not source.exists():
            problems.append(f"{module}: missing owner source")
            continue
        markers = []
        for line in source.read_text().splitlines():
            if line.startswith("// XP2 pending "):
                markers.append(line.split()[3])
                continue
            for address in markers:
                name = names.get(address)
                if name and not re.search(r"\b" + re.escape(name) + r"(?:<|::)", line):
                    problems.append(f"{address}: missing definition on {name}")
            markers.clear()
    return headers


def primary(address, home, tag, problems):
    sites = [tag["primary"], *tag["other_sites"].split()]
    if Counter(e[1] for e in home) != Counter(sites):
        problems.append(f"{address}: implementation sites differ from the recorded primary and aliases")
    indices = [i for i, e in enumerate(home) if e[1] == tag["primary"]]
    ordinal = tag.get("primary_occurrence", "")
    occurrence = int(ordinal) if ordinal.isdecimal() else 0
    if not 1 <= occurrence <= len(indices):
        problems.append(f"{address}: invalid primary occurrence")
    else:
        home.insert(0, home.pop(indices[occurrence - 1]))


def links(entries):
    return " ".join(f"{path}:{line}" for _, path, line in entries)


def audit(root, evidence, output=None):
    root, evidence = Path(root), Path(evidence)
    problems, homes, parents = [], {}, {}
    scaffold, documented = expected_addresses(root, problems)
    expected = scaffold.keys() | documented.keys()
    decisions = resolutions(root, problems)
    headers = check_owners(root, evidence, decisions["owners"], scaffold, documented, problems)
    symbols = classification.symbols(evidence.parent / "graph/symbols.tsv")
    found = collect(root, problems)
    for address in (expected | decisions["outside"].keys()) - symbols.keys():
        problems.append(f"{address}: missing native symbol")
    for address in decisions["tags"].keys() - documented.keys():
        problems.append(f"{address}: no record for repeated implementation tags")
    for address in sorted(expected, key=lambda a: int(a, 16)):
        entries = found[address]
        pending = address not in documented
        roles = ("pending", "test") if pending else ("implementation",)
        for role in roles:
            if not entries[role]:
                problems.append(f"{address}: missing {role}")
            elif len(entries[role]) > 1 and (pending or address not in decisions["tags"]):
                problems.append(f"{address}: duplicate {role}")
            if pending and any(e[0] != scaffold[address] for e in entries[role]):
                problems.append(f"{address}: {role} outside expected module {scaffold[address]}")

        declarations = entries["declaration"]
        if pending and not declarations:
            problems.append(f"{address}: missing declaration")
        if len(declarations) > 1:
            problems.append(f"{address}: duplicate declaration")
        if declarations:
            if address not in scaffold:
                problems.append(f"{address}: declaration without original scaffold")
            elif any(e[0] != headers[address] for e in declarations):
                problems.append(f"{address}: declaration outside expected module {headers[address]}")

        mixed_roles = ("implementation",) if pending else ("pending", "test")
        if any(entries[role] for role in mixed_roles):
            problems.append(f"{address}: mixed pending/implemented evidence")
        if pending and any(library_owner(name) for _, name in symbols.get(address, ())):
            problems.append(f"{address}: library function in pending scaffold")
        home = entries["pending"] if pending else entries["implementation"]
        if address in decisions["tags"]:
            primary(address, home, decisions["tags"][address], problems)
        homes[address] = (links(home), links(entries["test"]), links(entries["declaration"]),
                          documented.get(address, "pending"))

    for address, row in decisions["shared"].items():
        role = "implementation" if address in documented else "declaration"
        if not any(e[1] == row["home"] for e in found[address][role]):
            problems.append(f"{address}: missing canonical site in {row['home']}")
    for address, row in decisions["outside"].items():
        disposition = row["disposition"]
        names = symbols.get(address, ())
        if disposition == "library":
            if address in expected or not any(library_owner(n) == row["owner"] for _, n in names):
                problems.append(f"{address}: inconsistent library owner")
        elif disposition == "scaffold":
            role = "implementation" if address in documented else "pending"
            if not any(e[1] == row["home"] for e in found[address][role]):
                problems.append(f"{address}: missing site in {row['home']}")
        elif disposition == "lambda":
            path, _, parent = row["home"].partition("#")
            parents[address] = parent
            if address in expected or parent not in expected or not any(
                    e[1] == path for role in ("implementation", "pending") for e in found[parent][role]):
                problems.append(f"{address}: missing or invalid lambda parent {row['home']}")
            if not any(name + suffix in closure for _, name in symbols.get(parent, ())
                       for _, closure in names for suffix in ("::$_", "::{lambda")):
                problems.append(f"{address}: lambda parent signature differs at {parent}")
        else:
            problems.append(f"{address}: unknown outside-scaffold disposition")

    for address, entries in found.items():
        if address not in expected and (address not in parents or any(
                entries[k] for k in entries.keys() - {"implementation"})):
            problems.append(f"{address}: marker outside the expected inventory")

    if output is not None and not problems:
        def indexed_sites():
            for address in symbols:
                if address in homes:
                    yield (address, *homes[address], "")
                elif address in parents:
                    parent = parents[address]
                    yield (address, homes[parent][0], "", "", "out-of-scope", parent)
        classification.write(output, "rva home test declaration status parent_rva", indexed_sites())
        counts = classification.inventory(symbols, homes, parents, root / "target/graph/classification.tsv")
    else:
        counts = Counter()
    return {"expected": len(expected), "folded": len(parents), "counts": counts,
            "decisions": sum(map(len, decisions.values())),
            "pending": len(expected - documented.keys()), "problems": problems}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT, help="checkout containing docs/functions and C++ trees")
    parser.add_argument("--evidence", type=Path, help="directory containing the DWARF class and method indexes")
    parser.add_argument("--all-problems", action="store_true", help="show every audit problem instead of the first 100")
    args = parser.parse_args()
    evidence = args.evidence or default_evidence()
    classification.validate(evidence.parent / "graph/symbols.tsv")
    result = audit(args.root, evidence, args.root / "target/classes/homes.tsv")
    print(f"Checked {result['decisions']:,} import decisions, {result['folded']:,} closure parents, "
          f"{result['pending']:,} pending C++ addresses")
    problems = result["problems"]
    shown = problems if args.all_problems else problems[:100]
    for problem in shown:
        print(problem)
    if len(shown) < len(problems):
        print(f"Omitted {len(problems) - len(shown):,} of {len(problems):,} audit problems. "
              "Use --all-problems to show all.")
    if problems:
        raise SystemExit(f"{len(problems):,} audit problems")
    counts = result["counts"]
    require(sum(counts.values()) == 178442, "incomplete XP2 classification")
    print(f"{sum(counts.values()):,} addresses, " + ", ".join(
        f"{counts[k]:,} {k}" for k in classification.CATEGORIES))


if __name__ == "__main__":
    main()
