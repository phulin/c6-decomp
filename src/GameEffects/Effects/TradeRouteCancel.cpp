#include "GameEffects/Effects/TradeRouteCancel.hpp"

#include "GameCore/Player/Trade.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23af610
const char* TradeRouteCancel::GetTypeName() { return "EFFECT_TRADE_ROUTE_CANCEL"; }

// Linux XP2 RVA 0x23af620
void TradeRouteCancel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23af630
bool TradeRouteCancel::Initialize(const Simulation::Modifiers::Definition&) {
    return true;
}

// Linux XP2 RVA 0x23af640
bool TradeRouteCancel::Apply(GameCore::Trade::Route& subject) {
    auto* manager = data_.trade;
    if (!manager) return false;
    const auto origin = subject.GetOriginCity();
    const auto destination = subject.GetDestinationCity();
    if (manager->EditRoute(origin, destination) != &subject) return false;
    manager->CancelRoute(origin, destination);
    return true;
}

// Linux XP2 RVA 0x23af6a0
bool TradeRouteCancel::Remove(GameCore::Trade::Route&) {
    return true;
}

// Linux XP2 RVA 0x2436ef0
TradeRouteCancel::~TradeRouteCancel() = default;

// Linux XP2 RVA 0x25a3b00
TradeRouteCancel::TradeRouteCancel(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

} // namespace GameEffects::Effects
