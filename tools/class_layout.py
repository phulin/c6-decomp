"""Join generated XP2 class references to a local snapshot of the c6 modules."""
import csv
import json
import re
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from class_assembly import OUT, read_tsv
from inventory import ROOT, require

ADDRESS = r"0x[0-9a-fA-F]+"
TAG = re.compile(r"^\s*// Linux XP2 RVA\s+" + ADDRESS)
BODY = re.compile(r"/\* Linux XP2 RVA (" + ADDRESS + r")\b[^\n]*")
BANNER = "// Generated review copy. Edit the corresponding project file and regenerate.\n"


def table(path, columns, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(columns.split())
        writer.writerows(rows)


def snapshot(root, layout):
    definitions = defaultdict(list)
    tags = defaultdict(dict)
    for folder in ("src", "include/c6", "tests"):
        (layout / folder).mkdir(parents=True, exist_ok=True)
        for path in sorted((root / folder).iterdir()):
            if path.suffix not in (".cpp", ".hpp"):
                continue
            relative = path.relative_to(root)
            text = path.read_text()
            (layout / relative).write_text(BANNER + text)
            if folder == "tests":
                continue
            for i, line in enumerate(text.splitlines(), 2):
                if TAG.match(line):
                    addresses = [hex(int(a, 16)) for a in re.findall(ADDRESS, line)]
                    tags[relative][i] = addresses
                    for a in addresses:
                        definitions[a].append(f"{relative}:{i}")
    return definitions, tags


def modules(addresses, definitions):
    # Each RVA votes once per module even if several overloads use the same body.
    votes = Counter()
    for a in set(addresses):
        votes.update({Path(site.split(":")[0]).stem for site in definitions.get(a, ())})
    return sorted(votes, key=lambda name: (-votes[name], name))


def fallback(file):
    stem = re.sub(r"[^a-zA-Z0-9_]", "_", Path(file).stem)
    return "unmapped/" + (stem or "unknown")


def append(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a") as stream:
        stream.write(text)


def scaffolds(out, layout, module, header, pending, locations):
    base = out / "scaffolds" / Path(header).relative_to("reference")
    for folder, suffix, marker in (
        ("src", ".cpp.in", r"^// (?:Linux XP2 RVA (0x[0-9a-f]+)|(0x[0-9a-f]+) review signature)"),
        ("tests", ".test.cpp.in", r"^void test_(0x[0-9a-f]+)\("),
    ):
        text = base.with_suffix(suffix).read_text()
        if folder == "src":
            # An RVA may already be tagged in C++ before a function record lands.
            text = re.sub(r'^// Linux XP2 RVA (0x[0-9a-f]+)\n.*?^\}\n',
                          lambda m: m[0] if m[1] in pending else "", text, flags=re.M | re.S)
            text = re.sub(r'^// (0x[0-9a-f]+) review signature .*\n',
                          lambda m: m[0] if m[1] in pending else "", text, flags=re.M)
        else:
            # The class generator also offers test sketches for partial methods.
            text = re.sub(r"\n// [^\n]*\nvoid test_(0x[0-9a-f]+)\(\) \{\n.*?^\}\n",
                          lambda m: m[0] if m[1] in pending else "", text, flags=re.M | re.S)
        path = Path(folder) / (module + ".cpp.in")
        lines = [f"// {header}", *text.splitlines()]
        found = set()
        offset = locations[path]
        for i, line in enumerate(lines, 1):
            match = re.match(marker, line)
            if match:
                a = match[match.lastindex]
                require(a in pending and a not in found, f"unexpected {folder} scaffold {a}")
                found.add(a)
                locations[folder, a] = f"{path}:{offset+i}"
        require(found == pending, f"incomplete {folder} scaffold for {header}")
        append(layout / path, "\n".join(lines) + "\n")
        locations[path] += len(lines)


def generate(root, out, layout):
    definitions, tags = snapshot(root, layout)
    records = defaultdict(list)
    for path in sorted((root / "docs/functions").glob("*.tsv")):
        for i, row in enumerate(read_tsv(path), 2):
            records[hex(int(row["rva"], 16))].append((f"{path.relative_to(root)}:{i}", row))

    classes = list(read_tsv(out / "classes.tsv"))
    skipped = set()
    by_header = defaultdict(list)
    for row in read_tsv(out / "methods.tsv"):
        if row.get("scaffold") == "skip" and row["rva"]:
            skipped.add(row["rva"])
        by_header[row["header"]].append(row)
    for row in read_tsv(out / "unbound.tsv"):
        classes.append(dict(header=row["header"], owner="", file="unbound"))
        by_header[row["header"]].append(dict(row, declaration=row["symbol"]))

    listings = defaultdict(list)
    index = defaultdict(list)
    offsets = {}
    locations = defaultdict(int)
    catalog = []
    seen = set()
    counts = Counter()
    for c in classes:
        header = c["header"]
        methods = by_header.pop(header, [])
        addresses = {m["rva"] for m in methods if m["rva"]}
        units = modules(addresses, definitions)
        module = units[0] if units else fallback(c["file"])
        path = Path("include/c6") / (module + ".hpp")
        target = layout / path
        if path not in offsets:
            offsets[path] = target.read_text().count("\n") if target.exists() else 0
        prefix = f"\n#if 0 // Generated XP2 reference from {header}\n"
        offset = offsets[path] + prefix.count("\n")
        text = (out / header).read_text()
        matches = BODY.findall(text)
        require(Counter(matches) == Counter(m["rva"] for m in methods if m["rva"]),
                f"assembly mismatch for {header}")
        for i, line in enumerate(text.splitlines(), offset + 1):
            if match := BODY.search(line):
                listings[match[1]].append(f"{path}:{i}")
        # Keep every assembly block in place, including all ABI variants.
        text = BODY.sub(lambda m: m[0] + "  See " + " ".join(definitions[m[1]])
                        if m[1] in definitions else m[0], text)
        append(target, prefix + text + "#endif\n")
        offsets[path] = offset + text.count("\n") + 1
        if c["owner"]:
            counts["classes"] += 1
            counts["multi_module_classes"] += int(len(units) > 1)
            counts["unmapped_classes"] += not units
            catalog.append((c["owner"], f"{path}:{offset+1}", " ".join(units), header))
        else:
            counts["unbound_records"] += 1

        pending = {a for a in addresses if a not in seen and a not in skipped
                   and a not in records and a not in definitions}
        if pending:
            scaffolds(out, layout, module, header, pending, locations)
            counts["scaffold_pairs"] += len(pending)
        seen.update(addresses)
        for m in methods:
            a = m["rva"]
            refs = records.get(a, ())
            expected = ("partial" if any(r["status"] == "partial" for _, r in refs)
                        else "implemented" if refs else "absent" if a else "no-body")
            require(m["status"] == expected, f"stale class status for {a}, regenerate classes")
            if not a:
                counts["no_body"] += 1
            entry = (a, expected, c["owner"], m["declaration"], f'{path}:{offset+int(m["line"])}',
                     " ".join(definitions.get(a, ())), locations.get(("src", a), ""),
                     locations.get(("tests", a), ""), "skip" if a in skipped else "")
            for unit in set(modules([a], definitions)) | {module}:
                for origin, r in refs or [("", {})]:
                    index[unit].append((*entry, origin, r.get("status"), r.get("implementation"),
                                        r.get("test"), r.get("limits")))
    require(not by_header, "class references missing for method rows")
    require(not records.keys() - seen, "missing record evidence, regenerate classes")
    for path, lines in tags.items():
        target = layout / path
        content = target.read_text().splitlines(keepends=True)
        for i, addresses in lines.items():
            links = [site for a in addresses for site in listings.get(a, ())]
            if links:
                content[i-1] = content[i-1].rstrip("\n") + "  See " + " ".join(links) + "\n"
        target.write_text("".join(content))

    table(layout / "classes.tsv", "owner location modules reference", catalog)
    for module, rows in index.items():
        table(layout / "docs/functions" / (module + ".tsv"),
              "rva status owner declaration reference definitions source_template test_template "
              "scaffold_policy project_record record_status implementation test limits", rows)
    gaps = []
    for a in sorted(records.keys() - definitions.keys()):
        for origin, r in records[a]:
            gaps.append((a, "missing-tag", origin, r["implementation"], r["test"], r["limits"]))
    for a in sorted(definitions.keys() - records.keys()):
        gaps.append((a, "missing-record", " ".join(definitions[a]), "", "", ""))
    table(layout / "gaps.tsv", "rva reason location implementation test limits", gaps)
    counts.update(skipped_rvas=len(skipped), documented_rvas=len(records), tagged_rvas=len(definitions),
                  missing_tags=len(records.keys() - definitions.keys()),
                  missing_records=len(definitions.keys() - records.keys()))
    (layout / "summary.json").write_text(json.dumps(counts, indent=2) + "\n")
    return counts


def main():
    destination = OUT / "layout"
    with tempfile.TemporaryDirectory(dir=OUT) as tmp:
        staging = Path(tmp) / "layout"
        counts = generate(ROOT, OUT, staging)
        if destination.exists():
            require((destination / "summary.json").is_file(), "unexpected layout directory")
            destination.rename(Path(tmp) / "previous")
        staging.rename(destination)
    print(json.dumps({"layout": counts}, indent=2))


if __name__ == "__main__":
    main()
