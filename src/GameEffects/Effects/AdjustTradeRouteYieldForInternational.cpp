#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldForInternational.hpp"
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
#include "au/GameEffects/Effects/AdjustTradeRouteYieldForInternational.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2354db0
const char * AdjustTradeRouteYieldForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x2354dc0
void AdjustTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2354dd0
bool AdjustTradeRouteYieldForInternational::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Intercontinental = args.GetBooleanValue("Intercontinental", false);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2354ec0
bool AdjustTradeRouteYieldForInternational::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFlatYieldBonusForInternational(m_Yield, m_Intercontinental, m_Amount);
    return false;
}

// Linux XP2 RVA 0x2354f10
bool AdjustTradeRouteYieldForInternational::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFlatYieldBonusForInternational(m_Yield, m_Intercontinental, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteYieldForInternational.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>> autoregAdjustTradeRouteYieldForInternational;
}
