"""Audit XP2 indirect sites after graph_scope.py, without adding speculative edges."""
import json
from collections import Counter, defaultdict

from graph import OUT, read, require, table
from graph_scope import selected_virtual


def classify(edges, excluded):
    # Multiple concrete types can implement a slot at the same address.
    candidates = {e["target"] for e in edges}
    chosen = {e["target"] for e in edges if selected_virtual(e)}
    retained = chosen - excluded
    if not candidates:
        state = "no-candidate"
    elif not chosen:
        state = "class-filtered"
    elif not retained:
        state = "boundary-filtered"
    elif len(retained) == 1:
        state = "single"
    else:
        state = "multiple"
    return state, candidates, retained


def sample_status(child, candidates, retained, jumps):
    if child in retained:
        return "retained"
    if child in candidates:
        return "filtered"
    # A perf stack can omit tail frames. Report a possible explanation,
    # never use this path to assert a direct virtual call.
    pending = list(retained)
    seen = set(retained)
    while pending:
        for target in jumps.get(pending.pop(), ()):
            if target == child:
                return "possible-tail"
            if target not in seen:
                seen.add(target)
                pending.append(target)
    return "different-child" if candidates else "no-candidate"


def main():
    scope = {r["rva"]: r for r in read("scope")}
    excluded = {a for a, r in scope.items() if r["group"] == "excluded"}
    sites = {r["site"]: r for r in read("indirect")}
    slots = {(r["address_point"], r["slot"]): (r["owner"], r["target"]) for r in read("slots")}
    # Inspect all address points at the same displacement, including types
    # omitted by receiver inference. Matching offsets alone never add edges.
    owners = defaultdict(set)
    for (_, offset), (owner, target) in slots.items():
        if target:
            owners[offset, target].add(owner)
    edges = defaultdict(list)
    for row in read("virtual"):
        pc = row["site"]
        site = sites[pc]
        require((site["source"], site["displacement"], site["receiver"]) ==
                (row["source"], row["slot"], row["receiver"]), f"receiver mismatch at {pc}")
        require(slots.get((row["address_point"], row["slot"])) == (row["class"], row["target"]),
                f"slot mismatch at {pc}")
        edges[pc].append(row)
    samples = defaultdict(Counter)
    for row in read("observed"):
        pc = row["site"]
        require(sites[pc]["source"] == row["source"], f"sample source mismatch at {pc}")
        samples[pc][row["child"]] += int(row["samples"])
    jumps = defaultdict(set)
    for row in read("direct"):
        if row["kind"] == "jmp" and row["target"]:
            jumps[row["source"]].add(row["target"])
    counts, matches, stock_matches = Counter(), Counter(), Counter()
    details, observations = [], []
    for pc, site in sites.items():
        src = site["source"]
        caller = scope[src]
        stock = caller["reach"] not in ("outside", "record-only")
        state, candidates, retained = classify(edges[pc], excluded)
        require(len(candidates) == int(site["candidate_targets"]), f"candidate mismatch at {pc}")
        if stock:
            counts[state] += 1
        for child, count in samples[pc].items():
            status = sample_status(child, candidates, retained, jumps)
            matches[status] += 1
            if stock:
                stock_matches[status] += 1
            alternatives = sorted(owners.get((site["displacement"], child), ()))
            observations.append((src, pc, int(stock), child, count, status, scope[child]["status"],
                                 scope[child]["group"], caller["symbol"], scope[child]["symbol"],
                                 site["receiver"], site["displacement"], len(alternatives),
                                 " | ".join(alternatives)))
        removed = sorted({e["selection"] for e in edges[pc] if e["target"] not in retained})
        details.append((src, pc, int(stock), caller["status"], state, site["kind"], site["operand"],
                        site["receiver"], site["displacement"], len(candidates), len(retained),
                        len(samples[pc]), ",".join(removed), caller["symbol"]))
    summary = json.loads((OUT / "scope.json").read_text())
    require(sum(counts.values()) == sum(summary["sites"].values()), "stock site count changed")
    require(sum(matches.values()) == summary["sampled_pairs"], "observed pairs changed")
    table("dispatch_sites", "source site stock caller_status state kind operand receiver slot candidates "
          "retained sampled_children dropped_selections caller", details)
    table("dispatch_samples", "source site stock child samples evidence child_status child_group caller symbol "
          "receiver slot owner_count same_slot_owners",
          observations)
    print(json.dumps(dict(stock_sites=counts, all_pairs=matches, stock_pairs=stock_matches), indent=2))


if __name__ == "__main__":
    main()
