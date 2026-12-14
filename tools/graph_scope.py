"""Join the offline XP2 graph to current records. See docs/graph.md."""
import csv
import hashlib
import json
import re
import sqlite3
from collections import Counter, defaultdict, deque

from library_symbols import library_owner
from graph import OUT, ROOT, MODULE, inv, prior_re, read, require, table


def selected_virtual(row):
    return row["selection"] not in ("inactive", "unregistered", "unconfigured", "base-or-cache")


def records(names):
    status, details = {}, []
    digest = hashlib.sha256()
    for path in sorted((ROOT / "docs/functions").glob("*.tsv")):
        digest.update(path.name.encode() + b"\0" + path.read_bytes())
        with path.open(newline="") as f:
            for r in csv.DictReader(f, delimiter="\t"):
                a = hex(int(r["rva"], 16))
                require(a in names and r["status"] in ("implemented", "partial"), f"bad record {a}")
                if status.get(a) != "partial":
                    status[a] = r["status"]
                details.append((a, path.name, r["implementation"], r["status"], r["limits"]))
    table("records", "rva file implementation status limits", details)
    return status, digest.hexdigest()


def stock_callbacks(names, callbacks):
    db = prior_re.STUDY / "artifacts/linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    require(inv.digest(db) == "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e",
            "wrong XP2 gameplay fixture")
    con = sqlite3.connect(db.as_uri() + "?immutable=1&mode=ro", uri=True)
    try:
        boosts = {i: name for name, i in con.execute("SELECT * FROM BoostNames")}
        used = Counter(r[0] for r in con.execute("SELECT BoostClass FROM Boosts"))
        availability = {t: con.execute(f"SELECT count(*) FROM {t}").fetchone()[0] for t in (
            "AllianceEffects", "GameModifiers", "GreatPersonIndividualActionModifiers",
            "TraitModifiers", "ImprovementModifiers", "GreatWorkModifiers", "ComplimentModifiers")}
    finally:
        con.close()
    # The 64 switch cases at 0x283eb90 construct these wrappers in site order.
    # See src/c6/research/research_init.cpp for each case, including repeated listeners.
    multiplicity = {11: 2, 13: 2, 15: 2, 21: 3, 26: 2, 47: 2, 48: 0, 54: 2, 60: 2, 61: 2, 62: 2}
    cases = [k for k in range(64) for _ in range(multiplicity.get(k, 1))]
    listeners = sorted((r["site"], r["target"]) for r in callbacks if r["source"] == "0x283eb90")
    rows, inactive, enabled = [], set(), set()
    for k, (site, a) in zip(cases, listeners, strict=True):
        require("::Initialize(" in names[a] and "::operator()(" in names[a], "unexpected boost listener")
        count = used[boosts[k]]
        rows.append((site, a, k, boosts[k], count))
        (enabled if count else inactive).add(a)
    require(rows[4][1] == "0x2845990" and rows[-1][1] == "0x28498d0", "boost registration drift")
    table("boosts", "site callback case trigger definitions", rows)
    for a, t in (("0x23e6ff0", "ComplimentModifiers"), ("0x23e77a0", "GreatWorkModifiers"),
                 ("0x23e7a70", "GreatWorkModifiers")):
        if not availability[t]:
            inactive.add(a)
    return enabled, inactive, availability


# Boundaries for this stock, external-choice scenario. Kept independent of
# implementation status so adding a TSV row can't itself establish a path.
def boundary(name):
    head = name.partition("(")[0]
    if re.search(r"WMD|ICBM|Nuke|NuclearStart|GetBestAntiAir|IsBetterAntiAirThan", head):
        return "excluded-family"
    if re.search(r"::AI::|::Analysis::|BehaviorTree|DiplomacyAgenda|AdjustDiplomaticActionPreference|"
                 r"::(?:Get|Edit|Has|Initialize)\w*(?:AI|Ai)(?:[A-Z]\w*)?$|::GetTargets$|::GetInfluenceMap$", head):
        return "policy"
    if re.search(r"::Game::Economic::|SecretSociet|HeroClass|Monopol|Corporation|"
                 r"::(?:MONOPOLY|CORPORATION|BARBARIAN_CLANS|SECRET_SOCIETY|HERO)_", head):
        return "mode"
    if re.search(r"::(?:XP3|WorldBuilder|UnitTest|Autoplay|StartObserverMode|ClansManager|"
                 r"SecretSociet\w*|Hero(?!ic)\w*|\w*Clan|PetTheDog|SpyZombify|Monopol\w*)::", head):
        return "mode"
    if name.startswith(("GameCore::Cache::", "GameCore::Exports::", "GameCore::Context::Achievements::",
                        "GameCore::GameSummary::", "GameCore::Shared::GameSummary", "GameCore::Game::Gossip::",
                        "GameEffects::TextProvider::", "Localization::")):
        return "output"
    if re.search(r"::(?:NameCity|NameUnit)::|::(?:Log(?!ic)|Debug|InitializeLogging|PublishTelemetry|"
                 r"GetTooltip|GetToolTip|GetDisplay|Visualize|GetNotificationText|GetVisual|GetLocalized)", head):
        return "output"
    if name.startswith("GameCore::Game::ResolveRandomLeaderForPlayer") and "$_" in name:
        return "leader-formatting"
    return ""


def walk(roots, graph, stop, level):
    path = {a: (0, "", "", tag) for a, tag in sorted(roots.items()) if a not in stop}
    queue = deque(path)
    while queue:
        src = queue.popleft()
        for rank, pc, dst, kind in graph.get(src, ()):
            if rank <= level and dst not in path and dst not in stop:
                path[dst] = (path[src][0] + 1, src, pc, kind)
                queue.append(dst)
    return path


def evidence(names, sizes, status, graph, enabled):
    # Selected functional gaps. Each still needs a graph path, checked below.
    selected = {}
    def add(group, reason, addresses):
        for a in addresses.split():
            require(a in names, f"not an XP2 entry {a}")
            selected[a] = group, reason

    for a in sorted(enabled):
        if a not in status:
            add("listener", "boost-switch", a)
        targets = {dst for rank, _, dst, _ in graph[a] if rank == 0 and
                   names[dst].startswith("GameCore::Boost::Manager::")}
        require(targets or a in status, f"unmatched live boost callback {a}")
        for dst in targets:
            if dst not in status:
                add("behavior", "boost-check", dst)
    add("behavior", "themed-building-count", "0x2b80d70")
    add("behavior", "modifier-events", "0x23e2a80 0x23e3490 0x23e5370 0x23e6580 0x23e68c0 0x23e6aa0 0x23e72c0")
    add("behavior", "canal-direction", "0x2bd5f10")
    add("behavior", "archaeology-home", "0x2c120f0")
    add("wiring", "component-subscriptions", "0x23de2b0 0x29a8530 0x2bd41a0 0x2bd41b0")
    add("conditional", "agenda-state-and-rng", "0x29f7180 0x29fb680 0x29fb690 0x29fb6a0 0x29fb6b0 0x29fb6d0 "
        "0x2b30de0 0x2b31780 0x2b318a0 0x23e2db0")
    add("conditional", "name-rng", "0x29ffd40 0x29ffe40 0x29fff70 0x2a00150 0x2a00190 0x2a00460 0x2a004b0 "
        "0x2a00500 0x2a00570 0x2a00980 0x2a00aa0 0x2a00b40")
    add("conditional", "name-rng", "0x29ffad0 0x2a017d0 0x2a01d20 0x2a01d30 0x2a01d50")
    add("equivalent", "river-forward", "0x29efc10")
    for a, name in names.items():
        head = name.partition("(")[0]
        if head.startswith("GameCore::Quests::Logic::") and head.endswith("Quest_Impl") and "$_" not in name:
            add("equivalent", "quest-switch", a)
        if head.startswith("GameCore::Map::Territory::") and "<" not in head and "::~" not in head:
            method = head.rpartition("::")[2]
            if method in ("Builder", "FindLargest") or sizes[a] == 1:
                continue
            if (method.startswith(("Change", "Set", "Build", "Find", "Count", "Subdivide", "Append", "Execute"))
                    or method in ("Initialize", "OnMapGenerationComplete", "Recalculate", "Calculate", "Reset",
                                  "CopyMarkGrid", "ReplaceMark", "Add", "AddPlotToTerritory", "JoinTerritory",
                                  "PathDest", "TerritoryValid", "OceanSplitter")):
                if "$_" not in name or "::operator()(" in name:
                    add("conditional", "territory-generation", a)
    return selected


def residual(name, size):
    head = name.partition("(")[0]
    owner, _, method = head.rpartition("::")
    if "thunk to " in name:
        return "thunk"
    if "$_" in name and "::operator()(" not in name:
        return "closure-storage"
    if not name.startswith(("GameCore::", "GameEffects::")) or "<" in head or " " in head:
        return "shared"
    if re.search(r"::(?:Message|Types|Definition|Definitions|Context|Lua|Logging|Memory|Factories|"
                 r"DatabaseUtility|Validation|ClassParameters|GlobalParameters|Configuration|Serialization)::", head):
        return "service-or-data"
    if "::ExecuteScript::" in head:
        return "script"
    if method.startswith(("~", "operator", "Read", "Write", "Register", "Serialize", "Deserialize",
                          "GetType", "GetName", "GetDescription", "GetHash", "ToString", "GetMetaData",
                          "MakeParameters", "PushText", "GetClass", "GetComponent", "GetParent", "GetInstance",
                          "IsKindOf", "IsFinalKindOf", "GetID", "FromVariants", "ToVariants", "GetSignals",
                          "GetMessage", "GetKey", "GetSubTypeID", "GetValueTypeID", "CreateComponent")) or (
            method == owner.rpartition("::")[2] or method in ("begin", "end", "size", "Uninitialize", "Create")
            or " eastl::" in name):
        return "plumbing"
    if head.startswith("GameEffects::Objects::") or method.startswith(("Get", "Edit")):
        return "access-or-adapter"
    if size <= 8:
        return "short-body"
    if name.startswith(("GameCore::Reporting::", "GameCore::Messages::", "GameCore::Shared::")):
        return "report-or-message"
    return "review"


# Separate address coverage from estimates of work. The role screen applies
# to every missing node, independently of which traversal admitted it.
def role(name, size, reason):
    if library_owner(name):
        return "library"
    head = name.partition("(")[0]
    owner, _, method = head.rpartition("::")
    # These XP2 bodies only open the tuner script context or format confirmation text.
    # Keep the walk through their callees, including the espionage outcome queries.
    if head in ("GameCore::Tuner::Manager::Initialize",
                "GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText"):
        return "output"
    if head.startswith("GameCore::Game::GlobalParameters::"):
        return "global"
    if head.startswith(("GameCore::Definition::Repository::", "GameCore::Definitions::")):
        return "catalog-owner"
    if head.startswith("GameCore::Definition::"):
        if "<" in head:
            if method in ("begin", "end"):
                return "catalog-iterator"
            if method.startswith(("~", "DefinitionCollection")) or method == "clear":
                return "catalog-storage"
            return "catalog-lookup"
        if method in ("GetCollectionIndex", "GetTypeHash", "GetTypeName", "GetDatabaseRowId"):
            return "catalog-id"
        if method.startswith(("GetName", "GetDescription", "GetIcon", "GetTooltip")):
            return "catalog-label"
        return "definition"
    if head.startswith("GameCore::Configuration::") and "<" not in head:
        return "configuration"
    if head.startswith("GameCore::Utilities::WeightedVector<") and method in (
            "GetTotalWeight", "ChooseByWeight", "ChooseAtRandom", "RemoveAtRandom"):
        return "weighted"
    if reason == "access-or-adapter" and not re.search(
            r"Log|Text|Name|Description|Visualization|Adjective|Hero|Observer|GameSummary|LocalOptions|String", head):
        return "effect-adapter" if head.startswith("GameEffects::") else "game-access"
    if reason == "review" or reason == "short-body":
        if re.search(r"PreviewText|Logging|Stopwatch|Summary|Notification|Description|Visual|"
                     r"Name|Scripting|Tutorial|Censorship|Observer|::Reporting|::IsHero", head):
            return "mixed"
        if "::operator()(" in name:
            return "inline-listener"
        if head.startswith("GameEffects::"):
            return "effect-adapter"
        return "other-body"
    if reason == "plumbing" and size > 64 and method == owner.rpartition("::")[2]:
        return "constructor"
    if reason == "report-or-message" and "::Notification::" in head:
        return "notification"
    return reason


# Native per-address accounting scenarios. These sets deliberately include
# accessors, specializations and adapters that may have no standalone work.
RUNTIME = {"behavior", "listener", "wiring", "conditional", "inline-listener", "weighted",
           "effect-adapter", "game-access", "other-body", "constructor", "notification"}
CATALOG = {"definition", "global", "catalog-id", "catalog-lookup", "configuration"}


def sensitivity(names, sizes, graph, status, paths, extended, stop, roles):
    # A stress test of unresolved virtual sites. Add all slots on known
    # gameplay receivers, including slots with no witnessed use, as roots.
    candidates = {r["class"] for r in read("virtual") if r["source"] in paths and
                  r["selection"] in ("registered", "compatible", "active", "command", "configured")}
    extra = {r["target"]: "unseen-slot" for r in read("slots")
             if r["owner"] in candidates and r["target"] and
             (inv.DOMAIN.match(r["owner"]) or r["owner"].startswith("GameEffects::")) and
             not re.search(r"::(?:~|Read|Write|Load|Uninitialize|InitializePostLoad|Serialize|Deserialize|"
                           r"GetMetaData|ToString|PushText|GetType|GetName|GetDescription|GetHelp|"
                           r"RestoreVisual|InitializeVisual)", names[r["target"]].partition("(")[0])}
    # Keep catalog construction outside the stress test too.
    dbstop = {a for a, n in names.items() if n.startswith("GameCore::Definition::") and
              re.search(r"CollectionBuilder|::(?:Build|AssignProperty|ResolveProperties|Set|Initialize|Read|Write)",
                        n.partition("(")[0])}
    widened = walk(dict.fromkeys(paths, "stock") | extra, graph, stop.keys() | (dbstop - paths.keys()), 4)
    from_record = {dst for a in paths.keys() & status.keys() for rank, _, dst, _ in graph.get(a, ()) if rank == 0}
    scenarios = {}
    for key, addresses in (("direct_from_record", from_record & paths.keys()), ("walk", paths.keys()),
                           ("extra_record_roots", extended.keys() - paths.keys()),
                           ("extra_slots", widened.keys() - paths.keys())):
        absent = addresses - status.keys()
        tally = Counter(roles[a] for a in absent)
        scenarios[key] = dict(total=len(addresses), records=len(addresses & status.keys()),
                              runtime=sum(tally[k] for k in RUNTIME),
                              logic_review=sum(roles[a] in {"behavior", "listener", "conditional", "wiring"}
                                               or (roles[a] in RUNTIME - {"constructor"} and sizes[a] > 16)
                                               for a in absent),
                              catalog=sum(tally[k] for k in CATALOG), by_role=tally,
                              substantial=Counter(roles[a] for a in absent if sizes[a] > 16
                                                  and roles[a] in RUNTIME | CATALOG))
    # Decoding all native DB builders would be a distinct scope. Count only
    # builders whose non-template record type also appears in this walk.
    used = {names[a].partition("(")[0].rpartition("::")[0] for a in paths
            if names[a].startswith("GameCore::Definition::")}
    builders = {a for a, n in names.items() if n.startswith("GameCore::Definition::") and
                n.partition("(")[0].endswith("CollectionBuilder::BuildDefinition") and
                n.partition("(")[0].removesuffix("CollectionBuilder::BuildDefinition") in used}
    scenarios["builders"] = Counter(status.get(a, "absent") for a in builders)
    unknown = Counter()
    for r in read("indirect"):
        src, receiver = r["source"], r["receiver"]
        if src not in paths or int(r["candidate_targets"]):
            continue
        if receiver.startswith(("Database::", "Serialization::", "GameCore::Interfaces::", "FGameSync", "std::")):
            unknown["library-or-host-type"] += 1
        elif src in status:
            unknown["recorded-caller"] += 1
        elif names[src].startswith(("GameCore::", "GameEffects::")) and "<" not in names[src].partition("(")[0]:
            unknown["other-named-caller"] += 1
        else:
            unknown["shared-or-template"] += 1
    scenarios["unresolved"] = unknown
    scenarios["records_elsewhere"] = Counter(stop.get(a, "not-reached") for a in status.keys() - paths.keys())
    return scenarios, from_record, widened


def implementation_work(names, roles, status, paths, extended, widened):
    """Count distinct C++ tasks and keep each closure linked to its enclosing function."""
    candidates = {a for a in set(extended) | set(widened) | set(paths)
                  if a not in status and roles[a] in RUNTIME | CATALOG}
    parents = {r["rva"]: r["home"].split("#")[1] for r in read("scaffold_outside", ROOT / "docs")
               if r["disposition"] == "lambda"}
    # Sensitivity walks can reach closures that were outside the original import.
    # Match the entire signature, including overloads. Keep ambiguous cases open.
    signatures = {}
    for a in candidates - parents.keys():
        owner = re.split(r"::(?:\$_|\{lambda)", names[a], maxsplit=1)[0]
        if owner != names[a]:
            signatures[a] = owner
    if signatures:
        matches = {signature: set() for signature in signatures.values()}
        for row in read("symbols"):
            if row["symbol"] in matches:
                matches[row["symbol"]].add(row["rva"])
        for a, signature in signatures.items():
            if len(matches[signature]) == 1:
                parents[a] = next(iter(matches[signature]))
    rows = []
    counts = {}
    for mode, selected in (("stock", candidates.intersection(paths)), ("broader", candidates)):
        tasks = set()
        for a in sorted(selected):
            owner = parents.get(a, a)
            if owner not in status:
                tasks.add(owner)
            rows.append((mode, a, roles[a], owner, status.get(owner, "pending"), names[owner]))
        counts[mode] = dict(selected=len(selected), closures=len(selected & parents.keys()),
                            pending=len(tasks), partial_parents=len({parents[a] for a in selected & parents.keys()
                                                                   if status.get(parents[a]) == "partial"}))
    table("implementation", "mode rva role owner_rva owner_status owner_symbol", rows)
    return counts


def gameplay_edges(callbacks):
    graph = defaultdict(list)
    for r in read("direct"):
        if r["target"]:
            graph[r["source"]].append((0, r["site"], r["target"], r["kind"]))
    for r in read("virtual"):
        if selected_virtual(r):
            rank = 1 if r["old"] == "1" else 2
            graph[r["source"]].append((rank, r["site"], r["target"], "virtual"))
    for r in callbacks + list(read("members")):
        graph[r["source"]].append((3, r["site"], r["target"], r.get("kind", "virtual-member")))
    samples = set()
    for r in read("observed"):
        samples.add((r["site"], r["child"]))
        graph[r["source"]].append((4, r["site"], r["child"], "stack-descendant"))
    return graph, samples


def main():
    require(json.loads((OUT / "summary.json").read_text())["sha256"] == MODULE, "wrong graph")
    names, sizes = {}, {}
    for r in read("symbols"):
        names.setdefault(r["rva"], r["symbol"])
        sizes[r["rva"]] = int(r["size"])
    status, digest = records(names)
    old = {r["rva"]: r for r in read("functions", inv.OUT)}
    work = {a for a, r in old.items() if r["class"] in ("confirmed", "candidate")}
    callbacks = list(read("callbacks"))
    enabled, inactive, availability = stock_callbacks(names, callbacks)
    stop = {a: why for a, n in names.items() if (why := boundary(n))}
    stop.update(dict.fromkeys(inactive, "unused-rule"))
    graph, samples = gameplay_edges(callbacks)
    roots = {hex(a): tag for a, tag in inv.select_roots({int(a, 16): n for a, n in names.items()}, inv.ROOTS).items()
             if tag != "snapshot"}
    roots.update({r["target"]: "script" for r in read("scripts", inv.OUT) if r["kind"] == "binding"})
    rules = {r["class"]: r["id"] for r in read("registrations") if not r["site"]}
    for r in read("slots"):
        a = r["target"]
        if r["owner"] in rules and a and not re.search("::~|MetaData|Text|ToString", names[a]):
            roots.setdefault(a, "configured-slot")
    selected = evidence(names, sizes, status, graph, enabled)
    tiers, counts = {}, {}
    for level, mode in enumerate(("direct", "old-slots", "typed", "callbacks", "stack")):
        paths = walk(roots, graph, stop, level)
        for a in paths:
            tiers.setdefault(a, mode)
        counts[mode] = dict(entries=len(paths), records=len(paths.keys() & status.keys()),
                            missing=Counter(selected[a][0] for a in paths.keys() & selected.keys() - status.keys()))
    # Sensitivity test only. A documented routine can have callers outside the chosen roots.
    extended = walk(roots | dict.fromkeys(status, "record"), graph, stop, 4)
    groups, reasons = {}, {}
    rows, action = [], []
    for a, n in names.items():
        if a in stop:
            group, reason = "excluded", stop[a]
        elif a in selected:
            group, reason = selected[a]
        elif a in status:
            group, reason = "record", status[a]
        else:
            group, reason = "unclassified", residual(n, sizes[a])
        groups[a], reasons[a] = group, reason
        depth, parent, site, via = paths.get(a, extended.get(a, ("", "", "", "")))
        tier = tiers.get(a, "record-only" if a in extended else "outside")
        row = (a, status.get(a, "absent"), group, reason, tier, depth, parent, site, via,
               old.get(a, {}).get("class", ""), sizes[a], n)
        rows.append(row)
        if status.get(a) == "partial" or (a not in status and a in selected):
            action.append(row)
    roles = {a: role(n, sizes[a], reasons[a]) if groups[a] == "unclassified" else groups[a]
             for a, n in names.items()}
    scenarios, from_record, widened = sensitivity(names, sizes, graph, status, paths, extended, stop, roles)
    table("coverage", "rva role walk direct_from_record record_roots extra_slots bytes symbol", (
        (a, roles[a], int(a in paths), int(a in from_record), int(a in extended),
         int(a in widened and a not in paths), sizes[a], n)
        for a, n in names.items() if a not in status and a not in stop))
    (OUT / "sensitivity.json").write_text(json.dumps(scenarios, indent=2, sort_keys=True) + "\n")
    fields = "rva status group reason reach depth parent site via old_class bytes symbol"
    table("scope", fields, rows)
    table("review", fields, sorted(action, key=lambda r: (r[2], r[3], r[0])))
    missing = paths.keys() - status.keys()
    require(not selected.keys() - paths.keys() - status.keys(), "reviewed gap lacks a path")
    require("0x291f5a0" in paths and "0x29a9cc0" in paths, "air or notification path lost")
    require("0x26472e0" not in paths, "optional economy active")
    require("0x2bd5f10" in paths and "0x2842ed0" in paths and "0x2843050" not in paths,
            "stock rule filter changed")
    work_counts = implementation_work(names, roles, status, paths, extended, widened)
    summary = dict(implementation=work_counts, records=Counter(status.values()), records_sha256=digest, roots=Counter(roots.values()),
                   old_worklist=Counter(status.get(a, "absent") for a in work),
                   modes=counts, missing_groups=Counter(groups[a] for a in missing),
                   reviewed=Counter(reasons[a] for a in missing & selected.keys()),
                   outside_reviewed=sorted(selected.keys() - paths.keys() - status.keys()),
                   partial_in_walk=sum(status.get(a) == "partial" for a in paths),
                   old_absent=Counter(reasons[a] for a in work - status.keys()),
                   remaining=Counter(reasons[a] for a in missing - selected.keys()),
                   record_only=Counter(reasons[a] for a in extended.keys() - paths.keys() - status.keys()),
                   excluded=Counter(stop.values()), stock_tables=availability,
                   sampled_pairs=len(samples), supported_pairs=len({(r["site"], r["child"]) for r in read("observed")
                                                                   if r["compatible"] == "1"}),
                   sites=Counter("typed" if int(r["candidate_targets"]) else "unresolved"
                                 for r in read("indirect") if r["source"] in paths))
    report = json.dumps(summary, indent=2, sort_keys=True)
    (OUT / "scope.json").write_text(report + "\n")
    print(report)


if __name__ == "__main__":
    main()
