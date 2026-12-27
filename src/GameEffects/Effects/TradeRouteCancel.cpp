#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Trade/Manager.hpp"
#include "GameEffects/Effects/TradeRouteCancel.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/TradeRouteCancel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23af610
const char * TradeRouteCancel::GetTypeName() { return "EFFECT_TRADE_ROUTE_CANCEL"; }

// Linux XP2 RVA 0x23af620
void TradeRouteCancel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23af630
bool TradeRouteCancel::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23af6a0
bool TradeRouteCancel::Remove(GameCore::Trade::Route &) {
    return true;
}

// Linux XP2 RVA 0x23af640
bool TradeRouteCancel::Apply(GameCore::Trade::Route & route) {
    auto& manager = GameCore::Trade::Manager::Edit();
    manager.CancelRoute(route.GetOriginCity(), route.GetDestinationCity());
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/TradeRouteCancel.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>> autoregTradeRouteCancel;
}
