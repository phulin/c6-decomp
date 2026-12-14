"""XP2 NPC graph closure from saved listeners, observed callers and configured tree nodes."""
from bisect import bisect_right
from collections import defaultdict
import json
import sqlite3

from graph import MODULE, prior_re, read, require, table
from graph_scope import gameplay_edges, walk, residual, role, RUNTIME, CATALOG

ART = prior_re.STUDY / "artifacts"
AI = "GameCore::AI::"
BT = AI + "BehaviorTree::"
# Only nonliteral database node names need a translation. Entry addresses
# come from InitializeUpdateFunctions references, never from an owner sweep.
ALIASES = {
    "Barbarian Spawn Change": "BarbarianSpawnRateNode",
    "Barbarian Raid Check": "BarbarianRaidingScoreNode",
    "Turn Limiter": "TurnLimitDecorator",
    "Operation Defend Units": "OperationProtectUnits",
    "Operation Pillage": "OperationPillageCityNode",
    "In Difficulty Range": "DifficultyDecorator",
    "Find Unit Targets": "FindTargetsNode",
}


def tree_roots(names, refs):
    db = ART / "linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite"
    con = sqlite3.connect(db.as_uri() + "?immutable=1&mode=ro", uri=True)
    operations = dict(con.execute("SELECT OperationName, BehaviorTree FROM AiOperationDefs"))
    trees = defaultdict(set)
    for scout, raid, assault in con.execute("SELECT ScoutingBehaviorTree, RaidingBehaviorTree, CityAttackOperation FROM BarbarianTribes"):
        trees["barb"].update((scout, operations[raid], operations[assault]))
    for leader, tree in con.execute("""SELECT l.LeaderType, t.TreeName FROM AiLists l
            JOIN AiFavoredItems i ON i.ListType=l.ListType JOIN TriggeredBehaviorTrees t ON i.Item=t.TriggerType
            WHERE l.System='TriggeredTrees' AND i.Favored=1"""):
        if leader in ("TRAIT_LEADER_BARBARIAN", "MINOR_CIV_DEFAULT_TRAIT"):
            trees["barb" if leader == "TRAIT_LEADER_BARBARIAN" else "minor"].add(tree)
    methods = defaultdict(set)
    for src, dst in refs:
        if names[src] == BT + "BehaviorTree::InitializeUpdateFunctions()" and names[dst].startswith(BT):
            owner, method = names[dst][len(BT):].partition("(")[0].split("::")[-2:]
            if method not in ("Log", "DefaultLogFunction"):
                methods[owner].add(dst)
    roots = defaultdict(dict)
    for kind, selected in trees.items():
        for tree in sorted(selected):
            for node, in con.execute("SELECT DISTINCT NodeType FROM BehaviorTreeNodes WHERE TreeName=?", (tree,)):
                literal = node.replace(" ", "")
                owner = ALIASES.get(node, literal if literal in methods else literal + "Node")
                require(owner in methods, f"no node registration for {node} in {tree}")
                for a in methods[owner]:
                    roots[kind][a] = tree + "/" + node
    con.close()
    return roots


def city_callers(scope):
    starts = sorted(int(a, 16) for a in scope)
    result = {}
    for f in sorted(ART.glob("stock-city-state-*/events.jsonl")):
        pins = json.loads(f.with_name("source-pins.json").read_text())["files"]
        require(MODULE in pins.values(), f"wrong image for {f}")
        for line in f.read_text().splitlines():
            event = json.loads(line)
            if "owner" in event and event["owner"] not in range(8, 20):
                continue
            if "caller" not in event:
                continue
            pc = int(event["caller"], 16)
            i = bisect_right(starts, pc) - 1
            a = hex(starts[i])
            if starts[i] <= pc < starts[i] + int(scope[a]["bytes"]) and scope[a]["symbol"].startswith(AI):
                result[a] = f.parent.name + "/" + event["event"] + "@" + hex(pc)
    require(result, "no recorded city-state callers")
    return result


def main():
    scope = {r["rva"]: r for r in read("scope")}
    names = {a: r["symbol"] for a, r in scope.items()}
    refs = [(r["source"], r["target"]) for r in read("references") if r["role"] == "function" and r["target"] in names]
    trees = tree_roots(names, refs)
    saved = json.loads((ART / "linux-campus-turn/natural-1/turn-npc63.json").read_text())
    require(saved["gamecore_sha256"] == MODULE and saved["owner"] == 63, "wrong barbarian input")
    listeners = {r["member"] or r["invoke"]: r["kind"] for k in ("priorities", "off_turn") for r in saved[k]}
    phases = {dst: names[src] for src, dst in refs if names[src] == AI + "Control::Manager::InitializePostLoad()"
              and names[dst].startswith(AI) and "::DoTurn" in names[dst]}
    controllers = {a: "turn dispatch" for a in ("0x201e880", "0x201eb70", "0x201edb0")}
    city = city_callers(scope)
    barb = {a: k for a, k in listeners.items() if k == "Barbarian"} | trees["barb"]
    minor = city | trees["minor"]
    specific = barb | minor
    full = specific | controllers | phases | listeners
    require(phases and all(a in names for a in full), "missing turn listener")
    graph, _ = gameplay_edges(list(read("callbacks")))
    stop = {a for a, r in scope.items() if r["group"] == "excluded" and r["reason"] != "policy"}
    stock = {a for a, r in scope.items() if r["reach"] not in ("outside", "record-only")}
    cases = {"barbarian": barb, "city-state": minor, "combined": specific, "listeners": full}
    table("npc_roots", "scenario rva evidence symbol",
          ((key, a, roots[a], names[a]) for key, roots in cases.items() for a in sorted(roots)))
    rows, totals = [], []
    roles = {r["rva"]: r["role"] for r in read("coverage")}
    for a, r in scope.items():
        if r["reason"] == "policy" and r["status"] == "absent":
            size = int(r["bytes"])
            roles[a] = role(names[a], size, residual(names[a], size))
    unresolved = defaultdict(set)
    for r in read("indirect"):
        if r["candidate_targets"] == "0":
            unresolved[r["source"]].add(r["site"])
    for level, tier in ((0, "direct"), (2, "virtual"), (3, "callback"), (4, "stack")):
        selected = {}
        for case, roots in cases.items():
            require(not stop.intersection(roots), "excluded root")
            paths = walk(roots, graph, stop, level)
            delta = (paths.keys() - stock) & roles.keys()
            work = {a for a in delta if roles[a] in RUNTIME | CATALOG}
            selected[case] = work
            totals.append((case, tier, len(roots), len(paths), len(delta), len(work),
                           sum(roles[a] in RUNTIME for a in work), sum("$" not in names[a] for a in work),
                           sum(int(scope[a]["bytes"]) for a in work), sum(len(unresolved.get(a, ())) for a in work)))
            print(*totals[-1])
            for a in sorted(delta):
                chain = [a]
                while paths[chain[-1]][1]:
                    chain.append(paths[chain[-1]][1])
                rows.append((case, tier, a, roles[a], int(a in work), chain[-1], paths[a][0], paths[a][3],
                             " ".join(reversed(chain)), names[a]))
        require(selected["combined"] == selected["barbarian"] | selected["city-state"], "inconsistent union")
        require(selected["combined"] <= selected["listeners"], "lost listener paths")
    table("npc_summary", "scenario tier roots reached absent screened runtime nonclosure bytes no_virtual_target", totals)
    table("npc_policy", "scenario tier rva role screened root depth via path symbol", rows)


if __name__ == "__main__":
    main()
