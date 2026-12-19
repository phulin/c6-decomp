#!/usr/bin/env python3
"""Settle every pending XP2 address as in or out of the simulator.

Reads target/graph/pending_scope.tsv (tools/pending_scope.py) and replaces
its likely and open tiers with a decision from whole-image reachability.
Writes target/graph/pending_settled.tsv. See docs/pending_scope.md.

Edges: direct calls and jumps, std::function callbacks, live virtual targets
(selection active, configured, command or registered), taken function
addresses, vtables referenced from code, and static objects referenced from
code through the GOT or RIP-relative loads, including the vtables and
function pointers stored in them. A referenced address outside every
exported object counts as a table of its consecutive relocated words. Type-compatible virtual candidates are not
followed.

Two closures:
  core  starts at implemented functions outside UI and AI families plus the
        pending_scope `in` set. It records AI and UI functions it reaches
        but does not expand them.
  npc   starts at the NPC tree, scheduler and listener roots in
        target/graph/npc_roots.tsv, `in` AI functions and live analyzers. For AI code only
        call, virtual and vtable edges count, plus lambdas subscribed as
        callbacks. A named method stored by address or as a std::function
        during registration does not count.
AI effect analyzers registered by GameEffectAnalyzer::GameEffectAnalyzer()
are live exactly when the pinned XP2 rules fixture uses their effect,
collection or requirement type.
"""
import argparse
import bisect
import collections
import csv
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GRAPH = ROOT / "target/graph"
LIB = ROOT.parent / "c6-assets-linux/libGameCore_XP2.so"
ASSEMBLY = ROOT / "target/classes/assembly.txt"
RULES = ROOT.parent / "c6-re/artifacts/linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
ANALYZER_REGISTRY = 0x20e4650  # GameCore::AI::GameEffectAnalyzer::GameEffectAnalyzer()

UI = re.compile(r"GameCore::Cache::|GameCore::Lua::|^Lua::|GameCore::Exports::|WorldBuilder|"
                r"GameCore::Reporting::|Gossip::|Achievements|HallofFame|GameSummary|TextProvider|"
                r"Tuner|UnitTest|AutoVariableString|::toString$|::ToString$|Localization::|"
                r"Telemetry|Analysis::Manager")
AI = re.compile(r"GameCore::AI::|PlayerAi|GlobalAi|BOUNDEDKNAPSACK")
OUTPUT = re.compile(r"::(?:Log\w*|DebugPrint\w*|Dump\w*|PrintDebug\w*)$")
ARCHIVE = re.compile(r"Serialization::IStream|Serialization::OStream|FAutoArchive")
ARCHIVE_REGISTRY = "GameCore::Context::Instance::RegisterAutoArchiveTypes"
RUNTIME = ("samples", "stack", "observed_class", "stock_caller", "checked")


def rows(path):
    with open(path, newline="") as stream:
        yield from csv.DictReader(stream, delimiter="\t")


def head(symbol):
    """Qualified name without return type, template arguments or parameters."""
    depth, out = 0, ""
    for ch in symbol:
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "(" and depth == 0:
            break
        elif depth == 0:
            out += ch
    return out.split(" ")[-1] if " " in out.strip() else out.strip()


def relocations():
    rel = {}
    text = subprocess.run(["readelf", "-rW", str(LIB)], check=True, capture_output=True, text=True).stdout
    for line in text.splitlines():
        p = line.split()
        if len(p) < 4 or not re.fullmatch(r"[0-9a-f]{16}", p[0]):
            continue
        if p[2] == "R_X86_64_RELATIVE":
            rel[int(p[0], 16)] = int(p[3], 16)
        elif p[2] in ("R_X86_64_64", "R_X86_64_GLOB_DAT") and len(p) >= 7:
            rel[int(p[0], 16)] = int(p[3], 16) + (int(p[-1], 16) if p[-2] == "+" else 0)
    return rel


def sections():
    out = {}
    text = subprocess.run(["readelf", "-SW", str(LIB)], check=True, capture_output=True, text=True).stdout
    for line in text.splitlines():
        m = re.search(r"\]\s+(\S+)\s+\S+\s+([0-9a-f]{16})\s+[0-9a-f]+\s+([0-9a-f]+)", line)
        if m:
            out[m[1]] = (int(m[2], 16), int(m[2], 16) + int(m[3], 16))
    return out


def static_objects():
    objs = []
    text = subprocess.run(["nm", "-D", "-S", "--defined-only", str(LIB)],
                          check=True, capture_output=True, text=True).stdout
    for line in text.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "dDbBvVrR":
            objs.append((int(p[0], 16), int(p[1], 16)))
    return sorted(objs)


def data_edges(starts, rel, secs, points):
    """Function -> static object references, and object -> stored vtables/functions."""
    inside = lambda v, name: name in secs and secs[name][0] <= v < secs[name][1]
    data = (".data", ".data.rel.ro", ".bss")
    objs = static_objects()
    ostarts = [o[0] for o in objs]
    start_set = set(starts)

    extent = {}

    def object_of(v):
        i = bisect.bisect_right(ostarts, v) - 1
        if i >= 0 and v < objs[i][0] + max(objs[i][1], 8):
            return objs[i][0]
        # Local tables have no symbol. Take the run of relocated words.
        if v not in extent:
            end = v
            while end in rel and end - v < 0x8000:
                end += 8
            extent[v] = max(end - v, 8)
        return v

    refs = collections.defaultdict(set)
    site = re.compile(r"^\s+0x([0-9a-f]+):.*#\s+([0-9a-f]+)\s")
    with ASSEMBLY.open() as stream:
        for line in stream:
            m = site.match(line)
            if not m:
                continue
            v = int(m[2], 16)
            if inside(v, ".got"):
                v = rel.get(v)
                if v is None:
                    continue
            if any(inside(v, s) for s in data):
                i = bisect.bisect_right(starts, int(m[1], 16)) - 1
                refs[hex(starts[i])].add(object_of(v))
    contents = collections.defaultdict(set)
    for start, size in objs + sorted(extent.items()):
        if not any(inside(start, s) for s in data):
            continue
        for offset in range(start, start + max(size, 8), 8):
            target = rel.get(offset)
            if target in points:
                contents[start].add(("table", points[target]))
            elif target in start_set:
                contents[start].add(("func", hex(target)))
    return refs, contents


def analyzer_types(rel, points, slots, starts):
    """Analyzer methods split by whether the rules fixture uses their type."""
    blob = LIB.read_bytes()
    end = starts[bisect.bisect_right(starts, ANALYZER_REGISTRY)]
    text = subprocess.run(["objdump", "-d", "-M", "intel", "--no-show-raw-insn",
                           f"--start-address={ANALYZER_REGISTRY:#x}", f"--stop-address={end:#x}", str(LIB)],
                          check=True, capture_output=True, text=True).stdout
    entries, key = [], None
    for line in text.splitlines():
        if m := re.search(r"lea\s+rdi,\[rip\+0x[0-9a-f]+\]\s+#\s+([0-9a-f]+)", line):
            key = int(m[1], 16)
        elif (m := re.search(r"mov\s+r\w+,QWORD PTR \[rip\+0x[0-9a-f]+\]\s+#\s+([0-9a-f]+)", line)) and key:
            obj = rel.get(int(m[1], 16))
            table = points.get(rel.get(obj)) if obj else None
            if table:
                entries.append((blob[key:blob.index(b"\0", key)].decode(), table))
            key = None
    db = sqlite3.connect(f"file:{RULES}?mode=ro", uri=True)
    used = {r[0] for q in ("SELECT EffectType FROM DynamicModifiers",
                           "SELECT CollectionType FROM DynamicModifiers",
                           "SELECT RequirementType FROM Requirements") for r in db.execute(q)}
    live, dead, kinds = set(), set(), {}
    for name, table in entries:
        methods = slots.get(table, set())
        (live if name in used else dead).update(methods)
        for m in methods:
            kinds.setdefault(m, name)
    return live, dead - live, kinds, len(entries), sum(n in used for n, _ in entries)


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--output", type=Path, default=GRAPH / "pending_settled.tsv")
    args = parser.parse_args()

    ledger = {r["rva"]: r for r in rows(GRAPH / "classification.tsv")}
    sym = {a: r["symbol"].split(" | ")[0] for a, r in ledger.items()}
    status = {a: r["status"] for a, r in ledger.items()}
    names = {a: head(s) for a, s in sym.items()}
    scope = {r["rva"]: r for r in rows(GRAPH / "pending_scope.tsv")}
    if set(scope) != {a for a, s in status.items() if s == "pending"}:
        sys.exit("pending_scope.tsv does not match the current ledger; rerun tools/pending_scope.py")
    starts = sorted(int(a, 16) for a in ledger)
    ui = {a for a, n in names.items() if UI.search(n)}
    ai = {a for a, n in names.items() if AI.search(n) and a not in ui}

    points, owner, slots = {}, {}, collections.defaultdict(set)
    for r in rows(GRAPH / "points.tsv"):
        points[int(r["address_point"], 16)] = r["table"]
        owner[r["table"]] = r["owner"]
    for r in rows(GRAPH / "slots.tsv"):
        if r["target"]:
            slots[r["table"]].add(r["target"])

    edges = collections.defaultdict(list)  # source -> [(target, kind)]
    for r in rows(GRAPH / "direct.tsv"):
        if r["target"] in ledger and r["target"] != r["source"]:
            edges[r["source"]].append((r["target"], "call"))
    for r in rows(GRAPH / "callbacks.tsv"):
        if r["target"] in ledger:
            edges[r["source"]].append((r["target"], "callback"))
    for r in rows(GRAPH / "virtual.tsv"):
        if r["target"] in ledger and r["selection"] in ("active", "configured", "command", "registered"):
            edges[r["source"]].append((r["target"], "virtual"))
    for r in rows(GRAPH / "references.tsv"):
        if r["role"] == "function" and r["target"] in ledger:
            edges[r["source"]].append((r["target"], "address"))
        elif r["role"] == "table" and r["target"] in slots:
            edges[r["source"]].extend((t, "vtable") for t in slots[r["target"]])
    rel = relocations()
    refs, contents = data_edges(starts, rel, sections(), points)
    for source, objects in refs.items():
        for obj in objects:
            for kind, item in contents.get(obj, ()):
                if kind == "func":
                    edges[source].append((item, "address"))
                else:
                    edges[source].extend((t, "vtable") for t in slots.get(item, ()))

    def closure(roots, expand, follow):
        via = {r: None for r in roots}
        queue = list(roots)
        while queue:
            x = queue.pop()
            if via[x] is not None and not expand(x):
                continue
            for y, kind in edges.get(x, ()):
                if y in status and y not in via and follow(y, kind):
                    via[y] = (x, kind)
                    queue.append(y)
        return via

    decided_in = [a for a, r in scope.items() if r["scope"] == "in"]
    core = closure([a for a, s in status.items() if s == "implemented" and a not in ui and a not in ai]
                   + [a for a in decided_in if a not in ai],
                   lambda x: x not in ui and x not in ai, lambda y, kind: True)
    npc_roots = [r["rva"] for r in rows(GRAPH / "npc_roots.tsv") if r["rva"] in status]
    live, dead, kinds, registered, used = analyzer_types(rel, points, slots, starts)
    npc = closure(npc_roots + [a for a in decided_in if a in ai] + sorted(live & set(status)),
                  lambda x: x not in ui and x not in dead,
                  lambda y, kind: y not in dead and (y not in ai or kind not in ("address", "callback")
                                                     or (kind == "callback" and "::$_" in sym[y])))

    npc_classes = {names[a].rsplit("::", 1)[0] for a in npc if a in ai}
    archive_registry = {a for a, n in names.items() if n == ARCHIVE_REGISTRY}

    def decide(a):
        r = scope[a]
        if r["scope"] in ("in", "out"):
            return r["scope"], "pending_scope: " + r["reason"]
        if a in live:
            return "in", f"AI analyzer for {kinds[a]}, used by the XP2 rules"
        if a in dead:
            return "out", f"AI analyzer for {kinds[a]}, absent from the XP2 rules"
        if OUTPUT.search(names[a]):
            return "out", "logging or debug output"
        if r["tier"] == "likely-in" and any(r[k] for k in RUNTIME):
            return "in", "sampled or checked execution: " + r["reason"]
        if a in ui:
            caller = (core.get(a) or npc.get(a) or (None, None))
            if caller[1] == "call" and caller[0] not in ui:
                return "in", "presentation or host boundary called from gameplay; keep the call"
            return "out", "reached only from UI, scripts or the host"
        if a in ai:
            if core.get(a) and core[a][0] in archive_registry:
                return "in", "save-load factory registered by RegisterAutoArchiveTypes"
            if ARCHIVE.search(sym[a]) and names[a].rsplit("::", 1)[0] in npc_classes:
                return "in", "archive routine of an AI class reached from NPC roots"
            if a in npc:
                return "in", "reached from NPC roots by call, virtual or vtable edge"
            if a in core and core[a][1] in ("call", "virtual", "vtable"):
                return "in", "AI helper called directly by game code"
            return "out", "major-civilization AI or registration only; no NPC call path"
        if a in npc or a in core:
            return "in", "reachable from gameplay"
        return "out", "unreachable from gameplay, NPC roots and their static objects"

    def path(a):
        hops, via = [], npc if a in npc else core
        while a in via and via[a] and len(hops) < 6:
            parent, kind = via[a]
            hops.append(f"{kind}<{parent}")
            a = parent
        return " ".join(hops)

    counts = collections.Counter()
    with args.output.open("w", newline="") as stream:
        out = csv.writer(stream, delimiter="\t", lineterminator="\n")
        out.writerow(["rva", "scope", "rule", "previous", "closure", "path", "family", "location", "symbol"])
        for a in sorted(scope, key=lambda x: int(x, 16)):
            decision, rule = decide(a)
            r = scope[a]
            previous = r["tier"] if r["scope"] == "unresolved" else r["scope"]
            counts[(previous, decision)] += 1
            out.writerow([a, decision, rule, previous,
                          "npc" if a in npc else "core" if a in core else "",
                          path(a), r["family"], r["location"], sym[a]])
    print(f"analyzer types {registered}, used by rules {used}; npc roots {len(npc_roots)}")
    totals = collections.Counter()
    for (previous, decision), n in sorted(counts.items()):
        totals[decision] += n
        print(f"{previous:>11} -> {decision:<3} {n}")
    print(f"in {totals['in']}, out {totals['out']}; wrote {args.output.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
