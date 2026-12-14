#include "c6/modifiers/events/objects/potential_trade_route.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23ee650
PotentialTradeRouteObject::PotentialTradeRouteObject(Objects& objects, trade::Manager& routes,
                     trade::CityID origin, trade::CityID destination)
    : ModifierObject(0), objects(objects), routes(routes), origin(origin), destination(destination) {
    temporary = IsTemporary();
}

// Linux XP2 RVA 0x23ee740
ObjectTypeId PotentialTradeRouteObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4c46d4cc46211e2aULL, 0xbc83b3e4ffd129b9ULL});
}

// Linux XP2 RVA 0x23eecf0
bool PotentialTradeRouteObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const PotentialTradeRouteObject*>(&other);
    return rhs && origin == rhs->origin && destination == rhs->destination;
}

// Linux XP2 RVA 0x23eec10
bool PotentialTradeRouteObject::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23eed70
Game* PotentialTradeRouteObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eed90
const Game* PotentialTradeRouteObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23eedb0
trade::Route* PotentialTradeRouteObject::EditRoute() {
    return routes.EditTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee20
const trade::Route* PotentialTradeRouteObject::GetRoute() const {
    return routes.GetTempRoute(origin, destination);
}

// Linux XP2 RVA 0x23eee90
trade::CityID PotentialTradeRouteObject::GetOriginCity() const { return origin; }

// Linux XP2 RVA 0x23eeed0
trade::CityID PotentialTradeRouteObject::GetDestinationCity() const { return destination; }

// Linux XP2 RVA 0x23eef10
Player* PotentialTradeRouteObject::EditPlayer() { return EditGame()->EditPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef50
const Player* PotentialTradeRouteObject::GetPlayer() const { return GetGame()->GameGetPlayer(origin.owner); }

// Linux XP2 RVA 0x23eef90
Id PotentialTradeRouteObject::GetPlayerId() const { return origin.owner; }

// Linux XP2 RVA 0x23ee940
ObjectInterface* PotentialTradeRouteObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ITradeRouteInterface::GetInterfaceTypeId()) return static_cast<TradeRouteInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

} // namespace c6::modifiers::events
