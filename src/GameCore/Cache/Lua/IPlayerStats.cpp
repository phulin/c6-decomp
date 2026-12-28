#include "GameCore/Cache/Lua/IPlayerStats.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerStats.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9f0
const char * IPlayerStats::GetTypeName() { return "CachePlayerStats"; }

// Linux XP2 RVA 0x27a7c70
void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a7c00
void IPlayerStats::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.cpp",
            27, 51, 0) IPlayerStats());
    }
}

// Linux XP2 RVA 0x27a7c80
void IPlayerStats::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetNumTechsResearched, 0, "lGetNumTechsResearched", 0);
    lua_setfield(L, t, "GetNumTechsResearched");
    hks_pushnamedcclosure(L, lGetNumCivicsCompleted, 0, "lGetNumCivicsCompleted", 0);
    lua_setfield(L, t, "GetNumCivicsCompleted");
    hks_pushnamedcclosure(L, lGetMilitaryStrength, 0, "lGetMilitaryStrength", 0);
    lua_setfield(L, t, "GetMilitaryStrength");
    hks_pushnamedcclosure(L, lGetMilitaryStrengthWithoutTreasury, 0, "lGetMilitaryStrengthWithoutTreasury", 0);
    lua_setfield(L, t, "GetMilitaryStrengthWithoutTreasury");
    hks_pushnamedcclosure(L, lGetNumProjectsAdvanced, 0, "lGetNumProjectsAdvanced", 0);
    lua_setfield(L, t, "GetNumProjectsAdvanced");
    hks_pushnamedcclosure(L, lGetNumCitiesFollowingReligion, 0, "lGetNumCitiesFollowingReligion", 0);
    lua_setfield(L, t, "GetNumCitiesFollowingReligion");
    hks_pushnamedcclosure(L, lGetTourism, 0, "lGetTourism", 0);
    lua_setfield(L, t, "GetTourism");
    hks_pushnamedcclosure(L, lGetTourismToolTip, 0, "lGetTourismToolTip", 0);
    lua_setfield(L, t, "GetTourismToolTip");
    hks_pushnamedcclosure(L, lGetNumBuildingsOfType, 0, "lGetNumBuildingsOfType", 0);
    lua_setfield(L, t, "GetNumBuildingsOfType");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a7e60
int32 IPlayerStats::lGetMilitaryStrength(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetMilitaryStrength);
}

// Linux XP2 RVA 0x27a7e70
int32 IPlayerStats::lGetMilitaryStrengthWithoutTreasury(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetMilitaryStrengthWithoutTreasury);
}

// Linux XP2 RVA 0x27a7ec0
int32 IPlayerStats::lGetNumBuildingsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumBuildingsOfType);
}

// Linux XP2 RVA 0x27a7e90
int32 IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumCitiesFollowingReligion);
}

// Linux XP2 RVA 0x27a7e50
int32 IPlayerStats::lGetNumCivicsCompleted(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumCivicsCompleted);
}

// Linux XP2 RVA 0x27a7e80
int32 IPlayerStats::lGetNumProjectsAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumProjectsAdvanced);
}

// Linux XP2 RVA 0x27a7e40
int32 IPlayerStats::lGetNumTechsResearched(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumTechsResearched);
}

// Linux XP2 RVA 0x27a7ea0
int32 IPlayerStats::lGetTourism(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetTourism);
}

// Linux XP2 RVA 0x27a7eb0
int32 IPlayerStats::lGetTourismToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetTourismToolTip);
}

} // namespace GameCore::Cache::Lua
