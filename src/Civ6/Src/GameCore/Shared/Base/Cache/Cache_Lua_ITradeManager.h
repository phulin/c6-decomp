#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Trade { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ITradeManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager> {
public:
    // XP2 declaration 0x27ab340
    static void Register(lua_State * L);
    // XP2 declaration 0x27ab3c0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27ab3b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b1e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27ab7f0
    static int32 lCanStartRoute(lua_State * L);
    // XP2 declaration 0x27ac5c0
    static int32 lCanStartRouteWithResource(lua_State * L);
    // XP2 declaration 0x27ab8a0
    static int32 lIsRouteAllowed(lua_State * L);
    // XP2 declaration 0x27ac5d0
    static int32 lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ab950
    static int32 lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac5e0
    static int32 lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27aba50
    static int32 lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac5f0
    static int32 lCalculateOriginYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27abb50
    static int32 lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27ac600
    static int32 lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27abc90
    static int32 lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27ac610
    static int32 lCalculateOriginYieldFromPath(lua_State * L);
    // XP2 declaration 0x27abdd0
    static int32 lCalculateOriginYieldsFromPath(lua_State * L);
    // XP2 declaration 0x27ac620
    static int32 lCalculateDestinationYieldFromPath(lua_State * L);
    // XP2 declaration 0x27abed0
    static int32 lCalculateDestinationYieldsFromPath(lua_State * L);
    // XP2 declaration 0x27ac630
    static int32 lCalculateOriginYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x27abfd0
    static int32 lCalculateOriginYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac640
    static int32 lCalculateDestinationYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac110
    static int32 lCalculateDestinationYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac650
    static int32 lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac660
    static int32 lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac670
    static int32 lCalculateYieldFromOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x27ac680
    static int32 lCalculateYieldFromIncomingRoutes(lua_State * L);
    // XP2 declaration 0x27ac250
    static int32 lGetTradeRoutePath(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
namespace GameCore::Cache::Lua {
inline const char * ITradeManager::GetTypeName() { return "CacheTradeManager"; }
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
