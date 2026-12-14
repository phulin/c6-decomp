"""Generate a deduplicated XP2 function queue from the runtime audit and DLC rules."""
import csv
from collections import Counter, defaultdict
import re

from effect_coverage import rule_names, xml_rules
from graph import ROOT, read, require, table
from stitch_audit import MARKERS

OUTPUT = ROOT / "docs/runtime_worklist.tsv"
FAMILIES = ("GameEffects::Requirements::", "GameEffects::Collections::", "GameEffects::Effects::")
# Files can be shared between different rulesets. Prefer the least restrictive
# evidence when a method is referenced by more than one data file.
TIERS = ("stock", "dlc", "expansion1", "mode", "scenario")
COLUMNS = ("tier area rva owner method evidence entry_hits dispatch_hits bytes "
           "source test token example related_rvas origin").split()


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


def homes(addresses):
    result = {}
    for folder, kind in (("src", "pending"), ("tests", "test")):
        for path in sorted((ROOT / folder).rglob("*.cpp")):
            with path.open() as f:
                for line in f:
                    if match := MARKERS[kind].match(line):
                        a = match[1]
                        if a in addresses:
                            require((a, kind) not in result, f"duplicate scaffold {a} {kind}")
                            result[a, kind] = str(path.relative_to(ROOT))
    return result


def main():
    scope = {r["rva"]: r for r in read("scope")}
    done = {r["rva"] for path in (ROOT / "docs/functions").glob("*.tsv")
            for r in read(path.stem, path.parent) if r["status"] == "implemented"}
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
    for r in read("direct"):
        parent, child = r["source"], r["target"]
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
    for a, callers in parents.items():
        if a not in work:
            parent = min(callers, key=lambda x: (TIERS.index(work[x][0]), x))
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

    paths = homes(work)
    rows = []
    for a, (group, batch, owner, method, evidence, token, key, path) in work.items():
        related = parents[a] if evidence == "direct-callee" else links[a]
        rows.append((group, batch, a, owner, method, evidence, hits[a]["entry"], hits[a]["dispatch"],
                     scope[a]["bytes"], paths[a, "pending"], paths[a, "test"], token, key,
                     ",".join(sorted(related)), path))
    rows.sort(key=lambda r: (TIERS.index(r[0]), r[1], r[5] != "direct-callee", r[3],
                             not r[4].endswith("Initialize"), r[2]))
    review = []
    for a in sorted((seeds | dlc | stock | {x for x, n in hits.items() if n}) - done - work.keys()):
        r = scope[a]
        reason = r["reason"] if r["group"] == "excluded" else "slot-only"
        if a == "0x28c6a40":
            reason = "AI-city-knowledge"
        elif a in stock:
            reason = "review-stock"
        elif a in dlc and r["group"] != "excluded":
            reason = "review-xml"
        review.append((a, reason, int(a in dlc), int(a in seeds), sum(hits[a].values()), r["symbol"]))
    table("runtime_review", "rva reason xml sibling probes symbol", review)
    require(work.keys().isdisjoint(done), "completed work in queue")
    require(stock <= work.keys(), "unhandled stock method, see runtime_review.tsv")
    with OUTPUT.open("w", newline="") as f:
        writer = csv.writer(f, delimiter="\t", lineterminator="\n")
        writer.writerow(COLUMNS)
        writer.writerows(rows)
    print(len(rows), Counter(r[0] for r in rows), Counter(r[5] for r in rows))
    print("review", len(review), Counter(r[1] for r in review))


if __name__ == "__main__":
    main()
