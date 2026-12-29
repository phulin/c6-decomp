#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlotPurchaseCost.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlotPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352df0
const char * AdjustPlotPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST"; }

// Linux XP2 RVA 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>> autoregAdjustPlotPurchaseCost;
}
