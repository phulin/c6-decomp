#include "c6/game_effects_objects_trade_route.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23effa0
TradeRouteObject::TradeRouteObject(Objects& objects, trade::Manager& routes, const trade::Route& route)
    : ModifierObject(0), objects(objects), routes(routes),
      origin(route.GetOriginCity()), destination(route.GetDestinationCity()) {}

// Linux XP2 RVA 0x23f0080
TradeRouteObject::TradeRouteObject(Objects& objects, trade::Manager& routes,
                     trade::CityID origin, trade::CityID destination)
    : ModifierObject(0), objects(objects), routes(routes), origin(origin), destination(destination) {}

// Linux XP2 RVA 0x23f0170
ObjectTypeId TradeRouteObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4d1cf52e47106d84ULL, 0xd6f8a74e1fb9e8a8ULL});
}

// Linux XP2 RVA 0x23f0720
bool TradeRouteObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const TradeRouteObject*>(&other);
    return rhs && origin == rhs->origin && destination == rhs->destination;
}

// Linux XP2 RVA 0x23f0640
bool TradeRouteObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23f07a0
Game* TradeRouteObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f07c0
const Game* TradeRouteObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f07e0
trade::Route* TradeRouteObject::EditRoute() {
    return routes.EditRoute(origin, destination);
}

// Linux XP2 RVA 0x23f0850
const trade::Route* TradeRouteObject::GetRoute() const {
    return routes.GetRoute(origin, destination);
}

// Linux XP2 RVA 0x23f08c0
trade::CityID TradeRouteObject::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x23f0900
trade::CityID TradeRouteObject::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x23f0940
Player* TradeRouteObject::EditPlayer() { return EditGame()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23f0980
const Player* TradeRouteObject::GetPlayer() const { return GetGame()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23f09c0
Id TradeRouteObject::GetPlayerId() const { return origin.owner; }

// Linux XP2 RVA 0x23f0370
ObjectInterface* TradeRouteObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<TradeRouteInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::TradeRoute
// XP2 pending 0x23f0150
GameEffects::Objects::TradeRoute::~TradeRoute() {
    throw "TODO: reconstruct 0x23f0150";
}
// XP2 pending 0x23f0460
std::__1::string GameEffects::Objects::TradeRoute::ToString() const {
    throw "TODO: reconstruct 0x23f0460";
}
// XP2 pending 0x23f0190
std::__1::string GameEffects::Objects::TradeRoute::GetTypeName() const {
    throw "TODO: reconstruct 0x23f0190";
}
// XP2 pending 0x23f01d0
std::__1::string GameEffects::Objects::TradeRoute::GetName() const {
    throw "TODO: reconstruct 0x23f01d0";
}
// XP2 pending 0x23f0650
bool GameEffects::Objects::TradeRoute::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23f0650";
}
#endif // XP2 scaffold
