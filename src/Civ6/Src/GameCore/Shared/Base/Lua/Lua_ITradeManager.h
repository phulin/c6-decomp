#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Trade { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ITradeManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager> {
public:
    // XP2 declaration 0x2cdf800
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce0e30
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cdfb80
    static int32 lCanStartRoute(lua_State * L);
    // XP2 declaration 0x2cdfc20
    static int32 lCanStartRouteWithResource(lua_State * L);
    // XP2 declaration 0x2cdfcd0
    static int32 lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdfda0
    static int32 lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdfeb0
    static int32 lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2cdff80
    static int32 lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    // XP2 declaration 0x2ce0090
    static int32 lCalculateOriginYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce0170
    static int32 lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce02a0
    static int32 lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce0380
    static int32 lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    // XP2 declaration 0x2ce04b0
    static int32 lCalculateOriginYieldFromPath(lua_State * L);
    // XP2 declaration 0x2ce0580
    static int32 lCalculateOriginYieldsFromPath(lua_State * L);
    // XP2 declaration 0x2ce0690
    static int32 lCalculateDestinationYieldFromPath(lua_State * L);
    // XP2 declaration 0x2ce0760
    static int32 lCalculateDestinationYieldsFromPath(lua_State * L);
    // XP2 declaration 0x2ce0870
    static int32 lCalculateOriginYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0960
    static int32 lCalculateOriginYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0aa0
    static int32 lCalculateDestinationYieldFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0b90
    static int32 lCalculateDestinationYieldsFromModifiers(lua_State * L);
    // XP2 declaration 0x2ce0cd0
    static int32 lCalculateYieldFromOutgoingRoutes(lua_State * L);
    // XP2 declaration 0x2ce0d80
    static int32 lCalculateYieldFromIncomingRoutes(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * ITradeManager::GetTypeName() { return "TradeManager"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
