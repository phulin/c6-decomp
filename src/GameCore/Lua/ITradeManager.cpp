#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Lua/ITradeManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf800
void ITradeManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "CanStartRoute", lCanStartRoute);
    GameCore::Lua::detail::setMethod(L, t, "CanStartRouteWithResource", lCanStartRouteWithResource);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldFromPotentialRoute", lCalculateOriginYieldFromPotentialRoute);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldsFromPotentialRoute", lCalculateOriginYieldsFromPotentialRoute);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldFromPotentialRoute", lCalculateDestinationYieldFromPotentialRoute);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldsFromPotentialRoute", lCalculateDestinationYieldsFromPotentialRoute);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldFromAttachingResource", lCalculateOriginYieldFromAttachingResource);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldsFromAttachingResource", lCalculateOriginYieldsFromAttachingResource);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldFromAttachingResource", lCalculateDestinationYieldFromAttachingResource);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldsFromAttachingResource", lCalculateDestinationYieldsFromAttachingResource);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldFromPath", lCalculateOriginYieldFromPath);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldsFromPath", lCalculateOriginYieldsFromPath);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldFromPath", lCalculateDestinationYieldFromPath);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldsFromPath", lCalculateDestinationYieldsFromPath);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldFromModifiers", lCalculateOriginYieldFromModifiers);
    GameCore::Lua::detail::setMethod(L, t, "CalculateOriginYieldsFromModifiers", lCalculateOriginYieldsFromModifiers);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldFromModifiers", lCalculateDestinationYieldFromModifiers);
    GameCore::Lua::detail::setMethod(L, t, "CalculateDestinationYieldsFromModifiers", lCalculateDestinationYieldsFromModifiers);
    GameCore::Lua::detail::setMethod(L, t, "CalculateYieldFromOutgoingRoutes", lCalculateYieldFromOutgoingRoutes);
    GameCore::Lua::detail::setMethod(L, t, "CalculateYieldFromIncomingRoutes", lCalculateYieldFromIncomingRoutes);
}

static bool tradeEndpoints(lua_State* L, Simulation::Trade::CityID& from, Simulation::Trade::CityID& to) {
    Player::CityID origin, destination;
    if (!GetOriginAndDestination(L, ITradeManager::GetStartingArgIndex(), origin, destination)) return false;
    from = {int(origin.GetPlayer()), origin.GetID()};
    to = {int(destination.GetPlayer()), destination.GetID()};
    return true;
}

// Linux XP2 RVA 0x2cdfb80
int32_t ITradeManager::lCanStartRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    bool allowed = false;
    if (tradeEndpoints(L, from, to)) {
        allowed = manager->CanStartRoute(from, to, false);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfc20
int32_t ITradeManager::lCanStartRouteWithResource(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    bool allowed = false;
    if (tradeEndpoints(L, from, to)) {
        const int resource = lua_tointeger(L, 6);
        allowed = manager->CanStartRouteWithResource(from, to, resource);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfcd0
int32_t ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        raw = manager->CalculateOriginYieldFromPotentialRoute(from, to, yield);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2cdfda0
int32_t ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        amounts = manager->CalculateOriginYieldsFromPotentialRoute(from, to);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2cdfeb0
int32_t ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        raw = manager->CalculateDestinationYieldFromPotentialRoute(from, to, yield);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2cdff80
int32_t ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        amounts = manager->CalculateDestinationYieldsFromPotentialRoute(from, to);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0090
int32_t ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        const int resource = lua_tointeger(L, 7);
        raw = manager->CalculateOriginYieldFromAttachingResource(from, to, yield, resource);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0170
int32_t ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        const int resource = lua_tointeger(L, 6);
        amounts = manager->CalculateOriginYieldsFromAttachingResource(from, to, resource);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce02a0
int32_t ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        const int resource = lua_tointeger(L, 7);
        raw = manager->CalculateDestinationYieldFromAttachingResource(from, to, yield, resource);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0380
int32_t ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        const int resource = lua_tointeger(L, 6);
        amounts = manager->CalculateDestinationYieldsFromAttachingResource(from, to, resource);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce04b0
int32_t ITradeManager::lCalculateOriginYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        raw = manager->CalculateOriginYieldFromPath(from, to, yield);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0580
int32_t ITradeManager::lCalculateOriginYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        amounts = manager->CalculateOriginYieldsFromPath(from, to);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0690
int32_t ITradeManager::lCalculateDestinationYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        raw = manager->CalculateDestinationYieldFromPath(from, to, yield);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0760
int32_t ITradeManager::lCalculateDestinationYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        amounts = manager->CalculateDestinationYieldsFromPath(from, to);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0870
int32_t ITradeManager::lCalculateOriginYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        const int resource = lua_tointeger(L, 7);
        raw = manager->CalculateOriginYieldFromModifiers(from, to, yield, resource, true);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0960
int32_t ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        const int resource = lua_tointeger(L, 6);
        amounts = manager->CalculateOriginYieldsFromModifiers(from, to, resource, true, -1);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0aa0
int32_t ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    int raw = 0;
    if (tradeEndpoints(L, from, to)) {
        const int yield = lua_tointeger(L, 6);
        const int resource = lua_tointeger(L, 7);
        raw = manager->CalculateDestinationYieldFromModifiers(from, to, yield, resource, true);
    }
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0b90
int32_t ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    Simulation::Trade::CityID from, to;
    Simulation::Trade::Amounts amounts;
    if (tradeEndpoints(L, from, to)) {
        const int resource = lua_tointeger(L, 6);
        amounts = manager->CalculateDestinationYieldsFromModifiers(from, to, resource, true, -1);
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0cd0
int32_t ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int owner = lua_tointeger(L, 2);
    const Player::CityID city(static_cast<PlayerTypes>(owner), lua_tointeger(L, 3));
    const int yield = lua_tointeger(L, 4);
    const auto raw = manager->CalculateYieldFromOutgoingRoutes({int(city.GetPlayer()), city.GetID()}, yield);
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2ce0d80
int32_t ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int owner = lua_tointeger(L, 2);
    const Player::CityID city(static_cast<PlayerTypes>(owner), lua_tointeger(L, 3));
    const int yield = lua_tointeger(L, 4);
    const auto raw = manager->CalculateYieldFromIncomingRoutes({int(city.GetPlayer()), city.GetID()}, yield);
    Args::pushValue(L, FixedPointT<8>::FromRaw(raw));
    return 1;
}

// Linux XP2 RVA 0x2cb55a0
const char* ITradeManager::GetTypeName() { return "TradeManager"; }

// Linux XP2 RVA 0x2ce0e30
void ITradeManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
