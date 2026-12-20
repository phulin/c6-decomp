"""Check XP2 abstract deleting destructors and representative concrete deletion paths.

Valid C++ deletion dispatches to a derived D0. Neither an invalid direct call
to a base D0 nor binary equivalence of host compiler output is required.
"""
from collections import defaultdict
import json

from class_assembly import read_tsv
from handler_assembly import SLOTS, check_slots, symbol
from inventory import ROOT, digest, require
import npc_ai_interface_lifetimes as ai
from row_lifetimes import TYPES
from special_members import Native

DIRECT = "18b20ba9246c175b24f4db352d89c9a23185d6cb0d11998c8d31f2845b297762"

# XP2 D0, C++ module and a concrete native descendant. City and Unit each
# have two abstract layers between the concrete object and ICore.
BASES = {
    "GameCore::City::Operations::BaseHandler": (
        "0x28216a0", "City/Operations/Manager", "GameCore::City::Operations::Build"),
    "GameCore::SharedParameters::Instance": (
        "0x2d51cd0", "SharedParameters", "GameCore::Unit::Commands::NameUnit::ClassParameters"),
    "GameCore::AI::IDiplomatic": ("0x206faa0", "AI/IDiplomatic", "GameCore::AI::Diplomatic"),
    "GameCore::AI::PlayerComponent": ("0x2824760", "AI/PlayerComponent", "GameCore::AI::Governors"),
    "GameCore::Map::IInstance": ("0x2a443f0", "Map/IInstance", "GameCore::Map::Instance"),
    "GameCore::City::IInstance": ("0x288ce30", "City/IInstance", "GameCore::City::Instance"),
    "GameCore::City::CInstance": ("0x286d170", "City/CInstance", "GameCore::City::Instance"),
    "GameCore::Unit::IInstance": ("0x2c1c630", "Unit/IInstance", "GameCore::Unit::Instance"),
    "GameCore::Unit::CInstance": ("0x2c12b40", "Unit/CInstance", "GameCore::Unit::Instance"),
    "GameCore::Diplomacy::Action::Instance": (
        "0x290e1c0", "Diplomacy/Action/Instance", "GameCore::Diplomacy::Action::StatementResult"),
    "GameCore::Diplomacy::Statement::Instance": (
        "0x2918120", "Diplomacy/Statement/Instance", "GameCore::Diplomacy::Statement::DeclareWar"),
    "GameCore::Diplomacy::Statement::ProposeAction": (
        "0x291b9c0", "Diplomacy/Statement/ProposeAction", "GameCore::Diplomacy::Statement::MakePeace"),
    "GameCore::Game::History::IHistoricMomentDispatcher": (
        "0x29eda10", "Game/History/Manager", "GameCore::Game::History::DiplomaticVPChanged"),
    "GameCore::Player::Operations::BaseHandler": (
        "0x2b56080", "Player/Operations/Manager", "GameCore::Player::Operations::StartObserverMode"),
    "GameCore::Player::Component::IInstance": (
        "0x2a65390", "Player/Component/IInstance", "GameCore::Player::Governors"),
    "Database::IDatabaseLogger": ("0x2d32a50", "DatabaseLogger", "GameCore::DatabaseLogger"),
}


# The global templates are outside the GameCore catalog. DWARF DIEs
# 0x783ece3, 0x836d318 and 0x851fdd6 declare the same pure slots 2..4.
CORES = {
    "Game": ("0x2976df0", "GameCore::Game::Stats"),
    "Map": ("0x2a42730", "GameCore::Map::Feature::Manager"),
    "Player": ("0x2a653d0", "GameCore::Player::Governors"),
}


def deleting_symbol(owner):
    if owner.startswith("CoreComponent<"):
        parent = owner.split("::")[1]
        return f"_ZN13CoreComponentIN8GameCore{len(parent)}{parent}9IInstanceEED0Ev"
    return symbol(owner, "D0")


def check_source(owner, complete, deleting, module):
    name = owner.split("::")[-1]
    implementation = {
        "City/Operations/Manager": "City/BuildQueue",
        "Diplomacy/Action/Instance": "Diplomacy/Manager",
        "Diplomacy/Statement/Instance": "Diplomacy/Manager",
        "Diplomacy/Statement/ProposeAction": "Diplomacy/Statement/DeclareWar",
    }.get(module, module)
    source = (ROOT / "src/GameCore" / (implementation + ".cpp")).read_text()
    body = " {" if module == "Map/IInstance" or name in ("IHistoricMomentDispatcher", "ProposeAction") else " = default;"
    require(f"// Linux XP2 RVA {complete}\n// Linux XP2 RVA {deleting}\n{name}::~{name}(){body}" in source,
            f"{owner}: missing paired destructor implementation")
    if owner != "Database::IDatabaseLogger":
        header = (ROOT / "include/GameCore" / (module + ".hpp")).read_text()
        marker = f"// XP2 declaration {deleting}"
        if owner == "GameCore::SharedParameters::Instance":
            marker += f"\n    // XP2 declaration {complete}"
        signature = f"~{name}() override;" if name == "ProposeAction" or module in ("Map/IInstance", "Player/Component/IInstance") else f"virtual ~{name}();"
        require(f"{marker}\n    {signature}" in header, owner)


def check_derived(native, types, tables, edges, owner, derived):
    current = derived
    while current != owner:
        base, = [b for b in types[current]["bases"] if b["offset"] == 0]
        require(base["decl"] == "public " + base["name"] and base["offset"] == 0, current)
        current = base["name"]
    rows = tables[derived]
    complete, deleting = rows[0]["target"], rows[1]["target"]
    check_slots(rows, complete, deleting)
    require(native.raw[deleting] == [(symbol(derived, "D0"), 18)]
            and not any(r["external"] == "__cxa_pure_virtual" for r in rows), derived)
    # Some leaf classes share their base cleanup in slot zero. D0 saves
    # this across that exact cleanup call and tail jumps to unsized delete.
    call, release = edges[deleting]
    require(call["target"] == complete and call["kind"] == "call"
            and release["kind"] == "jmp" and release["external"] == "_ZdlPv", derived)
    require(native.body(deleting) == (
        "push rbx", "mov rbx,rdi", f'call {call["operand"][2:]} <{native.symbols[complete][0]}@plt>',
        "mov rdi,rbx", "pop rbx", "jmp 1e79f60 <operator delete(void*)@plt>"), deleting)


def check_core(types, tables, owner, derived):
    header = (ROOT / "include/CoreComponent.hpp").read_text()
    rows = tables[owner]
    require(len(rows) == 5 and all(r["external"] == "__cxa_pure_virtual" for r in rows[2:]), owner)
    require(all(f'// Linux XP2 RVA {r["target"]}\n' in header for r in rows[:2])
            and "virtual ~CoreComponent() = default;" in header, owner)
    parent = owner[len("CoreComponent<"):-1]
    interface = parent.replace("::IInstance", "::Component::IInstance")
    require(types[interface]["size"] == 24 and types[interface]["bases"][0]["name"] == owner, interface)
    for slot, method in enumerate(("Initialize", "Uninitialize", "Reset"), 2):
        entry, = (m for m in types[derived]["members"] if m.get("slot") == slot)
        require(entry["name"] == method and entry["virtual"]
                and list(map(hex, entry["rvas"])) == [tables[derived][slot]["target"]]
                and tables[interface][slot]["external"] == "__cxa_pure_virtual", derived)
        if slot == 2:
            require(f"Initialize({parent} *" in entry["decl"], derived)


def check_map(native, types, tables, edges, owner):
    record = types[owner]
    require([(b["decl"], b["offset"]) for b in record["bases"]] == [
        ("public GameCore::Interfaces::ICore", 0),
        ("public CoreComponentContainer<GameCore::Map::Component::IInstance>", 8)], owner)
    require(record["size"] == 96 and any(m["name"] == "m_kComponentRegistry" and m["offset"] == 72
                                         for m in record["members"]), owner)
    methods = {m["slot"]: m["name"] for m in record["members"] if m.get("virtual")}
    require(methods[26] == "GetCities" and methods[27] == "EditCities" and len(tables[owner]) == 44, owner)
    require([r["target"] for r in tables[owner][4:8]] ==
            ["0x2a44510", "0x2a44520", "0x2a44630", "0x2a44660"], owner)
    complete = tables[owner][0]["target"]
    body = native.body(complete)
    require(complete == "0x2a443c0" and sorted(native.raw[complete]) ==
            [(symbol(owner, v), 45) for v in ("D1", "D2")], owner)
    require("vtable for GameCore::Map::IInstance" in body[2]
            and body[3:6] == ("add rax,0x10", "mov QWORD PTR [rbx],rax", "lea rdi,[rbx+0x48]")
            and "__vector_base<GameCore::Map::IInstance::ComponentEntry," in body[6]
            and body[7] == "lea rdi,[rbx+0x8]"
            and "CoreComponentContainer<GameCore::Map::Component::IInstance>::~CoreComponentContainer()" in body[8]
            and body[9:] == ("mov rdi,rbx", "pop rbx", "jmp 1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>"),
            owner)
    for derived, deleting in (("GameCore::Map::Instance", "0x2a47b20"),
                              ("GameCore::Cache::Map::Instance", "0x27c3100")):
        rows = tables[derived]
        require(rows[1]["target"] == deleting and
                "jmp 1f57190 <GameCore::Map::IInstance::~IInstance()@plt>" in native.body(rows[0]["target"]),
                derived)
    check_derived(native, types, tables, edges, owner, "GameCore::Cache::Map::Instance")


def check_logger(native, types, tables):
    # Database_Interfaces.h DIE 0xb357c83 is outside the GameCore type
    # catalog. Its public 8-byte base contributes only a vptr and Log.
    derived, base = "GameCore::DatabaseLogger", "Database::IDatabaseLogger"
    logger = types[derived]
    fields = [(m["name"], m["offset"]) for m in logger["members"]
              if m["kind"] == "field" and not m["static"]]
    require(logger["size"] == 16 and fields == [("m_Context", 8)]
            and len(tables[base]) == len(tables[derived]) == 3
            and tables[derived][2]["target"] == "0x2d32990", derived)
    require(native.raw["0x2d32a30"] == [(symbol(base, "C2"), 15)]
            and native.raw["0x2d32a40"] == [(symbol(base, "D2"), 1)]
            and sorted(native.raw["0x2d32960"]) == [(symbol(derived, v), 5) for v in ("D1", "D2")], base)
    ctor = native.body("0x2d32a30")
    require("vtable for Database::IDatabaseLogger" in ctor[0]
            and ctor[1:] == ("add rax,0x10", "mov QWORD PTR [rdi],rax", "ret")
            and native.body("0x2d32a40") == ("ret",)
            and native.body("0x2d32960") == ("jmp 1f7f4e0 <Database::IDatabaseLogger::~IDatabaseLogger()@plt>",),
            base)


def verify():
    native = Native()
    ai.check_dwarf(native)
    ai.check_native(native)
    ai.check_native_callers(native)
    graph = native.folder.parent / "graph"
    catalog = native.folder / "types.jsonl"
    require(digest(catalog) == TYPES and digest(graph / "slots.tsv") == SLOTS
            and digest(graph / "direct.tsv") == DIRECT, "wrong DWARF, vtable or direct edge index")
    descendants = {derived for _, _, derived in BASES.values()}
    cores = {f"CoreComponent<GameCore::{scope}::IInstance>": pair for scope, pair in CORES.items()}
    descendants.update(derived for _, derived in cores.values())
    descendants.add("GameCore::Player::Instance")
    descendants.add("GameCore::Cache::Map::Instance")
    addresses = {owner: entry[0] for owner, entry in BASES.items()}
    addresses.update({owner: pair[0] for owner, pair in cores.items()})
    owners = addresses.keys() | descendants | {f"GameCore::{scope}::Component::IInstance" for scope in CORES}
    with catalog.open() as stream:
        types = {t["name"]: t for t in map(json.loads, stream) if t["name"] in owners}
    tables = defaultdict(list)
    traps = set(addresses.values())
    for row in read_tsv(graph / "slots.tsv"):
        if row["target"] in traps:
            require(row["target"] == addresses.get(row["owner"])
                    and row["slot"] == "0x8" and row["subobject"] == "0", row["target"])
        if row["owner"] in owners and row["subobject"] == "0":
            tables[row["owner"]].append(row)
    paths = {tables[derived][1]["target"] for derived in descendants}
    edges = defaultdict(list)
    for row in read_tsv(graph / "direct.tsv"):
        require(row["target"] not in traps, f'unexpected direct transfer at {row["site"]}')
        if row["source"] in paths:
            edges[row["source"]].append(row)
    check_logger(native, types, tables)
    player = "GameCore::Player::Instance"
    require(tables[player][1]["target"] == "0x2b2f4a0", player)
    check_derived(native, types, tables, edges, "GameCore::Player::IInstance", player)
    with native.image.open("rb") as image:
        for owner, address in addresses.items():
            rows = tables[owner]
            complete = rows[0]["target"]
            check_slots(rows, complete, address)
            image.seek(int(address, 16))
            require(any(r["external"] == "__cxa_pure_virtual" for r in rows[2:])
                    and native.raw[address] == [(deleting_symbol(owner), 2)]
                    and image.read(2) == b"\x0f\x0b" and native.body(address) == ("ud2",), owner)
            if owner in cores:
                _, derived = cores[owner]
                check_core(types, tables, owner, derived)
                check_derived(native, types, tables, edges, owner, derived)
                continue
            _, module, derived = BASES[owner]
            pure = {int(r["slot"], 16) // 8 for r in rows if r["external"] == "__cxa_pure_virtual"}
            if owner == "GameCore::Map::IInstance":
                require(pure == {2, 3, *range(8, 42)}, owner)
                check_map(native, types, tables, edges, owner)
            elif owner == "GameCore::City::Operations::BaseHandler":
                require(pure == {4, 5, 7, 8, 11}, owner)
            elif owner in ("GameCore::SharedParameters::Instance", "GameCore::Player::Component::IInstance"):
                require(pure == {2, 3, 4}, owner)
            elif owner == "GameCore::Diplomacy::Statement::Instance":
                require(pure == {3, 9, 10, 11, 12}, owner)
            elif owner == "GameCore::Diplomacy::Statement::ProposeAction":
                require(pure == {9}, owner)
            else:
                require(2 in pure, owner)
            if owner != "Database::IDatabaseLogger":
                dtor, = (m for m in types[owner]["members"] if m["name"].startswith("~"))
                require(dtor["virtual"] and dtor["slot"] == 0
                        and sorted(map(hex, dtor["rvas"])) == sorted((complete, address)), owner)
            check_source(owner, complete, address, module)
            check_derived(native, types, tables, edges, owner, derived)
    print(f"{len(traps)} abstract XP2 D0 slots verified, "
          f"{len(BASES) + len(cores)} paired C++ definitions and {len(paths)} derived deletion paths")


if __name__ == "__main__":
    verify()
