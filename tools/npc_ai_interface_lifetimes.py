"""Verify the vtable-only AI interface lifetimes against XP2 and C++ probes."""
import json
from class_assembly import read_tsv
from inventory import ROOT, require
from special_members import Native, compare_callers, compile_probe, require_return


INTERFACES = {
    "IDiplomatic": {
        "constructor": "0x206c530",
        "destructor": "0x206fa90",
        "deleting": "0x206faa0",
        "pure": (
            "GetDiplomaticState", "GetDiplomaticStateIndex", "GetKnownDiplomaticScore",
            "AdjustDiplomaticScore", "AdjustBaseDiplomacy", "WantsToBefriend",
            "GetDiplomaticModifiers", "GetMinimalForceStrengthToWatch",
            "GetMinimalForceStrengthToWorry", "GetDiplomaticScore",
        ),
    },
    "PlayerComponent": {
        "constructor": "0x2824740",
        "destructor": "0x2824750",
        "deleting": "0x2824760",
        "pure": ("Initialize", "Uninitialize"),
    },
}


PROBE_TYPES = r"""
using namespace GameCore::AI;
using DiplomaticModifiers = std::vector<std::pair<::FixedPointT<8>, Localization::String>>;

static_assert(sizeof(IDiplomatic) == 8 && std::is_abstract_v<IDiplomatic>);
static_assert(sizeof(PlayerComponent) == 8 && std::is_abstract_v<PlayerComponent>);
static_assert(std::is_base_of_v<PlayerComponent, Governors> && !std::is_abstract_v<Governors>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetDiplomaticState),
              const char * (IDiplomatic::*)(GameCore::PlayerTypes) const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetDiplomaticStateIndex),
              int (IDiplomatic::*)(GameCore::PlayerTypes) const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetKnownDiplomaticScore),
              int (IDiplomatic::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::AdjustDiplomaticScore),
              void (IDiplomatic::*)(GameCore::FixedPoint, GameCore::PlayerTypes,
                                    GameCore::DiplomaticVisibilityTypes)>);
static_assert(std::is_same_v<decltype(&IDiplomatic::AdjustBaseDiplomacy),
              void (IDiplomatic::*)(GameCore::PlayerTypes, int)>);
static_assert(std::is_same_v<decltype(&IDiplomatic::WantsToBefriend),
              bool (IDiplomatic::*)(GameCore::PlayerTypes) const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetDiplomaticModifiers),
              DiplomaticModifiers (IDiplomatic::*)(GameCore::PlayerTypes) const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetMinimalForceStrengthToWatch),
              GameCore::FixedPoint (IDiplomatic::*)() const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetMinimalForceStrengthToWorry),
              GameCore::FixedPoint (IDiplomatic::*)() const>);
static_assert(std::is_same_v<decltype(&IDiplomatic::GetDiplomaticScore),
              int (IDiplomatic::*)(GameCore::PlayerTypes) const>);
static_assert(std::is_same_v<decltype(&PlayerComponent::Initialize),
              void (PlayerComponent::*)(GameCore::Player::IInstance *)>);
static_assert(std::is_same_v<decltype(&PlayerComponent::Uninitialize),
              void (PlayerComponent::*)()>);

// Probe-only concrete shells allow callers to construct and destroy the abstract bases.
struct ProbeDiplomatic final : IDiplomatic {
    const char * GetDiplomaticState(GameCore::PlayerTypes) const override { return nullptr; }
    int GetDiplomaticStateIndex(GameCore::PlayerTypes) const override { return 0; }
    int GetKnownDiplomaticScore(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes) const override { return 0; }
    void AdjustDiplomaticScore(GameCore::FixedPoint, GameCore::PlayerTypes,
                               GameCore::DiplomaticVisibilityTypes) override {}
    void AdjustBaseDiplomacy(GameCore::PlayerTypes, int) override {}
    bool WantsToBefriend(GameCore::PlayerTypes) const override { return false; }
    DiplomaticModifiers GetDiplomaticModifiers(GameCore::PlayerTypes) const override { return {}; }
    GameCore::FixedPoint GetMinimalForceStrengthToWatch() const override { return {}; }
    GameCore::FixedPoint GetMinimalForceStrengthToWorry() const override { return {}; }
    int GetDiplomaticScore(GameCore::PlayerTypes) const override { return 0; }
};

struct ProbeComponent final : PlayerComponent {
    void Initialize(GameCore::Player::IInstance *) override {}
    void Uninitialize() override {}
};
"""


PROBES = r"""
extern "C" void make_diplomatic(void *p) { ::new (p) ProbeDiplomatic; }
extern "C" void drop_diplomatic(void *p) { static_cast<ProbeDiplomatic *>(p)->~ProbeDiplomatic(); }
extern "C" void base_diplomatic(GameCore::AI::IDiplomatic *p) { p->~IDiplomatic(); }
extern "C" void make_component(void *p) { ::new (p) ProbeComponent; }
extern "C" void drop_component(void *p) { static_cast<ProbeComponent *>(p)->~ProbeComponent(); }
extern "C" void base_component(GameCore::AI::PlayerComponent *p) { p->~PlayerComponent(); }
"""


def prefix(name):
    return "_ZN8GameCore2AI" + str(len(name)) + name


def method_rows(native):
    return {row["rva"]: row for row in read_tsv(native.folder / "methods.tsv")
            if row["rva"] in {address for spec in INTERFACES.values()
                              for address in (spec["constructor"], spec["destructor"], spec["deleting"])} }


def check_dwarf(native):
    types_path = native.folder / "types.jsonl"
    require(types_path.is_file(), "missing XP2 DWARF type records")
    types = {}
    derived = {f"GameCore::AI::{name}": set() for name in INTERFACES}
    with types_path.open() as stream:
        for line in stream:
            item = json.loads(line)
            if item.get("name") in {f"GameCore::AI::{name}" for name in INTERFACES}:
                types[item["name"]] = item
            for base in item.get("bases", []):
                if base.get("name") in derived:
                    derived[base["name"]].add(item["name"])
    methods = method_rows(native)
    require(len(methods) == 6, "ambiguous XP2 lifetime methods")

    for name, spec in INTERFACES.items():
        owner = f"GameCore::AI::{name}"
        native_type = types.get(owner)
        require(native_type is not None and native_type["size"] == 8, f"{owner}: missing size")
        require(native_type["bases"] == [], f"{owner}: unexpected base construction/destruction")
        data_fields = [item for item in native_type["members"]
                       if item["kind"] == "field" and not item.get("artificial")]
        vptrs = [item for item in native_type["members"]
                 if item["kind"] == "field" and item.get("artificial")]
        require(not data_fields and len(vptrs) == 1 and vptrs[0]["offset"] == 0,
                f"{owner}: unexpected member lifetime")
        pure = [item for item in native_type["members"]
                if item["kind"] == "method" and item.get("decl", "").endswith("= 0;")]
        require(tuple(item["name"] for item in pure) == spec["pure"],
                f"{owner}: pure virtual interface differs from DWARF")
        destructor = next(item for item in native_type["members"]
                          if item["kind"] == "method" and item["name"] == f"~{name}")
        require(destructor.get("slot") == 0
                and tuple(item.get("slot") for item in pure) == tuple(range(2, 2 + len(pure))),
                f"{owner}: virtual ABI slot order differs")
        header = (ROOT / "include/GameCore/AI" / f"{name}.hpp").read_text()
        locations = [header.find(method) for method in spec["pure"]]
        require(all(location >= 0 for location in locations)
                and locations == sorted(locations), f"{owner}: virtual slot declarations differ")

        ctor_row = methods[spec["constructor"]]
        dtor_row = methods[spec["destructor"]]
        deleting_row = methods[spec["deleting"]]
        require(ctor_row["owner"] == owner and ctor_row["method"] == name
                and ctor_row["declaration"] == f"{name}();", f"{owner}: constructor ownership differs")
        require(dtor_row["owner"] == owner and dtor_row["method"] == f"~{name}"
                and dtor_row["declaration"] == f"virtual ~{name}();", f"{owner}: destructor ownership differs")
        require(deleting_row["owner"] == owner and deleting_row["method"] == f"~{name}",
                f"{owner}: deleting destructor ownership differs")

    require(derived == {
        "GameCore::AI::IDiplomatic": {"GameCore::AI::Diplomatic"},
        "GameCore::AI::PlayerComponent": {"GameCore::AI::Governors"},
    }, "abstract base derived types differ from DWARF")
    return derived


def check_native(native):
    methods = method_rows(native)
    native_entries = []
    deleting_addresses = []
    for name, spec in INTERFACES.items():
        p = prefix(name)
        expected = {
            spec["constructor"]: [(p + "C2Ev", 15)],
            spec["destructor"]: ([(p + "D2Ev", 1), (p + "D1Ev", 1)]
                                  if name == "PlayerComponent" else [(p + "D2Ev", 1)]),
            spec["deleting"]: [(p + "D0Ev", 2)],
        }
        for address, aliases in expected.items():
            require(sorted(native.raw[address]) == sorted(aliases),
                    f"{address}: unexpected Itanium ABI aliases or extents")
            method = methods[address]
            require(method["owner"] == f"GameCore::AI::{name}", f"{address}: DWARF owner differs")
        ctor, dtor, deleting = (spec[key] for key in ("constructor", "destructor", "deleting"))
        constructor = native.body(ctor)
        require(len(constructor) == 4 and constructor[0].startswith("mov rax,QWORD PTR [rip+")
                and f"vtable for GameCore::AI::{name}" in constructor[0]
                and constructor[1:] == ("add rax,0x10", "mov QWORD PTR [rdi],rax", "ret"),
                f"{ctor}: unexpected native vptr construction")
        require(native.body(dtor) == ("ret",), f"{dtor}: native base destructor is not empty")
        require(native.body(deleting) == ("ud2",), f"{deleting}: native deleting destructor differs")
        native_entries.extend((p + "C2Ev", p + "D2Ev"))
        deleting_addresses.append(deleting)

    # IDiplomatic has no emitted D1 alias in the image; PlayerComponent does.
    diplomatic_d1 = prefix("IDiplomatic") + "D1Ev"
    require(not any(diplomatic_d1 == symbol for symbols in native.raw.values()
                    for symbol, _ in symbols), "IDiplomatic: unexpected native complete destructor")
    return native_entries, deleting_addresses


def check_native_callers(native):
    direct_path = native.folder.parent / "graph/direct.tsv"
    require(direct_path.is_file(), "missing XP2 direct caller graph")
    rows = list(read_tsv(direct_path))
    expected_sites = {
        "0x206c530": {"0x205d5b4"},
        "0x206fa90": {"0x205e352", "0x205e5f7"},
        "0x2824740": {"0x2116d81"},
        "0x2824750": {"0x2116f60", "0x211702f"},
    }
    for target, sites in expected_sites.items():
        actual = {row["site"] for row in rows if row["target"] == target}
        require(actual == sites, f"{target}: native caller sites changed")
    deleting = {spec["deleting"] for spec in INTERFACES.values()}
    require(not any(row["target"] in deleting for row in rows),
            "abstract D0 unexpectedly has a direct caller")

    for derived, method in (("GameCore::AI::Diplomatic", "Diplomatic"),
                            ("GameCore::AI::Governors", "Governors")):
        symbol = prefix(method) + "D0Ev"
        matches = [(address, size) for address, entries in native.raw.items()
                   for name, size in entries if name == symbol]
        require(len(matches) == 1, f"{derived}: missing deleting destructor")
        address, size = matches[0]
        require(size > 2 and native.body(address) != ("ud2",),
                f"{derived}: deleting destructor does not handle a complete derived object")


def source(definitions):
    return "\n".join((
        "#include <new>", "#include <type_traits>",
        '#include "GameCore/AI/IDiplomatic.hpp"',
        '#include "GameCore/AI/PlayerComponent.hpp"',
        '#include "GameCore/AI/Governors.hpp"',
        PROBE_TYPES,
        "namespace GameCore::AI {", definitions, "}", PROBES,
    ))


def check_emitted(native, native_entries, deleting_addresses):
    reference = compile_probe(source(r"""
IDiplomatic::IDiplomatic() {}
IDiplomatic::~IDiplomatic() {}
PlayerComponent::PlayerComponent() {}
PlayerComponent::~PlayerComponent() {}
"""), ROOT / "include", flags=("-fPIC", "-fno-inline"))
    actual = compile_probe(source(r"""
IDiplomatic::IDiplomatic() = default;
IDiplomatic::~IDiplomatic() = default;
PlayerComponent::PlayerComponent() = default;
PlayerComponent::~PlayerComponent() = default;
"""), ROOT / "include", flags=("-fPIC", "-fno-inline"))

    probe_names = (
        "make_diplomatic", "drop_diplomatic", "base_diplomatic",
        "make_component", "drop_component", "base_component",
    )
    concrete_names = (
        "_ZN15ProbeDiplomaticC1Ev", "_ZN15ProbeDiplomaticD1Ev",
        "_ZN14ProbeComponentC1Ev", "_ZN14ProbeComponentD1Ev",
    )
    checked = list(native_entries)
    checked.extend(concrete_names)
    checked.extend(probe_names)
    compare_callers(reference, actual, checked)

    for name in actual:
        if name in checked:
            require(name in reference, f"{name}: missing explicit-body probe")
    for owner in ("IDiplomatic", "PlayerComponent"):
        p = prefix(owner)
        ctor1, ctor2 = actual[p + "C1Ev"], actual[p + "C2Ev"]
        require(ctor1 == ctor2, f"{owner}: complete/base constructors differ")
        require(vptr_constructor(ctor2, p), f"{owner}: emitted constructor lacks sole vptr effect")
        dtor1, dtor2 = actual.get(p + "D1Ev"), actual[p + "D2Ev"]
        require(dtor1 == dtor2, f"{owner}: complete/base destructor behavior differs")
        require_return(dtor2, owner + " D2")

        concrete_ctor = actual["_ZN15ProbeDiplomaticC1Ev" if owner == "IDiplomatic"
                               else "_ZN14ProbeComponentC1Ev"]
        concrete_dtor = actual["_ZN15ProbeDiplomaticD1Ev" if owner == "IDiplomatic"
                               else "_ZN14ProbeComponentD1Ev"]
        require(any(p + "C2Ev" in instruction and "R_X86_64_PLT32" in instruction
                    for _, instruction in concrete_ctor), f"{owner}: base constructor call disappeared")
        require(any(p + "D2Ev" in instruction and "R_X86_64_PLT32" in instruction
                    for _, instruction in concrete_dtor), f"{owner}: base destructor call disappeared")

        deleting = actual[p + "D0Ev"]
        require(any("_ZdlPvm" in instruction for _, instruction in deleting),
                f"{owner}: expected toolchain deleting-destructor body changed")
        address = INTERFACES[owner]["deleting"]
        require(native.body(address) == ("ud2",), f"{address}: XP2 deleting destructor changed")

    for address in ("0x206c530", "0x2824740"):
        owner = "IDiplomatic" if address == "0x206c530" else "PlayerComponent"
        p = prefix(owner)
        require(vptr_constructor(actual[p + "C2Ev"], p), f"{address}: emitted vptr initializer differs")

    print(f"Verified {len(native_entries)} XP2 base lifetime entries and "
          f"{len(probe_names) + len(concrete_names)} emitted caller probes; "
          f"{len(deleting_addresses)} abstract deleting destructors remain pending (XP2 ud2, local delete).")


def vptr_constructor(body, p):
    if body and body[0] == (bytes.fromhex("f3 0f 1e fa"), "endbr64"):
        body = body[1:]
    return (len(body) == 4
            and body[0][0].startswith(bytes.fromhex("48 8b 05"))
            and "R_X86_64_REX_GOTPCRELX " + p.replace("_ZN", "_ZTVN", 1) + "E" in body[0][1]
            and body[1] == (bytes.fromhex("48 83 c0 10"), "add rax,0x10")
            and body[2][0] == bytes.fromhex("48 89 07")
            and body[2][1] == "mov QWORD PTR [rdi],rax"
            and body[3] == (bytes.fromhex("c3"), "ret"))


def verify():
    native = Native()
    check_dwarf(native)
    entries, deleting = check_native(native)
    check_native_callers(native)
    check_emitted(native, entries, deleting)


def proven_pending_abi_variants():
    """Return the only D0 aliases allowed to retain listings in this family."""
    native = Native()
    check_dwarf(native)
    check_native(native)
    check_native_callers(native)
    return {spec["deleting"]: (f"GameCore::AI::{name}", spec["destructor"])
            for name, spec in INTERFACES.items()}


if __name__ == "__main__":
    verify()
