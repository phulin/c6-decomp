#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ITradeManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::ITradeManager, GameCore::Trade::Manager> {
public:
    static const char* GetTypeName();
    static void PushMethods(lua_State * L, int t);
protected:
    static int32_t lCanStartRoute(lua_State * L);
    static int32_t lCanStartRouteWithResource(lua_State * L);
    static int32_t lCalculateOriginYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPotentialRoute(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPotentialRoute(lua_State * L);
    static int32_t lCalculateOriginYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldFromAttachingResource(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromAttachingResource(lua_State * L);
    static int32_t lCalculateOriginYieldFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldsFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldFromPath(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromPath(lua_State * L);
    static int32_t lCalculateOriginYieldFromModifiers(lua_State * L);
    static int32_t lCalculateOriginYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldFromModifiers(lua_State * L);
    static int32_t lCalculateDestinationYieldsFromModifiers(lua_State * L);
    static int32_t lCalculateYieldFromOutgoingRoutes(lua_State * L);
    static int32_t lCalculateYieldFromIncomingRoutes(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
};

} // namespace GameCore::Lua
