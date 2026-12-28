#pragma once
#include "GameCore/Cache/Lua/ICityReligion.hpp"
namespace GameCore::Cache::Lua {
inline const char * ICityReligion::GetTypeName() { return "CacheCityReligion"; }
}
#include "lua_State.hpp"
#include "GameCore/Cache/City/Religion.hpp"
namespace GameCore::Cache::Lua {
inline void ICityReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetMajorityReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetMajorityReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetActivePantheon(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetActivePantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetPressureFromCity(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetPressureFromCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetTotalPressureOnCity(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetTotalPressureOnCity);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetNextReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetNextReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityReligion::lGetTurnsToNextReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Religion::GetTurnsToNextReligion);
}
}
