#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustTradeRouteYieldChange.h"
#include "au/GameEffects/Effects/GameModifiers.cpp.h"

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>> autoregAdjustTradeRouteYieldChange;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8ae0
bool AdjustTradeRouteYieldChange::Apply(GameCore::Trade::Route & route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(m_Yield, GameCore::FixedPoint(m_Amount));
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a8b50
bool AdjustTradeRouteYieldChange::Remove(GameCore::Trade::Route & route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(m_Yield, GameCore::FixedPoint(-m_Amount));
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(m_Yield, GameCore::FixedPoint(-m_Amount));
    return true;
}

} // namespace GameEffects::Effects
