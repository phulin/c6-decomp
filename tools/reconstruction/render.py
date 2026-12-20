"""Render a native record in its enclosing namespace, using class_types declarators."""

import re
from textwrap import indent


def _arguments(name):
    """Split an extracted method template-id, respecting nested type arguments."""
    depth = 0
    args = []
    start = name.index("<") + 1
    for index in range(start, len(name)):
        char = name[index]
        if depth == 0 and char in ",>":
            args.append(name[start:index].strip())
            start = index + 1
        elif char in "<([":
            depth += 1
        elif char in ">)]":
            depth -= 1
    return args


def _argument_type(value):
    # DW_AT_name prints these aliases/defaults, whereas the parameter DIE
    # spells the corresponding concrete types out in full.
    if value == "String::BasicT<String::BasicStringAlloc, ASCII>":
        return "String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>"
    for ns in ("std::__1::", "std::"):
        if value == ns + "basic_string<char>":
            return f"{ns}basic_string<char, {ns}char_traits<char>, {ns}allocator<char> >"
    return value


def _infer_method(record, group, problems):
    """Walk signatures from one source line together.

    A template argument can replace a type only at positions where every
    observed instantiation matches its corresponding argument. For example,
    this preserves a fixed int parameter even when T is sometimes int.
    """
    base = group[0]["name"].split("<")[0]
    # The XP2 allocator and map command wrappers have repeated parameters
    # named args, with both lvalue and rvalue reference instantiations.
    pack = (base == "construct" and record["name"].split("<")[0] == "GameEffects::Memory::Allocator")
    pack |= base == "Do" and any(
        sum(p["name"] == "args" for p in m.get("params", ())) > 1 for m in group
    )
    rows = []
    for member in group:
        name = member["name"]
        args = _arguments(name)
        decl = member["decl"].replace(name + "(", base + "(", 1)
        if base == record["short_name"].split("<")[0]:
            decl = decl.removeprefix("void ")
        # Unnamed lambda types are printed as bare class specifiers.
        for arg in args:
            if arg.startswith("(lambda at "):
                decl = decl.replace("class  ", arg + " ", 1)
        if pack:
            prefix, sep, params = decl.partition(base + "(")
            if not sep or not params.endswith(");"):
                return None
            if base == "construct":
                first = re.match(r"(.+?\*\s*p)(?:, |\))", params)
                if not first:
                    return None
                params = first[1] + ", "
            else:
                params = ""
            decl = prefix + base + "(" + params + "MethodArgs &&... args);"
            args = args[:1]
        rows.append(([arg if arg in decl else _argument_type(arg) for arg in args], decl))

    args, example = rows[0]
    if not args or any(len(values) != len(args) for values, _ in rows):
        return None
    pattern = re.compile(r"\w+|::|[^\s]")
    tokens = list(pattern.finditer(example))
    signatures = [pattern.findall(decl) for _, decl in rows]
    arguments = [[pattern.findall(value) for value in values] for values, _ in rows]
    variables = [f"MethodT{i}" for i in range(len(args))]
    params = []
    for value, var in zip(args, variables):
        # XP2's unscoped enum constants appear as qualified non-type
        # arguments without their enum type. C++17 can deduce that type.
        non_type = re.fullmatch(r"(?:\w+::)*[A-Z][A-Z0-9]*_[A-Z0-9_]+|-?\d+|true|false", value)
        params.append(("auto " if non_type else "class ") + var)

    if pack:
        params.append("class... MethodArgs")

    cursors = [0] * len(rows)
    result = []
    end = 0
    while cursors[0] < len(tokens):
        token = tokens[cursors[0]]
        result.append(example[end:token.start()])
        matches = []
        for i in range(len(args)):
            if all(values[i] and sig[pos:pos + len(values[i])] == values[i]
                   for pos, sig, values in zip(cursors, signatures, arguments)):
                matches.append(i)
        if matches:
            index = max(matches, key=lambda i: len(arguments[0][i]))
            result.append(variables[index])
            cursors = [pos + len(values[index]) for pos, values in zip(cursors, arguments)]
        elif all(pos < len(sig) and sig[pos] == token.group() for pos, sig in zip(cursors, signatures)):
            result.append(token.group())
            cursors = [pos + 1 for pos in cursors]
        else:
            return None
        end = tokens[cursors[0] - 1].end()
    if any(pos != len(sig) for pos, sig in zip(cursors, signatures)):
        return None
    if len(group) == 1 or len(set(args)) < len(args) or pack:
        problems.append({"name": record["name"], "reason": "ambiguous member template inference " + group[0]["name"]})
    return "template<" + ", ".join(params) + ">\n" + "".join(result)


def _methods(record, members, problems):
    groups = {}
    for member in members:
        if member["kind"] != "method":
            continue
        name = member["name"]
        if re.match(r"^(?!operator<)\w+<", name):
            key = (name.split("<")[0], member.get("file"), member.get("line"), member["access"])
            groups.setdefault(key, []).append(member)
        else:
            yield _method(member), [member]
    for key, group in groups.items():
        inferred = _infer_method(record, group, problems)
        if not inferred:
            problems.append({"name": record["name"], "reason": f"unresolved member template {key[0]} at line {key[2]}"})
            for member in group:
                yield member["decl"], [member]
        else:
            yield inferred, group


def _method(member):
    name = member["name"]
    decl = member["decl"]
    if name.startswith("operator ") and not name.startswith(("operator new", "operator delete")):
        # Clang often gives only the unqualified basename in DW_AT_name.
        return decl.replace(name + "(", "operator " + member["type"] + "(", 1)
    return decl


def enum_decl(decl: str) -> str:
    # An anonymous enum cannot be scoped. The DWARF printer also reports
    # some unsigned enumerators as signed (notably WorldBuilder hashes).
    decl = re.sub(r"^enum class\s+(?=[:{])", "enum ", decl)
    underlying = re.search(r" : (uint(?:8|16|32|64)?(?:_t)?|unsigned(?: \w+)*) \{", decl)
    if underlying:
        target = underlying[1]
        decl = re.sub(r"= (-\d+)(?=\s*[,}])", rf"= static_cast<{target}>(\1)", decl)
    return decl


def _head(record, anonymous=False):
    prefix = record.get("template_decl") or ""
    name = "" if anonymous else " " + record["short_name"]
    return (prefix + "\n" if prefix else "") + record["kind"] + name


def render(record: dict, records: dict[str, dict], problems: list[dict]) -> str:
    """Return a definition including children. The caller supplies the namespace."""
    return _render(record, records, problems, (), False)


def _render(record, records, problems, parents, anonymous):
    owner = record["name"]
    head = _head(record, anonymous)
    if record.get("bases"):
        head += " : " + ", ".join(base["decl"] for base in record["bases"])
    lines = [head + " {"]
    access = "private" if record["kind"] == "class" else "public"

    def emit(member, text):
        nonlocal access
        if member.get("access", access) != access:
            access = member["access"]
            lines.append(access + ":")
        lines.append(indent(text, "    "))

    members = [m for m in record["members"] if not m.get("artificial") and m["kind"] != "template"]
    # Methods can precede the definitions of nested types in the merged
    # index. Forward declarations also support mutually referring siblings.
    nested = {}
    for member in members:
        if member["kind"] != "nested":
            continue
        key = member["qualified"]
        child = records.get(key)
        if key in nested:
            continue
        nested[key] = child
        if not child:
            problems.append({"name": owner, "reason": "missing nested definition " + key})
        if member["name"]:
            emit(member, _head(child) + ";" if child else member["decl"])

    # Keep field order and virtual order. Hoist type declarations so that
    # methods can use aliases regardless of the DIE order.
    methods = {}
    for member in members:
        kind = member["kind"]
        if kind == "nested":
            key = member["qualified"]
            child = nested.pop(key, None)
            if child:
                if key in parents or key == owner:
                    problems.append({"name": owner, "reason": "recursive nested definition " + key})
                    continue
                emit(member, _render(child, records, problems, parents + (owner,), not member["name"]))
        elif kind == "method":
            continue
        elif kind == "field" and not member["name"] and "/* anonymous */" in member["decl"]:
            # The accompanying anonymous nested definition declares this field.
            continue
        elif kind == "enum":
            emit(member, enum_decl(member["decl"]))
        else:
            emit(member, member["decl"])

    for decl, group in _methods(record, members, problems):
        addresses = methods.setdefault((group[0]["access"], decl), set())
        for member in group:
            addresses.update(member.get("rvas", ()))
            if member.get("rva"):
                addresses.add(member["rva"])
    for (visibility, decl), addresses in methods.items():
        markers = "".join(f"// XP2 declaration {address:#x}\n" for address in sorted(addresses))
        emit({"access": visibility}, markers + decl)
    lines.append("};")
    return "\n".join(lines)
