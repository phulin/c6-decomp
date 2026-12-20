"""Index XP2 DWARF classes and method RVAs and verify isolated accessor bindings."""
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
import class_assembly as asm
from class_assembly import OUT, GRAPH, read_tsv
from inventory import ROOT, IMAGE, MODULE, lines, require, digest

TOOLS = ROOT / "tools"


def extract(output=OUT, image=IMAGE, reconstruction=False):
    flags = subprocess.check_output(
        ["llvm-config-18", "--cxxflags", "--ldflags", "--libs", "--system-libs"], text=True)
    binary = output / "class_types"
    subprocess.run(["c++", "-O2", TOOLS / "class_types.cpp", *flags.split(), "-std=c++17",
                    "-o", binary], check=True)
    paths = {name: output / (name + ".jsonl") for name in ("types", "enums", "incomplete")}
    command = [binary, image, "--enums", paths["enums"].with_suffix(".tmp"),
               "--incomplete", paths["incomplete"].with_suffix(".tmp")]
    if reconstruction:
        paths["aliases"] = output / "aliases.jsonl"
        paths["functions"] = output / "functions.jsonl"
        paths["free-functions"] = output / "free-functions.jsonl"
        command.extend(["--free-functions", paths["free-functions"].with_suffix(".tmp"),
                        "--reconstruction", paths["aliases"].with_suffix(".tmp"),
                        "--functions", paths["functions"].with_suffix(".tmp")])
    with paths["types"].with_suffix(".tmp").open("w") as f:
        subprocess.run(command, stdout=f, check=True)
    for path in paths.values():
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


def status(rows):
    if not rows:
        return "absent"
    return "partial" if any(row[0] == "partial" for row in rows) else "implemented"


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


def render():
    asm.verify()
    names, linkage = symbols()
    records = bindings()
    matched, seen = set(), set()
    counts = Counter()
    with ExitStack() as stack:
        classes = table(stack, "classes", "owner kind size file line")
        index = table(stack, "methods", "rva owner method line status declaration")
        for c in types():
            classes.writerow((c["name"], c["kind"], c["size"], c.get("file"), c.get("line")))
            counts["classes"] += 1
            for m in c["members"]:
                counts[m["kind"]] += 1
                if m["kind"] != "method":
                    continue
                addrs = addresses(m, linkage, names)
                if not addrs:
                    counts["no_body"] += 1
                    index.writerow(("", c["name"], m["name"], m.get("line"), "no-body", m["decl"]))
                for a in addrs:
                    matched.add((c["name"], m["name"], a))
                    state = status(records.get(a, ()))
                    index.writerow((hex(a), c["name"], m["name"], m.get("line"), state, m["decl"]))
                    if a not in seen:
                        counts[state] += 1
                        seen.add(a)
        require(seen, "no matched method bodies")
        counts["distinct_bodies"] = len(seen)
        unbound = table(stack, "unbound", "rva status symbol")
        for a in sorted(records.keys() - seen):
            unbound.writerow((hex(a), status(records[a]), names[a]))
        counts["unbound_records"] = len(records.keys() - seen)
    counts["scalar_checks"] = emit_accessors(matched)
    counts["incomplete"] = len((OUT / "incomplete.jsonl").read_text().splitlines())
    report = dict(counts, sha256=MODULE, types_sha256=digest(OUT / "types.jsonl"))
    (OUT / "summary.json").write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps(report, indent=2))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    mode = p.add_mutually_exclusive_group()
    mode.add_argument("--reconstruction", action="store_true",
                      help="extract broader DWARF evidence only into target/reconstruction")
    p.add_argument("--image", type=Path, help="pinned XP2 image for --reconstruction")
    mode.add_argument("--render-only", action="store_true", help="reuse the local DWARF, listing and scalar indexes")
    args = p.parse_args()
    if args.reconstruction:
        image = args.image or IMAGE
        require(digest(image) == MODULE, "unexpected XP2 image")
        output = ROOT / "target/reconstruction"
        output.mkdir(parents=True, exist_ok=True)
        extract(output, image, reconstruction=True)
        return
    if args.image:
        p.error("--image requires --reconstruction")
    OUT.mkdir(parents=True, exist_ok=True)
    if not args.render_only:
        asm.build()
        extract()
        accessors.OUT.mkdir(parents=True, exist_ok=True)
        accessors.scan(set())
    render()


if __name__ == "__main__":
    main()
