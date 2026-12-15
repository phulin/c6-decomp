#include "GameEffects/Effects/TradeRouteCancel.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23af610
const char* TradeRouteCancel::GetTypeName() { return "EFFECT_TRADE_ROUTE_CANCEL"; }

// Linux XP2 RVA 0x23af620
void TradeRouteCancel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23af630
bool TradeRouteCancel::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x23af640
bool TradeRouteCancel::Apply(GameCore::Trade::Route& subject) {
    auto* game = GameCore::Context::Globals::EditGame();
    auto* manager = game && game->components ? GameCore::Trade::Manager::Edit(*game->components) : nullptr;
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
TradeRouteCancel::TradeRouteCancel() = default;

} // namespace GameEffects::Effects
