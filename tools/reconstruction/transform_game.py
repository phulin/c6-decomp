"""Translate recurring simulation service, stream and player component access."""
import re

from transform_objects import PLAYER, block, targets


def quest(method, body, code):
    match = re.search(r"Definitions::Get(\w+)Definitions\(\)", body)
    if not match or "data.m_iPrimaryParameter" not in body:
        return
    kind = match[1]
    definition = f"GameCore::Definitions::Get{kind}Definitions()"
    includes = ["GameCore/Quests/QuestData.hpp", "Serialization/Hash.inl",
                "GameCore/Definitions/Functions.hpp", f"GameCore/Definition/{kind}.hpp",
                "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl",
                "GameCore/Definition/DefinitionCollection.inl"]
    calls = [s for s in code if s.startswith(("call ", "jmp "))]
    if len(calls) != 3 or f"<{definition}@plt>" not in calls[1] or f"GameCore::Definition::{kind}>" not in calls[2]:
        return
    if method == "WriteParameterData" and "Simulation::MessageStream::Write(out.bytes, 1);" in body \
            and "OStream::operator<< <int>" in calls[0] and "Serialization::WriteIndexToHash<" in calls[2] \
            and "mov DWORD PTR [rsp+0xc],0x1" in code and "mov ebp,DWORD PTR [r14+0x1c]" in code:
        body = body.replace("Simulation::MessageStream::Write(out.bytes, 1);", "out << 1;").replace("out.bytes", "out")
    elif method == "ReadParameterData" and "Simulation::MessageStream::Read(in.bytes, version);" in body \
            and "IStream::operator>><int>" in calls[0] and "Serialization::ReadHashToIndex<" in calls[2] \
            and "mov DWORD PTR [r14+0x1c],eax" in code:
        body = body.replace("Simulation::MessageStream::Read(in.bytes, version);", "in >> version;").replace("in.bytes", "in")
    else:
        return
    return "quest-parameter", body, includes


def context(method, body, code, calls):
    game = "GameCore::Game::Instance::"
    globals_ = "GameCore::Context::Globals::"
    header = "GameCore/Game/Instance.hpp"
    if method in {"GetPlayerManager", "GetLocalPlayer", "GetLocalObserver"} \
            and calls == [game + method] and len(code) == 3 and "ms_pkCurrentGame" in body \
            and "<" + globals_ + "ms_pkCurrentGame-" in code[0] and code[1] == "mov rdi,QWORD PTR [rax]":
        return block("current-game", f"return ms_pkCurrentGame->{method}();", header)
    if method == "EditMap" and calls == [globals_ + "EditGame", game + "EditMap"] and len(code) == 6:
        return block("edit-map", "return &EditGame()->EditMap();", header)
    if method == "IsShuttingDown" and calls == [globals_ + "GetGame", game + "IsUninitializing"] \
            and "test rax,rax" in code and "mov al,0x1" in code:
        return block("game-shutdown", "const auto* game = GetGame();\nreturn !game || game->IsUninitializing();", header)
    if method == "IsGenerating" and calls == ["GameCore::WorldBuilder::Manager::GetInstance",
            "GameCore::WorldBuilder::Manager::IsGenerating", "GameCore::Game::Initializer::IsGenerating"] \
            and "or al,bl" in code:
        return block("game-generation", "const bool generating = WorldBuilder::Manager::GetInstance().IsGenerating();\n"
                     "return Game::Initializer::IsGenerating() || generating;",
                     "GameCore/WorldBuilder/Manager.hpp", "GameCore/Game/Initializer.hpp")


def transform(row, body, code):
    owner, method = row["owner"], row["method"]
    if owner.startswith("GameCore::Quests::Logic::"):
        return quest(method, body, code)
    calls = targets(code)
    if owner == "GameCore::Context::Globals":
        return context(method, body, code, calls)
    if owner == "GameCore::Context::Instance":
        if method in ("GetCapabilities", "EditCapabilities") and code == ("mov rax,QWORD PTR [rdi+0x38]", "ret") \
                and body.strip() == "{\n    return m_pkCapabilities.get();\n}":
            return "capabilities", body, []
        if method == "GetConfiguration" and code == ("lea rax,[rdi+0xd40]", "ret"):
            return block("game-configuration", "return m_kConfiguration;")
    if owner.startswith("GameCore::Diplomacy::Action::") and "Simulation::Diplomacy::state_key" in body \
            and "m_bState" in body and "mov esi,0xa653b30" in code:
        base = "GameCore::Diplomacy::Action::Instance::" + method
        if (method == "ToVariants" and calls == [base, "jmp rax"] and "mov rax,QWORD PTR [rax+0x88]" in code) or (
                method == "FromVariants" and calls == [base, "call QWORD PTR [rax+0x60]",
                                                      "Data::TypedVariant::operator bool"]):
            return "action-state", body.replace("Simulation::Diplomacy::state_key", "0x0a653b30u"), [
                "Data/TypedVariantMap.hpp"]
    if owner == "GameCore::Game::RandomEvents" and len(code) == 5 and "Simulation::DisasterDamage::Id owner" in body \
            and f"<{owner}::{method}(int, GameCore::PlayerTypes&)@plt>" in code[2] \
            and code[1] == "lea rdx,[rsp+0x4]":
        return "damage-owner", body.replace("Simulation::DisasterDamage::Id owner = -1;", "PlayerTypes owner;"), []
    if owner in {"GameCore::Game::Economic::Manager", "GameCore::Game::SecretSocietyManager"} \
            and method == "IsActive" and len(code) == 6:
        manager = "GameCore::Game::Capabilities::Manager::"
        if calls == [manager + "Get", manager + "HasCapability"] and (key := re.fullmatch("mov esi,(0x[0-9a-f]+)", code[2])):
            return block("capability", f"return Capabilities::Manager::Get().HasCapability({key[1]}u);",
                         "GameCore/Game/Capabilities/Manager.hpp")
    if owner == "GameCore::Analysis::Economy" and "test rsi,rsi" in code and "xor eax,eax" in code:
        for component, name in (("Trade", "CountOutgoingRoutes"), ("Influence", "CountTokensGivenToAnyPlayer")):
            if calls == ["GameCore::Player::Instance::Get" + component, f"GameCore::Player::{component}::{name}"]:
                return block("player-count", f"return player ? player->Get{component}().{name}() : 0;",
                             PLAYER, f"GameCore/Player/{component}.hpp")
    if owner == "GameCore::Pathfinder::ResultNode" and method == "GetLocation" \
            and code[2:4] == ("movsx eax,WORD PTR [rsi+0xc]", "movsx edx,WORD PTR [rsi+0xe]") \
            and calls == ["GameCore::PlotCoord::PlotCoord"]:
        return block("node-location", "return {m_iX, m_iY};", "GameCore/PlotCoord.hpp")
    if owner == "GameEffects::PlotYieldData" and method == "GetPlotLocation" \
            and calls == ["GameCore::Map::Plot::Instance::GetLocation", "GameCore::PlotCoord::PlotCoord"]:
        return "yield-location", body.replace("->plot.", "->").replace("PlotCoord::Default()", "PlotCoord{}"), [
            "GameCore/PlotCoord.hpp", "GameCore/Map/Plot/Instance.hpp"]
    if owner == "GameCore::FreeCities::Instance" and method in ("GetX", "GetY"):
        axis = method[-1].lower()
        offset = 12 if axis == "x" else 16
        if code == (f"mov eax,DWORD PTR [rdi+{offset:#x}]", "ret"):
            return block("city-location", f"return m_cityLocation.{axis};")

    if owner == "GameCore::Exports::GameClimateManager":
        model = re.search(r"manager->Get(AtmosphereModel|DroughtModel)\(\)", body)
        if not model or "m_pkInstance ? m_pkInstance : m_pkCacheInstance" not in body:
            return
        name = model[1]
        access = f"Get{name}"
        if calls != [f"GameCore::Game::Climate::Manager::{access}",
                     f"GameCore::Cache::Game::Climate::Manager::{access}",
                     f"GameCore::Game::Climate::{name}::{method}"] or code.count("test rdi,rdi") != 2:
            return
        args = ", ".join(p["name"] for p in row["ast"][0]["params"])
        return block("climate-model",
                     "const auto* model = m_pkInstance\n"
                     f"    ? &m_pkInstance->{access}()\n"
                     f"    : m_pkCacheInstance ? &m_pkCacheInstance->{access}() : nullptr;\n"
                     f"return model ? model->{method}({args}) : 0;",
                     "GameCore/Game/Climate/Manager.hpp", "GameCore/Cache/Game/Climate/Manager.hpp",
                     f"GameCore/Game/Climate/{name}.hpp")
    if owner == "GameCore::Exports::Player" and method == "GetID" and calls == [
            "GameCore::Player::Instance::GetID", "GameCore::Cache::Player::Instance::GetID"]:
        return block("cached-player", "return m_pkPlayer ? m_pkPlayer->GetID() : m_pkCachePlayer->GetID();",
                     PLAYER, "GameCore/Cache/Player/Instance.hpp")
