"""Check XP2 yield/amount effect layouts, initializer variants and symmetric editor calls."""
import json
import re

from amount_effects import KEY_LOAD, normalized
from effect_metadata import literal
from inventory import require
from special_members import Native


EDITORS = {
    "AdjustCityYieldFromPoweredBuilding": ("City", "ChangeYieldChangesBonusWithPowerModifier"),
    "AdjustCityYieldModifierFromFaith": ("City", "ChangeYieldModifierFromFaithCity"),
    "AdjustCityYieldPerDistrict": ("City", "ChangeYieldPerDistrict"),
    "AdjustCityYieldPerFlood": ("City", "ChangeYieldPerFlood"),
    "AdjustCityYieldPerTerrainClassCities": ("City", "ChangeYieldPerTerrainClassCities"),
    "AdjustDistrictBaseYieldChange": ("District", "ChangeBaseYieldChange"),
    "AdjustDistrictExtraRegionalYield": ("District", "ChangeExtraRegionalYield"),
    "AdjustDistrictTourismAdjacencyYieldModifier": ("District", "ChangeTourismAdjacencyYieldModifier"),
    "AdjustDistrictYieldChange": ("District", "ChangeYieldChange"),
    "AdjustDistrictYieldModifier": ("District", "ChangeAdjacencyYieldModifier"),
    "AdjustPlayerYieldChange": ("Player", "ChangeYieldRate"),
    "AdjustFollowerYieldModifier": ("City", "ChangeFollowerYieldModifier"),
    "GrantCityYieldUnitCreated": ("City", "ChangeYieldPerUnitComplete"),
}


def verify(native, image, layout):
    name = layout["short_name"]
    actor, editor = EDITORS[name]
    base, = layout["bases"]
    require(base["name"] == f"GameEffects::Effects::{actor}Effect" and base["offset"] == 0 and
            base["access"] == "public" and layout["size"] == 16, name)
    fields = {m["type"]: m["offset"] for m in layout["members"] if "offset" in m}
    y, amount = fields["GameCore::YieldTypes"], fields["int"]
    require(sorted(fields.values()) == [8, 12], name)
    addresses = {m["name"]: hex(m["rva"]) for m in layout["members"] if "rva" in m}
    grant = name == "GrantCityYieldUnitCreated"
    yield_first = grant or name == "AdjustCityYieldFromPoweredBuilding"
    keys = ["YieldType", "UnitProductionPercent" if grant else "Amount"]
    stores = [y, amount]
    if not yield_first:
        keys.reverse()
        stores.reverse()
    address = addresses["Initialize"]
    code = native.body(address)
    require([literal(image, op) for op in code if KEY_LOAD.fullmatch(op)] == keys, name)
    # Use one complete listing per evaluation order, including the cleanup paths.
    reference = "0x2369f90" if grant else "0x23cf5f0" if yield_first else "0x23495b0"
    expected = list(normalized(native, reference))
    for i, offset in zip((15 if yield_first else 19, 30), stores):
        expected[i] = f"mov DWORD PTR [rbx+{offset:#x}],eax"
    require(normalized(native, address) == tuple(expected), name)
    require("xor esi,esi" in code and ("xor r8d,r8d" if grant else "mov r8d,0xffffffff") in code and
            "GetDefinitionIndex<" in code[14 if yield_first else 29] and
            "GetNumericValue(" in code[27 if yield_first else 16] and
            "AsInt()" in code[29 if yield_first else 18] and code[33] == "mov al,0x1", name)

    load = f"mov eax,DWORD PTR [rdi+{y:#x}]"
    value = f"mov edx,DWORD PTR [rdi+{amount:#x}]"
    apply = native.body(addresses["Apply"])
    call = apply[5]
    require(re.fullmatch(r"call \w+ <GameCore::" + actor + "::Instance::" + editor +
                         r"\(GameCore::YieldTypes, int\)@plt>", call), name)
    tail = ("mov rdi,rsi", "mov esi,eax", call, "mov al,0x1", "pop rcx", "ret")
    require(apply == ("push rax",) + ((load, value) if y == 8 else (value, load)) + tail, name)
    require(native.body(addresses["Remove"]) ==
            ("push rax", load, "xor edx,edx", f"sub edx,DWORD PTR [rdi+{amount:#x}]") + tail, name)


def check():
    native = Native()
    image = native.image.read_bytes()
    found = set()
    with (native.folder / "types.jsonl").open() as rows:
        for line in rows:
            if "GameEffects::Effects::" not in line:
                continue
            layout = json.loads(line)
            name = layout["short_name"]
            if name in EDITORS and layout["name"] == "GameEffects::Effects::" + name:
                verify(native, image, layout)
                found.add(name)
    require(found == EDITORS.keys(), str(EDITORS.keys() - found))
    print(f"Verified {len(found)} XP2 yield effect layouts, initializers and editor pairs")


if __name__ == "__main__":
    check()
