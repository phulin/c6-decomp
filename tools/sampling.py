"""Reproduce the baseline pending-source audit described in docs/sampling.md."""
import csv
import hashlib
import re
import subprocess
from collections import Counter, defaultdict

from graph import ROOT, read, require, table

BASE = "a27670a9068db7c284597f351c0c6c8d34f1fb2e"
OUTPUT = ROOT / "docs/sampling.tsv"

# Manual review of sampled addresses. Keep the evidence separate from selection.
FOLLOW_UP = {
    "0x2342a40": "TeamCapturedCities registers 0x2342b00 at 0x2342a51. Verify rule attachment.",
    "0x2342b00": "Checks the city owner's team then calls SimpleCollection::AddItem at 0x2342b50.",
    "0x233ee40": "Enumerates alive players and reads teams. Check duplicate team handling.",
    "0x23596c0": "AdjustUnitMaxLevel removal calls city mutation 0x2422c30. Check inverse of 0x23596a0.",
    "0x2422c30": "City level limit mutation called by unconfigured effect 0x23596a0 and 0x23596c0.",
    "0x235cfc0": "Check city property argument conversion and missing values for AssignCityProperty.",
    "0x235d690": "Check district property state after removing an assignment.",
    "0x235e1b0": "Calls EditDynamicProperties and lexical conversion. Check type and overwrite semantics.",
    "0x2396fd0": "Reads HasPromotion at 0x2c18330 then sets requirement state via 0x2338cd0.",
    "0x28777d0": "Identity calculation used by unconfigured strength effect 0x23a9a60 and 0x23a9b80.",
    "0x2be52f0": "Reads EMERGENCY_FAVOR for 0x2be5300 and 0x2be5350. Check active XP2 payout path.",
    "0x29319a0": "Enumerates cities and plot indices. Check emergency target ordering and caller availability.",
    "0x28683a0": "Check Great Work location query against tile and individual. No direct caller found.",
    "0x2ae23c0": "Check modified district unlock tech lookup. No direct caller found.",
    "0x28976c0": "City yield setter sends an event. Check for script use or equivalent logic.",
    "0x2a01040": "City-state path via 0x2138af0. Check RNG use in delegated name generation before omitting.",
}
SKIP = {
    "0x2d98fc0": "Inactive base slot. XP2 selects 0x2dc58f0.",
    "0x2d972f0": "Inactive base slot. XP2 selects 0x2dc2230.",
    "0x2da9df0": "Inactive operation slot at 0x2da2305.",
    "0x2d9a7c0": "Inactive operation slot at 0x2da2305.",
    "0x285d510": "Only direct callers are cache Check and Fill.",
    "0x2bcc6d0": "Only direct caller is NearestCityJob at 0x26d7700. No sampled NPC path.",
    "0x2832e20": "Camp placement calls this vector append via 0x282fcb0. Check order in the existing caller.",
    "0x232ffd0": "Archive state restoration via AttachModifierWithState. No direct caller found.",
}


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).splitlines()


def draw(group, keys, count):
    def rank(key):
        return hashlib.sha256(f"{BASE[:8]}/{group}/{key}".encode()).digest()
    return sorted(keys, key=rank)[:count]


def main():
    pending = {}
    files = defaultdict(list)
    for line in git("grep", "XP2 pending", BASE, "--", "src"):
        _, path, marker = line.split(":", 2)
        a = marker.split()[-1]
        require(a not in pending, f"duplicate pending marker {a}")
        files[path].append(a)
        pending[a] = path
    require((len(files), len(pending)) == (1833, 61281), "wrong source baseline")
    scope = {r["rva"]: r for r in read("scope") if r["rva"] in pending}
    require(len(scope) == len(pending) and all(r["status"] == "absent" for r in scope.values()),
            "use target/graph from the baseline checkout")
    categories = {r["rva"]: r["category"] for r in read("unvisited")}
    queue = {r["rva"]: r for r in csv.DictReader(
        git("show", f"{BASE}:docs/runtime_worklist.tsv"), delimiter="\t")}
    samples = defaultdict(list)
    for path in draw("file", files, 32):
        # One representative per file plus all behavior and rule leads.
        reps = set(draw("within-file", files[path], 1))
        for a in files[path]:
            if a in reps or categories.get(a) in ("unconfigured-rule", "access-adapter", "behavior-review"):
                samples[a].append("file")

    pools = {
        "address": (pending, 64),
        "mixed": ([r["rva"] for r in read("coverage") if r["role"] == "mixed" and r["rva"] in pending], 24),
        "npc": ([a for a, r in scope.items() if any(word in r["symbol"].partition("(")[0]
                 for word in ("Barbarian", "CityState", "MinorCiv", "FreeCit"))], 24),
    }
    for group, count in (("behavior-review", 40), ("access-adapter", 32),
                         ("unconfigured-rule", 24), ("lifecycle-service", 24)):
        pools[group] = ([a for a in pending if categories.get(a) == group], count)
    for group in ("barbarian", "city-state"):
        pools[group] = ({r["rva"] for r in read("npc_roots")
                         if r["scenario"] == group and r["rva"] in pending}, 8)

    roots = defaultdict(list)
    for r in read("npc_roots"):
        if r["scenario"] in ("barbarian", "city-state"):
            roots[r["rva"]].append(r["scenario"] + " / " + r["evidence"])
    for group, (pool, count) in pools.items():
        print(group, count, "of", len(pool))
        for a in draw(group, pool, count):
            samples[a].append(group)

    require((FOLLOW_UP.keys() | SKIP.keys()) <= samples.keys(), "reviewed address missing from draw")
    rows = []
    for a, groups in samples.items():
        r = scope[a]
        category = categories.get(a, r["reason"])
        candidate = a in FOLLOW_UP or a in roots or a in queue
        if a in roots:
            finding = "NPC root for " + ", ".join(roots[a])
        elif a in queue:
            finding = "Already queued via " + queue[a]["evidence"]
        else:
            finding = FOLLOW_UP.get(a, SKIP.get(a, "No lead from initial screen"))
        rows.append((a, ",".join(groups), pending[a], len(files[pending[a]]), r["reach"], category,
                     int(a in queue), int(candidate), int(a in SKIP), finding, r["symbol"].partition("(")[0]))
    with OUTPUT.open("w", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow("rva draw baseline_source file_pending reach category queued candidate skip finding symbol".split())
        writer.writerows(rows)
    print(len(rows), "distinct addresses", Counter((row[6], row[7]) for row in rows))

    expansion(pending, queue, SKIP)


def rejected_family(name):
    """Review semantics hidden by stock role labels, without admitting all templates."""
    head = name.partition("(")[0]
    method = head.rpartition("::")[2]
    if "::ExecuteScript::" in head and method in (
            "Start", "CanStart", "Update", "CheckComplete", "TurnStartCheck", "TryScriptCallback",
            "MakeParameters", "MakeRequest"):
        return "script-operation"
    if head.startswith("GameCore::Utilities::Queue<") and method in (
            "Clear", "PushFront", "PushBack", "Move", "Swap", "InsertAt", "RemoveAt", "PopFront", "PopBack"):
        return "queue"
    if "GameCore::Game::DiplomaticRelations::GetSymmetricDeal" in head:
        return "diplomatic-template"
    if "GameEffects::ArgumentProcessor::GetDefinition" in head:
        return "rule-argument"
    if head.startswith("GameEffects::DatabaseUtility::") and method.startswith((
            "Populate", "GetDynamicModifiers", "GetModifierDefinitions")):
        return "rule-loader"
    if head.startswith("Hex::") and method.startswith(("ToHex", "ToIndex", "ToGrid", "IsPosition", "SetWrap")):
        return "hex"
    return ""


def expansion(pending, queue, skip):
    from graph_scope import RUNTIME, gameplay_edges, residual, role, walk

    scope = {r["rva"]: r for r in read("scope")}
    heads = {a: r["symbol"].partition("(")[0] for a, r in scope.items()}
    stock = {a for a, r in scope.items() if r["reach"] not in ("outside", "record-only")}
    excluded = {a for a, r in scope.items() if r["group"] == "excluded"}
    roles = {r["rva"]: r["role"] for r in read("coverage")}
    for a in pending.keys() & excluded:
        n, size = scope[a]["symbol"], int(scope[a]["bytes"])
        roles[a] = role(n, size, residual(n, size))

    counts = Counter()
    causes = {}
    for a in pending:
        r = scope[a]
        cause = ("boundary" if a in excluded else "role" if a in stock else
                 "record-only" if r["reach"] == "record-only" else "outside")
        causes[a] = (cause, r["reason"] if cause == "boundary" else roles[a])
        counts[causes[a]] += 1

    graph, _ = gameplay_edges(list(read("callbacks")))
    sites = {r["site"]: r for r in read("indirect")}
    dispatch = Counter()
    for row in read("virtual"):
        if row["source"] in stock:
            dispatch["selection", row["selection"]] += 1
    for row in sites.values():
        if row["source"] in stock:
            dispatch["stock-site", "typed" if int(row["candidate_targets"]) else "no-candidate"] += 1
    seen = set()
    for row in read("runtime_dispatch"):
        if row["prediction"] == "entry" or not int(row["hits"]):
            continue
        pc, dst = row["site"], row["target"]
        if (pc, dst) in seen:
            continue
        seen.add((pc, dst))
        dispatch["observed-pair", row["prediction"]] += 1
        if row["prediction"] == "unpredicted":
            dispatch["unpredicted-family", row["owner"].split("::")[1]] += 1
            dispatch["unpredicted-site", pc] += 1
        graph[sites[pc]["source"]].append((2, pc, dst, "observed-slot"))

    # Derive paths from the pre-existing stock walk for previously hidden roles.
    selected = {}

    def emit(a, family, confidence, roots, paths):
        if a in selected or a not in pending or a in skip:
            return
        chain = [a]
        while paths[chain[-1]][1]:
            chain.append(paths[chain[-1]][1])
        depth, _, site, via = paths[a]
        require(len(chain) == depth + 1, f"invalid path to {a}")
        evidence = "stock role " + roles[a] if roots is None else roots[chain[-1]]
        selected[a] = (a, evidence, chain[-1], " ".join(reversed(chain)), confidence,
                       family, depth, roles[a], scope[a]["symbol"], via, site, *causes[a], int(a in queue))

    old = {a: (int(scope[a]["depth"]), scope[a]["parent"], scope[a]["site"], scope[a]["via"])
           for a in stock}
    for a in sorted(pending.keys() & stock):
        if family := rejected_family(heads[a]):
            emit(a, family, "conditional" if family == "rule-loader" else "stock-path",
                 None, old)

    # Use registration evidence to seed handlers that may be invisible at
    # indirect sites. Unit handlers require a configured id, not just a symbol.
    registered = {r["class"] for r in read("registrations")
                  if r["id"] or not r["class"].startswith(("GameCore::Unit::Commands::",
                                                           "GameCore::Unit::Operations::"))}
    dlc = {r["owner"] for r in queue.values() if r["evidence"] in ("slot+xml", "xml-class")}
    sibling_classes = {r["owner"]: r["site"] for r in read("runtime_siblings")
                       if sites[r["site"]]["source"] in stock and r["owner"] not in registered | dlc}
    handlers = {}
    lifecycle = {}
    extensions = {}
    for row in read("slots"):
        owner, a = row["owner"], row["target"]
        if not a or row["subobject"] != "0" or a in stock:
            continue
        if re.search(r"::~|::(?:Read|Write|PushText|GetType|GetName|GetMetaData|ToString|Serialize|Deserialize)|"
                     r"Tooltip|Description|Visual|TextKey", heads[a]):
            continue
        if owner in sibling_classes and heads[a].endswith(("::OnInitialize", "::Initialize", "::Remove")):
            lifecycle[a] = f"lifecycle {owner} slot {row['slot']} via family at {sibling_classes[owner]}"
        if owner in registered:
            handlers[a] = "registered " + owner + " slot " + row["slot"]
        elif owner in dlc:
            extensions[a] = "XML " + owner + " slot " + row["slot"]
    # Observed byte slots in the same primary table family are weaker evidence.
    siblings = {}
    for r in read("runtime_siblings"):
        a = r["target"]
        if a not in stock and r["owner"] not in registered | dlc and sites[r["site"]]["source"] in stock:
            siblings[a] = "sibling " + r["owner"] + " slot " + r["slot"] + " at " + r["site"]

    # Lua bindings can pass gameplay functions as pointers instead of calling
    # them directly. Require a registration plus a matching non-UI script name.
    lua = {}
    for r in read("lua_entries"):
        a = r["rva"]
        if r["gameplay_name"] != "1" or not r["registration"] or r["boundary"]:
            continue
        if re.search("WorldBuilder|Debug|Tuner|Observer|Visual|View|Text|Sound|Camera|Notification|Achievement|VeteranName|^Ai",
                     r["owner"] + "." + r["method"]):
            continue
        if re.match("Add|Change|Set|Remove|Create|Destroy|Build|Replace|Clear|Kill|Generate|Grant|Apply|Start|"
                    "Execute|Place|Make|Request|Increase|Decrease|Attach|Reset|Transfer|Establish|Choose|"
                    "Complete|Unlock|Assign|Update|Init", r["method"]):
            lua[a] = r["owner"] + "." + r["method"]
    # Only the Lua walk should gain Lua pointer edges.
    lua_graph = dict(graph)
    # Also retain same-class event member pointers outside the generic callback
    # patterns. Use a separate graph so they can only extend rule walks.
    rule_graph = dict(graph)
    for row in read("references"):
        src, dst = row["source"], row["target"]
        if row["role"] == "function" and dst in scope:
            owner, _, method = heads[src].rpartition("::")
            if (owner in sibling_classes or owner in dlc or owner in registered) and method in (
                    "OnInitialize", "Initialize", "SubscribeToSignals") and heads[dst].startswith(owner + "::On"):
                rule_graph[src] = rule_graph.get(src, []) + [(3, row["site"], dst, "event-pointer")]
        if row["source"] in lua and row["role"] == "function" and row["target"] in scope:
            lua_graph[src] = lua_graph.get(src, []) + [(3, row["site"], dst, "lua-pointer")]

    # Reopen only gameplay namespaces blocked by optional-mode filters.
    mode = {a for a in excluded if scope[a]["reason"] == "mode" and
            heads[a].startswith(("GameCore::Game::", "GameCore::Player::", "GameCore::Unit::",
                                 "GameCore::Barbarian::", "GameEffects::Effects::", "GameEffects::Requirements::"))
            and not re.search(r"::(?:WorldBuilder|UnitTest|Autoplay|StartObserverMode|XP3|PetTheDog)::|::AI::|::AIAttempt|::CanAI|ToString", heads[a])}
    optional = {dst: f"mode boundary from {src} at {pc}" for src in sorted(stock)
                for rank, pc, dst, _ in graph.get(src, ()) if rank <= 3 and dst in mode}
    optional.update({a: r["area"] + " trigger" for a, r in queue.items() if r["tier"] == "mode"})
    # A native catalog importer is conditional on replacing supplied definitions.
    definitions = {heads[a].rpartition("::")[0] for a in stock if heads[a].startswith("GameCore::Definition::")}
    builders = {a: "stock definition " + h.removesuffix("CollectionBuilder::BuildDefinition")
                for a, h in heads.items() if h.endswith("CollectionBuilder::BuildDefinition")
                and h.removesuffix("CollectionBuilder::BuildDefinition") in definitions
                and not re.search(r"Agenda|::Named|CitizenName|TribeName|Visual|Advisor|Notification", h)}
    npc = {r["rva"]: r["evidence"] for r in read("npc_roots") if r["scenario"] in ("barbarian", "city-state")}
    npc_allowed = {a for a in excluded if scope[a]["reason"] == "policy" and not re.search(
        r"::(?:Log(?!ic)|Debug|Visual|PublishTelemetry|GetToolTip|GetDisplay)|::DiplomacyAgenda", heads[a])}
    scenarios = [
        ("registered-handler", handlers, "conditional", set()),
        ("dlc-rule", extensions, "conditional", set()),
        ("npc", npc, "conditional", npc_allowed),
        ("optional-mode", optional, "conditional", mode),
        ("catalog-builder", builders, "conditional", set()),
        ("lua-mutation", lua, "review", set()),
        ("sibling-slot", siblings, "review", set()),
        ("sibling-lifecycle", lifecycle, "review", set()),
    ]
    totals = []
    for family, roots, confidence, allow in scenarios:
        # Follow direct/tail, selected virtual, observed dispatch and callbacks.
        # Stack descendants alone are not accepted as caller/callee links.
        active = rule_graph if family in ("registered-handler", "dlc-rule", "sibling-slot", "sibling-lifecycle") else graph
        if family == "lua-mutation":
            active = lua_graph
        paths = walk(roots, active, excluded - allow, 3)
        before = len(selected)
        for a in sorted(paths.keys() & pending.keys()):
            if a in stock and a not in roots:
                continue
            if not (roles[a] in RUNTIME or rejected_family(heads[a]) or
                    (a in roots and family in ("catalog-builder", "lua-mutation"))):
                continue
            if a in excluded and family == "optional-mode" and re.search(
                    r"Log|Tooltip|Description|Visual|Notification|Text|Name|Observer|Summary", heads[a]):
                continue
            emit(a, family, confidence, roots, paths)
        totals.append((family, len(roots), len(paths), len(paths.keys() - stock),
                       len((paths.keys() - stock) & pending.keys()), len(selected) - before))
    require(sum(counts.values()) == len(pending) and not selected.keys() & skip.keys(), "bad census")
    require(selected["0x2342b00"][3] == "0x2342a40 0x2342b00", "city capture callback lost")
    require(selected["0x2422c30"][2] == "0x23596a0", "missing level modifier")
    table("sampling_scenarios", "family seeds reached outside_stock pending_outside added", totals)
    table("sampling_dispatch", "kind result count", ((*key, n) for key, n in sorted(dispatch.items())))
    recovered = Counter(causes[a] for a in selected)
    table("sampling_census", "cause category pending selected",
          ((*key, n, recovered[key]) for key, n in sorted(counts.items())))
    table("sampling_expansion", "rva evidence root path confidence family depth role symbol via site cause category queued",
          (selected[a] for a in sorted(selected)))
    print("expanded", len(selected), Counter(r[5] for r in selected.values()))


if __name__ == "__main__":
    main()
