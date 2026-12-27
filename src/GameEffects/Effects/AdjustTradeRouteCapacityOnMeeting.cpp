#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.cpp.h"

// Linux XP2 RVA 0x2354990
bool GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23548b0
const char * AdjustTradeRouteCapacityOnMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_CAPACITY_ON_MEETING"; }

// Linux XP2 RVA 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23548d0
bool AdjustTradeRouteCapacityOnMeeting::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354950
bool AdjustTradeRouteCapacityOnMeeting::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeTradeRouteCapacityIncreaseOnMeeting(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354970
bool AdjustTradeRouteCapacityOnMeeting::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeTradeRouteCapacityIncreaseOnMeeting(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>> autoregAdjustTradeRouteCapacityOnMeeting;
}
