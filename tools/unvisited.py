"""Group unvisited Linux XP2 entries for review. See docs/unvisited.md."""
import re
from collections import Counter

from graph import read, require, table
from graph_scope import CATALOG, RUNTIME
from library_symbols import library_owner


def category(row, configured):
    if row["status"] != "absent":
        return "documented"
    name = row["symbol"]
    if lib := library_owner(name):
        return lib
    # Match common return types on template functions, avoiding names in
    # template arguments and function parameters.
    head = name.partition("(")[0]
    stem = head.partition("<")[0].split(" ")[-1]
    owner, _, method = head.rpartition("::")
    if stem.startswith(("GameEffects::Factories::", "GameEffects::AutoRegister",
                        "GameEffects::Registry", "GameEffects::Memory::")):
        return "effect-factory"
    if stem.startswith(("GameCore::Definition::", "GameCore::Definitions::",
                        "GameCore::Game::GlobalParameters::", "GameCore::Configuration::")):
        return "catalog"
    if name.startswith(("FAuto", "AutoVariable", "Serialization::", "operator<<(AutoVariable")) or (
        stem.startswith(("Serialization::", "GameCore::Serializer::", "GameCore::IndexSerializer::"))
        or method.startswith(("Read", "Write", "Serialize", "Deserialize"))):
        return "archive"
    if name.startswith(("__cxx_global_", "_GLOBAL__sub_I_")):
        return "static-init"
    if stem.startswith(("Lua::", "GameCore::Lua::", "GameCore::Cache::", "GameCore::Exports::",
                        "GameCore::Reporting::", "GameCore::Advisor::", "GameCore::Tuner::")) or re.search(
            r"::Advisor::|::(?:toString|ToString|toLogString|PushText|RestoreVisual|InitializeVisual|"
            r"MakeYearStr|MakeDateStr)|TextKey|Tooltip|Description|Logging|Text$", stem):
        return "bindings-output"
    if row["reason"] in ("closure-storage", "shared"):
        return "other-template" if "<" in head else "other-shared"
    if method.startswith(("GetType", "GetMetaData")) or stem.startswith("GameEffects::TypeInfo"):
        return "metadata"
    if row["reason"] in ("thunk", "plumbing", "service-or-data", "script", "report-or-message"):
        return "lifecycle-service"
    if owner.startswith(("GameEffects::Effects::", "GameEffects::Collections::",
                         "GameEffects::Requirements::")) and owner not in configured:
        return "unconfigured-rule"
    if row["reason"] == "access-or-adapter":
        return "access-adapter"
    return "behavior-review"


def main():
    configured = {r["class"] for r in read("registrations") if not r["site"]}
    coverage = {r["rva"]: r for r in read("coverage") if r["walk"] == "0"}
    counts = Counter()
    stress = Counter()
    disconnected = {}
    excluded = set()
    rows = []
    for r in read("scope"):
        if r["group"] == "excluded":
            excluded.add(r["rva"])
            continue
        if r["reach"] not in ("outside", "record-only"):
            continue
        a = r["rva"]
        group = category(r, configured)
        counts[group] += 1
        slot = role = ""
        if group != "documented":
            c = coverage.pop(a)
            slot, role = c["extra_slots"], c["role"]
            if slot == "1" or r["reach"] == "record-only":
                if role in RUNTIME:
                    stress["runtime"] += 1
                    if role != "constructor" and int(r["bytes"]) > 16:
                        stress["review"] += 1
                elif role in CATALOG:
                    stress["catalog"] += 1
            elif group in ("behavior-review", "access-adapter") and int(r["bytes"]) > 16:
                disconnected[a] = "none"
        rows.append((a, group, r["status"], r["reach"], slot, role, r["bytes"], r["symbol"]))
    require(not coverage and len(rows) == len({r[0] for r in rows}), "scope and coverage disagree")
    for edge in read("direct"):
        dst = edge["target"]
        if dst in disconnected and disconnected[dst] != "non-excluded":
            disconnected[dst] = "excluded-only" if edge["source"] in excluded else "non-excluded"
    table("unvisited", "rva category status reach extra_slots role bytes symbol callers",
          ((*row, disconnected.get(row[0], "")) for row in rows))
    for group, n in counts.most_common():
        print(f"{group:22} {n:7,}")
    print(f"{'total':22} {len(rows):7,}")
    print("Additional candidates across both sensitivity scenarios", dict(stress))
    print("Direct callers for larger reviews outside both scenarios", dict(Counter(disconnected.values())))


if __name__ == "__main__":
    main()
