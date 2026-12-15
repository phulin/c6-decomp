"""Check the scalar effect startup list against XP2 global initializers and stock rules."""
from contextlib import closing
import re
import sqlite3
import zlib

from class_assembly import read_tsv
from effect_metadata import literal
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


def check():
    native = Native()
    order = list(registrations(native))
    require(len(order) == len(set(order)) == 771, "effect startup coverage")
    docs = ROOT / "docs/functions"
    products = {m[1] for table in ("amount_effects", "eras") for r in read_tsv(docs / (table + ".tsv"))
                if (m := re.fullmatch(r"GameEffects::Effects::(\w+)::\1", r["implementation"]))}
    source = (ROOT / "src/Simulation/Modifiers/AmountEffects.cpp").read_text()
    registered = re.findall(r"RegisterEffect<GameEffects::Effects::(\w+)>\(registry, game\);", source)
    require(set(registered) == products and registered == [p for p in order if p in products],
            "missing, duplicate or unordered scalar effect registration")
    getters = {label: address for address, labels in native.symbols.items()
               for label in labels if label.endswith("::GetTypeName()")}
    image = native.image.read_bytes()
    names = {literal(image, native.body(getters[f"GameEffects::Effects::{p}::GetTypeName()"])[0])
             for p in products}
    catalog = native.image.parents[1] / "c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite"
    require(digest(catalog) == "c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e", "stock rules")
    with closing(sqlite3.connect(catalog.as_uri() + "?mode=ro", uri=True)) as db:
        types = dict(db.execute("SELECT Type, Hash FROM Types"))
        dynamic = {r[0] for r in db.execute("SELECT EffectType FROM DynamicModifiers")}
        used = {r[0] for r in db.execute("SELECT EffectType FROM DynamicModifiers JOIN Modifiers USING(ModifierType)")}
        require(len(names) == len(products) and all(
            types[n] & 0xffffffff == zlib.crc32(n.encode()) ^ 0xffffffff for n in names), "stock type hashes")
        rows = db.execute("""SELECT ModifierType, CollectionType, EffectType, RunOnce, Permanent, NewOnly,
            Repeatable, OwnerRequirementSetId, SubjectRequirementSetId, OwnerStackLimit, SubjectStackLimit,
            Name, Type, Value, Extra, SecondExtra FROM DynamicModifiers JOIN Modifiers USING(ModifierType)
            JOIN ModifierArguments USING(ModifierId) WHERE ModifierId='FEED_THE_WORLD_SHRINE_HOUSING_MODIFIER'""")
        require(list(rows) == [("MODIFIER_SINGLE_CITY_ADJUST_BUILDING_HOUSING", "COLLECTION_OWNER",
                               "EFFECT_ADJUST_BUILDING_HOUSING", 0, 0, 0, 0, None, None, None, None,
                               "Amount", "ARGTYPE_IDENTITY", "2", None, None)], "stock shrine housing")
    print(f"Verified {len(order)} XP2 startup calls and {len(names)} scalar registrations and hashes")
    print("Without dynamic rows:", sorted(names - dynamic))
    print("Dynamic rows without modifier definitions:", sorted((names & dynamic) - used))


if __name__ == "__main__":
    check()
