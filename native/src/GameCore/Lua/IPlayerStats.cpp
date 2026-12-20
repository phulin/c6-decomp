#include "GameCore/Lua/IPlayerStats.hpp"
#include "GameCore/Player/Stats.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6240
const char * IPlayerStats::GetTypeName() { return "PlayerStats"; }

// Linux XP2 RVA 0x2cdc610
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdc9d0
int32 IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State * L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumMyCitiesFollowingSpecificReligion);
}

// Linux XP2 RVA 0x2cdc5a0
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerStats>();
}

// Linux XP2 RVA 0x2cdc620
void IPlayerStats::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligion, 0, "lGetNumCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumMyCitiesFollowingSpecificReligion, 0, "lGetNumMyCitiesFollowingSpecificReligion", 0);
    lua_setfield(L, t, "GetNumMyCitiesFollowingSpecificReligion");
    hks_pushnamedcclosure(L, lGetNumFollowers, 0, "lGetNumFollowers", 0);
    lua_setfield(L, t, "GetNumFollowers");
    hks_pushnamedcclosure(L, lGetNumForeignCitiesFollowingReligion, 0, "lGetNumForeignCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumForeignCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumForeignFollowers, 0, "lGetNumForeignFollowers", 0);
    lua_setfield(L, t, "GetNumForeignFollowers");
    hks_pushnamedcclosure(L, lGetNumBeliefsInReligion, 0, "lGetNumBeliefsInReligion", 0);
    lua_setfield(L, t, "GetNumBeliefsInReligion");
    hks_pushnamedcclosure(L, lGetNumDistrictsFollowingReligion, 0, "lGetNumDistrictsFollowingReligion", 0);
    lua_setfield(L, t, "GetNumDistrictsFollowingReligion");
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligionWithWonder, 0, "lGetNumCitiesFollowingReligionWithWonder", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligionWithWonder");
    hks_pushnamedcclosure(L, lUpdateMaxMeleeStrengthTrained, 0, "lUpdateMaxMeleeStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxMeleeStrengthTrained");
    hks_pushnamedcclosure(L, lUpdateMaxRangedStrengthTrained, 0, "lUpdateMaxRangedStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxRangedStrengthTrained");
    hks_pushnamedcclosure(L, lUpdateMaxBombardStrengthTrained, 0, "lUpdateMaxBombardStrengthTrained", 0);
    lua_setfield(L, t, "UpdateMaxBombardStrengthTrained");
}

} // namespace GameCore::Lua
