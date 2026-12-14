#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ITradeManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ITradeManager, GameCore::Trade::Manager">> {
public:
    // XP2 declaration 0x2cb55a0
    static const char * GetTypeName();
    // XP2 declaration 0x2cdf800
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cdfb80
    // DWARF: static int32 lCanStartRoute(lua_State * L);
    static int32_t lCanStartRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdfc20
    // DWARF: static int32 lCanStartRouteWithResource(lua_State * L);
    static int32_t lCanStartRouteWithResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdfcd0
    // DWARF: static int32 lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdfda0
    // DWARF: static int32 lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdfeb0
    // DWARF: static int32 lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cdff80
    // DWARF: static int32 lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPotentialRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0090
    // DWARF: static int32 lCalculateOriginYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0170
    // DWARF: static int32 lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldsFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce02a0
    // DWARF: static int32 lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0380
    // DWARF: static int32 lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromAttachingResource(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce04b0
    // DWARF: static int32 lCalculateOriginYieldFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0580
    // DWARF: static int32 lCalculateOriginYieldsFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0690
    // DWARF: static int32 lCalculateDestinationYieldFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0760
    // DWARF: static int32 lCalculateDestinationYieldsFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPath(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0870
    // DWARF: static int32 lCalculateOriginYieldFromModifiers(lua_State * L);
    static int32_t lCalculateOriginYieldFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0960
    // DWARF: static int32 lCalculateOriginYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateOriginYieldsFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0aa0
    // DWARF: static int32 lCalculateDestinationYieldFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0b90
    // DWARF: static int32 lCalculateDestinationYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0cd0
    // DWARF: static int32 lCalculateYieldFromOutgoingRoutes(lua_State * L);
    static int32_t lCalculateYieldFromOutgoingRoutes(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce0d80
    // DWARF: static int32 lCalculateYieldFromIncomingRoutes(lua_State * L);
    static int32_t lCalculateYieldFromIncomingRoutes(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce0e30
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
