"""Assign generated XP2 class references to final simulator headers.

The returned mapping is deliberately a plain owner -> include/c6-relative module
path map. Exact RVA tags in the live tree take precedence over naming heuristics.
"""
from collections import Counter, defaultdict
from pathlib import Path
import re

from class_assembly import OUT, read_tsv
from inventory import ROOT

CLASS_ROWS = OUT / "classes.tsv"
METHOD_ROWS = OUT / "methods.tsv"
LAYOUT_ROWS = OUT / "layout/classes.tsv"


def snake(text):
    text = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", text)
    text = re.sub(r"([A-Z])([A-Z][a-z])", r"\1_\2", text)
    text = re.sub(r"[^A-Za-z0-9]+", "_", text).strip("_").lower()
    return text or "types"


def _live_definition_votes():
    """Collect exact RVA evidence; each occurrence votes for its logical file."""
    votes = defaultdict(Counter)
    tag = re.compile(r"^\s*// Linux XP2 RVA (0x[0-9a-fA-F]+)")
    for folder in ("include/c6", "src", "tests"):
        for path in sorted((ROOT / folder).rglob("*")):
            if path.suffix not in (".hpp", ".cpp"):
                continue
            # Tests are evidence locations, not owning production modules.
            if folder == "tests":
                continue
            rel = path.relative_to(ROOT / folder)
            mod = rel.with_suffix("").as_posix()
            for line in path.read_text(errors="replace").splitlines():
                match = tag.match(line)
                if match:
                    votes[match[1].lower()][mod] += 1
    return votes


def _heuristic(row):
    src = Path(row["file"])
    stem = snake(src.stem)
    owner = row["owner"].split("::")
    # Source directory and namespace retain useful subsystem information when
    # upstream uses broad registry/header names.
    dirs = [snake(part) for part in src.parts]
    for domain in ("AI", "Lua", "WorldBuilder", "Map", "Player", "City", "Unit",
                   "Game", "World", "Trade", "Diplomacy", "Congress", "Religion",
                   "Effects", "Requirements", "Definition", "Cache", "Memory"):
        if domain.lower() in dirs:
            stem = f"{snake(domain)}/{stem}"
            break
    else:
        ns = owner[1] if len(owner) > 1 else ""
        if ns in {"AI", "Lua", "WorldBuilder", "Map", "Player", "City", "Unit",
                  "Trade", "Diplomacy", "Congress", "Religion", "Effects",
                  "Requirements", "Definition", "Cache", "Memory"}:
            stem = f"{snake(ns)}/{stem}"
        elif ns == "GameCore" and len(owner) > 2:
            child = owner[2]
            if child in {"AI", "Map", "Player", "City", "Unit", "Trade", "Diplomacy",
                         "Congress", "Religion", "Effects", "Requirements"}:
                stem = f"{snake(child)}/{stem}"
    # Avoid tiny generic buckets by preserving the source's meaningful stem.
    return stem


def _family_and_initial(owner):
    """Return a template family and useful type-argument initial."""
    outer = owner.split("<", 1)[0].rsplit("::", 1)[-1]
    family = snake(re.sub(r"[^A-Za-z0-9_].*$", "", outer))
    # Template instantiations often encode the useful domain type in their
    # arguments. Keep sibling instantiations together and alphabetize tails.
    names = re.findall(r"[A-Z][A-Za-z0-9_]*", owner)
    ignored = {
        "GameCore", "GameEffects", "Types", "Memory", "Collections", "Definition",
        "Message", "Player", "Unit", "Map", "Trade", "Diplomacy",
        "Congress", "Religion", "Effects", "Requirements", "Factories", "Signals",
        "Registry", "AutoRegister", "Allocator", "Signal", "SignalBase", "Collector",
        "CollectorDefault", "Instance", "Default", "One", "FirstValid", "Sum",
        "CollectionPropertyBuilder", "DefinitionReferenceCollection", "Vector",
        "shared_ptr", "shared_ptr_emplace", "rebind", "IModifierFactory",
    }
    useful = [name for name in names if name not in ignored]
    target = useful[-1] if useful else outer
    target = snake(target)
    if target.startswith("all") and len(target) > 3:
        target = target[3:].lstrip("_")
    return family, target


def plan():
    """Return every class owner mapped to its final header module."""
    classes = list(read_tsv(CLASS_ROWS))
    methods = list(read_tsv(METHOD_ROWS))
    layouts = {r["owner"]: r for r in read_tsv(LAYOUT_ROWS)} if LAYOUT_ROWS.exists() else {}
    by_owner = defaultdict(set)
    for method in methods:
        if method["rva"]:
            by_owner[method["owner"]].add(method["rva"].lower())
    evidence = _live_definition_votes()
    result = {}
    row_by_owner = {r["owner"]: r for r in classes}
    for row in classes:
        owner = row["owner"]
        votes = Counter()
        for rva in by_owner[owner]:
            votes.update(evidence.get(rva, {}))
        layout = layouts.get(owner, {})
        # Existing layout module votes are useful when they point to a real
        # production path; ignore the old generated unmapped fallback.
        for module in layout.get("modules", "").split():
            module = module.removeprefix("include/c6/").removesuffix(".hpp")
            if module and not module.startswith("unmapped/"):
                votes[module] += 1
        if votes:
            module = sorted(votes, key=lambda m: (-votes[m], m))[0]
        else:
            module = _heuristic(row)
        result[owner] = module
    # Co-locate nested types with their nearest parent unless an exact native
    # definition already places the nested type in a different existing module.
    for owner in sorted(result, key=lambda s: (s.count("::"), s)):
        if "::" not in owner:
            continue
        parent = owner.rsplit("::", 1)[0]
        if parent in result:
            child_row = row_by_owner[owner]
            child_votes = any(evidence.get(rva) for rva in by_owner[owner])
            if not child_votes:
                result[owner] = result[parent]
    # Exact live definitions establish a logical home and stay there. For
    # oversized generated-only families, split by template family and the
    # target type's initial so no generated header becomes a catchall.
    buckets = defaultdict(list)
    for row in classes:
        owner = row["owner"]
        has_live_definition = any(evidence.get(rva) for rva in by_owner[owner])
        if not has_live_definition:
            buckets[result[owner]].append(owner)
    for module, owners in buckets.items():
        if len(owners) <= 150:
            continue
        keys = {owner: _family_and_initial(owner) for owner in owners}
        width = 1
        while width < max(len(target) for _, target in keys.values()):
            groups = Counter((family, target[:width]) for family, target in keys.values())
            if max(groups.values()) <= 150:
                break
            width += 1
        groups = defaultdict(list)
        for owner, (family, target) in keys.items():
            groups[family, target[:width]].append(owner)
        for (family, prefix), members in groups.items():
            members.sort()
            for index, owner in enumerate(members):
                # Only identical target types can remain oversized after
                # extending the prefix; stable lexical chunks keep those tails
                # reviewable without mixing unrelated type families.
                shard = str(index // 150) if len(members) > 150 else ""
                suffix = f"/{shard}" if shard else ""
                result[owner] = f"{module}/{family}/{prefix}{suffix}"
    # Preserve parent/child locality after partitioning, including nested
    # template implementation types that would otherwise get their own shard.
    for owner in sorted(result, key=lambda value: (value.count("::"), value)):
        if "::" not in owner:
            continue
        parent = owner.rsplit("::", 1)[0]
        if parent in result and not any(evidence.get(rva) for rva in by_owner[owner]):
            result[owner] = result[parent]
    return result


if __name__ == "__main__":
    mapping = plan()
    print(f"planned {len(mapping):,} owners in {len(set(mapping.values())):,} modules")
