#include "Simulation/Religion/Statistics.hpp"
#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdc5a0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerStats>();
}

// Linux XP2 RVA 0x2cdc620
void IPlayerStats::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetNumCitiesFollowingReligion", lGetNumCitiesFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumMyCitiesFollowingSpecificReligion", lGetNumMyCitiesFollowingSpecificReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumFollowers", lGetNumFollowers);
    GameCore::Lua::detail::setMethod(L, t, "GetNumForeignCitiesFollowingReligion", lGetNumForeignCitiesFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumForeignFollowers", lGetNumForeignFollowers);
    GameCore::Lua::detail::setMethod(L, t, "GetNumBeliefsInReligion", lGetNumBeliefsInReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumDistrictsFollowingReligion", lGetNumDistrictsFollowingReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetNumCitiesFollowingReligionWithWonder", lGetNumCitiesFollowingReligionWithWonder);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxMeleeStrengthTrained", lUpdateMaxMeleeStrengthTrained);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxRangedStrengthTrained", lUpdateMaxRangedStrengthTrained);
    GameCore::Lua::detail::setMethod(L, t, "UpdateMaxBombardStrengthTrained", lUpdateMaxBombardStrengthTrained);
}

namespace {
Simulation::Religion::ReligionStats religionStats(lua_State* L) {
    const auto* owner = IPlayerStats::GetInstance(L, 1)->GetPlayer();
    if (!owner) luaL_error(L, "Missing stats owner.");
    return {owner->religion, ScriptMapBindings::Get(L).map.world.build.game.religions};
}
} // namespace

// Linux XP2 RVA 0x2cdc820
int32_t IPlayerStats::lGetNumCitiesFollowingReligion(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc860
int32_t IPlayerStats::lGetNumFollowers(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumFollowers(true, false));
    return 1;
}

// Linux XP2 RVA 0x2cdc8a0
int32_t IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumForeignCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc8e0
int32_t IPlayerStats::lGetNumForeignFollowers(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumForeignFollowers(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc920
int32_t IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumDistrictsFollowingReligion(int(lua_tointeger(L, 2)), true));
    return 1;
}

// Linux XP2 RVA 0x2cdc970
int32_t IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumCitiesFollowingReligionWithWonder(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc9b0
IPlayerStats::IPlayerStats() = default;

// Linux XP2 RVA 0x2cdc9d0
int32_t IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumMyCitiesFollowingSpecificReligion);
}

// Linux XP2 RVA 0x2cdc9e0
int32_t IPlayerStats::lGetNumBeliefsInReligion(lua_State* L) {
    const auto stats = religionStats(L);
    lua_pushinteger(L, stats.GetNumBeliefsInReligion());
    return 1;
}

// Linux XP2 RVA 0x2cdc9f0
int32_t IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State* L) {
    auto* stats = GetInstance(L, 1);
    if (!stats->player) return luaL_error(L, "Missing stats owner.");
    stats->player->UpdateMaxMeleeStrengthTrained(Args::toValue<int>(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2cdca00
int32_t IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State* L) {
    auto* stats = GetInstance(L, 1);
    if (!stats->player) return luaL_error(L, "Missing stats owner.");
    stats->player->UpdateMaxRangedStrengthTrained(Args::toValue<int>(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2cdca10
int32_t IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxBombardStrengthTrained);
}

// Linux XP2 RVA 0x2cd6240
const char* IPlayerStats::GetTypeName() { return "PlayerStats"; }

// Linux XP2 RVA 0x2cdc610
void IPlayerStats::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
