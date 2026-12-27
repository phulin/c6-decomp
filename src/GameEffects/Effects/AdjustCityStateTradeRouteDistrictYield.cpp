#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityStateTradeRouteDistrictYield.hpp"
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
#include "au/GameEffects/Effects/AdjustCityStateTradeRouteDistrictYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347c10
const char * AdjustCityStateTradeRouteDistrictYield::GetTypeName() { return "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_DISTRICT_YIELD"; }

// Linux XP2 RVA 0x2347c20
void AdjustCityStateTradeRouteDistrictYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347c30
bool AdjustCityStateTradeRouteDistrictYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2347cf0
bool AdjustCityStateTradeRouteDistrictYield::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeCityStateDistrictTradeRouteBonus(m_eYieldType, GameCore::FixedPoint(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2347d40
bool AdjustCityStateTradeRouteDistrictYield::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeCityStateDistrictTradeRouteBonus(m_eYieldType, GameCore::FixedPoint(static_cast<int>(0u - m_iAmount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityStateTradeRouteDistrictYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>> autoregAdjustCityStateTradeRouteDistrictYield;
}
