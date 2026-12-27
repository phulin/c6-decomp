#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldModifier.hpp"
#include "GameCore/Player/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8000
const char * AdjustPlayerTradeRouteYieldModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a8010
void AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a8020
bool AdjustPlayerTradeRouteYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a8130
bool AdjustPlayerTradeRouteYieldModifier::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination) {
        object->EditTrade().ChangeDestinationYieldModifier(
            m_YieldType, GameCore::FixedPoint(m_Amount) / GameCore::FixedPoint(100));
    }
    if (b_AffectsOrigin) {
        object->EditTrade().ChangeOriginYieldModifier(
            m_YieldType, GameCore::FixedPoint(m_Amount) / GameCore::FixedPoint(100));
    }
    return true;
}

// Linux XP2 RVA 0x23a8200
bool AdjustPlayerTradeRouteYieldModifier::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination) {
        object->EditTrade().ChangeDestinationYieldModifier(
            m_YieldType, GameCore::FixedPoint(-m_Amount) / GameCore::FixedPoint(100));
    }
    if (b_AffectsOrigin) {
        object->EditTrade().ChangeOriginYieldModifier(
            m_YieldType, GameCore::FixedPoint(-m_Amount) / GameCore::FixedPoint(100));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier>> autoregAdjustPlayerTradeRouteYieldModifier;
}
