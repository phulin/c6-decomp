#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldForDomestic.hpp"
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
#include "au/GameEffects/Effects/AdjustTradeRouteYieldForDomestic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2354c00
const char * AdjustTradeRouteYieldForDomestic::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x2354c10
void AdjustTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2354c20
bool AdjustTradeRouteYieldForDomestic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Intercontinental = args.GetBooleanValue("Intercontinental", false);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2354d10
bool AdjustTradeRouteYieldForDomestic::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFlatYieldBonusForDomestic(m_Yield, m_Intercontinental, m_Amount);
    return false;
}

// Linux XP2 RVA 0x2354d60
bool AdjustTradeRouteYieldForDomestic::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFlatYieldBonusForDomestic(m_Yield, m_Intercontinental, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteYieldForDomestic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>> autoregAdjustTradeRouteYieldForDomestic;
}
