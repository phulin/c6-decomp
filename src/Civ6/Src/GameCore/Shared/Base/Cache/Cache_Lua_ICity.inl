#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
namespace GameCore::Cache::Lua {
inline const char * ICity::GetTypeName() { return "CacheCity"; }
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetX);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetY);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetDistrictID(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetDistrictID);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOriginalOwner(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOriginalOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetOwnerBeforeOccupation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetOwnerBeforeOccupation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsCapital);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsOriginalCapital(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOriginalCapital);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lIsOccupied(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::IsOccupied);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lCanRaze(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::CanRaze);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICity::lGetJustConqueredFrom(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetJustConqueredFrom);
}
}
