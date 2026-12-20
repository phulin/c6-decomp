"""Check XP2 scalar integer and Boolean effects and their default- and value-initializing callers."""
import argparse
import json
import re
import struct

from class_assembly import read_tsv
from effect_lifetimes import NS, SAVE, emitted
from handler_assembly import check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native, objdump


KEYS = {
    "AdjustPlayerAlliedWarWarmongerDiscount": "Discount",
    "AdjustPlayerGovernorPoints": "Delta",
    "AdjustPlayerJointWarExperience": "Range",
    "AdjustPlayerJointWarPlunder": "Multiplier",
    "AdjustPlayerOverallTourismReduction": "Modifier",
    "AdjustPlayerProgressDiffTradeBonus": "TechCivicsPerYield",
    "AdjustPlayerReligiousTourismReduction": "Modifier",
    "AdjustReligionBuildingDiscount": "Discount",
}
BOOLEAN_COUNTERS = {
    "AdjustAddAmenityPerAdjacentLuxury": ("AddAmenity", False),
    "AdjustCityAlwaysLoyal": ("AlwaysLoyal", False),
    "AdjustForbidLandRoute": ("Domestic", False),
    "AdjustNeutralizeIndefinitely": ("Neutralize", False),
    "AdjustNoFreshWaterHousing": ("NoHousing", False),
    "AdjustPlayerPreventHarvestResource": ("Enable", False),
    "AdjustPlayerSkipFreeCityStepModifier": ("Skip", False),
    "AdjustUnitEnableWallAttackWholeGame": ("Enable", False),
    "AdjustUnitIgnoreStrategicResourceLevied": ("Ignore", False),
}
BOOLEAN_KEYS = {
    **BOOLEAN_COUNTERS,
    "AdjustCitiesFreshWaterBonus": ("HasBonus", False),
    "AdjustCityCanPurchaseDistricts": ("CanPurchase", False),
    "AdjustCityReligionIgnoreCombat": ("Enable", False),
    "AdjustCityReligionIgnorePressure": ("Enable", False),
    "AdjustCitySiegeProtection": ("Protected", False),
    "AdjustDisableInfluence": ("Disable", False),
    "AdjustDisableSettling": ("Disabled", False),
    "AdjustGainsFounderBeliefMajorityReligion": ("Enable", False),
    "AdjustPlayerAllAlliancesProvideSharedVis": ("ShareVis", False),
    "AdjustPlayerAlwaysFullReligiousTourism": ("Enable", False),
    "AdjustPlayerEnforceBorders": ("Enable", True),
    "AdjustPlayerFullAccessOneStrategic": ("Access", False),
    "AdoptAllyFoundedReligions": ("Adopt", False),
    "DisableGrievanceDecay": ("Disable", True),
    "TreatCapitalAsHolyCity": ("Value", False),
    "TreatHolySiteAsHolyCity": ("Value", False),
}
CITY_COUNTERS = {
    "AdjustCitySpyBonus": "1edd2e0 <GameCore::City::Instance::ChangeEspionageDefenseBonus(int)@plt>",
    "AdjustCityProductionBuilding": "1f64050 <GameCore::City::Instance::ChangeBuildingProductionBonus(int)@plt>",
    "AdjustCityProductionDistrict": "1f60480 <GameCore::City::Instance::ChangeDistrictProductionBonus(int)@plt>",
    "AdjustCityProductionUnit": "1fab7b0 <GameCore::City::Instance::ChangeUnitProductionBonus(int)@plt>",
}
KEY_LOAD = re.compile(r"lea rsi,\[rip\+0x[0-9a-f]+\] # ([0-9a-f]+) <.*>")


def normalized(native, address):
    # Check the resolved key bytes separately. Preserve the relative unwind destination.
    return tuple(KEY_LOAD.sub("lea rsi,[rip]", op)
                 if not re.fullmatch(r"jmp [0-9a-f]+", op)
                 else f"jmp +{int(op[4:], 16) - int(address, 16):#x}"
                 for op in native.body(address))


def verify_amounts(native, layouts, headers, *, indices=None):
    layouts = list(layouts)
    factories = {}
    for address, labels in native.symbols.items():
        for label in labels:
            match = re.match(r"std::__1::shared_ptr<GameEffects::Effects::(\w+)> .*::allocate_shared<", label)
            if match:
                factories[match[1]] = address
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    source = []
    imports = {}
    expected = {}
    literals = {}
    template = normalized(native, "0x2344ec0")
    tail = ("add rax,0x10", "mov QWORD PTR [rbx],rax", "pop rbx", "ret")
    for layout in layouts:
        name = layout["short_name"]
        owner = NS + name
        base, = layout["bases"]
        parent = base["name"]
        kind = "bool" if name in BOOLEAN_KEYS else "int"
        if indices:
            kind, _, expected_init = indices[name]
        else:
            expected_init = template
        require(layout["name"] == owner and parent in (NS + "CityEffect", NS + "DistrictEffect", NS + "GovernorEffect", NS + "PlayerEffect", NS + "UnitEffect") and
                base["offset"] == 0 and base["access"] == "public" and layout["size"] == 16 and
                [(m["type"], m["offset"]) for m in layout["members"] if "offset" in m] == [(kind, 8)], owner)
        methods = {m["name"]: m for m in layout["members"] if "rva" in m}
        ctor = methods[name]
        init = methods["Initialize"]
        if kind == "bool":
            expected_init = normalized(native, "0x234e5d0" if BOOLEAN_KEYS[name][1] else "0x2345830")
        require(ctor["artificial"] and ctor["decl"] == name + "();" and init["virtual"] and
                normalized(native, hex(init["rva"])) == expected_init, owner)
        literal = KEY_LOAD.fullmatch(native.body(hex(init["rva"]))[5])
        require(literal, owner)
        literals[name] = int(literal[1], 16)
        body = native.body(hex(ctor["rva"]))
        callee = parent.split("::")[-1]
        call = re.fullmatch(r"call (\w+) <" + parent + "::" + callee + r"\(\)@plt>", body[2])
        load = re.fullmatch(r"mov rax,QWORD PTR \[rip\+0x\w+\] # (\w+) <vtable for " + owner + r"\+0x\w+>", body[3])
        entry = symbol(owner, "C2")
        table = "_ZTV" + entry[2:-4] + "E"
        require(call and load and got[int(load[1], 16)] == table and body == SAVE + body[2:4] + tail and
                ctor["linkage"] == entry, owner)
        imports[int(call[1], 16)] = symbol(parent, "C2")
        # libc++ places the product immediately after its 24-byte control block.
        factory = native.body(factories[name])
        index, = [i for i, op in enumerate(factory) if f"<{owner}::{name}()@plt>" in op]
        require(factory[index - 3:index] == ("xorps xmm0,xmm0", "movups XMMWORD PTR [r13+0x18],xmm0",
                                            "mov rdi,rbx") and factory[25:27] == ("mov rbx,r13", "add rbx,0x18"),
                f"{owner}: expected zeroed factory product")
        imports[int(factory[index].split()[1], 16)] = entry
        source.append(f"""static_assert(sizeof({owner}) == 16 && std::is_convertible_v<{owner}*, {parent}*>);
extern "C" void construct_{name}(void* p) {{ new (p) {owner}; }}
extern "C" void value_{name}(void* p) {{ new (p) {owner}(); }}""")
        expected[entry] = SAVE + ("call " + symbol(parent, "C2"), "mov " + table) + tail
        expected["construct_" + name] = ("jmp " + entry,)
        expected["value_" + name] = ("xorps xmm0,xmm0", "movups XMMWORD PTR [rdi],xmm0", "jmp " + entry)
    with native.image.open("rb") as image:
        for name, address in literals.items():
            image.seek(address)
            key = BOOLEAN_KEYS[name][0] if name in BOOLEAN_KEYS else KEYS.get(name, "Amount")
            if indices:
                key = indices[name][1]
            key = key.encode("ascii") + b"\0"
            require(image.read(len(key)) == key, f"{name}: wrong argument key")
        check_plt(native, image, imports)
    code = emitted(headers, [], source)
    for name, body in expected.items():
        require(code[name] == body, f"{name}: unexpected emitted body {code[name]}")
    print(f"Verified {len(layouts)} scalar initializers, constructors, factory sites and Clang caller pairs")


def district_change(native, methods):
    calls = []
    for op in ("Apply", "Remove"):
        body = native.body(methods[op])
        neg = ("neg eax",) if op == "Remove" else ()
        require(body == ("push rax", "mov eax,DWORD PTR [rdi+0x8]", *neg, "mov rdi,rsi", "mov esi,eax",
                         body[-4], "mov al,0x1", "pop rcx", "ret"), methods[op])
        calls.append(body[-4])
    match = re.fullmatch(r"call \w+ <GameCore::District::Instance::(Change\w+)\(int\)@plt>", calls[0])
    require(match and calls[0] == calls[1], calls)
    return match[1]


def edit_change(native, methods):
    """Return the exact editor and counter names only for the standard XP2 pair."""
    pair = None
    for method, template in (("Apply", "0x2344f40"), ("Remove", "0x2344f60")):
        body = native.body(methods[method])
        if len(body) != len(native.body(template)):
            return None
        expected = list(native.body(template))
        editor = re.fullmatch(r"call \w+ <GameCore::(City|Player|Unit)::Instance::(Edit\w+)\(\)@plt>", body[3])
        change = re.fullmatch(r"call \w+ <GameCore::(City|Player|Unit)::(\w+)::(Change\w+)\(int\)@plt>", body[-4])
        if not editor or not change or editor[1] != change[1]:
            return None
        expected[3], expected[-4] = body[3], body[-4]
        calls = body[3], body[-4]
        if body != tuple(expected) or (pair and pair != calls):
            return None
        pair = calls
    return editor[2], change[3]


def candidates(native):
    types = native.folder / "types.jsonl"
    require(digest(types) == TYPES, "wrong DWARF types")
    template = normalized(native, "0x2344ec0")
    with types.open() as stream:
        for line in stream:
            if NS not in line:
                continue
            t = json.loads(line)
            name = t["short_name"]
            kind = "bool" if name in BOOLEAN_KEYS else "int"
            if (t["name"] != NS + t["short_name"] or len(t["bases"]) != 1 or
                    t["bases"][0]["name"] not in (NS + "CityEffect", NS + "DistrictEffect", NS + "GovernorEffect", NS + "PlayerEffect", NS + "UnitEffect") or
                    [(m["offset"], m["type"]) for m in t["members"] if "offset" in m] != [(8, kind)]):
                continue
            methods = {m["name"]: hex(m["rva"]) for m in t["members"] if m.get("rva")}
            if ({"Initialize", "Apply", "Remove", t["short_name"]} <= methods.keys() and
                    (kind == "bool" or normalized(native, methods["Initialize"]) == template)):
                yield t, methods


def boolean_pair(native, layout, methods, source, field):
    name = layout["short_name"]
    key, default = BOOLEAN_KEYS[name]
    subject = layout["bases"][0]["name"].removeprefix(NS).removesuffix("Effect")
    init = re.search(r"bool " + name + r"::Initialize\(.*?\{([^}]+)\}", source, re.S)
    require(init and f'{field} = args.GetBooleanValue("{key}", {str(default).lower()});' in init[1], name)
    if name in BOOLEAN_COUNTERS:
        boolean_counter(native, methods, name, subject, source, field)
        return
    calls = None
    for method, invert in (("Apply", ""), ("Remove", "!")):
        body = native.body(methods[method])
        editor = re.fullmatch(rf"call \w+ <GameCore::{subject}::Instance::Edit(\w+)\(\)@plt>", body[3])
        require(editor, name)
        setter = re.fullmatch(rf"call \w+ <GameCore::{subject}::{editor[1]}::(Set\w+)\(bool\)@plt>", body[-4])
        load = (("xor esi,esi", "cmp BYTE PTR [rbx+0x8],0x0", "sete sil") if invert else
                ("movzx esi,BYTE PTR [rbx+0x8]",))
        require(setter and body == (*SAVE, "mov rdi,rsi", body[3], *load, "mov rdi,rax", body[-4],
                                    "mov al,0x1", "pop rbx", "ret"), name)
        require(not calls or calls == (body[3], body[-4]), name)
        calls = body[3], body[-4]
        access = "." if subject == "City" else "->"
        statement = f"{subject.lower()}->Edit{editor[1]}(){access}{setter[1]}({invert}{field});"
        require(f"bool {name}::{method}({subject}Reference {subject.lower()}) {{\n    {statement}\n    return true;" in source, name)


def boolean_counter(native, methods, name, subject, source, field):
    tail = ("mov al,0x1", "pop rbx", "ret")
    for remove, method in enumerate(("Apply", "Remove")):
        address = int(methods[method], 16)
        body = native.body(methods[method])
        header = f"bool {name}::{method}({subject}Reference {subject.lower()}) {{"
        require(header in source, name)
        host = source.split(header)[1].split("\n}")[0]
        require(host.endswith("return true;"), name)
        load = ("push rbx", "mov bl,BYTE PTR [rdi+0x8]", "mov rdi,rsi")
        if name == "AdjustCityAlwaysLoyal":
            negate = ("neg esi",) if remove else ()
            flag = "-" + field if remove else field
            require(f"EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(*city->districts.world->identities, {flag});" in host, name)
            require(body == (*SAVE, "mov rdi,rsi", "call 1f0cbe0 <GameCore::City::Instance::EditCulturalIdentity()@plt>",
                             "movzx esi,BYTE PTR [rbx+0x8]", *negate, "mov rdi,rax",
                             "call 1ebe1f0 <GameCore::City::CulturalIdentity::ChangeCountAlwaysLoyalFlags(int)@plt>",
                             *tail), name)
        elif name == "AdjustForbidLandRoute":
            op, domestic, foreign = (("Add", "1e41520", "1f66740"), ("Remove", "1ee4530", "1e1a310"))[remove]
            dest = f"<GameCore::Player::Trade::{op}ForbidLandRoute"
            require("player->EditTrade()" in host and f"if ({field}) trade->{op}ForbidLandRouteDomestic();" in host and
                    f"else trade->{op}ForbidLandRouteInternational();" in host, name)
            require(body == (*load, "call 1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>", "mov rdi,rax",
                             "cmp bl,0x0", f"je {address + 27:x}", f"call {domestic} {dest}Domestic()@plt>",
                             f"jmp {address + 32:x}", f"call {foreign} {dest}International()@plt>", *tail), name)
        elif name == "AdjustNeutralizeIndefinitely":
            edit = ("mov rbx,rdi", "mov rdi,rsi", "call 1fb0810 <GameCore::Player::Instance::GetID() const@plt>",
                    "mov edi,eax", "call 1f02000 <GameCore::Player::Governors::Edit(GameCore::PlayerTypes)@plt>")
            delta = -1 if remove else 1
            neutralize = "governors->NeutralizeGovernor(nullptr, -1);"
            update = f"governors->ChangeNeutralizedIndefinitely({delta});"
            require("Governors::Edit(*player->game->components->ActiveManager(), player->GetID())" in host and
                    f"if ({field})" in host and update in host and
                    (neutralize not in host if remove else 0 <= host.find(neutralize) < host.index(update)), name)
            change = "call 1e159e0 <GameCore::Player::Governors::ChangeNeutralizedIndefinitely(int)@plt>"
            if remove:
                require(body == ("push rbx", *edit, "cmp BYTE PTR [rbx+0x8],0x0", "je 23a56f6",
                                 "mov esi,0xffffffff", "mov rdi,rax", change, *tail), name)
            else:
                require(body == ("push r14", "push rbx", "push rax", *edit, "mov r14,rax",
                                 "cmp BYTE PTR [rbx+0x8],0x0", "je 23a56bb", "xor esi,esi", "mov edx,0xffffffff",
                                 "mov rdi,r14", "call 1efec10 <GameCore::Player::Governors::NeutralizeGovernor(GameCore::Governor::Instance*, int)@plt>",
                                 "mov esi,0x1", "mov rdi,r14", change, "mov al,0x1", "add rsp,0x8",
                                 "pop rbx", "pop r14", "ret"), name)
        else:
            yes, no = ("0xffffffff", "0x1") if remove else ("0x1", "0xffffffff")
            if name == "AdjustUnitIgnoreStrategicResourceLevied":
                prefix = ("push rax", "mov rax,rsi", "cmp BYTE PTR [rdi+0x8],0x0")
                offset = 17
                tail = ("mov al,0x1", "pop rcx", "ret")
            else:
                editor = re.fullmatch(rf"call \w+ <GameCore::{subject}::Instance::(Edit\w+)\(\)@plt>", body[3])
                require(editor and editor[1] + "()" in host, name)
                prefix = (*load, body[3], "cmp bl,0x0")
                offset = 24
            change = re.fullmatch(rf"call \w+ <GameCore::{subject}::\w+::(Change\w+)\(int\)@plt>", body[-4])
            delta = "-1 : 1" if remove else "1 : -1"
            require(change and f"{change[1]}({field} ? {delta});" in host and
                    body == (*prefix, f"je {address + offset:x}", "mov esi," + yes, f"jmp {address + offset + 5:x}",
                             "mov esi," + no, "mov rdi,rax", body[-4], *tail), name)


GOVERNOR_CHANGES = {
    "GovernorAdjustIdentityPerTitle": "1e1d850 <GameCore::Governor::Instance::ChangeIdentityPerTitle(int)@plt>",
    "AdjustChangeResourcePowerProvidedGovernor": "1e87ee0 <GameCore::Governor::Instance::ChangeResourcePowerProvidedChange(int)@plt>",
    "AdjustExtraHealGovernor": "1f230a0 <GameCore::Governor::Instance::ChangeExtraHeal(int)@plt>",
    "AdjustFeatureNoImprovementAppealGovernor": "1ec3570 <GameCore::Governor::Instance::ChangeFeatureNoImprovementAppealModifier(int)@plt>",
    "AdjustGovernorAlliancePoints": "1ee32e0 <GameCore::Governor::Instance::ChangeAlliancePoints(int)@plt>",
}


def special_pair(native, name, methods):
    for remove, method in enumerate(("Apply", "Remove")):
        body = native.body(methods[method])
        if name in CITY_COUNTERS:
            neg = ("neg eax",) if remove else ()
            guard = ()
            if name != "AdjustCitySpyBonus":
                success = int(methods[method], 16) + (0x15 if remove else 0x13)
                guard = ("test rsi,rsi", f"je {success:x}")
            require(body == ("push rax", *guard, "mov eax,DWORD PTR [rdi+0x8]", *neg, "mov rdi,rsi",
                             "mov esi,eax", "call " + CITY_COUNTERS[name], "mov al,0x1", "pop rcx", "ret"), name)
        elif name == "AdjustPlayerGovernorPoints":
            expected = list(native.body(("0x2344f40", "0x2344f60")[remove]))
            expected[3] = "call 1ea2c10 <GameCore::Player::Governors::Edit(GameCore::Player::IInstance*)@plt>"
            expected[-4] = "call 1fb8ce0 <GameCore::Player::Governors::ChangeGovernorPoints(int)@plt>"
            require(body == tuple(expected), name)
        elif name in GOVERNOR_CHANGES:
            neg = ("neg eax",) if remove else ()
            require(body == ("push rax", "mov eax,DWORD PTR [rdi+0x8]", *neg, "mov rdi,rsi", "mov esi,eax",
                             "call " + GOVERNOR_CHANGES[name], "mov al,0x1", "pop rcx", "ret"), name)
        elif name == "GovernorAdjustCityTokensGranted":
            calls = [op.partition("<")[2] for op in body if op.startswith("call ")]
            require(calls == [target + "@plt>" for target in (
                "GameCore::Governor::Instance::EditAssignedCity()",
                "GameCore::Player::Manager::GetInstance()",
                "GameCore::City::IInstance::GetOwner() const",
                "GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)",
                "GameCore::Player::Instance::EditInfluence()",
                "GameCore::Governor::Instance::GetOwner() const",
                "GameCore::Player::Influence::CanReceiveInfluenceFrom(GameCore::PlayerTypes) const",
                "GameCore::Governor::Instance::GetOwner() const",
                "GameCore::Player::Influence::ChangeVirtualTokensReceived(GameCore::PlayerTypes, int)")], name)
            delta = ("xor edx,edx", "sub edx,DWORD PTR [r14+0x8]") if remove else ("mov edx,DWORD PTR [r14+0x8]",)
            skip = "je 23adc71" if remove else "je 23adbef"
            require(body[10:12] == ("test rbx,rbx", skip) and body[27:29] == ("test al,al", skip) and
                    body[31:31 + len(delta)] == delta and body[-7] == "mov al,0x1", name)
        elif name == "AdjustCityEntertainment":
            expected = list(native.body(("0x2344f40", "0x2344f60")[remove]))
            expected[-4:-2] = ["call 1e46060 <GameCore::City::Growth::ChangeAmenitiesFromEntertainmentModified(int)@plt>",
                               "xor eax,eax"]
            require(body == tuple(expected), name)
        elif name == "AdjustCityHousingPerDistrict":
            neg = ("neg eax",) if remove else ()
            require(body == ("push rax", "mov eax,DWORD PTR [rdi+0x8]", *neg, "mov rdi,rsi", "mov esi,eax",
                             "call 1f385b0 <GameCore::City::Instance::ChangeHousingPerDistrict(int)@plt>",
                             "mov al,0x1", "pop rcx", "ret"), name)
        elif name == "AdjustCityGrowth":
            address = (0x2dfdb84, 0x2e0addc)[remove]
            with native.image.open("rb") as image:
                image.seek(address)
                require(image.read(4) == struct.pack("<f", -0.01 if remove else 0.01), name)
            require(body[8].startswith("mulss xmm0,DWORD PTR [rip+") and f"# {address:x} " in body[8] and
                    body == ("push r14", "push rbx", "push rax", "mov rbx,rdi", "mov rdi,rsi",
                             "call 1faab00 <GameCore::City::Instance::EditGrowth()@plt>",
                             "cvtsi2ss xmm0,DWORD PTR [rbx+0x8]", "mov rbx,rax", body[8], "mov r14,rsp",
                             "mov rdi,r14", "call 1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>",
                             "mov rdi,rbx", "mov rsi,r14",
                             "call 1e53a30 <GameCore::City::Growth::ChangeOtherGrowthModifier(FixedPointT<8u>)@plt>",
                             "mov al,0x1", "add rsp,0x8", "pop rbx", "pop r14", "ret"), name)
        else:
            raise ValueError(f"{name}: unexpected mutation pair")


def check(discover):
    native = Native()
    docs = ROOT / "docs/functions"
    if discover:
        headers = {r["implementation"].split("::")[-2]: r["header"]
                   for r in read_tsv(docs / "effect_lifetimes.tsv")}
        for layout, methods in candidates(native):
            name = layout["short_name"]
            header = headers.get(name)
            pair = edit_change(native, methods)
            address = methods[name]
            declaration = (header and re.search(
                r"(?m)^[ \t]*// XP2 declaration " + re.escape(address) + r"[ \t]*$",
                (ROOT / "include" / header).read_text()))
            source = (ROOT / "src" / header).with_suffix(".cpp") if header else None
            pending = (source and source.is_file() and
                       re.search(r"^[ \t]*// XP2 pending " + re.escape(address) + r"[ \t]*$",
                                 source.read_text(), re.M))
            if header and pair and declaration and pending:
                print(header, name, address, *pair)
        return

    records = {r["rva"]: r for r in read_tsv(docs / "amount_effects.tsv")}
    layouts = []
    standard = district = 0
    booleans = set()
    for layout, methods in candidates(native):
        name = layout["short_name"]
        address = methods[name]
        if address not in records:
            continue
        row = records[address]
        require(row["implementation"] == NS + name + "::" + name, name)
        header = (ROOT / "include" / row["header"]).read_text()
        require(re.search(r"// Linux XP2 RVA [^\n]*" + address + r"[^\n]*\nstruct " + name + r" :", header), name)
        source = (ROOT / "src" / row["header"]).with_suffix(".cpp").read_text()
        field, = [m["name"] for m in layout["members"] if "offset" in m]
        if name in BOOLEAN_KEYS:
            boolean_pair(native, layout, methods, source, field)
            booleans.add(name)
            layouts.append(layout)
            continue
        key = KEYS.get(name, "Amount")
        init = re.search(r"bool " + name + r"::Initialize\(.*?\{([^}]+)\}", source, re.S)
        require(init and f'{field} = GameCore::FixedPoint::AsInt(args.GetNumericValue("{key}", 0))' in init[1], name)
        pair = edit_change(native, methods)
        if layout["bases"][0]["name"] == NS + "DistrictEffect":
            change = district_change(native, methods)
            for op, sign in (("Apply", ""), ("Remove", "-")):
                require(f"bool {name}::{op}(DistrictReference district) {{\n"
                        f"    district->{change}({sign}{field});\n    return true;\n}}" in source, name)
            district += 1
        elif pair:
            standard += 1
            editor, change = pair
            # XP2 spells three Housing Modifier symbols as Modifer.
            change = change.replace("Modifer", "Modifier")
            for method in ("Apply", "Remove"):
                match = re.search(r"bool " + name + "::" + method + r"\(.*?\{([^}]+)\}", source, re.S)
                require(match and editor + "()" in match[1] and change + "(" in match[1], name)
        else:
            special_pair(native, name, methods)
        layouts.append(layout)
    require(len(layouts) == len(records) and booleans == BOOLEAN_KEYS.keys() and
            district == 6 and standard + district == len(layouts) - len(booleans) - 5 - len(CITY_COUNTERS) - len(GOVERNOR_CHANGES),
            "scalar effect coverage")
    verify_amounts(native, layouts, {row["header"] for row in records.values()})
    print(f"Verified {len(booleans)} Boolean, {district} district and {standard} editor/counter pairs plus city counters, governor points, six governor effects, entertainment and growth")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--discover", action="store_true", help="list pending constructors with matching XP2 methods")
    check(parser.parse_args().discover)
