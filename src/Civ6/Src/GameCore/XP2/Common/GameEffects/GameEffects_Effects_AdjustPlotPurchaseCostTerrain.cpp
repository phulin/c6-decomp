#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlotPurchaseCostTerrain.h"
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
#include "au/GameEffects/Effects/AdjustPlotPurchaseCostTerrain.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5fd0
const char * AdjustPlotPurchaseCostTerrain::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST_TERRAIN"; }

// Linux XP2 RVA 0x23d5fe0
void AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5ff0
bool AdjustPlotPurchaseCostTerrain::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_TerrainType = GameCore::TerrainTypes(args.GetDefinitionIndex(
        "TerrainType", GameCore::Definitions::GetTerrainDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d60b0
bool AdjustPlotPurchaseCostTerrain::Apply(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostTerrainModifier(m_TerrainType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d60d0
bool AdjustPlotPurchaseCostTerrain::Remove(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostTerrainModifier(m_TerrainType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>> autoregAdjustPlotPurchaseCostTerrain;
}
