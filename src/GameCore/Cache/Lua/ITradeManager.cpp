#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/ITradeManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Trade/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/ITradeManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b1e0
const char * ITradeManager::GetTypeName() { return "CacheTradeManager"; }

// Linux XP2 RVA 0x27ab3b0
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27ab340
void ITradeManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.cpp",
            27, 51, 0) ITradeManager());
    }
}

// Linux XP2 RVA 0x27ab3c0
void ITradeManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanStartRoute, 0, "lCanStartRoute", 0);
    lua_setfield(L, t, "CanStartRoute");
    hks_pushnamedcclosure(L, lCanStartRouteWithResource, 0, "lCanStartRouteWithResource", 0);
    lua_setfield(L, t, "CanStartRouteWithResource");
    hks_pushnamedcclosure(L, lIsRouteAllowed, 0, "lIsRouteAllowed", 0);
    lua_setfield(L, t, "IsRouteAllowed");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromPotentialRoute, 0, "lCalculateOriginYieldFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromPotentialRoute, 0, "lCalculateOriginYieldsFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromPotentialRoute, 0, "lCalculateDestinationYieldFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromPotentialRoute, 0, "lCalculateDestinationYieldsFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromAttachingResource, 0, "lCalculateOriginYieldFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromAttachingResource, 0, "lCalculateOriginYieldsFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromAttachingResource, 0, "lCalculateDestinationYieldFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromAttachingResource, 0, "lCalculateDestinationYieldsFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromPath, 0, "lCalculateOriginYieldFromPath", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromPath");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromPath, 0, "lCalculateOriginYieldsFromPath", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromPath");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromPath, 0, "lCalculateDestinationYieldFromPath", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromPath");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromPath, 0, "lCalculateDestinationYieldsFromPath", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromPath");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromModifiers, 0, "lCalculateOriginYieldFromModifiers", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromModifiers");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromModifiers, 0, "lCalculateOriginYieldsFromModifiers", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromModifiers");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromModifiers, 0, "lCalculateDestinationYieldFromModifiers", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromModifiers");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromModifiers, 0, "lCalculateDestinationYieldsFromModifiers", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromModifiers");
    hks_pushnamedcclosure(L, lCalculateOriginReligiousPressureFromPotentialRoute, 0, "lCalculateOriginReligiousPressureFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginReligiousPressureFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationReligiousPressureFromPotentialRoute, 0, "lCalculateDestinationReligiousPressureFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationReligiousPressureFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateYieldFromOutgoingRoutes, 0, "lCalculateYieldFromOutgoingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromOutgoingRoutes");
    hks_pushnamedcclosure(L, lCalculateYieldFromIncomingRoutes, 0, "lCalculateYieldFromIncomingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromIncomingRoutes");
    hks_pushnamedcclosure(L, lGetTradeRoutePath, 0, "lGetTradeRoutePath", 0);
    lua_setfield(L, t, "GetTradeRoutePath");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ac660
int32 ITradeManager::lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationReligiousPressureFromPotentialRoute);
}

// Linux XP2 RVA 0x27ac640
int32 ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromModifiers);
}

// Linux XP2 RVA 0x27ac5e0
int32 ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPotentialRoute);
}

// Linux XP2 RVA 0x27ac620
int32 ITradeManager::lCalculateDestinationYieldFromPath(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromPath);
}

// Linux XP2 RVA 0x27ac650
int32 ITradeManager::lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginReligiousPressureFromPotentialRoute);
}

// Linux XP2 RVA 0x27ac5f0
int32 ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromAttachingResource);
}

// Linux XP2 RVA 0x27ac600
int32 ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateDestinationYieldFromAttachingResource);
}

// Linux XP2 RVA 0x27ac630
int32 ITradeManager::lCalculateOriginYieldFromModifiers(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromModifiers);
}

// Linux XP2 RVA 0x27ac610
int32 ITradeManager::lCalculateOriginYieldFromPath(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPath);
}

// Linux XP2 RVA 0x27ac5d0
int32 ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateOriginYieldFromPotentialRoute);
}

// Linux XP2 RVA 0x27ac680
int32 ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateYieldFromIncomingRoutes);
}

// Linux XP2 RVA 0x27ac670
int32 ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CalculateYieldFromOutgoingRoutes);
}

// Linux XP2 RVA 0x27ac5c0
int32 ITradeManager::lCanStartRouteWithResource(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Trade::Manager::CanStartRouteWithResource);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ab7f0
int32 ITradeManager::lCanStartRoute(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->CanStartRoute(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), lua_tointeger(L, 3), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4)), lua_tointeger(L, 5), GameCore::luaL_optbool(L, 6, false)));
    return 1;
}

// Linux XP2 RVA 0x27ab8a0
int32 ITradeManager::lIsRouteAllowed(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsRouteAllowed(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), lua_tointeger(L, 3), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4)), lua_tointeger(L, 5), GameCore::luaL_optbool(L, 6, false)));
    return 1;
}

} // namespace GameCore::Cache::Lua
