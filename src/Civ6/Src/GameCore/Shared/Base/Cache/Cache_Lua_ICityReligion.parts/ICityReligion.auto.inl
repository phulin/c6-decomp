#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityReligion.h"
namespace GameCore::Cache::Lua {
inline const char * ICityReligion::GetTypeName() { return "CacheCityReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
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
