#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats.h"
namespace GameCore::Cache::Lua {
inline const char * IPlayerStats::GetTypeName() { return "CachePlayerStats"; }
}
namespace GameCore::Cache::Lua {
inline void IPlayerStats::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetMilitaryStrength(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetMilitaryStrength);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetMilitaryStrengthWithoutTreasury(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetMilitaryStrengthWithoutTreasury);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetNumBuildingsOfType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumBuildingsOfType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumCitiesFollowingReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetNumCivicsCompleted(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumCivicsCompleted);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetNumProjectsAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumProjectsAdvanced);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetNumTechsResearched(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetNumTechsResearched);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetTourism(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetTourism);
}
}
namespace GameCore::Cache::Lua {
inline int32 IPlayerStats::lGetTourismToolTip(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Stats::GetTourismToolTip);
}
}
