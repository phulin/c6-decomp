"""Check Linux XP2 city request call sites, contract ownership and emitted cleanup."""
from pathlib import Path
from tempfile import TemporaryDirectory

from class_assembly import read_tsv
from effect_lifetimes import emitted
from inventory import ROOT, require
from special_members import Native
from tree_creation import ordered


def host():
    with TemporaryDirectory() as tmp:
        probe = Path(tmp) / "contracts.cpp"
        probe.write_text(f"""
#include "{ROOT}/src/GameCore/AI/Control/Handle.cpp"
#include "{ROOT}/src/GameCore/AI/Control/UnitRequestContract.cpp"
#include "{ROOT}/src/GameCore/AI/Control/Factory.cpp"
#include "{ROOT}/src/GameCore/AI/BehaviorTree/BuildFromCityNode.cpp"
#include "{ROOT}/src/GameCore/AI/CityBuild.cpp"
#include "{ROOT}/src/GameCore/AI/GrandStrategic.cpp"
using Request = GameCore::AI::Control::UnitRequestContract;
extern "C" void releaseRequest(Request* r) {{ delete r; }}
extern "C" void destroyRequest(Request* r) {{ r->Request::~Request(); }}
""")
        code = emitted([probe], [])
    return code


def verify_native(native):
    graph = native.folder.parent / "graph"
    slots = {(r["owner"].split("::")[-1], r["slot"]): r["target"]
             for r in read_tsv(graph / "slots.tsv")
             if r["owner"] in ("GameCore::AI::Control::Contract", "GameCore::AI::Control::UnitRequestContract")}
    for owner, addresses in (("Contract", ("0x2018960", "0x2018ac0")),
                             ("UnitRequestContract", ("0x2009b70", "0x2009cf0", "0x200a3b0",
                                                      "0x200aa00", "0x200ad20"))):
        for offset, address in zip(("0x0", "0x8", "0x18", "0x48", "0x78"), addresses):
            require(slots[owner, offset] == address, f"{owner} at {offset}")
    sites = {
        "0x26dd307": "0x26b7080", "0x26dd31c": "0x20182f0", "0x201ca67": "0x2009890",
        "0x26dd697": "0x200a0e0", "0x26dd6aa": "0x20183e0", "0x26dd6b4": "0x20182f0",
        "0x26dd6d8": "0x201f040", "0x26dd715": "0x26b7060", "0x26dd74e": "0x20182f0",
        "0x200a1af": "0x200dc10", "0x200a1c7": "0x1fe2650", "0x200a1f5": "0x2018ae0",
        "0x201f07d": "0x2021200", "0x201f0b9": "0x2021270", "0x201f0cd": "0x2021310",
        "0x26dd5c6": "0x200a2e0", "0x26dd63a": "0x200a210",
        "0x200aeb0": "0x284e410", "0x200b062": "0x2857170",
        "0x200a489": "0x1fda3c0", "0x200a4e7": "0x1fdee50",
        "0x200a6fc": "0x200d9d0", "0x200a814": "0x200db30",
        "0x2859a7b": "0x28602b0", "0x2859aa9": "0x2860360",
        "0x291e822": "0x29216d0", "0x291e842": "0x2921770",
        "0x200a429": "0x1fda530", "0x200a5cd": "0x200da80",
        "0x2858c75": "0x28b9740", "0x28b9f00": "0x2423d80",
        "0x2858cb6": "0x2423d80", "0x2858ce4": "0x269f080",
        "0x2009cf4": "0x2009b70", "0x2009cfd": "_ZdlPv", "0x2009c68": "0x2018960",
        "0x20189cd": "0x201f100", "0x2018ac4": "0x2018960", "0x2018acd": "_ZdlPv",
    }
    actual = {r["site"]: r["target"] or r["external"] for r in read_tsv(graph / "direct.tsv")
              if r["site"] in sites}
    require(actual == sites, "XP2 request caller graph")
    ordered(native.body("0x200a3b0"), "jne 200a4f4", "jne 200a4f4", "je 200a68e", "je 200a68e",
            "GetID()", "GetLogging()", "0xcbf885ac", "call QWORD PTR [rcx+0x48]", "mov bpl,0x1",
            "test rax,rax", "je 200a982", "GetOwner()", "::Subscribe(", "::Subscribe(", "::Subscribe(",
            "mov eax,ebp", "ret")
    ordered(native.body("0x2858a00"), "Manager::CreateUnit", "+0x1458]", "::Dispatch(",
            "+0xc0]", "GetID()", "::Dispatch(", "JustPopFront")
    ordered(native.body("0x2018310"), "RemoveHandle", "call QWORD PTR [rax+0x8]")
    ordered(native.body("0x2009b70"), "Unsubscribe", "Unsubscribe", "Unsubscribe",
            "Handle::~Handle", "Handle::~Handle", "Handle::~Handle", "Contract::~Contract")
    ordered(native.body("0x21205d0"), "+0x418]", "+0x400]", "+0x3e8]", "~FAutoArchive")


def verify_host(code):
    base = "_ZN8GameCore2AI7Control8Contract"
    request = "_ZN8GameCore2AI7Control19UnitRequestContract"
    ordered(code["releaseRequest"], "jmp QWORD PTR [rax+0x8]")
    ordered(code["destroyRequest"], request + "D1Ev")
    for name in (base, request):
        ordered(code[name + "D0Ev"], name + "D1Ev", "jmp _ZdlPv")
    ordered(code[request + "D1Ev"], *(["Handle11UnsubscribeEv"] * 3), *(["HandleD1Ev"] * 3), base + "D2Ev")
    ordered(code[base + "D1Ev"], "RemoveContract", "AutoArchiveD2Ev")
    ordered(code["_ZN8GameCore2AI7Control6Handle7ReleaseEv"], "RemoveHandle", "QWORD PTR [rax+0x8]")
    ordered(code["_ZN8GameCore2AI14GrandStrategicD1Ev"], *(["vectorIiSaIiEED2Ev"] * 5), "AutoArchiveD2Ev")
    factory, = (ops for n, ops in code.items() if n.startswith("_ZN8GameCore2AI7Control7Factory17CreateRawContract"))
    ordered(factory, "_Znwm", request + "C1Ev", "_ZdlPv", "_Unwind_Resume")
    execute, = (ops for n, ops in code.items() if n.startswith("_ZN8GameCore2AI12BehaviorTree17BuildFromCityNode7Execute"))
    ordered(execute, "GetContract", "HandleD1Ev", "CreateContract", "GetBuildUnit",
            request + "10Initialize", "HandleaSE", "HandleD1Ev", "SubmitContract", "ManageContract",
            "HandleD1Ev", "HandleD1Ev", "_Unwind_Resume")


if __name__ == "__main__":
    verify_native(Native())
    verify_host(host())
    print("Verified city request callers, virtual deletion and temporary handle cleanup")
