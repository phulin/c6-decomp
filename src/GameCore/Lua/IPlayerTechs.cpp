#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IPlayerTechs.hpp"

namespace GameCore::Lua {

namespace {
struct ResearchState {
    const GameCore::Game::Techs& rules;
    const Simulation::Research::ResearchEffects& effects;
    const Simulation::Research::ScienceInputs* inputs;

    const Simulation::Research::ScienceInputs& science(lua_State* L) const {
        if (!inputs) luaL_error(L, "Player has no science inputs.");
        return *inputs;
    }
};

ResearchState researchState(lua_State* L, Player::Techs* techs) {
    auto& world = ScriptMapBindings::Get(L).map.world;
    for (auto& player : world.game.players) {
        auto* active = player.active_upkeep();
        if (active && &active->techs == techs)
            return {active->tech_rules, active->research_effects, &active->science};
    }
    auto& grants = world.build.game.grants;
    for (auto& [id, state] : grants.players)
        if (&state.techs == techs) return {grants.techs, state.research_effects, nullptr};
    luaL_error(L, "Player has no research state.");
    std::terminate();
}
} // namespace

// Linux XP2 RVA 0x2cdcc30
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueue", lResearchQueue);
    GameCore::Lua::detail::setMethod(L, t, "ResearchQueueAux", lResearchQueueAux);
    GameCore::Lua::detail::setMethod(L, t, "GetScienceYield", lGetScienceYield);
    GameCore::Lua::detail::setMethod(L, t, "IsResearchingTech", lIsResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchingTech", lGetResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchCost", lGetResearchCost);
    GameCore::Lua::detail::setMethod(L, t, "GetResearchProgress", lGetResearchProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeft", lGetTurnsLeft);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsToResearch", lGetTurnsToResearch);
    GameCore::Lua::detail::setMethod(L, t, "CanResearch", lCanResearch);
    GameCore::Lua::detail::setMethod(L, t, "HasTech", lHasTech);
    GameCore::Lua::detail::setMethod(L, t, "SetTech", lSetTech);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "TriggerBoost", lTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "ReverseBoost", lReverseBoost);
    GameCore::Lua::detail::setMethod(L, t, "SetResearchProgress", lSetResearchProgress);
    GameCore::Lua::detail::setMethod(L, t, "SetResearchingTech", lSetResearchingTech);
    GameCore::Lua::detail::setMethod(L, t, "ChangeCurrentResearchProgress", lChangeCurrentResearchProgress);
}

// Linux XP2 RVA 0x2cdcf60
int32_t IPlayerTechs::lResearchQueue(lua_State* L) {
    lua_createtable(L, 1, 0);
    lua_pushcclosure(L, lResearchQueueAux, 1);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2cdcfb0
int32_t IPlayerTechs::lResearchQueueAux(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    lua_pushvalue(L, detail::globals - 1); // lua_upvalueindex(1)
    const int cursor = lua_gettop(L);
    lua_rawgeti(L, cursor, 1);
    const unsigned index = lua_type(L, -1) > detail::nil ? unsigned(lua_tointeger(L, -1)) + 1 : 0;
    const auto& queue = techs->GetResearchQueue();
    lua_settop(L, -2);
    lua_pushinteger(L, int(index));
    lua_rawseti(L, cursor, 1);
    if (index >= queue.size()) return 0;
    lua_pushinteger(L, queue[index]);
    return 1;
}

// Linux XP2 RVA 0x2cdd080
int32_t IPlayerTechs::lGetTurnsLeft(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->GetTurnsLeft(state.rules, state.science(L)));
    return 1;
}

// Linux XP2 RVA 0x2cdd0b0
int32_t IPlayerTechs::lGetTurnsToResearch(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->GetTurnsLeft(state.rules, id, state.science(L)));
    return 1;
}

// Linux XP2 RVA 0x2cdd100
int32_t IPlayerTechs::lSetResearchingTech(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const auto state = researchState(L, techs);
    const auto mode = [L] {
        return Simulation::Research::InsertMode(lua_gettop(L) >= 3 ? int(lua_tointeger(L, 3)) : 0);
    };
    if (lua_type(L, 2) == detail::table) {
        Utility::NumberOrHashArray values;
        Utility::GetNumberOrHashArray(L, 2, values);
        if (!values.empty()) techs->SetResearchingTech(std::move(values), mode(), state.effects.report);
    } else {
        const int id = Utility::GetNumberOrHash(L, 2);
        techs->SetResearchingTech(state.rules, id, mode(), state.effects.report);
    }
    (void)lua_tointeger(L, 2);
    return 1; // No push. XP2 returns the original top, including extra arguments.
}

// Linux XP2 RVA 0x2cdd250
int32_t IPlayerTechs::lGetScienceYield(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const auto state = researchState(L, techs);
    Args::pushValue(L, FixedPointT<8>::FromRaw(techs->GetScienceYield(state.science(L))));
    return 1;
}

// Linux XP2 RVA 0x2cdd260
int32_t IPlayerTechs::lIsResearchingTech(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::IsResearchingTech);
}

// Linux XP2 RVA 0x2cdd270
int32_t IPlayerTechs::lGetResearchingTech(lua_State* L) {
    return BasicLuaMethod(L, &Player::Techs::GetResearchingTech);
}

// Linux XP2 RVA 0x2cdd280
int32_t IPlayerTechs::lGetResearchCost(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->GetResearchCost(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cdd290
int32_t IPlayerTechs::lGetResearchProgress(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, FixedPointT<8>::FromRaw(techs->GetResearchProgress(state.rules, id)));
    return 1;
}

// Linux XP2 RVA 0x2cdd2a0
int32_t IPlayerTechs::lCanResearch(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->CanResearch(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cdd2b0
int32_t IPlayerTechs::lHasTech(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->HasTech(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cdd2c0
int32_t IPlayerTechs::lSetTech(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto value = Args::toValue<bool>(L, 3);
    const auto state = researchState(L, techs);
    techs->SetTech(state.rules, id, value, state.effects);
    return 0;
}

// Linux XP2 RVA 0x2cdd2d0
int32_t IPlayerTechs::lHasBoostBeenTriggered(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->HasBoostBeenTriggered(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cdd2e0
int32_t IPlayerTechs::lTriggerBoost(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto value = int(Args::toValue<BoostSource>(L, 3));
    const auto state = researchState(L, techs);
    techs->TriggerBoost(state.rules, id, value, state.effects);
    return 0;
}

// Linux XP2 RVA 0x2cdd2f0
int32_t IPlayerTechs::lReverseBoost(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto state = researchState(L, techs);
    techs->ReverseBoost(state.rules, id);
    return 0;
}

// Linux XP2 RVA 0x2cdd300
int32_t IPlayerTechs::lSetResearchProgress(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const int id = int(Args::toValue<TechTypes>(L, 2));
    const auto value = Args::toValue<FixedPointT<8>>(L, 3).raw;
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->SetResearchProgress(state.rules, id, value, state.effects));
    return 1;
}

// Linux XP2 RVA 0x2cdd310
int32_t IPlayerTechs::lChangeCurrentResearchProgress(lua_State* L) {
    auto* techs = GetInstance(L, 1);
    const auto value = Args::toValue<FixedPointT<8>>(L, 2).raw;
    const auto state = researchState(L, techs);
    Args::pushValue(L, techs->ChangeCurrentResearchProgress(state.rules, value, state.effects));
    return 1;
}

// Linux XP2 RVA 0x2cd6220
const char* IPlayerTechs::GetTypeName() { return "PlayerTechs"; }

// Linux XP2 RVA 0x2cdd240
void IPlayerTechs::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
