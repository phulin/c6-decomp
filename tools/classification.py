"""Classify every XP2 ELF entry once, independently of scenario reachability."""
from collections import Counter, defaultdict
import csv
from pathlib import Path
import re

from class_assembly import read_tsv
from inventory import digest, require
from library_symbols import callable_name

# Generated from the pinned image by graph.py. Includes all aliases and sizes.
SYMBOLS_SHA256 = "caa4685037974857e0d38d4b1ec9cc35b0a2203cc60a0f854945ddf8e071de9d"
CATEGORIES = ("implemented", "pending", "library code", "out-of-scope")


def symbols(path):
    result = defaultdict(list)
    for line, row in enumerate(read_tsv(path), 2):
        result[row["rva"]].append((line, row["symbol"]))
    return result


def validate(path):
    require(digest(path) == SYMBOLS_SHA256, "regenerate the pinned graph/symbols.tsv with tools/graph.py")


# Inspect the defining family. A parameter or return type containing these
# names says nothing about who owns the function.
LIBRARIES = {
    "std::": "C++ standard library",
    "eastl::": "EASTL",
    "rapidjson::": "RapidJSON",
    "fastdelegate::": "FastDelegate",
    "ASL::StdLib::": "ASL sorting and search algorithms",
    "Types::": "engine containers, pointers and allocators",
    "String::": "engine string library",
    "Platform::StaticHeapAllocator<": "engine allocator template",
    "Platform::HeapAllocator<": "engine allocator template",
    "Platform::TempHeapFallbackAllocator<": "engine allocator template",
    "Platform::StaticTempAllocator<": "engine allocator template",
    "AutoVariable::toStringVec<": "archive formatting template",
    "FAutoVariable<": "archive variable template",
    "FAutoArchiveClassContainer<": "archive container template",
    "FAutoArchiveClassContainerBase<": "archive container template",
    "RecycledIDContainer<": "recycled ID container template",
    "ReflectedIDContainer<": "reflected ID container template",
}
SERIALIZATION = re.compile(
    r"Serialization::(?:Serialize(?:From|To)(?:Sequence|Associative)Container|"
    r"ReadVersioned|ReadArray|WriteArray|EnumFromStream|EnumToStream|operator(?:<<|>>) ?)<")
CRT = re.compile(r"(?:_init|_fini|__clang_call_terminate|call_gmon_start|__do_global_dtors_aux|frame_dummy|(?:de)?register_tm_clones|"
                 r"__cxx_global_(?:var_init|array_dtor)(?:\.\d+)?|_GLOBAL__sub_I_.+)")


def classify_symbol(symbol):
    if CRT.fullmatch(symbol):
        return "out-of-scope", "compiler startup or cleanup wrapper"
    if symbol.startswith(("non-virtual thunk to ", "virtual thunk to ", "covariant return thunk to ")):
        return "out-of-scope", "compiler ABI adjustment thunk"
    name = callable_name(symbol)
    for prefix, reason in LIBRARIES.items():
        if name.startswith(prefix):
            return "library code", reason
    if re.match(r"(?:Copy|Move)Assignment(?:Do)?<", name) and "FAutoVariable<" in name:
        return "library code", "archive assignment template"
    if symbol.startswith(("AutoVariableString& operator<< <", "Serialization::OStream& operator<< <",
                          "Serialization::IStream& operator>><")):
        return "library code", "generic stream template"
    if SERIALIZATION.match(name):
        return "library code", "generic stream template"
    if name.startswith(("GameCore::AI::BehaviorTree::", "GameCore::AI::Tactical::",
                        "GameCore::AI::GrandStrategic::", "GameCore::AI::Operation::")):
        return "out-of-scope", "built-in AI strategy or move planning"
    if name.startswith(("Localization::", "Telemetry::", "GameCore::GameSummary::",
                        "GameEffects::TextProvider::", "GameEffects::Logging::")):
        return "out-of-scope", "presentation or telemetry"
    if name.startswith("GameCore::WorldBuilder::"):
        return "out-of-scope", "map editor"
    if "::$_" in symbol or "::{lambda" in symbol:
        return "pending", "unresolved closure, review enclosing behavior"
    return "pending", "unmapped native body, review required"


def classify(aliases):
    outcomes = {classify_symbol(name) for _, name in aliases}
    if len({category for category, _ in outcomes}) != 1:
        return "pending", "conflicting alias classifications, review required"
    return next(iter(outcomes))[0], " / ".join(sorted({reason for _, reason in outcomes}))


def write(path, fields, rows):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(fields.split())
        writer.writerows(rows)


def inventory(symbols, homes, parents, output):
    counts = Counter()
    def rows():
        for address, aliases in symbols.items():
            parent = parents.get(address, "")
            home, test, declaration, status = homes.get(parent or address, ("", "", "", ""))
            if parent:
                status, reason = "out-of-scope", "closure belongs to enclosing function"
            elif status == "implemented":
                reason = "documented implementation with source tag"
            elif status == "partial":
                status, reason = "pending", "partial reconstruction"
            elif status == "pending":
                reason = "pending C++ body"
            else:
                status, reason = classify(aliases)
            counts[status] += 1
            location = home or f"target/graph/symbols.tsv:{aliases[0][0]}"
            yield address, status, reason, location, test, declaration, parent, " | ".join(n for _, n in aliases)
    write(output, "rva status reason location test declaration parent_rva symbol", rows())
    return counts
