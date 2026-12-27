#include "FixedPointT.inl"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityTradeRouteYieldForDomestic.hpp"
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
#include "au/GameEffects/Effects/AdjustCityTradeRouteYieldForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2348030
const char * AdjustCityTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2348040
void AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2348050
bool AdjustCityTradeRouteYieldForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2348110
bool AdjustCityTradeRouteYieldForDomestic::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeFlatYieldBonusForDomestic(m_YieldType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2348160
bool AdjustCityTradeRouteYieldForDomestic::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeFlatYieldBonusForDomestic(m_YieldType, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityTradeRouteYieldForDomestic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>> autoregAdjustCityTradeRouteYieldForDomestic;
}
