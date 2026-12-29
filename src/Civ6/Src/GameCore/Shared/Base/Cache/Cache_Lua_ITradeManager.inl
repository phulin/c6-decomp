#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
namespace GameCore::Cache::Lua {
inline const char * ITradeManager::GetTypeName() { return "CacheTradeManager"; }
}
namespace GameCore::Cache::Lua {
inline void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateDestinationYieldFromPath(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateOriginYieldFromModifiers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateOriginYieldFromPath(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes);
}
}
namespace GameCore::Cache::Lua {
inline int32 ITradeManager::lCanStartRouteWithResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CanStartRouteWithResource);
}
}
