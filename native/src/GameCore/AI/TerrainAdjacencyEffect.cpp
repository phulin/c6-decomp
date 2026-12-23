#include "Platform/Memory.hpp"
#include "GameCore/AI/TerrainAdjacencyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Terrain.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d73a0
GameEffectAnalysis::AnalysisData* TerrainAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TerrainData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto terrain = processor.GetDefinitionIndex("TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || terrain == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7536, 0x33, 0) TerrainData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_terrain = TerrainTypes(int(terrain));
    data->m_district = DistrictTypes(int(district));
    return data;
}

} // namespace GameCore::AI
