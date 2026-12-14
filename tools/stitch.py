"""One-time import of the XP2 class skeletons into the live simulator files.

Generate into a staging tree first. Once imported, the C++ is the editable
source of truth. This importer deliberately refuses to regenerate over it.
"""
import argparse
import csv
import json
import re
import shutil
from collections import Counter, defaultdict
from pathlib import Path

import stitch_headers
from inline_assembly import Listings
import stitch_methods
import stitch_owners
from class_assembly import OUT, GRAPH, read_tsv
from inventory import ROOT, require
from graph_scope import RUNTIME, CATALOG


def adapt(text, native, logical):
    if not logical:
        return text
    old = native.rsplit("::", 1)[-1]
    new = logical.rsplit("::", 1)[-1]
    text = text.replace(native + "::" + old + "(", logical + "::" + new + "(")
    text = text.replace(native + "::~" + old + "(", logical + "::~" + new + "(")
    text = text.replace(native + "::", logical + "::")
    # A constructor or destructor in a class declaration has no qualifier.
    if old.isidentifier() and new.isidentifier():
        text = re.sub(r"^(virtual |explicit )?(~?)" + re.escape(old) + r"(?=\()",
                      lambda m: (m[1] or "") + m[2] + new, text)
    return text

BEGIN = "#if 0 // XP2 scaffold"
END = "#endif // XP2 scaffold"
FOLDERS = ("include/c6", "src", "tests")
MODULE = re.compile(r"[a-zA-Z0-9_]+(?:/[a-zA-Z0-9_]+)*")


def module_of(path):
    p = Path(path)
    base = "include/c6" if p.suffix == ".hpp" else "src"
    return p.relative_to(base).with_suffix("").as_posix()


def block(owner, lines):
    text = "\n".join(lines).rstrip()
    require(not re.search(r"^\s*#|\\\s*$", text, re.M), f"unsafe preprocessor text in {owner}")
    return f"\n{BEGIN}\n// {owner}\n{text}\n{END}\n"


def declare(c, pending, logical, roles):
    # Preserve each native declaration once, including multiple ABI entry points.
    # A method with no separate code remains visible but has no fake address.
    body, access = [], None
    for m in c["members"]:
        if m["kind"] == "method":
            addresses = [hex(a) for a in m.get("rvas", ()) if hex(a) in pending]
            if not addresses and m.get("rvas"):
                continue
        elif logical or m["name"].startswith("_vptr"):
            continue
        if m.get("access") and access != m["access"]:
            access = m["access"]
            body.append(access + ":")
        if m["kind"] == "method":
            for a in addresses:
                body.append(f"    // XP2 declaration {a}" + roles.get(a, ""))
                pending.remove(a)
            if not addresses:
                body.append("    // No separate body")
        suffix = f'  // offset {m["offset"]:#x}' if "offset" in m else ""
        if "slot" in m:
            suffix += f'  // virtual slot {m["slot"]}'
        body.append("    " + adapt(m["decl"], c["name"], logical) + suffix)
    require(not pending, f'unmatched declaration in {c["name"]}: {pending}')
    if logical:
        return block(c["name"], body) if body else ""
    ns = c["namespace"]
    name = c["name"].removeprefix(ns + "::")
    bases = ", ".join(b["decl"] for b in c["bases"])
    start = f'{c["kind"]} {name}' + (" : " + bases if bases else "") + " {"
    lines = [start, *body, "};"]
    if ns:
        lines = [f"namespace {ns} {{", *lines, "}"]
    return block(c["name"], lines)


def stage(dest):
    require(not dest.exists(), f"staging path already exists: {dest}")
    require(BEGIN not in (ROOT / "include/c6/random.hpp").read_text(),
            "scaffold already imported, use stitch_audit.py")
    for folder in FOLDERS:
        shutil.copytree(ROOT / folder, dest / folder)
    (dest / "docs").mkdir()
    (dest / "docs/functions").symlink_to(ROOT / "docs/functions", target_is_directory=True)
    plan = stitch_owners.plan()
    live = {r["owner"]: r["modules"].split()
            for r in read_tsv(OUT / "layout/classes.tsv") if r["modules"]}
    issues = []
    owners = defaultdict(set)
    for row in read_tsv(OUT / "methods.tsv"):
        if row["rva"] and row["status"] == "absent":
            owners[row["rva"]].add(row["owner"])
    for address, names in owners.items():
        if len(names) > 1:
            issues.append(("shared-native-body", address, "", " | ".join(sorted(names))))
    for addr, sites in stitch_owners._live_definition_votes().items():
        if sum(sites.values()) > 1:
            issues.append(("multiple-tags", addr, "", " ".join(sorted(sites))))
    joins = stitch_headers.locate(ROOT, details=True)
    grouped = defaultdict(list)
    for owner, a, source, test in stitch_methods.templates(ROOT):
        if "Signature review required" in source:
            issues.append(("signature", a, "", owner))
        grouped[owner].append((a, source, test))
    roles = {r["rva"]: "  stock " + r["role"] for r in read_tsv(GRAPH / "coverage.tsv")
             if r["walk"] == "1" and r["role"] in RUNTIME | CATALOG}
    edits = defaultdict(lambda: defaultdict(list))
    counts = Counter()
    rows = []
    with (OUT / "types.jsonl").open() as types:
        for raw in types:
            c = json.loads(raw)
            owner = c["name"]
            methods = grouped.pop(owner, [])
            module = plan[owner]
            # Global parameters are shared by otherwise unrelated systems.
            if owner == "GameCore::Game::GlobalParameters":
                module = "rules_catalog"
            logical = None
            if owner in joins:
                path, offset, logical = joins[owner]
                module = module_of(path)
            else:
                path, offset = f"include/c6/{module}.hpp", None
            if owner in live:
                modules = live[owner]
                if len(modules) > 1 or logical is None or module not in modules:
                    why = "ambiguous-owner" if logical is None else "split-owner"
                    issues.append((why, owner, module, " ".join(modules)))
            require(MODULE.fullmatch(module), f"unsafe module {module}")
            addresses = {a for a, _, _ in methods}
            stock = len(addresses & roles.keys())
            counts["stock_candidates"] += stock
            counts["pending"] += len(methods)
            header = declare(c, addresses, logical, roles)
            if header:
                if owner in live and (len(live[owner]) > 1 or not logical or module not in live[owner]):
                    header = header.replace(BEGIN, BEGIN + "\n// XP2 review ownership before enabling these methods.", 1)
                edits[path][offset].append(header)
            placement = "inside" if offset is not None else "module"
            counts[placement] += 1
            rows.append((owner, module, placement, len(methods), stock))
            if methods:
                for folder, idx in (("src", 1), ("tests", 2)):
                    text = block(owner, [adapt(item[idx], owner, logical).rstrip() for item in methods])
                    edits[f"{folder}/{module}.cpp"][None].append(text)
    require(not grouped, "class missing in type database")
    listings = Listings(OUT)
    for rel, changes in edits.items():
        target = dest / rel
        existed = target.exists()
        old = target.read_text() if existed else ""
        require(BEGIN not in old, f"already stitched: {rel}")
        text = old
        tail = changes.pop(None, [])
        for pos in sorted(changes, reverse=True):
            require(old[pos] == "}", f"incorrect class insertion at {rel}:{pos}")
            original_pos = pos
            start = old.rfind("\n", 0, pos) + 1
            if old[start:pos].isspace():
                pos = start
            text = text[:pos] + "".join(changes[original_pos]) + text[pos:]
        if not existed and rel.endswith(".hpp"):
            text = "#pragma once\n"
        text += "".join(tail)
        if rel.startswith("src/") and not any("Signature review required" in part for part in tail):
            text = listings.render(text, rel)
        # Removing every marked addition must recover the existing file exactly.
        if existed:
            recovered = re.sub(r"\n" + re.escape(BEGIN) + r"\n.*?\n" + re.escape(END) + r"\n", "", text, flags=re.S)
            require(recovered == old, f"unrelated source change in {rel}")
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text)
        counts["updated" if existed else "new"] += 1
    with (dest / "mismatches.tsv").open("w") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(["review", "owner_or_rva", "placed_in", "other_evidence"])
        writer.writerows(sorted(issues))
    with (dest / "placements.tsv").open("w") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(["owner", "module", "placement", "pending", "stock"])
        writer.writerows(rows)
    (dest / "paths.txt").write_text("".join(p+"\n" for p in sorted(edits)))
    print(json.dumps(counts, indent=2))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("staging", type=Path)
    args = parser.parse_args()
    stage(args.staging)


if __name__ == "__main__":
    main()
