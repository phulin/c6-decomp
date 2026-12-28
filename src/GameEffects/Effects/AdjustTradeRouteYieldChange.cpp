#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldChange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTradeRouteYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a88e0
const char * AdjustTradeRouteYieldChange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a88f0
void AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("AffectDestination")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("AffectOrigin")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("YieldType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// Linux XP2 RVA 0x23a89b0
bool AdjustTradeRouteYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_AffectDestination = args.GetBooleanValue("AffectDestination", false);
    m_AffectOrigin = args.GetBooleanValue("AffectOrigin", false);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return m_Yield != GameCore::YieldTypes(-1) && (m_AffectDestination || m_AffectOrigin);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTradeRouteYieldChange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>> autoregAdjustTradeRouteYieldChange;
}
