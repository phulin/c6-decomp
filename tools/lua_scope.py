"""Sensitivity walk from native Lua interfaces, including instance methods."""
from collections import Counter, defaultdict
import re

from graph import read, table, require, inv
from graph_scope import gameplay_edges, walk, RUNTIME, CATALOG

BINDING = re.compile(r"GameCore::Lua::(?:XP[12]::)?I(\w+)::l(\w+)\(lua_State\*\)")
REGISTER = re.compile(r"::(RegisterMembers|pRegister|PushMethods)\(")


def script_calls(paths):
    """Conservative name matching. A colon call may refer to several interfaces."""
    for path in sorted(paths):
        for num, line in enumerate(path.read_text(encoding="latin-1").splitlines(), 1):
            code = line.partition("--")[0]
            for obj, name in re.findall(r"(?<!\.)\b([A-Z]\w*)\.(\w+)\s*\(", code):
                yield path, num, obj, name
            for name in re.findall(r":\s*(\w+)\s*\(", code):
                yield path, num, "", name


def matches(methods, names):
    out = set()
    for a, (owner, method) in methods.items():
        alias = owner[3:] if owner.startswith("Map") and owner not in ("Map", "MapConfiguration") else owner
        if (alias, method) in names or (owner, method) in names or ("", method) in names:
            out.add(a)
    return out


def main():
    scope = {r["rva"]: r for r in read("scope")}
    roles = {r["rva"]: r["role"] for r in read("coverage")}
    methods = {a: m.groups() for a, r in scope.items() if (m := BINDING.fullmatch(r["symbol"]))}
    graph, _ = gameplay_edges(list(read("callbacks")))
    stop = {a for a, r in scope.items() if r["group"] == "excluded"}
    registered = defaultdict(set)
    pointers = defaultdict(set)
    for row in read("references"):
        src, dst = row["source"], row["target"]
        if dst in methods and (m := REGISTER.search(scope[src]["symbol"])):
            registered[dst].add(m[1])
        # Keep these local to this analysis. Member pointers passed to the
        # templated Lua wrappers are references, not direct branches.
        if src in methods and dst in scope and row["role"] == "function":
            graph[src].append((3, row["site"], dst, "lua-pointer"))
            pointers[src].add(dst)
    scripts = list(read("scripts", inv.OUT))
    current = {r["target"] for r in scripts if r["kind"] == "binding"}
    require(current <= methods.keys(), "unclassified script entry")
    files = {inv.ASSETS / r["file"] for r in scripts}
    files |= {inv.ASSETS / r["reference"] for r in scripts if r["kind"] == "include"}
    gameplay = {p for folder in ("Base", "DLC") for p in (inv.ASSETS / folder).rglob("*.lua")
                if "ui" not in p.parts}
    calls = list(script_calls(gameplay | files))
    table("lua_mentions", "file line owner method",
          ((p.relative_to(inv.ASSETS), n, obj, name) for p, n, obj, name in calls))
    selected = matches(methods, {(obj, name) for p, _, obj, name in calls if p in files}) | current
    non_ui = matches(methods, {(obj, name) for _, _, obj, name in calls}) | selected
    table("lua_entries", "rva owner method registration stock_script selected_name gameplay_name pointers boundary",
          ((a, *methods[a], ",".join(sorted(registered.get(a, ()))), int(a in current), int(a in selected),
            int(a in non_ui), ",".join(sorted(pointers.get(a, ()))), scope[a]["reason"] if a in stop else "")
           for a in sorted(methods)))
    print("script files", len(files), len(gameplay), "registration evidence",
          Counter(m for kinds in registered.values() for m in kinds), "pointer pairs", sum(map(len,pointers.values())))
    rows = []
    stock = {a for a, r in scope.items() if r["reach"] not in ("outside", "record-only")}
    for mode, roots in (("current", current), ("selected", selected), ("non-ui", non_ui),
                        ("registered", set(registered)), ("all", set(methods))):
        paths = walk(dict.fromkeys(roots, "lua"), graph, stop, 4)
        extra = paths.keys() - stock
        pending = {a for a in extra if roles.get(a) in RUNTIME | CATALOG}
        print(mode, len(roots), "roots", len(roots-stop), "allowed", len(extra), "additional",
              len(pending), "screened", Counter(roles[a] for a in pending))
        for a in sorted(pending):
            chain = [a]
            while paths[chain[-1]][1]:
                chain.append(paths[chain[-1]][1])
            root = chain[-1]
            rows.append((mode, a, roles[a], root, ".".join(methods[root]), paths[a][0], paths[a][3],
                         " ".join(reversed(chain)), scope[a]["symbol"]))
    table("lua_review", "mode rva role root binding depth via path symbol", rows)


if __name__ == "__main__":
    main()
