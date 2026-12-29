#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234efd0
const char * AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_ORIGIN_CITY"; }

// Linux XP2 RVA 0x234efe0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234eff0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234f0e0
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeInternationalYieldPerImprovementAtOrigin(m_YieldType, m_ImprovementType, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234f130
bool AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeInternationalYieldPerImprovementAtOrigin(m_YieldType, m_ImprovementType, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity>> autoregAdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
}
