#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55a0
const char * ITradeManager::GetTypeName() { return "TradeManager"; }

// Linux XP2 RVA 0x2ce0e30
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf800
void ITradeManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanStartRoute, 0, "lCanStartRoute", 0);
    lua_setfield(L, t, "CanStartRoute");
    hks_pushnamedcclosure(L, lCanStartRouteWithResource, 0, "lCanStartRouteWithResource", 0);
    lua_setfield(L, t, "CanStartRouteWithResource");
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
    hks_pushnamedcclosure(L, lCalculateYieldFromOutgoingRoutes, 0, "lCalculateYieldFromOutgoingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromOutgoingRoutes");
    hks_pushnamedcclosure(L, lCalculateYieldFromIncomingRoutes, 0, "lCalculateYieldFromIncomingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromIncomingRoutes");
}

} // namespace GameCore::Lua
