"""Check the effect startup list against XP2 global initializers and stock rules."""
from contextlib import closing
import re
import sqlite3
import zlib

from class_assembly import read_tsv
from effect_lifetimes import emitted
from effect_metadata import literal
from handler_assembly import symbol
from inventory import ROOT, digest, require
from special_members import Native


def registrations(native):
    # The module initializer calls one __cxx_global_var_init thunk per product.
    startup = "0x1fbe510"
    require(native.symbols[startup] == ["_GLOBAL__sub_I__GameEffects_XP2_All.cpp"], startup)
    by_name = {name: address for address, names in native.symbols.items() for name in names
               if "GameEffects::" in name}
    for op in native.body(startup):
        call = re.fullmatch(r"call (\w+) <__cxx_global_var_init[.\d]*>", op)
        if not call:
            continue
        thunk = native.body("0x" + call[1])
        if len(thunk) != 2 or "AutoRegister<GameEffects::IModifierEffectFactory," not in thunk[1]:
            continue
        name, = re.findall(r"EffectFactory<GameEffects::Effects::(\w+)>", thunk[1])
        factory = f"GameEffects::Factories::EffectFactory<GameEffects::Effects::{name}>"
        ctor = f"GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, {factory} >::AutoRegister()"
        register = f"void GameEffects::Registry<GameEffects::IModifierEffectFactory>::Register<{factory} >()"
        require(thunk[0].startswith("lea rdi,[rip") and thunk[1].endswith(f"<{ctor}@plt>"), name)
        jump, = native.body(by_name[ctor])
        require(jump.startswith("jmp ") and jump.endswith(f"<{register}@plt>"), name)
        require(any(op.endswith(f"<{factory}::EffectFactory()@plt>") for op in native.body(by_name[register])), name)
        yield name


def subject_interfaces(native):
    code = emitted([ROOT / "src/GameEffects/EventInterfaces.cpp", ROOT / "src/GameEffects/IModifierObject.cpp"], [])
    for name, ctor, optional, required in (
            ("ICityInterface", "0x242fc20", "0x241ee30", "0x241f180"),
            ("IDistrictInterface", "0x242fcb0", "0x241ee70", "0x2423a20"),
            ("IGovernorInterface", "0x242fd80", None, "0x2429510"),
            ("IPlayerInterface", "0x242fc30", "0x241eeb0", "0x241f3a0"),
            ("IUnitInterface", "0x24300f0", "0x241eef0", "0x241f420")):
        owner = "GameEffects::" + name
        entry = symbol(owner, "C2")
        target = "_ZTV" + entry[2:-4] + "E"
        load, *tail = native.body(ctor)
        require((entry, 15) in native.raw[ctor] and f"<vtable for {owner}+" in load and
                code[entry] == ("mov " + target, *tail), name)
        for addr, flag in ((optional, "xor edx,edx"), (required, "mov edx,0x1")):
            if addr is None:
                continue
            (query, _), = native.raw[addr]
            xp2 = native.body(addr)
            host = code[query]
            require(xp2[5] == "mov r14,QWORD PTR [rax+0x18]" and
                    xp2[6].endswith(f"<{owner}::GetInterfaceTypeId()@plt>") and
                    xp2[10:13] == (flag, "mov rdi,rbx", "call r14") and
                    host[3] == f"call _ZN11GameEffects{len(name)}{name}18GetInterfaceTypeIdEv" and
                    host[9:11] == (flag, "call QWORD PTR [rax+0x18]"), addr)
    print("Verified city, district, governor, player and unit interface constructors, GUID calls, report flags and query slots")


def check():
    native = Native()
    subject_interfaces(native)
    check_registrations(native)


def check_registrations(native):
    order = list(registrations(native))
    require(len(order) == len(set(order)) == 771, "effect startup coverage")
    docs = ROOT / "docs/functions"
    tables = ("trade_religion_dispatch", "city_unit_dispatch", "growth_products", "diplomacy_products", "religion_effects", "religious_actions", "apostle_operations",
              "tourism_dispatch", "production_effects", "amount_effects", "eras", "index_effects", "movement_effects",
              "unit_modifiers", "unit_dispatch", "movement_grant_dispatch", "research_dispatch", "world_dispatch", "spy_governor_dispatch", "village_effects", "city_components", "resource_effects", "resource_dispatch", "city_combat_state",
              "plot_effects", "envoy_orders", "player_bonuses", "trade_grants", "trade_dispatch", "congress", "project_counters")
    products = {m[1] for table in tables for r in read_tsv(docs / (table + ".tsv"))
                if (m := re.fullmatch(r"GameEffects::Effects::(\w+)::\1", r["implementation"]))}
    products.discard("GameEffect")
    products.update({"ActivateVolcanoes", "AdjustGameRealismSetting", "AdjustGameProperty", "AssignGameProperty"})
    products.discard("TradeRouteEffect")
    products.discard("TooltippedTrackedValue")  # Private helper base of AdjustPlayerDiplomaticVP.
    products.update({
        "AdjustPlayerWarmongerMultiplier",
        "TradeRouteCancel",
        "AdjustDistrictAmenity", "AdjustDistrictHousing", "AdjustCityIdentityPerCitizen",
        "AdjustCityIdentityPerTurn", "AdjustCityFreePower", "AdjustCityRequiredPower",
        "AdjustPlayerTradeRouteReligiousPressure",
        "AdjustCityStateTradeRouteDistrictYield",
        "AdjustCityStateTradeRouteFlatYield",
        "AdjustPlayerInternationalTradeRouteYieldModifier",
        "AdjustPlayerTradeRouteDestinationYieldForAllyRoute",
        "AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute",
        "AdjustPlayerTradeRouteOriginYieldForAllyRoute",
        "AdjustPlayerTradeRouteOriginYieldForSuzerainRoute",
        "AdjustPlayerTradeRouteYieldPerPostInForeignCity",
        "AdjustPlayerTradeRouteYieldPerPostInOwnCity",
        "AdjustTradeRouteYield",
        "AdjustTradeRouteYieldForDomestic",
        "AdjustTradeRouteYieldForInternational",
        "AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic",
        "AdjustPlayerTradeRouteYieldModifier",
        "AdjustTradeRouteYieldPerSpecialtyDistrictForInternational",
        "AdjustPlayerStrengthModifier", "AdjustAlliancePlayerStrengthModifier", "AdjustAttackerStrengthModifier",
        "AdjustDefenderStrengthModifier", "AdjustUnitCombatUnitCapture", "AdjustUnitPostCombatYield",
        "AdjustUnitDamage", "RestoreUnitMovement", "AdjustUnitIgnoreResourceMaintenance",
        "AttachModifierEffect", "AttachModifierIfPromotionClassMatches", "AdjustUnitCombatCapture", "AdjustUnitEraStrengthModifier",
        "AdjustUnitCombatStrengthForEra", "AdjustUnitHealingModifiers", "AdjustHealCharges", "AdjustUnitDisasterCharges",
        "AdjustDistrictProperty", "AssignDistrictProperty",
        "AdjustCityYieldChange", "AdjustCityYieldModifier",
        "AdjustBuildingProduction", "AdjustUnitProduction", "AdjustGovernmentSlots",
        "AdjustBuildingYieldChange", "AdjustBuildingYieldModifier", "AdjustBuildingYieldModifiersForDistrict",
        "AdjustCityAllYieldsChange", "AdjustCityYieldPerPopulation", "AdjustDistrictYieldBasedOnAdjacencyBonus",
        "AdjustWonderYieldChange",
        "AdjustCityYieldFromPoweredBuilding", "AdjustCityYieldModifierFromFaith", "AdjustCityYieldPerDistrict",
        "AdjustCityYieldPerTerrainClassCities", "AdjustFollowerYieldModifier",
        "AdjustDistrictBaseYieldChange", "AdjustDistrictExtraRegionalYield",
        "AdjustDistrictTourismAdjacencyYieldModifier", "AdjustDistrictYieldChange",
        "AdjustDistrictYieldModifier", "AdjustPlayerYieldChange", "AdjustPlotYield",
        "GrantCityYieldUnitCreated",
        "AdjustUnitProperty", "AssignUnitProperty", "GrantFreeUnitByDomain", "GrantPlayerYieldUnitCost", "UnitTeleport",
        "AdjustGreatPersonGuarantee", "AdjustGreatPersonPatronageDiscountPercent", "AdjustGreatPersonPointPercent",
        "AdjustGreatPersonPoints", "AdjustGreatPersonPointsRefundPercent", "AdjustCityGreatPersonPointsModifier",
        "AdjustDistrictGreatPersonPoints", "AdjustNoGreatPersonPoints",
    })
    # Agenda initialization and application are still pending.
    diplomacy = [n for n in order if n.startswith("Diplomacy") and not n.startswith("DiplomacyAgenda")]
    products.update(diplomacy)
    source = (ROOT / "src/Simulation/Modifiers/AmountEffects.cpp").read_text()
    registration = re.compile(r"RegisterEffect<GameEffects::Effects::(\w+)>\(registry, game\);")
    registered = registration.findall(source)
    guards = re.findall(r"if\s*\(game\.diplomacy\(\)\)\s*\{([^{}]*)\}", source)
    guarded = [name for body in guards for name in registration.findall(body)]
    require(guarded == diplomacy, "only diplomacy effects should require a diplomacy context")
    require(set(registered) == products and registered == [p for p in order if p in products],
            "missing, duplicate or unordered effect registration")
    getters = {label: address for address, labels in native.symbols.items()
               for label in labels if label.endswith("::GetTypeName()")}
    image = native.image.read_bytes()
    names = {literal(image, native.body(getters[f"GameEffects::Effects::{p}::GetTypeName()"])[0])
             for p in products}
    catalog = native.image.parents[1] / "c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite"
    require(digest(catalog) == "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e", "stock rules")
    with closing(sqlite3.connect(catalog.as_uri() + "?mode=ro", uri=True)) as db:
        projects = db.execute("""SELECT ProjectType, ModifierId, Name, Value
            FROM ProjectCompletionModifiers JOIN Modifiers USING(ModifierId)
            JOIN DynamicModifiers USING(ModifierType) JOIN ModifierArguments USING(ModifierId)
            WHERE EffectType='EFFECT_ADJUST_PLAYER_WMD_COUNT' AND CollectionType='COLLECTION_OWNER'
            AND RunOnce=1 AND Permanent=1 ORDER BY ProjectType, Name""")
        require(list(projects) == [
            ("PROJECT_BUILD_" + suffix, "PROJECT_COMPLETION_MODIFIER_CREATE_" + suffix, key, value)
            for suffix in ("NUCLEAR_DEVICE", "THERMONUCLEAR_DEVICE")
            for key, value in (("Amount", "1"), ("Type", "WMD_" + suffix))], "project counters")
        decisions = db.execute("""SELECT WhichEffect, parent.ModifierId, child.ModifierId, arg.Name, arg.Value
            FROM ResolutionEffects JOIN ModifierArguments parent USING(ModifierId)
            JOIN Modifiers child ON child.ModifierId=parent.Value
            JOIN DynamicModifiers d ON d.ModifierType=child.ModifierType
            LEFT JOIN ModifierArguments arg ON arg.ModifierId=child.ModifierId
            WHERE ResolutionType='WC_RES_ARMS_CONTROL' AND parent.Name='ModifierId'
            AND d.CollectionType='COLLECTION_OWNER' AND d.EffectType='EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE'
            ORDER BY WhichEffect, arg.Name""")
        require(list(decisions) == [
            (1, "WC_RES_MEET_WMD_TARGET", "PLAYERS_EQUALIZE_WMD_COUNTS", None, None),
            (2, "WC_RES_WMD_BAN", "PLAYER_TARGET_WMD_BAN", "Amount", "0"),
            (2, "WC_RES_WMD_BAN", "PLAYER_TARGET_WMD_BAN", "TargetOnly", "1")], "Congress counter options")
        types = dict(db.execute("SELECT Type, Hash FROM Types"))
        dynamic = {r[0] for r in db.execute("SELECT EffectType FROM DynamicModifiers")}
        used = {r[0] for r in db.execute("SELECT EffectType FROM DynamicModifiers JOIN Modifiers USING(ModifierType)")}
        require(len(names) == len(products) and all(
            types[n] & 0xffffffff == zlib.crc32(n.encode()) ^ 0xffffffff for n in names), "stock type hashes")
        rows = db.execute("""SELECT ModifierType, CollectionType, EffectType, RunOnce, Permanent, NewOnly,
            Repeatable, OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit,
            Name, Type, Value, Extra, SecondExtra FROM DynamicModifiers JOIN Modifiers USING(ModifierType)
            JOIN ModifierArguments USING(ModifierId)
            WHERE ModifierId IN ('FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER', 'CONTRACTOR_ENABLE_DISTRICT_PURCHASE',
                                 'TRAIT_MAORI_PREVENT_HARVEST', 'SKIP_FREE_CITY')
            ORDER BY ModifierId DESC""")
        require(list(rows) == [("MODIFIER_PLAYER_ADJUST_PREVENT_HARVEST_RESOURCE", "COLLECTION_OWNER",
                               "EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE", 0, 0, 0, 0, None, None, None, None,
                               "Enable", "ARGTYPE_IDENTITY", "1", None, None),
                               ("MODIFIER_PLAYER_ADJUST_SKIP_FREE_CITY_STEP", "COLLECTION_OWNER",
                                "EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP", 0, 0, 0, 0, None, None, None, None,
                                "Skip", "ARGTYPE_IDENTITY", "1", None, None),
                               ("MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING", "COLLECTION_OWNER",
                               "EFFECT_ADJUST_BUILDING_HOUSING", 0, 0, 0, 0, None, None, None, None,
                               "Amount", "ARGTYPE_IDENTITY", "2", None, None),
                               ("MODIFIER_CITY_ADJUST_CAN_PURCHASE_DISTRICTS", "COLLECTION_OWNER",
                                "EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS", 0, 0, 0, 0, None, None, None, None,
                                "CanPurchase", "ARGTYPE_IDENTITY", "1", None, None)], "stock owner effects")
    print(f"Verified {len(order)} XP2 startup calls and {len(names)} supported registrations and hashes")
    print("Without dynamic rows:", sorted(names - dynamic))
    print("Dynamic rows without modifier definitions:", sorted((names & dynamic) - used))


if __name__ == "__main__":
    check()
