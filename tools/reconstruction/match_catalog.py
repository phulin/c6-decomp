"""Count every original catalog RVA once, including shared template instantiations."""
from collections import Counter, defaultdict
import re

from match_elf import closure_key, closure_pairs, compare, verify_short_tail


def factory_context(root, text):
    # _GameEffects_XP2_All.cpp also defines the concrete methods. Seeing
    # them lets Clang eliminate calls to empty GetTypeInfo implementations
    # and fold checks on Initialize when the result is constant.
    includes = []
    # ExtendArguments (0x2450b40) reads TypeInfoArgument values before
    # emplacing a default. XP2 can see that the getters preserve the vector.
    if '#include "GameEffects/Factories/RequirementFactory.inl"' in text:
        # The two-string allocator (0x2440250) sees the constructor body.
        includes.extend(['#include "GameEffects/ArgumentDefinition.cpp"',
                         '#include "GameEffects/TypeInfo.cpp"'])
    if '#include "GameEffects/Factories/RequirementSetFactory.inl"' in text:
        # TestAll and TestAny both inherit SimpleRequirementSet::Initialize
        # (0x2336720), whose terminal return succeeds unconditionally.
        includes.append('#include "GameEffects/RequirementSets/SimpleRequirementSet.cpp"')
    # Effects such as ExploreEntireMap inherit BaseEffect::Initialize.
    # The original unit sees its unconditional success in Create (0x24e1150).
    base = "GameEffects/Effects/BaseEffect.cpp"
    if ('#include "GameEffects/Factories/EffectFactory.inl"' in text
            and (root / "native/src" / base).is_file()):
        includes.append(f'#include "{base}"')
    for line in text.splitlines():
        if line.startswith('#include "GameEffects/') and line.endswith('.hpp"'):
            path = line.split('"')[1].removesuffix(".hpp") + ".cpp"
            if (root / "native/src" / path).is_file() and f'#include "{path}"' not in includes:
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


def lua_context(root, text):
    # The singleton bindings and their wrappers share a translation unit.
    # Clang omits unused GetInstance arguments (0x278ace0 and 0x2cb5220).
    import re
    owners = set(re.findall(r"MethodWrapper<(GameCore::(?:Cache::)?Lua::\w+),", text))
    includes = []
    for owner in sorted(owners):
        path = owner.replace("::", "/") + ".cpp"
        source = root / "native/src" / path
        cls = owner.split("::")[-1]
        getter = rf"\b{cls}::GetInstance\s*\(\s*lua_State\s*\*\s*,\s*int\s*\)\s*\{{"
        if source.is_file() and re.search(getter, source.read_text()):
            includes.append(f'#include "{path}"')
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
        elif (name.startswith("Allocator_")
              and "GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>" in text):
            # The XP2 GameEffects unity unit includes the constructor
            # (0x2325d80) before Allocator::construct (e.g. 0x262ae50).
            # The temporary strings need no unwind path around that call.
            text = '#include "GameEffects/ArgumentDefinition.cpp"\n' + text
        elif name.startswith("BlackboardVector_"):
            # XP2 emits the priority-list subscripts in Factory.cpp, where
            # CopyBehaviorTree reads const lists. Expose it to the explicit
            # instantiations. In isolation Clang tail-calls Data() instead
            # of returning after the call (0x26e2360 through 0x26e2d00).
            text = '#include "GameCore/AI/BehaviorTree/Factory.cpp"\n' + text
        elif name.startswith("ArgumentProcessor_"):
            text = definition_context(root, text)
        elif (name.startswith(("KeyedBlockContainer_", "BlockAllocatorEventStreamNodePolicy_"))
              and '#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"' in text):
            # Cache_Player_Techs.cpp emits Values and Variants1 together.
            # Keep that visibility when event pools instantiate Values (0x27ecba0).
            text = '#include "GameCore/PlayerTechs/Reflection/Variants1.cpp"\n' + text
        elif name.startswith("MethodWrapper_"):
            text = lua_context(root, text)
        update(path, text)
        yield path


def catalog(root, image):
    """The verified image defines membership. Source and scope are independent."""
    from progress import sites
    from graph import image_symbols
    from match_scope import annotations

    aliases, sizes, _, _ = image_symbols(image.path)
    names = {hex(a): aliases[a] for a in sorted(sizes)}
    details = annotations(root, names)
    direct, shared, _ = sites(root)
    groups = {}
    for addr, symbols in names.items():
        groups[addr] = "direct" if addr in direct else "template" if addr in shared else "unmapped"
        details[addr].update(symbols=symbols, original_size=sizes[int(addr, 16)])
    return groups, details


def callback_key(name):
    """Preserve relative ordinals for helpers taking multiple local lambdas."""
    if name.count("$_") < 2:
        # The length of "__invoke" immediately follows the ordinal, e.g.
        # 3$_08__invoke. Keep it in the key so this cannot match operator().
        if name.startswith("_ZZ") and "8__invokeE" in name:
            token = re.search(r"(\d+)\$_(\d+)(?=8__invokeE)", name)
            if not token or int(token[1]) != len(token[2]) + 2:
                return None
            return name[:token.start()] + "$_" + name[token.end():]
        return closure_key(name)
    # Handler::Initialize takes four different lambdas from one scope.
    # A TU split may shift all four ordinals, never just one of them.
    tokens = list(re.finditer(r"(\d+)\$_(\d+)", name))
    if (not name.startswith("_Z") or len(tokens) != name.count("$_")
            or any(int(t[1]) != len(t[2]) + 2 for t in tokens)):
        return None
    first = int(tokens[0][2])
    return re.sub(r"\d+\$_(\d+)", lambda m: f"$_[{int(m[1]) - first}]", name)


def local_class_owner(name):
    """Recover the enclosing function of a named local class member."""
    if not name.startswith("_ZZ"):
        return None
    # Itanium local-name: Z <function encoding> E N <source-name> C2 E ...
    # Consume the identifier length before testing for the ABI operation.
    # AreaSplits::operator< at 0x2d05a20 is a const member (NK).
    # Its owner is still encoded even when sort is inlined into the caller.
    for match in re.finditer(r"EN(K?)([1-9][0-9]*)", name):
        end = match.end() + int(match[2])
        operations = ("ltE",) if match[1] else ("C2E", "D2E", "aSE")
        if (name[end:end + 3] in operations
                and re.fullmatch(r"[a-zA-Z_]\w*", name[match.end():end])):
            return "_Z" + name[3:match.start()]
    return None


def callbacks(functions, helpers):
    """Group local lambda methods by enclosing function and full signature."""
    groups = defaultdict(list)
    for name, symbols in functions.items():
        if "$_" not in name or not (key := callback_key(name)):
            continue
        # Namespace-scope callback arrays have nested names, while lambdas
        # defined in a function have local names. A generic lambda's call
        # operator includes its template arguments after the cl token.
        method = name.startswith(("_ZZ", "_ZNK")) and ("$_clE" in key or "$_clI" in key)
        method |= name.startswith("_ZZ") and any(
            part in key for part in ("$_C2E", "$_D2E", "$_8__invokeE"))
        # A local class in a lambda-specialized template retains the full
        # template signature, including the relative numbers of all lambdas.
        method |= local_class_owner(name) is not None
        if method or key in helpers:
            groups[key].extend(sym for sym in symbols if sym.info == 2 and sym.size)
    return groups


def scan_callbacks(image, obj, source, originals, aliases, wanted, copies,
                   copy_helpers, load_common):
    # Split compilation renumbers lambdas. Never select a candidate from
    # an address marker or a favorable subset of same-signature siblings.
    for key, local in callbacks(obj.functions, originals).items():
        targets = originals.get(key, ())
        if not local or not any(hex(t.value) in wanted for t in targets):
            continue
        pairs = closure_pairs(obj.functions, local[0], targets, callback_key, catalog_operators=True)
        results = {}
        references = {}
        if pairs:
            for candidate, target in pairs:
                owner = local_class_owner(candidate.name)
                if owner and (len(obj.functions.get(owner, ())) != 1
                              or len(image.functions.get(local_class_owner(target.name), ())) != 1):
                    results.clear()
                    break
                obj.needs_common_text = False
                result = compare(image, target, obj, candidate, aliases)
                # A lambda may be the first caller of a short local tail jump,
                # even when every registered method in this file already matched.
                if (load_common and obj.needs_common_text and not getattr(obj, "common_text", None)
                        and result.status == "unresolved"):
                    obj.common_text = load_common(source)
                    result = compare(image, target, obj, candidate, aliases)
                if result.status == "relocated" and result.evidence:
                    references[target.value] = result.evidence
                results[target.value] = dict(source=str(source), linkage=candidate.name,
                                             peer=target.name, status=result.status,
                                             original_size=target.size, candidate_size=candidate.size)
            # If several operators share a signature, verify the entire group.
            if len(pairs) > 1 and collapse(results.values()) not in ("exact", "relocated"):
                results.clear()
        for target in targets:
            if hex(target.value) in wanted:
                entry = results.get(target.value, dict(source=str(source), peer=target.name,
                                                       status="ambiguous"))
                copies[hex(target.value)].append(entry)
                if target.value in results and target.value in references:
                    proofs = referenced_helpers([dict(evidence=references[target.value])])
                    copy_helpers[hex(target.value)].update(proofs)


def referenced_helpers(registered):
    """Collect local callees independently verified while resolving relocations."""
    pending = [row.get("evidence", {}) for row in registered]
    while pending:
        for proof in pending.pop().values():
            if proof["kind"] == "vtable":
                # Empty callbacks can fold into libc++'s call slot (0x2176330).
                # Only name the slot itself when it is the verified body, never
                # when the proof followed a forwarding thunk to another address.
                callback = proof.get("callback", {})
                if (callback.get("empty") and callback["address"] == proof.get("call")
                        and closure_key(callback["symbol"])
                        and closure_key(callback["symbol"]) == closure_key(callback["peer"])):
                    yield callback["peer"], callback["address"]
                continue
            if proof["kind"] != "function" or "references" not in proof:
                continue
            pending.append(proof["references"])
            name = proof["symbol"]
            if name.startswith("_Z") and (proof.get("peer", name) == name or closure_key(name)):
                yield proof.get("peer", name), proof["address"]


def unit_helpers(image, registered, wanted):
    """Distinguish file-local names only by calls verified against the original unit."""
    catalogued = wanted | {row["rva"] for row in registered}
    claims = defaultdict(lambda: defaultdict(set))
    for row in registered:
        if row["status"] != "relocated" or not row.get("source"):
            continue
        for proof in row.get("evidence", {}).values():
            if (proof["kind"] != "function" or "references" not in proof
                    or not proof.get("unit") or "peer" in proof):
                continue
            name = proof["symbol"]
            if name.startswith("_Z") and "$_" not in name:
                claims[name][row["source"]].add((proof["unit"], proof["address"]))
    result = {}
    for name, sources in claims.items():
        targets = image.functions.get(name, ())
        if len(targets) < 2 or any(t.info != 2 or not t.size for t in targets):
            continue
        if len({t.value for t in targets}) != len(targets):
            continue
        by_unit = {image.local_files.get(t): t for t in targets}
        if not all(by_unit) or len(by_unit) != len(targets):
            continue
        # An unrelated translation unit may have the same name outside
        # the catalog. Still check every emitted copy, including extras.
        by_unit = {unit: t for unit, t in by_unit.items() if hex(t.value) in catalogued}
        if len(sources) != len(by_unit):
            continue
        if any(len(refs) != 1 for refs in sources.values()):
            continue
        mapping = {src: next(iter(refs)) for src, refs in sources.items()}
        if set(mapping.values()) == {(unit, hex(t.value)) for unit, t in by_unit.items()}:
            result[name] = {src: by_unit[unit] for src, (unit, _) in mapping.items()}
    return result, claims


def local_unit_anchors(image, objects, registered, names):
    """Identify rebuilt units independently of the local bodies being compared."""
    candidates = {str(src): obj for src, obj in objects.items()
                  if not names.isdisjoint(obj.functions)}
    anchors = defaultdict(set)
    for row in registered:
        obj = candidates.get(row.get("source"))
        if not obj or row["status"] not in ("exact", "relocated"):
            continue
        name = row.get("linkage")
        original = image.functions.get(name, ())
        local = obj.functions.get(name, ())
        # Weak instantiations can be selected from any translation unit.
        # Require the same unique strong function on both sides.
        if (len(original) == len(local) == 1 and original[0].info == local[0].info == 18
                and row["rva"] == hex(original[0].value)):
            anchors[row["source"]].add(original[0].value)
    result = {}
    for source, addresses in anchors.items():
        if len(addresses) < 2:
            continue
        units = {image.unit_file(a) for a in addresses}
        if len(units) == 1 and None not in units:
            result[source] = units.pop(), [hex(a) for a in sorted(addresses)]
    return result


def local_unit_copies(image, objects, registered, wanted, scoped, claims):
    """Pair repeated internal functions even if their original callers were inlined.

    Only claim units with independently matched strong definitions. Require a
    unique original file per local symbol and account for every emitted copy.
    An XP2 file with no rebuilt counterpart stays missing.
    """
    by_name = {}
    if not hasattr(image, "unit_file"):
        return {}, {}
    for name, targets in image.functions.items():
        if (len(targets) < 2 or name in scoped or not name.startswith("_Z")
                or "$_" in name or not any(hex(t.value) in wanted for t in targets)
                or any(t.info != 2 or not t.size for t in targets)):
            continue
        files = {image.local_files.get(t): t for t in targets}
        if all(files) and len(files) == len(targets) == len({t.value for t in targets}):
            by_name[name] = files
    owners = local_unit_anchors(image, objects, registered, by_name.keys())
    mappings = {}
    for name, files in by_name.items():
        mapping = {}
        for src, obj in objects.items():
            if name not in obj.functions:
                continue
            unit, _ = owners.get(str(src), (None, ()))
            target = files.get(unit)
            if (not target or target in mapping.values()
                    or image.unit_file(target.value) != unit):
                break
            mapping[str(src)] = target
        else:
            # Do not use compilation units to override a contradictory call.
            if mapping and all(src in mapping and refs == {
                    (image.local_files[mapping[src]], hex(mapping[src].value))}
                    for src, refs in claims.get(name, {}).items()):
                mappings[name] = mapping
    return mappings, owners


def scan(image, objects, aliases, wanted, registered, load_common=None):
    """Compare every emitted copy instead of choosing a favorable weak definition."""
    copies = defaultdict(list)
    helpers = set(referenced_helpers(registered))
    scoped, claims = unit_helpers(image, registered, wanted)
    anchored, owners = local_unit_copies(image, objects, registered, wanted, scoped, claims)
    scoped.update(anchored)
    # Implicit members can be the only callers of a file-local helper. Their
    # relocation proofs become available as we compare unregistered copies.
    # Defer the helper so object iteration order cannot affect coverage.
    copy_helpers = defaultdict(set)
    deferred = defaultdict(list)
    # Reject the entire group if any source has an extra or unattributed copy.
    emitted = defaultdict(set)
    # Template helpers taking local lambdas can be renumbered too. Require
    # a verified call to the XP2 symbol, then compare all emitted siblings
    # and copies independently, just as for the lambda methods themselves.
    helper_keys = {key for name, address in helpers if (key := callback_key(name))
                   and any(hex(t.value) == address and t.info == 2
                           for t in image.functions.get(name, ()))}
    originals_by_callback = callbacks(image.functions, helper_keys)
    for source, obj in objects.items():
        scan_callbacks(image, obj, source, originals_by_callback, aliases, wanted, copies,
                       copy_helpers, load_common)
        for name, symbols in obj.functions.items():
            if name in scoped:
                emitted[name].add(source)
                continue
            originals = image.functions.get(name, ())
            ambiguous_owner = False
            if not any(sym.info in (18, 34) for sym in symbols):
                if "$_" in name or len(originals) != 1 or originals[0].info != 2:
                    continue
                if (name, hex(originals[0].value)) not in helpers:
                    # Unlike a static helper, the name of a local class
                    # member encodes the entire enclosing function. Require
                    # both objects to also define that unique function.
                    owner = local_class_owner(name)
                    if not owner:
                        address = hex(originals[0].value)
                        if address in wanted and name.startswith("_Z"):
                            deferred[name, address].append((source, obj, symbols, originals[0]))
                        continue
                    if len(image.functions.get(owner, ())) != 1:
                        continue
                    ambiguous_owner = (len(obj.functions.get(owner, ())) != 1
                                       or any(s.info != 2 or not s.size for s in symbols))
            for orig in originals:
                address = hex(orig.value)
                if address not in wanted:
                    continue
                entry = dict(source=str(source), linkage=name)
                if ambiguous_owner or len(originals) != 1 or len(symbols) != 1:
                    entry.update(status="ambiguous")
                else:
                    candidate, = symbols
                    result = compare(image, orig, obj, candidate, aliases)
                    common = getattr(obj, "common_text", None)
                    if common is not None and candidate.info == orig.info == 2:
                        # Recheck each copy, including its relative destination.
                        proven = verify_short_tail(image, common, orig, result, aliases)
                        if proven:
                            result = proven
                            entry["common_text"] = True
                    entry.update(status=result.status, original_size=orig.size,
                                 candidate_size=len(result.candidate))
                    if result.status == "relocated" and result.evidence:
                        copy_helpers[address].update(referenced_helpers([dict(evidence=result.evidence)]))
                copies[address].append(entry)
    # For example, the Great Works and missionary knapsacks are called only
    # by lambda operators. Require all copies of the caller to agree before
    # using its proof, then compare all copies of the template separately.
    nested = set()
    for caller, proofs in copy_helpers.items():
        if collapse(copies[caller]) != "relocated":
            continue
        for key in proofs:
            name, address = key
            if (address in wanted and (token := callback_key(name))
                    and token not in originals_by_callback
                    and any(t.info == 2 and hex(t.value) == address for t in image.functions.get(name, ()))):
                nested.add(token)
            for source, obj, symbols, orig in deferred.pop(key, ()):
                entry = dict(source=str(source), linkage=orig.name, status="ambiguous")
                if len(symbols) == 1 and symbols[0].info == 2 and symbols[0].size:
                    result = compare(image, orig, obj, symbols[0], aliases)
                    entry.update(status=result.status, original_size=orig.size,
                                 candidate_size=len(result.candidate))
                copies[hex(orig.value)].append(entry)
    if nested:
        targets = {k: v for k, v in callbacks(image.functions, nested).items() if k in nested}
        for source, obj in objects.items():
            scan_callbacks(image, obj, source, targets, aliases, wanted, copies,
                           defaultdict(set), load_common)
    for name, sources in emitted.items():
        mapping = scoped[name]
        if {str(src) for src in sources} != mapping.keys():
            continue
        verified = {}
        for src in sources:
            obj = objects[src]
            local = obj.functions[name]
            target = mapping[str(src)]
            if len(local) != 1 or local[0].info != 2 or local[0].size != target.size:
                break
            result = compare(image, target, obj, local[0], aliases)
            if result.status not in ("exact", "relocated"):
                break
            verified[hex(target.value)] = dict(source=str(src), linkage=name,
                                               unit=image.local_files[target], status=result.status,
                                               original_size=target.size, candidate_size=local[0].size)
            if name in anchored:
                verified[hex(target.value)]["unit_anchors"] = owners[str(src)][1]
        else:
            for addr, entry in verified.items():
                if addr in wanted:
                    copies[addr].append(entry)
    return copies


def collapse(copies):
    if not copies:
        return "missing"
    states = {copy["status"] for copy in copies}
    if states <= {"exact", "relocated"}:
        return "relocated" if "relocated" in states else "exact"
    return next(iter(states)) if len(states) == 1 else "mixed"


def coverage(addresses, registered, image, objects, aliases, load_common=None, details=None):
    scored = {row["rva"]: row["status"] for row in registered}
    scope = {addr: details[addr]["scope"] if details is not None else "in" for addr in addresses}
    eligible = {addr for addr, label in scope.items() if label == "in"}
    copies = scan(image, objects, aliases, eligible - scored.keys(), registered, load_common)
    groups = defaultdict(Counter)
    results = []
    for address, mapping in addresses.items():
        if address not in eligible:
            status = "excluded" if scope[address] != "unknown" else "unclassified"
            group = "registered" if address in scored else mapping
        elif address in scored:
            status = scored[address]
            group = "registered"
        else:
            status = collapse(copies.get(address))
            group = mapping
        if address in eligible:
            groups[group][status] += 1
        row = dict(rva=address, group=group, status=status)
        if details is not None:
            row.update(details[address])
        results.append(row)
    totals = sum(groups.values(), Counter())
    return dict(total=len(addresses), scope=Counter(scope.values()), eligible=len(eligible),
                matches=totals["exact"] + totals["relocated"],
                registered_outside=len(scored.keys() - addresses.keys()),
                counts=totals, groups=groups, results=results, copies=copies)
