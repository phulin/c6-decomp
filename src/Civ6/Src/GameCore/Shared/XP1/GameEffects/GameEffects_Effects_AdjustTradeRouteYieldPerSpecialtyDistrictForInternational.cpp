#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustTradeRouteYieldPerSpecialtyDistrictForInternational.h"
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
#include "au/GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForInternational.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8bc0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_INTERNATIONAL"; }

// Linux XP2 RVA 0x23a8bd0
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a8be0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a8ca0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangePerSpecialtyDistrictYieldBonusForInternational(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a8cf0
bool AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangePerSpecialtyDistrictYieldBonusForInternational(m_YieldType, -m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>> autoregAdjustTradeRouteYieldPerSpecialtyDistrictForInternational;
}
