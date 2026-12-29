#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_ICityGrowth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
namespace GameCore::Cache::Lua::XP1 {
inline int32 ICityGrowth::lGetAmenitiesFromGovernors(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Growth::GetAmenitiesFromGovernors);
}
}
namespace GameCore::Cache::Lua::XP1 {
inline int32 ICityGrowth::lGetLoyaltyGrowthModifier(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Growth::GetLoyaltyGrowthModifier);
}
}
