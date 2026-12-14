#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ITradeManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager> {
public:
    // Linux XP2 RVA 0x2cb55a0
    static const char* GetTypeName() { return "TradeManager"; }
    // XP2 declaration 0x2cdf800
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cdfb80
    static int32_t lCanStartRoute(lua_State * L);
    // XP2 declaration 0x2cdfc20
    static int32_t lCanStartRouteWithResource(lua_State * L);
    // XP2 declaration 0x2cdfcd0
    static int32_t lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdfda0
    static int32_t lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdfeb0
    static int32_t lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdff80
    static int32_t lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2ce0090
    static int32_t lCalculateOriginYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce0170
    static int32_t lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce02a0
    static int32_t lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce0380
    static int32_t lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce04b0
    static int32_t lCalculateOriginYieldFromPath(lua_State * L);
    // XP2 declaration 0x2ce0580
    static int32_t lCalculateOriginYieldsFromPath(lua_State * L);
    // XP2 declaration 0x2ce0690
    static int32_t lCalculateDestinationYieldFromPath(lua_State * L);
    // XP2 declaration 0x2ce0760
    static int32_t lCalculateDestinationYieldsFromPath(lua_State * L);
    // XP2 declaration 0x2ce0870
    static int32_t lCalculateOriginYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0960
    static int32_t lCalculateOriginYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0aa0
    static int32_t lCalculateDestinationYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0b90
    static int32_t lCalculateDestinationYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0cd0
    static int32_t lCalculateYieldFromOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x2ce0d80
    static int32_t lCalculateYieldFromIncomingRoutes(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce0e30
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
};

} // namespace GameCore::Lua
