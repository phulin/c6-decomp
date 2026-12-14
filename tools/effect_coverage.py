"""Compare exact XP2 dispatch, optional perf stacks and catalog reachability."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
import json
import hashlib
import xml.etree.ElementTree as ET
from pathlib import Path
import sqlite3

from graph import IMAGE, read, table, require


def catalog(db):
    # A typed graph keeps e.g. modifier IDs distinct from requirement IDs.
    graph = defaultdict(set)
    def add(src, dst, sql):
        for a, b in db.execute(sql):
            if a and b:
                graph[src, a].add((dst, b))

    add("victory", "set", "SELECT VictoryType,RequirementSetId FROM Victories")
    add("defeat", "set", "SELECT DefeatType,RequirementSetId FROM Defeats")
    add("requirement", "token", "SELECT RequirementId,Value FROM RequirementArguments WHERE Name='CollectionType'")
    add("leader", "leader", "SELECT LeaderType,InheritFrom FROM Leaders")
    add("leader", "trait", "SELECT LeaderType,TraitType FROM LeaderTraits")
    add("civilization", "trait", "SELECT CivilizationType,TraitType FROM CivilizationTraits")
    add("trait", "modifier", "SELECT TraitType,ModifierId FROM TraitModifiers")
    add("building", "modifier", "SELECT BuildingType,ModifierId FROM BuildingModifiers")
    add("modifier", "modifier", """SELECT ModifierId,Value FROM ModifierArguments
        WHERE Name='ModifierId' AND Value IN (SELECT ModifierId FROM Modifiers)""")
    for column in ("CollectionType", "EffectType"):
        add("modifier", "token", f"""SELECT ModifierId,{column}
            FROM Modifiers JOIN DynamicModifiers USING(ModifierType)""")
    for column in ("OwnerRequirementSetId", "SubjectRequirementSetId"):
        add("modifier", "set", f"SELECT ModifierId,{column} FROM Modifiers")
    add("set", "requirement", "SELECT RequirementSetId,RequirementId FROM RequirementSetRequirements")
    add("requirement", "token", "SELECT RequirementId,RequirementType FROM Requirements")
    add("requirement", "set", "SELECT RequirementId,Value FROM RequirementArguments WHERE Name='RequirementSetId'")
    return graph


def reachable(graph, root):
    pending = [root]
    seen = set()
    while pending:
        node = pending.pop()
        if node not in seen:
            seen.add(node)
            pending.extend(graph.get(node, ()))
    return {value for kind, value in seen if kind == "token"}


def sampled(path, base):
    symbols = {int(r["rva"], 16): int(r["size"]) for r in read("symbols")}
    starts = sorted(symbols)
    counts = Counter()
    # Count a recursive address at most once per sample. Do not infer calls
    # or exact method coverage from adjacent stack entries.
    with path.open() as f:
        frame = set()
        for line in f:
            if not line.strip():
                counts.update(frame)
                frame.clear()
            elif line.rstrip().endswith("/libGameCore_XP2.so)"):
                pc = int(line.split()[0], 16) - base
                idx = bisect_right(starts, pc) - 1
                if idx >= 0 and pc < starts[idx] + symbols[starts[idx]]:
                    frame.add(hex(starts[idx]))
        counts.update(frame)
    require(counts, "no XP2 samples, check the load base")
    return counts


def rank_scenarios(rows):
    # Greedy set cover within each domain. Count a common inherited bonus
    # once, and only suggest types with a concrete method to exercise.
    pool = defaultdict(lambda: defaultdict(set))
    for kind, root, token, owner, hit, methods, missing in rows:
        if owner and not hit and methods and not missing:
            pool[kind][root].add(token)
    for kind, choices in sorted(pool.items()):
        covered = set()
        while choices:
            name = min(choices, key=lambda r: (-len(choices[r] - covered), r))
            extra = choices.pop(name) - covered
            if not extra:
                break
            covered.update(extra)
            yield kind, name, len(extra), len(covered), ",".join(sorted(extra))


def rule_names(scope, owners):
    """Decode the pinned image's PC-relative GetTypeName getters."""
    getters = {r["symbol"].removesuffix("::GetTypeName()"): int(a, 16)
               for a, r in scope.items() if r["symbol"].endswith("::GetTypeName()")}
    with IMAGE.open("rb") as f:
        for owner in sorted(owners):
            if owner not in getters:
                continue
            a = getters[owner]
            f.seek(a)
            code = f.read(8)
            if code[:3] != b"\x48\x8d\x05" or code[-1] != 0xc3:
                continue
            f.seek(a + 7 + int.from_bytes(code[3:7], "little", signed=True))
            token = f.read(256).split(b"\0")[0].decode("ascii")
            yield owner, token


def xml_rules():
    """Yield token, identifier, modifier type, usage path and definition path."""
    definitions = defaultdict(set)
    uses = set()
    root = IMAGE.parent / "DLC"
    base = IMAGE.parent / "Base/assets/gameplay/data/modifiers.xml"
    paths = sorted(root.glob("*/data/*.xml"))
    if base.is_file():
        paths.append(base)
    for path in paths:
        try:
            xml = ET.parse(path)
        except ET.ParseError:
            print("skipped XML", path.name)
            continue
        source = str(path.relative_to(IMAGE.parent if path == base else root))
        for section in ("DynamicModifiers", "Modifiers", "Requirements", "RequirementArguments"):
            if path == base and section != "DynamicModifiers":
                continue
            for row in xml.iterfind(f"./{section}/Row"):
                fields = dict(row.attrib)
                fields.update({v.tag: (v.text or "").strip() for v in row})
                if section == "Requirements" and fields.get("RequirementType") and fields.get("RequirementId"):
                    yield fields["RequirementType"], fields["RequirementId"], "", source, source
                if section == "RequirementArguments" and fields.get("Name") == "CollectionType" and fields.get("Value"):
                    yield fields["Value"], fields["RequirementId"], "", source, source
                mod = fields.get("ModifierType")
                if not mod:
                    continue
                key = fields.get("ModifierId") or fields.get("ModifierID")
                if section == "Modifiers" and key:
                    uses.add((mod, key, source))
                elif section == "DynamicModifiers":
                    for col in ("EffectType", "CollectionType"):
                        if fields.get(col):
                            definitions[mod].add((fields[col], source))
    for mod, key, source in sorted(uses):
        for token, definition in sorted(definitions[mod]):
            yield token, key, mod, source, definition


def dlc_links(inferred, scope):
    names = dict(rule_names(scope, {r[2] for r in inferred if r[5] == "absent"}))
    pending = defaultdict(set)
    for _, _, owner, target, _, status, _ in inferred:
        if status == "absent" and owner in names:
            pending[names[owner]].add((owner, target))
    for token, key, mod, source, definition in xml_rules():
        if mod:
            for owner, target in sorted(pending[token]):
                yield target, owner, token, key, mod, source, definition


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("runs", nargs="+", type=Path)
    p.add_argument("--perf", type=Path)
    p.add_argument("--base", type=lambda x: int(x, 0))
    args = p.parse_args()
    if args.perf and not args.base:
        p.error("--perf needs --base")
    scope = {r["rva"]: r for r in read("scope")}
    slots = {(r["address_point"], r["slot"]): r for r in read("slots")}
    targets = set()
    compatible = defaultdict(set)
    for r in read("virtual"):
        targets.add((r["site"], r["target"]))
        compatible[r["site"]].add(r["address_point"])
    classes = defaultdict(set)
    for r in read("registrations"):
        if r["class"].startswith("GameEffects::"):
            classes[r["id"]].add(r["class"])
    perf = sampled(args.perf, args.base) if args.perf else Counter()
    if perf:
        table("runtime_samples", "rva samples status reach reason symbol",
              ((a, n, *(scope[a][key] for key in ("status", "reach", "reason", "symbol")))
               for a, n in perf.most_common()))
        print("perf addresses", len(perf), Counter(scope[a]["reach"] for a in perf))
    entered, calls, seen = Counter(), Counter(), set()
    traces = []
    owners = defaultdict(set)
    for run in args.runs:
        with (run / "rules/gameplay.sqlite").open("rb") as rules:
            require(hashlib.file_digest(rules, "sha256").hexdigest() ==
                    "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e", "unexpected catalog")
        report = json.loads((run / "arena.json").read_text())
        require(report["status"] == 0 and report["completed_game_turns"] == report["requested_game_turns"],
                f"incomplete run {run}")
        with (run / "effects.tsv").open() as f:
            reader = csv.reader(f, delimiter="\t")
            require(next(reader) == ["kind", "site", "address_point", "slot", "target"], "bad trace header")
            events = Counter(tuple(row) for row in reader)
            require(events, "empty trace")
        print(run.name, report["completed_game_turns"], "turns", sum(events.values()), "events")
        for (kind, pc, ap, offset, target), n in sorted(events.items()):
            if kind == "entry":
                target = pc
                owner = scope[pc]["symbol"].split("(")[0].rsplit("::", 1)[0]
                entered[pc] += n
                prediction = "entry"
            else:
                require(kind == "call", "unknown event")
                slot = slots[ap, offset]
                require(slot["target"] == target, f"unexpected target {pc} {ap} {offset} {target}")
                owner = slot["owner"]
                owners[pc, offset].add(owner)
                calls[pc, target] += n
                prediction = "predicted" if (pc, target) in targets else "unpredicted"
            seen.add(owner)
            traces.append((run.name, pc, ap, offset, target, owner, n, prediction,
                           scope[target]["status"], scope[target]["symbol"]))
    table("runtime_dispatch", "run site address_point slot target owner hits prediction status symbol", traces)
    exact = set(entered) | {t for pc, t in calls}
    print("exact", sum(calls.values()), "calls", len(calls), "pairs", len(set(calls)-targets),
          "unpredicted", sum(entered.values()), "entries", Counter(scope[a]["status"] for a in exact))
    # Extrapolate only within the same primary-table family and byte slot.
    # This table is separate from the static graph and actual observations.
    families = ("Effects", "Requirements", "Collections")
    prefixes = tuple(f"GameEffects::{family}::" for family in families)
    inferred = []
    for (pc, offset), actual in owners.items():
        for prefix in prefixes:
            if not any(name.startswith(prefix) for name in actual):
                continue
            for (ap, slot), r in slots.items():
                if slot != offset or r["subobject"] != "0" or not r["owner"].startswith(prefix) or not r["target"]:
                    continue
                if compatible[pc] and ap not in compatible[pc]:
                    continue
                t = r["target"]
                inferred.append((pc, slot, r["owner"], t, int(r["owner"] in actual),
                                 scope[t]["status"], scope[t]["symbol"]))
    table("runtime_siblings", "site slot owner target observed status symbol", sorted(inferred))
    table("runtime_dlc", "target owner token modifier type usage definition", dlc_links(inferred, scope))
    db = sqlite3.connect((args.runs[0] / "rules/gameplay.sqlite").resolve().as_uri()+"?mode=ro&immutable=1", uri=True)
    graph = catalog(db)
    db.close()
    methods = defaultdict(set)
    for a, r in scope.items():
        name = r["symbol"]
        if name.startswith(prefixes) and "$" not in name:
            owner, _, method = name.split("(")[0].rpartition("::")
            if method.startswith("On") or method in ("Apply", "Remove", "Test", "Items", "GetItems"):
                methods[owner].add(a)
    rows = []
    for kind in ("leader", "civilization", "building", "victory", "defeat"):
        roots = sorted(k for k in graph if k[0] == kind)
        tokens = set()
        for root in roots:
            for token in sorted(reachable(graph, root)):
                tokens.add(token)
                for owner in sorted(classes.get(token, {""})):
                    missing = sorted(a for a in methods[owner] if scope[a]["status"] == "absent")
                    rows.append((kind, root[1], token, owner, int(owner in seen),
                                 len(methods[owner]), ",".join(missing)))
        print(kind, "tokens", len(tokens), "observed classes by token",
              sum(bool(classes[t] & seen) for t in tokens), "unmapped", sorted(t for t in tokens if not classes[t]))
    table("runtime_scenarios", "kind root added cumulative tokens", rank_scenarios(rows))
    table("runtime_catalog", "kind root token owner observed_class methods absent_methods", rows)


if __name__ == "__main__":
    main()
