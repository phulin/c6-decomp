"""Translate modifier object access using the original calls, slots and member offsets."""
import re

GLOBALS = "GameCore/Context/Globals.hpp"
PLAYER = "GameCore/Player/Instance.hpp"
MANAGER = "GameCore/Player/Manager.hpp"
CITIES = "GameCore/Player/Cities.hpp"
GET_MANAGER = "GameCore::Context::Globals::GetPlayerManager"
COMPONENT = "GameCore::Player::ComponentID"
CITY_ID = "GameCore::Player::CityID"


def targets(code):
    """Keep the owner of each direct call, including tail calls, and indirect slots."""
    result = []
    for s in code:
        if match := re.fullmatch(r"(?:call|jmp) [0-9a-f]+ <(.+)@plt>", s):
            result.append(match[1].split("(", 1)[0])
        elif s.startswith("call ") or (s.startswith("jmp ") and not re.fullmatch("jmp [0-9a-f]+", s)):
            result.append(s)
    return result


def block(rule, source, *includes):
    return rule, "{\n" + "\n".join("    " + s for s in source.splitlines()) + "\n}", list(includes)


def lookup(cls, method, body, code, calls):
    owner = "GameEffects::Objects::" + cls
    if method == "GetTeamPlayers":
        first = {"Player": "call QWORD PTR [rax+0xe0]", "Team": "call QWORD PTR [rax+0xf8]"}
        if calls != [first.get(cls, owner + "::GetTeam"), GET_MANAGER,
                     "GameCore::Player::Manager::GetTeamPlayers"]:
            return
        if "cmp ebx,0xffffffff" not in code or "xor eax,eax" not in code:
            return
        body = body.replace("GetInitializer()->GetPlayerManager().", "GetInitializer()->")
        if re.fullmatch(r"\{ const auto (id|team) = GetTeam\(\); return \1 == GameCore::TeamTypes\(-1\)"
                        r" \? nullptr : GetInitializer\(\)->GetTeamPlayers\(\1\); \}", body):
            return block("team-players", body[2:-2].replace("; return", ";\nreturn").replace(
                "GetInitializer()->", "GameCore::Context::Globals::GetPlayerManager()."), GLOBALS, MANAGER)
    if method not in ("EditPlayer", "GetPlayer") or "GetInitializer()" not in body:
        return
    if cls in ("TradeRoute", "PotentialTradeRoute"):
        if calls == ["GameCore::Context::Globals::GetGame", COMPONENT + "::GetOwner",
                     "GameCore::Game::Instance::" + method] and "add rbx,0x110" in code:
            return block("route-player", "return &GameCore::Context::Globals::GetGame()->"
                         + method + "(m_OriginCity.GetOwner());", GLOBALS, "GameCore/Game/Instance.hpp")
        return
    access = method.replace("Player", "ValidPlayer")
    manager = "GameCore::Context::Globals::GetPlayerManager()." + access
    target = "GameCore::Player::Manager::" + access
    if cls == "PlotYields":
        if calls == [owner + "::GetPlayerId", GET_MANAGER, target] and "cmp ebx,0xffffffff" in code:
            return block("plot-player", "const auto owner = GetPlayerId();\n"
                         "if (owner == GameCore::PlayerTypes(-1)) return nullptr;\n"
                         f"return {manager}(owner);", GLOBALS, MANAGER)
        return
    if calls == [GET_MANAGER, COMPONENT + "::GetOwner", target]:
        offsets = {"City": "0x120", "District": "0x128", "Governor": "0x128", "Unit": "0x120"}
        if cls not in offsets or "add rbx," + offsets[cls] not in code:
            return
        arg = f"m_{cls}.GetOwner()"
    elif calls == [GET_MANAGER, target]:
        if cls == "Player" and "mov esi,DWORD PTR [rbx+0x110]" in code:
            arg = "m_Player"
        elif cls == "Emergency" and "mov esi,DWORD PTR [rbx+0x118]" in code:
            arg = "std::get<0>(m_Emergency)"
        else:
            return
    elif calls in ([GET_MANAGER, owner + "::GetPlayerId", target],
                   [GET_MANAGER, "call QWORD PTR [rax+0xf0]", target]):
        if cls not in ("Improvement", "Team") or "GetPlayerId()" not in body:
            return
        arg = "GetPlayerId()"
    else:
        return
    return block("valid-player", f"return {manager}({arg});", GLOBALS, MANAGER)


def component(cls, method, body, code, calls):
    owner = "GameEffects::Objects::" + cls
    if method.endswith("ComponentId") and calls == [COMPONENT + "::ComponentID"]:
        fields = {"City": (0x120, "m_City"), "Unit": (0x120, "m_Unit"),
                  "District": (0x128, "m_District"), "Governor": (0x128, "m_Governor"),
                  "Improvement": (0x128, "m_Improvement.CityId")}
        if cls in fields:
            offset, field = fields[cls]
            if f"add rsi,{offset:#x}" in code:
                return block("component-id", f"return {field};")
    if method in ("GetUnit", "EditUnit") and cls == "Unit":
        if calls == ["GameCore::Unit::CManager::" + method] and code[0] == "add rdi,0x120":
            return block("unit-lookup", f"return GameCore::Unit::CManager::{method}(m_Unit);",
                         "GameCore/Unit/CManager.hpp")
    if cls in ("TradeRoute", "PotentialTradeRoute"):
        if method in ("GetOriginCity", "GetDestinationCity") and calls == [CITY_ID + "::CityID"]:
            offset = "0x110" if method == "GetOriginCity" else "0x118"
            if "add rsi," + offset in code:
                return block("route-city", f"return m_{method[3:]};")
        if method in ("EditRoute", "GetRoute"):
            access = method[:-5]
            name = access + ("TempRoute" if cls == "PotentialTradeRoute" else "Route")
            manager = "GameCore::Trade::Manager::"
            if calls == [manager + access, CITY_ID + "::CityID", CITY_ID + "::CityID", manager + name] \
                    and f"routes.{name}(origin, destination)" in body \
                    and "lea rsi,[rbx+0x110]" in code and "lea rsi,[rbx+0x118]" in code:
                return block("trade-route", f"return {manager}{access}().{name}(m_OriginCity, m_DestinationCity);",
                             "GameCore/Trade/Manager.hpp")
    if not method.startswith(("Get", "Edit")):
        return
    access = "Get" if method.startswith("Get") else "Edit"
    kind = method[len(access):]
    if kind in ("City", "District") and kind == cls:
        roster = "Cities" if cls == "City" else "Districts"
        offset = "0x120" if cls == "City" else "0x128"
        if calls == [owner + "::GetPlayer", "GameCore::Player::Instance::Get" + roster,
                     COMPONENT + "::GetID", f"GameCore::Player::{roster}::Find"] \
                and "GetPlayer()" in body and "test rax,rax" in code and "add rbx," + offset in code:
            return block("player-roster", "const auto* player = GetPlayer();\n"
                         f"return player ? player->Get{roster}().Find(m_{kind}.GetID()) : nullptr;",
                         PLAYER, f"GameCore/Player/{roster}.hpp")
    if kind == "City" and cls == "District" and calls == [
            owner + "::" + access + "District", "GameCore::District::Instance::" + method]:
        return block("district-city", f"auto* district = {access}District();\n"
                     f"return district ? district->{method}() : nullptr;", "GameCore/District/Instance.hpp")
    if kind == "City" and cls in ("PlotYields", "Improvement"):
        start = [owner + "::GetCityComponentId"]
        end = ["GameCore::Player::Instance::GetCities", COMPONENT + "::GetID", "GameCore::Player::Cities::Find"]
        if calls == start + [owner + "::GetPlayer"] + end:
            return block("improvement-city", "const auto city = GetCityComponentId();\n"
                         "const auto* player = GetPlayer();\n"
                         "return player ? player->GetCities().Find(city.GetID()) : nullptr;", PLAYER, CITIES)
        if calls == start + [COMPONENT + "::IsValid", COMPONENT + "::GetOwner",
                             "GameCore::Context::Globals::GetPlayer"] + end:
            return block("plot-city", "const auto city = GetCityComponentId();\n"
                         "if (!city.IsValid()) return nullptr;\n"
                         "const auto& player = GameCore::Context::Globals::GetPlayer(city.GetOwner());\n"
                         "return player.GetCities().Find(city.GetID());", GLOBALS, PLAYER, CITIES)
    if cls == "Governor":
        manager = "GameCore::Player::Governors::"
        header = "GameCore/Player/Governors.hpp"
        get = owner + "::" + access
        first = f"auto* player = {access}Player();\n"
        if kind == "Governor" and "add rbx,0x128" in code and calls == [
                get + "Player", manager + access, COMPONENT + "::GetID", manager + method]:
            return block("player-governor", first + "if (!player) return nullptr;\n"
                         f"return {manager}{access}(player).{method}(m_Governor.GetID());", PLAYER, header)
        if kind == "City" and calls == [get + "Player", get + "Governor", manager + access,
                                       manager + access + "AssignedCity"]:
            return block("governor-city", first + f"auto* governor = {access}Governor();\n"
                         "if (!player || !governor) return nullptr;\n"
                         f"return {manager}{access}(player).{access}AssignedCity(governor);", PLAYER, header)
        if kind == "GovernorType" and calls == [get + "Governor", "GameCore::Governor::Instance::GetType"] \
                and "mov eax,0xffffffff" in code:
            return block("governor-type", "const auto* governor = GetGovernor();\n"
                         "return governor ? governor->GetType() : GameCore::GovernorTypes(-1);",
                         "GameCore/Governor/Instance.hpp")


def reference(cls, method, code, calls):
    if cls in ("Alliance", "Belief", "Emergency") and method == "Get" + cls:
        offset = {"Alliance": 0x108, "Belief": 0x110, "Emergency": 0x118}[cls]
        if code == (f"mov rax,QWORD PTR [rdi+{offset:#x}]", f"mov edx,DWORD PTR [rdi+{offset+8:#x}]", "ret"):
            return block("reference", f"return m_{cls};")
    if cls == "Belief" and method == "GetReligion" and code == ("mov rax,QWORD PTR [rdi+0x114]", "ret"):
        return block("belief-religion", "return std::get<1>(m_Belief);")
    if cls == "Improvement" and method == "GetImprovement" and code == ("mov eax,DWORD PTR [rdi+0x134]", "ret"):
        return block("improvement-type", "return m_Improvement.eImprovement;")
    if cls == "Emergency" and method in ("GetCity", "EditCity"):
        manager = "GameCore::Emergency::Manager::"
        data = "GameCore::Emergency::Instance::GetData"
        if calls == [manager + "Get", manager + "GetEmergency", data, data + "End", data,
                     "GameCore::City::CManager::" + method + "At"] and code.count("xor esi,esi") == 2:
            return block("emergency-city",
                         "const auto* event = GameCore::Emergency::Manager::Get().GetEmergency(m_Emergency);\n"
                         "if (!event) return nullptr;\n"
                         "const auto city = GameCore::Emergency::Instance::CITY_ID;\n"
                         "if (event->GetData(city) == event->GetDataEnd()) return nullptr;\n"
                         f"return GameCore::City::CManager::{method}At(*event->GetData(city));",
                         "GameCore/Emergency/Manager.hpp", "GameCore/Emergency/Instance.hpp",
                         "GameCore/City/CManager.hpp")
    if method == "GetCityComponentId":
        component = COMPONENT + "::ComponentID"
        city = "GameCore::City::IInstance::GetComponentID"
        if cls == "Emergency" and calls == ["GameEffects::Objects::Emergency::GetCity", city, component, component]:
            return block("emergency-city-id", "if (const auto* city = GetCity()) return city->GetComponentID();\n"
                         "return {};", "GameCore/City/Instance.hpp", "GameCore/Player/CityID.hpp")
        if cls == "District" and calls == ["GameEffects::Objects::District::GetDistrict",
                "GameCore::District::Instance::GetCity", city, CITY_ID + "::CityID", component]:
            return block("district-city-id", "const auto* district = GetDistrict();\n"
                         "return district ? district->GetCity()->GetComponentID() : GameCore::Player::CityID{};",
                         "GameCore/District/Instance.hpp", "GameCore/City/Instance.hpp", "GameCore/Player/CityID.hpp")
        if cls == "PlotYields" and calls == ["GameEffects::PlotYieldData::GetPlot", "call QWORD PTR [rcx+0x38]",
                "GameCore::Map::Plot::CityAttributes::GetOwningCity", CITY_ID + "::CityID", component]:
            return block("plot-city-id", "const auto* plot = m_PlotYields.GetPlot();\n"
                         "return plot ? plot->GetCityAttributes().GetOwningCity() : GameCore::Player::CityID{};",
                         "GameCore/Map/Plot/Instance.hpp", "GameCore/Map/Plot/CityAttributes.hpp",
                         "GameCore/Player/CityID.hpp")


def identity_signature(row):
    """The old 16-byte object ID was replaced by the native GUID aggregate."""
    owner = row["owner"]
    return ((row["method"] == "GetTypeId" and owner.startswith("GameEffects::Objects::")
             and row["native"]["type"] == "GameEffects::ModifierObjectTypeId")
            or (row["method"] == "GetInterfaceTypeId" and re.fullmatch(r"GameEffects::I\w+Interface", owner)
                and row["native"]["type"] == "GameEffects::ModifierObjectInterfaceTypeId"))


def guid_literal(low, high):
    tail = ", ".join(f"0x{b:02x}" for b in high.to_bytes(8, "little"))
    return f"{{0x{low & 0xffffffff:08x}, 0x{low >> 32 & 0xffff:04x}, 0x{low >> 48:04x}, {{{tail}}}}}"


def identity(body, code):
    if len(code) != 3 or code[-1] != "ret":
        return
    halves = []
    for instruction, register in zip(code, ("rax", "rdx")):
        match = re.fullmatch(rf"movabs {register},(0x[0-9a-f]{{1,16}})", instruction)
        if not match:
            return
        halves.append(int(match[1], 16))
    # Accept either spelling in the old code, checking all sixteen bytes.
    values = [int(s, 16) for s in re.findall(r"0x[0-9a-fA-F]+", body)]
    if values != halves and values != [b for n in halves for b in n.to_bytes(8, "little")]:
        return
    return block("modifier-guid", f"return {guid_literal(*halves)};", "Types/guid_t.hpp")


def transform(row, body, code):
    if identity_signature(row) and not row["native"]["params"]:
        return identity(body, code)
    if not row["owner"].startswith("GameEffects::Objects::"):
        return
    cls, method = row["owner"].split("::")[-1], row["method"]
    if method == "GetRandomValue" and code[0] == "mov eax,0x64" and len(code) in (6, 7):
        slots = {"ArtifactExtraction": (1, 0x11c), "CombatResults": (3, 0x118), "UnitDeath": (3, 0x13c)}
        if cls in slots:
            count, offset = slots[cls]
            valid = (code[1] == "test esi,esi" and code[2].startswith("je ") and code[3] == "ret"
                     if count == 1 else code[1] == "cmp esi,0x2" and code[2].startswith("ja "))
            if valid and code[4 if count == 1 else 3:] == ("movsxd rax,esi", f"mov eax,DWORD PTR [rdi+rax*4+{offset:#x}]", "ret"):
                return block("random-value", f"return static_cast<unsigned>(index) < {count} ? m_RandNumbers[index] : 100;")
    if row["native"]["params"]:
        return
    compact = " ".join(body.split())
    calls = targets(code)
    return (lookup(cls, method, compact, code, calls) or component(cls, method, compact, code, calls)
            or reference(cls, method, code, calls))
