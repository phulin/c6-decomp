"""Infer primary class declarations from instantiated XP2 type records."""
from __future__ import annotations

from collections import defaultdict
from functools import lru_cache
import re


def _split(name):
    """Return the uninstantiated path and each enclosing template-id."""
    path = ""
    levels = []
    depth = 0
    for i, char in enumerate(name):
        if not depth and char == ">":
            raise ValueError("unbalanced template-id")
        if not depth and char != "<":
            path += char
            continue
        if not depth:
            args = []
            start = i + 1
        if char in "<([":
            depth += 1
        if depth == 1 and char in ",>":
            args.append(name[start:i].strip())
            start = i + 1
            if char == ">":
                levels.append((name[:i + 1], path, args))
        if char in ">)]":
            depth -= 1
    if depth or not levels:
        raise ValueError("unbalanced template-id")
    return path, levels


@lru_cache(maxsize=32768)
def _tokens(text):
    return tuple(re.findall(r"\w+|::|[^\s]", text))


def _typename(text, parameters):
    """C++17 dependent qualified types, including those within template arguments."""
    starts = set()
    stack = []
    start = 0
    previous = ""
    for match in re.finditer(r"\w+|::|[^\s]", text):
        word = match[0]
        if word == "<":
            stack.append((start, False))
        elif word in parameters:
            stack = [(i, True) for i, _ in stack]
            if re.match(r"::(?!value\b|\*)", text[match.end():]):
                starts.add(match.start())
        elif word == ">" and stack:
            start, dependent = stack.pop()
            if dependent and re.match(r"::(?!value\b|\*)", text[match.end():]):
                starts.add(start)
        if previous != "::" and word[0].isalpha():
            start = match.start()
        previous = word
    for pos in sorted(starts, reverse=True):
        text = text[:pos] + "typename " + text[pos:]
    return text


def _infer(texts, columns):
    """Match argument token sequences simultaneously across all observations.

    Constant tokens survive even where one instantiation incidentally matches
    a parameter (e.g. int as both the payload and an independent count).
    """
    # A pointer to a function pointer puts its extra star *inside* the
    # declarator. Move that star (and any field identifier) after the type.
    def move_pointer(text, index):
        match = re.search(r"\(\*(const )?(\*?)\s*(\w*)\)(\(.*\))(;?)$", text)
        if match:
            pointer = "(*)" + match[4]
            if any("".join(args[index]).endswith("".join(_tokens(pointer))) for _, args in columns):
                return text[:match.start()] + pointer + " " + (match[1] or "") + match[2] + " " + match[3] + match[5]
        return text

    texts = [move_pointer(t, i) if "(*" in t else t for i, t in enumerate(texts)]
    rows = [_tokens(t) for t in texts]
    positions = [0] * len(rows)
    spans = list(re.finditer(r"\w+|::|[^\s]", texts[0]))
    result = ""
    end = 0
    while positions[0] < len(rows[0]):
        i = positions[0]
        for name, args in columns:
            if i and rows[0][i-1] in ("unsigned", "signed", "long", "short") and args[0] == ("int",):
                continue
            if rows[0][i:i+len(args[0])] != args[0]:
                continue
            if all(row[p:p+len(arg)] == arg for row, p, arg in zip(rows, positions, args)):
                result += texts[0][end:spans[i].start()] + name
                end = spans[i+len(args[0])-1].end()
                positions = [p+len(arg) for p, arg in zip(positions, args)]
                break
        else:
            if any(row[p:p+1] != rows[0][i:i+1] for row, p in zip(rows, positions)):
                raise ValueError("inconsistent spellings " + texts[0][:100])
            positions = [p+1 for p in positions]
    if any(p != len(row) for p, row in zip(positions, rows)):
        raise ValueError("inconsistent suffix " + texts[0][:100])
    return result + texts[0][end:]


def _parameters(owner, args, issues):
    members = [m for m in owner["members"] if m["kind"] == "template"]
    if len(args) != len(members):
        if owner["name"].startswith(("GameCore::Message::SignalBase::ProtoSignal<",
                                     "GameCore::Message::SignalBase::CollectorInvocation<")) and len(args) == 2:
            # The other argument is explicit in Signal's bases, absent from the DIE.
            issues.add("signal argument kinds inferred from base specializations")
            members = [dict(type=a) for a in args]
        else:
            raise ValueError("template parameter count mismatch")
    result = []
    for i, (arg, m) in enumerate(zip(args, members)):
        name = m.get("name") or f"Arg{i}"
        if any(entry["name"] == name and entry["kind"] != "template" for entry in owner["members"]):
            name += "Type"
        kind = m.get("parameter_kind")
        if not kind:
            kind = "type" if _tokens(arg) == _tokens(m["type"]) else "value"
            issues.add("parameter kinds inferred from argument spellings")
        result.append((name, kind, m["type"]))
    return result


def _dimensions(path, rows, records, issues):
    """Check XP2's folded allocator expressions against every concrete extent."""
    payload = path.startswith("Types::DefaultBlockAllocatorElement::(anonymous union")
    inline = path.startswith("Types::LinearAlloc::InlinedLinearBlock::(anonymous union")
    if payload or inline:
        bounds = []
        field = "aPayload" if payload else "aInlineBuffer"
        for r in rows:
            args = _split(r["name"])[1][0][2]
            size = records[args[0]]["size"] * (1 if payload else int(args[1]))
            ty = next(m["type"] for m in r["members"] if m["name"] == field)
            if not ty.endswith(f"[{size}]"):
                raise ValueError("unexpected payload size")
            bounds.append(_tokens(f"[{size}]"))
        expr = "sizeof(T)" if payload else "sizeof(T) * BUFFER_ELEMENTS"
        issues.add(f"inferred {expr} from observed anonymous union bounds")
        return [(f"[{expr}]", bounds)]

    if path == "GameCore::Cache::KeyedBlockContainer":
        counts = []
        for r in rows:
            ty = next(m["type"] for m in r["members"] if m["name"] == "ITERABLE_ALLOCATOR")
            size = _split(ty)[1][0][2][1]
            if int(size) != int(_split(r["name"])[1][0][2][1]) + 8:
                raise ValueError("unexpected iterable allocator block bytes")
            counts.append(_tokens(size))
        issues.add("inferred BLOCK_SIZE + 8 from iterable allocator arguments")
        return [("BLOCK_SIZE + 8", counts)]

    if path == "Types::CustomBlockAllocator::Node":
        counts = []
        for r in rows:
            element, size, _, _ = _split(r["name"])[1][0][2]
            count = _split(r["bases"][0]["name"])[1][0][2][1]
            if element not in records or int(count) != (int(size) - 8) // records[element]["size"]:
                raise ValueError("unexpected allocator node capacity")
            counts.append(_tokens(count))
        issues.add("inferred (BLOCK_BYTES - 8) / sizeof(T) from array bases")
        return [("(BLOCK_BYTES - 8) / sizeof(T)", counts)]

    if path == "Types::LinearAlloc::DefaultInlineStatic":
        bounds = []
        for r in rows:
            element, count, _ = _split(r["name"])[1][0][2]
            ty = next(m["type"] for m in r["members"] if m["name"] == "m_aInlineBuffer")
            extent = int(ty.split("[")[1].split("]")[0])
            size = records.get(element, {}).get("size")
            if not size:
                issues.add("inline buffer element sizes unavailable for some instances")
            if (extent != r["size"] or not int(count) or (extent - 16) % int(count)
                    or (size and extent != size * int(count) + 16)):
                raise ValueError("unexpected inline allocation size")
            bounds.append(_tokens(f"[{extent}]"))
        issues.add("inferred sizeof(T) * BUFFER_ELEMENTS + 16 from inline buffer sizes")
        return [("[sizeof(T) * BUFFER_ELEMENTS + 16]", bounds)]
    return []


_SIGNALS = {
    "GameCore::Message::SignalBase::ProtoSignal": ("Dispatch", 0),
    "GameCore::Message::SignalBase::CollectorInvocation": ("Invoke", 2),
}


def _signal_method(m, signature, skip):
    """Validate the expanded method parameter pack against its function type."""
    params = m["params"]
    suffix = _tokens("(" + ", ".join(p["type"] for p in params[skip:]) + ")")
    if signature[-len(suffix):] != suffix:
        raise ValueError("signal arguments disagree with the signature")
    prefix = [dict(p, name="") for p in params[:skip]]
    types = [p["type"] for p in prefix] + ["Args..."]
    decl = m["type"] + " " + m["name"] + "(" + ", ".join(types) + ");"
    return dict(m, params=prefix + [dict(type="Args...", name="")], decl=decl)


def _header(path, group, records, issues):
    """Build ordered per-instance token columns for the current and outer templates."""
    first = group[0][0]
    columns = []
    parameters = set()
    declaration = ""
    specialization = {}
    signal = _SIGNALS.get(path)
    signatures = []
    if signal:
        signature_position = signal[1] // 2
    if len({tuple(owner for _, owner, _ in levels) for _, levels in group}) != 1:
        raise ValueError("inconsistent template owners")
    for level in range(len(group[0][1])):
        owners = [levels[level] for _, levels in group]
        if any(full not in records for full, _, _ in owners):
            raise ValueError("missing template owner")
        specs = [_parameters(records[full], args, issues) for full, _, args in owners]
        if len({tuple((name, k) for name, k, _ in row) for row in specs}) != 1:
            raise ValueError("inconsistent template parameter lists")
        parts = []
        for i, (name, kind, _) in enumerate(specs[0]):
            if signal and i == signature_position:
                signatures = [_tokens(row[i][2]) for row in specs]
                if not all(signatures):
                    raise ValueError("missing signal signature")
                columns.append(("Return(Args...)", signatures))
                continue
            if name in parameters:
                raise ValueError("shadowed parameter " + name)
            if kind == "value":
                ty = _infer([row[i][2] for row in specs], columns)
                parts.append(ty.replace("(*)", "(*" + name + ")") if "(*)" in ty else ty + " " + name)
            else:
                parts.append("class " + name)
            parameters.add(name)
            args = [_tokens(args[i]) for _, _, args in owners]
            if not all(args):
                raise ValueError("empty argument")
            if len(set(args)) == 1:
                issues.add("constant argument " + name + " has ambiguous uses")
            if kind == "type" and all(a == ("void",) for a in args):
                # A void SFINAE argument does not turn void returns into dependent types.
                continue
            if kind == "type":
                spelled = [_tokens(row[i][2]) for row in specs]
                if not all(spelled):
                    raise ValueError("missing parameter type")
                # A const T observation with T already const has just one
                # qualifier. If every T is const, prefer the bare parameter.
                cv = []
                special_cv = False
                for arg in spelled:
                    if arg[-1] == "*" or "(*" in "".join(arg):
                        special_cv = True
                        cv.append(arg + ("const",))
                    elif arg[0] == "const":
                        special_cv = True
                        cv.append(arg)
                    else:
                        cv.append(("const",) + arg)
                if special_cv and cv != spelled:
                    columns.append(("const " + name, cv))
                if spelled != args:
                    columns.append((name, spelled))
            columns.append((name, args))
        if owners[0][1] == path:
            declaration = "template<" + ", ".join(parts) + ">"
        # Inside the class the injected name is sufficient, also for nested members.
        columns.append((owners[0][1].split("::")[-1], [_tokens(full) for full, _, _ in owners]))
    if signal:
        # Only one partial specialization per function signature family.
        # Expanding a separate method per observed argument count would
        # incorrectly give every specialization every observed overload.
        if len(parameters) != 1 or not signatures:
            raise ValueError("unrecognized signal parameter list")
        other = next(iter(parameters))
        parameters.update(("Return", "Args"))
        args = [other]
        args.insert(signature_position, "Return(Args...)")
        declaration = f"template<class {other}, class Return, class... Args>"
        specialization = dict(template_suffix="<" + ", ".join(args) + ">",
                              template_forward=f'template<class, class> {first["kind"]} {path.split("::")[-1]};')
        issues.add("function signature partial specialization inferred from expanded parameter packs")
    return declaration, specialization, parameters, columns, signatures


def _family(path, group, records, issues):
    declaration, specialization, parameters, columns, signatures = _header(path, group, records, issues)
    rows = [r for r, _ in group]
    first = rows[0]
    try:
        columns.extend(_dimensions(path, rows, records, issues))
    except (StopIteration, IndexError, KeyError, ZeroDivisionError) as exc:
        raise ValueError("missing allocator layout evidence") from exc
    columns.sort(key=lambda pair: -len(pair[1][0]))
    if len({(r["kind"], len(r["bases"])) for r in rows}) != 1:
        raise ValueError("inconsistent class kind or base count")
    if len({(r.get("file"), r.get("line")) for r in rows}) > 1:
        issues.add("multiple source locations, possible specializations")
    bases = []
    for group_bases in zip(*(r["bases"] for r in rows)):
        b = dict(group_bases[0])
        for key in ("name", "decl"):
            b[key] = _infer([base[key] for base in group_bases], columns)
        bases.append(b)

    groups = _member_groups(path, rows, signatures, issues)
    members = _members(groups, rows, columns, parameters, issues)
    _dependencies(path, members, issues)
    return dict(first, **specialization, name=path, short_name=path.split("::")[-1], bases=bases,
                members=members, template_decl=declaration, instances=[r["name"] for r in rows])


def _instance_method(path, row, member):
    """Separate class parameters from the independent method template arguments."""
    params = [p for p in row["members"] if p["kind"] == "template"]
    decl = member["decl"]
    if path in ("GameCore::AI::Lists::Handler", "Types::HashTable_Base"):
        value = params[0]
        columns = [(path.split("::")[-1], [_tokens(row["name"])]),
                   (value["name"], [_tokens(value["type"])])]
        return dict(member, name=_infer([member["name"]], columns), decl=_infer([decl], columns))
    if path == "fastdelegate::detail::ClosurePtr":
        # The member pointer is a method argument. The static callback
        # matches the enclosing StaticFuncPtr (also seen in GetStaticFunction).
        for p in member["params"]:
            ty, name = p["type"], p["name"]
            if "::*)" in ty:
                decl = decl.replace(_named(ty, name), ty + " " + name)
            elif "(*)" in ty:
                for t in params:
                    if t["type"] == ty:
                        decl = decl.replace(_named(ty, name), t["name"] + " " + name)
                        break
    if path == "GameCore::Lua::MethodWrapper":
        decl = decl.replace("(" + params[1]["type"] + "::*", "(InstanceType::*")
    return dict(member, decl=decl)


def _member_groups(path, rows, signatures, issues):
    """Match overloaded declarations by source and occurrence, retaining field order."""
    signal = _SIGNALS.get(path)
    if signal:
        method, skip = signal
    groups = defaultdict(list)
    layouts = set()
    for i, row in enumerate(rows):
        counts = defaultdict(int)
        layout = []
        for m in row["members"]:
            if m["kind"] == "template":
                continue
            if signal and m["kind"] == "method" and m["name"] == method:
                m = _signal_method(m, signatures[i], skip)
            label = m["name"]
            if m["kind"] == "nested":
                qualified = m.get("qualified", row["name"] + "::" + label)
                m = dict(m, qualified=_split(qualified)[0])
                if "<" in label:
                    label = label.partition("<")[0]
                    decl = m["decl"].replace(m["name"], label)
                    if path == "Types::CustomIterableBlockAllocator" and label == "iterator_mixin":
                        # The two observed arguments are the enclosing class's
                        # iterator_base and const_iterator_base types.
                        decl = "template<class> " + decl
                        issues.add("iterator_mixin type parameter inferred from incomplete nested types")
                    m.update(decl=decl, name=label)
            if m["kind"] == "method":
                if path == "GameCore::Lua::MethodWrapper" and label.partition("<")[0] == "BasicLuaMethod":
                    # Named instances supply the same two names for every overload.
                    decl = m["decl"].replace("::*)(", "::* func)(").replace("lua_State *,", "lua_State * L,")
                    m = dict(m, decl=decl)
                # A member template contributes independent arguments for each
                # instantiation. Keep these observations for the second pass
                # which aligns the function's own template argument columns.
                if (path, label.partition("<")[0]) in {
                        ("GameCore::AI::Lists::Handler", "Initialize"),
                        ("Lua::Details::ToLuaAnalog", "Convert"),
                        ("String::Buffer", "TranslateFrom"),
                        ("Types::Vector", "emplace_back"),
                        ("Types::HashTable_Base", "Find"),
                        ("Types::HashTable_Base", "Set_Base"),
                        ("Types::HashTable_Base", "Erase"),
                        ("fastdelegate::detail::ClosurePtr", "bindmemfunc"),
                        ("fastdelegate::detail::ClosurePtr", "bindstaticfunc"),
                        ("fastdelegate::detail::ClosurePtr", "CopyFrom"),
                        ("fastdelegate::FastDelegate2", "FastDelegate2"),
                        ("GameEffects::Registry", "Register"),
                        ("GameEffects::Memory::Allocator", "Allocator"),
                        ("GameEffects::Memory::Allocator", "construct"),
                        ("GameEffects::Memory::Allocator", "destroy"),
                        ("GameCore::Definition::ScalerPropertyBuilder", "ResolveReferences"),
                        ("GameCore::Definition::CollectionPropertyBuilder", "ResolveReferences"),
                        ("GameCore::Lua::MethodWrapper", "BasicLuaMethod")} and "<" in label:
                    m = _instance_method(path, row, m)
                    groups["instance", i, len(groups)].append((i, m))
                    continue
                if path == "GameCore::IndexList" and label.startswith("DoReset<"):
                    # Type traits in the dependent result omit namespace qualifiers.
                    arg = _split(label)[1][0][2][0]
                    short = re.sub(r"(?:\w+::)+", "", arg)
                    if short != arg:
                        ty = m["type"].replace("<" + short, "<" + arg)
                        m = dict(m, type=ty, decl=m["decl"].replace(m["type"], ty))
                if label.startswith("operator "):
                    if m.get("type") and not label.startswith(("operator new", "operator delete")):
                        m = dict(m, name="operator " + m["type"])
                    label = "conversion"
                elif not label.startswith("operator"):
                    label = label.partition("<")[0]
            key = (m["kind"], label, m.get("static"), m.get("const"), m.get("virtual"),
                   m.get("access"), len(m.get("params", [])))
            if m["kind"] == "method":
                key += (m.get("line"), m.get("volatile"), m.get("artificial", False))
            key = (*key, counts[key])
            counts[key[:-1]] += 1
            if m["kind"] == "field" and not m.get("static"):
                layout.append(key)
            groups[key].append((i, m))
        layouts.add(tuple(layout))
    if len(layouts) != 1:
        raise ValueError("inconsistent non-static fields")

    return groups


def _named(ty, name):
    if not name:
        return ty
    if re.search(r"\*\)\([^()]*\)(?: const)?$", ty):
        return ty.replace("*)", "* " + name + ")", 1)
    return ty + " " + name


def _method_declarations(entries, columns):
    """Reconcile missing argument names and split function pointer declarators."""
    params = [e["params"] for _, e in entries]
    labels = []
    for group in zip(*params):
        observed = {p.get("name", "") for p in group} - {""}
        labels.append(next(iter(observed)) if len(observed) == 1 else "")
    result = []
    for i, (_, entry) in enumerate(entries):
        decl = entry["decl"]
        old = ", ".join(_named(p["type"], p.get("name", "")) for p in params[i])
        new = ", ".join(_named(p["type"], label) for p, label in zip(params[i], labels))
        if old != new:
            decl = decl.replace("(" + old + ")", "(" + new + ")", 1)
            decl = decl.replace("(" + old + ", ...)", "(" + new + ", ...)", 1)
        if "::*)" in entry.get("type", "") and not params[i]:
            method = entry["name"] + "()" + (" const" if entry.get("const") else "")
            decl = decl.replace(entry["type"].replace("::*)", "::* " + method + ")"),
                                entry["type"] + " " + method)
        # A function returning a pointer to a function pointer has its name
        # inside the result declarator. Put the complete template argument
        # first so the same inference handles the ordinary value types.
        if "(*" in decl:
            decl = _pointer_type(decl, columns, i)
        result.append(decl)
    return result


def _pointer_type(text, columns, i):
    for _, values in columns:
        arg = values[i]
        if "(" not in arg or "(*" not in "".join(arg):
            continue
        # Match the complete signature, including the return type, so a
        # nested function with different arguments cannot bind by accident.
        before, sep, after = "".join(arg).partition("(*)")
        if not sep:
            continue
        match = re.search(r"(.+?)\(\*(?!\)\()(const )?([*&]*)(.*?)\)(\([^()]*\))", text)
        if match and "".join(_tokens(match[1])).endswith(before) and "".join(_tokens(match[5])) == after:
            return (match[1] + "(*)" + match[5] + " " + (match[2] or "") +
                    match[3] + match[4] + text[match.end():])
    return text


def _members(groups, rows, columns, parameters, issues):
    members = []
    seen = {}
    for group_key, entries in groups.items():
        m = dict(entries[0][1])
        if group_key[0] == "instance":
            members.append(m)
            continue
        subset = columns
        if len(entries) != len(rows):
            issues.add("partial observations for " + m["kind"] + " " + group_key[1])
            subset = [(n, [col[i] for i, _ in entries]) for n, col in columns]

        def infer(texts):
            return _typename(_infer(texts, subset), parameters)

        try:
            if m["kind"] == "method":
                m["name"] = infer([entry["name"] for _, entry in entries])
            for key in ("type", "decl"):
                if key in m:
                    values = [entry[key] for _, entry in entries]
                    if m["kind"] == "method" and "params" in m:
                        if key == "decl":
                            values = _method_declarations(entries, subset)
                        elif any("(*" in v for v in values):
                            values = [_pointer_type(v, subset, i) for i, v in enumerate(values)]
                    m[key] = infer(values)
            if m.get("type_name") and "<" in m["type_name"]:
                m["type_name"] = _split(m["type_name"])[0]
            if "params" in m:
                m["params"] = [dict(p, type=infer([_pointer_type(e["params"][j]["type"], subset, i)
                                                   if "(*" in e["params"][j]["type"] else e["params"][j]["type"]
                                                   for i, (_, e) in enumerate(entries)]))
                               for j, p in enumerate(m["params"])]
        except ValueError as exc:
            if m["kind"] == "field" and not m.get("static"):
                raise ValueError(m["name"] + " " + str(exc)) from exc
            issues.add(f'{m["kind"]} {group_key[1]} omitted: {exc}')
            continue
        if m["kind"] == "method":
            addresses = {a for _, e in entries for a in e.get("rvas", [])}
            addresses.update(e["rva"] for _, e in entries if e.get("rva"))
            m["rvas"] = sorted(addresses)
        key = (m["kind"], m.get("decl"), m.get("access"), m.get("qualified"))
        if m["kind"] == "method" and "params" in m:
            key = ("method", m["name"], tuple(p["type"] for p in m["params"]),
                   m["type"], m.get("const"), m.get("volatile"), m.get("static"), m.get("access"))
        if key in seen and m["kind"] in ("nested", "method"):
            if m["kind"] == "method":
                seen[key]["rvas"] = sorted(set(seen[key]["rvas"]) | addresses)
            issues.add(f'collapsed duplicate {m["kind"]} {group_key[1]}')
            continue
        seen[key] = m
        members.append(m)
    return members


def _dependencies(path, members, issues):
    """Resolve declaration order and dependent types needed by C++17 consumers."""
    if path in ("Types::CustomList_Core", "Types::List") or path.startswith("fastdelegate::FastDelegate"):
        # Some instantiations contribute a nested iterator or SafeBoolStruct
        # before the owner aliases referenced by the nested declaration.
        members.sort(key=lambda m: m["kind"] != "typedef")
    if path == "Types::CustomIterableBlockAllocator":
        # DWARF names these incomplete nested classes only as arguments
        # of iterator_mixin. The aliases need them at instantiation time.
        for name in ("iterator_base", "const_iterator_base"):
            if (not any(m["name"] == name for m in members)
                    and any("::" + name + ">" in m.get("type", "") for m in members)):
                members.append(dict(kind="nested", access="private", name=name,
                                    qualified=path + "::" + name, decl=f"class {name};"))
                issues.add("inferred nested forward declaration for " + name)
        for m in members:
            if m["kind"] == "typedef" and "iterator_mixin<" in m["type"]:
                for key in ("type", "decl"):
                    m[key] = m[key].replace("iterator_mixin<", "iterator_mixin<typename ")
    if path == "GameEffects::Memory::Allocator":
        for m in members:
            if m["name"] == "allocate" and m["decl"].endswith("const void * hint);"):
                # Default arguments are absent from DWARF. libc++ allocator_traits
                # calls allocate(count) on this two-parameter XP2 member.
                m["decl"] = m["decl"][:-2] + " = nullptr);"
                issues.add("inferred null default allocation hint from libc++ allocator_traits")
        if (any(m["name"] == "pointer" and m.get("type") == "T *" for m in members)
                and not any(m["name"] == "value_type" for m in members)):
            members.insert(0, dict(kind="typedef", access="public", name="value_type", type="T",
                                   decl="using value_type = T;"))
            issues.add("allocator_traits requires value_type, inferred T from pointer and rebind")


def canonicalize(records: list[dict], aliases=()) -> tuple[list[dict], list[dict]]:
    """Return ordinary records, canonical template owners and explicit limitations.

    Source locations, size and offsets are retained from the first observation.
    Consult the original records named in instances for concrete layout checks.
    """
    result = []
    diagnostics = []
    families = defaultdict(list)
    # Resolve aliases before inference. An instantiated alias cannot be
    # looked up once its arguments have become template parameters.
    targets = {_tokens(a["name"]): a["type"] for a in aliases if "<" in a["name"]}
    index = {r["name"]: r for r in records}
    for r in records:
        if "<" not in r["name"]:
            result.append(r)
            continue
        try:
            path, levels = _split(r["name"])
        except ValueError as exc:
            diagnostics.append(dict(name=r["name"], reason=str(exc)))
            continue
        if targets:
            members = []
            for m in r["members"]:
                if m["kind"] == "typedef" and "<" in m["type"]:
                    target = targets.get(_tokens(m["type"]))
                    if target:
                        m = dict(m, type=target, decl=m["decl"].replace(m["type"], target))
                members.append(m)
            r = dict(r, members=members)
        families[path].append((r, levels))
    for path, group in families.items():
        issues = set()
        try:
            result.append(_family(path, group, index, issues))
        except ValueError as exc:
            issues.add(f"omitted {len(group)} instances: {exc}")
        diagnostics.extend(dict(name=path, reason=reason) for reason in sorted(issues))
    return result, diagnostics
