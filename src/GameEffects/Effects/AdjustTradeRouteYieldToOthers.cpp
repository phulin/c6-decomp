#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldToOthers.hpp"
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
#include "au/GameEffects/Effects/AdjustTradeRouteYieldToOthers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8d40
const char * AdjustTradeRouteYieldToOthers::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_TO_OTHERS"; }

// Linux XP2 RVA 0x23a8d50
void AdjustTradeRouteYieldToOthers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a8d60
bool AdjustTradeRouteYieldToOthers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_bDomestic = args.GetBooleanValue("Domestic", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteYieldToOthers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>> autoregAdjustTradeRouteYieldToOthers;
}
