#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Lua/IPlayerReligion.hpp"

namespace GameCore::Lua {

namespace {
struct FaithState {
    const GameCore::Game::Religion& rules;
    Simulation::World::Religion& world;
    Simulation::Religion::FaithEffects& effects;
    const Simulation::Religion::FaithInputs* inputs;
};

FaithState faithState(lua_State* L, Player::Religion* religion) {
    auto& world = ScriptMapBindings::Get(L).map.world;
    const auto* player = world.game.GetPlayer(religion->id);
    auto* active = player ? player->active_upkeep() : nullptr;
    if (active && active->faith && &active->faith->player == religion) {
        auto& faith = *active->faith;
        return {faith.game, faith.inputs.world, faith.effects, &faith.inputs};
    }
    auto& cities = world.build.game;
    auto it = cities.grants.players.find(religion->id);
    if (it == cities.grants.players.end() || &it->second.religion != religion)
        luaL_error(L, "Player has no religion state.");
    return {cities.religions, cities.grants.faith, cities.grants.faith_effects, nullptr};
}
} // namespace

// Linux XP2 RVA 0x2cdbca0
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetFaithYield", lGetFaithYield);
    GameCore::Lua::detail::setMethod(L, t, "GetFaithBalance", lGetFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "SetFaithBalance", lSetFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "ChangeFaithBalance", lChangeFaithBalance);
    GameCore::Lua::detail::setMethod(L, t, "HasLaunchedInquisition", lHasLaunchedInquisition);
    GameCore::Lua::detail::setMethod(L, t, "GetPantheon", lGetPantheon);
    GameCore::Lua::detail::setMethod(L, t, "CanCreatePantheon", lCanCreatePantheon);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionInMajorityOfCities", lGetReligionInMajorityOfCities);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionTypeCreated", lGetReligionTypeCreated);
    GameCore::Lua::detail::setMethod(L, t, "SetHolyCity", lSetHolyCity);
    GameCore::Lua::detail::setMethod(L, t, "ChangeNumBeliefsEarned", lChangeNumBeliefsEarned);
}

// Linux XP2 RVA 0x2cdbe90
int32_t IPlayerReligion::lSetHolyCity(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    auto* city = Utility::GetCityInstance(L, 2);
    const auto state = faithState(L, religion);
    auto* effects = dynamic_cast<Simulation::Religion::FoundingEffects*>(&state.effects);
    if (!effects) return luaL_error(L, "Player has no founding effects.");
    religion->SetHolyCity(city ? &city->faith : nullptr, *effects);
    return 0;
}

// Linux XP2 RVA 0x2cdbed0
int32_t IPlayerReligion::lChangeNumBeliefsEarned(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int delta = int(lua_tointeger(L, 2));
    const auto state = faithState(L, religion);
    auto* effects = dynamic_cast<Simulation::Religion::FoundingEffects*>(&state.effects);
    if (!effects) return luaL_error(L, "Player has no founding effects.");
    religion->ChangeNumBeliefsEarned(delta, state.rules, *effects);
    return 0;
}

// Linux XP2 RVA 0x2cdbf20
int32_t IPlayerReligion::lGetFaithYield(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto state = faithState(L, religion);
    if (!state.inputs) return luaL_error(L, "Player has no faith inputs.");
    Args::pushValue(L, FixedPointT<8>::FromRaw(religion->GetFaithYield(state.rules, *state.inputs)));
    return 1;
}

// Linux XP2 RVA 0x2cdbf30
int32_t IPlayerReligion::lGetFaithBalance(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto state = faithState(L, religion);
    Args::pushValue(L, FixedPointT<8>::FromRaw(state.world.players.at(religion->id).GetFaithBalance()));
    return 1;
}

// Linux XP2 RVA 0x2cdbf40
int32_t IPlayerReligion::lSetFaithBalance(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto value = Args::toValue<FixedPointT<8>>(L, 2).raw;
    const auto state = faithState(L, religion);
    religion->SetFaithBalance(value, state.world, state.effects);
    return 0;
}

// Linux XP2 RVA 0x2cdbf50
int32_t IPlayerReligion::lChangeFaithBalance(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto value = Args::toValue<FixedPointT<8>>(L, 2).raw;
    const auto state = faithState(L, religion);
    religion->ChangeFaithBalance(value, state.world, state.effects);
    return 0;
}

// Linux XP2 RVA 0x2cdbf60
int32_t IPlayerReligion::lHasLaunchedInquisition(lua_State* L) {
    return BasicLuaMethod(L, &Player::Religion::HasLaunchedInquisition);
}

// Linux XP2 RVA 0x2cdbf70
int32_t IPlayerReligion::lGetPantheon(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto state = faithState(L, religion);
    Args::pushValue(L, state.world.players.at(religion->id).GetPantheon());
    return 1;
}

// Linux XP2 RVA 0x2cdbf80
int32_t IPlayerReligion::lCanCreatePantheon(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto value = Args::toValue<bool>(L, 2);
    const auto state = faithState(L, religion);
    Args::pushValue(L, religion->CanCreatePantheon(value, state.rules, state.world));
    return 1;
}

// Linux XP2 RVA 0x2cdbf90
int32_t IPlayerReligion::lGetReligionInMajorityOfCities(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto state = faithState(L, religion);
    Args::pushValue(L, religion->GetReligionInMajorityOfCities(state.rules));
    return 1;
}

// Linux XP2 RVA 0x2cdbfa0
int32_t IPlayerReligion::lGetReligionTypeCreated(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const auto state = faithState(L, religion);
    Args::pushValue(L, religion->GetReligionTypeCreated(state.rules));
    return 1;
}

// Linux XP2 RVA 0x2cd6280
const char* IPlayerReligion::GetTypeName() { return "PlayerReligion"; }

// Linux XP2 RVA 0x2cdbf10
void IPlayerReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
