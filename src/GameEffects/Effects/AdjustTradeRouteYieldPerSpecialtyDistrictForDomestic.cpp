#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic.hpp"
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
#include "au/GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23550e0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23550f0
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355100
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23551c0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangePerSpecialtyDistrictYieldBonusForDomestic(m_YieldType, m_Amount);
    return false;
}

// Linux XP2 RVA 0x2355210
bool AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangePerSpecialtyDistrictYieldBonusForDomestic(m_YieldType, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>> autoregAdjustTradeRouteYieldPerSpecialtyDistrictForDomestic;
}
