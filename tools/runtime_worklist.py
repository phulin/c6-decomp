"""Generate a deduplicated XP2 function queue from graph, callback, script and sampling evidence."""
import csv
from collections import Counter, defaultdict
import re

from effect_coverage import rule_names, xml_rules
from graph import ROOT, read, require, table
from graph_scope import RUNTIME
from stitch_audit import collect

OUTPUT = ROOT / "docs/runtime_worklist.tsv"
SETTLED = ROOT / "target/graph/pending_settled.tsv"
# pending_settle.py rules, by the queue tier they join. Earlier rules carry
# stronger evidence of execution.
SETTLED_TIERS = (
    ("settled-sampled", ("sampled or checked execution",)),
    ("settled-npc", ("reached from NPC roots", "archive routine of an AI class", "AI helper called directly")),
    ("settled-gameplay", ("reachable from gameplay", "save-load factory", "pending_scope")),
    ("settled-analyzer", ("AI analyzer",)),
    ("settled-boundary", ("presentation or host boundary",)),
)
FAMILIES = ("GameEffects::Requirements::", "GameEffects::Collections::", "GameEffects::Effects::")
# Files can be shared between different rulesets. Prefer the least restrictive
# evidence when a method is referenced by more than one data file.
TIERS = ("stock", "dlc", "expansion1", "mode", "scenario")
COLUMNS = ("tier area rva owner method evidence entry_hits dispatch_hits bytes "
           "source test token example related_rvas origin barbarian city_state listeners lua "
           "unvisited sample folded_rvas role families confidence npc_root scaffold").split()


def tier(path):
    if "scenario" in path:
        return "scenario"
    if "_mode" in path:
        return "mode"
    if path.startswith("expansion1/"):
        return "expansion1"
    return "dlc"


def behavior(symbol):
    if not symbol.startswith(FAMILIES) or "$" in symbol:
        return None
    owner, _, method = symbol.partition("(")[0].rpartition("::")
    if method.startswith("~") or method in (
            owner.split("::")[-1], "GetTypeName", "GetTypeInfo", "PushTextArguments", "GetEffectNameTextKey",
            "GetMetaDataValue"):
        return None
    if "::DiplomacyAgenda" in owner or owner.endswith("::DiplomacyCulturalId"):
        return None
    return owner, method


def area(path):
    if "babylon_heroes" in path:
        return "heroes"
    if path.startswith("babylon/") and "leaders" not in path:
        return "great_people"
    return path.split("/")[0]


def homes(addresses, partials):
    """Resolve pending marker pairs and documented partial definitions separately."""
    problems = []
    markers = collect(ROOT, problems)
    require(not problems, "\n".join(problems))
    result = {}
    for a in addresses:
        sites = markers[a]
        pending, tests = sites["pending"], sites["test"]
        if pending or tests:
            require(len(pending) == len(tests) == 1, f"incomplete or duplicate scaffold {a}")
            require(not sites["implementation"] and a not in partials, f"mixed scaffold {a}")
            result[a] = (pending[0][1], tests[0][1], "pending")
        elif a in partials and sites["implementation"]:
            require(len(sites["implementation"]) == 1, f"ambiguous partial definition {a}")
            paths = set()
            for reference in partials[a]:
                path = reference.partition(" ")[0]
                if (path.startswith("tests/") and path.endswith(".cpp") and
                        ".." not in path.split("/") and (ROOT / path).is_file()):
                    paths.add(path)
            require(len(paths) <= 1, f"ambiguous partial tests {a}")
            result[a] = (sites["implementation"][0][1], next(iter(paths), ""), "partial")
    return result


def enclosing(scope, candidates, outside, symbols):
    """Fold lambdas and local class helpers only on a unique full signature."""
    parents = {r["rva"]: r["home"].split("#")[1] for r in outside
               if r["disposition"] == "lambda" and r["rva"] in candidates}
    signatures = {}
    for a in candidates - parents.keys():
        name = scope[a]["symbol"]
        owner = re.split(r"(?<=\))::|(?<=\) const)::", name, maxsplit=1)[0]
        if owner != name:
            signatures[a] = owner
    matches = {name: set() for name in signatures.values()}
    for row in symbols:
        if row["symbol"] in matches:
            matches[row["symbol"]].add(row["rva"])
    for a, signature in signatures.items():
        if len(matches[signature]) == 1:
            parents[a] = next(iter(matches[signature]))
    return parents


# Keep these diagnostic routines in the accounting table. Do not filter by
# prefix. MayhemTracker::LogCapture writes the tally at 0x20f58a6 before logging.
NPC_DIAGNOSTICS = {
    "0x1fff270", "0x1fff520", "0x1fd9060", "0x1ffeab0", "0x2002070", "0x1fff9f0",
    "0x200e750", "0x200bf70", "0x20601d0", "0x200e650", "0x2031270", "0x20602e0",
    "0x20605d0", "0x2117660", "0x21b9040", "0x2163cf0", "0x2160330", "0x21760c0",
    "0x2186410", "0x200c7a0", "0x21d9740",
}
# Map each reviewed move to its dispatcher in the pinned image. Remove
# the named owners, never the rest of the graph below a disabled move.
# See docs/runtime_worklist.md for the leader, agenda and registration checks.
MOVE_EDGES = {
    **dict.fromkeys((
        "0x21358a0", "0x2136af0", "0x2136de0", "0x2137110", "0x2138010",
        "0x21385c0", "0x2138af0", "0x21391d0", "0x21394e0", "0x2139860",
    ), "0x2135640"),  # Homeland::AssignMoves
    **dict.fromkeys((
        "0x2196920", "0x21977f0", "0x21987b0", "0x21998f0",
        "0x2199cf0", "0x219a1e0", "0x219a540", "0x219aba0",
    ), "0x2196510"),  # Tactical::AssignMoves
}
# Immediate callers of the four exclusive helpers. Other overloads and
# ExecuteLeaderFormationMoves (also used by Support Formation) stay eligible.
MOVE_HELPERS = {
    "0x213d030": {"0x2138af0"}, "0x213d040": {"0x2138af0"},
    "0x21738b0": {"0x2137110"}, "0x219c9d0": {"0x2196920", "0x21977f0"},
}
MOVE_AGENDA = {"0x2135460", "0x2196310", "0x215a6f0"}
# The manager at 0x2d2f690 can also call ProcessAutoActivate.
LUA_PRESENTATION = {
    "0x2985c20", "0x2a409a0", "0x2cd0320", "0x2cd0490", "0x2cd04f0",
    "0x2cd0650", "0x2d2e500", "0x2d2e550", "0x2d312b0",
}
# Only these constructor variants have been reviewed. Follow the EASTL
# helpers back to their cache consumers before removing an unvisited lead.
REFLECTION_CTORS = {
    "0x272a820", "0x272ab30", "0x272abb0", "0x272b380", "0x272b690", "0x272b710",
    "0x272ede0", "0x272f070", "0x272f0e0", "0x2747940", "0x2747bd0",
    "0x27581e0", "0x2758650", "0x2758820", "0x275e980", "0x275eed0", "0x275f580",
    "0x2764c20", "0x2764cb0", "0x27650c0", "0x27677d0", "0x2767c80",
}
CACHE_CONSUMERS = {
    "0x272a740", "0x272b310", "0x272ed90",  # EmergencyInfoCache constructors
    "0x27471a0",  # DiplomaticRelations
    "0x2757be0", "0x2757f90", "0x2758110", "0x2758120",  # GreatPeople
    "0x275dd80", "0x275dea0", "0x275e1e0", "0x2761000",  # History and MomentEntry
    "0x2764220", "0x2764320",  # NationalParks
    "0x2766d10", "0x2766e80", "0x2766e90",  # Religion
}
# Resolution::m_target dispatches through these four slots. The string
# specialization at 0x2c58420 is a bridge only, outside the 67 leads.
RESOLUTION_SLOTS = {
    "0x10": ("0x280cdc0", "GetTargetStringForUI"),
    "0x20": ("0x2c58420", "GetPossibleResolutionTargetStrings"),
    "0x28": ("0x2c58440", "GetPossibleResolutionTargetStringsForUI"),
    "0x150": ("0x2c58460", "GetChosenTargetNames"),
}
RESOLUTION_TARGETS = {
    "Player": ("0x2c584f0", "0x2c58620", "0x2c586e0", "0x2c58910"),
    "Religion": ("0x2c58b80", "0x2c58ca0", "0x2c58d60", "0x2c58fd0"),
    "Resource": ("0x2c59250", "0x2c593b0", "0x2c59470", "0x2c596e0"),
    "UnitPromotion": ("0x2c59920", "0x2c59a80", "0x2c59b40", "0x2c59db0"),
    "District": ("0x2c5a010", "0x2c5a170", "0x2c5a230", "0x2c5a4a0"),
    "Policy": ("0x2c5a700", "0x2c5a860", "0x2c5a920", "0x2c5ab90"),
    "Government": ("0x2c5adf0", "0x2c5af50", "0x2c5b010", "0x2c5b280"),
    "Project": ("0x2c5b4e0", "0x2c5b640", "0x2c5b700", "0x2c5b970"),
    "GreatWorkObject": ("0x2c5bbd0", "0x2c5bd30", "0x2c5bdf0", "0x2c5c060"),
    "GreatPersonClass": ("0x2c5c2c0", "0x2c5c420", "0x2c5c4e0", "0x2c5c750"),
    "MinorCivBonus": ("0x2c5c9b0", "0x2c5cb10", "0x2c5cbd0", "0x2c5ce40"),
    "Governor": ("0x2c5d0a0", "0x2c5d200", "0x2c5d2c0", "0x2c5d530"),
    "Yield": ("0x2c5d790", "0x2c5d8f0", "0x2c5d9b0", "0x2c5dc20"),
    "Building": ("0x2c5de80", "0x2c5dfe0", "0x2c5e0a0", "0x2c5e310"),
    "Feature": ("0x2c5e570", "0x2c5e6d0", "0x2c5e790", "0x2c5ea00"),
    "UnitOperation": ("0x2c5ec60", "0x2c5edc0", "0x2c5ee80", "0x2c5f0f0"),
}
# Exact incoming direct edges up to the cache Lua bindings. The plain
# GetPossibleResolutionTargets cache overload has no direct consumer.
RESOLUTION_CALLERS = {
    "0x280cdc0": {"0x280baf0"},
    "0x2c58420": {"0x2c4d580"}, "0x2c4d580": {"0x280ba50"},
    "0x2c58440": {"0x2c4d630"}, "0x2c4d630": {"0x280baa0"},
    "0x2c58460": {"0x280c2c0", "0x280c800"},
    "0x280ba50": set(), "0x280baa0": {"0x27b6260"},
    "0x280baf0": {"0x27b6260", "0x27b8b60", "0x27b9f00"},
    "0x280c2c0": {"0x27b8b60"}, "0x280c800": {"0x27b9f00"},
}
NPC = ("direct", "virtual", "callback", "stack")
LUA = ("current", "selected", "non-ui", "registered", "all")
ORDER = ("stock", "class-stock-path", "sample", "npc-direct", "npc-virtual", "npc-callback", "npc-stack",
         *TIERS[1:], "lua", "class-conditional", "class-review", "unvisited", "listeners", "lua-review",
         *(name for name, _ in SETTLED_TIERS))


def settled_tier(rule):
    for name, prefixes in SETTLED_TIERS:
        if rule.startswith(prefixes):
            return name
    raise AssertionError(f"unknown settled rule: {rule}")


def settled_decisions():
    """Final in/out decisions from tools/pending_settle.py, keyed by RVA."""
    require(SETTLED.is_file(), f"missing {SETTLED.relative_to(ROOT)}; run python3 -B tools/pending_settle.py")
    with SETTLED.open(newline="") as f:
        return {r["rva"]: r for r in csv.DictReader(f, delimiter="\t")}


def earliest(rows, key, levels):
    # Traversals are cumulative. Keep the narrowest search that found the
    # address, then a shortest representative path, even after folding.
    return min(rows, key=lambda r: (levels.index(r[key]), int(r["depth"]), r["path"]), default=None)


def root_kind(evidence):
    if "@0x" in evidence:
        return "recorded-caller"
    if "/" in evidence:
        return "configured-node"
    return "listener"


def split_method(symbol):
    """Separate the method outside template arguments and strip demangled return types."""
    head = symbol.partition("(")[0]
    depth = start = 0
    separator = -1
    for i, char in enumerate(head):
        if char == "<":
            depth += 1
        elif char == ">" and depth:
            depth -= 1
        elif not depth and head.startswith("::", i):
            separator = i
        elif not depth and char.isspace():
            start = i + 1
    if separator < start:
        return "", head[start:]
    return head[start:separator], head[separator + 2:]


def exclusion(a, policy, paths, script, draws, review):
    """A separate gameplay witness takes precedence over a reviewed route."""
    if a in NPC_DIAGNOSTICS:
        return "npc-diagnostic"
    if draws or review:
        return None
    if script:
        if a in LUA_PRESENTATION and script["mode"] == "registered" and not policy and not paths:
            return "lua-presentation"
        return None
    if not policy or any(r["confidence"] == "stock-path" for r in paths):
        return None
    # 0x219938e bypasses the assigned-city branch for every non-major.
    if a == "0x1fe0830":
        routes = [("0x21991a0", a)]
        reason = "major-garrison"
    # AnalyzeForces branches over the only call at 0x214a7e4 for non-majors.
    elif a == "0x214bcd0":
        routes = [("0x214a360", a)]
        reason = "major-explorers"
    # Both emergency starts require a non-target member. Invitations go
    # only to living majors. Keep the shared activation and operation code.
    elif a in {"0x2147e70", "0x214ee60"}:
        tail = ("0x2147e70",) if a == "0x2147e70" else ("0x2147e70", a)
        routes = [(caller, *tail) for caller in ("0x2149d00", "0x2062670")]
        reason = "major-emergency"
    elif a in MOVE_AGENDA:
        routes = [("0x29f7180", "0x2b318a0", "0x2b30de0")]
        reason = "major-agenda"
    elif a in MOVE_EDGES or a in MOVE_HELPERS:
        routes = [(MOVE_EDGES[m], m) for m in MOVE_HELPERS.get(a, {a})]
        reason = "unconfigured-npc-move"
    else:
        return None
    # A folded lambda can follow the reviewed call. Match whole RVAs.
    for row in policy + paths:
        chain = tuple(row["path"].split())
        if not any(chain[i:i + len(route)] == route for route in routes for i in range(len(chain))):
            return None
    return reason


def cache_constructors(scope, callers, hits=()):
    """Require every direct path to end at a reviewed cache output consumer."""
    blocked = {r["target"] for name in ("references", "pointers", "callbacks", "members", "slots", "virtual")
               for r in read(name)}
    blocked.update(hits)
    outputs = {a for a in (CACHE_CONSUMERS & scope.keys()) - blocked
               if scope[a]["group"] == "excluded" and scope[a]["reason"] == "output"
               and scope[a]["reach"] == "outside" and scope[a]["symbol"].startswith("GameCore::Cache::")}
    # A missing caller, cycle or unknown caller cannot establish exclusive use.
    pending = {a for a, parents in callers.items() if parents and a not in blocked
               and scope[a]["reach"] == "outside"
               and (a in REFLECTION_CTORS or "eastl::" in scope[a]["symbol"].partition("(")[0])}
    while batch := {a for a in pending if callers[a] <= outputs}:
        pending -= batch
        outputs.update(batch)
    return REFLECTION_CTORS & outputs


def resolution_strings(scope, callers, hits=()):
    """Check the complete reviewed output path before removing any of its leads."""
    base = "GameCore::Congress::Resolution"
    owners = {base + kind + "Target": targets for kind, targets in RESOLUTION_TARGETS.items()}
    targets = {a for group in owners.values() for a in group}
    reviewed = targets | RESOLUTION_CALLERS.keys()
    bindings = {"0x27b6260", "0x27b8b60", "0x27b9f00"}
    outputs = bindings | {"0x280ba50", "0x280baa0", "0x280baf0", "0x280c2c0", "0x280c800"}
    if (not (reviewed | bindings).isdisjoint(hits)
            or any(scope.get(a, {}).get("reach") != "outside" for a in reviewed | bindings)
            or any(callers.get(a) != RESOLUTION_CALLERS.get(a, set()) for a in reviewed)):
        return set()
    if any(scope[a]["group"] != "excluded" or scope[a]["reason"] != "output"
           or not scope[a]["symbol"].startswith("GameCore::Cache::") for a in outputs):
        return set()
    if any(r["method"] in ("GetWorldCongress", "GetResolutions", "GetReview", "GetPreviousVotesOnResolution")
           for r in read("lua_mentions")):
        return set()
    if any(r["target"] in reviewed for name in ("references", "callbacks", "members", "virtual")
           for r in read(name)):
        return set()

    # virtual.tsv has no resolved edges here. GNU objdump shows the target
    # load at +0x208 in each wrapper, including three register tail jumps.
    dispatch = {(wrapper, slot) for slot, (wrapper, _) in RESOLUTION_SLOTS.items()}
    actual = [(r["source"], r["displacement"]) for r in read("indirect") if r["source"] in reviewed]
    if len(actual) != len(dispatch) or set(actual) != dispatch:
        return set()
    if {r["derived"] for r in read("bases") if r["base"] == base + "Target"} != owners.keys():
        return set()
    expected = {(owner, slot, a) for owner, group in owners.items()
                for slot, a in zip(RESOLUTION_SLOTS, group, strict=True)}
    pointers = set()
    for r in read("slots"):
        a = r["target"]
        if a not in reviewed:
            continue
        key = r["owner"], r["slot"], a
        if (key not in expected or
                split_method(scope[a]["symbol"]) != (r["owner"], RESOLUTION_SLOTS[r["slot"]][1])):
            return set()
        expected.remove(key)
        pointers.add((hex(int(r["address_point"], 16) + int(r["slot"], 16)), a))
    stored = {(r["storage"], r["target"]) for r in read("pointers") if r["target"] in reviewed}
    if expected or stored != pointers:
        return set()
    return targets | {"0x280cdc0", "0x2c58440", "0x2c58460"}


# Getter, exported wrapper name and QueryInterface entry. Game and Player
# also query their component IDs. These edges are specific to Linux XP2.
INTERFACE_QUERIES = {
    "0x2c7b570": ("CityCommands", "0x2c7b2a0"),
    "0x2c7c120": ("CityOperations", "0x2c7beb0"),
    "0x2c7e540": ("Context", "0x2c7c7c0"),
    "0x2c86a90": ("Game", "0x2c85dc0"),
    "0x2c86ac0": ("GameEras", "0x2c88210"),
    "0x2c86ae0": ("GameHistoryManager", "0x2c88520"),
    "0x2c86b00": ("GameStats", "0x2c88cc0"),
    "0x2c86b20": ("GameTechs", "0x2c893b0"),
    "0x2c86b40": ("GameCulture", "0x2c87f30"),
    "0x2c86b60": ("GameClimateManager", "0x2c86f90"),
    "0x2c898a0": ("InfluenceMap", "0x2c896f0"),
    "0x2c8af30": ("MapFeature", "0x2c8ada0"),
    "0x2c8b790": ("MapImprovement", "0x2c8b590"),
    "0x2c8d170": ("Player", "0x2c8c3c0"),
    "0x2c8d1a0": ("PlayerCulturalIdentity", "0x2c8d830"),
    "0x2c8d1c0": ("PlayerGovernors", "0x2c8f6e0"),
    "0x2c8d1e0": ("PlayerStats", "0x2c903b0"),
    "0x2c92e30": ("ScriptSystemUtility", "0x2c92bb0"),
    "0x2c93ef0": ("UnitCommands", "0x2c93e30"),
    "0x2c94380": ("UnitOperations", "0x2c942d0"),
    "0x2c94760": ("WorldBuilder", "0x2c94620"),
}
OWNER_LABELS = {
    "0x286e550": "City::CManager::GetOwnerName(GameCore::District::Instance const*)",
    "0x286e680": "City::CManager::GetOwnerName(GameCore::City::Instance const*)",
    "0x286e6c0": "City::CManager::GetOwnerName(GameCore::Player::ComponentID const&)",
    "0x286e5d0": "City::CManager::GetOwnerCivilizationAdjective(GameCore::Player::ComponentID const&)",
    "0x2c15960": "Unit::CManager::GetOwnerName(GameCore::Unit::Instance const*)",
    "0x2c159b0": "Unit::CManager::GetOwnerName(GameCore::Player::ComponentID const&)",
    "0x2c15a50": "Unit::CManager::GetOwnerCivilizationAdjective(GameCore::Player::ComponentID const&)",
}
DEAL_LABELS = {
    "0x2c6d2d0": "Agreements", "0x2c6e450": "Captive", "0x2c6f830": "Cities",
    "0x2c702e0": "Favor", "0x2c70c20": "Gold", "0x2c71bc0": "GreatWork",
    "0x2c737c0": "Resources",
}


def accessor_evidence():
    """Return exact symbols and their reviewed consumers on the pinned build."""
    signatures = {a: "GameCore::" + name for a, name in OWNER_LABELS.items()}
    parents = {"0x2c15960": {"0x2ce5070"}, "0x290bbc0": {"0x290ba80"},
               "0x290ba80": {"0x290c460", "0x2c7c9f0"}}
    slots = {"0x2c86010": ("GameCore::Exports::Game", "0x28")}
    signatures["0x2c86010"] = "GameCore::Exports::Game::GetComponent(Types::guid_t) const"
    for a, (name, query) in INTERFACE_QUERIES.items():
        owner = "GameCore::Exports::" + name
        signatures[a] = f"GameCore::Interfaces::I{name}1::GetInterfaceId()"
        signatures[query] = owner + "::QueryInterface(Types::guid_t)"
        slots[query] = owner, "0x0"
        parents[a] = {query}
        if name.startswith("Game") and name != "Game":
            parents[a].add("0x2c86010")
            if name != "GameClimateManager":
                parents[a].add("0x2c85dc0")
        if name.startswith("Player") and name != "Player":
            parents[a].add("0x2c8c3c0")
    signatures["0x290bbc0"] = "GameCore::Interfaces::IEngineUtility1::GetInterfaceId()"
    signatures["0x290ba80"] = "GameCore::Context::Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1*)"
    base = "GameCore::Diplomacy::Deal::Item::"
    for a, kind in DEAL_LABELS.items():
        signatures[a] = base + kind + "::GetValueTypeNameID(char*, unsigned long)"
        slots[a] = base + kind, "0x70"

    # The only reviewed address-taking uses outside vtables are Lua registrations.
    bindings = {
        "0x2ce5070": ("UnitManager", "GetOwnerName", "RegisterMembers", "0x2ce49c0", "0x3b06b08"),
        "0x2caa630": ("DealItem", "GetValueTypeNameID", "PushMethods", "0x2ca9bd0", "0x3b11f48"),
    }
    for a, (owner, method, *_) in bindings.items():
        signatures[a] = f"GameCore::Lua::I{owner}::l{method}(lua_State*)"
    return signatures, parents, slots, bindings


def external_accessors(scope, callers, outgoing, hits=()):
    """Verify the reviewed ABI and display paths, including stored entry points."""
    signatures, parents, slots, bindings = accessor_evidence()
    blocked = set(hits)
    for a, symbol in signatures.items():
        row = scope.get(a, {})
        if (row.get("symbol") != symbol or row.get("reach") != "outside"
                or callers.get(a) != parents.get(a, set())):
            blocked.add(a)
        if symbol.startswith("GameCore::Exports::"):
            reason = "mode" if a == "0x2c94620" else "output"
            if row.get("group") != "excluded" or row.get("reason") != reason:
                blocked.add(a)
    blocked.update(r["child"] for r in read("observed") if r["child"] in signatures)
    for name in ("callbacks", "members", "virtual"):
        blocked.update(r["target"] for r in read(name) if r["target"] in signatures)
    refs = defaultdict(list)
    for r in read("references"):
        if r["target"] in signatures:
            refs[r["target"]].append((r["source"], r["operand"]))
    stored = defaultdict(list)
    for r in read("pointers"):
        if r["target"] in signatures:
            stored[r["target"]].append(r["storage"])
    expected = {}
    for r in read("slots"):
        a = r["target"]
        if a in signatures:
            if slots.get(a) != (r["owner"], r["slot"]) or a in expected:
                blocked.add(a)
            expected[a] = hex(int(r["address_point"], 16) + int(r["slot"], 16))
    blocked.update(slots.keys() - expected.keys())
    entries = defaultdict(list)
    for r in read("lua_entries"):
        entries[r["method"]].append((r["rva"], r["owner"], r["registration"], r["stock_script"],
                                     r["selected_name"], r["gameplay_name"]))
        if r["rva"] in signatures and (r["rva"] not in bindings or bindings[r["rva"]][1] != r["method"]):
            blocked.add(r["rva"])
    blocked_methods = {r["method"] for r in read("lua_mentions")}
    for a, (owner, method, registration, source, address) in bindings.items():
        expected[a] = address
        if refs.pop(a, []) != [(source, address)] or entries[method] != [(a, owner, registration, "0", "0", "0")]:
            blocked.add(a)
    blocked.update(refs)
    blocked.update(a for a in signatures if stored[a] != ([expected[a]] if a in expected else []))

    indirect = defaultdict(list)
    for r in read("indirect"):
        if r["source"] in signatures:
            indirect[r["source"]].append((r["site"], r["operand"]))
    # The deal binding loads +0x70 at 0x2caa666, before the buffer calls.
    dispatch = {
        "0x290ba80": [("0x290bab2", "*%r15"), ("0x290bac3", "*0x10(%rcx)"), ("0x290badb", "*0x18(%rax)")],
        "0x2caa630": [("0x2caa697", "*%r13")],
        "0x2c6d2d0": [(site, "*0x58(%rax)") for site in ("0x2c6d300", "0x2c6d344", "0x2c6d3be")],
        "0x2c6e450": [("0x2c6e457", "*%rax")],
        "0x2c6f830": [("0x2c6f858", "*0x18(%rax)"), ("0x2c6f865", "*0x18(%rax)"),
                      ("0x2c6f8f1", "*0x30(%rax)"), ("0x2c6f920", "*0x18(%rax)"),
                      ("0x2c6f997", "*0x30(%rax)"), ("0x2c6f9cb", "*0x30(%rax)")],
    }
    blocked.update(a for a in signatures if indirect[a] != dispatch.get(a, []))
    result = {}
    if "GetInterfaceId" not in blocked_methods and not entries["GetInterfaceId"]:
        for a in INTERFACE_QUERIES.keys() | {"0x290bbc0"}:
            if (a not in blocked and parents[a].isdisjoint(blocked)
                    and scope[a].get("bytes") == "21" and not outgoing.get(a)):
                result[a] = "interface-guid"
    if "0x2ce5070" in blocked:
        blocked_methods.add("GetOwnerName")
    if entries["GetOwnerCivilizationAdjective"]:
        blocked_methods.add("GetOwnerCivilizationAdjective")
    for a in OWNER_LABELS.keys() - blocked:
        method = split_method(signatures[a])[1]
        tail = "0x2b31a90" if method == "GetOwnerName" else "0x2b31ad0"
        if method not in blocked_methods and [b for kind, b in outgoing.get(a, ()) if kind == "jmp"] == [tail]:
            result[a] = "owner-label"
    base = "GameCore::Diplomacy::Deal::Item::"
    if (not blocked.intersection(DEAL_LABELS.keys() | {"0x2caa630"})
            and "GetValueTypeNameID" not in blocked_methods
            and {r["derived"] for r in read("bases") if r["base"] == base + "Instance"}
            == {base + kind for kind in DEAL_LABELS.values()}):
        result.update(dict.fromkeys(DEAL_LABELS, "deal-label"))
    return result


# The no-argument park overload has no incoming edge. The other four
# traversals originate at visual initialization or district visual replay.
VISIBILITY_REPORTS = {
    "0x2b31410": ("Player::Instance", {"0x26617c0"}),
    "0x2898630": ("City::Instance", {"0x2b31410"}),
    "0x2865260": ("City::Buildings", {"0x2898630"}),
    "0x2920a20": ("District::Instance", {"0x2898630", "0x2920990"}),
    "0x2a07040": ("Game::NationalParks", set()),
}


def visibility_reports(scope, callers, hits=()):
    """Reopen the whole reviewed chain on evidence of another entry point."""
    for a, (owner, parents) in VISIBILITY_REPORTS.items():
        row = scope.get(a, {})
        if (row.get("symbol") != f"GameCore::{owner}::RestoreVisibility()" or
                row.get("reach") != "outside" or callers.get(a) != parents or a in hits):
            return set()
    if any(r["target"] in VISIBILITY_REPORTS for name in
           ("references", "pointers", "callbacks", "members", "slots", "virtual") for r in read(name)):
        return set()
    if any(r["child"] in VISIBILITY_REPORTS for r in read("observed")):
        return set()
    if any(r["method"] == "RestoreVisibility" for name in ("lua_entries", "lua_mentions") for r in read(name)):
        return set()
    return set(VISIBILITY_REPORTS)


def expand(work, scope, done, cache_only=(), resolution_only=(), external=None, reports=()):
    npc = defaultdict(list)
    lua = defaultdict(list)
    for r in read("npc_policy"):
        if r["screened"] == "1":
            npc[r["rva"]].append(r)
    for r in read("lua_review"):
        lua[r["rva"]].append(r)
    unseen = {r["rva"]: r for r in read("unvisited") if r["role"] in RUNTIME or
              r["category"] in ("behavior-review", "access-adapter", "unconfigured-rule")}
    sample = {r["rva"]: r for r in read("sampling", ROOT / "docs")}
    expansion = defaultdict(list)
    for r in read("sampling_expansion"):
        a = r["rva"]
        chain = r["path"].split()
        require(chain and chain[0] == r["root"] and chain[-1] == a, f"invalid expansion path at {a}")
        expansion[a].append(r)
    candidates = npc.keys() | lua.keys() | unseen.keys() | sample.keys() | expansion.keys()
    parents = enclosing(scope, candidates, read("scaffold_outside", ROOT / "docs"), read("symbols"))
    members = defaultdict(set)
    for a in candidates:
        members[parents.get(a, a)].add(a)
    roots = {(r["scenario"], r["rva"]): r["evidence"] for r in read("npc_roots")}
    details = {}
    audit = []
    for a, raw in sorted(members.items()):
        policy = [r for x in raw for r in npc.get(x, ())]
        stages = {case: earliest((r for r in policy if r["scenario"] == case), "tier", NPC)
                  for case in ("barbarian", "city-state", "combined", "listeners")}
        specific = stages["combined"]
        general = stages["listeners"]
        script = earliest((r for x in raw for r in lua.get(x, ())), "mode", LUA)
        paths = [r for x in sorted(raw) for r in expansion.get(x, ())]
        selected = earliest(paths, "confidence", ("stock-path", "conditional", "review"))
        draws = sorted(x for x in raw if x in sample and sample[x]["candidate"] == "1")
        unvisited = [unseen[x] for x in sorted(raw) if x in unseen]
        review = [r for r in unvisited if r["category"] not in ("archive", "bindings-output")
                  and sample.get(r["rva"], {}).get("skip") != "1"]
        skip = exclusion(a, policy, paths, script, draws, review)
        if (a in reports and raw == {a} and review and review[0]["category"] == "behavior-review"
                and not (policy or paths or script or draws)):
            skip = "visibility-output"
        if (a in cache_only and raw == {a} and review and review[0]["role"] == "constructor"
                and review[0]["category"] == "lifecycle-service" and not (policy or paths or script or draws)):
            skip = "cache-reflection"
        if (a in resolution_only and raw == {a} and review and review[0]["category"] == "access-adapter"
                and not (policy or paths or script or draws)):
            skip = "resolution-output"
        if (external and a in external and raw == {a} and review and review[0]["category"] == "access-adapter"
                and review[0]["role"] == ("game-access" if external[a] == "interface-guid" else "access-or-adapter")
                and not (policy or paths or script or draws)):
            skip = external[a]
        if a not in done and a not in work and not skip:
            owner, method = split_method(scope[a]["symbol"])
            batch = owner.partition("<")[0].rpartition("::")[2]
            if specific or general:
                row = specific or general
                group = "npc-" + row["tier"] if specific else "listeners"
                evidence = row["scenario"] + "-" + row["tier"]
                example = roots[row["scenario"], row["root"]] + " / " + row["path"]
                path = "npc_policy.tsv"
            elif draws:
                group, evidence = "sample", "sample-review"
                example, path = sample[draws[0]]["finding"], "sampling.tsv"
            elif selected and (not script or script["mode"] not in LUA[:3]):
                group, batch = "class-" + selected["confidence"], selected["family"]
                evidence = selected["cause"]
                example = selected["evidence"] + " / " + selected["path"]
                path = "sampling_expansion.tsv"
            elif script:
                group = "lua" if script["mode"] in LUA[:3] else "lua-review"
                evidence = "lua-" + script["mode"]
                example, path = script["binding"] + " / " + script["path"], "lua_review.tsv"
            elif review:
                row = next((r for r in review if r["rva"] == a), review[0])
                group, evidence = "unvisited", row["category"]
                example, path = row["callers"] or "caller screen not applied", "unvisited.tsv"
            else:
                group = None
            if group:
                work[a] = (group, batch, owner, method, evidence, "", example, path)
        roles = {r["role"] for r in policy + unvisited + paths}
        if script:
            roles.add(script["role"])
        root = roots.get(("combined", a), roots.get(("listeners", a)))
        details[a] = (*(stages[k]["tier"] if stages[k] else "" for k in ("barbarian", "city-state", "listeners")),
                      script["mode"] if script else "", ",".join(sorted({r["category"] for r in unvisited})),
                      ",".join(draws), ",".join(sorted(raw - {a})), ",".join(sorted(roles)),
                      ",".join(sorted({r["family"] for r in paths})), selected["confidence"] if selected else "",
                      root_kind(root) if root else "")
        for x in sorted(raw):
            result = ("implemented" if a in done else work[a][0] if a in work else
                      skip or ("sample-excluded" if x in sample else unseen[x]["category"]))
            audit.append((x, a, result, int(any(r["scenario"] == "combined" for r in npc.get(x, ()))),
                          int(x in npc), int(x in lua), int(x in unseen), int(x in sample), int(x in expansion)))
    table("runtime_accounting", "rva owner_rva disposition combined listeners lua unvisited sample expansion", audit)
    require(len(audit) == len(candidates), "incomplete review accounting")
    return details


def main():
    scope = {r["rva"]: r for r in read("scope")}
    records = defaultdict(set)
    partials = defaultdict(set)
    for path in (ROOT / "docs/functions").glob("*.tsv"):
        for row in read(path.stem, path.parent):
            records[row["rva"]].add(row["status"])
            if row["status"] == "partial":
                partials[row["rva"]].add(row["test"])
    done = {a for a, states in records.items() if states == {"implemented"}}
    stock = {r["owner_rva"] for r in read("implementation")
             if r["mode"] == "stock" and r["owner_status"] == "pending"} - done
    seeds = {r["target"] for r in read("runtime_siblings") if r["status"] == "absent"} - done
    dlc = {r["target"] for r in read("runtime_dlc")} - done
    hits = defaultdict(Counter)
    for r in read("runtime_dispatch"):
        hits[r["target"]]["entry" if r["prediction"] == "entry" else "dispatch"] += int(r["hits"])
    rules = defaultdict(set)
    for token, key, _, usage, _ in xml_rules():
        # XP2 updates the Persian trait attachment to a different modifier
        # (macedonia_persia_expansion2.xml, lines 86-90).
        if key == "TRAIT_FALLBABYLON_NO_OCCUPATION_PENALTIES":
            continue
        rules[token].add((TIERS.index(tier(usage)), "expansion2" not in usage, usage, key))
    victories = defaultdict(set)
    for r in read("runtime_catalog"):
        if r["kind"] == "victory":
            victories[r["owner"]].add(r["root"])
    methods = {a: parsed for a, r in scope.items() if a not in done and
               (parsed := behavior(r["symbol"]))}
    tokens = dict(rule_names(scope, {owner for owner, _ in methods.values()}))
    work = {}
    for a, (owner, method) in methods.items():
        token = tokens.get(owner, "")
        if a in stock:
            group, batch = "stock", "victory"
            key, path = ",".join(sorted(victories[owner])), "gameplay.sqlite"
            evidence = "observed" if hits.get(a) else "stock-callback"
        elif rules.get(token) and scope[a]["group"] != "excluded":
            rank, _, path, key = min(rules[token])
            group, batch = TIERS[rank], area(path)
            evidence = "slot+xml" if a in dlc else "xml-class"
        else:
            continue
        work[a] = (group, batch, owner, method, evidence, token, key, path)

    # Follow only named gameplay mutations. In particular, do not recursively
    # expand into shared container, registry, message or host implementations.
    links = defaultdict(set)
    callers = {a: set() for a, row in scope.items() if "::Reflection::" in row["symbol"]}
    callers.update({a: set() for a in RESOLUTION_CALLERS})
    callers.update({a: set() for group in RESOLUTION_TARGETS.values() for a in group})
    callers.update({a: set() for a in VISIBILITY_REPORTS})
    accessors = accessor_evidence()[0]
    callers.update({a: set() for a in accessors})
    outgoing = defaultdict(list)
    for r in read("direct"):
        parent, child = r["source"], r["target"]
        if parent in accessors:
            outgoing[parent].append((r["kind"], child))
        if child in callers:
            callers[child].add(parent)
        if parent not in work or not child or child in done:
            continue
        t = scope[child]
        if t["group"] == "excluded":
            continue
        name = t["symbol"].partition("(")[0]
        if child in work or re.fullmatch(r"GameCore::(?:Unit|City|Player|Game)::\w+::(?:Set|Change|Grant|Remove|Add)\w+", name):
            links[parent].add(child)
    parents = defaultdict(set)
    for parent, children in links.items():
        for child in children:
            parents[child].add(parent)
    for a, sources in parents.items():
        if a not in work:
            parent = min(sources, key=lambda x: (TIERS.index(work[x][0]), x))
            group, batch, _, _, _, token, key, path = work[parent]
            owner, _, method = scope[a]["symbol"].partition("(")[0].rpartition("::")
            work[a] = (group, batch, owner, method, "direct-callee", token, key, path)

    # Additional registrations and confirmed script names outside the
    # modifier-class scan. Keep the trigger evidence when a task is completed.
    for r in read("runtime_triggers", ROOT / "docs"):
        a = r["rva"]
        require(scope[a]["symbol"].partition("(")[0] == r["symbol"], f"trigger mismatch at {a}")
        if a in done or a in work:
            continue
        owner, _, method = r["symbol"].rpartition("::")
        work[a] = (r["tier"], r["area"], owner, method, "trigger", "", r["trigger"], "runtime_triggers.tsv")

    original = set(work)
    details = expand(work, scope, done, cache_constructors(scope, callers, hits),
                     resolution_strings(scope, callers, hits), external_accessors(scope, callers, outgoing, hits),
                     visibility_reports(scope, callers, hits))
    # Settled scope is final. Drop leads that it excludes and queue every
    # included address that the evidence above did not reach.
    settled = settled_decisions()
    dropped = []
    for a in sorted(work):
        if a in settled and settled[a]["scope"] == "out":
            dropped.append((a, "settled-out", 0, 0, sum(hits[a].values()), scope[a]["symbol"]))
            del work[a]
    for a, r in settled.items():
        if r["scope"] == "in" and a not in work and a not in done:
            owner, method = split_method(r["symbol"])
            work[a] = (settled_tier(r["rule"]), r["family"], owner, method, "settled", "",
                       r["rule"].partition(":")[0], r["path"])
    paths = homes(work, partials)
    rows = []
    for a, (group, batch, owner, method, evidence, token, key, path) in work.items():
        related = parents[a] if evidence == "direct-callee" else links[a]
        source, test, scaffold = paths.get(a, ("", "", "missing"))
        require(source or a not in original, f"incomplete scaffold {a}")
        rows.append((group, batch, a, owner, method, evidence, hits[a]["entry"], hits[a]["dispatch"],
                     scope[a]["bytes"], source, test, token, key, ",".join(sorted(related)), path,
                     *details.get(a, ("",) * 11), scaffold))
    rows.sort(key=lambda r: (ORDER.index(r[0]), not r[-2], r[1], r[5] != "direct-callee", r[3],
                             not r[4].endswith("Initialize"), r[2]))
    review = []
    for a in sorted((seeds | dlc | stock | {x for x, n in hits.items() if n}) - done - work.keys()):
        r = scope[a]
        reason = r["reason"] if r["group"] == "excluded" else "slot-only"
        if a in stock:
            reason = "review-stock"
        elif a in dlc and r["group"] != "excluded":
            reason = "review-xml"
        review.append((a, reason, int(a in dlc), int(a in seeds), sum(hits[a].values()), r["symbol"]))
    review.extend(dropped)
    table("runtime_review", "rva reason xml sibling probes symbol", review)
    require(work.keys().isdisjoint(done), "completed work in queue")
    require(stock - {r[0] for r in dropped} <= work.keys(), "unhandled stock method, see runtime_review.tsv")
    with OUTPUT.open("w", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(COLUMNS)
        writer.writerows(rows)
    print(len(rows), Counter(r[0] for r in rows), Counter(r[5] for r in rows))
    print("scaffolds", Counter(r[-1] for r in rows), "NPC roots", Counter(r[-2] for r in rows if r[-2]))
    print("review", len(review), Counter(r[1] for r in review))


if __name__ == "__main__":
    main()
