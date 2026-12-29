#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_TradeRouteCancel.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>> autoregTradeRouteCancel;
}
