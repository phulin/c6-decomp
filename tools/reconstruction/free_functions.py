"""Group externally linked DWARF subprograms by namespace after class headers settle."""
from collections import defaultdict
import re


def omission(row, tree, private, ident):
    if row["namespace"].startswith("rapidjson::") or "rapidjson::" in row["decl"]:
        return "RapidJSON dependency"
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
        row.update(reason=reason, header=None if reason else header(owner))
        if not reason:
            groups[owner].append(row)
    for owner, group in sorted(groups.items()):
        ns = group[0]["namespace"]
        tree.nodes[owner] = dict(kind="functions", namespace=ns)
        lines = []
        for row in sorted(group, key=lambda r: (r["name"], r["linkage"])):
            decl = tree.spell(row["decl"])
            for token in ident.findall(decl):
                ref, nested = tree.resolve(token, ns)
                tree.use(owner, ref, nested)
            lines.extend("// XP2 declaration " + hex(a) for a in row["rvas"])
            lines.append(decl)
        tree.bodies[owner] = qualify(ns, "\n".join(lines))
