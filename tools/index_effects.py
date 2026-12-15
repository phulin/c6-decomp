"""Verify the one-definition XP2 effects, including the editor slots and startup order."""
import json
import re

from amount_effects import normalized, verify_amounts
from amount_registration import registrations
from class_assembly import read_tsv
from effect_lifetimes import NS
from handler_assembly import SLOTS, check_plt
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native

KEYS = {
    "AddPlayerProjectAvailability": "ProjectType",
    "GrantAbility": "AbilityType",
    "AdjustCityAllowedImprovement": "ImprovementType",
    "AdjustDistrictAddNavalUnit": "DistrictType",
    "AdjustPlayerRandomEventsAvoided": "RandomEventType",
    "AdjustSettledForeignContinentUnitClass": "UnitPromotionClassType",
    "AdjustUnitBypassWallsPromotionClass": "PromotionClass",
    "AdjustUnitEnableWallAttackPromotionClass": "PromotionClass",
}


def initializer(getter, lookup):
    cleanup = "call 1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>"
    args = "lea rdi,[rsp+0x10]"
    return ("push rbx", "sub rsp,0x30", "mov rbx,rdi", args,
            "call 1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>",
            "lea rsi,[rip]", "mov rdi,rsp",
            "call 1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>",
            getter, "mov rsi,QWORD PTR [rsp]", "mov rdx,QWORD PTR [rsp+0x8]", args,
            "mov r8d,0xffffffff", "mov rcx,rax", lookup, "mov DWORD PTR [rbx+0x8],eax",
            args, cleanup, "mov al,0x1", "add rsp,0x30", "pop rbx", "ret",
            "mov rbx,rax", args, cleanup, "mov rdi,rbx", "call 1f76d40 <_Unwind_Resume@plt>")


def check():
    native = Native()
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "wrong XP2 indexes")
    owners = {NS + name for name in KEYS}
    with types.open() as stream:
        layouts = [t for line in stream if NS in line and (t := json.loads(line))["name"] in owners]
    table = {(r["owner"], r["slot"]): r["target"] for r in read_tsv(slots) if r["owner"] in owners}
    records = {r["implementation"]: r for r in read_tsv(ROOT / "docs/functions/index_effects.tsv")}
    symbols = {s: a for a, names in native.symbols.items() for s in names}
    imports = {}
    indices = {}
    for layout in layouts:
        owner, name = layout["name"], layout["short_name"]
        methods = {m["name"]: m for m in layout["members"] if "rva" in m}
        field, = [m for m in layout["members"] if "offset" in m]
        kind, member = field["type"], field["name"]
        row = kind.removeprefix("GameCore::").removesuffix("Types")
        subject = layout["bases"][0]["name"].removeprefix(NS).removesuffix("Effect")
        record = records[owner + "::" + name]
        header = ROOT / "include" / record["header"]
        source = (ROOT / "src" / record["header"]).with_suffix(".cpp").read_text()
        require(record["rva"] == hex(methods[name]["rva"]) and
                re.search(r"struct " + name + r" : " + subject + r"Effect \{[^}]*" + kind + " " + member + ";",
                          header.read_text()), name)
        getter = f"GameCore::Definitions::Get{row}Definitions()"
        collection = f"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::{row}>"
        lookup = (f"unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<{collection} >"
                  f"(eastl::basic_string_view<char>, {collection} const&, unsigned int) const")
        init = normalized(native, table[owner, "0x0"])
        require(table[owner, "0x0"] == hex(methods["Initialize"]["rva"]) and
                init[8].endswith(f"<{getter}@plt>") and init[14].endswith(f"<{lookup}@plt>"), owner)
        key = KEYS[name]
        indices[name] = kind, key, initializer(init[8], init[14])
        require(f'bool {name}::Initialize(const EffectParameters& parameters) {{\n'
                f'    ArgumentProcessor args(parameters);\n    {member} = {kind}(\n'
                f'        args.GetDefinitionIndex("{key}", {getter}, UINT32_MAX));\n    return true;\n}}' in source, name)
        for op, slot in (("Apply", "0x68"), ("Remove", "0x70")):
            require(table[owner, slot] == hex(methods[op]["rva"]) and
                    methods[op]["decl"] == f"virtual bool {op}(GameEffects::{subject}Reference object);", name)
            body = native.body(table[owner, slot])
            call = re.fullmatch(rf"call (\w+) <GameCore::{subject}::Instance::(\w+)\({kind}\)@plt>", body[4])
            require(call and body == ("push rax", "mov eax,DWORD PTR [rdi+0x8]", "mov rdi,rsi", "mov esi,eax",
                                      body[4], "mov al,0x1", "pop rcx", "ret"), name)
            target = body[4].split("<")[1].removesuffix("@plt>")
            entry, = native.raw[symbols[target]]
            imports[int(call[1], 16)] = entry[0]
            arg = subject.lower()
            require(f"bool {name}::{op}({subject}Reference {arg}) {{\n"
                    f"    {arg}->{call[2]}({member});\n    return true;\n}}" in source, name)
        if "SupportsRemove" in methods:
            require(table[owner, "0x38"] == hex(methods["SupportsRemove"]["rva"]) and
                    native.body(table[owner, "0x38"]) == ("mov al,0x1", "ret"), name)
    require(indices.keys() == KEYS.keys() and len(records) == len(KEYS), "index effect inventory")
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    order = list(registrations(native))
    source = (ROOT / "src/Simulation/Modifiers/AmountEffects.cpp").read_text()
    active = re.findall(r"RegisterEffect<GameEffects::Effects::(\w+)>", source)
    for name in KEYS:
        require(active.count(name) == 1 and order.count(name) == 1 and
                all((active.index(m) < active.index(name)) == (order.index(m) < order.index(name))
                    for m in active if m in order), name)
    verify_amounts(native, layouts, {r["header"] for r in records.values()}, indices=indices)
    print("Verified typed argument lookups, 16 editor slots, failure cleanup and XP2 registration order")


if __name__ == "__main__":
    check()
