"""Attach XP2 catalog scope and implementation evidence independently of matching.

Scope means included in the reconstruction workload, never proven execution
in a gameplay scenario. No rule here reads comparison results.

* docs/functions, including native/, overrides older implementation evidence.
  Partial wins conflicting records. Scaffold and pending data fill gaps.
* Existing project records and primary runtime worklist entries are in.
  Standalone ledger exclusions are out. Closures and local types inherit scope
  from an included parent via a recorded address or unique full signature.
  For unit-local Lua helpers use docs/runtime_lua_helpers.tsv. Each row
  groups XP2 lua-paths.tsv evidence by original helper, compilation unit
  and overload (PKc/i/f/d/b for Push, S for DecodeS32). Weak coalescing
  makes the linked terminal address unreliable for identifying the copy.
  Exclude a copy only when all known triggers have explicit out decisions.
* Final pending decisions override those defaults. docs/runtime_exclusions.tsv
  records the out RVAs from target/graph/pending_settled.tsv with short rule
  categories. The corresponding in RVAs are in docs/runtime_worklist.tsv.
  Use the full local table when available for updated decisions. Regenerate
  by running python3 -B tools/reconstruction/match_scope.py from a checkout
  with a current target/graph/pending_settled.tsv and reviewing the output
  before replacing docs/runtime_exclusions.tsv.
* Library exclusions take priority, including generic templates hidden by an
  older implementation record in classification.tsv. The game-specific trade
  vertex hash is defined by XP2. A game type in an argument alone is never
  evidence of ownership. Missing evidence leaves the relevant label unknown.
"""

from collections.abc import Mapping
from pathlib import Path
import re

from progress import function_tables, records
from classification import classify
from library_symbols import callable_name


def _rows(path, result):
    if path.is_file():
        for row in records(path):
            if row["rva"] in result:
                yield row["rva"], row


def _owners(result, symbols, parents):
    """Replay the ledger's alias rules and locate unambiguous closure owners."""
    signatures = {}
    local = {}
    for rva, names in symbols.items():
        aliases = [names] if isinstance(names, str) else list(names)
        if not aliases:
            continue
        for name in aliases:
            if signatures.setdefault(name, rva) != rva:
                signatures[name] = None

        entry = result[rva]
        status, reason = classify(enumerate(aliases))
        if status == "library code":
            # Defined in native/src/VertexToIndex.inl, outside EASTL.
            if not any(callable_name(name).startswith("eastl::hash<GameCore::Trade::Vertex>")
                       for name in aliases):
                entry.update(scope="library", reason=reason)
            continue
        if status == "out-of-scope" and entry["implementation"] == "unknown":
            entry.update(scope="out", reason=reason)
        if rva not in parents:
            owners = {re.split(r"(?<=\))::|(?<=\) const)::", name, maxsplit=1)[0] for name in aliases}
            if len(owners) == 1 and owners.isdisjoint(aliases):
                local[rva] = owners.pop()

    for rva, signature in local.items():
        if parent := signatures.get(signature):
            parents[rva] = parent


def annotations(root, addresses):
    """Accept hex RVAs or a mapping from hex RVAs to demangled ELF aliases.

    Return one annotation per unique input RVA. Read only files beneath
    root. Supply aliases for library and closure decisions in a clean tree.
    """
    root = Path(root)
    result = {rva: dict(scope="unknown", implementation="unknown", reason="no scope decision")
              for rva in addresses}
    if not result:
        return result

    for path in function_tables(root):
        for rva, row in _rows(path, result):
            status = row["status"]
            if status not in ("implemented", "partial"):
                raise ValueError(f"{path}: invalid implementation status {status!r}")
            if result[rva]["implementation"] != "partial":
                result[rva].update(scope="in", implementation=status, reason="documented project work")

    for rva, _ in _rows(root / "docs/scaffold_inventory.tsv", result):
        if result[rva]["implementation"] == "unknown":
            result[rva]["implementation"] = "pending"

    graph = root / "target/graph"
    parents = {}
    symbols = ({rva: names for rva, names in addresses.items() if names}
               if isinstance(addresses, Mapping) else {})
    for rva, row in _rows(graph / "classification.tsv", result):
        entry = result[rva]
        status = row["status"]
        if status in ("implemented", "pending", "partial") and entry["implementation"] in ("unknown", "pending"):
            entry["implementation"] = status
            if status != "pending":
                entry.update(scope="in", reason="documented project work")
        if status == "library code":
            entry.update(scope="library", reason=row["reason"])
        elif status == "out-of-scope" and entry["implementation"] == "unknown":
            entry.update(scope="out", reason=row["reason"])
        if row.get("parent_rva"):
            parents[rva] = row["parent_rva"]
        if row.get("symbol") and rva not in symbols:
            symbols[rva] = row["symbol"].split(" | ")

    for rva, row in _rows(root / "docs/scaffold_outside.tsv", result):
        if row["disposition"] == "library":
            result[rva].update(scope="library", reason=row["evidence"])
        elif row["disposition"] == "lambda":
            parents[rva] = row["home"].partition("#")[2]
            result[rva].update(scope="out", reason="closure belongs to enclosing function")

    _owners(result, symbols, parents)

    for rva, row in _rows(root / "docs/runtime_worklist.tsv", result):
        entry = result[rva]
        if entry["implementation"] in ("unknown", "pending"):
            entry["implementation"] = "partial" if row.get("scaffold") == "partial" else "pending"
        if entry["scope"] != "library":
            entry.update(scope="in", reason=f"runtime worklist ({row['tier']})")
        for child in re.findall(r"0x[0-9a-f]+", row.get("folded_rvas", "")):
            parents[child] = rva

    settled = {}
    for path in (root / "docs/runtime_exclusions.tsv", graph / "pending_settled.tsv"):
        if not path.is_file():
            continue
        for row in records(path):
            rva = row["rva"]
            scope = row.get("scope", "out")
            if scope not in ("in", "out"):
                raise ValueError(f"{rva}: invalid settled scope {scope!r}")
            if rva not in settled or settled[rva][0] != scope:
                settled[rva] = scope, row.get("rule") or row["category"]

    for rva, (scope, reason) in settled.items():
        if rva not in result:
            continue
        entry = result[rva]
        if entry["implementation"] == "unknown":
            entry["implementation"] = "pending"
        if entry["scope"] != "library" and (scope == "out" or entry["scope"] != "in"):
            entry.update(scope=scope, reason=reason)

    for rva, owner in parents.items():
        if (rva in result and rva not in settled and result[rva]["scope"] in ("unknown", "out")
                and owner in result and result[owner]["scope"] == "in"):
            result[rva].update(scope="in", reason=f"helper of {owner}")

    for rva, row in _rows(root / "docs/runtime_lua_helpers.tsv", result):
        callers = row["callers"].split()
        if (callers and rva not in settled and result[rva]["scope"] != "library"
                and all(a in settled and settled[a][0] == "out" for a in callers)):
            result[rva].update(scope="out", reason=f"all Lua triggers excluded in {row['xp2_unit']}")
    return result


def exclusions(path):
    """Keep one concise category for each settled exclusion. Fail on new rules."""
    categories = {
        "reached only from UI, scripts or the host": "ui-script-host",
        "logging or debug output": "diagnostics",
        "major-civilization AI or registration only; no NPC call path": "major-ai",
        "unreachable from gameplay, NPC roots and their static objects": "unreachable",
        "pending_scope: formatting, debug rendering or presentation endpoint": "presentation",
        "pending_scope: editor, achievements, summary or text presentation": "editor-or-summary",
        "pending_scope: retired promise record, no migration target": "retired-promise",
        "pending_scope: world editor operations and editing state": "world-editor",
    }
    for row in records(path):
        if row["scope"] == "out":
            rule = row["rule"]
            if rule.startswith("AI analyzer for "):
                category = "inactive-analyzer"
            elif rule.startswith("pending_scope: major decision gated by IsMajor"):
                category = "major-only"
            else:
                category = categories[rule]
            yield row["rva"], category


if __name__ == "__main__":
    rows = sorted(exclusions(Path("target/graph/pending_settled.tsv")))
    print("rva\tcategory")
    for address, category in rows:
        print(address, category, sep="\t")
