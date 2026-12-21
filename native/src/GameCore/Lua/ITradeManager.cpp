#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FixedPointBufferVector.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "FixedPointT.inl"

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

// Linux XP2 RVA 0x2ce0cd0
int32 ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    const auto owner = PlayerTypes(lua_tointeger(L, 2));
    const Player::CityID city(owner, lua_tointeger(L, 3));
    const auto yield = YieldTypes(lua_tointeger(L, 4));
    lua_pushnumber(L, trade->CalculateYieldFromOutgoingRoutes(city, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0d80
int32 ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    const auto owner = PlayerTypes(lua_tointeger(L, 2));
    const Player::CityID city(owner, lua_tointeger(L, 3));
    const auto yield = YieldTypes(lua_tointeger(L, 4));
    lua_pushnumber(L, trade->CalculateYieldFromIncomingRoutes(city, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0e40
bool GetOriginAndDestination(lua_State* L, int first, Player::CityID& origin, Player::CityID& destination) {
    // Even routes without a resource need a slot after the four city fields.
    if (lua_gettop(L) < first + 4) return false;
    const auto owner = PlayerTypes(lua_tointeger(L, first));
    origin.ComponentID::Set(owner, lua_tointeger(L, first + 1));
    const auto other = PlayerTypes(lua_tointeger(L, first + 2));
    destination.ComponentID::Set(other, lua_tointeger(L, first + 3));
    return true;
}

// Linux XP2 RVA 0x2ce0ec0
static void PushVector(lua_State* L, const FixedPointBufferVector& amounts) {
    lua_createtable(L, int(amounts.size()), 0);
    int index = 1;
    for (auto amount : amounts) {
        lua_pushnumber(L, amount.AsFloat());
        lua_rawseti(L, -2, index++);
    }
}

// Linux XP2 RVA 0x2cdfb80
int32 ITradeManager::lCanStartRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    bool allowed = false;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        allowed = manager->CanStartRoute(from, to, false);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfc20
int32 ITradeManager::lCanStartRouteWithResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    bool allowed = false;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        allowed = manager->CanStartRouteWithResource(from, to, resource);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfcd0
int32 ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        amount = manager->CalculateOriginYieldFromPotentialRoute(from, to, yield).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2cdfda0
int32 ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        manager->CalculateOriginYieldsFromPotentialRoute(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2cdfeb0
int32 ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        amount = manager->CalculateDestinationYieldFromPotentialRoute(from, to, yield).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2cdff80
int32 ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        manager->CalculateDestinationYieldsFromPotentialRoute(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0090
int32 ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        const auto resource = ResourceTypes(lua_tointeger(L, 7));
        amount = manager->CalculateOriginYieldFromAttachingResource(from, to, yield, resource).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0170
int32 ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateOriginYieldsFromAttachingResource(from, to, &amounts, resource);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce02a0
int32 ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        const auto resource = ResourceTypes(lua_tointeger(L, 7));
        amount = manager->CalculateDestinationYieldFromAttachingResource(from, to, yield, resource).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0380
int32 ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateDestinationYieldsFromAttachingResource(from, to, &amounts, resource);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce04b0
int32 ITradeManager::lCalculateOriginYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        amount = manager->CalculateOriginYieldFromPath(from, to, yield).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0580
int32 ITradeManager::lCalculateOriginYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        manager->CalculateOriginYieldsFromPath(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0690
int32 ITradeManager::lCalculateDestinationYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        amount = manager->CalculateDestinationYieldFromPath(from, to, yield).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0760
int32 ITradeManager::lCalculateDestinationYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        manager->CalculateDestinationYieldsFromPath(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0870
int32 ITradeManager::lCalculateOriginYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        const auto resource = ResourceTypes(lua_tointeger(L, 7));
        amount = manager->CalculateOriginYieldFromModifiers(from, to, yield, resource, true).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0960
int32 ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateOriginYieldsFromModifiers(from, to, &amounts, resource, true, YieldTypes(-1));
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0aa0
int32 ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    float amount = 0;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto yield = YieldTypes(lua_tointeger(L, 6));
        const auto resource = ResourceTypes(lua_tointeger(L, 7));
        amount = manager->CalculateDestinationYieldFromModifiers(from, to, yield, resource, true).AsFloat();
    }
    lua_pushnumber(L, amount);
    return 1;
}

// Linux XP2 RVA 0x2ce0b90
int32 ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    if (GetOriginAndDestination(L, GetStartingArgIndex(), from, to)) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateDestinationYieldsFromModifiers(from, to, &amounts, resource, true, YieldTypes(-1));
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

} // namespace GameCore::Lua
