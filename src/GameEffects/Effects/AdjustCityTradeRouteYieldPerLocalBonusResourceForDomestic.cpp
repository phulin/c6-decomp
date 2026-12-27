#include "FixedPointT.inl"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23487b0
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_BONUS_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23487d0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348890
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerLocalBonusResourceForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23488e0
bool AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerLocalBonusResourceForDomestic(m_YieldType, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>> autoregAdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic;
}
