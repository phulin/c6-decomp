"""Generate C++17 native declarations and their dependency and provenance index."""
import argparse
from collections import defaultdict
import csv
from graphlib import TopologicalSorter
import json
from pathlib import Path
import re

from free_functions import add_functions, stream_friends
from instantiate import member_signatures, occurrence_factories
from render import render, enum_decl, infer_access, infer_factory_leaves
from templates import canonicalize
from strings import refine
from packing import recover_layouts

ROOT = Path(__file__).resolve().parents[2]
IDENT = re.compile(r"[a-zA-Z_]\w*(?:::[a-zA-Z_]\w*)*")
SYSTEM = re.compile(r"u?int(?:_fast|_least)?(?:8|16|32|64|max|ptr)_t|size_t|ptrdiff_t|"
                    r"wint_t|wctype_t|time_t|tm|clock_t|_IO_FILE|FILE|div_t|_G_fpos_t|fpos_t|"
                    r"ldiv_t|lldiv_t|max_align_t|eastl_size_t|double_t|float_t|va_list|__.*|ssize_t|off_t")
STANDARD = """algorithm array cstdarg cstddef cstdint cstdio cstdlib cstring ctime deque functional
iterator limits list map memory set sstream string tuple type_traits unordered_map
unordered_set utility vector""".split()
EASTL = """vector map fixed_vector list fixed_list hash_map hash_set string string_view""".split()


def default_members(root):
    """A builder can emit both the default constructor and a virtual destructor."""
    result = {}
    with (root / "data/ports.tsv").open() as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            if row["evidence"] != "defaulted":
                continue
            source = Path(row["output"]).relative_to("src")
            owner = source.stem.removesuffix("CollectionBuilder")
            key = str(source.with_name(owner + ".hpp"))
            signature = f"{len(owner)}{owner}"
            if row["linkage"].endswith(signature + "C2Ev"):
                method = f"{owner}()"
            elif row["linkage"].endswith(signature + "D0Ev"):
                method = f"virtual ~{owner}()"
            else:
                raise ValueError(f"invalid default member for {source}")
            members = result.setdefault(key, {})
            if owner == source.stem or method in members:
                raise ValueError(f"invalid default member for {source}")
            members[method] = f"// Linux XP2 RVA {row['rva']}\n{method} = default;\n"
    return result


def inline_definitions(root):
    """Place recovered inline definitions after their owning declarations."""
    result = {}
    with (root / "data/ports.tsv").open() as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            if row["evidence"] not in {"inline", "source-inline"}:
                continue
            source = Path(row["output"]).relative_to("src")
            inl = source.with_suffix(".inl")
            marker = f"// Linux XP2 RVA {row['rva']}\n"
            caller = root / row["output"]
            if marker in caller.read_text():
                # The source file defines it inline for its own use.
                continue
            if not (root / "src" / inl).is_file():
                # A header-only method may be emitted in a consumer even if
                # its own source file never calls it. Require a unique body
                # belonging to a header that the consumer includes directly.
                headers = re.findall(r'^#include "([^"]+\.hpp)"$', caller.read_text(), re.M)
                candidates = {Path(h).with_suffix(".inl") for h in headers}
                owners = [path for path in candidates if (root / "src" / path).is_file()
                          and marker in (root / "src" / path).read_text()]
                if len(owners) != 1:
                    raise ValueError(f"{row['rva']} expected a unique inline definition in {caller}")
                inl, = owners
            header_path = str(inl.with_suffix(".hpp"))
            if header_path not in result:
                body = (root / "src" / inl).read_text()
                # A separate include already supplies the definitions. Pasting
                # them into a generated header defeats the file's pragma once.
                if caller.is_file() and f'#include "{inl}"' in caller.read_text().splitlines():
                    raise ValueError(f"{row['rva']} directly includes {inl}, use included evidence")
                result[header_path] = body
            if marker not in result[header_path]:
                raise ValueError(f"missing inline body for {row['rva']}")
    return result


def apply_inline(text, body):
    """Default special members on the first declaration when recovered there.

    Value initialization zeroes the object before invoking a non-user-provided
    constructor. An out-of-class default constructor skips that step.

    The first non-inline virtual method owns the vtable under the Itanium ABI.
    Defaulting out of class can therefore change which object emits it.
    """
    match = re.fullmatch(r"// Linux XP2 RVA (0x[0-9a-f]+)\n((?:virtual ~)?\w+\(\)) = default;\n", body)
    if not match:
        return text + "\n" + body
    declaration = f"// XP2 declaration {match[1]}\n    {match[2]};"
    if text.count(declaration) != 1:
        raise ValueError(f"missing or ambiguous special member declaration for {match[1]}")
    return text.replace(declaration, declaration[:-1] + " = default;")


def rows(directory, stem):
    with (directory / (stem + ".jsonl")).open() as stream:
        return [json.loads(line) for line in stream]


def write(path, text):
    if path.is_file() and path.read_text() == text:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)


def jsonlines(path, items):
    write(path, "".join(json.dumps(row, sort_keys=True) + "\n" for row in items))


def header(name):
    if not IDENT.fullmatch(name):
        raise ValueError("invalid qualified name " + name)
    return name.replace("::", "/") + ".hpp"


def qualify(ns, code):
    if not ns:
        return code
    return f"namespace {ns} {{\n\n{code}\n\n}} // namespace {ns}"


def project(name):
    return IDENT.fullmatch(name) and not SYSTEM.fullmatch(name) and not name.startswith(
        ("std::", "eastl::", "rapidjson::"))


def path_owner(r):
    ns = r["namespace"] + "::" if r["namespace"] else ""
    return ns + r["name"].removeprefix(ns).split("::")[0]


def outer_type(spelling):
    """Return the named type required by value, excluding indirection."""
    clean = re.sub(r"^(?:(?:const|volatile|typename|class|struct)\s+|::)*", "", spelling)
    first = IDENT.match(clean)
    if not first:
        return None
    level = 0
    for c in clean[first.end():]:
        level += (c == "<") - (c == ">")
        if level == 0 and c in "*&":
            return None
    return first[0]


def balanced_end(text, start):
    depth = 0
    for pos in range(start, len(text)):
        if text[pos] == "<":
            depth += 1
        elif text[pos] == ">":
            depth -= 1
            if not depth:
                return pos + 1
    return None


def compact(s):
    return re.sub(r"\s+", "", s)


class Spellings:
    """Expand instantiated aliases only where their exact DWARF target is known."""
    def __init__(self, aliases):
        self.expansions = {compact(a["name"]): a["type"] for a in aliases if "<" in a["name"]}
        names = {a["name"].split("<")[0] for a in aliases if "<" in a["name"]}
        self.pattern = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(names))) + r")(?=<)")

    def __call__(self, text):
        if self.expansions and "<" in text:
            result = []
            start = 0
            for match in self.pattern.finditer(text):
                if match.start() < start:
                    continue
                end = balanced_end(text, match.end())
                if end:
                    target = self.expansions.get(compact(text[match.start():end]))
                    if target:
                        result.extend([text[start:match.start()], target])
                        start = end
            text = "".join(result) + text[start:]
        text = re.sub(r"(\w+(?:<\d+>)?)(\[\d+\]) (\w+);", r"\1 \3\2;", text)
        text = text.replace("eastl::string8_view", "eastl::basic_string_view<char>")
        text = re.sub(r"(?<![\w])9223372036854775808;", "9223372036854775808ULL;", text)
        text = text.replace("std::__1::", "std::")
        text = text.replace("__va_list_tag *", "va_list ")
        text = text.replace("String::BasicStringAlloc, ASCII", "Platform::StaticHeapAllocator<5, 0>, String::ASCII")
        # The nested GameCore::Types namespace shadows the global utility library.
        return re.sub(r"(?<![:\w])(Types|String|Platform|Data|Serialization|Database|Lua|Hex|Reflection)::", r"::\1::", text)


class Tree:
    def __init__(self, records, enums, aliases, incomplete, functions, problems, host):
        self.problems = problems
        self.spell = Spellings(aliases)
        self.records = {o["name"]: o for o in records}
        # Some named typedefs introduce an unnamed enum. Use its actual DIE,
        # since the type printer has no name to insert in the declaration.
        by_enum = {e["name"]: e for e in enums}
        for a in aliases:
            target = by_enum.get(a.get("type_name"))
            if target and target.get("anonymous"):
                a["decl"] = "typedef " + target["decl"].rstrip(";") + " " + a["short_name"] + ";"
        self.nodes = {}
        self.forward = {}
        self.dependencies = defaultdict(set)
        self.soft = defaultdict(set)
        self.host = {}
        self.lookup = {}
        self.bodies = {}
        self.functions = defaultdict(list)
        self.families = {}
        for o in records:
            if "(anonymous namespace in Route_Instance.cpp:" in o["name"] and o["short_name"] == "SparseAttributeTable":
                # The same source template appears with TU-local names in both
                # Route_Instance.cpp and Lua_IMapRoutes.cpp. Use the definition
                # selected by the typed field in Route::Manager.
                owner = "GameCore::Map::SparseAttributeTable"
                self.records[owner] = dict(o, name=owner, namespace="GameCore::Map", internal=True)
                self.nodes[owner] = self.records[owner]
                for family in records:
                    if family["name"].startswith("GameCore::Map::(anonymous namespace") and family["short_name"] == "SparseAttributeTable":
                        self.lookup[family["name"]] = owner
                        for instance in family.get("instances", []):
                            self.families[instance] = owner
                self.problems.append(dict(name=owner, reason="TU-local template from Route_Instance.cpp"))
        # These names have internal linkage in the XP2 unity translation unit.
        # Keep the source file in the path, never in the C++ namespace.
        for o in records:
            if o["namespace"] == "(anonymous namespace in _GameEffects_XP2_All.cpp:0)":
                key = "GameEffects::Local::" + o["short_name"]
                self.nodes[key] = dict(o, namespace="", internal=True)
                self.lookup[o["name"]] = key
        for o in records + incomplete:
            name = o["name"]
            if not project(name) or path_owner(o) != name:
                continue
            if name in self.records:
                self.nodes[name] = self.records[name]
            if not o.get("template_decl") and o["kind"] != "forward":
                fwd = o["kind"] + " " + o["short_name"] + ";"
                ns = o["namespace"]
                self.forward[name] = f"namespace {ns} {{ {fwd} }}" if ns else fwd
        for o in aliases + enums:
            name = o["name"]
            if project(name) and name not in self.nodes:
                self.nodes[name] = o
        for o in functions:
            name = o["name"]
            if project(name):
                self.functions[name].append(o)
                self.nodes[name] = o
        for h in sorted(host.rglob("*.hpp")):
            name = "::".join(h.relative_to(host).with_suffix("").parts)
            if name in self.nodes:
                raise ValueError("host overlay must not replace a DWARF definition: " + name)
            self.host[name] = h
            self.nodes[name] = dict(name=name, namespace=name.rpartition("::")[0], kind="host")
        for n in set(self.forward) | set(self.nodes):
            self.lookup[n] = n
        self.typedefs = {}
        for o in records:
            for m in o["members"]:
                if m["kind"] == "typedef":
                    self.typedefs[o["name"] + "::" + m["name"]] = m["type"]
            if path_owner(o) in self.nodes:
                self.lookup[o["name"]] = path_owner(o)
                for instance in o.get("instances", []):
                    self.families[instance] = o["name"]

    def resolve(self, token, ns):
        if "::" not in token and ns:
            qualified = ns + "::" + token
            if qualified in self.lookup:
                return self.lookup[qualified], self.lookup[qualified] != qualified
            # Typedefs inside function pointer declarators can lose the
            # enclosing namespace in the LLVM type printer.
            parent = ns.rpartition("::")[0]
            while parent:
                candidate = parent + "::" + token
                if self.nodes.get(candidate, {}).get("kind") == "typedef":
                    return candidate, True
                parent = parent.rpartition("::")[0]
        name = token
        while name:
            if name in self.lookup:
                parent = self.lookup[name]
                return parent, parent != token
            name = name.rpartition("::")[0]
        return None, False

    def use(self, owner, token, hard):
        if not token or token == owner:
            return
        if token in self.forward and (not hard or token not in self.nodes):
            self.soft[owner].add(token)
        else:
            self.dependencies[owner].add(token)

    def analyze(self, owner, o):
        ns = o["namespace"]

        def complete(text, seen):
            name = outer_type(text)
            if not name:
                return
            if name in self.typedefs and name not in seen:
                complete(self.typedefs[name], seen | {name})
                return
            # EASTL instantiates element destruction from implicitly generated
            # virtual destructors, even when no method body uses the element.
            if name == "eastl::vector" and "<" in text:
                complete(text.split("<", 1)[1].split(",", 1)[0], seen)
                return
            ref, _ = self.resolve(name, ns)
            if not ref or ref in seen:
                return
            self.use(owner, ref, True)
            seen.add(ref)
            obj = self.nodes.get(ref)
            if obj and obj["kind"] == "typedef":
                complete(obj["type"], seen)
            if name in {"FAutoVariable", "Types::StaticArray", "std::array", "eastl::fixed_vector",
                        "Types::Optional", "GameCore::Optional"} and "<" in text:
                complete(text.split("<", 1)[1].split(",", 1)[0], seen)
        for b in o.get("bases", []):
            complete(b["name"], set())
        for m in o.get("members", []):
            if m["kind"] == "field" and not m.get("static") and not m.get("artificial"):
                complete(m["type"], set())

    def covariant(self, record, result):
        """Only overriding methods with a changed result need the full type."""
        methods = {m["name"] for m in record.get("members", []) if m.get("virtual")
                   and outer_type(m["type"].rstrip(" *&")) == result}
        pending = [b["name"] for b in record.get("bases", [])]
        seen = set()
        while pending:
            base = pending.pop()
            if base not in self.records or base in seen:
                continue
            seen.add(base)
            parent = self.records[base]
            for m in parent["members"]:
                if m.get("virtual") and m["name"] in methods and result not in m["type"]:
                    return True
            pending.extend(b["name"] for b in parent.get("bases", []))
        return False

    def build(self):
        for name, o in sorted(self.nodes.items()):
            if name in self.host:
                body = self.host[name].read_text()
                for file in re.findall(r'#include "([^"]+)\.hpp"', body):
                    self.use(name, file.replace("/", "::"), True)
                self.bodies[name] = body.removeprefix("#pragma once\n\n")
                continue
            kind = o["kind"]
            if name in self.functions:
                text = "\n".join(sorted(set(f["decl"] for f in self.functions[name])))
            elif kind == "enum":
                text = enum_decl(o["decl"], name)
            elif kind in {"typedef", "forward"}:
                text = o["decl"]
            else:
                text = render(o, self.records, self.problems)
            body = self.spell(text)
            for type_name in re.findall(r"(?:eastl::hash_map|DefaultInline|InlineVector|StaticArray|std::array|eastl::fixed_vector|std::deque|Utilities::Queue|Lists::Handler|IndexList|::Optional|::NodeVector|::CollectorFirstValid)<\s*(?:::)?([\w:]+)\s*[,>]", body):
                self.use(name, self.resolve(type_name, o["namespace"])[0], True)
            for type_name in re.findall(r"(?:HexGridData|eastl::hash_map)<[^,<>]+,\s*(?:::)?([\w:]+)\s*[,>]", body):
                self.use(name, self.resolve(type_name, o["namespace"])[0], True)
            # A covariant override needs the derived result class to be complete.
            for result in re.findall(r"\bvirtual (?:const )?([\w:]+) [*&]", body):
                target = self.typedefs.get(result, result)
                derived = self.records.get(target)
                if derived and derived.get("bases") and self.covariant(o, result):
                    self.use(name, self.resolve(target, o["namespace"])[0], True)
            for comparator in re.findall(r"([\w:]+Comparator)\s*[,>]", body):
                self.use(name, self.resolve(comparator, o["namespace"])[0], True)
            if name == "Serialization::IStream":
                # Complete the public calls around the nested DWARF type.
                # Slot order comes from the Civ6 MemoryIStream vtable at
                # 0x53cc710, including the original spelling of Recieve.
                self.use(name, "Platform::Allocator", False)
                self.use(name, "Platform::MemoryBuffer", False)
                request = "    struct ReadRequest;"
                if body.count(request) != 1:
                    raise ValueError("unexpected IStream::ReadRequest declaration")
                interface = """public:
    struct ReadRequest;
    virtual ~IStream() = default;
    virtual bool IsOpen() const = 0;
    virtual size_t GetSize() const = 0;
    virtual size_t GetOffset() const = 0;
    virtual void SetOffset(size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::Allocator&, bool) = 0;
    virtual void Read(const ReadRequest&, void*, size_t) = 0;
    virtual void Read(const ReadRequest&, ::Platform::MemoryBuffer&, bool) = 0;
    virtual void Block() = 0;
    virtual void Recieve(unsigned int) = 0;
    virtual unsigned int OutstandingRequests() = 0;
    virtual bool IsMemoryStream() const;
    // Civ6 0x396a6f0. XP2 does not call it.
    void Skip(size_t);"""
                body = body.replace(request, interface)
                self.problems.append(dict(name=name, reason="inferred IStream virtual interface",
                                          witness="Civ6 0x53cc710"))
            if o.get("incomplete"):
                body = "// Partial DWARF interface. Object layout unknown.\n" + body
            if o.get("internal"):
                self.analyze(name, o)
                body = "namespace {\n\n" + body + "\n\n} // namespace"
            self.bodies[name] = qualify(o["namespace"], body)
            if kind == "enum":
                body = body.partition("{")[0]
            # An unqualified friend template declares the template itself.
            # Requiring its definition here creates a cycle when the table
            # also needs the complete iterator. Keep other uses in the scan.
            body = re.sub(r"\btemplate\s*<[^<>;]+>\s+friend\s+(?:class|struct)\s+\w+\s*;", "", body)
            for token in set(IDENT.findall(body)):
                ref, nested = self.resolve(token, o["namespace"])
                self.use(name, ref, nested)
        for r in self.records.values():
            owner = path_owner(r)
            if owner in self.nodes:
                self.analyze(owner, r)

    def emit(self, out, free=(), stream_access=()):
        self.build()
        add_functions(self, free, IDENT, header, qualify)
        stream_friends(self, free, stream_access)
        unknown = set().union(*self.dependencies.values()) - self.nodes.keys()
        if unknown:
            raise ValueError("missing complete declarations for " + str(sorted(unknown)))
        # The umbrella can mask accidental cycles. Fail before writing headers.
        tuple(TopologicalSorter(self.dependencies).static_order())
        dest = out / "include"
        write(dest / "MSVC2012.hpp", Path(__file__).with_name("MSVC2012.hpp").read_text())
        common = ["#pragma once", ""]
        common += [f"#include <{h}>" for h in STANDARD]
        common += [f"#include <EASTL/{h}.h>" for h in EASTL]
        write(dest / "EastlVectorMap.hpp", Path(__file__).with_name("EastlVectorMap.hpp").read_text())
        write(dest / "EastlHashes.hpp", Path(__file__).with_name("EastlHashes.hpp").read_text())
        common.append('#include "EastlHashes.hpp"')
        write(dest / "Libraries.hpp", "\n".join(common) + "\n")
        index = []
        inline = inline_definitions(ROOT)
        defaults = default_members(ROOT)
        for name, o in sorted(self.nodes.items()):
            strong = sorted(self.dependencies[name])
            soft = sorted(self.soft[name].difference(strong))
            prelude = ["#pragma once", "", '#include "Libraries.hpp"']
            if "eastl::vector_map<" in self.bodies[name]:
                prelude.append('#include "EastlVectorMap.hpp"')
            if "std::MSVC2012::" in self.bodies[name]:
                prelude.append('#include "MSVC2012.hpp"')
            if soft:
                prelude += [""] + [self.forward[t] for t in soft]
            if strong:
                prelude += [""] + [f'#include "{header(t)}"' for t in strong]
            text = "\n".join(prelude) + "\n\n" + self.bodies[name] + "\n"
            for definition in defaults.pop(header(name), {}).values():
                text = apply_inline(text, definition)
            if header(name) in inline:
                text = apply_inline(text, inline.pop(header(name)))
            write(dest / header(name), text)
            index.append(dict(name=name, header=header(name), kind=o["kind"], source=o.get("file"),
                              internal=o.get("internal", False), incomplete=o.get("incomplete", False),
                              line=o.get("line"), requires=strong, forward=soft,
                              instances=o.get("instances", [])))
        if inline or defaults:
            raise ValueError(f"unmapped inline definitions: {sorted(set(inline) | set(defaults))}")
        jsonlines(out / "declarations.jsonl", index)
        jsonlines(out / "issues.jsonl", self.problems)
        jsonlines(out / "instances.jsonl", (dict(name=k, owner=v) for k, v in sorted(self.families.items())))
        write(dest / "GameCore/Game/Gossip/OccurrenceFactories.inl", occurrence_factories(self.families))
        include_all(dest / "XP2.hpp", (r["header"] for r in index))
        return index


def include_all(path, names):
    write(path, "#pragma once\n\n" + "".join(f'#include "{n}"\n' for n in names))


def generate(source, out):
    raw = rows(source, "types")
    aliases = rows(source, "aliases")
    records, problems = canonicalize(raw, aliases)
    incomplete = rows(source, "incomplete")
    # ReadRequest is defined in full inside a stream whose own layout is
    # unavailable. Keep its enclosing interface explicitly partial.
    for o in incomplete:
        if o["name"] == "Serialization::IStream":
            records.append(o)
            problems.append(dict(name=o["name"], reason="incomplete stream layout"))
    refine(records, incomplete, problems)
    recover_layouts(records, aliases)
    infer_access(records, problems)
    with (ROOT / "docs/templates/factories/addresses.tsv").open() as stream:
        archetypes = {int(r["rva"], 16): r["archetype"] for r in csv.DictReader(stream, delimiter="\t")}
    infer_factory_leaves(raw, records, archetypes, problems)
    functions = rows(source, "functions") if (source / "functions.jsonl").exists() else []
    tree = Tree(records, rows(source, "enums"), aliases, incomplete,
                functions, problems, Path(__file__).with_name("host"))
    if not (source / "free-functions.jsonl").exists():
        raise SystemExit("Refresh DWARF with tools/classes.py --reconstruction for free functions")
    free = rows(source, "free-functions")
    access = Path(__file__).with_name("stream_friends.tsv").read_text().splitlines()
    index = tree.emit(out, free, access)
    jsonlines(out / "member-instances.jsonl", member_signatures(raw))
    jsonlines(out / "free-functions.jsonl", free)
    coverage = []
    markers = defaultdict(set)
    for row in index:
        for addr in re.findall(r"// XP2 declaration (0x[0-9a-f]+)", tree.bodies[row["name"]]):
            markers[int(addr, 16)].add(row["header"])
    expected = defaultdict(set)
    for o in raw:
        name = o["name"]
        canonical = tree.families.get(name, name)
        owner = tree.lookup.get(canonical)
        path = header(owner) if owner in tree.nodes else None
        reason = None
        if not path:
            if name.startswith("rapidjson::") or SYSTEM.fullmatch(name) or (" in " in name and ".h:" in name):
                reason = "library"
            elif "(anonymous class in " in name:
                reason = "anonymous class"
            else:
                reason = "unmapped"
        coverage.append(dict(name=name, owner=canonical, header=path, reason=reason))
        if path:
            for m in o["members"]:
                if m["kind"] == "method" and not m.get("artificial"):
                    for a in m.get("rvas", []):
                        expected[a].add(path)
    missing = [dict(rva=hex(a), expected=sorted(paths), actual=sorted(markers.get(a, ())))
               for a, paths in sorted(expected.items()) if not paths.issubset(markers.get(a, ()))]
    jsonlines(out / "missing-markers.jsonl", missing)
    jsonlines(out / "coverage.jsonl", coverage)
    summary = dict(free_declared=sum(bool(f["header"]) for f in free),
                   free_omitted=sum(bool(f["reason"]) for f in free),
                   records=len(raw), headers=len(index), mapped=sum(bool(r["header"]) for r in coverage),
                   unmapped=sum(r["reason"] == "unmapped" for r in coverage),
                   issues=len(problems), marker_rvas=len(markers), missing_markers=len(missing))
    write(out / "summary.json", json.dumps(summary, indent=2, sort_keys=True) + "\n")
    print(json.dumps(summary))
    if missing or summary["unmapped"]:
        raise SystemExit(f"Unmapped declarations. See {out}/coverage.jsonl and missing-markers.jsonl")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, default=ROOT / "target/reconstruction")
    parser.add_argument("--out", type=Path, default=ROOT / "target/reconstruction/generated")
    args = parser.parse_args()
    generate(args.input, args.out)
