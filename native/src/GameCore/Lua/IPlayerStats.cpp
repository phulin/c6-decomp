#include "GameCore/Lua/IPlayerStats.hpp"
#include "Platform/Memory.hpp"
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
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerStats.cpp",
            26, 51, 0) IPlayerStats());
    }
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

// Linux XP2 RVA 0x2cdc9e0
int32 IPlayerStats::lGetNumBeliefsInReligion(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::GetNumBeliefsInReligion);
}

// Linux XP2 RVA 0x2cdc9f0
int32 IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxMeleeStrengthTrained);
}

// Linux XP2 RVA 0x2cdca00
int32 IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxRangedStrengthTrained);
}

// Linux XP2 RVA 0x2cdca10
int32 IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State* L) {
    return BasicLuaMethod(L, &Player::Stats::UpdateMaxBombardStrengthTrained);
}

// Linux XP2 RVA 0x2cdc820
int32 IPlayerStats::lGetNumCitiesFollowingReligion(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc860
int32 IPlayerStats::lGetNumFollowers(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumFollowers(true, false));
    return 1;
}

// Linux XP2 RVA 0x2cdc8a0
int32 IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumForeignCitiesFollowingReligion(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc8e0
int32 IPlayerStats::lGetNumForeignFollowers(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumForeignFollowers(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc970
int32 IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumCitiesFollowingReligionWithWonder(true));
    return 1;
}

// Linux XP2 RVA 0x2cdc920
int32 IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetNumDistrictsFollowingReligion(DistrictTypes(lua_tointeger(L, 2)), true));
    return 1;
}

} // namespace GameCore::Lua
