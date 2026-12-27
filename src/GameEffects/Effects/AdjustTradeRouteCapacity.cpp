#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustTradeRouteCapacity.hpp"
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
#include "au/GameEffects/Effects/AdjustTradeRouteCapacity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23547d0
const char * AdjustTradeRouteCapacity::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23547f0
bool AdjustTradeRouteCapacity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354870
bool AdjustTradeRouteCapacity::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOutgoingRouteCapacity(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354890
bool AdjustTradeRouteCapacity::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOutgoingRouteCapacity(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteCapacity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>> autoregAdjustTradeRouteCapacity;
}
