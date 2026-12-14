#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ITradeManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager> {
public:
    // Linux XP2 RVA 0x278b1e0
    static const char* GetTypeName() { return "CacheTradeManager"; }
    // XP2 declaration 0x27ab340
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27ab3b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27ab3c0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27ab7f0
    static int32_t lCanStartRoute(lua_State * L);
    // XP2 declaration 0x27ab8a0
    static int32_t lIsRouteAllowed(lua_State * L);
    // XP2 declaration 0x27ab950
    static int32_t lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27aba50
    static int32_t lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27abb50
    static int32_t lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27abc90
    static int32_t lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27abdd0
    static int32_t lCalculateOriginYieldsFromPath(lua_State * L);
    // XP2 declaration 0x27abed0
    static int32_t lCalculateDestinationYieldsFromPath(lua_State * L);
    // XP2 declaration 0x27abfd0
    static int32_t lCalculateOriginYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac110
    static int32_t lCalculateDestinationYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac250
    static int32_t lGetTradeRoutePath(lua_State * L);
public:
    // XP2 declaration 0x27ac5a0
    ITradeManager();
protected:
    // XP2 declaration 0x27ac5c0
    static int32_t lCanStartRouteWithResource(lua_State * L);
    // XP2 declaration 0x27ac5d0
    static int32_t lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac5e0
    static int32_t lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac5f0
    static int32_t lCalculateOriginYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27ac600
    static int32_t lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x27ac610
    static int32_t lCalculateOriginYieldFromPath(lua_State * L);
    // XP2 declaration 0x27ac620
    static int32_t lCalculateDestinationYieldFromPath(lua_State * L);
    // XP2 declaration 0x27ac630
    static int32_t lCalculateOriginYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac640
    static int32_t lCalculateDestinationYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x27ac650
    static int32_t lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac660
    static int32_t lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x27ac670
    static int32_t lCalculateYieldFromOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x27ac680
    static int32_t lCalculateYieldFromIncomingRoutes(lua_State * L);
};

} // namespace GameCore::Cache::Lua
