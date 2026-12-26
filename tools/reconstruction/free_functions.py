"""Group externally linked DWARF subprograms by namespace after class headers settle."""
from collections import defaultdict
import re


def lua_get_specialization(row):
    # Lua_Utility.cpp defines these two strong specializations. The
    # primitive conversions in Lua_Common.h are weak instantiations.
    return bool(row.get("rvas")) and row["name"] in {
        "Lua::Details::Get<GameCore::PlotCoord>",
        "Lua::Details::Get<GameCore::Player::ComponentID>",
    }


def omission(row, tree, private, ident):
    if row["namespace"].startswith("rapidjson::") or "rapidjson::" in row["decl"]:
        return "RapidJSON dependency"
    if lua_get_specialization(row):
        return None
    if row.get("template"):
        return "template instance"
    if not row.get("rvas"):
        return "no address"
    if not re.fullmatch(r"\w+|operator[+*/%<>=&|!~^-]+", row["short_name"]):
        return "template instance or unsupported name"
    if not row["linkage"].startswith("_Z"):
        return "non-C++ linkage"
    if "(anonymous" in row["decl"]:
        return "anonymous type"
    # A function might be a friend. DWARF gives no basis to grant access or
    # make its argument public. Check both inner and enclosing template names.
    text = row["decl"]
    while "::" in text:
        for token in ident.findall(text):
            if token in private:
                return "non-public nested type " + token
            ref, nested = tree.resolve(token, row["namespace"])
            if nested and ref not in tree.nodes:
                return "incomplete enclosing type " + ref
        text, count = re.subn(r"<[^<>]*>", "", text)
        if not count:
            break


# Callers with live objects have no unwind cleanup for these calls.
NONTHROWING = {
    0x23292e0,  # SubRequirementStateIcon, from PushTextArguments at 0x2384500
}


def add_functions(tree, rows, ident, header, qualify):
    groups = defaultdict(list)
    private = {r["name"] + "::" + m["name"] for r in tree.records.values()
               for m in r["members"] if m["kind"] in ("nested", "typedef", "enum")
               and m["access"] != "public"}
    for row in rows:
        ns = row["namespace"]
        owner = ns + "::Functions" if ns else "Functions"
        reason = omission(row, tree, private, ident)
        if not reason and (not ident.fullmatch(owner) or owner in tree.lookup):
            reason = "invalid or occupied owner"
        # A nested type is only usable after its enclosing class is
        # defined. Declare its stream operators there, so unrelated
        # serializers need not include that class (e.g. GreatPeople).
        if (not reason and ns == "Serialization" and row["short_name"] in ("operator<<", "operator>>")
                and len(row.get("params", ())) == 2):
            value = row["params"][1]["type"].removeprefix("const ").removesuffix(" &")
            outer, nested = tree.resolve(value, ns)
            if nested and outer in tree.records and value in tree.lookup:
                owner = outer
        row.update(reason=reason, header=None if reason else header(owner))
        if not reason:
            groups[owner].append(row)
    for owner, group in sorted(groups.items()):
        ns = group[0]["namespace"]
        if owner not in tree.nodes:
            tree.nodes[owner] = dict(kind="functions", namespace=ns)
        lines = []
        if any(map(lua_get_specialization, group)):
            lines.append("template<class T> T Get(lua_State * L, int idx);")
        for row in sorted(group, key=lambda r: (r["name"], r["linkage"])):
            decl = tree.spell(row["decl"])
            if NONTHROWING.intersection(row["rvas"]):
                decl = decl.removesuffix(";") + " noexcept;"
            for token in ident.findall(decl):
                ref, nested = tree.resolve(token, ns)
                tree.use(owner, ref, nested)
            lines.extend("// XP2 declaration " + hex(a) for a in row["rvas"])
            lines.append("template<> " + decl if lua_get_specialization(row) else decl)
        declarations = qualify(ns, "\n".join(lines))
        if owner in tree.records:
            tree.bodies[owner] += "\n\n" + declarations
        else:
            tree.bodies[owner] = declarations


def stream_friends(tree, rows, evidence):
    """Only grant the exact operators observed accessing nonpublic members."""
    functions = {hex(a): row for row in rows if row.get("header")
                 for a in row["rvas"]}
    friends = defaultdict(list)
    for line in evidence:
        address, owner, members = line.split("\t")
        row = functions[address]
        op = row["short_name"]
        if op not in ("operator<<", "operator>>") or len(row["params"]) != 2:
            raise ValueError(f"expected stream operator at {address}")
        stream = "Serialization::" + ("OStream" if op == "operator<<" else "IStream")
        prefix = "const " if op == "operator<<" else ""
        args = [p["type"].replace("std::__1::", "std::") for p in row["params"]]
        values = {prefix + owner + " &", prefix + "std::shared_ptr<" + owner + "> &"}
        if args[0] != stream + " &" or args[1] not in values or row["type"] != args[0]:
            raise ValueError(f"wrong stream signature at {address}")
        if row["namespace"] not in ("Serialization", owner.rpartition("::")[0]):
            raise ValueError(f"stream operator outside owner namespace for {owner} at {address}")
        # A stream can access a private field of an embedded record directly.
        # Keep the actual parameter type in the grant on both classes.
        accessed = defaultdict(set)
        for path in members.split(","):
            record = owner
            for part in path.split("."):
                if record not in tree.records:
                    raise ValueError(f"expected embedded record in {path} at {address}")
                member = next((m for m in tree.records[record]["members"] if m.get("name") == part), None)
                if member is None:
                    raise ValueError(f"unknown member {path} at {address}")
                accessed[record].add(part)
                if len(accessed) > 1 and row["namespace"] != "Serialization":
                    raise ValueError(f"unsupported nested stream namespace at {address}")
                record = member.get("type")
        for record, names in accessed.items():
            tree.problems.append(dict(name=record, reason="inferred stream operator friendship",
                                      witness=address, members=sorted(names)))
            tree.use(record, stream, False)
            tree.use(record, owner, False)
            friends[record].append((row["namespace"], op, args))
    for owner, overloads in friends.items():
        declarations = []
        grants = []
        for namespace, op, (result, value) in overloads:
            if namespace != "Serialization":
                grants.append(f"    friend ::{result} {op}(::{result}, {value});")
                continue
            declarations.append(f"{result} {op}({result}, {value});")
            grants.append(f"    friend ::{result} ::Serialization::{op}(::{result}, {value});")
        name = tree.records[owner]["short_name"]
        pattern = r"((?:class|struct) " + re.escape(name) + r"(?: : [^{};]+)? \{\n)"
        body, count = re.subn(pattern, lambda m: m[1] + "\n".join(grants) + "\n", tree.bodies[owner])
        if count != 1:
            raise ValueError(f"stream friend owner definition missing for {owner}")
        if declarations:
            declarations = [tree.forward[owner], "namespace Serialization {", *declarations, "}"]
            body = "\n".join(declarations) + "\n\n" + body
        tree.bodies[owner] = body
