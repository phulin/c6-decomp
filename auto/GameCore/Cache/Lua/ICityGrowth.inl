#pragma once
#include "GameCore/Cache/Lua/ICityGrowth.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityGrowth::GetTypeName() { return "CacheCityGrowth"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromGreatWorks);
}
}
