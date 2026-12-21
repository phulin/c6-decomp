"""Count every original catalog RVA once, including shared template instantiations."""
from collections import Counter, defaultdict

from match_elf import compare


def factory_context(root, text):
    # _GameEffects_XP2_All.cpp also defines the concrete methods. Seeing
    # them lets Clang eliminate calls to empty GetTypeInfo implementations
    # and fold checks on Initialize when the result is constant.
    includes = []
    # ExtendArguments (0x2450b40) reads TypeInfoArgument values before
    # emplacing a default. XP2 can see that the getters preserve the vector.
    if '#include "GameEffects/Factories/RequirementFactory.inl"' in text:
        includes.append('#include "GameEffects/TypeInfo.cpp"')
    for line in text.splitlines():
        if line.startswith('#include "GameEffects/') and line.endswith('.hpp"'):
            path = line.split('"')[1].removesuffix(".hpp") + ".cpp"
            if (root / "native/src" / path).is_file():
                includes.append(f'#include "{path}"')
    return "\n".join(includes + [text])


def definition_context(root, text):
    # XP2 exports the row getters as weak inline methods. Expose their
    # implementations when comparing lookup templates, e.g. 0x20df860
    # can return GetCollectionIndex without an extra unwind branch.
    import re
    rows = set(re.findall(r"DefinitionCollectionWithTypeIndex<GameCore::Definition::(\w+)>", text))
    paths = [f"GameCore/Definition/{row}.cpp" for row in sorted(rows)]
    includes = [f'#include "{path}"' for path in paths if (root / "native/src" / path).is_file()]
    return "\n".join(includes + [text])


def sources(root, tree):
    from instantiate import instances
    from match_build import update

    yield from sorted((root / "native/src").rglob("*.cpp"))
    directory = root / "target/cpp/match/instances"
    directory.mkdir(parents=True, exist_ok=True)
    for name, text in instances(tree):
        path = directory / (name + ".cpp")
        if "Factory_" in name:
            text = factory_context(root, text)
        elif name.startswith("OccurrenceInstance_"):
            # XP2 defines the two base constructors in Game_Gossip_Occurrence.h
            # (0x29c8030, 0x29c7e20). Their bodies are visible to the derived
            # factories, so new needs no constructor unwind path at 0x29c3c70.
            text = '#include "GameCore/Game/Gossip/Occurrence.cpp"\n' + text
        elif name.startswith("ArgumentProcessor_"):
            text = definition_context(root, text)
        update(path, text)
        yield path


def catalog(root):
    from progress import records, sites

    direct, shared, _ = sites(root)
    addresses = {row["rva"] for path in (root / "docs/functions").glob("*.tsv")
                 for row in records(path)}
    return {addr: "direct" if addr in direct else "template" if addr in shared else "unmapped"
            for addr in sorted(addresses, key=lambda a: int(a, 16))}


def scan(image, objects, aliases, wanted):
    """Compare every emitted copy instead of choosing a favorable weak definition."""
    copies = defaultdict(list)
    for source, obj in objects.items():
        for name, symbols in obj.functions.items():
            if not any(sym.info in (18, 34) for sym in symbols):  # global or weak function
                continue
            originals = image.functions.get(name, ())
            for orig in originals:
                address = hex(orig.value)
                if address not in wanted:
                    continue
                entry = dict(source=str(source), linkage=name)
                if len(originals) != 1 or len(symbols) != 1:
                    entry.update(status="ambiguous")
                else:
                    candidate, = symbols
                    result = compare(image, orig, obj, candidate, aliases)
                    entry.update(status=result.status, original_size=orig.size,
                                 candidate_size=candidate.size)
                copies[address].append(entry)
    return copies


def collapse(copies):
    if not copies:
        return "missing"
    states = {copy["status"] for copy in copies}
    if states <= {"exact", "relocated"}:
        return "relocated" if "relocated" in states else "exact"
    return next(iter(states)) if len(states) == 1 else "mixed"


def coverage(addresses, registered, image, objects, aliases):
    scored = {row["rva"]: row["status"] for row in registered}
    copies = scan(image, objects, aliases, addresses.keys() - scored.keys())
    groups = defaultdict(Counter)
    results = []
    for address, mapping in addresses.items():
        if address in scored:
            status = scored[address]
            group = "registered"
        else:
            status = collapse(copies.get(address))
            group = mapping
        groups[group][status] += 1
        results.append(dict(rva=address, group=group, status=status))
    totals = sum(groups.values(), Counter())
    return dict(total=len(addresses), matches=totals["exact"] + totals["relocated"],
                registered_outside=len(scored.keys() - addresses.keys()),
                counts=totals, groups=groups, results=results, copies=copies)
