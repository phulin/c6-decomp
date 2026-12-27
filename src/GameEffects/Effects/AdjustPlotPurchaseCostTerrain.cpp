#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlotPurchaseCostTerrain.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlotPurchaseCostTerrain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCostTerrain>> autoregAdjustPlotPurchaseCostTerrain;
}
