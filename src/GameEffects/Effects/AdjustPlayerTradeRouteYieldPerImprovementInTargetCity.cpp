#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerImprovementInTargetCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerImprovementInTargetCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2351660
const char * AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_TARGET_CITY"; }

// Linux XP2 RVA 0x2351670
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351680
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23517d0
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerImprovementAtDestination(
            m_YieldType, m_ImprovementType, GameCore::FixedPoint(m_Amount));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerImprovementAtDestination(
            m_YieldType, m_ImprovementType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2351870
bool AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditTrade().ChangeDestinationYieldPerImprovementAtDestination(
            m_YieldType, m_ImprovementType,
            GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    if (b_AffectsOrigin)
        object->EditTrade().ChangeOriginYieldPerImprovementAtDestination(
            m_YieldType, m_ImprovementType,
            GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerImprovementInTargetCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity>> autoregAdjustPlayerTradeRouteYieldPerImprovementInTargetCity;
}
