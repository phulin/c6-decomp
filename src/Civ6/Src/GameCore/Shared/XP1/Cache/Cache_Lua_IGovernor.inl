#pragma once

#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGovernor.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
namespace GameCore::Cache::Lua {
inline void IGovernor::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IGovernor::GetTypeName() { return "CacheGovernor"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetIdentityPressure(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetIdentityPressure);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetNeutralizedTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetNeutralizedTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetOwner(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetTurnsOnSite(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetTurnsOnSite);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetTurnsToEstablish(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetTurnsToEstablish);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lIsEstablished(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::IsEstablished);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lIsGovernCityState(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::IsGovernCityState);
}
}
