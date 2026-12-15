#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IPlayerCulture.hpp"

namespace GameCore::Lua {

namespace {
struct CultureState {
    const GameCore::Game::Culture& rules;
    const Simulation::Civics::CultureTurn* turn;
    Simulation::Policies::PlayerPolicies* policies;
    const Simulation::Policies::Rules* policyRules;
    const Simulation::Policies::Observer& signal;
    const Simulation::Civics::Observer& report;

    const Simulation::Policies::Context& context(lua_State* L) const {
        if (!turn || !turn->context) luaL_error(L, "Player has no policy context.");
        return *turn->context;
    }
};

CultureState cultureState(lua_State* L, Player::Culture* culture) {
    auto& world = ScriptMapBindings::Get(L).map.world;
    for (auto& player : world.game.players) {
        auto* active = player.active_upkeep();
        if (!active || &active->culture != culture) continue;
        const auto& turn = active->culture_turn;
        return {active->civic_rules, &turn, turn.policies,
                turn.context ? &turn.context->rules : nullptr, turn.policy_signal, turn.report};
    }
    auto& grants = world.build.game.grants;
    for (auto& [id, state] : grants.players) {
        if (&state.culture != culture) continue;
        static const Simulation::Civics::Observer noReport;
        return {grants.civics, nullptr, &state.policies, &grants.policies, state.policy_observer, noReport};
    }
    luaL_error(L, "Player has no culture state.");
    std::terminate();
}
} // namespace

int IPlayerCulture::PolicyToUnlock(lua_State* L, Player::Culture* culture, int building) {
    const auto state = cultureState(L, culture);
    if (!state.policies || !state.policyRules) return luaL_error(L, "Player has no policy rules.");
    return state.policies->GetPolicyToUnlock(*state.policyRules, building);
}

// Linux XP2 RVA 0x2cd75d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCulture>();
}

// Linux XP2 RVA 0x2cd7650
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCultureYield", lGetCultureYield);
    GameCore::Lua::detail::setMethod(L, t, "ChangeCurrentCulturalProgress", lChangeCurrentCulturalProgress);
    GameCore::Lua::detail::setMethod(L, t, "SetCulturalProgress", lSetCulturalProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetCultureCost", lGetCultureCost);
    GameCore::Lua::detail::setMethod(L, t, "HasCivic", lHasCivic);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "TriggerBoost", lTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "ReverseBoost", lReverseBoost);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyUnlocked", lIsPolicyUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyActive", lIsPolicyActive);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotPolicy", lGetSlotPolicy);
    GameCore::Lua::detail::setMethod(L, t, "ClearPolicySlot", lClearPolicySlot);
    GameCore::Lua::detail::setMethod(L, t, "IsGovernmentUnlocked", lIsGovernmentUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "GetAnarchyTurns", lGetAnarchyTurns);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyObsolete", lIsPolicyObsolete);
    GameCore::Lua::detail::setMethod(L, t, "SetCivic", lSetCivic);
    GameCore::Lua::detail::setMethod(L, t, "UnlockGovernment", lUnlockGovernment);
    GameCore::Lua::detail::setMethod(L, t, "UnlockPolicy", lUnlockPolicy);
    GameCore::Lua::detail::setMethod(L, t, "GetProgressingCivic", lGetProgressingCivic);
    GameCore::Lua::detail::setMethod(L, t, "SetProgressingCivic", lSetProgressingCivic);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeftOnCurrentCivic", lGetTurnsLeftOnCurrentCivic);
    GameCore::Lua::detail::setMethod(L, t, "SetCurrentGovernment", lSetCurrentGovernment);
    GameCore::Lua::detail::setMethod(L, t, "CivicCompletedThisTurn", lCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetCivicCompletedThisTurn", lGetCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "SetCivicCompletedThisTurn", lSetCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPolicySlots", lGetNumPolicySlots);
    GameCore::Lua::detail::setMethod(L, t, "IsDominantOver", lIsDominantOver);
    GameCore::Lua::detail::setMethod(L, t, "Reset", lReset);
}

// Linux XP2 RVA 0x2cd7b30
int32_t IPlayerCulture::lSetProgressingCivic(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto state = cultureState(L, culture);
    const auto mode = [L] {
        return Simulation::Civics::InsertMode(lua_gettop(L) >= 3 ? int(lua_tointeger(L, 3)) : 0);
    };
    if (lua_type(L, 2) == detail::table) {
        Utility::NumberOrHashArray values;
        Utility::GetNumberOrHashArray(L, 2, values);
        if (!values.empty()) culture->SetProgressingCivic(std::move(values), mode(), state.report);
    } else {
        const int id = Utility::GetNumberOrHash(L, 2);
        culture->SetProgressingCivic(state.rules, id, mode(), state.report);
    }
    (void)lua_tointeger(L, 2);
    return 1; // No push. XP2 returns the original top, including extra arguments.
}

// Linux XP2 RVA 0x2cd7c70
IPlayerCulture::IPlayerCulture() = default;

// Linux XP2 RVA 0x2cd7c90
int32_t IPlayerCulture::lGetCultureYield(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto state = cultureState(L, culture);
    if (!state.turn) return luaL_error(L, "Player has no culture inputs.");
    Args::pushValue(L, FixedPointT<8>::FromRaw(culture->GetCultureYield(state.turn->yield)));
    return 1;
}

// Linux XP2 RVA 0x2cd7ca0
int32_t IPlayerCulture::lChangeCurrentCulturalProgress(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto value = Args::toValue<FixedPointT<8>>(L, 2).raw;
    const auto state = cultureState(L, culture);
    Args::pushValue(L, culture->ChangeCurrentCulturalProgress(state.rules, value));
    return 1;
}

// Linux XP2 RVA 0x2cd7cb0
int32_t IPlayerCulture::lSetCulturalProgress(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto value = Args::toValue<FixedPointT<8>>(L, 3).raw;
    const auto state = cultureState(L, culture);
    Args::pushValue(L, culture->SetCulturalProgress(state.rules, id, value, state.turn ? state.turn->tourism : nullptr, state.report));
    return 1;
}

// Linux XP2 RVA 0x2cd7cc0
int32_t IPlayerCulture::lGetCultureCost(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto state = cultureState(L, culture);
    Args::pushValue(L, culture->GetCultureCost(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cd7cd0
int32_t IPlayerCulture::lHasCivic(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto state = cultureState(L, culture);
    Args::pushValue(L, culture->HasCivic(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cd7ce0
int32_t IPlayerCulture::lHasBoostBeenTriggered(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto state = cultureState(L, culture);
    Args::pushValue(L, culture->HasBoostBeenTriggered(state.rules, id));
    return 1;
}

// Linux XP2 RVA 0x2cd7cf0
int32_t IPlayerCulture::lTriggerBoost(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto value = int(Args::toValue<BoostSource>(L, 3));
    const auto state = cultureState(L, culture);
    culture->TriggerBoost(state.rules, id, value);
    return 0;
}

// Linux XP2 RVA 0x2cd7d00
int32_t IPlayerCulture::lReverseBoost(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto state = cultureState(L, culture);
    culture->ReverseBoost(state.rules, id);
    return 0;
}

// Linux XP2 RVA 0x2cd7d10
int32_t IPlayerCulture::lIsPolicyUnlocked(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<PolicyTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->IsPolicyUnlocked(state.context(L), id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d20
int32_t IPlayerCulture::lIsPolicyActive(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<PolicyTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->IsPolicyActive(id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d30
int32_t IPlayerCulture::lGetSlotPolicy(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = Args::toValue<int>(L, 2);
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->GetSlotPolicy(id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d40
int32_t IPlayerCulture::lClearPolicySlot(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = Args::toValue<int>(L, 2);
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->ClearPolicySlot(id, state.signal, state.report));
    return 1;
}

// Linux XP2 RVA 0x2cd7d50
int32_t IPlayerCulture::lIsGovernmentUnlocked(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<GovernmentTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->IsGovernmentUnlocked(state.context(L), id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d60
int32_t IPlayerCulture::lGetAnarchyTurns(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<GovernmentTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    if (!state.policyRules) return luaL_error(L, "Player has no policy rules.");
    if (unsigned(id) >= state.policies->usage.size()) return luaL_error(L, "Invalid government index.");
    Args::pushValue(L, state.policies->GetAnarchyTurns(*state.policyRules, id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d70
int32_t IPlayerCulture::lIsPolicyObsolete(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<PolicyTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->IsPolicyObsolete(state.context(L), id));
    return 1;
}

// Linux XP2 RVA 0x2cd7d80
int32_t IPlayerCulture::lSetCivic(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<CivicTypes>(L, 2));
    const auto value = Args::toValue<bool>(L, 3);
    const auto state = cultureState(L, culture);
    culture->SetCivic(state.rules, id, value);
    return 0;
}

// Linux XP2 RVA 0x2cd7d90
int32_t IPlayerCulture::lUnlockGovernment(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<GovernmentTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    state.policies->UnlockGovernment(state.context(L), id);
    return 0;
}

// Linux XP2 RVA 0x2cd7da0
int32_t IPlayerCulture::lUnlockPolicy(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<PolicyTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    state.policies->UnlockPolicy(id);
    return 0;
}

// Linux XP2 RVA 0x2cd7db0
int32_t IPlayerCulture::lGetProgressingCivic(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetProgressingCivic);
}

// Linux XP2 RVA 0x2cd7dc0
int32_t IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto state = cultureState(L, culture);
    if (!state.turn) return luaL_error(L, "Player has no culture inputs.");
    Args::pushValue(L, culture->GetTurnsLeftOnCurrentCivic(state.rules, state.turn->yield));
    return 1;
}

// Linux XP2 RVA 0x2cd7dd0
int32_t IPlayerCulture::lSetCurrentGovernment(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const int id = int(Args::toValue<GovernmentTypes>(L, 2));
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->SetCurrentGovernment(state.context(L), id, state.signal, state.report));
    return 1;
}

// Linux XP2 RVA 0x2cd7de0
int32_t IPlayerCulture::lCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::CivicCompletedThisTurn);
}

// Linux XP2 RVA 0x2cd7df0
int32_t IPlayerCulture::lGetCivicCompletedThisTurn(lua_State* L) {
    return BasicLuaMethod(L, &Player::Culture::GetCivicCompletedThisTurn);
}

// Linux XP2 RVA 0x2cd7e00
int32_t IPlayerCulture::lSetCivicCompletedThisTurn(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto value = Args::toValue<bool>(L, 2);
    const auto state = cultureState(L, culture);
    culture->SetCivicCompletedThisTurn(value, state.report);
    return 0;
}

// Linux XP2 RVA 0x2cd7e10
int32_t IPlayerCulture::lGetNumPolicySlots(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    Args::pushValue(L, state.policies->GetNumPolicySlots());
    return 1;
}

// Linux XP2 RVA 0x2cd7e20
int32_t IPlayerCulture::lIsDominantOver(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto id = int(Args::toValue<PlayerTypes>(L, 2));
    if (unsigned(id) >= culture->dominant_over.size()) return luaL_error(L, "Invalid player index.");
    Args::pushValue(L, culture->IsDominantOver(id));
    return 1;
}

// Linux XP2 RVA 0x2cd7e30
int32_t IPlayerCulture::lReset(lua_State* L) {
    auto* culture = GetInstance(L, 1);
    const auto state = cultureState(L, culture);
    if (!state.policies) return luaL_error(L, "Player has no policies.");
    if (!state.policyRules) return luaL_error(L, "Player has no policy rules.");
    culture->Reset(state.rules, *state.policies, *state.policyRules);
    return 0;
}

// Linux XP2 RVA 0x2cd6260
const char* IPlayerCulture::GetTypeName() { return "PlayerCulture"; }

// Linux XP2 RVA 0x2cd7640
void IPlayerCulture::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
