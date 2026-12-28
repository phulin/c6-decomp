#pragma once
#include "GameCore/Cache/Lua/XP1/ICityGrowth.hpp"
#include "GameCore/Cache/City/Growth.hpp"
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
