#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ITradeManager : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">> {
public:
    // XP2 declaration 0x278b1e0
    static const char * GetTypeName();
    // XP2 declaration 0x27ab340
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab3b0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab3c0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27ab7f0
    // DWARF: static int32 lCanStartRoute(lua_State * L);
    static int32_t lCanStartRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab8a0
    // DWARF: static int32 lIsRouteAllowed(lua_State * L);
    static int32_t lIsRouteAllowed(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ab950
    // DWARF: static int32 lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aba50
    // DWARF: static int32 lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27abb50
    // DWARF: static int32 lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldsFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27abc90
    // DWARF: static int32 lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27abdd0
    // DWARF: static int32 lCalculateOriginYieldsFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27abed0
    // DWARF: static int32 lCalculateDestinationYieldsFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27abfd0
    // DWARF: static int32 lCalculateOriginYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateOriginYieldsFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac110
    // DWARF: static int32 lCalculateDestinationYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac250
    // DWARF: static int32 lGetTradeRoutePath(lua_State * L);
    static int32_t lGetTradeRoutePath(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ac5a0
    ITradeManager();
protected:
    // XP2 declaration 0x27ac5c0
    // DWARF: static int32 lCanStartRouteWithResource(lua_State * L);
    static int32_t lCanStartRouteWithResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac5d0
    // DWARF: static int32 lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac5e0
    // DWARF: static int32 lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac5f0
    // DWARF: static int32 lCalculateOriginYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac600
    // DWARF: static int32 lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac610
    // DWARF: static int32 lCalculateOriginYieldFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac620
    // DWARF: static int32 lCalculateDestinationYieldFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac630
    // DWARF: static int32 lCalculateOriginYieldFromModifiers(lua_State * L);
    static int32_t lCalculateOriginYieldFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac640
    // DWARF: static int32 lCalculateDestinationYieldFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac650
    // DWARF: static int32 lCalculateOriginReligiousPressureFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginReligiousPressureFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac660
    // DWARF: static int32 lCalculateDestinationReligiousPressureFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationReligiousPressureFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac670
    // DWARF: static int32 lCalculateYieldFromOutgoingRoutes(lua_State * L);
    static int32_t lCalculateYieldFromOutgoingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27ac680
    // DWARF: static int32 lCalculateYieldFromIncomingRoutes(lua_State * L);
    static int32_t lCalculateYieldFromIncomingRoutes(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
